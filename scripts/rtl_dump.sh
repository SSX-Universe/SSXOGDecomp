#!/bin/bash
# Dumps GCC's RTL passes for one unit, to see why the compiler orders instructions or allocates registers the way
# it does (the allocation order and each pseudo's use counts are in the .lreg and .greg dumps).
#   scripts/rtl_dump.sh src/object/rollermodifier.cpp              (-dl -dg)
#   scripts/rtl_dump.sh src/object/rollermodifier.cpp -da          every pass
# Compiles the decompiled C++ (-DSKIP_ASM) with the build's compiler and flags. Writes <unit>.s and the pass dumps
# (<unit>.cc.<pass>) to rtl_dumps/ (git-ignored).
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
OUT=$ROOT/rtl_dumps
mkdir -p "$OUT"
cd "$ROOT"
CC=tools/cc/ee-991111
b=$(basename "$1" .cpp)
$CC/bin/ee-gcc -xc++ -S -Iinclude -Isrc -B$CC/lib/gcc-lib/ee/2.9-ee-991111/ -O2 -fno-edge-lcm -DVERSION_US \
    -DSKIP_ASM -fno-exceptions -fno-rtti "$1" ${2:--dl -dg} -o "$OUT/$b.s"
# The dumps are named after the source, where the compiler was started or beside the source.
for f in "$b".cc.* "$(dirname "$1")/$b".cc.*; do
    [ -e "$f" ] && mv "$f" "$OUT/"
done
ls "$OUT" | grep "^$b\."
