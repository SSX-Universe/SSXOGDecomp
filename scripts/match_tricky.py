#!/usr/bin/env python3
"""Pair this game's functions with SSX Tricky's by exact code (addresses masked), using the Tricky decomp's
current names and units. Writes docs/evidence/og_vs_tricky_exact.tsv.

    python3 scripts/match_tricky.py [path to the Tricky checkout, default ~/ssxtricky]

Tiers:
  exact      the Tricky function (6+ instructions) has one masked copy in this game's .text and is itself unique
             in Tricky
  neighbour  a function of any length whose masked code follows or precedes an accepted pair on both sides
Masked: jump targets, `lui` immediates, $gp-relative offsets, and the low half of an address built on a `lui`.
Struct offsets are not masked, so a function whose class changed layout between the games is not found: the list
is a lower bound. A pair is a lead for a name and a unit, never proof (docs/name_sources.md).
"""
import os, re, struct, sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TRICKY = os.path.expanduser(sys.argv[1] if len(sys.argv) > 1 and sys.argv[1][0] != "-" else "~/ssxtricky")
DELTA = 0xFF000
OG_TEXT = (0x100000, 0x26A258)
MIN_EXACT = 6


def words(path, start, end):
    data = open(path, "rb").read()
    return list(struct.unpack(f"<{(end - start) // 4}I", data[start - DELTA:end - DELTA]))


def mask(ws):
    """Masked copy of a run of instruction words."""
    out, taint = [], set()
    for w in ws:
        op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
        if op in (2, 3):
            out.append(op << 26)
            if op == 3:
                taint.clear()
            continue
        if op == 15:
            taint.add(rt)
            out.append(w & 0xFFFF0000)
            continue
        if op >= 8 and op not in (16, 17, 18, 19, 28):
            if rs == 28 or rs in taint:
                if op in (9, 13) and rt == rs:
                    taint.discard(rs)
                out.append(w & 0xFFFF0000)
                continue
            if op < 16 or 32 <= op <= 39 or op in (26, 27, 55):
                taint.discard(rt)
        elif op == 0:
            taint.discard((w >> 11) & 31)
        out.append(w)
    return tuple(out)


def strip(ws):
    while ws and ws[-1] == 0:
        ws = ws[:-1]
    return ws


def tricky_funcs():
    syms = {}
    for name in ("symbol_addrs.txt", "sdk_symbol_addrs.txt", "eac_symbol_addrs.txt"):
        p = f"{TRICKY}/config/us/{name}"
        if not os.path.exists(p):
            continue
        for line in open(p, encoding="utf-8", errors="replace"):
            m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+);\s*//.*type:func", line)
            if m:
                syms[int(m.group(2), 16)] = m.group(1)
    units = []
    text = open(f"{TRICKY}/config/us/ssxdvd.yaml", encoding="utf-8").read()
    for m in re.finditer(r"- \[0x([0-9a-fA-F]+), (\w+), ([^\]\s]+)\]", text):
        units.append((int(m.group(1), 16) + DELTA, m.group(2), m.group(3)))
    for m in re.finditer(r"- \{ type: (\w+), start: 0x([0-9a-fA-F]+),(?: vram: 0x[0-9a-fA-F]+,)? name: ([^ }]+) \}", text):
        units.append((int(m.group(2), 16) + DELTA, m.group(1), m.group(3)))
    units.sort()
    text_end = next(a for a, t, n in units if n == "vutext")
    units = [u for u in units if u[0] < text_end]
    return syms, units, text_end


def main():
    syms, units, t_end = tricky_funcs()
    t_words = words(f"{TRICKY}/disc/SLUS_203.26", 0x100000, t_end)
    o_words = words(f"{ROOT}/disc/SLUS_200.95", *OG_TEXT)
    addrs = sorted(a for a in syms if 0x100000 <= a < t_end)

    def unit_of(a):
        lo, hi = 0, len(units) - 1
        while lo < hi:
            mid = (lo + hi + 1) // 2
            if units[mid][0] <= a:
                lo = mid
            else:
                hi = mid - 1
        return units[lo][2]

    funcs = []          # (addr, masked words)
    for i, a in enumerate(addrs):
        end = addrs[i + 1] if i + 1 < len(addrs) else t_end
        ws = strip(t_words[(a - 0x100000) // 4:(end - 0x100000) // 4])
        funcs.append((a, mask(ws)))

    o_mask_all = None
    index = defaultdict(list)
    # index this game's .text by every 8-byte aligned position (functions are .align 3)
    for pos in range(0, len(o_words) - MIN_EXACT, 2):
        index[mask(o_words[pos:pos + MIN_EXACT])].append(pos)

    sig_count = defaultdict(int)
    for a, mw in funcs:
        sig_count[mw] += 1

    def at(pos, raw_len):
        return mask(o_words[pos:pos + raw_len])

    pairs = {}          # tricky index -> (og pos, tier)
    for i, (a, mw) in enumerate(funcs):
        n = len(mw)
        if n < MIN_EXACT or sig_count[mw] != 1:
            continue
        hits = [p for p in index.get(mw[:MIN_EXACT], []) if at(p, n) == mw]
        if len(hits) == 1:
            pairs[i] = (hits[0], "exact")

    used = {p for p, _ in pairs.values()}
    changed = True
    while changed:
        changed = False
        for i in sorted(pairs):
            pos, _ = pairs[i]
            # the function after
            j = i + 1
            if j < len(funcs) and j not in pairs:
                n_i = len(funcs[i][1])
                nxt = (pos + n_i + 1) & ~1
                mw = funcs[j][1]
                if mw and nxt + len(mw) <= len(o_words) and nxt not in used and at(nxt, len(mw)) == mw:
                    pairs[j] = (nxt, "neighbour"); used.add(nxt); changed = True
            # the function before
            j = i - 1
            if j >= 0 and j not in pairs:
                mw = funcs[j][1]
                if mw:
                    prv = (pos - len(mw)) & ~1
                    if prv >= 0 and prv not in used and at(prv, len(mw)) == mw and ((prv + len(mw) + 1) & ~1) == pos:
                        pairs[j] = (prv, "neighbour"); used.add(prv); changed = True

    rows = []
    for i, (pos, tier) in pairs.items():
        a, mw = funcs[i]
        rows.append((0x100000 + pos * 4, len(mw), a, syms[a], unit_of(a), tier))
    rows.sort()
    out = f"{ROOT}/docs/evidence/og_vs_tricky_exact.tsv"
    with open(out, "w", encoding="utf-8") as f:
        f.write("og_addr\tinsns\ttricky_addr\ttricky_name\ttricky_unit\ttier\n")
        for r in rows:
            f.write(f"{r[0]:08X}\t{r[1]}\t{r[2]:08X}\t{r[3]}\t{r[4]}\t{r[5]}\n")
    named = sum(1 for r in rows if not r[3].startswith("func_"))
    print(f"{len(rows)} pairs ({sum(1 for r in rows if r[5] == 'exact')} exact, "
          f"{sum(1 for r in rows if r[5] == 'neighbour')} neighbour), {named} with a Tricky name -> {out}")


if __name__ == "__main__":
    main()
