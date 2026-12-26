#!/usr/bin/env python3
"""Assembler and disassembler for the PlayStation 2's vector unit programs, with the DMA tags and VIF codes around them.

    scripts/vuasm.py <main.vu> -o <out.s>             the bytes as .word lines with the labels, for the project's `as`
    scripts/vuasm.py <main.vu> --bin <out.bin>        the bytes alone
    scripts/vuasm.py <main.vu> --compare <raw.bin>    says whether they are the same bytes, and where they first differ
    scripts/vuasm.py <main.vu> --listing              every instruction with its address and its two words
    scripts/vuasm.py --disassemble <raw.bin> [--base 0x26A260] [--label 0x26A260=name ...] [--entry name:0x1E0=name ...]
    scripts/vuasm.py --self-test                      checks the instruction table; needs no game data

One table (INSTRUCTIONS) holds each instruction's fixed bits and its operands, and both directions read it. A word that no
entry explains completely, down to the bits that must be zero, is an error and never passed through.

The source
----------
A line has an upper and a lower instruction, as in the original tools' syntax:

    add.xyz[e]      vf1, vf2, vf3           lq.xyzw     vf4, 2(vi1)         ; comment

The last letter of a broadcast's operand names the component (`mulx.xyz vf1, vf2, vf3x`). `[e]` ends the program after the
next line; `[m]`, `[d]` and `[t]` are the other flags. `loi 0.5` in the lower half is the constant for the I register and
sets the I flag. Nothing is scheduled or reordered: the source is what runs, `nop`s and delay slots included.

    name:                   a label: a micro memory address inside a program, else an offset in the section
    .reg   name, vf12       another name for a register; its component is written name.x. It may be given again later
    .equ   name, value      a number. Values may be sums and differences of numbers, names and labels, label/8 for the
                            instruction's number
    .entry name             a label that the C++ sees: an absolute symbol with the micro memory address in bytes
    .global name            a label that the C++ sees: the address in the section
    .include "file"         beside this file
    .if a == b / .else / .endif         also != < >, for one source with several builds
    .macro name a, b / .endm            \\a in the body stands for the argument; \\@ is a number of its own for each use

    Names of registers and numbers, macros and micro memory labels last until .enddma: each program has its own.

    .dma   ret              a DMA tag (cnt, next, ref, refs, refe, call, ret, end), up to .enddma, which counts the
      ...                   quadwords and fills up the last one
    .enddma
    .vif   base, 0x39C      a VIF code: nop, stcycl (wl, cl), offset, base, itop, stmod, mskpath3, mark, flushe, flush,
                            flusha, mscal, mscnt, mscalf, stmask
    .mpg   0                a program's packet, up to .endmpg; without an address it goes on where the last one ended. Its
      ...                   first instruction is put on a doubleword with VIF nops
    .endmpg
    .unpack v4_32, 0x10     data for the unit's memory, up to .endunpack, which counts the vectors. The address may be
      ...                   followed by `top` (added to the double buffer's address) and `unsigned`
    .endunpack
    .float a, b, c, d       .word a, b, ...             .space n (zeros)
    .giftag nloop=0, eop=1, prim=0x56, flg=packed, regs=st rgbaq xyz2
"""
import argparse
import os
import random
import re
import struct
import sys

# --- The instructions --------------------------------------------------------------------------------------------

# Where each kind of operand lives: (shift, width). Registers are 5 bits wide.
FD, FS, FT, IS, IT, ID = "fd", "fs", "ft", "is", "it", "id"
FTB = "ft.bc"        # a broadcast's register, with the component in the opcode
FSF, FTF = "fs.f", "ft.f"  # a register's one component, chosen by a field
ACC, Q, I, P, R = "acc", "q", "i", "p", "r"  # written out, no bits
IMM5, IMM11, IMM12, IMM15, IMM24 = "imm5", "imm11", "imm12", "imm15", "imm24"
MEM = "imm11(is)"     # offset(base)
MEMT = "imm11(it)"
INC_S, INC_T, DEC_S, DEC_T, AT_S = "(is++)", "(it++)", "(--is)", "(--it)", "(is)"
BRANCH = "branch"
FIELDS = {FD: (6, 5), FS: (11, 5), FT: (16, 5), IS: (11, 5), IT: (16, 5), ID: (6, 5)}
DEST_SHIFT = 21
COMPONENTS = "xyzw"

INSTRUCTIONS = {"upper": [], "lower": []}


def add(half, name, bits, operands, dest=None):
    """dest: None = the instruction has no component field, "any" = one or more, or the exact ones it must have."""
    INSTRUCTIONS[half].append((name, bits, operands, dest))


def fill_tables():
    def upper(name, op, operands, dest="any"):
        add("upper", name, op, operands, dest)

    def special(name, op, index, operands, dest="any"):
        add("upper", name, 0x3C | op | index << 6, operands, dest)

    for i, c in enumerate(COMPONENTS):
        for name, op in (("add", 0x00), ("sub", 0x04), ("madd", 0x08), ("msub", 0x0C), ("max", 0x10), ("mini", 0x14),
                         ("mul", 0x18)):
            upper(name + c, op + i, (FD, FS, FTB + c))
        for name, index in (("adda", 0), ("suba", 1), ("madda", 2), ("msuba", 3), ("mula", 6)):
            special(name + c, i, index, (ACC, FS, FTB + c))
    for name, op, last in (("mulq", 0x1C, Q), ("maxi", 0x1D, I), ("muli", 0x1E, I), ("minii", 0x1F, I),
                           ("addq", 0x20, Q), ("maddq", 0x21, Q), ("addi", 0x22, I), ("maddi", 0x23, I),
                           ("subq", 0x24, Q), ("msubq", 0x25, Q), ("subi", 0x26, I), ("msubi", 0x27, I)):
        upper(name, op, (FD, FS, last))
    for name, op in (("add", 0x28), ("madd", 0x29), ("mul", 0x2A), ("max", 0x2B), ("sub", 0x2C), ("msub", 0x2D),
                     ("mini", 0x2F)):
        upper(name, op, (FD, FS, FT))
    upper("opmsub", 0x2E, (FD, FS, FT), "xyz")
    for op, (itof, ftoi) in enumerate((("itof0", "ftoi0"), ("itof4", "ftoi4"), ("itof12", "ftoi12"),
                                       ("itof15", "ftoi15"))):
        special(itof, op, 4, (FT, FS))
        special(ftoi, op, 5, (FT, FS))
    for name, op, index, last in (("mulaq", 0, 7, Q), ("addaq", 0, 8, Q), ("subaq", 0, 9, Q), ("adda", 0, 10, FT),
                                  ("suba", 0, 11, FT), ("maddaq", 1, 8, Q), ("msubaq", 1, 9, Q), ("madda", 1, 10, FT),
                                  ("msuba", 1, 11, FT), ("mulai", 2, 7, I), ("addai", 2, 8, I), ("subai", 2, 9, I),
                                  ("mula", 2, 10, FT), ("maddai", 3, 8, I), ("msubai", 3, 9, I)):
        special(name, op, index, (ACC, FS, last))
    special("opmula", 2, 11, (ACC, FS, FT), "xyz")
    special("abs", 1, 7, (FT, FS))
    special("clipw", 3, 7, (FS, FTB + "w"), "xyz")
    special("nop", 3, 11, (), None)

    def lower(name, op, operands, dest=None):
        add("lower", name, op << 25, operands, dest)

    def lower_op(name, op, operands, dest=None):
        add("lower", name, 0x40 << 25 | op, operands, dest)

    def lower_special(name, op, index, operands, dest=None):
        add("lower", name, 0x40 << 25 | 0x3C | op | index << 6, operands, dest)

    lower("lq", 0x00, (FT, MEM), "any")
    lower("sq", 0x01, (FS, MEMT), "any")
    lower("ilw", 0x04, (IT, MEM), "any")
    lower("isw", 0x05, (IT, MEM), "any")
    lower("iaddiu", 0x08, (IT, IS, IMM15))
    lower("isubiu", 0x09, (IT, IS, IMM15))
    for name, op in (("fceq", 0x10), ("fcand", 0x12), ("fcor", 0x13)):
        lower(name, op, ("vi1", IMM24))
    lower("fcset", 0x11, (IMM24,))
    for name, op in (("fseq", 0x14), ("fsand", 0x16), ("fsor", 0x17)):
        lower(name, op, (IT, IMM12))
    lower("fsset", 0x15, (IMM12,))
    for name, op in (("fmeq", 0x18), ("fmand", 0x1A), ("fmor", 0x1B)):
        lower(name, op, (IT, IS))
    lower("fcget", 0x1C, (IT,))
    lower("b", 0x20, (BRANCH,))
    lower("bal", 0x21, (IT, BRANCH))
    lower("jr", 0x24, (IS,))
    lower("jalr", 0x25, (IT, IS))
    lower("ibeq", 0x28, (IT, IS, BRANCH))
    lower("ibne", 0x29, (IT, IS, BRANCH))
    for name, op in (("ibltz", 0x2C), ("ibgtz", 0x2D), ("iblez", 0x2E), ("ibgez", 0x2F)):
        lower(name, op, (IS, BRANCH))
    for name, op in (("iadd", 0x30), ("isub", 0x31), ("iand", 0x34), ("ior", 0x35)):
        lower_op(name, op, (ID, IS, IT))
    lower_op("iaddi", 0x32, (IT, IS, IMM5))
    lower_special("move", 0, 0x0C, (FT, FS), "any")
    lower_special("mr32", 1, 0x0C, (FT, FS), "any")
    lower_special("lqi", 0, 0x0D, (FT, INC_S), "any")
    lower_special("sqi", 1, 0x0D, (FS, INC_T), "any")
    lower_special("lqd", 2, 0x0D, (FT, DEC_S), "any")
    lower_special("sqd", 3, 0x0D, (FS, DEC_T), "any")
    lower_special("div", 0, 0x0E, (Q, FSF, FTF))
    lower_special("sqrt", 1, 0x0E, (Q, FTF))
    lower_special("rsqrt", 2, 0x0E, (Q, FSF, FTF))
    lower_special("waitq", 3, 0x0E, ())
    lower_special("mtir", 0, 0x0F, (IT, FSF))
    lower_special("mfir", 1, 0x0F, (FT, IS), "any")
    lower_special("ilwr", 2, 0x0F, (IT, AT_S), "any")
    lower_special("iswr", 3, 0x0F, (IT, AT_S), "any")
    lower_special("rnext", 0, 0x10, (FT, R), "any")
    lower_special("rget", 1, 0x10, (FT, R), "any")
    lower_special("rinit", 2, 0x10, (R, FSF))
    lower_special("rxor", 3, 0x10, (R, FSF))
    lower_special("mfp", 0, 0x19, (FT, P), "any")
    lower_special("xtop", 0, 0x1A, (IT,))
    lower_special("xitop", 1, 0x1A, (IT,))
    lower_special("xgkick", 0, 0x1B, (IS,))
    for op, index, name, operand in ((0, 0x1C, "esadd", FS), (1, 0x1C, "ersadd", FS), (2, 0x1C, "eleng", FS),
                                     (3, 0x1C, "erleng", FS), (0, 0x1D, "eatanxy", FS), (1, 0x1D, "eatanxz", FS),
                                     (2, 0x1D, "esum", FS), (0, 0x1E, "esqrt", FSF), (1, 0x1E, "ersqrt", FSF),
                                     (2, 0x1E, "ercpr", FSF), (0, 0x1F, "esin", FSF), (1, 0x1F, "eatan", FSF),
                                     (2, 0x1F, "eexp", FSF)):
        lower_special(name, op, index, (P, operand))
    lower_special("waitp", 3, 0x1E, ())
    # `move` with no component set is the assemblers' lower nop: a word of its own, as `move` needs a component here.
    lower_special("nop", 0, 0x0C, ())


def field_mask(half, operands, dest):
    """The bits that an instruction's operands and components fill."""
    mask = 0x1F << 27 if half == "upper" else 0
    if dest == "any":
        mask |= 15 << DEST_SHIFT
    for o in operands:
        if o in FIELDS:
            mask |= 0x1F << FIELDS[o][0]
        elif o.startswith(FTB):
            mask |= 0x1F << 16
        elif o == FSF:
            mask |= 0x1F << 11 | 3 << 21
        elif o == FTF:
            mask |= 0x1F << 16 | 3 << 23
        elif o in (MEM, MEMT):
            mask |= 0x7FF | 0x1F << (11 if o == MEM else 16)
        elif o in (INC_S, DEC_S, AT_S):
            mask |= 0x1F << 11
        elif o in (INC_T, DEC_T):
            mask |= 0x1F << 16
        elif o == IMM5:
            mask |= 0x1F << 6
        elif o == BRANCH:
            mask |= 0x7FF
        elif o == IMM12:
            mask |= 0x7FF | 1 << 21
        elif o == IMM15:
            mask |= 0x7FF | 15 << 21
        elif o == IMM24:
            mask |= 0xFFFFFF
    return mask


def fixed_dest(dest):
    return sum(8 >> COMPONENTS.index(c) for c in dest) << DEST_SHIFT if dest not in (None, "any") else 0


BY_NAME = {"upper": {}, "lower": {}}
BY_MASK = {"upper": {}, "lower": {}}


def index_tables():
    for half, table in INSTRUCTIONS.items():
        for name, bits, operands, dest in table:
            bits |= fixed_dest(dest)
            mask = field_mask(half, operands, dest)
            if bits & mask:
                raise AssertionError("%s: its fixed bits overlap its operands" % name)
            entry = (name, bits, operands, dest)
            # `adda` and the like exist once with a register and once per broadcast, under names of their own
            if name in BY_NAME[half]:
                raise AssertionError("two instructions are called " + name)
            BY_NAME[half][name] = entry
            group = BY_MASK[half].setdefault(~mask & 0xFFFFFFFF, {})
            if bits in group:
                raise AssertionError("%s and %s have the same encoding" % (name, group[bits][0]))
            group[bits] = entry


fill_tables()
index_tables()


class VuError(Exception):
    pass


# --- Words to text -----------------------------------------------------------------------------------------------

def signed(value, bits):
    return value - (1 << bits) if value >> (bits - 1) & 1 else value


def number(value):
    return str(value) if -10 < value < 10 else ("-" if value < 0 else "") + "0x%X" % abs(value)


def float_text(word):
    """A float's shortest decimal that gives the same bits back, or the bits in hexadecimal."""
    value = struct.unpack("<f", struct.pack("<I", word))[0]
    if value == value and abs(value) != float("inf"):
        for digits in range(1, 10):
            text = "%.*g" % (digits, value)
            try:
                same = struct.pack("<f", float(text)) == struct.pack("<I", word)
            except OverflowError:  # the largest floats, rounded up
                continue
            if same:
                if "e" not in text and "." not in text:
                    text += ".0"
                return text
    return "0x%08X" % word


def float_word(text):
    if text.lower().startswith("0x"):
        return int(text, 16)
    try:
        return struct.unpack("<I", struct.pack("<f", float(text)))[0]
    except (ValueError, OverflowError):
        raise VuError("not a float: " + text)


def dest_text(bits):
    return "".join(c for i, c in enumerate(COMPONENTS) if bits & 8 >> i)


def decode(half, word, target=lambda offset: number(offset)):
    """(mnemonic, operand text). target gives a branch's label from its offset in instructions."""
    found = None
    for mask, group in BY_MASK[half].items():
        entry = group.get(word & mask)
        # A component field of zero isn't that instruction (`nop` is the one word of that kind with a meaning).
        if entry and not (entry[3] == "any" and not word >> DEST_SHIFT & 15):
            if found:
                raise VuError("%08X is both %s and %s" % (word, found[0], entry[0]))
            found = entry
    if not found:
        raise VuError("unknown %s instruction %08X" % (half, word))
    name, _, operands, dest = found
    out = []
    reg = lambda shift: word >> shift & 0x1F
    imm11 = signed(word & 0x7FF, 11)
    for o in operands:
        if o in (FD, FS, FT):
            out.append("vf%d" % reg(FIELDS[o][0]))
        elif o in (IS, IT, ID):
            r = reg(FIELDS[o][0])
            if r > 15:
                raise VuError("%08X: there is no vi%d" % (word, r))
            out.append("vi%d" % r)
        elif o.startswith(FTB):
            out.append("vf%d%s" % (reg(16), o[-1]))
        elif o == FSF:
            out.append("vf%d%s" % (reg(11), COMPONENTS[word >> 21 & 3]))
        elif o == FTF:
            out.append("vf%d%s" % (reg(16), COMPONENTS[word >> 23 & 3]))
        elif o in (MEM, MEMT, INC_S, INC_T, DEC_S, DEC_T, AT_S):
            r = reg(16 if o in (MEMT, INC_T, DEC_T) else 11)
            if r > 15:
                raise VuError("%08X: there is no vi%d" % (word, r))
            out.append({MEM: "%s(vi%d)" % (number(imm11), r), MEMT: "%s(vi%d)" % (number(imm11), r),
                        AT_S: "(vi%d)" % r}.get(o, "(vi%d++)" % r if "++" in o else "(--vi%d)" % r))
        elif o == IMM5:
            out.append(number(signed(reg(6), 5)))
        elif o == IMM12:
            out.append("0x%X" % (word & 0x7FF | (word >> 21 & 1) << 11))
        elif o == IMM15:
            out.append(number(word & 0x7FF | (word >> 21 & 15) << 11))
        elif o == IMM24:
            out.append("0x%X" % (word & 0xFFFFFF))
        elif o == BRANCH:
            out.append(target(imm11))
        else:
            out.append(o)
    if dest is not None:
        name += "." + dest_text(word >> DEST_SHIFT & 15)
    return name, ", ".join(out)


FLAGS = {"i": 31, "e": 30, "m": 29, "d": 28, "t": 27}


def disassemble_pair(lower, upper, target=lambda offset: number(offset)):
    """The two halves as text columns: (upper, lower)."""
    flags = "".join("[%s]" % f for f, bit in FLAGS.items() if f != "i" and upper >> bit & 1)
    name, operands = decode("upper", upper & 0x07FFFFFF)
    u = ("%-11s %s" % (name + flags, operands)).rstrip()
    if upper >> 31:
        return u, "loi         " + float_text(lower)
    name, operands = decode("lower", lower, target)
    return u, ("%-11s %s" % (name, operands)).rstrip()


# --- Text to words -----------------------------------------------------------------------------------------------

REGISTER = re.compile(r"(vf|vi)0*(\d+)$")


class Names:
    """The names a source has given to registers and numbers."""

    def __init__(self):
        self.registers = {}
        self.values = {}

    def register(self, text, kind):
        name = self.registers.get(text, text)
        m = REGISTER.match(name.lower())
        if not m or m.group(1) != kind or int(m.group(2)) > (31 if kind == "vf" else 15):
            raise VuError("expected a %s register, not %s" % (kind, text))
        return int(m.group(2))

    def component(self, text):
        """(register, component) of vf3x or name.x"""
        m = re.match(r"([vV][fF]\d+)([xyzw])$", text) or re.match(r"(\w+)\.([xyzw])$", text)
        if not m:
            raise VuError("expected one component of a vf register, not " + text)
        return self.register(m.group(1), "vf"), COMPONENTS.index(m.group(2))

    def value(self, text, labels=None):
        """A sum of numbers, names and labels; label/8 is an instruction's number."""
        text = text.strip()
        total, sign, at = 0, 1, 0
        if not text:
            raise VuError("a number is missing")
        token = re.compile(r"\s*([+-])|\s*(0[xX][0-9a-fA-F]+|\d+|[A-Za-z_]\w*)((?:\s*[*/]\s*(?:0[xX][0-9a-fA-F]+|\d+|[A-Za-z_]\w*))*)")
        expect = True
        while at < len(text):
            m = token.match(text, at)
            if not m:
                raise VuError("not a number: " + text)
            if m.group(1):
                if expect and at and text[:at].strip()[-1:] in "+-":
                    raise VuError("not a number: " + text)
                sign = -1 if m.group(1) == "-" else 1
                expect = True
            else:
                if not expect:
                    raise VuError("not a number: " + text)
                v = self.atom(m.group(2), labels)
                for op, factor in re.findall(r"([*/])\s*(\w+)", m.group(3)):
                    f = self.atom(factor, labels)
                    if op == "/" and (not f or v % f):
                        raise VuError("%s doesn't divide evenly" % text)
                    v = v * f if op == "*" else v // f
                total += sign * v
                sign, expect = 1, False
            at = m.end()
        if expect:
            raise VuError("not a number: " + text)
        return total

    def atom(self, text, labels):
        if text[0].isdigit():
            return int(text, 16 if text[:2].lower() == "0x" else 10)
        if text in self.values:
            return self.values[text]
        if labels is not None and text in labels:
            return labels[text]
        raise VuError("unknown name: " + text)


def ranged(value, low, high, what):
    if not low <= value <= high:
        raise VuError("%s is out of range (%d to %d): %d" % (what, low, high, value))
    return value


def encode(half, mnemonic, operands, names, labels=None, address=0):
    """The word of one instruction; address is its own, in bytes, for branches."""
    name, _, suffix = mnemonic.partition(".")
    entry = BY_NAME[half].get(name)
    if not entry:
        raise VuError("unknown %s instruction: %s" % (half, mnemonic))
    _, word, kinds, dest = entry
    if dest is None:
        if suffix:
            raise VuError(name + " takes no components")
    else:
        if not re.match("x?y?z?w?$", suffix) or not suffix:
            raise VuError("%s: components wanted, in the order xyzw" % mnemonic)
        if dest != "any" and suffix != dest:
            raise VuError("%s is always .%s" % (name, dest))
        if dest == "any":
            word |= fixed_dest(suffix)
    if len(operands) != len(kinds):
        raise VuError("%s takes %d operands, not %d" % (name, len(kinds), len(operands)))
    for o, text in zip(kinds, operands):
        if o in (FD, FS, FT):
            word |= names.register(text, "vf") << FIELDS[o][0]
        elif o in (IS, IT, ID):
            word |= names.register(text, "vi") << FIELDS[o][0]
        elif o.startswith(FTB):
            r, c = names.component(text)
            if COMPONENTS[c] != o[-1]:
                raise VuError("%s wants the %s component, not %s" % (name, o[-1], text))
            word |= r << 16
        elif o in (FSF, FTF):
            r, c = names.component(text)
            word |= r << 11 | c << 21 if o == FSF else r << 16 | c << 23
        elif o in (MEM, MEMT):
            m = re.match(r"(.*)\((\w+)\)$", text)
            if not m:
                raise VuError("expected offset(register), not " + text)
            word |= names.register(m.group(2), "vi") << (11 if o == MEM else 16)
            word |= ranged(names.value(m.group(1) or "0", labels), -1024, 1023, "the offset") & 0x7FF
        elif o in (INC_S, INC_T, DEC_S, DEC_T, AT_S):
            m = re.match({"+": r"\((\w+)\+\+\)$", "-": r"\(--(\w+)\)$"}.get(o[-2] if "++" in o else o[1], r"\((\w+)\)$"),
                         text)
            if not m:
                raise VuError("expected %s, not %s" % (o, text))
            word |= names.register(m.group(1), "vi") << (16 if "it" in o else 11)
        elif o == IMM5:
            word |= (ranged(names.value(text, labels), -16, 15, "the number") & 0x1F) << 6
        elif o == IMM12:
            v = ranged(names.value(text, labels), 0, 0xFFF, "the mask")
            word |= v & 0x7FF | v >> 11 << 21
        elif o == IMM15:
            v = ranged(names.value(text, labels), 0, 0x7FFF, "the number")
            word |= v & 0x7FF | v >> 11 << 21
        elif o == IMM24:
            word |= ranged(names.value(text, labels), 0, 0xFFFFFF, "the mask")
        elif o == BRANCH:
            offset = names.value(text, labels) - address - 8
            if offset & 7:
                raise VuError("a branch to the middle of an instruction")
            word |= ranged(offset >> 3, -1024, 1023, "the branch") & 0x7FF
        elif text.lower() != o:
            raise VuError("%s: expected %s, not %s" % (name, o, text))
    return word


MNEMONIC = re.compile(r"\s*([A-Za-z]\w*(?:\.[xyzw]+)?)((?:\[[a-zA-Z]\])*)(?=\s|$)")


def split_half(text, half):
    """(mnemonic, flags, operands, rest): the instruction at the start of a line."""
    m = MNEMONIC.match(text)
    if not m:
        raise VuError("no %s instruction: %s" % (half, text.strip() or "(empty)"))
    mnemonic, flags = m.group(1).lower(), [f.lower() for f in re.findall(r"\[(.)\]", m.group(2))]
    entry = BY_NAME[half].get(mnemonic.partition(".")[0])
    if mnemonic == "loi" and half == "lower":
        count = 1
    elif entry:
        count = len(entry[2])
    else:
        raise VuError("unknown %s instruction: %s" % (half, mnemonic))
    rest, operands = text[m.end():], []
    for i in range(count):
        last = i == count - 1
        # Up to the comma, or for the last one up to a blank that no sum's sign is beside
        o = re.match(r"\s*([^\s,]+(?:\s*[+\-*/]\s*[^\s,]+)*)" if last else r"\s*([^,]+?)\s*,", rest)
        if not o:
            raise VuError("%s takes %d operands" % (mnemonic, count))
        operands.append(o.group(1))
        rest = rest[o.end():]
    return mnemonic, flags, operands, rest


def assemble_pair(text, names, labels=None, address=0):
    """(lower, upper) of a source line."""
    mnemonic, flags, operands, rest = split_half(text, "upper")
    upper = encode("upper", mnemonic, operands, names, labels, address)
    for f in flags:
        if f not in FLAGS or f == "i":
            raise VuError("unknown flag [%s]" % f)
        upper |= 1 << FLAGS[f]
    mnemonic, flags, operands, rest = split_half(rest, "lower")
    if flags or rest.strip():
        raise VuError("something is left on the line: " + (rest.strip() or mnemonic))
    if mnemonic == "loi":
        return float_word(operands[0]), upper | 1 << 31
    return encode("lower", mnemonic, operands, names, labels, address), upper


# --- DMA tags, VIF codes and the file ----------------------------------------------------------------------------

DMA_IDS = {"refe": 0, "cnt": 1, "next": 2, "ref": 3, "refs": 4, "call": 5, "ret": 6, "end": 7}
VIF_CODES = {"nop": 0x00, "stcycl": 0x01, "offset": 0x02, "base": 0x03, "itop": 0x04, "stmod": 0x05, "mskpath3": 0x06,
             "mark": 0x07, "flushe": 0x10, "flush": 0x11, "flusha": 0x13, "mscal": 0x14, "mscalf": 0x15, "mscnt": 0x17,
             "stmask": 0x20}
VIF_NO_VALUE = ("nop", "flushe", "flush", "flusha", "mscnt")
UNPACKS = {"s_32": (0, 4), "s_16": (1, 2), "s_8": (2, 1), "v2_32": (4, 8), "v2_16": (5, 4), "v2_8": (6, 2),
           "v3_32": (8, 12), "v3_16": (9, 6), "v3_8": (10, 3), "v4_32": (12, 16), "v4_16": (13, 8), "v4_8": (14, 4),
           "v4_5": (15, 2)}
GIF_REGISTERS = ("prim", "rgbaq", "st", "uv", "xyzf2", "xyz2", "tex0_1", "tex0_2", "clamp_1", "clamp_2", "fog", None,
                 "xyzf3", "xyz3", "a+d", "nop")
GIF_FORMATS = ("packed", "reglist", "image", "disable")


def gif_tag(text, names):
    """The four words of a GIF tag from its fields."""
    f = {"nloop": 0, "eop": 0, "prim": None, "flg": 0, "regs": []}
    for part in text.split(","):
        key, _, value = part.strip().partition("=")
        if key not in f:
            raise VuError("a GIF tag has no " + key)
        value = value.strip()
        if key == "regs":
            for r in value.split():
                if r not in GIF_REGISTERS:
                    raise VuError("unknown GS register " + r)
                f[key].append(GIF_REGISTERS.index(r))
        elif key == "flg":
            f[key] = GIF_FORMATS.index(value)
        else:
            f[key] = names.value(value)
    n = len(f["regs"])
    ranged(n, 1, 16, "the number of registers")
    low = ranged(f["nloop"], 0, 0x7FFF, "nloop") | ranged(f["eop"], 0, 1, "eop") << 15
    high = f["flg"] << 26 | (n & 15) << 28
    if f["prim"] is not None:
        high |= 1 << 14 | ranged(f["prim"], 0, 0x7FF, "prim") << 15
    regs = sum(r << 4 * i for i, r in enumerate(f["regs"]))
    return [low, high, regs & 0xFFFFFFFF, regs >> 32]


def gif_tag_text(words):
    low, high, r0, r1 = words
    if low >> 16 or high & 0x3FFF or (high >> 15 & 0x7FF and not high >> 14 & 1):
        return None
    n = high >> 28 or 16
    regs = [(r0 | r1 << 32) >> 4 * i & 15 for i in range(16)]
    if any(regs[n:]) or any(GIF_REGISTERS[r] is None for r in regs[:n]):
        return None
    prim = "prim=0x%X, " % (high >> 15 & 0x7FF) if high >> 14 & 1 else ""
    return "nloop=%d, eop=%d, %sflg=%s, regs=%s" % (low & 0x7FFF, low >> 15, prim, GIF_FORMATS[high >> 26 & 3],
                                                    " ".join(GIF_REGISTERS[r] for r in regs[:n]))


class Assembler:
    def __init__(self):
        self.names = Names()
        self.data = bytearray()
        self.micro_labels = {}  # name: bytes in micro memory, of the current program
        self.labels = {}        # name: offset in the section
        self.exports = []       # (name, "global", offset) or (name, "entry", micro address)
        self.pending = []       # (offset in data, text, address, where): the instructions, encoded at a program's end
        self.wanted = []        # labels to export: (name, kind, where)
        self.micro = None       # the micro memory address inside .mpg
        self.next_micro = 0
        self.packet = None      # (kind, offset of its code)
        self.dma = None
        self.macros = {}
        self.uses = 0
        self.conditions = []
        self.listing = []
        self.files = []

    def error(self, where, message):
        raise VuError("%s:%d: %s" % (where[0], where[1], message))

    def word(self, value):
        self.data += struct.pack("<I", value & 0xFFFFFFFF)

    def file(self, path):
        self.files.append(path)
        with open(path, encoding="utf-8") as f:
            self.lines([(line.rstrip("\n"), (path, i)) for i, line in enumerate(f, 1)])

    def lines(self, lines):
        at = 0
        depth = len(self.conditions)
        while at < len(lines):
            text, where = lines[at]
            at += 1
            text = text.split(";", 1)[0].strip()
            if not text:
                continue
            m = re.match(r"\.macro\s+(\w+)\s*(.*)$", text)
            if m:
                body = []
                while at < len(lines) and lines[at][0].split(";", 1)[0].strip() != ".endm":
                    body.append(lines[at])
                    at += 1
                at += 1
                self.macros[m.group(1)] = ([a.strip() for a in m.group(2).split(",") if a.strip()], body)
                continue
            try:
                self.line(text, where)
            except VuError as e:
                if re.match(r".*:\d+: ", str(e)):
                    raise
                self.error(where, e)
        if len(self.conditions) != depth:
            raise VuError(".if without .endif in " + lines[0][1][0])

    def line(self, text, where):
        m = re.match(r"\.(if|else|endif)\b\s*(.*)$", text)
        if m:
            if m.group(1) == "if":
                c = re.match(r"(.+?)\s*(==|!=|<|>)\s*(.+)$", m.group(2))
                if not c:
                    raise VuError("a comparison is wanted")
                a, b = self.names.value(c.group(1)), self.names.value(c.group(3))
                self.conditions.append({"==": a == b, "!=": a != b, "<": a < b, ">": a > b}[c.group(2)])
            elif not self.conditions:
                raise VuError(text + " without .if")
            elif m.group(1) == "else":
                self.conditions[-1] = not self.conditions[-1]
            else:
                self.conditions.pop()
            return
        if not all(self.conditions):
            return
        m = re.match(r"([A-Za-z_]\w*):\s*(.*)$", text)
        if m:
            name, text = m.groups()
            table = self.labels if self.micro is None else self.micro_labels
            if name in table or name in self.names.values:
                raise VuError("%s is defined twice" % name)
            table[name] = len(self.data) if self.micro is None else self.micro
            if not text:
                return
        if text[0] == ".":
            directive, _, rest = text[1:].partition(" ")
            handler = getattr(self, "do_" + directive.strip(), None)
            if not handler:
                raise VuError("unknown directive ." + directive)
            handler(rest.strip(), where)
            return
        name = text.split()[0]
        if name in self.macros:
            parameters, body = self.macros[name]
            arguments = [a.strip() for a in text[len(name):].split(",")] if text[len(name):].strip() else []
            if len(arguments) != len(parameters):
                raise VuError("%s takes %d arguments" % (name, len(parameters)))
            self.uses += 1
            use = str(self.uses)
            out = []
            for line, at in body:
                for p, a in sorted(zip(parameters, arguments), key=lambda x: -len(x[0])):
                    line = line.replace("\\" + p, a)
                out.append((line.replace("\\@", use), at))
            self.lines(out)
            return
        if self.micro is None:
            raise VuError("an instruction outside .mpg")
        # Encoded when the program ends, as labels may come later; names of registers and numbers count as they are now.
        names = Names()
        names.registers, names.values = dict(self.names.registers), self.names.values
        self.pending.append((len(self.data), text, self.micro, names, where))
        self.data += bytes(8)
        self.micro += 8

    # Directives

    def do_include(self, rest, where):
        self.file(os.path.join(os.path.dirname(where[0]), rest.strip('"')))

    def do_reg(self, rest, where):
        name, _, value = [x.strip() for x in rest.partition(",")]
        value = self.names.registers.get(value, value)
        if not re.match(r"[A-Za-z_]\w*$", name) or REGISTER.match(name) or not REGISTER.match(value):
            raise VuError(".reg name, register")
        self.names.registers[name] = value

    def do_equ(self, rest, where):
        name, _, value = [x.strip() for x in rest.partition(",")]
        value = self.names.value(value, self.micro_labels)
        if self.names.values.get(name, value) != value:
            raise VuError("%s is already %d" % (name, self.names.values[name]))
        self.names.values[name] = value

    def do_set(self, rest, where):
        name, _, value = [x.strip() for x in rest.partition(",")]
        self.names.values[name] = self.names.value(value, self.micro_labels)

    def do_entry(self, rest, where):
        self.wanted.append((rest, "entry", where))

    def do_global(self, rest, where):
        self.wanted.append((rest, "global", where))

    def do_dma(self, rest, where):
        if self.dma is not None or len(self.data) % 16:
            raise VuError("a DMA tag has to start a quadword, after .enddma")
        if rest not in DMA_IDS:
            raise VuError("unknown DMA tag " + rest)
        self.dma = len(self.data)
        self.word(DMA_IDS[rest] << 28)
        self.word(0)

    def do_enddma(self, rest, where):
        if self.dma is None or self.packet:
            raise VuError(".enddma without .dma, or inside a packet")
        self.data += bytes(-len(self.data) % 16)
        count = (len(self.data) - self.dma) // 16 - 1
        struct.pack_into("<H", self.data, self.dma, ranged(count, 0, 0xFFFF, "the tag's quadwords"))
        self.dma = None
        self.end_program()

    def do_vif(self, rest, where):
        if self.packet:
            raise VuError("a VIF code inside a packet")
        name, _, value = [x.strip() for x in rest.partition(",")]
        if name not in VIF_CODES:
            raise VuError("unknown VIF code " + name)
        if name == "stcycl":
            wl, _, cl = value.partition(",")
            self.word(VIF_CODES[name] << 24 | ranged(self.names.value(wl), 0, 255, "wl") << 8
                      | ranged(self.names.value(cl), 0, 255, "cl"))
        elif name in VIF_NO_VALUE:
            for _ in range(self.names.value(value) if value and name == "nop" else 1):
                self.word(VIF_CODES[name] << 24)
        else:
            v = self.names.value(value, self.micro_labels)
            self.word(VIF_CODES[name] << 24 | ranged(v, 0, 0xFFFF, "the value"))
            if name == "stmask":
                raise VuError("write .stmask, which has a word of its own")

    def do_stmask(self, rest, where):
        self.word(VIF_CODES["stmask"] << 24)
        self.word(self.names.value(rest))

    def do_mpg(self, rest, where):
        if self.packet:
            raise VuError(".mpg inside a packet")
        if rest:
            self.end_program()
            self.next_micro = self.names.value(rest)
            if self.next_micro % 8:
                raise VuError("the address has to be a multiple of 8")
        if len(self.data) % 8 == 0:
            self.word(0)
        self.packet = ("mpg", len(self.data))
        self.word(0x4A << 24 | self.next_micro // 8)
        self.micro = self.next_micro

    def do_endmpg(self, rest, where):
        if not self.packet or self.packet[0] != "mpg":
            raise VuError(".endmpg without .mpg")
        start = self.packet[1]
        count = (len(self.data) - start - 4) // 8
        self.data[start + 2] = ranged(count, 1, 256, "the instructions of a packet") & 0xFF
        self.packet = None
        self.next_micro, self.micro = self.micro, None

    def do_unpack(self, rest, where):
        if self.packet:
            raise VuError(".unpack inside a packet")
        parts = [x.strip() for x in rest.split(",")]
        if len(parts) < 2 or parts[0] not in UNPACKS:
            raise VuError(".unpack format, address")
        code, size = UNPACKS[parts[0]]
        flags = 0
        for f in parts[2:]:
            if f not in ("top", "unsigned"):
                raise VuError("unknown flag " + f)
            flags |= 0x8000 if f == "top" else 0x4000
        self.packet = ("unpack", len(self.data), size)
        self.word((0x60 | code) << 24 | flags | ranged(self.names.value(parts[1]), 0, 0x3FF, "the address"))

    def do_endunpack(self, rest, where):
        if not self.packet or self.packet[0] != "unpack":
            raise VuError(".endunpack without .unpack")
        _, start, size = self.packet
        length = len(self.data) - start - 4
        if length % size:
            raise VuError("the data isn't a whole number of vectors")
        self.data[start + 2] = ranged(length // size, 1, 256, "the vectors of a packet") & 0xFF
        self.data += bytes(-len(self.data) % 4)
        self.packet = None

    def do_float(self, rest, where):
        for x in rest.split(","):
            self.word(float_word(x.strip()))

    def do_word(self, rest, where):
        for x in rest.split(","):
            self.word(self.names.value(x, self.micro_labels))

    def do_giftag(self, rest, where):
        for w in gif_tag(rest, self.names):
            self.word(w)

    def do_space(self, rest, where):
        self.data += bytes(self.names.value(rest))

    def end_program(self):
        """Encodes the program's instructions, now that its labels are known."""
        for offset, text, address, names, where in self.pending:
            try:
                lower, upper = assemble_pair(text, names, self.micro_labels, address)
            except VuError as e:
                self.error(where, e)
            struct.pack_into("<II", self.data, offset, lower, upper)
            self.listing.append((offset, address, lower, upper, text, where))
        self.pending = []
        left = []
        for name, kind, where in self.wanted:
            if kind == "entry" and name in self.micro_labels:
                self.exports.append((name, kind, self.micro_labels[name]))
            else:
                left.append((name, kind, where))
        self.wanted = left
        # What a program named ends with it, so that programs may use the same names.
        self.micro_labels = {}
        self.names = Names()
        self.macros = {}
        self.next_micro = 0

    def finish(self):
        if self.dma is not None or self.packet or self.conditions:
            raise VuError("the file ends inside a .dma, a packet or an .if")
        self.end_program()
        for name, kind, where in self.wanted:
            if kind == "entry" or name not in self.labels:
                self.error(where, "there is no label " + name)
            self.exports.append((name, kind, self.labels[name]))
        return bytes(self.data)


def assemble_file(path):
    a = Assembler()
    a.file(path)
    a.finish()
    return a


def write_gas(a, source, out):
    """An assembler file that every GNU as takes: the bytes, the section's labels and the entries as absolute symbols."""
    at = {}
    for name, kind, value in a.exports:
        if kind == "global":
            at.setdefault(value, []).append(name)
    lines = ["# Written by scripts/vuasm.py from %s." % source, '.section .text, "ax"', ".align 4"]
    for name, kind, value in a.exports:
        if kind == "entry":
            lines += [".globl " + name, "%s = 0x%X" % (name, value)]
    starts = sorted(set(at) | {0, len(a.data)})
    for begin, end in zip(starts, starts[1:]):
        for name in at.get(begin, []):
            lines += [".globl " + name, ".type %s, @object" % name, name + ":"]
        for row in range(begin, end, 32):
            words = struct.unpack("<%dI" % ((min(row + 32, end) - row) // 4), a.data[row:min(row + 32, end)])
            lines.append(".word " + ", ".join("0x%08X" % w for w in words))
        for name in at.get(begin, []):
            lines.append(".size %s, . - %s" % (name, name))
    with open(out, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")


# --- The disassembler --------------------------------------------------------------------------------------------

def disassemble(data, base=0, labels=None, entries=None):
    """The source of a section of DMA chains. labels: {address: name}; entries: {(chain name, micro address): name}."""
    labels, entries = labels or {}, entries or {}
    word = lambda o: struct.unpack_from("<I", data, o)[0]
    ids = {v: k for k, v in DMA_IDS.items()}
    codes = {v: k for k, v in VIF_CODES.items()}
    formats = {v[0]: (k, v[1]) for k, v in UNPACKS.items()}

    # First the packets, then the labels, as a branch may go to another packet of its program.
    out = []
    o = 0
    chain = "program"
    program = []  # (index in out, micro address, lower, upper)

    def end_program():
        targets = {}
        for _, address, lower, upper in program:
            if upper >> 31:
                continue
            kind = BY_MASK["lower"]
            for mask, group in kind.items():
                e = group.get(lower & mask)
                if e and BRANCH in e[2]:
                    targets[address + 8 + 8 * signed(lower & 0x7FF, 11)] = None
        addresses = {p[1] for p in program}
        for t in targets:
            if t not in addresses:
                raise VuError("a branch to 0x%X, outside the program" % t)
            targets[t] = "L_%04X" % t
        for (c, address), name in entries.items():
            if c == chain and program:
                targets[address] = name
        for index, address, lower, upper in program:
            u, l = disassemble_pair(lower, upper, lambda n: targets[address + 8 + 8 * n])
            text = ("    %-36s%s" % (u, l)).rstrip()
            if address in targets:
                named = targets[address] in entries.values()
                text = ("\n    .entry  %s" % targets[address] if named else "") + "\n%s:\n%s" % (targets[address], text)
            out[index] = text
        del program[:]

    while o < len(data):
        if base + o in labels:
            chain = labels[base + o]
            out += ["", "    .global %s" % chain, "%s:" % chain]
        if not any(data[o:]):
            out.append("    .space  0x%X" % (len(data) - o))
            break
        tag, address = word(o), word(o + 4)
        if tag >> 16 & 0x8FFF or address:
            raise VuError("0x%X: a DMA tag with an address or flags" % (base + o))
        end = o + 16 + (tag & 0xFFFF) * 16
        out.append("    .dma    " + ids[tag >> 28])
        o += 8
        nops = 0
        while o < end:
            code = word(o)
            op, num, value = code >> 24, code >> 16 & 0xFF, code & 0xFFFF
            rest_empty = end - o <= 12 and not any(data[o:end])
            if code == 0 and not rest_empty:
                nops += 1
                o += 4
                continue
            if op == 0x4A:
                if o % 8 != 4:
                    raise VuError("0x%X: an MPG packet that isn't aligned" % (base + o))
                nops -= 1 if nops else 0  # .mpg puts it there itself
            if nops:
                out.append("    .vif    nop" + (", %d" % nops if nops > 1 else ""))
                nops = 0
            if rest_empty:
                break
            o += 4
            if op == 0x4A:
                count = num or 256
                here = value * 8
                if program and program[-1][1] + 8 == here:
                    out.append("    .mpg")
                else:
                    end_program()
                    out.append("    .mpg    0x%X" % here)
                for i in range(count):
                    program.append((len(out), here + 8 * i, word(o), word(o + 4)))
                    out.append("")
                    o += 8
                out.append("    .endmpg")
            elif op & 0xF0 == 0x60:
                if op & 15 not in formats:
                    raise VuError("unknown UNPACK %08X" % code)
                name, size = formats[op & 15]
                flags = (", top" if value & 0x8000 else "") + (", unsigned" if value & 0x4000 else "")
                out.append("    .unpack %s, 0x%X%s" % (name, value & 0x3FF, flags))
                length = size * (num or 256)
                if size != 16:
                    raise VuError("only v4_32 data is written out")
                for at in range(o, o + length, 16):
                    words = struct.unpack_from("<4I", data, at)
                    text = gif_tag_text(words) if words[0] == 0x8000 else None
                    out.append("    .giftag " + text if text
                               else "    .float  " + ", ".join(float_text(w) for w in words))
                o += length
                out.append("    .endunpack")
            elif op == VIF_CODES["stmask"] and not num and not value:
                out.append("    .stmask 0x%X" % word(o))
                o += 4
            elif op in codes and op != VIF_CODES["stmask"] and not num:
                name = codes[op]
                if name == "stcycl":
                    out.append("    .vif    stcycl, %d, %d" % (value >> 8, value & 255))
                elif name in VIF_NO_VALUE:
                    if value:
                        raise VuError("0x%X: %s with a value" % (base + o, name))
                    out.append("    .vif    " + name)
                else:
                    out.append("    .vif    %s, %s" % (name, number(value)))
            else:
                raise VuError("0x%X: unknown VIF code %08X" % (base + o - 4, code))
        if o > end:
            raise VuError("0x%X: a packet runs over its DMA tag" % (base + o))
        o = end
        out.append("    .enddma")
        end_program()
    return "\n".join(out) + "\n"


# --- The self-test -----------------------------------------------------------------------------------------------

# Words worked out by hand from the published encodings, so that a mistake made in both directions shows.
KNOWN = [
    ("upper", "nop", "", 0x000002FF),
    ("upper", "add.xyzw", "vf1, vf2, vf3", 0x01E31068),
    ("upper", "mulx.xyz", "vf4, vf5, vf6x", 0x01C62918),
    ("upper", "maddaw.xyzw", "acc, vf7, vf0w", 0x01E038BF),
    ("upper", "mulaq.w", "acc, vf3, q", 0x002019FC),
    ("upper", "ftoi4.xy", "vf9, vf10", 0x0189517D),
    ("upper", "clipw.xyz", "vf5, vf5w", 0x01C529FF),
    ("upper", "opmsub.xyz", "vf1, vf2, vf3", 0x01C3106E),
    ("lower", "nop", "", 0x8000033C),
    ("lower", "lq.xyzw", "vf1, 4(vi2)", 0x01E11004),
    ("lower", "sq.w", "vf3, -1(vi4)", 0x02241FFF),
    ("lower", "iaddiu", "vi1, vi2, 0x7FFF", 0x11E117FF),
    ("lower", "iaddi", "vi3, vi3, -1", 0x80031FF2),
    ("lower", "ibne", "vi1, vi2, 0", 0x520117FF),
    ("lower", "div", "q, vf0w, vf5w", 0x81E503BC),
    ("lower", "lqi.xyzw", "vf8, (vi6++)", 0x81E8337C),
    ("lower", "mtir", "vi2, vf3y", 0x80221BFC),
    ("lower", "xgkick", "vi5", 0x80002EFC),
    ("lower", "xtop", "vi1", 0x800106BC),
    ("lower", "fcand", "vi1, 0x3FFFF", 0x2403FFFF),
]


def self_test():
    names = Names()
    for half, name, operands, word in KNOWN:
        ops = [o.strip() for o in operands.split(",")] if operands else []
        got = encode(half, name, ops, names)
        if got != word:
            raise VuError("%s %s gives %08X, not %08X" % (name, operands, got, word))
    rng = random.Random(2000)
    count = 0
    for half, table in INSTRUCTIONS.items():
        for name, bits, operands, dest in table:
            mask = field_mask(half, operands, dest) & (0x07FFFFFF if half == "upper" else 0xFFFFFFFF)
            bits |= fixed_dest(dest)
            for _ in range(200):
                word = bits | rng.getrandbits(32) & mask
                for o in operands:  # there are 16 integer registers
                    shift = {IS: 11, IT: 16, ID: 6, MEM: 11, MEMT: 16, INC_S: 11, DEC_S: 11, AT_S: 11, INC_T: 16,
                             DEC_T: 16}.get(o)
                    if shift:
                        word &= ~(0x10 << shift)
                if dest == "any" and not word >> DEST_SHIFT & 15:
                    continue
                address = 0x2000
                target = lambda n: str(address + 8 + 8 * n)
                mnemonic, text = decode(half, word, target)
                pair = "%s %s   nop" % (mnemonic, text) if half == "upper" else "nop   %s %s" % (mnemonic, text)
                lower, upper = assemble_pair(pair, names, None, address)
                got = upper if half == "upper" else lower
                if got != word or mnemonic.partition(".")[0] != name:
                    raise VuError("%08X is '%s %s', and that is %08X" % (word, mnemonic, text, got))
                count += 1
    for word in (0x3F800000, 0xBF000000, 0x3DE38E39, 0x7F7FFFFF, 0x00000001, 0x80000000, 0x7FC00000, 0xFF800000):
        if float_word(float_text(word)) != word:
            raise VuError("the float %08X comes back as another" % word)
    # Words that mean nothing have to be refused
    for half, word in (("upper", 0x30), ("upper", 0x3FF), ("upper", 0x06000000), ("lower", 0x04000000),
                       ("lower", 0x80000000), ("lower", 0x8000037C), ("lower", 0x10110000), ("lower", 0x40010000)):
        try:
            text = decode(half, word)
        except VuError:
            continue
        raise VuError("%08X should be unknown, not %s" % (word, text))
    # A file with every directive, there and back
    text = """
        .global chain
    chain:
        .dma    ret
        .vif    stcycl, 4, 4
        .stmask 0
        .vif    base, 7
        .mpg    0
        .entry  start
    start:
        nop                                 xtop        vi1
        add.xyz     vf1, vf2, vf3           b           done
        nop                                 loi         0.5
        .endmpg
        .mpg
    done:
        nop[e]                              nop
        nop                                 ibne        vi1, vi0, start
        .endmpg
        .unpack v4_32, 0x2F
        .giftag nloop=0, eop=1, prim=0x56, flg=packed, regs=st rgbaq xyz2 st xyz2
        .float  1.0, 0.5, 0.0, -2.0
        .endunpack
        .enddma
        .space  0x10
    """
    a = Assembler()
    a.lines([(line, ("self-test", i)) for i, line in enumerate(text.split("\n"), 1)])
    data = a.finish()
    source = disassemble(data, 0, {0: "chain"}, {("chain", 0): "start"})
    b = Assembler()
    b.lines([(line, ("disassembled", i)) for i, line in enumerate(source.split("\n"), 1)])
    if b.finish() != data or a.exports != b.exports or a.exports != [("start", "entry", 0), ("chain", "global", 0)]:
        raise VuError("the test program doesn't come back the same:\n" + source)
    print("vuasm: %d instructions, %d encodings there and back, %d known words, the directives: all right"
          % (sum(len(t) for t in INSTRUCTIONS.values()), count, len(KNOWN)))


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("source", nargs="?")
    p.add_argument("-o", "--out")
    p.add_argument("--bin")
    p.add_argument("--depfile")
    p.add_argument("--compare")
    p.add_argument("--listing", action="store_true")
    p.add_argument("--disassemble", action="store_true")
    p.add_argument("--base", type=lambda x: int(x, 0), default=0)
    p.add_argument("--label", action="append", default=[], help="address=name")
    p.add_argument("--entry", action="append", default=[], help="chain:micro address=name")
    p.add_argument("--self-test", action="store_true")
    args = p.parse_args()
    try:
        if args.self_test:
            self_test()
            return
        if not args.source:
            p.error("a file is wanted")
        if args.disassemble:
            labels = {int(x.split("=")[0], 0): x.split("=")[1] for x in args.label}
            entries = {}
            for x in args.entry:
                where, name = x.split("=")
                entries[(where.split(":")[0], int(where.split(":")[1], 0))] = name
            data = open(args.source, "rb").read()
            sys.stdout.write(disassemble(data, args.base, labels, entries))
            return
        a = assemble_file(args.source)
    except VuError as e:
        sys.exit("vuasm: %s" % e)
    if args.out:
        write_gas(a, args.source, args.out)
        if args.depfile:
            with open(args.depfile, "w", encoding="utf-8") as f:
                f.write("%s: %s\n" % (args.out, " ".join(a.files)))
    if args.bin:
        with open(args.bin, "wb") as f:
            f.write(a.data)
    if args.listing:
        for offset, address, lower, upper, text, where in a.listing:
            print("%05X %04X  %08X %08X  %s" % (offset, address, upper, lower, text))
    if args.compare:
        raw = open(args.compare, "rb").read()
        if raw == a.data:
            print("the same %d bytes" % len(raw))
        else:
            at = next((i for i, (x, y) in enumerate(zip(raw, a.data)) if x != y), min(len(raw), len(a.data)))
            line = next((x for x in a.listing if x[0] <= at < x[0] + 8), None)
            sys.exit("different from offset 0x%X on (%d bytes against %d)%s"
                     % (at, len(a.data), len(raw), " at %s:%d" % line[5] if line else ""))


if __name__ == "__main__":
    main()
