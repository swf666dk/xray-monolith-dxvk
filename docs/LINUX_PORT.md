# Linux port (DXVK / Vulkan)

Native Linux build of X-Ray Monolith. The original R4 Direct3D 11 renderer is
kept and executed through **DXVK Native** on Vulkan, with **vkd3d-utils**
providing `D3DCompile` (HLSL compilation) and shared DirectX headers.
The port targets offline single-player (Anomaly / GAMMA style game data).
Multiplayer / DirectPlay is not implemented on Linux.

## Requirements

- Linux x86-64 with a working Vulkan driver
- Clang (tested with Clang 19; MSVC-specific code is adapted for Clang)
- CMake >= 3.20 and `pkg-config`
- System libraries: SDL2, OpenAL, libogg, libvorbis, libtheora, libjpeg
- DXVK Native built/installed to a prefix (headers + `libdxvk_d3d11.so`,
  `libdxvk_dxgi.so`)
- vkd3d built/installed to a prefix (`vkd3d-utils`)

The build defaults `XR_DXVK_ROOT` to `/tmp/dxvk-install` and `XR_VKD3D_ROOT` to
`/tmp/vkd3d-install`; override them with `-DXR_DXVK_ROOT=...` and
`-DXR_VKD3D_ROOT=...`.

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ \
  -DXR_DXVK_ROOT=/tmp/dxvk-install \
  -DXR_VKD3D_ROOT=/tmp/vkd3d-install
cmake --build build --target xray_monolith_dxvk -j$(nproc)
```

The executable is `build/xray_monolith_dxvk`. The SDL windowing smoke test is
built as `xr_sdl_smoke`; run it against an X11 or Wayland display.

## Run

Start the binary from the game directory (the one containing `gamedata/`):

```bash
cd /path/to/Anomaly
LD_LIBRARY_PATH=/tmp/dxvk-install/lib:/tmp/vkd3d-install/lib \
SDL_VIDEODRIVER=x11 DXVK_WSI_DRIVER=SDL2 DXVK_LOG_LEVEL=error \
/path/to/build/xray_monolith_dxvk
```

`DXVK_WSI_DRIVER=SDL2` is also set by the executable at startup. The executable
has an rpath pointing at the DXVK/vkd3d prefix libs used at configure time.

## Architecture / source map

- `CMakeLists.txt`, `src/*/CMakeLists.txt` — Linux build of `xrCore`,
  `xrEngine`, `xrGame`, `xrSound`, `xrPhysics`, `xrCDB`, `xrParticles`,
  `xrXMLParser`, `xrNetServer`, `xrCPU_Pipe`, vendored third-party libraries,
  and the `xray_monolith_dxvk` executable.
- `src/Platform/` — POSIX/SDL2 compatibility layer:
  - `xr_win32_compat.h/.cpp` — Win32 API subset used by the engine (files,
    threads, synchronization, timers, registry/console stubs, memory mapping,
    string helpers and MSVC CRT functions).
  - `compat_include/` — shim headers for Windows-only includes
    (`windows.h`, DirectInput/DirectPlay/D3D9 types, `ppl.h`, etc.).
  - `xr_sdl_window.h/.cpp` — SDL2 window, display mode, client geometry and
    event/quit handling.
  - `xr_ppl_compat.h` — portable `concurrency::` primitives (events, task
    groups, concurrent containers, `parallel_for`).
  - `xr_device_bridge.cpp`, `xr_main_anchor.cpp`, `xr_icu_ode_stubs.cpp`,
    `xr_crypto_stubs.cpp` — bridge/stub translation units for the Linux link.
- `src/xrEngine/Xr_input_linux.cpp`, `MonitorList_linux.cpp` — SDL2 input and
  monitor enumeration for the engine.
- `src/xrCore/cpu_topology_linux.cpp`, `xrDebug_linux.cpp` — Linux CPU
  topology and `xrDebug` implementation (backtrace/stderr instead of Windows
  SEH/BugTrap/dbghelp).
- `src/Layers/xrRenderDXVK/` — build target for the original R4/DX10/DX11
  renderer sources with DXVK/vkd3d headers and small D3DX shims:
  - `compat_include/D3DX*.h`, `D3DCompiler.h`, `d3dx_compat.h` — D3DX/D3DCompile
    shims backed by vkd3d-utils.
  - `dxvk_d3dx.cpp`, `dxvk_stubs.cpp`, `dxvk_imgui_impl.cpp`,
    `dxvk_upscaler_stubs.cpp` — D3DX helper implementation, Windows/upscaler
    stubs, ImGui D3D11 backend glue.
- `src/Layers/xrRenderPC_R4/`, `src/Layers/xrRenderDX10/`,
  `src/Layers/xrRender/` — original renderer code, adapted for Clang/Linux and
  DXVK (main-thread guard, state caches, shader compilation, etc.).
- `src/xrNetServer/NET_Stubs.cpp` — offline stubs replacing the DirectPlay
  network client/server.
- `tests/sdl_smoke.cpp` — SDL windowing smoke test.
- `gamedata/scripts/game_relations.script` — fixed faction relation ordering.

## Portability changes

- Include paths with wrong case or backslashes fixed repo-wide for
  case-sensitive filesystems.
- Clang/MSVC compatibility fixes: dependent `typename`/`template`/`this->`,
  `if constexpr` instead of nested explicit template specializations, guarded
  SEH (`__try`/`__except`) blocks, portable `__super`/delegate helpers.
- Windows-only optional integrations (Discord, Streamline/Reflex, FSR3
  upscaler, AVI playback, XInput, DirectPlay) are stubbed or disabled on Linux.
- Runtime fixes for the Linux/DXVK port:
  - compiled-in `renderer renderer_r4` is selected before an optional
    `user.ltx` is loaded, so terrain renders on a fresh config;
  - windowed mode uses SDL client geometry and a valid backbuffer on reset,
    and windows are centered accounting for decorations;
  - argument evaluation order fix in rain roof collision;
  - faction relation ordering fix from `game_relations.ltx`;
  - snork attack animation guard (`eAnimUndefined` out-of-range crash).

## Known limitations

- Offline single-player only; DirectPlay/multiplayer networking is stubbed.
- Windows-specific optional features (Discord Rich Presence, NVIDIA
  Reflex/Streamline, FSR3 upscaler, some overlays/tools) are no-ops.
- The shader cache is regenerated on first run (DXVK/vkd3d compilation).
- DirectInput is replaced by SDL2 input; controller support is limited to what
  the SDL path provides.
