# Reusable helper for compiling Ring-3 freestanding ELF64 PIE `*.app` executables.

function(cmdeck_add_app TARGET_NAME)
    cmake_parse_arguments(ARG "" "OUTPUT_NAME" "SOURCES" ${ARGN})
    if(NOT ARG_SOURCES)
        message(FATAL_ERROR "cmdeck_add_app(${TARGET_NAME}) requires SOURCES.")
    endif()
    if(NOT ARG_OUTPUT_NAME)
        set(ARG_OUTPUT_NAME "${TARGET_NAME}")
    endif()

    find_program(_CMDECK_APP_LLD NAMES ld.lld ld.lld.exe HINTS
        "C:/Program Files/LLVM/bin"
        "C:/Program Files/Microsoft Visual Studio/2022/Professional/VC/Tools/Llvm/x64/bin"
        "C:/Program Files/Microsoft Visual Studio/2022/Community/VC/Tools/Llvm/x64/bin"
        "C:/Program Files/Microsoft Visual Studio/2022/Enterprise/VC/Tools/Llvm/x64/bin"
    )
    if(NOT _CMDECK_APP_LLD)
        message(FATAL_ERROR "cmdeck_add_app requires ld.lld.")
    endif()

    if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(aarch64|arm64)$")
        set(_APP_TARGET_FLAGS --target=aarch64-none-elf -mcpu=cortex-a72)
    elseif(CMAKE_SYSTEM_PROCESSOR STREQUAL "riscv64")
        set(_APP_TARGET_FLAGS --target=riscv64-unknown-none-elf -march=rv64imafdc_zicsr_zifencei -mabi=lp64d -mcmodel=medany -mno-relax)
    elseif(CMAKE_SYSTEM_PROCESSOR STREQUAL "loongarch64")
        if(KEEL_CXX_SUBCMD)
            set(_APP_TARGET_FLAGS ${KEEL_CXX_SUBCMD} -target ${KEEL_LOONGARCH64_TARGET} -fno-sanitize=undefined)
        else()
            set(_APP_TARGET_FLAGS --target=loongarch64-unknown-none-elf)
        endif()
    else()
        set(_APP_TARGET_FLAGS --target=x86_64-unknown-none-elf -mno-red-zone)
    endif()

    set(_APP_COMMON_FLAGS
        ${_APP_TARGET_FLAGS}
        -ffreestanding -fno-exceptions -fno-rtti -nostdlib -nostdinc++ -fno-stack-protector
        -fPIE -O2 -std=c++20 -DKEEL_FREESTANDING=1
        "-I${CMDECK_SDK_SOURCE_DIR}/include"
        "-I${CMDECK_KERNEL_SOURCE_DIR}/include"
        "-I${KEEL_ROOT_DIR}/include"
    )
    foreach(_SYS_INC IN LISTS CMDECK_FREESTANDING_SYS_INCS)
        list(APPEND _APP_COMMON_FLAGS "-isystem${_SYS_INC}")
    endforeach()

    set(_RT_SRC "${CMDECK_SDK_SOURCE_DIR}/src/user_rt.cpp")
    set(_RT_OBJ "${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}_user_rt.o")
    add_custom_command(
        OUTPUT "${_RT_OBJ}"
        COMMAND "${CMAKE_CXX_COMPILER}" ${_APP_COMMON_FLAGS} -c "${_RT_SRC}" -o "${_RT_OBJ}"
        DEPENDS "${_RT_SRC}" "${CMDECK_SDK_SOURCE_DIR}/include/cmdeck/sdk/app.h"
                "${CMDECK_SDK_SOURCE_DIR}/include/cmdeck/sdk/syscalls.h"
        COMMENT "Compiling Ring-3 runtime for ${ARG_OUTPUT_NAME}.app"
        VERBATIM
    )

    set(_APP_OBJS "${_RT_OBJ}")
    set(_IDX 0)
    foreach(_SRC IN LISTS ARG_SOURCES)
        get_filename_component(_ABS_SRC "${_SRC}" ABSOLUTE)
        set(_OBJ "${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}_${_IDX}.o")
        add_custom_command(
            OUTPUT "${_OBJ}"
            COMMAND "${CMAKE_CXX_COMPILER}" ${_APP_COMMON_FLAGS} -c "${_ABS_SRC}" -o "${_OBJ}"
            DEPENDS "${_ABS_SRC}" "${CMDECK_SDK_SOURCE_DIR}/include/cmdeck/sdk/app.h"
            COMMENT "Compiling Ring-3 app object ${_OBJ}"
            VERBATIM
        )
        list(APPEND _APP_OBJS "${_OBJ}")
        math(EXPR _IDX "${_IDX} + 1")
    endforeach()

    set(_APP_BIN "${CMAKE_CURRENT_BINARY_DIR}/${ARG_OUTPUT_NAME}.app")
    add_custom_command(
        OUTPUT "${_APP_BIN}"
        COMMAND "${_CMDECK_APP_LLD}" -pie -e _start -z max-page-size=4096 -z separate-code -z now -z noexecstack
            ${_APP_OBJS} -o "${_APP_BIN}"
        DEPENDS ${_APP_OBJS}
        COMMENT "Linking Ring-3 executable ${ARG_OUTPUT_NAME}.app"
        VERBATIM
    )
    add_custom_target(${TARGET_NAME} ALL DEPENDS "${_APP_BIN}")
    set(CMDECK_APP_${TARGET_NAME}_PATH "${_APP_BIN}" CACHE INTERNAL "Built Ring-3 app path")
endfunction()
