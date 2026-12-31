# xrEngine for Linux (bring-up)
file(GLOB XRENGINE_SRCS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
list(FILTER XRENGINE_SRCS EXCLUDE REGEX ".*/stdafx\\.cpp$")
list(FILTER XRENGINE_SRCS EXCLUDE REGEX ".*/xr_input_xinput\\.cpp$")
list(FILTER XRENGINE_SRCS EXCLUDE REGEX ".*/Device_wndproc\\.cpp$")
list(FILTER XRENGINE_SRCS EXCLUDE REGEX ".*/Text_Console_WndProc\\.cpp$")
list(FILTER XRENGINE_SRCS EXCLUDE REGEX ".*/Xr_input\\.cpp$")
list(FILTER XRENGINE_SRCS EXCLUDE REGEX ".*/tntQAVI\\.cpp$")
list(FILTER XRENGINE_SRCS EXCLUDE REGEX ".*/Text_Console\\.cpp$")
list(FILTER XRENGINE_SRCS EXCLUDE REGEX ".*/MonitorList\\.cpp$")

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)

list(APPEND XRENGINE_SRCS ${XR_PLATFORM_DIR}/xr_sdl_window.cpp)

add_library(xrEngine STATIC ${XRENGINE_SRCS})

target_include_directories(xrEngine PUBLIC
    ${XR_PLATFORM_DIR}/compat_include
    ${XR_PLATFORM_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${XR_SRC_DIR}
    ${XR_SRC_DIR}/Include
    ${XR_SRC_DIR}/Include/xrAPI
    ${XR_SRC_DIR}/xrCore
    ${XR_SRC_DIR}/xrSound
    ${XR_SRC_DIR}/xrCDB
    "${XR_SRC_DIR}/3rd party"
    "${XR_SRC_DIR}/3rd party/luabind"
    "${XR_SRC_DIR}/3rd party/luajit-2/src"
    "${XR_SRC_DIR}/3rd party/imgui"
    "${XR_SRC_DIR}/3rd party/icu/include"
    "${XR_SRC_DIR}/3rd party/implot"
    "${XR_SRC_DIR}/3rd party/giflib"
    "${XR_SRC_DIR}/3rd party/OpenAL-new/include"
    ${XR_SRC_DIR}/../sdk/include
    ${XR_SRC_DIR}/../sdk/include/ogg
    ${XR_SRC_DIR}/../sdk/include/theora
    ${XR_SRC_DIR}/../sdk/include/vorbis
    ${XR_SRC_DIR}/../sdk/include/jpeg
    ${XR_SRC_DIR}/../sdk/include/dxsdk
)

target_include_directories(xrEngine PUBLIC ${SDL2_INCLUDE_DIRS})
target_compile_definitions(xrEngine PUBLIC
    _MT
    PURE_ALLOC
    _M_AMD64=1
    ENGINE_BUILD
    STATIC_RENDERER_R4
    AL_LIBTYPE_STATIC
)

target_link_libraries(xrEngine PUBLIC xrCore imgui giflib ${SDL2_LIBRARIES})

if(EXISTS "${XR_SRC_DIR}/3rd party/imgui/imgui.cpp")
    # imgui sources are compiled by the engine project on Windows too
endif()


# Headless smoke test for the SDL2 windowing layer
add_executable(xr_sdl_smoke
    ${CMAKE_CURRENT_SOURCE_DIR}/../../tests/sdl_smoke.cpp
    ${XR_PLATFORM_DIR}/xr_sdl_window.cpp
)
target_include_directories(xr_sdl_smoke PRIVATE ${XR_PLATFORM_DIR} ${SDL2_INCLUDE_DIRS})
target_link_libraries(xr_sdl_smoke PRIVATE ${SDL2_LIBRARIES})
