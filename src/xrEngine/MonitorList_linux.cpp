// Linux stub for monitor enumeration (Windows version uses cfgmgr32 + HMONITOR topology).
#include "stdafx.h"
#include "MonitorList.h"

ENGINE_API xr_token* vid_monitor_token = nullptr;
ENGINE_API xr_string vid_monitor_name;
ENGINE_API volatile LONG g_monitor_list_dirty = 0;

static HMONITOR g_startup_monitor = nullptr;

ENGINE_API void fill_vid_monitor_list()
{
}
ENGINE_API void free_vid_monitor_list()
{
    vid_monitor_token = nullptr;
}
ENGINE_API void refresh_vid_monitor_list()
{
}
ENGINE_API HMONITOR ResolveSelectedMonitor()
{
    return nullptr;
}
