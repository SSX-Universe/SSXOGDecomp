#!/usr/bin/env python3
"""Start a unit from the SSX Tricky decomp's source for the same file.

    python3 scripts/port_tricky_unit.py <unit> [--tricky-unit <unit>] [--tricky <checkout>] [--dry]

The unit must already be a `cpp` segment with its splat-made src/<unit>.cpp (only INCLUDE_ASM stubs). The script
  1. pairs this game's functions with Tricky's: the pairs of docs/evidence/og_vs_tricky_exact.tsv are anchors, and
     between two anchors the functions are paired in order when both games have the same number there (Tricky's
     type-info functions `__tf...` don't exist in this game and are skipped);
  2. rewrites src/<unit>.cpp: Tricky's lines before its first INCLUDE_ASM, then one INCLUDE_ASM per function of this
     game, followed by Tricky's C++ for it when it is paired;
  3. adds the names to config/symbol_addrs.txt (`// type:func tricky`). A Tricky placeholder name
     (func_<Tricky address>__<class>) gets this game's address.
Tricky text that had no place (its function isn't paired) goes to /tmp/port_<unit>_dropped.txt for a look by hand.
Nothing here is proof: every ported function still has to reach MATCH (scripts/check_func.py), and headers have to
be brought over and checked by hand. Tricky's D_<address> data names are Tricky addresses and are listed at the end.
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


TRICKY = os.path.expanduser(opt("--tricky", "~/ssxtricky"))
t_unit = opt("--tricky-unit")
dry = "--dry" in args
if dry:
    args.remove("--dry")
unit = args[0]
t_unit = t_unit or unit
INC = re.compile(r'^INCLUDE_ASM(?:_FILE)?\("[^"]+",\s*(?:[^,)\s]+,\s*)?([^,)\s]+)\);[ \t]*\n', re.M)


def chunks(text):
    """(preamble, [(name, text after the INCLUDE_ASM line up to the next one)])."""
    ms = list(INC.finditer(text))
    pre = text[:ms[0].start()] if ms else text
    out = []
    for i, m in enumerate(ms):
        end = ms[i + 1].start() if i + 1 < len(ms) else len(text)
        out.append((m.group(1), text[m.end():end]))
    return pre, out


def main():
    src = os.path.join(ROOT, "src", unit + ".cpp")
    og_names = [n for n, _ in chunks(open(src, encoding="utf-8").read())[1]]
    sym_addr = {}
    for line in open(os.path.join(ROOT, "config", "symbol_addrs.txt"), encoding="utf-8"):
        m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+);", line)
        if m:
            sym_addr[m.group(1)] = int(m.group(2), 16)
    og = []
    for n in og_names:
        m = re.match(r"func_([0-9A-F]{8})$", n)
        og.append(int(m.group(1), 16) if m else sym_addr[n])

    pre, t_chunks = chunks(open(os.path.join(TRICKY, "src", t_unit + ".cpp"), encoding="utf-8").read())
    t_all = [n for n, _ in t_chunks]
    t_text = dict(t_chunks)
    t_list = [n for n in t_all if not n.startswith("__tf")]

    pair_by_addr, global_pairs = {}, {}
    for line in open(os.path.join(ROOT, "docs", "evidence", "og_vs_tricky_exact.tsv"), encoding="utf-8"):
        f = line.rstrip("\n").split("\t")
        if f[0] == "og_addr":
            continue
        global_pairs[f[3]] = int(f[0], 16)
        if f[4] == t_unit:
            pair_by_addr[int(f[0], 16)] = f[3]

    t_index = {n: i for i, n in enumerate(t_list)}
    mapping = {}            # og index -> (tricky name, tier)
    anchors = [(i, t_index[pair_by_addr[a]]) for i, a in enumerate(og) if pair_by_addr.get(a) in t_index]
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
    for i, (tn, tier) in mapping.items():
        m = re.match(r"func_([0-9A-F]{8})(.*)$", tn)
        nn = f"func_{og[i]:08X}{m.group(2)}" if m else tn
        new_name[i] = nn
        if m:
            rename[f"func_{m.group(1)}"] = f"func_{og[i]:08X}"
    for tn, addr in global_pairs.items():
        m = re.match(r"func_([0-9A-F]{8})", tn)
        if m:
            rename.setdefault(f"func_{m.group(1)}", f"func_{addr:08X}")

    def fix(text):
        return re.sub(r"func_[0-9A-F]{8}", lambda m: rename.get(m.group(0), m.group(0)), text)

    out = [fix(pre)]
    used = set()
    for i, a in enumerate(og):
        if i in mapping:
            tn = mapping[i][0]
            used.add(tn)
            body = fix(t_text[tn])
            out.append(f'INCLUDE_ASM("{unit}", {new_name[i]});\n{body}')
            if not body.endswith("\n\n"):
                out.append("\n" if body.endswith("\n") else "\n\n")
        else:
            out.append(f'INCLUDE_ASM("{unit}", {og_names[i]});\n\n')
    text = "".join(out).rstrip("\n") + "\n"

    dropped = [(n, t) for n, t in t_chunks if n not in used and t.strip()]
    n_exact = sum(1 for v in mapping.values() if v[1] == "exact")
    print(f"{unit}: {len(og)} functions here, {len(t_list)} in Tricky (without __tf); paired {len(mapping)} "
          f"({n_exact} exact, {len(mapping) - n_exact} by order); {len(og) - len(mapping)} left as stubs")
    left = sorted(set(re.findall(r"\b(?:func|D)_[0-9A-F]{8}\b", text)) - {f"func_{a:08X}" for a in og})
    left = [x for x in left if x not in rename.values()]
    if left:
        print("Tricky addresses still in the text (fix by hand):", " ".join(left))
    if dry:
        return
    open(src, "w", encoding="utf-8").write(text)
    # the same placeholder renames, for the headers brought over by hand
    with open(f"/tmp/port_{unit.replace('/', '_')}_renames.txt", "w", encoding="utf-8") as f:
        for k, v in sorted(rename.items()):
            f.write(f"{k} {v}\n")
    if dropped:
        p = f"/tmp/port_{unit.replace('/', '_')}_dropped.txt"
        with open(p, "w", encoding="utf-8") as f:
            for n, t in dropped:
                f.write(f"===== {n}\n{t}\n")
        print(f"{len(dropped)} Tricky chunks without a place -> {p}")
    with open(os.path.join(ROOT, "config", "symbol_addrs.txt"), "a", encoding="utf-8") as f:
        for i in sorted(mapping):
            if new_name[i] not in sym_addr:
                f.write(f"{new_name[i]} = 0x{og[i]:08X}; // type:func tricky\n")


if __name__ == "__main__":
    main()
