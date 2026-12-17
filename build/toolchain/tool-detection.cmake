# -----------------------------------------------------------------------------
# build/toolchain/tool-detection.cmake
# -----------------------------------------------------------------------------
# Consolidated detection and dependency-declaration framework for external
# build tools/dependencies used by the F29x MCAL project:
#   - CCS         : Code Composer Studio installation
#   - SYSCFG      : SysConfig (SysCfg) installation
#   - F29H85X_SDK : F29H85x SDK installation
#
# Resolution order for each tool (NO environment-variable fallback):
#   1. Explicit user-provided cache variable (-D<VAR>=<path>)
#   2. Automatic scan of default/standard installation directories. When
#      multiple candidate installations are found, the highest/latest
#      version is preferred (see _tool_select_latest below).
#   3. Otherwise: unavailable.
#
# Minimum/recommended-version cache variables (CCS_MIN_VERSION,
# SYSCFG_MIN_VERSION, F29H85X_SDK_RECOMMENDED_VERSION) are declared
# centrally in the root CMakeLists.txt and MUST be set BEFORE this file is
# include()-d.
#
# CCS / SysConfig rule (MINIMUM version): an auto-detected
# (default-path-scanned) candidate that fails the minimum version is
# rejected and the tool is treated as unavailable. An explicitly
# user-provided path that fails the minimum version only emits a WARNING
# and is still accepted (the user's override is respected).
#
# F29H85x SDK rule (RECOMMENDED version, not minimum): SDK compatibility is
# not guaranteed to be monotonic with version number -- both lower AND
# higher versions than F29H85X_SDK_RECOMMENDED_VERSION may break
# compatibility. Therefore any detected/provided SDK version that does not
# exactly match the recommended version is NEVER rejected (auto-detected or
# explicit); a WARNING is emitted asking the user to verify compatibility,
# and detection/gating proceeds as if the SDK were
# found.
#
# Generic dependency framework:
#   target_requires(<NAME> [<NAME> ...])
#       Call this macro near the top of any example's or test's own
#       CMakeLists.txt (under examples/ or tests/) to declare that it
#       requires one or more of the detected dependencies above. If any
#       named dependency is unavailable, a STATUS message is printed and
#       the macro immediately return()s out of the *calling* CMakeLists.txt
#       (skipping the rest of it, e.g. target/source definitions). Because
#       it is a macro (not a function), return() affects the including
#       scope, so no changes are required in the parent
#       SUBDIRLIST()/add_subdirectory() loops in examples/CMakeLists.txt or
#       tests/CMakeLists.txt: they already only append a subdirectory's
#       target to their build lists when `TARGET <dir>` exists, which will
#       naturally be false when target_requires() short-circuited.
#
#   Valid names: CCS, SYSCFG, F29H85X_SDK (SDK is accepted as a short alias
#   for F29H85X_SDK).
# -----------------------------------------------------------------------------

# ============================================================================
# Section 1: Cache variable declarations (explicit user overrides)
# ============================================================================
set(CCS_PATH
    ""
    CACHE PATH "Path to Code Composer Studio (CCS) installation.")
set(SYSCFG_PATH
    ""
    CACHE PATH "Path to SysConfig (SysCfg) installation.")
set(F29H85X_SDK_PATH
    ""
    CACHE PATH "Path to F29H85x SDK installation.")

# ============================================================================
# Section 2: Candidate-scanning / latest-version selection helpers
# ============================================================================

# Default/standard root installation directory to scan for TI tools, per
# platform. Windows: "C:/ti". Linux/other: "$ENV{HOME}/ti". This is the ONLY
# place the platform-specific root is defined; all per-tool glob patterns
# below are built from this single variable.
if(CMAKE_HOST_WIN32)
    set(_MCAL_TOOLS_DEFAULT_ROOT "C:/ti")
else()
    set(_MCAL_TOOLS_DEFAULT_ROOT "$ENV{HOME}/ti")
endif()

# Enumerate directories matching a glob pattern (default-path scan).
function(_tool_glob_candidates pattern out_list)
    file(GLOB _matches LIST_DIRECTORIES true ${pattern})
    set(_dirs "")
    foreach(_m ${_matches})
        if(IS_DIRECTORY ${_m})
            list(APPEND _dirs ${_m})
        endif()
    endforeach()
    set(${out_list}
        ${_dirs}
        PARENT_SCOPE)
endfunction()

# Per-tool version-getter functions.
#
# TODO: These are placeholders. Real version detection (e.g. invoking the
# tool executable with --version, or parsing a manifest/product.json file
# shipped with the installation) will be implemented per tool in a follow-up
# change. Until then these return an empty string ("" = unknown version),
# which causes _tool_select_latest() below to fall back to a natural-sort
# heuristic on the candidate paths rather than blocking auto-detection.
# Determine the CCS version by reading the CCS_DOC property from the
# ".installedComponents.properties" file shipped inside every CCS
# installation, e.g.:
#   C:/ti/ccs2110/ccs/.installedComponents.properties
#     CCS_DOC=21.1.0.00012
# The value's build-number component (the trailing ".00014" segment) is
# intentionally dropped -- only the first three MAJOR.MINOR.PATCH components
# are used for version comparison purposes.
function(_ccs_get_version path out_version)
    set(_ccs_props_file "${path}/ccs/.installedComponents.properties")

    if(NOT EXISTS "${_ccs_props_file}")
        set(${out_version}
            ""
            PARENT_SCOPE)
        return()
    endif()

    file(STRINGS "${_ccs_props_file}" _ccs_doc_line REGEX "^CCS_DOC=")
    if(NOT _ccs_doc_line)
        set(${out_version}
            ""
            PARENT_SCOPE)
        return()
    endif()

    # _ccs_doc_line looks like "CCS_DOC=21.1.0.00012"; extract just the
    # first three MAJOR.MINOR.PATCH components (build number is ignored).
    string(REGEX MATCH "CCS_DOC=([0-9]+\\.[0-9]+\\.[0-9]+)" _ccs_doc_match
                 "${_ccs_doc_line}")
    if(_ccs_doc_match)
        set(${out_version}
            "${CMAKE_MATCH_1}"
            PARENT_SCOPE)
    else()
        set(${out_version}
            ""
            PARENT_SCOPE)
    endif()
endfunction()

# Determine the SysConfig (SysCfg) version by invoking its CLI tool with
# --version. On Windows this is "sysconfig_cli.bat" at the root of the
# SysConfig installation; on Linux it is "sysconfig_cli.sh". Example output:
#   1.28.0+4696
# The "+<build>" suffix is stripped for version comparison purposes (CMake's
# VERSION_LESS/VERSION_GREATER/VERSION_EQUAL do not reliably handle a "+"
# separator), but the full string (including the build suffix) is used in
# any warning/status messages for full traceability.
function(_syscfg_get_version path out_version)
    if(CMAKE_HOST_WIN32)
        set(_syscfg_cli "${path}/sysconfig_cli.bat")
    else()
        set(_syscfg_cli "${path}/sysconfig_cli.sh")
    endif()

    if(NOT EXISTS "${_syscfg_cli}")
        set(${out_version}
            ""
            PARENT_SCOPE)
        return()
    endif()

    execute_process(
        COMMAND ${_syscfg_cli} --version
        OUTPUT_VARIABLE _syscfg_version_output
        ERROR_VARIABLE _syscfg_version_output
        OUTPUT_STRIP_TRAILING_WHITESPACE)

    # Expected output, e.g.: "1.28.0+4696"
    string(REGEX MATCH "([0-9]+\\.[0-9]+\\.[0-9]+)" _syscfg_version_match
                 "${_syscfg_version_output}")
    if(_syscfg_version_match)
        set(${out_version}
            "${CMAKE_MATCH_1}"
            PARENT_SCOPE)
    else()
        set(${out_version}
            ""
            PARENT_SCOPE)
    endif()
endfunction()

# Determine the F29H85x SDK version by reading the "version" field from the
# TI Resource Explorer (TIREX) package metadata file shipped inside every
# SDK installation, e.g.:
#   C:/ti/f29h85x-sdk_26_00_00/.metadata/.tirex/package.tirex.json
#     [{ "id": "f29h85x-sdk", ..., "version": "26.00.00", ... }]
function(_f29h85x_sdk_get_version path out_version)
    set(_sdk_tirex_file "${path}/.metadata/.tirex/package.tirex.json")

    if(NOT EXISTS "${_sdk_tirex_file}")
        set(${out_version}
            ""
            PARENT_SCOPE)
        return()
    endif()

    file(READ "${_sdk_tirex_file}" _sdk_tirex_content)
    string(REGEX MATCH "\"version\"[ \t]*:[ \t]*\"([0-9.]+)\""
                 _sdk_tirex_match "${_sdk_tirex_content}")
    if(_sdk_tirex_match)
        set(${out_version}
            "${CMAKE_MATCH_1}"
            PARENT_SCOPE)
    else()
        set(${out_version}
            ""
            PARENT_SCOPE)
    endif()
endfunction()

# Select the highest/latest-version candidate from a list of installation
# directories. If every candidate reports a known version (via
# <getter_function>), the numerically highest version wins. Otherwise, falls
# back to a natural-sort of the candidate paths (descending) so that, e.g.,
# ".../ccs2110" is preferred over ".../ccs2005" even before real per-tool
# version extraction is implemented.
function(_tool_select_latest candidates getter_function out_path out_version)
    set(_best_path "")
    set(_best_version "")
    set(_all_versioned TRUE)

    foreach(_candidate ${candidates})
        cmake_language(CALL ${getter_function} ${_candidate} _candidate_version)
        if(NOT _candidate_version)
            set(_all_versioned FALSE)
        endif()
        if(_best_path STREQUAL "")
            set(_best_path ${_candidate})
            set(_best_version ${_candidate_version})
        elseif(_candidate_version
               AND _best_version
               AND _candidate_version VERSION_GREATER _best_version)
            set(_best_path ${_candidate})
            set(_best_version ${_candidate_version})
        endif()
    endforeach()

    if(NOT _all_versioned)
        # Fall back to natural-sort heuristic across all candidates.
        set(_sorted ${candidates})
        list(SORT _sorted COMPARE NATURAL ORDER DESCENDING)
        list(GET _sorted 0 _best_path)
        cmake_language(CALL ${getter_function} ${_best_path} _best_version)
    endif()

    set(${out_path}
        ${_best_path}
        PARENT_SCOPE)
    set(${out_version}
        ${_best_version}
        PARENT_SCOPE)
endfunction()

# ============================================================================
# Section 3: CCS detection
# ============================================================================
set(CCS_FOUND FALSE)
set(CCS_DETECTED_VERSION "")
if(CCS_PATH)
    if(IS_DIRECTORY "${CCS_PATH}")
        set(CCS_FOUND TRUE)
        _ccs_get_version(${CCS_PATH} _ccs_version)
        set(CCS_DETECTED_VERSION "${_ccs_version}")
        if(_ccs_version AND _ccs_version VERSION_LESS CCS_MIN_VERSION)
            message(
                WARNING
                    "Explicit CCS_PATH (${CCS_PATH}) reports version ${_ccs_version}, "
                    "which is below the minimum required CCS_MIN_VERSION (${CCS_MIN_VERSION}). "
                    "Proceeding anyway since the path was explicitly provided.")
        endif()
    else()
        message(
            WARNING "CCS_PATH ('${CCS_PATH}') does not exist. Treating CCS as unavailable."
        )
        set(CCS_PATH
            ""
            CACHE PATH "Path to Code Composer Studio (CCS) installation." FORCE)
    endif()
else()
    # Default-path scan (per platform). No environment-variable fallback.
    _tool_glob_candidates("${_MCAL_TOOLS_DEFAULT_ROOT}/ccs*" _ccs_candidates)
    if(_ccs_candidates)
        _tool_select_latest("${_ccs_candidates}" _ccs_get_version
                            _ccs_latest_path _ccs_latest_version)
        if(_ccs_latest_version AND _ccs_latest_version VERSION_LESS
                                    CCS_MIN_VERSION)
            message(
                WARNING
                    "Auto-detected CCS at '${_ccs_latest_path}' reports version "
                    "${_ccs_latest_version}, which is below the minimum required "
                    "CCS_MIN_VERSION (${CCS_MIN_VERSION}). Treating CCS as unavailable."
            )
            set(CCS_FOUND FALSE)
        else()
            set(CCS_PATH
                "${_ccs_latest_path}"
                CACHE PATH "Path to Code Composer Studio (CCS) installation." FORCE)
            set(CCS_FOUND TRUE)
            set(CCS_DETECTED_VERSION "${_ccs_latest_version}")
        endif()
    endif()
endif()

# ============================================================================
# Section 4: SysConfig (SysCfg) detection
#   Resolution order: explicit SYSCFG_PATH -> bundled within CCS_PATH
#   (preferred, since SysConfig is typically shipped inside a CCS
#   installation at "<ccs_root>/ccs/utils/sysconfig_<version>", e.g.
#   "C:/ti/ccs2110/ccs/utils/sysconfig_1.21.1") -> standalone default-path
#   scan -> unavailable. When multiple versioned "sysconfig_*" candidates
#   exist under a single CCS installation, the highest version is selected.
# ============================================================================
set(SYSCFG_FOUND FALSE)
set(SYSCFG_DETECTED_VERSION "")
if(SYSCFG_PATH)
    if(IS_DIRECTORY "${SYSCFG_PATH}")
        set(SYSCFG_FOUND TRUE)
        _syscfg_get_version(${SYSCFG_PATH} _syscfg_version)
        set(SYSCFG_DETECTED_VERSION "${_syscfg_version}")
        if(_syscfg_version AND _syscfg_version VERSION_LESS SYSCFG_MIN_VERSION)
            message(
                WARNING
                    "Explicit SYSCFG_PATH (${SYSCFG_PATH}) reports version ${_syscfg_version}, "
                    "which is below the minimum required SYSCFG_MIN_VERSION (${SYSCFG_MIN_VERSION}). "
                    "Proceeding anyway since the path was explicitly provided.")
        endif()
    else()
        message(
            WARNING
                "SYSCFG_PATH ('${SYSCFG_PATH}') does not exist. Treating SysConfig as unavailable."
        )
        set(SYSCFG_PATH
            ""
            CACHE PATH "Path to SysConfig (SysCfg) installation." FORCE)
    endif()
else()
    # Prefer the SysConfig bundled within a resolved CCS installation over a
    # standalone install, since this is the typical/recommended layout.
    set(_syscfg_bundled_candidates "")
    if(CCS_FOUND)
        _tool_glob_candidates("${CCS_PATH}/ccs/utils/sysconfig_*"
                               _syscfg_bundled_candidates)
    endif()

    if(_syscfg_bundled_candidates)
        _tool_select_latest("${_syscfg_bundled_candidates}" _syscfg_get_version
                            _syscfg_latest_path _syscfg_latest_version)
        if(_syscfg_latest_version AND _syscfg_latest_version VERSION_LESS
                                       SYSCFG_MIN_VERSION)
            message(
                WARNING
                    "SysConfig bundled with CCS at '${_syscfg_latest_path}' reports version "
                    "${_syscfg_latest_version}, which is below the minimum required "
                    "SYSCFG_MIN_VERSION (${SYSCFG_MIN_VERSION}). Treating SysConfig as unavailable."
            )
            set(SYSCFG_FOUND FALSE)
        else()
            set(SYSCFG_PATH
                "${_syscfg_latest_path}"
                CACHE PATH "Path to SysConfig (SysCfg) installation." FORCE)
            set(SYSCFG_FOUND TRUE)
            set(SYSCFG_DETECTED_VERSION "${_syscfg_latest_version}")
        endif()
    else()
        # Standalone default-path scan. No environment-variable fallback.
        _tool_glob_candidates("${_MCAL_TOOLS_DEFAULT_ROOT}/sysconfig_*"
                               _syscfg_candidates)
        if(_syscfg_candidates)
            _tool_select_latest("${_syscfg_candidates}" _syscfg_get_version
                                _syscfg_latest_path _syscfg_latest_version)
            if(_syscfg_latest_version AND _syscfg_latest_version VERSION_LESS
                                           SYSCFG_MIN_VERSION)
                message(
                    WARNING
                        "Auto-detected SysConfig at '${_syscfg_latest_path}' reports version "
                        "${_syscfg_latest_version}, which is below the minimum required "
                        "SYSCFG_MIN_VERSION (${SYSCFG_MIN_VERSION}). Treating SysConfig as unavailable."
                )
                set(SYSCFG_FOUND FALSE)
            else()
                set(SYSCFG_PATH
                    "${_syscfg_latest_path}"
                    CACHE PATH "Path to SysConfig (SysCfg) installation." FORCE)
                set(SYSCFG_FOUND TRUE)
                set(SYSCFG_DETECTED_VERSION "${_syscfg_latest_version}")
            endif()
        endif()
    endif()
endif()

# ============================================================================
# Section 5: F29H85x SDK detection
#   Uses a RECOMMENDED (not minimum) version: F29H85X_SDK_RECOMMENDED_VERSION.
#   SDK compatibility is not guaranteed to be monotonic with version number,
#   so ANY version mismatch (lower OR higher than recommended) only WARNS
#   and asks the user to verify compatibility -- it
#   never rejects the SDK, whether auto-detected or explicitly provided.
# ============================================================================

set(F29H85X_SDK_FOUND FALSE)
set(F29H85X_SDK_DETECTED_VERSION "")
if(F29H85X_SDK_PATH)
    if(IS_DIRECTORY "${F29H85X_SDK_PATH}")
        set(F29H85X_SDK_FOUND TRUE)
        _f29h85x_sdk_get_version(${F29H85X_SDK_PATH} _sdk_version)
        set(F29H85X_SDK_DETECTED_VERSION "${_sdk_version}")
        if(_sdk_version AND NOT _sdk_version VERSION_EQUAL
                             F29H85X_SDK_RECOMMENDED_VERSION)
            message(
                WARNING
                    "Explicit F29H85X_SDK_PATH (${F29H85X_SDK_PATH}) reports version ${_sdk_version}, "
                    "which differs from the recommended F29H85X_SDK_RECOMMENDED_VERSION "
                    "(${F29H85X_SDK_RECOMMENDED_VERSION}). SDK compatibility is not guaranteed "
                    "for other versions (lower or higher). Proceeding with this SDK version.")
        endif()
    else()
        message(
            WARNING
                "F29H85X_SDK_PATH ('${F29H85X_SDK_PATH}') does not exist. Treating F29H85x SDK as unavailable."
        )
        set(F29H85X_SDK_PATH
            ""
            CACHE PATH "Path to F29H85x SDK installation." FORCE)
    endif()
else()
    # Default-path scan. 
    _tool_glob_candidates("${_MCAL_TOOLS_DEFAULT_ROOT}/f29h85x-sdk_*"
                           _sdk_candidates)
    if(_sdk_candidates)
        _tool_select_latest("${_sdk_candidates}" _f29h85x_sdk_get_version
                            _sdk_latest_path _sdk_latest_version)
        if(_sdk_latest_version AND NOT _sdk_latest_version VERSION_EQUAL
                                    F29H85X_SDK_RECOMMENDED_VERSION)
            message(
                WARNING
                    "Auto-detected F29H85x SDK at '${_sdk_latest_path}' reports version "
                    "${_sdk_latest_version}, which differs from the recommended "
                    "F29H85X_SDK_RECOMMENDED_VERSION (${F29H85X_SDK_RECOMMENDED_VERSION}). SDK "
                    "compatibility is not guaranteed for other versions (lower or higher); "
                    "please verify compatibility. Proceeding with this "
                    "SDK version.")
        endif()
        set(F29H85X_SDK_PATH
            "${_sdk_latest_path}"
            CACHE PATH "Path to F29H85x SDK installation." FORCE)
        set(F29H85X_SDK_FOUND TRUE)
        set(F29H85X_SDK_DETECTED_VERSION "${_sdk_latest_version}")
    endif()
endif()

# ============================================================================
# Section 6: Generic dependency-declaration framework
# ============================================================================
# target_requires(<NAME> [<NAME> ...])
#
# Declares that the CMakeLists.txt calling this macro requires one or more
# of the detected dependencies (CCS, SYSCFG, F29H85X_SDK) in order to build.
# If any is unavailable, prints a STATUS skip message and returns from the
# *calling* CMakeLists.txt (this only works because target_requires is a
# macro, not a function: return() inside a macro returns from the including
# scope). This acts as a safety net for CMakeLists.txt files that are
# add_subdirectory()-ed directly (bypassing the pre-check below), but is
# NOT the primary gating mechanism for examples/CMakeLists.txt and
# tests/CMakeLists.txt -- see mcal_check_subdir_requirements() below, which
# lets those core loops avoid calling add_subdirectory() at all for an
# unmet dependency, so no empty/"phantom" target or IDE project entry is
# ever created for a skipped example/test.
#
# Usage (inside an example's or test's own CMakeLists.txt, near the top,
# before any target/source definitions):
#   target_requires(SYSCFG)
#   target_requires(SDK)     # alias for F29H85X_SDK, see below
macro(target_requires)
    set(_missing_deps "")
    foreach(_dep ${ARGN})
        # Allow the short alias "SDK" for "F29H85X_SDK" for readability.
        if(_dep STREQUAL "SDK")
            set(_dep "F29H85X_SDK")
        endif()

        if(_dep STREQUAL "CCS")
            if(NOT CCS_FOUND)
                list(APPEND _missing_deps "CCS")
            endif()
        elseif(_dep STREQUAL "SYSCFG")
            if(NOT SYSCFG_FOUND)
                list(APPEND _missing_deps "SYSCFG")
            endif()
        elseif(_dep STREQUAL "F29H85X_SDK")
            if(NOT F29H85X_SDK_FOUND)
                list(APPEND _missing_deps "F29H85X_SDK")
            endif()
        else()
            message(
                WARNING
                    "target_requires(): Unknown dependency name '${_dep}'. "
                    "Valid names are: CCS, SYSCFG, F29H85X_SDK (or SDK).")
        endif()
    endforeach()

    if(_missing_deps)
        message(
            STATUS
                "Skipping ${CMAKE_CURRENT_SOURCE_DIR}: missing required dependency/dependencies: ${_missing_deps}"
        )
        return()
    endif()
endmacro()

# mcal_check_subdir_requirements(<cmakelists_path> <out_satisfied> <out_missing>)
#
# Statically scans a candidate subdirectory's own CMakeLists.txt for a
# target_requires(...) declaration WITHOUT entering that directory's CMake
# scope (i.e. without calling add_subdirectory()). This lets the SUBDIRLIST()
# loops in examples/CMakeLists.txt and tests/CMakeLists.txt decide whether to
# call add_subdirectory() at all for a given candidate. Skipping
# add_subdirectory() entirely (rather than calling it and relying on
# target_requires() to return() early) avoids leaving behind an empty
# "phantom" target/IDE-project entry for examples/tests whose dependency is
# unavailable.
#
# Sets <out_satisfied> to TRUE/FALSE and <out_missing> to the list of missing
# dependency names (empty if satisfied or if the file declares no
# target_requires(...) call at all).
function(mcal_check_subdir_requirements cmakelists_path out_satisfied
         out_missing)
    set(${out_satisfied}
        TRUE
        PARENT_SCOPE)
    set(${out_missing}
        ""
        PARENT_SCOPE)

    if(NOT EXISTS "${cmakelists_path}")
        return()
    endif()

    file(READ "${cmakelists_path}" _mcal_reqs_content)
    string(REGEX MATCH "target_requires[ \t]*\\(([^)]*)\\)" _mcal_reqs_match
                 "${_mcal_reqs_content}")
    if(NOT _mcal_reqs_match)
        return()
    endif()

    set(_mcal_reqs_args "${CMAKE_MATCH_1}")
    string(REGEX REPLACE "[ \t\r\n]+" ";" _mcal_reqs_dep_list
                         "${_mcal_reqs_args}")

    set(_mcal_reqs_missing "")
    foreach(_mcal_dep ${_mcal_reqs_dep_list})
        if(_mcal_dep STREQUAL "")
            continue()
        endif()
        # Allow the short alias "SDK" for "F29H85X_SDK".
        if(_mcal_dep STREQUAL "SDK")
            set(_mcal_dep "F29H85X_SDK")
        endif()

        if(_mcal_dep STREQUAL "CCS" AND NOT CCS_FOUND)
            list(APPEND _mcal_reqs_missing "CCS")
        elseif(_mcal_dep STREQUAL "SYSCFG" AND NOT SYSCFG_FOUND)
            list(APPEND _mcal_reqs_missing "SYSCFG")
        elseif(_mcal_dep STREQUAL "F29H85X_SDK" AND NOT F29H85X_SDK_FOUND)
            list(APPEND _mcal_reqs_missing "F29H85X_SDK")
        endif()
    endforeach()

    if(_mcal_reqs_missing)
        set(${out_satisfied}
            FALSE
            PARENT_SCOPE)
        set(${out_missing}
            "${_mcal_reqs_missing}"
            PARENT_SCOPE)
    endif()
endfunction()

# ============================================================================
# TI C29 Clang (c29clang) compiler recommended-version check
# The compiler itself is located by build/toolchain/ti-cgt-c29-clang.cmake
# (via find_program(target_tool ...)), which is processed by CMake during
# the project() call at the very top of the root CMakeLists.txt -- BEFORE
# C29CLANG_RECOMMENDED_VERSION has been set further down in that same
# file. The actual version check is therefore deferred to here, since
# this module is include()-d AFTER C29CLANG_RECOMMENDED_VERSION is set.
# `target_tool` (set by the toolchain file) remains in scope.
# Uses a RECOMMENDED (not minimum) version, consistent with the F29H85x
# SDK policy: compiler compatibility is not guaranteed to be monotonic
# with version number, so a mismatch in either direction (lower or
# higher) only WARNS and never blocks the build.
# ============================================================================
set(C29CLANG_FOUND FALSE)
set(C29CLANG_DETECTED_VERSION "")
if(target_tool)
    set(C29CLANG_FOUND TRUE)
    execute_process(
        COMMAND ${target_tool} --version
        OUTPUT_VARIABLE _c29clang_version_output
        ERROR_VARIABLE _c29clang_version_output
        OUTPUT_STRIP_TRAILING_WHITESPACE)

    # Expected first line, e.g.: "TI C29 Clang Compiler 2.2.0.LTS"
    string(REGEX MATCH "TI C29 Clang Compiler ([0-9.]+[A-Za-z]*)"
                 _c29clang_version_match "${_c29clang_version_output}")
    if(_c29clang_version_match)
        set(C29CLANG_DETECTED_VERSION "${CMAKE_MATCH_1}")
        if(NOT C29CLANG_DETECTED_VERSION STREQUAL C29CLANG_RECOMMENDED_VERSION)
            message(
                WARNING
                    "Detected TI C29 Clang (c29clang) compiler version ${C29CLANG_DETECTED_VERSION} "
                    "at '${target_tool}', which differs from the recommended "
                    "C29CLANG_RECOMMENDED_VERSION (${C29CLANG_RECOMMENDED_VERSION}). Compiler "
                    "compatibility is not guaranteed for other versions (lower or higher). ")
        endif()
    else()
        message(
            WARNING
                "Could not determine the version of the TI C29 Clang (c29clang) compiler at "
                "'${target_tool}' (expected 'c29clang --version' to report 'TI C29 Clang Compiler <version>'). "
                "Unable to verify against the recommended C29CLANG_RECOMMENDED_VERSION (${C29CLANG_RECOMMENDED_VERSION})."
        )
    endif()
endif()

# ============================================================================
# Section 7: Status summary
#   Each line combines: required/recommended version, detected version
#   (or "not found"), and the resolved install path -- so a single line per
#   tool/compiler is enough to see everything at a glance.
# ============================================================================
if(C29CLANG_FOUND)
    if(C29CLANG_DETECTED_VERSION)
        set(_c29clang_ver_str "${C29CLANG_DETECTED_VERSION}")
    else()
        set(_c29clang_ver_str "unknown")
    endif()
    message(
        STATUS
            "c29clang: recommended=${C29CLANG_RECOMMENDED_VERSION}, detected=${_c29clang_ver_str}, path=${target_tool}"
    )
else()
    message(
        STATUS
            "c29clang: recommended=${C29CLANG_RECOMMENDED_VERSION}, detected=not found. Specify -DTCP=<path> to the compiler bin directory."
    )
endif()

if(CCS_FOUND)
    if(CCS_DETECTED_VERSION)
        set(_ccs_ver_str "${CCS_DETECTED_VERSION}")
    else()
        set(_ccs_ver_str "unknown")
    endif()
    message(
        STATUS
            "CCS: minimum=${CCS_MIN_VERSION}, detected=${_ccs_ver_str}, path=${CCS_PATH}"
    )
else()
    message(
        STATUS
            "CCS: minimum=${CCS_MIN_VERSION}, detected=not found. Specify -DCCS_PATH=<path> to enable CCS-dependent targets."
    )
endif()

if(SYSCFG_FOUND)
    if(SYSCFG_DETECTED_VERSION)
        set(_syscfg_ver_str "${SYSCFG_DETECTED_VERSION}")
    else()
        set(_syscfg_ver_str "unknown")
    endif()
    message(
        STATUS
            "SysConfig: minimum=${SYSCFG_MIN_VERSION}, detected=${_syscfg_ver_str}, path=${SYSCFG_PATH}"
    )
else()
    message(
        STATUS
            "SysConfig: minimum=${SYSCFG_MIN_VERSION}, detected=not found. Specify -DSYSCFG_PATH=<path> (or a valid -DCCS_PATH=<path>) to enable SysConfig-dependent targets."
    )
endif()

if(F29H85X_SDK_FOUND)
    if(F29H85X_SDK_DETECTED_VERSION)
        set(_sdk_ver_str "${F29H85X_SDK_DETECTED_VERSION}")
    else()
        set(_sdk_ver_str "unknown")
    endif()
    message(
        STATUS
            "F29H85x SDK: recommended=${F29H85X_SDK_RECOMMENDED_VERSION}, detected=${_sdk_ver_str}, path=${F29H85X_SDK_PATH}"
    )
else()
    message(
        STATUS
            "F29H85x SDK: recommended=${F29H85X_SDK_RECOMMENDED_VERSION}, detected=not found. Specify -DF29H85X_SDK_PATH=<path> to enable SDK-dependent targets."
    )
endif()

# Report whether the SysConfig GUI launcher is available for opening .syscfg
# files. The CCS-bundled SysConfig ships only sysconfig_cli (no GUI), while a
# standalone SysConfig install includes sysconfig_gui.bat/.sh.
set(SYSCFG_GUI_FOUND FALSE)
if(SYSCFG_FOUND)
    if(CMAKE_HOST_WIN32)
        set(_syscfg_gui_check "${SYSCFG_PATH}/sysconfig_gui.bat")
    else()
        set(_syscfg_gui_check "${SYSCFG_PATH}/sysconfig_gui.sh")
    endif()
    if(EXISTS "${_syscfg_gui_check}")
        set(SYSCFG_GUI_FOUND TRUE)
        message(
            STATUS
                "SysConfig GUI: available at ${SYSCFG_PATH}")
    else()
        message(
            STATUS
                "SysConfig GUI: not available (CCS-bundled SysConfig has no GUI launcher). "
                "Use a standalone SysConfig via -DSYSCFG_PATH=<path> to open .syscfg files.")
    endif()
endif()
