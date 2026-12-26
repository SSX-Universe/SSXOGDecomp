#!/usr/bin/env python3
"""Run retail's and our compiled function on the same random memory and compare what they do.

    python3 scripts/compare_run.py <unit> <symbol>... [-n trials] [-v]     named functions
    python3 scripts/compare_run.py --unit <unit>... [options]              their functions MATCHING.md lists
    python3 scripts/compare_run.py --all [options]                         every function not MATCH
    python3 scripts/compare_run.py --selftest <count> [options]            a sample of MATCH functions (must agree)

Options: -n trials (default 200), -t seconds per function (default 45; trials stop there), -j processes (default 2),
-v full argument bytes. Run from the repo root, venv active, after a build (it reads obj/target and obj/current).
A unit argument of --unit may be a prefix ending in / or * (e.g. ai/*).

One line per function: verdict, unit, symbol, trials compared, share of retail instructions executed.
  agrees    same calls in the same order with the same parameters, the same memory at each call and at the end,
            the same return value
  differs   one of those is not the same; the indented lines say what and in how many trials
  weak      it differs only where the result is less telling: the trial had already used an invalid pointer (below
            0x10000, above 0x80000000 or unaligned), the bytes behind a stack pointer argument (frame layouts
            differ), or a return value that no retail caller reads
  norun     could not be compared (the reason follows)
"Agrees" is evidence, not proof: only the covered instructions ran, on random memory.

What is compared, and what is deliberately not:
  - the parameters of a call are the registers the retail callee reads before writing them (followed through its own
    calls), so unused argument registers don't count; for calls through a pointer, and variadic callees, the
    argument registers that both sides have set since the last call;
  - calls are the same if their targets have the same address (two names for one function);
  - the return value counts if a retail caller reads it, or (weak) our source declares one;
  - stack memory is private: only what is passed to a callee by pointer is looked at, 16 bytes of it; where the
    retail callee stores through such a pointer, both sides get the same made-up words;
  - memset and memcpy are carried out;
  - a trial where a side reaches the step or call limit compares only the calls both made (and says "loop" if
    retail returns quickly and ours never does);
  - floats are compared with a small tolerance; the FPU has no NaN or infinity and no denormals, as the EE's.
What it cannot see: callees are not run (their results are random, derived from the callee and the call number, so
reordered calls show up as differences); a callee writes nothing through other pointers than stack ones (and
the few hooks in Run.call); a load from a data table that only our object holds reads our bytes (right for tables, wrong for
a .bss static, which reads as zero).
Environment: POKE=hexaddr:n,... gives words a random value below n (hexaddr:=hex a fixed one,
hexaddr:!hex one that stores don't change); STKLEN, RETPTR=<symbol prefix> (that callee
returns a pointer). SEED0=n starts the trials at seed n."""
import os, difflib, bisect
import re, struct, subprocess, json, sys, random, zlib, math, collections, glob, time, signal, multiprocessing
sys.path.insert(0, 'scripts')
import check_strings

retail = open(check_strings.ELF, 'rb').read()
GP = 0x2C8FF0
STK = 0x70000000
M32 = 0xffffffff
U = {x['name']: x for x in json.load(open('objdiff.json'))['units']}
SYM = {}
for f in ('config/symbol_addrs.txt', 'config/lib_symbol_addrs.txt'):
    try:
        for l in open(f):
            m = re.match(r'\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;', l)
            if m:
                SYM.setdefault(m[1], int(m[2], 16))
    except OSError:
        pass


def symaddr(n):
    if n in SYM:
        return SYM[n]
    m = re.match(r'func_([0-9A-F]{8})__', n)          # our source's guess at a placeholder's signature
    if m:
        return int(m[1], 16)
    m = re.match(r'(?:D|jtbl|func)_([0-9A-Fa-f]{4,8})$', n)
    if m:
        return int(m[1], 16)
    return 0x60000000 + (zlib.crc32(n.encode()) & 0xffff) * 0x1000


# the bytes of the POKE words that stores leave alone
HELD = {int(i.split(':')[0], 16) + q for i in os.environ.get('POKE', '').split(',') if ':!' in i for q in range(4)}


SECBASE_KIND = {'d': '.data', 'r': '.rodata', 'g': '.sdata', 's': '.sbss', 'b': '.bss'}
SECBASE = {'.rodata': 0x74000000, '.data': 0x75000000, '.sdata': 0x76000000, '.bss': 0x77000000, '.sbss': 0x78000000,
           '.text': 0x79000000}


def addend(ins):
    a = ins[1]
    if a and a[-1].endswith(')'):
        return int(a[-1].split('(')[0], 0)
    try:
        return int(a[-1], 0)
    except (ValueError, IndexError):
        return None


class Obj:
    def __init__(self, path, is_retail):
        self.path, self.retail, self.anchors = path, is_retail, {}
        self.secs = check_strings.sections(path)
        s = self.secs.get('.reginfo')
        self.gp0 = struct.unpack_from('<i', s, 20)[0] if s else 0
        self.dis = subprocess.run(['mips-linux-gnu-objdump', '-drz', '--no-show-raw-insn', '-M', 'no-aliases', path],
                                  capture_output=True, text=True).stdout.splitlines()
        nm = subprocess.run(['mips-linux-gnu-nm', path], capture_output=True, text=True).stdout.splitlines()
        self.local = {}
        for l in nm:
            p = l.split()
            if len(p) == 3 and p[1] in 'dDrRgGsSbBtT':
                self.local[p[2]] = (p[1].lower(), int(p[0], 16))
        if not is_retail:
            self.relocate()

    def relocate(self):
        """Fill in the addresses in our data sections: functions become retail's addresses, our own data the
        address this interpreter gives it. A .text-relative word inside a function (a jump table) stays."""
        starts = {off: n for n, (k, off) in self.local.items() if k == 't'}
        for sec in ('.rodata', '.data', '.sdata'):
            if not self.secs.get(sec):
                continue
            r = subprocess.run(['mips-linux-gnu-objdump', '-r', '-j', sec, self.path], capture_output=True,
                               text=True).stdout
            data = bytearray(self.secs[sec])
            for l in r.splitlines():
                p = l.split()
                if len(p) != 3 or p[1] != 'R_MIPS_32':
                    continue
                at, name = int(p[0], 16), p[2]
                add = struct.unpack_from('<I', data, at)[0]
                if name in SYM:
                    v = SYM[name] + add
                elif name == '.text':
                    if add not in starts or starts[add] not in SYM:
                        continue
                    v = SYM[starts[add]]
                elif name in SECBASE:
                    v = SECBASE[name] + add
                elif name in self.local:
                    kind, off = self.local[name]
                    if kind == 't':
                        continue
                    v = SECBASE[{'d': '.data', 'r': '.rodata', 'g': '.sdata', 's': '.sbss', 'b': '.bss'}[kind]] + off + add
                elif name.startswith(('.L', '$L')):
                    continue
                else:
                    v = symaddr(name) + add
                struct.pack_into('<I', data, at, v & M32)
            self.secs[sec] = bytes(data)

    def tr(self, v):
        """Our object's address of data or a function, as retail's address when the pairing knows it."""
        if not (0x60000000 <= v < 0x70000000 or 0x74000000 <= v < 0x7a000000) or self.retail:
            return v
        base = v & 0xff000000 if v >= 0x74000000 else v & ~0xfff
        best = None
        for ours in self.anchors:
            if base <= ours <= v < ours + 0x800 and (best is None or ours > best):
                best = ours
        if best is not None:
            return (self.anchors[best] + v - best) & M32
        return v

    def moved(self, section, off):
        """How far to move a section-relative reference of our object so that it lands on retail's copy of the same
        variable. A table then reads retail's neighbours when an index is out of its range, as the linked game does."""
        if not hasattr(self, 'named'):
            self.named = {}
            # objdump, not nm: nm calls a .sdata symbol "D" like a .data one
            dump = subprocess.run(['mips-linux-gnu-objdump', '-t', self.path], capture_output=True, text=True).stdout
            for l in dump.splitlines():
                m = re.match(r'([0-9a-f]+) .{7} (\.data|\.sdata|\.rodata|\.sbss|\.bss)\s+([0-9a-f]+) (?:\S+ )?(\S+)$', l)
                if not m:
                    continue
                at, where, size, n = int(m[1], 16), m[2], int(m[3], 16), m[4]
                if (n in SYM or re.match(r'D_[0-9A-F]{8}$', n)) and 0x277900 <= symaddr(n) < 0x400000:
                    self.named.setdefault(where, []).append((at, size, n))
            for l in self.named.values():
                l.sort()
        syms = self.named.get(section, [])
        i = bisect.bisect_right(syms, (off, 1 << 32)) - 1
        if i < 0 or off >= syms[i][0] + syms[i][1]:
            return 0
        return symaddr(syms[i][2]) - (SECBASE[section] + syms[i][0])

    def pair(self, retail_obj, sym):
        """Anchors for tr(): where the two functions refer to the same datum or function."""
        self.anchors = {}
        if not hasattr(self, 'funcs'):
            self.funcs = {off: n for n, (k, off) in self.local.items() if k == 't' and n in SYM}
        for off, n in self.funcs.items():
            self.anchors[SECBASE['.text'] + off] = SYM[n]
        a, b = retail_obj.func(sym)[0], self.func(sym)[0]
        theirs, high = [], {}
        for op, args, rel in a:             # every address retail's instructions refer to
            at = None
            imm = addend((op, args))
            mem = args and re.match(r'-?\d+\((\w+)\)', args[-1])
            reg = mem[1] if mem else args[1] if op in ('addiu', 'ori') and len(args) == 3 else None
            if rel and rel[0] in ('R_MIPS_LO16', 'R_MIPS_GPREL16'):
                at = symaddr(rel[1]) + imm
            elif not rel and reg == 'gp' and imm is not None:
                at = GP + imm
            elif not rel and reg in high and imm is not None:
                at = high[reg] + imm
            if op == 'lui' and not rel:
                high[args[0]] = int(args[1], 0) << 16
            elif args and not mem:
                high.pop(args[0], None)
            theirs.append(None if at is None else at & M32)
        m = difflib.SequenceMatcher(None, [i[0] for i in a], [i[0] for i in b], autojunk=False)
        for i, j, n in m.get_matching_blocks():
            for k in range(n):
                y, at = b[j + k], theirs[i + k]
                if at is None or not y[2] or y[2][0] not in ('R_MIPS_LO16', 'R_MIPS_GPREL16'):
                    continue
                name, ay = y[2][1], addend(y)
                if ay is None or (a[i + k][2] and a[i + k][2][1].startswith('jtbl')):
                    continue
                if name in SECBASE:
                    if name == '.rodata':    # strings and jump tables are compared, not assumed
                        continue
                    base = SECBASE[name] + (self.gp0 if y[2][0] == 'R_MIPS_GPREL16' else 0)
                elif name in self.local and name not in SYM and not re.match(r'D_[0-9A-F]{8}', name):
                    kind, off = self.local[name]
                    base = SECBASE[{'d': '.data', 'r': '.rodata', 'g': '.sdata', 's': '.sbss', 'b': '.bss',
                                    't': '.text'}[kind]] + off
                elif name not in SYM and not re.match(r'(D|func)_[0-9A-F]{4,8}$', name):
                    base = symaddr(name)
                else:
                    continue
                key = (base + ay) & M32
                if name == '.sdata':
                    # a string literal must not be moved onto another string by a mispaired instruction
                    off = key - SECBASE[name]
                    text = self.secs[name][off:].split(b'\0')[0] if 0 <= off < len(self.secs[name]) else b''
                    if len(text) > 1 and all(32 <= c < 127 for c in text) and 0x277900 <= at < 0x2C5B58 \
                            and retail[at - 0xFF000:at - 0xFF000 + len(text) + 1] != text + b'\0':
                        at = key
                self.anchors[key] = at

        # data our object defines under a name retail has too: exact, so it overrides the pairing above
        used = {i[2][1] for i in a if i[2]}
        named = {}
        for n, (k, off) in self.local.items():
            sec = {'d': '.data', 'g': '.sdata', 's': '.sbss', 'b': '.bss'}.get(k)
            if sec:
                named.setdefault(sec, []).append((off, n))
        for sec, syms in named.items():
            syms.sort()
            for i, (off, n) in enumerate(syms):
                if n in SYM or re.match(r'D_[0-9A-F]{8}$', n):
                    start = SECBASE[sec] + off
                    end = SECBASE[sec] + next((o for o, _ in syms[i + 1:] if o > off), off + 0x800)
                    # a D_ name says its address outright, and so does a name that retail's function refers to too; any
                    # other name can be one file's static that shares its name with another's, so it only fills in
                    # where the pairing of instructions found nothing
                    exact = n.startswith('D_') or n in used
                    if exact:
                        for key in [k for k in self.anchors if start <= k < end]:
                            del self.anchors[key]
                    for k in range(0, max(end - start, 1), 0x400):
                        if exact or start + k not in self.anchors:
                            self.anchors[start + k] = (symaddr(n) + k) & M32

    def func(self, sym):
        if not hasattr(self, 'cache'):
            self.cache, self.labels, self.starts = {}, {}, {}
            for i, l in enumerate(self.dis):
                if l.endswith('>:'):
                    m = re.match(r'^([0-9a-f]+) <(\.L\w+)>:', l)
                    if m:
                        self.labels[m[2]] = m[1]
                    m = re.match(r'^[0-9a-f]+ <(.*)>:$', l)
                    if m:
                        self.starts[m[1]] = i
        if sym not in self.cache:
            self.cache[sym] = self.parse(sym)
        return self.cache[sym]

    def parse(self, sym):
        if sym not in self.starts:
            raise Exception('symbol not in %s' % self.path)
        start = self.starts[sym]
        base = int(self.dis[start].split()[0], 16)
        ins, idx = [], {}
        for l in self.dis[start + 1:]:
            if re.match(r'^[0-9a-f]+ <(?!\.L)', l):
                break
            if 'R_MIPS' in l:
                p = l.split()
                # binutils shows a section's $gp offset as an addend (".sdata+0x4000"); the instruction holds it too
                name = re.sub(r'^(\.\w+)\+0x[0-9a-f]+$', r'\1', p[2]) if p[1] == 'R_MIPS_GPREL16' else p[2]
                ins[-1][2] = (p[1], name)
                continue
            m = re.match(r'^\s*([0-9a-f]+):\s+(\S+)\s*(.*)', l)
            if m:
                idx[int(m[1], 16)] = len(ins)
                ins.append([m[2], [x.strip() for x in m[3].split(',')] if m[3] else [], None])
        labels = self.labels
        for i in ins:
            if i[2] and i[2][0] == 'R_MIPS_PC16' and i[2][1] in labels:
                i[1][-1] = labels[i[2][1]]
                i[2] = None
        return ins, idx, base


def f2b(x):
    if x != x:
        return 0x7fffffff
    try:
        r = struct.unpack('<I', struct.pack('<f', x))[0]
    except (OverflowError, ValueError):
        return 0x7f7fffff if x > 0 else 0xff7fffff
    if r & 0x7f800000 == 0x7f800000:
        return (r & 0x80000000) | 0x7f7fffff
    if r & 0x7f800000 == 0:
        return r & 0x80000000
    return r


def b2f(b):
    """The EE's reading of a bit pattern: exponent 255 is just a very large number, denormals are zero."""
    b &= M32
    e = b & 0x7f800000
    if e == 0x7f800000:
        return math.copysign((1 + (b & 0x7fffff) / 8388608.0) * 2.0 ** 128, -1 if b >> 31 else 1)
    if e == 0:
        return -0.0 if b >> 31 else 0.0
    return struct.unpack('<f', struct.pack('<I', b))[0]


def s32(v):
    v &= M32
    return v - (1 << 32) if v >> 31 else v


def sx(v):  # 32-bit result sign-extended to 64
    return s32(v) & 0xffffffffffffffff


class Stop(Exception):
    pass


class Run:
    def __init__(self, obj, sym, seed):
        self.o, self.seed = obj, seed
        self.ins, self.idx, self.base = obj.func(sym)
        self.sym = sym
        self.M = {}
        self.writes = set()
        self.trace = []
        self.consts = CONSTS
        self.cov = set()
        self.profile = seed % 4
        self.first = None
        self.words = {}
        self.dirty = False

    def word(self, a):
        w = self.words.get(a)
        if w is None:
            w = self.words[a] = self.random_word(a)
        return w

    def random_word(self, a):
        h = zlib.crc32(struct.pack('<II', a & M32, self.seed))
        k = h % 16
        v = h >> 8
        if self.profile == 3 and k < 6 and h & 0x100:
            k = 15                      # mostly pointers: follows long chains without reaching null
        if self.consts and (h >> 4) % (2 if self.profile == 2 else 5) == 0:
            return self.consts[(h >> 9) % len(self.consts)]
        if k < 4:
            return 0
        if k < 6:
            return 1
        if k == 6:
            return v % 12
        if k == 7:
            return v % 40
        if k == 8:
            return [M32, M32, -999 & M32, -999 & M32, (-2 - v % 10) & M32, v % 1000][(v >> 4) % 6]
        if k < 11:
            return f2b((v % 4000 - 2000) / 8.0)
        if k == 11:
            return f2b((v % 64) / 32.0)
        return 0x20000000 + (v % 0x100000) * 16

    def byte(self, a):
        if a in self.M:
            return self.M[a]
        if STK - 0x100000 <= a < STK + 0x100000:
            return 0
        for n, b in SECBASE.items():
            if b <= a < b + 0x100000 and not self.o.retail:
                s = self.o.secs.get(n, b'')
                return s[a - b] if a - b < len(s) else 0
        if 0x277900 <= a < 0x2C5B58:
            return retail[a - 0xFF000]
        return (self.word(a & ~3) >> (8 * (a & 3))) & 255

    def check(self, a, n):
        if a < 0x10000 or a >= 0x80000000 or (n <= 8 and a & (n - 1)):
            self.dirty = True

    def byte0(self, a):
        return self.byte(a & M32)

    def load0(self, a, n):
        return sum(self.byte0(a + k) << (8 * k) for k in range(n))

    def load(self, a, n):
        a = self.o.tr(a & M32)
        self.check(a, n)
        return sum(self.byte(a + k) << (8 * k) for k in range(n))

    def store(self, a, v, n):
        a = self.o.tr(a & M32)
        self.check(a, n)
        for k in range(n):
            if a + k not in HELD:
                self.M[a + k] = (v >> (8 * k)) & 255
            self.writes.add(a + k)

    def jump_index(self, t):
        if not self.o.retail:
            return self.idx.get(t)
        if self.first is None:
            fs = glob.glob('asm/nonmatchings/*/*/%s.s' % self.sym) + glob.glob('asm/nonmatchings/*/%s.s' % self.sym)
            self.first = int(re.search(r'/\* \w+ ([0-9A-F]{8}) ', open(fs[0]).read())[1], 16) if fs else symaddr(self.sym)
        return self.idx.get(self.base + t - self.first)

    def relval(self, rel, imm):
        """address for a HI16/LO16/GPREL relocation"""
        name = rel[1]
        if not self.o.retail:
            if name in SECBASE:
                return SECBASE[name]
            if name in self.o.local and name not in SYM and not re.match(r'D_[0-9A-F]{8}', name):
                kind, off = self.o.local[name]
                sec = {'d': '.data', 'r': '.rodata', 'g': '.sdata', 's': '.sbss', 'b': '.bss', 't': '.text'}[kind]
                return SECBASE[sec] + off
        return symaddr(name)

    def go(self, args, fargs, maxsteps=30000):
        R = collections.defaultdict(int)
        F = collections.defaultdict(int)
        V = collections.defaultdict(lambda: [0, 0, 0, 0])
        V['vf0'] = [0, 0, 0, 0x3f800000]                # the VU's constant register: (0, 0, 0, 1)
        ACC = [0.0] * 4
        ACC_Q = [0.0]
        RND = [0x2a5a5a]
        CTRL = {}
        for i, r in enumerate('a0 a1 a2 a3 t0 t1 t2 t3'.split()):
            R[r] = args[i]
        for i in range(8):
            F['$f%d' % (12 + i)] = fargs[i]
        R['sp'] = STK
        R['gp'] = GP
        R['ra'] = 0xdead0000
        for k in range(8):
            val = 0x1000 + 0x111 * (k + 1) + self.seed % 3
            for q in range(8):
                self.M.setdefault(STK + 8 * k + q, (val >> (8 * q)) & 255)
        for item in os.environ.get('POKE', '').split(','):
            if item:
                ad, n = item.split(':')
                if n[0] in '=!':                              # a fixed word (a hardware register's ready value)
                    v = int(n[1:], 16)
                else:
                    v = zlib.crc32(('%s|%d' % (ad, self.seed)).encode()) % int(n)
                for q in range(4):
                    self.M.setdefault(int(ad, 16) + q, (v >> (8 * q)) & 255)
        fresh = set()
        cc = False
        hi = lo = hi1 = lo1 = 0
        pc = 0
        steps = 0
        ncall = 0
        ins, idx = self.ins, self.idx

        def fr(n):
            n = n.lstrip('$')
            names = {'fv0': 0, 'fv1': 2, 'ft0': 4, 'ft1': 5, 'ft2': 6, 'ft3': 7, 'ft4': 8, 'ft5': 9, 'ft6': 10,
                     'ft7': 11, 'fa0': 12, 'fa1': 13, 'fa2': 14, 'fa3': 15, 'fa4': 16, 'fa5': 17, 'fa6': 18,
                     'fa7': 19, 'ft8': 18, 'ft9': 19, 'ft10': 1, 'ft11': 3, 'fs0': 20, 'fs1': 22, 'fs2': 24,
                     'fs3': 26, 'fs4': 28, 'fs5': 30}
            if n.startswith('f') and n[1:].isdigit():
                return '$f%s' % n[1:]
            return n

        def G(r):
            return 0 if r == 'zero' else R[r]

        def W(r, v):
            if r != 'zero':
                R[r] = v
                fresh.add(r)

        def FW(r, v):
            F[fr(r)] = v & M32
            fresh.add(fr(r))

        def FG(r):
            return F[fr(r)]

        def imm(s):
            return int(s, 0)

        def step(op, a, rel, at=None):
            nonlocal cc, hi, lo, hi1, lo1
            if op == 'sll' and a and a[0] == 'zero' or op == 'nop' or op in ('break', 'sync', 'sync.p', 'sync.l'):
                return
            if op == 'cache':                    # flushing changes no memory the program can see
                return
            if op.startswith(('v', 'lqc2', 'sqc2', 'qm')):
                # the disassembly may write the fields on a register's name ($vf5xyzw); one letter is a broadcast
                a = [re.sub(r'(vf\d+)[xyzw]{2,4}(?!\w)', r'\1', x) for x in a]
            if a and a[-1].endswith(')'):
                m = re.match(r'(-?\d+)\((\w+)\)', a[-1])
                off, b = int(m[1]), m[2]
                if rel and rel[0] in ('R_MIPS_GPREL16', 'R_MIPS_LITERAL'):
                    if '.lit4' in rel[1]:
                        FW(a[0], struct.unpack_from('<I', self.o.secs['.lit4'], off + self.o.gp0)[0])
                        return
                    ad = self.relval(rel, off) + off + (self.o.gp0 if rel[1] in SECBASE else 0)
                    if rel[1] in SECBASE and not self.o.retail:
                        ad += self.o.moved(rel[1], off + self.o.gp0)
                elif b == 'gp':
                    ad = GP + off
                elif rel and rel[0] == 'R_MIPS_LO16':
                    full = self.relval(rel, off)
                    lop = ((full & 0xffff) ^ 0x8000) - 0x8000
                    ad = G(b) + off + lop
                    if rel[1] in SECBASE and not self.o.retail:
                        ad += self.o.moved(rel[1], off)
                else:
                    ad = G(b) + off
                ad &= M32
                if op in ('lq', 'sq', 'lqc2', 'sqc2'):
                    ad &= ~15
                n = {'lw': 4, 'sw': 4, 'ld': 8, 'sd': 8, 'lq': 16, 'sq': 16, 'lb': 1, 'lbu': 1, 'sb': 1, 'lh': 2,
                     'lhu': 2, 'sh': 2, 'lwu': 4}.get(op)
                if op == 'swc1':
                    self.store(ad, FG(a[0]), 4)
                elif op == 'lwc1':
                    FW(a[0], self.load(ad, 4))
                elif op == 'lqc2':
                    V[a[0].lstrip('$')] = [self.load(ad + 4 * k, 4) for k in range(4)]
                elif op == 'sqc2':
                    for k in range(4):
                        self.store(ad + 4 * k, V[a[0].lstrip('$')][k], 4)
                elif op in ('sdl', 'sdr', 'ldl', 'ldr', 'swl', 'swr', 'lwl', 'lwr'):
                    w = 8 if op[1] == 'd' else 4
                    base = ad & ~(w - 1)
                    s = ad - base
                    v = G(a[0])
                    rng = range(s + 1) if op.endswith('l') else range(s, w)
                    for k in rng:
                        byte = (w - 1 - s + k) if op.endswith('l') else (k - s)
                        if op[0] == 's':
                            self.store(base + k, v >> (8 * byte), 1)
                        else:
                            v = (v & ~(255 << (8 * byte))) | (self.byte(base + k) << (8 * byte))
                    if op[0] == 'l':
                        W(a[0], v if w == 8 else sx(v))
                elif op[0] == 's':
                    self.store(ad, G(a[0]), n)
                else:
                    v = self.load(ad, n)
                    if op in ('lb', 'lh', 'lw') and v >> (8 * n - 1):
                        v -= 1 << (8 * n)
                        v &= 0xffffffffffffffff
                    W(a[0], v)
                return
            if rel and rel[0] == 'R_MIPS_GPREL16':
                off = imm(a[-1])
                extra = 0
                if rel[1] in SECBASE and not self.o.retail:
                    extra = self.o.moved(rel[1], off + self.o.gp0)
                W(a[0], self.relval(rel, off) + off + (self.o.gp0 if rel[1] in SECBASE else 0) + extra)
                return
            if rel and rel[0] == 'R_MIPS_HI16':
                full = self.relval(rel, 0)
                W(a[0], (full + 0x8000) & 0xffff0000)
                return
            if rel and rel[0] == 'R_MIPS_LO16':
                full = self.relval(rel, 0)
                lop = ((full & 0xffff) ^ 0x8000) - 0x8000
                extra = self.o.moved(rel[1], imm(a[2])) if rel[1] in SECBASE and not self.o.retail else 0
                W(a[0], sx(G(a[1]) + imm(a[2]) + lop + extra))
                return
            M64 = 0xffffffffffffffff
            if op in ('addiu', 'addi'):
                W(a[0], sx(G(a[1]) + imm(a[2])))
            elif op in ('daddiu', 'daddi'):
                W(a[0], (G(a[1]) + imm(a[2])) & M64)
            elif op in ('addu', 'add'):
                W(a[0], sx(G(a[1]) + G(a[2])))
            elif op in ('subu', 'sub'):
                W(a[0], sx(G(a[1]) - G(a[2])))
            elif op in ('daddu', 'dadd'):
                if a[2] == 'zero':
                    W(a[0], G(a[1]))
                elif a[1] == 'zero':
                    W(a[0], G(a[2]))
                else:
                    W(a[0], (G(a[1]) + G(a[2])) & M64)
            elif op in ('dsubu', 'dsub'):
                W(a[0], (G(a[1]) - G(a[2])) & M64)
            elif op == 'or':
                W(a[0], G(a[1]) | G(a[2]))
            elif op == 'and':
                W(a[0], G(a[1]) & G(a[2]))
            elif op == 'xor':
                W(a[0], G(a[1]) ^ G(a[2]))
            elif op == 'nor':
                W(a[0], ~(G(a[1]) | G(a[2])) & M64)
            elif op == 'ori':
                W(a[0], G(a[1]) | imm(a[2]))
            elif op == 'andi':
                W(a[0], G(a[1]) & imm(a[2]))
            elif op == 'xori':
                W(a[0], G(a[1]) ^ imm(a[2]))
            elif op == 'lui':
                W(a[0], sx(imm(a[1]) << 16))
            elif op == 'sll':
                W(a[0], sx(G(a[1]) << imm(a[2])))
            elif op == 'srl':
                W(a[0], sx((G(a[1]) & M32) >> imm(a[2])))
            elif op == 'sra':
                W(a[0], sx(s32(G(a[1])) >> imm(a[2])))
            elif op == 'sllv':
                W(a[0], sx(G(a[1]) << (G(a[2]) & 31)))
            elif op == 'srlv':
                W(a[0], sx((G(a[1]) & M32) >> (G(a[2]) & 31)))
            elif op == 'srav':
                W(a[0], sx(s32(G(a[1])) >> (G(a[2]) & 31)))
            elif op == 'dsllv':
                W(a[0], (G(a[1]) << (G(a[2]) & 63)) & M64)
            elif op == 'dsrlv':
                W(a[0], (G(a[1]) & M64) >> (G(a[2]) & 63))
            elif op == 'mfc0':                  # the cycle counter and status register: the same on both sides
                # status register: after di the enable bit is clear, or a DI loop would never end
                W(a[0], 0 if a[1] == '$12' else 0x10000 * len(self.trace))
            elif op in ('dsll', 'dsll32'):
                W(a[0], (G(a[1]) << (imm(a[2]) + (32 if op.endswith('32') else 0))) & M64)
            elif op in ('dsrl', 'dsrl32'):
                W(a[0], (G(a[1]) & M64) >> (imm(a[2]) + (32 if op.endswith('32') else 0)))
            elif op in ('dsra', 'dsra32'):
                v = G(a[1]) & M64
                if v >> 63:
                    v -= 1 << 64
                W(a[0], (v >> (imm(a[2]) + (32 if op.endswith('32') else 0))) & M64)
            elif op in ('slt', 'slti', 'sltu', 'sltiu'):
                x = G(a[1]) & M64
                y = (G(a[2]) if op in ('slt', 'sltu') else imm(a[2])) & M64
                if op in ('slt', 'slti'):
                    x, y = (x ^ (1 << 63)), (y ^ (1 << 63))
                W(a[0], int(x < y))
            elif op in ('movn', 'movz'):
                if (G(a[2]) != 0) == (op == 'movn'):
                    W(a[0], G(a[1]))
            elif op in ('mult', 'multu', 'mult1', 'multu1'):
                args_ = a[-2:]
                x, y = G(args_[0]), G(args_[1])
                p = s32(x) * s32(y) if 'u' not in op else (x & M32) * (y & M32)
                l, h = sx(p), sx(p >> 32)
                if op.endswith('1'):
                    lo1, hi1 = l, h
                else:
                    lo, hi = l, h
                if len(a) == 3:
                    W(a[0], l)
            elif op in ('div', 'divu', 'div1', 'divu1'):
                x, y = G(a[-2]), G(a[-1])
                if 'u' in op:
                    x, y = x & M32, y & M32
                else:
                    x, y = s32(x), s32(y)
                if y == 0:
                    q, r = 0, 0
                else:
                    q = abs(x) // abs(y) * (1 if (x < 0) == (y < 0) else -1)
                    r = x - q * y
                if op.endswith('1'):
                    lo1, hi1 = sx(q), sx(r)
                else:
                    lo, hi = sx(q), sx(r)
            elif op == 'mfhi':
                W(a[0], hi)
            elif op == 'mflo':
                W(a[0], lo)
            elif op == 'mfhi1':
                W(a[0], hi1)
            elif op == 'mflo1':
                W(a[0], lo1)
            elif op == 'mtc1':
                FW(a[1], G(a[0]))
            elif op == 'mfc1':
                W(a[0], sx(FG(a[1])))
            elif op == 'mov.s':
                FW(a[0], FG(a[1]))
            elif op in ('add.s', 'sub.s', 'mul.s', 'div.s', 'max.s', 'min.s'):
                x, y = b2f(FG(a[1])), b2f(FG(a[2]))
                try:
                    r = {'add.s': lambda: x + y, 'sub.s': lambda: x - y, 'mul.s': lambda: x * y,
                         'div.s': lambda: x / y if y else math.copysign(3.4e38, x), 'max.s': lambda: max(x, y),
                         'min.s': lambda: min(x, y)}[op]()
                except OverflowError:
                    r = 3.4e38
                FW(a[0], f2b(r))
            elif op in ('neg.s', 'abs.s', 'sqrt.s'):
                x = FG(a[1])
                if op == 'neg.s':
                    FW(a[0], x ^ 0x80000000)
                elif op == 'abs.s':
                    FW(a[0], x & 0x7fffffff)
                else:
                    FW(a[0], f2b(math.sqrt(abs(b2f(x)))))
            elif op == 'cvt.s.w':
                FW(a[0], f2b(float(s32(FG(a[1])))))
            elif op in ('cvt.w.s', 'trunc.w.s'):
                x = b2f(FG(a[1]))
                if x != x:
                    r = 0x7fffffff
                else:
                    r = int(max(-2147483648.0, min(2147483647.0, x)))
                FW(a[0], r)
            elif op in ('c.lt.s', 'c.le.s', 'c.eq.s'):
                x, y = b2f(FG(a[-2])), b2f(FG(a[-1]))
                cc = x < y if op == 'c.lt.s' else x <= y if op == 'c.le.s' else x == y
            elif op.startswith(('vmul', 'vmadd', 'vadd', 'vsub', 'vmsub')) and not op.startswith('vmulq'):
                base, _, mask = op.partition('.')
                # the disassembly writes the fields on the register names too ($vf5xyzw)
                regs = [re.match(r'\$?(vf\d+|\w+)', x)[1] for x in a]
                acc = regs[0].startswith('ACC')         # vmulax, vmadday, and the vadday of the dot products
                bc = base[-1] if base[-1] in 'xyzw' else None
                sv = V[regs[1]]
                tv = V[regs[2]]
                out = list(ACC) if acc else [b2f(x) for x in V[regs[0]]]
                for k in range(4):
                    if mask and 'xyzw'[k] not in mask:
                        continue
                    s = b2f(sv[k])
                    t = b2f(tv['xyzw'.index(bc)] if bc else tv[k])
                    if base.startswith('vmadd'):
                        r = ACC[k] + s * t
                    elif base.startswith('vmul'):
                        r = s * t
                    elif base.startswith('vadd'):
                        r = s + t
                    elif base.startswith('vsub'):
                        r = s - t
                    else:
                        r = ACC[k] - s * t
                    out[k] = r
                if acc:
                    ACC[:] = out
                else:
                    V[regs[0]] = [f2b(x) for x in out]
            elif op.startswith(('vmax', 'vmini')):
                base, _, mask = op.partition('.')
                regs = [re.match(r'\$?(vf\d+)', x)[1] for x in a]
                bc = base[-1] if base[-1] in 'xyzw' and base not in ('vmax', 'vmini') else None
                out = list(V[regs[0]])
                for k in range(4):
                    if 'xyzw'[k] in mask:
                        x, y = V[regs[1]][k], V[regs[2]]['xyzw'.index(bc) if bc else k]
                        out[k] = (max if base.startswith('vmax') else min)(x, y, key=b2f)
                V[regs[0]] = out
            elif op.startswith(('vftoi', 'vitof')):     # float <-> fixed point, with 0, 4, 12 or 15 fraction bits
                base, _, mask = op.partition('.')
                regs = [re.match(r'\$?(vf\d+)', x)[1] for x in a]
                scale = float(1 << int(base[5:]))
                out = list(V[regs[0]])
                for k in range(4):
                    if 'xyzw'[k] in mask:
                        x = V[regs[1]][k]
                        if base.startswith('vftoi'):
                            out[k] = int(max(-2147483648.0, min(2147483647.0, b2f(x) * scale))) & M32
                        else:
                            out[k] = f2b((x - (1 << 32) if x >> 31 else x) / scale)
                V[regs[0]] = out
            elif op == 'vmtir':                         # one field's low half to an integer register of the VU
                CTRL[a[0]] = V[a[1].lstrip('$')[:-1]]['xyzw'.index(a[1][-1])] & 0xffff
            elif op == 'vdiv':
                n = b2f(V[a[1].lstrip('$')[:-1]]['xyzw'.index(a[1][-1])])
                m = b2f(V[a[2].lstrip('$')[:-1]]['xyzw'.index(a[2][-1])])
                ACC_Q[0] = n / m if m else math.copysign(3.4e38, n)
            elif op.startswith('vmulq'):
                mask = op.partition('.')[2]
                d, src = [re.match(r'\$?(vf\d+)', x)[1] for x in a[:2]]
                out = list(V[d])
                for k in range(4):
                    if not mask or 'xyzw'[k] in mask:
                        out[k] = f2b(b2f(V[src][k]) * ACC_Q[0])
                V[d] = out
            elif op == 'vwaitq':
                pass
            elif op == 'dli':
                W(a[0], imm(a[1]) & M64)
            elif op in ('vsqrt', 'vrsqrt'):
                last = a[-1].lstrip('$')
                t = math.sqrt(abs(b2f(V[last[:-1]]['xyzw'.index(last[-1])])))
                if op == 'vsqrt':
                    ACC_Q[0] = t
                else:
                    first = a[1].lstrip('$')
                    n = b2f(V[first[:-1]]['xyzw'.index(first[-1])])
                    ACC_Q[0] = n / t if t else math.copysign(3.4e38, n)
            elif op == 'c1' and imm(a[0]) & 0x3f in (0x04, 0x16):    # the EE's sqrt.s / rsqrt.s take ft
                c = imm(a[0])
                t = math.sqrt(abs(b2f(F['$f%d' % (c >> 16 & 31)])))
                if c & 0x3f == 0x16:
                    n = b2f(F['$f%d' % (c >> 11 & 31)])
                    t = n / t if t else math.copysign(3.4e38, n)
                F['$f%d' % (c >> 6 & 31)] = f2b(t)
                fresh.add('$f%d' % (c >> 6 & 31))
            elif op in ('mtlo', 'mtlo1', 'mthi', 'mthi1'):
                v = sx(G(a[0]))
                if op == 'mtlo':
                    lo = v
                elif op == 'mthi':
                    hi = v
                elif op == 'mtlo1':
                    lo1 = v
                else:
                    hi1 = v
            elif op in ('madd', 'maddu', 'madd1', 'maddu1'):
                x, y = G(a[-2]), G(a[-1])
                p = s32(x) * s32(y) if 'u' not in op else (x & M32) * (y & M32)
                p += (((hi1 if op.endswith('1') else hi) & M32) << 32) | ((lo1 if op.endswith('1') else lo) & M32)
                if op.endswith('1'):
                    lo1, hi1 = sx(p), sx(p >> 32)
                else:
                    lo, hi = sx(p), sx(p >> 32)
                if len(a) == 3:
                    W(a[0], sx(p))
            elif op in ('ei', 'di'):
                pass
            elif op == 'vopmula.xyz':
                s_, t = [V[re.match(r'\$?(vf\d+)', x)[1]] for x in a[1:3]]
                ACC[0:3] = [b2f(s_[1]) * b2f(t[2]), b2f(s_[2]) * b2f(t[0]), b2f(s_[0]) * b2f(t[1])]
            elif op == 'vopmsub.xyz':
                dest, fs, ft = [re.match(r'\$?(vf\d+)', x)[1] for x in a]
                s_, t, d = V[fs], V[ft], V[dest]
                V[dest] = [f2b(ACC[0] - b2f(s_[1]) * b2f(t[2])), f2b(ACC[1] - b2f(s_[2]) * b2f(t[0])),
                                           f2b(ACC[2] - b2f(s_[0]) * b2f(t[1])), d[3]]
            elif op.split('.')[0] in ('vrinit', 'vrnext', 'vrget', 'vrxor'):
                # the VU0 random register: any deterministic generator does, both sides run the same one
                regs = [re.match(r'\$?(vf\d+)([xyzw]?)', x) for x in a]
                if op in ('vrinit', 'vrxor'):
                    m = regs[-1]
                    x = V[m[1]]['xyzw'.index(m[2] or 'x')] & 0x7fffff
                    RND[0] = x if op == 'vrinit' else RND[0] ^ x
                else:
                    if op.startswith('vrnext'):
                        RND[0] = (RND[0] * 1103515245 + 12345) & 0x7fffff
                    V[regs[0][1]] = [0x3f800000 | RND[0]] * 4
            elif op == 'c2' and imm(a[0]) & 0x7ff in (0x3bd, 0x3be):   # vsqrt / vrsqrt forms objdump does not name
                c = imm(a[0])
                t = math.sqrt(abs(b2f(V['vf%d' % (c >> 16 & 31)][c >> 23 & 3])))
                if c & 0x7ff == 0x3bd:
                    ACC_Q[0] = t
                else:
                    n = b2f(V['vf%d' % (c >> 11 & 31)][c >> 21 & 3])
                    ACC_Q[0] = n / t if t else math.copysign(3.4e38, n)
            elif op.startswith('cfc2') and a[1] == '$vi22':
                W(a[0], sx(f2b(ACC_Q[0])))
            elif op == 'negu':
                W(a[0], sx((-G(a[1])) & M32))
            elif op == 'pcpyld':
                W(a[0], ((G(a[1]) & M64) << 64) | (G(a[2]) & M64))
            elif op == 'pcpyud':
                W(a[0], ((G(a[2]) >> 64) << 64) | (G(a[1]) >> 64))
            elif op == 'pextlw':
                x, y = G(a[1]), G(a[2])
                W(a[0], (y & M32) | ((x & M32) << 32) | (((y >> 32) & M32) << 64) | (((x >> 32) & M32) << 96))
            elif op == 'pextuw':
                x, y = G(a[1]), G(a[2])
                W(a[0], ((y >> 64) & M32) | (((x >> 64) & M32) << 32) | (((y >> 96) & M32) << 64)
                  | (((x >> 96) & M32) << 96))
            elif op.startswith('ctc2'):
                CTRL[a[1]] = G(a[0])
            elif op.startswith('cfc2'):
                W(a[0], CTRL.get(a[1], 0))
            elif op in ('vcallms', 'vcallmsr', 'vnop'):
                pass                        # a VU0 microprogram: not run, on either side
            elif op.startswith('qmtc2'):
                V[a[1].lstrip('$')] = [(G(a[0]) >> (32 * k)) & M32 for k in range(4)]
            elif op.startswith('qmfc2'):
                W(a[0], sum(v << (32 * k) for k, v in enumerate(V[a[1].lstrip('$')])))
            else:
                raise Exception('op %s %s' % (op, a))

        while True:
            steps += 1
            self.steps = steps
            if steps > maxsteps:
                raise Stop('steps')
            if pc >= len(ins):
                raise Stop('fell off')
            op, a, rel = ins[pc]
            self.cov.add(pc)
            if op.startswith(('b', 'j')) and pc + 1 < len(ins):
                self.cov.add(pc + 1)
            if op in ('jal', 'j') and (not rel or rel[1].startswith('.text')) and a:
                m = re.match(r'([0-9a-f]+) <(.*)>', a[0])
                t = int(m[1], 16)
                if op == 'j' and t in idx:
                    step(*ins[pc + 1])
                    pc = idx[t]
                    continue
                rel = ('R_MIPS_26', m[2])
            if op == 'jal' or (op == 'j' and rel and rel[0] == 'R_MIPS_26' and not rel[1].startswith('.text')) \
                    or op == 'jalr' or (op == 'jr' and a[-1] != 'ra'):
                if op == 'jr':
                    t = G(a[0]) & M32
                    ti = self.jump_index(t)
                    if ti is None:
                        raise Stop('jr %x' % t)
                    step(*ins[pc + 1])
                    pc = ti
                    continue
                target = 'indirect:%x' % (G(a[-1]) & M32) if op == 'jalr' else rel[1]
                step(*ins[pc + 1])
                ncall += 1
                if ncall > 150:
                    raise Stop('calls')
                this = G('a0')
                self.call(target, R, F, fresh, G)
                who = target if target.startswith('indirect') else '%x' % symaddr(target)
                h = lambda s: zlib.crc32(('%s|%d|%s|%d' % (who, ncall, s, self.seed)).encode())
                for r in ('v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7', 't8',
                          't9'):
                    R[r] = 0x7abc0000 + (h(r) & 0xff0)
                k = h('ret') % (12 if self.consts else 8)
                R['v0'] = 0 if k < 2 else 1 if k < 4 else (h('v') % 6) if k == 4 else (h('v') % 300) if k == 5 \
                    else 0x30000000 + (h('v') & 0xffff0)
                if k >= 8:
                    R['v0'] = self.consts[h('c') % len(self.consts)]
                if re.search(r'alloc|^__builtin_(vec_)?new', target):
                    R['v0'] = 0x30000000 + (h('v') & 0xffff0)
                elif re.match(r'__\d', target):          # a constructor returns this
                    R['v0'] = sx(this)
                if os.environ.get('RETPTR') and target.startswith(os.environ['RETPTR']):
                    R['v0'] = 0x30000000 + (h('v') & 0xffff0)
                for i in range(20):
                    F['$f%d' % i] = f2b((h('f%d' % i) % 2000) / 16.0)
                fresh.clear()
                if op == 'j':
                    break
                pc += 2
                continue
            if op == 'jr':
                step(*ins[pc + 1])
                break
            if op.startswith(('b', 'j')) and op != 'break':
                tgt = int(a[-1].split()[0], 16)
                likely = op.endswith('l') and op not in ('jal', 'bltzal')
                o = op[:-1] if likely else op
                v = lambda i: G(a[i]) & 0xffffffffffffffff
                neg = lambda i: bool(G(a[i]) >> 63 & 1)
                if o == 'bne':
                    take = v(0) != v(1)
                elif o == 'beq':
                    take = v(0) == v(1)
                elif o == 'bnez':
                    take = v(0) != 0
                elif o == 'beqz':
                    take = v(0) == 0
                elif o == 'bgez':
                    take = not neg(0)
                elif o == 'bltz':
                    take = neg(0)
                elif o == 'blez':
                    take = neg(0) or v(0) == 0
                elif o == 'bgtz':
                    take = not neg(0) and v(0) != 0
                elif o == 'bc1t':
                    take = cc
                elif o == 'bc1f':
                    take = not cc
                elif o in ('b', 'j'):
                    take = True
                else:
                    raise Exception('branch ' + op)
                if take or not likely:
                    step(*ins[pc + 1])
                if take:
                    if tgt not in idx:
                        raise Stop('branch out %x' % tgt)
                    pc = idx[tgt]
                else:
                    pc += 2
                continue
            step(op, a, rel)
            pc += 1
        self.ret = (R['v0'] & M32, F['$f0'])
        return self

    def call(self, target, R, F, fresh, G):
        ints = {r: self.o.tr(G(r) & M32) for r in INTARGS}
        stk = {}
        for r, v in ints.items():
            if instack(v):
                n = int(os.environ.get('STKLEN', '16'))
                stk[r] = [(self.byte(v + k), v + k in self.M) for k in range(n)]
        floats = {r: F[r] for r in FLOATARGS}
        mem = {k: self.M[k] for k in self.writes if not instack(k)}
        self.trace.append((target, ints, floats, frozenset(fresh), stk, mem, self.dirty))
        # what the callee writes into our stack frame: the same words for both sides, whatever their layouts
        if not target.startswith('indirect') and Text.lo <= symaddr(target) < Text.hi:
            n = len(self.trace)
            for r, offs in TEXT.outputs(symaddr(target)).items():
                if instack(ints[r]):
                    for off in offs:
                        if 0 <= off < 0x100:
                            h = zlib.crc32(('out|%d|%s|%d|%d' % (n, r, off, self.seed)).encode())
                            v = f2b((h % 4000 - 2000) / 16.0) if h % 4 else (h >> 8) % 3
                            self.store(G(r) + off, v, 4)
        # the two library routines whose effect is known
        if target in ('memset', 'memcpy') and G('a2') & M32 <= 0x800:
            for k in range(G('a2') & M32):
                self.store(G('a0') + k, G('a1') if target == 'memset' else self.byte(self.o.tr((G('a1') + k) & M32)), 1)
        # out parameters
        if 'func_0016F858' in target:
            for k in range(4):
                self.store(G('a0') + 4 * k, f2b(0.25 * k), 4)
        if 'func_00165A98' in target:
            self.store(G('a0'), f2b(1.5), 4)
            self.store(G('a1'), f2b(2.5), 4)
        if 'SinCos' in target:
            for r in ('a0', 'a1'):
                self.store(G(r), f2b(0.6 if r == 'a0' else 0.8), 4)


INTARGS = ('a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3')
FLOATARGS = tuple('$f%d' % i for i in range(12, 20))


def instack(v):
    return STK - 0x100000 <= v < STK + 0x100000


# ---------------------------------------------------------------------------------------------------------------
# What retail's code reads: the parameters of a callee, and whether callers use a function's result

FPNAMES = {'fv0': 0, 'fv1': 2, 'ft0': 4, 'ft1': 5, 'ft2': 6, 'ft3': 7, 'ft4': 8, 'ft5': 9, 'ft6': 10, 'ft7': 11,
           'fa0': 12, 'fa1': 13, 'fa2': 14, 'fa3': 15, 'fa4': 16, 'fa5': 17, 'fa6': 18, 'fa7': 19, 'ft8': 18,
           'ft9': 19, 'ft10': 1, 'ft11': 3, 'fs0': 20, 'fs1': 22, 'fs2': 24, 'fs3': 26, 'fs4': 28, 'fs5': 30}


class Text:
    """The retail .text, disassembled once from the disc executable."""
    lo, hi = 0x100000, 0x26A258

    def __init__(self):
        out = subprocess.run(['mips-linux-gnu-objdump', '-D', '-z', '-b', 'binary', '-mmips:5900', '-EL', '-M',
                              'no-aliases', '--no-show-raw-insn', '--adjust-vma=0xFF000', '--start-address=0x100000',
                              '--stop-address=0x26A258', check_strings.ELF],
                             capture_output=True, text=True).stdout
        self.ins = {}
        for l in out.splitlines():
            m = re.match(r'^\s*([0-9a-f]+):\s+(\S+)\s*(.*)', l)
            if m:
                self.ins[int(m[1], 16)] = (m[2], [x.strip() for x in m[3].split(',')] if m[3] else [])
        self.params_cache, self.variadic, self.callers, self.outputs_cache = {}, set(), None, {}

    @staticmethod
    def regs(op, a):
        """(registers read, registers written)"""
        def name(x):
            x = x.split()[0] if x else x
            m = re.match(r'.*\((\w+)\)$', x)
            if m:
                return m[1]
            x = x.lstrip('$')
            if x in FPNAMES:
                return '$f%d' % FPNAMES[x]
            return '$' + x if re.match(r'f\d+$', x) else x
        r = [name(x) for x in a]
        if not r or op.startswith('v'):
            return [], []
        if op in ('sw', 'sd', 'sq', 'sb', 'sh', 'swc1', 'swl', 'swr', 'sdl', 'sdr', 'sqc2') or \
                (op[0] in 'bj' and op != 'break') or op.startswith(('c.', 'mt', 'qmtc', 'adda', 'suba', 'mula', 'madda', 'msuba')):
            if op in ('mtc1', 'ctc1'):
                return [r[0]], [r[1]]
            return r, []
        if op in ('mult', 'multu', 'mult1', 'multu1', 'div', 'divu', 'div1', 'divu1', 'madd', 'maddu'):
            return (r, []) if len(r) == 2 else (r[1:], r[:1])
        return r[1:], r[:1]

    def walk(self, start, want, after_call=False, limit=20000):
        """The registers of `want` that some path from `start` reads before writing."""
        read, seen, todo = set(), set(), [(start, frozenset())]
        steps = 0
        while todo and steps < limit:
            pc, done = todo.pop()
            while pc in self.ins and (pc, done) not in seen and steps < limit:
                seen.add((pc, done))
                steps += 1
                op, a = self.ins[pc]
                rd, wr = self.regs(op, a)
                read.update(x for x in rd if x in want and x not in done)
                if op[0] not in 'bj' or op == 'break':
                    done = done | {x for x in wr if x in want}
                    pc += 4
                    continue
                if pc + 4 in self.ins:
                    drd, dwr = self.regs(*self.ins[pc + 4])
                else:
                    drd, dwr = [], []
                read.update(x for x in drd if x in want and x not in done)
                slot = done | {x for x in dwr if x in want}
                if op in ('jr', 'jalr'):
                    if op == 'jalr' and not after_call:
                        pc, done = pc + 8, frozenset(want)
                        continue
                    break
                t = int(a[-1].split()[0], 16)
                if op in ('jal', 'j') and (op == 'jal' or t in STARTS):
                    if not after_call:
                        read.update(x for x in self.params(t) if x in want and x not in slot)
                    if op == 'jal' and not after_call:
                        pc, done = pc + 8, frozenset(want)
                        continue
                    break
                if op in ('j', 'b') or (op in ('beq', 'beql') and a[0] == a[1]):
                    pc, done = t, slot
                    continue
                likely = op.endswith('l')
                todo.append((t, slot))
                pc, done = pc + 8, done if likely else slot
        return read

    def params(self, addr):
        if addr not in self.params_cache:
            self.params_cache[addr] = set()          # recursion
            r = self.walk(addr, set(INTARGS) | set(FLOATARGS))
            self.params_cache[addr] = r
            # variadic: the prologue saves the unnamed argument registers
            saved = {self.ins[addr + 4 * i][1][0] for i in range(24)
                     if self.ins.get(addr + 4 * i, ('', []))[0] == 'sd' and self.ins[addr + 4 * i][1][-1].endswith('(sp)')}
            if {'t2', 't3'} <= saved:
                self.variadic.add(addr)
        return self.params_cache[addr]

    def outputs(self, addr, depth=0):
        """{argument register: offsets of the words the callee stores through it} (a linear reading of its code,
        following copies of the pointer and calls that pass it on)."""
        if addr in self.outputs_cache:
            return self.outputs_cache[addr]
        out = self.outputs_cache[addr] = {}
        alias = {r: (r, 0) for r in INTARGS}
        pc, end = addr, addr + 4 * 800
        sizes = {'sw': 4, 'swc1': 4, 'sd': 8, 'sq': 16, 'sqc2': 16, 'sh': 4, 'sb': 4}
        sizes.update({'sdl': 1, 'sdr': 1, 'swl': 1, 'swr': 1, 'sh': 2, 'sb': 1})

        def one(pc):
            op, a = self.ins[pc]
            mem = a and re.match(r'(-?\d+)\((\w+)\)', a[-1])
            if op in sizes and mem and mem[2] in alias:
                root, off = alias[mem[2]]
                at = (off + int(mem[1])) & ~3
                out.setdefault(root, set()).update(range(at, at + sizes[op], 4))
                return
            rd, wr = self.regs(op, a)
            new = None
            if op in ('daddu', 'addu', 'or') and len(a) == 3 and a[2] == 'zero' and a[1] in alias:
                new = alias[a[1]]
            elif op in ('addiu', 'daddiu') and a[1] in alias:
                new = (alias[a[1]][0], alias[a[1]][1] + int(a[2], 0))
            for r in wr:
                alias.pop(r, None)
                if new:
                    alias[r] = new

        while pc < end and pc in self.ins:
            op, a = self.ins[pc]
            if op in ('jal', 'jalr'):
                one(pc + 4)
                if op == 'jal' and depth < 3:
                    inner = self.outputs(int(a[-1].split()[0], 16), depth + 1)
                    for r, offs in inner.items():
                        if r in alias:
                            out.setdefault(alias[r][0], set()).update(alias[r][1] + o for o in offs)
                for r in INTARGS + ('v0', 'v1', 't4', 't5', 't6', 't7', 't8', 't9'):
                    alias.pop(r, None)
                pc += 8
                continue
            if op == 'jr' and a[0] == 'ra':
                one(pc + 4)
                if pc + 8 >= end or self.ins.get(pc + 8, ('nop', []))[0] == 'addiu' and \
                        self.ins[pc + 8][1][:2] == ['sp', 'sp'] or pc + 8 in STARTS:
                    break
                pc += 8
                continue
            if pc > addr and pc in STARTS:
                break
            one(pc)
            pc += 4
        return out

    def result_use(self, addr):
        """(number of direct callers, whether one reads v0, whether one reads f0)"""
        if self.callers is None:
            self.callers = collections.defaultdict(list)
            for pc, (op, a) in self.ins.items():
                if op == 'jal':
                    self.callers[int(a[-1].split()[0], 16)].append(pc)
        v = f = False
        for pc in self.callers.get(addr, [])[:200]:
            got = self.walk(pc + 8, {'v0', '$f0'}, after_call=True, limit=60)
            v |= 'v0' in got
            f |= '$f0' in got
        return len(self.callers.get(addr, [])), v, f


STARTS = set(SYM.values())
TEXT = None


def source_return(unit, sym):
    """'void', 'float', 'int' or None (not found), from the definition in our source."""
    if sym.startswith('_$_'):
        return 'void'
    m = re.match(r'_*([A-Za-z]\w*?|_\w+?)__(?:C?)(\d+)(\w+)', sym)
    pat = None
    if m and not sym.startswith('func_'):
        cls = m[3][:int(m[2])]
        pat = r'%s::%s' % (cls, m[1])
    elif re.match(r'__\d', sym):
        return 'int'
    else:
        pat = re.escape(re.sub(r'__F.*$', '', sym))
    try:
        src = open('src/%s.%s' % (unit, 'cpp' if os.path.exists('src/%s.cpp' % unit) else 'c')).read()
    except OSError:
        return None
    m = re.search(r'^[ \t]*((?:(?:extern "C"|static|inline|const|unsigned|signed|struct|class)[ \t]+)*[\w:]+(?:<[^>\n]*>)?[ \t\*&]*?)[ \t\*&\n]+%s\s*\(' % pat,
                  src, re.M)
    if not m:
        return None
    t = m[1].replace('extern "C"', '').strip()
    if re.search(r'\bvoid$', t):
        return 'void'
    if t.endswith('float'):
        return 'float'
    return 'int'


# ---------------------------------------------------------------------------------------------------------------
# Comparison

def constants(ins):
    cs = set()
    for op, a, rel in ins:
        if op in ('addiu', 'slti', 'sltiu', 'ori') and len(a) == 3 and not rel and a[1] != 'sp':
            v = int(a[2], 0)
            if v not in (0, 1) and abs(v) < 0x10000:
                cs.update([v & M32, (v + 1) & M32, (v - 1) & M32])
        if op in ('andi', 'lui') and not rel:
            v = int(a[-1], 0) << (16 if op == 'lui' else 0)
            if v and v < 0x01000000:
                cs.add(v & M32)
    return sorted(cs) + [0, 1, 2] * max(2, len(cs) // 9)


def trial_args(seed):
    rng = random.Random(seed)
    args = [rng.choice([0, 1, 2, 3, 5, 0x10, 0x40, 0x2000, 0x4000, 0x8000]) for i in range(8)]
    args[0] = 0x21000000 if rng.random() < 0.9 else rng.choice([0, 1])
    for i in (1, 2, 3):
        if rng.random() < 0.3:
            args[i] = 0x22000000 + i * 0x10000
    for i in (1, 2, 3):
        if CONSTS and rng.random() < 0.25:
            args[i] = rng.choice(CONSTS)
        if rng.random() < 0.15:
            args[i] = 1 << rng.randrange(21)
    fargs = [f2b(rng.randrange(-400, 400) / 4.0) for i in range(8)]
    return args, fargs


def fclose(x, y):
    fa, fb = b2f(x), b2f(y)
    return abs(fa - fb) <= 1e-5 * max(1, abs(fa))


def same_value(a, b, x, y):
    """Register or memory words x (retail) and y (ours) mean the same."""
    raw, y = y, b.o.tr(y)
    if x == y:
        return True
    if instack(x) and instack(y):
        return True
    # our own literals are compared by their text: the pairing of addresses may have moved them elsewhere
    if same_address(a, b, x, y) or same_address(a, b, x, raw):
        return True
    if all(0x33000000 <= (v & 0x7FFFFFFF) < 0x4B800000 for v in (x, y)):
        return abs(b2f(x) - b2f(y)) <= 1e-5 * abs(b2f(x))
    return False


def memory_diff(a, b, ma, mb):
    d = [k for k in set(ma) | set(mb) if ma.get(k, a.byte0(k)) != mb.get(k, b.byte0(k))]
    out = []
    for w in sorted(set(k & ~3 for k in d)):
        x = sum(ma.get(w + i, a.byte0(w + i)) << (8 * i) for i in range(4))
        y = sum(mb.get(w + i, b.byte0(w + i)) << (8 * i) for i in range(4))
        if not same_value(a, b, x, y):
            out.append('%x:%x/%x' % (w, x, y))
    return out


def compare_trial(a, b, sym, want_ret, verbose):
    """[(kind, text)] for one trial; kind 'hard' or 'weak'."""
    found = []

    def say(text, dirty, weak=False):
        found.append(('weak' if weak or dirty else 'hard', text + (' [after an invalid pointer]' if dirty else '')))

    cut = a.err in ('calls', 'steps') or b.err in ('calls', 'steps')
    ta, tb = a.trace, b.trace
    for i in range(min(len(ta), len(tb))):
        x, y = ta[i], tb[i]
        name, xi, yi = x[0], x[1], y[1]
        dirty = x[6] or y[6]
        indirect = name.startswith('indirect')
        if name != y[0] and (indirect or y[0].startswith('indirect') or symaddr(name) != symaddr(y[0])):
            say('call #%d: retail %s ours %s' % (i, name, y[0]), dirty)
            return found
        both = x[3] & y[3]
        if indirect:
            params = {r for r in both if r in xi or r in x[2]} | {'a0'}
            # a register holding the target or the vtable it came from is the call's own business
            at = int(name.split(':')[1], 16)
            params -= {r for r in params if r != 'a0' and r in xi and
                       (xi[r] == at or any(a.load0(xi[r] + k, 4) == at for k in range(0, 0x100, 4)))}
        else:
            addr = symaddr(name)
            params = TEXT.params(addr) if Text.lo <= addr < Text.hi else set()
            if addr in TEXT.variadic:
                fixed = {'a0', 'a1'} if 'printf' in name else {'a0'}
                params = fixed | {r for r in both if r in xi}
                if 'printf' in name:            # the format says how many arguments follow
                    i = 1 if 'sprintf' in name else 0
                    at = xi[INTARGS[i]]
                    text = bytearray()
                    if 0x2A6B00 <= at < 0x2C5B58:
                        while len(text) < 300 and a.byte0(at + len(text)):
                            text.append(a.byte0(at + len(text)))
                    if text:
                        count = len(re.findall(rb'%[-+ #0-9.*]*[a-zA-Z]', bytes(text).replace(b'%%', b'')))
                        params = set(INTARGS[:i + 1 + count])
        bad = []
        for r in INTARGS:
            if r not in params:
                continue
            u, v = xi[r], yi[r]
            if instack(u) and instack(v):
                p, q = x[4][r], y[4][r]
                # what the callee writes through the pointer doesn't matter beforehand
                out = TEXT.outputs(symaddr(name)).get(r, set()) if not indirect and Text.lo <= symaddr(name) < Text.hi \
                    else set()
                if not out and any(wp and wq and cp != cq for (cp, wp), (cq, wq) in zip(p, q)):
                    hx = bytes(c for c, _ in p).hex()
                    hy = bytes(c for c, _ in q).hex()
                    say('stack bytes passed to %s in %s: %s/%s' % (name, r, hx, hy) if verbose else
                        'stack bytes passed to %s in %s' % (name, r), dirty, weak=True)
                continue
            if not same_value(a, b, u, v):
                bad.append('%s %x/%x' % (r, u, v))
        for r in FLOATARGS:
            if r in params and not fclose(x[2][r], y[2][r]):
                bad.append('%s %g/%g' % (r, b2f(x[2][r]), b2f(y[2][r])))
        if bad:
            say('args of %s (call #%d): %s' % (name, i, ', '.join(bad)), dirty)
        d = memory_diff(a, b, x[5], y[5])
        if d:
            say('memory at call #%d (%s): %s' % (i, name, ' '.join(d[:4])), dirty)
            return found
        if bad:
            return found
    if len(ta) != len(tb):
        if not cut:
            longer, who = (ta, 'retail') if len(ta) > len(tb) else (tb, 'ours')
            n = min(len(ta), len(tb))
            say('call count: retail %d ours %d; only %s calls %s' % (len(ta), len(tb), who, longer[n][0]), longer[n][6])
    if cut:
        if b.err and not a.err and a.steps < 5000:
            say('loop: retail returns, ours does not stop', a.dirty or b.dirty)
        return found
    dirty = a.dirty or b.dirty
    ma = {k: a.M[k] for k in a.writes if not instack(k)}
    mb = {k: b.M[k] for k in b.writes if not instack(k)}
    d = memory_diff(a, b, ma, mb)
    if d:
        say('memory differs at ' + ' '.join(d[:4]), dirty)
    used_v, used_f, src = want_ret
    if src != 'float' or used_v:
        if (used_v or src == 'int') and not same_value(a, b, a.ret[0], b.ret[0]):
            say('return v0 %x/%x%s' % (a.ret[0], b.ret[0], '' if used_v else ' (no caller reads it)'), dirty,
                weak=not used_v)
    if (used_f or src == 'float') and not fclose(a.ret[1], b.ret[1]):
        say('return f0 %g/%g%s' % (b2f(a.ret[1]), b2f(b.ret[1]), '' if used_f else ' (no caller reads it)'), dirty,
            weak=not used_f)
    return found


class Result:
    def __init__(self, unit, sym):
        self.unit, self.sym = unit, sym
        self.verdict, self.ran, self.tried, self.cov, self.total, self.lines, self.why = 'norun', 0, 0, 0, 0, [], ''

    def __str__(self):
        pct = '%d%%' % (100 * self.cov // self.total) if self.total else '-'
        head = '%-7s %s %s  trials %d/%d cov %s (%d/%d)' % (self.verdict, self.unit, self.sym, self.ran, self.tried,
                                                          pct, self.cov, self.total)
        if self.why:
            head += '  ' + self.why
        return '\n'.join([head] + self.lines)


class Timeout(BaseException):
    pass


def alarm(*_):
    raise Timeout()


def compare(unit, sym, trials, verbose, seconds):
    res = Result(unit, sym)
    signal.signal(signal.SIGALRM, alarm)
    signal.alarm(int(seconds) + 30)
    try:
        compare_into(res, unit, sym, trials, verbose, seconds)
    except Timeout:
        res.verdict, res.why = 'norun', 'time limit inside one trial'
    except Exception as e:
        res.verdict, res.why = 'norun', '%s: %s' % (type(e).__name__, str(e)[:200])
    finally:
        signal.alarm(0)
    return res


def compare_into(res, unit, sym, trials, verbose, seconds):
    global TEXT
    if TEXT is None:
        TEXT = Text()
    if unit not in OBJ:
        OBJ[unit] = (Obj(U[unit]['target_path'], True), Obj(U[unit]['base_path'], False))
    A, B = OBJ[unit]
    ins = A.func(sym)[0]
    B.pair(A, sym)
    CONSTS[:] = constants(ins)
    addr = symaddr(sym)
    ncallers, used_v, used_f = TEXT.result_use(addr) if Text.lo <= addr < Text.hi else (0, False, False)
    want_ret = (used_v, used_f, source_return(unit, sym))
    problems, cov, errs = {}, set(), collections.Counter()
    start = time.time()
    seed0 = int(os.environ.get('SEED0', '0'))
    for seed in range(seed0, seed0 + trials):
        if time.time() - start > seconds:
            break
        res.tried += 1
        args, fargs = trial_args(seed)
        both = []
        for o in (A, B):
            r = Run(o, sym, seed)
            try:
                r.go(args, fargs)
                r.err = None
            except Stop as e:
                r.err = str(e)
                r.ret = (0, 0)
            both.append(r)
        a, b = both
        cov |= a.cov
        if a.err or b.err:
            errs[(a.err, b.err)] += 1
            if not all(e in (None, 'calls', 'steps') for e in (a.err, b.err)):
                if a.err is None and not a.dirty:
                    problems.setdefault('stop', ['hard', 0, 'ours stops (%s) where retail returns' % b.err, seed])[1] += 1
                continue
        res.ran += 1
        seen = set()
        for kind, text in compare_trial(a, b, sym, want_ret, verbose):
            k = kind + re.sub(r'\b[0-9a-f]{2,}\b|-?\d+(\.\d+)?(e[+-]?\d+)?', 'N', text)
            if k not in seen:
                seen.add(k)
                problems.setdefault(k, [kind, 0, text, seed])[1] += 1
    miss = [i for i in range(len(ins)) if i not in cov and ins[i][0] != 'nop' and
            not (ins[i][0] == 'sll' and ins[i][1][0] == 'zero') and ins[i][0] != 'break']
    res.total = len(ins)
    res.cov = len(ins) - len(miss)
    order = sorted(problems.values(), key=lambda p: (p[0] != 'hard', -p[1]))
    for kind, count, text, seed in order[:8 if not verbose else 40]:
        res.lines.append('   %4d %s %s (seed %d)' % (count, kind, text[:240 if not verbose else 2000], seed))
    if not res.ran:
        res.verdict, res.why = 'norun', 'no trial finished: %s' % dict(errs.most_common(3))
        return
    res.verdict = 'differs' if any(p[0] == 'hard' for p in order) else 'weak' if order else 'agrees'
    if errs:
        res.why = 'stopped: %s' % dict(errs.most_common(3))
    if miss:
        runs = []
        for i in miss:
            if runs and i <= runs[-1][1] + 2:
                runs[-1][1] = i
            else:
                runs.append([i, i])
        if res.cov < res.total * 0.7:
            res.lines.append('        not run: ' + ' '.join('%X-%X' % (x * 4, y * 4) for x, y in runs if y > x)[:200])


def isro(o, v):
    if 0x2A6B00 <= v < 0x2C5B58:
        return True
    return not o.retail and any(b <= v < b + len(o.secs.get(n, b'')) for n, b in SECBASE.items()
                                if n in ('.rodata', '.sdata', '.data'))


def same_address(a, b, x, y):
    """x (retail) and y (ours) both point at constant data with the same string, or x at a vtable."""
    if not (isro(a.o, x) and isro(b.o, y)):
        return False
    if a.load0(x, 8) == 0:
        return y >= 0x74000000

    def text(r, v):
        out = []
        for k in range(64):
            c = r.byte0(v + k)
            if not c:
                break
            out.append(c)
        return out
    t = text(a, x)
    return bool(t) and t == text(b, y)


def matching_rows():
    """[(unit, symbol, status)] from MATCHING.md's tables, plus every MATCH function from the objects."""
    rows = {}
    for l in open('MATCHING.md'):
        m = re.match(r'\| `([^`]+)` \| `(.+?)` \| (?:\d+ \| )?(.+?) \|$', l.strip())
        if m:
            rows[(m[1], m[2].replace('\\|', '|'))] = m[3]
    return [(u, s, v) for (u, s), v in rows.items()]


def unit_wanted(unit, wanted):
    return any(unit == w or (w.endswith(('/', '*')) and unit.startswith(w.rstrip('*'))) for w in wanted)


def match_sample(count):
    """A sample of the matching functions: (unit, symbol)."""
    pool = [(u, s) for u, s, v in matching_rows() if v == 'MATCH']
    random.Random(1).shuffle(pool)
    return pool[:count]

def worker(job):
    return str(compare(*job)), None


def main():
    args = sys.argv[1:]

    def option(flag, default, conv=int):
        if flag in args:
            i = args.index(flag)
            v = conv(args[i + 1])
            del args[i:i + 2]
            return v
        return default

    def switch(flag):
        if flag in args:
            args.remove(flag)
            return True
        return False

    trials = option('-n', 200)
    seconds = option('-t', 45)
    procs = option('-j', 2)
    sample = option('--selftest', 0)
    verbose = switch('-v')
    if sample:
        todo = match_sample(sample)
    elif switch('--all'):
        todo = [(u, s) for u, s, v in matching_rows() if v.endswith('%')]
    elif switch('--unit'):
        todo = [(u, s) for u, s, v in matching_rows() if v.endswith('%') and unit_wanted(u, args)]
    else:
        if len(args) < 2:
            sys.exit(__doc__)
        todo = [(args[0], s) for s in args[1:]]
    jobs = [(u, s, trials, verbose, seconds) for u, s in todo]
    count = collections.Counter()
    pool = multiprocessing.Pool(min(procs, len(jobs))) if len(jobs) > 1 and procs > 1 else None
    for text, _ in (pool.imap(worker, jobs) if pool else map(worker, jobs)):
        print(text, flush=True)
        count[text.split()[0]] += 1
    if len(jobs) > 1:
        print('total %d: %s' % (len(jobs), ', '.join('%s %d' % (k, v) for k, v in sorted(count.items()))))


OBJ = {}
CONSTS = []
if __name__ == '__main__':
    main()
