#!/usr/bin/env python3
"""Make tools/cc/ee-991111-varargs: ee-gcc 2.9-ee-991111 whose variadic functions also save the float argument registers.

Retail's variadic functions store $f12, $f14, $f16 and $f18 on entry. ee-gcc 2.9-ee-990721 does that; in 2.9-ee-991111
assign_parms() skips it for the R5900 (it tests MASK_5900 | MASK_SOFT_FLOAT where 990721 tests MASK_SOFT_FLOAT). All
other code of the game is 991111's, so EA had a build from between the two, which nobody has. This copies our 991111's
compiler proper and takes MASK_5900 out of that one test: one byte in cc1plus and the same one in cc1. Nothing else
changes; docs/notes/compiler_versions.md has the measurements.

  python3 scripts/varargs_compiler.py      # configure.py runs it too, when the directory is missing"""
import os
import shutil
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SOURCE = "tools/cc/ee-991111/lib/gcc-lib/ee/2.9-ee-991111"
DEST = "tools/cc/ee-991111-varargs"
TEST = bytes.fromhex("f7c100012000")      # test $0x200100,%ecx   (MASK_5900 | MASK_SOFT_FLOAT)
WANTED = bytes.fromhex("f7c100010000")    # test $0x000100,%ecx   (MASK_SOFT_FLOAT)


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
        if data.count(TEST) != 1:
            shutil.rmtree(temp)
            sys.exit(f"{SOURCE}/{name} is not the compiler this script knows")
        with open(path, "wb") as f:
            f.write(data.replace(TEST, WANTED))
    try:
        os.rename(temp, dest)
    except OSError:                       # another worktree sharing tools/cc was faster
        shutil.rmtree(temp)


if __name__ == "__main__":
    make()
