# INTERFACE library wrapping the SysConfig CONFIGURE-mode generated output for
# the CPU3 image of RA_Example_SysCfgToEbIntegration.
#
# The generated sources are produced by running the CPU3 .syscfg file through
# sysconfig_cli with the SETUP .syscfg supplied via --resourceAllocation. The
# files are committed next to this CMakeLists.txt so the example builds
# standalone with no prior tool runs required.
#
# The CPU3 image is SDK-only (no MCAL/CDD drivers linked); this sub-library
# therefore only exposes the generated sources and their include path.

add_library(RA_Example_SysCfgToEbIntegration_RA_c29x3_SysCfg INTERFACE)

target_include_directories(RA_Example_SysCfgToEbIntegration_RA_c29x3_SysCfg
                           INTERFACE ${CMAKE_CURRENT_LIST_DIR}/)
