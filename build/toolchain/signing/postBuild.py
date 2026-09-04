###############################################################################
# Post-build script for C29 projects (single-core and multi-core CPU1)
#
# Usage:
#   python postBuild.py --objcopy <path> --proj-name <name> --scripts <dir>
#                       --dummy-cert <0|1> [--hsse]
#
# All platform-dependent paths default to well-known locations relative to
# --scripts and can be overridden via optional arguments (rarely needed).
#
# The following are auto-detected by probing sections in the .out:
#   cert    - if absent, signing/cert-embed steps are skipped
#   cpu2app - if present, CPU2 app + .TI.bound:CPU2_Cfg are embedded into .out
#   cpu3app - if present, CPU3 app + .TI.bound:CPU3_Cfg are embedded into .out
#
# Config behaviour summary:
#   (default)  - objcopy strip cert + all seccfg + detected cpuNapp sections;
#                sign or dummy cert (if cert present); embed cert + cpuNapp + seccfg;
#                seccfgChecker
#   --hsse     - same as (default) + gap-fill=0xFF; always real sign (if cert present);
#                embed cert + seccfg (no cpuNapp); genSeccfgBin;
#                delete .out (and .bin if single-core)
###############################################################################
import sys
import os
import subprocess
import tempfile
import argparse
import lief

def run(cmd):
    print("[postBuild] " + (cmd if isinstance(cmd, str) else " ".join(cmd)))
    subprocess.check_call(cmd, shell=isinstance(cmd, str))

parser = argparse.ArgumentParser(
    description="Post-build script for C29 projects (single-core and multi-core CPU1). "
                "Strips, signs or applies a dummy cert, embeds cert and CPU binaries into "
                "the .out, runs seccfg checks, and optionally generates seccfg bins (HSSE)."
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
    help="Project name without extension. Used to derive .out/.bin file names (ProjName).",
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
    help="0 = real signing flow; 1 = embed a pre-built dummy certificate instead of signing.",
)

# --- Optional flow control ---
parser.add_argument(
    "--hsse",
    action="store_true",
    default=False,
    help="Enable HSSE flow: forces real signing, embeds cert + seccfg only (no cpuNapp), "
         "runs genSeccfgBin, and deletes .out (and .bin for single-core builds).",
)

# --- Path overrides (defaults derived from --scripts) ---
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
    "--dummy-cert-flash",
    metavar="PATH",
    default=None,
    help="Path to the dummy certificate file for FLASH boot. "
         "Default: ../dummy_cert_crypto_unlock_flash.cert (relative to build dir).",
)
_env_group.add_argument(
    "--cpu2app-path",
    metavar="PATH",
    default=None,
    help="Path to the CPU2 application binary. "
         "Default: ../../cpu2App.bin (relative to build dir).",
)
_env_group.add_argument(
    "--cpu3app-path",
    metavar="PATH",
    default=None,
    help="Path to the CPU3 application binary (or its cert-signed variant if present). "
         "Default: ../../cpu3App.bin (relative to build dir); cert variant auto-detected.",
)
_env_group.add_argument(
    "--cpu3app-cert-path",
    metavar="PATH",
    default=None,
    help="Path to the CPU3 application binary's cert-signed variant. If this file "
         "exists, it is embedded instead of --cpu3app-path. "
         "Default: ../../cpu3App.cert.bin (relative to build dir).",
)
_env_group.add_argument(
    "--seccfg-checker",
    metavar="PATH",
    default=None,
    help="Path to seccfgChecker.py. "
         "Default: <scripts>/seccfgChecker.py",
)
_env_group.add_argument(
    "--gen-seccfg",
    metavar="PATH",
    default=None,
    help="Path to genSeccfgBin.py (used in HSSE flow). "
         "Default: <scripts>/genSeccfgBin.py",
)

args = parser.parse_args()

objcopy      = args.objcopy
proj_name    = args.proj_name
scripts_dir  = args.scripts
dummy_cert   = args.dummy_cert
hsse         = args.hsse

if hsse:
    dummy_cert = 0

# Platform helpers
_win = sys.platform == "win32"
delete_cmd = "del"  if _win else "rm"
concat_cmd = "type" if _win else "cat"

# Resolve paths: use explicit CLI override if given, else derive from scripts_dir.
sign_script       = os.path.abspath(args.sign_script      or os.path.join(scripts_dir, "signing", "mcu_rom_image_gen.py"))
sign_key          = os.path.abspath(args.sign_key         or os.path.join(scripts_dir, "signing", "mcu_custMpk.pem"))
dummy_cert_flash  = os.path.abspath(args.dummy_cert_flash or os.path.join("..", "dummy_cert_crypto_unlock_flash.cert"))
cpu2app_path      = os.path.abspath(args.cpu2app_path     or os.path.join("..", "..", "cpu2App.bin"))
cpu3app_path      = os.path.abspath(args.cpu3app_path      or os.path.join("..", "..", "cpu3App.bin"))
cpu3app_cert_path = os.path.abspath(args.cpu3app_cert_path or os.path.join("..", "..", "cpu3App.cert.bin"))
seccfg_checker    = os.path.abspath(args.seccfg_checker   or os.path.join(scripts_dir,"internal", "seccfgChecker.py"))
gen_seccfg        = os.path.abspath(args.gen_seccfg       or os.path.join(scripts_dir,"internal", "genSeccfgBin.py"))

out_file      = proj_name + ".out"
bin_file      = proj_name + ".bin"
cert_bin_file = proj_name + "_cert.bin"

SECCFG_SECTIONS = [
    "--remove-section=.TI.bound:CPU1_Cfg",
    "--remove-section=.TI.bound:CPU2_Cfg",
    "--remove-section=.TI.bound:CPU3_Cfg",
    "--remove-section=.TI.bound:CPU4_Cfg",
]

SSU_MODE    = 0x7F8
SSUMODE_2   = 0x0C
SSUMODE_3   = 0x03

###############################################################################
# Helper: extract a named section from the .out to a temp file.
# Returns the temp file path if the section was non-empty, else None.
###############################################################################
def extract_section(section_name):
    tmp = tempfile.NamedTemporaryFile(delete=False, suffix=".bin")
    tmp.close()
    subprocess.check_call(
        [objcopy, "-O", "binary", "--only-section={}".format(section_name), out_file, tmp.name]
    )
    if os.path.getsize(tmp.name) > 0:
        return tmp.name
    os.unlink(tmp.name)
    return None

###############################################################################
# Probe the .out to detect which optional sections are present.
# This drives all subsequent conditional logic — no caller args needed.
###############################################################################
def probe_section(section_name):
    tmp = extract_section(section_name)
    if tmp:
        os.unlink(tmp)
        return True
    return False

has_cert    = probe_section("cert")
has_cpu2app = probe_section("cpu2app")
has_cpu3app = probe_section("cpu3app")

multi_core = has_cpu2app or has_cpu3app

loadaddr = "0x10001000"

EXTRA_REMOVE_SECTIONS = []
if has_cpu2app:
    EXTRA_REMOVE_SECTIONS += ["--remove-section=cpu2app"]
if has_cpu3app:
    EXTRA_REMOVE_SECTIONS += ["--remove-section=cpu3app"]

###############################################################################
# Build --update-section args for cpuNapp payloads and their seccfg sections.
# seccfg data is read from the per-CPU seccfg .bin files produced by the
# corresponding postBuildCpuN.py (not re-extracted from the CPU1 .out).
###############################################################################
def build_extra_update_args(include_cpuapp=True):
    args = []

    cpu3_app_path = cpu3app_cert_path if os.path.isfile(cpu3app_cert_path) else cpu3app_path
    for present, app_path, cpu_num, cpu_tag in (
        (has_cpu2app, cpu2app_path, "2", "CPU2"),
        (has_cpu3app, cpu3_app_path, "3", "CPU3"),
    ):
        if not present:
            continue
        if include_cpuapp:
            args += ["--update-section", "cpu{}app={}".format(cpu_num, app_path)]

    return args

###############################################################################
# Step 1: objcopy .out -> .bin
###############################################################################
run([objcopy, "--remove-section=cert"] + SECCFG_SECTIONS + EXTRA_REMOVE_SECTIONS +
    ["-O", "binary", "--gap-fill=0xFF", out_file, bin_file])

###############################################################################
# Step 2: Sign or apply dummy cert, then embed cert (+ sections) into .out
###############################################################################
if has_cert and dummy_cert == 0:
    run([
        sys.executable, sign_script,
        "--image-bin", bin_file,
        "--core", "C29",
        "--swrv", "1",
        "--loadaddr", loadaddr,
        "--sign-key", sign_key,
        "--out-image", cert_bin_file,
        "--device", "f29h85x",
        "--boot", "FLASH",
        "--debug", "DBG_PUBLIC_ENABLE",
    ])

    if multi_core:
        # HSSE: embed cert + seccfg only (no cpuNapp embed)
        extra_update_args = build_extra_update_args(include_cpuapp=False)
        run([objcopy, "--update-section", "cert=C29-cert-pad.bin"] + extra_update_args +
            [out_file, out_file])
    else:
        run([objcopy, "--update-section", "cert=C29-cert-pad.bin"] + [out_file, out_file])

elif has_cert and dummy_cert == 1:
    cert_file = dummy_cert_flash
    run("{} {} {} > {}".format(concat_cmd, cert_file, bin_file, cert_bin_file))
    run([objcopy, "--update-section", "cert={}".format(cert_file)] + [out_file, out_file])

###############################################################################
# Step 3: CPU2/3 bin update
###############################################################################
if multi_core:
    run([objcopy] + build_extra_update_args(include_cpuapp=True) + [out_file, out_file])

###############################################################################
# Step 4: seccfg checker
###############################################################################
run([sys.executable, seccfg_checker, objcopy, out_file])

###############################################################################
# Warn if default sections are present for SSUMODE_2
###############################################################################
cpu1_cfg = extract_section(".TI.bound:CPU1_Cfg")
if cpu1_cfg:
    with open(cpu1_cfg, "rb") as f:
        seccfg_data = f.read()
    os.unlink(cpu1_cfg)

    ssu_mode = (seccfg_data[SSU_MODE] | (seccfg_data[SSU_MODE + 1] << 8) |
                (seccfg_data[SSU_MODE + 2] << 16) | (seccfg_data[SSU_MODE + 3] << 24))
    if ssu_mode in (SSUMODE_2, SSUMODE_3):
        for section_name in [".text", ".bss", ".rodata", ".data", ".const"]:
            if probe_section(section_name):
                print("WARNING:Section", section_name, "is present. Kindly ensure that "
                      "this is intended behaviour as compiler generated artifacts will be "
                      "placed in these sections by default")

###############################################################################
# Step 5: Remove CPU2 and CPU3 bin to create CPU1 only out
###############################################################################
if(multi_core):
    out_file_cpu1 = proj_name + "_standalone.out"
    # Get the address of cpu2app and cpu3app sections
    cpu2appAddr = 0
    cpu3appAddr = 0
    elfContents = lief.parse(out_file)
    if has_cpu2app:
        cpu2appSection = elfContents.get_section("cpu2app")
        cpu2appAddr    = cpu2appSection.virtual_address
    if has_cpu3app:
        cpu3appSection = elfContents.get_section("cpu3app")
        cpu3appAddr    = cpu3appSection.virtual_address
    # Remove the cpu2app and cpu3app sections and this alone will not suffice
    run([objcopy, "--remove-section=cpu2app"] + ["--remove-section=cpu3app"] +
        [out_file, out_file_cpu1])
    # Identify the LOAD segements for the cpu2 and cpu3 app and mark them NULL
    # This prevents loading these segments
    elfContents = lief.parse(out_file_cpu1)
    for segment in elfContents.segments:
        if (segment.type == lief.ELF.Segment.TYPE.LOAD and
            ((segment.virtual_address == cpu2appAddr) or (segment.virtual_address == cpu3appAddr))):
            segment.type = lief.ELF.Segment.TYPE.PT_NULL_
    elfContents.write(out_file_cpu1)

###############################################################################
# Step 6: genSeccfgBin + cleanup (HSSE only)
###############################################################################
if hsse:
    run([sys.executable, gen_seccfg, objcopy, out_file,
         sign_script, sign_key, sys.executable])
    # Remove seccfg sections
    if probe_section(".TI.bound:CPU1_Cfg"):
        elfContents    = lief.parse(out_file)
        seccfgCpu1Addr = elfContents.get_section(".TI.bound:CPU1_Cfg").virtual_address
        seccfgCpu2Addr = elfContents.get_section(".TI.bound:CPU2_Cfg").virtual_address
        seccfgCpu3Addr = elfContents.get_section(".TI.bound:CPU3_Cfg").virtual_address
        seccfgCpu4Addr = elfContents.get_section(".TI.bound:CPU4_Cfg").virtual_address
        run([objcopy, "--remove-section=.TI.bound:CPU1_Cfg"] + ["--remove-section=.TI.bound:CPU2_Cfg"] +
                    ["--remove-section=.TI.bound:CPU3_Cfg"] + ["--remove-section=.TI.bound:CPU4_Cfg"] +
                    [out_file, out_file])
        elfContents    = lief.parse(out_file)
        for segment in elfContents.segments:
            if (segment.type == lief.ELF.Segment.TYPE.LOAD and
                ((segment.virtual_address == seccfgCpu1Addr) or (segment.virtual_address == seccfgCpu2Addr) or
                (segment.virtual_address == seccfgCpu3Addr) or (segment.virtual_address == seccfgCpu4Addr))):
                segment.type = lief.ELF.Segment.TYPE.PT_NULL_
        elfContents.write(out_file)
