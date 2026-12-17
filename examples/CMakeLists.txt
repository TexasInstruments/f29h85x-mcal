# Macro implementation
macro(SUBDIRLIST subdirlist curdir)
    file(
        GLOB subdirectories
        LIST_DIRECTORIES true
        RELATIVE ${curdir}
        ${curdir}/*)
    set(dirlist "")
    foreach(subdir ${subdirectories})
        if(IS_DIRECTORY ${curdir}/${subdir})
            if(EXISTS ${curdir}/${subdir}/CMakeLists.txt)
                # Check if any device folders (F29*) exist in the example
                file(
                    GLOB device_folders
                    LIST_DIRECTORIES true
                    ${curdir}/${subdir}/F29*)
                list(LENGTH device_folders device_folder_count)

                # Add target if: no device folders exist (device-agnostic
                # example) OR the selected BUILD_DEVICE folder exists
                if(device_folder_count EQUAL 0
                   OR IS_DIRECTORY ${curdir}/${subdir}/${BUILD_DEVICE})
                    # Pre-check the candidate's own target_requires(...)
                    # declaration (if any) BEFORE calling add_subdirectory(), so
                    # that examples with an unmet tool/dependency requirement
                    # (see build/toolchain/tool-detection.cmake) are never added
                    # at all -- avoiding a "phantom" empty target/IDE-project
                    # entry for a build that does nothing.
                    mcal_check_subdir_requirements(
                        ${curdir}/${subdir}/CMakeLists.txt _mcal_reqs_ok
                        _mcal_reqs_missing)
                    if(_mcal_reqs_ok)
                        add_subdirectory(${curdir}/${subdir}
                                         ${CMAKE_BINARY_DIR}/${subdir})
                        # Only add to dirlist if it's a target and not an
                        # INTERFACE library
                        if(TARGET ${subdir})
                            get_target_property(target_type ${subdir} TYPE)
                            if(NOT target_type STREQUAL "INTERFACE_LIBRARY")
                                list(APPEND dirlist ${subdir})
                            endif()
                        endif()
                    else()
                        message(
                            STATUS
                                "Skipping ${subdir}: missing required dependency/dependencies: ${_mcal_reqs_missing}"
                        )
                    endif()
                else()
                    message(
                        STATUS
                            "Skipping ${subdir}: Example not supported for '${BUILD_DEVICE}'"
                    )
                endif()
            endif()
        endif()
    endforeach()
    set(${subdirlist} ${dirlist})
endmacro()

# Add the module name to the module_list. Don't edit anything else.
set(module_list
    "Mcu"
    "Gpt"
    "Dio"
    "Port"
    "Can"
    "Wdg"
    "Cdd_Xbar"
    "Lin"
    "Spi"
    "Cdd_Sent"
    "Cdd_Uart"
    "Cdd_Adc"
    "Cdd_Ecap"
    "Cdd_I2c"
    "Cdd_Pwm"
    "Cdd_Ipc"
    "Cdd_Dma"
    "RA"
    "SSU"
    "Cdd_Cmpss"
    "Fls"
    "Fls_Fapi"
    "Rtdma"
    "DeviceSupport"
    "Empty_Projects"
    "Demos")
set(example_list "")

foreach(example ${module_list})

    message(STATUS "Adding ${example} subdirectory")
    subdirlist(subdir_${example} ${CMAKE_CURRENT_SOURCE_DIR}/${example})

    list(APPEND example_list ${subdir_${example}})

    # Add custom target to build all the examples of a module. Example: To run
    # all the examples of the Mcu module give the below command: cmake --build
    # <path/to/the/artefacts> -t Mcu_Examples Use --clean-first after the path,
    # to clean before building another target.
    add_custom_target(${example}_Examples DEPENDS ${subdir_${example}})

endforeach()

# Add custom target examples to build all the examples. Run cmake --build
# <path/to/the/artefacts> -t examples to build all the examples.
add_custom_target(examples DEPENDS ${example_list})

# Save the example_list to a file
file(WRITE ${CMAKE_BINARY_DIR}/example_list.txt "${example_list}")
