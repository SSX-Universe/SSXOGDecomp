#!/usr/bin/env python3
"""Link an ELF from the C++: every unit's obj/current object in place of its retail assembly, with Sony's assembly
and splat's data as they are. A separate, optional target: it only reads the normal build and writes to out/cpp/.

    python3 scripts/link_cpp.py                    after a build; all units
    python3 scripts/link_cpp.py --units 'snd/*'    only the units matching (repeatable); the rest stay retail asm
    python3 scripts/link_cpp.py --list             also print every retail-address alias and hard-coded address
    python3 scripts/link_cpp.py --stub-missing     set the unresolved names to 0, to see what else is wrong

The result (out/cpp/SLUS_200.95.elf, a map and the linker script beside it) has NOT been run, and code that no
longer matches retail only behaves as well as its C++ does.

How the parts fit:
  * The layout: all code (the unit order of the normal link), then splat's data in retail's arrangement, then the
    C++ objects' small data, then a zeroed block with the layout of retail's .sbss/.bss for the variables no object
    defines, then the C++ objects' other data and .bss. _gp is set from the small data's start.
  * Data that both splat's data and a C++ object define: splat's (retail's bytes) wins; the C++ definition is
    weakened in a copy of the object.
  * Pointers splat's data holds as bytes rather than names are patched in the finished ELF.
  * Names no object defines: config/link_cpp_syms.txt, then a "// compiled as:" copy, then a local symbol of that
    name, then retail's address turned into a place in this link (inside a C++ definition, splat's data, the zeroed
    block, or a function of the assembly). What is left is reported as unresolved.
"""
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
        return []
    with open(path, errors="replace") as f:
        return re.findall(r'INCLUDE_ASM\("[^"]+",\s*([^)\s]+)\s*\);\s*\n\s*// compiled as: (\S+)', f.read())


def quote(name):
    return name if re.match(r"[A-Za-z_][\w.]*$", name) else f'"{name}"'


def main():
    args = sys.argv[1:]
    wanted = [args[i + 1] for i, a in enumerate(args) if a == "--units"]
    listing = "--list" in args
    stub = "--stub-missing" in args
    os.makedirs(os.path.join(OUT, "obj"), exist_ok=True)

    with open(os.path.join(ROOT, "objdiff.json")) as f:
        units = {u["name"]: u["base_path"] for u in json.load(f)["units"] if "base_path" in u}
    chosen = {u for u in units if not wanted or any(fnmatch.fnmatch(u, w) for w in wanted)}
    source_of = {f"obj/src/{u}.cpp.o": u for u in units}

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
    needed -= set(scripted)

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
    same_storage = 0
    for a, _, name in cpp_at:
        if a in label_at and label_at[a] != name:
            aliases[name] = quote(label_at[a])
            same_storage += 1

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
            owner = next(((s, n) for s, size, n in cpp_at if s <= a < s + size), None)
            if name == "D_2D8807":
                aliases[name] = "__program_end + 0x8FB"
            elif owner:
                aliases[name] = f"{quote(owner[1])} + 0x{a - owner[0]:X}"
                how["inside a C++ variable"].append(name)
            else:
                aliases[name] = f"__retail_bss + 0x{a - BSS_START:X}" if a >= BSS_START else f"__retail_bss - 0x{BSS_START - a:X}"
                how["a place in the retail-shaped .bss block"].append(name)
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
            paths[o] = os.path.join("out", "cpp", "obj", o.unit + ".o")
            os.makedirs(os.path.join(ROOT, os.path.dirname(paths[o])), exist_ok=True)
            subprocess.run([CROSS + "objcopy"] + edits[o] + [o.path, paths[o]], cwd=ROOT, check=True)
        else:
            paths[o] = o.path

    cpp_objects = [p for p, s in order if s == ".text" and p in objects and objects[p].unit in chosen]

    def cpp_sections(sections):
        return "".join(f"        {paths[objects[p]]}({sections});\n" for p in cpp_objects)

    data_start = {".data": 0x277900, ".rodata": 0x2A6B00, ".lit4": 0x2C1000, ".sdata": 0x2C3F80}
    asm_data = ""
    for section in (".data", ".rodata", ".lit4", ".sdata"):
        names = "".join(f"        {paths[o]}({section});\n" for o in asm
                        if o.path.startswith("obj/asm/data/") and any(s["name"] == section and s["size"] for s in o.secs))
        asm_data += f"        . = __asm_data - __base + 0x{data_start[section] - VUTEXT_START:X};\n" + names
    for o in asm:                               # units left as assembly have no data of their own
        if o.unit and any(s["name"] in data_start and s["size"] for s in o.secs):
            sys.exit(f"{o.path} has data: not handled")

    vutext = "obj/asm/data/vutext.s.o"     # VU microprograms: a .text section that is part of splat's data
    code = "".join(f"        {paths[objects[p]]}(.text);\n" for p, s in order if s == ".text" and p != vutext)
    body = f"""ENTRY(func_00100008)
SECTIONS
{{
    .main 0x{TEXT_START:X} : SUBALIGN(4)
    {{
        __base = .;
{code}        . = ALIGN(16);
{cpp_sections(".data")}{cpp_sections(".rodata .rodata.*")}        . = ALIGN(128);
        __asm_data = .;
        {paths[objects[vutext]]}(.text);
{asm_data}        . = __asm_data - __base + 0x{SDATA_END - VUTEXT_START:X};
        . = ALIGN(8);
        main_LIT4_START = __asm_data + 0x{data_start[".lit4"] - VUTEXT_START:X};
{cpp_sections(".lit4")}        . = ALIGN(8);
{cpp_sections(".sdata .sbss .scommon")}        . = ALIGN(128);
        __retail_bss = .;          /* zeroed by crt0, with everything after it */
        . += 0x{BSS_END - BSS_START:X};
        . = ALIGN(16);
{cpp_sections(".bss COMMON")}        . = ALIGN(16);
        main_BSS_END = .;
        __program_end = .;
    }}
"""
    body += """    /DISCARD/ : { *(.pdr) *(.reginfo) *(.mdebug*) *(.comment) *(.gnu.attributes) *(.MIPS.abiflags) }
}
"""
    body += "".join(f"{quote(n)} = {e.strip()};\n" for n, e in scripted.items())
    body += "".join(f"{quote(n)} = {e};\n" for n, e in sorted(aliases.items()))
    ld_path = os.path.join(OUT, "link.ld")
    with open(ld_path, "w") as f:
        f.write(body)

    elf = os.path.join("out", "cpp", "SLUS_200.95.elf")
    if os.path.exists(os.path.join(ROOT, elf)):
        os.remove(os.path.join(ROOT, elf))
    run = subprocess.run([CROSS + "ld", "-EL", "-T", ld_path, "-Map", "out/cpp/SLUS_200.95.map", "-o", elf],
                         cwd=ROOT, capture_output=True, text=True)

    # --- report -------------------------------------------------------------------------------------------------
    print(f"{len(chosen)} of {len(units)} units from C++; {weakened_data} data definitions left to splat's data, "
          f"{same_storage} more under another name; {renamed_inits} static initialisers renamed")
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
    words, pairs = hard_coded(objects, chosen)
    if ok:
        patched, words = patch_pointers(elf, words, text_names, retail, data_start)
        print(f"{patched[0]} code and {patched[1]} data pointers that splat's data holds as bytes or numbers, not names, "
              "patched in the ELF")
    print(f"hard-coded and left as it is: {len(words)} data words that look like addresses, "
          f"{len(pairs)} unrelocated lui/j/jal in the assembly")
    if listing:
        for path, name, off, v in words:
            print(f"    {path} {name}+0x{off:X}: 0x{v:08X}")
        for path, off, v in pairs:
            print(f"    {path} .text+0x{off:X}: 0x{v:X}")
    return 0 if ok else 1


def patch_pointers(elf, words, text_names, retail, data_start):
    """Splat writes some vtable slots, member function pointers and string pointers as .short or .byte, so they have no
    relocation. A data word of its data that is exactly the start of a function, a data label or a string is rewritten
    with that place's address in this link. Returns ((code, data) patched, the words left alone)."""
    path = os.path.join(ROOT, elf)
    out = subprocess.run([CROSS + "nm", path], capture_output=True, text=True, check=True).stdout.splitlines()
    new = {p[2]: int(p[0], 16) for p in (line.split() for line in out) if len(p) == 3}
    with open(path, "rb") as f:
        image = bytearray(f.read())
    with open(os.path.join(ROOT, "disc", "SLUS_200.95"), "rb") as f:
        disc = f.read()
    shoff, = struct.unpack_from("<I", image, 32)
    shentsize, shnum = struct.unpack_from("<HH", image, 46)
    heads = [struct.unpack_from("<10I", image, shoff + i * shentsize) for i in range(shnum)]
    vaddr, offset = next((h[3], h[4]) for h in heads if h[3] == TEXT_START)
    labels = set(retail.values())

    def moved(v):
        if v < VUTEXT_START:
            names = [n for n in text_names.get(v, []) if n in new]
            return new[names[0]] if names else None
        start = v - 0xFF000
        is_string = v < SDATA_END and disc[start - 1] == 0 and all(32 <= c < 127 for c in disc[start:start + 4])
        if v not in labels and not is_string:
            return None
        if v < SDATA_END:
            return new["__asm_data"] + v - VUTEXT_START
        return new["__retail_bss"] + v - BSS_START if v >= BSS_START else None

    code = data = 0
    left = []
    for obj, section, off, v in words:
        to = moved(v)
        if to is None:
            left.append((obj, section, off, v))
            continue
        at = new["__asm_data"] + data_start[section] - VUTEXT_START + off - vaddr + offset
        assert struct.unpack_from("<I", image, at)[0] == v, (obj, section, hex(off))
        struct.pack_into("<I", image, at, to)
        if v < VUTEXT_START:
            code += 1
        else:
            data += 1
    with open(path, "wb") as f:
        f.write(image)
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
                        words.append((o.path, name, off, v))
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
