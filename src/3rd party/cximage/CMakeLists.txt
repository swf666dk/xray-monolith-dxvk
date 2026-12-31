file(GLOB CXIMAGE_SRCS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
add_library(cximage STATIC ${CXIMAGE_SRCS})

target_include_directories(cximage PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${XR_PLATFORM_DIR}/compat_include
    ${XR_PLATFORM_DIR}
    ${XR_SRC_DIR}/xrCore
    ${XR_SRC_DIR}
)

target_compile_definitions(cximage PUBLIC
    _MT
    PURE_ALLOC
    _M_AMD64=1
)

target_link_libraries(cximage PUBLIC jpeg m)
