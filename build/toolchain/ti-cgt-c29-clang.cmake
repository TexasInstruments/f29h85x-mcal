set(CMAKE_SYSTEM_PROCESSOR c29)
set(CMAKE_SYSTEM_NAME Generic)

if(MINGW OR CYGWIN OR WIN32)
	set(EXECUTABLE_FILE_EXTESION .exe)
endif()

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM     NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY     NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE     NEVER)

# Optionally reduce compiler sanity check when cross-compiling.
set(CMAKE_TRY_COMPILE_TARGET_TYPE         STATIC_LIBRARY)

set(TOOLCHAIN_PREFIX c29)

# Find the compiler with the specified name. PATHS specify additional directories to search in, apart from the default locations.
# Add the compiler path to the PATH environment variable or specify the compiler path on the console.
# Example: cmake -S . --preset <preset_name> -D TCP=<Path/to/the/compiler>
find_program(target_tool NAMES c29clang PATHS ${TCP} ${TCP}/bin)

# Command to be used to mainpulate the paths.
cmake_path(GET target_tool PARENT_PATH bin_path) # Get the bin folder path
cmake_path(GET bin_path PARENT_PATH compiler_path) # Get the compiler path

set(compiler_flags "${cpu_flags}")

set(CMAKE_C_COMPILER ${target_tool} ${compiler_flags})  # Defining C compiler
set(CMAKE_CXX_COMPILER ${target_tool} ${compiler_flags})
set(CMAKE_ASM_COMPILER ${target_tool} ${compiler_flags})

#Adding this here because preset file doesn't support macro expansion
add_link_options(-I${compiler_path}/include/c -I${compiler_path}/include/c++ -I${compiler_path}/include/c29.c0-ti-none-eabi/c++/v1/ -I${compiler_path}/lib)

# Enable the "RAW" LINK_LIBRARY feature so $<LINK_LIBRARY:RAW,item> emits
# items completely unwrapped/undecorated on the link line, instead of
# CMake's default "-Wl,--library=<item>" decoration for unrecognized
# suffixes (not supported out-of-the-box for this custom toolchain).
foreach(_c29_lang C CXX ASM)
    set(CMAKE_${_c29_lang}_LINK_LIBRARY_USING_RAW "<LIBRARY>")
    set(CMAKE_${_c29_lang}_LINK_LIBRARY_USING_RAW_SUPPORTED TRUE)
endforeach()
unset(_c29_lang)

#Adding Linker options to treat warnings as errors and suppress expected warnings
add_link_options(-Wl,--emit_warnings_as_errors -Wl,--diag_suppress=10068 -Wl,--diag_suppress=10325 -Wl,--diag_suppress=10063)

set(CMAKE_EXECUTABLE_SUFFIX_ASM ".out")
set(CMAKE_EXECUTABLE_SUFFIX_C ".out")

# TI CCS/c29clang natively names compiled objects "<source-name-without-
# extension>.o" (e.g. "Can.c" -> "Can.o"), not CMake's Ninja/Makefiles
# generator default on Windows of "<source-name-with-extension>.obj" (e.g.
# "Can.c.obj"). Setting CMAKE_<LANG>_OUTPUT_EXTENSION directly here does NOT
# work: CMake's own CMake<LANG>Information.cmake modules unconditionally set
# it to ".obj" on Windows AFTER this toolchain file has already run,
# clobbering any value set here. CMAKE_USER_MAKE_RULES_OVERRIDE[_<LANG>] is
# the mechanism CMake provides for exactly this: it is include()-d near the
# very end of CMake<LANG>Information.cmake, after all of its own
# default/platform/compiler-specific assignments, guaranteeing our override
# takes effect. See ti-cgt-c29-object-extension.cmake for the actual
# CMAKE_<LANG>_OUTPUT_EXTENSION assignments.
set(CMAKE_USER_MAKE_RULES_OVERRIDE
    "${CMAKE_CURRENT_LIST_DIR}/ti-cgt-c29-object-extension.cmake")
set(CMAKE_USER_MAKE_RULES_OVERRIDE_C
    "${CMAKE_CURRENT_LIST_DIR}/ti-cgt-c29-object-extension.cmake")
set(CMAKE_USER_MAKE_RULES_OVERRIDE_CXX
    "${CMAKE_CURRENT_LIST_DIR}/ti-cgt-c29-object-extension.cmake")
set(CMAKE_USER_MAKE_RULES_OVERRIDE_ASM
    "${CMAKE_CURRENT_LIST_DIR}/ti-cgt-c29-object-extension.cmake")