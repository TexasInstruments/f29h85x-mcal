# INTERFACE library wrapping the SysConfig-generated output for the CPU3 image
# of Spi_Example_External_Loopback.
#
# The generated sources are produced by running spi_slave_tester.syscfg
# (committed in this same directory) through SysConfig. They are also committed
# here so the example builds standalone with no prior tool run required.
#
# board.c, device.c, ti_drivers_config.c and ti_dpl_config.c are compiled as
# part of this library, since the CPU3 application calls Device_init() and
# Board_init() (declared in the generated board.h / device.h). The remaining
# generated files are headers and build metadata, consumed via the include path
# exposed below.

add_library(Spi_Example_External_Loopback_c29x3_SysCfg INTERFACE)

target_include_directories(Spi_Example_External_Loopback_c29x3_SysCfg
                           INTERFACE ${CMAKE_CURRENT_LIST_DIR}/)

target_sources(
    Spi_Example_External_Loopback_c29x3_SysCfg
    INTERFACE ${CMAKE_CURRENT_LIST_DIR}/board.c
              ${CMAKE_CURRENT_LIST_DIR}/device.c
              ${CMAKE_CURRENT_LIST_DIR}/ti_drivers_config.c
              ${CMAKE_CURRENT_LIST_DIR}/ti_dpl_config.c)
