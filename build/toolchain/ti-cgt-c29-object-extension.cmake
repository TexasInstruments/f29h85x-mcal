# -----------------------------------------------------------------------------
# build/toolchain/ti-cgt-c29-object-extension.cmake
# -----------------------------------------------------------------------------
# TI CCS/c29clang natively names compiled objects
# "<source-name-without-extension>.o" (e.g. "Can.c" -> "Can.o"), not CMake's
# Ninja/Makefiles generator default on Windows of
# "<source-name-with-extension>.obj" (e.g. "Can.c.obj").
#
# This matters because SysConfig-generated linker command files (e.g.
# examples/SSU/SSU_Example_FFI/F29H85x/SSU_Example_FFI_SysCfg/linker.cmd)
# place SECTIONS by literal object filename (e.g. "device.o(.text)"), so
# CMake's object outputs must match that native ".o" naming convention for
# every target built with this toolchain.
#
# Setting CMAKE_<LANG>_OUTPUT_EXTENSION directly in the toolchain file
# (build/toolchain/ti-cgt-c29-clang.cmake) does NOT work: CMake's own
# CMake<LANG>Information.cmake modules (e.g. CMakeCInformation.cmake)
# unconditionally set CMAKE_<LANG>_OUTPUT_EXTENSION to ".obj" on Windows
# *after* the toolchain file has already run, silently clobbering any value
# set there.
#
# CMAKE_USER_MAKE_RULES_OVERRIDE[_<LANG>] is the mechanism CMake provides
# specifically to override such rule variables: CMake<LANG>Information.cmake
# include()s the file(s) named by these variables near the very end, after
# all of its own default/platform/compiler-specific assignments, so any
# value set here is guaranteed to take effect. See
# CMakeCInformation.cmake/CMakeCXXInformation.cmake/CMakeASMInformation.cmake
# for the include() call sites.
# -----------------------------------------------------------------------------

set(CMAKE_C_OUTPUT_EXTENSION_REPLACE 1)
set(CMAKE_C_OUTPUT_EXTENSION ".o")

set(CMAKE_CXX_OUTPUT_EXTENSION_REPLACE 1)
set(CMAKE_CXX_OUTPUT_EXTENSION ".o")

set(CMAKE_ASM_OUTPUT_EXTENSION_REPLACE 1)
set(CMAKE_ASM_OUTPUT_EXTENSION ".o")
