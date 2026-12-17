# ===========================================================================
# CPU3 executable for Mcal_Cpu1_Driverlib_Cpu3_Example.
#
# This is the SDK-based (driverlib) companion application running on CPU3. It is
# built before the CPU1 image so it can be merged into the final CPU1 output
# image.
# ===========================================================================
cmake_minimum_required(VERSION 3.26)
project(${_mcal_cpu1_driverlib_cpu3_example_cpu3_target} LANGUAGES C ASM)

# ---------------------------------------------------------------------------
# SDK driverlib INTERFACE library (used by this CPU3 image only)
# ---------------------------------------------------------------------------
set(SDK_DRIVERLIB_INCLUDE_PATH "${F29H85X_SDK_PATH}/source/driverlib")
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    set(SDK_DRIVERLIB_LIB_PATH
        "${F29H85X_SDK_PATH}/source/driverlib/ccs/driverlib_release.lib")
else()
    set(SDK_DRIVERLIB_LIB_PATH
        "${F29H85X_SDK_PATH}/source/driverlib/ccs/driverlib.lib")
endif()

if(NOT EXISTS "${SDK_DRIVERLIB_INCLUDE_PATH}" OR NOT EXISTS
                                                 "${SDK_DRIVERLIB_LIB_PATH}")
    message(FATAL_ERROR "F29H85x SDK not found at: ${F29H85X_SDK_PATH}. "
                        "Please verify the SDK path is correct.")
endif()

if(NOT TARGET Sdk_Driverlib)
    add_library(Sdk_Driverlib INTERFACE)
    target_include_directories(Sdk_Driverlib
                               INTERFACE ${SDK_DRIVERLIB_INCLUDE_PATH})
    target_compile_options(Sdk_Driverlib INTERFACE -Wno-bitwise-op-parentheses)
    target_link_libraries(Sdk_Driverlib INTERFACE ${SDK_DRIVERLIB_LIB_PATH})
    message(STATUS "Using F29H85x SDK from: ${F29H85X_SDK_PATH}")
endif()

# ---------------------------------------------------------------------------
# IPC HAL driver (used by this CPU3 image only).
#
# ipc_hal.c is NOT part of the prebuilt driverlib.lib - the SDK's own examples
# (examples/ipc_hal/...) compile it as a standalone source, so we do the same
# here.
# ---------------------------------------------------------------------------
if(NOT TARGET Sdk_IpcHal)
    add_library(Sdk_IpcHal INTERFACE)
    target_include_directories(
        Sdk_IpcHal INTERFACE ${F29H85X_SDK_PATH}/source/ipc_hal_driver/include)
    target_sources(
        Sdk_IpcHal
        INTERFACE ${F29H85X_SDK_PATH}/source/ipc_hal_driver/source/ipc_hal.c)
    # ipc_hal.c is third-party SDK source with an unused variable that our
    # -Werror build promotes to an error; suppress it for this file only.
    target_compile_options(Sdk_IpcHal INTERFACE -Wno-unused-variable)
endif()

# ---------------------------------------------------------------------------
# SysConfig CONFIGURE-mode generated CPU3 config sub-library (INTERFACE)
# ---------------------------------------------------------------------------
if(NOT TARGET Mcal_Cpu1_Driverlib_Cpu3_Example_c29x3_SysCfg)
    add_subdirectory(
        ${CMAKE_CURRENT_SOURCE_DIR}/Mcal_Cpu1_Driverlib_Cpu3_Example_c29x3_SysCfg/
        ${CMAKE_CURRENT_BINARY_DIR}/Mcal_Cpu1_Driverlib_Cpu3_Example_c29x3_SysCfg
    )
endif()

# Output directory shared with the CPU1 image.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY
    ${PROJECT_ROOT_DIRECTORY}/build/assets/examples/${_mcal_cpu1_driverlib_cpu3_example_project_name}/
)

add_link_options(-Wl,--stack_size=0x1000 -Wl,--heap_size=0x1000)

select_linker_file("DEFAULT" "cpu3")

add_executable(${_mcal_cpu1_driverlib_cpu3_example_cpu3_target}
               Mcal_Cpu1_Driverlib_Cpu3_Example_c29x3.c)

# codestartbranch.asm supplies the reset_vector/code_start entry symbols
# required by the CPU3 linker command file.
target_sources(
    ${_mcal_cpu1_driverlib_cpu3_example_cpu3_target}
    PRIVATE
        ${PROJECT_ROOT_DIRECTORY}/examples/DeviceSupport/src/codestartbranch.asm
)

target_link_options(
    ${_mcal_cpu1_driverlib_cpu3_example_cpu3_target}
    PRIVATE
    -Wl,--xml_link_info=${CMAKE_CURRENT_BINARY_DIR}/${_mcal_cpu1_driverlib_cpu3_example_cpu3_target}_linkInfo.xml
    -Wl,-m=${CMAKE_CURRENT_BINARY_DIR}/${_mcal_cpu1_driverlib_cpu3_example_cpu3_target}.map
)

target_link_libraries(
    ${_mcal_cpu1_driverlib_cpu3_example_cpu3_target}
    PRIVATE Mcal_Cpu1_Driverlib_Cpu3_Example_c29x3_SysCfg Sdk_Driverlib
            Sdk_IpcHal)

# ---------------------------------------------------------------------------
# Pre-build: regenerate the SysConfig output for the CPU3 image from the
# committed .syscfg file whenever SysConfig is available. Use the SETUP-mode
# .syscfg as the resource allocation context.
# ---------------------------------------------------------------------------
generate_syscfg(
    ${_mcal_cpu1_driverlib_cpu3_example_cpu3_target}
    ${_mcal_cpu1_driverlib_cpu3_example_root}/CCS/Mcal_Cpu1_Driverlib_Cpu3_Example_c29x3.syscfg
    ${CMAKE_CURRENT_SOURCE_DIR}/Mcal_Cpu1_Driverlib_Cpu3_Example_c29x3_SysCfg
    RA_SETUP_SYSCFG_FILE
    ${_mcal_cpu1_driverlib_cpu3_example_root}/CCS/Mcal_Cpu1_Driverlib_Cpu3_Example_RA.syscfg
)

add_custom_command(
    TARGET ${_mcal_cpu1_driverlib_cpu3_example_cpu3_target}
    POST_BUILD
    COMMAND
        ${CMAKE_COMMAND} -E copy
        "${CMAKE_CURRENT_BINARY_DIR}/${_mcal_cpu1_driverlib_cpu3_example_cpu3_target}_linkInfo.xml"
        "${CMAKE_CURRENT_BINARY_DIR}/${_mcal_cpu1_driverlib_cpu3_example_cpu3_target}.map"
        ${PROJECT_ROOT_DIRECTORY}/build/assets/examples/${_mcal_cpu1_driverlib_cpu3_example_project_name}/
)

postbuild(
    ${_mcal_cpu1_driverlib_cpu3_example_cpu3_target}
    ${PROJECT_ROOT_DIRECTORY}/build/assets/examples/${_mcal_cpu1_driverlib_cpu3_example_project_name}
)
