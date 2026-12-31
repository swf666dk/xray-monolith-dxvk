file(GLOB XRNETSERVER_SRCS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
list(FILTER XRNETSERVER_SRCS EXCLUDE REGEX ".*/stdafx\\.cpp$")
list(FILTER XRNETSERVER_SRCS EXCLUDE REGEX ".*/NET_Client\\.cpp$")
list(FILTER XRNETSERVER_SRCS EXCLUDE REGEX ".*/NET_Server\\.cpp$")
add_library(xrNetServer STATIC ${XRNETSERVER_SRCS})
target_include_directories(xrNetServer PUBLIC
    ${XR_PLATFORM_DIR}/compat_include
    ${XR_PLATFORM_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${XR_SRC_DIR}
    ${XR_SRC_DIR}/Include
    ${XR_SRC_DIR}/xrCore
    ${XR_SRC_DIR}/xrEngine
)
target_compile_definitions(xrNetServer PUBLIC
    _MT PURE_ALLOC _M_AMD64=1 XRNETSERVER_EXPORTS
)
target_link_libraries(xrNetServer PUBLIC xrCore)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(xrNetServer PRIVATE -fms-extensions -fdelayed-template-parsing)
endif()
