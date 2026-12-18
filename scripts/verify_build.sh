#!/bin/bash
# Full link of out/SLUS_200.95 and a byte-for-byte compare with disc/SLUS_200.95. One incremental build
# (configure.py --all) makes both the linked executable and the dual objects (obj/target + obj/current) used by
# objdiff and scripts/check_func.py, so only what changed is recompiled.
#     scripts/verify_build.sh             configure + build + compare
#     scripts/verify_build.sh --clean     start from a clean tree (slow; for a suspected stale build)
#     scripts/verify_build.sh --no-configure   build + compare only (the caller has just configured)
# Exit status 0 only when the linked executable is identical to retail.
cd "$(dirname "$0")/.." || exit 1
. venv/bin/activate
export WINEDEBUG=-all

log=$(mktemp)
build=0
case "$1" in
    --no-configure) ninja >"$log" 2>&1 || build=$? ;;
    --clean) { python3 configure.py -c -a && ninja; } >"$log" 2>&1 || build=$? ;;
    *) { python3 configure.py -a && ninja; } >"$log" 2>&1 || build=$? ;;
esac
if [ $build -ne 0 ]; then
    grep -A12 "^FAILED\|Error\|Traceback" "$log" | head -40
    echo "FULL BUILD FAILED"
fi

result=1
if [ $build -eq 0 ]; then
    sha1sum disc/SLUS_200.95 out/SLUS_200.95
    if cmp -s disc/SLUS_200.95 out/SLUS_200.95; then
        echo "IDENTICAL"
        result=0
    else
        echo "DIFFERENT: $(cmp -l disc/SLUS_200.95 out/SLUS_200.95 | wc -l) bytes differ"
    fi
fi
rm -f "$log"
exit $result
