set(LUAEXT_SRCS
    base.cpp
    script_additional_libs.cpp
    luapanda.cpp
    lfs.c
    lmarshal.c
    luasocket/auxiliar.c
    luasocket/buffer.c
    luasocket/compat.c
    luasocket/except.c
    luasocket/inet.c
    luasocket/io.c
    luasocket/luasocket.c
    luasocket/mime.c
    luasocket/options.c
    luasocket/select.c
    luasocket/tcp.c
    luasocket/timeout.c
    luasocket/udp.c
    luasocket/usocket.c
)
add_library(lua_extensions STATIC ${LUAEXT_SRCS})
target_include_directories(lua_extensions PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/luasocket
    ${XR_SRC_DIR}/3rd party/luajit-2/src
    ${XR_SRC_DIR}/xrCore
    ${XR_SRC_DIR}
    ${XR_PLATFORM_DIR}/compat_include
    ${XR_PLATFORM_DIR}
)
target_compile_definitions(lua_extensions PUBLIC
    _MT PURE_ALLOC _M_AMD64=1
)
target_link_libraries(lua_extensions PUBLIC luajit)
