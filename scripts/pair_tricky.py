#!/usr/bin/env python3
"""Pair this game's functions, variables and vtables with SSX Tricky's, also where the code changed between the games.

    python3 scripts/pair_tricky.py [--test]      writes docs/evidence/og_vs_tricky_pairs.tsv and og_vs_tricky_data.tsv

Starts from the exact pairs of scripts/match_tricky.py (run that first) and spreads from them, round by round:
  call       two paired functions call the two at the same place of their aligned code
  vtable     the two are in the same slot of two paired vtables
  order      both lie between the same two paired functions, in the same order, and look alike
Data is paired by where paired functions refer to it. A pair is kept only when each side is the other's best.

Columns: og_addr, tricky_addr, how, votes (places that agree), against (places that say something else), likeness (0-1,
of the two functions' instructions without registers), og_name, tricky_name, tricky_unit.
--test leaves the names both projects already share out of the seeds and says how often the result agrees with them.
A pair is a lead for a name, never proof (docs/name_sources.md).
"""
import bisect, collections, difflib, glob, os, re, struct, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
if not os.path.exists(ROOT + "/config/ssx_us.yaml"):
    ROOT = os.path.expanduser("~/ssxog")
sys.path.insert(0, ROOT + "/scripts")
import match_tricky as mt

E = re.compile(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;(.*)")


class Game:
    def __init__(self, exe, gp, text_end):
        self.d = open(exe, "rb").read()
        ph, n = struct.unpack_from("<I", self.d, 28)[0], struct.unpack_from("<H", self.d, 44)[0]
        self.seg = [struct.unpack_from("<8I", self.d, ph + 32 * i) for i in range(n)]
        self.gp, self.text_end = gp, text_end
        self.f = {}      # addr -> (tokens, refs)
        self.names = {}

    def rd(self, a, n):
        for t, off, va, pa, fs, ms, fl, al in self.seg:
            if va <= a and a + n <= va + fs:
                return self.d[off + a - va:off + a - va + n]
        return b""

    def load(self, starts):
        starts = sorted(starts)
        self.starts = starts
        for i, a in enumerate(starts):
            e = starts[i + 1] if i + 1 < len(starts) else self.text_end
            raw = self.rd(a, e - a)
            ws = mt.strip(list(struct.unpack(f"<{len(raw)//4}I", raw[:len(raw)//4*4])))
            self.f[a] = self.tokens(ws)

    def tokens(self, ws):
        tok, refs, hi = [], {}, {}
        for i, w in enumerate(ws):
            op, rs, rt, imm = w >> 26, w >> 21 & 31, w >> 16 & 31, w & 0xFFFF
            s = imm - 0x10000 if imm & 0x8000 else imm
            if op in (2, 3):
                tok.append((op,)); refs[i] = ("c", (w & 0x3FFFFFF) << 2)
                continue
            if op == 15:
                hi[rt] = imm << 16; tok.append((15, imm if imm >= 0x3000 else 0)); continue
            if op == 0:
                tok.append((0, w & 63, w >> 6 & 31)); hi.pop(w >> 11 & 31, None); continue
            if op in (16, 17, 18, 28):
                tok.append((op, rs if rs >= 16 or op != 17 else rs, w & 63)); continue
            if op in (1, 4, 5, 6, 7, 20, 21, 22, 23):
                tok.append((op, rt if op == 1 else 0)); continue
            if rs == 28 and op in (9, 25, *range(32, 64)):
                refs[i] = ("d", self.gp + s); tok.append((op, "gp")); continue
            if rs in hi and op in (9, 25, *range(32, 64)):
                refs[i] = ("d", hi[rs] + s); tok.append((op, "ad"))
                if op == 9 and rt == rs: hi.pop(rs, None)
                continue
            tok.append((op, imm))
            if op in (8, 9, 10, 11, 12, 13, 14, 24, 25) or 32 <= op < 40: hi.pop(rt, None)
        return tok, refs

    def text(self, a):
        b = self.rd(a, 1) and (self.rd(a, 64) or self.rd(a, 16))
        s = b.split(b"\0")[0] if b else b""
        return s if len(s) >= 5 and all(32 <= c < 127 or c in (9, 10) for c in s) else None


def like(a, b):
    """Likeness of two token lists by their pairs of neighbouring instructions."""
    if not a or not b: return 0.0
    if len(a) < 4 or len(b) < 4: return 1.0 if a == b else 0.3 * (len(a) == len(b))
    ca, cb = collections.Counter(zip(a, a[1:])), collections.Counter(zip(b, b[1:]))
    return 2 * sum((ca & cb).values()) / (len(a) + len(b) - 2)


def main():
    test = "--test" in sys.argv
    og = Game(ROOT + "/disc/SLUS_200.95", 0x2C8FF0, 0x26A258)
    tsy, units, t_end = mt.tricky_funcs()
    tk = Game(mt.TRICKY + "/disc/SLUS_203.26", 0, t_end)
    for l in open(mt.TRICKY + "/config/us/ssxdvd.yaml"):
        m = re.search(r"gp_value:\s*0x([0-9A-Fa-f]+)", l)
        if m: tk.gp = int(m[1], 16)
    assert tk.gp
    ostart = {}
    for p in glob.glob(ROOT + "/asm/nonmatchings/**/*.s", recursive=True):
        s = open(p, errors="replace").read()
        g = re.search(r"(?m)^\s*glabel (\S+)", s); a = re.search(r"/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/", s)
        if g and a: ostart[int(a[1], 16)] = g[1]
    osy, tsall = {}, {}
    for l in open(ROOT + "/config/symbol_addrs.txt"):
        m = E.match(l)
        if m:
            osy.setdefault(int(m[2], 16), m[1])
            if "type:func" in m[3]: ostart.setdefault(int(m[2], 16), m[1])
    for fn in ("symbol_addrs.txt", "rodata_labels.txt", "eac_symbol_addrs.txt", "sdk_symbol_addrs.txt"):
        p = mt.TRICKY + "/config/us/" + fn
        if os.path.exists(p):
            for l in open(p, errors="replace"):
                m = E.match(l)
                if m: tsall.setdefault(int(m[2], 16), m[1])
    og.load([a for a in ostart if 0x100000 <= a < 0x26A258])
    tk.load([a for a in tsy if 0x100000 <= a < t_end])
    unit = lambda a: units[bisect.bisect_right([u[0] for u in units], a) - 1][2]
    print(len(og.f), "functions here,", len(tk.f), "in Tricky")

    tname = {n: a for a, n in tsy.items()}
    known = {a: tname[n] for a, n in ostart.items() if n in tname and "func_" not in n and not n.startswith("_GLOBAL_")}
    pairs, how = {}, {}
    for l in open(ROOT + "/docs/evidence/og_vs_tricky_exact.tsv").read().splitlines()[1:]:
        c = l.split("\t"); o, t = int(c[0], 16), int(c[2], 16)
        if o in og.f and t in tk.f and not (test and o in known): pairs[o] = t; how[o] = c[5]
    fixed = dict(pairs)
    if not test:
        rev = {t: o for o, t in fixed.items()}
        for o, t in known.items():
            if o not in fixed and t not in rev and like(og.f[o][0], tk.f[t][0]) > 0.35: fixed[o] = t; how[o] = "name"
        pairs = dict(fixed)
    # texts used by one function only on each side
    def by_text(g):
        d = collections.defaultdict(set)
        for a, (tok, refs) in g.f.items():
            for k, r in refs.values():
                if k == "d":
                    s = g.text(r)
                    if s: d[s].add(a)
        return d
    bo, bt = by_text(og), by_text(tk)
    textv = collections.defaultdict(collections.Counter)
    for s, fs in bo.items():
        if len(fs) == 1 and len(bt.get(s, ())) == 1: textv[next(iter(fs))][next(iter(bt[s]))] += 1

    cache, lk = {}, {}
    def aligned(o, t):
        if (o, t) not in cache:
            a, ra = og.f[o]; b, rb = tk.f[t]
            out = []
            if len(a) * len(b) < 6e6:
                for i, j, n in difflib.SequenceMatcher(None, a, b, autojunk=False).get_matching_blocks():
                    for k in range(n):
                        if i + k in ra and j + k in rb and ra[i + k][0] == rb[j + k][0] and n > 1:
                            out.append((ra[i + k], rb[j + k]))
            cache[o, t] = out
        return cache[o, t]
    def L(o, t):
        if (o, t) not in lk: lk[o, t] = like(og.f[o][0], tk.f[t][0])
        return lk[o, t]

    for rnd in range(14):
        fv, dv, votes = collections.defaultdict(collections.Counter), collections.defaultdict(collections.Counter), {}
        for o, c in textv.items():
            for t, n in c.items(): fv[o][t] += 2 * n
        for o, t in pairs.items():
            if L(o, t) < 0.3: continue
            seen = set()
            for (k, x), (_, y) in aligned(o, t):
                if (x, y) in seen: continue
                seen.add((x, y))
                if k == "c": fv[x][y] += 1
                else: dv[x][y] += 1
        # vtables: data whose words are functions on both sides
        for x, c in dv.items():
            y, n = c.most_common(1)[0]
            wo, wt = og.rd(x, 512), tk.rd(y, 512)
            for i in range(0, min(len(wo), len(wt)) - 7, 8):
                po, pt = struct.unpack_from("<I", wo, i + 4)[0], struct.unpack_from("<I", wt, i + 4)[0]
                if i and not (po in og.f and pt in tk.f):
                    if po or pt: break
                    continue
                if po in og.f and pt in tk.f: fv[po][pt] += 1; votes[po, pt] = "vtable"
        new = dict(fixed); why = {o: how.get(o, "exact") for o in fixed}
        taken = collections.Counter(new.values())
        cand = []
        for o, c in fv.items():
            if o in new or o not in og.f: continue
            tot = sum(c.values())
            for t, n in c.most_common(3):
                if t in tk.f: cand.append((n * (0.3 + L(o, t)), n, tot - n, o, t))
        cand.sort(key=lambda r: -r[0])
        for s, n, ag, o, t in cand:
            if o in new or taken[t]: continue
            l = L(o, t); small = len(og.f[o][0]) < 6
            if n > ag and (l > 0.45 or n >= 2 and l > 0.25 or n >= 4) and not (small and n < 2 and l < 1):
                new[o] = t; taken[t] += 1; why[o] = votes.get((o, t), "call")
        # order: gaps between pairs that keep the order in both games
        ks = sorted(new); good = []
        for i, o in enumerate(ks):      # keep a pair as an anchor when a neighbour pair is near on both sides
            for j in (i - 1, i + 1):
                if 0 <= j < len(ks) and abs(new[ks[j]] - new[o]) < 0x3000 and (new[ks[j]] > new[o]) == (ks[j] > o):
                    good.append(o); break
        for a, b in zip(good, good[1:]):
            if not 0 < new[b] - new[a] < 0x8000: continue
            oi = og.starts[bisect.bisect_right(og.starts, a):bisect.bisect_left(og.starts, b)]
            ti = tk.starts[bisect.bisect_right(tk.starts, new[a]):bisect.bisect_left(tk.starts, new[b])]
            oi = [x for x in oi if x not in new]; ti = [y for y in ti if not taken[y]]
            if not oi or not ti or len(oi) * len(ti) > 20000: continue
            n, m = len(oi), len(ti); D = [[0.0] * (m + 1) for _ in range(n + 1)]
            sc = lambda i, j: max(0.0, L(oi[i], ti[j]) - 0.4 + (0.15 if fv.get(oi[i], {}).get(ti[j]) else 0))
            for i in range(n - 1, -1, -1):
                for j in range(m - 1, -1, -1):
                    D[i][j] = max(D[i + 1][j], D[i][j + 1], D[i + 1][j + 1] + sc(i, j))
            i = j = 0
            while i < n and j < m:
                if sc(i, j) > 0 and D[i][j] == D[i + 1][j + 1] + sc(i, j):
                    o, t = oi[i], ti[j]
                    if len(og.f[o][0]) >= 6 or (n == m) or fv.get(o, {}).get(t):
                        if L(o, t) > 0.55 or n == m and L(o, t) > 0.45: new[o] = t; taken[t] += 1; why[o] = "order"
                    i += 1; j += 1
                elif D[i][j] == D[i + 1][j]: i += 1
                else: j += 1
        same = new == pairs
        pairs = new
        print(f"round {rnd}: {len(pairs)}", collections.Counter(why.values()).most_common())
        if same: break
    if test:
        ok = [o for o in known if pairs.get(o) == known[o]]; bad = [o for o in known if o in pairs and pairs[o] != known[o]]
        print(f"names shared {len(known)}: agree {len(ok)}, differ {len(bad)}, not found {len(known)-len(ok)-len(bad)}")
        c = collections.Counter((why[o], pairs[o] == known[o]) for o in known if o in pairs); print(c)
        for lo in range(2, 10):
            g = [o for o in known if o in pairs and int(L(o, pairs[o]) * 10) == lo]
            if g: print(lo / 10, len(g), sum(pairs[o] == known[o] for o in g))
        for o in bad[:40]: print(f"{o:08X} {ostart[o]} -> {tsy[pairs[o]]} {why[o]} {L(o,pairs[o]):.2f}")
        return
    with open(ROOT + "/docs/evidence/og_vs_tricky_pairs.tsv", "w") as f:
        f.write("og_addr\ttricky_addr\thow\tvotes\tagainst\tlikeness\tog_name\ttricky_name\ttricky_unit\n")
        for o in sorted(pairs):
            t = pairs[o]; c = fv.get(o, {}); n = c.get(t, 0)
            f.write(f"{o:08X}\t{t:08X}\t{why[o]}\t{n}\t{sum(c.values())-n if c else 0}\t{L(o,t):.2f}\t{ostart[o]}\t{tsy[t]}\t{unit(t)}\n")
    rd = collections.defaultdict(collections.Counter)
    for x, c in dv.items():
        for y, n in c.items(): rd[y][x] += n
    with open(ROOT + "/docs/evidence/og_vs_tricky_data.tsv", "w") as f:
        f.write("og_addr\ttricky_addr\tvotes\tagainst\tog_name\ttricky_name\n"); k = 0
        for x in sorted(dv):
            y, n = dv[x].most_common(1)[0]
            if y not in tsall or rd[y].most_common(1)[0][0] != x: continue
            k += 1; f.write(f"{x:08X}\t{y:08X}\t{n}\t{sum(dv[x].values())-n}\t{osy.get(x,'')}\t{tsall[y]}\n")
    print(len(pairs), "function pairs,", k, "data pairs with a Tricky name")


main()
