# Vendored LuaJIT 2.1 (x64 Linux) built from the source tree:
# host tools minilua -> dynasm -> buildvm -> generated defs + lj_vm.S.
set(LJ_DIR ${CMAKE_CURRENT_SOURCE_DIR})
set(LJ_SRC ${LJ_DIR}/src)
set(LJ_GEN ${CMAKE_CURRENT_BINARY_DIR}/gen)
file(MAKE_DIRECTORY ${LJ_GEN}/jit)

enable_language(ASM)

add_executable(lj_minilua ${LJ_SRC}/host/minilua.c)
target_link_libraries(lj_minilua PRIVATE m)

set(LJ_DASM_FLAGS -D P64 -D ENDIAN_LE -D JIT -D FFI -D UNIX)

add_custom_command(
    OUTPUT ${LJ_GEN}/buildvm_arch.h
    COMMAND $<TARGET_FILE:lj_minilua> ${LJ_DIR}/dynasm/dynasm.lua ${LJ_DASM_FLAGS}
            -o ${LJ_GEN}/buildvm_arch.h ${LJ_SRC}/vm_x86.dasc
    DEPENDS lj_minilua ${LJ_SRC}/vm_x86.dasc ${LJ_DIR}/dynasm/dynasm.lua
    COMMENT "Generating LuaJIT buildvm_arch.h"
)

add_executable(lj_buildvm
    ${LJ_SRC}/host/buildvm.c
    ${LJ_SRC}/host/buildvm_asm.c
    ${LJ_SRC}/host/buildvm_fold.c
    ${LJ_SRC}/host/buildvm_lib.c
    ${LJ_SRC}/host/buildvm_peobj.c
    ${LJ_GEN}/buildvm_arch.h
)
target_include_directories(lj_buildvm PRIVATE ${LJ_GEN} ${LJ_SRC})
target_link_libraries(lj_buildvm PRIVATE m)

set(LJ_LIB_SRC
    lib_aux.c lib_base.c lib_bit.c lib_debug.c lib_ffi.c lib_init.c lib_io.c
    lib_jit.c lib_math.c lib_os.c lib_package.c lib_string.c lib_table.c
)

add_custom_command(
    OUTPUT ${LJ_GEN}/lj_vm.S
    COMMAND $<TARGET_FILE:lj_buildvm> -m elfasm -o ${LJ_GEN}/lj_vm.S
    WORKING_DIRECTORY ${LJ_SRC}
    DEPENDS lj_buildvm ${LJ_GEN}/buildvm_arch.h
    COMMENT "Generating LuaJIT lj_vm.S"
)

# Build one command per generated header; buildvm reads library sources relative to src/
foreach(mode bcdef ffdef libdef recdef)
    if(mode STREQUAL "ffdef")
        set(outname lj_ffdef.h)
    else()
        set(outname lj_${mode}.h)
    endif()
    add_custom_command(
        OUTPUT ${LJ_GEN}/${outname}
        COMMAND $<TARGET_FILE:lj_buildvm> -m ${mode} -o ${LJ_GEN}/${outname} ${LJ_LIB_SRC}
        WORKING_DIRECTORY ${LJ_SRC}
        DEPENDS lj_buildvm ${LJ_GEN}/buildvm_arch.h ${LJ_SRC}/lib_base.c ${LJ_SRC}/lib_ffi.c ${LJ_SRC}/lib_jit.c
        COMMENT "Generating LuaJIT ${outname}"
    )
endforeach()

add_custom_command(
    OUTPUT ${LJ_GEN}/lj_folddef.h
    COMMAND $<TARGET_FILE:lj_buildvm> -m folddef -o ${LJ_GEN}/lj_folddef.h lj_opt_fold.c
    WORKING_DIRECTORY ${LJ_SRC}
    DEPENDS lj_buildvm ${LJ_GEN}/buildvm_arch.h ${LJ_SRC}/lj_opt_fold.c
    COMMENT "Generating LuaJIT lj_folddef.h"
)

add_custom_command(
    OUTPUT ${LJ_GEN}/jit/vmdef.lua
    COMMAND $<TARGET_FILE:lj_buildvm> -m vmdef -o ${LJ_GEN}/jit/vmdef.lua ${LJ_LIB_SRC}
    WORKING_DIRECTORY ${LJ_SRC}
    DEPENDS lj_buildvm ${LJ_GEN}/buildvm_arch.h
    COMMENT "Generating LuaJIT jit/vmdef.lua"
)

set(LJ_SOURCES
    lj_alloc.c lj_api.c lj_asm.c lj_bc.c lj_bcread.c lj_bcwrite.c lj_carith.c
    lj_ccall.c lj_ccallback.c lj_cconv.c lj_cdata.c lj_char.c lj_clib.c
    lj_cparse.c lj_crecord.c lj_ctype.c lj_debug.c lj_dispatch.c lj_profile.c
    lj_allocprof.c lj_err.c lj_ffrecord.c lj_func.c lj_gc.c lj_gdbjit.c lj_ir.c
    lj_lex.c lj_lib.c lj_load.c lj_mcode.c lj_meta.c lj_obj.c lj_opt_dce.c
    lj_opt_fold.c lj_opt_loop.c lj_opt_mem.c lj_opt_narrow.c lj_opt_sink.c
    lj_opt_split.c lj_parse.c lj_record.c lj_snap.c lj_state.c lj_str.c
    lj_strscan.c lj_tab.c lj_trace.c lj_udata.c lj_vmevent.c lj_vmmath.c
    lib_aux.c lib_base.c lib_bit.c lib_debug.c lib_ffi.c lib_init.c lib_io.c
    lib_jit.c lib_math.c lib_os.c lib_package.c lib_string.c lib_table.c
)

set(LJ_SOURCE_PATHS "")
foreach(src ${LJ_SOURCES})
    list(APPEND LJ_SOURCE_PATHS ${LJ_SRC}/${src})
endforeach()

add_library(luajit_vendor STATIC
    ${LJ_SOURCE_PATHS}
    ${LJ_GEN}/lj_vm.S
    ${LJ_GEN}/lj_bcdef.h
    ${LJ_GEN}/lj_ffdef.h
    ${LJ_GEN}/lj_libdef.h
    ${LJ_GEN}/lj_recdef.h
    ${LJ_GEN}/lj_folddef.h
)
target_include_directories(luajit_vendor
    PRIVATE ${LJ_GEN} ${LJ_SRC}
    PUBLIC ${LJ_SRC}
)
set_target_properties(luajit_vendor PROPERTIES OUTPUT_NAME luajit)
