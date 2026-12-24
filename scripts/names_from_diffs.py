#!/usr/bin/env python3
"""Find symbol names from near-matching functions of a unit.

    python3 scripts/names_from_diffs.py <unit> [--apply]

For every decompiled function of the unit that isn't at MATCH, reads the check_func.py listing and collects the rows
where retail and the C++ have the same instruction and differ only in the symbol: retail's placeholder
(func_XXXXXXXX, D_XXXXXXXX) against the name the C++ uses. A pair is kept only when it is one-to-one over the whole
unit. Two kinds come out:
  names     the C++ side is a real name (a callee, a vtable, a global): goes to config/symbol_addrs.txt
  renames   the C++ side is another game's placeholder (a Tricky func_/D_ address carried over with ported source):
            the source should use this game's placeholder instead; printed as `old new`, and replaced in src/ with
            --apply
A name found this way is as good as the function it comes from: check the function reaches MATCH afterwards.
"""
import os, re, subprocess, sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
unit = sys.argv[1]
apply = "--apply" in sys.argv
PLACE = re.compile(r"^(?:func|D|jtbl)_([0-9A-F]{6,8})$")
SYM = re.compile(r"%(?:hi|lo|gp_rel|got|call16)\(([^)+]+)(?:\+0x[0-9a-f]+)?\)|^(?:jal|j|b\w*)\s+.*?([A-Za-z_$][\w$]*)$")


def sym(ins):
    m = re.search(r"%(?:hi|lo|gp_rel)\(([^)+]+)", ins)
    if m:
        return m.group(1), ins.replace(m.group(1), "@")
    m = re.match(r"(jal|j)\s+([A-Za-z_$][\w$.]*)$", ins.strip())
    if m:
        return m.group(2), m.group(1) + " @"
    return None, ins


listing = subprocess.run([sys.executable, "scripts/check_func.py", "--unit", unit], capture_output=True, text=True).stdout
funcs = [l.split()[-1] for l in listing.splitlines() if "%" in l and "MATCH" not in l and " of " not in l]
fwd, back = defaultdict(set), defaultdict(set)
for f in funcs:
    out = subprocess.run([sys.executable, "scripts/check_func.py", unit, f], capture_output=True, text=True).stdout
    for line in out.splitlines():
        if not line.startswith("!!") or "|" not in line:
            continue
        left, right = line[2:].split("|", 1)
        left = re.sub(r"^\s*[0-9A-F]+\s+", "", left).strip()
        right = right.strip()
        ls, lshape = sym(left)
        rs, rshape = sym(right)
        if ls and rs and ls != rs and lshape == rshape:
            fwd[ls].add(rs); back[rs].add(ls)

names, renames = [], []
for t, cs in sorted(fwd.items()):
    m = PLACE.match(t)
    if not m or len(cs) != 1:
        continue
    c = next(iter(cs))
    if len(back[c]) != 1:
        continue
    if PLACE.match(c):
        renames.append((c, t))
    elif re.match(r"[A-Za-z_$][\w$]*$", c):
        a = int(m.group(1), 16)
        m2 = re.match(r"func_([0-9A-F]{8})(__.+)$", c)
        if m2:      # another game's placeholder with a signature: keep the signature, use this game's address
            renames.append((f"func_{m2.group(1)}", f"func_{a:08X}"))
            c = f"func_{a:08X}{m2.group(2)}"
        names.append((a, c, t.startswith("func_")))

for a, n, is_func in names:
    print(f"name    0x{a:08X} {n}")
for old, new in renames:
    print(f"rename  {old} {new}")
if apply:
    have = open("config/symbol_addrs.txt", encoding="utf-8").read()
    with open("config/symbol_addrs.txt", "a", encoding="utf-8") as f:
        for a, n, is_func in names:
            if f"0x{a:08X};" not in have and not re.search(rf"^{re.escape(n)} = ", have, re.M):
                f.write(f"{n} = 0x{a:08X}; // {'type:func ' if is_func else ''}tricky\n")
    subprocess.run([sys.executable, "scripts/sort_symbols.py"])
    stubs = {f"func_{a:08X}": n for a, n, is_func in names if is_func}
    for base, _, files in os.walk("src"):
        for fn in files:
            if fn.endswith((".cpp", ".c")):
                p = os.path.join(base, fn)
                s = open(p, encoding="utf-8").read()
                n = re.sub(r'(INCLUDE_ASM\("[^"]+", )(func_[0-9A-F]{8})(\);)',
                           lambda m: m.group(1) + stubs.get(m.group(2), m.group(2)) + m.group(3), s)
                if n != s:
                    open(p, "w", encoding="utf-8").write(n)
    if renames:
        table = dict(renames)
        pat = re.compile(r"\b(" + "|".join(map(re.escape, table)) + r")\b")
        for base, _, files in os.walk("src"):
            for fn in files:
                if fn.endswith((".cpp", ".h", ".c")):
                    p = os.path.join(base, fn)
                    s = open(p, encoding="utf-8").read()
                    n = pat.sub(lambda m: table[m.group(1)], s)
                    if n != s:
                        open(p, "w", encoding="utf-8").write(n)
