#!/usr/bin/env python3
"""How much of the project has names: functions, variables and source files, each split into original and created
names. The same measure as the SSX 3 and SSX Tricky decomps' graphs. matching_report.py draws it on docs/progress.svg.

    python3 scripts/name_progress.py [--list]     the figures; --list also prints the unnamed variables

  * Functions: every function of the report. Named = the name holds no func_XXXXXXXX placeholder (so neither
    func_00100E60__3cAI nor _GLOBAL_$I$startNearbyEmitters counts).
  * Variables: every object in .data/.sdata/.sbss/.bss that the game's or EA's code refers to, plus the named .rodata
    objects (vtables, tables). Literals never get names and Sony's own data stays assembly, so neither is counted.
    A reference inside an object of known size (`size:` in config/symbol_addrs.txt) counts as that object.
  * Files: every source file of config/ssx_us.yaml. A file under _Unknown/ has no name yet.

A created name is marked `descriptive`: in the comment of its symbol_addrs.txt line, or as `# descriptive` after its
yaml entry. A name with "Unknown" in it is created too. Mark every name you make up; any other name counts as
original, which means that something backs it: this game's text or type info, its link map, or a name that SSX Tricky's
or SSX 3's decomp lists as original.
"""
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import data_report

ROOT = data_report.ROOT
VARIABLES = ((0x00277900, 0x2F1B8), (0x002C3F80, 0x1BD8), (0x002C5B80, 0x8C), (0x002C5C80, 0x1228C))
RODATA = (0x002A6B00, 0x002A6B00 + 0x1A4E0)
PLACEHOLDER_FUNC = re.compile(r"func_[0-9A-F]{8}")
PLACEHOLDER_DATA = re.compile(r"^(D|jtbl|lit|literal)_[0-9A-Fa-f]{8}$")
ENTRY = re.compile(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;(.*)")
DESCRIPTIVE = re.compile(r"\bdescriptive\b")


def symbols():
    """[(name, address, comment)] of config/symbol_addrs.txt."""
    out = []
    for line in open(os.path.join(ROOT, "config", "symbol_addrs.txt"), errors="replace"):
        m = ENTRY.match(line)
        if m:
            out.append((m[1], int(m[2], 16), m[3]))
    return out


def count(named, total, descriptive):
    made = sum(1 for n in named if n in descriptive or "unknown" in n.lower())
    return {"original": len(named) - made, "created": made, "named": len(named), "total": total}


def variables(syms, sony):
    """({address: name or None}) of the objects described above; sony = addresses only Sony's code uses."""
    names, sized, by_name = {}, [], {}
    for name, addr, comment in syms:
        if "type:func" in comment:
            continue
        by_name[name] = addr
        if addr not in names or PLACEHOLDER_DATA.match(names[addr]):
            names[addr] = name
        size = re.search(r"size:0x([0-9A-Fa-f]+)", comment)
        if size:
            sized.append((addr, addr + int(size[1], 16)))
    refs = set()
    sym = re.compile(r"%(?:hi|lo|gp_rel)\(([^)+]+)")
    for path in glob.glob(os.path.join(ROOT, "asm", "nonmatchings", "**", "*.s"), recursive=True):
        text = open(path, errors="replace").read()
        for n in sym.findall(text):
            m = re.fullmatch(r"D_([0-9A-F]{8})", n.strip())
            addr = int(m[1], 16) if m else by_name.get(n.strip())
            if addr is not None:
                refs.add(addr)
        refs.update(data_report.GP + int(m, 0) for m in data_report.GPREL.findall(text))
    out = {}
    for addr in refs | set(names):
        name = names.get(addr)
        name = None if name is None or PLACEHOLDER_DATA.match(name) else name
        if any(lo <= addr < lo + n for lo, n in VARIABLES) and addr not in sony:
            owner = next((lo for lo, hi in sized if lo <= addr < hi), addr)
            own = names.get(owner)
            out[owner] = None if own is None or PLACEHOLDER_DATA.match(own) else own
        elif RODATA[0] <= addr < RODATA[1] and name:
            out[addr] = name
    return out


def files():
    out = {"original": 0, "created": 0, "named": 0, "total": 0}
    for line in open(os.path.join(ROOT, "config", "ssx_us.yaml")):
        m = re.match(r"\s*- \[0x[0-9A-Fa-f]+,\s*c(?:pp)?,\s*([^\]\s]+)\s*\](.*)", line)
        if not m:
            continue
        out["total"] += 1
        if not m[1].startswith("_Unknown/"):
            out["named"] += 1
            out["created" if DESCRIPTIVE.search(m[2]) or "unknown" in m[1].lower() else "original"] += 1
    return out


def progress(by_unit, data_rows):
    """{'functions' | 'variables' | 'files': {'original', 'created', 'named', 'total'}}; data_rows = the labels
    data_report.inventory() returns."""
    syms = symbols()
    descriptive = {name for name, _, comment in syms if DESCRIPTIVE.search(comment)}
    funcs = [r[0] for rows in by_unit.values() for r in rows]
    objs = variables(syms, skipped(data_rows))
    return {"functions": count([n for n in funcs if not PLACEHOLDER_FUNC.search(n)], len(funcs), descriptive),
            "variables": count([n for n in objs.values() if n], len(objs), descriptive),
            "files": files()}


def skipped(data_rows):
    """Addresses that are no variables of the game: Sony's data and literals."""
    return {r["addr"] for r in data_rows if r["cls"] in ("sony", "literal") and not r["name"].startswith("_vt")}


def main():
    import matching_report as mr
    by_unit = mr.collect(mr.load_units())[0]
    data_rows = data_report.inventory(by_unit)
    if "--list" in sys.argv:
        for addr, name in sorted(variables(symbols(), skipped(data_rows)).items()):
            if not name:
                print(f"D_{addr:08X}")
    for what, t in progress(by_unit, data_rows).items():
        print(f"{what}: {t['named']:,} of {t['total']:,} named ({100 * t['named'] / t['total']:.2f}%), "
              f"{t['original']:,} original, {t['created']:,} created")


if __name__ == "__main__":
    main()
