cmake_minimum_required(VERSION 3.26)
project(RA_Example_SysCfgToEbIntegration LANGUAGES C ASM)

# Compile-only example. Only the F29H85x Q1 variant (F29H859TU-Q1 /
# F29H859TU8QZEX) is supported, since the SETUP artefacts under
# RA_Example_SysCfgToEbIntegration_RA_SysCfg/ are Q1-specific.
if(NOT BUILD_DEVICE STREQUAL "F29H85x")
    message(STATUS "Skipping ${PROJECT_NAME}: only F29H85x is supported "
                   "(current BUILD_DEVICE=${BUILD_DEVICE}).")
    return()
endif()

# The CPU3 image is SDK-based (driverlib), not MCAL. Skip cleanly when the
# F29H85x SDK is not resolved.
target_requires(SDK)
target_requires(SYSCFG)

# Naming convention (mirrors CCS project names in
# CCS/RA_Example_SysCfgToEbIntegration.projectspec): * Top-level CMake project
# (this file) : RA_Example_SysCfgToEbIntegration * CPU1 CMake project/target :
# RA_Example_SysCfgToEbIntegration_RA_c29x1 * CPU3 CMake project/target :
# RA_Example_SysCfgToEbIntegration_RA_c29x3
#
# _ra_example_root / _ra_project_name / _ra_cpu1_target / _ra_cpu3_target are
# defined here, before either add_subdirectory() call, so both child projects
# inherit them via normal CMake variable scoping. ${_ra_project_name} captures
# this project's name, since ${PROJECT_NAME} inside the child scopes refers to
# that child project's own name instead.
set(_ra_example_root ${CMAKE_CURRENT_SOURCE_DIR})
set(_ra_project_name ${PROJECT_NAME})
set(_ra_cpu1_target ${PROJECT_NAME}_RA_c29x1)
set(_ra_cpu3_target ${PROJECT_NAME}_RA_c29x3)

# C29x3 is added first: the CPU1 project calls
# add_dependencies(${_ra_cpu1_target} ${_ra_cpu3_target}), which requires
# ${_ra_cpu3_target} to already exist as a CMake target.
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/C29x3)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/C29x1)

# Umbrella target named exactly ${PROJECT_NAME} so examples/CMakeLists.txt's
# SUBDIRLIST() aggregation picks it up (the real executables are named
# ${_ra_cpu1_target}/${_ra_cpu3_target}, not ${PROJECT_NAME}).
add_custom_target(${PROJECT_NAME} ALL DEPENDS ${_ra_cpu1_target}
                                              ${_ra_cpu3_target})

# ---------------------------------------------------------------------------
# Pre-build: run the SETUP-mode SysCfg (Resource Allocator) to (re)generate the
# peripheral allocation artefacts consumed downstream by EB Tresos (CPU1) and by
# the CPU3 SysCfg CONFIGURE-mode step.
# ---------------------------------------------------------------------------
generate_syscfg(
    ${PROJECT_NAME}
    ${_ra_example_root}/CCS/RA_Example_SysCfgToEbIntegration_RA.syscfg
    ${_ra_example_root}/RA_Example_SysCfgToEbIntegration_RA_SysCfg)
