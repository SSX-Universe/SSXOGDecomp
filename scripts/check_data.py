#!/usr/bin/env python3
"""Compare the data the C++ defines with retail's bytes.

    python3 scripts/check_data.py [--list] [name...]     after a build (reads obj/current and disc/; a few seconds)

Every named object in .data, .rodata, .sdata, .bss or .sbss of a compiled C++ object whose name has an address in
retail's initialised data is compared, over the whole size the C++ gives it (file offset = address - 0xFF000). A word
with a relocation is compared by what it points at: the address of the symbol it names, or, for a string or another
unnamed literal of the same object, the text at the retail pointer. Prints each difference; --list also prints each
definition that agrees. Two definitions that overlap count as a difference. Exit status 1 when anything differs. Vtables and type info are left out.

A `partial` line is not a difference: the definition agrees but is shorter than splat's label, and the rest of the
label is not zero (another variable that has no label of its own, or a type that is too small).
"""
import glob
import os
import re
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import data_report

ROOT = data_report.ROOT
ELF = data_report.ELF
DELTA = data_report.DELTA
SECTIONS = data_report.SECTIONS
SKIP = ("_vt$", "_vt.", "__ti", "__tf", "$LC")


def read_elf(path):
    """(sections, symbols [(name, value, size, info, shndx)], {section index: {offset: (symbol index, type)}})"""
    b = open(path, "rb").read()
    shoff, = struct.unpack_from("<I", b, 32)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", b, 46)
    heads = [struct.unpack_from("<10I", b, shoff + i * shentsize) for i in range(shnum)]

    def text(table, off):
        return table[off:table.index(b"\0", off)].decode("latin1")

    names = b[heads[shstrndx][4]:heads[shstrndx][4] + heads[shstrndx][5]]
    secs = [{"name": text(names, h[0]), "type": h[1], "size": h[5], "link": h[6], "info": h[7],
             "data": b"" if h[1] == 8 else b[h[4]:h[4] + h[5]]} for h in heads]
    syms, relocs = [], {}
    for s in secs:
        if s["type"] == 2:
            strtab = secs[s["link"]]["data"]
            for off in range(0, s["size"], 16):
                n, value, size, info, _, shndx = struct.unpack_from("<IIIBBH", s["data"], off)
                syms.append((text(strtab, n), value, size, info, shndx))
    for s in secs:
        if s["type"] == 9:
            d = relocs.setdefault(s["info"], {})
            for off in range(0, s["size"], 8):
                where, info = struct.unpack_from("<II", s["data"], off)
                d[where] = (info >> 8, info & 0xFF)
    return secs, syms, relocs


def retail_addresses():
    """{name: address} from the full link (all of retail's symbols) and the symbol files."""
    out = {}
    elf = os.path.join(ROOT, "out", "SLUS_200.95.elf")
    if os.path.exists(elf):
        for line in subprocess.run(["mips-linux-gnu-nm", elf], capture_output=True, text=True).stdout.splitlines():
            p = line.split()
            if len(p) == 3:
                out[p[2]] = int(p[0], 16)
    for path in ("lib_symbol_addrs.txt", "symbol_addrs.txt"):
        for line in open(os.path.join(ROOT, "config", path), errors="replace"):
            m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", line)
            if m:
                out[m[1]] = int(m[2], 16)
    return out


def in_data(addr):
    return any(s <= addr < s + size for s, size, _ in SECTIONS)


def address(name, addresses):
    if name in addresses:
        return addresses[name]
    m = re.match(r"(?:D|func|jtbl)_([0-9A-F]{8})(?:__|$)", name)
    return int(m[1], 16) if m else None


def cstring(raw, off):
    end = raw.find(b"\0", off)
    return raw[off:end if end >= 0 else len(raw)]


def compare(obj, sym, addr, addresses, image):
    """The differences between one definition and retail, as text lines."""
    secs, syms, relocs = obj
    name, value, size, _, shndx = sym
    sec = secs[shndx]
    want = image[addr - DELTA:addr - DELTA + size]
    if sec["type"] == 8:
        return [] if not any(want) else [f"is in {sec['name']}, but retail has non-zero bytes"]
    have = sec["data"][value:value + size]
    rel = relocs.get(shndx, {})
    bad = []
    i = 0
    while i < size:
        r = rel.get(value + i)
        if r is None:
            if have[i] != want[i]:
                j = i
                while j < size and have[j] != want[j] and rel.get(value + j) is None:
                    j += 1
                bad.append(f"+0x{i:X}: ours {have[i:min(j, i + 16)].hex()} retail {want[i:min(j, i + 16)].hex()}")
                i = j
                continue
            i += 1
            continue
        index, kind = r
        if kind != 2:
            bad.append(f"+0x{i:X}: relocation of type {kind}")
        addend, = struct.unpack_from("<I", have, i)
        ptr, = struct.unpack_from("<I", want, i)
        tname, tvalue, _, tinfo, tsh = syms[index]
        if tinfo & 0xF != 3 and address(tname, addresses) is not None:
            to = (address(tname, addresses) + addend) & 0xFFFFFFFF
            if to != ptr:
                bad.append(f"+0x{i:X}: points at {tname}+0x{addend:X} (0x{to:08X}), retail 0x{ptr:08X}")
        elif 0 < tsh < len(secs):
            off = (tvalue + addend) & 0xFFFFFFFF
            owner = next((s for s in syms if s[4] == tsh and s[0] and s[2] and s[1] <= off < s[1] + s[2]
                          and address(s[0], addresses) is not None), None)
            if owner:
                to = address(owner[0], addresses) + off - owner[1]
                if to != ptr:
                    bad.append(f"+0x{i:X}: points into {owner[0]} (0x{to:08X}), retail 0x{ptr:08X}")
            elif not DELTA + 0x1000 <= ptr < DELTA + len(image):
                bad.append(f"+0x{i:X}: points at a literal, retail has 0x{ptr:08X}")
            else:
                ours, theirs = cstring(secs[tsh]["data"], off), cstring(image, ptr - DELTA)
                if ours != theirs:
                    bad.append(f"+0x{i:X}: string {ours[:40]!r}, retail {theirs[:40]!r}")
        else:
            bad.append(f"+0x{i:X}: {tname or 'symbol'} has no retail address")
        i += 4
    return bad


def check(wanted=()):
    """[(name, address, size, unit, [differences])] of every definition."""
    addresses = retail_addresses()
    image = open(ELF, "rb").read()
    out = []
    top = os.path.join(ROOT, "obj", "current")
    for path in sorted(glob.glob(os.path.join(top, "**", "*.o"), recursive=True)):
        obj = read_elf(path)
        secs, syms, _ = obj
        unit = os.path.relpath(path, top)[:-2].replace(os.sep, "/")
        for sym in syms:
            name, value, size, info, shndx = sym
            if info & 0xF != 1 or not size or not 0 < shndx < len(secs) or name.startswith(SKIP):
                continue
            if not secs[shndx]["name"].startswith((".data", ".rodata", ".sdata", ".bss", ".sbss")):
                continue
            if wanted and name not in wanted:
                continue
            addr = address(name, addresses)
            if addr is None or not in_data(addr):
                continue
            out.append((name, addr, size, unit, compare(obj, sym, addr, addresses, image)))
    return out


def main():
    wanted = {a for a in sys.argv[1:] if not a.startswith("--")}
    rows = check(wanted)
    image = open(ELF, "rb").read()
    labels = {r["addr"]: r["size"] for r in data_report.read_labels()[0]}
    bad = 0
    seen = {}
    end, last = 0, ""
    for name, addr, size, unit, diffs in sorted(rows, key=lambda r: r[1]):
        if addr < end:
            diffs = diffs + [f"overlaps {last}, which ends at 0x{end:08X}"]
        if addr + size > end:
            end, last = addr + size, name
        if name in seen:
            diffs = diffs + [f"also defined in {seen[name]}"]
        seen[name] = unit
        if diffs:
            bad += 1
            print(f"DIFF {addr:08X} {name} ({unit}), {size} bytes, {len(diffs)} difference(s)")
            for d in diffs[:12]:
                print("    " + d)
        elif "--list" in sys.argv:
            print(f"ok   {addr:08X} {name} ({unit}), {size} bytes")
        rest = labels.get(addr, 0) - size
        if not diffs and rest > 0 and any(image[addr - DELTA + size:addr - DELTA + size + rest]):
            print(f"partial {addr:08X} {name} ({unit}): {size} of the label's {size + rest} bytes")
    print(f"{len(rows) - bad} definitions agree with retail, {bad} differ")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
