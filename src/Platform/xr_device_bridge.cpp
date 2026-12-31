// Minimal Linux implementation of the xrCore -> engine device bridge.
// HUD/world conversions are identity until they are wired to the engine render device.
#include "xr_win32_compat.h"
#include "xrDeviceBridge.h"

void xrDevice_hud_to_world(Fvector&)
{
}
void xrDevice_world_to_hud(Fvector&)
{
}
void xrDevice_hud_to_world_dir(Fvector&)
{
}
void xrDevice_world_to_hud_dir(Fvector&)
{
}
void xrDevice_hud_to_world(Fmatrix&)
{
}
void xrDevice_cam_to_world(Fmatrix&)
{
}
void xrDevice_world_to_hud(Fmatrix&)
{
}
void xrDevice_hud_to_world(Fmatrix&, Fmatrix&)
{
}
u32 xrDevice_time_delta()
{
    return 0;
}
