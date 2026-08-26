project(Cdd_Cmpss_Example_EpwmTripDE LANGUAGES C ASM)

if(NOT TARGET hw_include)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/hw_include/
                     ${CMAKE_BINARY_DIR}/hw_include)
endif()

if(NOT TARGET AUTOSAR_Types)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/BSW_Stubs/AUTOSAR_Types/
                     ${CMAKE_BINARY_DIR}/AUTOSAR_Types)
endif()

if(NOT TARGET MemMap)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/BSW_Stubs/MemMap/
                     ${CMAKE_BINARY_DIR}/MemMap)
endif()

if(NOT TARGET Mcal_Lib)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/Mcal_Lib/
                     ${CMAKE_BINARY_DIR}/Mcal_Lib)
endif()

if(NOT TARGET Det)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/BSW_Stubs/Det/
                     ${CMAKE_BINARY_DIR}/Det)
endif()

if(NOT TARGET Dem)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/BSW_Stubs/Dem/
                     ${CMAKE_BINARY_DIR}/Dem)
endif()

if(NOT TARGET Os)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/BSW_Stubs/Os/
                     ${CMAKE_BINARY_DIR}/Os)
endif()

if(NOT TARGET EcuM)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/BSW_Stubs/EcuM/
                     ${CMAKE_BINARY_DIR}/EcuM)
endif()

if(NOT TARGET Mcu)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/Mcu/
                     ${CMAKE_BINARY_DIR}/Mcu)
endif()

if(NOT TARGET SchM_Mcu)
    add_subdirectory(
        ${PROJECT_ROOT_DIRECTORY}/drivers/BSW_Stubs/SchM/Mcu/
        ${CMAKE_BINARY_DIR}/Cdd_Cmpss/Cdd_Cmpss_Example_EpwmTripDE/SchM_Mcu)
endif()

if(NOT TARGET Port)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/Port/
                     ${CMAKE_BINARY_DIR}/Port)
endif()

if(NOT TARGET SchM_Port)
    add_subdirectory(
        ${PROJECT_ROOT_DIRECTORY}/drivers/BSW_Stubs/SchM/Port/
        ${CMAKE_BINARY_DIR}/Cdd_Cmpss/Cdd_Cmpss_Example_EpwmTripDE/SchM_Port)
endif()

if(NOT TARGET Cdd_Cmpss)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/Cdd_Cmpss/
                     ${CMAKE_BINARY_DIR}/Cdd_Cmpss/Cdd_Cmpss_Driver)
endif()

if(NOT TARGET SchM_Cdd_Cmpss)
    add_subdirectory(
        ${PROJECT_ROOT_DIRECTORY}/drivers/BSW_Stubs/SchM/Cdd_Cmpss/
        ${CMAKE_BINARY_DIR}/Cdd_Cmpss/Cdd_Cmpss_Example_EpwmTripDE/SchM_Cdd_Cmpss
    )
endif()

if(NOT TARGET Cdd_Pwm)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/Cdd_Pwm/
                     ${CMAKE_BINARY_DIR}/Cdd_Pwm/Cdd_Pwm_Driver)
endif()

if(NOT TARGET SchM_Cdd_Pwm)
    add_subdirectory(
        ${PROJECT_ROOT_DIRECTORY}/drivers/BSW_Stubs/SchM/Cdd_Pwm/
        ${CMAKE_BINARY_DIR}/Cdd_Cmpss/Cdd_Cmpss_Example_EpwmTripDE/SchM_Cdd_Pwm)
endif()

if(NOT TARGET Cdd_Xbar)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/drivers/Cdd_Xbar/
                     ${CMAKE_BINARY_DIR}/Cdd_Xbar/Cdd_Xbar_Driver)
endif()

if(NOT TARGET DeviceSupport)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/examples/DeviceSupport
                     ${CMAKE_BINARY_DIR}/DeviceSupport)
endif()

if(NOT TARGET AppUtils)
    add_subdirectory(${PROJECT_ROOT_DIRECTORY}/examples/AppUtils
                     ${CMAKE_BINARY_DIR}/AppUtils)
endif()

if(NOT TARGET Cdd_Cmpss_SdkDac)
    add_subdirectory(
        ${PROJECT_ROOT_DIRECTORY}/examples/Cdd_Cmpss/Cdd_Cmpss_ExampleSupport/sdk_dac
        ${CMAKE_BINARY_DIR}/Cdd_Cmpss_SdkDac)
endif()

if(NOT TARGET Cdd_Cmpss_Example_EpwmTripDE_Config)
    add_subdirectory(
        ${CMAKE_CURRENT_SOURCE_DIR}/${BUILD_DEVICE}/Cdd_Cmpss_Example_EpwmTripDE_Config/
    )
endif()

add_link_options(-Wl,--stack_size=0x10000)
add_link_options(-Wl,--heap_size=0x1000)
add_link_options(
    -Wl,--xml_link_info=${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_linkInfo.xml
)
add_link_options(-Wl,-m=${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.map)

select_linker_file("ALL" "cpu1")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY
    ${PROJECT_ROOT_DIRECTORY}/build/assets/examples/${PROJECT_NAME}/)

add_executable(${PROJECT_NAME} Cdd_Cmpss_Example_EpwmTripDE.c)

target_link_libraries(
    ${PROJECT_NAME}
    PRIVATE Cdd_Cmpss_Example_EpwmTripDE_Config
            Cdd_Cmpss
            SchM_Cdd_Cmpss
            Cdd_Pwm
            SchM_Cdd_Pwm
            Cdd_Xbar
            DeviceSupport
            AppUtils
            Cdd_Cmpss_SdkDac
            Mcu
            SchM_Mcu
            Port
            SchM_Port
            hw_include
            AUTOSAR_Types
            Det
            Dem
            Mcal_Lib
            MemMap
            EcuM
            Os)

add_custom_command(
    TARGET ${PROJECT_NAME}
    POST_BUILD
    COMMAND
        ${CMAKE_COMMAND} -E copy
        "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_linkInfo.xml"
        "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.map"
        ${PROJECT_ROOT_DIRECTORY}/build/assets/examples/${PROJECT_NAME}/)

postbuild(${PROJECT_NAME}
          ${PROJECT_ROOT_DIRECTORY}/build/assets/examples/${PROJECT_NAME})
