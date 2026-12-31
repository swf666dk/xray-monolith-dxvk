file(GLOB XRSOUND_SRCS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
list(FILTER XRSOUND_SRCS EXCLUDE REGEX ".*/stdafx\\.cpp$")

list(FILTER XRSOUND_SRCS EXCLUDE REGEX ".*/guids\\.cpp$")
list(FILTER XRSOUND_SRCS EXCLUDE REGEX ".*/NotificationClient\\.cpp$")

add_library(xrSound STATIC ${XRSOUND_SRCS})

target_include_directories(xrSound PUBLIC
    ${XR_PLATFORM_DIR}/compat_include
    ${XR_PLATFORM_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${XR_SRC_DIR}
    ${XR_SRC_DIR}/Include
    ${XR_SRC_DIR}/xrCore
    "${XR_SRC_DIR}/3rd party"
    "${XR_SRC_DIR}/3rd party/OpenAL-new/include"
    ${XR_SRC_DIR}/../sdk/include/ogg
    ${XR_SRC_DIR}/../sdk/include/vorbis
    ${XR_SRC_DIR}/../sdk/include/theora
)

target_compile_definitions(xrSound PUBLIC
    _MT
    PURE_ALLOC
    _M_AMD64=1
    AL_LIBTYPE_STATIC
)

target_link_libraries(xrSound PUBLIC xrCore)
