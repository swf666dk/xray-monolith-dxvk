// Minimal non-Windows replacement for the Microsoft PPL / concurrency runtime subset
// used by X-Ray Monolith.
#pragma once
#ifndef _WIN32

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <exception>
#include <functional>
#include <iterator>
#include <memory>
#include <mutex>
#include <thread>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

namespace concurrency
{
    class event
    {
    public:
        event() = default;
        event(const event&) = delete;
        event& operator=(const event&) = delete;

        void set()
        {
            {
                std::lock_guard<std::mutex> lock(m_mutex);
                m_signaled = true;
            }
            m_cv.notify_all();
        }
        void reset()
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_signaled = false;
        }
        void wait()
        {
            std::unique_lock<std::mutex> lock(m_mutex);
            m_cv.wait(lock, [this] { return m_signaled; });
        }
        bool wait(unsigned long timeout_ms)
        {
            std::unique_lock<std::mutex> lock(m_mutex);
            return m_cv.wait_for(lock, std::chrono::milliseconds(timeout_ms), [this] { return m_signaled; });
        }

    private:
        std::mutex m_mutex;
        std::condition_variable m_cv;
        bool m_signaled = false;
    };

    namespace detail
    {
        // Shared worker pool for task_group jobs. Workers are added on demand when
        // every existing worker is busy (for example waiting on another task's event),
        // so tasks that block do not starve queued work.
        class thread_pool
        {
        public:
            static thread_pool& instance()
            {
                static thread_pool pool;
                return pool;
            }

            void enqueue(std::function<void()> job)
            {
                std::lock_guard<std::mutex> lock(m_mutex);
                m_queue.push_back(std::move(job));
                if (m_idle == 0 && m_workers.size() < MaxWorkers)
                    add_worker_locked();
                m_cv.notify_one();
            }

        private:
            static constexpr size_t MaxWorkers = 32;

            thread_pool()
            {
                size_t count = std::thread::hardware_concurrency();
                if (!count)
                    count = 4;
                count = std::min<size_t>(std::max<size_t>(count, 2), 16);
                for (size_t i = 0; i < count; ++i)
                    add_worker_locked();
            }

            ~thread_pool()
            {
                {
                    std::lock_guard<std::mutex> lock(m_mutex);
                    m_stopping = true;
                }
                m_cv.notify_all();
                for (std::thread& worker : m_workers)
                {
                    if (worker.joinable())
                        worker.join();
                }
            }

            thread_pool(const thread_pool&) = delete;
            thread_pool& operator=(const thread_pool&) = delete;

            void add_worker_locked()
            {
                m_workers.emplace_back([this] { worker_loop(); });
            }

            void worker_loop()
            {
                for (;;)
                {
                    std::function<void()> job;
                    {
                        std::unique_lock<std::mutex> lock(m_mutex);
                        ++m_idle;
                        m_cv.wait(lock, [this] { return m_stopping || !m_queue.empty(); });
                        --m_idle;
                        if (m_stopping && m_queue.empty())
                            return;
                        job = std::move(m_queue.front());
                        m_queue.pop_front();
                    }
                    try
                    {
                        job();
                    }
                    catch (...)
                    {
                        // task_group wrappers record exceptions on their state.
                    }
                }
            }

            std::mutex m_mutex;
            std::condition_variable m_cv;
            std::deque<std::function<void()>> m_queue;
            std::vector<std::thread> m_workers;
            size_t m_idle = 0;
            bool m_stopping = false;
        };

        struct task_group_state
        {
            std::mutex mutex;
            std::condition_variable cv;
            size_t pending = 0;
            std::exception_ptr error;
        };

        struct task_group_registry
        {
            std::shared_ptr<task_group_state> get(const void* key)
            {
                std::lock_guard<std::mutex> lock(mutex);
                auto& state = states[key];
                if (!state)
                    state = std::make_shared<task_group_state>();
                return state;
            }

            void erase(const void* key)
            {
                std::lock_guard<std::mutex> lock(mutex);
                states.erase(key);
            }

            std::mutex mutex;
            std::unordered_map<const void*, std::shared_ptr<task_group_state>> states;
        };

        inline task_group_registry& registry()
        {
            static task_group_registry r;
            return r;
        }
    } // namespace detail

    class task_group
    {
    public:
        // The state lives in a registry keyed by this to keep the class layout
        // unchanged for all engine headers that embed or reference a task_group.
        task_group() = default;
        ~task_group()
        {
            try
            {
                wait();
            }
            catch (...)
            {
            }
            detail::registry().erase(this);
        }
        task_group(const task_group&) = delete;
        task_group& operator=(const task_group&) = delete;

        template <typename Function>
        void run(Function&& f)
        {
            auto state = detail::registry().get(this);
            {
                std::lock_guard<std::mutex> lock(state->mutex);
                ++state->pending;
            }

            using callable_type = typename std::decay<Function>::type;
            auto callable = std::make_shared<callable_type>(std::forward<Function>(f));
            detail::thread_pool::instance().enqueue(
                [state, callable]() mutable
                {
                    try
                    {
                        (*callable)();
                    }
                    catch (...)
                    {
                        std::lock_guard<std::mutex> lock(state->mutex);
                        if (!state->error)
                            state->error = std::current_exception();
                    }
                    bool notify = false;
                    {
                        std::lock_guard<std::mutex> lock(state->mutex);
                        --state->pending;
                        notify = state->pending == 0;
                    }
                    if (notify)
                        state->cv.notify_all();
                });
        }

        void wait()
        {
            auto state = detail::registry().get(this);
            std::exception_ptr error;
            {
                std::unique_lock<std::mutex> lock(state->mutex);
                state->cv.wait(lock, [&state] { return state->pending == 0; });
                error = state->error;
                state->error = nullptr;
            }
            if (error)
                std::rethrow_exception(error);
        }

        bool wait_for(long timeout_ms)
        {
            auto state = detail::registry().get(this);
            std::exception_ptr error;
            bool done = false;
            {
                std::unique_lock<std::mutex> lock(state->mutex);
                const auto timeout = std::chrono::milliseconds(timeout_ms < 0 ? 0 : timeout_ms);
                done = state->cv.wait_for(lock, timeout, [&state] { return state->pending == 0; });
                if (done)
                {
                    error = state->error;
                    state->error = nullptr;
                }
            }
            if (done && error)
                std::rethrow_exception(error);
            return done;
        }

        void cancel()
        {
        }
        bool is_canceling() const
        {
            return false;
        }
    };

    namespace detail
    {
        inline size_t parallel_worker_count(size_t count)
        {
            size_t hardware = std::thread::hardware_concurrency();
            if (!hardware)
                hardware = 1;
            return std::max<size_t>(1, std::min(count, hardware));
        }

        template <typename Body>
        inline void parallel_chunks(size_t count, Body&& body)
        {
            if (!count)
                return;
            const size_t workers = parallel_worker_count(count);
            if (workers <= 1)
            {
                for (size_t i = 0; i < count; ++i)
                    body(i);
                return;
            }

            task_group group;
            for (size_t worker = 1; worker < workers; ++worker)
            {
                const size_t begin = count * worker / workers;
                const size_t end = count * (worker + 1) / workers;
                if (begin < end)
                {
                    group.run([&body, begin, end]
                              {
                                  for (size_t i = begin; i < end; ++i)
                                      body(i);
                              });
                }
            }
            const size_t first_end = count / workers;
            for (size_t i = 0; i < first_end; ++i)
                body(i);
            group.wait();
        }
    } // namespace detail

    template <typename Iterator, typename Function>
    inline void parallel_for(Iterator begin, Iterator end, const Function& f)
    {
        if constexpr (std::is_integral<Iterator>::value)
        {
            if (end <= begin)
                return;
            const size_t count = static_cast<size_t>(end - begin);
            detail::parallel_chunks(count, [&f, begin](size_t i)
                                    {
                                        f(static_cast<Iterator>(begin + static_cast<Iterator>(i)));
                                    });
        }
        else
        {
            using category = typename std::iterator_traits<Iterator>::iterator_category;
            if constexpr (std::is_base_of<std::random_access_iterator_tag, category>::value)
            {
                if (end <= begin)
                    return;
                const size_t count = static_cast<size_t>(end - begin);
                detail::parallel_chunks(count, [&f, begin](size_t i)
                                        {
                                            f(*(begin + static_cast<typename std::iterator_traits<Iterator>::difference_type>(i)));
                                        });
            }
            else
            {
                for (Iterator it = begin; it != end; ++it)
                    f(*it);
            }
        }
    }

    template <typename Index, typename Function>
    inline void parallel_for(Index begin, Index end, Index step, const Function& f)
    {
        if (step <= 0 || end <= begin)
            return;
        const size_t count = static_cast<size_t>((end - begin + step - 1) / step);
        detail::parallel_chunks(count, [&f, begin, step](size_t i)
                                {
                                    f(static_cast<Index>(begin + static_cast<Index>(i) * step));
                                });
    }

    template <typename Iterator, typename Function>
    inline void parallel_for_each(Iterator begin, Iterator end, const Function& f)
    {
        using category = typename std::iterator_traits<Iterator>::iterator_category;
        if constexpr (std::is_base_of<std::random_access_iterator_tag, category>::value)
        {
            if (end <= begin)
                return;
            const size_t count = static_cast<size_t>(end - begin);
            detail::parallel_chunks(count, [&f, begin](size_t i)
                                    {
                                        f(*(begin + static_cast<typename std::iterator_traits<Iterator>::difference_type>(i)));
                                    });
        }
        else
        {
            for (Iterator it = begin; it != end; ++it)
                f(*it);
        }
    }

    template <typename Iterator>
    inline void parallel_sort(Iterator begin, Iterator end)
    {
        std::sort(begin, end);
    }

    template <typename Iterator, typename Predicate>
    inline void parallel_sort(Iterator begin, Iterator end, Predicate pred)
    {
        std::sort(begin, end, pred);
    }

    template <typename T, typename Alloc = std::allocator<T>>
    class concurrent_vector : public std::vector<T, Alloc>
    {
        using base = std::vector<T, Alloc>;

    public:
        using base::base;
        void grow_by(size_t n)
        {
            base::resize(base::size() + n);
        }
        void grow_to_at_least(size_t n)
        {
            if (base::size() < n)
                base::resize(n);
        }
        size_t push_back(const T& v)
        {
            base::push_back(v);
            return base::size() - 1;
        }
        size_t push_back(T&& v)
        {
            base::push_back(std::move(v));
            return base::size() - 1;
        }
    };

    template <typename K, typename V>
    class concurrent_unordered_map : public std::unordered_map<K, V>
    {
        using base = std::unordered_map<K, V>;

    public:
        using base::base;
        std::pair<typename base::iterator, bool> insert(const std::pair<K, V>& p)
        {
            std::lock_guard<std::mutex> g(mtx);
            return base::insert(p);
        }
        V& operator[](const K& k)
        {
            std::lock_guard<std::mutex> g(mtx);
            return base::operator[](k);
        }

    private:
        std::mutex mtx;
    };
}

#endif
