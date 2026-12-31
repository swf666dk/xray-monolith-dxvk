// Headless smoke test for the SDL2 windowing layer (run with SDL_VIDEODRIVER=dummy).
#include "xr_sdl_window.h"
#include <SDL.h>
#include <cstdio>

int main()
{
    if (!xr::sdl::InitVideo())
    {
        fprintf(stderr, "InitVideo failed\n");
        return 1;
    }
    SDL_Window* w = xr::sdl::CreateWindow("xr sdl smoke", 320, 200, true);
    if (!w)
    {
        fprintf(stderr, "CreateWindow failed\n");
        return 2;
    }
    xr::sdl::SetWindowGeometry(w, 16, 16, 320, 200, false, false);
    int cw = 0, ch = 0;
    xr::sdl::GetClientSize(w, &cw, &ch);

    int dw = 0, dh = 0, hz = 0;
    xr::sdl::GetDisplayMode(&dw, &dh, &hz);
    xr::sdl::GetDisplayOrigin(&dw, &dh);

    xr::sdl::RequestQuit();
    bool quit = xr::sdl::QuitRequested();
    xr::sdl::ResetQuit();
    xr::sdl::DestroyWindow(w);
    xr::sdl::ShutdownVideo();

    printf("sdl smoke: client=%dx%d quit=%d\n", cw, ch, (int)quit);
    return (cw == 320 && ch == 200 && quit) ? 0 : 3;
}
