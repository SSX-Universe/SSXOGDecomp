"""Shared rules for deciding whether a decompiled function matches, from objdiff's JSON diff output.

Used by check_func.py (one function) and matching_report.py (every function).

A function matches when objdiff reports 100%, or when the only differences are:
  - the trailing nop that pads the retail function to an 8-byte boundary (part of the retail symbol's
    size but not of the compiled function's), or
  - the name of a data symbol: retail code still refers to unsplit data as D_XXXXXXXX (or jtbl_/lit_),
    while the C++ defines that data itself (a static table, a string literal, a vtable), or
  - a $gp-relative operand: retail shows a raw offset such as -0x2e2c(gp) (a .lit4 float constant or a
    small global), the C++ a section reference such as [.lit4](gp). The values are not compared, so
    check them by hand (the retail address is 0x002C8FF0 plus the offset). The same goes for a $gp-relative
    immediate (`addiu v1, gp, 0x1ce0` vs. `addiu v1, gp, %gp_rel(symbol)`), the address of a small-data object.
  - a vtable reference written the same on both sides (`%hi(_vt$7cCamera)`): retail's is a symbol of the
    asm data, the C++'s its own vtable, which objdiff counts as different symbols.
  - a call written the same on both sides (`jal reset__10cPIDFilterf`): when the C++ unit emits its own copy
    of the called inline (#pragma implementation), objdiff counts the call's target as a different symbol
    from retail's, although symbol names are unique and the call is the same. Only a jal/j whose operand is
    one named symbol counts (no section references or offsets); the copy itself is checked as its own
    function.
  - a %lo immediate that splat left raw in the retail asm (it reuses an earlier %hi register, e.g.
    `addiu v0, a2, 0x2168`), where the C++ has `%lo(symbol)`: accepted only when the low 16 bits of the
    symbol's address in config/symbol_addrs.txt equal the immediate, so the linked code is identical.
  - two spellings of one address (`%lo(cBELibrary::missionInfo+0xC28)` against `%lo(D_0043FA88-0x50)`):
    compared by resolved address.
  - the same for a raw `lui rd, 0xNN` against `lui rd, %hi(symbol)`: accepted when 0xNN is the symbol's
    carry-adjusted high half (splat leaves a %hi raw when two branch paths share one lui).
  - a compiled `lui rd, %hi(X)` that shares its %lo with others (objdiff then names the wrong function): accepted when
    every %lo of rd names one symbol on both sides and retail's lui is that symbol's %hi.
  - a raw `op rt, 0xNNNN(reg)` against `op rt, %lo(symbol)(reg)` (a load/store whose %lo splat left raw):
    accepted when the low 16 bits are the symbol's address and the function also uses the symbol's %hi.
  - static-initialiser file statics (a mangled `_N<file>$name`, e.g. include/cfm_sav.h's colours): every
    including unit has its own copy at its own address, so each static is paired with the one retail address
    it meets as %hi/%lo(D_XXXXXXXX) in the same function, and that function's raw rows for the static
    (lui, 0xNNNN(reg), op rd, rs, 0xNNNN) must equal that address. Only these file statics; user approved.
    The same pairing covers a plain-named file-scope static (`static tRGB kPEEventColors[3]`, unmangled) that
    has no address in symbol_addrs.txt: its raw rows must equal the one D_ address it is paired with in the
    same function (same instruction, same registers). User approved, 2026-12-04.
  - a file static's own copy that retail only addresses raw (`lui v0, 0x2c` / `addiu a1, v0, 0x6150` /
    `swc1 fv0, 0x6150(v0)` against %hi/%lo(OverlayYellow)): splat symbolises nothing there, and the name's one
    address in symbol_addrs.txt is another unit's copy (a header's `static tRGB OverlayYellow` is defined in every
    unit that includes it). Accepted only when the raw address is where this object's layout puts the static:
    another local static of the same section is paired with a retail address through %hi/%lo(D_XXXXXXXX) rows of
    the same function, and that address plus the distance between the two statics in the compiled object equals
    the raw address (for every such neighbour). Needs the object's symbols (compare's `statics`), so it applies
    in check_func.py and matching_report.py; the three overlay colours' static initialisers are the case.
  - a named copy of such a static: retail's name may be <static>_<address> (OverlayRed_002CC390, one for each
    unit's copy of the colours in ui/overlaycolours.h and overlaytextcolours.h) instead of D_<address>. It pairs
    only with a compiled static of exactly that base name, and only at the address in its suffix.
  - a call to an identical linkonce copy: retail calls X (`jal func_001DC990`), the C++ calls Y
    (`jal textf__5cFontffPCce`), and docs/proto_linkonce_matches.txt lists X's and Y's addresses among the
    places of one group of byte-identical inline copies. A name can only have one address, so the other copies
    can't share it. Only the listed groups count (no name matching); user approved.
"""
import re

VT_REF = re.compile(r"%(?:hi|lo)\(_vt\$[\w$]+\)")
# a call to one named function symbol (not a section, label or offset)
SAME_CALL = re.compile(r"^\s*(?:jal|j)\s+[A-Za-z_$][\w$]*\s*$")
DATA_SYM = re.compile(r"\b(?:D|jtbl|lit|literal)_[0-9A-Fa-f]{8}\b")


def rows(sym):
    out = []
    for r in sym.get("instructions", []):
        ins = r.get("instruction")
        out.append((ins["formatted"] if ins else "", r.get("diff_kind", "")))
    return out


GP_RAW = re.compile(r"-?0x[0-9a-fA-F]+\(gp\)")
# The C++ side of a $gp-relative operand: a section reference ([.lit4]+0x8(gp)) or, for a named small-data
# global such as cBXString::EmptyString, %gp_rel(symbol)(gp).
GP_SECTION = re.compile(r"(\[\.[a-z0-9]+\](\+0x[0-9a-fA-F]+)?|%gp_rel\([^)]*\))\(gp\)")
# The same as an immediate (the address of a small-data object: `addiu v1, gp, 0x1ce0` in retail,
# `addiu v1, gp, %gp_rel(symbol)` in the C++).
GP_RAW_IMM = re.compile(r"\bgp, -?0x[0-9a-fA-F]+\b")
GP_SECTION_IMM = re.compile(r"\bgp, (\[\.[a-z0-9]+\](\+0x[0-9a-fA-F]+)?|%gp_rel\([^)]*\))")


OWN_SECTION_REF = re.compile(r"%(?:hi|lo)\(\[\.[a-z0-9.]+\]")
RETAIL_NAMED_DATA = re.compile(r"%(?:hi|lo)\(([A-Za-z_$][\w$]*)(?:[+-]0x[0-9a-fA-F]+)?\)")


LO_SYM = re.compile(r"%lo\(([A-Za-z_$][\w$]*)([+-]0x[0-9a-fA-F]+)?\)")
HI_SYM = re.compile(r"%hi\(([A-Za-z_$][\w$]*)([+-]0x[0-9a-fA-F]+)?\)")
RAW_IMM_END = re.compile(r"(-?0x[0-9a-fA-F]+)$")
_sym_addrs = None


def _symbol_address(name):
    global _sym_addrs
    if _sym_addrs is None:
        import os
        known = {}               # assigned when complete: other threads read _sym_addrs meanwhile
        cfg = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "config")
        for fname in ("symbol_addrs.txt", "undefined_syms_auto.txt"):
            try:
                for line in open(os.path.join(cfg, fname)):
                    m = re.match(r"\s*(\S+)\s*=\s*(0x[0-9A-Fa-f]+);", line)
                    if m:
                        known.setdefault(m.group(1), int(m.group(2), 16))
            except OSError:
                pass
        # the entry points of the vector units' programs, as scripts/vuasm.py writes them for the build
        try:
            root = os.path.dirname(cfg)
            for line in open(os.path.join(root, "obj", "target", "data", "vutext.o.s")):
                m = re.match(r"(\w+) = (0x[0-9A-F]+)$", line)
                if m:
                    known.setdefault(m.group(1), int(m.group(2), 16))
        except OSError:
            pass
        _sym_addrs = known
    addr = _sym_addrs.get(name)
    if addr is None:
        d = re.fullmatch(r"D_([0-9A-F]+)", name)      # a splat placeholder names its own address (D_0 too)
        if d:
            addr = int(d.group(1), 16)
    return addr


def _same_raw_lo(a, b):
    """`op rd, rs, 0xNNNN` on one side against `op rd, rs, %lo(symbol[+off])` on the other with the same low 16
    bits (splat leaves some retail %lo raw, and names some retail constants as symbols, e.g. D_108EC)."""
    if LO_SYM.search(a) and not LO_SYM.search(b):
        a, b = b, a
    m = LO_SYM.search(b)
    r = RAW_IMM_END.search(a.strip())
    if not m or not r or a[:r.start()].strip() != b[:m.start()].strip():
        return False
    addr = _symbol_address(m.group(1))
    if addr is None:
        return False
    if m.group(2):
        addr += int(m.group(2), 16)
    return (int(r.group(1), 16) & 0xFFFF) == (addr & 0xFFFF)


LO_MEM_SYM = re.compile(r"%lo\(([A-Za-z_$][\w$]*)([+-]0x[0-9a-fA-F]+)?\)\((\w+)\)$")
RAW_MEM_END = re.compile(r"(-?0x[0-9a-fA-F]+)\((\w+)\)$")


def _same_raw_lo_mem(a, b, hi_syms):
    """`op rt, 0xNNNN(reg)` in retail against `op rt, %lo(symbol[+off])(reg)` in the C++: the raw %lo of a load
    or store (splat leaves it raw when the lui feeds several such accesses). Accepted only when the low 16 bits
    equal the symbol's address in config/symbol_addrs.txt AND the same function's code also pairs the symbol
    through its %hi (hi_syms): the static-initialiser file statics that every including unit copies. A splat
    placeholder (D_XXXXXXXX) needs no %hi of its own: its name is its retail address, and the base register's
    %hi is checked on its own lui row (a neighbour sharing the %hi set it up)."""
    m = LO_MEM_SYM.search(b.strip())
    r = RAW_MEM_END.search(a.strip())
    if not m or not r or m.group(3) != r.group(2) or a[:r.start()].strip() != b[:m.start()].strip():
        return False
    if m.group(1) not in hi_syms and not re.fullmatch(r"D_[0-9A-F]+", m.group(1)):
        return False
    addr = _symbol_address(m.group(1))
    if addr is None:
        return False
    if m.group(2):
        addr += int(m.group(2), 16)
    return (int(r.group(1), 16) & 0xFFFF) == (addr & 0xFFFF)


def _same_raw_hi(a, b):
    """`lui rd, 0xNN` on one side against `lui rd, %hi(symbol[+off])` on the other, where 0xNN is the symbol's
    carry-adjusted high half ((address + 0x8000) >> 16). splat leaves a %hi raw when one lui is shared by
    two branch paths and it can't pair it with a %lo."""
    if HI_SYM.search(a) and not HI_SYM.search(b):
        a, b = b, a
    m = HI_SYM.search(b)
    r = RAW_IMM_END.search(a.strip())
    if not m or not r or not a.strip().startswith("lui") or a[:r.start()].strip() != b[:m.start()].strip():
        return False
    addr = _symbol_address(m.group(1))
    if addr is None:
        return False
    if m.group(2):
        addr += int(m.group(2), 16)
    return (int(r.group(1), 16) & 0xFFFF) == (((addr + 0x8000) >> 16) & 0xFFFF)


# Retail's data, from the first data segment (0x26A280) to the end of bss: a raw lui's high half must point here.
DATA_START, DATA_END = 0x0026A280, 0x002D7F0C
OWN_SECTION_HI = re.compile(r"%hi\(\[\.[a-z0-9.]+\](?:\+0x[0-9a-fA-F]+)?\)$")


def _raw_hi_own_section(a, b):
    """Retail `lui rd, 0xNN` (splat left the %hi raw) against the C++'s `lui rd, %hi([.rodata]+off)`, a section of its
    own object that has no address until the full link: the same instruction when 0xNN is the high half of an
    address inside retail's data. Like the other own-section pairs it is reported as static data not linked yet."""
    a, b = a.strip(), b.strip()
    r = RAW_IMM_END.search(a)
    m = OWN_SECTION_HI.search(b)
    if not a.startswith("lui") or not r or not m or a[:r.start()].strip() != b[:m.start()].strip():
        return False
    hi = int(r.group(1), 16) & 0xFFFF
    lo_addr, hi_addr = (hi << 16) - 0x8000, (hi << 16) + 0x7FFF
    return lo_addr <= DATA_END and hi_addr >= DATA_START


LO_BASE_SYM = re.compile(r", (\w+), %lo\(([A-Za-z_$][\w$]*)\)$|, %lo\(([A-Za-z_$][\w$]*)\)\((\w+)\)$")


def _same_shared_hi(lr, rr, i):
    """`lui rd, %hi(X)` in the C++ where X is only objdiff's guess. When several lui share one %lo of a function of the
    same object, the compiled relocations are against .text and objdiff can't tell what each %hi belongs to: it names
    the function at offset 0. What rd is used for says it: accepted when both sides have the same rows with a %lo of rd
    after this one, all naming one symbol, and retail's lui is that symbol's %hi or its raw high half.
    FILESYS_delbig is the case."""
    a, b = lr[i][0].strip(), rr[i][0].strip()
    m = HI_SYM.search(b)
    if not m or not a.startswith("lui") or not b.startswith("lui") or len(lr) < len(rr):
        return False
    reg = b[:m.start()].split()[-1].rstrip(",")

    def uses(side):
        out = []
        for j in range(i + 1, len(rr)):
            u = LO_BASE_SYM.search(side[j][0].strip())
            if u and reg in (u.group(1), u.group(4)):
                out.append((j, side[j][0].strip(), u.group(2) or u.group(3)))
        return out
    used = uses(rr)
    names = {u[2] for u in used}
    if len(names) != 1 or uses(lr) != used:
        return False
    right = b[:m.start()] + f"%hi({names.pop()})"
    return a == right or _same_raw_hi(a, right)


SYM_OPERAND = re.compile(r"%(hi|lo)\(([A-Za-z_$][\w$:.]*)([+-]0x[0-9a-fA-F]+)?\)")


def _resolve(name, off):
    """A symbol operand's address: objdiff prints static members demangled (cBELibrary::missionInfo), which GCC
    2.95 mangles as _10cBELibrary$missionInfo."""
    if "::" in name:
        cls, member = name.rsplit("::", 1)
        if "::" in cls:
            return None
        name = f"_{len(cls)}{cls}${member}"
    addr = _symbol_address(name)
    if addr is None:
        m = re.fullmatch(r"(?:D|lit|jtbl)_([0-9A-Fa-f]{8})", name)   # a splat placeholder is its own address
        if not m:
            return None
        addr = int(m.group(1), 16)
    return addr + (int(off, 16) if off else 0)


def _same_address(a, b):
    """The same instruction with two spellings of one address on the two sides, e.g. retail
    %lo(cBELibrary::missionInfo+0xC28) against %lo(D_0043FA88-0x50): compared by resolved address (the %hi
    by its carry-adjusted high half, the %lo by its low 16 bits)."""
    ma, mb = SYM_OPERAND.search(a), SYM_OPERAND.search(b)
    if not ma or not mb or ma.group(1) != mb.group(1):
        return False
    if a[:ma.start()].strip() != b[:mb.start()].strip() or a[ma.end():].strip() != b[mb.end():].strip():
        return False
    x, y = _resolve(ma.group(2), ma.group(3)), _resolve(mb.group(2), mb.group(3))
    if x is None or y is None:
        return False
    if ma.group(1) == "hi":
        return ((x + 0x8000) >> 16) & 0xFFFF == ((y + 0x8000) >> 16) & 0xFFFF
    return x & 0xFFFF == y & 0xFFFF


LOCAL_STATIC = re.compile(r"[A-Za-z_]\w*\.\d+")   # a function-local static, e.g. dummy.4167
FILE_STATIC = re.compile(r"^_\d+[A-Za-z_]\w*\$")   # a file static's mangled name, e.g. _7cfm_sav$Render_...


def _pairable_static(name):
    """A C++ data name whose retail address comes from the function's own %hi/%lo(D_XXXXXXXX) pairing: a mangled
    file static (_N<file>$name), or a plain-named one (a file-scope `static` such as pathsys's kPEEventColors,
    which GCC leaves unmangled) that has no address in config/symbol_addrs.txt."""
    if FILE_STATIC.match(name) or LOCAL_STATIC.fullmatch(name):
        return True
    return re.fullmatch(r"[A-Za-z_]\w*", name) is not None and not DATA_SYM.fullmatch(name) \
        and _symbol_address(name) is None


def local_statics(path):
    """{name: (section index, offset)} for the local data symbols (file statics) of a compiled ELF32 object."""
    import struct
    try:
        d = open(path, "rb").read()
    except OSError:
        return {}
    shoff, = struct.unpack_from("<I", d, 0x20)
    shentsize, shnum = struct.unpack_from("<HH", d, 0x2E)
    hdrs = [struct.unpack_from("<IIIIIIIIII", d, shoff + i * shentsize) for i in range(shnum)]
    out, twice = {}, set()
    for h in hdrs:
        if h[1] != 2:                                        # SHT_SYMTAB
            continue
        strs = hdrs[h[6]]
        sd = d[strs[4]:strs[4] + strs[5]]
        for off in range(h[4], h[4] + h[5], 16):
            st_name, value, size, info, other, shndx = struct.unpack_from("<IIIBBH", d, off)
            # STB_LOCAL, STT_NOTYPE or STT_OBJECT, in an allocated section that isn't code
            if info >> 4 != 0 or info & 0xF > 1 or not 0 < shndx < shnum or not st_name:
                continue
            flags = hdrs[shndx][2]
            if not flags & 2 or flags & 4:                   # SHF_ALLOC, not SHF_EXECINSTR
                continue
            n = sd[st_name:sd.index(b"\0", st_name)].decode(errors="replace")
            if n in out:
                twice.add(n)
            out[n] = (shndx, value)
    for n in twice:
        del out[n]
    return out


# A named copy of a header static: <static>_<retail address>, e.g. OverlayRed_002CC390
STATIC_COPY_NAME = re.compile(r"([A-Za-z_]\w*?)_([0-9A-F]{8})")


def _copy_address(retail, static):
    """The retail address that the retail-side name `retail` gives for the compiled file static `static`, or None.
    A splat placeholder D_XXXXXXXX serves any static. A named copy (<static>_XXXXXXXX) serves only the static it
    is named after, and only while symbol_addrs.txt has the name at the address in its suffix."""
    d = re.fullmatch(r"D_([0-9A-Fa-f]{8})", retail)
    if d:
        return int(d.group(1), 16)
    m = STATIC_COPY_NAME.fullmatch(retail)
    if m and m.group(1) == static and _symbol_address(retail) == int(m.group(2), 16):
        return int(m.group(2), 16)
    return None


def _static_pairs(lr, rr, statics=None, placed=None):
    """{file static: retail address} from the rows where retail names the address as a splat placeholder
    (%hi/%lo(D_XXXXXXXX), or the static's own copy name <static>_XXXXXXXX) and the C++ names a file static in the
    same instruction. Only statics paired with
    exactly one address are kept. Every unit that includes a header with file statics (cfm_sav.h) gets its
    own copies, but symbol_addrs.txt can give a name only one address, so the static-initialiser copies are
    resolved from the function's own pairing instead."""
    seen = {}
    for (a, _), (b, _) in zip(lr, rr):
        ma, mb = SYM_OPERAND.search(a), SYM_OPERAND.search(b)
        if not ma or not mb or ma.group(1) != mb.group(1) or not _pairable_static(mb.group(2)):
            continue
        if a[:ma.start()].strip() != b[:mb.start()].strip() or a[ma.end():].strip() != b[mb.end():].strip():
            continue
        addr = _copy_address(ma.group(2), mb.group(2))
        if addr is None:
            continue
        addr += (int(ma.group(3), 16) if ma.group(3) else 0) - (int(mb.group(3), 16) if mb.group(3) else 0)
        seen.setdefault(mb.group(2), set()).add(addr)
    out = {k: next(iter(v)) for k, v in seen.items() if len(v) == 1}
    # A static that retail only ever addresses raw (`lui rd, 0xNN` and `0xNNNN(reg)` or `addiu rd, rs, 0xNNNN`,
    # splat found no pair to name): its address is the one %hi and the one %lo the function gives it, when each is
    # the same on every row (the same self-consistency the placeholder pairing above relies on).
    his, los = {}, {}
    for (a, _), (b, _) in zip(lr, rr):
        mb = SYM_OPERAND.search(b)
        if not mb or not _pairable_static(mb.group(2)) or mb.group(2) in out or SYM_OPERAND.search(a):
            continue
        tail = b[mb.end():].strip()
        raw = re.search(r"(-?0x[0-9a-fA-F]+)" + re.escape(tail) + r"$", a.strip())
        if not raw or a.strip()[:raw.start()].strip() != b[:mb.start()].strip():
            continue
        off = int(mb.group(3), 16) if mb.group(3) else 0
        val = int(raw.group(1), 16)
        if mb.group(1) == "hi":
            his.setdefault(mb.group(2), set()).add((val & 0xFFFF, off))
        else:
            los.setdefault(mb.group(2), set()).add(((val & 0xFFFF) - off) & 0xFFFF)
    for k in his.keys() & los.keys():
        if len(his[k]) == 1 and len(los[k]) == 1:
            (hi, hoff), lo = next(iter(his[k])), next(iter(los[k]))
            lo_s = lo - 0x10000 if lo >= 0x8000 else lo
            addr = ((hi << 16) + lo_s - hoff) & 0xFFFFFFFF
            if 0x00400000 <= addr < 0x00600000:      # inside retail's data
                out[k] = addr
    if statics:
        out.update(_layout_pairs(lr, rr, statics, out, placed))
    return out


def _layout_pairs(lr, rr, statics, known, placed=None):
    """{file static: retail address} for the object's local statics that retail addresses only raw in this function
    (splat symbolised nothing), placed by the object's own layout: each local static of the same section that this
    function pairs with one retail address through %hi/%lo(D_XXXXXXXX) rows must put the static at the raw address
    (neighbour's address + the distance between the two in the compiled object). No such neighbour, or any that
    disagrees: no pair. `placed` collects {static: (address, neighbour, neighbour's retail name)} for the notes."""
    near = {}                # local static -> the D_ addresses it meets, as its own start
    for (a, _), (b, _) in zip(lr, rr):
        ma, mb = SYM_OPERAND.search(a), SYM_OPERAND.search(b)
        if not ma or not mb or ma.group(1) != mb.group(1) or mb.group(2) not in statics:
            continue
        if a[:ma.start()].strip() != b[:mb.start()].strip() or a[ma.end():].strip() != b[mb.end():].strip():
            continue
        addr = _copy_address(ma.group(2), mb.group(2))
        if addr is None:
            continue
        addr += (int(ma.group(3), 16) if ma.group(3) else 0) - (int(mb.group(3), 16) if mb.group(3) else 0)
        near.setdefault(mb.group(2), set()).add(addr)
    near = {k: next(iter(v)) for k, v in near.items() if len(v) == 1}
    his, los, mixed = {}, {}, set()
    for (a, _), (b, _) in zip(lr, rr):
        mb = SYM_OPERAND.search(b)
        if not mb or mb.group(2) not in statics or mb.group(2) in known or mb.group(2) in near:
            continue
        name = mb.group(2)
        tail = b[mb.end():].strip()
        raw = re.search(r"(-?0x[0-9a-fA-F]+)" + re.escape(tail) + r"$", a.strip())
        if SYM_OPERAND.search(a) or not raw or a.strip()[:raw.start()].strip() != b[:mb.start()].strip():
            mixed.add(name)                                  # a row that isn't the same instruction with a raw value
            continue
        off = int(mb.group(3), 16) if mb.group(3) else 0
        val = int(raw.group(1), 16)
        if mb.group(1) == "hi":
            his.setdefault(name, set()).add((val & 0xFFFF, off))
        else:
            los.setdefault(name, set()).add(((val & 0xFFFF) - off) & 0xFFFF)
    out = {}
    for k in (his.keys() & los.keys()) - mixed:
        if len(his[k]) != 1 or len(los[k]) != 1:
            continue
        (hi, hoff), lo = next(iter(his[k])), next(iter(los[k]))
        lo_s = lo - 0x10000 if lo >= 0x8000 else lo
        addr = ((hi << 16) + lo_s - hoff) & 0xFFFFFFFF
        sec, off = statics[k]
        same_sec = [(t, a) for t, a in sorted(near.items()) if statics[t][0] == sec]
        if same_sec and all(a + off - statics[t][1] == addr for t, a in same_sec):
            out[k] = addr
            if placed is not None:
                placed[k] = (addr, same_sec[0][0], same_sec[0][1])
    return out


def _same_static_copy(a, b, smap):
    """A file static's row: retail has the address as a placeholder (%hi/%lo(D_XXXXXXXX)), a raw `lui rd, 0xNN`,
    a raw `op rd, rs, 0xNNNN` or a raw `op rt, 0xNNNN(reg)`; the C++ has %hi/%lo(static). Accepted when the
    value equals the static's address as paired elsewhere in this function (_static_pairs)."""
    mb = SYM_OPERAND.search(b)
    if not mb or mb.group(2) not in smap:
        return False
    addr = smap[mb.group(2)] + (int(mb.group(3), 16) if mb.group(3) else 0)
    want = ((addr + 0x8000) >> 16) & 0xFFFF if mb.group(1) == "hi" else addr & 0xFFFF
    ma = SYM_OPERAND.search(a)
    if ma:
        if ma.group(1) != mb.group(1) or a[:ma.start()].strip() != b[:mb.start()].strip() \
                or a[ma.end():].strip() != b[mb.end():].strip():
            return False
        got = _resolve(ma.group(2), ma.group(3))
        if got is None:
            return False
        # a named copy of another static is the wrong variable even at the right address
        copy = STATIC_COPY_NAME.fullmatch(ma.group(2))
        if copy and copy.group(1) not in ("D", "jtbl", "lit", "func") \
                and _copy_address(ma.group(2), mb.group(2)) is None:
            return False
        return (((got + 0x8000) >> 16) if mb.group(1) == "hi" else got) & 0xFFFF == want
    tail = b[mb.end():].strip()            # "(reg)" for a load/store, "" for lui/addiu
    raw = re.search(r"(-?0x[0-9a-fA-F]+)" + re.escape(tail) + r"$", a.strip())
    if not raw or a.strip()[:raw.start()].strip() != b[:mb.start()].strip():
        return False
    return int(raw.group(1), 16) & 0xFFFF == want


def _strip_syms(text):
    # $gp-relative operands: retail shows a raw offset, the C++ a section reference or %gp_rel(symbol).
    text = GP_SECTION.sub("gpsym(gp)", text)
    text = GP_SECTION_IMM.sub("gp, gpsym", text)
    text = GP_RAW_IMM.sub("gp, gpsym", text)
    text = re.sub(r"%(hi|lo|gp_rel)\([^)]*\)", r"%\1(sym)", text)
    return GP_RAW.sub("gpsym(gp)", text)


_linkonce_groups = None
CALL_OPERAND = re.compile(r"^\s*(jal|j)\s+([A-Za-z_$][\w$]*)\s*$")


def _linkonce_group(addr):
    """The set of addresses of identical linkonce copies (docs/proto_linkonce_matches.txt) holding addr."""
    global _linkonce_groups
    if _linkonce_groups is None:
        import os
        groups = {}              # assigned when complete, as in _symbol_address
        path = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "docs",
                            "proto_linkonce_matches.txt")
        try:
            for line in open(path):
                m = re.search(r"\d+ places: ([0-9A-Fa-f ]+)", line)
                if not m:
                    continue
                group = frozenset(int(a, 16) for a in m.group(1).split())
                if len(group) > 1:
                    for a in group:
                        groups[a] = group
        except OSError:
            pass
        _linkonce_groups = groups
    return _linkonce_groups.get(addr)


def _call_address(name):
    m = re.fullmatch(r"func_([0-9A-Fa-f]{8})(?:__\w*)?", name)
    return int(m.group(1), 16) if m else _symbol_address(name)


def _same_linkonce_call(a, b):
    """`jal X` against `jal Y` where X and Y are listed as identical linkonce copies of each other."""
    ma, mb = CALL_OPERAND.match(a), CALL_OPERAND.match(b)
    if not ma or not mb or ma.group(1) != mb.group(1) or ma.group(2) == mb.group(2):
        return False
    xa, ya = _call_address(ma.group(2)), _call_address(mb.group(2))
    if xa is None or ya is None:
        return False
    group = _linkonce_group(xa)
    return group is not None and ya in group


def _branch_offsets(sym):
    """Per row: the branch target relative to the function start, or None."""
    start = int(sym.get("address", 0) or 0)
    out = []
    for r in sym.get("instructions", []):
        ins = r.get("instruction") or {}
        dest = ins.get("branch_dest")
        out.append(int(dest) - start if dest is not None else None)
    return out


def _operands(sym):
    """Per row: (mnemonic, operands), a relocated operand as "R", a number as ("N", value), a branch target as "B"."""
    out = []
    for r in sym.get("instructions", []):
        ins = r.get("instruction") or {}
        ops, mnem = [], None
        for part in ins.get("parts", []):
            if "opcode" in part:
                mnem = part["opcode"].get("mnemonic")
            arg = part.get("arg")
            if arg is None:
                continue
            if arg.get("reloc"):
                ops.append("R")
            elif "branch_dest" in arg:
                ops.append("B")
            elif "signed" in arg or "unsigned" in arg:
                ops.append(("N", arg.get("signed", arg.get("unsigned"))))
            else:
                ops.append(str(arg.get("opaque")))
        out.append((mnem, ops))
    return out


def _same_outside_relocs(a, b):
    """The same instruction apart from its relocated operands (a number on one side may be a relocated operand on
    the other: splat leaves some %hi/%lo and $gp offsets raw). Which data the operands address is what
    scripts/data_reloc_check.py checks."""
    if a[0] is None or a[0] != b[0] or len(a[1]) != len(b[1]):
        return False
    relocated = False
    for x, y in zip(a[1], b[1]):
        if x == y:
            relocated |= x == "R"
            continue
        if "R" in (x, y) and (isinstance(x, tuple) or isinstance(y, tuple) or x == y):
            relocated = True
            continue
        return False
    return relocated


GP = 0x002C8FF0                       # $gp of SLUS_200.95
GP_REL_SYM = re.compile(r"%gp_rel\(([A-Za-z_$][\w$]*)([+-]0x[0-9a-fA-F]+)?\)")


def _copy_row_problem(a, b, smap, hi_syms, mapped, statics):
    """Why retail's row `a` and the compiled row `b` (of another symbol, same mnemonic and registers already
    checked) don't certainly use the same address, or None."""
    a, b = a.strip(), b.strip()
    ca, cb = CALL_OPERAND.match(a), CALL_OPERAND.match(b)
    if ca or cb:
        if a == b or _same_linkonce_call(a, b):
            return None
        x, y = (_call_address(ca.group(2)) if ca else None), (_call_address(cb.group(2)) if cb else None)
        return None if x is not None and x == y else "different call"
    ma, mb = SYM_OPERAND.search(a), SYM_OPERAND.search(b)
    if mb and mb.group(2) in (statics or {}):
        # a file static of the compiled object: every unit's copy has its own address, but one per object
        if mb.group(2) in smap:
            return None if _same_static_copy(a, b, smap) else "file static at another address"
        x = _resolve(ma.group(2), ma.group(3)) if ma else None
        if x is None:
            return None if a == b else "file static not placed"
        x -= int(mb.group(3), 16) if mb.group(3) else 0
        return None if mapped.setdefault((mb.group(2), mb.group(1)), x) == x else "file static at two addresses"
    if a == b:
        return None
    if ma and mb:
        if _same_address(a, b):
            return None
        y = _resolve(mb.group(2), mb.group(3))
        return "no address known for the compiled side's name" if y is None else "different address"
    if mb:                                                # retail raw against the C++'s symbol
        if (smap and _same_static_copy(a, b, smap)) or _same_raw_hi(a, b) or _same_raw_lo(a, b) \
                or _same_raw_lo_mem(a, b, hi_syms):
            return None
        return "raw value is not the symbol's address"
    gp = GP_REL_SYM.search(b)
    if gp:
        raw = re.search(r"(-?0x[0-9a-fA-F]+)\(gp\)|\bgp, (-?0x[0-9a-fA-F]+)\b", a)
        want = _symbol_address(gp.group(1))
        if raw and want is not None:
            want += int(gp.group(2), 16) if gp.group(2) else 0
            if GP + int(raw.group(1) or raw.group(2), 16) != want:
                return "different $gp address"
    return None


def compare_copy(left, right, statics=None):
    """compare() for a retail stub against a symbol of ANOTHER name (`// compiled as:`, see check_func.py). The names
    can't vouch for anything here, so on top of compare()'s row rules every call and every address both sides give
    must be the same one (compare()'s own handling of unpaired symbols treats two relocated operands as equal).
    The literal checks are the caller's, as for compare()."""
    def unpaired(sym):
        out = dict(sym)
        out.pop("match_percent", None)
        out["instructions"] = [{k: v for k, v in r.items() if k != "diff_kind"} for r in sym.get("instructions", [])]
        return out
    left, right = unpaired(left), unpaired(right)
    matched, pct, notes = compare(left, right, statics)
    lr, rr = rows(left), rows(right)
    smap = _static_pairs(lr, rr, statics)
    hi_syms = {m.group(1) for t, _ in rr for m in HI_SYM.finditer(t)}
    lb, mapped, bad = _branch_offsets(left), {}, []
    for i, ((a, _), (b, _)) in enumerate(zip(lr, rr)):
        if lb[i] is None:
            why = _copy_row_problem(a, b, smap, hi_syms, mapped, statics)
            if why:
                bad.append(f"{why} at +0x{i * 4:X}: {a} / {b}")
    if bad:
        same = sum(1 for i in range(min(len(lr), len(rr))) if lr[i][0] == rr[i][0])
        return False, min(99.0 * same / max(len(lr), 1), pct or 99.0), bad
    return matched, pct, notes


def compare(left, right, statics=None):
    """left = retail symbol, right = compiled symbol (objdiff JSON). Returns (matched, percent, notes).
    statics = local_statics(the compiled object), for the rule that places a file static's own copy by the
    object's layout; without it that rule is off."""
    pct = left.get("match_percent") or 0.0
    if right is None:
        return False, pct, []
    lr, rr = rows(left), rows(right)
    data_renames = set()
    # symbols the C++ side addresses through a %hi somewhere in this function (for _same_raw_lo_mem)
    hi_syms = {m.group(1) for t, _ in rr for m in HI_SYM.finditer(t)}
    placed = {}
    smap = _static_pairs(lr, rr, statics, placed)

    def placed_note():
        return ["file static placed by the object's layout: " + ", ".join(
            f"{k} = 0x{a:08X} (from {t} = D_{ta:08X})" for k, (a, t, ta) in sorted(placed.items()))] if placed else []

    def same_but_data_name(i):
        if i >= len(lr) or i >= len(rr):
            return False
        a, b = lr[i][0], rr[i][0]
        if a != b and _same_address(a, b):
            data_renames.add((SYM_OPERAND.search(a).group(0), SYM_OPERAND.search(b).group(0)))
            return True
        if _same_shared_hi(lr, rr, i):
            return True
        if _same_raw_hi(a, b):
            raw, sym = (a, b) if HI_SYM.search(b) else (b, a)
            data_renames.add((RAW_IMM_END.search(raw.strip()).group(1), HI_SYM.search(sym).group(0)))
            return True
        if _raw_hi_own_section(a, b):
            data_renames.add((RAW_IMM_END.search(a.strip()).group(1), OWN_SECTION_HI.search(b.strip()).group(0)))
            return True
        if smap and _same_static_copy(a, b, smap):
            return True
        if _same_raw_lo_mem(a, b, hi_syms):
            data_renames.add((RAW_MEM_END.search(a.strip()).group(1), LO_MEM_SYM.search(b.strip()).group(0)))
            return True
        if _same_raw_lo(a, b):
            raw, sym = (a, b) if LO_SYM.search(b) else (b, a)
            data_renames.add((RAW_IMM_END.search(raw.strip()).group(1), LO_SYM.search(sym).group(0)))
            return True
        # the same vtable name on both sides: retail's _vt$ is a symbol of the asm data, the C++'s its own
        # (weak) vtable, so objdiff flags the row although the linked code is identical
        if a == b and VT_REF.search(a):
            return True
        # the same call on both sides, flagged only because the C++ object has its own copy of the callee
        if a == b and SAME_CALL.match(a):
            return True
        if _same_linkonce_call(a, b):
            data_renames.add((CALL_OPERAND.match(a).group(2), CALL_OPERAND.match(b).group(2)))
            return True
        # retail names an object the C++ defines itself (or points inside a sized named object, splat's
        # name+0xNN) while the C++ refers to a section of its own object: a data rename like D_
        own_data = bool(OWN_SECTION_REF.search(b)) and bool(RETAIL_NAMED_DATA.search(a))
        if a == b or not (DATA_SYM.search(a) or GP_RAW.search(a) or GP_RAW_IMM.search(a) or own_data) \
                or _strip_syms(a) != _strip_syms(b):
            return False
        if own_data and not DATA_SYM.search(a):
            data_renames.add((RETAIL_NAMED_DATA.search(a).group(0), OWN_SECTION_REF.search(b).group(0) + "]"))
        elif DATA_SYM.search(a):
            m = re.search(r"%(?:hi|lo|gp_rel)\(([^)]*)\)", b)
            data_renames.add((DATA_SYM.search(a).group(0), m.group(1) if m else "?"))
        elif GP_RAW.search(a):
            m = GP_SECTION.search(b)
            data_renames.add((GP_RAW.search(a).group(0), m.group(0) if m else "?"))
        else:
            m = GP_SECTION_IMM.search(b)
            data_renames.add((GP_RAW_IMM.search(a).group(0), m.group(0) if m else "?"))
        return True

    def is_padding(i):
        return all(lr[j][0].strip() in ("nop", "") and (j >= len(rr) or not rr[j][0].strip())
                   for j in range(i, len(lr)))

    # objdiff reports 0% without marking any row when it doesn't pair the two symbols (the compiled copy is a weak
    # symbol in its own .gnu.linkonce.t section: header inlines emitted with #pragma implementation, functions
    # written `inline`). Then compare the rows themselves: the text, with branch targets taken relative to the
    # function start, allowing the same data renames and the trailing alignment nop.
    unpaired = not pct and not any(k for _, k in lr) and not any(k for _, k in rr)
    if unpaired:
        lb, rb = _branch_offsets(left), _branch_offsets(right)
        lo, ro = _operands(left), _operands(right)

        def same_row(i):
            if i >= len(lr) or i >= len(rr):
                return False
            if lb[i] != rb[i]:
                return False
            if lo[i] == ro[i]:
                return True
            if lb[i] is not None:
                # a branch to the same offset (retail asm may branch to a global label, a relocation)
                norm = [(m, ["B" if x == "R" else x for x in ops]) for m, ops in (lo[i], ro[i])]
                if norm[0] == norm[1]:
                    return True
            return _same_outside_relocs(lo[i], ro[i]) or same_but_data_name(i)

        first_diff = next((i for i in range(max(len(lr), len(rr))) if not same_row(i)), None)
        if first_diff is not None and len(rr) <= len(lr) and is_padding(first_diff):
            first_diff = None
            notes_padded = True
        else:
            notes_padded = False
        if first_diff is not None:
            pct = 100.0 * sum(1 for i in range(min(len(lr), len(rr))) if same_row(i)) / max(len(lr), 1)
        matched = first_diff is None
        notes = ["only the trailing alignment nop differs"] if matched and notes_padded else []
        if matched and data_renames:
            notes.append("static data not linked yet: " + ", ".join(f"{t} = {c}" for t, c in sorted(data_renames)))
        if matched:
            notes += placed_note()
        return matched, pct, notes
    first_diff = next((i for i in range(max(len(lr), len(rr)))
                       if ((i < len(lr) and lr[i][1]) or (i < len(rr) and rr[i][1])) and not same_but_data_name(i)),
                      None)
    padded = pct < 100.0 and first_diff is not None and len(rr) <= len(lr) and is_padding(first_diff)
    matched = pct >= 100.0 or padded or (first_diff is None and len(lr) == len(rr))
    notes = []
    if padded:
        notes.append("only the trailing alignment nop differs")
    if matched and data_renames:
        notes.append("static data not linked yet: " + ", ".join(f"{t} = {c}" for t, c in sorted(data_renames)))
    if matched:
        notes += placed_note()
    return matched, pct, notes
