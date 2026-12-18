#!/usr/bin/env python3
"""List not-yet-decompiled functions in src/ that are good first targets.

Usage: python3 scripts/find_candidates.py [max instructions, default 24] [path filter]
Prints: instructions  unit  symbol, smallest first, named (mangled) functions only.
Functions that already have a `#ifdef SKIP_ASM` body are skipped.
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
limit = int(sys.argv[1]) if len(sys.argv) > 1 else 24
filt = sys.argv[2] if len(sys.argv) > 2 else ""

rows = []
for dirpath, _, files in os.walk("src"):
    for fn in files:
        if not fn.endswith((".cpp", ".c")):
            continue
        path = os.path.join(dirpath, fn)
        if filt and filt not in path:
            continue
        text = open(path, encoding="utf-8", errors="replace").read()
        unit = os.path.relpath(path, "src")[:-4].replace(os.sep, "/")
        for m in re.finditer(r'INCLUDE_ASM(?:_FILE)?\("([^"]+)",\s*(?:([\w$]+),\s*)?([^)\s]+)\);\s*(#ifdef SKIP_ASM)?', text):
            folder, file, name, done = m.groups()
            if done or name.startswith("func_") or "__" not in name:
                continue
            s = f"asm/nonmatchings/{folder}/{file or name}.s"   # INCLUDE_ASM_FILE: its own file name
            if not os.path.exists(s):
                continue
            n = sum(1 for l in open(s) if re.match(r"\s*/\* [0-9A-F]+ [0-9A-F]+ [0-9A-F]{8} \*/", l))
            if n <= limit:
                rows.append((n, unit, name))

for (n, unit, name) in sorted(rows):
    print(f"{n:4}  {unit:40} {name}")
print(f"{len(rows)} candidates", file=sys.stderr)
