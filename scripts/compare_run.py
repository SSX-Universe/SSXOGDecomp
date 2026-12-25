#!/usr/bin/env python3
"""Differential interpreter: run retail's and our compiled function on the same random memory, compare calls and
final non-stack memory.   diffrun.py <unit> <symbol>... [-n trials] [-v]"""
import os
import re, struct, subprocess, json, sys, random, zlib, math, collections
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
    m = re.match(r'(?:D|jtbl|func)_([0-9A-Fa-f]{8})$', n)
    if m:
        return int(m[1], 16)
    return 0x60000000 + (zlib.crc32(n.encode()) & 0xffff) * 0x1000


SECBASE = {'.rodata': 0x50000000, '.data': 0x51000000, '.sdata': 0x52000000, '.bss': 0x53000000, '.sbss': 0x54000000}


class Obj:
    def __init__(self, path, is_retail):
        self.path, self.retail = path, is_retail
        self.secs = check_strings.sections(path)
        s = self.secs.get('.reginfo')
        self.gp0 = struct.unpack_from('<i', s, 20)[0] if s else 0
        self.dis = subprocess.run(['mips-linux-gnu-objdump', '-drz', '--no-show-raw-insn', '-M', 'no-aliases', path],
                                  capture_output=True, text=True).stdout.splitlines()
        nm = subprocess.run(['mips-linux-gnu-nm', path], capture_output=True, text=True).stdout.splitlines()
        self.local = {}
        for l in nm:
            p = l.split()
            if len(p) == 3 and p[1] in 'dDrRgGsSbB':
                self.local[p[2]] = (p[1].lower(), int(p[0], 16))
        r = subprocess.run(['mips-linux-gnu-objdump', '-r', '-j', '.rodata', path], capture_output=True,
                           text=True).stdout
        self.rorel = {}
        for l in r.splitlines():
            p = l.split()
            if len(p) == 3 and p[1] == 'R_MIPS_32':
                self.rorel[int(p[0], 16)] = p[2]

    def func(self, sym):
        start = [i for i, l in enumerate(self.dis) if l.endswith('<%s>:' % sym)][0]
        base = int(self.dis[start].split()[0], 16)
        ins, idx = [], {}
        for l in self.dis[start + 1:]:
            if re.match(r'^[0-9a-f]+ <(?!\.L)', l):
                break
            if 'R_MIPS' in l:
                p = l.split()
                ins[-1][2] = (p[1], p[2])
                continue
            m = re.match(r'^\s*([0-9a-f]+):\s+(\S+)\s*(.*)', l)
            if m:
                idx[int(m[1], 16)] = len(ins)
                ins.append([m[2], [x.strip() for x in m[3].split(',')] if m[3] else [], None])
        labels = {}
        for l in self.dis:
            m = re.match(r'^([0-9a-f]+) <(\.L\w+)>:', l)
            if m:
                labels[m[2]] = m[1]
        for i in ins:
            if i[2] and i[2][0] == 'R_MIPS_PC16' and i[2][1] in labels:
                i[1][-1] = labels[i[2][1]]
                i[2] = None
        return ins, idx, base


def f2b(x):
    try:
        return struct.unpack('<I', struct.pack('<f', x))[0]
    except (OverflowError, ValueError):
        return 0x7f7fffff if x > 0 else 0xff7fffff


def b2f(b):
    return struct.unpack('<f', struct.pack('<I', b & M32))[0]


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

    def word(self, a):
        h = zlib.crc32(struct.pack('<II', a & M32, self.seed))
        k = h % 16
        v = h >> 8
        if self.consts and (h >> 4) % 5 == 0:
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

    def load(self, a, n):
        a &= M32
        return sum(self.byte(a + k) << (8 * k) for k in range(n))

    def store(self, a, v, n):
        a &= M32
        for k in range(n):
            self.M[a + k] = (v >> (8 * k)) & 255
            self.writes.add(a + k)

    def relval(self, rel, imm):
        """address for a HI16/LO16/GPREL relocation"""
        name = rel[1]
        if not self.o.retail:
            if name in SECBASE:
                return SECBASE[name]
            if name in self.o.local and name not in SYM and not re.match(r'D_[0-9A-F]{8}', name):
                kind, off = self.o.local[name]
                sec = {'d': '.data', 'r': '.rodata', 'g': '.sdata', 's': '.sbss', 'b': '.bss'}[kind]
                return SECBASE[sec] + off
        return symaddr(name)

    def go(self, args, fargs, maxsteps=30000):
        R = collections.defaultdict(int)
        F = collections.defaultdict(int)
        V = collections.defaultdict(lambda: [0, 0, 0, 0])
        ACC = [0.0] * 4
        ACC_Q = [0.0]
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
            if a and a[-1].endswith(')'):
                m = re.match(r'(-?\d+)\((\w+)\)', a[-1])
                off, b = int(m[1]), m[2]
                if rel and rel[0] in ('R_MIPS_GPREL16', 'R_MIPS_LITERAL'):
                    if '.lit4' in rel[1]:
                        FW(a[0], struct.unpack_from('<I', self.o.secs['.lit4'], off + self.o.gp0)[0])
                        return
                    ad = self.relval(rel, off) + off + (self.o.gp0 if rel[1] in SECBASE else 0)
                elif b == 'gp':
                    ad = GP + off
                elif rel and rel[0] == 'R_MIPS_LO16':
                    full = self.relval(rel, off)
                    lop = ((full & 0xffff) ^ 0x8000) - 0x8000
                    ad = G(b) + off + lop
                else:
                    ad = G(b) + off
                ad &= M32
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
            if rel and rel[0] == 'R_MIPS_HI16':
                full = self.relval(rel, 0)
                W(a[0], (full + 0x8000) & 0xffff0000)
                return
            if rel and rel[0] == 'R_MIPS_LO16':
                full = self.relval(rel, 0)
                lop = ((full & 0xffff) ^ 0x8000) - 0x8000
                W(a[0], sx(G(a[1]) + imm(a[2]) + lop))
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
                acc = base in ('vmulax', 'vmulay', 'vmulaz', 'vmulaw', 'vmadda', 'vmaddax', 'vmadday', 'vmaddaz',
                               'vmaddaw', 'vmula')
                regs = [x.lstrip('$') for x in a]
                bc = base[-1] if base[-1] in 'xyzw' else None
                sv = V[regs[1]]
                tname = re.match(r'(vf\d+)', regs[2])[1]
                tv = V[tname]
                out = []
                for k in range(4):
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
                    out.append(r)
                if acc:
                    ACC[:] = out
                else:
                    V[regs[0]] = [f2b(x) for x in out]
            elif op == 'vdiv':
                n = b2f(V[a[1].lstrip('$')[:-1]]['xyzw'.index(a[1][-1])])
                m = b2f(V[a[2].lstrip('$')[:-1]]['xyzw'.index(a[2][-1])])
                ACC_Q[0] = n / m if m else math.copysign(3.4e38, n)
            elif op.startswith('vmulq'):
                out = [b2f(x) * ACC_Q[0] for x in V[a[1].lstrip('$')]]
                V[a[0].lstrip('$')] = [f2b(x) for x in out]
            elif op == 'vwaitq':
                pass
            elif op == 'negu':
                W(a[0], sx((-G(a[1])) & M32))
            elif op in ('pcpyld',):
                W(a[0], ((G(a[1]) & M64) << 64) | (G(a[2]) & M64))
            elif op == 'pcpyud':
                W(a[0], ((G(a[2]) >> 64) << 64) | (G(a[1]) >> 64))
            elif op == 'pextlw':
                x, y = G(a[1]), G(a[2])
                W(a[0], (y & M32) | ((x & M32) << 32) | (((y >> 32) & M32) << 64) | (((x >> 32) & M32) << 96))
            elif op == 'qmtc2' or op.startswith('qmtc2'):
                V[a[1].lstrip('$')] = [(G(a[0]) >> (32 * k)) & M32 for k in range(4)]
            elif op.startswith('qmfc2'):
                W(a[0], sum(v << (32 * k) for k, v in enumerate(V[a[1].lstrip('$')])))
            else:
                raise Exception('op %s %s' % (op, a))

        while True:
            steps += 1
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
                if target.startswith('func_') and target in SYM:
                    pass
                ncall += 1
                if ncall > 400:
                    raise Stop('calls')
                self.call(target, R, F, fresh, G)
                h = lambda s: zlib.crc32(('%s|%d|%s|%d' % (target, ncall, s, self.seed)).encode())
                for r in ('v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7', 't8',
                          't9'):
                    R[r] = 0x7abc0000 + (h(r) & 0xff0)
                k = h('ret') % (12 if self.consts else 8)
                R['v0'] = 0 if k < 2 else 1 if k < 4 else (h('v') % 6) if k == 4 else (h('v') % 300) if k == 5 \
                    else 0x30000000 + (h('v') & 0xffff0)
                if k >= 8:
                    R['v0'] = self.consts[h('c') % len(self.consts)]
                if os.environ.get('RETPTR') and target.startswith(os.environ['RETPTR']):
                    R['v0'] = 0x30000000 + (h('v') & 0xffff0)
                for i in range(20):
                    F['$f%d' % i] = f2b((h('f%d' % i) % 2000) / 16.0)
                for x in ('mem',):
                    pass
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

    def jump_index(self, t):
        if self.o.retail:
            import glob
            fs = glob.glob('asm/nonmatchings/*/*/%s.s' % self.sym) + glob.glob('asm/nonmatchings/*/%s.s' % self.sym)
            first = int(re.search(r'/\* \w+ ([0-9A-F]{8}) ', open(fs[0]).read())[1], 16) if fs else SYM[self.sym]
            off = t - first
            return self.idx.get(self.base + off)
        return self.idx.get(t)

    def load_hook(self):
        pass

    def call(self, target, R, F, fresh, G):
        ints = {}
        for r in ('a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3'):
            v = G(r) & M32
            if STK - 0x100000 <= v < STK + 0x100000:
                v = 'stk:' + bytes(self.byte(v + k) for k in range(int(os.environ.get('STKLEN', '16')))).hex()
            elif (not self.o.retail and 0x50000001 <= v < 0x50000000 + len(self.o.secs.get('.rodata', b''))) or (self.o.retail and 0x2A6B00 <= v < 0x2C0000):
                v = 'loc:' + bytes(self.byte(v + k) for k in range(8)).hex()
            ints[r] = v
        floats = {'$f%d' % i: F['$f%d' % i] for i in range(12, 20)}
        self.trace.append((target, ints, floats, frozenset(fresh), {r: G(r) & M32 for r in ints}))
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


def compare(unit, sym, trials, verbose):
    u = U[unit]
    A, B = OBJ[unit]
    cs = set()
    for op, a, rel in A.func(sym)[0]:
        if op in ('addiu', 'slti', 'sltiu', 'ori') and len(a) == 3 and not rel and a[1] != 'sp':
            v = int(a[2], 0)
            if v not in (0, 1) and abs(v) < 0x10000:
                cs.update([v & M32, (v + 1) & M32, (v - 1) & M32])
    for op, a, rel in A.func(sym)[0]:
        if op in ('andi', 'lui') and not rel:
            v = int(a[-1], 0) << (16 if op == 'lui' else 0)
            if v and v < 0x01000000:
                cs.add(v & M32)
    CONSTS[:] = sorted(cs) + [0, 1, 2] * max(2, len(cs) // 9)
    problems = collections.Counter()
    ran = 0
    cov = set()
    errs = collections.Counter()
    for seed in range(trials):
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
        res = []
        for o in (A, B):
            r = Run(o, sym, seed)
            try:
                r.go(args, fargs)
                r.err = None
            except Stop as e:
                r.err = str(e)
            res.append(r)
        a, b = res
        cov |= a.cov
        if a.err or b.err:
            errs[(a.err, b.err)] += 1
            if a.err == 'calls' or a.err == 'steps':
                pass
            else:
                continue
        ran += 1
        ta, tb = a.trace, b.trace
        for i in range(max(len(ta), len(tb))):
            if i >= len(ta) or i >= len(tb):
                if a.err or b.err:
                    break
                problems['call count: retail %d ours %d; extra %s' % (len(ta), len(tb), (ta + tb)[min(len(ta), len(tb))][0] if ta or tb else '')] += 1
                break
            x, y = ta[i], tb[i]
            if x[0].startswith('indirect') and y[0].startswith('indirect'):
                for k in ('a1', 'a2', 'a3', 't0', 't1', 't2', 't3'):
                    if not verbose:
                        x[1].pop(k, None)
            if x[0] != y[0]:
                problems['call #%d: retail %s ours %s' % (i, x[0], y[0])] += 1
                break
            bad = []
            for r in x[1]:
                if r in x[3] and r in y[3] and x[1][r] != y[1][r] and not same_address(a, b, x[4].get(r, 0), y[4].get(r, 0)):
                    bad.append('%s %s/%s' % (r, fmt(x[1][r]), fmt(y[1][r])))
            for r in x[2]:
                if r in x[3] and r in y[3] and x[2][r] != y[2][r]:
                    fa, fb = b2f(x[2][r]), b2f(y[2][r])
                    if not (abs(fa - fb) <= 1e-5 * max(1, abs(fa))):
                        bad.append('%s %g/%g' % (r, fa, fb))
            if bad:
                problems['args of %s: %s' % (x[0], re.sub(r'stk:\w+', 'stk', ', '.join(bad)) if not verbose else ', '.join(bad))] += 1
        if not a.err and not b.err and a.ret[0] != b.ret[0] and not same_address(a, b, a.ret[0], b.ret[0]):
            problems['return v0 %x/%x (ignore if void)' % (a.ret[0], b.ret[0])] += 1
        ma = {k: a.M[k] for k in a.writes if not (STK - 0x100000 <= k < STK + 0x100000)}
        mb = {k: b.M[k] for k in b.writes if not (STK - 0x100000 <= k < STK + 0x100000)}
        d = sorted(k for k in set(ma) | set(mb) if ma.get(k, a.byte(k)) != mb.get(k, b.byte(k))
                   and not same_address(a, b, a.load(k & ~3, 4), b.load(k & ~3, 4)))
        if d:
            words = sorted(set(k & ~3 for k in d))
            def close(x, y):
                return x == y or (all(0x33000000 <= (v & 0x7FFFFFFF) < 0x4B800000 for v in (x, y))
                                  and abs(b2f(x) - b2f(y)) <= 1e-5 * abs(b2f(x)))
            if not all(close(a.load(w, 4), b.load(w, 4)) for w in words):
                problems['memory differs at ' + ' '.join('%x:%x/%x' % (w, a.load(w, 4), b.load(w, 4)) for w in words[:4])] += 1
    ins = A.func(sym)[0]
    miss = [i for i in range(len(ins)) if i not in cov and ins[i][0] != 'nop' and not (ins[i][0] == 'sll' and ins[i][1][0] == 'zero') and ins[i][0] != 'break']
    runs = []
    for i in miss:
        if runs and i <= runs[-1][1] + 2:
            runs[-1][1] = i
        else:
            runs.append([i, i])
    print('==', sym, 'ran %d/%d' % (ran, trials), dict(errs) if errs else '', 'cov %d/%d' % (len(ins) - len(miss), len(ins)), ' '.join('%X-%X' % (x * 4, y * 4) for x, y in runs if y > x)[:200])
    kinds = collections.Counter()
    shown = {}
    for p, c in problems.items():
        k = re.sub(r'[0-9a-f]{3,}|-?\d+(\.\d+)?(e[+-]?\d+)?', 'N', p)
        kinds[k] += c
        shown.setdefault(k, p)
    for k, c in kinds.most_common(8):
        print('   %4d  %s' % (c, shown[k][:220]))


def isro(o, v):
    if o.retail:
        return 0x2A6B00 <= v < 0x2C5B58
    return any(b <= v < b + len(o.secs.get(n, b'')) for n, b in SECBASE.items() if n in ('.rodata', '.sdata', '.data'))


def same_address(a, b, x, y):
    """x (retail) and y (ours) both point at constant data with the same string, or x at a vtable."""
    if not (isro(a.o, x) and isro(b.o, y)):
        return False
    if a.load(x, 8) == 0:
        return True
    def text(r, v):
        out = []
        for k in range(64):
            c = r.byte(v + k)
            if not c:
                break
            out.append(c)
        return out
    return text(a, x) == text(b, y)


def fmt(v):
    return v if isinstance(v, str) else '%x' % v


OBJ = {}
CONSTS = []
if __name__ == '__main__':
    args = sys.argv[1:]
    trials, verbose = 150, False
    if '-n' in args:
        i = args.index('-n')
        trials = int(args[i + 1])
        del args[i:i + 2]
    if '-v' in args:
        verbose = True
        args.remove('-v')
    unit = args[0]
    OBJ[unit] = (Obj(U[unit]['target_path'], True), Obj(U[unit]['base_path'], False))
    for s in args[1:]:
        try:
            compare(unit, s, trials, verbose)
        except Exception as e:
            print('==', s, 'ERROR', type(e).__name__, str(e)[:200])
