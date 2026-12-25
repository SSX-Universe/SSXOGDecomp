#!/usr/bin/env python3
"""Check that the C++ objects could be linked: every name they use has a definition.

    python3 scripts/check_link.py [--brief]     after a build (reads obj/current and out/SLUS_200.95.elf; seconds)

The normal link uses retail's assembly, and the C++ objects (obj/current, -DSKIP_ASM) are only compared, so a body
can call a function or use a variable that does not exist. This lists, over the objects of the units in objdiff.json
(leftovers of renamed units are ignored):

  * undefined names that neither the retail link, config/link_cpp_syms.txt nor any C++ object defines, with the units and functions that use
    them (--brief: names and counts only);
  * names that two C++ objects both define as strong symbols.

Exit status 1 when either list is not empty.
"""
import bisect
import collections
import json
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check_data import ROOT, read_elf

STB_GLOBAL, STB_WEAK = 1, 2
SHN_UNDEF, SHN_COMMON = 0, 0xFFF2


def retail_names():
    elf = os.path.join(ROOT, "out", "SLUS_200.95.elf")
    if not os.path.exists(elf):
        sys.exit("out/SLUS_200.95.elf is missing: build first")
    out = subprocess.run(["mips-linux-gnu-nm", "--defined-only", elf], capture_output=True, text=True, check=True)
    return {p[2] for p in (line.split() for line in out.stdout.splitlines()) if len(p) == 3}


def linker_names():
    """The names scripts/link_cpp.py defines itself."""
    with open(os.path.join(ROOT, "config", "link_cpp_syms.txt")) as f:
        return set(re.findall(r"^\s*([\w$.]+)\s*=", f.read(), re.M))


def cpp_units():
    with open(os.path.join(ROOT, "objdiff.json")) as f:
        return [(u["name"], os.path.join(ROOT, u["base_path"])) for u in json.load(f)["units"] if "base_path" in u]


def copied_names(unit):
    """The symbols a unit compiles only as its copy of a function another unit has first (// compiled as: <symbol>):
    retail's linker had both."""
    path = os.path.join(ROOT, "src", unit + ".cpp")
    if not os.path.exists(path):
        path = path[:-4] + ".c"
    if not os.path.exists(path):
        return set()
    with open(path, errors="replace") as f:
        return set(re.findall(r"^\s*// compiled as: (\S+)", f.read(), re.M))


def owners(syms, shndx):
    """(sorted offsets, names) of the named symbols of one section, to find what a relocation belongs to."""
    found = sorted((value, name) for name, value, _, info, sec in syms
                   if sec == shndx and name and (info & 0xF) != 3 and not name.startswith(("$L", ".")))
    return [v for v, _ in found], [n for _, n in found]


def main():
    brief = "--brief" in sys.argv
    retail = retail_names() | linker_names()
    strong = collections.defaultdict(list)
    defined = set()
    users = collections.defaultdict(set)
    copies = {}
    for unit, path in cpp_units():
        copies[unit] = copied_names(unit)
        if not os.path.exists(path):
            sys.exit(f"{path} is missing: build first")
        secs, syms, relocs = read_elf(path)
        undefined = set()
        for i, (name, _, _, info, shndx) in enumerate(syms):
            bind = info >> 4
            if not name or bind not in (STB_GLOBAL, STB_WEAK):
                continue
            if shndx == SHN_UNDEF:
                undefined.add(i)
            else:
                defined.add(name)
                if bind == STB_GLOBAL and shndx != SHN_COMMON and name not in copies.get(unit, ()):
                    strong[name].append(unit)
        for target, entries in relocs.items():
            offsets, names = None, None
            for where, (index, _) in entries.items():
                if index not in undefined:
                    continue
                if offsets is None:
                    offsets, names = owners(syms, target)
                k = bisect.bisect_right(offsets, where) - 1
                users[syms[index][0]].add((unit, names[k] if k >= 0 else secs[target]["name"]))

    missing = sorted(n for n in users if n not in defined and n not in retail)
    print(f"{len(missing)} undefined names with no definition")
    for name in missing:
        used = sorted(users[name])
        if brief:
            print(f"  {name}  ({len(used)} uses)")
            continue
        print(f"  {name}")
        for unit, func in used:
            print(f"      {unit}: {func}")
    twice = sorted((n, u) for n, u in strong.items() if len(u) > 1)
    print(f"{len(twice)} names defined by more than one C++ object")
    for name, units in twice:
        print(f"  {name}: {', '.join(units)}")
    return 1 if missing or twice else 0


if __name__ == "__main__":
    sys.exit(main())
