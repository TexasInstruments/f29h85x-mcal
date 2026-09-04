# INTERFACE library wrapping the EB Tresos generated configuration output for
# the CPU1 image of RA_Example_SysCfgToEbIntegration.
#
# The XDMs, generated output/ tree, and EB Tresos scaffolding are all committed
# so the example builds standalone with no prior tool runs required.

add_library(RA_Example_SysCfgToEbIntegration_Config INTERFACE)

target_include_directories(RA_Example_SysCfgToEbIntegration_Config
                           INTERFACE ${CMAKE_CURRENT_LIST_DIR}/output/include/)

target_sources(
    RA_Example_SysCfgToEbIntegration_Config
    INTERFACE ${CMAKE_CURRENT_LIST_DIR}/output/src/Mcu_Cfg.c
              ${CMAKE_CURRENT_LIST_DIR}/output/src/Port_Cfg.c
              ${CMAKE_CURRENT_LIST_DIR}/output/src/EcuM_Cfg.c
              ${CMAKE_CURRENT_LIST_DIR}/output/src/Os_Cfg.c)
