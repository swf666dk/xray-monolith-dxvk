#pragma once
// SDL2 windowing layer for the Linux port of X-Ray Monolith.
// On Windows the engine keeps using native Win32 windowing code.
#ifndef _WIN32

#include <cstdint>

struct SDL_Window;

namespace xr
{
    namespace sdl
    {
        bool InitVideo();
        void ShutdownVideo();

        SDL_Window* CreateWindow(const char* title, int width, int height, bool resizable);
        void DestroyWindow(SDL_Window* window);

        // Applies position/size and fullscreen/borderless state.
        void SetWindowGeometry(SDL_Window* window, int x, int y, int width, int height,
                               bool fullscreen, bool borderless);
        void GetClientSize(SDL_Window* window, int* width, int* height);
        void GetWindowGeometry(SDL_Window* window, int* x, int* y, int* width, int* height);
        void SetWindowTitle(SDL_Window* window, const char* title);

        // Primary display metrics (used before/at device creation).
        void GetDisplayMode(int* width, int* height, int* refresh_hz);
        void GetDisplayOrigin(int* x, int* y);

        // Cursor / mouse capture for game input.
        void SetCursorVisible(bool visible);
        void SetRelativeMouse(SDL_Window* window, bool enabled);

        // Quit request, set by the engine's application event handler.
        void RequestQuit();
        bool QuitRequested();
        void ResetQuit();

        // Event translation helpers return true when the event was consumed.
        struct EventResult
        {
            bool quit = false;
            bool focus_gained = false;
            bool focus_lost = false;
            bool resized = false;
            int new_width = 0;
            int new_height = 0;
            bool has_text = false;
            char text[32] = {};
            bool has_wheel = false;
            int wheel_y = 0;
        };

        // Polls one SDL event and translates it into engine-level notifications.
        bool PollEvent(EventResult& out);

    } // namespace sdl
} // namespace xr

#endif // !_WIN32
