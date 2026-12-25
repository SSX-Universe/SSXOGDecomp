#!/usr/bin/env python3
"""Shows how GCC 2.9 allocated registers in one function: each pseudo's use count, live length and allocation
priority, which pseudos cross calls, global-alloc's preferences, and where every pseudo ended up.

    scripts/rtl_alloc.py src/object/rollermodifier.cpp updateImplicit            # compiles with -dl -dg first
    scripts/rtl_alloc.py src/object/rollermodifier.cpp updateImplicit --no-build # reuse rtl_dumps/ from rtl_dump.sh
    scripts/rtl_alloc.py src/object/rollermodifier.cpp updateImplicit --all      # block-local pseudos too

The function argument is a regex matched against the ";; Function" header of the dumps (the demangled name).
Priority is global-alloc's floor_log2(refs) * refs / live_length * 10000: higher goes first, ties to the lower
pseudo number. Hard register numbers: 2-3 v0-v1, 4-11 a0-a7, 12-15 t0-t3, 16-23 s0-s7, 32 and up the FP registers
($f0 = 32)."""
import math, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "rtl_dumps")


def section(path, fn):
    text = open(path, errors="replace").read()
    m = re.search(r"^;; Function [^\n]*(?:%s)[^\n]*\n(.*?)(?=^;; Function |\Z)" % fn, text, re.S | re.M)
    if not m:
        sys.exit("no function matching %r in %s" % (fn, path))
    return m.group(1)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if len(args) != 2:
        sys.exit(__doc__)
    src, fn = args
    if "--no-build" not in sys.argv:
        subprocess.run([os.path.join(ROOT, "scripts", "rtl_dump.sh"), src, "-dl -dg"], check=True,
                       stdout=subprocess.DEVNULL)
    base = os.path.join(OUT, os.path.splitext(os.path.basename(src))[0])
    lreg = section(base + ".cc.lreg", fn)
    greg = section(base + ".cc.greg", fn)

    disp = {}
    m = re.search(r";; Register dispositions:\n(.*?)\n\n", greg, re.S)
    if m:
        for p, h in re.findall(r"(\d+) in (\d+)", m.group(1)):
            disp[p] = h

    print("%-6s %5s %6s %8s  %-6s %-10s %s" % ("pseudo", "refs", "live", "priority", "hard", "calls", "notes"))
    for line in lreg.split("\n"):
        m = re.match(r"Register (\d+) used (\d+) times across (\d+) insns(.*)", line)
        if not m:
            continue
        reg, refs, live, rest = m.group(1), int(m.group(2)), int(m.group(3)), m.group(4)
        local = " in block " in line
        if local and "--all" not in sys.argv:
            continue
        pri = int(math.floor(math.log2(refs)) * refs / max(live, 1) * 10000) if refs > 0 else 0
        calls = re.search(r"crosses (\d+) calls?", rest)
        notes = []
        if local:
            notes.append("local")
        if "user var" in rest:
            notes.append("user var")
        sets = re.search(r"set (\d+) times?", rest)
        if sets and sets.group(1) != "1":
            notes.append("set %s times" % sets.group(1))
        deaths = re.search(r"dies in (\d+) places", rest)
        if deaths:
            notes.append("dies in %s places" % deaths.group(1))
        if "FP_REGS" in rest:
            notes.append("float")
        print("%-6s %5d %6d %8d  %-6s %-10s %s" % (reg, refs, live, pri, disp.get(reg, "-"),
                                                  ("x%s" % calls.group(1)) if calls else "", ", ".join(notes)))

    prefs = re.findall(r"^;; Register (\d+) preferences?: ?(.*)$", greg, re.M)
    if prefs:
        print("\npreferences (global-alloc):")
        for p, regs in prefs:
            print("  %s: %s" % (p, regs.strip()))
    if not disp:
        print("\n(no register dispositions found; was the dump made with -dg?)")


if __name__ == "__main__":
    main()
