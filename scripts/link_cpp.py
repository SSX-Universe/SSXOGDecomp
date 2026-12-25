#!/usr/bin/env python3
"""Link an ELF that can be run in place of the game: the C++ (or retail's assembly, or a mix), Sony's assembly and
splat's data. A separate, optional target: it only reads the normal build and writes to out/cpp/ (git-ignored: the
result holds game data). How to build and test each mode: docs/running_the_cpp.md. Check a result with
scripts/check_cpp_elf.py.

    python3 scripts/link_cpp.py --stub-missing           every unit from C++          -> out/cpp/SLUS_200.95.elf
    python3 scripts/link_cpp.py --matching               C++ only for units where every function matches
                                                         -> out/cpp/SLUS_200.95.matching.elf
    python3 scripts/link_cpp.py --asm                    every unit from retail's assembly, with padding between the
                                                         units so every address changes -> out/cpp/SLUS_200.95.asm.elf
    --units 'snd/*' / --exclude 'ai/*'   only / not these units from C++ (repeatable): for bisecting
    --pad / --no-pad                     padding between units (default only with --asm)
    --name X        write out/cpp/X.elf instead     --list     also print every alias, patch and hard-coded word
    --stub-missing  set the unresolved names to 0

The result (the ELF, its map, linker script and a .json describing it) has NOT been run, and code that no longer
matches retail only behaves as well as its C++ does.

How the parts fit:
  * The layout: all code (the unit order of the normal link), then splat's data in retail's arrangement, then the
    C++ objects' small data; after that, not in the file, a zeroed block with the layout of retail's .sbss/.bss and
    then the C++ objects' own .bss. _gp is set from the small data's start. Assembly units keep their address
    modulo 64, C++ sections their own alignment, and splat's data its address modulo 0x1000.
  * A C++ definition of data that retail has (by name or address) is weakened in a copy of the object: splat's bytes,
    or the place in the retail-shaped block, win. So the variables keep retail's order and distances.
  * After the link, in the ELF itself: pointers splat's data holds as bytes are patched; so are the words and lui
    instructions listed in config/link_cpp_pointers.txt, and the $gp offsets of assembly units (which have no
    relocations).
  * Names no object defines: config/link_cpp_syms.txt, then a "// compiled as:" copy, then a local symbol of that
    name, then retail's address turned into a place in this link (inside a C++ definition, splat's data, the zeroed
    block, or a function of the assembly). What is left is reported as unresolved.
"""
import bisect
import collections
import fnmatch
import json
import os
import re
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check_data import ROOT, address, read_elf, retail_addresses

OUT = os.path.join(ROOT, "out", "cpp")
CROSS = "mips-linux-gnu-"
TEXT_START, VUTEXT_START = 0x100000, 0x26A260      # splat's data runs from here to the end of .sdata
SDATA_END, BSS_START, BSS_END = 0x2C5B58, 0x2C5B80, 0x2D7F0C
RETAIL_GP, RETAIL_ENTRY = 0x2C8FF0, 0x100008
DATA_START = {".data": 0x277900, ".rodata": 0x2A6B00, ".lit4": 0x2C1000, ".sdata": 0x2C3F80}
VUTEXT_OBJ = "obj/asm/data/vutext.s.o"      # VU microprograms: a .text section that is part of splat's data
POINTERS = os.path.join(ROOT, "config", "link_cpp_pointers.txt")
# instructions with a base register and a 16-bit offset (addiu, daddiu, loads, stores)
OFFSET_OPS = {0x08, 0x09, 0x18, 0x19, 0x1A, 0x1B, 0x1E, 0x1F, 0x31, 0x35, 0x36, 0x37, 0x39, 0x3D, 0x3E, 0x3F}
OFFSET_OPS |= set(range(0x20, 0x30))
STB_LOCAL, STB_GLOBAL, STB_WEAK = 0, 1, 2
SPECIAL_SECTIONS = range(0xFF00, 0x10000)


class Obj:
    def __init__(self, path, unit=None):
        self.path, self.unit = path, unit
        self.secs, self.syms, self.relocs = read_elf(os.path.join(ROOT, path))
        self.globals, self.locals, self.undefined = {}, {}, set()
        for name, value, size, info, shndx in self.syms:
            if not name or (info & 0xF) in (3, 4):
                continue
            if shndx == 0:
                if info >> 4 != STB_LOCAL:
                    self.undefined.add(name)
                continue
            sec = self.secs[shndx]["name"] if shndx < len(self.secs) else "*"
            (self.locals if info >> 4 == STB_LOCAL else self.globals)[name] = (sec, value, size)
        # only names a relocation uses have to be found
        used = {self.syms[i][0] for rel in self.relocs.values() for i, _ in rel.values()}
        self.undefined &= used


def is_text(sec):
    return sec.startswith((".text", ".vutext"))


def link_order():
    """[(object path, section)] of the normal link."""
    with open(os.path.join(ROOT, "SLUS_200.95.ld")) as f:
        return re.findall(r"^\s*(obj/\S+?\.o)\((\.\w+)\);", f.read(), re.M)


def compiled_as(unit):
    path = os.path.join(ROOT, "src", unit + ".cpp")
    if not os.path.exists(path):
        path = path[:-4] + ".c"
    if not os.path.exists(path):
        return []
    with open(path, errors="replace") as f:
        return re.findall(r'INCLUDE_ASM\("[^"]+",\s*([^)\s]+)\s*\);\s*\n\s*// compiled as: (\S+)', f.read())


def quote(name):
    return name if re.match(r"[A-Za-z_][\w.]*$", name) else f'"{name}"'


def alignment(path, section):
    """sh_addralign of an object's section."""
    with open(os.path.join(ROOT, path), "rb") as f:
        b = f.read()
    shoff, = struct.unpack_from("<I", b, 32)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", b, 46)
    heads = [struct.unpack_from("<10I", b, shoff + i * shentsize) for i in range(shnum)]
    names = heads[shstrndx][4]
    for h in heads:
        if b[names + h[0]:b.index(b"\0", names + h[0])].decode() == section:
            return max(h[8], 1)
    return 1


def input_sections(map_path):
    """[(address, size, object, section)] of the input sections of a GNU ld map."""
    with open(map_path) as f:
        text = f.read()
    text = text[text.index("Linker script and memory map"):]
    found = re.findall(r"^ (\.[\w.]+|COMMON)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) (\S+\.o)$", text, re.M)
    return sorted((int(a, 16), int(n, 16), o, sec) for sec, a, n, o in found if int(n, 16) and int(a, 16))


def nm(elf):
    """{name: address} of an ELF's symbols."""
    out = subprocess.run([CROSS + "nm", elf], capture_output=True, text=True, check=True).stdout.splitlines()
    return {p[2]: int(p[0], 16) for p in (line.split() for line in out) if len(p) == 3}


class Mapper:
    """Where a retail address is in another link: by the input section that holds it when that link has the same one,
    by a function's name when its unit is C++ there, and by the retail-shaped block for .sbss/.bss."""

    def __init__(self, new_map, objects_used, chosen, new_symbols, retail_symbols):
        """objects_used = {object of the normal link: the file this link used for it}; chosen = the C++ units"""
        self.retail = input_sections(os.path.join(ROOT, "out", "SLUS_200.95.map"))
        self.starts = [r[0] for r in self.retail]
        replaced = {f"obj/src/{u}.{ext}.o" for u in chosen for ext in ("cpp", "c")}
        back = {used: original for original, used in objects_used.items() if original not in replaced}
        self.new = {(back.get(o, o), sec): a for a, _, o, sec in input_sections(new_map)}
        self.symbols = new_symbols
        self.names = collections.defaultdict(list)
        for name, a in retail_symbols.items():
            if name in new_symbols:
                self.names[a].append(name)

    def __call__(self, a):
        if a == RETAIL_GP:                      # also an address inside .bss, which nothing stores anything at
            return self.symbols["_gp"]
        if BSS_START <= a < BSS_END:
            return self.symbols["__retail_bss"] + a - BSS_START
        if a == 0x2D8807:
            return self.symbols["__program_end"] + 0x8FB
        i = bisect.bisect_right(self.starts, a) - 1
        if i >= 0:
            start, size, obj, sec = self.retail[i]
            if a < start + size and (obj, sec) in self.new:
                return self.new[(obj, sec)] + a - start
        if VUTEXT_START <= a < SDATA_END:       # the gaps between splat's sections
            return self.symbols["__asm_data"] + a - VUTEXT_START
        for name in self.names.get(a, []):
            return self.symbols[name]
        return None


def matching_units():
    """The units in which every function matches (scripts/check_func.py's rules)."""
    import concurrent.futures
    import check_func
    import matching_report
    units = [u for u in matching_report.load_units() if u.get("base_path")]
    matching_report.build_objects(units)

    def whole(u):
        data = matching_report.diff_unit(u)
        return data is not None and all(r[2] == "match" for r in check_func.judge_unit(data, u))

    with concurrent.futures.ThreadPoolExecutor(2) as pool:
        return {u["name"] for u, ok in zip(units, pool.map(whole, units)) if ok}


CALLER_SAVED = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 31}


def sext(v):
    """The signed low half of a word."""
    return (v & 0xFFFF) - ((v & 0x8000) << 1)


def written(w):
    """The general register an instruction writes, or None."""
    op, rs, rt, rd = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    if op == 0:
        fn = w & 63
        return None if fn in (8, 12, 13, 15, 17, 19, 24 + 100) else rd
    if op == 0x1C:
        return rd
    if op in (1,):
        return 31 if rt & 0x10 else None
    if op == 3:
        return 31
    if 8 <= op <= 15 or op in (0x18, 0x19, 0x1A, 0x1B, 0x1E) or 0x20 <= op <= 0x27 or op == 0x37:
        return rt
    if op in (0x10, 0x11, 0x12) and rs in (0, 1, 2):
        return rt
    return None


def successors(words, i, targets):
    """[(next instruction, registers lost on the way)] with delay slots. targets = jump table destinations."""
    out = []
    if i > 0:
        p = words[i - 1]
        op, rs, rt = p >> 26, (p >> 21) & 31, (p >> 16) & 31
        fn = p & 63
        to = i - 1 + 1 + sext(p)
        cond = op in (4, 5, 6, 7) or op == 1 and rt in (0, 1, 16, 17) or op in (0x10, 0x11, 0x12) and rs == 8
        likely = op in (0x14, 0x15, 0x16, 0x17) or op == 1 and rt in (2, 3, 18, 19) or \
            op in (0x10, 0x11, 0x12) and rs == 8 and rt & 2
        if op == 4 and rs == rt:                       # b
            return [(to, set())]
        if likely:
            return [(to, set())]                       # the delay slot runs only when taken
        if cond:
            return [(to, set()), (i + 1, set())]
        if op == 2:
            return [(None, p & 0x3FFFFFF)]             # j: resolved by the caller
        if op == 3 or op == 0 and fn == 9:
            return [(i + 1, CALLER_SAVED)]
        if op == 0 and fn == 8:
            return [] if rs == 31 else [(t, set()) for t in targets]
    w = words[i]
    op, rt, rs = w >> 26, (w >> 16) & 31, (w >> 21) & 31
    if op in (0x14, 0x15, 0x16, 0x17) or op == 1 and rt in (2, 3, 18, 19) or \
            op in (0x10, 0x11, 0x12) and rs == 8 and rt & 2:
        out.append((i + 2, set()))                     # not taken: the delay slot is skipped
    out.append((i + 1, set()))
    return out


class Walk:
    """The control flow of one input section of assembly, to find which lui can reach a register."""

    def __init__(self, words, start, syms, index):
        self.words, self.start = words, start
        self.starts = sorted({v // 4 for n, v, _, info, shndx in syms if shndx == index and info & 0xF == 2} | {0})
        self.labels = sorted(v // 4 for n, v, _, _, shndx in syms if shndx == index and n.startswith(".L"))
        self.preds, self.done = {}, set()

    def function(self, i):
        k = bisect.bisect_right(self.starts, i) - 1
        first = self.starts[k]
        if first in self.done:
            return
        self.done.add(first)
        last = self.starts[k + 1] if k + 1 < len(self.starts) else len(self.words)
        inside = [t for t in self.labels if first < t < last]
        for j in range(first, last):
            for to, lost in successors(self.words, j, inside):
                if to is None:                       # j
                    to = (((self.start + 4 * j) & 0xF0000000 | lost << 2) - self.start) // 4
                    lost = set()
                if first <= to < last:
                    self.preds.setdefault(to, []).append((j, lost))

    def luis(self, i, reg):
        """The lui instructions whose value can be in reg before instruction i, also through moves, additions and
        stack slots (a register spilled around a call)."""
        self.function(i)
        found, seen, stack = set(), set(), [(i, reg)]          # reg >= 32: the stack slot at offset reg - 32
        while stack:
            i, reg = stack.pop()
            for j, lost in self.preds.get(i, []):
                if reg in lost or (j, reg) in seen:
                    continue
                seen.add((j, reg))
                w = self.words[j]
                op, rs, rt, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 63
                if reg >= 32:
                    if op in (0x1F, 0x2B, 0x3F) and rs == 29 and w & 0xFFFF == reg - 32:       # sq, sw, sd
                        stack.extend([(j, rt)] if rt else [])
                    else:
                        stack.append((j, reg))
                elif written(w) != reg:
                    stack.append((j, reg))
                elif op == 0x0F:
                    found.add(j)
                elif op == 0 and fn in (0x21, 0x2D, 0x25, 0x20, 0x2C):      # addu, daddu, or
                    stack.extend((j, r) for r in (rs, rt) if r)
                elif op in (0x1E, 0x23, 0x37) and rs == 29:                 # lq, lw, ld from the stack
                    stack.append((j, 32 + (w & 0xFFFF)))
        return found


def raw_pairs(retail, retail_sections, objects, numbers):
    """[(lui address, user address, the address they make)], retail's, for every pair of the assembly in which the lui
    or the %lo has no relocation, so that the linker does not move it. objects = {object of the normal link: its
    read_elf}; numbers = addresses of lui that build numbers, not addresses."""
    out = []
    for start, size, obj, sec in retail_sections:
        if sec != ".text" or obj not in objects or "vutext" in obj:
            continue
        secs, syms, relocs = objects[obj]
        index = next(i for i, s in enumerate(secs) if s["name"] == sec)
        rel = relocs.get(index, {})
        walk = Walk([retail.word(start + 4 * i) for i in range(size // 4)], start, syms, index)
        for i, w in enumerate(walk.words):
            base = (w >> 21) & 31
            if w >> 26 not in OFFSET_OPS or base in (0, 28, 29):
                continue
            low = 4 * i in rel
            for j in walk.luis(i, base):
                high = 4 * j in rel
                if low and high or start + 4 * j in numbers:
                    continue
                hi = walk.words[j] & 0xFFFF
                t = (hi << 16) + sext(w) & 0xFFFFFFFF
                if TEXT_START <= t < 0x2D8808:
                    out.append((start + 4 * j, start + 4 * i, t))
    return out


def number_set():
    """Every address of config/link_cpp_pointers.txt's "number" lines."""
    return {a for kind, s, e in read_pointers() if kind == "number" for a in range(s, e or s + 4, 4)}


def patch_raw_pairs(image, pairs, mapper):
    """Writes the new halves of raw_pairs' addresses. Returns how many instructions changed."""
    halves = {}                                  # retail address of an instruction -> its new low 16 bits
    for lui, use, t in pairs:
        to = mapper(t)
        if to is None:
            sys.exit(f"nothing for the address 0x{t:X} built at 0x{lui:X}/0x{use:X}")
        at = mapper(lui)
        high = halves.get(lui, (to + 0x8000) >> 16 & 0xFFFF)
        if high != (to + 0x8000) >> 16 & 0xFFFF:
            sys.exit(f"the lui at 0x{lui:X} would need two values")
        halves[lui] = high
        low = halves.setdefault(use, to & 0xFFFF)
        if low != to & 0xFFFF:
            sys.exit(f"the instruction at 0x{use:X} would need two values")
    changed = 0
    for a, half in halves.items():
        at = mapper(a)
        w = image.word(at)
        if w & 0xFFFF != half:
            image.set(at, w & 0xFFFF0000 | half)
            changed += 1
    return changed


def read_pointers():
    """config/link_cpp_pointers.txt: [("word", address, None)] and [("number", address, end or None)]."""
    out = []
    with open(POINTERS) as f:
        for line in f:
            p = line.split("#")[0].split()
            if p and p[0] in ("word", "number"):
                out.append((p[0], int(p[1], 16), int(p[2], 16) if len(p) > 2 else None))
    return out


def main():
    args = sys.argv[1:]
    wanted = [args[i + 1] for i, a in enumerate(args) if a == "--units"]
    excluded = [args[i + 1] for i, a in enumerate(args) if a == "--exclude"]
    mode = "asm" if "--asm" in args else "matching" if "--matching" in args else "cpp"
    pad = "--pad" in args or (mode == "asm" and "--no-pad" not in args)
    stem = "SLUS_200.95" + ("" if mode == "cpp" else "." + mode)
    if "--name" in args:
        stem = args[args.index("--name") + 1]
    listing = "--list" in args
    stub = "--stub-missing" in args
    os.makedirs(OUT, exist_ok=True)

    with open(os.path.join(ROOT, "objdiff.json")) as f:
        units = {u["name"]: u["base_path"] for u in json.load(f)["units"] if "base_path" in u}
    chosen = set() if mode == "asm" else matching_units() if mode == "matching" else set(units)
    chosen = {u for u in chosen if (not wanted or any(fnmatch.fnmatch(u, w) for w in wanted))
              and not any(fnmatch.fnmatch(u, w) for w in excluded)}
    for w in wanted + excluded:
        if not any(fnmatch.fnmatch(u, w) for u in units):
            sys.exit(f"no unit matches {w}")
    source_of = {f"obj/src/{u}.{ext}.o": u for u in units for ext in ("cpp", "c")}

    order = link_order()
    objects = {}
    for path, _ in order:
        if path not in objects and "elf_" not in path:
            unit = source_of.get(path)
            objects[path] = Obj(units[unit] if unit in chosen else path, unit)
    cpp = [o for o in objects.values() if o.unit in chosen]
    asm = [o for o in objects.values() if o.unit not in chosen]
    retail = retail_addresses()
    retail["D_2D8807"] = 0x2D8807

    # --- changes to copies of the C++ objects -----------------------------------------------------------------
    edits = collections.defaultdict(list)       # object -> objcopy arguments
    aliases = {}                                # name -> linker expression
    asm_defined = {n: (o, v) for o in asm for n, v in o.globals.items()}

    def weaken(o, name):
        edits[o].extend(["--weaken-symbol", name])

    copies = {}                                 # retail name of a copy -> compiled symbol
    renamed_inits = 0
    for o in cpp:
        for retail_name, symbol in compiled_as(o.unit):
            if symbol == "_GLOBAL_$I$*":
                found = [n for n in list(o.globals) + list(o.locals) if n.startswith("_GLOBAL_$I$")]
                if len(found) == 1 and found[0] != retail_name:
                    edits[o].extend(["--redefine-sym", f"{found[0]}={retail_name}", "--globalize-symbol", retail_name])
                    o.globals[retail_name] = o.globals.pop(found[0], o.locals.pop(found[0], None))
                    renamed_inits += 1
            else:
                copies[retail_name] = symbol
                if symbol in o.globals:
                    # a second copy of a function another unit has first
                    others = [p for p in cpp if p is not o and symbol in p.globals
                              and symbol not in [s for _, s in compiled_as(p.unit)]]
                    if others:
                        weaken(o, symbol)
    weakened_data = 0
    for o in cpp:
        for name, (sec, _, _) in list(o.globals.items()):
            if name in asm_defined and not is_text(sec):
                weaken(o, name)
                del o.globals[name]
                weakened_data += 1

    # --- names that nothing defines ---------------------------------------------------------------------------
    defined = {n for o in objects.values() for n in o.globals}
    with open(os.path.join(ROOT, "config", "link_cpp_syms.txt")) as f:
        scripted = dict(re.findall(r"^\s*([\w$.]+)\s*=\s*([^;]+);", f.read(), re.M))
    needed = set().union(*(o.undefined for o in objects.values())) - defined
    needed -= set(scripted) | set(aliases)
    with open(POINTERS) as f:                   # "name <name> <address>" lines
        retail = dict(retail, **{n: int(a, 16) for n, a in re.findall(r"^name\s+(\S+)\s+(0x[0-9A-Fa-f]+)", f.read(), re.M)})

    # C++ data by retail address: another name for the same address must be the same storage
    cpp_at = []                                 # (address, size, name)
    for o in cpp:
        for name, (sec, _, size) in o.globals.items():
            a = address(name, retail)
            if a is not None and not is_text(sec) and a >= VUTEXT_START:
                cpp_at.append((a, max(size, 1), name))
    cpp_at.sort()

    # splat's labels win over a C++ definition of another name at the same address
    label_at = {}
    for name, (o, (sec, _, _)) in asm_defined.items():
        if o.path.startswith("obj/asm/data/") and address(name, retail) is not None:
            label_at.setdefault(address(name, retail), name)
    # and so does retail's place of any other data, so that variables keep retail's order and distances
    same_storage, in_block, too_long = 0, 0, []
    addresses = sorted(set(retail.values()))
    for o in cpp:
        for name, (sec, _, size) in list(o.globals.items()):
            a = address(name, retail)
            if a is None or is_text(sec) or not VUTEXT_START <= a < BSS_END or name.startswith(("_vt", "__ti")):
                continue
            if a in label_at and label_at[a] != name:
                aliases[name] = quote(label_at[a])
                same_storage += 1
            elif a >= BSS_START:
                aliases[name] = f"__retail_bss + 0x{a - BSS_START:X}"
                in_block += 1
                after = bisect.bisect_right(addresses, a)
                if after < len(addresses) and a + size > addresses[after]:
                    too_long.append(f"{name} ({size} bytes, the next retail name is {addresses[after] - a} on)")
            elif a < SDATA_END:
                aliases[name] = f"__asm_data + 0x{a - VUTEXT_START:X}"
                same_storage += 1
            else:
                continue
            weaken(o, name)

    text_names = collections.defaultdict(list)  # retail address -> names the objects define there
    asm_text = []                               # (retail address, name) of the assembly's functions
    for o in objects.values():
        for name, (sec, _, _) in o.globals.items():
            a = address(name, retail)
            if a is not None and is_text(sec) and name not in ("gcc2_compiled.", "__gnu_compiled_cplusplus"):
                text_names[a].append(name)
                if o.unit not in chosen:
                    asm_text.append((a, name))
    asm_text.sort()

    from_code = set()                           # names some code (not only data) refers to
    for o in objects.values():
        for index, rel in o.relocs.items():
            if is_text(o.secs[index]["name"]):
                from_code.update(o.syms[i][0] for i, _ in rel.values())
    unresolved, how = [], collections.defaultdict(list)
    for name in sorted(needed):
        if name.startswith(".L") and name not in from_code:
            # splat's jump table of a function that is C++ here: the C++ has its own table
            aliases[name] = "0"
            how["dead: a label in a jump table of a replaced function"].append(name)
            continue
        if name in copies and copies[name] in defined:
            aliases[name] = quote(copies[name])
            how["a unit's copy of another function"].append(name)
            continue
        holders = [o for o in cpp if name in o.locals]
        if len(holders) == 1:
            edits[holders[0]].extend(["--globalize-symbol", name])
            how["a local symbol made global"].append(name)
            continue
        a = retail.get(name)
        if a is None:
            a = address(name, retail)
        if a is None:
            unresolved.append(name)
        elif a == RETAIL_GP:
            aliases[name] = "_gp"
            how["$gp's value"].append(name)
        elif TEXT_START <= a < VUTEXT_START:
            if text_names.get(a):
                aliases[name] = quote(text_names[a][0])
                how["another name of a function"].append(name)
            elif name.startswith("func_"):   # a function nothing defines: the middle of another one is not it
                unresolved.append(name)
            else:
                before = [(s, n) for s, n in asm_text if s <= a]
                # only inside the assembly: a C++ function's inside is not retail's
                if before and not any(before[-1][0] < s <= a for s in text_names):
                    aliases[name] = f"{quote(before[-1][1])} + 0x{a - before[-1][0]:X}"
                    how["inside a function of the assembly"].append(name)
                else:
                    unresolved.append(name)
        elif VUTEXT_START <= a < SDATA_END:
            aliases[name] = f"__asm_data + 0x{a - VUTEXT_START:X}"
            how["a place in splat's data"].append(name)
        elif SDATA_END <= a < BSS_END or name == "D_2D8807":
            if name == "D_2D8807":
                aliases[name] = "__program_end + 0x8FB"
            elif a >= BSS_START:
                aliases[name] = f"__retail_bss + 0x{a - BSS_START:X}"
                how["a place in the retail-shaped .bss block"].append(name)
            else:
                unresolved.append(name)
        else:
            aliases[name] = f"0x{a:X}"
            how["a constant outside the program"].append(name)

    if stub:
        for name in unresolved:
            aliases[name] = "0"

    # --- the objects and the linker script ----------------------------------------------------------------------
    paths = {}
    for o in objects.values():
        if o in edits and edits[o]:
            paths[o] = os.path.join("out", "cpp", "obj." + stem, o.unit + ".o")
            os.makedirs(os.path.join(ROOT, os.path.dirname(paths[o])), exist_ok=True)
            subprocess.run([CROSS + "objcopy"] + edits[o] + [o.path, paths[o]], cwd=ROOT, check=True)
        else:
            paths[o] = o.path

    cpp_objects = [p for p, s in order if s == ".text" and p in objects and objects[p].unit in chosen]
    retail_start = {(obj, sec): a for a, _, obj, sec in
                    input_sections(os.path.join(ROOT, "out", "SLUS_200.95.map"))}

    def place(path, section):
        """An input section at its own alignment (the output's SUBALIGN(4) would ignore it)."""
        return f"        . = ALIGN({alignment(path, section)});\n        {path}({section});\n"

    def cpp_sections(*sections):
        out = ""
        for section in sections:
            for p in cpp_objects:
                o = objects[p]
                if any(s["name"] == section and s["size"] for s in o.secs):
                    out += place(paths[o], section)
        return out

    code, units_placed = "", 0
    for p, s in order:
        if s != ".text" or p == VUTEXT_OBJ:
            continue
        if pad:                                 # 0x100 to 0x1000 bytes, the same every time
            code += f"        . += 0x{0x100 + 0x40 * (units_placed * 23 % 61):X};\n"
        units_placed += 1
        o = objects[p]
        if o.unit in chosen:
            code += place(paths[o], ".text")
        else:                                   # assembly keeps its address modulo 64 (.align in the middle of it)
            code += f"        . = ALIGN(64); . += 0x{retail_start.get((p, '.text'), 0) % 64:X};\n"
            code += f"        {paths[o]}(.text);\n"

    asm_data = ""
    for section in (".data", ".rodata", ".lit4", ".sdata"):
        names = "".join(f"        {paths[o]}({section});\n" for o in asm
                        if o.path.startswith("obj/asm/data/") and any(s["name"] == section and s["size"] for s in o.secs))
        asm_data += f"        . = __asm_data - __base + 0x{DATA_START[section] - VUTEXT_START:X};\n" + names
    for o in asm:                               # units left as assembly have no data of their own
        if o.unit and any(s["name"] in DATA_START and s["size"] for s in o.secs):
            sys.exit(f"{o.path} has data: not handled")

    body = f"""ENTRY(func_00100008)
PHDRS
{{
    load PT_LOAD FLAGS(7);
}}
SECTIONS
{{
    .main 0x{TEXT_START:X} : SUBALIGN(4)
    {{
        __base = .;
{code}        . = ALIGN(16);
{cpp_sections(".data", ".rodata")}        . = ALIGN(0x1000);
        . += 0x{VUTEXT_START % 0x1000:X};
        __asm_data = .;
        {paths[objects[VUTEXT_OBJ]]}(.text);
{asm_data}        . = __asm_data - __base + 0x{SDATA_END - VUTEXT_START:X};
        . = ALIGN(8);
        main_LIT4_START = __asm_data + 0x{DATA_START[".lit4"] - VUTEXT_START:X};
{cpp_sections(".lit4")}        . = ALIGN(8);
{cpp_sections(".sdata", ".sbss", ".scommon")}        . = ALIGN(128);
    }} :load
    .bss . (NOLOAD) : SUBALIGN(4)
    {{
        __retail_bss = .;          /* zeroed by crt0 up to D_2D8807 */
        . += 0x{BSS_END - BSS_START:X};
        . = ALIGN(64);
{cpp_sections(".bss")}        *(COMMON);
        . = ALIGN(64);
        main_BSS_END = .;
        __program_end = .;
    }} :load
    .reginfo 0 (INFO) : {{ KEEP(*(.reginfo)) }} :NONE
    /DISCARD/ : {{ *(.pdr) *(.mdebug*) *(.comment) *(.gnu.attributes) *(.MIPS.abiflags) }}
}}
"""
    body += "".join(f"{quote(n)} = {e.strip()};\n" for n, e in scripted.items())
    body += "".join(f"{quote(n)} = {e};\n" for n, e in sorted(aliases.items()))
    ld_path = os.path.join(OUT, stem + ".ld")
    with open(ld_path, "w") as f:
        f.write(body)

    elf = os.path.join("out", "cpp", stem + ".elf")
    map_path = os.path.join("out", "cpp", stem + ".map")
    if os.path.exists(os.path.join(ROOT, elf)):
        os.remove(os.path.join(ROOT, elf))
    run = subprocess.run([CROSS + "ld", "-EL", "-z", "max-page-size=0x1000", "-T", ld_path, "-Map", map_path,
                          "-o", elf], cwd=ROOT, capture_output=True, text=True)

    # --- report -------------------------------------------------------------------------------------------------
    print(f"mode {mode}{' with padding' if pad else ''}: {len(chosen)} of {len(units)} units from C++; "
          f"{weakened_data} data definitions left to splat's data, {same_storage} more under another name, "
          f"{in_block} variables put in the retail-shaped .bss; {renamed_inits} static initialisers renamed")
    for line in too_long:
        print("  WARNING: longer than retail's variable: " + line)
    for kind, names in sorted(how.items()):
        print(f"  {len(names)} names resolved as {kind}")
        if listing:
            print("      " + " ".join(f"{n}={aliases.get(n, '')}" for n in names))
    if unresolved:
        print(f"{len(unresolved)} names unresolved{' and set to 0' if stub else ''}: " + " ".join(unresolved))
    errors = run.stderr.strip().splitlines()
    for line in errors[:40]:
        print("ld: " + line)
    if len(errors) > 40:
        print(f"ld: ... {len(errors) - 40} more lines")
    ok = run.returncode == 0 and os.path.exists(os.path.join(ROOT, elf))
    print(f"linked: {elf}" if ok else "NOT linked")
    if not ok:
        return 1
    words, pairs = hard_coded(objects, chosen)
    used = {p: paths[o] for p, o in objects.items()}
    symbols = nm(os.path.join(ROOT, elf))
    mapper = Mapper(os.path.join(ROOT, map_path), used, chosen, symbols, retail)
    patched, words = patch_pointers(elf, words, text_names, symbols, mapper)
    print(f"{patched[0]} code and {patched[1]} data pointers that splat's data holds as bytes or numbers, not names, "
          "patched in the ELF")
    listed, gp, halves, restored = patch_listed(elf, objects, chosen, symbols, mapper)
    print(f"{listed} words of config/link_cpp_pointers.txt, {gp} $gp offsets and {halves} unrelocated halves of "
          f"addresses of the assembly patched; {restored} numbers that splat wrote as pointers put back")
    if listing:
        for path, name, off, v, _ in words:
            print(f"    {path} {name}+0x{off:X}: 0x{v:08X}")
        for path, off, v in pairs:
            print(f"    {path} .text+0x{off:X}: 0x{v:X}")
    with open(os.path.join(OUT, stem + ".json"), "w") as f:
        json.dump({"mode": mode, "pad": pad, "elf": elf, "map": map_path, "chosen": sorted(chosen),
                   "objects": used, "unresolved": unresolved}, f)
    size = symbols["__program_end"] - TEXT_START
    print(f"memory: 0x{TEXT_START:X} to 0x{symbols['__program_end']:X} ({size:,} bytes; retail ends at 0x{BSS_END:X}), "
          f"entry 0x{symbols['func_00100008']:X}, $gp 0x{symbols['_gp']:X}")
    return 0


class Image:
    """A linked ELF's loadable bytes, by address."""

    def __init__(self, path):
        self.path = path
        with open(path, "rb") as f:
            self.data = bytearray(f.read())
        phoff, = struct.unpack_from("<I", self.data, 28)
        entsize, num = struct.unpack_from("<HH", self.data, 42)
        self.loads = [h for h in (struct.unpack_from("<8I", self.data, phoff + i * entsize) for i in range(num))
                      if h[0] == 1]

    def offset(self, a):
        for _, off, vaddr, _, filesz, _, _, _ in self.loads:
            if vaddr <= a < vaddr + filesz:
                return off + a - vaddr
        raise ValueError(f"0x{a:X} is not in the file")

    def word(self, a):
        return struct.unpack_from("<I", self.data, self.offset(a))[0]

    def set(self, a, v):
        struct.pack_into("<I", self.data, self.offset(a), v & 0xFFFFFFFF)

    def save(self):
        with open(self.path, "wb") as f:
            f.write(self.data)


def patch_listed(elf, objects, chosen, symbols, mapper):
    """The pointers of config/link_cpp_pointers.txt, and the $gp offsets of the units that stay assembly (splat
    writes those as numbers). Returns how many of each were written."""
    image = Image(os.path.join(ROOT, elf))
    retail = Image(os.path.join(ROOT, "out", "SLUS_200.95.elf"))
    listed = 0
    for kind, a, _ in read_pointers():
        if kind != "word":
            continue
        at = mapper(a)
        if at is None:
            sys.exit(f"config/link_cpp_pointers.txt: 0x{a:X} is in a function that is C++ here")
        to = mapper(retail.word(a))
        if to is None:
            sys.exit(f"config/link_cpp_pointers.txt: nothing for the pointer at 0x{a:X}")
        image.set(at, to)
        listed += 1
    # a number splat took for a pointer has a relocation: the linker moved it, so retail's value goes back
    restored = 0
    for a in sorted(number_set()):
        if VUTEXT_START <= a < SDATA_END and image.word(mapper(a)) != retail.word(a):
            image.set(mapper(a), retail.word(a))
            restored += 1
    gp = 0
    retail_sections = input_sections(os.path.join(ROOT, "out", "SLUS_200.95.map"))
    for start, size, obj, sec in retail_sections:
        o = objects.get(obj)
        if o is None or o.unit in chosen or sec != ".text" or "vutext" in obj:
            continue
        relocated = set()
        for index, rel in o.relocs.items():
            if o.secs[index]["name"] == ".text":
                relocated.update(rel)
        for off in range(0, size, 4):
            w = retail.word(start + off)
            if w >> 26 in OFFSET_OPS and (w >> 21) & 31 == 28 and off not in relocated:
                imm = (w & 0xFFFF) - ((w & 0x8000) << 1)
                to = mapper(RETAIL_GP + imm)
                if to is None or not -0x8000 <= to - symbols["_gp"] < 0x8000:
                    sys.exit(f"{obj} +0x{off:X}: $gp{imm:+#x} cannot be reached in this link")
                if to - symbols["_gp"] != imm:
                    image.set(mapper(start + off), (w & 0xFFFF0000) | ((to - symbols["_gp"]) & 0xFFFF))
                    gp += 1
    asm_objects = {path: (o.secs, o.syms, o.relocs) for path, o in objects.items() if o.unit not in chosen}
    halves = patch_raw_pairs(image, raw_pairs(retail, retail_sections, asm_objects, number_set()), mapper)
    image.save()
    return listed, gp, halves, restored


def patch_pointers(elf, words, text_names, symbols, mapper):
    """Splat writes some vtable slots, member function pointers and string pointers as .short or .byte, so they have no
    relocation. A data word of its data that is exactly the start of a function, a data label or a string is rewritten
    with that place's address in this link. Returns ((code, data) patched, the words left alone)."""
    image = Image(os.path.join(ROOT, elf))
    with open(os.path.join(ROOT, "disc", "SLUS_200.95"), "rb") as f:
        disc = f.read()
    labels = set(retail_addresses().values())

    def moved(v):
        if v < VUTEXT_START:
            names = [n for n in text_names.get(v, []) if n in symbols]
            return symbols[names[0]] if names else None
        start = v - 0xFF000
        is_string = v < SDATA_END and disc[start - 1] == 0 and all(32 <= c < 127 for c in disc[start:start + 4])
        if v not in labels and not is_string:
            return None
        return mapper(v)

    code = data = 0
    left = []
    for obj, section, off, v, retail_at in words:
        to = moved(v)
        if to is None:
            left.append((obj, section, off, v, retail_at))
            continue
        at = mapper(retail_at)
        assert image.word(at) == v, (obj, section, hex(off))
        image.set(at, to)
        if v < VUTEXT_START:
            code += 1
        else:
            data += 1
    image.save()
    return (code, data), left


def hard_coded(objects, chosen):
    """Addresses of the program that are numbers, not symbols, in what stays assembly and data: they would still
    point at retail's places."""
    def in_program(v):
        return TEXT_START <= v < BSS_END

    words, pairs = [], []
    for o in objects.values():
        if o.unit in chosen:
            continue
        for index, sec in enumerate(o.secs):
            name, raw = sec["name"], sec["data"]
            rel = o.relocs.get(index, {})
            if name in (".data", ".rodata", ".sdata") and o.path.startswith("obj/asm/data/"):
                for off in range(0, len(raw) - 3, 4):
                    v, = struct.unpack_from("<I", raw, off)
                    if off not in rel and (TEXT_START <= v < VUTEXT_START and v % 4 == 0 or VUTEXT_START <= v < BSS_END):
                        words.append((o.path, name, off, v, DATA_START[name] + off))
            elif name == ".text" and "vutext" not in o.path:
                for off in range(0, len(raw) - 3, 4):
                    w, = struct.unpack_from("<I", raw, off)
                    if w >> 26 == 0x0F and off not in rel and 0x10 <= w & 0xFFFF <= 0x2D:
                        pairs.append((o.path, off, w & 0xFFFF))
                    elif w >> 26 in (2, 3) and off not in rel:
                        pairs.append((o.path, off, (w & 0x3FFFFFF) << 2))
    return words, pairs


if __name__ == "__main__":
    sys.exit(main())
