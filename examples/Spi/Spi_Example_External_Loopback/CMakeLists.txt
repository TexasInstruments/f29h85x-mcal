cmake_minimum_required(VERSION 3.26)
project(Spi_Example_External_Loopback LANGUAGES C ASM)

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

# This example builds two executables: - CPU1 (F29H85x/C29x1/): the MCAL-based
# SPI master and main entry point for this example. - CPU3 (F29H85x/C29x3/): an
# SDK-based SPI slave used to exercise the external loopback wiring.
#
# The variables below are shared between both subdirectories so each side of the
# example can reference the other's target name and the example's root
# directory.
set(_Spi_Example_External_Loopback_root ${CMAKE_CURRENT_SOURCE_DIR})
set(_Spi_Example_External_Loopback_project_name ${PROJECT_NAME})
set(_Spi_Example_External_Loopback_cpu1_target ${PROJECT_NAME}_c29x1)
set(_Spi_Example_External_Loopback_cpu3_target ${PROJECT_NAME}_c29x3)

# The CPU3 image is built first: the CPU1 image is merged with the CPU3
# application image during its own build, which requires the CPU3 target to
# already exist.
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/F29H85x/C29x3)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/F29H85x/C29x1)

# Umbrella target that builds both the CPU1 and CPU3 executables.
add_custom_target(
    ${PROJECT_NAME} ALL DEPENDS ${_Spi_Example_External_Loopback_cpu1_target}
                                ${_Spi_Example_External_Loopback_cpu3_target})
