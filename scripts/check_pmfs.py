"""Member-function-pointer constants: compare what retail's pmf points to with what the C++'s points to.

GCC 2.95 stores a pointer to member function as 8 bytes {short delta; short index; pfn or short delta2}:
index -1 means a non-virtual function whose address is the second word, index > 0 a virtual one whose vtable
slot is the index. check_func counts `ldr a2, %lo(D_004A37D8)` against `ldr a2, %lo([.sdata]+0x20)` as a data
rename, so a pmf naming the wrong function still looked like a MATCH (#4270).
"""
import os, re, struct

import match_rules

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FILE_DELTA = 0x00100000 - 0x1000
TEXT_LO, TEXT_HI = 0x00100000, 0x00440000
RETAIL_SYM = re.compile(r"%lo\((D_[0-9A-Fa-f]{8})\)")
OWN_SECTION = re.compile(r"%lo\(\[(\.[a-z0-9.]+)\]([+-]0x[0-9a-fA-F]+)?\)")

_names = None


def retail_names():
    """address -> set of names from config/symbol_addrs.txt."""
    global _names
    if _names is None:
        _names = {}
        for line in open(os.path.join(ROOT, "config", "symbol_addrs.txt"), encoding="utf-8", errors="replace"):
            m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)", line)
            if m:
                _names.setdefault(int(m.group(2), 16), set()).add(m.group(1))
    return _names


class Obj:
    """The sections, symbols and REL relocations of a little-endian ELF32 object."""

    def __init__(self, path):
        d = open(path, "rb").read()
        shoff, = struct.unpack_from("<I", d, 0x20)
        shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
        hdrs = [struct.unpack_from("<IIIIIIIIII", d, shoff + i * shentsize) for i in range(shnum)]
        strtab = hdrs[shstrndx]
        shnames = d[strtab[4]:strtab[4] + strtab[5]]
        name = lambda off: shnames[off:shnames.index(b"\0", off)].decode()
        self.secnames = [name(h[0]) for h in hdrs]
        self.data = {self.secnames[i]: (b"" if h[1] == 8 else d[h[4]:h[4] + h[5]]) for i, h in enumerate(hdrs)}
        self.syms = []
        for h in hdrs:
            if h[1] == 2:                                    # SHT_SYMTAB
                strs = hdrs[h[6]]
                sd = d[strs[4]:strs[4] + strs[5]]
                for off in range(h[4], h[4] + h[5], 16):
                    st_name, value, size, info, other, shndx = struct.unpack_from("<IIIBBH", d, off)
                    n = sd[st_name:sd.index(b"\0", st_name)].decode()
                    if info & 0xF == 3 and shndx < len(self.secnames):  # STT_SECTION
                        n = self.secnames[shndx]
                    self.syms.append((n, value, info & 0xF, shndx))
        self.rels = {}                                       # section name -> {offset: symbol index}
        for i, h in enumerate(hdrs):
            if h[1] == 9:                                    # SHT_REL
                target = self.secnames[h[7]]
                table = self.rels.setdefault(target, {})
                for off in range(h[4], h[4] + h[5], 8):
                    r_off, info = struct.unpack_from("<II", d, off)
                    table[r_off] = info >> 8

    def function_at(self, section, value):
        for n, v, typ, shndx in self.syms:
            if typ == 2 and shndx < len(self.secnames) and self.secnames[shndx] == section and v == value:
                return n
        return f"{section}+0x{value:X}"


def wrong_pmfs(left, right, obj, retail):
    """The pmf constants of one function whose target differs from retail, as messages."""
    problems, seen = [], set()
    names = retail_names()
    for (a, _), (b, _) in zip(match_rules.rows(left), match_rules.rows(right)):
        ma, mb = RETAIL_SYM.search(a), OWN_SECTION.search(b)
        if not ma or not mb or match_rules._strip_syms(a) != match_rules._strip_syms(b):
            continue
        addr = int(ma.group(1)[2:], 16)
        off = addr - FILE_DELTA
        if addr in seen or off < 0 or off + 8 > len(retail):
            continue
        r_delta, r_index, r_word = struct.unpack_from("<hhI", retail, off)
        nonvirtual = r_index == -1 and TEXT_LO <= r_word < TEXT_HI and r_word % 4 == 0
        virtual = 0 < r_index < 0x400 and r_word < 0x10000
        # A this-adjustment is a small offset; a short string such as "hud" read as a pmf has a large one
        # (0x7568) and looked like virtual slot 100.
        if (not nonvirtual and not virtual) or not -0x1000 <= r_delta <= 0x1000:
            continue                                         # not a pmf
        sec, add = mb.group(1), int(mb.group(2) or "0", 16)
        mine = obj.data.get(sec, b"")
        if add < 0 or add + 8 > len(mine):
            continue
        o_delta, o_index, o_word = struct.unpack_from("<hhI", mine, add)
        seen.add(addr)
        if virtual:
            if (o_index, o_word & 0xFFFF) != (r_index, r_word & 0xFFFF):
                problems.append(f"pmf {ma.group(1)} is virtual slot {r_index}, the C++ has "
                                + (f"slot {o_index}" if o_index != -1 else "a non-virtual function"))
            continue
        if o_index != -1:
            problems.append(f"pmf {ma.group(1)} is the non-virtual 0x{r_word:08X}, the C++ has virtual slot {o_index}")
            continue
        symidx = obj.rels.get(sec, {}).get(add + 4)
        if symidx is None:
            continue
        n, value, typ, shndx = obj.syms[symidx]
        target = obj.function_at(n, o_word) if typ == 3 else n
        want = names.get(r_word, set())
        if want and target not in want:
            problems.append(f"pmf {ma.group(1)} points to {sorted(want)[0]} (0x{r_word:08X}), the C++ to {target}")
    return problems
