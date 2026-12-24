#!/usr/bin/env python3
"""Show where a SSX Tricky unit's first and last functions fall in this game, to choose a unit's bounds.

    python3 scripts/unit_bounds.py <tricky unit> [path to the Tricky checkout, default ~/ssxtricky]

For the functions of the Tricky unit before its first pair in docs/evidence/og_vs_tricky_exact.tsv and after its
last, prints Tricky's address, size and name beside this game's function the same number of places away from the
pair, with its size. Equal or near-equal sizes down to the unit's first function (and up to its last) support
the bound; a run of different sizes means functions were added or removed and the bound needs reading the code.

This game's function starts are every label splat wrote, in the unsplit segments (asm/*.s) and in the split
units' per-function files (asm/nonmatchings/<unit>/<function>.s), plus the functions of config/symbol_addrs.txt
(a split unit's function whose stub was lost has no asm file); run configure.py first. Tricky's are the functions
of its symbol lists plus, when its asm is built, the labels there. A pair whose address is not a function start
here (the exact list pairs code, and splat may not have a label there) is shown at the function that holds it,
with a note.
"""
import bisect, csv, glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
if len(sys.argv) < 2:
    sys.exit(__doc__)
unit = sys.argv[1]
sys.argv = [sys.argv[0]] + sys.argv[2:]
import match_tricky as mt

LABEL = re.compile(r"glabel \S+\n\s*/\* \S+ ([0-9A-F]{8}) ")


def asm_starts(root):
    """Function starts from the labels of every code .s under root (the unsplit segments and nonmatchings/)."""
    out = set()
    for p in glob.glob(f"{root}/**/*.s", recursive=True):
        if "/data/" in p:
            continue
        for m in LABEL.finditer(open(p, encoding="utf-8", errors="replace").read()):
            out.add(int(m.group(1), 16))
    return out


def symbol_starts(path, lo, hi):
    out = set()
    if os.path.exists(path):
        for line in open(path, encoding="utf-8", errors="replace"):
            m = re.match(r"\s*\S+\s*=\s*0x([0-9A-Fa-f]+);\s*//.*type:func", line)
            if m and lo <= int(m.group(1), 16) < hi:
                out.add(int(m.group(1), 16))
    return out


syms, units, t_end = mt.tricky_funcs()
names = [u[2] for u in units]
if unit not in names:
    sys.exit(f"SSX Tricky has no unit {unit} (see {mt.TRICKY}/config/us/ssxdvd.yaml)")
k = names.index(unit)
u_start, u_end = units[k][0], units[k + 1][0] if k + 1 < len(units) else t_end
t_addrs = sorted({a for a in syms if 0x100000 <= a < t_end}
                 | {a for a in asm_starts(f"{mt.TRICKY}/asm") if 0x100000 <= a < t_end})
t_unit = [a for a in t_addrs if u_start <= a < u_end]
t_size = {a: (t_addrs[i + 1] if i + 1 < len(t_addrs) else t_end) - a for i, a in enumerate(t_addrs)}

og = sorted({a for a in asm_starts(f"{ROOT}/asm") if mt.OG_TEXT[0] <= a < mt.OG_TEXT[1]}
            | symbol_starts(f"{ROOT}/config/symbol_addrs.txt", *mt.OG_TEXT))
if not og:
    sys.exit("no function starts found under asm/: run `python3 configure.py -c -a` first")
o_size = {a: (og[i + 1] if i + 1 < len(og) else mt.OG_TEXT[1]) - a for i, a in enumerate(og)}

pairs = {}
for r in csv.DictReader(open(f"{ROOT}/docs/evidence/og_vs_tricky_exact.tsv"), delimiter="\t"):
    if r["tricky_unit"] == unit:
        pairs[int(r["tricky_addr"], 16)] = int(r["og_addr"], 16)
if not pairs:
    sys.exit(f"{unit}: no pair in docs/evidence/og_vs_tricky_exact.tsv, so there is nothing to count from "
             "(scripts/align_tricky_unit.py pairs by shape once a candidate range is split)")
first, last = min(pairs), max(pairs)
print(f"{unit}: Tricky 0x{u_start:X}-0x{u_end:X}, {len(t_unit)} functions, {len(pairs)} paired")


def index_of(addr, starts, what):
    """The index of the function at addr, or of the one that holds it (with a note)."""
    i = bisect.bisect_right(starts, addr) - 1
    if starts[i] != addr:
        print(f"  note: the pair's {what} address 0x{addr:08X} is not a function start; counting from the function "
              f"at 0x{starts[i]:08X} that holds it")
    return i


def show(t_list, o_start_idx, step):
    for n, ta in enumerate(t_list):
        oi = o_start_idx + step * n
        if not 0 <= oi < len(og):
            print(f"  T {ta:08X} {t_size[ta]:5X} {syms.get(ta, '?')[:48]:48}  OG (outside .text)")
            continue
        oa = og[oi]
        flag = "" if t_size[ta] == o_size[oa] else "   <-- size differs"
        print(f"  T {ta:08X} {t_size[ta]:5X} {syms.get(ta, '?')[:48]:48}  OG {oa:08X} {o_size[oa]:5X}{flag}")


fi, li = index_of(first, t_unit, "Tricky"), index_of(last, t_unit, "Tricky")
print("head (from the first pair back to the unit's start):")
show(t_unit[fi::-1], index_of(pairs[first], og, "this game's"), -1)
print("tail (from the last pair on to the unit's end, then the next unit's first function):")
nxt = [a for a in t_addrs if a >= u_end][:1]
show(t_unit[li:] + nxt, index_of(pairs[last], og, "this game's"), 1)
