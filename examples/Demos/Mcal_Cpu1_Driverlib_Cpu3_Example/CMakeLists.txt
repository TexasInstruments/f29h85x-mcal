cmake_minimum_required(VERSION 3.26)
project(Mcal_Cpu1_Driverlib_Cpu3_Example LANGUAGES C ASM)

# This example is available for the F29H85x device only. The CPU3 companion
# application (F29H85x/C29x3/) is written directly against the F29H85x SDK and
# is not available on other devices.
if(NOT BUILD_DEVICE STREQUAL "F29H85x")
    message(STATUS "Skipping ${PROJECT_NAME}: only F29H85x is supported "
                   "(current BUILD_DEVICE=${BUILD_DEVICE}).")
    return()
endif()

# The CPU3 image is SDK-based (driverlib), not MCAL. Skip cleanly when the
# F29H85x SDK is not resolved.
target_requires(SDK)
target_requires(SYSCFG)

# Naming convention: Top-level CMake project (this file):
# Mcal_Cpu1_Driverlib_Cpu3_Example CPU1 CMake project/target:
# Mcal_Cpu1_Driverlib_Cpu3_Example_c29x1 CPU3 CMake project/target:
# Mcal_Cpu1_Driverlib_Cpu3_Example_c29x3
#
# _mcal_cpu1_driverlib_cpu3_example_root /
# _mcal_cpu1_driverlib_cpu3_example_project_name /
# _mcal_cpu1_driverlib_cpu3_example_cpu1_target /
# _mcal_cpu1_driverlib_cpu3_example_cpu3_target are defined here, before either
# add_subdirectory() call, so both child projects inherit them via normal CMake
# variable scoping.
set(_mcal_cpu1_driverlib_cpu3_example_root ${CMAKE_CURRENT_SOURCE_DIR})
set(_mcal_cpu1_driverlib_cpu3_example_project_name ${PROJECT_NAME})
set(_mcal_cpu1_driverlib_cpu3_example_cpu1_target ${PROJECT_NAME}_c29x1)
set(_mcal_cpu1_driverlib_cpu3_example_cpu3_target ${PROJECT_NAME}_c29x3)

# C29x3 is added first: the CPU1 project calls
# add_dependencies(${_mcal_cpu1_driverlib_cpu3_example_cpu1_target}
# ${_mcal_cpu1_driverlib_cpu3_example_cpu3_target}), which requires
# ${_mcal_cpu1_driverlib_cpu3_example_cpu3_target} to already exist as a CMake
# target.
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/C29x3)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/C29x1)

# Umbrella target named exactly ${PROJECT_NAME} so examples/CMakeLists.txt's
# SUBDIRLIST() aggregation picks it up (the real executables are named
# ${_mcal_cpu1_driverlib_cpu3_example_cpu1_target}/${_mcal_cpu1_driverlib_cpu3_example_cpu3_target},
# not ${PROJECT_NAME}).
add_custom_target(
    ${PROJECT_NAME} ALL
    DEPENDS ${_mcal_cpu1_driverlib_cpu3_example_cpu1_target}
            ${_mcal_cpu1_driverlib_cpu3_example_cpu3_target})

# ---------------------------------------------------------------------------
# Pre-build: run the SETUP-mode SysCfg (Resource Allocator) to (re)generate the
# peripheral allocation artefacts consumed downstream by EB Tresos (CPU1) and by
# the CPU3 SysCfg CONFIGURE-mode step.
# ---------------------------------------------------------------------------
generate_syscfg(
    ${PROJECT_NAME}
    ${_mcal_cpu1_driverlib_cpu3_example_root}/CCS/Mcal_Cpu1_Driverlib_Cpu3_Example_RA.syscfg
    ${_mcal_cpu1_driverlib_cpu3_example_root}/Mcal_Cpu1_Driverlib_Cpu3_Example_RA_SysCfg
)
