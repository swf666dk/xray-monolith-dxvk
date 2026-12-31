# X-Ray Monolith — Linux / DXVK Port

> **Warning:** this fork was **vibe-coded** (written with the help of an AI assistant) and is **completely untested**. The code is provided **as is**, with no warranties of usability, stability, save compatibility, or data safety. Expect freezes, crashes, graphics and physics bugs, progress loss, and other issues. Make backups.

This repository is a fork of [themrdemonized/xray-monolith](https://github.com/themrdemonized/xray-monolith) with a native Linux port. The original R4 Direct3D 11 renderer is preserved and executed on Vulkan through **DXVK Native**; HLSL compilation is provided by **vkd3d-utils** (`D3DCompile`).

The port targets offline single-player with Anomaly 1.5.3 / GAMMA-style `gamedata`. Multiplayer and DirectPlay are not supported.

The original upstream README is preserved in [README_ORIGINAL.md](README_ORIGINAL.md).

## What the port includes

- POSIX/Win32 compatibility layer in `src/Platform/` plus SDL2 windowing/input.
- CMake build of all libraries and the `xray_monolith_dxvk` executable with Clang.
- `src/Layers/xrRenderDXVK/` — D3DX/D3DCompile shims and glue around DXVK Native.
- Include-path fixes for case-sensitive filesystems, Clang compatibility, and Linux guards around Windows-specific code.
- Asynchronous task pool for `task_group`/`parallel_for` in `src/Platform/xr_ppl_compat.h` (without it the MT renderer deadlocked on event waits).
- Small fixes: select the compiled-in `renderer_r4` before loading optional `user.ltx`, windowed-mode reset and centering, rain roof collision, and faction relation ordering.

The original Windows solution (`src/engine.sln` / `src/engine-vs2026.sln`) is still present; a Windows build should remain possible, but it has not been verified in this fork.

## Limitations and known issues

- **Completely untested.** Only level loading and a short walk around the game were checked on Linux; a full playthrough, story, saves, level transitions, cutscenes, and mods were not tested.
- Offline single-player only; DirectPlay/network code is replaced with stubs.
- Discord Rich Presence, NVIDIA Streamline/Reflex, FSR3 upscaling, AVI playback, and some Windows integrations are disabled or stubbed.
- The installed `gamedata` may be missing some SSFX/engine shaders — the engine substitutes `stub_default`, so those effects may not render.
- ODE warnings (`LCP internal error`, `mass must be > 0`) and Anomaly/GAMMA script/data errors are possible.
- The asynchronous logger may not flush the tail of the log when the game exits.
- Only X11 was tested (NVIDIA Vulkan driver). Native Wayland and other GPUs/drivers were not tested.

## Build requirements

### System

- Linux x86-64 with a working Vulkan driver and Vulkan loader.
- **Clang** (tested with Clang 19; other versions are untested), C++17.
- CMake >= 3.20 and `pkg-config`.
- `make` or `ninja`.
- System libraries and headers:
  - SDL2 (`sdl2`)
  - OpenAL (`openal`)
  - libogg, libvorbis, libvorbisfile, libtheora
  - libjpeg
  - pthread, libdl, libm (usually already present)

Debian/Ubuntu example:

```bash
sudo apt install \
  clang cmake pkg-config make \
  libsdl2-dev libopenal-dev \
  libogg-dev libvorbis-dev libtheora-dev libjpeg-dev \
  libvulkan1 vulkan-tools
```

A working window-system Vulkan driver is required (Mesa RADV/Intel or NVIDIA). `vulkaninfo` should show a working GPU.

### DXVK Native and vkd3d

The project does not build DXVK or vkd3d itself; provide their installed prefixes.

**DXVK Native** (for example from [doitsujin/dxvk](https://github.com/doitsujin/dxvk), native build):

`XR_DXVK_ROOT` must contain at least:

```text
$XR_DXVK_ROOT/include/native/directx/
$XR_DXVK_ROOT/include/native/windows/
$XR_DXVK_ROOT/lib/libdxvk_d3d11.so*
$XR_DXVK_ROOT/lib/libdxvk_dxgi.so*
```

**vkd3d** with `vkd3d-utils` (for example from [wine-mirror/vkd3d](https://github.com/wine-mirror/vkd3d)):

`XR_VKD3D_ROOT/lib/` must contain:

```text
libvkd3d-utils.so*
libvkd3d.so*
libvkd3d-shader.so*
```

If the prefixes are not in `/tmp/dxvk-install` and `/tmp/vkd3d-install`, pass them via `-DXR_DXVK_ROOT=...` and `-DXR_VKD3D_ROOT=...`. These paths are baked into the executable RPATH.

## Building

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_C_COMPILER=clang \
  -DCMAKE_CXX_COMPILER=clang++ \
  -DXR_DXVK_ROOT=/path/to/dxvk-native \
  -DXR_VKD3D_ROOT=/path/to/vkd3d

cmake --build build --target xray_monolith_dxvk -j"$(nproc)"
```

The executable is `build/xray_monolith_dxvk`.

Full build (including the `xr_sdl_smoke` SDL smoke test):

```bash
cmake --build build -j"$(nproc)"
```

## Running

You need an installed Anomaly/GAMMA game directory (with `gamedata/`, `fsgame.ltx`, etc.). Run the binary from the game root:

```bash
cd /path/to/Anomaly

LD_LIBRARY_PATH="/path/to/dxvk-native/lib:/path/to/vkd3d/lib:${LD_LIBRARY_PATH:-}" \
SDL_VIDEODRIVER=x11 \
DXVK_WSI_DRIVER=SDL2 \
DXVK_LOG_LEVEL=error \
/path/to/xray-monolith/build/xray_monolith_dxvk
```

- The executable also sets `DXVK_WSI_DRIVER=SDL2` at startup, but setting it explicitly is harmless.
- If the DXVK/vkd3d prefixes have not changed since CMake configuration, `LD_LIBRARY_PATH` may be unnecessary thanks to RPATH.
- For X11, make sure `DISPLAY` points to a working display. Fully headless/no-display execution is not supported.
- `SDL_VIDEODRIVER=dummy` cannot render; run `xr_sdl_smoke` with X11 as well.
- The game config is stored/updated in `appdata/user.ltx`; if settings break, delete it (it will be recreated with `renderer_r4` as the default renderer).
- Game log: `appdata/logs/xray_<user>.log`; stdout/stderr go to the launching terminal.

## Troubleshooting

- `error while loading shared libraries: libdxvk_d3d11.so.0` — check `LD_LIBRARY_PATH` and the DXVK/vkd3d prefixes; reconfigure with the correct `XR_DXVK_ROOT`/`XR_VKD3D_ROOT`.
- No window or a crash while creating it — check `DISPLAY`, `SDL_VIDEODRIVER=x11`, and the Vulkan driver (`vulkaninfo`).
- Strange artifacts/crashes after shader updates — try deleting the Anomaly/GAMMA shader cache and restarting the game.
- `DX10: ... is missing. Replace with stub_default` warnings mean the corresponding shader files are absent from `gamedata`; this is not a crash, but the effect will be disabled.

## Origin and license

Based on X-Ray Monolith / X-Ray 1.6.02 / Call of Chernobyl and community S.T.A.L.K.E.R. work. The original engine is used in S.T.A.L.K.E.R. Call of Pripyat (GSC Game World); modifications are allowed for non-commercial use only. See `License.txt` and the upstream repository [themrdemonized/xray-monolith](https://github.com/themrdemonized/xray-monolith).

This fork and its Linux/DXVK port are provided **as is**, without warranties; use at your own risk.
