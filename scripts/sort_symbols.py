#!/usr/bin/env python3
"""Keep config/symbol_addrs.txt sorted by address.

    python3 scripts/sort_symbols.py           sort the file in place (one entry per line, lowest address first)
    python3 scripts/sort_symbols.py --check   exit 1 if it isn't sorted (the pre-commit hook runs this)

Sorted, every rename_symbol.py insertion lands next to its address neighbours, so two renames only conflict
when their functions are adjacent, and duplicates show up side by side. splat doesn't care about the order.
Comment-only lines are dropped (git history keeps where names came from); comments at the end of an
entry stay with it.
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SYMS = os.path.join(ROOT, "config", "symbol_addrs.txt")
ENTRY = re.compile(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;")


def entries(text):
    out, other = [], []
    for line in text.splitlines():
        m = ENTRY.match(line)
        if m:
            out.append((int(m.group(2), 16), m.group(1), line.strip()))
        elif line.strip() and not line.strip().startswith("//"):
            other.append(line)
    return out, other


def main():
    text = open(SYMS, encoding="utf-8").read()
    ents, other = entries(text)
    if other:
        sys.exit("symbol_addrs.txt has lines that are neither entries nor comments:\n  " + "\n  ".join(other[:10]))
    ordered = sorted(ents, key=lambda e: (e[0], e[1]))
    if "--check" in sys.argv:
        if [e[2] for e in ents] != [e[2] for e in ordered] or "\n\n" in text.strip() or "//" in "".join(
                line for line in text.splitlines() if line.strip().startswith("//")):
            sys.exit("config/symbol_addrs.txt isn't sorted by address: run python3 scripts/sort_symbols.py")
        return
    dupes = sorted({n for _, n, _ in ents if sum(1 for _, m, _ in ents if m == n) > 1})
    if dupes:
        sys.exit("duplicate names, fix these first: " + ", ".join(dupes[:20]))
    open(SYMS, "w", encoding="utf-8", newline="\n").write("\n".join(e[2] for e in ordered) + "\n")
    print(f"sorted {len(ordered)} entries")


if __name__ == "__main__":
    main()
