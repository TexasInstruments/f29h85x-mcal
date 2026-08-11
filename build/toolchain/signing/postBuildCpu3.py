###############################################################################
# Post-build script for C29 multi-core CPU3 sub-projects
#
# Usage:
#   python postBuildCpu3.py --objcopy <path> --proj-name <name> --scripts <dir>
#                           --dummy-cert <0|1> [--hsse]
#
# All platform-dependent paths default to well-known locations relative to
# --scripts and can be overridden via optional arguments (rarely needed).
#
# Config behaviour summary:
#   (default)  - objcopy strip cert + all seccfg sections .out -> cpu3App.bin;
#                if DUMMY_CERT=0: sign --fw_type CPU3 --debug DBG_PUBLIC_ENABLE;
#                                 copy cert -> cpu3App.cert.bin; embed cert into .out
#                if DUMMY_CERT=1: updateDummyCert; concat -> cpu3App.cert.bin;
#                                 embed dummy cert into .out
#   --hsse     - objcopy strip cert + all seccfg sections .out -> ProjName.bin;
#                sign --fw_type CPU3 (no --debug); delete .out and .bin
###############################################################################
import sys
import os
import shutil
import subprocess
import tempfile
import argparse

def run(cmd):
    print("[postBuildCpu3] " + (cmd if isinstance(cmd, str) else " ".join(cmd)))
    subprocess.check_call(cmd, shell=isinstance(cmd, str))

def remove_if_exists(path):
    try:
        os.remove(path)
        print("[postBuildCpu3] removed " + path)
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
    description="Post-build script for C29 multi-core CPU3 sub-projects. "
                "Strips cert and seccfg sections, produces cpu3App.bin, "
                "handles signing or dummy cert embedding, and "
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
parser.add_argument(
    "--dummy-cert",
    required=True,
    type=int,
    choices=[0, 1],
    metavar="0|1",
    help="0 = real signing, 1 = dummy cert. Overridden to 0 when --hsse is used.",
)

# --- Optional flow control ---
parser.add_argument(
    "--hsse",
    action="store_true",
    default=False,
    help="Enable HSSE flow: sign without --debug, then delete .out and .bin.",
)

# --- Path overrides ---
_env_group = parser.add_argument_group(
    "path overrides",
    "Overrides for paths that default to well-known locations relative to --scripts. "
    "These rarely need to be set explicitly.",
)
_env_group.add_argument(
    "--sign-script",
    metavar="PATH",
    default=None,
    help="Path to mcu_rom_image_gen.py signing script. "
         "Default: <scripts>/signing/mcu_rom_image_gen.py",
)
_env_group.add_argument(
    "--sign-key",
    metavar="PATH",
    default=None,
    help="Path to the signing key .pem file. "
         "Default: <scripts>/signing/mcu_custMpk.pem",
)
_env_group.add_argument(
    "--dummy-cert-flash-cpu3",
    metavar="PATH",
    default=None,
    help="Path to the dummy certificate file for CPU3 FLASH boot. "
         "Default: ../dummy_cert_flash_cpu3.cert (relative to build dir).",
)
_env_group.add_argument(
    "--cpu3app-path",
    metavar="PATH",
    default=None,
    help="Output path for the CPU3 application binary. "
         "Default: ../../cpu3App.bin (relative to build dir).",
)
_env_group.add_argument(
    "--cpu3app-cert-path",
    metavar="PATH",
    default=None,
    help="Output path for the CPU3 certified application binary (cpu3App.cert.bin). "
         "Default: ../../cpu3App.cert.bin (relative to build dir).",
)
_env_group.add_argument(
    "--seccfg-cpu3-path",
    metavar="PATH",
    default=None,
    help="Output path for the CPU3 seccfg binary (seccfgCpu3.bin). "
         "Default: ../../seccfgCpu3.bin (relative to build dir).",
)

args = parser.parse_args()

objcopy     = args.objcopy
proj_name   = args.proj_name
scripts_dir = args.scripts
dummy_cert  = args.dummy_cert
hsse        = args.hsse

if hsse:
    dummy_cert = 0

_win = sys.platform == "win32"
delete_cmd = "del"  if _win else "rm"

sign_script           = args.sign_script           or os.path.join(scripts_dir, "signing", "mcu_rom_image_gen.py")
sign_key              = args.sign_key              or os.path.join(scripts_dir, "signing", "mcu_custMpk.pem")
dummy_cert_flash_cpu3 = args.dummy_cert_flash_cpu3 or os.path.join("..", "dummy_cert_flash_cpu3.cert")
cpu3app_path          = args.cpu3app_path          or os.path.join("..", "..", "cpu3App.bin")
cpu3app_cert_path     = args.cpu3app_cert_path     or os.path.join("..", "..", "cpu3App.cert.bin")

out_file      = proj_name + ".out"
cert_bin_file = proj_name + "_cert.bin"

# For HSSE the binary goes to ProjName.bin (not the shared cpu3App.bin path)
app_bin_out = proj_name + ".bin" if hsse else cpu3app_path

###############################################################################
# Step 0: remove stale output binaries
###############################################################################
remove_if_exists(cpu3app_cert_path)
remove_if_exists(cpu3app_path)

SECCFG_SECTIONS = [
    "--remove-section=.TI.bound:CPU1_Cfg",
    "--remove-section=.TI.bound:CPU2_Cfg",
    "--remove-section=.TI.bound:CPU3_Cfg",
    "--remove-section=.TI.bound:CPU4_Cfg",
]

###############################################################################
# Step 1: objcopy .out -> app_bin_out
###############################################################################
run([objcopy, "--remove-section=cert"] + SECCFG_SECTIONS +
    ["-O", "binary", "--gap-fill=0xFF", out_file, app_bin_out])

###############################################################################
# Step 2: Sign or apply dummy cert
###############################################################################
if probe_section("cert"):
    if hsse or dummy_cert == 0:
        run([
            sys.executable, sign_script,
            "--image-bin", app_bin_out,
            "--core", "C29",
            "--swrv", "1",
            "--loadaddr", "0x10401000",
            "--sign-key", sign_key,
            "--out-image", cert_bin_file,
            "--device", "f29h85x",
            "--boot", "FLASH",
            "--debug", "DBG_PUBLIC_ENABLE",
            "--fw_type", "CPU3",
        ])

        if not hsse:
            print("[postBuildCpu3] shutil.copy {} -> {}".format(
                cert_bin_file, cpu3app_cert_path))
            shutil.copy(cert_bin_file, cpu3app_cert_path)
            run([objcopy, "--update-section", "cert=C29-cert-pad.bin", out_file, out_file])

    elif dummy_cert == 1:
        print("[postBuildCpu3] concat -> {} from {} {}".format(
            cpu3app_cert_path, dummy_cert_flash_cpu3, app_bin_out))
        with open(cpu3app_cert_path, "wb") as out_f, \
             open(dummy_cert_flash_cpu3, "rb") as f1, \
             open(app_bin_out, "rb") as f2:
            shutil.copyfileobj(f1, out_f)
            shutil.copyfileobj(f2, out_f)
        run([objcopy, "--update-section",
            "cert={}".format(dummy_cert_flash_cpu3), out_file, out_file])

###############################################################################
# Step 3: cleanup (HSSE only)
###############################################################################
if hsse:
    run("{} {} {}".format(delete_cmd, out_file, app_bin_out))
