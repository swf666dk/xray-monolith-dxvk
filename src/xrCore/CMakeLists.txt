# xrCore for Linux (initial bring-up)
set(XRCORE_SOURCES
    clsid.cpp
    _compressed_normal.cpp
    cpuid.cpp
    cpu_topology.cpp
    cpu_topology_linux.cpp
    crc32.cpp
    DateTime.cpp
    dump_string.cpp
    file_stream_reader.cpp
    FileSystem.cpp
    FS.cpp
    FTimer.cpp
    LocatorAPI_auth.cpp
    LocatorAPI.cpp
    LocatorAPI_defs.cpp
    Lock.cpp
    log.cpp
    LzHuf.cpp
    lzo_compressor.cpp
    _math.cpp
    memory_allocation_stats.cpp
    memory_monitor.cpp
    memory_usage.cpp
    mezz_stringbuffer.cpp
    Model.cpp
    NET_utils.cpp
    os_clipboard.cpp
    ppmd_compressor.cpp
    rt_compressor9.cpp
    rt_compressor.cpp
    rt_lzo1x_1.cpp
    rt_lzo1x_9x.cpp
    rt_lzo1x_d1.cpp
    rt_lzo1x_d2.cpp
    rt_lzo1x_d3.cpp
    rt_lzo_init.cpp
    ScopeLock.cpp
    ShaderSourceCRC.cpp
    _sphere.cpp
    _std_extensions.cpp
    stream_reader.cpp
    string_concatenations.cpp
    xrCore.cpp
    xrDebug_linux.cpp
    Xr_ini.cpp
    xrMemory_align.cpp
    xrMemory.cpp
    xrMemory_debug.cpp
    xrMemory_POOL.cpp
    xrMemory_pso_Copy.cpp
    xrMemory_pso_Fill32.cpp
    xrMemory_pso_Fill.cpp
    xrMemory_subst_msvc.cpp
    xrParams.cpp
    xr_shared.cpp
    xrsharedmem.cpp
    xrstring.cpp
    xrSyncronize.cpp
    xr_trims.cpp
    ${XR_PLATFORM_DIR}/xr_win32_compat.cpp
)

add_library(xrCore STATIC ${XRCORE_SOURCES})

target_include_directories(xrCore PUBLIC
    ${XR_PLATFORM_DIR}/compat_include
    ${XR_PLATFORM_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${XR_SRC_DIR}
    ${XR_SRC_DIR}/Include
    "${XR_SRC_DIR}/3rd party"
)

target_compile_definitions(xrCore PUBLIC
    _MT
    PURE_ALLOC
    _M_AMD64=1
    LINUX=1
)

target_compile_definitions(xrCore PRIVATE
    XRCORE_EXPORTS
)

target_link_libraries(xrCore PUBLIC pthread dl)
