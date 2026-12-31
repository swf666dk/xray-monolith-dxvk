#include "stdafx.h"
#include <malloc.h>
#include <errno.h>

XRCORE_API void vminfo(size_t* _free, size_t* reserved, size_t* committed)
{
    *_free = 0;
    *reserved = 0;
    *committed = 0;
#ifdef _WIN32
    MEMORY_BASIC_INFORMATION memory_info;
    memory_info.BaseAddress = 0;
    while (VirtualQuery(memory_info.BaseAddress, &memory_info, sizeof(memory_info)))
    {
        switch (memory_info.State)
        {
        case MEM_FREE:
            *_free += memory_info.RegionSize;
            break;
        case MEM_RESERVE:
            *reserved += memory_info.RegionSize;
            break;
        case MEM_COMMIT:
            *committed += memory_info.RegionSize;
            break;
        }
        memory_info.BaseAddress = (char*)memory_info.BaseAddress + memory_info.RegionSize;
    }
#else
    // Approximate using /proc/self/statm (pages): size resident shared text lib data dt
    FILE* f = fopen("/proc/self/statm", "r");
    if (f)
    {
        unsigned long size_pages = 0, resident_pages = 0;
        if (fscanf(f, "%lu %lu", &size_pages, &resident_pages) == 2)
        {
            long page = sysconf(_SC_PAGESIZE);
            *committed = resident_pages * page;
            *reserved = size_pages * page;
            *_free = 0;
        }
        fclose(f);
    }
#endif
}

xrCriticalSection mem_lock;
XRCORE_API void log_vminfo()
{
#ifdef _WIN32
    mem_lock.Enter();
    __try
    {
        PROF_EVENT("log_vminfo", PROF_CAT(Debug));
        size_t w_free, w_reserved, w_committed;
        vminfo(&w_free, &w_reserved, &w_committed);
        Msg(
            "* [win32]: free[%lld K], reserved[%lld K], committed[%lld K]",
            w_free / 1024,
            w_reserved / 1024,
            w_committed / 1024);
    }
    __finally
    {
        mem_lock.Leave();
    }
#else
    mem_lock.Enter();
    {
        PROF_EVENT("log_vminfo", PROF_CAT(Debug));
        size_t w_free, w_reserved, w_committed;
        vminfo(&w_free, &w_reserved, &w_committed);
        Msg(
            "* [memory]: free[%lld K], reserved[%lld K], committed[%lld K]",
            (long long)w_free / 1024,
            (long long)w_reserved / 1024,
            (long long)w_committed / 1024);
    }
    mem_lock.Leave();
#endif
}

size_t xrMemory::mem_usage(bool assert)
{
#ifdef _WIN32
    size_t bytesUsed = 0;
    mem_lock.Enter();
    __try
    {
        PROF_EVENT("mem_usage", PROF_CAT(Debug));
        // The walk runs without HeapLock and other threads allocate meanwhile, so a failed or faulting walk starts over
        const int max_walks = 3;
        int status = _HEAPOK;
        for (int walk = 0; walk < max_walks; ++walk)
        {
            _HEAPINFO hinfo = {};
            bytesUsed = 0;
            __try
            {
                while ((status = _heapwalk(&hinfo)) == _HEAPOK)
                {
                    if (hinfo._useflag == _USEDENTRY)
                        bytesUsed += hinfo._size;
                }
            }
            __except (EXCEPTION_EXECUTE_HANDLER)
            {
                status = _HEAPBADNODE;
            }
            if (status == _HEAPEND || status == _HEAPEMPTY)
                break;
        }
        if (status != _HEAPEND && status != _HEAPEMPTY)
        {
            if (assert)
                Msg("! [x-ray]: heap walk failed %d times, last status %d, process heap stats unavailable", max_walks, status);
            bytesUsed = 0;
        }
    }
    __finally
    {
        mem_lock.Leave();
    }
    return bytesUsed;
#else
    (void)assert;
    // Heap walking is a Windows-specific CRT facility; return 0 on POSIX.
    return 0;
#endif
}
