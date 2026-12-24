#!/usr/bin/env python3
"""Pair a split unit's functions with a SSX Tricky unit's by the shape of their code.

    python3 scripts/align_tricky_unit.py <unit> [<unit> ...] [--tricky-unit U ...] [--tricky <checkout>]
                                         [--min-score 0.5] [--map-out FILE] [--offsets] [--quiet]

For every function of the unit(s) and of the Tricky unit(s) (default: the same names) the opcode sequence is read
from the game's executable, and the two lists are aligned in order: the pairing with the highest total similarity
in which pairs never cross (a function further down this game's file pairs with one further down Tricky's).
Similarity is difflib's ratio of the two opcode sequences (1.00 = the same opcodes in the same order; registers,
immediates and addresses don't count); a pair needs more than --min-score. This finds the functions whose class
layout changed between the games, which docs/evidence/og_vs_tricky_exact.tsv (exact code) can't, and it does not
depend on both games having the same number of functions between two anchors, which port_tricky_unit.py's
ordering does.

Prints both lists side by side (this game's name, size, score, Tricky's size, Tricky's name; `=` marks identical
opcode sequences, `tsv` a pair the exact list also has, `!tsv` one where the exact list says something else) and
writes the pairs as `og_name tricky_name` lines to /tmp/align_<unit>.map (one file per unit of this game), which
is the --map input of scripts/port_tricky_unit.py.

  --offsets   for the pairs with identical opcode sequences, list the immediates that differ, Tricky -> this
              game, grouped by the class of the Tricky function: the member-offset map (a member at 0x48 in
              Tricky that is at 0x44 here). Stack offsets, $gp offsets and address halves are left out. Each line
              has the opcode and how many instructions agree; one function's coincidence is not a map, so trust
              the lines with several.
  --map-out   the map file (only with one unit of this game).
  --quiet     only the summary (the map is still written).

This game's functions come from src/<unit>.cpp (INCLUDE_ASM lines and splat's empty `void f(void) {}`), Tricky's
from its src/<unit>.cpp, or, when Tricky hasn't split the unit into a file, from the functions its symbol list has
in the unit's range. Sizes come from the asm splat wrote (asm/nonmatchings/<unit>/<name>.s) when it is there and
from the next function's start otherwise; the code itself is always read from disc/SLUS_200.95 and Tricky's
disc/SLUS_203.26, so Tricky's asm doesn't have to be built. A pair is a lead, never proof: the ported function
still has to reach MATCH.
"""
import difflib, glob, os, re, struct, sys
from collections import Counter, defaultdict

import rabbitizer

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
args = sys.argv[1:]


def opts(name):
    out = []
    while name in args:
        i = args.index(name)
        out.append(args[i + 1])
        del args[i:i + 2]
    return out


def flag(name):
    if name in args:
        args.remove(name)
        return True
    return False


TRICKY = os.path.expanduser((opts("--tricky") or ["~/ssxtricky"])[-1])
t_units = opts("--tricky-unit")
MIN_SCORE = float((opts("--min-score") or ["0.5"])[-1])
map_out = (opts("--map-out") or [None])[-1]
want_offsets = flag("--offsets")
quiet = flag("--quiet")
if not args or any(a.startswith("-") for a in args):
    sys.exit(__doc__)
og_units = args
t_units = t_units or og_units
if map_out and len(og_units) > 1:
    sys.exit("--map-out works with one unit of this game; with several, each gets /tmp/align_<unit>.map")
sys.argv = [sys.argv[0]]            # match_tricky reads its own argument from sys.argv
import match_tricky as mt

mt.TRICKY = TRICKY
DELTA = mt.DELTA
STUB = re.compile(r'^(?:INCLUDE_ASM(?:_FILE)?\("[^"]+",\s*(?:[^,)\s]+,\s*)?([^,)\s]+)\);'
                  r'|void ([\w$]+)\(void\) \{\s*\})[ \t]*$', re.M)
R5900 = rabbitizer.InstrCategory.R5900


def source_file(root, unit):
    for ext in (".cpp", ".c"):
        if os.path.exists(f"{root}/src/{unit}{ext}"):
            return f"{root}/src/{unit}{ext}"
    return None


def symbol_table(paths):
    """({name: address}, sorted addresses of everything typed as a function)."""
    names, funcs = {}, set()
    for p in paths:
        if not os.path.exists(p):
            continue
        for line in open(p, encoding="utf-8", errors="replace"):
            m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+);(.*)", line)
            if m:
                names.setdefault(m.group(1), int(m.group(2), 16))
                if "type:func" in m.group(3).replace(" ", ""):
                    funcs.add(int(m.group(2), 16))
    return names, funcs


def address_of(name, names):
    if name in names:
        return names[name]
    m = re.match(r"func_([0-9A-F]{8})", name)
    return int(m.group(1), 16) if m else None


def asm_size(dirs, name):
    """The function's size from the asm splat wrote for it, or None."""
    for d in dirs:
        p = os.path.join(d, name + ".s")
        if os.path.exists(p):
            text = open(p, encoding="utf-8", errors="replace").read()
            m = re.search(r"^nonmatching \S+, 0x([0-9A-Fa-f]+)", text, re.M)
            if m:
                return int(m.group(1), 16)
            return 4 * len(re.findall(r"^\s*/\* \S+ [0-9A-F]{8} [0-9A-F]{8} \*/", text, re.M))
    return None


class Game:
    def __init__(self, elf, text_end):
        self.data = open(elf, "rb").read()
        self.text_end = text_end

    def words(self, addr, size):
        off = addr - DELTA
        ws = list(struct.unpack(f"<{size // 4}I", self.data[off:off + (size // 4) * 4]))
        while ws and ws[-1] == 0:       # the alignment nops after the function (and its last delay-slot nop)
            ws.pop()
        return ws


def opcodes(ws, addr):
    return [rabbitizer.Instruction(w, vram=addr + 4 * i, category=R5900).getOpcodeName() for i, w in enumerate(ws)]


def functions(game, listed, names, all_funcs, asm_dirs, unit_end):
    """[(name, address, words, opcodes)] for the (name, unit) list of one side."""
    rows, missing = [], []
    for name, unit in listed:
        a = address_of(name, names)
        if a is None:
            missing.append(name)
            continue
        rows.append([name, unit, a])
    if missing:
        print("no address for (left out): " + " ".join(missing), file=sys.stderr)
    starts = sorted(set(all_funcs) | {r[2] for r in rows})
    out = []
    for name, unit, a in rows:
        size = asm_size(asm_dirs(unit), name)
        if size is None:
            nxt = next((s for s in starts if s > a), game.text_end)
            end = unit_end.get(unit)
            if end is not None and a < end:
                nxt = min(nxt, end)
            size = nxt - a
        ws = game.words(a, size)
        out.append((name, a, ws, opcodes(ws, a)))
    return out


def og_side():
    names, funcs = symbol_table([f"{ROOT}/config/symbol_addrs.txt", f"{ROOT}/config/lib_symbol_addrs.txt"])
    listed = []
    for u in og_units:
        p = source_file(ROOT, u)
        if p is None:
            sys.exit(f"{u}: no src/{u}.cpp (split the unit first: scripts/unit_bounds.py, config/ssx_us.yaml, configure.py)")
        listed += [(m.group(1) or m.group(2), u) for m in STUB.finditer(open(p, encoding="utf-8").read())]
    game = Game(f"{ROOT}/disc/SLUS_200.95", mt.OG_TEXT[1])
    # every stub is a function start, named or not
    stub_starts = {a for a in (address_of(n, names) for n, _ in listed) if a is not None}
    return functions(game, listed, names, funcs | stub_starts, lambda u: [f"{ROOT}/asm/nonmatchings/{u}"], {})


def tricky_side():
    cfg = f"{TRICKY}/config/us"
    names, funcs = symbol_table([f"{cfg}/symbol_addrs.txt", f"{cfg}/sdk_symbol_addrs.txt", f"{cfg}/eac_symbol_addrs.txt"])
    _, units, text_end = mt.tricky_funcs()
    bounds = {u[2]: (u[0], units[i + 1][0] if i + 1 < len(units) else text_end) for i, u in enumerate(units)}
    listed, unit_end = [], {}
    by_addr = defaultdict(list)
    for n, a in names.items():
        by_addr[a].append(n)
    for u in t_units:
        if u in bounds:
            unit_end[u] = bounds[u][1]
        p = source_file(TRICKY, u)
        if p is not None:
            found = [m.group(1) for m in STUB.finditer(open(p, encoding="utf-8").read()) if m.group(1)]
        elif u in bounds:
            lo, hi = bounds[u]
            found = [by_addr[a][0] for a in sorted(funcs) if lo <= a < hi]
            print(f"note: Tricky has no src/{u}.cpp; using the {len(found)} functions its symbol list has in "
                  f"0x{lo:X}-0x{hi:X} (unnamed ones are not seen)", file=sys.stderr)
        else:
            sys.exit(f"Tricky has no unit {u} (no src/{u}.cpp and no such segment in its yaml)")
        listed += [(n, u) for n in found if not n.startswith("__tf")]
    game = Game(f"{TRICKY}/disc/SLUS_203.26", text_end)
    stub_starts = {a for a in (address_of(n, names) for n, _ in listed) if a is not None}

    def dirs(u):
        return [f"{TRICKY}/asm/nonmatchings/{u}"] + glob.glob(f"{TRICKY}/asm/*/nonmatchings/{u}")

    return functions(game, listed, names, funcs | stub_starts, dirs, unit_end)


def similarity(a, b):
    if not a or not b:
        return 0.0
    if a == b:
        return 1.0
    if min(len(a), len(b)) / max(len(a), len(b)) < 0.4:
        return 0.0
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    if sm.real_quick_ratio() <= MIN_SCORE or sm.quick_ratio() <= MIN_SCORE:
        return 0.0
    return sm.ratio()


def align(og, tr):
    """{og index: tricky index}: the order-preserving pairing with the highest total similarity."""
    n, m = len(og), len(tr)
    sim = [[similarity(og[i][3], tr[j][3]) for j in range(m)] for i in range(n)]
    best = [[0.0] * (m + 1) for _ in range(n + 1)]
    back = [[0] * (m + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        for j in range(1, m + 1):
            cands = [(best[i - 1][j], 1), (best[i][j - 1], 2)]
            s = sim[i - 1][j - 1]
            if s > MIN_SCORE:
                cands.append((best[i - 1][j - 1] + s, 3))
            best[i][j], back[i][j] = max(cands)
    pairs, i, j = {}, n, m
    while i > 0 and j > 0:
        if back[i][j] == 3:
            pairs[i - 1] = j - 1
            i, j = i - 1, j - 1
        elif back[i][j] == 1:
            i -= 1
        else:
            j -= 1
    return pairs, sim


def class_of(name):
    """The class a mangled GCC 2.95 name belongs to, for grouping."""
    if name.startswith("_GLOBAL_$"):
        return "(static initialisers)"
    m = re.match(r"_\$_(\d+)", name) or re.search(r"__C?(\d+)", name)
    if m:
        rest = name[m.end():]
        return rest[:int(m.group(1))]
    return "(free functions)"


MEM_OPS = set(range(32, 48)) | {26, 27, 30, 31, 49, 53, 54, 55, 57, 61, 62, 63}     # loads and stores


def offset_changes(og_f, tr_f):
    """[(tricky immediate, this game's, opcode)] for a pair with identical opcode sequences."""
    out = []
    ow, tw = og_f[2], tr_f[2]
    om, tm = mt.mask(ow), mt.mask(tw)
    for k, (a, b) in enumerate(zip(ow, tw)):
        if om[k] != a or tm[k] != b:            # a jump target, a lui, a $gp offset or the low half of an address
            continue
        op, rs = a >> 26, (a >> 21) & 31
        if b >> 26 != op or rs in (28, 29) or ((b >> 21) & 31) in (28, 29):
            continue
        if not (op in MEM_OPS or op in (9, 10, 11, 13, 25)):    # addiu, slti, sltiu, ori, daddiu
            continue
        ia, ib = a & 0xFFFF, b & 0xFFFF
        if ia == ib:
            continue
        if op != 13:
            ia, ib = (ia - 0x10000 if ia & 0x8000 else ia), (ib - 0x10000 if ib & 0x8000 else ib)
        out.append((ib, ia, og_f[3][k]))
    return out


def hexs(v):
    return f"-0x{-v:X}" if v < 0 else f"0x{v:X}"


def main():
    og, tr = og_side(), tricky_side()
    if not og or not tr:
        sys.exit("nothing to align")
    pairs, sim = align(og, tr)
    exact = {}
    for line in open(f"{ROOT}/docs/evidence/og_vs_tricky_exact.tsv", encoding="utf-8"):
        f = line.rstrip("\n").split("\t")
        if f[0] != "og_addr":
            exact[int(f[0], 16)] = f[3]
    used = set(pairs.values())
    identical = 0
    j = 0

    def tricky_only(upto):
        nonlocal j
        while j < upto:
            if j not in used and not quiet:
                print(f"{'':44} {'':5} {'':7} {len(tr[j][2]) * 4:5X} {tr[j][0]}")
            j += 1

    if not quiet:
        print(f"{'this game':44} {'size':>5} {'score':7} {'size':>5} SSX Tricky")
    for i, f in enumerate(og):
        if i in pairs:
            tricky_only(pairs[i])
            t = tr[pairs[i]]
            same = f[3] == t[3]
            identical += same
            note = ""
            if f[1] in exact:
                note = " tsv" if exact[f[1]] == t[0] else f" !tsv ({exact[f[1]]})"
            if not quiet:
                print(f"{f[0][:44]:44} {len(f[2]) * 4:5X} {sim[i][pairs[i]]:.2f}{'=' if same else ' '}{'':2} "
                      f"{len(t[2]) * 4:5X} {t[0]}{note}")
            j = pairs[i] + 1
        elif not quiet:
            note = f"   tsv: {exact[f[1]]}" if f[1] in exact else ""
            print(f"{f[0][:44]:44} {len(f[2]) * 4:5X}{note}")
    tricky_only(len(tr))

    name_unit = {}
    for u in og_units:
        for m in STUB.finditer(open(source_file(ROOT, u), encoding="utf-8").read()):
            name_unit[m.group(1) or m.group(2)] = u
    written = []
    for u in og_units:
        path = map_out or f"/tmp/align_{u.replace('/', '_')}.map"
        rows = [(og[i][0], tr[jj][0], sim[i][jj]) for i, jj in sorted(pairs.items()) if name_unit.get(og[i][0]) == u]
        with open(path, "w", encoding="utf-8") as fh:
            fh.write(f"# {u} against SSX Tricky's {', '.join(t_units)}: scripts/align_tricky_unit.py, pairs scoring "
                     f"over {MIN_SCORE}\n# og_name tricky_name   # score (1.00= means identical opcode sequences)\n")
            for o, t, s in rows:
                same = "=" if s == 1.0 else ""
                fh.write(f"{o} {t}   # {s:.2f}{same}\n")
        written.append((u, path, len(rows)))

    print(f"paired {len(pairs)} of {len(og)} functions of {', '.join(og_units)} with {len(tr)} of Tricky's "
          f"{', '.join(t_units)}; {identical} have identical opcode sequences")
    for u, path, n in written:
        tu = " ".join(f"--tricky-unit {t}" for t in t_units)
        print(f"  {n} pairs -> {path}   (python3 scripts/port_tricky_unit.py {u} {tu} --map {path})")

    if want_offsets:
        stat = defaultdict(Counter)
        funcs_of = defaultdict(lambda: defaultdict(set))
        n_pairs = Counter()
        for i, jj in pairs.items():
            if og[i][3] != tr[jj][3]:
                continue
            cls = class_of(tr[jj][0])
            n_pairs[cls] += 1
            for key in offset_changes(og[i], tr[jj]):
                stat[cls][key] += 1
                funcs_of[cls][key].add(og[i][0])
        print("\nImmediates that differ in the pairs with identical opcode sequences (Tricky -> this game):")
        if not stat:
            print("  none")
        for cls in sorted(stat):
            print(f"{cls}  ({n_pairs[cls]} identical pairs)")
            for (t_imm, o_imm, op), n in sorted(stat[cls].items(), key=lambda kv: (kv[0][0], kv[0][1], kv[0][2])):
                nf = len(funcs_of[cls][(t_imm, o_imm, op)])
                print(f"   T {hexs(t_imm):>8} -> OG {hexs(o_imm):>8}  {op:7} x{n} in {nf} function{'s' if nf != 1 else ''}")


if __name__ == "__main__":
    main()
