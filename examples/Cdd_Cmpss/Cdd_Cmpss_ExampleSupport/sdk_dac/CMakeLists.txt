add_library(Cdd_Cmpss_SdkDac INTERFACE)

target_include_directories(Cdd_Cmpss_SdkDac
                           INTERFACE ${CMAKE_CURRENT_LIST_DIR}/include)

target_sources(Cdd_Cmpss_SdkDac INTERFACE ${CMAKE_CURRENT_LIST_DIR}/src/dac.c)
