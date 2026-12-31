file(GLOB_RECURSE XRPHYSICS_SRCS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
list(FILTER XRPHYSICS_SRCS EXCLUDE REGEX ".*/[Ss]td[Aa]fx\\.cpp$")
list(FILTER XRPHYSICS_SRCS EXCLUDE REGEX ".*/dcTriListCollider\\.cpp$")

add_library(xrPhysics STATIC ${XRPHYSICS_SRCS})

target_include_directories(xrPhysics PUBLIC
    ${XR_PLATFORM_DIR}/compat_include
    ${XR_PLATFORM_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${XR_SRC_DIR}
    ${XR_SRC_DIR}/Include
    ${XR_SRC_DIR}/xrCore
    ${XR_SRC_DIR}/xrCDB
    "${XR_SRC_DIR}/3rd party"
    "${XR_SRC_DIR}/3rd party/ode/include"
)

target_compile_definitions(xrPhysics PUBLIC
    _MT
    PURE_ALLOC
    _M_AMD64=1
    dSINGLE
    MSVC
)

target_compile_definitions(xrPhysics PRIVATE XRPHYSICS_EXPORTS)
target_link_libraries(xrPhysics PUBLIC xrCore xrCDB)
