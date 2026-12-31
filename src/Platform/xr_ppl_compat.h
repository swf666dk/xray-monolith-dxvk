// Minimal non-Windows replacement for the Microsoft PPL / concurrency runtime subset
// used by X-Ray Monolith.
#pragma once
#ifndef _WIN32

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <vector>
#include <type_traits>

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

    class task_group
    {
    public:
        task_group() = default;
        task_group(const task_group&) = delete;
        task_group& operator=(const task_group&) = delete;

        template <typename Function>
        void run(const Function& f)
        {
            f();
        }
        template <typename Function>
        void run(Function&& f)
        {
            f();
        }
        void wait()
        {
        }
        bool wait_for(long)
        {
            return true;
        }
        void cancel()
        {
        }
        bool is_canceling() const
        {
            return false;
        }
    };

    template <typename Iterator, typename Function>
    inline void parallel_for(Iterator begin, Iterator end, const Function& f)
    {
        if constexpr (std::is_integral<Iterator>::value)
        {
            for (Iterator it = begin; it < end; ++it)
                f(it);
        }
        else
        {
            for (Iterator it = begin; it != end; ++it)
                f(*it);
        }
    }

    template <typename Index, typename Function>
    inline void parallel_for(Index begin, Index end, Index step, const Function& f)
    {
        for (Index i = begin; i < end; i += step)
            f(i);
    }

    template <typename Iterator, typename Function>
    inline void parallel_for_each(Iterator begin, Iterator end, const Function& f)
    {
        for (Iterator it = begin; it != end; ++it)
            f(*it);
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
