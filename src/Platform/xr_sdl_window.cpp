#ifndef _WIN32

#include "xr_sdl_window.h"

#include <SDL.h>
#include <atomic>
#include <cstdio>
#include <cstring>

namespace xr
{
    namespace sdl
    {
        static bool g_video_initialized = false;
        static std::atomic<bool> g_quit_requested{false};

        bool InitVideo()
        {
            if (g_video_initialized)
                return true;
            if (SDL_InitSubSystem(SDL_INIT_VIDEO) != 0)
            {
                fprintf(stderr, "[xr-sdl] SDL_InitSubSystem(VIDEO) failed: %s\n", SDL_GetError());
                return false;
            }
            g_video_initialized = true;
            SDL_SetHint(SDL_HINT_VIDEO_MINIMIZE_ON_FOCUS_LOSS, "0");
            setenv("DXVK_WSI_DRIVER", "SDL2", 0);
            return true;
        }

        void ShutdownVideo()
        {
            if (g_video_initialized)
            {
                SDL_QuitSubSystem(SDL_INIT_VIDEO);
                g_video_initialized = false;
            }
        }

        SDL_Window* CreateWindow(const char* title, int width, int height, bool resizable)
        {
            if (!InitVideo())
                return nullptr;
            Uint32 flags = SDL_WINDOW_HIDDEN | SDL_WINDOW_VULKAN;
            if (resizable)
                flags |= SDL_WINDOW_RESIZABLE;
            SDL_Window* w = SDL_CreateWindow(title ? title : "X-Ray", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                             width, height, flags);
            if (!w)
                fprintf(stderr, "[xr-sdl] SDL_CreateWindow failed: %s\n", SDL_GetError());
            return w;
        }

        void DestroyWindow(SDL_Window* window)
        {
            if (window)
                SDL_DestroyWindow(window);
        }

        void SetWindowGeometry(SDL_Window* window, int x, int y, int width, int height,
                               bool fullscreen, bool borderless)
        {
            if (!window)
                return;
            if (fullscreen)
            {
                SDL_SetWindowBordered(window, SDL_FALSE);
                SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP);
                SDL_ShowWindow(window);
            }
            else
            {
                SDL_SetWindowFullscreen(window, 0);
                SDL_SetWindowBordered(window, borderless ? SDL_FALSE : SDL_TRUE);
                SDL_SetWindowSize(window, width, height);
                SDL_ShowWindow(window);
                if (borderless)
                {
                    SDL_SetWindowPosition(window, x, y);
                }
                else
                {
                    // Center the whole window (client area + decorations) on its display.
                    int top = 0, left = 0, bottom = 0, right = 0;
                    int bres = SDL_GetWindowBordersSize(window, &top, &left, &bottom, &right);
                    if (bres != 0)
                        top = left = bottom = right = 0;
                    SDL_Rect bounds{};
                    int display = SDL_GetWindowDisplayIndex(window);
                    if (display < 0 || SDL_GetDisplayBounds(display, &bounds) != 0)
                    {
                        bounds.x = 0;
                        bounds.y = 0;
                        bounds.w = width + left + right;
                        bounds.h = height + top + bottom;
                    }
                    const int cx = bounds.x + (bounds.w - (width + left + right)) / 2 + left;
                    const int cy = bounds.y + (bounds.h - (height + top + bottom)) / 2 + top;
                    SDL_SetWindowPosition(window, cx, cy);
                }
            }
        }

        void GetClientSize(SDL_Window* window, int* width, int* height)
        {
            int w = 0, h = 0;
            if (window)
                SDL_GetWindowSize(window, &w, &h);
            if (width)
                *width = w;
            if (height)
                *height = h;
        }

        void GetWindowGeometry(SDL_Window* window, int* x, int* y, int* width, int* height)
        {
            int px = 0, py = 0, w = 0, h = 0;
            if (window)
            {
                SDL_GetWindowPosition(window, &px, &py);
                SDL_GetWindowSize(window, &w, &h);
            }
            if (x)
                *x = px;
            if (y)
                *y = py;
            if (width)
                *width = w;
            if (height)
                *height = h;
        }

        void SetWindowTitle(SDL_Window* window, const char* title)
        {
            if (window && title)
                SDL_SetWindowTitle(window, title);
        }

        void GetDisplayMode(int* width, int* height, int* refresh_hz)
        {
            SDL_DisplayMode mode{};
            if (InitVideo() && SDL_GetCurrentDisplayMode(0, &mode) == 0)
            {
                if (width)
                    *width = mode.w;
                if (height)
                    *height = mode.h;
                if (refresh_hz)
                    *refresh_hz = mode.refresh_rate > 0 ? mode.refresh_rate : 60;
                return;
            }
            if (width)
                *width = 1280;
            if (height)
                *height = 720;
            if (refresh_hz)
                *refresh_hz = 60;
        }

        void GetDisplayOrigin(int* x, int* y)
        {
            SDL_Rect bounds{};
            if (InitVideo() && SDL_GetDisplayBounds(0, &bounds) == 0)
            {
                if (x)
                    *x = bounds.x;
                if (y)
                    *y = bounds.y;
                return;
            }
            if (x)
                *x = 0;
            if (y)
                *y = 0;
        }

        void SetCursorVisible(bool visible)
        {
            SDL_ShowCursor(visible ? SDL_ENABLE : SDL_DISABLE);
        }

        void SetRelativeMouse(SDL_Window* window, bool enabled)
        {
            SDL_SetRelativeMouseMode(enabled ? SDL_TRUE : SDL_FALSE);
            if (window && enabled)
                SDL_SetWindowGrab(window, SDL_TRUE);
            else if (window)
                SDL_SetWindowGrab(window, SDL_FALSE);
        }

        void RequestQuit()
        {
            g_quit_requested.store(true);
        }
        bool QuitRequested()
        {
            return g_quit_requested.load();
        }
        void ResetQuit()
        {
            g_quit_requested.store(false);
        }

        bool PollEvent(EventResult& out)
        {
            out = EventResult{};
            SDL_Event ev;
            if (SDL_PollEvent(&ev) == 0)
                return false;

            switch (ev.type)
            {
            case SDL_QUIT:
                out.quit = true;
                return true;
            case SDL_WINDOWEVENT:
                if (ev.window.event == SDL_WINDOWEVENT_FOCUS_GAINED)
                    out.focus_gained = true;
                else if (ev.window.event == SDL_WINDOWEVENT_FOCUS_LOST)
                    out.focus_lost = true;
                else if (ev.window.event == SDL_WINDOWEVENT_SIZE_CHANGED ||
                         ev.window.event == SDL_WINDOWEVENT_RESIZED)
                {
                    out.resized = true;
                    out.new_width = ev.window.data1;
                    out.new_height = ev.window.data2;
                }
                return true;
            case SDL_TEXTINPUT:
                out.has_text = true;
                strncpy(out.text, ev.text.text, sizeof(out.text) - 1);
                return true;
            case SDL_MOUSEWHEEL:
                out.has_wheel = true;
                out.wheel_y = ev.wheel.y;
                return true;
            default:
                return true;
            }
        }

    } // namespace sdl
} // namespace xr

#endif // !_WIN32
