cmake_minimum_required(VERSION 3.30.2)

project(F29x_MCAL LANGUAGES C ASM)

set(PROJECT_ROOT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

# Find the Python executable
find_program(python_tool NAMES python python3)

# Path to the signing script folder
set(SIGNING_DIRECTORY ${PROJECT_ROOT_DIRECTORY}/build/toolchain/signing)

# Option to use dummy certificate for signing
option(DUMMY_CERT "Use dummy certificate for signing" ON)

# Path to the dummy certificate used when DUMMY_CERT signing option is enabled
if(DUMMY_CERT)
    set(DUMMY_CERT_FLASH_PATH
        "${SIGNING_DIRECTORY}/dummycert/dummy_cert_crypto_unlock_flash.cert")
endif()

# Set FLASH as the default BUILD_CONFIGURATION. The selected build configuration
# applies to all the modules.
set(BUILD_CONFIGURATION
    "FLASH"
    CACHE STRING "User-option to select RAM/FLASH build configuration.\n")

# Abort CMake build when an invalid BUILD_CONFIGURATION is passed on the
# terminal/console
if(BUILD_CONFIGURATION MATCHES "RAM" OR BUILD_CONFIGURATION MATCHES "FLASH")
    message(
        STATUS
            "\nSelected ${BUILD_CONFIGURATION} build configuration for all the modules\n"
    )
else()
    message(
        FATAL_ERROR
            "Only RAM & FLASH build configurations are supported. Select either RAM or FLASH.\n"
    )
endif()

# Set FALSE as the BUILD_EMULATE. The selected build configuration for emulation
# Set BUILD_EMULATE as TRUE along with BUILD_DEVICE to emulate F29P32x and
# F29P58x
set(BUILD_EMULATE
    "FALSE"
    CACHE STRING "User-option to select TRUE/FALSE BUILD_EMULATE.\n")

# Set F29H85x as the default Variant. The selected build configuration
set(BUILD_DEVICE
    "F29H85x"
    CACHE STRING
          "User-option to select F29H85x/F29P32x/F29P58x build configuration.\n"
)

# Abort CMake build when an invalid BUILD_DEVICE is passed on the
# terminal/console
if(BUILD_DEVICE MATCHES "F29H85x"
   OR BUILD_DEVICE MATCHES "F29P32x"
   OR BUILD_DEVICE MATCHES "F29P58x")
    message(
        STATUS
            "\nSelected ${BUILD_DEVICE} build configuration for all the modules\n"
    )
else()
    message(
        FATAL_ERROR
            "Only F29H85x, F29P32x & F29P58x build variants are supported. Select either one of them.\n"
    )
endif()

# Minimum/recommended version requirements for external tools/dependencies.
# These are centralized here so maintainers can bump a required version without
# hunting through nested CMake files. Consumed by
# build/toolchain/tool-detection.cmake.
#
# CCS and SysConfig use a MINIMUM version: any auto-detected install below this
# version is rejected (treated unavailable); an explicit user-provided path
# below this version only warns and is still accepted.
set(CCS_MIN_VERSION
    "21.1.0"
    CACHE
        STRING
        "Minimum required Code Composer Studio (CCS) version for auto-detected installs.\n"
)
set(SYSCFG_MIN_VERSION
    "1.29.1"
    CACHE
        STRING
        "Minimum required SysConfig (SysCfg) version for auto-detected installs.\n"
)

# The F29H85x SDK uses a RECOMMENDED (not minimum) version: SDK compatibility is
# not guaranteed to be monotonic with version number, so both lower AND higher
# versions than this recommended version may break compatibility. Any
# detected/provided SDK version that does not exactly match this value is still
# accepted (never rejected), but a WARNING is emitted asking the user to verify
# compatibility in the MCAL User Guide.
set(F29H85X_SDK_RECOMMENDED_VERSION
    "26.01.01"
    CACHE
        STRING
        "Recommended F29H85x SDK version. Other versions (lower or higher) are accepted but may not be compatible; verify in the MCAL User Guide.\n"
)

# The c29clang uses a RECOMMENDED (not minimum) version: Compiler compatibility
# is not guaranteed to be monotonic with version number, so both lower AND
# higher versions than this recommended version may break compatibility. Any
# detected/provided compiler version that does not exactly match this value is
# still accepted (never rejected), but a WARNING is emitted asking the user to
# verify compatibility in the MCAL User Guide.
set(C29CLANG_RECOMMENDED_VERSION
    "2.2.2.LTS"
    CACHE
        STRING
        "Recommended TI CGT C29 Clang compiler (c29clang) version. Other versions (lower or higher) are accepted but may not be compatible; verify in the MCAL User Guide.\n"
)

# Include tool/dependency detection and the target_requires() dependency
# declaration framework used by examples/ and tests/.
include(${CMAKE_CURRENT_SOURCE_DIR}/build/toolchain/tool-detection.cmake)

# Define BUILD_DEVICE_F29xx macro and only for C and CXX files
if(BUILD_EMULATE MATCHES "TRUE")
    add_compile_options(
        $<$<COMPILE_LANGUAGE:C,CXX>:-DBUILD_DEVICE_${BUILD_DEVICE}>)
endif()

# Macro to select the appropriate linker file based on
# BUILD_DEVICE,BUILD_CONFIGURATION , LINKER_FILE_TYPE and CORE Usage:
# select_linker_file([LINKER_FILE_TYPE] [CORE]) LINKER_FILE_TYPE values :
# DEFAULT , ALL

macro(select_linker_file LINKER_FILE_TYPE CORE)

    # Base path for linker files
    set(LINKER_BASE_PATH
        "${PROJECT_ROOT_DIRECTORY}/examples/DeviceSupport/LinkerCMD")

    # Convert BUILD_DEVICE to lowercase for filename
    string(TOLOWER ${BUILD_DEVICE} VARIANT_LOWER)
    string(TOLOWER ${BUILD_CONFIGURATION} CONFIG_TYPE)

    # Check if we need the "_all" suffix based on LINKER_FILE_TYPE and
    # BUILD_DEVICE
    if(("${LINKER_FILE_TYPE}" MATCHES "ALL")
       AND (("${BUILD_CONFIGURATION}" MATCHES "RAM"))
       AND (BUILD_DEVICE MATCHES "F29H85x"))
        set(SUFFIX "_all")
    else()
        set(SUFFIX "")
    endif()

    # Construct the linker file path using the naming convention
    set(LINKER_FILE
        "${LINKER_BASE_PATH}/${VARIANT_LOWER}_${CONFIG_TYPE}_lnk_${CORE}${SUFFIX}.cmd"
    )

    # Add link options for the linker file
    add_link_options(${LINKER_FILE})
endmacro()

# Macro to run preBuild.py: converts each supplied CPU.out to a raw binary,
# generates a per-target cpuAppSecN.c sized from it, and adds that source to the
# target. Sets ${PROJECT_NAME}_CPU2_APP_BIN / _CPU3_APP_BIN for use with
# POSTBUILD(). Usage: PREBUILD(PROJECT_NAME [CPU2_APP_PATH <path-to-.out>]
# [CPU3_APP_PATH <path-to-.out>]) - both optional/independent; call after
# add_executable().
macro(PREBUILD PROJECT_NAME)
    # Parse optional arguments for additional CPU cores
    cmake_parse_arguments(ARG "" "CPU2_APP_PATH;CPU3_APP_PATH" "" ${ARGN})

    set(PREBUILD_CMD ${python_tool} ${SIGNING_DIRECTORY}/preBuild.py)
    set(PREBUILD_OUTPUTS "")
    set(PREBUILD_DEPENDS "")

    foreach(N 2 3)
        if(ARG_CPU${N}_APP_PATH)
            set(${PROJECT_NAME}_CPU${N}_APP_BIN
                ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_cpu${N}App.bin)
            set(CPU${N}_SEC_FILE
                ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_cpuAppSec${N}.c)

            add_custom_command(
                OUTPUT ${${PROJECT_NAME}_CPU${N}_APP_BIN}
                COMMAND ${CMAKE_OBJCOPY} -O binary ${ARG_CPU${N}_APP_PATH}
                        ${${PROJECT_NAME}_CPU${N}_APP_BIN}
                DEPENDS ${ARG_CPU${N}_APP_PATH})

            list(APPEND PREBUILD_CMD --cpu${N}-sec-file ${CPU${N}_SEC_FILE}
                 --cpu${N}app-path ${${PROJECT_NAME}_CPU${N}_APP_BIN})
            list(APPEND PREBUILD_OUTPUTS ${CPU${N}_SEC_FILE})
            list(APPEND PREBUILD_DEPENDS ${${PROJECT_NAME}_CPU${N}_APP_BIN})

            target_sources(${PROJECT_NAME} PRIVATE ${CPU${N}_SEC_FILE})
        endif()
    endforeach()

    # Single preBuild.py invocation passing whichever CPU2/CPU3 args were
    # supplied (both together if both are present)
    if(PREBUILD_OUTPUTS)
        add_custom_command(
            OUTPUT ${PREBUILD_OUTPUTS}
            COMMAND ${PREBUILD_CMD}
            DEPENDS ${PREBUILD_DEPENDS})
    endif()
endmacro()

# Macro to sign(add certificate) the generated .out files. For multi-core CPU1
# projects, pass CPU2_APP_PATH and/or CPU3_APP_PATH (both optional and
# independent) to have postBuild.py merge the corresponding CPU2/CPU3
# application binary into the CPU1 .out. Usage: POSTBUILD(PROJECT_NAME
# PROJECT_BIN_PATH [CPU2_APP_PATH <path>] [CPU3_APP_PATH <path>])
macro(POSTBUILD PROJECT_NAME PROJECT_BIN_PATH)
    # Parse optional arguments for additional CPU cores
    cmake_parse_arguments(ARG "" "CPU2_APP_PATH;CPU3_APP_PATH" "" ${ARGN})

    set(DUMMY_CERT_FLASH_ARG "")
    if(DUMMY_CERT AND NOT BUILD_CONFIGURATION MATCHES "RAM")
        set(DUMMY_CERT_ARG "1")
        set(DUMMY_CERT_FLASH_ARG "--dummy-cert-flash"
                                 "${DUMMY_CERT_FLASH_PATH}")
    else()
        # Dummy certificate signing applies only to FLASH builds; RAM builds
        # always use 0, regardless of the DUMMY_CERT option value.
        set(DUMMY_CERT_ARG "0")
    endif()
    set(SIGNING_CMD
        ${python_tool}
        ${SIGNING_DIRECTORY}/postBuild.py
        --objcopy
        ${CMAKE_OBJCOPY}
        --proj-name
        ${PROJECT_NAME}
        --scripts
        ${SIGNING_DIRECTORY}
        --sign-script
        ${SIGNING_DIRECTORY}/mcu_rom_image_gen.py
        --sign-key
        ${SIGNING_DIRECTORY}/mcu_custMpk.pem
        --dummy-cert
        ${DUMMY_CERT_ARG}
        ${DUMMY_CERT_FLASH_ARG})
    if(ARG_CPU2_APP_PATH)
        list(APPEND SIGNING_CMD --cpu2app-path ${ARG_CPU2_APP_PATH})
    endif()
    if(ARG_CPU3_APP_PATH)
        list(APPEND SIGNING_CMD --cpu3app-path ${ARG_CPU3_APP_PATH})
    endif()
    add_custom_command(
        TARGET ${PROJECT_NAME}
        POST_BUILD
        WORKING_DIRECTORY ${PROJECT_BIN_PATH}
        COMMAND ${SIGNING_CMD})
endmacro()

# Macro to generate code from a SysConfig (.syscfg) file as a pre-build step for
# a given target, and optionally open it in the SysConfig GUI. Usage:
# GENERATE_SYSCFG(<PROJECT_NAME> <SYSCFG_FILE> <CODEGEN_OUTPUT_DIR>
# [RA_SETUP_SYSCFG_FILE <path>])
#
# Creates two custom targets when SysConfig and the F29H85x SDK are available:
# <PROJECT_NAME>_syscfg_gen   - regenerates code from the .syscfg file
# <PROJECT_NAME>_syscfg_open  - opens the .syscfg file in the SysConfig GUI
# (only created when sysconfig_gui.bat/.sh exists, i.e. a standalone SysConfig
# install; the CCS-bundled SysConfig has no GUI launcher).
macro(GENERATE_SYSCFG PROJECT_NAME SYSCFG_FILE CODEGEN_OUTPUT_DIR)
    if(NOT SYSCFG_FOUND OR NOT F29H85X_SDK_FOUND)
        message(
            STATUS
                "Skipping SysCfg code generation for ${PROJECT_NAME}: SysConfig and/or "
                "F29H85x SDK not found. Specify -DSYSCFG_PATH=<path> and "
                "-DF29H85X_SDK_PATH=<path> to enable SysCfg code generation.")
    else()
        # Parse the optional named parameter RA_SETUP_SYSCFG_FILE out of ARGN
        # (any arguments beyond the 3 formal/positional macro parameters above).
        # CMake's cmake_parse_arguments() supports optional "named"/keyword
        # arguments this way; here it is used with a single one-value keyword
        # since that is all this macro needs.
        cmake_parse_arguments(_GENSYSCFG "" "RA_SETUP_SYSCFG_FILE" "" ${ARGN})

        # $(SYSCFG): SysConfig CLI entry point, per-platform, located at the
        # root of the resolved SysConfig installation (SYSCFG_PATH).
        if(CMAKE_HOST_WIN32)
            set(_syscfg_cli "${SYSCFG_PATH}/sysconfig_cli.bat")
        else()
            set(_syscfg_cli "${SYSCFG_PATH}/sysconfig_cli.sh")
        endif()

        # $(C29SDK_ROOT)/.metadata/sdk.json
        set(_syscfg_sdk_json "${F29H85X_SDK_PATH}/.metadata/sdk.json")

        set(_syscfg_gen_command
            "${_syscfg_cli}" -s "${_syscfg_sdk_json}" --script "${SYSCFG_FILE}"
            -o "${CODEGEN_OUTPUT_DIR}" --compiler ticlang)

        # Presence of the RA_SETUP_SYSCFG_FILE named parameter implies RA mode;
        # no separate RA_MODE flag is needed.
        if(_GENSYSCFG_RA_SETUP_SYSCFG_FILE)
            list(APPEND _syscfg_gen_command --resourceAllocation
                 "${_GENSYSCFG_RA_SETUP_SYSCFG_FILE}")
        endif()

        # Tell the build system which files this generation step (re)writes, so
        # that anything using them gets rebuilt too, not just re-generated.
        file(GLOB_RECURSE _syscfg_known_outputs "${CODEGEN_OUTPUT_DIR}/*")
        list(FILTER _syscfg_known_outputs EXCLUDE REGEX "/excluded/")
        list(FILTER _syscfg_known_outputs EXCLUDE REGEX "CMakeLists\\.txt$")

        # Standalone custom target that performs the SysConfig code generation.
        # Named uniquely per-PROJECT_NAME so multiple targets in the same
        # directory scope can each have their own generation step.
        set(_syscfg_gen_target "${PROJECT_NAME}_syscfg_gen")
        add_custom_target(
            ${_syscfg_gen_target}
            COMMAND ${CMAKE_COMMAND} -E make_directory "${CODEGEN_OUTPUT_DIR}"
            COMMAND ${_syscfg_gen_command}
            COMMAND ${CMAKE_COMMAND} -E remove_directory
                    "${CODEGEN_OUTPUT_DIR}/excluded"
            BYPRODUCTS ${_syscfg_known_outputs}
            COMMENT
                "Generating SysConfig code for ${PROJECT_NAME} from ${SYSCFG_FILE}"
            VERBATIM)

        # Force the generation target to fully complete before PROJECT_NAME
        # begins compilation, on all generators/platforms.
        add_dependencies(${PROJECT_NAME} ${_syscfg_gen_target})

        # ------------------------------------------------------------------
        # Optional GUI-open target: only created when SYSCFG_GUI_FOUND is TRUE
        # (set in tool-detection.cmake). The CCS-bundled SysConfig ships only
        # sysconfig_cli (no GUI), so a standalone SysConfig install is required
        # to open .syscfg files in the GUI.
        # ------------------------------------------------------------------
        if(SYSCFG_GUI_FOUND)
            # GUI mode requires --output; reuse the same CODEGEN_OUTPUT_DIR as
            # the gen command so GUI edits land alongside the generated code.
            set(_open_output_dir "${CODEGEN_OUTPUT_DIR}")

            if(CMAKE_HOST_WIN32)
                set(_syscfg_gui "${SYSCFG_PATH}/sysconfig_gui.bat")
            else()
                set(_syscfg_gui "${SYSCFG_PATH}/sysconfig_gui.sh")
            endif()

            set(_open_command
                "${_syscfg_gui}" -s "${_syscfg_sdk_json}" --script
                "${SYSCFG_FILE}" --output "${_open_output_dir}")

            if(_GENSYSCFG_RA_SETUP_SYSCFG_FILE)
                list(APPEND _open_command --resourceAllocation
                     "${_GENSYSCFG_RA_SETUP_SYSCFG_FILE}")
            endif()

            set(_syscfg_open_target "${PROJECT_NAME}_syscfg_open")
            add_custom_target(
                ${_syscfg_open_target}
                COMMAND ${CMAKE_COMMAND} -E make_directory "${_open_output_dir}"
                COMMAND ${_open_command}
                COMMENT "Opening ${SYSCFG_FILE} in SysConfig GUI"
                VERBATIM)
        endif()

        # Clean up scoped locals so they do not leak into the caller's scope on
        # subsequent macro invocations.
        unset(_syscfg_cli)
        unset(_syscfg_sdk_json)
        unset(_syscfg_gen_command)
        unset(_syscfg_known_outputs)
        unset(_syscfg_gen_target)
        unset(_syscfg_gui)
        unset(_syscfg_open_target)
        unset(_open_output_dir)
        unset(_open_command)
        unset(_GENSYSCFG_RA_SETUP_SYSCFG_FILE)
    endif()
endmacro()

# Settings specific for FLASH build configuration
if(BUILD_CONFIGURATION MATCHES "FLASH")
    # Define "_FLASH" compiler option only for C and CXX files
    add_compile_options($<$<COMPILE_LANGUAGE:C,CXX>:-D_FLASH>)
endif()

# Target to generate build/toolchain/mcal_checksums.md, the per-module MD5
# checksum report for drivers/. Run with: cmake --build <build-dir> --target
# mcal_checksums
add_custom_target(
    mcal_checksums
    COMMAND ${python_tool}
            ${PROJECT_ROOT_DIRECTORY}/build/toolchain/generate_mcal_checksums.py
    WORKING_DIRECTORY ${PROJECT_ROOT_DIRECTORY}
    COMMENT "Generating MCAL module checksums")

# Build driver examples
message(STATUS "Configuring CMake to build examples\n")
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/examples)

