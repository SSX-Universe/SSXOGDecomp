#!/usr/bin/env python3
"""Show where a SSX Tricky unit's first and last functions fall in this game, to choose a unit's bounds.

    python3 scripts/unit_bounds.py <tricky unit> [path to the Tricky checkout, default ~/ssxtricky]

For the functions of the Tricky unit before its first pair in docs/evidence/og_vs_tricky_exact.tsv and after its
last, prints Tricky's address, size and name beside this game's function the same number of places away from the
pair, with its size. Equal or near-equal sizes down to the unit's first function (and up to its last) support
the bound; a run of different sizes means functions were added or removed and the bound needs reading the code.
This game's function starts are the labels splat wrote in asm/ (run configure.py first).
"""
import csv, glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
unit = sys.argv[1]
sys.argv = [sys.argv[0]] + sys.argv[2:]
import match_tricky as mt

syms, units, t_end = mt.tricky_funcs()
names = [u[2] for u in units]
k = names.index(unit)
u_start, u_end = units[k][0], units[k + 1][0]
t_addrs = sorted(a for a in syms if 0x100000 <= a < t_end)
t_unit = [a for a in t_addrs if u_start <= a < u_end]
t_size = {a: (t_addrs[i + 1] if i + 1 < len(t_addrs) else t_end) - a for i, a in enumerate(t_addrs)}

og = set()
for p in glob.glob(f"{ROOT}/asm/**/*.s", recursive=True):
    if "/data/" in p:
        continue
    for line in open(p, encoding="utf-8", errors="replace"):
        m = re.match(r"\s*/\* \S+ ([0-9A-F]{8}) ", line) if False else None
    text = open(p, encoding="utf-8", errors="replace").read()
    for m in re.finditer(r"glabel \S+\n\s*/\* \S+ ([0-9A-F]{8}) ", text):
        og.add(int(m.group(1), 16))
og = sorted(og)
o_size = {a: (og[i + 1] if i + 1 < len(og) else mt.OG_TEXT[1]) - a for i, a in enumerate(og)}

pairs = {}
for r in csv.DictReader(open(f"{ROOT}/docs/evidence/og_vs_tricky_exact.tsv"), delimiter="\t"):
    if r["tricky_unit"] == unit:
        pairs[int(r["tricky_addr"], 16)] = int(r["og_addr"], 16)
first, last = min(pairs), max(pairs)
print(f"{unit}: Tricky 0x{u_start:X}-0x{u_end:X}, {len(t_unit)} functions, {len(pairs)} paired")


def show(t_list, o_start_idx, step):
    for n, ta in enumerate(t_list):
        oi = o_start_idx + step * n
        oa = og[oi]
        flag = "" if t_size[ta] == o_size[oa] else "   <-- size differs"
        print(f"  T {ta:08X} {t_size[ta]:5X} {syms[ta][:48]:48}  OG {oa:08X} {o_size[oa]:5X}{flag}")


fi, li = t_unit.index(first), t_unit.index(last)
print("head (from the first pair back to the unit's start):")
show(t_unit[fi::-1], og.index(pairs[first]), -1)
print("tail (from the last pair on to the unit's end, then the next unit's first function):")
nxt = [a for a in t_addrs if a >= u_end][:1]
show(t_unit[li:] + nxt, og.index(pairs[last]), 1)
