#!/usr/bin/env python3
"""Shows why GCC put the instructions of a block in the order they have: the scheduler's own trace, compacted.

    scripts/sched_trace.py <unit> <mangled symbol> [text ...]     the blocks whose instructions contain every text
    options: --after    the pass after register allocation (sched2) instead of the one before it (sched1)
             --ready    the ready list at each step as well
             --form file.py --put NAME    a form of scripts/variants.py's slots instead of the source

One line per instruction, in the order the pass chose: its number in the function (the order of the source, after the
earlier passes), its priority, what it sets, and the registers that die or have a constant's value there. Texts are
matched on those lines, for example 'r105:SF' or 'symbol_ref'. docs/problematic_functions.md says how to read it."""
import argparse, os, re, runpy, shutil, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from variants import Function

TRACE = ["-dS", "-dR", "-fsched-verbose-5"]


def dumps(function, body=None, flags=TRACE):
    """{pass: dump} of one form of the function's file. The compiler writes them beside where it runs."""
    before = set(os.listdir("."))
    run, _, d = function.run(function.before + (body or function.body) + "#endif\n", flags)
    shutil.rmtree(d, ignore_errors=True)
    out, base = {}, os.path.basename(function.src).rsplit(".", 1)[0] + ".cc."
    for name in set(os.listdir(".")) - before:
        if name.startswith(base):
            out[name[len(base):]] = open(name, errors="replace").read()
            os.remove(name)
    if run.returncode:
        sys.exit(run.stderr[-1500:])
    return out


def section(dump, function):
    """The function's part of a dump (they are headed with the C++ name)."""
    parts = [p for p in re.split(r"(?m)^(?=;; Function )", dump) if p.startswith(";; Function") and function.key[:-1] in p.split("\n")[0]]
    if not parts:
        sys.exit("%s is not in the dump" % function.key)
    return parts[-1]


def instructions(text):
    """{number: (what it does, notes)}"""
    out = {}
    for m in re.finditer(r"(?ms)^\((?:insn|call_insn|jump_insn)[^\d]*(\d+) .*?(?=^\(|^;;|\Z)", text):
        s = re.sub(r"/[a-z]+", "", re.sub(r"\s+", " ", m[0]))
        s = re.sub(r"\(reg:(\w+) (\d+)( \$?\w+)?\)", lambda q: (q[3].strip() if q[3] else "r" + q[2]) + ":" + q[1], s)
        s = re.sub(r"\(const_int (-?\d+) \[[^\]]*\]\)", r"\1", s)
        s = re.sub(r"\(const_double:SF.*?\[0x(\w+)\]\s*\)", r"<\1>", s)
        does = re.search(r"\((?:set|parallel|call|use|clobber).*?(?= -?\d+ (?:\{|\(nil|\(insn_list))", s)
        notes = ["%s %s" % n for n in re.findall(r"REG_(\w+) (r?\w+:?\w*)", s) if n[0] in ("DEAD", "EQUIV", "UNUSED")]
        out[int(m[1])] = (does[0] if does else s)[:110], " ".join(notes)
    return out


def blocks(text):
    """[(block's heading, {instruction: priority}, [instruction in the order chosen], trace)]"""
    out = []
    for b in re.split(r"(?m)^;;\s+-- basic block ", text)[1:]:
        priority = {int(m[1]): int(m[2]) for m in re.finditer(r"(?m)^;;\s+(\d+)\s+-?\d+\s+-?\d+\s+-?\d+\s+(\d+)\s+\d+ ", b)}
        out.append((b.split(" ")[0], priority, [int(x) for x in re.findall(r"scheduling insn <<<(\d+)", b)], b))
    return out


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("unit")
    p.add_argument("symbol")
    p.add_argument("text", nargs="*")
    p.add_argument("--after", action="store_true")
    p.add_argument("--ready", action="store_true")
    p.add_argument("--form")
    p.add_argument("--put")
    a = p.parse_args()
    f = Function(a.unit, a.symbol)
    body = None
    if a.form:
        slots = runpy.run_path(a.form)["SLOTS"]
        body = f.edit([(old, new[int(c) - 1]) for c, (old, new) in zip(a.put.split("."), slots) if int(c)])
    show(f, body, a.text, "sched2" if a.after else "sched", a.ready)


def show(f, body=None, contains=(), which="sched", ready=False):
    text = section(dumps(f, body)[which], f)
    known = instructions(text)
    for name, priority, order, trace in blocks(text):
        rows = [(i, priority.get(i, 0)) + known.get(i, ("?", "")) for i in order]
        if all(any(c in r[2] for r in rows) for c in contains):
            print("== block %s, %s" % (name, which))
            for r in rows:
                print("%5d p%-3d %-112s %s" % r)
            if ready:
                print("\n".join(l for l in trace.split("\n") if "Ready list (t" in l))


if __name__ == "__main__":
    main()
