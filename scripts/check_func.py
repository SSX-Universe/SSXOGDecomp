#!/usr/bin/env python3
"""Rebuild one unit and diff one function against the retail code with objdiff.

Usage (from the repo root, venv active, after `python3 configure.py -c -o`):
    python3 scripts/check_func.py <unit> <mangled symbol> [--quiet]
    python3 scripts/check_func.py --unit <unit>     every decompiled function of the unit, one line each
                                                    (use it after a shared-header edit to catch regressions)

<unit> is the objdiff unit name, i.e. the src path without `.cpp` (e.g. `main/gamemode`).
<mangled symbol> is the name used in INCLUDE_ASM (e.g. `getMode__C12cGameModeMan`).

Prints MATCH, or the objdiff match percentage plus a side-by-side listing (target = retail on the left,
current = your C++ on the right) with the rows objdiff marks as different flagged `!!`.
A function whose only differences are the retail alignment nop after it, or the name of a data
symbol (retail D_XXXXXXXX vs. data your C++ defines, e.g. a static table), counts as a MATCH, unless that data
is a string literal, a float constant or a member-function pointer whose contents differ from retail.
All the rules are in the docstring of scripts/match_rules.py.
Branch targets print as section offsets, so they can differ between the columns without being a diff.
Exit status 0 only on a MATCH.
"""
import json, os, re, subprocess, sys, tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match_rules
import check_strings
import check_pmfs

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OBJDIFF = os.path.join(ROOT, "tools", "objdiff", "objdiff-cli")


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    quiet = "--quiet" in sys.argv
    whole_unit = "--unit" in sys.argv
    if whole_unit and len(args) == 1:
        unit_name, symbol = args[0], None
    elif len(args) == 2 and not whole_unit:
        unit_name, symbol = args
    else:
        sys.exit(__doc__)
    os.chdir(ROOT)

    units = {u["name"]: u for u in json.load(open("objdiff.json"))["units"]}
    unit = units.get(unit_name)
    if unit is None:
        sys.exit(f"no unit '{unit_name}' in objdiff.json (run `python3 configure.py -c -o` after adding a cpp segment)")

    # Always recompile the C++ object: build.ninja's header dependencies are those of the last configure, so a
    # change to a newly included header would otherwise be missed.
    if os.path.exists(unit["base_path"]):
        os.remove(unit["base_path"])
    build = subprocess.run(["ninja", unit["target_path"], unit["base_path"]], capture_output=True, text=True)
    if build.returncode != 0:
        print(build.stdout[-6000:], build.stderr[-3000:])
        sys.exit("build failed")

    with tempfile.NamedTemporaryFile(suffix=".json", delete=False) as fh:
        out = fh.name
    cmd = [OBJDIFF, "diff", "-p", ".", "-u", unit_name, "-o", out, "--format", "json"]
    res = subprocess.run(cmd + ([symbol] if symbol else []), capture_output=True, text=True)
    if res.returncode != 0:
        print(res.stdout, res.stderr)
        sys.exit("objdiff failed")
    data = json.load(open(out))
    os.unlink(out)

    if symbol is None:
        sys.exit(check_unit(data, unit))

    def find(side):
        for s in data[side]["symbols"]:
            if s["name"] == symbol:
                return s
        return None

    left, right = find("left"), find("right")
    if left is None:
        sys.exit(f"{symbol} not found in the target object (check the INCLUDE_ASM name)")
    if right is None:
        print(f"{symbol}: MISSING from your build (is the SKIP_ASM definition there, with the same mangled name?)")
        names = sorted(s["name"] for s in data["right"]["symbols"] if s.get("kind") == "SYMBOL_FUNCTION")
        print("functions your build defines:", ", ".join(names))
        sys.exit(1)

    matched, pct, notes = match_rules.compare(left, right, match_rules.local_statics(unit["base_path"]))
    # A MATCH can still hide a wrong string literal: data names aren't compared, so check the bytes.
    secs = check_strings.sections(unit["base_path"])
    retail = open(check_strings.ELF, "rb").read()
    wrong = check_strings.wrong_literals(left, right, secs, retail)
    if wrong:
        matched = False
        notes = ["WRONG STRING LITERAL: " + "; ".join(wrong)] + notes
    # ...and a wrong float constant: $gp-relative .lit4 loads are only compared by name.
    wrongf = check_strings.wrong_floats(left, right, secs, retail)
    if wrongf:
        matched = False
        notes = ["WRONG FLOAT CONSTANT: " + "; ".join(wrongf)] + notes
    # ...and a member-function pointer naming the wrong function: pmf constants are data too.
    wrongp = check_pmfs.wrong_pmfs(left, right, check_pmfs.Obj(unit["base_path"]), retail)
    if wrongp:
        matched = False
        notes = ["WRONG MEMBER FUNCTION POINTER: " + "; ".join(wrongp)] + notes
    lr, rr = match_rules.rows(left), match_rules.rows(right)
    note = f" ({'; '.join(notes)})" if notes else ""
    print(f"{symbol}: {'MATCH' if matched else f'{pct:.2f}%'}{note}  (target {left.get('size')} bytes, current {right.get('size')} bytes)")
    if matched or quiet:
        sys.exit(0 if matched else 1)

    for i in range(max(len(lr), len(rr))):
        a, ka = lr[i] if i < len(lr) else ("", "")
        b, kb = rr[i] if i < len(rr) else ("", "")
        mark = "!!" if ka or kb else "  "
        print(f"{mark} {i * 4:4X}  {a:<42} | {b}")
    sys.exit(1)


NOT_A_FUNCTION = re.compile(r"^(D_[0-9A-F]{8}|jtbl_[0-9A-F]{8}|lit_|\.?L[0-9A-F]{8}$)")


def judge_unit(data, unit):
    """Every function of the retail object, judged: a list of (name, size in bytes, status, percent, warnings).
    status is "match", "partial" (the C++ defines it and it differs) or "stub" (only its INCLUDE_ASM so far).
    One set of rules for `check_func.py --unit` and scripts/matching_report.py."""
    right = {s["name"]: s for s in data.get("right", {}).get("symbols", []) if s.get("kind") == "SYMBOL_FUNCTION"}
    have_base = bool(unit.get("base_path")) and os.path.exists(unit["base_path"])
    secs = check_strings.sections(unit["base_path"]) if have_base else None
    obj = check_pmfs.Obj(unit["base_path"]) if have_base else None
    retail = open(check_strings.ELF, "rb").read() if have_base else None
    statics = match_rules.local_statics(unit["base_path"]) if have_base else None
    out = []
    for left in data["left"]["symbols"]:
        if left.get("kind") != "SYMBOL_FUNCTION" or NOT_A_FUNCTION.match(left["name"]):
            continue
        size = int(left.get("size") or 0)
        r = right.get(left["name"])
        if r is None or not r.get("instructions"):
            out.append((left["name"], size, "stub", None, []))
            continue
        matched, pct, _ = match_rules.compare(left, r, statics)
        warnings = []
        if matched and check_strings.wrong_literals(left, r, secs, retail):
            matched = False
            warnings.append(f"WRONG STRING LITERAL in {left['name']} (see check_strings.py)")
        if matched and check_pmfs.wrong_pmfs(left, r, obj, retail):
            matched = False
            warnings.append(f"WRONG MEMBER FUNCTION POINTER in {left['name']} (see check_pmfs.py)")
        out.append((left["name"], size, "match" if matched else "partial", pct, warnings))
    return out


def check_unit(data, unit):
    """Prints every function the C++ defines that also exists in the retail object. Returns the exit status."""
    total = matched_count = 0
    for name, _, status, pct, warnings in judge_unit(data, unit):
        if status == "stub":
            continue
        total += 1
        for w in warnings:
            print(w)
        matched_count += status == "match"
        print(f"{'MATCH ' if status == 'match' else f'{pct:5.1f}%'}  {name}")
    print(f"{matched_count} of {total} decompiled functions match")
    return 0 if matched_count == total else 1


if __name__ == "__main__":
    main()
