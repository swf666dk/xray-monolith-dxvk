// POSIX implementation of the Win32 compatibility layer.
#ifndef _WIN32

#include "xr_win32_compat.h"

#include <fcntl.h>
#include <dirent.h>
#include <dlfcn.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <sys/utsname.h>
#include <sys/statvfs.h>
#include <sched.h>
#include <malloc.h>
#include <limits.h>
#include <wctype.h>
#include <cwchar>
#include <strings.h>

static thread_local DWORD g_last_error = 0;

DWORD GetLastError(void)
{
    return g_last_error;
}
void SetLastError(DWORD err)
{
    g_last_error = err;
}

static DWORD g_main_thread_id = 0;

void xr_set_main_thread_id(DWORD id)
{
    g_main_thread_id = id;
}

DWORD GetWindowThreadProcessId(HWND hWnd, LPDWORD lpdwProcessId)
{
    (void)hWnd;
    if (lpdwProcessId)
        *lpdwProcessId = 0;
    return g_main_thread_id;
}

static DWORD errno_to_win32(int e)
{
    switch (e)
    {
    case ENOENT:
        return ERROR_FILE_NOT_FOUND;
    case ENOTDIR:
        return ERROR_PATH_NOT_FOUND;
    case EACCES:
    case EPERM:
        return ERROR_ACCESS_DENIED;
    case EEXIST:
        return ERROR_ALREADY_EXISTS;
    case EBADF:
        return ERROR_INVALID_HANDLE;
    case ENOMEM:
        return ERROR_NOT_ENOUGH_MEMORY;
    case EINVAL:
        return ERROR_INVALID_PARAMETER;
    default:
        return (DWORD)e;
    }
}

// ---------------------------------------------------------------------------
// Case-insensitive POSIX path resolution
// X-Ray data/configs are authored for case-insensitive Windows filesystems and
// use backslash separators. On Linux resolve each existing component against
// the real directory entries while preserving the requested trailing path for
// files that are about to be created.
// ---------------------------------------------------------------------------
static bool xr_dir_lookup_component(const char* dir, const char* comp, char* out, size_t out_size)
{
    DIR* d = opendir(dir && dir[0] ? dir : ".");
    if (!d)
        return false;
    bool found = false;
    struct dirent* de;
    while ((de = readdir(d)) != NULL)
    {
        if (strcasecmp(de->d_name, comp) == 0)
        {
            strncpy(out, de->d_name, out_size - 1);
            out[out_size - 1] = 0;
            found = true;
            break;
        }
    }
    closedir(d);
    return found;
}

extern "C" int xr_resolve_path(const char* path, char* out, size_t out_size)
{
    if (!out || out_size == 0)
        return 0;
    out[0] = 0;
    if (!path || !path[0])
        return 0;

    char norm[PATH_MAX];
    size_t n = strlen(path);
    if (n >= sizeof(norm) - 1)
    {
        strncpy(out, path, out_size - 1);
        out[out_size - 1] = 0;
        return 0;
    }
    for (size_t i = 0; i <= n; ++i)
        norm[i] = (path[i] == '\\') ? '/' : path[i];

    char cur[PATH_MAX];
    bool absolute = norm[0] == '/';
    if (absolute)
    {
        strcpy(cur, "/");
    }
    else if (!getcwd(cur, sizeof(cur)))
    {
        strncpy(out, norm, out_size - 1);
        out[out_size - 1] = 0;
        return 0;
    }

    const char* p = norm;
    while (*p == '/')
        ++p;
    bool resolved_all = true;
    while (*p)
    {
        const char* start = p;
        while (*p && *p != '/')
            ++p;
        size_t clen = (size_t)(p - start);
        if (*p == '/')
            ++p;
        if (clen == 0)
            continue;
        if (clen == 1 && start[0] == '.')
            continue;
        if (clen == 2 && start[0] == '.' && start[1] == '.')
        {
            if (strcmp(cur, "/") != 0)
            {
                char* slash = strrchr(cur, '/');
                if (slash == cur)
                    cur[1] = 0;
                else if (slash)
                    *slash = 0;
            }
            continue;
        }
        if (clen >= sizeof(norm))
        {
            resolved_all = false;
            break;
        }
        char comp[PATH_MAX];
        memcpy(comp, start, clen);
        comp[clen] = 0;

        char cand[PATH_MAX];
        if (strcmp(cur, "/") == 0)
            snprintf(cand, sizeof(cand), "/%s", comp);
        else
            snprintf(cand, sizeof(cand), "%s/%s", cur, comp);

        struct stat st;
        if (resolved_all && stat(cand, &st) == 0)
        {
            // exact component exists
        }
        else if (resolved_all)
        {
            char actual[PATH_MAX];
            if (xr_dir_lookup_component(cur, comp, actual, sizeof(actual)))
            {
                if (strcmp(cur, "/") == 0)
                    snprintf(cand, sizeof(cand), "/%s", actual);
                else
                    snprintf(cand, sizeof(cand), "%s/%s", cur, actual);
            }
            else
            {
                resolved_all = false;
            }
        }
        if (strlen(cand) >= sizeof(cur))
        {
            resolved_all = false;
            break;
        }
        strcpy(cur, cand);
    }
    if (strlen(cur) >= out_size)
        return 0;
    strcpy(out, cur);
    return resolved_all ? 1 : 0;
}

extern "C" FILE* xr_fopen_resolved(const char* path, const char* mode)
{
    char resolved[PATH_MAX];
    xr_resolve_path(path, resolved, sizeof(resolved));
    return fopen(resolved[0] ? resolved : path, mode);
}

extern "C" int xr_open_resolved(const char* path, int flags, ...)
{
    char resolved[PATH_MAX];
    xr_resolve_path(path, resolved, sizeof(resolved));
    int mode = 0644;
    if (flags & O_CREAT)
    {
        va_list ap;
        va_start(ap, flags);
        mode = va_arg(ap, int);
        va_end(ap);
    }
    return open(resolved[0] ? resolved : path, flags, mode);
}

extern "C" int xr_stat_resolved(const char* path, struct stat* st)
{
    char resolved[PATH_MAX];
    xr_resolve_path(path, resolved, sizeof(resolved));
    return stat(resolved[0] ? resolved : path, st);
}

// ---------------------------------------------------------------------------
// Unified handle objects
// ---------------------------------------------------------------------------
enum XrHandleKind
{
    XR_HANDLE_FILE = 1,
    XR_HANDLE_DIR,
    XR_HANDLE_MUTEX,
    XR_HANDLE_EVENT,
    XR_HANDLE_THREAD,
    XR_HANDLE_MAP
};

struct XrHandle
{
    int kind;
    union
    {
        struct
        {
            int fd;
            char path[PATH_MAX];
        } file;
        struct
        {
            DIR* dir;
            char pattern[PATH_MAX];
            char base[PATH_MAX];
            int done;
        } dir;
        struct
        {
            pthread_mutex_t mtx;
            int locked;
        } mutex;
        struct
        {
            pthread_mutex_t mtx;
            pthread_cond_t cond;
            int manual_reset;
            int signaled;
        } event;
        struct
        {
            pthread_t thread;
            DWORD(__stdcall* fn)(void*);
            void* arg;
            int started;
            int joined;
            unsigned long exit_code;
        } thread;
        struct
        {
            void* addr;
            size_t size;
            int fd;
        } map;
    };
    ~XrHandle()
    {
    }
};

template <typename T>
static T* as_handle(HANDLE h)
{
    if (h == NULL || h == INVALID_HANDLE_VALUE)
        return NULL;
    return static_cast<T*>(h);
}

static void delete_handle(XrHandle* h)
{
    if (!h)
        return;
    if (h->kind == XR_HANDLE_FILE)
        close(h->file.fd);
    else if (h->kind == XR_HANDLE_DIR)
    {
        if (h->dir.dir)
            closedir(h->dir.dir);
    }
    else if (h->kind == XR_HANDLE_MUTEX)
        pthread_mutex_destroy(&h->mutex.mtx);
    else if (h->kind == XR_HANDLE_EVENT)
    {
        pthread_cond_destroy(&h->event.cond);
        pthread_mutex_destroy(&h->event.mtx);
    }
    else if (h->kind == XR_HANDLE_THREAD)
    {
        if (h->thread.started && !h->thread.joined)
            pthread_join(h->thread.thread, NULL);
    }
    delete h;
}

// ---------------------------------------------------------------------------
// Files
// ---------------------------------------------------------------------------
HANDLE CreateFileA(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE)
{
    (void)dwShareMode;
    (void)dwFlagsAndAttributes;
    int flags = 0;
    bool read = (dwDesiredAccess & GENERIC_READ) != 0;
    bool write = (dwDesiredAccess & GENERIC_WRITE) != 0;
    switch (dwCreationDisposition)
    {
    case CREATE_NEW:
        flags = O_CREAT | O_EXCL | (write ? O_RDWR : O_RDONLY);
        break;
    case CREATE_ALWAYS:
        flags = O_CREAT | O_TRUNC | O_RDWR;
        break;
    case OPEN_EXISTING:
        flags = read && write ? O_RDWR : (write ? O_WRONLY : O_RDONLY);
        break;
    case OPEN_ALWAYS:
        flags = O_CREAT | (read && write ? O_RDWR : (write ? O_RDWR : O_RDONLY));
        break;
    case TRUNCATE_EXISTING:
        flags = O_TRUNC | O_RDWR;
        break;
    default:
        flags = O_RDONLY;
        break;
    }
    char resolved[PATH_MAX];
    xr_resolve_path(lpFileName, resolved, sizeof(resolved));
    const char* open_path = resolved[0] ? resolved : lpFileName;
    int fd = open(open_path, flags, 0644);
    if (fd < 0)
    {
        // Access mode may mismatch an existing file opened with write but not read
        SetLastError(errno_to_win32(errno));
        return INVALID_HANDLE_VALUE;
    }
    XrHandle* h = new XrHandle();
    h->kind = XR_HANDLE_FILE;
    h->file.fd = fd;
    strncpy(h->file.path, open_path, PATH_MAX - 1);
    h->file.path[PATH_MAX - 1] = 0;
    return h;
}

BOOL ReadFile(HANDLE hFile, LPVOID lpBuffer, DWORD nNumberOfBytesToRead, LPDWORD lpNumberOfBytesRead, LPOVERLAPPED)
{
    XrHandle* h = as_handle<XrHandle>(hFile);
    if (!h || h->kind != XR_HANDLE_FILE)
    {
        SetLastError(ERROR_INVALID_HANDLE);
        return FALSE;
    }
    ssize_t r = read(h->file.fd, lpBuffer, nNumberOfBytesToRead);
    if (r < 0)
    {
        SetLastError(errno_to_win32(errno));
        if (lpNumberOfBytesRead)
            *lpNumberOfBytesRead = 0;
        return FALSE;
    }
    if (lpNumberOfBytesRead)
        *lpNumberOfBytesRead = (DWORD)r;
    return TRUE;
}

BOOL WriteFile(HANDLE hFile, LPCVOID lpBuffer, DWORD nNumberOfBytesToWrite, LPDWORD lpNumberOfBytesWritten, LPOVERLAPPED)
{
    XrHandle* h = as_handle<XrHandle>(hFile);
    if (!h || h->kind != XR_HANDLE_FILE)
    {
        SetLastError(ERROR_INVALID_HANDLE);
        return FALSE;
    }
    DWORD written = 0;
    const char* p = (const char*)lpBuffer;
    while (written < nNumberOfBytesToWrite)
    {
        ssize_t r = write(h->file.fd, p + written, nNumberOfBytesToWrite - written);
        if (r < 0)
        {
            SetLastError(errno_to_win32(errno));
            if (lpNumberOfBytesWritten)
                *lpNumberOfBytesWritten = written;
            return FALSE;
        }
        written += (DWORD)r;
    }
    if (lpNumberOfBytesWritten)
        *lpNumberOfBytesWritten = written;
    return TRUE;
}

BOOL CloseHandle(HANDLE hObject)
{
    if (hObject == NULL || hObject == INVALID_HANDLE_VALUE)
    {
        SetLastError(ERROR_INVALID_HANDLE);
        return FALSE;
    }
    delete_handle(static_cast<XrHandle*>(hObject));
    return TRUE;
}

DWORD GetFileSize(HANDLE hFile, LPDWORD lpFileSizeHigh)
{
    XrHandle* h = as_handle<XrHandle>(hFile);
    if (!h || h->kind != XR_HANDLE_FILE)
    {
        SetLastError(ERROR_INVALID_HANDLE);
        return INVALID_FILE_SIZE;
    }
    struct stat st;
    if (fstat(h->file.fd, &st) != 0)
    {
        SetLastError(errno_to_win32(errno));
        return INVALID_FILE_SIZE;
    }
    if (lpFileSizeHigh)
        *lpFileSizeHigh = (DWORD)(st.st_size >> 32);
    return (DWORD)(st.st_size & 0xFFFFFFFF);
}

BOOL GetFileSizeEx(HANDLE hFile, PLARGE_INTEGER lpFileSize)
{
    XrHandle* h = as_handle<XrHandle>(hFile);
    if (!h || h->kind != XR_HANDLE_FILE)
    {
        SetLastError(ERROR_INVALID_HANDLE);
        return FALSE;
    }
    struct stat st;
    if (fstat(h->file.fd, &st) != 0)
    {
        SetLastError(errno_to_win32(errno));
        return FALSE;
    }
    lpFileSize->QuadPart = st.st_size;
    return TRUE;
}

DWORD SetFilePointer(HANDLE hFile, LONG lDistanceToMove, PLONG lpDistanceToMoveHigh, DWORD dwMoveMethod)
{
    XrHandle* h = as_handle<XrHandle>(hFile);
    if (!h || h->kind != XR_HANDLE_FILE)
    {
        SetLastError(ERROR_INVALID_HANDLE);
        return INVALID_SET_FILE_POINTER;
    }
    int whence = SEEK_SET;
    if (dwMoveMethod == FILE_CURRENT)
        whence = SEEK_CUR;
    else if (dwMoveMethod == FILE_END)
        whence = SEEK_END;
    off_t offset = lDistanceToMove;
    if (lpDistanceToMoveHigh)
        offset |= ((off_t)*lpDistanceToMoveHigh << 32);
    off_t r = lseek(h->file.fd, offset, whence);
    if (r == (off_t)-1)
    {
        SetLastError(errno_to_win32(errno));
        return INVALID_SET_FILE_POINTER;
    }
    if (lpDistanceToMoveHigh)
        *lpDistanceToMoveHigh = (LONG)(r >> 32);
    return (DWORD)(r & 0xFFFFFFFF);
}

BOOL SetFilePointerEx(HANDLE hFile, LARGE_INTEGER liDistanceToMove, PLARGE_INTEGER lpNewFilePointer, DWORD dwMoveMethod)
{
    XrHandle* h = as_handle<XrHandle>(hFile);
    if (!h || h->kind != XR_HANDLE_FILE)
    {
        SetLastError(ERROR_INVALID_HANDLE);
        return FALSE;
    }
    int whence = SEEK_SET;
    if (dwMoveMethod == FILE_CURRENT)
        whence = SEEK_CUR;
    else if (dwMoveMethod == FILE_END)
        whence = SEEK_END;
    off_t r = lseek(h->file.fd, (off_t)liDistanceToMove.QuadPart, whence);
    if (r == (off_t)-1)
    {
        SetLastError(errno_to_win32(errno));
        return FALSE;
    }
    if (lpNewFilePointer)
        lpNewFilePointer->QuadPart = r;
    return TRUE;
}

BOOL SetEndOfFile(HANDLE hFile)
{
    XrHandle* h = as_handle<XrHandle>(hFile);
    if (!h || h->kind != XR_HANDLE_FILE)
        return FALSE;
    off_t cur = lseek(h->file.fd, 0, SEEK_CUR);
    return ftruncate(h->file.fd, cur) == 0;
}

BOOL FlushFileBuffers(HANDLE hFile)
{
    XrHandle* h = as_handle<XrHandle>(hFile);
    if (!h || h->kind != XR_HANDLE_FILE)
        return FALSE;
    return fsync(h->file.fd) == 0 || errno == EINVAL;
}

BOOL DeleteFileA(LPCSTR lpFileName)
{
    char r[PATH_MAX];
    xr_resolve_path(lpFileName, r, sizeof(r));
    return unlink(r[0] ? r : lpFileName) == 0;
}
BOOL CopyFileA(LPCSTR src, LPCSTR dst, BOOL bFailIfExists)
{
    char rs[PATH_MAX], rd[PATH_MAX];
    xr_resolve_path(src, rs, sizeof(rs));
    xr_resolve_path(dst, rd, sizeof(rd));
    const char* ps = rs[0] ? rs : src;
    const char* pd = rd[0] ? rd : dst;
    if (bFailIfExists && access(pd, F_OK) == 0)
    {
        SetLastError(ERROR_ALREADY_EXISTS);
        return FALSE;
    }
    int in = open(ps, O_RDONLY);
    if (in < 0)
        return FALSE;
    int out = open(pd, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out < 0)
    {
        close(in);
        return FALSE;
    }
    char buf[65536];
    ssize_t r;
    while ((r = read(in, buf, sizeof(buf))) > 0)
    {
        ssize_t w = write(out, buf, (size_t)r);
        (void)w;
    }
    close(in);
    close(out);
    return TRUE;
}
BOOL MoveFileExA(LPCSTR src, LPCSTR dst, DWORD dwFlags)
{
    char rs[PATH_MAX], rd[PATH_MAX];
    xr_resolve_path(src, rs, sizeof(rs));
    xr_resolve_path(dst, rd, sizeof(rd));
    const char* ps = rs[0] ? rs : src;
    const char* pd = rd[0] ? rd : dst;
    if (dwFlags & MOVEFILE_REPLACE_EXISTING)
        return rename(ps, pd) == 0;
    if (access(pd, F_OK) == 0)
    {
        SetLastError(ERROR_ALREADY_EXISTS);
        return FALSE;
    }
    return rename(ps, pd) == 0;
}
BOOL MoveFileA(LPCSTR src, LPCSTR dst)
{
    return MoveFileExA(src, dst, 0);
}
BOOL CreateDirectoryA(LPCSTR lpPathName, LPSECURITY_ATTRIBUTES)
{
    char r[PATH_MAX];
    xr_resolve_path(lpPathName, r, sizeof(r));
    if (mkdir(r[0] ? r : lpPathName, 0755) == 0)
        return TRUE;
    if (errno == EEXIST)
    {
        SetLastError(ERROR_ALREADY_EXISTS);
        return FALSE;
    }
    SetLastError(errno_to_win32(errno));
    return FALSE;
}
BOOL RemoveDirectoryA(LPCSTR lpPathName)
{
    char r[PATH_MAX];
    xr_resolve_path(lpPathName, r, sizeof(r));
    return rmdir(r[0] ? r : lpPathName) == 0;
}

static DWORD mode_to_attr(const struct stat& st)
{
    DWORD a = 0;
    if (S_ISDIR(st.st_mode))
        a |= FILE_ATTRIBUTE_DIRECTORY;
    if (!(st.st_mode & S_IWUSR))
        a |= FILE_ATTRIBUTE_READONLY;
    if (a == 0)
        a = FILE_ATTRIBUTE_NORMAL;
    return a;
}

DWORD GetFileAttributesA(LPCSTR lpFileName)
{
    struct stat st;
    char resolved[PATH_MAX];
    xr_resolve_path(lpFileName, resolved, sizeof(resolved));
    if (stat(resolved[0] ? resolved : lpFileName, &st) != 0)
    {
        SetLastError(errno_to_win32(errno));
        return INVALID_FILE_ATTRIBUTES;
    }
    return mode_to_attr(st);
}
BOOL SetFileAttributesA(LPCSTR, DWORD)
{
    return TRUE;
}

typedef struct _WIN32_FILE_ATTRIBUTE_DATA
{
    DWORD dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD nFileSizeHigh;
    DWORD nFileSizeLow;
} WIN32_FILE_ATTRIBUTE_DATA;

static void time_to_filetime(time_t t, FILETIME* ft)
{
    ULONGLONG ticks = ((ULONGLONG)t + 11644473600ULL) * 10000000ULL;
    ft->dwLowDateTime = (DWORD)(ticks & 0xFFFFFFFF);
    ft->dwHighDateTime = (DWORD)(ticks >> 32);
}

static FILETIME stat_to_filetime(const struct timespec& ts)
{
    FILETIME ft;
    ULONGLONG ticks = ((ULONGLONG)ts.tv_sec + 11644473600ULL) * 10000000ULL + (ULONGLONG)(ts.tv_nsec / 100);
    ft.dwLowDateTime = (DWORD)(ticks & 0xFFFFFFFF);
    ft.dwHighDateTime = (DWORD)(ticks >> 32);
    return ft;
}

BOOL GetFileAttributesExA(LPCSTR lpFileName, int, LPVOID lpFileInformation)
{
    struct stat st;
    char resolved[PATH_MAX];
    xr_resolve_path(lpFileName, resolved, sizeof(resolved));
    if (stat(resolved[0] ? resolved : lpFileName, &st) != 0)
    {
        SetLastError(errno_to_win32(errno));
        return FALSE;
    }
    WIN32_FILE_ATTRIBUTE_DATA* d = (WIN32_FILE_ATTRIBUTE_DATA*)lpFileInformation;
    d->dwFileAttributes = mode_to_attr(st);
    time_to_filetime(st.st_ctime, &d->ftCreationTime);
    d->ftLastAccessTime = stat_to_filetime(st.st_atim);
    d->ftLastWriteTime = stat_to_filetime(st.st_mtim);
    d->nFileSizeHigh = (DWORD)((ULONGLONG)st.st_size >> 32);
    d->nFileSizeLow = (DWORD)(st.st_size & 0xFFFFFFFF);
    return TRUE;
}

static bool wildcard_match_impl(const char* pat, const char* str, bool case_insensitive)
{
    auto eq = [&](char a, char b)
    {
        if (case_insensitive)
        {
            a = (char)tolower((unsigned char)a);
            b = (char)tolower((unsigned char)b);
        }
        return a == b;
    };
    const char* star = NULL;
    const char* ss = NULL;
    while (*str)
    {
        if (*pat == '*')
        {
            star = pat++;
            ss = str;
        }
        else if (*pat == '?' || eq(*pat, *str))
        {
            pat++;
            str++;
        }
        else if (star)
        {
            pat = star + 1;
            str = ++ss;
        }
        else
            return false;
    }
    while (*pat == '*')
        pat++;
    return *pat == 0;
}

static bool wildcard_match(const char* pat, const char* str, bool case_insensitive = true)
{
    if (wildcard_match_impl(pat, str, case_insensitive))
        return true;
    // Windows/DOS wildcard semantics: a trailing ".*" (notably the "*.*"
    // pattern used by the FS scanner) also matches names without a dot, so
    // directories such as "r3" or "unlocalizers" are not skipped.
    const size_t pat_len = strlen(pat);
    if (pat_len >= 2 && pat[pat_len - 2] == '.' && pat[pat_len - 1] == '*')
    {
        char prefix[PATH_MAX];
        const size_t prefix_len = pat_len - 2;
        if (prefix_len < sizeof(prefix))
        {
            memcpy(prefix, pat, prefix_len);
            prefix[prefix_len] = 0;
            return wildcard_match_impl(prefix, str, case_insensitive);
        }
    }
    return false;
}

static bool fill_find_data(const char* path, const char* name, struct stat& st, WIN32_FIND_DATAA* out)
{
    if (stat(path, &st) != 0)
        return false;
    memset(out, 0, sizeof(*out));
    out->dwFileAttributes = mode_to_attr(st);
    time_to_filetime(st.st_ctime, &out->ftCreationTime);
    out->ftLastAccessTime = stat_to_filetime(st.st_atim);
    out->ftLastWriteTime = stat_to_filetime(st.st_mtim);
    out->nFileSizeHigh = (DWORD)((ULONGLONG)st.st_size >> 32);
    out->nFileSizeLow = (DWORD)(st.st_size & 0xFFFFFFFF);
    strncpy(out->cFileName, name, MAX_PATH - 1);
    return true;
}

HANDLE FindFirstFileA(LPCSTR lpFileName, LPWIN32_FIND_DATAA lpFindFileData)
{
    char full[PATH_MAX];
    strncpy(full, lpFileName, PATH_MAX - 1);
    full[PATH_MAX - 1] = 0;
    // normalize backslashes
    for (char* p = full; *p; ++p)
        if (*p == '\\')
            *p = '/';
    char* slash = strrchr(full, '/');
    char base[PATH_MAX];
    char pattern[PATH_MAX];
    if (slash)
    {
        size_t len = (size_t)(slash - full);
        memcpy(base, full, len);
        base[len] = 0;
        if (len == 0)
            strcpy(base, "/");
        strcpy(pattern, slash + 1);
    }
    else
    {
        strcpy(base, ".");
        strcpy(pattern, full);
    }
    char resolved_base[PATH_MAX];
    xr_resolve_path(base, resolved_base, sizeof(resolved_base));
    if (resolved_base[0])
        strcpy(base, resolved_base);
    DIR* dir = opendir(base);
    if (!dir)
    {
        SetLastError(ERROR_FILE_NOT_FOUND);
        return INVALID_HANDLE_VALUE;
    }
    XrHandle* h = new XrHandle();
    h->kind = XR_HANDLE_DIR;
    h->dir.dir = dir;
    strcpy(h->dir.base, base);
    strcpy(h->dir.pattern, pattern);
    h->dir.done = 0;
    for (;;)
    {
        struct dirent* de = readdir(dir);
        if (!de)
            break;
        if (strcmp(de->d_name, ".") == 0 || strcmp(de->d_name, "..") == 0)
            continue;
        if (!wildcard_match(pattern, de->d_name))
            continue;
        char p[PATH_MAX];
        snprintf(p, sizeof(p), "%s/%s", base, de->d_name);
        struct stat st;
        if (fill_find_data(p, de->d_name, st, lpFindFileData))
            return h;
    }
    closedir(dir);
    delete h;
    SetLastError(ERROR_FILE_NOT_FOUND);
    return INVALID_HANDLE_VALUE;
}

HANDLE FindFirstFileExA(LPCSTR lpFileName, int, LPVOID lpFindFileData, int, LPVOID, DWORD)
{
    return FindFirstFileA(lpFileName, (LPWIN32_FIND_DATAA)lpFindFileData);
}

BOOL FindNextFileA(HANDLE hFindFile, LPWIN32_FIND_DATAA lpFindFileData)
{
    XrHandle* h = as_handle<XrHandle>(hFindFile);
    if (!h || h->kind != XR_HANDLE_DIR)
    {
        SetLastError(ERROR_INVALID_HANDLE);
        return FALSE;
    }
    for (;;)
    {
        struct dirent* de = readdir(h->dir.dir);
        if (!de)
        {
            SetLastError(ERROR_NO_MORE_FILES);
            return FALSE;
        }
        if (strcmp(de->d_name, ".") == 0 || strcmp(de->d_name, "..") == 0)
            continue;
        if (!wildcard_match(h->dir.pattern, de->d_name))
            continue;
        char p[PATH_MAX];
        snprintf(p, sizeof(p), "%s/%s", h->dir.base, de->d_name);
        struct stat st;
        if (fill_find_data(p, de->d_name, st, lpFindFileData))
            return TRUE;
    }
}

BOOL FindClose(HANDLE hFindFile)
{
    XrHandle* h = as_handle<XrHandle>(hFindFile);
    if (!h || h->kind != XR_HANDLE_DIR)
        return FALSE;
    delete_handle(h);
    return TRUE;
}

DWORD GetFullPathNameA(LPCSTR lpFileName, DWORD nBufferLength, LPSTR lpBuffer, LPSTR* lpFilePart)
{
    char resolved[PATH_MAX];
    xr_resolve_path(lpFileName, resolved, sizeof(resolved));
    if (!resolved[0])
    {
        strncpy(resolved, lpFileName, PATH_MAX - 1);
        resolved[PATH_MAX - 1] = 0;
    }
    size_t len = strlen(resolved);
    if (nBufferLength > len)
    {
        memcpy(lpBuffer, resolved, len + 1);
        if (lpFilePart)
        {
            char* s = strrchr(lpBuffer, '/');
            *lpFilePart = s ? s + 1 : lpBuffer;
        }
        return (DWORD)len;
    }
    return (DWORD)(len + 1);
}

DWORD SearchPathA(LPCSTR lpPath, LPCSTR lpFileName, LPCSTR lpExtension, DWORD nBufferLength, LPSTR lpBuffer, LPSTR* lpFilePart)
{
    (void)lpPath;
    char candidate[PATH_MAX];
    if (lpFileName == NULL)
        return 0;
    // check as is
    auto exists = [&](const char* p)
    {
        char r[PATH_MAX];
        xr_resolve_path(p, r, sizeof(r));
        const char* rp = r[0] ? r : p;
        if (access(rp, R_OK) != 0)
            return false;
        p = rp;
        size_t len = strlen(p);
        if (len + 1 > nBufferLength)
            return false;
        memcpy(lpBuffer, p, len + 1);
        if (lpFilePart)
        {
            char* s = strrchr(lpBuffer, '/');
            *lpFilePart = s ? s + 1 : lpBuffer;
        }
        return true;
    };
    if (exists(lpFileName))
        return (DWORD)strlen(lpBuffer);
    if (lpExtension)
    {
        snprintf(candidate, sizeof(candidate), "%s%s", lpFileName, lpExtension);
        if (exists(candidate))
            return (DWORD)strlen(lpBuffer);
    }
    char dir[PATH_MAX];
    if (GetModuleFileNameA(NULL, dir, sizeof(dir)))
    {
        char* s = strrchr(dir, '/');
        if (s)
        {
            *s = 0;
            snprintf(candidate, sizeof(candidate), "%s/%s", dir, lpFileName);
            if (exists(candidate))
                return (DWORD)strlen(lpBuffer);
            if (lpExtension)
            {
                snprintf(candidate, sizeof(candidate), "%s/%s%s", dir, lpFileName, lpExtension);
                if (exists(candidate))
                    return (DWORD)strlen(lpBuffer);
            }
        }
    }
    return 0;
}

DWORD GetTempPathA(DWORD nBufferLength, LPSTR lpBuffer)
{
    const char* tmp = getenv("TMPDIR");
    if (!tmp)
        tmp = "/tmp/";
    size_t len = strlen(tmp);
    if (len + 1 > nBufferLength)
        return (DWORD)(len + 1);
    strcpy(lpBuffer, tmp);
    return (DWORD)len;
}

DWORD GetCurrentDirectoryA(DWORD nBufferLength, LPSTR lpBuffer)
{
    if (getcwd(lpBuffer, nBufferLength) == NULL)
        return 0;
    return (DWORD)strlen(lpBuffer);
}
BOOL SetCurrentDirectoryA(LPCSTR lpPathName)
{
    return chdir(lpPathName) == 0;
}

static char g_exe_path[PATH_MAX] = {0};
static const char* get_exe_path()
{
    if (!g_exe_path[0])
    {
        ssize_t n = readlink("/proc/self/exe", g_exe_path, sizeof(g_exe_path) - 1);
        if (n < 0)
            strcpy(g_exe_path, ".");
        else
            g_exe_path[n] = 0;
    }
    return g_exe_path;
}

DWORD GetModuleFileNameA(HMODULE hModule, LPSTR lpFilename, DWORD nSize)
{
    if (hModule != NULL)
    {
        Dl_info info;
        if (dladdr(hModule, &info) && info.dli_fname)
        {
            strncpy(lpFilename, info.dli_fname, nSize - 1);
            lpFilename[nSize - 1] = 0;
            return (DWORD)strlen(lpFilename);
        }
    }
    strncpy(lpFilename, get_exe_path(), nSize - 1);
    lpFilename[nSize - 1] = 0;
    return (DWORD)strlen(lpFilename);
}

HMODULE GetModuleHandleA(LPCSTR lpModuleName)
{
    if (lpModuleName == NULL)
        return dlopen(NULL, RTLD_LAZY);
    return dlopen(lpModuleName, RTLD_LAZY);
}
HMODULE LoadLibraryA(LPCSTR lpLibFileName)
{
    return dlopen(lpLibFileName, RTLD_LAZY);
}
HMODULE LoadLibraryExA(LPCSTR lpLibFileName, HANDLE, DWORD)
{
    return dlopen(lpLibFileName, RTLD_LAZY);
}
BOOL FreeLibrary(HMODULE hLibModule)
{
    return dlclose(hLibModule) == 0;
}
void* GetProcAddress(HMODULE hModule, LPCSTR lpProcName)
{
    return dlsym(hModule, lpProcName);
}

static LPSTR g_cmdline = NULL;
LPSTR GetCommandLineA(void)
{
    if (!g_cmdline)
    {
        g_cmdline = (LPSTR)malloc(16384);
        g_cmdline[0] = 0;
    }
    return g_cmdline;
}

void xrSetCommandLine(int argc, char** argv)
{
    if (!g_cmdline)
        g_cmdline = (LPSTR)malloc(16384);
    g_cmdline[0] = 0;
    size_t used = 0;
    for (int i = 0; i < argc && argv && argv[i]; ++i)
    {
        size_t len = strlen(argv[i]);
        bool need_quotes = strchr(argv[i], ' ') != NULL;
        size_t add = len + (need_quotes ? 2 : 0) + (i ? 1 : 0);
        if (used + add + 1 >= 16384)
            break;
        if (i)
            g_cmdline[used++] = ' ';
        if (need_quotes)
            g_cmdline[used++] = '"';
        memcpy(g_cmdline + used, argv[i], len);
        used += len;
        if (need_quotes)
            g_cmdline[used++] = '"';
    }
    g_cmdline[used] = 0;
}

BOOL GetUserNameA(LPSTR lpBuffer, LPDWORD pcbBuffer)
{
    const char* u = getenv("USER");
    if (!u)
        u = "user";
    size_t len = strlen(u);
    if (*pcbBuffer <= len)
    {
        *pcbBuffer = (DWORD)(len + 1);
        return FALSE;
    }
    strcpy(lpBuffer, u);
    *pcbBuffer = (DWORD)(len + 1);
    return TRUE;
}
BOOL GetComputerNameA(LPSTR lpBuffer, LPDWORD nSize)
{
    char host[256] = {0};
    if (gethostname(host, sizeof(host) - 1) != 0)
        strcpy(host, "localhost");
    size_t len = strlen(host);
    if (*nSize <= len)
    {
        *nSize = (DWORD)(len + 1);
        return FALSE;
    }
    strcpy(lpBuffer, host);
    *nSize = (DWORD)(len + 1);
    return TRUE;
}
DWORD GetEnvironmentVariableA(LPCSTR lpName, LPSTR lpBuffer, DWORD nSize)
{
    const char* v = getenv(lpName);
    if (!v)
        return 0;
    size_t len = strlen(v);
    if (len + 1 > nSize)
        return (DWORD)(len + 1);
    strcpy(lpBuffer, v);
    return (DWORD)len;
}
BOOL SetEnvironmentVariableA(LPCSTR lpName, LPCSTR lpValue)
{
    return setenv(lpName, lpValue ? lpValue : "", 1) == 0;
}

DWORD GetCurrentProcessId(void)
{
    return (DWORD)getpid();
}
DWORD GetCurrentThreadId(void)
{
    return (DWORD)syscall(SYS_gettid);
}
HANDLE GetCurrentProcess(void)
{
    return (HANDLE)(intptr_t)-1;
}
HANDLE GetCurrentThread(void)
{
    return (HANDLE)(intptr_t)-2;
}
void Sleep(DWORD dwMilliseconds)
{
    struct timespec ts;
    ts.tv_sec = dwMilliseconds / 1000;
    ts.tv_nsec = (dwMilliseconds % 1000) * 1000000L;
    nanosleep(&ts, NULL);
}
BOOL SwitchToThread(void)
{
    sched_yield();
    return TRUE;
}
void ExitProcess(UINT uExitCode)
{
    exit((int)uExitCode);
}
void TerminateProcess(HANDLE, UINT uExitCode)
{
    exit((int)uExitCode);
}
BOOL TerminateThread(HANDLE, DWORD)
{
    return FALSE;
}

// ---------------------------------------------------------------------------
// Time
// ---------------------------------------------------------------------------
DWORD GetTickCount(void)
{
    return (DWORD)GetTickCount64();
}
ULONGLONG GetTickCount64(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (ULONGLONG)ts.tv_sec * 1000ULL + (ULONGLONG)(ts.tv_nsec / 1000000ULL);
}
BOOL QueryPerformanceCounter(LARGE_INTEGER* lpPerformanceCount)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    lpPerformanceCount->QuadPart = (LONGLONG)ts.tv_sec * 1000000000LL + ts.tv_nsec;
    return TRUE;
}
BOOL QueryPerformanceFrequency(LARGE_INTEGER* lpFrequency)
{
    lpFrequency->QuadPart = 1000000000LL;
    return TRUE;
}

static void tm_to_systemtime(const struct tm& tm, SYSTEMTIME* st)
{
    st->wYear = (WORD)(tm.tm_year + 1900);
    st->wMonth = (WORD)(tm.tm_mon + 1);
    st->wDayOfWeek = (WORD)tm.tm_wday;
    st->wDay = (WORD)tm.tm_mday;
    st->wHour = (WORD)tm.tm_hour;
    st->wMinute = (WORD)tm.tm_min;
    st->wSecond = (WORD)tm.tm_sec;
    st->wMilliseconds = 0;
}

void GetSystemTime(LPSYSTEMTIME lpSystemTime)
{
    time_t t = time(NULL);
    struct tm g;
    gmtime_r(&t, &g);
    tm_to_systemtime(g, lpSystemTime);
}
void GetLocalTime(LPSYSTEMTIME lpSystemTime)
{
    time_t t = time(NULL);
    struct tm l;
    localtime_r(&t, &l);
    tm_to_systemtime(l, lpSystemTime);
}
void GetSystemTimeAsFileTime(LPFILETIME ft)
{
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    ULONGLONG ticks = ((ULONGLONG)ts.tv_sec + 11644473600ULL) * 10000000ULL + (ULONGLONG)(ts.tv_nsec / 100);
    ft->dwLowDateTime = (DWORD)(ticks & 0xFFFFFFFF);
    ft->dwHighDateTime = (DWORD)(ticks >> 32);
}
BOOL SystemTimeToFileTime(const SYSTEMTIME* st, LPFILETIME ft)
{
    struct tm tm = {};
    tm.tm_year = st->wYear - 1900;
    tm.tm_mon = st->wMonth - 1;
    tm.tm_mday = st->wDay;
    tm.tm_hour = st->wHour;
    tm.tm_min = st->wMinute;
    tm.tm_sec = st->wSecond;
    time_t t = timegm(&tm);
    time_to_filetime(t, ft);
    return TRUE;
}
BOOL SystemTimeToTzSpecificLocalTime(LPVOID, const SYSTEMTIME* utc, LPSYSTEMTIME local)
{
    FILETIME ft;
    if (!SystemTimeToFileTime(utc, &ft))
        return FALSE;
    ULONGLONG ticks = ((ULONGLONG)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
    time_t t = (time_t)(ticks / 10000000ULL) - 11644473600LL;
    struct tm l;
    localtime_r(&t, &l);
    *local = *utc;
    local->wYear = (WORD)(l.tm_year + 1900);
    local->wMonth = (WORD)(l.tm_mon + 1);
    local->wDayOfWeek = (WORD)l.tm_wday;
    local->wDay = (WORD)l.tm_mday;
    local->wHour = (WORD)l.tm_hour;
    local->wMinute = (WORD)l.tm_min;
    local->wSecond = (WORD)l.tm_sec;
    return TRUE;
}

BOOL FileTimeToSystemTime(const FILETIME* ft, LPSYSTEMTIME st)
{
    ULONGLONG ticks = ((ULONGLONG)ft->dwHighDateTime << 32) | ft->dwLowDateTime;
    time_t t = (time_t)(ticks / 10000000ULL) - 11644473600LL;
    struct tm g;
    gmtime_r(&t, &g);
    tm_to_systemtime(g, st);
    st->wMilliseconds = (WORD)((ticks / 10000ULL) % 1000ULL);
    return TRUE;
}
BOOL FileTimeToLocalFileTime(const FILETIME* in, LPFILETIME out)
{
    ULONGLONG ticks = ((ULONGLONG)in->dwHighDateTime << 32) | in->dwLowDateTime;
    time_t t = (time_t)(ticks / 10000000ULL) - 11644473600LL;
    struct tm l;
    localtime_r(&t, &l);
    time_t lt = mktime(&l);
    time_to_filetime(lt - (time_t)(11644473600LL - 11644473600LL) + 0, out);
    // recompute correctly: convert local time back to UTC-based epoch with offset
    time_t now = time(NULL);
    struct tm ln, gn;
    localtime_r(&now, &ln);
    gmtime_r(&now, &gn);
    long offset = (long)(mktime(&ln) - mktime(&gn));
    time_to_filetime(t + offset, out);
    return TRUE;
}
BOOL LocalFileTimeToFileTime(const FILETIME* in, LPFILETIME out)
{
    ULONGLONG ticks = ((ULONGLONG)in->dwHighDateTime << 32) | in->dwLowDateTime;
    time_t t = (time_t)(ticks / 10000000ULL) - 11644473600LL;
    time_t now = time(NULL);
    struct tm ln, gn;
    localtime_r(&now, &ln);
    gmtime_r(&now, &gn);
    long offset = (long)(mktime(&ln) - mktime(&gn));
    time_to_filetime(t - offset, out);
    return TRUE;
}
BOOL CompareFileTime(const FILETIME* a, const FILETIME* b)
{
    ULONGLONG ta = ((ULONGLONG)a->dwHighDateTime << 32) | a->dwLowDateTime;
    ULONGLONG tb = ((ULONGLONG)b->dwHighDateTime << 32) | b->dwLowDateTime;
    if (ta < tb)
        return -1;
    if (ta > tb)
        return 1;
    return 0;
}
BOOL GetFileTime(HANDLE hFile, LPFILETIME ct, LPFILETIME at, LPFILETIME wt)
{
    XrHandle* h = as_handle<XrHandle>(hFile);
    if (!h || h->kind != XR_HANDLE_FILE)
        return FALSE;
    struct stat st;
    if (fstat(h->file.fd, &st) != 0)
        return FALSE;
    if (ct)
        time_to_filetime(st.st_ctime, ct);
    if (at)
        *at = stat_to_filetime(st.st_atim);
    if (wt)
        *wt = stat_to_filetime(st.st_mtim);
    return TRUE;
}
BOOL SetFileTime(HANDLE, const FILETIME*, const FILETIME*, const FILETIME*)
{
    return TRUE;
}

// ---------------------------------------------------------------------------
// Synchronization
// ---------------------------------------------------------------------------
void InitializeCriticalSection(LPCRITICAL_SECTION cs)
{
    pthread_mutexattr_t attr;
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(&cs->mutex, &attr);
    pthread_mutexattr_destroy(&attr);
}
BOOL InitializeCriticalSectionAndSpinCount(LPCRITICAL_SECTION cs, DWORD)
{
    InitializeCriticalSection(cs);
    return TRUE;
}
void DeleteCriticalSection(LPCRITICAL_SECTION cs)
{
    pthread_mutex_destroy(&cs->mutex);
}
void EnterCriticalSection(LPCRITICAL_SECTION cs)
{
    pthread_mutex_lock(&cs->mutex);
}
void LeaveCriticalSection(LPCRITICAL_SECTION cs)
{
    pthread_mutex_unlock(&cs->mutex);
}
BOOL TryEnterCriticalSection(LPCRITICAL_SECTION cs)
{
    return pthread_mutex_trylock(&cs->mutex) == 0;
}

void InitializeSRWLock(PSRWLOCK lock)
{
    pthread_rwlockattr_t attr;
    pthread_rwlockattr_init(&attr);
    pthread_rwlock_init(&lock->lock, &attr);
    pthread_rwlockattr_destroy(&attr);
}
void AcquireSRWLockExclusive(PSRWLOCK lock)
{
    pthread_rwlock_wrlock(&lock->lock);
}
void ReleaseSRWLockExclusive(PSRWLOCK lock)
{
    pthread_rwlock_unlock(&lock->lock);
}
void AcquireSRWLockShared(PSRWLOCK lock)
{
    pthread_rwlock_rdlock(&lock->lock);
}
void ReleaseSRWLockShared(PSRWLOCK lock)
{
    pthread_rwlock_unlock(&lock->lock);
}
BOOL TryAcquireSRWLockExclusive(PSRWLOCK lock)
{
    return pthread_rwlock_trywrlock(&lock->lock) == 0;
}
BOOL TryAcquireSRWLockShared(PSRWLOCK lock)
{
    return pthread_rwlock_tryrdlock(&lock->lock) == 0;
}

void InitializeConditionVariable(PCONDITION_VARIABLE cv)
{
    pthread_cond_init(&cv->cond, NULL);
}
BOOL SleepConditionVariableCS(PCONDITION_VARIABLE cv, PCRITICAL_SECTION cs, DWORD ms)
{
    if (ms == INFINITE)
        return pthread_cond_wait(&cv->cond, &cs->mutex) == 0;
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += ms / 1000;
    ts.tv_nsec += (ms % 1000) * 1000000L;
    if (ts.tv_nsec >= 1000000000L)
    {
        ts.tv_sec++;
        ts.tv_nsec -= 1000000000L;
    }
    return pthread_cond_timedwait(&cv->cond, &cs->mutex, &ts) == 0;
}
BOOL SleepConditionVariableSRW(PCONDITION_VARIABLE, PSRWLOCK, DWORD, ULONG)
{
    return FALSE;
}
void WakeConditionVariable(PCONDITION_VARIABLE cv)
{
    pthread_cond_signal(&cv->cond);
}
void WakeAllConditionVariable(PCONDITION_VARIABLE cv)
{
    pthread_cond_broadcast(&cv->cond);
}

HANDLE CreateMutexA(LPSECURITY_ATTRIBUTES, BOOL bInitialOwner, LPCSTR)
{
    XrHandle* h = new XrHandle();
    h->kind = XR_HANDLE_MUTEX;
    pthread_mutex_init(&h->mutex.mtx, NULL);
    h->mutex.locked = 0;
    if (bInitialOwner)
    {
        pthread_mutex_lock(&h->mutex.mtx);
        h->mutex.locked = 1;
    }
    return h;
}
BOOL ReleaseMutex(HANDLE hMutex)
{
    XrHandle* h = as_handle<XrHandle>(hMutex);
    if (!h || h->kind != XR_HANDLE_MUTEX)
        return FALSE;
    h->mutex.locked = 0;
    pthread_mutex_unlock(&h->mutex.mtx);
    return TRUE;
}
HANDLE CreateEventA(LPSECURITY_ATTRIBUTES, BOOL bManualReset, BOOL bInitialState, LPCSTR)
{
    XrHandle* h = new XrHandle();
    h->kind = XR_HANDLE_EVENT;
    pthread_mutex_init(&h->event.mtx, NULL);
    pthread_cond_init(&h->event.cond, NULL);
    h->event.manual_reset = bManualReset;
    h->event.signaled = bInitialState;
    return h;
}
BOOL SetEvent(HANDLE hEvent)
{
    XrHandle* h = as_handle<XrHandle>(hEvent);
    if (!h || h->kind != XR_HANDLE_EVENT)
        return FALSE;
    pthread_mutex_lock(&h->event.mtx);
    h->event.signaled = 1;
    if (h->event.manual_reset)
        pthread_cond_broadcast(&h->event.cond);
    else
        pthread_cond_signal(&h->event.cond);
    pthread_mutex_unlock(&h->event.mtx);
    return TRUE;
}
BOOL ResetEvent(HANDLE hEvent)
{
    XrHandle* h = as_handle<XrHandle>(hEvent);
    if (!h || h->kind != XR_HANDLE_EVENT)
        return FALSE;
    pthread_mutex_lock(&h->event.mtx);
    h->event.signaled = 0;
    pthread_mutex_unlock(&h->event.mtx);
    return TRUE;
}

static void* thread_trampoline(void* p)
{
    XrHandle* h = static_cast<XrHandle*>(p);
    h->thread.exit_code = (unsigned long)h->thread.fn(h->thread.arg);
    return NULL;
}

HANDLE CreateThread(LPSECURITY_ATTRIBUTES, SIZE_T, DWORD(__stdcall* start)(void*), LPVOID param, DWORD, LPDWORD lpThreadId)
{
    XrHandle* h = new XrHandle();
    h->kind = XR_HANDLE_THREAD;
    h->thread.fn = start;
    h->thread.arg = param;
    h->thread.started = 0;
    h->thread.joined = 0;
    h->thread.exit_code = 0;
    if (pthread_create(&h->thread.thread, NULL, thread_trampoline, h) != 0)
    {
        delete h;
        return NULL;
    }
    h->thread.started = 1;
    if (lpThreadId)
        *lpThreadId = (DWORD)(uintptr_t)h->thread.thread;
    return h;
}
DWORD ResumeThread(HANDLE)
{
    return 0;
}

namespace
{
    struct XrBeginThreadArg
    {
        void(__cdecl* start)(void*);
        void* arg;
    };
    static void* xr_beginthread_trampoline(void* p)
    {
        XrBeginThreadArg* a = static_cast<XrBeginThreadArg*>(p);
        a->start(a->arg);
        delete a;
        return NULL;
    }
    static DWORD __stdcall xr_beginthreadex_trampoline(void* p)
    {
        XrBeginThreadArg* a = static_cast<XrBeginThreadArg*>(p);
        unsigned(__stdcall * start)(void*) = (unsigned(__stdcall*)(void*))a->start;
        DWORD r = (DWORD)start(a->arg);
        delete a;
        return r;
    }
}

void _beginthread(void(__cdecl* start)(void*), unsigned stack_size, void* arglist)
{
    (void)stack_size;
    pthread_t t;
    XrBeginThreadArg* a = new XrBeginThreadArg{start, arglist};
    if (pthread_create(&t, NULL, xr_beginthread_trampoline, a) == 0)
        pthread_detach(t);
    else
        delete a;
}

uintptr_t _beginthreadex(void*, unsigned stack_size, unsigned(__stdcall* start)(void*), void* arglist, unsigned, unsigned* thrdaddr)
{
    (void)stack_size;
    XrHandle* h = new XrHandle();
    h->kind = XR_HANDLE_THREAD;
    XrBeginThreadArg* a = new XrBeginThreadArg;
    union
    {
        void(__cdecl* f)(void*);
        unsigned(__stdcall* g)(void*);
    } cast;
    cast.g = start;
    a->start = cast.f;
    a->arg = arglist;
    h->thread.fn = xr_beginthreadex_trampoline;
    h->thread.arg = a;
    h->thread.started = 0;
    h->thread.joined = 0;
    h->thread.exit_code = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    if (stack_size)
        pthread_attr_setstacksize(&attr, stack_size);
    int r = pthread_create(&h->thread.thread, &attr, thread_trampoline, h);
    pthread_attr_destroy(&attr);
    if (r != 0)
    {
        delete a;
        delete h;
        return 0;
    }
    h->thread.started = 1;
    if (thrdaddr)
        *thrdaddr = (unsigned)(uintptr_t)h->thread.thread;
    return (uintptr_t)h;
}
DWORD SuspendThread(HANDLE)
{
    return 0;
}

static DWORD wait_object(HANDLE obj, DWORD ms)
{
    XrHandle* h = as_handle<XrHandle>(obj);
    if (!h)
        return WAIT_FAILED;
    if (h->kind == XR_HANDLE_EVENT)
    {
        struct timespec deadline;
        if (ms != INFINITE)
        {
            clock_gettime(CLOCK_REALTIME, &deadline);
            deadline.tv_sec += ms / 1000;
            deadline.tv_nsec += (ms % 1000) * 1000000L;
            if (deadline.tv_nsec >= 1000000000L)
            {
                deadline.tv_sec++;
                deadline.tv_nsec -= 1000000000L;
            }
        }
        pthread_mutex_lock(&h->event.mtx);
        while (!h->event.signaled)
        {
            if (ms == INFINITE)
                pthread_cond_wait(&h->event.cond, &h->event.mtx);
            else
            {
                if (pthread_cond_timedwait(&h->event.cond, &h->event.mtx, &deadline) != 0)
                {
                    pthread_mutex_unlock(&h->event.mtx);
                    return WAIT_TIMEOUT;
                }
            }
        }
        if (!h->event.manual_reset)
            h->event.signaled = 0;
        pthread_mutex_unlock(&h->event.mtx);
        return WAIT_OBJECT_0;
    }
    if (h->kind == XR_HANDLE_MUTEX)
    {
        if (pthread_mutex_lock(&h->mutex.mtx) != 0)
            return WAIT_FAILED;
        h->mutex.locked = 1;
        return WAIT_OBJECT_0;
    }
    if (h->kind == XR_HANDLE_THREAD)
    {
        if (h->thread.started && !h->thread.joined)
        {
            pthread_join(h->thread.thread, NULL);
            h->thread.joined = 1;
        }
        return WAIT_OBJECT_0;
    }
    return WAIT_FAILED;
}

DWORD WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds)
{
    return wait_object(hHandle, dwMilliseconds);
}
DWORD WaitForMultipleObjects(DWORD nCount, const HANDLE* lpHandles, BOOL bWaitAll, DWORD dwMilliseconds)
{
    if (bWaitAll)
    {
        for (DWORD i = 0; i < nCount; ++i)
            if (wait_object(lpHandles[i], dwMilliseconds) != WAIT_OBJECT_0)
                return WAIT_TIMEOUT;
        return WAIT_OBJECT_0;
    }
    ULONGLONG start = GetTickCount64();
    for (;;)
    {
        for (DWORD i = 0; i < nCount; ++i)
        {
            if (wait_object(lpHandles[i], 0) == WAIT_OBJECT_0)
                return WAIT_OBJECT_0 + i;
        }
        if (dwMilliseconds != INFINITE && GetTickCount64() - start >= dwMilliseconds)
            return WAIT_TIMEOUT;
        Sleep(1);
    }
}

void OutputDebugStringA(LPCSTR s)
{
    if (s)
        fprintf(stderr, "%s", s);
}
void OutputDebugStringW(LPCWSTR s)
{
    if (s)
        fwprintf(stderr, L"%ls", s);
}
int MessageBoxA(HWND, LPCSTR text, LPCSTR caption, UINT)
{
    fprintf(stderr, "[MessageBox] %s: %s\n", caption ? caption : "", text ? text : "");
    return IDOK;
}
int MessageBoxW(HWND, LPCWSTR text, LPCWSTR caption, UINT)
{
    fwprintf(stderr, L"[MessageBox] %ls: %ls\n", caption ? caption : L"", text ? text : L"");
    return IDOK;
}

// ---------------------------------------------------------------------------
// Memory
// ---------------------------------------------------------------------------
HGLOBAL GlobalAlloc(UINT uFlags, SIZE_T dwBytes)
{
    void* p = (uFlags & 0x40) ? calloc(1, dwBytes) : malloc(dwBytes); // GHND | GMEM_ZEROINIT
    return p;
}
HGLOBAL GlobalFree(HGLOBAL hMem)
{
    free(hMem);
    return NULL;
}
LPVOID GlobalLock(HGLOBAL hMem)
{
    return hMem;
}
BOOL GlobalUnlock(HGLOBAL)
{
    return TRUE;
}
HLOCAL LocalAlloc(UINT, SIZE_T uBytes)
{
    return malloc(uBytes);
}
HLOCAL LocalFree(HLOCAL hMem)
{
    free(hMem);
    return nullptr;
}
static char g_dummy_heap;
HANDLE GetProcessHeap(void)
{
    return &g_dummy_heap;
}
LPVOID HeapAlloc(HANDLE, DWORD dwFlags, SIZE_T dwBytes)
{
    return (dwFlags & 8) ? calloc(1, dwBytes) : malloc(dwBytes); // HEAP_ZERO_MEMORY
}
BOOL HeapFree(HANDLE, DWORD, LPVOID lpMem)
{
    free(lpMem);
    return TRUE;
}
LPVOID HeapReAlloc(HANDLE, DWORD, LPVOID lpMem, SIZE_T dwBytes)
{
    return realloc(lpMem, dwBytes);
}
SIZE_T HeapSize(HANDLE, DWORD, LPCVOID lpMem)
{
    return malloc_usable_size((void*)lpMem);
}
LPVOID VirtualAlloc(LPVOID lpAddress, SIZE_T dwSize, DWORD, DWORD)
{
    void* p = mmap(lpAddress, dwSize, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    return p == MAP_FAILED ? NULL : p;
}
BOOL VirtualFree(LPVOID lpAddress, SIZE_T dwSize, DWORD)
{
    return munmap(lpAddress, dwSize) == 0;
}
BOOL VirtualProtect(LPVOID, SIZE_T, DWORD, PDWORD)
{
    return TRUE;
}

BOOL GetProcessAffinityMask(HANDLE, PDWORD_PTR procMask, PDWORD_PTR sysMask)
{
    cpu_set_t set;
    CPU_ZERO(&set);
    if (sched_getaffinity(0, sizeof(set), &set) == 0)
    {
        DWORD_PTR m = 0;
        for (int i = 0; i < CPU_SETSIZE; ++i)
            if (CPU_ISSET(i, &set))
                m |= (DWORD_PTR)1 << i;
        *procMask = m;
        *sysMask = m;
        return TRUE;
    }
    *procMask = 1;
    *sysMask = 0xFF;
    return TRUE;
}
BOOL SetProcessAffinityMask(HANDLE, DWORD_PTR mask)
{
    cpu_set_t set;
    CPU_ZERO(&set);
    for (int i = 0; i < 64; ++i)
        if (mask & ((DWORD_PTR)1 << i))
            CPU_SET(i, &set);
    return sched_setaffinity(0, sizeof(set), &set) == 0;
}
DWORD_PTR SetThreadAffinityMask(HANDLE, DWORD_PTR mask)
{
    cpu_set_t set;
    CPU_ZERO(&set);
    for (int i = 0; i < 64; ++i)
        if (mask & ((DWORD_PTR)1 << i))
            CPU_SET(i, &set);
    sched_setaffinity(0, sizeof(set), &set);
    return mask;
}
void GetSystemInfo(LPSYSTEM_INFO si)
{
    memset(si, 0, sizeof(*si));
    si->wProcessorArchitecture = 9; // AMD64
    si->dwPageSize = 4096;
    si->dwAllocationGranularity = 65536;
    si->dwNumberOfProcessors = (DWORD)sysconf(_SC_NPROCESSORS_ONLN);
    si->dwActiveProcessorMask = ((DWORD_PTR)1 << si->dwNumberOfProcessors) - 1;
}
DWORD GetCurrentProcessorNumber(void)
{
    return (DWORD)sched_getcpu();
}

// ---------------------------------------------------------------------------
// Strings
// ---------------------------------------------------------------------------
int MultiByteToWideChar(UINT CodePage, DWORD dwFlags, LPCSTR lpMultiByteStr, int cbMultiByte, LPWSTR lpWideCharStr, int cchWideChar)
{
    (void)CodePage;
    (void)dwFlags;
    if (!lpMultiByteStr)
        return 0;
    if (cbMultiByte == -1)
        cbMultiByte = (int)strlen(lpMultiByteStr) + 1;
    mbstate_t st;
    memset(&st, 0, sizeof(st));
    int count = 0;
    size_t pos = 0;
    while (pos < (size_t)cbMultiByte)
    {
        wchar_t wc;
        size_t r = mbrtowc(&wc, lpMultiByteStr + pos, (size_t)cbMultiByte - pos, &st);
        if (r == (size_t)-1 || r == (size_t)-2)
        {
            wc = (wchar_t)(unsigned char)lpMultiByteStr[pos];
            r = 1;
            memset(&st, 0, sizeof(st));
        }
        if (lpWideCharStr)
        {
            if (count < cchWideChar)
                lpWideCharStr[count] = wc;
        }
        count++;
        pos += r;
        if (r == 0 || wc == 0)
            break;
    }
    if (cchWideChar == 0 || count > cchWideChar)
        return cchWideChar == 0 ? count : 0;
    return count;
}

int WideCharToMultiByte(UINT CodePage, DWORD dwFlags, LPCWSTR lpWideCharStr, int cchWideChar, LPSTR lpMultiByteStr, int cbMultiByte, LPCSTR, BOOL*)
{
    (void)CodePage;
    (void)dwFlags;
    if (!lpWideCharStr)
        return 0;
    if (cchWideChar == -1)
        cchWideChar = (int)wcslen(lpWideCharStr) + 1;
    mbstate_t st;
    memset(&st, 0, sizeof(st));
    int count = 0;
    for (int i = 0; i < cchWideChar; ++i)
    {
        char buf[MB_LEN_MAX];
        wchar_t wc = lpWideCharStr[i];
        size_t r = wcrtomb(buf, wc, &st);
        if (r == (size_t)-1)
        {
            buf[0] = (char)(wc & 0xFF);
            r = 1;
            memset(&st, 0, sizeof(st));
        }
        if (lpMultiByteStr)
        {
            for (size_t k = 0; k < r; ++k)
            {
                if (count < cbMultiByte)
                    lpMultiByteStr[count] = buf[k];
                count++;
            }
        }
        else
            count += (int)r;
        if (wc == 0)
            break;
    }
    if (cbMultiByte == 0)
        return count;
    if (count > cbMultiByte)
        return 0;
    return count;
}

LONG InterlockedIncrement(volatile LONG* p)
{
    return __atomic_add_fetch(p, 1, __ATOMIC_SEQ_CST);
}
LONG InterlockedDecrement(volatile LONG* p)
{
    return __atomic_sub_fetch(p, 1, __ATOMIC_SEQ_CST);
}
LONG InterlockedExchange(volatile LONG* p, LONG v)
{
    return __atomic_exchange_n(p, v, __ATOMIC_SEQ_CST);
}
LONG InterlockedCompareExchange(volatile LONG* p, LONG e, LONG c)
{
    LONG expected = c;
    __atomic_compare_exchange_n(p, &expected, e, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
    return expected;
}
LONG InterlockedExchangeAdd(volatile LONG* p, LONG v)
{
    return __atomic_fetch_add(p, v, __ATOMIC_SEQ_CST);
}
LONGLONG InterlockedIncrement64(volatile LONGLONG* p)
{
    return __atomic_add_fetch(p, 1, __ATOMIC_SEQ_CST);
}
LONGLONG InterlockedDecrement64(volatile LONGLONG* p)
{
    return __atomic_sub_fetch(p, 1, __ATOMIC_SEQ_CST);
}

BOOL IsBadReadPtr(const void* lp, UINT_PTR)
{
    return lp == NULL;
}
BOOL IsBadWritePtr(LPVOID lp, UINT_PTR)
{
    return lp == NULL;
}
BOOL IsBadCodePtr(FARPROC lpfn)
{
    return lpfn == NULL;
}

// ---------------------------------------------------------------------------
// Clipboard / misc
// ---------------------------------------------------------------------------
static char* g_clipboard = NULL;
BOOL OpenClipboard(HWND)
{
    return TRUE;
}
BOOL CloseClipboard(void)
{
    return TRUE;
}
BOOL EmptyClipboard(void)
{
    free(g_clipboard);
    g_clipboard = NULL;
    return TRUE;
}
HANDLE SetClipboardData(UINT, HANDLE hMem)
{
    free(g_clipboard);
    g_clipboard = strdup((const char*)hMem);
    return hMem;
}
HANDLE GetClipboardData(UINT)
{
    return g_clipboard;
}
HWND GetActiveWindow(void)
{
    return NULL;
}
HWND GetForegroundWindow(void)
{
    return NULL;
}
long CoInitializeEx(LPVOID, DWORD)
{
    return 0;
}
void CoUninitialize(void)
{
}

BOOL GetVersionExA(LPOSVERSIONINFOA vi)
{
    struct utsname u;
    uname(&u);
    vi->dwMajorVersion = 10;
    vi->dwMinorVersion = 0;
    vi->dwBuildNumber = 19045;
    vi->dwPlatformId = 2;
    strcpy(vi->szCSDVersion, u.release);
    return TRUE;
}
BOOL GlobalMemoryStatusEx(LPMEMORYSTATUSEX ms)
{
    ms->ullTotalPhys = (ULONGLONG)sysconf(_SC_PHYS_PAGES) * sysconf(_SC_PAGESIZE);
    ms->ullAvailPhys = ms->ullTotalPhys / 2;
    return TRUE;
}
DWORD GetLogicalDrives(void)
{
    return 1;
}
UINT GetDriveTypeA(LPCSTR)
{
    return 3;
} // DRIVE_FIXED
BOOL GetDiskFreeSpaceExA(LPCSTR path, ULARGE_INTEGER* freeAvail, ULARGE_INTEGER* total, ULARGE_INTEGER* totalFree)
{
    struct statvfs st;
    if (statvfs(path && path[0] ? path : "/", &st) != 0)
        return FALSE;
    ULONGLONG b = (ULONGLONG)st.f_frsize;
    if (freeAvail)
        freeAvail->QuadPart = b * (ULONGLONG)st.f_bavail;
    if (total)
        total->QuadPart = b * (ULONGLONG)st.f_blocks;
    if (totalFree)
        totalFree->QuadPart = b * (ULONGLONG)st.f_bfree;
    return TRUE;
}
HANDLE CreateFileMappingA(HANDLE hFile, LPSECURITY_ATTRIBUTES, DWORD flProtect, DWORD, DWORD, LPCSTR)
{
    XrHandle* f = as_handle<XrHandle>(hFile);
    if (!f || f->kind != XR_HANDLE_FILE)
        return NULL;
    struct stat st;
    if (fstat(f->file.fd, &st) != 0)
        return NULL;
    int prot = (flProtect == PAGE_READONLY) ? PROT_READ : (PROT_READ | PROT_WRITE);
    void* addr = mmap(NULL, (size_t)st.st_size, prot, MAP_PRIVATE, f->file.fd, 0);
    if (addr == MAP_FAILED)
        addr = mmap(NULL, (size_t)st.st_size, PROT_READ, MAP_PRIVATE, f->file.fd, 0);
    if (addr == MAP_FAILED)
        return NULL;
    XrHandle* h = new XrHandle();
    h->kind = XR_HANDLE_MAP;
    h->map.addr = addr;
    h->map.size = (size_t)st.st_size;
    h->map.fd = f->file.fd;
    return h;
}
LPVOID MapViewOfFile(HANDLE h, DWORD, DWORD offHigh, DWORD offLow, SIZE_T bytesToMap)
{
    XrHandle* m = as_handle<XrHandle>(h);
    if (!m || m->kind != XR_HANDLE_MAP)
        return NULL;
    uint64_t offset = ((uint64_t)offHigh << 32) | (uint64_t)offLow;
    if (offset >= m->map.size)
        return NULL;
    size_t avail = m->map.size - (size_t)offset;
    if (bytesToMap != 0 && bytesToMap < avail)
        avail = bytesToMap;
    (void)avail;
    return (char*)m->map.addr + (size_t)offset;
}
BOOL UnmapViewOfFile(LPCVOID addr)
{
    // Can't know size from address alone; caller should CloseHandle. Leak-free path via handle is nonstandard.
    (void)addr;
    return TRUE;
}

#endif // !_WIN32
