// Linux/POSIX compatibility layer for the Win32 API subset used by X-Ray Monolith.
// Included instead of <windows.h> when building on non-Windows platforms.
#pragma once
#ifndef _WIN32

#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <errno.h>
#include <ctype.h>
#include <math.h>
#include <malloc.h>
#include <limits.h>
#include <pthread.h>
#include <intrin.h>
#include <algorithm>
#include <cmath>
#include <new>
#include <utility>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

// ---------------------------------------------------------------------------
// Compiler / calling convention keywords used by MSVC sources
// ---------------------------------------------------------------------------
#ifndef __stdcall
#define __stdcall
#endif
#ifndef __cdecl
#define __cdecl
#endif
#ifndef __fastcall
#define __fastcall
#endif
#ifndef __thiscall
#define __thiscall
#endif
#ifndef _stdcall
#define _stdcall
#endif
#ifndef _cdecl
#define _cdecl
#endif
#ifndef _fastcall
#define _fastcall
#endif
#ifndef _pascal
#define _pascal
#endif
#ifndef WINAPI
#define WINAPI
#endif
#ifndef APIENTRY
#define APIENTRY
#endif
#ifndef CALLBACK
#define CALLBACK
#endif
#ifndef PASCAL
#define PASCAL
#endif
#ifndef FAR
#define FAR
#endif
#ifndef NEAR
#define NEAR
#endif

// __int64 family
#define __int8 char
#define __int16 short
#define __int32 int
#define __int64 long long

// MSVC types / macros (Win32 on x64 is LLP64: long is 32 bits)
typedef int BOOL;
typedef int WINBOOL;
typedef unsigned char boolean;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef uint32_t DWORD;
typedef uint32_t UINT;
typedef int INT;
typedef uint32_t UINT32;
typedef int32_t INT32;
typedef uint16_t UINT16;
typedef int16_t INT16;
typedef uint8_t UINT8;
typedef int8_t INT8;
typedef int32_t LONG;
typedef uint32_t ULONG;
typedef int64_t LONGLONG;
typedef uint64_t ULONGLONG;
typedef uint64_t UINT64;
typedef int64_t INT64;
typedef uint32_t UINT32;
typedef int32_t INT32;
typedef uint64_t DWORDLONG;
typedef void* (*FARPROC)(void);
typedef uint64_t* PDWORD_PTR;
typedef int16_t SHORT;
typedef uint16_t USHORT;
typedef char CHAR;
typedef wchar_t WCHAR;
typedef float FLOAT;
typedef double DOUBLE;
typedef intptr_t LPARAM;
typedef uintptr_t WPARAM;
typedef intptr_t LRESULT;
typedef intptr_t LONG_PTR;
typedef uintptr_t ULONG_PTR;
typedef uintptr_t DWORD_PTR;
typedef uintptr_t UINT_PTR;
typedef intptr_t INT_PTR;
typedef size_t SIZE_T;
typedef ssize_t SSIZE_T;
typedef int errno_t;

typedef void* HANDLE;
typedef void* HMODULE;
typedef void* HINSTANCE;
typedef void* HWND;
typedef void* HDC;
typedef void* HGLRC;
typedef void* HMENU;
typedef void* HICON;
typedef void* HIC;
typedef DWORD FOURCC;
typedef struct tagAVIINDEXENTRY
{
    DWORD ckid;
    DWORD dwFlags;
    DWORD dwChunkOffset;
    DWORD dwChunkLength;
} AVIINDEXENTRY, *PAVIINDEXENTRY, *LPAVIINDEXENTRY;
#ifndef AVIIF_KEYFRAME
#define AVIIF_KEYFRAME 0x00000010L
#endif
#ifndef ICERR_OK
#define ICERR_OK 0
#define ICDECOMPRESS_NOTKEYFRAME 0x1
#define ICDECOMPRESS_NULLFRAME 0x2
#endif
typedef void* HCURSOR;
typedef void* HBRUSH;
typedef void* HBITMAP;
typedef void* HGDIOBJ;
typedef void* HFONT;
typedef void* HGLOBAL;
typedef void* HLOCAL;
typedef void* HRSRC;
typedef void* HRGN;
typedef void* HKEY;
typedef void* HCRYPTPROV;
typedef void VOID;
template <class T>
struct xr_allocator_t
{
    void construct(T* p)
    {
        new (p) T();
    }
    template <class... Args>
    void construct(T* p, Args&&... args)
    {
        new (p) T(std::forward<Args>(args)...);
    }
    void destroy(T* p)
    {
        p->~T();
    }
};
#ifndef _MM_ALIGN16
#define _MM_ALIGN16 alignas(16)
#endif
typedef void* LPVOID;
typedef const void* LPCVOID;
typedef char* LPSTR;
typedef const char* LPCSTR;
typedef wchar_t* LPWSTR;
typedef const wchar_t* LPCWSTR;
typedef char* LPTSTR;
typedef const char* LPCTSTR;
typedef wchar_t WCHAR;
typedef char TCHAR;
typedef char* PSTR;
typedef const char* PCSTR;
typedef unsigned char* PUCHAR;
typedef unsigned short* PUINT;
typedef DWORD* PDWORD;
typedef DWORD* LPDWORD;
typedef LONG* PLONG;
typedef LONG* LPLONG;
typedef BOOL* PBOOL;
typedef HANDLE* PHANDLE;
typedef HANDLE* LPHANDLE;
typedef void* PVOID;
typedef char* LPCH;
typedef unsigned char* LPBYTE;
typedef const unsigned char* LPCBYTE;
typedef unsigned char BYTE;
typedef BYTE* PBYTE;
typedef const char* LPCCH;
typedef uint32_t* PUINT32;
typedef const char* LPCWSTR_;
typedef wchar_t* LPWSTR_;
typedef WORD* PWORD;
typedef WORD* LPWORD;
typedef BYTE* LPBYTE;
typedef UINT* LPUINT;
typedef INT* LPINT;
typedef BYTE* PBYTE;
typedef LPARAM* PLPARAM;

#ifndef TRUE
#define TRUE 1
#endif
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#ifndef FALSE
#define FALSE 0
#endif
#ifndef NULL
#define NULL 0
#endif

#ifndef _MAX_PATH
#define _MAX_PATH 260
#endif
#ifndef MAX_PATH
#define MAX_PATH 260
#endif
#ifndef MAX_PATH
#define MAX_PATH 260
#endif

#ifndef UNUSED
#define UNUSED(x) (void)(x)
#endif

// Intrinsics / helpers
#ifndef __forceinline
#define __forceinline __attribute__((always_inline)) inline
#endif
#ifndef __noinline
#define __noinline __attribute__((noinline))
#endif
#ifndef __declspec
#define __declspec(x)
#endif
#ifndef interface
#define interface struct
#endif
#ifndef __interface
#define __interface struct
#endif
#ifndef __assume
#define __assume(x) ((void)0)
#endif
#define _declspec(x) __declspec(x)
#define __min(a, b) (((a) < (b)) ? (a) : (b))
#define __max(a, b) (((a) > (b)) ? (a) : (b))
#ifndef __pragma
#define __pragma(x)
#endif
#ifndef __cdecl
#define __cdecl
#endif

#define _alloca __builtin_alloca
#define _byteswap_ulong __builtin_bswap32
#define _byteswap_uint64 __builtin_bswap64
#define _rotl(v, s) (((unsigned)(v) << (s)) | ((unsigned)(v) >> (32 - (s))))
#define _rotr(v, s) (((unsigned)(v) >> (s)) | ((unsigned)(v) << (32 - (s))))

#define MAKEINTRESOURCEA(i) ((LPSTR)((ULONG_PTR)((WORD)(i))))
#define LOWORD(l) ((WORD)(((DWORD_PTR)(l)) & 0xffff))
#define HIWORD(l) ((WORD)((((DWORD_PTR)(l)) >> 16) & 0xffff))
#define LOBYTE(w) ((BYTE)(((DWORD_PTR)(w)) & 0xff))
#define HIBYTE(w) ((BYTE)((((DWORD_PTR)(w)) >> 8) & 0xff))
#define MAKELONG(a, b) ((LONG)(((WORD)(((DWORD_PTR)(a)) & 0xffff)) | ((DWORD)((WORD)(((DWORD_PTR)(b)) & 0xffff))) << 16))
#define MAKEWORD(a, b) ((WORD)(((BYTE)(((DWORD_PTR)(a)) & 0xff)) | ((WORD)((BYTE)(((DWORD_PTR)(b)) & 0xff))) << 8))

#define UNREFERENCED_PARAMETER(P) (void)(P)
#define UNUSED_PARAMETER(P) (void)(P)

// ---------------------------------------------------------------------------
// Win32 constants
// ---------------------------------------------------------------------------
#define INVALID_HANDLE_VALUE ((HANDLE)(intptr_t)-1)
#define INVALID_FILE_SIZE ((DWORD)0xFFFFFFFF)
#define INVALID_FILE_ATTRIBUTES ((DWORD) - 1)
#define INVALID_SET_FILE_POINTER ((DWORD) - 1)

#define GENERIC_READ 0x80000000
#define GENERIC_WRITE 0x40000000
#define GENERIC_EXECUTE 0x20000000
#define GENERIC_ALL 0x10000000
#define FILE_SHARE_READ 0x00000001
#define FILE_SHARE_WRITE 0x00000002
#define FILE_SHARE_DELETE 0x00000004
#define CREATE_NEW 1
#define CREATE_ALWAYS 2
#define OPEN_EXISTING 3
#define OPEN_ALWAYS 4
#define TRUNCATE_EXISTING 5
#define FILE_BEGIN 0
#define FILE_CURRENT 1
#define FILE_END 2
#define FILE_ATTRIBUTE_READONLY 0x00000001
#define FILE_ATTRIBUTE_HIDDEN 0x00000002
#define FILE_ATTRIBUTE_SYSTEM 0x00000004
#define FILE_ATTRIBUTE_DIRECTORY 0x00000010
#define FILE_ATTRIBUTE_ARCHIVE 0x00000020
#define FILE_ATTRIBUTE_NORMAL 0x00000080
#define FILE_ATTRIBUTE_TEMPORARY 0x00000100
#define FILE_ATTRIBUTE_REPARSE_POINT 0x00000400
#define FILE_FLAG_WRITE_THROUGH 0x80000000
#define FILE_FLAG_OVERLAPPED 0x40000000
#define FILE_FLAG_NO_BUFFERING 0x20000000
#define FILE_FLAG_SEQUENTIAL_SCAN 0x08000000
#define FILE_FLAG_RANDOM_ACCESS 0x10000000
#define FILE_FLAG_DELETE_ON_CLOSE 0x04000000
#define FILE_FLAG_BACKUP_SEMANTICS 0x02000000
#define FILE_MAP_COPY 0x0001
#define FILE_MAP_WRITE 0x0002
#define FILE_MAP_READ 0x0004
#define FILE_MAP_ALL_ACCESS 0x000F001F
#define CF_TEXT 1
#define CF_UNICODETEXT 13
#define GMEM_FIXED 0x0000
#define GMEM_MOVEABLE 0x0002
#define GMEM_ZEROINIT 0x0040
#define GHND (GMEM_MOVEABLE | GMEM_ZEROINIT)
#define MOVEFILE_REPLACE_EXISTING 0x1
#define MOVEFILE_COPY_ALLOWED 0x2
#define COPY_FILE_FAIL_IF_EXISTS 0x1

#define INFINITE 0xFFFFFFFF
#define WAIT_OBJECT_0 0x00000000
#define WAIT_ABANDONED 0x00000080
#define WAIT_TIMEOUT 0x00000102
#define WAIT_FAILED 0xFFFFFFFF
#define WAIT_IO_COMPLETION 0x000000C0

#define ERROR_SUCCESS 0
#define ERROR_FILE_NOT_FOUND 2
#define ERROR_PATH_NOT_FOUND 3
#define ERROR_ACCESS_DENIED 5
#define ERROR_SHARING_VIOLATION 32
#define ERROR_INVALID_HANDLE 6
#define ERROR_NOT_ENOUGH_MEMORY 8
#define ERROR_INVALID_PARAMETER 87
#define ERROR_INSUFFICIENT_BUFFER 122
#define ERROR_ALREADY_EXISTS 183
#define ERROR_MORE_DATA 234
#define ERROR_NO_MORE_FILES 18

#define MB_OK 0x00000000
#define MB_OKCANCEL 0x00000001
#define MB_YESNO 0x00000004
#define MB_YESNOCANCEL 0x00000003
#define MB_ICONERROR 0x00000010
#define MB_ICONWARNING 0x00000030
#define MB_ICONINFORMATION 0x00000040
#define IDOK 1
#define IDCANCEL 2
#define IDYES 6
#define IDNO 7

#define CP_ACP 0
#define CP_OEMCP 1
#define CP_UTF8 65001
#define CP_UTF16 1200

#define MAX_COMPUTERNAME_LENGTH 15
#define MAX_PATH_BUFFER 260

// GDI / GUI basics
typedef struct _XR_GUID
{
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t Data4[8];
} GUID;
typedef GUID IID;
typedef GUID CLSID;
typedef GUID UUID;
typedef const GUID& REFIID;
typedef const GUID& REFGUID;
typedef const GUID& REFCLSID;
typedef const GUID* LPCGUID;
#ifndef D3D_SHADER_REQUIRES_64_UAVS
#define D3D_SHADER_REQUIRES_64_UAVS 8
#endif

// COM/UUID helpers for Direct3D headers (WIDL-generated d3d11.h/dxgi.h).
#ifndef COM_NO_WINDOWS_H
#define COM_NO_WINDOWS_H
#endif
#ifndef DECLSPEC_NOVTABLE
#define DECLSPEC_NOVTABLE
#endif
#ifndef DECLSPEC_UUID
#define DECLSPEC_UUID(x)
#endif
#ifndef DECLSPEC_SELECTANY
#define DECLSPEC_SELECTANY
#endif
#ifndef MIDL_INTERFACE
#define MIDL_INTERFACE(x) struct
#endif
#ifndef STDMETHODCALLTYPE
#define STDMETHODCALLTYPE
#endif
#ifndef STDMETHOD
#define STDMETHOD(method) virtual HRESULT STDMETHODCALLTYPE method
#endif
#ifndef STDMETHOD_
#define STDMETHOD_(type, method) virtual type STDMETHODCALLTYPE method
#endif
#ifndef PURE
#define PURE = 0
#endif
#ifndef THIS
#define THIS
#endif
#ifndef THIS_
#define THIS_
#endif
#ifndef DECLARE_INTERFACE
#define DECLARE_INTERFACE(iface) interface iface
#endif
#ifndef DECLARE_INTERFACE_
#define DECLARE_INTERFACE_(iface, base) interface iface : public base
#endif
#ifndef BEGIN_INTERFACE
#define BEGIN_INTERFACE
#endif
#ifndef END_INTERFACE
#define END_INTERFACE
#endif
#ifdef __cplusplus
template <typename T>
constexpr GUID __uuidof_helper();
#ifndef __uuidof
#define __uuidof(T) __uuidof_helper<T>()
#endif
#ifndef DECLARE_UUIDOF_HELPER
#define DECLARE_UUIDOF_HELPER(type, a, b, c, d, e, f, g, h, i, j, k) \
    extern "C++"                                                     \
    {                                                                \
        template <>                                                  \
        constexpr GUID __uuidof_helper<type>()                       \
        {                                                            \
            return GUID{a, b, c, {d, e, f, g, h, i, j, k}};          \
        }                                                            \
    }                                                                \
    extern "C++"                                                     \
    {                                                                \
        template <>                                                  \
        constexpr GUID __uuidof_helper<type*>()                      \
        {                                                            \
            return __uuidof_helper<type>();                          \
        }                                                            \
    }                                                                \
    extern "C++"                                                     \
    {                                                                \
        template <>                                                  \
        constexpr GUID __uuidof_helper<const type*>()                \
        {                                                            \
            return __uuidof_helper<type>();                          \
        }                                                            \
    }                                                                \
    extern "C++"                                                     \
    {                                                                \
        template <>                                                  \
        constexpr GUID __uuidof_helper<type&>()                      \
        {                                                            \
            return __uuidof_helper<type>();                          \
        }                                                            \
    }                                                                \
    extern "C++"                                                     \
    {                                                                \
        template <>                                                  \
        constexpr GUID __uuidof_helper<const type&>()                \
        {                                                            \
            return __uuidof_helper<type>();                          \
        }                                                            \
    }
#endif
#ifndef __CRT_UUID_DECL
#define __CRT_UUID_DECL(type, a, b, c, d, e, f, g, h, i, j, k) DECLARE_UUIDOF_HELPER(type, a, b, c, d, e, f, g, h, i, j, k)
#endif
#ifndef DEFINE_GUID
#define DEFINE_GUID(iid, a, b, c, d, e, f, g, h, i, j, k) \
    static constexpr GUID iid = {a, b, c, {d, e, f, g, h, i, j, k}};
#endif
inline bool operator==(const GUID& a, const GUID& b)
{
    return memcmp(&a, &b, sizeof(GUID)) == 0;
}
inline bool operator!=(const GUID& a, const GUID& b)
{
    return memcmp(&a, &b, sizeof(GUID)) != 0;
}
#else
#define DEFINE_GUID(iid, a, b, c, d, e, f, g, h, i, j, k) \
    static const GUID iid = {a, b, c, {d, e, f, g, h, i, j, k}};
#endif

typedef enum _HEAP_INFORMATION_CLASS
{
    HeapCompatibilityInformation = 0,
    ProcessHeapInformation = 1
} HEAP_INFORMATION_CLASS;

typedef struct IDirectPlay8Address IDirectPlay8Address;
typedef struct IDirectPlay8Client IDirectPlay8Client;
typedef struct IDirectPlay8Server IDirectPlay8Server;
typedef struct IDirectPlay8Peer IDirectPlay8Peer;
typedef IDirectPlay8Address* LPDIRECTPLAY8Address;
typedef IDirectPlay8Client* LPDIRECTPLAY8Client;
typedef IDirectPlay8Server* LPDIRECTPLAY8Server;
typedef struct _DPN_APPLICATION_DESC
{
    DWORD dwSize;
} DPN_APPLICATION_DESC, *PDPN_APPLICATION_DESC, *LPPDPN_APPLICATION_DESC;
typedef struct _DPN_CONNECTION_INFO
{
    DWORD dwSize;
    DWORD dwRoundTripLatencyMS;
    DWORD dwThroughputBPS;
    DWORD dwPeakThroughputBPS;
    DWORD dwBytesSentGuaranteed;
    DWORD dwBytesReceivedGuaranteed;
    DWORD dwBytesSentNonGuaranteed;
    DWORD dwBytesReceivedNonGuaranteed;
    DWORD dwPacketsSentGuaranteed;
    DWORD dwPacketsReceivedGuaranteed;
    DWORD dwPacketsSentNonGuaranteed;
    DWORD dwPacketsReceivedNonGuaranteed;
    DWORD dwPacketsDropped;
    DWORD dwPacketsRetried;
} DPN_CONNECTION_INFO;

#define DPNSEND_GUARANTEED 0x0001
#define DPNSEND_NOCOMPLETE 0x0002
#define DPNSEND_NONSEQUENTIAL 0x0008
#define DPNSEND_NO_NAGLE 0x0010
#define DPNSEND_PRIORITY_HIGH 0x0100
#define DPNSEND_PRIORITY_LOW 0x0080

typedef struct tagRECT
{
    LONG left;
    LONG top;
    LONG right;
    LONG bottom;
} RECT, *LPRECT, *LPCRECT;
typedef struct tagPOINT
{
    LONG x;
    LONG y;
} POINT, *LPPOINT, *LPCPOINT;
typedef struct tagSIZE
{
    LONG cx;
    LONG cy;
} SIZE, *LPSIZE;
typedef struct tagRECTF
{
    float left;
    float top;
    float right;
    float bottom;
} RECTF;
typedef struct tagPALETTEENTRY
{
    BYTE peRed;
    BYTE peGreen;
    BYTE peBlue;
    BYTE peFlags;
} PALETTEENTRY, *PPALETTEENTRY, *LPPALETTEENTRY;
typedef struct tagRGNDATAHEADER
{
    DWORD dwSize;
    DWORD iType;
    DWORD nCount;
    DWORD nRgnSize;
    RECT rcBound;
} RGNDATAHEADER;
typedef struct tagRGNDATA
{
    RGNDATAHEADER rdh;
    char Buffer[1];
} RGNDATA, *PRGNDATA, *NPRGNDATA, *LPRGNDATA;
typedef struct _LUID
{
    DWORD LowPart;
    LONG HighPart;
} LUID, *PLUID;
#ifndef DUMMYUNIONNAME
#define DUMMYUNIONNAME
#define DUMMYSTRUCTNAME
#define DUMMYUNIONNAME1
#define DUMMYUNIONNAME2
#define DUMMYUNIONNAME3
#define DUMMYUNIONNAME4
#define DUMMYUNIONNAME5
#define DUMMYUNIONNAME6
#define DUMMYUNIONNAME7
#define DUMMYUNIONNAME8
#define DUMMYUNIONNAME9
#endif
#ifndef __C89_NAMELESS
#define __C89_NAMELESS
#define __C89_NAMELESSSTRUCTNAME
#define __C89_NAMELESSUNIONNAME
#define __C89_NAMELESSUNIONNAME1
#define __C89_NAMELESSUNIONNAME2
#define __C89_NAMELESSUNIONNAME3
#define __C89_NAMELESSUNIONNAME4
#define __C89_NAMELESSUNIONNAME5
#define __C89_NAMELESSUNIONNAME6
#define __C89_NAMELESSUNIONNAME7
#define __C89_NAMELESSUNIONNAME8
#define __C89_NAMELESSUNIONNAME9
#endif
#ifndef __MSABI_LONG
#define __MSABI_LONG(x) x
#endif
typedef void* HMONITOR;
typedef void* HIMC;
typedef void* HDC;
typedef void* HBITMAP;
typedef void* HBRUSH;
typedef void* HICON;
typedef void* HCURSOR;
#define RGB(r, g, b) ((DWORD)(((BYTE)(((DWORD)(r)) & 0xFF)) | ((WORD)(((DWORD)(g)) & 0xFF) << 8) | (((DWORD)((DWORD)(b)) & 0xFF) << 16)))
#define GetRValue(rgb) ((BYTE)(rgb))
#define GetGValue(rgb) ((BYTE)(((WORD)(rgb)) >> 8))
#define GetBValue(rgb) ((BYTE)((rgb) >> 16))
#ifndef HRESULT
typedef int32_t HRESULT;
#endif
#define SUCCEEDED(hr) (((HRESULT)(hr)) >= 0)
#define FAILED(hr) (((HRESULT)(hr)) < 0)
#define S_OK ((HRESULT)0)
#define E_FAIL ((HRESULT)0x80004005)
#define S_FALSE ((HRESULT)1)
#define E_INVALIDARG ((HRESULT)0x80070057)
#define E_OUTOFMEMORY ((HRESULT)0x8007000E)
#define E_NOINTERFACE ((HRESULT)0x80004002)
#define E_NOTIMPL ((HRESULT)0x80004001)
#define E_POINTER ((HRESULT)0x80004003)
#define E_ABORT ((HRESULT)0x80004004)
#define E_UNEXPECTED ((HRESULT)0x8000FFFF)
#define UNUSED_ALWAYS(x) (void)(x)
#define MAXDWORD 0xFFFFFFFFu
#ifndef ARRAYSIZE
#define ARRAYSIZE(a) (sizeof(a) / sizeof((a)[0]))
#endif
#ifndef MAKE_HRESULT
#define MAKE_HRESULT(sev, fac, code) ((HRESULT)(((uint32_t)(sev) << 31) | ((uint32_t)(fac) << 16) | (uint32_t)(code)))
#endif
#ifndef DXGI_ERROR_NOT_FOUND
#define DXGI_ERROR_NOT_FOUND ((HRESULT)0x887A0002)
#endif
#ifndef DXGI_ERROR_DEVICE_REMOVED
#define DXGI_ERROR_DEVICE_REMOVED ((HRESULT)0x887A0005)
#define DXGI_ERROR_DEVICE_HUNG ((HRESULT)0x887A0006)
#define DXGI_ERROR_DEVICE_RESET ((HRESULT)0x887A0007)
#define DXGI_ERROR_WAS_STILL_DRAWING ((HRESULT)0x887A000A)
#endif
#ifndef SW_SHOWNORMAL
#define SW_SHOWNORMAL 1
#define SW_SHOW 5
#define SW_RESTORE 9
#define SW_MINIMIZE 6
#define SW_MAXIMIZE 3
#define SWP_NOSIZE 0x0001
#define SWP_NOMOVE 0x0002
#define SWP_NOZORDER 0x0004
#define SWP_NOACTIVATE 0x0010
#define SWP_FRAMECHANGED 0x0020
#define SWP_SHOWWINDOW 0x0040
#define SWP_NOCOPYBITS 0x0100
#define SWP_DRAWFRAME 0x0020
#endif

// CPUID feature flags (subset used by CPU::Detect)
#define PF_FLOATING_POINT_PRECISION_ERRATA 0
#define PF_FLOATING_POINT_EMULATED 1
#define PF_COMPARE_EXCHANGE_DOUBLE 2
#define PF_MMX_INSTRUCTIONS_AVAILABLE 3
#define PF_PPC_MOVEMEM_64BIT_OK 4
#define PF_ALPHA_BYTE_INSTRUCTIONS 5
#define PF_XMMI_INSTRUCTIONS_AVAILABLE 6
#define PF_3DNOW_INSTRUCTIONS_AVAILABLE 7
#define PF_RDTSC_INSTRUCTION_AVAILABLE 8
#define PF_PAE_ENABLED 9
#define PF_XMMI64_INSTRUCTIONS_AVAILABLE 10
#define PF_SSE_DAZ_MODE_AVAILABLE 11
#define PF_NX_ENABLED 12
#define PF_SSSE3_INSTRUCTIONS_AVAILABLE 36
#define PF_SSE4_1_INSTRUCTIONS_AVAILABLE 37
#define PF_SSE4_2_INSTRUCTIONS_AVAILABLE 38
#define PF_AVX_INSTRUCTIONS_AVAILABLE 39
#define PF_AVX2_INSTRUCTIONS_AVAILABLE 40
#define PF_AVX512F_INSTRUCTIONS_AVAILABLE 41

// FP control words (MSVC float.h)
#define _PC_24 0x00000000
#define _PC_53 0x00010000
#define _PC_64 0x00030000
#define _RC_NEAR 0x00000000
#define _RC_CHOP 0x00000300
#define _RC_DOWN 0x00000100
#define _RC_UP 0x00000200
#define _MCW_PC 0x00030000
#define _MCW_RC 0x00000300
#define _MCW_EM 0x0008001F
#define MCW_PC _MCW_PC
#define MCW_RC _MCW_RC
#define MCW_EM _MCW_EM
#define _controlfp_s(ptr, new, mask) ((*(ptr) = 0), 0)

// COM / DllMain / SEH constants
#define COINIT_APARTMENTTHREADED 0x2
#define COINIT_MULTITHREADED 0x0
#define COINIT_DISABLE_OLE1DDE 0x4
#define DLL_PROCESS_DETACH 0
#define DLL_PROCESS_ATTACH 1
#define DLL_THREAD_ATTACH 2
#define DLL_THREAD_DETACH 3
#define EXCEPTION_STACK_OVERFLOW 0xC00000FD
#define EXCEPTION_EXECUTE_HANDLER 1
#define EXCEPTION_CONTINUE_SEARCH 0
#define EXCEPTION_CONTINUE_EXECUTION (-1)
inline int _resetstkoflw()
{
    return 1;
}
inline unsigned int timeBeginPeriod(unsigned int)
{
    return 0;
}
inline unsigned int timeEndPeriod(unsigned int)
{
    return 0;
}

// ---------------------------------------------------------------------------
// Structures
// ---------------------------------------------------------------------------
typedef struct _FILETIME
{
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
} FILETIME, *PFILETIME, *LPFILETIME;

typedef struct _SYSTEMTIME
{
    WORD wYear;
    WORD wMonth;
    WORD wDayOfWeek;
    WORD wDay;
    WORD wHour;
    WORD wMinute;
    WORD wSecond;
    WORD wMilliseconds;
} SYSTEMTIME, *PSYSTEMTIME, *LPSYSTEMTIME;

typedef union _LARGE_INTEGER
{
    struct
    {
        DWORD LowPart;
        LONG HighPart;
    };
    struct
    {
        DWORD LowPart;
        LONG HighPart;
    } u;
    LONGLONG QuadPart;
} LARGE_INTEGER, *PLARGE_INTEGER;

typedef union _ULARGE_INTEGER
{
    struct
    {
        DWORD LowPart;
        DWORD HighPart;
    };
    struct
    {
        DWORD LowPart;
        DWORD HighPart;
    } u;
    ULONGLONG QuadPart;
} ULARGE_INTEGER, *PULARGE_INTEGER;

typedef struct _WIN32_FIND_DATAA
{
    DWORD dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD nFileSizeHigh;
    DWORD nFileSizeLow;
    DWORD dwReserved0;
    DWORD dwReserved1;
    CHAR cFileName[MAX_PATH];
    CHAR cAlternateFileName[14];
} WIN32_FIND_DATAA, *LPWIN32_FIND_DATAA, WIN32_FIND_DATA, *LPWIN32_FIND_DATA;

typedef struct _SECURITY_ATTRIBUTES
{
    DWORD nLength;
    LPVOID lpSecurityDescriptor;
    BOOL bInheritHandle;
} SECURITY_ATTRIBUTES, *LPSECURITY_ATTRIBUTES;

typedef struct _OVERLAPPED
{
    ULONG_PTR Internal;
    ULONG_PTR InternalHigh;
    union
    {
        struct
        {
            DWORD Offset;
            DWORD OffsetHigh;
        };
        PVOID Pointer;
    };
    HANDLE hEvent;
} OVERLAPPED, *LPOVERLAPPED;

typedef struct _SYSTEM_INFO
{
    union
    {
        DWORD dwOemId;
        struct
        {
            WORD wProcessorArchitecture;
            WORD wReserved;
        };
    };
    DWORD dwPageSize;
    LPVOID lpMinimumApplicationAddress;
    LPVOID lpMaximumApplicationAddress;
    DWORD_PTR dwActiveProcessorMask;
    DWORD dwNumberOfProcessors;
    DWORD dwProcessorType;
    DWORD dwAllocationGranularity;
    WORD wProcessorLevel;
    WORD wProcessorRevision;
} SYSTEM_INFO, *LPSYSTEM_INFO;

typedef struct _MEMORY_BASIC_INFORMATION
{
    PVOID BaseAddress;
    PVOID AllocationBase;
    DWORD AllocationProtect;
    SIZE_T RegionSize;
    DWORD State;
    DWORD Protect;
    DWORD Type;
} MEMORY_BASIC_INFORMATION, *PMEMORY_BASIC_INFORMATION;

typedef struct _CRITICAL_SECTION
{
    pthread_mutex_t mutex;
} CRITICAL_SECTION, *PCRITICAL_SECTION, *LPCRITICAL_SECTION;

typedef struct _SRWLOCK
{
    pthread_rwlock_t lock;
} SRWLOCK, *PSRWLOCK;

typedef struct _CONDITION_VARIABLE
{
    pthread_cond_t cond;
} CONDITION_VARIABLE, *PCONDITION_VARIABLE;

typedef struct _OSVERSIONINFOA
{
    DWORD dwOSVersionInfoSize;
    DWORD dwMajorVersion;
    DWORD dwMinorVersion;
    DWORD dwBuildNumber;
    DWORD dwPlatformId;
    CHAR szCSDVersion[128];
} OSVERSIONINFOA, *LPOSVERSIONINFOA;

typedef struct _MEMORYSTATUSEX
{
    DWORD dwLength;
    DWORD dwMemoryLoad;
    ULONGLONG ullTotalPhys;
    ULONGLONG ullAvailPhys;
    ULONGLONG ullTotalPageFile;
    ULONGLONG ullAvailPageFile;
    ULONGLONG ullTotalVirtual;
    ULONGLONG ullAvailVirtual;
    ULONGLONG ullAvailExtendedVirtual;
} MEMORYSTATUSEX, *LPMEMORYSTATUSEX;

struct _finddata64i32_t_alias_unused;
struct _finddata_t
{
    unsigned attrib;
    int64_t time_create;
    int64_t time_access;
    int64_t time_write;
    long long size;
    char name[MAX_PATH];
};
typedef int64_t __time64_t;
#define _finddata64i32_t _finddata_t
#define _finddata_t _finddata_t
static inline __time64_t _mktime64(struct tm* t)
{
    return (__time64_t)mktime(t);
}
#define _A_NORMAL 0x0
#define _A_RDONLY 0x1
#define _A_HIDDEN 0x2
#define _A_SYSTEM 0x4
#define _A_SUBDIR 0x10
#define _A_ARCH 0x20
#define FindExInfoBasic 1
#define FindExSearchNameMatch 0
#define FIND_FIRST_EX_LARGE_FETCH 2

// POSIX file descriptor interfaces mirroring the MSVC CRT (_read/_write/...)
#define _read read
#define _write write
#define _close close
#define _lseek lseek
#define _open(path, flags, ...) xr_open_resolved(path, flags, ##__VA_ARGS__)
#define _unlink unlink
#ifndef _O_RDONLY
#define _O_RDONLY O_RDONLY
#define _O_WRONLY O_WRONLY
#define _O_RDWR O_RDWR
#define _O_BINARY 0
#define _O_CREAT O_CREAT
#define _O_TRUNC O_TRUNC
#define _O_APPEND O_APPEND
#endif
#ifndef _S_IREAD
#define _S_IREAD S_IRUSR
#define _S_IWRITE S_IWUSR
#endif

// GUI / cursor stubs (replaced by SDL2 once the window layer is wired)
typedef UINT_PTR* HCURSOR_;
#define MONITOR_DEFAULTTOPRIMARY 1
#define MONITOR_DEFAULTTONEAREST 2
static inline BOOL GetCursorPos(POINT* p)
{
    if (p)
    {
        p->x = 0;
        p->y = 0;
    }
    return TRUE;
}
static inline BOOL SetCursorPos(int, int)
{
    return TRUE;
}
static inline BOOL ClipCursor(const RECT*)
{
    return TRUE;
}
static inline int MapWindowPoints(HWND, HWND, POINT*, UINT)
{
    return 0;
}
static inline BOOL GetClientRect(HWND, RECT* r)
{
    if (r)
    {
        r->left = r->top = r->right = r->bottom = 0;
    }
    return TRUE;
}
static inline BOOL GetWindowRect(HWND, RECT* r)
{
    if (r)
    {
        r->left = r->top = r->right = r->bottom = 0;
    }
    return TRUE;
}
static inline HMONITOR MonitorFromPoint(POINT, DWORD)
{
    return NULL;
}
static inline BOOL ShowCursor(BOOL)
{
    return TRUE;
}
static inline BOOL ShowWindow(HWND, int)
{
    return TRUE;
}

// GDI bitmap types (needed by CxImage)
typedef struct tagRGBQUAD
{
    BYTE rgbBlue;
    BYTE rgbGreen;
    BYTE rgbRed;
    BYTE rgbReserved;
} RGBQUAD;
#pragma pack(push, 1)
typedef struct tagBITMAPINFOHEADER
{
    DWORD biSize;
    LONG biWidth;
    LONG biHeight;
    WORD biPlanes;
    WORD biBitCount;
    DWORD biCompression;
    DWORD biSizeImage;
    LONG biXPelsPerMeter;
    LONG biYPelsPerMeter;
    DWORD biClrUsed;
    DWORD biClrImportant;
} BITMAPINFOHEADER;
typedef struct tagBITMAPFILEHEADER
{
    WORD bfType;
    DWORD bfSize;
    WORD bfReserved1;
    WORD bfReserved2;
    DWORD bfOffBits;
} BITMAPFILEHEADER;
typedef struct tagBITMAPCOREHEADER
{
    DWORD bcSize;
    WORD bcWidth;
    WORD bcHeight;
    WORD bcPlanes;
    WORD bcBitCount;
} BITMAPCOREHEADER;
typedef struct tagRGBTRIPLE
{
    BYTE rgbtBlue;
    BYTE rgbtGreen;
    BYTE rgbtRed;
} RGBTRIPLE;
#pragma pack(pop)
#define BI_RGB 0L
#define BI_RLE8 1L
#define BI_RLE4 2L
#define BI_BITFIELDS 3L

// Virtual memory protection constants
#define PAGE_NOACCESS 0x01
#define PAGE_READONLY 0x02
#define PAGE_READWRITE 0x04
#define PAGE_WRITECOPY 0x08
#define PAGE_EXECUTE 0x10
#define PAGE_EXECUTE_READ 0x20
#define PAGE_EXECUTE_READWRITE 0x40
#define MEM_COMMIT 0x1000
#define MEM_RESERVE 0x2000
#define MEM_RELEASE 0x8000
#define MEM_FREE 0x10000

// Declarations implemented in xr_win32_compat.cpp
uintptr_t _beginthreadex(void* security, unsigned stack_size, unsigned(__stdcall* start)(void*), void* arglist, unsigned initflag, unsigned* thrdaddr);
void _beginthread(void(__cdecl* start)(void*), unsigned stack_size, void* arglist);
static inline BOOL IsDebuggerPresent(void)
{
    return FALSE;
}
static inline BOOL DebugBreak(void)
{
    return FALSE;
}

// ---------------------------------------------------------------------------
// Win32 GUI / windowing / misc stubs (SDL2-backed window layer is a separate TODO)
// ---------------------------------------------------------------------------
typedef void* HKL;
typedef uint16_t ATOM;
static inline DWORD _xr_millis(void)
{
    struct timespec _ts;
    clock_gettime(CLOCK_MONOTONIC, &_ts);
    return (DWORD)(_ts.tv_sec * 1000ULL + _ts.tv_nsec / 1000000ULL);
}
typedef uint32_t LCID;
typedef intptr_t(CALLBACK* WNDPROC)(HWND, UINT, WPARAM, LPARAM);
typedef intptr_t(CALLBACK* DLGPROC)(HWND, UINT, WPARAM, LPARAM);
typedef intptr_t LRESULT_PTR;

typedef struct tagMSG
{
    HWND hwnd;
    UINT message;
    WPARAM wParam;
    LPARAM lParam;
    DWORD time;
    POINT pt;
} MSG, *LPMSG;

typedef struct tagWNDCLASSA
{
    UINT style;
    WNDPROC lpfnWndProc;
    int cbClsExtra;
    int cbWndExtra;
    HINSTANCE hInstance;
    HICON hIcon;
    HCURSOR hCursor;
    HBRUSH hbrBackground;
    LPCSTR lpszMenuName;
    LPCSTR lpszClassName;
} WNDCLASSA, WNDCLASS, *LPWNDCLASS;

typedef struct tagMONITORINFO
{
    DWORD cbSize;
    RECT rcMonitor;
    RECT rcWork;
    DWORD dwFlags;
} MONITORINFO, *LPMONITORINFO;
typedef struct tagMONITORINFOEXA
{
    DWORD cbSize;
    RECT rcMonitor;
    RECT rcWork;
    DWORD dwFlags;
    CHAR szDevice[32];
} MONITORINFOEXA, *LPMONITORINFOEXA;
#ifndef LOAD_LIBRARY_SEARCH_SYSTEM32
#define LOAD_LIBRARY_SEARCH_SYSTEM32 0x00000800
#endif

typedef struct tagDEVMODEA
{
    BYTE dmDeviceName[32];
    WORD dmSpecVersion;
    WORD dmDriverVersion;
    WORD dmSize;
    WORD dmDriverExtra;
    DWORD dmFields;
    int dmPositionX;
    int dmPositionY;
    DWORD dmDisplayOrientation;
    DWORD dmDisplayFixedOutput;
    short dmColor;
    short dmDuplex;
    short dmYResolution;
    short dmTTOption;
    short dmCollate;
    BYTE dmFormName[32];
    WORD dmLogPixels;
    DWORD dmBitsPerPel;
    DWORD dmPelsWidth;
    DWORD dmPelsHeight;
    DWORD dmDisplayFlags;
    DWORD dmDisplayFrequency;
    DWORD dmICMMethod;
    DWORD dmICMIntent;
    DWORD dmMediaType;
    DWORD dmDitherType;
    DWORD dmReserved1;
    DWORD dmReserved2;
    DWORD dmPanningWidth;
    DWORD dmPanningHeight;
} DEVMODEA, DEVMODE, *LPDEVMODE;

typedef struct tagSTARTUPINFOA
{
    DWORD cb;
    LPSTR lpReserved;
    LPSTR lpDesktop;
    LPSTR lpTitle;
    DWORD dwX, dwY, dwXSize, dwYSize, dwXCountChars, dwYCountChars;
    DWORD dwFillAttribute, dwFlags;
    WORD wShowWindow, cbReserved2;
    BYTE* lpReserved2;
    HANDLE hStdInput, hStdOutput, hStdError;
} STARTUPINFOA, STARTUPINFO, *LPSTARTUPINFO;

typedef struct tagPROCESS_INFORMATION
{
    HANDLE hProcess, hThread;
    DWORD dwProcessId, dwThreadId;
} PROCESS_INFORMATION, *LPPROCESS_INFORMATION;

typedef struct tagSTICKYKEYS
{
    UINT cbSize;
    DWORD dwFlags;
} STICKYKEYS;
typedef struct tagFILTERKEYS
{
    UINT cbSize;
    DWORD dwFlags;
    DWORD iWaitMSec, iDelayMSec, iRepeatMSec, iBounceMSec;
} FILTERKEYS;
typedef struct tagTOGGLEKEYS
{
    UINT cbSize;
    DWORD dwFlags;
} TOGGLEKEYS;

enum
{
    SPI_GETSCREENSAVEACTIVE = 0x0010,
    SPI_SETSCREENSAVEACTIVE = 0x0011,
    SPI_GETSTICKYKEYS = 0x003A,
    SPI_SETSTICKYKEYS = 0x003B,
    SPI_GETFILTERKEYS = 0x0032,
    SPI_SETFILTERKEYS = 0x0033,
    SPI_GETTOGGLEKEYS = 0x0034,
    SPI_SETTOGGLEKEYS = 0x0035
};
#define SKF_AVAILABLE 0x00000002
#define FKF_AVAILABLE 0x00000002
#define TKF_AVAILABLE 0x00000002

#define WM_QUIT 0x0012
#define WM_DESTROY 0x0002
#define WM_CLOSE 0x0010
#define WM_COMMAND 0x0111
#define WM_ACTIVATE 0x0006
#define WM_SIZE 0x0005
#define WM_KEYDOWN 0x0100
#define WM_KEYUP 0x0101
#define WM_MOUSEMOVE 0x0200
#define WA_INACTIVE 0
#define WA_ACTIVE 1
#define WA_CLICKACTIVE 2
#define PM_NOREMOVE 0x0000
#define PM_REMOVE 0x0001
#define WS_OVERLAPPED 0x00000000L
#define WS_POPUP 0x80000000L
#define WS_CHILD 0x40000000L
#define WS_VISIBLE 0x10000000L
#define WS_BORDER 0x00800000L
#define WS_DLGFRAME 0x00400000L
#define WS_CAPTION 0x00C00000L
#define WS_SYSMENU 0x00080000L
#define WS_THICKFRAME 0x00040000L
#define WS_MINIMIZEBOX 0x00020000L
#define WS_MAXIMIZEBOX 0x00010000L
#define WS_OVERLAPPEDWINDOW (WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX)
#define WS_EX_TOPMOST 0x00000008L
#define GWL_STYLE (-16)
#define HWND_TOP ((HWND)0)
#define HWND_NOTOPMOST ((HWND)(-2))
#define SWP_SHOWWINDOW 0x0040
#define SWP_FRAMECHANGED 0x0020
#define CW_USEDEFAULT ((int)0x80000000)
#define ENUM_CURRENT_SETTINGS ((DWORD) - 1)
#define CDERR_DIALOGFAILURE 0xFFFF
#define SEM_FAILCRITICALERRORS 0x0001
#define VK_CAPITAL 0x14
#define VK_NUMLOCK 0x90
#define VK_SHIFT 0x10
#define VK_CONTROL 0x11
#define VK_MENU 0x12
#define LOCALE_RETURN_NUMBER 0x20000000
#define LOCALE_IDEFAULTANSICODEPAGE 0x1004
#define MB_PRECOMPOSED 0x00000001
#define LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR 0x00000100
#define LOAD_LIBRARY_SEARCH_DEFAULT_DIRS 0x00001000
#define HKL_NEXT ((HKL)1)
#define SORT_DEFAULT 0x0
#define MAKELCID(lang, sort) ((LCID)(((WORD)(lang)) | ((DWORD)((WORD)(sort)) << 16)))
#define IDC_ARROW ((LPCSTR)32512)
#define IDC_IBEAM ((LPCSTR)32513)
#define BLACK_BRUSH 4
#define WHITE_BRUSH 0
static inline HKL GetKeyboardLayout(DWORD)
{
    return NULL;
}
static inline HICON LoadIcon(HINSTANCE, LPCSTR)
{
    return NULL;
}
static inline HCURSOR LoadCursor(HINSTANCE, LPCSTR)
{
    return NULL;
}
static inline void* GetStockObject(int)
{
    return NULL;
}
static inline BOOL IsIconic(HWND)
{
    return FALSE;
}
#define DIMOFS_X 0
#define DIMOFS_Y 4
#define DIMOFS_Z 8
#define DIMOFS_BUTTON0 12
#define MAKEINTRESOURCE MAKEINTRESOURCEA

struct IUnknown
{
    virtual HRESULT QueryInterface(REFIID riid, void** ppvObject) = 0;
    template <class Q>
    HRESULT QueryInterface(Q** pp)
    {
        return QueryInterface(__uuidof(Q), (void**)pp);
    }
    virtual ULONG AddRef() = 0;
    virtual ULONG Release() = 0;
};
DEFINE_GUID(IID_IUnknown, 0x00000000, 0x0000, 0x0000, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46)
DECLARE_UUIDOF_HELPER(IUnknown, 0x00000000, 0x0000, 0x0000, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46)
#ifndef IID_PPV_ARGS
#define IID_PPV_ARGS(ppType) __uuidof(decltype(**(ppType))), [](auto** pp) { \
    (void)static_cast<IUnknown*>(*pp);                                       \
    return reinterpret_cast<void**>(pp);                                     \
}(ppType)
#endif

static inline BOOL PeekMessage(MSG*, HWND, UINT, UINT, UINT)
{
    return FALSE;
}
static inline BOOL TranslateMessage(const MSG*)
{
    return TRUE;
}
static inline long DispatchMessage(const MSG*)
{
    return 0;
}
static inline void PostQuitMessage(int)
{
}
static inline ATOM RegisterClassA(const WNDCLASSA*)
{
    return 1;
}
#define RegisterClass RegisterClassA
static inline HWND CreateWindowExA(DWORD, LPCSTR, LPCSTR, DWORD, int, int, int, int, HWND, HMENU, HINSTANCE, LPVOID)
{
    return NULL;
}
#define CreateWindowEx CreateWindowExA
static inline BOOL DestroyWindow(HWND)
{
    return TRUE;
}
static inline HWND GetDlgItem(HWND, int)
{
    return NULL;
}
static inline HWND CreateDialogParamA(HINSTANCE, LPCSTR, HWND, DLGPROC, LPARAM)
{
    return NULL;
}
static inline HWND CreateDialogA(HINSTANCE, LPCSTR, HWND, DLGPROC)
{
    return NULL;
}
#define CreateDialog CreateDialogA
static inline BOOL SetWindowPos(HWND, HWND, int, int, int, int, UINT)
{
    return TRUE;
}
static inline BOOL UpdateWindow(HWND)
{
    return TRUE;
}
static inline BOOL SetActiveWindow(HWND)
{
    return NULL;
}
static inline BOOL SetForegroundWindow(HWND)
{
    return TRUE;
}
static inline void DisableProcessWindowsGhosting(void)
{
}
static inline BOOL AdjustWindowRect(RECT* r, DWORD, BOOL)
{
    if (r)
    {
        r->left = r->top = r->right = r->bottom = 0;
    }
    return TRUE;
}
static inline BOOL SetRect(RECT* r, int l, int t, int ri, int b)
{
    if (r)
    {
        r->left = l;
        r->top = t;
        r->right = ri;
        r->bottom = b;
    }
    return TRUE;
}
static inline LONG_PTR GetWindowLongPtrA(HWND, int)
{
    return 0;
}
static inline LONG_PTR SetWindowLongPtrA(HWND, int, LONG_PTR)
{
    return 0;
}
#define GetWindowLongPtr GetWindowLongPtrA
#define SetWindowLongPtr SetWindowLongPtrA
#define GetWindowLong GetWindowLongA
static inline LONG GetWindowLongA(HWND, int)
{
    return 0;
}
static inline HMONITOR MonitorFromWindow(HWND, DWORD)
{
    return NULL;
}
static inline HMONITOR MonitorFromRect(const RECT*, DWORD)
{
    return NULL;
}
static inline LONG SetWindowLong(HWND, int, LONG v)
{
    return v;
}
static inline BOOL GetMonitorInfoA(HMONITOR, void* pv)
{
    if (pv)
    {
        MONITORINFO* mi = (MONITORINFO*)pv;
        DWORD cb = mi->cbSize;
        mi->rcMonitor.left = 0;
        mi->rcMonitor.top = 0;
        mi->rcMonitor.right = 1920;
        mi->rcMonitor.bottom = 1080;
        mi->rcWork = mi->rcMonitor;
        if (cb >= sizeof(MONITORINFOEXA))
            strcpy(((MONITORINFOEXA*)pv)->szDevice, "\\\\.\\DISPLAY1");
    }
    return TRUE;
}
static inline HWND GetDesktopWindow(void)
{
    return NULL;
}
static inline BOOL EnumDisplaySettingsA(LPCSTR, DWORD, DEVMODE* dm)
{
    if (dm)
    {
        memset(dm, 0, sizeof(*dm));
        dm->dmPelsWidth = 1920;
        dm->dmPelsHeight = 1080;
        dm->dmDisplayFrequency = 60;
        dm->dmBitsPerPel = 32;
        dm->dmSize = sizeof(*dm);
    }
    return TRUE;
}
#define EnumDisplaySettings EnumDisplaySettingsA
static inline DWORD timeGetTime(void)
{
    return _xr_millis();
}
static inline BOOL SystemParametersInfo(UINT, UINT, PVOID, UINT)
{
    return FALSE;
}
static inline BOOL CreateProcessA(LPCSTR, LPSTR, void*, void*, BOOL, DWORD, void*, LPCSTR, STARTUPINFO*, PROCESS_INFORMATION*)
{
    return FALSE;
}
#define CreateProcess CreateProcessA
static inline BOOL HeapSetInformation(HANDLE, int, PVOID, SIZE_T)
{
    return TRUE;
}
static inline DWORD SetErrorMode(UINT)
{
    return 0;
}
static inline short GetKeyState(int)
{
    return 0;
}
static inline HKL ActivateKeyboardLayout(HKL, UINT)
{
    return NULL;
}
static inline int GetLocaleInfoA(LCID, DWORD, LPSTR buf, int cch)
{
    if (buf && cch > 0)
    {
        strncpy(buf, "1252", (size_t)cch - 1);
        buf[cch - 1] = 0;
    }
    return 5;
}
static inline BOOL ScreenToClient(HWND, POINT*)
{
    return TRUE;
}
static inline BOOL ClientToScreen(HWND, POINT*)
{
    return TRUE;
}
static inline HMODULE GetModuleHandleW(LPCWSTR)
{
    return NULL;
}
static inline DWORD GetModuleFileNameW(HMODULE, LPWSTR, DWORD)
{
    return 0;
}
static inline HMODULE LoadLibraryExW(LPCWSTR, HANDLE, DWORD)
{
    return NULL;
}
static inline BOOL GetMonitorInfo(HMONITOR h, void* mi)
{
    return GetMonitorInfoA(h, mi);
}

// ---------------------------------------------------------------------------
// Win32 functions (implemented in xr_win32_compat.cpp)
// ---------------------------------------------------------------------------
#ifdef __cplusplus
extern "C"
{
#endif

    DWORD GetLastError(void);
    void SetLastError(DWORD err);
    void xrSetCommandLine(int argc, char** argv);
    DWORD GetWindowThreadProcessId(HWND hWnd, LPDWORD lpdwProcessId);
    void xr_set_main_thread_id(DWORD id);

    // Case-insensitive POSIX path resolution (Windows-like FS semantics for X-Ray data).
    int xr_resolve_path(const char* path, char* out, size_t out_size);
    FILE* xr_fopen_resolved(const char* path, const char* mode);
    int xr_open_resolved(const char* path, int flags, ...);
    int xr_stat_resolved(const char* path, struct stat* st);

    HANDLE CreateFileA(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
    BOOL ReadFile(HANDLE hFile, LPVOID lpBuffer, DWORD nNumberOfBytesToRead, LPDWORD lpNumberOfBytesRead, LPOVERLAPPED lpOverlapped);
    BOOL WriteFile(HANDLE hFile, LPCVOID lpBuffer, DWORD nNumberOfBytesToWrite, LPDWORD lpNumberOfBytesWritten, LPOVERLAPPED lpOverlapped);
    BOOL CloseHandle(HANDLE hObject);
    DWORD GetFileSize(HANDLE hFile, LPDWORD lpFileSizeHigh);
    BOOL GetFileSizeEx(HANDLE hFile, PLARGE_INTEGER lpFileSize);
    DWORD SetFilePointer(HANDLE hFile, LONG lDistanceToMove, PLONG lpDistanceToMoveHigh, DWORD dwMoveMethod);
    BOOL SetFilePointerEx(HANDLE hFile, LARGE_INTEGER liDistanceToMove, PLARGE_INTEGER lpNewFilePointer, DWORD dwMoveMethod);
    BOOL SetEndOfFile(HANDLE hFile);
    BOOL FlushFileBuffers(HANDLE hFile);
    BOOL DeleteFileA(LPCSTR lpFileName);
    BOOL CopyFileA(LPCSTR lpExistingFileName, LPCSTR lpNewFileName, BOOL bFailIfExists);
    BOOL MoveFileA(LPCSTR lpExistingFileName, LPCSTR lpNewFileName);
    BOOL MoveFileExA(LPCSTR lpExistingFileName, LPCSTR lpNewFileName, DWORD dwFlags);
    BOOL CreateDirectoryA(LPCSTR lpPathName, LPSECURITY_ATTRIBUTES lpSecurityAttributes);
    BOOL RemoveDirectoryA(LPCSTR lpPathName);
    DWORD GetFileAttributesA(LPCSTR lpFileName);
    BOOL SetFileAttributesA(LPCSTR lpFileName, DWORD dwFileAttributes);
    BOOL GetFileAttributesExA(LPCSTR lpFileName, int fInfoLevelId, LPVOID lpFileInformation);
    HANDLE FindFirstFileA(LPCSTR lpFileName, LPWIN32_FIND_DATAA lpFindFileData);
    HANDLE FindFirstFileExA(LPCSTR lpFileName, int fInfoLevelId, LPVOID lpFindFileData, int fSearchOp, LPVOID lpSearchFilter, DWORD dwAdditionalFlags);
    BOOL SystemTimeToTzSpecificLocalTime(LPVOID lpTimeZoneInformation, const SYSTEMTIME* lpUniversalTime, LPSYSTEMTIME lpLocalTime);
    BOOL FindNextFileA(HANDLE hFindFile, LPWIN32_FIND_DATAA lpFindFileData);
    BOOL FindClose(HANDLE hFindFile);
    DWORD GetFullPathNameA(LPCSTR lpFileName, DWORD nBufferLength, LPSTR lpBuffer, LPSTR* lpFilePart);
    DWORD SearchPathA(LPCSTR lpPath, LPCSTR lpFileName, LPCSTR lpExtension, DWORD nBufferLength, LPSTR lpBuffer, LPSTR* lpFilePart);
    DWORD GetTempPathA(DWORD nBufferLength, LPSTR lpBuffer);
    DWORD GetCurrentDirectoryA(DWORD nBufferLength, LPSTR lpBuffer);
    BOOL SetCurrentDirectoryA(LPCSTR lpPathName);
    DWORD GetModuleFileNameA(HMODULE hModule, LPSTR lpFilename, DWORD nSize);
    HMODULE GetModuleHandleA(LPCSTR lpModuleName);
    HMODULE LoadLibraryA(LPCSTR lpLibFileName);
    HMODULE LoadLibraryExA(LPCSTR lpLibFileName, HANDLE hFile, DWORD dwFlags);
    BOOL FreeLibrary(HMODULE hLibModule);
    void* GetProcAddress(HMODULE hModule, LPCSTR lpProcName);
    LPSTR GetCommandLineA(void);
    BOOL GetUserNameA(LPSTR lpBuffer, LPDWORD pcbBuffer);
    BOOL GetComputerNameA(LPSTR lpBuffer, LPDWORD nSize);
    DWORD GetEnvironmentVariableA(LPCSTR lpName, LPSTR lpBuffer, DWORD nSize);
    BOOL SetEnvironmentVariableA(LPCSTR lpName, LPCSTR lpValue);
    DWORD GetCurrentProcessId(void);
    DWORD GetCurrentThreadId(void);
    HANDLE GetCurrentProcess(void);
    HANDLE GetCurrentThread(void);
    void Sleep(DWORD dwMilliseconds);
    BOOL SwitchToThread(void);
    void ExitProcess(UINT uExitCode);
    void TerminateProcess(HANDLE hProcess, UINT uExitCode);
    BOOL TerminateThread(HANDLE hThread, DWORD dwExitCode);

    DWORD GetTickCount(void);
    ULONGLONG GetTickCount64(void);
    BOOL QueryPerformanceCounter(LARGE_INTEGER* lpPerformanceCount);
    BOOL QueryPerformanceFrequency(LARGE_INTEGER* lpFrequency);
    void GetSystemTime(LPSYSTEMTIME lpSystemTime);
    void GetLocalTime(LPSYSTEMTIME lpSystemTime);
    void GetSystemTimeAsFileTime(LPFILETIME lpSystemTimeAsFileTime);
    BOOL SystemTimeToFileTime(const SYSTEMTIME* lpSystemTime, LPFILETIME lpFileTime);
    BOOL FileTimeToSystemTime(const FILETIME* lpFileTime, LPSYSTEMTIME lpSystemTime);
    BOOL FileTimeToLocalFileTime(const FILETIME* lpFileTime, LPFILETIME lpLocalFileTime);
    BOOL LocalFileTimeToFileTime(const FILETIME* lpLocalFileTime, LPFILETIME lpFileTime);
    BOOL CompareFileTime(const FILETIME* lpFileTime1, const FILETIME* lpFileTime2);
    BOOL GetFileTime(HANDLE hFile, LPFILETIME lpCreationTime, LPFILETIME lpLastAccessTime, LPFILETIME lpLastWriteTime);
    BOOL SetFileTime(HANDLE hFile, const FILETIME* lpCreationTime, const FILETIME* lpLastAccessTime, const FILETIME* lpLastWriteTime);

    void InitializeCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
    BOOL InitializeCriticalSectionAndSpinCount(LPCRITICAL_SECTION lpCriticalSection, DWORD dwSpinCount);
    void DeleteCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
    void EnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
    void LeaveCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
    BOOL TryEnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
    void InitializeSRWLock(PSRWLOCK SRWLock);
    void AcquireSRWLockExclusive(PSRWLOCK SRWLock);
    void ReleaseSRWLockExclusive(PSRWLOCK SRWLock);
    void AcquireSRWLockShared(PSRWLOCK SRWLock);
    void ReleaseSRWLockShared(PSRWLOCK SRWLock);
    BOOL TryAcquireSRWLockExclusive(PSRWLOCK SRWLock);
    BOOL TryAcquireSRWLockShared(PSRWLOCK SRWLock);
    void InitializeConditionVariable(PCONDITION_VARIABLE ConditionVariable);
    BOOL SleepConditionVariableCS(PCONDITION_VARIABLE ConditionVariable, PCRITICAL_SECTION CriticalSection, DWORD dwMilliseconds);
    BOOL SleepConditionVariableSRW(PCONDITION_VARIABLE ConditionVariable, PSRWLOCK SRWLock, DWORD dwMilliseconds, ULONG Flags);
    void WakeConditionVariable(PCONDITION_VARIABLE ConditionVariable);
    void WakeAllConditionVariable(PCONDITION_VARIABLE ConditionVariable);
    HANDLE CreateMutexA(LPSECURITY_ATTRIBUTES lpMutexAttributes, BOOL bInitialOwner, LPCSTR lpName);
    BOOL ReleaseMutex(HANDLE hMutex);
    HANDLE CreateEventA(LPSECURITY_ATTRIBUTES lpEventAttributes, BOOL bManualReset, BOOL bInitialState, LPCSTR lpName);
    BOOL SetEvent(HANDLE hEvent);
    BOOL ResetEvent(HANDLE hEvent);
    DWORD WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds);
    DWORD WaitForMultipleObjects(DWORD nCount, const HANDLE* lpHandles, BOOL bWaitAll, DWORD dwMilliseconds);
    HANDLE CreateThread(LPSECURITY_ATTRIBUTES lpThreadAttributes, SIZE_T dwStackSize, DWORD(__stdcall* lpStartAddress)(void*), LPVOID lpParameter, DWORD dwCreationFlags, LPDWORD lpThreadId);
    DWORD ResumeThread(HANDLE hThread);
    DWORD SuspendThread(HANDLE hThread);

    void OutputDebugStringA(LPCSTR lpOutputString);
    void OutputDebugStringW(LPCWSTR lpOutputString);
    int MessageBoxA(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType);
    int MessageBoxW(HWND hWnd, LPCWSTR lpText, LPCWSTR lpCaption, UINT uType);

    HGLOBAL GlobalAlloc(UINT uFlags, SIZE_T dwBytes);
    HGLOBAL GlobalFree(HGLOBAL hMem);
    LPVOID GlobalLock(HGLOBAL hMem);
    BOOL GlobalUnlock(HGLOBAL hMem);
    HLOCAL LocalAlloc(UINT uFlags, SIZE_T uBytes);
    HLOCAL LocalFree(HLOCAL hMem);
    HANDLE GetProcessHeap(void);
    LPVOID HeapAlloc(HANDLE hHeap, DWORD dwFlags, SIZE_T dwBytes);
    BOOL HeapFree(HANDLE hHeap, DWORD dwFlags, LPVOID lpMem);
    LPVOID HeapReAlloc(HANDLE hHeap, DWORD dwFlags, LPVOID lpMem, SIZE_T dwBytes);
    SIZE_T HeapSize(HANDLE hHeap, DWORD dwFlags, LPCVOID lpMem);
    LPVOID VirtualAlloc(LPVOID lpAddress, SIZE_T dwSize, DWORD flAllocationType, DWORD flProtect);
    BOOL VirtualFree(LPVOID lpAddress, SIZE_T dwSize, DWORD dwFreeType);
    BOOL VirtualProtect(LPVOID lpAddress, SIZE_T dwSize, DWORD flNewProtect, PDWORD lpflOldProtect);

    BOOL GetProcessAffinityMask(HANDLE hProcess, PDWORD_PTR lpProcessAffinityMask, PDWORD_PTR lpSystemAffinityMask);
    BOOL SetProcessAffinityMask(HANDLE hProcess, DWORD_PTR dwProcessAffinityMask);
    DWORD_PTR SetThreadAffinityMask(HANDLE hThread, DWORD_PTR dwThreadAffinityMask);
    void GetSystemInfo(LPSYSTEM_INFO lpSystemInfo);
    DWORD GetCurrentProcessorNumber(void);

    int MultiByteToWideChar(UINT CodePage, DWORD dwFlags, LPCSTR lpMultiByteStr, int cbMultiByte, LPWSTR lpWideCharStr, int cchWideChar);
    int WideCharToMultiByte(UINT CodePage, DWORD dwFlags, LPCWSTR lpWideCharStr, int cchWideChar, LPSTR lpMultiByteStr, int cbMultiByte, LPCSTR lpDefaultChar, BOOL* lpUsedDefaultChar);

    LONG InterlockedIncrement(volatile LONG* Addend);
    LONG InterlockedDecrement(volatile LONG* Addend);
    LONG InterlockedExchange(volatile LONG* Target, LONG Value);
    LONG InterlockedCompareExchange(volatile LONG* Destination, LONG Exch, LONG Comperand);
    LONG InterlockedExchangeAdd(volatile LONG* Addend, LONG Value);
    LONGLONG InterlockedIncrement64(volatile LONGLONG* Addend);
    LONGLONG InterlockedDecrement64(volatile LONGLONG* Addend);

    BOOL IsBadReadPtr(const void* lp, UINT_PTR ucb);
    BOOL IsBadWritePtr(LPVOID lp, UINT_PTR ucb);
    BOOL IsBadCodePtr(FARPROC lpfn);

    // Routing (Windows compatibility)
    BOOL OpenClipboard(HWND hWndNewOwner);
    BOOL CloseClipboard(void);
    BOOL EmptyClipboard(void);
    HANDLE SetClipboardData(UINT uFormat, HANDLE hMem);
    HANDLE GetClipboardData(UINT uFormat);
    HWND GetActiveWindow(void);
    HWND GetForegroundWindow(void);
    long CoInitializeEx(LPVOID pvReserved, DWORD dwCoInit);
    void CoUninitialize(void);
    BOOL GetVersionExA(LPOSVERSIONINFOA lpVersionInformation);
    BOOL GlobalMemoryStatusEx(LPMEMORYSTATUSEX lpBuffer);
    DWORD GetLogicalDrives(void);
    UINT GetDriveTypeA(LPCSTR lpRootPathName);
    BOOL GetDiskFreeSpaceExA(LPCSTR lpDirectoryName, ULARGE_INTEGER* lpFreeBytesAvailable, ULARGE_INTEGER* lpTotalNumberOfBytes, ULARGE_INTEGER* lpTotalNumberOfFreeBytes);
    HANDLE CreateFileMappingA(HANDLE hFile, LPSECURITY_ATTRIBUTES lpFileMappingAttributes, DWORD flProtect, DWORD dwMaximumSizeHigh, DWORD dwMaximumSizeLow, LPCSTR lpName);
    LPVOID MapViewOfFile(HANDLE hFileMappingObject, DWORD dwDesiredAccess, DWORD dwFileOffsetHigh, DWORD dwFileOffsetLow, SIZE_T dwNumberOfBytesToMap);
    BOOL UnmapViewOfFile(LPCVOID lpBaseAddress);

#ifdef __cplusplus
}
#endif

// ANSI aliases
#define CreateFile CreateFileA
#define CreateFileMapping CreateFileMappingA
#define GetFileAttributes GetFileAttributesA
#define FindFirstFile FindFirstFileA
#define FindNextFile FindNextFileA
#define GetModuleFileName GetModuleFileNameA
#define GetModuleHandle GetModuleHandleA
#define LoadLibrary LoadLibraryA
#define LoadLibraryEx LoadLibraryExA
#define GetProcAddressA GetProcAddress
#define GetCommandLine GetCommandLineA
#define GetCurrentDirectory GetCurrentDirectoryA
#define SetCurrentDirectory SetCurrentDirectoryA
#define GetTempPath GetTempPathA
#define GetFullPathName GetFullPathNameA
#define SearchPath SearchPathA
#define GetUserName GetUserNameA
#define GetComputerName GetComputerNameA
#define GetEnvironmentVariable GetEnvironmentVariableA
#define SetEnvironmentVariable SetEnvironmentVariableA
#define OutputDebugString OutputDebugStringA
#define MessageBox MessageBoxA
#define CreateMutex CreateMutexA
#define CreateEvent CreateEventA
#define GetFileAttributesEx GetFileAttributesExA
#define MoveFile MoveFileA
#define MoveFileEx MoveFileExA
#define CopyFile CopyFileA
#define DeleteFile DeleteFileA
#define CreateDirectory CreateDirectoryA
#define RemoveDirectory RemoveDirectoryA
#define SetFileAttributes SetFileAttributesA
#define GetDriveType GetDriveTypeA
#define GetDiskFreeSpaceEx GetDiskFreeSpaceExA
#define GetVersionEx GetVersionExA
#define GetFileAttributesEx GetFileAttributesExA
#define MessageBox MessageBoxA
#define LoadLibraryEx LoadLibraryExA
#define GetVersionEx GetVersionExA

// ---------------------------------------------------------------------------
// MSVC CRT compatibility helpers
// ---------------------------------------------------------------------------
#ifdef __cplusplus
#include <cwchar>
#include <algorithm>
using std::min;
using std::max;

inline errno_t strcpy_s(char* dst, size_t dstsz, const char* src)
{
    if (!dst || !src)
        return EINVAL;
    if (dstsz == 0)
        return EINVAL;
    size_t len = strlen(src);
    if (len >= dstsz)
    {
        dst[0] = 0;
        return ERANGE;
    }
    memcpy(dst, src, len + 1);
    return 0;
}
inline errno_t strncpy_s(char* dst, size_t dstsz, const char* src, size_t count)
{
    if (!dst || !src)
        return EINVAL;
    if (dstsz == 0)
        return EINVAL;
    size_t len = count == (size_t)-1 ? strlen(src) : strnlen(src, count);
    if (len >= dstsz)
    {
        dst[0] = 0;
        return ERANGE;
    }
    memcpy(dst, src, len);
    dst[len] = 0;
    return 0;
}
inline errno_t strncat_s(char* dst, size_t dstsz, const char* src, size_t count)
{
    if (!dst || !src)
        return EINVAL;
    size_t len = strlen(dst);
    size_t slen = strnlen(src, count);
    if (len + slen >= dstsz)
    {
        dst[0] = 0;
        return ERANGE;
    }
    memcpy(dst + len, src, slen);
    dst[len + slen] = 0;
    return 0;
}
inline errno_t strcat_s(char* dst, size_t dstsz, const char* src)
{
    if (!dst || !src)
        return EINVAL;
    size_t len = strlen(dst);
    size_t slen = strlen(src);
    if (len + slen >= dstsz)
    {
        dst[0] = 0;
        return ERANGE;
    }
    memcpy(dst + len, src, slen + 1);
    return 0;
}
inline errno_t memcpy_s(void* dst, size_t dstsz, const void* src, size_t count)
{
    if (!dst || !src)
        return EINVAL;
    if (count > dstsz)
    {
        memset(dst, 0, dstsz);
        return ERANGE;
    }
    memcpy(dst, src, count);
    return 0;
}
inline errno_t wcscpy_s(wchar_t* dst, size_t dstsz, const wchar_t* src)
{
    if (!dst || !src || dstsz == 0)
        return EINVAL;
    size_t len = wcslen(src);
    if (len >= dstsz)
    {
        dst[0] = 0;
        return ERANGE;
    }
    memcpy(dst, src, (len + 1) * sizeof(wchar_t));
    return 0;
}
inline int sprintf_s(char* dst, size_t dstsz, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int r = vsnprintf(dst, dstsz, fmt, ap);
    va_end(ap);
    return r;
}
inline int vsnprintf_s(char* dst, size_t dstsz, size_t count, const char* fmt, va_list ap)
{
    (void)count;
    size_t n = dstsz;
    if (n > 0)
        n--;
    int r = vsnprintf(dst, n, fmt, ap);
    if (n > 0)
        dst[n] = 0;
    return r;
}
inline int swprintf_s(wchar_t* dst, size_t dstsz, const wchar_t* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int r = vswprintf(dst, dstsz, fmt, ap);
    va_end(ap);
    return r;
}
inline int vsprintf_s(char* dst, size_t dstsz, const char* fmt, va_list ap)
{
    return vsnprintf(dst, dstsz, fmt, ap);
}
template <size_t N>
inline int vsprintf_s(char (&dst)[N], const char* fmt, va_list ap)
{
    return vsnprintf(dst, N, fmt, ap);
}
template <size_t N, typename... Args>
inline int sprintf_s(char (&dst)[N], const char* fmt, Args... args)
{
    return snprintf(dst, N, fmt, args...);
}
template <typename... Args>
inline int sscanf_s(const char* src, const char* fmt, Args... args)
{
    return sscanf(src, fmt, args...);
}
inline int _vsnprintf(char* dst, size_t count, const char* fmt, va_list ap)
{
    int r = vsnprintf(dst, count, fmt, ap);
    return r;
}
inline int _snprintf(char* dst, size_t count, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int r = vsnprintf(dst, count, fmt, ap);
    va_end(ap);
    return r;
}
inline FILE* _wfopen(const wchar_t* name, const wchar_t* mode)
{
    char n[1024], m[16];
    wcstombs(n, name, sizeof(n));
    wcstombs(m, mode, sizeof(m));
    return fopen(n, m);
}
inline int wcstombs_s(size_t* ret, char* dst, size_t dstsz, const wchar_t* src, size_t count)
{
    size_t r = wcstombs(dst, src, std::min(dstsz, count));
    if (ret)
        *ret = r;
    return r == (size_t)-1 ? EILSEQ : 0;
}
inline int mbstowcs_s(size_t* ret, wchar_t* dst, size_t dstsz, const char* src, size_t count)
{
    size_t r = mbstowcs(dst, src, std::min(dstsz, count));
    if (ret)
        *ret = r;
    return r == (size_t)-1 ? EILSEQ : 0;
}
inline int localtime_s(struct tm* tmDest, const time_t* sourceTime)
{
    if (!sourceTime)
        return EINVAL;
    struct tm* r = localtime(sourceTime);
    if (!r)
        return EINVAL;
    *tmDest = *r;
    return 0;
}
inline int gmtime_s(struct tm* tmDest, const time_t* sourceTime)
{
    if (!sourceTime)
        return EINVAL;
    struct tm* r = gmtime(sourceTime);
    if (!r)
        return EINVAL;
    *tmDest = *r;
    return 0;
}
inline void _splitpath(const char* path, char* drive, char* dir, char* fname, char* ext)
{
    if (drive)
        *drive = 0;
    if (dir)
        *dir = 0;
    if (fname)
        *fname = 0;
    if (ext)
        *ext = 0;
    const char* p = path;
    const char* last_slash = NULL;
    for (const char* c = p; *c; ++c)
        if (*c == '/' || *c == '\\')
            last_slash = c;
    const char* name_start = last_slash ? last_slash + 1 : p;
    const char* dot = strrchr(name_start, '.');
    if (dir)
    {
        size_t dlen = last_slash ? (size_t)(last_slash - p + 1) : 0;
        if (dlen >= 260)
            dlen = 259;
        memcpy(dir, p, dlen);
        dir[dlen] = 0;
    }
    if (fname)
    {
        size_t flen = dot ? (size_t)(dot - name_start) : strlen(name_start);
        memcpy(fname, name_start, flen);
        fname[flen] = 0;
    }
    if (ext && dot)
    {
        strcpy(ext, dot);
    }
}
inline void _makepath(char* path, const char* drive, const char* dir, const char* fname, const char* ext)
{
    if (drive)
        strcpy(path, drive);
    if (dir)
        strcat(path, dir);
    if (fname)
        strcat(path, fname);
    if (ext)
        strcat(path, ext);
}
inline char* _fullpath(char* absPath, const char* relPath, size_t maxLength)
{
    if (!realpath(relPath, absPath))
    {
        if (relPath && absPath)
        {
            strncpy(absPath, relPath, maxLength - 1);
            absPath[maxLength - 1] = 0;
            return absPath;
        }
        return NULL;
    }
    return absPath;
}
inline int _stricmp(const char* a, const char* b)
{
    return strcasecmp(a, b);
}
inline int _strnicmp(const char* a, const char* b, size_t n)
{
    return strncasecmp(a, b, n);
}
inline int stricmp(const char* a, const char* b)
{
    return strcasecmp(a, b);
}
inline int strnicmp(const char* a, const char* b, size_t n)
{
    return strncasecmp(a, b, n);
}
inline char* _strdup(const char* s)
{
    return strdup(s);
}
inline char* _strlwr(char* s)
{
    for (char* p = s; *p; ++p)
        *p = (char)tolower((unsigned char)*p);
    return s;
}
inline char* _strupr(char* s)
{
    for (char* p = s; *p; ++p)
        *p = (char)toupper((unsigned char)*p);
    return s;
}
inline char* strlwr(char* s)
{
    return _strlwr(s);
}
inline char* strupr(char* s)
{
    return _strupr(s);
}
inline int _wcsicmp(const wchar_t* a, const wchar_t* b)
{
    return wcscasecmp(a, b);
}
inline void* _aligned_malloc(size_t size, size_t alignment)
{
    void* p = NULL;
    if (alignment < sizeof(void*))
        alignment = sizeof(void*);
    if (posix_memalign(&p, alignment, size) != 0)
        return NULL;
    return p;
}
inline void _aligned_free(void* p)
{
    free(p);
}
inline void* _aligned_realloc(void* p, size_t size, size_t alignment)
{
    void* np = _aligned_malloc(size, alignment);
    if (np && p)
    {
        // no size info available; copy conservatively
        size_t old = malloc_usable_size(p);
        memcpy(np, p, old < size ? old : size);
        free(p);
    }
    return np;
}
inline int _set_se_translator(void (*)(unsigned, void*))
{
    return 0;
}
inline void _control87(unsigned int, unsigned int)
{
}
inline void _clear87()
{
}
inline int _mkdir(const char* p)
{
    char r[PATH_MAX];
    xr_resolve_path(p, r, sizeof(r));
    return mkdir(r, 0755);
}
inline int _rmdir(const char* p)
{
    char r[PATH_MAX];
    xr_resolve_path(p, r, sizeof(r));
    return rmdir(r);
}
inline int _access(const char* p, int m)
{
    char r[PATH_MAX];
    xr_resolve_path(p, r, sizeof(r));
    return access(r, m);
}
inline int _getcwd(char* buf, size_t size)
{
    return getcwd(buf, size) ? 0 : -1;
}
inline int _chdir(const char* p)
{
    return chdir(p);
}
inline char* _strdate(char* buf)
{
    time_t t = time(NULL);
    struct tm lt;
    localtime_r(&t, &lt);
    strftime(buf, 9, "%m/%d/%y", &lt);
    return buf;
}
inline char* _strtime(char* buf)
{
    time_t t = time(NULL);
    struct tm lt;
    localtime_r(&t, &lt);
    strftime(buf, 9, "%H:%M:%S", &lt);
    return buf;
}
inline int _open_osfhandle(long, int)
{
    return -1;
}
#ifndef _msize
#define _msize(p) ((size_t)malloc_usable_size(p))
#endif
#ifndef _aligned_msize
#define _aligned_msize(p, a, o) ((size_t)malloc_usable_size(p))
#endif
inline void* _expand(void* p, size_t size)
{
    return realloc(p, size);
}
inline FILE* _fdopen(int fd, const char* mode)
{
    return fdopen(fd, mode);
}
inline int _sopen(const char* path, int oflag, int shflag, ...)
{
    (void)shflag;
    return xr_open_resolved(path, oflag, 0644);
}
inline errno_t _sopen_s(int* pfh, const char* path, int oflag, int shflag, int pmode)
{
    (void)shflag;
    int fd = xr_open_resolved(path, oflag, pmode);
    if (fd < 0)
    {
        if (pfh)
            *pfh = -1;
        return errno;
    }
    if (pfh)
        *pfh = fd;
    return 0;
}
inline long _filelength(int fd)
{
    struct stat st;
    if (fstat(fd, &st) != 0)
        return -1;
    return (long)st.st_size;
}
inline long filelength(int fd)
{
    return _filelength(fd);
}
#ifndef _utimbuf
#define _utimbuf utimbuf
#endif
#ifndef _utime
#define _utime utime
#endif
#ifndef _stat
#define _stat stat
#endif
#ifndef _fstat
#define _fstat fstat
#endif
#ifndef O_BINARY
#define O_BINARY 0
#endif
#ifndef SH_DENYWR
#define SH_DENYNO _SH_DENYNO
#define SH_DENYRD _SH_DENYRD
#define SH_DENYWR _SH_DENYWR
#define SH_DENYRW _SH_DENYRW
#endif
inline errno_t _splitpath_s(const char* path, char* drive, size_t driveSize, char* dir, size_t dirSize,
                            char* fname, size_t fnameSize, char* ext, size_t extSize)
{
    (void)driveSize;
    (void)dirSize;
    (void)fnameSize;
    (void)extSize;
    _splitpath(path, drive, dir, fname, ext);
    return 0;
}
inline char* _i64toa_s(long long value, char* buffer, size_t bufferSize, int radix)
{
    if (radix == 16)
        snprintf(buffer, bufferSize, "%llx", (unsigned long long)value);
    else
        snprintf(buffer, bufferSize, "%lld", value);
    return buffer;
}
inline char* _ui64toa_s(unsigned long long value, char* buffer, size_t bufferSize, int radix)
{
    if (radix == 16)
        snprintf(buffer, bufferSize, "%llx", value);
    else
        snprintf(buffer, bufferSize, "%llu", value);
    return buffer;
}
inline long long _atoi64(const char* s)
{
    return atoll(s);
}
inline unsigned long long _strtoui64(const char* s, char** end, int base)
{
    return strtoull(s, end, base);
}
inline char* _itoa(int value, char* str, int radix)
{
    if (radix == 10)
    {
        sprintf(str, "%d", value);
        return str;
    }
    if (radix == 16)
    {
        sprintf(str, "%x", (unsigned)value);
        return str;
    }
    sprintf(str, "%d", value);
    return str;
}
inline char* itoa(int value, char* str, int radix)
{
    return _itoa(value, str, radix);
}
inline char* _ultoa(unsigned long value, char* str, int radix)
{
    if (radix == 16)
        sprintf(str, "%lx", value);
    else
        sprintf(str, "%lu", value);
    return str;
}
inline char* ltoa(long value, char* str, int radix)
{
    return _ultoa((unsigned long)value, str, radix);
}

// MSVC CRT math / float classification compatibility
#ifndef _copysign
#define _copysign copysign
#ifndef _tzset
#define _tzset tzset
#define strcmpi strcasecmp
#define _TRUNCATE ((size_t)-1)
#endif
#endif
#ifndef _isnan
#define _isnan isnan
#endif
#ifndef _finite
#define _finite isfinite
#endif
#define _FPCLASS_SNAN 0x0001
#define _FPCLASS_QNAN 0x0002
#define _FPCLASS_NINF 0x0004
#define _FPCLASS_NN 0x0008
#define _FPCLASS_ND 0x0010
#define _FPCLASS_NZ 0x0020
#define _FPCLASS_PZ 0x0040
#define _FPCLASS_PD 0x0080
#define _FPCLASS_PN 0x0100
#define _FPCLASS_PINF 0x0200
inline int _fpclass(double x)
{
    if (isnan(x))
        return signbit(x) ? _FPCLASS_SNAN : _FPCLASS_QNAN;
    if (isinf(x))
        return signbit(x) ? _FPCLASS_NINF : _FPCLASS_PINF;
    if (x == 0.0)
        return signbit(x) ? _FPCLASS_NZ : _FPCLASS_PZ;
    if (fpclassify(x) == FP_SUBNORMAL)
        return signbit(x) ? _FPCLASS_ND : _FPCLASS_PD;
    return signbit(x) ? _FPCLASS_NN : _FPCLASS_PN;
}

// --- Additional Win32 CRT / GDI / registry / system shims for Linux port ---
typedef DWORD COLORREF;
typedef void* HPALETTE;
typedef void* LOGFONTA;
typedef void* LOGFONTW;
struct tagLOGFONT
{
    LONG lfHeight;
    LONG lfWidth;
    LONG lfEscapement;
    LONG lfOrientation;
    LONG lfWeight;
    BYTE lfItalic;
    BYTE lfUnderline;
    BYTE lfStrikeOut;
    BYTE lfCharSet;
    BYTE lfOutPrecision;
    BYTE lfClipPrecision;
    BYTE lfQuality;
    BYTE lfPitchAndFamily;
    CHAR lfFaceName[32];
};
typedef struct tagLOGFONT LOGFONT, *PLOGFONT, *NPLOGFONT, *LPLOGFONT;
#ifndef SRCCOPY
#define SRCCOPY 0x00CC0020
#endif
#ifndef RGN_OR
#define RGN_OR 2
#endif
inline HRGN CreateRectRgn(int, int, int, int)
{
    return nullptr;
}
inline int CombineRgn(HRGN, HRGN, HRGN, int)
{
    return 0;
}
inline BOOL DeleteObject(HGDIOBJ)
{
    return TRUE;
}
#ifndef WM_USER
#define WM_USER 0x0400
#endif
#ifndef _MAX_DRIVE
#define _MAX_DRIVE 3
#endif
#ifndef _MAX_DIR
#define _MAX_DIR 256
#endif
#ifndef _MAX_FNAME
#define _MAX_FNAME 256
#endif
#ifndef _MAX_EXT
#define _MAX_EXT 256
#endif
#ifndef MAILSLOT_WAIT_FOREVER
#define MAILSLOT_WAIT_FOREVER ((DWORD)0xFFFFFFFF)
#endif
#ifndef MAILSLOT_NO_MESSAGE
#define MAILSLOT_NO_MESSAGE ((DWORD)0xFFFFFFFF)
#endif
#ifndef STATUS_STACK_OVERFLOW
#define STATUS_STACK_OVERFLOW ((DWORD)0xC00000FD)
#endif
#ifndef GetExceptionCode
#define GetExceptionCode() ((DWORD)0)
#endif
#ifndef SM_CXSCREEN
#define SM_CXSCREEN 0
#define SM_CYSCREEN 1
#define SM_SWAPBUTTON 23
#endif
inline int GetSystemMetrics(int)
{
    return 0;
}
#ifndef HKEY_LOCAL_MACHINE
#define HKEY_LOCAL_MACHINE ((HKEY)(uintptr_t)0x80000002)
#define HKEY_CURRENT_USER ((HKEY)(uintptr_t)0x80000001)
#define HKEY_CLASSES_ROOT ((HKEY)(uintptr_t)0x80000000)
#endif
#ifndef KEY_READ
#define KEY_READ 0x20019
#define KEY_WRITE 0x20006
#define KEY_ALL_ACCESS 0xF003F
#endif
#ifndef REG_SZ
#define REG_NONE 0
#define REG_SZ 1
#define REG_EXPAND_SZ 2
#define REG_BINARY 3
#define REG_DWORD 4
#define REG_MULTI_SZ 7
#define REG_QWORD 11
#endif
#ifndef ERROR_FILE_NOT_FOUND
#define ERROR_FILE_NOT_FOUND 2L
#endif
inline LONG RegOpenKeyExA(HKEY, LPCSTR, DWORD, DWORD, HKEY* hKey)
{
    if (hKey)
        *hKey = NULL;
    return ERROR_FILE_NOT_FOUND;
}
inline LONG RegQueryValueExA(HKEY, LPCSTR, DWORD*, DWORD*, LPBYTE, LPDWORD)
{
    return ERROR_FILE_NOT_FOUND;
}
inline LONG RegSetValueExA(HKEY, LPCSTR, DWORD, DWORD, const BYTE*, DWORD)
{
    return ERROR_SUCCESS;
}
inline LONG RegCloseKey(HKEY)
{
    return ERROR_SUCCESS;
}
#define RegOpenKeyEx RegOpenKeyExA
#define RegQueryValueEx RegQueryValueExA
#define RegSetValueEx RegSetValueExA
inline BOOL GetMailslotInfo(HANDLE, DWORD*, DWORD*, DWORD*, DWORD*)
{
    return FALSE;
}
inline HANDLE CreateMailslotA(LPCSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES)
{
    return (HANDLE)(intptr_t)-1;
}
#define CreateMailslot CreateMailslotA

typedef int32_t __time32_t;
inline __time64_t _time64(__time64_t* t)
{
    time_t now = time(NULL);
    if (t)
        *t = (__time64_t)now;
    return (__time64_t)now;
}
inline __time32_t _time32(__time32_t* t)
{
    __time32_t now = (__time32_t)time(NULL);
    if (t)
        *t = now;
    return now;
}
inline struct tm* _localtime64(const __time64_t* t)
{
    static thread_local struct tm tmp;
    time_t tt = (time_t)(t ? *t : 0);
    localtime_r(&tt, &tmp);
    return &tmp;
}
inline struct tm* _localtime32(const __time32_t* t)
{
    __time64_t v = t ? (__time64_t)*t : 0;
    return _localtime64(&v);
}
inline errno_t _strupr_s(char* s)
{
    if (!s)
        return EINVAL;
    _strupr(s);
    return 0;
}
template <size_t N>
inline errno_t _strupr_s(char (&s)[N])
{
    return _strupr_s((char*)s);
}
template <size_t N>
inline errno_t strncpy_s(char (&dst)[N], const char* src, size_t count)
{
    return strncpy_s((char*)dst, N, src, count);
}
inline char* ultoa(unsigned long value, char* str, int radix)
{
    return _ultoa(value, str, radix);
}
#ifndef _tfopen
#define _tfopen fopen
#endif
#ifndef _T
#ifndef _tcsnicmp
#define _tcsnicmp strncasecmp
#endif
#ifndef _tcsncmp
#define _tcsncmp strncmp
#endif
#ifndef _tcschr
#define _tcschr strchr
#endif
#ifndef _tcsrchr
#define _tcsrchr strrchr
#endif
#ifndef _tcsstr
#define _tcsstr strstr
#endif
#ifndef _tcslen
#define _tcslen strlen
#endif
#ifndef _T
#define _T(x) x
#endif
#endif
#ifndef _MAX_PATH
#define _MAX_PATH 260
#endif

#endif // __cplusplus

#endif // !_WIN32
