#!/usr/bin/env python3
"""Start a unit from the SSX Tricky decomp's source for the same file.

    python3 scripts/port_tricky_unit.py <unit> [--tricky-unit <unit> ...] [--tricky <checkout>] [--dry]
                                        [--map FILE] [--wrap-unpaired] [--wrap NAME[,NAME...]] [--wrap-all]

The unit must already be a `cpp` segment with its splat-made src/<unit>.cpp (only stubs). The script
  1. takes this game's function list from that file: every INCLUDE_ASM line and every empty function splat wrote
     as `void f(void) {}` (C++ would mangle that, so it becomes an INCLUDE_ASM line again). Every one of them is
     written back, paired or not, and the list is checked against the unit's address range for holes;
  2. pairs this game's functions with Tricky's: the pairs of docs/evidence/og_vs_tricky_exact.tsv are anchors, and
     between two anchors the functions are paired in order when both games have the same number there (Tricky's
     type-info functions `__tf...` don't exist in this game and are skipped);
  3. rewrites src/<unit>.cpp: Tricky's lines before its first INCLUDE_ASM, then one INCLUDE_ASM per function of this
     game, followed by Tricky's C++ for it when it is paired. Tricky's INCLUDE_RODATA lines are left out (they name
     Tricky's rodata);
  4. adds the names to config/symbol_addrs.txt (`// type:func tricky`). A Tricky placeholder name
     (func_<Tricky address>__<class>) gets this game's address, and Tricky's static initialiser or destructor
     (`_GLOBAL_$I$<its first global>`) gets this game's key: the name the function already has here, or else
     `_GLOBAL_$I$` + the new name of the unit's first function (check it: the key is the first global the unit
     defines). A function that already has a name in symbol_addrs.txt keeps it (listed as "name kept"), except
     that a real Tricky name replaces a placeholder with a signature (func_<address>__<class>), in place.
Tricky text that had no place (its function isn't paired) goes to /tmp/port_<unit>_dropped.txt for a look by hand,
and the placeholder renames that occur in the Tricky unit or the headers it includes go to
/tmp/port_<unit>_renames.txt, for the headers brought over by hand.

  --tricky-unit U   the Tricky unit to take the source from (default: the same name). Give it more than once when
                    this game's unit is spread over several Tricky units: their functions are pooled and their
                    preambles follow each other.
  --map FILE        a pairing made by hand or by scripts/align_tricky_unit.py: lines `og_name tricky_name` (`#`
                    starts a comment; `og_name -` keeps the function a stub). og_name is the stub's name or
                    func_<address>. These pairs are taken as they are, the exact pairs of the .tsv fill in for
                    functions the map doesn't mention, and nothing is paired by order.
  --wrap-unpaired   keep the Tricky drafts that have no pair in the .cpp, each after the function its Tricky
                    predecessor went to, as text under
                    `#if 0 // SSX Tricky's source: does not compile against this game's headers yet`
                    (instead of the dropped file).
  --wrap NAMES      wrap the drafts of these functions (this game's or Tricky's names) the same way under their
                    INCLUDE_ASM line: for drafts known not to compile here.
  --wrap-all        wrap every draft.
  --dry             print the summary, write nothing.

Nothing here is proof: every ported function still has to reach MATCH (scripts/check_func.py), and headers have to
be brought over and checked by hand. Tricky's D_<address> data names are Tricky addresses and are listed at the end.
After the run: `python3 scripts/sort_symbols.py` and `python3 configure.py -c -a` (splat writes the asm of the
empty functions that are stubs again).
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
args = sys.argv[1:]


def opt(name, default=None):
    if name in args:
        i = args.index(name)
        v = args[i + 1]
        del args[i:i + 2]
        return v
    return default


def opts(name):
    out = []
    while name in args:
        out.append(opt(name))
    return out


def flag(name):
    if name in args:
        args.remove(name)
        return True
    return False


TRICKY = os.path.expanduser(opt("--tricky", "~/ssxtricky"))
t_units = opts("--tricky-unit")
map_file = opt("--map")
wrap_names = {n for v in opts("--wrap") for n in v.split(",") if n}
wrap_all = flag("--wrap-all")
wrap_unpaired = flag("--wrap-unpaired")
dry = flag("--dry")
if len(args) != 1 or args[0].startswith("-"):
    sys.exit(__doc__)
unit = args[0]
t_units = t_units or [unit]
DELTA = 0xFF000
INC = re.compile(r'^INCLUDE_ASM(?:_FILE)?\("[^"]+",\s*(?:[^,)\s]+,\s*)?([^,)\s]+)\);[ \t]*\n', re.M)
# a stub of this game's file: an INCLUDE_ASM line, or the empty function splat writes as `void f(void) {\n}`
STUB = re.compile(r'^(?:INCLUDE_ASM(?:_FILE)?\("[^"]+",\s*(?:[^,)\s]+,\s*)?([^,)\s]+)\);'
                  r'|void ([\w$]+)\(void\) \{\s*\})[ \t]*\n', re.M)
RODATA = re.compile(r'^INCLUDE_RODATA\([^)\n]*\);[ \t]*\n(?:[ \t]*\n)?', re.M)
WRAP_OPEN = "#if 0 // SSX Tricky's source: does not compile against this game's headers yet\n"
STATIC_KEY = re.compile(r"(_GLOBAL_\$[ID]\$)(.+)$")
PLACEHOLDER = re.compile(r"func_([0-9A-F]{8})(.*)$")


def chunks(text, pattern=INC):
    """(preamble, [(name, text after the stub up to the next one)])."""
    ms = list(pattern.finditer(text))
    pre = text[:ms[0].start()] if ms else text
    out = []
    for i, m in enumerate(ms):
        end = ms[i + 1].start() if i + 1 < len(ms) else len(text)
        out.append((m.group(1) or (m.group(2) if pattern is STUB else None), text[m.end():end]))
    return pre, out


def unit_range():
    """(start, end) addresses of the unit from config/ssx_us.yaml, or None."""
    entries = []
    for line in open(os.path.join(ROOT, "config", "ssx_us.yaml"), encoding="utf-8"):
        m = re.match(r"\s*- \[0x([0-9A-Fa-f]+)(?:,\s*([\w.]+))?(?:,\s*([^\]\s]+))?\]", line)
        if m:
            entries.append((int(m.group(1), 16), m.group(2), m.group(3)))
    for i, (off, typ, name) in enumerate(entries):
        if name == unit and typ in ("cpp", "c") and i + 1 < len(entries):
            return off + DELTA, entries[i + 1][0] + DELTA
    return None


def asm_size(name):
    """Bytes of the function's retail asm (asm/nonmatchings/<unit>/<name>.s), or None when splat hasn't written it."""
    p = os.path.join(ROOT, "asm", "nonmatchings", unit, name + ".s")
    if not os.path.exists(p):
        return None
    return 4 * sum(1 for l in open(p, encoding="utf-8", errors="replace")
                   if re.match(r"\s*/\* \S+ [0-9A-F]{8} [0-9A-F]{8} \*/", l))


def check_holes(og, og_names):
    """Warn about parts of the unit's range that no stub covers: a stub lost earlier is an undefined func_ at link."""
    rng = unit_range()
    if rng is None:
        print(f"note: {unit} isn't a cpp segment of config/ssx_us.yaml, so its function list wasn't checked for holes")
        return
    start, end = rng
    holes = []
    if og and og[0] != start:
        holes.append((start, og[0]))
    for i, a in enumerate(og):
        nxt = og[i + 1] if i + 1 < len(og) else end
        size = asm_size(og_names[i])
        covered = a + (((size + 7) & ~7) if size is not None else 8)
        if covered < nxt:
            holes.append((covered, nxt))
        if not start <= a < end:
            print(f"WARNING: {og_names[i]} (0x{a:08X}) is outside the unit's range 0x{start:08X}-0x{end:08X}")
    for lo, hi in holes:
        print(f"WARNING: no stub covers 0x{lo:08X}-0x{hi:08X} ({hi - lo} bytes): a stub was lost from src/{unit}.cpp "
              "(or the function's asm hasn't been written yet; run configure.py and try --dry again)")


def tricky_headers(paths):
    """The Tricky sources and every header they include (from Tricky's src/ and include/), as one text."""
    seen, todo, out = set(), list(paths), []
    while todo:
        p = todo.pop()
        if p in seen or not os.path.exists(p):
            continue
        seen.add(p)
        text = open(p, encoding="utf-8", errors="replace").read()
        out.append(text)
        for inc in re.findall(r'#\s*include\s*[<"]([^>"]+)[>"]', text):
            for base in ("src", "include", os.path.relpath(os.path.dirname(p), TRICKY)):
                todo.append(os.path.join(TRICKY, base, inc))
    return "\n".join(out)


def main():
    src = os.path.join(ROOT, "src", unit + ".cpp")
    og_names = [n for n, _ in chunks(open(src, encoding="utf-8").read(), STUB)[1]]
    if len(set(og_names)) != len(og_names):
        sys.exit("the same stub is twice in src/%s.cpp: %s" % (unit, ", ".join(sorted({n for n in og_names if og_names.count(n) > 1}))))
    sym_addr, addr_line = {}, {}
    sym_path = os.path.join(ROOT, "config", "symbol_addrs.txt")
    sym_lines = open(sym_path, encoding="utf-8").read().split("\n")
    for k, line in enumerate(sym_lines):
        m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+);", line)
        if m:
            sym_addr[m.group(1)] = int(m.group(2), 16)
            addr_line.setdefault(int(m.group(2), 16), k)
    og = []
    for n in og_names:
        m = re.match(r"func_([0-9A-F]{8})$", n)
        if not m and n not in sym_addr:
            sys.exit(f"{n} (a stub of src/{unit}.cpp) has no address in config/symbol_addrs.txt")
        og.append(int(m.group(1), 16) if m else sym_addr[n])
    if og != sorted(og):
        print("note: the stubs of src/%s.cpp aren't in address order" % unit)
    check_holes(og, og_names)

    pres, t_chunks, t_from = [], [], {}
    t_paths = []
    for tu in t_units:
        p = os.path.join(TRICKY, "src", tu + ".cpp")
        t_paths.append(p)
        pre, cs = chunks(open(p, encoding="utf-8").read())
        pres.append(pre if len(t_units) == 1 else f"// ---- from SSX Tricky's src/{tu}.cpp ----\n{pre}")
        for n, t in cs:
            if n in t_from:
                print(f"note: {n} is in Tricky's {t_from[n]} and {tu}; the first is used")
                continue
            t_from[n] = tu
            t_chunks.append((n, t))
    pre = "".join(pres)
    t_all = [n for n, _ in t_chunks]
    t_text = dict(t_chunks)
    t_list = [n for n in t_all if not n.startswith("__tf")]

    pair_by_addr, global_pairs = {}, {}
    for line in open(os.path.join(ROOT, "docs", "evidence", "og_vs_tricky_exact.tsv"), encoding="utf-8"):
        f = line.rstrip("\n").split("\t")
        if f[0] == "og_addr":
            continue
        global_pairs[f[3]] = int(f[0], 16)
        if f[4] in t_units:
            pair_by_addr[int(f[0], 16)] = f[3]

    t_index = {n: i for i, n in enumerate(t_list)}
    mapping = {}            # og index -> (tricky name, tier)
    anchors = [(i, t_index[pair_by_addr[a]]) for i, a in enumerate(og) if pair_by_addr.get(a) in t_index]
    if map_file:
        by_name = {n: i for i, n in enumerate(og_names)}
        by_addr = {a: i for i, a in enumerate(og)}
        held, bad = set(), []
        for ln, line in enumerate(open(os.path.expanduser(map_file), encoding="utf-8"), 1):
            f = line.split("#", 1)[0].split()
            if not f:
                continue
            if len(f) < 2:
                bad.append(f"line {ln}: want `og_name tricky_name`")
                continue
            i = by_name.get(f[0])
            if i is None:
                m = re.match(r"(?:func_|0x)([0-9A-Fa-f]{6,8})", f[0])
                i = by_addr.get(int(m.group(1), 16)) if m else None
            if i is None:
                bad.append(f"line {ln}: {f[0]} isn't a stub of src/{unit}.cpp")
            elif i in mapping or i in held:
                bad.append(f"line {ln}: {f[0]} is paired twice")
            elif f[1] == "-":
                held.add(i)
            elif f[1] not in t_text:
                bad.append(f"line {ln}: {f[1]} isn't a function of Tricky's {', '.join(t_units)}")
            elif f[1] in {v[0] for v in mapping.values()}:
                bad.append(f"line {ln}: {f[1]} is paired twice")
            else:
                mapping[i] = (f[1], "map")
        if bad:
            sys.exit(f"{map_file}:\n  " + "\n  ".join(bad))
        taken = {v[0] for v in mapping.values()}
        for i, j in anchors:
            if i not in mapping and i not in held and t_list[j] not in taken:
                mapping[i] = (t_list[j], "exact")
                taken.add(t_list[j])
    else:
        # keep the longest increasing run of anchors (a pair out of order is a wrong pair)
        clean, last = [], -1
        for i, j in anchors:
            if j > last:
                clean.append((i, j)); last = j
        for i, j in clean:
            mapping[i] = (t_list[j], "exact")
        bounds = [(-1, -1)] + clean + [(len(og), len(t_list))]
        for (i0, j0), (i1, j1) in zip(bounds, bounds[1:]):
            if i1 - i0 == j1 - j0:
                for k in range(1, i1 - i0):
                    mapping[i0 + k] = (t_list[j0 + k], "order")

    # new names
    rename = {}             # tricky identifier -> this game's
    new_name = {}
    kept = []               # (this game's name kept, Tricky's name)
    real = lambda n: not PLACEHOLDER.match(n)
    for i, (tn, tier) in mapping.items():
        m = PLACEHOLDER.match(tn)
        nn = f"func_{og[i]:08X}{m.group(2)}" if m else tn
        if m:
            rename[f"func_{m.group(1)}"] = f"func_{og[i]:08X}"
        if STATIC_KEY.match(tn):
            continue        # named below, once the first function's name is known
        # A name this game already has in symbol_addrs.txt stays, unless it is a placeholder and Tricky's is real.
        bare = re.match(r"func_[0-9A-F]{8}$", og_names[i])
        if not bare and nn != og_names[i] and (real(og_names[i]) or not real(nn)):
            kept.append((og_names[i], tn))
            nn = og_names[i]
        new_name[i] = nn
    first = new_name.get(0, og_names[0]) if og_names else ""
    for i, (tn, tier) in mapping.items():
        k = STATIC_KEY.match(tn)
        if not k:
            continue
        if STATIC_KEY.match(og_names[i]):
            new_name[i] = og_names[i]
        elif first and not re.match(r"func_[0-9A-F]{8}$", first) and not STATIC_KEY.match(first):
            new_name[i] = k.group(1) + first
            print(f"static {'initialiser' if '$I$' in k.group(1) else 'destructor'}: Tricky's {tn} -> {new_name[i]} "
                  "(from the unit's first function; check that it is the first global the unit defines)")
        else:
            new_name[i] = og_names[i]
            print(f"static initialiser/destructor {tn}: kept as {og_names[i]}; name it _GLOBAL_$I$<first global of "
                  "the unit> once that has a name")
    for tn, addr in global_pairs.items():
        m = re.match(r"func_([0-9A-F]{8})", tn)
        if m:
            rename.setdefault(f"func_{m.group(1)}", f"func_{addr:08X}")

    def fix(text):
        return re.sub(r"func_[0-9A-F]{8}", lambda m: rename.get(m.group(0), m.group(0)), text)

    n_rodata = len(RODATA.findall(pre)) + sum(len(RODATA.findall(t)) for t in t_text.values())

    def clean_text(text):
        return fix(RODATA.sub("", text))

    def wrapped(body, note=None):
        body = body.strip("\n")
        return WRAP_OPEN + (note + "\n" if note else "") + body + "\n#endif\n\n"

    # Tricky chunks without a pair, by the Tricky function that precedes them (for --wrap-unpaired)
    used = {v[0] for v in mapping.values()}
    dropped = [(n, t) for n, t in t_chunks if n not in used and t.strip()]
    after = {}              # tricky name of the nearest earlier paired function (None: before any) -> [(name, text)]
    if wrap_unpaired:
        last_used = None
        for n, t in t_chunks:
            if n in used:
                last_used = n
            elif t.strip():
                after.setdefault(last_used, []).append((n, t))

    def unpaired_text(key):
        return "".join(wrapped(clean_text(t), f"// SSX Tricky's {n} ({t_from[n]}): no function of this game is paired with it")
                       for n, t in after.get(key, []))

    head = re.sub(r"\n{3,}", "\n\n", clean_text(pre))
    out = [head, unpaired_text(None)]
    n_wrapped = 0
    for i, a in enumerate(og):
        if i in mapping:
            tn = mapping[i][0]
            body = clean_text(t_text[tn])
            out.append(f'INCLUDE_ASM("{unit}", {new_name[i]});\n')
            if body.strip() and (wrap_all or wrap_names & {tn, og_names[i], new_name[i]}):
                out.append(wrapped(body))
                n_wrapped += 1
            else:
                out.append(body)
                if not body.endswith("\n\n"):
                    out.append("\n" if body.endswith("\n") else "\n\n")
            out.append(unpaired_text(tn))
        else:
            out.append(f'INCLUDE_ASM("{unit}", {og_names[i]});\n\n')
    text = "".join(out).rstrip("\n") + "\n"

    count = lambda tier: sum(1 for v in mapping.values() if v[1] == tier)
    n_exact = count("exact")
    tiers = f"{n_exact} exact, {count('order')} by order" if not map_file else f"{count('map')} from the map, {n_exact} exact"
    print(f"{unit}: {len(og)} functions here, {len(t_list)} in Tricky (without __tf); paired {len(mapping)} "
          f"({tiers}); {len(og) - len(mapping)} left as stubs")
    n_empty = sum(1 for m in STUB.finditer(open(src, encoding="utf-8").read()) if m.group(2))
    if n_empty:
        print(f"{n_empty} empty functions (`void f(void) {{}}`) are INCLUDE_ASM stubs again: run configure.py so splat "
              "writes their asm")
    if n_rodata:
        print(f"{n_rodata} INCLUDE_RODATA lines of Tricky's left out")
    if n_wrapped:
        print(f"{n_wrapped} drafts wrapped in #if 0")
    for mine, theirs in kept:
        print(f"name kept: {mine} (Tricky's draft under it is {theirs}; rename one of them by hand)")
    left = sorted(set(re.findall(r"\b(?:func|D)_[0-9A-F]{8}\b", text)) - {f"func_{a:08X}" for a in og})
    left = [x for x in left if x not in rename.values()]
    if left:
        print("Tricky addresses still in the text (fix by hand):", " ".join(left))
    tag = unit.replace("/", "_")
    if dry:
        if dropped:
            print(f"{len(dropped)} Tricky chunks without a place" + (" (kept in the .cpp under #if 0)" if wrap_unpaired else ""))
        return
    open(src, "w", encoding="utf-8").write(text)
    # the placeholder renames the Tricky unit and its headers use, for the headers brought over by hand
    seen_text = tricky_headers(t_paths)
    mentioned = set(re.findall(r"func_[0-9A-F]{8}", seen_text))
    with open(f"/tmp/port_{tag}_renames.txt", "w", encoding="utf-8") as f:
        for k, v in sorted(rename.items()):
            if k in mentioned:
                f.write(f"{k} {v}\n")
    p = f"/tmp/port_{tag}_dropped.txt"
    if dropped and not wrap_unpaired:
        with open(p, "w", encoding="utf-8") as f:
            for n, t in dropped:
                f.write(f"===== {n}\n{t}\n")
        print(f"{len(dropped)} Tricky chunks without a place -> {p}")
    else:
        if os.path.exists(p):
            os.remove(p)        # a list left by an earlier run would be taken for this one's
        if dropped:
            print(f"{len(dropped)} Tricky chunks without a pair kept in the .cpp under #if 0")
    added = []
    for i in sorted(mapping):
        nn, a = new_name[i], og[i]
        if nn in sym_addr:
            continue
        k = addr_line.get(a)
        if k is not None:       # the address has a (placeholder) name: rename it in place, keeping its tags
            sym_lines[k] = re.sub(r"^(\s*)\S+", lambda m: m.group(1) + nn, sym_lines[k], count=1)
        else:
            added.append(f"{nn} = 0x{a:08X}; // type:func tricky")
    body = "\n".join(sym_lines)
    if added:
        body = body.rstrip("\n") + "\n" + "\n".join(added) + "\n"
    open(sym_path, "w", encoding="utf-8").write(body)


if __name__ == "__main__":
    main()
