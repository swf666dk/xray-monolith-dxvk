file(GLOB XRCDB_SRCS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
list(FILTER XRCDB_SRCS EXCLUDE REGEX ".*/[Ss]tdAfx\\.cpp$")

list(FILTER XRCDB_SRCS EXCLUDE REGEX ".*/cl_raypick\\.cpp$")

add_library(xrCDB STATIC ${XRCDB_SRCS})

target_include_directories(xrCDB PUBLIC
    ${XR_PLATFORM_DIR}/compat_include
    ${XR_PLATFORM_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${XR_SRC_DIR}
    ${XR_SRC_DIR}/Include
    ${XR_SRC_DIR}/xrCore
    "${XR_SRC_DIR}/3rd party"
)

target_compile_definitions(xrCDB PUBLIC
    _MT
    PURE_ALLOC
    _M_AMD64=1
    XRCDB_EXPORTS
)

target_link_libraries(xrCDB PUBLIC xrCore)
