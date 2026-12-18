#!/usr/bin/env python3
"""Check the string literals of decompiled functions against the retail strings they replace.

check_func.py counts a function as a MATCH when the only differences are data symbol names (retail
D_XXXXXXXX, the C++ its own [.rodata]+0x10), and verify_build.sh links the retail asm, so neither ever
compares the bytes of a string literal. This script does: for every instruction pair where the retail side
refers to D_XXXXXXXX and the C++ side to a section of its own object, it reads the retail data at that
address and, when it is a C string, compares it with the compiled bytes at the C++ relocation target.

    python3 scripts/check_strings.py                 every unit with decompiled functions
    python3 scripts/check_strings.py <unit> [...]    only these units (e.g. fe/festaterewards)

It also checks member-function pointer constants (check_pmfs.py).

Run after `python3 configure.py -c -o && ninja` (it reads obj/current). Prints one line per wrong literal
and exits non-zero if there is any.
"""
import collections, glob, json, os, re, struct, subprocess, sys, tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match_rules
import check_pmfs

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OBJDIFF = os.path.join(ROOT, "tools", "objdiff", "objdiff-cli")
ELF = os.path.join(ROOT, "disc", "SLUS_200.95")
FILE_DELTA = 0x00100000 - 0x1000          # VRAM = file offset + this, in the main segment
# Only %lo and %gp_rel operands: with REL relocations the addend of a %hi half isn't always shown.
RETAIL_SYM = re.compile(r"%(?:lo|gp_rel)\((D_[0-9A-Fa-f]{8})\)")
OWN_SECTION = re.compile(r"%(?:lo|gp_rel)\(\[(\.[a-z0-9.]+)\]([+-]0x[0-9a-fA-F]+)?\)")


def c_string(data, off, limit=256):
    """The NUL-terminated printable string at data[off], or None if the bytes there aren't one."""
    if off < 0 or off >= len(data):
        return None
    end = data.find(b"\0", off, off + limit)
    if end <= off:
        return None
    s = data[off:end]
    if all(32 <= c < 127 or c in (9, 10, 13) for c in s):
        return s
    return None


def sections(path):
    """name -> bytes for the sections of a little-endian ELF32 object."""
    d = open(path, "rb").read()
    shoff, = struct.unpack_from("<I", d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    hdrs = [struct.unpack_from("<IIIIII", d, shoff + i * shentsize) for i in range(shnum)]
    strtab = hdrs[shstrndx]
    names = d[strtab[4]:strtab[4] + strtab[5]]
    out = {}
    for name, typ, _flags, _addr, off, size in hdrs:
        n = names[name:names.index(b"\0", name)].decode()
        out[n] = b"" if typ == 8 else d[off:off + size]     # SHT_NOBITS has no bytes
    return out


GP = 0x002C8FF0
RETAIL_GP = re.compile(r"(-?0x[0-9a-fA-F]+)\(gp\)")
OWN_LIT4 = re.compile(r"\[\.lit4\](?:\+(0x[0-9a-fA-F]+))?\(gp\)")
IMMEDIATE = re.compile(r"0x[0-9a-fA-F]+|[0-9]+")


def wrong_floats(left, right, secs, retail):
    """The $gp-relative .lit4 constants of one function that differ from retail, as messages. check_func counts
    `lwc1 f0, -0x54fc(gp)` against `lwc1 f0, [.lit4]+0xc(gp)` as a data rename without comparing the values."""
    problems = []
    lit4 = secs.get(".lit4", b"")
    for (a, _), (b, _) in zip(match_rules.rows(left), match_rules.rows(right)):
        ma, mb = RETAIL_GP.search(a), OWN_LIT4.search(b)
        if not ma or not mb or match_rules._strip_syms(a) != match_rules._strip_syms(b):
            continue
        addr = GP + int(ma.group(1), 16)
        off = int(mb.group(1) or "0", 16)
        if off + 4 > len(lit4) or addr - FILE_DELTA + 4 > len(retail):
            continue
        want, have = retail[addr - FILE_DELTA:addr - FILE_DELTA + 4], lit4[off:off + 4]
        if want != have:
            fw, fh = struct.unpack("<f", want)[0], struct.unpack("<f", have)[0]
            problems.append(f"retail 0x{addr:08X} is {fw:.9g} (0x{want[::-1].hex().upper()}), the C++ has {fh:.9g} (0x{have[::-1].hex().upper()})")
    if problems:
        return problems
    # The rows only line up where the loads are scheduled the same way, so a partial with reordered loads can
    # hide a wrong constant (cRider::reactToCollision, 2026-12-12). Also compare the values each side loads,
    # in any order: a constant the C++ loads that retail never does is wrong.
    def loaded(rows, pattern, value_at):
        values = collections.Counter()
        for text, _ in rows:
            m = pattern.search(text) if text.lstrip().startswith("lwc1") else None
            if m:
                v = value_at(m)
                if v is not None:
                    values[v] += 1
        return values
    def retail_value(m):
        at = GP + int(m.group(1), 16) - FILE_DELTA
        return retail[at:at + 4] if 0 <= at and at + 4 <= len(retail) else None
    def own_value(m):
        off = int(m.group(1) or "0", 16)
        return lit4[off:off + 4] if off + 4 <= len(lit4) else None
    # Floats whose low half is zero (20.0, 0.5, -1.0...) never reach .lit4: GCC builds them in a register with
    # `lui at, 0x41a0` (an `ori` adds a low half) and moves them over with mtc1. Count those too (found by w7,
    # 2026-12-12: `dt * 21.0f` for retail's 20.0f in cGroundMotion::step went unflagged).
    def immediates(rows):
        values, regs = collections.Counter(), {}
        for text, _ in rows:
            op, _, args = text.strip().partition(" ")
            a = [x.strip() for x in args.split(",")]
            if op == "lui" and len(a) == 2 and IMMEDIATE.fullmatch(a[1]):
                regs[a[0]] = int(a[1], 0) << 16
            elif op == "ori" and len(a) == 3 and a[0] == a[1] and a[0] in regs and IMMEDIATE.fullmatch(a[2]):
                regs[a[0]] |= int(a[2], 0)
            elif op == "mtc1" and len(a) == 2 and a[0] in regs:
                values[struct.pack("<I", regs.pop(a[0]))] += 1
            elif a and a[0] in regs:
                del regs[a[0]]                     # the register was overwritten before any mtc1
        return values
    want = loaded(match_rules.rows(left), RETAIL_GP, retail_value) + immediates(match_rules.rows(left))
    have = loaded(match_rules.rows(right), OWN_LIT4, own_value) + immediates(match_rules.rows(right))
    for v in sorted(set(have) - set(want)):
        fh = struct.unpack("<f", v)[0]
        problems.append(f"the C++ loads {fh:g} (0x{v[::-1].hex().upper()}), which retail never loads here")
    return problems


def wrong_literals(left, right, secs, retail):
    """The string literals of one function (objdiff JSON symbols) that differ from retail, as messages."""
    problems, seen = [], set()
    for (a, _), (b, _) in zip(match_rules.rows(left), match_rules.rows(right)):
        ma, mb = RETAIL_SYM.search(a), OWN_SECTION.search(b)
        if not ma or not mb or match_rules._strip_syms(a) != match_rules._strip_syms(b):
            continue                         # not the same instruction (a partial whose rows don't line up)
        addr = int(ma.group(1)[2:], 16)
        want = c_string(retail, addr - FILE_DELTA)
        if want is None:
            continue                         # not a string (a table, a float, a vtable...)
        sec, add = mb.group(1), int(mb.group(2) or "0", 16)
        if add < 0:
            continue                         # a biased table base (array[i - n]), not the start of a string
        have = secs.get(sec, b"")[add:add + len(want) + 1]
        if have != want + b"\0" and addr not in seen:
            seen.add(addr)
            got = c_string(secs.get(sec, b""), add)
            shown = repr(got.decode()) if got is not None else repr(have)
            problems.append(f"retail {ma.group(1)} is {want.decode()!r}, the C++ has {shown}")
    return problems


def decompiled_units():
    units = []
    for path in glob.glob(os.path.join(ROOT, "src", "**", "*.cpp"), recursive=True):
        if "#ifdef SKIP_ASM" in open(path, encoding="utf-8", errors="replace").read():
            units.append(os.path.relpath(path, os.path.join(ROOT, "src"))[:-4])
    return sorted(units)


def check_unit(unit, objdiff_units, retail):
    u = objdiff_units.get(unit)
    if u is None or not os.path.exists(u["base_path"]):
        return []
    with tempfile.NamedTemporaryFile(suffix=".json", delete=False) as fh:
        out = fh.name
    res = subprocess.run([OBJDIFF, "diff", "-p", ".", "-u", unit, "-o", out, "--format", "json"],
                         capture_output=True, text=True)
    if res.returncode != 0:
        return [f"{unit}: objdiff failed"]
    data = json.load(open(out))
    os.unlink(out)
    secs = sections(u["base_path"])
    obj = check_pmfs.Obj(u["base_path"])
    right = {s["name"]: s for s in data["right"]["symbols"] if s.get("kind") == "SYMBOL_FUNCTION"}
    problems = []
    for left in data["left"]["symbols"]:
        r = right.get(left["name"])
        if left.get("kind") != "SYMBOL_FUNCTION" or r is None or not r.get("instructions"):
            continue
        problems += [f"{unit}: {left['name']}: {p}" for p in wrong_literals(left, r, secs, retail)]
        problems += [f"{unit}: {left['name']}: {p}" for p in check_pmfs.wrong_pmfs(left, r, obj, retail)]
    return problems


def main():
    os.chdir(ROOT)
    objdiff_units = {u["name"]: u for u in json.load(open("objdiff.json"))["units"]}
    retail = open(ELF, "rb").read()
    units = sys.argv[1:] or decompiled_units()
    problems = []
    for i, unit in enumerate(units):
        problems += check_unit(unit, objdiff_units, retail)
        if len(units) > 20 and (i + 1) % 100 == 0:
            print(f"...{i + 1}/{len(units)} units", file=sys.stderr)
    for p in problems:
        print(p)
    print(f"{len(problems)} wrong string literal(s) or member-function pointer(s) in {len(units)} unit(s)")
    sys.exit(1 if problems else 0)


if __name__ == "__main__":
    main()
