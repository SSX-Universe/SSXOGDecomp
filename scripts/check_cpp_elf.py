#!/usr/bin/env python3
"""Check that everything moved properly in an ELF of scripts/link_cpp.py (under a minute). It proves nothing about
whether the C++ behaves like the game: only that the link put each pointer on the right thing.

    python3 scripts/check_cpp_elf.py                   out/cpp/SLUS_200.95.elf (every unit from C++)
    python3 scripts/check_cpp_elf.py asm|matching      out/cpp/SLUS_200.95.asm.elf or .matching.elf
    python3 scripts/check_cpp_elf.py NAME [--list N]   out/cpp/NAME.elf; print up to N examples of each finding

It walks the linked bytes and compares them with retail's (out/SLUS_200.95.elf, identical to the disc):
  * every word of the assembly and of splat's data: a changed word must be explained (a relocation, or one of the
    link's patches) and reach the same thing in the new link; an unchanged word must not be a pointer to something
    that moved, unless config/link_cpp_pointers.txt lists it as a number;
  * every name retail has: it stands where that thing is in the new link;
  * every lui/lo16 pair of the assembly, followed along the function's control flow;
  * jal/j targets, $gp accesses, jump tables, vtable slots, constructor lists;
  * alignment, overlaps, the range the start-up code clears, the program header and the entry point.
Exit status 1 when anything is wrong. Findings that are known and accepted are printed as notes.
"""
import bisect
import collections
import json
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check_data import ROOT, address, read_elf, retail_addresses
from link_cpp import (BSS_END, BSS_START, DATA_START, OFFSET_OPS, OUT, RETAIL_GP, SDATA_END, TEXT_START, VUTEXT_OBJ,
                      VUTEXT_START, Image, Mapper, Walk, alignment, compiled_as, input_sections, nm, number_set, raw_pairs,
                      read_pointers, sext)

RETAIL_END = 0x2D8808            # the symbol `end`, 0x2D8807, and 1: past the .DVP sections
STACK_BOTTOM = 0x1FE0000         # crt0's InitMainThread(stack = 0x1FE0000, size = 0x20000)
CTORS, DTORS = 0x277908, 0x277A9C


def looks_like_address(v):
    """A number that could be a pointer into the program, also through an uncached or kernel segment."""
    if v >> 28 in (2, 3, 8, 0xA):
        v &= 0x0FFFFFFF
    return TEXT_START <= v < VUTEXT_START and v % 4 == 0 or VUTEXT_START <= v < RETAIL_END


def reads_as_text(retail, a):
    """The word at a continues printable text: more likely characters than a pointer."""
    before = retail.word(a - 4).to_bytes(4, "little")[1:]
    word = retail.word(a).to_bytes(4, "little")
    return all(32 <= c < 127 for c in before + word[:1]) and all(32 <= c < 127 or not c for c in word)


class Check:
    def __init__(self, stem, show):
        self.show = show
        with open(os.path.join(OUT, stem + ".json")) as f:
            self.info = json.load(f)
        elf = os.path.join(ROOT, self.info["elf"])
        self.image = Image(elf)
        self.retail_image = Image(os.path.join(ROOT, "out", "SLUS_200.95.elf"))
        self.symbols = nm(elf)
        self.retail = retail_addresses()
        self.retail["end"] = 0x2D8807
        self.used = self.info["objects"]
        self.chosen = set(self.info["chosen"])
        self.map_path = os.path.join(ROOT, self.info["map"])
        self.mapper = Mapper(self.map_path, self.used, self.chosen, self.symbols, self.retail)
        self.mapper.names = {a: [n for n in ns if not n.startswith(".L")] for a, ns in self.mapper.names.items()}
        self.sections = input_sections(self.map_path)
        self.objects = {used: read_elf(os.path.join(ROOT, used)) for used in self.used.values()}
        self.retail_sections = input_sections(os.path.join(ROOT, "out", "SLUS_200.95.map"))
        self.cpp_paths = {used for orig, used in self.used.items()
                          if orig.startswith("obj/src/") and orig[8:].rsplit(".", 2)[0] in self.chosen}
        self.numbers = []
        for kind, a, end in read_pointers():
            if kind == "number":
                self.numbers.append((a, end if end else a + 4))
        self.numbers_set = number_set()
        self.listed = {a for kind, a, _ in read_pointers() if kind != "number"}
        self.failures, self.notes = collections.defaultdict(list), collections.defaultdict(list)
        self.count = collections.Counter()
        # functions of the new link
        self.funcs = {}                 # new address -> name
        for start, size, path, sec in self.sections:
            if path not in self.objects or not sec.startswith((".text", ".vutext")) or "vutext.s" in path:
                continue
            secs, syms, _ = self.objects[path]
            self.funcs.setdefault(start, path)
            for name, value, ssize, info, shndx in syms:
                if info & 0xF == 2 and 0 < shndx < len(secs) and secs[shndx]["name"] == sec:
                    self.funcs[start + value] = name
        self.func_starts = sorted(self.funcs)
        self.labels = set(self.funcs)          # and every label of the assembly: jump tables point at these
        for start, size, path, sec in self.sections:
            if path in self.objects and sec == ".text" and "vutext" not in path:
                secs, syms, _ = self.objects[path]
                self.labels.update(start + value for _, value, _, _, shndx in syms
                                   if 0 < shndx < len(secs) and secs[shndx]["name"] == sec)

    def bad(self, kind, text):
        self.failures[kind].append(text)

    def note(self, kind, text):
        self.notes[kind].append(text)

    def is_number(self, a):
        return any(s <= a < e for s, e in self.numbers)

    def function_of(self, a):
        i = bisect.bisect_right(self.func_starts, a) - 1
        return self.func_starts[i] if i >= 0 else None

    def moved_to(self, t):
        """Where retail's address t has to be in the new link: t itself when it is not in the program."""
        v = t & 0x0FFFFFFF if t >> 28 in (2, 3, 8, 0xA) else t
        if not TEXT_START <= v < RETAIL_END:
            return t
        if BSS_END <= v:
            to = self.symbols["__program_end"] + v - BSS_END if v == 0x2D8807 else None
        else:
            to = self.mapper(v)
        return None if to is None else to + (t - v)

    def placed(self):
        """(new address, retail address, size, object path, section) of the sections both links have."""
        retail = {(o, s): (a, n) for a, n, o, s in self.retail_sections}
        back = {used: orig for orig, used in self.used.items()}
        for start, size, path, sec in self.sections:
            key = (back.get(path, path), sec)
            if path in self.objects and path not in self.cpp_paths and key in retail:
                yield start, retail[key][0], retail[key][1], path, sec

    # --- the assembly and splat's data against retail ----------------------------------------------------------
    def words(self):
        self.pairs_raw = raw_pairs(self.retail_image, self.retail_sections,
                                   {orig: self.objects[used] for orig, used in self.used.items()
                                    if used in self.objects and used not in self.cpp_paths}, self.numbers_set)
        self.raw = {a for lui, use, _ in self.pairs_raw for a in (lui, use)}
        gp = self.symbols["_gp"]
        self.dead_labels = set()
        for new, old, size, path, sec in self.placed():
            secs, syms, relocs = self.objects[path]
            index = next(i for i, s in enumerate(secs) if s["name"] == sec)
            rel = relocs.get(index, {})
            text = sec == ".text" and "vutext" not in path
            pairs = self.followed(rel, old, size, syms, index) if text else {}
            for off in range(0, size & ~3, 4):
                a, b = old + off, new + off
                w, v = self.retail_image.word(a), self.image.word(b)
                self.count["words"] += 1
                r = rel.get(off)
                if r:
                    self.count["relocated words"] += 1
                    if r[1] in (5, 6) and pairs.get(off) is None:
                        self.lone(path, a, w, v, r[1], syms[r[0]][0], secs[index]["data"], off)
                    else:
                        self.relocated(path, a, b, w, v, r[1], pairs.get(off), old, new)
                elif text:
                    self.plain_code(a, b, w, v, gp)
                else:
                    self.plain_data(path, sec, a, b, w, v)

    def followed(self, rel, old, size, syms, index):
        """pair(), corrected by the registers: a %lo belongs to the lui that can reach its base register, which need
        not be the nearest one before it."""
        out = self.pair(rel)
        walk = Walk([self.retail_image.word(old + 4 * i) for i in range(size // 4)], old, syms, index)
        partner = {}
        for off, (sym, kind) in sorted(rel.items()):
            if kind != 6:
                continue
            base = (walk.words[off // 4] >> 21) & 31
            if base in (0, 28, 29):
                continue
            luis = sorted(4 * j for j in walk.luis(off // 4, base) if rel.get(4 * j) == (sym, 5))
            if luis:
                out[off] = luis[0]
                for hi in luis:
                    partner.setdefault(hi, off)
        out.update(partner)
        return out

    @staticmethod
    def pair(rel):
        """{offset of a HI16 or LO16: offset of its partner}: the same symbol, as ld pairs them."""
        his, los = collections.defaultdict(list), collections.defaultdict(list)
        for off, (sym, kind) in sorted(rel.items()):
            if kind == 5:
                his[sym].append(off)
            elif kind == 6:
                los[sym].append(off)
        out = {}
        for sym, offs in los.items():
            h = his.get(sym)
            if h:
                for off in offs:                       # the %hi before it, else the first one
                    out[off] = h[max(bisect.bisect_left(h, off) - 1, 0)]
                for off in h:
                    out[off] = offs[min(bisect.bisect_left(offs, off), len(offs) - 1)]
        return out

    def relocated(self, path, a, b, w, v, kind, partner, old, new):
        if kind == 2 and a >= VUTEXT_START:
            if self.is_number(a):                      # splat took a number for a pointer
                if v != w:
                    self.bad("a number that the link changed", f"0x{a:X}: 0x{w:08X} -> 0x{v:08X}")
                self.count["numbers that splat wrote as pointers, left as retail's"] += 1
                return
            if TEXT_START <= w < RETAIL_END and reads_as_text(self.retail_image, a):
                self.bad("a relocated word that reads as the end of a string", f"0x{a:X}: 0x{w:08X}")
        if kind == 4:                                 # j/jal
            t, got = (w & 0x3FFFFFF) << 2, (v & 0x3FFFFFF) << 2
        elif kind == 2:
            t, got = w, v
        elif kind in (5, 6):
            if partner is None:
                return self.bad("a lui or %lo without its partner", f"0x{a:X} in {path}")
            hw, hv = self.retail_image.word(old + partner), self.image.word(new + partner)
            lw, lv = (hw, hv) if kind == 5 else (w, v)
            hw, hv = (w, v) if kind == 5 else (hw, hv)
            t = ((hw & 0xFFFF) << 16) + sext(lw) & 0xFFFFFFFF
            got = ((hv & 0xFFFF) << 16) + sext(lv) & 0xFFFFFFFF
            if (w ^ v) >> 16:
                return self.bad("the link changed an instruction", f"0x{a:X}: {w:08X} -> {v:08X}")
        elif kind == 10:                              # a branch into another symbol
            t, got = a + 4 + 4 * sext(w) & 0xFFFFFFFF, b + 4 + 4 * sext(v) & 0xFFFFFFFF
            if (w ^ v) >> 16:
                return self.bad("the link changed an instruction", f"0x{a:X}: {w:08X} -> {v:08X}")
        elif kind == 7:                               # gp-relative
            t, got = RETAIL_GP + sext(w), self.symbols["_gp"] + sext(v)
        else:
            return self.bad("relocation of a type this script does not know", f"0x{a:X}: type {kind}")
        want = self.moved_to(t)
        if t == RETAIL_GP:
            want = self.symbols["_gp"]
        if want is None and got == 0 and t < VUTEXT_START:
            self.count["dead jump table entries (their function is C++ here)"] += 1
            self.dead_labels.add(a)
        elif want is None:
            self.bad("a pointer to something with no place in the new link", f"0x{a:X} -> 0x{t:X}, new 0x{got:X}")
        elif kind == 2 and a >= VUTEXT_START and want == got and TEXT_START <= t < VUTEXT_START \
                and got not in self.labels:
            self.bad("a data pointer into text where there is no function or label", f"0x{a:X} -> 0x{t:X}")
        elif want != got:
            self.bad("a pointer that reaches the wrong place",
                     f"0x{a:X} -> 0x{t:X}: should be 0x{want:X}, is 0x{got:X} ({path})")
        else:
            self.count["relocated pointers that reach the same thing as retail's" if want != t else
                       "relocated values that did not move (constants)"] += 1

    def lone(self, path, a, w, v, kind, name, data, off):
        """A %hi or %lo whose other half is written with another symbol: judged by its own symbol's address."""
        addend, = struct.unpack_from("<I", data, off)
        base = address(name, self.retail)
        if base is None:
            return self.bad("a lui or %lo without its partner", f"0x{a:X} {name} in {path}")
        t = base + (sext(addend) if kind == 6 else (addend & 0xFFFF) << 16)
        want = self.moved_to(t)
        got, need = v & 0xFFFF, None if want is None else want & 0xFFFF if kind == 6 else (want + 0x8000) >> 16 & 0xFFFF
        if got != need or (w ^ v) >> 16:
            self.bad("a lone %hi or %lo that is wrong", f"0x{a:X} {name}: 0x{got:X}, needs 0x{need or 0:X}")
        else:
            self.count["lone %hi/%lo that agree with their symbol"] += 1

    def plain_code(self, a, b, w, v, gp):
        op = w >> 26
        if op in OFFSET_OPS and (w >> 21) & 31 == 28:
            t = RETAIL_GP + sext(w)
            if (w ^ v) >> 16 or self.moved_to(t) != gp + sext(v):
                self.bad("a $gp access that reaches the wrong place",
                         f"0x{a:X}: retail 0x{t:X}, should be 0x{self.moved_to(t) or 0:X}, is 0x{gp + sext(v):X}")
            else:
                self.count["$gp accesses of the assembly that reach the same thing as retail's"] += 1
            return
        if op in (2, 3):
            self.bad("an unrelocated j/jal", f"0x{a:X}: {w:08X}")
        elif a in self.raw and (w ^ v) >> 16 == 0:
            self.count["unrelocated halves of addresses in the assembly, patched (checked as pairs)"] += 1
        elif op == 0x0F and 0x10 <= w & 0xFFFF <= 0x2D:
            if w != v:
                self.bad("the link changed a lui it should not", f"0x{a:X}: {w:08X} -> {v:08X}")
            elif not self.is_number(a):
                self.bad("an unrelocated lui that could be an address", f"0x{a:X}: lui 0x{w & 0xFFFF:X}")
            else:
                self.count["unrelocated lui reviewed as numbers"] += 1
        elif w != v:
            self.bad("the link changed an instruction", f"0x{a:X}: {w:08X} -> {v:08X}")

    def plain_data(self, path, sec, a, b, w, v):
        if w != v:
            if self.moved_to(w) == v:
                self.count["pointers held as numbers, patched to the same thing"] += 1
            else:
                self.bad("a patched data word that reaches the wrong place",
                         f"0x{a:X}: 0x{w:08X} -> 0x{v:08X}, should be 0x{self.moved_to(w) or 0:X}")
        elif looks_like_address(w) and self.moved_to(w) != w:
            if "vutext" in path:
                self.count["VU program words that look like addresses (code, see DMA tags)"] += 1
                if (self.retail_image.word(a - 4) >> 28) & 7 in (0, 3, 4) and a % 16 == 4:
                    self.note("VU section words that could be the address of a DMA tag", f"0x{a:X}: 0x{w:08X}")
            elif self.is_number(a):
                self.count["data words that look like addresses, reviewed as numbers"] += 1
            else:
                self.bad("a data word that still holds an old address", f"0x{a:X}: 0x{w:08X} ({sec})")

    # --- names --------------------------------------------------------------------------------------------------
    def names(self):
        """Every name retail has and the new link has too stands where that thing is."""
        own = set()                      # names whose storage is the C++'s own
        for path, (secs, syms, _) in self.objects.items():
            if path in self.cpp_paths:
                own.update(n for n, _, _, info, shndx in syms
                           if n and 0 < shndx < len(secs))
        copies = {}
        for unit in self.chosen:
            copies.update(compiled_as(unit))
        for name, new in self.symbols.items():
            old = address(name, self.retail)
            if old is None or name.startswith(".L") or name.startswith(("_vt", "__ti", "__tf", "_GLOBAL_")):
                continue
            if not (TEXT_START <= old < BSS_END or old == 0x2D8807):
                if new != old and name not in own and not name.startswith(("_", "g", "k", "s")):
                    self.bad("a constant that changed", f"{name}: 0x{old:X} -> 0x{new:X}")
                continue
            if new == 0 and name in self.info["unresolved"]:
                continue
            want = self.symbols["_gp"] if old == RETAIL_GP else self.moved_to(old)
            if name in copies and new == self.symbols.get(copies[name]):
                want = new                              # the same code under the other unit's name
            if want == new:
                self.count["names that stand where retail's thing is"] += 1
            elif name in own:
                self.note("names the C++ defines in storage of its own", f"{name} (retail 0x{old:X}, here 0x{new:X})")
            else:
                self.bad("a name that stands at the wrong place", f"{name}: should be 0x{want or 0:X}, is 0x{new:X}")

    # --- lui/lo16 along the control flow ------------------------------------------------------------------------
    def flow(self):
        """For every instruction with a %lo, the lui that can reach its base register must hold the upper half of
        the same address. (The linker makes the pair it was told; this checks the registers really go that way.)"""
        for new, old, size, path, sec in self.placed():
            if sec != ".text" or "vutext" in path:
                continue
            secs, syms, relocs = self.objects[path]
            index = next(i for i, s in enumerate(secs) if s["name"] == sec)
            rel = relocs.get(index, {})
            pairs = self.followed(rel, old, size, syms, index)
            los = {off: pairs.get(off) for off, (_, kind) in rel.items() if kind == 6}
            if not los:
                continue
            walk = Walk([self.retail_image.word(old + 4 * i) for i in range(size // 4)], old, syms, index)
            words = walk.words
            for lo, hi in los.items():
                i = lo // 4
                base = (words[i] >> 21) & 31
                if base in (0, 28, 29) or hi is None:
                    continue
                luis = walk.luis(i, base)
                t = ((words[hi // 4] & 0xFFFF) << 16) + sext(words[i]) & 0xFFFFFFFF
                v = ((self.image.word(new + hi) & 0xFFFF) << 16) + sext(self.image.word(new + lo)) & 0xFFFFFFFF
                self.count["%lo uses followed to their lui"] += 1
                if not luis:
                    self.note("%lo uses whose lui the walk did not find", f"0x{old + lo:X}")
                for j in luis:
                    have = self.image.word(new + 4 * j) & 0xFFFF
                    if words[j] & 0xFFFF != ((t + 0x8000) >> 16) & 0xFFFF:
                        self.note("%lo uses reached by a lui of another address (two paths)",
                                  f"0x{old + lo:X} <- 0x{old + 4 * j:X}")
                    elif have != ((v + 0x8000) >> 16) & 0xFFFF:
                        self.bad("a %lo whose lui holds another upper half than it needs",
                                 f"0x{old + lo:X} <- lui at 0x{old + 4 * j:X}: 0x{have:X}, needs 0x{(v + 0x8000) >> 16:X}")

    def raw_check(self):
        """Every address built from a half that has no relocation is, after patching, the same thing as retail's."""
        for lui, use, t in self.pairs_raw:
            a, b = self.mapper(lui), self.mapper(use)
            v = ((self.image.word(a) & 0xFFFF) << 16) + sext(self.image.word(b)) & 0xFFFFFFFF
            if self.moved_to(t) != v:
                self.bad("an address with an unrelocated half that reaches the wrong place",
                         f"0x{lui:X}/0x{use:X} -> 0x{t:X}: 0x{v:X}, should be 0x{self.moved_to(t) or 0:X}")
            else:
                self.count["addresses with an unrelocated half that reach the same thing as retail's"] += 1

    # --- the whole program ---------------------------------------------------------------------------------------
    def code(self):
        gp = self.symbols["_gp"]
        low, high = self.symbols["main_LIT4_START"], self.symbols["__program_end"]
        for start, size, path, sec in self.sections:
            if path not in self.objects or not sec.startswith(".text") or "vutext" in path:
                continue
            secs = self.objects[path][0]
            for off in range(0, size & ~3, 4):
                b = start + off
                w = self.image.word(b)
                op = w >> 26
                if op in (2, 3):
                    t = (b & 0xF0000000) | (w & 0x3FFFFFF) << 2
                    own = self.function_of(b)
                    if t in self.funcs:
                        self.count["jal/j to the start of a function"] += 1
                    elif op == 2 and self.function_of(t) == own:
                        self.count["j inside its own function"] += 1
                    elif t == 0:
                        self.note("calls to 0 (an unresolved name)", f"0x{b:X} in {self.funcs.get(own)}")
                    elif path not in self.cpp_paths:
                        self.note("j/jal of the assembly into the middle of a function, as in retail", f"0x{b:X}")
                    else:
                        self.bad("a j/jal that does not reach a function", f"0x{b:X} -> 0x{t:X} ({path})")
                elif op in OFFSET_OPS and (w >> 21) & 31 == 28:
                    t = gp + sext(w)
                    if low <= t < high:
                        self.count["$gp accesses in range of the data"] += 1
                    else:
                        self.bad("a $gp access outside the data", f"0x{b:X} -> 0x{t:X}")

    def stubs(self):
        """A name the link set to 0 may only be one that data refers to (slots of virtual tables no code uses)."""
        with open(os.path.join(ROOT, "config", "link_cpp_syms.txt")) as f:
            scripted = set(re.findall(r"^\s*([\w$.]+)\s*=", f.read(), re.M))
        # a vector unit program's first entry is at 0 of its micro memory: an absolute symbol that is really defined
        for path, (_, syms, _) in self.objects.items():
            if "vutext" in path:
                scripted |= {s[0] for s in syms if s[4] == 0xFFF1}
        for path, (secs, syms, relocs) in self.objects.items():
            for index, rel in relocs.items():
                if secs[index]["name"].startswith(".text"):
                    for i in {i for i, _ in rel.values()}:
                        name, shndx = syms[i][0], syms[i][4]
                        if name and shndx == 0 and name not in scripted and self.symbols.get(name) == 0:
                            self.bad("code that refers to a name the link set to 0", f"{name} ({path})")

    def cpp_numbers(self):
        """The C++ can hold retail's addresses as numbers too (a cast constant in the source): neither moves."""
        for start, size, path, sec in self.sections:
            if path not in self.cpp_paths:
                continue
            secs, syms, relocs = self.objects[path]
            index = next(i for i, s in enumerate(secs) if s["name"] == sec)
            rel = relocs.get(index, {})
            if sec == ".text":
                walk = Walk([self.image.word(start + 4 * i) for i in range(size // 4)], start, syms, index)
                for i, w in enumerate(walk.words):
                    base = (w >> 21) & 31
                    if w >> 26 not in OFFSET_OPS or base in (0, 28, 29) or 4 * i in rel:
                        continue
                    for j in walk.luis(i, base):
                        t = ((walk.words[j] & 0xFFFF) << 16) + sext(w) & 0xFFFFFFFF
                        if 4 * j not in rel and TEXT_START <= t < RETAIL_END:
                            self.bad("an address the C++ holds as a number", f"0x{start + 4 * i:X}: 0x{t:X} ({path})")
                self.count["C++ text sections checked for addresses written as numbers"] += 1
            elif sec in (".data", ".sdata"):
                for off in range(0, size & ~3, 4):
                    w = struct.unpack_from("<I", secs[index]["data"], off)[0]
                    if off not in rel and looks_like_address(w):
                        self.note("words of the C++'s own data that look like addresses (not judged: they "
                                  "were not examined one by one)", f"0x{start + off:X}: 0x{w:08X} ({path})")

    def cpp_tables(self):
        """The C++ objects' own jump tables: every entry inside the one function that uses the table."""
        for start, size, path, sec in self.sections:
            if path not in self.cpp_paths or not sec.startswith(".rodata"):
                continue
            secs, syms, relocs = self.objects[path]
            index = next(i for i, s in enumerate(secs) if s["name"] == sec)
            text = next((i for i, s in enumerate(secs) if s["name"] == ".text"), None)
            text_at = next((a for a, _, p, s in self.sections if p == path and s == ".text"), None)
            run = []
            starts = {value for _, value, _, _, shndx in syms if shndx == index}
            code = secs[text]["data"] if text is not None else b""
            for off, (sym, kind) in relocs.get(text, {}).items():
                if kind == 6 and syms[sym][4] == index:
                    starts.add(syms[sym][1] + sext(struct.unpack_from("<I", code, off)[0]))
            entries = sorted((off, sym) for off, (sym, kind) in relocs.get(index, {}).items()
                             if kind == 2 and syms[sym][4] == text and syms[sym][3] & 0xF == 3)
            for off, _ in entries + [(None, None)]:
                if run and (off != run[-1] + 4 or off in starts):
                    owners = {self.function_of(self.image.word(start + o)) for o in run}
                    targets = [self.image.word(start + o) for o in run]
                    if len(owners) != 1 or any(t % 4 or not text_at <= t < text_at + secs[text]["size"]
                                               for t in targets):
                        self.bad("a jump table that leaves its function", f"0x{start + run[0]:X} ({path})")
                    else:
                        self.count["C++ jump table entries inside one function"] += len(run)
                    run = []
                run.append(off)

    def dead_tables(self):
        """A jump table of splat's data whose function is C++ must not be used by any assembly."""
        dead = {self.mapper(a) for a in self.dead_labels}
        for new, old, size, path, sec in self.placed():
            if sec != ".text" or "vutext" in path:
                continue
            secs, syms, relocs = self.objects[path]
            index = next(i for i, s in enumerate(secs) if s["name"] == sec)
            rel = relocs.get(index, {})
            pairs = self.pair(rel)
            for off, (_, kind) in rel.items():
                if kind == 6 and off in pairs:
                    t = ((self.image.word(new + pairs[off]) & 0xFFFF) << 16) + sext(self.image.word(new + off))
                    if t in dead:
                        self.bad("assembly that uses a dead jump table", f"0x{old + off:X}")

    def vtables(self):
        """g++ 2.9's tables: 8 bytes a slot, {short delta, short index, function}."""
        done = set()
        spots = []                       # (name, new address, size)
        for path, (secs, syms, _) in self.objects.items():
            for name, value, size, info, shndx in syms:
                if path in self.cpp_paths and name.startswith(("_vt$", "_vt.")) and 0 < shndx < len(secs) and name in self.symbols:
                    spots.append((name, size))
        labels = sorted(set(self.retail.values()))
        for name, a in sorted(self.retail.items()):   # splat's tables: every slot that points at code in retail's
            if not name.startswith(("_vt$", "_vt.")) or not SDATA_END > a >= VUTEXT_START:
                continue
            at = self.mapper(a)
            end = labels[bisect.bisect_right(labels, a)]
            for off in range(4, end - a, 8):
                t = self.retail_image.word(a + off)
                if TEXT_START <= t < VUTEXT_START and t % 4 == 0:
                    if self.image.word(at + off) in self.funcs:
                        self.count["vtable slots of splat's data that reach the start of a function"] += 1
                    else:
                        self.bad("a vtable slot that is no function",
                                 f"{name}+0x{off:X}: 0x{self.image.word(at + off):X}")
        for name, size in spots:
            at = self.symbols[name]
            if at in done:
                continue
            done.add(at)
            if not size:                               # splat's, above
                continue
            for off in range(0, size - 7, 8):
                p = self.image.word(at + off + 4)
                if p == 0:
                    self.count["slots of the C++ objects' own vtables that hold 0"] += 1
                elif p in self.funcs:
                    self.count["slots of the C++ objects' own vtables that reach a function"] += 1
                else:
                    self.bad("a vtable slot that is no function", f"{name}+0x{off + 4:X}: 0x{p:X}")
    def constructors(self):
        """__main walks the list at 0x277908 (a count or -1, then pointers up to a 0); exit walks 0x277A9C's."""
        listed = set()
        for what, first in (("constructor", CTORS + 4), ("destructor", DTORS)):
            old, at = first, self.mapper(first)
            n = 0
            while self.retail_image.word(old):
                t, got = self.retail_image.word(old), self.image.word(at)
                if got != self.moved_to(t) or got not in self.funcs and t != 0x1000B8:
                    self.bad(f"a {what} list entry that is wrong", f"0x{old:X}: 0x{t:X} -> 0x{got:X}")
                listed.add(got)
                old, at, n = old + 4, at + 4, n + 1
            if self.image.word(at):
                self.bad(f"the {what} list does not end where retail's does", f"0x{at:X}")
            self.count[f"{what} list entries, in retail's order"] = n
        for start, size, path, sec in self.sections:
            if path not in self.cpp_paths or sec != ".text":
                continue
            secs, syms, _ = self.objects[path]
            for name, value, _, info, shndx in syms:
                if name.startswith(("_GLOBAL_$I$", "_GLOBAL_$D$")) and 0 < shndx < len(secs) \
                        and secs[shndx]["name"] == sec and start + value not in listed:
                    self.bad("a static initialiser of the C++ that no list runs", f"{name} ({path})")
        twice = [n for n, c in collections.Counter(
            n for p, (secs, syms, _) in self.objects.items() for n, v, _, i, s in syms
            if n.startswith("_GLOBAL_$I$") and i >> 4 == 1 and 0 < s < len(secs)).items() if c > 1]
        for n in twice:
            self.bad("a static initialiser defined twice", n)

    def layout(self):
        s = self.symbols
        # alignment of what retail has 16 bytes or more apart: lq/sq, VU and DMA data, cache lines
        for name, new in s.items():
            old = address(name, self.retail)
            if old is None or not VUTEXT_START <= old < BSS_END or name.startswith((".L", "_vt")) or not new:
                continue
            step = 64 if old % 64 == 0 else 16 if old % 16 == 0 else 0
            if step and self.moved_to(old) == new:
                if new % step:
                    self.bad("data that lost its alignment", f"{name}: 0x{old:X} -> 0x{new:X} (was {step}-aligned)")
                else:
                    self.count["16- and 64-byte aligned data names that stayed aligned"] += 1
        spans = []
        for start, size, path, sec in self.sections:
            if path not in self.objects or start < TEXT_START:
                continue
            if path in self.cpp_paths:
                need = alignment(path, sec)
                if start % need:
                    self.bad("a section that lost its alignment", f"{path}({sec}) at 0x{start:X}, needs {need}")
            spans.append((start, start + size, f"{path}({sec})"))
        spans.append((s["__retail_bss"], s["__retail_bss"] + BSS_END - BSS_START, "the retail-shaped .bss"))
        spans.sort()
        for (a, b, x), (c, d, y) in zip(spans, spans[1:]):
            if c < b:
                self.bad("two sections overlap", f"{x} and {y} at 0x{c:X}")
        self.count["sections that do not overlap"] = len(spans)
        for new, old, size, path, sec in self.placed():
            step = 64 if sec == ".text" else 16
            if (new - old) % step:
                self.bad("a section that lost its alignment", f"{path}({sec}) 0x{old:X} -> 0x{new:X}, modulo {step}")
            else:
                self.count["assembly and data sections at retail's alignment"] += 1
        # the program header, the entry point, what the start-up code clears
        image = self.image
        entry, = struct.unpack_from("<I", image.data, 24)
        if entry != s["func_00100008"]:
            self.bad("the entry point", f"0x{entry:X}")
        if len(image.loads) != 1:
            self.bad("program headers", f"{len(image.loads)} PT_LOAD")
        _, off, vaddr, paddr, filesz, memsz, flags, align = image.loads[0]
        end = vaddr + memsz
        if vaddr != TEXT_START or paddr != vaddr or flags != 7 or (off - vaddr) % align:
            self.bad("program headers", f"vaddr 0x{vaddr:X} paddr 0x{paddr:X} flags {flags} align 0x{align:X}")
        clear_from, clear_to = s["gTweenTime"], s["end"]
        if clear_from % 16:
            self.bad(".bss", "the clear loop's start is not 16-aligned")
        if not (clear_from == s["__retail_bss"] and vaddr + filesz <= clear_from + 0x80 and clear_to >= end):
            self.bad(".bss", f"cleared 0x{clear_from:X}-0x{clear_to:X}, file ends 0x{vaddr + filesz:X}, "
                             f"memory ends 0x{end:X}")
        if clear_to >= STACK_BOTTOM:
            self.bad("memory", f"the program ends at 0x{clear_to:X}, in the stack")
        for path, (secs, syms, _) in self.objects.items():
            if path in self.cpp_paths:
                for start, size, p, sec in self.sections:
                    if p == path and sec in (".data", ".sdata", ".lit4", ".rodata") and start >= clear_from:
                        self.bad(".bss", f"initialised data that crt0 would clear: {path}({sec})")
        gp = s["_gp"]
        if gp != s["main_LIT4_START"] + 0x7FF0:
            self.bad("$gp", f"0x{gp:X}")
        shoff, = struct.unpack_from("<I", image.data, 32)
        shentsize, shnum = struct.unpack_from("<HH", image.data, 46)
        for i in range(shnum):
            h = struct.unpack_from("<10I", image.data, shoff + i * shentsize)
            if h[1] == 0x70000006:
                value, = struct.unpack_from("<I", image.data, h[4] + 20)
                if value != gp:
                    self.bad("$gp", f".reginfo says 0x{value:X}, _gp is 0x{gp:X}")
        self.note("memory", f"loads 0x{vaddr:X}, {filesz:,} bytes from the file, {memsz:,} in memory, ends 0x{end:X}; "
                            f"heap starts 0x{clear_to:X} ({clear_to - 0x2D8807:+,} bytes against retail)")

    def run(self):
        self.words()
        self.names()
        self.flow()
        self.raw_check()
        self.code()
        self.cpp_tables()
        self.cpp_numbers()
        self.stubs()
        self.dead_tables()
        self.vtables()
        self.constructors()
        self.layout()
        print(f"{self.info['elf']}: mode {self.info['mode']}{' with padding' if self.info['pad'] else ''}, "
              f"{len(self.chosen)} units from C++")
        for kind, n in self.count.items():
            print(f"  {n:7,}  {kind}")
        for title, found in (("note", self.notes), ("WRONG", self.failures)):
            for kind, lines in found.items():
                print(f"{title}: {kind} ({len(lines)})")
                for line in lines[:self.show if title == "WRONG" or len(lines) > 1 else 1]:
                    print("      " + line)
        total = sum(len(v) for v in self.failures.values())
        print("OK: nothing wrong found" if not total else f"FAILED: {total} findings")
        return 1 if total else 0


def main():
    args = sys.argv[1:]
    show = 8
    if "--list" in args:
        i = args.index("--list")
        show = int(args[i + 1])
        del args[i:i + 2]
    name = args[0] if args else "cpp"
    stem = {"cpp": "SLUS_200.95", "asm": "SLUS_200.95.asm", "matching": "SLUS_200.95.matching"}.get(name, name)
    return Check(stem, show).run()


if __name__ == "__main__":
    sys.exit(main())
