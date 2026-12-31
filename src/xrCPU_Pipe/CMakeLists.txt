add_library(xrCPU_Pipe STATIC
    PLC.cpp
    ttapi.cpp
    xrCPU_Pipe.cpp
    xrSkin2W.cpp
    xrSkin2W_SSE.cpp
    xrSkin2W_thread.cpp
)
target_include_directories(xrCPU_Pipe PUBLIC
    ${XR_PLATFORM_DIR}/compat_include
    ${XR_PLATFORM_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${XR_SRC_DIR}
    ${XR_SRC_DIR}/Include
    ${XR_SRC_DIR}/xrCore
    "${XR_SRC_DIR}/3rd party"
)
target_compile_definitions(xrCPU_Pipe PUBLIC _MT PURE_ALLOC _M_AMD64=1 XRCPU_PIPE_EXPORTS ENGINE_API= ECORE_API= DLL_API=)
target_link_libraries(xrCPU_Pipe PUBLIC xrCore)
