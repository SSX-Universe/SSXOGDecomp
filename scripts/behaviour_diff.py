#!/usr/bin/env python3
"""Find near-matches that may BEHAVE differently from retail, not only be scheduled or allocated differently.

    python3 scripts/behaviour_diff.py <unit> [<mangled symbol>...]   full lists for a unit's non-matching functions
    python3 scripts/behaviour_diff.py --all                          one line per suspicious function, all units

Compares, without regard to order or registers, what the two sides do: the functions called, indirect calls, the
offsets of loads and stores, and the constants used. A call or an offset that only one side has is worth reading
against the assembly; a function with nothing listed differs only in order, registers or spills. It is a hint, not a
proof: a different but equal computation is listed too, and two swapped arguments are not. Stack slots, $gp-relative
data and branch targets are left out. Run from the repo root; it builds what is out of date first.
"""
import collections, concurrent.futures, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_func
import match_rules
import matching_report

SHIFTS = ("sll", "sra", "srl", "dsll", "dsrl", "dsra")


def norm(row):
    """(kind, text) of one instruction, or None when it says nothing about behaviour."""
    row = row.strip()
    if not row:
        return None
    op, _, a = row.partition(" ")
    a = a.strip()
    if op in ("jal", "j"):
        if op == "j" and re.fullmatch(r"-?(0x)?[0-9a-fA-F]+", a):
            return None
        addr = match_rules._call_address(a)
        return "call", ("0x%08X" % addr) if isinstance(addr, int) else a
    if op == "jalr":
        return "call", "indirect"
    if re.search(r"\bsp\b", a) or "gp" in a or ".lit4" in a:
        return None
    m = re.match(r"\S+, (.*)\((\w+)\)$", a)
    if m and op[0] in "ls":
        return None if m[1].startswith("%") else ("mem", f"{op} {m[1]}")
    last = a.split(", ")[-1]
    if op in ("ori", "li", "slti", "sltiu", "andi", "xori") + SHIFTS or \
            op in ("addiu", "daddiu", "lui") and not last.startswith("%"):
        return "const", f"{op} {last}"
    return None


def names():
    out = {}
    for f in ("config/symbol_addrs.txt", "config/lib_symbol_addrs.txt"):
        for l in open(f):
            m = re.match(r"(\S+) = 0x([0-9A-Fa-f]+);", l)
            if m:
                out["0x%08X" % int(m[2], 16)] = m[1]
    return out


def judge(unit):
    """[(symbol, percent, {kind: (retail only, ours only)})] of a unit's functions that differ."""
    data = matching_report.diff_unit(unit)
    if not data:
        return unit["name"], None
    right = {s["name"]: s for s in data.get("right", {}).get("symbols", []) if s.get("kind") == "SYMBOL_FUNCTION"}
    statics = match_rules.local_statics(unit["base_path"])
    out = []
    ann = check_func.annotations(unit)[0]
    for l in data["left"]["symbols"]:
        if l["name"] in ann:
            continue                    # judged (and its differences printed) by check_func.py
        r = right.get(l["name"])
        if l.get("kind") != "SYMBOL_FUNCTION" or not r or not r.get("instructions"):
            continue
        matched, pct, _ = match_rules.compare(l, r, statics)
        if matched:
            continue
        sides = []
        for s in (l, r):
            c = collections.defaultdict(collections.Counter)
            for text, _ in match_rules.rows(s):
                n = norm(text)
                if n:
                    c[n[0]][n[1]] += 1
            sides.append(c)
        a, b = sides
        out.append((l["name"], pct, {k: (a[k] - b[k], b[k] - a[k]) for k in ("call", "mem", "const")}))
    return unit["name"], out


def main():
    args = [x for x in sys.argv[1:] if not x.startswith("--")]
    everything = "--all" in sys.argv
    if everything == bool(args):
        sys.exit(__doc__)
    units = [u for u in matching_report.load_units() if os.path.exists(u.get("base_path") or "")]
    if args:
        units = [u for u in units if u["name"] == args[0]] or sys.exit(f"no unit {args[0]}")
    matching_report.build_objects(units)      # stale objects would show old results
    known = names()

    def show(c):
        return ", ".join(f"{known.get(k, k)}" + (f" x{n}" if n > 1 else "") for k, n in sorted(c.items())) or "-"
    total = calls = 0
    with concurrent.futures.ThreadPoolExecutor(4) as ex:
        results = list(ex.map(judge, units))
    for name, rows in results:
        for sym, pct, d in rows or []:
            if args[1:] and sym not in args[1:]:
                continue
            total += 1
            lost, extra = d["call"]
            calls += bool(lost or extra)
            if everything:
                if lost or extra:
                    print(f"{pct:5.1f}%  {name}  {sym}\n        retail only: {show(lost)}\n        ours only:   {show(extra)}")
                continue
            print(f"{pct:5.1f}%  {sym}")
            for k, title in (("call", "calls"), ("mem", "offsets"), ("const", "constants")):
                if d[k][0] or d[k][1]:
                    print(f"        {title}: retail only {show(d[k][0])} | ours only {show(d[k][1])}")
    print(f"{total} functions differ; {calls} of them call something the other side doesn't")


if __name__ == "__main__":
    main()
