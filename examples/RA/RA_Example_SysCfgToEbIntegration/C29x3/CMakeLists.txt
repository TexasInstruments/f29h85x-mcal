# ===========================================================================
# CPU3 executable for RA_Example_SysCfgToEbIntegration, built before the CPU1
# image so that PREBUILD in ../C29x1/CMakeLists.txt can consume its .out.
# SDK-based image (no MCAL/CDD drivers); consumes the SysCfg CONFIGURE-mode
# generated sources only.
#
# Variables inherited from the parent (umbrella) scope: _ra_example_root,
# _ra_project_name, _ra_cpu1_target, _ra_cpu3_target, PROJECT_ROOT_DIRECTORY.
# ${_ra_project_name} (the umbrella example name) is used instead of
# ${PROJECT_NAME} wherever a path shared with the CPU1 target is needed, since
# ${PROJECT_NAME} refers to this child project's own name.
# ===========================================================================
cmake_minimum_required(VERSION 3.26)
project(${_ra_cpu3_target} LANGUAGES C ASM)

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
# SysCfg CONFIGURE-mode generated CPU3 config sub-library (INTERFACE)
# ---------------------------------------------------------------------------
if(NOT TARGET RA_Example_SysCfgToEbIntegration_RA_c29x3_SysCfg)
    add_subdirectory(
        ${CMAKE_CURRENT_SOURCE_DIR}/RA_Example_SysCfgToEbIntegration_RA_c29x3_SysCfg/
        ${CMAKE_CURRENT_BINARY_DIR}/RA_Example_SysCfgToEbIntegration_RA_c29x3_SysCfg
    )
endif()

# Executable output location -- shared with the CPU1 image, hence
# ${_ra_project_name} (the umbrella example name) rather than ${PROJECT_NAME}.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY
    ${PROJECT_ROOT_DIRECTORY}/build/assets/examples/${_ra_project_name}/)

add_link_options(-Wl,--stack_size=0x1000 -Wl,--heap_size=0x1000)

select_linker_file("DEFAULT" "cpu3")

add_executable(${_ra_cpu3_target} RA_Example_SysCfgToEbIntegration_RA_c29x3.c)

# codestartbranch.asm supplies the reset_vector/code_start entry symbols
# required by the CPU3 linker .cmd files. The CPU3 image is SDK-based (not MCAL)
# and does not link the DeviceSupport library, so this source file is added
# directly instead.
target_sources(
    ${_ra_cpu3_target}
    PRIVATE
        ${PROJECT_ROOT_DIRECTORY}/examples/DeviceSupport/src/codestartbranch.asm
)

# The shared header RA_Example_SysCfgToEbIntegration.h lives at the example root
# (one level up from this C29x3/ directory).
target_include_directories(${_ra_cpu3_target} PRIVATE ${_ra_example_root})

target_link_options(
    ${_ra_cpu3_target}
    PRIVATE
    -Wl,--xml_link_info=${CMAKE_CURRENT_BINARY_DIR}/${_ra_cpu3_target}_linkInfo.xml
    -Wl,-m=${CMAKE_CURRENT_BINARY_DIR}/${_ra_cpu3_target}.map)

target_link_libraries(
    ${_ra_cpu3_target} PRIVATE RA_Example_SysCfgToEbIntegration_RA_c29x3_SysCfg
                               Sdk_Driverlib)

# ---------------------------------------------------------------------------
# Pre-build: generate SysCfg CONFIGURE-mode code for the CPU3 image from the
# CPU3 .syscfg, using the SETUP-mode .syscfg as the RA context via
# --resourceAllocation. The output folder matches where the CPU3 SysCfg
# INTERFACE sub-library expects the generated sources (see
# RA_Example_SysCfgToEbIntegration_RA_c29x3_SysCfg/CMakeLists.txt).
# ---------------------------------------------------------------------------
generate_syscfg(
    ${_ra_cpu3_target}
    ${_ra_example_root}/CCS/RA_Example_SysCfgToEbIntegration_RA_c29x3.syscfg
    ${CMAKE_CURRENT_SOURCE_DIR}/RA_Example_SysCfgToEbIntegration_RA_c29x3_SysCfg
    RA_SETUP_SYSCFG_FILE
    ${_ra_example_root}/CCS/RA_Example_SysCfgToEbIntegration_RA.syscfg)

add_custom_command(
    TARGET ${_ra_cpu3_target}
    POST_BUILD
    COMMAND
        ${CMAKE_COMMAND} -E copy
        "${CMAKE_CURRENT_BINARY_DIR}/${_ra_cpu3_target}_linkInfo.xml"
        "${CMAKE_CURRENT_BINARY_DIR}/${_ra_cpu3_target}.map"
        ${PROJECT_ROOT_DIRECTORY}/build/assets/examples/${_ra_project_name}/)

# FLASH signing for parity with the CPU1 image
postbuild(${_ra_cpu3_target}
          ${PROJECT_ROOT_DIRECTORY}/build/assets/examples/${_ra_project_name})
