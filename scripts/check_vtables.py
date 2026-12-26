#!/usr/bin/env python3
"""Compare the virtual tables our C++ emits with retail's, slot by slot.

    python3 scripts/check_vtables.py [--all] [name...]     after a build (reads obj/, disc/ and asm/data; seconds)

An entry of a gcc 2.9x vtable is 8 bytes: a this-adjustment (a short with a short of padding) and a function
address. Entry 0 is the type info (zero here); the slots are numbered from 1, so slot 1 is usually the
destructor. Each emitted table is compared with retail's bytes at its address (file offset = address - 0xFF000):
the number of entries, and each entry's adjustment and function (our relocation's symbol, looked up in the symbol
files and the full link). The address comes from the symbol files; a table without one there takes the address
retail's code has where ours names the table (in a function whose relocations line up), and is marked `by code`.
A table that several units emit counts once. A retail function that is another copy of an inline function, marked
`// compiled as: <symbol>` in the sources, counts as that symbol.

Prints one line per table that differs or has no known address, then the retail tables (named `_vt` labels, and
unnamed labels that look like one) that no object of ours emits; --all also prints the tables that agree. A table
without an address is printed with the retail tables whose functions are most like it. Exit status 1 when a table
differs.
"""
import glob
import os
import re
import struct
import sys
from collections import defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_data
import data_report

ROOT = data_report.ROOT
DELTA = data_report.DELTA
VT = ("_vt$", "_vt.")
PURE_VIRTUAL = 0x00256AD8           # libgcc's __pure_virtual, which no symbol file names


def retail_tables(image):
    """{address: (label, [(adjustment, function address or None)])}, entry 0 included.

    A table ends at the first entry that isn't {adjustment, 0, function}. A label can run on past its table: further
    tables that nothing refers to by address are listed at their own addresses, anything else is not a table."""
    out = {}
    lo, hi = data_report.TEXT

    def entry(at):
        word, ptr = struct.unpack_from("<II", image, at - DELTA)
        return (word, ptr) if word >> 16 in (0, 0xFFFF) and lo <= ptr < hi else None

    def header(at):
        word, info = struct.unpack_from("<II", image, at - DELTA)
        return word if not info and word >> 16 in (0, 0xFFFF) else None

    for r in data_report.read_labels()[0]:
        at, end, label = r["addr"], r["addr"] + r["size"], r["name"]
        if not (label.startswith(VT) or data_report.UNNAMED.match(label)):
            continue
        while at + 16 <= end and header(at) is not None and entry(at + 8):
            entries, start = [(header(at), None)], at
            at += 8
            while entry(at):                 # past the label's end: splat labels the middle of a table too
                entries.append(entry(at))
                at += 8
            if start not in out:
                out[start] = (label if start == r["addr"] else f"(in {r['name']})", entries)
            while at + 16 <= end and not any(image[at - DELTA:at - DELTA + 16]):     # the closing entry or padding
                at += 8
    return out

def function_relocs(obj):
    """{function: [(offset in it, type, symbol name)]} of an object's .text."""
    secs, syms, relocs = obj
    text = next((i for i, s in enumerate(secs) if s["name"] == ".text"), None)
    funcs = sorted((v, z, n) for n, v, z, info, shndx in syms if shndx == text and info & 0xF == 2 and z)
    rel = sorted(relocs.get(text, {}).items())
    out, i = {}, 0
    for start, size, name in funcs:
        while i < len(rel) and rel[i][0] < start:
            i += 1
        out[name] = [(o - start, t, syms[s][0]) for o, (s, t) in rel[i:] if o < start + size] if i < len(rel) else []
    return out


def read_objects(addresses):
    """({name: {entries: [units]}}, {name: set of addresses retail's code has for it})"""
    tables = defaultdict(lambda: defaultdict(list))
    by_code = defaultdict(set)
    top = os.path.join(ROOT, "obj", "current")
    for path in sorted(glob.glob(os.path.join(top, "**", "*.o"), recursive=True)):
        obj = check_data.read_elf(path)
        secs, syms, relocs = obj
        unit = os.path.relpath(path, top)[:-2].replace(os.sep, "/")
        funcs = defaultdict(list)                       # (section, offset) -> names
        for name, value, size, info, shndx in syms:
            if name and info & 0xF == 2:
                funcs[shndx, value].append(name)
        found = False
        for name, value, size, info, shndx in syms:
            if not name.startswith(VT) or not 0 < shndx < len(secs):
                continue
            data = secs[shndx]["data"][value:value + size]
            rel = relocs.get(shndx, {})
            entries = []
            for i in range(0, size - 7, 8):
                word, addend = struct.unpack_from("<II", data, i)
                r = rel.get(value + i + 4)
                if r is None:
                    entries.append((word, addend or None, ""))
                    continue
                tname, tvalue, _, tinfo, tsh = syms[r[0]]
                if tinfo & 0xF == 3 or not tname:      # a section symbol: the function at that offset
                    names = funcs.get((tsh, tvalue + addend), [])
                    tname = next((n for n in names if check_data.address(n, addresses) is not None),
                                 names[0] if names else f"{secs[tsh]['name']}+0x{addend:X}")
                    addend = 0
                to = PURE_VIRTUAL if tname == "__pure_virtual" else check_data.address(tname, addresses)
                entries.append((word, None if to is None else to + addend, tname))
            while entries and entries[-1] == (0, None, ""):
                entries.pop()
            tables[name][tuple(entries)].append(unit)
        target = os.path.join(ROOT, "obj", "target", unit + ".o")
        if os.path.exists(target) and any(s[0].startswith(VT) for s in syms):
            ours, theirs = function_relocs(obj), function_relocs(check_data.read_elf(target))
            for f, a in ours.items():
                b = theirs.get(f)
                if b is None or [x[1] for x in a] != [x[1] for x in b]:
                    continue
                for x, y in zip(a, b):
                    if x[2].startswith(VT) and check_data.address(y[2], addresses) is not None:
                        by_code[x[2]].add(check_data.address(y[2], addresses))
    return tables, by_code


def adjustment(word):
    d = word & 0xFFFF
    return d - 0x10000 if d & 0x8000 else d


def copies(addresses):
    """{retail address: {symbols compiled there}}, from the sources' `// compiled as:` lines."""
    out = defaultdict(set)
    for path in glob.glob(os.path.join(ROOT, "src", "**", "*.c*"), recursive=True):
        stub = None
        for line in open(path, encoding="utf-8", errors="replace"):
            m = re.match(r'INCLUDE_ASM\("[^"]*", ([^)\s]+)\);', line)
            if m:
                stub = m[1]
            m = re.match(r"\s*//\s*compiled as:\s*(\S+)", line)
            if m and stub and check_data.address(stub, addresses) is not None:
                out[check_data.address(stub, addresses)].add(m[1])
    return out


def differences(ours, theirs, names, copied):
    def show(p):
        return names.get(p, f"0x{p:08X}") if p else "0"

    bad = []
    if len(ours) != len(theirs):
        bad.append(f"retail {max(len(theirs) - 1, 0)} slots, ours {max(len(ours) - 1, 0)}")
    for i in range(max(len(ours), len(theirs))):
        if i >= len(theirs):
            bad.append(f"{i}: extra {ours[i][2]}")
        elif i >= len(ours):
            bad.append(f"{i}: missing {show(theirs[i][1])}")
        else:
            (w, to, sym), (rw, rto) = ours[i], theirs[i]
            if w != rw:
                bad.append(f"{i}: adjustment {adjustment(w)}, retail {adjustment(rw)}")
            if (to != rto or (to is None and sym)) and sym not in copied.get(rto, ()):
                bad.append(f"{i}: ours {sym or '0'} retail {show(rto)}")
    return bad


def check():
    """(rows of emitted tables [(name, address, from code, units, [differences])], retail tables not emitted,
    {address: label} of the further copies). Each file that uses a class whose virtual functions are all inline has a
    copy of its table, and only one is referred to; another one is ours too when a unit that can own the place
    (data_report.LinkPlaces) emits the table with the same entries."""
    addresses = check_data.retail_addresses()
    image = open(data_report.ELF, "rb").read()
    retail = retail_tables(image)
    names = {}
    for n, a in addresses.items():
        if a < data_report.TEXT[1] and (a not in names or names[a].startswith(("func_", "."))):
            names[a] = n
    tables, by_code = read_objects(addresses)
    copied = copies(addresses)
    rows, emitted = [], set()
    for name, versions in sorted(tables.items()):
        addr, from_code = check_data.address(name, addresses), False
        if addr not in retail:
            found = by_code.get(name, set()) & set(retail)
            addr, from_code = (found.pop(), True) if len(found) == 1 else (None, False)
        units = sorted({u for v in versions.values() for u in v})
        if addr is None:
            ours = {e[1] for v in versions for e in v[1:] if e[1]}
            near = sorted(((len(ours & {e[1] for e in t[1:]}), a) for a, (_, t) in retail.items()), reverse=True)[:3]
            hint = ", ".join(f"{a:08X} ({n}/{len(retail[a][1]) - 1})" for n, a in near if n)
            rows.append((name, None, False, units, [f"{len(next(iter(versions))) - 1} slots; like {hint or 'none'}"]))
            continue
        emitted.add(addr)
        bad = []
        for v, where in versions.items():
            d = differences(v, retail[addr][1], names, copied)
            if d and len(versions) > 1:
                d = [f"in {where[0]}:"] + d
            bad += d
        rows.append((name, addr, from_code, units, bad))
    labels = data_report.read_labels()
    data_report.read_references(*labels)
    places = data_report.link_places(labels[0])
    missing, extra, taken = [], {}, set()
    for a, (label, entries) in sorted(retail.items()):
        if a in emitted:
            continue
        near = places.at(".rodata", a)
        unit = next(((n, u) for n, versions in tables.items() for v, where in versions.items() for u in near
                     if u in where and (n, u) not in taken and check_data.address(n, addresses) != a
                     and len(v) == len(entries) and not differences(v, entries, names, copied)), None)
        if unit:
            taken.add(unit)
            extra[a] = label
        else:
            missing.append((a, label, [names.get(p, f"0x{p:08X}") if p else "0" for _, p in entries[1:]]))
    return rows, missing, extra


def main():
    wanted = {a for a in sys.argv[1:] if not a.startswith("--")}
    rows, missing, extra = check()
    agree = differ = unknown = 0
    for name, addr, from_code, units, bad in rows:
        if addr is None:
            unknown += 1
        elif bad:
            differ += 1
        else:
            agree += 1
        if wanted and name not in wanted:
            continue
        unit = units[0] + (f" +{len(units) - 1}" if len(units) > 1 else "")
        where = "" if addr is None else f"{addr:08X}{' by code' if from_code else ''} "
        if addr is None:
            print(f"noaddr  {name} ({unit}): {bad[0]}")
        elif bad:
            print(f"differs {where}{name} ({unit}): " + "; ".join(bad))
        elif "--all" in sys.argv or wanted:
            print(f"agrees  {where}{name} ({unit})")
    for addr, label, slots in missing:
        if not wanted or label in wanted:
            print(f"missing {addr:08X} {label}, {len(slots)} slots: {' '.join(slots)}")
    print(f"vtables: {agree} agree, {differ} differ, {unknown} of ours have no known address, "
          f"{len(missing)} of retail's are not emitted, {len(extra)} more are other files' copies")
    sys.exit(1 if differ else 0)


if __name__ == "__main__":
    main()
