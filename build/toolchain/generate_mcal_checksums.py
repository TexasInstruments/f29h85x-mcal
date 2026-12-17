#!/usr/bin/env python3
"""
Generate checksums for MCAL drivers.

Algorithm:
    1. For each top-level subdirectory of drivers/, recursively collect
       all files, sort them for deterministic ordering, and compute the
       MD5 checksum of each individual file.
    2. Concatenate the "<hash>  <relative_path>" lines for that module
       and compute a second MD5 over that concatenated text. This single
       combined hash represents the module's checksum.

Output:
    build/toolchain/mcal_checksums.md (markdown table)
"""

import hashlib
from pathlib import Path
from datetime import datetime

SCRIPT_DIR = Path(__file__).resolve().parent
REPO_ROOT = SCRIPT_DIR.parent.parent
DRIVERS_DIR = REPO_ROOT / "drivers"
OUTPUT_FILE = SCRIPT_DIR / "mcal_checksums.md"

# Folders under drivers/ that should not appear in the checksum report.
EXCLUDE_DIRS = {"BSW_Stubs"}

# Only these file extensions are considered actual driver source/header/
# arxml files.
INCLUDE_EXTENSIONS = {".c", ".h", ".arxml"}


def md5_of_file(path):
    h = hashlib.md5()
    with open(path, "rb") as f:
        h.update(f.read())
    return h.hexdigest()


def module_checksum(module_path):
    """Compute the combined checksum for a module directory.

    Only actual driver source/header/arxml files (see INCLUDE_EXTENSIONS)
    are considered; build system files (CMakeLists.txt), hidden files, and
    any other non-source files are excluded.
    """
    files = []
    for path in module_path.rglob("*"):
        if not path.is_file():
            continue
        if path.name.startswith("."):
            continue
        if path.suffix.lower() not in INCLUDE_EXTENSIONS:
            continue
        files.append(path)

    files.sort()

    # First pass: MD5 of each individual file.
    md5_lines = []
    for path in files:
        checksum = md5_of_file(path)
        rel = path.relative_to(module_path).as_posix()
        md5_lines.append(f"{checksum}  {rel}")

    # Second pass: MD5 of the concatenated per-file MD5 lines.
    combined = "\n".join(md5_lines).encode("utf-8")
    h = hashlib.md5()
    h.update(combined)
    return h.hexdigest(), len(files)


def main():
    if not DRIVERS_DIR.exists():
        print(f"Error: {DRIVERS_DIR} not found")
        return

    results = []
    for item in sorted(DRIVERS_DIR.iterdir()):
        if not item.is_dir():
            continue
        if item.name in EXCLUDE_DIRS:
            continue

        checksum, file_count = module_checksum(item)
        if file_count == 0:
            checksum = "(no files)"
        results.append((item.name, checksum))
        print(f"{item.name}: {file_count} files -> {checksum}")

    with open(OUTPUT_FILE, "w", encoding="utf-8") as out:
        out.write("# MCAL Module Checksums\n\n")
        out.write(f"Generated on: {datetime.now().strftime('%d-%b-%Y')}\n\n")

        out.write("| Module | MD5 Checksum |\n")
        out.write("|--------|--------------|\n")

        for name, checksum in results:
            out.write(f"| {name} | `{checksum}` |\n")

        out.write("\n")
        out.write(
            "> **Note:** `Mcal_Lib` and `hw_include` are collections of "
            "files used internally by MCAL modules. They are not "
            "individual MCAL modules themselves.\n"
        )

    print(f"\nDone. Processed {len(results)} modules.")
    print(f"Checksum file: {OUTPUT_FILE}")


if __name__ == "__main__":
    main()
