#pragma once
// Stub of the Discord Game SDK header for Linux (presence integration is disabled).
#include <cstdint>
#include <string>
#include <functional>

namespace discord
{
    enum class LogLevel
    {
        Error = 1
    };
    enum class Result
    {
        Ok = 0,
        InternalError = 1
    };
    enum class ActivityType
    {
        Playing = 0
    };

    class ActivityAssets
    {
    public:
        void SetLargeImage(const char*)
        {
        }
        void SetLargeText(const char*)
        {
        }
        void SetSmallImage(const char*)
        {
        }
        void SetSmallText(const char*)
        {
        }
    };
    class ActivityTimestamps
    {
    public:
        void SetStart(int64_t)
        {
        }
        void SetEnd(int64_t)
        {
        }
    };
    class Activity
    {
    public:
        void SetType(ActivityType)
        {
        }
        void SetDetails(const char*)
        {
        }
        void SetState(const char*)
        {
        }
        ActivityAssets& GetAssets()
        {
            return assets;
        }
        ActivityTimestamps& GetTimestamps()
        {
            return timestamps;
        }

    private:
        ActivityAssets assets;
        ActivityTimestamps timestamps;
    };
    class ActivityManager
    {
    public:
        template <typename Cb>
        void UpdateActivity(const Activity&, Cb)
        {
        }
        template <typename Cb>
        void ClearActivity(Cb)
        {
        }
    };
    class Core
    {
    private:
        ActivityManager m_manager;

    public:
        static Result Create(uint64_t, int, Core** out)
        {
            static Core instance;
            if (out)
                *out = &instance;
            return Result::Ok;
        }
        template <typename Cb>
        void SetLogHook(LogLevel, Cb)
        {
        }
        void RunCallbacks()
        {
        }
        ActivityManager& ActivityManager()
        {
            return m_manager;
        }
    };
}

#define DiscordCreateFlags_NoRequireDiscord 1
