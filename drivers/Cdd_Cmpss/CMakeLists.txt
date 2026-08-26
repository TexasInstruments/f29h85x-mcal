add_library(Cdd_Cmpss INTERFACE)

target_include_directories(Cdd_Cmpss
                           INTERFACE ${CMAKE_CURRENT_LIST_DIR}/include)

target_sources(
    Cdd_Cmpss INTERFACE ${CMAKE_CURRENT_LIST_DIR}/src/Cdd_Cmpss.c
                        ${CMAKE_CURRENT_LIST_DIR}/src/Cdd_Cmpss_Priv.c)
