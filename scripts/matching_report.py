#!/usr/bin/env python3
"""Writes MATCHING.md (the status of every split function) and docs/progress.svg (the progress graphic).

    python3 scripts/matching_report.py [--no-build] [--check] [--quiet]

Run from the repo root with the venv active, after `python3 configure.py -c -a` (objdiff.json and build.ninja must
exist). Ported from the SSX 3 decomp's scripts/matching_report.py, without that project's data, name and file
figures (this game has no data split yet).

Every unit that has a source file is diffed with objdiff (obj/target against obj/current) and every function of
the retail object is judged by check_func.judge_unit, the code behind `check_func.py --unit`, so the two can't
disagree:
  MATCH     the C++ compiles to retail's instructions (scripts/match_rules.py)
  NN.N%     has C++ under `#ifdef SKIP_ASM` that differs; the figure is objdiff's score
  stub      only its INCLUDE_ASM so far
  assembly  written in assembly by EA (config/handwritten_asm.txt): not counted, as in SSX 3's decomp
  MATCH (compiled as <symbol>)   a `// compiled as:` stub (see check_func.py): the code is retail's, the name can't be
Before diffing, the objects are brought up to date with one `ninja` call over every unit's two objects
(`--no-build` skips it and trusts what is in obj/). The full link is not run: the "Full link" row compares
out/SLUS_200.95 with the disc file as they are (scripts/verify_build.sh makes it).

  --check   write nothing; exit 1 if MATCHING.md would change (apart from its date)
  --quiet   only the summary line

The pre-commit hook (scripts/hooks/pre-commit) runs this on main for commits that touch src/, include/ or config/.
A whole report takes a few seconds, so it always covers every unit.
"""
import datetime
import glob
import hashlib
import json
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_func
import data_report
import vuasm
import name_progress

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OBJDIFF = os.path.join(ROOT, "tools", "objdiff", "objdiff-cli")
OUTPUT = os.path.join(ROOT, "MATCHING.md")
HANDWRITTEN = os.path.join(ROOT, "config", "handwritten_asm.txt")
GRAPHIC = os.path.join(ROOT, "docs", "progress.svg")
TARGET = "SLUS_200.95"
TARGET_SHA1 = "72d85fcefffc2bcaa1eeacbc02a8965ababb6e92"
TEXT_SIZE = 0x16A258                # .text of SLUS_200.95 (readelf -S), 0x00100000-0x0026A258
GHIDRA_FUNCTIONS = "about 4,800"    # the Ghidra server's count for the whole of .text


def vu_programs():
    """The table's row about the vector units' programs: the bytes of .vutext that src/render/vu makes, and how many of
    the programs are annotated and not just listed (a listing says so in its first line)."""
    main = os.path.join(ROOT, "src", "render", "vu", "vutext.vu")
    size = len(vuasm.assemble_file(main).data)
    programs = [p for p in sorted(glob.glob(os.path.join(os.path.dirname(main), "*.vu")))
                if re.search(r"^\s*\.dma[\s\S]*^\s*\.mpg", open(p, encoding="utf-8").read(), re.M)]
    listings = [p for p in programs if open(p, encoding="utf-8").readline().startswith("; A listing")]
    return (f"| Vector unit programs | {size:,} of 54,944 bytes of `.vutext` from source (`src/render/vu`); "
            f"{len(programs) - len(listings)} of {len(programs)} programs annotated |")


def load_units():
    return json.load(open(os.path.join(ROOT, "objdiff.json")))["units"]


def build_objects(units):
    """One ninja call for both objects of every unit that has a source file."""
    paths = []
    for u in units:
        if u.get("base_path"):
            paths += [u["target_path"], u["base_path"]]
    res = subprocess.run(["ninja"] + paths, cwd=ROOT, capture_output=True, text=True)
    if res.returncode != 0:
        print(res.stdout[-6000:], res.stderr[-3000:], file=sys.stderr)
        sys.exit("matching_report: ninja failed; fix the build (or pass --no-build to report on the objects as they are)")


def diff_unit(unit):
    """objdiff's JSON for one unit, or None (object missing, objdiff failed)."""
    if not os.path.exists(os.path.join(ROOT, unit["target_path"])):
        return None
    if unit.get("base_path") and not os.path.exists(os.path.join(ROOT, unit["base_path"])):
        return None
    fd, out = tempfile.mkstemp(suffix=".json")
    os.close(fd)
    try:
        cmd = [OBJDIFF, "diff", "-1", unit["target_path"]]
        if unit.get("base_path"):
            cmd += ["-2", unit["base_path"]]
        res = subprocess.run(cmd + ["-o", out, "--format", "json"], cwd=ROOT, capture_output=True, text=True)
        if res.returncode != 0:
            return None
        return json.load(open(out))
    except (OSError, ValueError):
        return None
    finally:
        if os.path.exists(out):
            os.unlink(out)


def collect(units):
    """({unit: [(name, size, status, percent, warnings)]} for the units with a source file, in objdiff.json's order,
    [units that could not be diffed], functions and bytes of the asm segments that have no source file)."""
    os.chdir(ROOT)                  # check_func's helpers open the unit's objects by relative path
    code_units = [u for u in units if not u["name"].startswith("data/")]
    with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as pool:
        diffs = list(pool.map(diff_unit, code_units))
    by_unit, failed, asm_funcs, asm_bytes = {}, [], 0, 0
    for u, data in zip(code_units, diffs):
        if data is None:
            failed.append(u["name"])
            continue
        rows = check_func.judge_unit(data, u)
        if u.get("base_path"):
            by_unit[u["name"]] = rows
        else:
            asm_funcs += len(rows)
            asm_bytes += sum(r[1] for r in rows)
    return by_unit, failed, asm_funcs, asm_bytes


def mark_handwritten(by_unit):
    """The same rows, with the status "asm" for the functions of config/handwritten_asm.txt."""
    lines = [l.split(None, 1) for l in open(HANDWRITTEN, encoding="utf-8") if l.strip() and not l.startswith("#")]
    left = {l[0] for l in lines}
    listed = frozenset(left)
    out = {}
    for unit, rows in by_unit.items():
        out[unit] = [(r[0], r[1], "asm", *r[3:]) if r[0] in listed else r for r in rows]
        left -= {r[0] for r in rows}
    if left:
        sys.exit("matching_report: config/handwritten_asm.txt names functions no unit has: " + ", ".join(sorted(left)))
    return out


def totals(by_unit):
    """Counts and bytes. Hand-written assembly is only in "asm": "functions" and "bytes" are the compiled functions."""
    every = [r for rs in by_unit.values() for r in rs]
    rows = [r for r in every if r[2] != "asm"]
    t = {"units": len(by_unit), "functions": len(rows), "bytes": sum(r[1] for r in rows)}
    for key, statuses in (("match", ("match",)), ("partial", ("partial",)), ("stub", ("stub",)),
                          ("cxx", ("match", "partial"))):
        t[key] = sum(1 for r in rows if r[2] in statuses)
        t[key + "_bytes"] = sum(r[1] for r in rows if r[2] in statuses)
    t["asm"] = len(every) - len(rows)
    t["asm_bytes"] = sum(r[1] for r in every) - t["bytes"]
    return t


def link_state():
    out = os.path.join(ROOT, "out", TARGET)
    if not os.path.exists(out):
        return "not built (run `scripts/verify_build.sh`)"
    sha = hashlib.sha1(open(out, "rb").read()).hexdigest()
    return "byte-identical" if sha == TARGET_SHA1 else f"DIFFERS (`out/{TARGET}` is `{sha}`)"


def status_text(row, compiled_as=None):
    _, _, status, pct, _ = row
    if status == "match":
        return f"MATCH (compiled as `{compiled_as}`)" if compiled_as else "MATCH"
    if status in ("stub", "asm"):
        return {"stub": "stub", "asm": "assembly"}[status]
    return f"{pct:.1f}%"


def markdown(by_unit, failed, asm_funcs, asm_bytes, date, copies, data, names):
    """copies = {unit: {retail name: compiled symbol}}, the `// compiled as:` annotations."""
    t = totals(by_unit)
    cell = lambda name: "`" + name.replace("|", "\\|") + "`"
    L = ["# Matching status", "",
         f"Written on {date} by `scripts/matching_report.py`, which judges every function with the rules of",
         "`scripts/check_func.py --unit <unit>` and also writes [docs/progress.svg](docs/progress.svg). The pre-commit",
         "hook runs it on main; by hand: `python3 scripts/matching_report.py`.", "",
         "| | |", "|---|---|",
         f"| Target | `{TARGET}`, SHA-1 `{TARGET_SHA1}` |",
         f"| Full link | {link_state()} |",
         "| Compiler | `ee-gcc 2.9-ee-991111`, `-O2 -fno-edge-lcm`, with two small patches, for variadic functions and for store motion in the EA libraries ([evidence](docs/notes/compiler_versions.md)) |",
         f"| Functions | {GHIDRA_FUNCTIONS} (the Ghidra server's count; splat labels {t['functions'] + t['asm'] + asm_funcs:,} "
         "starts, which over-splits) |",
         f"| Split into source files | {t['functions']} compiled functions, in {t['units']} units |",
         f"| Hand-written assembly | {t['asm']} more ({t['asm_bytes']:,} bytes) in those units, by EA: not counted "
         "(`config/handwritten_asm.txt`) |",
         f"| With C++ | {t['cxx']} |",
         f"| Matching | {t['match']} |",
         f"| Code matching | {t['match_bytes']:,} of {TEXT_SIZE:,} bytes of `.text` ({100.0 * t['match_bytes'] / TEXT_SIZE:.2f}%); "
         f"{t['bytes'] + t['asm_bytes']:,} bytes ({100.0 * (t['bytes'] + t['asm_bytes']) / TEXT_SIZE:.2f}%) are split into source files |",
         f"| Data in C++ | {data['done']:,} of {data['total']:,} bytes of `.data`, `.rodata` and `.sdata` "
         f"({100.0 * data['done'] / data['total']:.2f}%), without the {data['sony']:,} that only Sony's code uses "
         "(`scripts/data_report.py` has the rules) |",
         vu_programs()]
    L += [f"| Named {what} | {n['named']:,} of {n['total']:,} ({100.0 * n['named'] / n['total']:.2f}%): "
          f"{n['original']:,} original names, {n['created']:,} created (`scripts/name_progress.py`) |"
          for what, n in names.items()]
    L += [
         ""]
    n_copies = sum(1 for u, rows in by_unit.items() for r in rows if r[2] == "match" and r[0] in copies.get(u, {}))
    L += [f"{n_copies} of the matching functions are compiled under another name (a `// compiled as:` line in the "
          "source): their code is retail's.", "",
          "A function is **MATCH** when its C++ compiles to retail's instructions, **NN.N%** when it has C++ under",
         "`#ifdef SKIP_ASM` that still differs (objdiff's score), and a **stub** while it is only an `INCLUDE_ASM` line.",
          "\"With C++\" counts the first two.", ""]
    if failed:
        L += ["**Not diffed** (object missing or objdiff failed): " + ", ".join(cell(u) for u in failed), ""]
    L += ["| Unit | Functions | With C++ | Matching |", "|---|---|---|---|"]
    for unit, rows in by_unit.items():
        n_cxx = sum(1 for r in rows if r[2] != "stub")
        n_match = sum(1 for r in rows if r[2] == "match")
        n_asm = sum(1 for r in rows if r[2] == "asm")
        L.append(f"| `{unit}` | {len(rows) - n_asm} | {n_cxx - n_asm} | {n_match} |")
    L += ["", "## Not matching yet", "", "| Unit | Function | Status |", "|---|---|---|"]
    for unit, rows in by_unit.items():
        for r in rows:
            if r[2] == "partial":
                L.append(f"| `{unit}` | {cell(r[0])} | {status_text(r)} |")
    L += ["", "## Hand-written assembly", "",
          "Written in assembly by EA, so C++ can't match them; the evidence is in `config/handwritten_asm.txt`.", "",
          "| Unit | Function | Size |", "|---|---|---|"]
    for unit, rows in by_unit.items():
        L += [f"| `{unit}` | {cell(r[0])} | {r[1]} |" for r in rows if r[2] == "asm"]
    L += ["", "## Every function", "",
          "In address order within each unit. Size is the retail function's, in bytes (with its alignment padding).", "",
          "| Unit | Function | Size | Status |", "|---|---|---|---|"]
    for unit, rows in by_unit.items():
        for r in rows:
            L.append(f"| `{unit}` | {cell(r[0])} | {r[1]} | {status_text(r, copies.get(unit, {}).get(r[0]))} |")
    return "\n".join(L) + "\n", t


def svg(t, date, data, names):
    """The graph, laid out like the SSX 3 decomp's (its scripts/matching_report.py, write_graphic()) so that the
    projects can be compared: code and functions of the source files, so without Sony's code; then the names."""
    width, bar_x, bar_w = 640, 24, 592

    def bar(y, label, done, part, whole, detail, part_class="partial", pct_of_both=False):
        whole = whole or 1
        done_w, part_w = bar_w * done / whole, bar_w * part / whole
        pct = 100.0 * (done + part if pct_of_both else done) / whole
        return f"""
  <text x="{bar_x}" y="{y}" class="label">{label}</text>
  <text x="{bar_x + bar_w}" y="{y}" class="pct" text-anchor="end">{pct:.2f}%</text>
  <rect x="{bar_x}" y="{y + 10}" width="{bar_w}" height="18" rx="4" class="track"/>
  <rect x="{bar_x}" y="{y + 10}" width="{done_w:.1f}" height="18" rx="4" class="done"/>
  <rect x="{bar_x + done_w:.1f}" y="{y + 10}" width="{part_w:.1f}" height="18" class="{part_class}"/>
  <text x="{bar_x}" y="{y + 42}" class="detail">{detail}</text>"""

    progress = (
        bar(76, "Total matching", t["match_bytes"], t["partial_bytes"], t["bytes"],
            f"{t['match_bytes']:,} of {t['bytes']:,} bytes of code matched")
        + bar(136, "Functions", t["match"], t["partial"], t["functions"],
              f"{t['match']:,} of {t['functions']:,} functions matched · {t['partial']:,} partial · without {t['asm']} in EA's assembly")
        + bar(196, "Data", data["done"], 0, data["total"],
              f"{data['variables_done']:,} of {data['variables']:,} bytes of variables defined · "
              f"{data['literals_done']:,} of {data['literals']:,} bytes of literals with their code matched"))
    f, v, u = names["functions"], names["variables"], names["files"]
    accuracy = (
        bar(304, "Function names", f["original"], f["created"], f["total"],
            f"{f['named']:,} of {f['total']:,} functions named · {f['original']:,} original (green) · "
            f"{f['created']:,} created (blue)", "created", True)
        + bar(364, "Variable names", v["original"], v["created"], v["total"],
              f"{v['named']:,} of {v['total']:,} variables named · {v['original']:,} original (green) · "
              f"{v['created']:,} created (blue)", "created", True)
        + bar(424, "Files", u["original"], u["created"], u["total"],
              f"{u['total']:,} files used · {u['original']:,} original (green) · {u['created']:,} created (blue) · "
              f"{u['total'] - u['named']:,} not named yet", "created"))
    height = 484
    return f"""<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" viewBox="0 0 {width} {height}">
  <style>
    .bg {{ fill: #0d1117; }}
    .title {{ font: 600 18px sans-serif; fill: #e6edf3; }}
    .sub {{ font: 12px sans-serif; fill: #8b949e; }}
    .label {{ font: 600 14px sans-serif; fill: #e6edf3; }}
    .pct {{ font: 600 14px sans-serif; fill: #3fb950; }}
    .detail {{ font: 12px sans-serif; fill: #8b949e; }}
    .track {{ fill: #21262d; }}
    .done {{ fill: #3fb950; }}
    .partial {{ fill: #d29922; }}
    .created {{ fill: #388bfd; }}
    .rule {{ stroke: #30363d; stroke-width: 1; }}
    .section {{ font: 600 16px sans-serif; fill: #e6edf3; }}
  </style>
  <rect width="{width}" height="{height}" rx="10" class="bg"/>
  <text x="24" y="34" class="title">SSX (2000) decompilation progress</text>
  <text x="24" y="54" class="sub">NTSC-U {TARGET} · matching C++ · updated {date}</text>{progress}
  <line x1="24" y1="254" x2="616" y2="254" class="rule"/>
  <text x="24" y="280" class="section">Accuracy</text>{accuracy}
</svg>
"""


def summary_line(t):
    return (f"{t['match']} matching, {t['partial']} with C++ that differs, {t['stub']} stubs "
            f"({t['functions']} functions in {t['units']} units; {t['asm']} more are hand-written assembly)")


def undated(text):
    return re.sub(r"(Written on|updated) \d{4}-\d\d-\d\d", r"\1 DATE", text)


def main():
    if not os.path.exists(os.path.join(ROOT, "objdiff.json")) or not os.path.exists(os.path.join(ROOT, "build.ninja")):
        sys.exit("matching_report: objdiff.json or build.ninja not found; run `python3 configure.py -c -a` first")
    units = load_units()
    if "--no-build" not in sys.argv:
        build_objects(units)
    by_unit, failed, asm_funcs, asm_bytes = collect(units)
    if not by_unit:
        sys.exit("matching_report: no unit could be diffed (are obj/target and obj/current built?)")
    code = sum(r[1] for rs in by_unit.values() for r in rs) + asm_bytes
    if code > TEXT_SIZE:
        sys.exit(f"matching_report: {code:#x} bytes of functions, but .text is only {TEXT_SIZE:#x} bytes; "
                 "data or jump-table labels are being counted as functions")
    date = datetime.date.today().isoformat()
    copies = {u["name"]: check_func.annotations(u)[0] for u in units}
    for rows in by_unit.values():
        for r in rows:
            for w in r[4]:
                if "compiled as" in w or w.startswith("BAD ANNOTATION"):
                    print(f"WARNING: {w}", file=sys.stderr)
    data_rows = data_report.inventory(by_unit)
    data = data_report.progress(data_rows)
    names = name_progress.progress(by_unit, data_rows)
    by_unit = mark_handwritten(by_unit)
    text, t = markdown(by_unit, failed, asm_funcs, asm_bytes, date, copies, data, names)
    graphic = svg(t, date, data, names)
    if "--check" in sys.argv:
        try:
            same = undated(open(OUTPUT, encoding="utf-8").read()) == undated(text)
        except OSError:
            same = False
        print(summary_line(t) + ("; MATCHING.md is up to date" if same else "; MATCHING.md is OUT OF DATE"))
        sys.exit(0 if same else 1)
    # Keep the date of a report whose content is unchanged, so a commit that changes no status leaves the files alone.
    for path, new in ((OUTPUT, text), (GRAPHIC, graphic)):
        try:
            old = open(path, encoding="utf-8").read()
        except OSError:
            old = None
        if old is None or undated(old) != undated(new):
            os.makedirs(os.path.dirname(path), exist_ok=True)
            with open(path, "w", encoding="utf-8", newline="\n") as f:
                f.write(new)
            if "--quiet" not in sys.argv:
                print(f"wrote {os.path.relpath(path, ROOT)}")
        elif "--quiet" not in sys.argv:
            print(f"{os.path.relpath(path, ROOT)} unchanged")
    for name in failed:
        print(f"WARNING: {name} could not be diffed and is not in the report", file=sys.stderr)
    print(summary_line(t))


if __name__ == "__main__":
    main()
