file(GLOB LUABIND_SRCS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/luabind/src/*.cpp")
add_library(luabind STATIC ${LUABIND_SRCS})
target_include_directories(luabind PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/luabind/src
    "${XR_SRC_DIR}/3rd party/luajit-2/src"
    ${XR_SRC_DIR}/../sdk/include
)
target_compile_definitions(luabind PUBLIC
    LUABIND_BUILDING
    LUABIND_NO_EXCEPTIONS
    _HAS_ITERATOR_DEBUGGING=0
)
target_compile_definitions(luabind PRIVATE _MT PURE_ALLOC _M_AMD64=1 __cdecl= _cdecl=)
target_link_libraries(luabind PUBLIC luajit)
