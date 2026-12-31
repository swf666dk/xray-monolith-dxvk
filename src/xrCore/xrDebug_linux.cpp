// Linux/POSIX implementation of the xrDebug interface.
// The Windows version (xrDebugNew.cpp) relies on SEH, dbghelp minidumps, BugTrap
// and Win32 dialogs. This implementation keeps the same behaviour for the
// non-interactive path: report to log/stderr and abort on fatal errors.
#ifndef _WIN32

#include "stdafx.h"
#pragma hdrstop

#include "xrDebug.h"
#include "os_clipboard.h"

#include <execinfo.h>
#include <signal.h>
#include <unistd.h>
#include <cstdlib>

#include "../build_config_defines.h"

extern bool shared_str_initialized;

XRCORE_API xrDebug Debug;
bool ignore_verify = true;
typedef void (*full_memory_stats_callback_type)(bool);
XRCORE_API full_memory_stats_callback_type g_full_memory_stats_callback = 0;
XRCORE_API string_path g_bug_report_file = {};

static bool error_after_dialog = false;
static bool bException = false;

namespace crash_saving
{
    void (*save_impl)() = nullptr;
    BOOL enabled = TRUE;

    void save()
    {
        if (enabled && save_impl != nullptr)
            (*save_impl)();
    }
}

void debug_on_thread_spawn()
{
}

void LogStackTrace(LPCSTR header)
{
    if (header && *header)
        Msg("%s", header);

    void* frames[64];
    int num = backtrace(frames, 64);
    char** symbols = backtrace_symbols(frames, num);
    if (symbols)
    {
        for (int i = 0; i < num; ++i)
            Msg("  %s", symbols[i]);
        free(symbols);
    }
}

void xrDebug::gather_info(const char* expression, const char* description, const char* argument0,
                          const char* argument1, const char* file, int line, const char* function,
                          LPSTR assertion_info, u32 const assertion_info_size)
{
    if (!expression)
        expression = "<no expression>";
    if (!description)
        description = "<no description>";
    if (!file)
        file = "<unknown>";
    if (!function)
        function = "<unknown>";

    LPSTR buffer = assertion_info;
    int size = (int)assertion_info_size;
    int used = snprintf(buffer, size,
                        "\nFATAL ERROR\n\n"
                        "[error]Expression  : %s\n"
                        "[error]Function    : %s\n"
                        "[error]File        : %s\n"
                        "[error]Line        : %d\n"
                        "[error]Description : %s\n",
                        expression, function, file, line, description);
    if (used < 0)
        used = 0;
    if (used >= size)
        used = size - 1;
    if (argument0)
    {
        int r = snprintf(buffer + used, size - used, "[error]Arguments     : %s\n", argument0);
        if (r > 0)
            used += r;
    }
    if (argument1 && used < size - 1)
    {
        snprintf(buffer + used, size - used, "[error]                %s\n", argument1);
    }
    (void)error_after_dialog;
    (void)bException;
}

void xrDebug::do_exit(const std::string& message)
{
    xrLogger::FlushLog();
    fprintf(stderr, "[FATAL] %s\n", message.c_str());
    fflush(stderr);
    exit(1);
}

void xrDebug::backend(const char* expression, const char* description, const char* argument0,
                      const char* argument1, const char* file, int line, const char* function,
                      bool& ignore_always)
{
    static xrCriticalSection CS;

    CS.Enter();
    error_after_dialog = true;

    string4096 assertion_info;
    gather_info(expression, description, argument0, argument1, file, line, function,
                assertion_info, sizeof(assertion_info));

    if (handler)
        handler();
    if (get_on_dialog())
        get_on_dialog()(true);

    xrLogger::FlushLog();
    fprintf(stderr, "%s", assertion_info);
    fflush(stderr);

    if (get_on_dialog())
        get_on_dialog()(false);

    CS.Leave();
    (void)ignore_always;

    // No interactive dialog on Linux: terminate the process.
    abort();
}

LPCSTR xrDebug::error2string(long code)
{
    static string1024 desc_storage;
    snprintf(desc_storage, sizeof(desc_storage), "HRESULT/error code 0x%lX (%ld): %s",
             (unsigned long)code, code, strerror((int)code));
    return desc_storage;
}

void xrDebug::error(long hr, const char* expr, const char* file, int line, const char* function, bool& ignore_always)
{
    backend(expr, error2string(hr), 0, 0, file, line, function, ignore_always);
}

void xrDebug::error(long hr, const char* expr, const char* e2, const char* file, int line, const char* function,
                    bool& ignore_always)
{
    backend(expr, error2string(hr), e2, 0, file, line, function, ignore_always);
}

void xrDebug::fail(const char* e1, const char* file, int line, const char* function, bool& ignore_always)
{
    backend(e1, "assertion failed", 0, 0, file, line, function, ignore_always);
}

void xrDebug::fail(const char* e1, const std::string& e2, const char* file, int line, const char* function,
                   bool& ignore_always)
{
    backend(e1, e2.c_str(), 0, 0, file, line, function, ignore_always);
}

void xrDebug::fail(const char* e1, const char* e2, const char* file, int line, const char* function,
                   bool& ignore_always)
{
    backend(e1, e2, 0, 0, file, line, function, ignore_always);
}

void xrDebug::fail(const char* e1, const char* e2, const char* e3, const char* file, int line, const char* function,
                   bool& ignore_always)
{
    backend(e1, e2, e3, 0, file, line, function, ignore_always);
}

void xrDebug::fail(const char* e1, const char* e2, const char* e3, const char* e4, const char* file, int line,
                   const char* function, bool& ignore_always)
{
    backend(e1, e2, e3, e4, file, line, function, ignore_always);
}

void xrDebug::soft_fail(LPCSTR e1, LPCSTR file, int line, LPCSTR function)
{
    Msg("! VERIFY failed: %s\n! File: %s\n! line: %d\n! function: %s", e1, file, line, function);
}

void xrDebug::soft_fail(LPCSTR e1, const std::string& e2, LPCSTR file, int line, LPCSTR function)
{
    Msg("! VERIFY failed: %s (%s)\n! File: %s\n! line: %d\n! function: %s", e1, e2.c_str(), file, line, function);
}

void xrDebug::soft_fail(LPCSTR e1, LPCSTR e2, LPCSTR file, int line, LPCSTR function)
{
    Msg("! VERIFY failed: %s (%s)\n! File: %s\n! line: %d\n! function: %s", e1, e2, file, line, function);
}

void xrDebug::soft_fail(LPCSTR e1, LPCSTR e2, LPCSTR e3, LPCSTR file, int line, LPCSTR function)
{
    Msg("! VERIFY failed: %s (%s, %s)\n! File: %s\n! line: %d\n! function: %s", e1, e2, e3, file, line, function);
}

void xrDebug::soft_fail(LPCSTR e1, LPCSTR e2, LPCSTR e3, LPCSTR e4, LPCSTR file, int line, LPCSTR function)
{
    Msg("! VERIFY failed: %s (%s, %s, %s)\n! File: %s\n! line: %d\n! function: %s", e1, e2, e3, e4, file, line, function);
}

void xrDebug::soft_fail(LPCSTR e1, LPCSTR e2, LPCSTR e3, LPCSTR e4, LPCSTR e5, LPCSTR file, int line, LPCSTR function)
{
    Msg("! VERIFY failed: %s (%s, %s, %s, %s)\n! File: %s\n! line: %d\n! function: %s", e1, e2, e3, e4, e5, file, line, function);
}

void __cdecl xrDebug::fatal(const char* file, int line, const char* function, const char* F, ...)
{
    string4096 str;
    va_list args;
    va_start(args, F);
    vsnprintf(str, sizeof(str), F, args);
    va_end(args);

    static bool ignore_always = false;
    backend(str, "fatal error", 0, 0, file, line, function, ignore_always);
}

void xrDebug::_initialize(const bool& dedicated)
{
    handler = nullptr;
    m_on_dialog = nullptr;
    (void)dedicated;
    signal(SIGPIPE, SIG_IGN);
}

void xrDebug::_destroy()
{
}

// Some engine code references this helper from the Windows implementation.
void xrDebug_fatal_noop()
{
}

#endif // !_WIN32
