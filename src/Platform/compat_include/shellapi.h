#pragma once
#ifndef _WIN32
#include "../xr_win32_compat.h"
#ifndef SW_SHOW
#define SW_SHOW 5
#endif
inline HINSTANCE ShellExecuteA(HWND, LPCSTR, LPCSTR, LPCSTR, LPCSTR, INT)
{
    return NULL;
}
inline HINSTANCE ShellExecuteW(HWND, LPCWSTR, LPCWSTR, LPCWSTR, LPCWSTR, INT)
{
    return NULL;
}
#define ShellExecute ShellExecuteA
#else
#include <shellapi.h>
#endif
