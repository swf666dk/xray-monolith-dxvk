// Linux implementation of CPU topology helpers (Windows version uses HybridDetect).
#ifndef _WIN32
#include "stdafx.h"
#include "cpuid.h"
#include <unistd.h>
#include <sched.h>

namespace CPU
{
    void DetectTopology(_processor_info& processor)
    {
        memset(&processor.topology, 0, sizeof(processor.topology));
        long n = sysconf(_SC_NPROCESSORS_ONLN);
        if (n < 1)
            n = 1;
        processor.topology.cores_available = true;
        processor.topology.n_threads = (unsigned)n;
        processor.topology.n_cores = (unsigned)n;
        processor.topology.n_groups = 1;
    }

    void LogTopology(const _processor_info& processor)
    {
        Msg("* CPU topology (Linux): %u logical processors", (unsigned)processor.topology.n_threads);
    }

    unsigned GetProcessThreadCount()
    {
        long n = sysconf(_SC_NPROCESSORS_ONLN);
        return n < 1 ? 0 : (unsigned)n;
    }
}
#endif

namespace CPU
{
    void ApplyAffinity(_processor_info& processor, bool disabled)
    {
        // Windows processor-group affinity planning is not ported yet; on Linux the
        // scheduler decides unless the user pins the process externally (taskset).
        (void)processor;
        (void)disabled;
    }
}
