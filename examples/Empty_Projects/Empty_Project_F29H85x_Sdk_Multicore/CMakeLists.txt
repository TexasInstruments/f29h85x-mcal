cmake_minimum_required(VERSION 3.26)
project(Empty_Project_F29H85x_Sdk_Multicore LANGUAGES C ASM)

# This example is available for the F29H85x device only. The CPU3 companion
# application (F29H85x/C29x3/) is written directly against the F29H85x SDK and
# is not available on other devices.
if(NOT BUILD_DEVICE STREQUAL "F29H85x")
    message(STATUS "Skipping ${PROJECT_NAME}: only F29H85x is supported "
                   "(current BUILD_DEVICE=${BUILD_DEVICE}).")
    return()
endif()

# The CPU3 companion application uses the F29H85x SDK (driverlib) directly
# instead of MCAL. Skip this example cleanly if the SDK cannot be resolved.
target_requires(SDK)
target_requires(SYSCFG)

# This example builds two executables: - CPU1 (C29x1/): the MCAL-based
# application running on CPU1. - CPU3 (C29x3/): an SDK-based application running
# on CPU3.
#
# The variables below are shared between both subdirectories so each side of the
# example can reference the other's target name and the example root.
set(_Empty_Project_F29H85x_Sdk_Multicore_root ${CMAKE_CURRENT_SOURCE_DIR})
set(_Empty_Project_F29H85x_Sdk_Multicore_project_name ${PROJECT_NAME})
set(_Empty_Project_F29H85x_Sdk_Multicore_cpu1_target ${PROJECT_NAME}_c29x1)
set(_Empty_Project_F29H85x_Sdk_Multicore_cpu3_target ${PROJECT_NAME}_c29x3)

# The CPU3 image must be built first: the CPU1 image embeds the CPU3 binary
# during its own build.
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/C29x3)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/C29x1)

# Umbrella target that builds both the CPU1 and CPU3 executables.
add_custom_target(
    ${PROJECT_NAME} ALL
    DEPENDS ${_Empty_Project_F29H85x_Sdk_Multicore_cpu1_target}
            ${_Empty_Project_F29H85x_Sdk_Multicore_cpu3_target})

# ---------------------------------------------------------------------------
# Pre-build: run the SETUP-mode SysCfg (Resource Allocator) to (re)generate the
# peripheral allocation artefacts consumed downstream by EB Tresos (CPU1) and by
# the CPU3 SysCfg CONFIGURE-mode step.
# ---------------------------------------------------------------------------
generate_syscfg(
    ${PROJECT_NAME}
    ${_Empty_Project_F29H85x_Sdk_Multicore_root}/CCS/empty_sdk_project_RA.syscfg
    ${_Empty_Project_F29H85x_Sdk_Multicore_root}/Empty_Project_F29H85x_Sdk_Multicore_RA_SysCfg
)
