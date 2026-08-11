###############################################################################
# Post-build script for C29 multi-core CPU2 sub-projects
#
# Usage:
#   python postBuildCpu2.py --objcopy <path> --proj-name <name> --scripts <dir>
#                           [--hsse]
#
# All platform-dependent paths default to well-known locations relative to
# --scripts and can be overridden via optional arguments (rarely needed).
#
# Config behaviour summary:
#   (default)  - objcopy strip cert + all seccfg sections .out -> cpu2App.bin
#   --hsse     - same as (default) + --gap-fill=0xFF; delete .out
###############################################################################
import sys
import os
import subprocess
import tempfile
import argparse

def run(cmd):
    print("[postBuildCpu2] " + (cmd if isinstance(cmd, str) else " ".join(cmd)))
    subprocess.check_call(cmd, shell=isinstance(cmd, str))

def remove_if_exists(path):
    try:
        os.remove(path)
        print("[postBuildCpu2] removed " + path)
    except FileNotFoundError:
        pass

def probe_section(section_name):
    tmp = tempfile.NamedTemporaryFile(delete=False, suffix=".bin")
    tmp.close()
    subprocess.check_call(
        [objcopy, "-O", "binary", "--only-section={}".format(section_name), out_file, tmp.name]
    )
    found = os.path.getsize(tmp.name) > 0
    os.unlink(tmp.name)
    return found

parser = argparse.ArgumentParser(
    description="Post-build script for C29 multi-core CPU2 sub-projects. "
                "Strips cert and seccfg sections, produces cpu2App.bin, and "
                "optionally deletes the .out (HSSE flow)."
)

# --- Required arguments ---
parser.add_argument(
    "--objcopy",
    required=True,
    metavar="PATH",
    help="Path to the objcopy tool (CG_TOOL_OBJCOPY).",
)
parser.add_argument(
    "--proj-name",
    required=True,
    metavar="NAME",
    help="Project name without extension. Used to derive the .out file name (ProjName).",
)
parser.add_argument(
    "--scripts",
    required=True,
    metavar="DIR",
    help="Scripts directory (COM_TI_MCU_SDK_INSTALL_DIR/tools/scripts). "
         "Used to locate tools.",
)

# --- Optional flow control ---
parser.add_argument(
    "--hsse",
    action="store_true",
    default=False,
    help="Enable HSSE flow: applies --gap-fill=0xFF and deletes the .out after processing.",
)

# --- Path overrides ---
_env_group = parser.add_argument_group(
    "path overrides",
    "Overrides for paths that default to well-known locations relative to --scripts. "
    "These rarely need to be set explicitly.",
)
_env_group.add_argument(
    "--cpu2app-path",
    metavar="PATH",
    default=None,
    help="Output path for the CPU2 application binary. "
         "Default: ../../cpu2App.bin (relative to build dir).",
)
_env_group.add_argument(
    "--seccfg-cpu2-path",
    metavar="PATH",
    default=None,
    help="Output path for the CPU2 seccfg binary (seccfgCpu2.bin). "
         "Default: ../../seccfgCpu2.bin (relative to build dir).",
)

args = parser.parse_args()

objcopy     = args.objcopy
proj_name   = args.proj_name
hsse        = args.hsse

_win = sys.platform == "win32"
delete_cmd = "del" if _win else "rm"

cpu2app_path     = args.cpu2app_path     or os.path.join("..", "..", "cpu2App.bin")

out_file = proj_name + ".out"

###############################################################################
# Step 1: remove stale output binaries
###############################################################################
remove_if_exists(cpu2app_path)

SECCFG_SECTIONS = [
    "--remove-section=.TI.bound:CPU1_Cfg",
    "--remove-section=.TI.bound:CPU2_Cfg",
    "--remove-section=.TI.bound:CPU3_Cfg",
    "--remove-section=.TI.bound:CPU4_Cfg",
]

###############################################################################
# Step 2: objcopy .out -> cpu2App.bin
###############################################################################
run([objcopy, "--remove-section=cert"] + SECCFG_SECTIONS +
    ["-O", "binary", "--gap-fill=0xFF", out_file, cpu2app_path])

###############################################################################
# Step 3: delete .out (HSSE only)
###############################################################################
if hsse:
    run("{} {}".format(delete_cmd, out_file))
