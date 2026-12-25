#!/usr/bin/env python3
"""Find compiled-out asserts and extra branches in the functions that don't match.

    python3 scripts/dead_compares.py                every non-matching function MATCHING.md lists
    python3 scripts/dead_compares.py <unit>...      only those units

Run from the repo root, venv active, after a build (it reads obj/target and obj/current).

A computed value that no path reads before it is overwritten is usually what is left of an assert that was
compiled out (`slti v0,count,10` with no branch): our source then has `if (count < 10) {...}` where retail has
`ASSERT(count < 10);`. For each function this prints
  dead      a computation retail makes and never reads that our object has no counterpart of (retail address and
            instruction). An "our dead" line lists the reverse.
  branches  our object has more or fewer conditional branches than retail
  consts    the integer constants our object and retail compare with differ (retail only / ours only)
These are leads, not proof: a compiler writes one test in several ways. Calls are taken to read every argument
register, so a dead value in an argument register just before a call is not found."""
import collections, re, sys
sys.path.insert(0, 'scripts')
import compare_run as c

ALIASES = dict(zip('fv0 fv1 ft0 ft1 ft2 ft3 ft4 ft5 ft6 ft7 fa0 fa1 fa2 fa3 fa4 fa5 fa6 fa7 ft8 ft9 ft10 ft11 '
                   'fs0 fs1 fs2 fs3 fs4 fs5'.split(),
                   ['$f%d' % n for n in (0, 2, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 18, 19,
                                         1, 3, 20, 22, 24, 26, 28, 30)]))
CALL_READS = {'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 'sp', 'gp'} | {'$f%d' % n for n in range(12, 20)}
CALL_WRITES = {'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7', 't8', 't9',
               'at', 'fcc'} | {'$f%d' % n for n in range(20)}
STORES = {'sb', 'sh', 'sw', 'sd', 'sq', 'swc1', 'sqc2', 'swl', 'swr', 'sdl', 'sdr'}
BRANCHES = ('beq', 'bne', 'blez', 'bgtz', 'bltz', 'bgez', 'bc1t', 'bc1f')
SAVED = {'s%d' % n for n in range(9)} | {'fp', 'sp', 'gp', 'ra'} | {'$f%d' % n for n in range(20, 32)}


def regs(text):
    text = re.sub(r'<.*>', '', text).strip()
    m = re.match(r'.*\((\$?\w+)\)$', text)
    if m:
        text = m[1]
    if not text or text == 'zero' or re.match(r'-?\d', text):
        return []
    text = ALIASES.get(text.lstrip('$'), text)
    if re.match(r'\$?f\d+$', text):
        text = '$' + text.lstrip('$')
    return [re.sub(r'^(\$?vf\d+)[xyzwn]*$', r'\1', text)]


def effects(op, args):
    """(registers read, registers written) of one instruction that is not a jump or a call."""
    every = [r for a in args for r in regs(a)]
    first = regs(args[0]) if args else []
    rest = [r for a in args[1:] for r in regs(a)]
    if op in STORES or op.startswith(BRANCHES):
        return set(every) | ({'fcc'} if op.startswith('bc1') else set()), set()
    if op in ('adda.s', 'suba.s', 'mula.s', 'madda.s', 'msuba.s'):
        return set(every), set()
    if op.startswith('c.') and len(op) > 2:
        return set(every), {'fcc'}
    if op in ('mtc1', 'ctc1', 'qmtc2', 'ctc2'):
        return set(first), set(rest)
    if op.startswith(('mult', 'div', 'madd')) and not op.endswith('.s'):
        if not first or len(args) == 2:
            return set(every), {'hi', 'lo'}
        return set(rest), set(first) | {'hi', 'lo'}
    if op.startswith(('mfhi', 'mflo')):
        return {'hi' if 'hi' in op else 'lo'}, set(first)
    if op.startswith(('mthi', 'mtlo')):
        return set(first), {'hi' if 'hi' in op else 'lo'}
    if op in ('lwl', 'lwr', 'ldl', 'ldr', 'movz', 'movn'):
        return set(every), set(first)
    if op.startswith(('v', 'sync', 'nop', 'break', 'cache', 'ei', 'di')):
        return set(every), set()
    return set(rest), set(first)


def target(args, idx):
    m = re.match(r'([0-9a-f]+)\b', args[-1])
    return idx.get(int(m[1], 16)) if m else None


def analyse(obj, sym, ret_int, ret_float):
    ins, idx, _ = obj.func(sym)
    n = len(ins)
    jumps = {target(a, idx) for op, a, rel in ins if (op.startswith(BRANCHES) or op == 'j') and a} - {None}
    jumps |= {i + 2 for i, (op, a, rel) in enumerate(ins) if op in ('j', 'jr') or op == 'beq' and a[0] == a[1]}
    EXIT, nodes = 'exit', {}
    live_exit = set(SAVED) | ({'v0', 'v1'} if ret_int else set()) | ({'$f0'} if ret_float else set())

    def node(k, reads, writes, succ):
        nodes[k] = (reads, writes, succ)

    special = set()
    for i, (op, args, rel) in enumerate(ins):
        if i in special:                # a delay slot, reached as one only from the jump before it
            node(i, *effects(op, args), [i + 1])
            continue
        jump = op.startswith(BRANCHES) or op in ('j', 'jr', 'jal', 'jalr')
        if not jump or i + 1 >= n:
            node(i, *effects(op, args), [i + 1])
            continue
        special.add(i + 1)
        slot, d = ('d', i), ins[i + 1]
        dr, dw = effects(d[0], d[1])
        if op.startswith(BRANCHES):
            t = target(args, idx)
            always = op.startswith('beq') and args[0] == args[1]
            go = [t] if t is not None else [EXIT]
            if op.endswith('l'):
                node(i, *effects(op, args), [slot] + ([] if always else [i + 2]))
                node(slot, dr, dw, go)
            else:
                node(i, *effects(op, args), [slot])
                node(slot, dr, dw, go + ([] if always else [i + 2]))
        elif op in ('jal', 'jalr') or op == 'j' and rel:
            call = ('c', i)
            node(i, set(regs(args[-1])) if op == 'jalr' else set(), set(), [slot])
            node(slot, dr, dw, [call])
            node(call, CALL_READS, CALL_WRITES if op != 'j' else set(), [i + 2] if op != 'j' else [EXIT])
        elif op == 'j':
            node(i, set(), set(), [slot])
            node(slot, dr, dw, [target(args, idx) if target(args, idx) is not None else EXIT])
        else:
            ra = regs(args[-1]) == ['ra']
            node(i, set(regs(args[-1])), set(), [slot])
            node(slot, dr, dw, [EXIT] if ra else sorted(jumps))

    def dead(k, reg):
        seen, todo = set(), list(nodes[k][2])
        while todo:
            s = todo.pop()
            if s == EXIT:
                if reg in live_exit:
                    return False
                continue
            if s in seen or s not in nodes:
                continue
            seen.add(s)
            reads, writes, succ = nodes[s]
            if reg in reads:
                return False
            if reg not in writes:
                todo += succ
        return True

    found, consts, branches = [], collections.Counter(), 0
    li = {}
    for i, (op, args, rel) in enumerate(ins):
        if op.startswith(BRANCHES) and not (op.startswith('beq') and args[0] == args[1]):
            branches += 1
        if op in ('slti', 'sltiu'):
            consts[int(args[2], 0)] += 1
        if op.startswith(('beq', 'bne')):
            for a in args[:2]:
                if a in li:
                    consts[li[a]] += 1
        if op in ('addiu', 'daddiu', 'ori') and len(args) == 3 and args[1] == 'zero' and not rel:
            li[args[0]] = int(args[2], 0)
        elif args and op not in STORES and not op.startswith(BRANCHES):
            li.pop(args[0], None)
        if op in ('jal', 'jalr'):
            for a in ('v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3'):
                li.pop(a, None)
    for k, (reads, writes, succ) in nodes.items():
        if isinstance(k, int):
            i = k
            if i in special:            # seen as the ('d', i - 1) node
                continue
        elif k[0] == 'd':
            i = k[1] + 1
        else:
            continue
        op, args, rel = ins[i]
        if op in STORES or not writes or op.startswith(('v', 'mfc0')) or writes & {'hi', 'lo', 'sp'}:
            continue
        if writes & (SAVED - {'ra'}):
            continue
        reg = next(iter(writes))
        if dead(k, reg):
            shape = re.sub(r'\b(s\d|v\d|a\d|t\d|fp|at)\b|\$?f[tvas]?\d+', 'r', ','.join(args[1:]))
            if rel:
                shape = rel[0]
            found.append((i, op, args, shape))
    return found, consts, branches


def main():
    wanted = sys.argv[1:]
    todo = [(u, s) for u, s, v in c.matching_rows() if v.endswith('%') and (not wanted or c.unit_wanted(u, wanted))]
    text = c.Text()
    objs, failed = {}, []
    for unit, sym in sorted(todo):
        if unit not in objs:
            objs[unit] = (c.Obj(c.U[unit]['target_path'], True), c.Obj(c.U[unit]['base_path'], False))
        A, B = objs[unit]
        try:
            addr = c.symaddr(sym)
            used_v, used_f = text.result_use(addr)[1:] if c.Text.lo <= addr < c.Text.hi else (False, False)
            src = c.source_return(unit, sym)
            ret = (used_v or src == 'int', used_f or src == 'float')
            a, ca, ba = analyse(A, sym, *ret)
            b, cb, bb = analyse(B, sym, *ret)
        except Exception as e:
            failed.append('%s %s: %s: %s' % (unit, sym, type(e).__name__, e))
            continue
        lines = []
        for name, x, y in (('dead', a, b), ('our dead', b, a)):
            left = collections.Counter((op, shape) for _, op, _, shape in y)
            for i, op, args, shape in x:
                if left[(op, shape)]:
                    left[(op, shape)] -= 1
                else:
                    at = '%08X' % (addr + 4 * i) if name == 'dead' else '+%X' % (4 * i)
                    lines.append('   %s %s %s %s' % (name, at, op, ','.join(args)))
        if ba != bb:
            lines.append('   branches retail %d ours %d' % (ba, bb))
        if ca != cb:
            lines.append('   consts retail only %s ours only %s' % (sorted((ca - cb).elements()),
                                                                 sorted((cb - ca).elements())))
        if lines:
            print('%s %s' % (unit, sym))
            print('\n'.join(lines))
    for f in failed:
        print('failed:', f)
    print('%d functions, %d failed' % (len(todo), len(failed)))


if __name__ == '__main__':
    main()
