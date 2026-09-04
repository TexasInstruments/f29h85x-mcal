###############################################################################
# Pre-build script for C29 projects (multi-core CPU1)
#
# Usage:
#   python preBuild.py --cpu2-sec-file ../cpuAppSec2.c --cpu3-sec-file ../cpuAppSec3.c
#
# Updates the C source files that define the cpu2app/cpu3app section sizes
# based on the current sizes of the CPU2/3 application binaries.
###############################################################################
import sys
import os
import argparse

parser = argparse.ArgumentParser(
    description="Pre-build script for C29 multi-core CPU1 projects. "
                "Updates the C source files defining the cpu2app and cpu3app "
                "section sizes based on the current binary sizes."
)

# --- Optional arguments (at least one required) ---
parser.add_argument(
    "--cpu2-sec-file",
    required=False,
    default=None,
    metavar="PATH",
    help="Path to the C source file defining the cpu2app section (e.g. ../cpuAppSec2.c). "
         "Optional; when provided, the cpu2app section size is updated.",
)
parser.add_argument(
    "--cpu3-sec-file",
    required=False,
    default=None,
    metavar="PATH",
    help="Path to the C source file defining the cpu3app section (e.g. ../cpuAppSec3.c). "
         "Optional; when provided, the cpu3app section size is updated.",
)

# --- Path overrides ---
_path_group = parser.add_argument_group(
    "path overrides",
    "Overrides for binary paths that default to well-known locations relative to the build dir. "
    "These rarely need to be set explicitly.",
)
_path_group.add_argument(
    "--cpu2app-path",
    metavar="PATH",
    default=None,
    help="Path to the CPU2 application binary. "
         "Default: ../../cpu2App.bin (relative to build dir).",
)
_path_group.add_argument(
    "--cpu3app-path",
    metavar="PATH",
    default=None,
    help="Path to the CPU3 application binary. "
         "Default: ../../cpu3App.bin (relative to build dir).",
)
_path_group.add_argument(
    "--cpu3app-cert-path",
    metavar="PATH",
    default=None,
    help="Path to the CPU3 certified application binary (cpu3App.cert.bin). "
         "Default: ../../cpu3App.cert.bin (relative to build dir).",
)

args = parser.parse_args()

cpu2_sec_file     = os.path.abspath(args.cpu2_sec_file) if args.cpu2_sec_file else None
cpu3_sec_file     = os.path.abspath(args.cpu3_sec_file) if args.cpu3_sec_file else None
cpu2app_path      = os.path.abspath(args.cpu2app_path      or os.path.join("..", "..", "cpu2App.bin"))
cpu3app_path      = os.path.abspath(args.cpu3app_path      or os.path.join("..", "..", "cpu3App.bin"))
cpu3app_cert_path = os.path.abspath(args.cpu3app_cert_path or os.path.join("..", "..", "cpu3App.cert.bin"))

if not (os.path.isfile(cpu2app_path) or os.path.isfile(cpu3app_path) or os.path.isfile(cpu3app_cert_path)):
    sys.exit(
        "Error: neither the CPU2 application binary ({}) nor the CPU3 application "
        "binary ({} or {}) could be found.".format(cpu2app_path, cpu3app_path, cpu3app_cert_path)
    )

###############################################################################
# CPU IDs
###############################################################################
CPU2 = 2
CPU3 = 3

###############################################################################
# Function to update the file defining the section for the CPU2/3 binary
# section
###############################################################################
def updateCpuBinSize(cpuId):
    cpuAppFile    = None
    cpuAppSecFile = None
    if cpuId == 2:
        if os.path.isfile(cpu2app_path):
            cpuAppFile    = cpu2app_path
        if cpu2_sec_file:
            cpuAppSecFile = cpu2_sec_file
    else:
        cpu3_app_path = cpu3app_cert_path if os.path.isfile(cpu3app_cert_path) else cpu3app_path
        if os.path.isfile(cpu3_app_path):
            cpuAppFile    = cpu3_app_path
        if cpu3_sec_file:
            cpuAppSecFile = cpu3_sec_file

    appImgSize = os.path.getsize(cpuAppFile) if cpuAppFile else 0

    if cpuAppSecFile:
        with open(cpuAppSecFile, "w") as f:
            # MCAL uses Platform_Types.h file in contrast to stdint.h file used by SDK
            # MCAL uses uint8 data type in contrast to uint8_t data type used by SDK
            f.write("#include \"Platform_Types.h\"\n")
            f.write("\n")
            if cpuId == 2:
                f.write("__attribute__((retain, section(\"cpu2app\"))) const uint8 cpu2App[{}] = {{0U}};\n".format(appImgSize))
            else:
                f.write("__attribute__((retain, section(\"cpu3app\"))) const uint8 cpu3App[{}] = {{0U}};\n".format(appImgSize))

###############################################################################
# Step 1: cpu2 app bin size update
###############################################################################
updateCpuBinSize(CPU2)

###############################################################################
# Step 2: cpu3 app bin size update
###############################################################################
updateCpuBinSize(CPU3)
