// Anchor translation unit for the Linux executable target.
// The actual entry point (main) lives in xrEngine/x_ray.cpp.
#ifdef XR_DXVK_RENDERER
#include <cstdlib>
namespace
{
    struct XrDxvkEnvInit
    {
        XrDxvkEnvInit()
        {
            setenv("DXVK_WSI_DRIVER", "SDL2", 0);
        }
    } g_xr_dxvk_env_init;
}
#endif
