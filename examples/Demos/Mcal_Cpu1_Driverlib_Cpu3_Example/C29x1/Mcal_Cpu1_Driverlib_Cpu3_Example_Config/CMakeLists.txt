add_library(Mcal_Cpu1_Driverlib_Cpu3_Example_Config INTERFACE)

target_include_directories(Mcal_Cpu1_Driverlib_Cpu3_Example_Config
                           INTERFACE ${CMAKE_CURRENT_LIST_DIR}/output/include/)

target_sources(
    Mcal_Cpu1_Driverlib_Cpu3_Example_Config
    INTERFACE ${CMAKE_CURRENT_LIST_DIR}/output/src/Cdd_Ipc_Cfg.c
              ${CMAKE_CURRENT_LIST_DIR}/output/src/Dem_Cfg.c
              ${CMAKE_CURRENT_LIST_DIR}/output/src/EcuM_Cfg.c
              ${CMAKE_CURRENT_LIST_DIR}/output/src/Mcu_PBcfg.c
              ${CMAKE_CURRENT_LIST_DIR}/output/src/Os_Cfg.c
              ${CMAKE_CURRENT_LIST_DIR}/output/src/Port_PBcfg.c
              ${CMAKE_CURRENT_LIST_DIR}/output/src/Can_Cfg.c
              ${CMAKE_CURRENT_LIST_DIR}/output/src/Can_PBcfg.c
              ${CMAKE_CURRENT_LIST_DIR}/output/src/Cdd_Xbar_Cfg.c)
