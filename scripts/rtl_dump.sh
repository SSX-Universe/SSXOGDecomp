#!/bin/bash
# Dumps GCC's RTL passes for one unit, to see why the compiler orders instructions or allocates registers the way
# it does (the allocation order and each pseudo's use counts are in the .lreg and .greg dumps).
#   scripts/rtl_dump.sh src/object/rollermodifier.cpp              (-dl -dg)
#   scripts/rtl_dump.sh src/object/rollermodifier.cpp -da          every pass
# Compiles the decompiled C++ (-DSKIP_ASM) with the unit's own command from build.ninja (configure.py first). Writes <unit>.s and the pass dumps
# (<unit>.cc.<pass>) to rtl_dumps/ (git-ignored).
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
OUT=$ROOT/rtl_dumps
mkdir -p "$OUT"
cd "$ROOT"
b=$(basename "$1"); b=${b%.*}
# The unit's own compile command as the build has it: EA's libraries take other flags, speech another compiler.
unit=${1#src/}
cmd=$(ninja -t commands "obj/current/${unit%.*}.o" | grep -- '-DSKIP_ASM' | tail -1)
cmd=${cmd%% && *}
[ -n "$cmd" ] || { echo "no compile command for $1: run configure.py first" >&2; exit 1; }
${cmd% -o *} ${2:--dl -dg} -o "$OUT/$b.s"
# The dumps are named after the source, where the compiler was started or beside the source.
for f in "$b".cc.* "$(dirname "$1")/$b".cc.*; do
    [ -e "$f" ] && mv "$f" "$OUT/"
done
ls "$OUT" | grep "^$b\."
