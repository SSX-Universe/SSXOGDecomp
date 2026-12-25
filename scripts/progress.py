#!/usr/bin/env python3
"""Prints the project's progress figures (nothing is written).

    python3 scripts/progress.py [--no-build] [--units]

The same counts as MATCHING.md and docs/progress.svg, from the same code (scripts/matching_report.py, which
judges functions with check_func.py's rules). `--units` adds one line per unit; `--no-build` reports on the
objects as they are in obj/ instead of running ninja on them first. Ported from the SSX 3 decomp's
scripts/progress.py, which reads objdiff's own report: objdiff's raw percentages don't know this project's match
rules (trailing alignment nops, data names), so its counts would be lower than check_func.py's.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import matching_report as mr


def main():
    units = mr.load_units()
    if "--no-build" not in sys.argv:
        mr.build_objects(units)
    by_unit, failed, asm_funcs, asm_bytes = mr.collect(units)
    by_unit = mr.mark_handwritten(by_unit)
    t = mr.totals(by_unit)
    pct = lambda a, b: f"{100.0 * a / b:.2f}%" if b else "n/a"
    if "--units" in sys.argv:
        print(f"{'unit':32} {'funcs':>5} {'C++':>5} {'match':>5}")
        for unit, rows in by_unit.items():
            print(f"{unit:32} {len(rows):5} {sum(1 for r in rows if r[2] != 'stub'):5} "
                  f"{sum(1 for r in rows if r[2] == 'match'):5}")
        print()
    print(f"Units with a source file:   {t['units']}")
    print(f"Functions split:            {t['functions']}  (splat labels {t['functions'] + asm_funcs} starts in all of .text)")
    print(f"Functions with C++:         {t['cxx']} / {t['functions']}  ({pct(t['cxx'], t['functions'])})")
    print(f"Functions matching:         {t['match']} / {t['functions']}  ({pct(t['match'], t['functions'])})")
    print(f"Code bytes split:           {t['bytes']} / {mr.TEXT_SIZE}  ({pct(t['bytes'], mr.TEXT_SIZE)} of .text)")
    print(f"Code bytes matching:        {t['match_bytes']} / {mr.TEXT_SIZE}  ({pct(t['match_bytes'], mr.TEXT_SIZE)} of .text, "
          f"{pct(t['match_bytes'], t['bytes'])} of the split code)")
    print(f"Full link:                  {mr.link_state()}")
    for name in failed:
        print(f"WARNING: {name} could not be diffed", file=sys.stderr)


if __name__ == "__main__":
    main()
