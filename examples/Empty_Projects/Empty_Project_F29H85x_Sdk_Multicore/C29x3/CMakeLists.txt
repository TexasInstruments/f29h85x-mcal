# ===========================================================================
# CPU3 executable for Empty_Project_F29H85x_Sdk_Multicore.
#
# This is the SDK-based (driverlib) companion application running on CPU3. It is
# built before the CPU1 image so it can be merged into the final CPU1 output
# image.
# ===========================================================================
cmake_minimum_required(VERSION 3.26)
project(${_Empty_Project_F29H85x_Sdk_Multicore_cpu3_target} LANGUAGES C ASM)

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
# SysConfig-generated CPU3 configuration sub-library (INTERFACE)
# ---------------------------------------------------------------------------
if(NOT TARGET Empty_Project_F29H85x_Sdk_Multicore_c29x3_SysCfg)
    add_subdirectory(
        ${CMAKE_CURRENT_SOURCE_DIR}/Empty_Project_F29H85x_Sdk_Multicore_c29x3_SysCfg/
        ${CMAKE_CURRENT_BINARY_DIR}/Empty_Project_F29H85x_Sdk_Multicore_c29x3_SysCfg
    )
endif()

# Output directory shared with the CPU1 image.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY
    ${PROJECT_ROOT_DIRECTORY}/build/assets/examples/${_Empty_Project_F29H85x_Sdk_Multicore_project_name}/
)

add_link_options(-Wl,--stack_size=0x1000 -Wl,--heap_size=0x1000)

select_linker_file("DEFAULT" "cpu3")

add_executable(${_Empty_Project_F29H85x_Sdk_Multicore_cpu3_target}
               empty_sdk_project_c29x3.c)

# codestartbranch.asm supplies the reset_vector/code_start entry symbols
# required by the CPU3 linker command file.
target_sources(
    ${_Empty_Project_F29H85x_Sdk_Multicore_cpu3_target}
    PRIVATE
        ${PROJECT_ROOT_DIRECTORY}/examples/DeviceSupport/src/codestartbranch.asm
)

target_link_options(
    ${_Empty_Project_F29H85x_Sdk_Multicore_cpu3_target}
    PRIVATE
    -Wl,--xml_link_info=${CMAKE_CURRENT_BINARY_DIR}/${_Empty_Project_F29H85x_Sdk_Multicore_cpu3_target}_linkInfo.xml
    -Wl,-m=${CMAKE_CURRENT_BINARY_DIR}/${_Empty_Project_F29H85x_Sdk_Multicore_cpu3_target}.map
)

target_link_libraries(
    ${_Empty_Project_F29H85x_Sdk_Multicore_cpu3_target}
    PRIVATE Empty_Project_F29H85x_Sdk_Multicore_c29x3_SysCfg Sdk_Driverlib)

# ---------------------------------------------------------------------------
# Pre-build: regenerate the SysConfig output for the CPU3 image from the
# committed .syscfg file whenever SysConfig is available.
# ---------------------------------------------------------------------------
generate_syscfg(
    ${_Empty_Project_F29H85x_Sdk_Multicore_cpu3_target}
    ${_Empty_Project_F29H85x_Sdk_Multicore_root}/CCS/empty_sdk_project_c29x3.syscfg
    ${CMAKE_CURRENT_SOURCE_DIR}/Empty_Project_F29H85x_Sdk_Multicore_c29x3_SysCfg
    RA_SETUP_SYSCFG_FILE
    ${_Empty_Project_F29H85x_Sdk_Multicore_root}/CCS/empty_sdk_project_RA.syscfg
)

add_custom_command(
    TARGET ${_Empty_Project_F29H85x_Sdk_Multicore_cpu3_target}
    POST_BUILD
    COMMAND
        ${CMAKE_COMMAND} -E copy
        "${CMAKE_CURRENT_BINARY_DIR}/${_Empty_Project_F29H85x_Sdk_Multicore_cpu3_target}_linkInfo.xml"
        "${CMAKE_CURRENT_BINARY_DIR}/${_Empty_Project_F29H85x_Sdk_Multicore_cpu3_target}.map"
        ${PROJECT_ROOT_DIRECTORY}/build/assets/examples/${_Empty_Project_F29H85x_Sdk_Multicore_project_name}/
)

postbuild(
    ${_Empty_Project_F29H85x_Sdk_Multicore_cpu3_target}
    ${PROJECT_ROOT_DIRECTORY}/build/assets/examples/${_Empty_Project_F29H85x_Sdk_Multicore_project_name}
)
