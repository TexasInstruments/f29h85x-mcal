# INTERFACE library wrapping the SysConfig-generated output for the CPU3 image
# of Empty_Project_F29H85x_Sdk_Multicore.
#
# The generated sources are produced by running empty_sdk_project_c29x3.syscfg
# (committed under CCS/) through SysConfig. They are also committed here so the
# example builds standalone with no prior tool run.
#
# board.c, device.c, ti_drivers_config.c and ti_dpl_config.c are compiled as
# part of this library, since the CPU3 application calls Device_init() and
# Board_init() (declared in the generated board.h / device.h).

add_library(Empty_Project_F29H85x_Sdk_Multicore_c29x3_SysCfg INTERFACE)

target_include_directories(Empty_Project_F29H85x_Sdk_Multicore_c29x3_SysCfg
                           INTERFACE ${CMAKE_CURRENT_LIST_DIR}/)

target_sources(
    Empty_Project_F29H85x_Sdk_Multicore_c29x3_SysCfg
    INTERFACE ${CMAKE_CURRENT_LIST_DIR}/board.c
              ${CMAKE_CURRENT_LIST_DIR}/device.c
              ${CMAKE_CURRENT_LIST_DIR}/ti_drivers_config.c
              ${CMAKE_CURRENT_LIST_DIR}/ti_dpl_config.c)
