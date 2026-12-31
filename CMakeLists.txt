cmake_minimum_required(VERSION 3.20)
project(xray_monolith_linux CXX C)

# Linux port of X-Ray Monolith (initial bring-up: xrCore).
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fpermissive -fno-operator-names -Wno-unknown-pragmas -Wno-write-strings -Wno-deprecated-declarations -Wno-narrowing -msse4.2 -mavx -Wno-invalid-offsetof -Wno-reorder")
set(CMAKE_CXX_FLAGS_RELEASE "-O2 -DNDEBUG")
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")

set(XR_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(XR_PLATFORM_DIR ${XR_SRC_DIR}/Platform)

add_subdirectory(src/xrCore)

add_library(xrPlatformExtras STATIC
    src/Platform/xr_icu_ode_stubs.cpp
    src/Platform/xr_device_bridge.cpp
    src/Platform/xr_crypto_stubs.cpp
)
target_include_directories(xrPlatformExtras PRIVATE
    src/Platform/compat_include
    src/Platform
    "src/3rd party/icu/include"
)
target_compile_definitions(xrPlatformExtras PRIVATE _MT PURE_ALLOC _M_AMD64=1 ENGINE_API= ECORE_API= DLL_API=)
target_link_libraries(xrPlatformExtras PUBLIC xrCore)

add_subdirectory(src/xrEngine)

add_subdirectory(src/xrXMLParser)
add_subdirectory(src/xrParticles)
add_subdirectory(src/xrCDB)
add_subdirectory(src/xrSound)

add_subdirectory(src/xrPhysics)

add_subdirectory("src/3rd party/imgui")
add_subdirectory("src/3rd party/giflib")
add_subdirectory("src/3rd party/cximage")
add_subdirectory("src/3rd party/lua-extensions")

# Vendored LuaJIT 2.1
add_subdirectory("src/3rd party/luajit-2")
add_library(luajit ALIAS luajit_vendor)
add_subdirectory("src/3rd party/luabind")
add_subdirectory("src/3rd party/ode")

add_subdirectory(src/Layers/xrRenderDXVK)

add_subdirectory(src/xrCPU_Pipe)

add_subdirectory(src/xrNetServer)
add_subdirectory(src/xrGame)

# Linux port: original R4 D3D11 renderer translated to Vulkan via DXVK Native,
# with vkd3d-utils providing D3DCompile.
add_executable(xray_monolith_dxvk
    src/Platform/xr_main_anchor.cpp
)
target_compile_definitions(xray_monolith_dxvk PRIVATE XR_DXVK_RENDERER=1)
target_link_directories(xray_monolith_dxvk PRIVATE
    ${XR_DXVK_ROOT}/lib
    ${XR_VKD3D_ROOT}/lib
)
target_link_libraries(xray_monolith_dxvk PRIVATE
    -Wl,--start-group
    xrGame xrNetServer xrRenderDXVK xrEngine xrPhysics xrCDB xrSound xrParticles
    xrXMLParser xrCPU_Pipe xrPlatformExtras xrCore imgui giflib ode luabind luajit
    cximage lua_extensions
    -Wl,--end-group
    ${SDL2_LIBRARIES} openal vorbisfile vorbis ogg theora jpeg pthread dl m
    dxvk_d3d11 dxvk_dxgi vkd3d-utils
)
set_target_properties(xray_monolith_dxvk PROPERTIES
    BUILD_RPATH "${XR_DXVK_ROOT}/lib;${XR_VKD3D_ROOT}/lib"
)
target_link_options(xray_monolith_dxvk PRIVATE "-Wl,--disable-new-dtags")
