file(GLOB XRPARTICLES_SRCS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
list(FILTER XRPARTICLES_SRCS EXCLUDE REGEX ".*/stdafx\\.cpp$")

add_library(xrParticles STATIC ${XRPARTICLES_SRCS})

target_include_directories(xrParticles PUBLIC
    ${XR_PLATFORM_DIR}/compat_include
    ${XR_PLATFORM_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${XR_SRC_DIR}
    ${XR_SRC_DIR}/Include
    ${XR_SRC_DIR}/xrCore
    "${XR_SRC_DIR}/3rd party"
)

target_compile_definitions(xrParticles PUBLIC
    _MT
    PURE_ALLOC
    _M_AMD64=1
    XR_PARTICLES_EXPORTS
)

target_link_libraries(xrParticles PUBLIC xrCore)
