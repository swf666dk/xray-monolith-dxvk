file(GLOB_RECURSE XRGAME_SRCS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cxx"
    "${XR_SRC_DIR}/xrServerEntities/*.cpp"
    "${XR_SRC_DIR}/xrServerEntities/*.c"
    "${XR_SRC_DIR}/xrServerEntities/*.cxx"
)
list(FILTER XRGAME_SRCS EXCLUDE REGEX ".*/[Ss]td[Aa]fx\\.cpp$")
list(FILTER XRGAME_SRCS EXCLUDE REGEX ".*/gamespy/.*")
list(FILTER XRGAME_SRCS EXCLUDE REGEX ".*/os_clipboard\\.cpp$")
list(FILTER XRGAME_SRCS EXCLUDE REGEX ".*/ai/monsters/rats/ai_rat_fsm\\.cpp$")
list(FILTER XRGAME_SRCS EXCLUDE REGEX ".*/debug_make_final_test\\.cpp$")
list(FILTER XRGAME_SRCS EXCLUDE REGEX ".*/DynamicHeightMap\\.cpp$")
list(FILTER XRGAME_SRCS EXCLUDE REGEX ".*/static_cast_checked_test\\.cpp$")
list(FILTER XRGAME_SRCS EXCLUDE REGEX ".*/doug_lea_memory_allocator\\.c$")

add_library(xrGame STATIC ${XRGAME_SRCS})

target_include_directories(xrGame PUBLIC
    ${XR_PLATFORM_DIR}/compat_include
    ${XR_PLATFORM_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${XR_SRC_DIR}/xrServerEntities
    ${XR_SRC_DIR}
    ${XR_SRC_DIR}/Include
    ${XR_SRC_DIR}/Include/xrAPI
    ${XR_SRC_DIR}/xrCore
    ${XR_SRC_DIR}/xrEngine
    ${XR_SRC_DIR}/xrCDB
    ${XR_SRC_DIR}/xrSound
    ${XR_SRC_DIR}/xrPhysics
    ${XR_SRC_DIR}/xrParticles
    ${XR_SRC_DIR}/xrXMLParser
    ${XR_SRC_DIR}/xrNetServer
    ${XR_SRC_DIR}/Layers/xrRender
    ${XR_SRC_DIR}/Layers/xrRenderPC_R4
    "${XR_SRC_DIR}/3rd party"
    "${XR_SRC_DIR}/3rd party/luabind"
    "${XR_SRC_DIR}/3rd party/luajit-2/src"
    "${XR_SRC_DIR}/3rd party/imgui"
    "${XR_SRC_DIR}/3rd party/implot"
    "${XR_SRC_DIR}/3rd party/giflib"
    "${XR_SRC_DIR}/3rd party/cximage"
    "${XR_SRC_DIR}/3rd party/OpenAL-new/include"
    "${XR_SRC_DIR}/3rd party/icu/include"
    "${XR_SRC_DIR}/3rd party/ode/include"
    ${SDL2_INCLUDE_DIRS}
    ${XR_SRC_DIR}/../sdk/include
    ${XR_SRC_DIR}/../sdk/include/ogg
    ${XR_SRC_DIR}/../sdk/include/theora
    ${XR_SRC_DIR}/../sdk/include/vorbis
    ${XR_SRC_DIR}/../sdk/include/jpeg
    ${XR_SRC_DIR}/../sdk/include/dxsdk
    ${XR_SRC_DIR}/../sdk/include/OpenAutomate
)

target_compile_definitions(xrGame PUBLIC
    _MT
    PURE_ALLOC
    _M_AMD64=1
    dSINGLE
    MSVC
    XRGAME_EXPORTS
    ENGINE_API=
    ECORE_API=
    DLL_API=
    XRAPI_EXPORTS
    AL_LIBTYPE_STATIC
)

target_link_libraries(xrGame PUBLIC xrPlatformExtras xrCore xrEngine xrCDB xrSound xrPhysics xrParticles xrXMLParser xrCPU_Pipe imgui giflib ode luabind luajit cximage lua_extensions xrNetServer)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(xrGame PRIVATE -fms-extensions -fdelayed-template-parsing)
endif()
