# ===========================================================================
# CPU3 executable for Spi_Example_External_Loopback.
#
# This is the SPI slave companion application for the CPU1 SPI master example.
# It is built using the F29H85x SDK (driverlib) rather than MCAL, and is built
# before the CPU1 image so it can be merged into the final CPU1 output image.
# ===========================================================================
cmake_minimum_required(VERSION 3.26)
project(${_Spi_Example_External_Loopback_cpu3_target} LANGUAGES C ASM)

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
if(NOT TARGET Spi_Example_External_Loopback_c29x3_SysCfg)
    add_subdirectory(
        ${CMAKE_CURRENT_SOURCE_DIR}/Spi_Example_External_Loopback_c29x3_SysCfg/
        ${CMAKE_CURRENT_BINARY_DIR}/Spi_Example_External_Loopback_c29x3_SysCfg)
endif()

# Output directory shared with the CPU1 image.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY
    ${PROJECT_ROOT_DIRECTORY}/build/assets/examples/${_Spi_Example_External_Loopback_project_name}/
)

add_link_options(-Wl,--stack_size=0x1000 -Wl,--heap_size=0x1000)

select_linker_file("DEFAULT" "cpu3")

add_executable(${_Spi_Example_External_Loopback_cpu3_target} spi_slave_tester.c)

# codestartbranch.asm supplies the reset_vector/code_start entry symbols
# required by the CPU3 linker command file.
target_sources(
    ${_Spi_Example_External_Loopback_cpu3_target}
    PRIVATE
        ${PROJECT_ROOT_DIRECTORY}/examples/DeviceSupport/src/codestartbranch.asm
)

target_include_directories(${_Spi_Example_External_Loopback_cpu3_target}
                           PRIVATE ${_Spi_Example_External_Loopback_root})

target_link_options(
    ${_Spi_Example_External_Loopback_cpu3_target}
    PRIVATE
    -Wl,--xml_link_info=${CMAKE_CURRENT_BINARY_DIR}/${_Spi_Example_External_Loopback_cpu3_target}_linkInfo.xml
    -Wl,-m=${CMAKE_CURRENT_BINARY_DIR}/${_Spi_Example_External_Loopback_cpu3_target}.map
)

target_link_libraries(
    ${_Spi_Example_External_Loopback_cpu3_target}
    PRIVATE Spi_Example_External_Loopback_c29x3_SysCfg Sdk_Driverlib)

# ---------------------------------------------------------------------------
# Pre-build: generate the SysConfig output for the CPU3 image from the committed
# .syscfg file.
# ---------------------------------------------------------------------------
generate_syscfg(
    ${_Spi_Example_External_Loopback_cpu3_target}
    ${CMAKE_CURRENT_SOURCE_DIR}/spi_slave_tester.syscfg
    ${CMAKE_CURRENT_SOURCE_DIR}/Spi_Example_External_Loopback_c29x3_SysCfg)

add_custom_command(
    TARGET ${_Spi_Example_External_Loopback_cpu3_target}
    POST_BUILD
    COMMAND
        ${CMAKE_COMMAND} -E copy
        "${CMAKE_CURRENT_BINARY_DIR}/${_Spi_Example_External_Loopback_cpu3_target}_linkInfo.xml"
        "${CMAKE_CURRENT_BINARY_DIR}/${_Spi_Example_External_Loopback_cpu3_target}.map"
        ${PROJECT_ROOT_DIRECTORY}/build/assets/examples/${_Spi_Example_External_Loopback_project_name}/
)

postbuild(
    ${_Spi_Example_External_Loopback_cpu3_target}
    ${PROJECT_ROOT_DIRECTORY}/build/assets/examples/${_Spi_Example_External_Loopback_project_name}
)
