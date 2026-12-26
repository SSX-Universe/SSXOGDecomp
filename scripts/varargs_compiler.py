#!/usr/bin/env python3
"""Make tools/cc/ee-991111-patched: ee-gcc 2.9-ee-991111 with two small changes that make it behave like EA's build.

EA had a build near 991111 that nobody has. This copies our 991111's compiler proper and changes two places, the same
ones in cc1plus and cc1; docs/notes/compiler_versions.md has the measurements.
  - Variadic functions. Retail's store $f12, $f14, $f16 and $f18 on entry. ee-gcc 2.9-ee-990721 does that; in 991111
    assign_parms() skips it for the R5900 (it tests MASK_5900 | MASK_SOFT_FLOAT where 990721 tests MASK_SOFT_FLOAT).
    MASK_5900 is taken out of that test.
  - Store motion. gcse_main() frees the basic blocks (free_basic_block_vars(0)) just before it calls store_motion(),
    which then finds no block and does nothing. That call is blanked out; the same call right after store_motion() still
    frees them. The pass runs only with -fedge-lcm, so this only concerns EA's libraries.

  python3 scripts/varargs_compiler.py      # configure.py runs it too, when the directory is missing

(Checkouts from before 2026-12-26 use tools/cc/ee-991111-varargs, which has the first change only.)"""
import os
import shutil
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SOURCE = "tools/cc/ee-991111/lib/gcc-lib/ee/2.9-ee-991111"
DEST = "tools/cc/ee-991111-patched"
# (the bytes to find, which must be there exactly once; what replaces them)
PATCHES = [
    (bytes.fromhex("f7c100012000"),       # test $0x200100,%ecx   (MASK_5900 | MASK_SOFT_FLOAT)
     bytes.fromhex("f7c100010000")),      # test $0x000100,%ecx   (MASK_SOFT_FLOAT)
    (bytes.fromhex("6a00" "e81cbdfaff" "e89b05f8ff" "83c404"),   # push $0; call free_basic_block_vars;
                                                                 # call end_alias_analysis; add $4,%esp
     bytes.fromhex("6a00" "9090909090" "e89b05f8ff" "83c404")),  # the first call blanked out
]


def make(root=ROOT):
    source, dest = os.path.join(root, SOURCE), os.path.join(root, DEST)
    if os.path.exists(dest):
        return
    if not os.path.isdir(source):
        sys.exit(f"{SOURCE} not found: run scripts/setup.sh first")
    temp = f"{dest}.{os.getpid()}"
    shutil.copytree(source, temp)
    for name in ("cc1plus", "cc1"):
        path = os.path.join(temp, name)
        with open(path, "rb") as f:
            data = f.read()
        for found, wanted in PATCHES:
            if data.count(found) != 1:
                shutil.rmtree(temp)
                sys.exit(f"{SOURCE}/{name} is not the compiler this script knows")
            data = data.replace(found, wanted)
        with open(path, "wb") as f:
            f.write(data)
    try:
        os.rename(temp, dest)
    except OSError:                       # another worktree sharing tools/cc was faster
        shutil.rmtree(temp)


if __name__ == "__main__":
    make()
