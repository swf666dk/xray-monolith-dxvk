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
            *_reserved += memory_info.RegionSize;
            break;
        case MEM_COMMIT:
            *_committed += memory_info.RegionSize;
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
}

size_t xrMemory::mem_usage(bool assert)
{
    (void)assert;
    // Heap walking is a Windows-specific CRT facility; return 0 on POSIX.
    return 0;
}
