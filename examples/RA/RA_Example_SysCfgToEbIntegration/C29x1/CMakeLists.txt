# ===========================================================================
# CPU1 executable for RA_Example_SysCfgToEbIntegration (top-level artefact for
# this example). MCAL image; links the two MCAL drivers configured by EB Tresos
# (Mcu, Port) plus the EB Tresos generated config sub-library.
#
# Variables inherited from the parent (umbrella) scope: _ra_example_root,
# _ra_project_name, _ra_cpu1_target, _ra_cpu3_target, PROJECT_ROOT_DIRECTORY.
# ${_ra_project_name} (the umbrella example name) is used instead of
# ${PROJECT_NAME} wherever a path shared with the CPU3 target is needed, since
# ${PROJECT_NAME} refers to this child project's own name.
#
# ${_ra_cpu3_target} is visible here (used below by add_dependencies() and
# prebuild()) because CMake target names are global once created, and
# ../C29x3/CMakeLists.txt is added before this file.
# ===========================================================================
cmake_minimum_required(VERSION 3.26)
project(${_ra_cpu1_target} LANGUAGES C ASM)

# ---------------------------------------------------------------------------
# Drivers / BSW stubs consumed by this CPU1 MCAL image, matching the modules EB
# Tresos generated config for (Mcu, Port).
# ---------------------------------------------------------------------------
if(NOT TARGET hw_include)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/hw_include/
                     ${CMAKE_BINARY_DIR}/hw_include)
endif()

if(NOT TARGET MemMap)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/BSW_Stubs/MemMap/
                     ${CMAKE_BINARY_DIR}/MemMap)
endif()

if(NOT TARGET Mcal_Lib)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/Mcal_Lib/
                     ${CMAKE_BINARY_DIR}/Mcal_Lib)
endif()

if(NOT TARGET AUTOSAR_Types)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/BSW_Stubs/AUTOSAR_Types/
                     ${CMAKE_BINARY_DIR}/AUTOSAR_Types)
endif()

if(NOT TARGET Det)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/BSW_Stubs/Det/
                     ${CMAKE_BINARY_DIR}/Det)
endif()

if(NOT TARGET EcuM)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/BSW_Stubs/EcuM/
                     ${CMAKE_BINARY_DIR}/EcuM)
endif()

if(NOT TARGET Os)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/BSW_Stubs/Os/
                     ${CMAKE_BINARY_DIR}/Os)
endif()

if(NOT TARGET DeviceSupport)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/examples/DeviceSupport
                     ${CMAKE_BINARY_DIR}/DeviceSupport)
endif()

if(NOT TARGET Mcu)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/Mcu/
                     ${CMAKE_BINARY_DIR}/Mcu)
endif()

if(NOT TARGET Port)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/Port/
                     ${CMAKE_BINARY_DIR}/Port)
endif()

if(NOT TARGET SchM_Mcu)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/BSW_Stubs/SchM/Mcu/
                     ${CMAKE_BINARY_DIR}/SchM_Mcu)
endif()

if(NOT TARGET SchM_Port)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/BSW_Stubs/SchM/Port/
                     ${CMAKE_BINARY_DIR}/SchM_Port)
endif()

# ---------------------------------------------------------------------------
# EB Tresos generated CPU1 config sub-library (INTERFACE)
# ---------------------------------------------------------------------------
if(NOT TARGET RA_Example_SysCfgToEbIntegration_Config)
    add_subdirectory(
        ${CMAKE_CURRENT_SOURCE_DIR}/RA_Example_SysCfgToEbIntegration_Config/
        ${CMAKE_CURRENT_BINARY_DIR}/RA_Example_SysCfgToEbIntegration_Config)
endif()

# Executable output location -- shared with the CPU3 image, hence
# ${_ra_project_name} (the umbrella example name) rather than ${PROJECT_NAME}.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY
    ${PROJECT_ROOT_DIRECTORY}/build/assets/examples/${_ra_project_name}/)

# Define MULTICORE_ENABLE_CPU3 macro and only for C and CXX files
add_compile_options($<$<COMPILE_LANGUAGE:C,CXX>:-DMULTICORE_ENABLE_CPU3>)

add_link_options(-Wl,--stack_size=0x1000 -Wl,--heap_size=0x1000)

add_link_options(
    -Wl,--xml_link_info=${CMAKE_CURRENT_BINARY_DIR}/${_ra_cpu1_target}_linkInfo.xml
)
add_link_options(-Wl,-m=${CMAKE_CURRENT_BINARY_DIR}/${_ra_cpu1_target}.map)

select_linker_file("DEFAULT" "cpu1")

add_executable(${_ra_cpu1_target} RA_Example_SysCfgToEbIntegration.c)

target_include_directories(${_ra_cpu1_target} PRIVATE ${_ra_example_root})

# Det.c includes AppUtils.h unless SKIP_APPUTILS is defined. This example does
# not link the AppUtils library, so SKIP_APPUTILS is defined here.
target_compile_definitions(${_ra_cpu1_target} PRIVATE SKIP_APPUTILS)

target_link_libraries(
    ${_ra_cpu1_target}
    PRIVATE RA_Example_SysCfgToEbIntegration_Config
            Mcu
            SchM_Mcu
            Port
            SchM_Port
            hw_include
            AUTOSAR_Types
            Mcal_Lib
            MemMap
            Det
            EcuM
            Os
            DeviceSupport)

# Ensure the CPU3 image is built before the CPU1 image: prebuild() below reads
# the CPU3 .out to size cpuAppSec3.c and merge the binary in postbuild().
add_dependencies(${_ra_cpu1_target} ${_ra_cpu3_target})

prebuild(${_ra_cpu1_target} CPU3_APP_PATH $<TARGET_FILE:${_ra_cpu3_target}>)

add_custom_command(
    TARGET ${_ra_cpu1_target}
    POST_BUILD
    COMMAND
        ${CMAKE_COMMAND} -E copy
        "${CMAKE_CURRENT_BINARY_DIR}/${_ra_cpu1_target}_linkInfo.xml"
        "${CMAKE_CURRENT_BINARY_DIR}/${_ra_cpu1_target}.map"
        ${PROJECT_ROOT_DIRECTORY}/build/assets/examples/${_ra_project_name}/)

postbuild(${_ra_cpu1_target}
          ${PROJECT_ROOT_DIRECTORY}/build/assets/examples/${_ra_project_name}
          CPU3_APP_PATH ${${_ra_cpu1_target}_CPU3_APP_BIN})
