file(GLOB ODE_SRCS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/ode/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/ode/src/*.c"
)
list(FILTER ODE_SRCS EXCLUDE REGEX ".*/export-dif\\.cpp$")
list(FILTER ODE_SRCS EXCLUDE REGEX ".*/testing\\.cpp$")
add_library(ode STATIC ${ODE_SRCS})
target_include_directories(ode PUBLIC
    ${XR_PLATFORM_DIR}
    ${XR_PLATFORM_DIR}/compat_include
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/ode/src
)
target_compile_definitions(ode PUBLIC
    dSINGLE
    dTRIMESH_ENABLED
    dTRIMESH_OPCODE
    dTRIMESH_GIMPACT=0
)
target_compile_definitions(ode PRIVATE _MT PURE_ALLOC _M_AMD64=1 MSVC _cdecl= __forceinline=inline)
target_compile_options(ode PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:-include${XR_PLATFORM_DIR}/xr_win32_compat.h>")
