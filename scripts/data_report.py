#!/usr/bin/env python3
"""How much of the initialised data (.data, .rodata, .sdata) the C++ sources hold. Used by matching_report.py for the
Data bar of docs/progress.svg.

    python3 scripts/data_report.py [--list]     summary; --list prints one line per label

The idea is that of the SSX 3 decomp's scripts/data_inventory.py: the data is not split into units here, so each
label of splat's assembly is classed and judged by itself.

  sony      only the Sony SDK and C runtime (SONY_ASM) use it, or it is the runtime's own (RUNTIME_DATA): left out of
            the total
  variable  a global, file static or class static: named, stored to, or read by several units
  literal   data that comes from a function's body: strings, jump tables, vtables, local initialisers

  done      a variable that a compiled C++ object defines; or a literal whose users all match and which the C++ writes
            out itself (no object refers to it as an undefined symbol, as code that says `extern ... D_002A5D30` does)
            A named vtable also has to have retail's size in the object. A label inside what the C++ defines (by the
            definitions' addresses and sizes) is done as far as it is covered
  partial   a literal the C++ writes out, used by functions that have C++ but don't all match yet
  missing   everything else

Every file of retail that includes a header has its own copy of the strings and vtables of the header's inline
functions, whether or not it uses them. Such a copy, which nothing refers to, is done when an object of ours emits the
same one and retail's files link in an order that puts it there (file_copies()).

Not data at all: the zero bytes the assembler puts before an object to align it (alignment_gaps() says what counts).

Left out: .lit4 (the compiler makes it from the functions' float constants) and the VU programs. A definition counts
by name; its bytes are not compared with retail's. Needs asm/ (configure.py) and the objects in obj/current.
"""
import bisect
import glob
import os
import re
import struct
import subprocess
import sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ELF = os.path.join(ROOT, "disc", "SLUS_200.95")
DELTA = 0xFF000                                         # address - file offset
SECTIONS = ((0x00277900, 0x2F1B8, ".data"), (0x002A6B00, 0x1A4E0, ".rodata"), (0x002C3F80, 0x1BD8, ".sdata"))
GP = 0x002C8FF0
TEXT = (0x00100000, 0x0026A258)
SONY_ASM = "144A00.s"
# The C runtime's own data that game code reaches: the exception frames crt0 registers, and newlib's _ctype_ table,
# which isdigit() and its like read. And, among the game's labels: libgraph's version stamp and the bin table of
# newlib's malloc (av_: 258 words, pointers to itself in pairs). The first word of .sdata, before the first file's, is
# crt0's pointer to __main.
RUNTIME_DATA = ((0x002A5050, 0x002A5060), (0x002A5D30, 0x002A6328), (0x002A6618, 0x002A6A20),
                (0x002C00A0, 0x002C01A8), (0x002C3F80, 0x002C3F84))
STORES = {"sb", "sh", "sw", "sd", "sq", "swc1", "sdc1", "swl", "swr", "sdl", "sdr", "usw", "ush", "usd", "sqc2"}
UNNAMED = re.compile(r"(?:D|jtbl)_[0-9A-F]{8}$")
TOKEN = re.compile(r"[A-Za-z_$.][\w$.]*")
GPREL = re.compile(r"(-?0x[0-9A-Fa-f]+|-?\d+)\(\$gp\)")


def read_labels():
    """Every label of the counted sections, in address order, with the data labels each one points at."""
    rows, points = [], []
    for path in sorted(glob.glob(os.path.join(ROOT, "asm", "data", "*.s"))):
        cur = None
        for line in open(path, errors="ignore"):
            if line.startswith("dlabel"):
                cur = {"name": line.split()[1], "addr": None}
                continue
            m = re.match(r"\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]* ?\*/(.*)", line)
            if not m or cur is None:
                continue
            if cur["addr"] is None:
                cur["addr"] = int(m[1], 16)
                sec = next(((s + n, name) for s, n, name in SECTIONS if s <= cur["addr"] < s + n), None)
                if sec is None:
                    cur = None
                    continue
                cur["end"], cur["sec"] = sec
                rows.append(cur)
            if ".word" in m[2]:
                points += [(cur["name"], t) for t in TOKEN.findall(m[2])]
    rows.sort(key=lambda r: r["addr"])
    for r, nxt in zip(rows, rows[1:] + [None]):
        r["size"] = (min(nxt["addr"], r["end"]) if nxt else r["end"]) - r["addr"]
        r.update(units=set(), funcs=set(), sony=False, stored=False, from_data=set())
    return rows, points


def read_references(rows, points):
    by_name = {r["name"]: r for r in rows}
    starts = [r["addr"] for r in rows]

    def at(addr):
        i = bisect.bisect_right(starts, addr) - 1
        return rows[i] if i >= 0 and addr < rows[i]["addr"] + rows[i]["size"] else None

    top = os.path.join(ROOT, "asm", "nonmatchings")
    files = [(p, os.path.relpath(os.path.dirname(p), top)) for p in glob.glob(os.path.join(top, "**", "*.s"), recursive=True)]
    files.append((os.path.join(ROOT, "asm", SONY_ASM), None))
    for path, unit in files:
        func = os.path.basename(path)[:-2]
        if func in by_name:                             # a data label's own file
            continue
        for line in open(path, errors="ignore"):
            if "*/" not in line:
                continue
            body = line.split("*/")[-1]
            hits = [by_name[t] for t in TOKEN.findall(body) if t in by_name]
            g = GPREL.search(body)
            if g and at(GP + int(g[1], 0)):
                hits.append(at(GP + int(g[1], 0)))
            for r in hits:
                if unit is None:
                    r["sony"] = True
                else:
                    r["units"].add(unit)
                    r["funcs"].add((unit, func))
                if body.split()[0] in STORES:
                    r["stored"] = True
    for src, dst in points:
        if dst in by_name and dst != src:
            by_name[dst]["from_data"].add(src)
    return by_name


def mark_sony(rows, by_name):
    """Labels that only Sony's code reaches, directly or through other such data."""
    cand = {r["name"] for r in rows if not r["units"]}
    while True:
        out = {n for n in cand if any(s not in cand for s in by_name[n]["from_data"])}
        if not out:
            break
        cand -= out
    sony = {n for n in cand if by_name[n]["sony"]}
    sony |= {r["name"] for r in rows if any(lo <= r["addr"] < hi for lo, hi in RUNTIME_DATA)}
    while True:
        more = {n for n in cand - sony if by_name[n]["from_data"] & sony}
        if not more:
            break
        sony |= more
    # An unreferenced label (a version stamp, padding) belongs with its nearest referenced neighbours.
    used = lambda r: bool(r["units"] or r["sony"] or r["from_data"])
    for sec in {r["sec"] for r in rows}:
        part = [r for r in rows if r["sec"] == sec]
        for i, r in enumerate(part):
            if not used(r):
                near = [next((x for x in part[i - 1::-1] if used(x)), None) if i else None,
                        next((x for x in part[i + 1:] if used(x)), None)]
                near = [x for x in near if x]
                if near and all(x["name"] in sony for x in near):
                    sony.add(r["name"])
    return sony


def object_symbols():
    """({name: size} of the data C++ objects define, names they use without defining)."""
    objs = glob.glob(os.path.join(ROOT, "obj", "current", "**", "*.o"), recursive=True)
    defined, undefined = {}, set()
    out = subprocess.run(["mips-linux-gnu-nm", "-S"] + objs, capture_output=True, text=True, check=True).stdout
    for line in out.splitlines():
        p = line.split()
        if len(p) == 2 and p[0] == "U":
            undefined.add(p[1])
        elif len(p) == 4 and p[2] in "DdRrGgSsBbCVv":
            defined[p[3]] = max(defined.get(p[3], 0), int(p[1], 16))
    return defined, undefined - set(defined)


def covered_ranges(defined):
    """[(start, end)] of retail's data that the C++ objects' definitions take, merged, by each name's address."""
    import check_data
    addresses = check_data.retail_addresses()
    spans = sorted((check_data.address(n, addresses), size) for n, size in defined.items()
                   if size and not n.startswith(("_vt", "$")) and check_data.address(n, addresses) is not None)
    out = []
    for a, size in spans:
        if out and a <= out[-1][1]:
            out[-1][1] = max(out[-1][1], a + size)
        else:
            out.append([a, a + size])
    return out


def section_alignments():
    """{name: (alignment of the section it is in, size)} for the data the C++ objects define."""
    import check_data
    out = {}
    for path in glob.glob(os.path.join(ROOT, "obj", "current", "**", "*.o"), recursive=True):
        b = open(path, "rb").read()
        shoff, = struct.unpack_from("<I", b, 32)
        entry, = struct.unpack_from("<H", b, 46)
        secs, syms, _ = check_data.read_elf(path)
        for name, _, size, info, shndx in syms:
            if size and name and info & 15 < 2 and 0 < shndx < len(secs):
                out[name] = (struct.unpack_from("<I", b, shoff + shndx * entry + 32)[0], size)
    return out


def rodata_alignments():
    """{unit: alignment of its object's .rodata}: how far the linker moves a file's first string."""
    top, out = os.path.join(ROOT, "obj", "current"), {}
    for path in glob.glob(os.path.join(top, "**", "*.o"), recursive=True):
        text = subprocess.run(["mips-linux-gnu-objdump", "-h", "-j", ".rodata", path], capture_output=True, text=True)
        m = re.search(r"\.rodata .*2\*\*(\d+)", text.stdout)
        if m:
            out[os.path.relpath(path, top)[:-2]] = 1 << int(m[1])
    return out


def alignment_gaps(rows, ranges, image):
    """{label's name: bytes of it that are only alignment}. A gap has to be zero, to start where a C++ definition (or a
    label with a known size) ends, to stop at the next object, and to be shorter than that object's alignment, which
    has to divide its address: 8 for strings, vtables, jump tables and anything of 8 bytes or more (the compiler aligns
    those so), 4 for smaller objects, or the alignment of the section that defines it, where the source asks for more
    or where the object can be the first of its file.
    """
    import check_data
    addresses = check_data.retail_addresses()
    aligned = {}
    for name, (section, size) in section_alignments().items():
        a = check_data.address(name, addresses)
        if a is not None:
            aligned.setdefault(a, set()).update((section, 8 if size >= 8 else 4))
    ends = {r["addr"] + r["size"] for r in rows} | {b for _, b in ranges}
    places, rodata = link_places(rows), rodata_alignments()
    out = defaultdict(int)
    for r, nxt in zip(rows, rows[1:]):
        if r["sec"] != nxt["sec"] or r["cls"] != "variable":
            continue
        lo, hi = r["addr"], r["addr"] + r["size"]
        inside = [(max(a, lo), min(b, hi)) for a, b in ranges if a < hi and b > lo] + [(hi, hi)]
        p = lo
        for a, b in inside:
            if a > p and p in ends and not any(image[p - DELTA:a - DELTA]):
                choices = aligned.get(a, {8} if a == hi and nxt["cls"] == "literal" else set())
                if a == hi and nxt["sec"] == ".rodata":
                    choices = choices | {rodata.get(u, 8) for u in places.at(".rodata", a)[1:]}
                if any(a - p < n and a % n == 0 for n in choices):
                    out[r["name"]] += a - p
            p = max(p, b)
    return out


class LinkPlaces:
    """Which units a place in retail's data can belong to: the linker lays the files out in the order of their code, so
    a label lies between the last label before it and the first one after it that only one unit's code uses."""

    def __init__(self, rows, units):
        self.units = units
        index = {u: i for i, u in enumerate(units)}
        self.owners = defaultdict(list)
        for r in rows:
            if len(r["units"]) == 1 and next(iter(r["units"])) in index:
                self.owners[r["sec"]].append((r["addr"], index[next(iter(r["units"]))]))

    def at(self, sec, addr):
        owners = self.owners[sec]
        i = bisect.bisect_left(owners, (addr, -1))
        lo = owners[i - 1][1] if i else 0
        hi = owners[i][1] if i < len(owners) else len(self.units) - 1
        return self.units[lo:hi + 1]


def link_places(rows):
    import matching_report
    return LinkPlaces(rows, [u["name"].split("/", 1)[-1] if u["name"].startswith("main/src/") else u["name"]
                             for u in matching_report.load_units()])


def split_text(raw):
    """The strings of a label that holds nothing else, each padded to 8 bytes; None if there is anything else in it."""
    out, at = [], 0
    while at < len(raw):
        if not is_text(raw[at:]):
            return None if any(raw[at:]) or not out else out
        s = raw[at:raw.index(b"\0", at)]
        out.append(s)
        at += len(s) + 8 & ~7
    return out


def file_copies(rows, image):
    """Names of the labels that are only unreferenced copies of what a header makes, which our objects emit too."""
    import check_data
    import check_vtables
    places = link_places(rows)
    held = {}

    def count(unit, sec, text):
        if unit not in held:
            path = os.path.join(ROOT, "obj", "current", unit + ".o")
            held[unit] = {s["name"]: s["data"] for s in check_data.read_elf(path)[0]} if os.path.exists(path) else {}
        data, word, n, at = held[unit].get(sec, b""), text + b"\0", 0, 0
        while (at := data.find(word, at)) >= 0:
            n += at % 8 == 0
            at += 1
        return n

    bytes_of = lambda r: image[r["addr"] - DELTA:r["addr"] - DELTA + r["size"]]
    used = defaultdict(int)
    for r in rows:
        if r["cls"] == "literal" and is_text(bytes_of(r)):
            for u in r["units"]:
                used[u, r["sec"], bytes_of(r).split(b"\0")[0]] += 1
    out = {label for label in check_vtables.check()[2].values()}
    for r in rows:
        if r["cls"] != "literal" or r["units"] or r["from_data"]:
            continue
        texts = split_text(bytes_of(r))
        for t in texts or ():
            unit = next((u for u in places.at(r["sec"], r["addr"])
                         if used[u, r["sec"], t] < count(u, r["sec"], t)), None)
            if unit is None:
                break
            used[unit, r["sec"], t] += 1
        else:
            if texts:
                out.add(r["name"])
    return out


def is_text(raw):
    text = raw.split(b"\0")[0]
    return bool(text) and len(text) < len(raw) and all(32 <= c < 127 or c in (9, 10, 13) for c in text)


def is_literal(r, image):
    raw = image[r["addr"] - DELTA:r["addr"] - DELTA + r["size"]]
    n = r["name"]
    if n.startswith(("_vt$", "_vt.", "__ti", "__tf", "jtbl_")):
        return True
    if not UNNAMED.match(n):
        return False
    if is_text(raw):
        return True
    if r["size"] in (7, 8) and raw[:4] == b"\0\0\xff\xff":      # a pointer-to-member constant {0, -1, function}
        return True
    if r["size"] >= 16 and not any(raw[2:8]) and not any(raw[10:12]) \
            and TEXT[0] <= int.from_bytes(raw[12:16], "little") < TEXT[1]:                 # an unnamed vtable
        return True
    if r["sec"] == ".sdata" and r["size"] <= 8 and not any(raw) and r["from_data"] and not r["units"]:
        return True                                              # an empty string that a table points at
    # Other unnamed .data is a table some source file has to define, whoever reads it.
    return r["sec"] != ".data" and not r["stored"] and len(r["units"]) == 1 and (
        r["sec"] == ".sdata" or r["size"] <= 16 or len(r["funcs"]) == 1)


def inventory(by_unit):
    """by_unit = {unit: [(function, size, status, ...)]} from matching_report.collect()."""
    status = {(u, row[0]): row[2] for u, rows in by_unit.items() for row in rows}
    image = open(ELF, "rb").read()
    rows, points = read_labels()
    by_name = read_references(rows, points)
    sony = mark_sony(rows, by_name)
    defined, undefined = object_symbols()
    # A label is written out as far as definitions cover it: a variable inside another label (it has none of its own)
    # or a label inside an object (a member or element that code reads by its own address) counts with them.
    ranges = covered_ranges(defined)
    starts = [a for a, _ in ranges]

    def covered(lo, hi):
        i = max(bisect.bisect_right(starts, lo) - 1, 0)
        total = 0
        while i < len(ranges) and ranges[i][0] < hi:
            total += max(0, min(ranges[i][1], hi) - max(ranges[i][0], lo))
            i += 1
        return total

    table = False                                       # inside a .rodata table the C++ only declares
    for r in rows:
        r["cls"] = "sony" if r["name"] in sony else "literal" if is_literal(r, image) else "variable"
        r["state"], r["bytes"] = "missing", r["size"]
        if r["cls"] != "sony" and not r["name"].startswith(("_vt", "jtbl_")):
            n = covered(r["addr"], r["addr"] + r["size"])
            # A literal the C++ defines (a named table), or one inside such a definition, is a variable.
            if n and (r["cls"] == "variable" or n == r["size"] or r["name"] in defined):
                r["cls"], r["state"], r["bytes"] = "variable", "done", n
        # Splat labels the middle of a table too (code reading element [1] first); such a label is no more written out
        # than the table it belongs to.
        own = r["name"].startswith(("_vt", "jtbl_")) or r["sec"] != ".rodata" or r["from_data"] \
            or is_text(image[r["addr"] - DELTA:r["addr"] - DELTA + r["size"]])
        table = r["name"] in undefined or (table and not own)
        if table:
            undefined.add(r["name"])
    # A string that only a table of ours points at, where splat left the pointer a number.
    lonely = {r["addr"]: r for r in rows if r["cls"] == "literal" and not r["funcs"] and not r["from_data"]
              and is_text(image[r["addr"] - DELTA:r["addr"] - DELTA + r["size"]])}
    for r in rows:
        if r["cls"] == "variable" and r["state"] == "done":
            for a in range(r["addr"], r["addr"] + r["size"] - 3, 4):
                target = lonely.get(int.from_bytes(image[a - DELTA:a - DELTA + 4], "little"))
                if target and covered(a, a + 4) == 4:
                    target["from_data"].add(r["name"])
    # A vtable with an entry too many or too few isn't retail's, whether or not the constructors that store it match.
    for r in rows:
        if r["name"].startswith("_vt"):
            raw = image[r["addr"] - DELTA:r["addr"] - DELTA + r["size"]].rstrip(b"\0")
            entries = (len(raw) + 7) // 8 * 8                       # without the closing empty entry and the padding
            if defined.get(r["name"]) not in (entries, entries + 8, r["size"]):
                undefined.add(r["name"])
    # What only aligns the next object isn't data.
    gaps = alignment_gaps(rows, ranges, image)
    for r in rows:
        r["gap"] = gaps.get(r["name"], 0)
        if r["gap"] == r["size"]:
            r["cls"] = r["state"] = "gap"
    # Literals: worked out from their users; a literal reached through other data waits for that data's state.
    copies = file_copies(rows, image)
    literals = [r for r in rows if r["cls"] == "literal" and r["name"] not in undefined]
    rank = {"missing": 0, "stub": 0, "partial": 1, "match": 2, "done": 2}
    changed = True
    while changed:
        changed = False
        for r in literals:
            users = [rank[status.get(f, "stub")] for f in r["funcs"]] + [rank[by_name[s]["state"]] for s in r["from_data"]]
            new = ("missing", "partial", "done")[min(users)] if users else "done" if r["name"] in copies else "missing"
            if new != r["state"]:
                r["state"], changed = new, True
    return rows


def progress(rows):
    """{'done', 'partial', 'total', 'sony', 'gaps', 'variables', 'variables_done', 'literals', 'literals_done'} in bytes, from
    inventory()'s rows."""
    size = lambda **want: sum(r["bytes"] if "state" in want else r["size"] - r["gap"] for r in rows
                              if all(r[k] == v for k, v in want.items()))
    t = {"variables": size(cls="variable"), "variables_done": size(cls="variable", state="done"),
         "literals": size(cls="literal"), "literals_done": size(cls="literal", state="done"),
         "partial": size(cls="literal", state="partial"), "sony": size(cls="sony"),
         "gaps": sum(r["gap"] for r in rows)}
    t["done"] = t["variables_done"] + t["literals_done"]
    t["total"] = t["variables"] + t["literals"]
    return t


def main():
    import matching_report as mr
    by_unit = mr.collect(mr.load_units())[0]
    rows = inventory(by_unit)
    if "--list" in sys.argv:
        for r in rows:
            print(f"{r['addr']:08X} {r['size']:6} {r['sec']:7} {r['cls']:8} {r['state']:7} {r['name']}  "
                  f"{','.join(sorted(r['units'])[:3])}")
    t = progress(rows)
    print(f"data in C++: {t['done']:,} of {t['total']:,} bytes ({100 * t['done'] / t['total']:.2f}%): variables "
          f"{t['variables_done']:,} of {t['variables']:,}, literals {t['literals_done']:,} of {t['literals']:,} "
          f"({t['partial']:,} more in functions that don't match yet); Sony's, left out: {t['sony']:,}; "
          f"alignment, not counted: {t['gaps']:,}")


if __name__ == "__main__":
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    main()
