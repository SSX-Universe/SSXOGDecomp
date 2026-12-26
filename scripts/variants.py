#!/usr/bin/env python3
"""Compiles many forms of one function at once, outside the build, and compares each with retail. For the last few
instructions of a hard function, when scripts/sched_trace.py or the diff says what kind of form could change it.

    scripts/variants.py <unit> <mangled symbol>                    the rows of the source as it is that differ
    scripts/variants.py <unit> <mangled symbol> --slots file.py    every combination of the slots, best first
    scripts/variants.py <unit> <mangled symbol> --search 100       100 s of random search: statements moved,
                                                                   assertions and tests without effect added
    options: --jobs N (3), --seed N, --put NAME (write that form of --slots into the source), --top N (12)

file.py defines SLOTS = [(old text, [new text, ...]), ...]; each old text must be in the function once, "keeping it" is
always tried too. A form's name is its choice per slot: "0.2.1" is slot 1 as it is, slot 2's second text, slot 3's first.
A cost is (instructions that differ, instructions too many). The names of data aren't compared, so confirm a 0 with
check_func.py. Nothing in the repo is written, except by --put.

From Python (run in scripts/ or with it on the path):
    f = Function("util/discfilesys", "findDiscFileIndex__FPCciPi")   # f.body is the function's block in the source
    f.costs({"name": f.edit([(old, new)]), ...})                     # {name: (differing, too many)}; (9999, why) if it fails
    f.show(text)                                                     # the rows that differ
    f.evolve(mutate, seconds)                                        # mutate(function's text, random) returns another or None
40 forms go into one source file as members of a derived class, with what the unit defines before the function; only
the functions of the unit that later ones could inline are kept. A form whose helpers (what stands before the function
in its block) differ is compiled apart from the others."""
import argparse, difflib, itertools, os, random, re, runpy, shutil, subprocess, sys, tempfile, time
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FAILED = 9999


def disassemble(obj):
    """{symbol: [instruction, ...]} with relocated operands, branch targets and gp offsets made alike."""
    text = subprocess.run(["mips-linux-gnu-objdump", "-dr", "--no-show-raw-insn", obj],
                          capture_output=True, text=True, check=True).stdout
    functions, out = {}, None
    for line in text.split("\n"):
        m = re.match(r"^[0-9a-f]+ <(\S+)>:$", line)
        if m:
            out = functions[m[1]] = []
            continue
        m = re.match(r"\s+[0-9a-f]+: (R_MIPS_\S+)\s+(\S+)", line)
        if m and out:
            if m[1] == "R_MIPS_26":
                out[-1] = "jal " + m[2]
            else:
                out[-1] = re.sub(r"(-?\d+|0x[0-9a-f]+)(\([a-z0-9]+\))?$", lambda q: "SYM" + (q[2] or ""), out[-1]) + m[1][7:12]
            continue
        m = re.match(r"\s*[0-9a-f]+:\s+(.*)", line)
        if m and out is not None:
            out.append(re.sub(r"\b[0-9a-f]+ <[^>]*>", "L", re.sub(r"\s+", " ", m[1]).strip()))
    for out in functions.values():
        while out and out[-1] == "nop":
            out.pop()
        out[:] = [re.sub(r"(?<=,gp,)(-?\d+|SYMGPREL)$", "GP", re.sub(r"(-?\d+\(gp\)|SYM\(gp\)\w+)$", "GP", i)) for i in out]
    return functions


class Function:
    def __init__(self, unit, symbol):
        os.chdir(ROOT)
        self.unit, self.symbol, self.src = unit, symbol, "src/%s.cpp" % unit
        text = open(self.src).read()
        stub = text.index('INCLUDE_ASM("%s", %s);' % (unit, symbol))
        start = text.index("#ifdef SKIP_ASM\n", stub) + len("#ifdef SKIP_ASM\n")
        depth, end = 1, start
        for line in text[start:].splitlines(True):
            depth += bool(re.match(r"#\s*if", line)) - bool(re.match(r"#\s*endif", line))
            if not depth:
                break
            end += len(line)
        self.body, self.before = text[start:end], self.cut(text[:start])
        name = re.escape(symbol.split("__")[0]) if not symbol.startswith("__") else r"(\w+)"
        self.key = re.search(r"^(?![ #/}]).*?((?:(\w+)::)?(%s)\()" % name, self.body, re.M)
        self.cls, self.key = self.key[2], self.key[1]
        obj = "obj/current/%s.o" % unit
        self.obj, self.compile, self.assemble = obj, *subprocess.run(
            ["ninja", "-t", "commands", obj], capture_output=True, text=True).stdout.strip().split("\n")[-1].split(" && ")[:2]
        target = disassemble("obj/target/%s.o" % unit)
        self.own = set(target)
        self.target = self.plain(target[symbol])
        self.tmp = tempfile.mkdtemp(prefix="variants_")
        self.count = itertools.count()

    def __del__(self):
        shutil.rmtree(getattr(self, "tmp", ""), ignore_errors=True)

    @staticmethod
    def cut(text):
        """Leaves out the bodies of the functions before this one that can't be inlined into it."""
        def one(m):
            block = m[2]
            if re.search(r"^(static|inline|extern|#|struct|class|enum|union|typedef|template|const)\b|^#|^\S.*;\s*$", block, re.M):
                return m[0]
            head = re.sub(r"//[^\n]*", "", block.split("{")[0]).strip()
            return m[1] + ("" if "::" in head.split("(")[0] or not head else head + ";\n") + "#endif"
        return re.sub(r"(^#ifdef SKIP_ASM\n)(.*?)^#endif", one, text, flags=re.S | re.M)

    def plain(self, code):
        """The unit's own functions are called without a name in some objects."""
        return ["jal T" if i.startswith("jal ") and (i[4:] in self.own or re.match(r"\.text|v\d+_", i[4:])) else i for i in code]

    def edit(self, edits, body=None):
        body = body or self.body
        for old, new in edits:
            if body.count(old) != 1:
                raise ValueError("%d times in the function: %r" % (body.count(old), old[:70]))
            body = body.replace(old, new)
        return body

    def split(self, body):
        """(what stands before the function, the function)"""
        at = body.index(self.key)
        at = body.rindex("\n", 0, at) + 1 if "\n" in body[:at] else 0
        return body[:at], body[at:]

    def cost(self, code):
        equal = sum(b.size for b in difflib.SequenceMatcher(None, self.target, code, autojunk=False).get_matching_blocks())
        return max(len(self.target), len(code)) - equal, len(code) - len(self.target)

    def run(self, text, extra=()):
        """Compiles a source text; the compiler's run, the object, its folder."""
        d = "%s/%d" % (self.tmp, next(self.count))
        os.makedirs(d)
        source, obj = d + "/" + os.path.basename(self.src), d + "/o.o"
        open(source, "w").write(text)
        command = self.compile.replace(" %s " % self.src, " %s " % source).replace(self.obj, obj)
        run = subprocess.run(command.split() + list(extra), capture_output=True, text=True)
        if not run.returncode:
            subprocess.run(self.assemble.replace(self.obj, obj).split(), check=True)
        return run, obj, d

    def code(self, body):
        """One form's instructions, compiled as the function itself."""
        run, obj, d = self.run(self.before + body + "#endif\n")
        try:
            if run.returncode:
                raise ValueError(run.stderr[-1500:])
            return self.plain(disassemble(obj)[self.symbol])
        finally:
            shutil.rmtree(d, ignore_errors=True)

    def batch(self, forms):
        if not forms:
            return []
        if re.match(r"__\d|_\$_", self.symbol):    # a constructor or destructor can't have another name
            out = []
            for name, body in forms:
                try:
                    out.append((name, self.cost(self.code(body))))
                except ValueError as e:
                    out.append((name, (FAILED, str(e)[-300:])))
            return out
        parts = [self.split(b) for _, b in forms]
        text, ranges = self.before + parts[0][0], []
        head = parts[0][1]
        if self.cls:
            at = head.index(self.key) + len(self.key) - 1
            ret = head[:head.index(self.key)]
            text += "struct V_ : %s {\n    V_();\n" % self.cls
            for i in range(len(forms)):
                text += "    %s v%d_%s;\n" % (ret or "void", i, head[at:head.index("{")].strip())
            text += "};\n"
        for i, (_, function) in enumerate(parts):
            at = text.count("\n") + 1
            text += function.replace(self.key, ("V_::" if self.cls else "") + "v%d_(" % i, 1)
            ranges.append((at, text.count("\n") + 1))
        run, obj, d = self.run(text + "#endif\n", ["-fno-access-control"])  # private members of the base
        try:
            if run.returncode:
                if len(forms) == 1:
                    why = [l for l in run.stderr.split("\n") if ": " in l and "warning" not in l]
                    return [(forms[0][0], (FAILED, why[-2:]))]
                bad = {i for q in re.finditer(r"%s:(\d+): (?!warning)" % re.escape(os.path.basename(self.src)), run.stderr)
                       for i, (a, b) in enumerate(ranges) if a <= int(q[1]) < b}
                if bad:
                    return ([(forms[i][0], (FAILED, "error")) for i in bad]
                            + self.batch([f for i, f in enumerate(forms) if i not in bad]))
                if re.search(r"%s:\d+: (?!warning)" % re.escape(os.path.basename(self.src)), run.stderr):
                    raise ValueError("the unit doesn't compile here:\n" + run.stderr[-1500:])
                half = len(forms) // 2
                return self.batch(forms[:half]) + self.batch(forms[half:])
            code = {re.match(r"v\d+_", s)[0]: c for s, c in disassemble(obj).items() if re.match(r"v\d+_", s)}
            return [(n, self.cost(self.plain(code["v%d_" % i]))) for i, (n, _) in enumerate(forms)]
        finally:
            shutil.rmtree(d, ignore_errors=True)

    def costs(self, forms, jobs=3, size=40):
        groups = {}
        for name, body in forms.items():
            groups.setdefault(self.split(body)[0], []).append((name, body))
        batches = [g[i:i + size] for g in groups.values() for i in range(0, len(g), size)]
        with ThreadPoolExecutor(jobs) as pool:
            return dict(r for part in pool.map(self.batch, batches) for r in part)

    def slots(self, slots, jobs=3):
        """[(cost, name, text)] of every combination, best first."""
        forms = {}
        for choice in itertools.product(*[range(len(new) + 1) for _, new in slots]):
            forms[".".join(map(str, choice))] = self.edit([(old, new[c - 1]) for c, (old, new) in zip(choice, slots) if c])
        costs = self.costs(forms, jobs)
        return sorted(((costs[n], n, forms[n]) for n in forms), key=lambda r: (total(r[0]), r[1]))

    def show(self, body=None, around=1):
        code = self.code(body or self.body)
        print(self.cost(code))
        for tag, a, b, c, d in difflib.SequenceMatcher(None, self.target, code, autojunk=False).get_opcodes():
            if tag != "equal":
                for k in range(max(b - a, d - c)):
                    print("!! %4X %-38s | %s" % ((a + k) * 4, self.target[a + k] if a + k < b else "", code[c + k] if c + k < d else ""))
                continue
            for k in range(a, b):
                if k - a < around or b - k <= around:
                    print("   %4X %s" % (k * 4, self.target[k]))
                elif k - a == around:
                    print("   ...")

    def evolve(self, mutate, seconds, start=None, seed=0, jobs=3, population=120, beam=6):
        """Random search with a small beam; prints each better cost; returns (cost, text)."""
        r, began, seen, stale = random.Random(seed), time.time(), set(), 0
        best = (total(self.costs({"0": start or self.body}, jobs)["0"]), start or self.body)
        kept = [best]
        print("start", best[0], flush=True)
        while time.time() - began < seconds and best[0]:
            forms = {}
            for _ in range(population * 4):
                text = r.choice(kept)[1]
                for _ in range(r.choice((1, 1, 1, 2, 2, 3, 4) if stale < 4 else (2, 3, 4, 6, 8))):
                    before, function = self.split(text)
                    text = before + (mutate(function, r) or function)
                if text not in seen:
                    seen.add(text)
                    forms[len(forms)] = text
                if len(forms) >= population:
                    break
            if not forms:
                break
            result = sorted(((total(c), forms[n]) for n, c in self.costs(forms, jobs).items()), key=lambda q: q[0])
            if result[0][0] < best[0]:
                best, stale = result[0], 0
                print(best[0], "after %d s" % (time.time() - began), flush=True)
            else:
                stale += 1
            kept = sorted(kept + result[:beam * 2], key=lambda q: (q[0], r.random()))[:beam]
            if stale > 14:
                kept, stale = [best] + result[:beam], 0
        print("tried", len(seen), "best", best[0], flush=True)
        return best


def total(cost):
    return cost[0] + abs(cost[1]) if isinstance(cost[1], int) else FAILED


DECLARATION = re.compile(r"^\s*(?:const )?(int|float|unsigned int|bool)\s+(\w+)\s*(=|;)")
ANY_DECLARATION = re.compile(r"^\s*(?:const |unsigned |static )*(?!return|else|delete|goto|case)[A-Za-z_]\w*\s*[*&]?\s*[*&]?\s*"
                             r"(?<=[\s*&])(\w+)\s*(?:=(?!=)|;|\(|\[)")


def scopes(lines):
    """For each line, the int, bool and float locals in scope before it."""
    stack, out = [{}], []
    for line in lines:
        out.append({k: v for d in stack for k, v in d.items()})
        if line.strip().startswith("}") and len(stack) > 1:
            stack.pop()
        m = DECLARATION.match(line)
        if m:
            stack[-1][m[2]] = m[1]
        if line.strip().endswith("{"):
            stack.append({})
    return out


def gaps(lines):
    """Whether a statement can go before each line."""
    out, last = [], ""
    for k, line in enumerate(lines):
        out.append(k > 0 and (last.endswith((";", "{", "}", "//+")) or not last or last.startswith("//"))
                   and not line.strip().startswith(("else", "} else", "{")))
        last = line.strip() or last
    return out


def declared(lines):
    """False when a line uses a local before its declaration, or the braces don't pair."""
    names = {m[1] for l in lines for m in [ANY_DECLARATION.match(l)] if m}
    stack = [set()]
    for line in lines:
        m = ANY_DECLARATION.match(line)
        if line.strip().startswith("}"):
            if len(stack) < 2:
                return False
            stack.pop()
        for word in set(re.findall(r"(?<![.>\w])[A-Za-z_]\w*", line[m.end(1):] if m else line)) & names:
            if not any(word in s for s in stack):
                return False
        if m:
            if m[1] in stack[-1]:
                return False
            stack[-1].add(m[1])
        if line.strip().endswith("{"):
            stack.append(set())
    return True


def move_or_test(text, r):
    """Moves a statement, or adds or takes away a test without effect (marked //+). MOVES CAN CHANGE WHAT THE CODE DOES."""
    lines, pick = text.split("\n"), r.random()
    added = [k for k, l in enumerate(lines) if l.endswith("//+")]
    open_at = gaps(lines)
    if added and pick < .25:
        lines.pop(r.choice(added))
    elif pick < .45:
        movable = [k for k in range(1, len(lines) - 1) if open_at[k] and lines[k].strip().endswith((";", "//+"))
                   and not re.match(r"\s*(return|break|continue|case|default)", lines[k])]
        if not movable:
            return None
        k = r.choice(movable)
        line = lines.pop(k)
        lines.insert(max(1, min(len(lines) - 1, k + r.choice((-3, -2, -1, 1, 2, 3)))), line)
    else:
        k = r.choice([k for k, o in enumerate(open_at) if o])
        local = scopes(lines)[k]
        ints = [n for n, t in local.items() if t != "float"]
        floats = [n for n, t in local.items() if t == "float"]
        tests = ["%s < 0" % r.choice(ints)] if ints else []
        for names, weight in (ints, 1), (floats, 2):
            if len(names) > 1:
                tests += ["%s < %s" % tuple(r.sample(names, 2))] * weight
        if not tests:
            return None
        if r.random() < .3:
            lines.insert(k, "    ASSERT(%s); //+" % r.choice(tests + ["%s >= 0" % n for n in ints]))
        else:
            name = r.choice(ints + floats)
            lines.insert(k, "    if (%s) { %s = %s; } //+" % (r.choice(tests), name, "0.0f" if name in floats else "0"))
    return "\n".join(lines) if declared(lines) else None


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("unit")
    p.add_argument("symbol")
    p.add_argument("--slots")
    p.add_argument("--search", type=float)
    p.add_argument("--put")
    p.add_argument("--jobs", type=int, default=3)
    p.add_argument("--seed", type=int, default=0)
    p.add_argument("--top", type=int, default=12)
    a = p.parse_args()
    slots = runpy.run_path(a.slots)["SLOTS"] if a.slots else None
    f = Function(a.unit, a.symbol)
    if a.put:
        chosen = [(old, new[int(c) - 1]) for c, (old, new) in zip(a.put.split("."), slots) if int(c)]
        text = open(f.src).read()
        assert text.count(f.body) == 1
        open(f.src, "w").write(text.replace(f.body, f.edit(chosen)))
    elif slots:
        result = f.slots(slots, a.jobs)
        for cost, name, _ in result[:a.top]:
            print("%-16s" % name, cost)
        print(len(result), "forms;", sum(c[0] == FAILED for c, _, _ in result), "don't compile")
    elif a.search:
        cost, text = f.evolve(move_or_test, a.search, seed=a.seed, jobs=a.jobs)
        print(text)
    else:
        f.show()


if __name__ == "__main__":
    main()
