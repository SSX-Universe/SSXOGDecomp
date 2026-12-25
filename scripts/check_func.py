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

Functions whose code is right but whose name cannot be (docs/notes/tricky_differences.md, point 200) name the
compiled symbol on the line after their stub:
    INCLUDE_ASM("<unit>", <retail name>);
    // compiled as: <symbol>
The retail function is then compared with <symbol> of the same compiled object, with every literal check and with
match_rules.compare_copy (every call and address must be the same one). Allowed only for
  - a destructor copy (`_$_...`), or
  - a static initialiser (`_GLOBAL_$I$...`) of a unit whose retail object has no other function,
where <symbol> is emitted by the unit's own C++, has no retail function of its own in the unit and is named by one
stub only. A file with no global of its own gets an initialiser name with a random tail, different at every
compile: there `_GLOBAL_$I$*` stands for the object's one static initialiser. Anything else is an error (shown, and
the stub is not counted); different code is a non-match.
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
    ann, ann_errors = annotations(unit)
    res = subprocess.run(cmd + ([symbol] if symbol and symbol not in ann else []), capture_output=True, text=True)
    if res.returncode != 0:
        print(res.stdout, res.stderr)
        sys.exit("objdiff failed")
    data = json.load(open(out))
    os.unlink(out)

    if symbol is None:
        sys.exit(check_unit(data, unit))

    if symbol in ann:
        row = next((r for r in judge_unit(data, unit) if r[0] == symbol), None)
        if row is None:
            sys.exit(f"{symbol} not found in the target object (check the INCLUDE_ASM name)")
        for w in row[4]:
            print(w)
        _, size, status, pct, _ = row
        if status == "match":
            print(f"{symbol}: MATCH (compiled as {ann[symbol]})  (target {size} bytes)")
            sys.exit(0)
        print(f"{symbol}: {'NOT ACCEPTED' if pct is None else f'{pct:.2f}%'} (compiled as {ann[symbol]})")
        sys.exit(1)
    for e in ann_errors:
        print(e)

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


STUB_LINE = r'INCLUDE_ASM(?:_FILE)?\("[^"]+",\s*(?:[^,)\s]+,\s*)?([^,)\s]+)\);[ \t]*\n'
NOTE = re.compile(r"^[ \t]*//[ \t]*compiled as\b.*$", re.M | re.I)
ANNOTATION = re.compile("^" + STUB_LINE + r"// compiled as: (\S+)[ \t]*$", re.M)


def annotations(unit):
    """({retail name: compiled symbol}, [errors]) from the unit's `// compiled as:` lines."""
    path = unit.get("metadata", {}).get("source_path") or f"src/{unit['name']}.cpp"
    if not os.path.exists(os.path.join(ROOT, path)):
        path = path[:-4] + ".c"
    path = os.path.join(ROOT, path)
    if not unit.get("base_path") or not os.path.exists(path):
        return {}, []
    text = open(path, errors="replace").read().replace("\r\n", "\n")
    out, errors, used = {}, [], 0
    for m in ANNOTATION.finditer(text):
        used += 1
        if m.group(1) in out:
            errors.append(f"BAD ANNOTATION: {m.group(1)} is annotated twice")
        out[m.group(1)] = m.group(2)
    if len(NOTE.findall(text)) != used:
        errors.append(f"BAD ANNOTATION in {unit['name']}: a `compiled as` line that is not `// compiled as: <symbol>` "
                      "on the line after an INCLUDE_ASM")
    return out, errors


def _annotation_problem(name, symbol, ann, retail_names, right):
    """Why the rules don't allow stub `name` to be compiled as `symbol`, or None."""
    if symbol.startswith("_GLOBAL_$I$"):
        if symbol == "_GLOBAL_$I$*":
            found = [n for n in right if n.startswith("_GLOBAL_$I$")]
            if len(found) != 1:
                return f"the object has {len(found)} static initialisers, not one"
            symbol = found[0]
        if len(retail_names) != 1:
            return "a static initialiser can only be annotated in a unit that has nothing else"
    elif not symbol.startswith("_$_"):
        return "only a destructor (_$_...) or a static initialiser (_GLOBAL_$I$...) can be annotated"
    if symbol not in right or not right[symbol].get("instructions"):
        return "the unit's C++ does not emit that symbol"
    if symbol in retail_names:
        return "that symbol has a retail function of its own in this unit"
    if list(ann.values()).count(symbol) > 1:
        return "two stubs name that symbol"
    if name in right:
        return "the C++ already defines this function under its own name"
    return None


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
    ann, ann_errors = annotations(unit)
    retail_names = [s["name"] for s in data["left"]["symbols"]
                    if s.get("kind") == "SYMBOL_FUNCTION" and not NOT_A_FUNCTION.match(s["name"])]
    ann_errors += [f"BAD ANNOTATION: {n} is not a function of {unit['name']}" for n in ann if n not in retail_names]
    for left in data["left"]["symbols"]:
        if left.get("kind") != "SYMBOL_FUNCTION" or NOT_A_FUNCTION.match(left["name"]):
            continue
        size = int(left.get("size") or 0)
        if left["name"] in ann:
            symbol = ann[left["name"]]
            why = _annotation_problem(left["name"], symbol, ann, retail_names, right) if have_base else \
                "no compiled object"
            compiled = symbol
            if symbol == "_GLOBAL_$I$*" and not why:
                compiled = next(n for n in right if n.startswith("_GLOBAL_$I$"))
            if why:
                out.append((left["name"], size, "stub", None,
                            [f"BAD ANNOTATION: {left['name']} compiled as {symbol}: {why}"]))
                continue
            r = right[compiled]
            matched, pct, notes = match_rules.compare_copy(left, r, statics)
            warnings = []
            for wrong, what in ((check_strings.wrong_literals(left, r, secs, retail), "STRING LITERAL"),
                                (check_strings.wrong_floats(left, r, secs, retail), "FLOAT CONSTANT"),
                                (check_pmfs.wrong_pmfs(left, r, obj, retail), "MEMBER FUNCTION POINTER")):
                if wrong:
                    matched = False
                    warnings.append(f"WRONG {what} in {left['name']} (compiled as {symbol})")
            if not matched:
                warnings += [f"{left['name']} compiled as {symbol}: {n}" for n in notes[:4]]
                pct = min(pct, 99.9)
            out.append((left["name"], size, "match" if matched else "partial", pct, warnings))
            continue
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
    if ann_errors:                      # reported with the unit's first function so that every caller shows them
        if out:
            out[0] = out[0][:4] + (out[0][4] + ann_errors,)
    return out


def check_unit(data, unit):
    """Prints every function the C++ defines that also exists in the retail object. Returns the exit status."""
    total = matched_count = bad = 0
    ann = annotations(unit)[0]
    for name, _, status, pct, warnings in judge_unit(data, unit):
        for w in warnings:
            print(w)
            bad += w.startswith("BAD ANNOTATION")
        if status == "stub":
            continue
        total += 1
        matched_count += status == "match"
        note = f"  (compiled as {ann[name]})" if name in ann else ""
        print(f"{'MATCH ' if status == 'match' else f'{pct:5.1f}%'}  {name}{note}")
    print(f"{matched_count} of {total} decompiled functions match")
    return 0 if matched_count == total and not bad else 1


if __name__ == "__main__":
    main()
