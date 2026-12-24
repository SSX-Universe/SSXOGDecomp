#!/usr/bin/env python3
"""Prints RTL from a GCC dump in a compact form, one instruction per line, to compare insn order and lifetimes
between our build and a variant without reading the raw dump.

    scripts/rtl_block.py rtl_dumps/tu_00135AC0.cc.lreg updateImplicit --block 3
        one basic block of a function, compacted (pseudo N prints as rN:MODE)
    scripts/rtl_block.py rtl_dumps/tu_00135AC0.cc.lreg updateImplicit --regs 193 227
        every basic block of the function as a one-line list of insns, marking the ones that touch the given
        pseudos, with which of them are live on entry

Make the dumps with scripts/rtl_dump.sh (for example "-dS -dl -dg"). The function argument is a regex matched
against the ";; Function" header."""
import re, sys


def function_lines(path, fn):
    text = open(path, errors="replace").read()
    m = re.search(r"^;; Function [^\n]*(?:%s)[^\n]*\n(.*?)(?=^;; Function |\Z)" % fn, text, re.S | re.M)
    if not m:
        sys.exit("no function matching %r in %s" % (fn, path))
    return m.group(1).split("\n")


def compact(text):
    t = re.sub(r"\(insn_list.*?\(nil\)\)+", "", text)
    t = re.sub(r"\(const_double:SF \(const_int 0 \[0x0\]\) -?\d+ \[0x[0-9a-f]+\] 0 \[0x0\] \[([^\]]+)\]\)", r"<\1>", t)
    t = re.sub(r"\(const_double:SF \(cc0\) 0 \[0x0\] 0 \[0x0\] \[0\]\)", "<0.0>", t)
    t = re.sub(r"\(reg(/\w)*:(\w+) (\d+)( [^)]*)?\)", r"r\3:\2", t)
    return re.sub(r"\s+", " ", t)


def blocks(lines):
    out = []
    cur = None
    for l in lines:
        m = re.match(r";; Start of basic block (\d+), registers live: (.*)", l)
        if m:
            cur = {"n": int(m.group(1)), "live": m.group(2).split(), "insns": []}
            out.append(cur)
            continue
        if l.startswith(";; End of basic block"):
            cur = None
            continue
        if cur is None:
            continue
        m = re.match(r"\((insn|call_insn|jump_insn|note)\S* (\d+) ", l)
        if m:
            cur["insns"].append([m.group(1), m.group(2), l])
        elif cur["insns"] and l.strip():
            cur["insns"][-1][2] += " " + l.strip()
    return out


def main():
    a = sys.argv[1:]
    if len(a) < 4 or a[2] not in ("--block", "--regs"):
        sys.exit(__doc__)
    path, fn, mode, rest = a[0], a[1], a[2], a[3:]
    bbs = blocks(function_lines(path, fn))
    if mode == "--block":
        want = int(rest[0])
        for b in bbs:
            if b["n"] == want:
                print(";; block %d, live on entry: %s" % (b["n"], " ".join(b["live"])))
                for kind, num, body in b["insns"]:
                    if kind != "note":
                        print(compact(body)[:330])
                return
        sys.exit("no block %d" % want)
    for b in bbs:
        marks = []
        for kind, num, body in b["insns"]:
            if kind == "note":
                continue
            tag = "".join("*" + r for r in rest if re.search(r"reg(/\w)*:\w+ %s\)" % r, body))
            marks.append(kind[0] + num + tag)
        live = [r for r in rest if r in b["live"]]
        print("bb %d (%d insns) live: %s | %s" % (b["n"], len(marks), " ".join(live) or "-", " ".join(marks)))


if __name__ == "__main__":
    main()
