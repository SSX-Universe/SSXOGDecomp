#!/usr/bin/env python3
"""Compiles many source variants of one function outside the build tree and compares each with retail.

    scripts/permute_func.py <unit> <mangled symbol>                 the usual mutations, one at a time
    scripts/permute_func.py <unit> <symbol> --depth 3 --beam 6      keep the best ones and mutate them again
    scripts/permute_func.py <unit> <symbol> --only swap,move        some mutators only (see MUTATORS)
    scripts/permute_func.py <unit> <symbol> --at "inline cFoo::cFoo" change that function instead
    scripts/permute_func.py <unit> <symbol> --file variants.cpp     hand-written alternatives instead

The mutators that have found matches: assert (an invisible assertion, most often at the end of the function or on
`this` or a member just before a call), args (a call's argument, often a comparison or a value computed by another
call, bound to a local first), compound, swap/move (stores), inline and extract (a local against the expression).

A variants file holds the whole C++ of the function's `#ifdef SKIP_ASM` block, with alternatives written as
`@{ first @| second @}` (nesting allowed); every combination is compiled (first 2000).

Variants are scored with objdiff and scripts/match_rules.py, like check_func.py. The unit's .cpp is never
changed unless --apply is given, and then only for a variant that matches. The best variant is written to
rtl_dumps/perm/best.cpp and its difference from the source is printed. A match still has to be confirmed with
scripts/check_func.py, and a mutation that swaps statements or adds an ASSERT still has to be read: it can change
behaviour. Run from the repo root with the venv active, after `python3 configure.py -c -a`.
"""
import argparse, difflib, itertools, json, os, re, shlex, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import match_rules

OBJDIFF = os.path.join(ROOT, "tools", "objdiff", "objdiff-cli")


def compile_command(unit):
    """The unit's compile command from build.ninja, as (compile argv without output, assemble argv)."""
    text = open(os.path.join(ROOT, "build.ninja")).read()
    m = re.search(r"^build obj/current/%s\.o: (\S+) (\S+)[^\n]*\n((?:  [^\n]*\n)*)" % re.escape(unit), text, re.M)
    if not m:
        sys.exit("no obj/current object for %s in build.ninja" % unit)
    rule, src, variables = m.groups()
    cflags = re.search(r"cflags = (.*)", variables)
    cmd = re.search(r"^rule %s\n  command = (.*)$" % rule, text, re.M).group(1)
    cmd = cmd.replace("$cflags", cflags.group(1) if cflags else "")
    parts = [p.strip() for p in cmd.split("&&")]
    comp = shlex.split(parts[0].replace("$in", "IN").replace("-o $out.s", "-o OUT.s"))
    asm = shlex.split(parts[1].replace("$out.s", "OUT.s").replace("$out", "OUT.o"))
    return comp, asm, src


# --- Finding the function ----------------------------------------------------------------------------------------

def find_block(text, symbol):
    """(start, end) of the C++ inside the `#ifdef SKIP_ASM` block that follows the symbol's INCLUDE_ASM line."""
    m = re.search(r'^INCLUDE_ASM\("[^"]*",\s*%s\s*[,)][^\n]*\n' % re.escape(symbol), text, re.M)
    if not m:
        sys.exit("no INCLUDE_ASM line for " + symbol)
    o = re.compile(r"(?:\s|//[^\n]*\n)*#ifdef SKIP_ASM[^\n]*\n").match(text, m.end())
    if not o:
        sys.exit("no #ifdef SKIP_ASM block right after the INCLUDE_ASM of " + symbol)
    depth = 1
    for d in re.finditer(r"^[ \t]*#[ \t]*(if|ifdef|ifndef|endif)\b", text[o.end():], re.M):
        depth += -1 if d.group(1) == "endif" else 1
        if depth == 0:
            return o.end(), o.end() + d.start()
    sys.exit("unterminated SKIP_ASM block")


# --- A very small statement parser -------------------------------------------------------------------------------

def strip_comments(s):
    return re.sub(r'//[^\n]*|/\*.*?\*/|("(?:\\.|[^"\\])*")', lambda m: m.group(1) or "", s, flags=re.S)


def skip_ws(s, i):
    while i < len(s) and s[i] in " \t\r\n":
        i += 1
    return i


def match_close(s, i):
    """Index after the bracket that closes the one at s[i]."""
    pairs = {"(": ")", "{": "}", "[": "]"}
    depth, c, o = 0, pairs[s[i]], s[i]
    while i < len(s):
        ch = s[i]
        if ch in "\"'":
            i += 1
            while s[i] != ch:
                i += 2 if s[i] == "\\" else 1
        elif ch == o:
            depth += 1
        elif ch == c:
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    raise ValueError("unbalanced")


class S:
    def __init__(self, kind, head="", bodies=None):
        self.kind, self.head, self.bodies = kind, head, bodies or []


def parse_stmt(s, i):
    i = skip_ws(s, i)
    if s[i] == "#":
        j = s.index("\n", i)
        return S("pp", s[i:j]), j
    if s[i] == "{":
        j = match_close(s, i)
        return S("block", "", [parse_list(s[i + 1:j - 1])]), j
    m = re.compile(r"(if|for|while|switch)\b").match(s, i)
    if m:
        p = skip_ws(s, m.end())
        q = match_close(s, p)
        head = s[p + 1:q - 1]
        body, j = parse_stmt(s, q)
        st = S(m.group(1), head, [as_list(body)])
        if m.group(1) == "if":
            k = skip_ws(s, j)
            if re.compile(r"else\b").match(s, k):
                other, j = parse_stmt(s, k + 4)
                st.bodies.append(as_list(other))
        return st, j
    if re.compile(r"do\b").match(s, i):
        body, j = parse_stmt(s, i + 2)
        k = s.index("(", j)
        q = match_close(s, k)
        e = s.index(";", q)
        return S("do", s[k + 1:q - 1], [as_list(body)]), e + 1
    m = re.compile(r"(case\b[^;{}]*?(?<!:):(?!:)|default\s*:|\w+\s*:(?!:))").match(s, i)
    if m:
        return S("label", m.group(1)), m.end()
    j = i
    while s[j] != ";":
        if s[j] in "([{":
            j = match_close(s, j)
            continue
        if s[j] in "\"'":
            c = s[j]
            j += 1
            while s[j] != c:
                j += 2 if s[j] == "\\" else 1
        j += 1
    return S("simple", " ".join(s[i:j].split()) + ";"), j + 1


def parse_list(s):
    out, i = [], 0
    while skip_ws(s, i) < len(s):
        st, i = parse_stmt(s, i)
        out.append(st)
    return out


def as_list(st):
    return st.bodies[0] if st.kind == "block" else [st]


def render(lst, ind=1):
    out = []
    p = "    " * ind
    for st in lst:
        if st.kind in ("simple", "label", "pp"):
            out.append(p + st.head)
        elif st.kind == "block":
            out += [p + "{", render(st.bodies[0], ind + 1), p + "}"]
        elif st.kind == "do":
            out += [p + "do {", render(st.bodies[0], ind + 1), p + "} while (%s);" % st.head]
        else:
            out += [p + "%s (%s) {" % (st.kind, st.head), render(st.bodies[0], ind + 1)]
            if len(st.bodies) > 1:
                out += [p + "} else {", render(st.bodies[1], ind + 1)]
            out.append(p + "}")
    return "\n".join(x for x in out if x)


class Func:
    """The last function body of the SKIP_ASM block, parsed; what is before and after it is kept as text."""

    def __init__(self, block):
        clean = strip_comments(block)
        i, last = 0, None
        while True:
            j = clean.find("{", i)
            if j < 0:
                break
            k = match_close(clean, j)
            head = clean[i:j]
            if not re.search(r"\b(class|struct|union|namespace|enum)\b[^()]*$|extern\s+\"C\"\s*$|=\s*$", head):
                if "(" in head:
                    last = (j, k)
            i = k
        if not last:
            sys.exit("no function body found in the block")
        j, k = last
        self.prefix, self.suffix = clean[:j + 1], clean[k - 1:]
        self.body = parse_list(clean[j + 1:k - 1])
        sig = clean[:j]
        sig = sig[max(sig.rfind("}"), sig.rfind(";")) + 1:]
        self.sig = sig

    def text(self, body):
        return self.prefix + "\n" + render(body) + "\n" + self.suffix


def lists(lst, path=()):
    """Every statement list in the tree, as a path."""
    yield path
    for i, st in enumerate(lst):
        for b, sub in enumerate(st.bodies):
            yield from lists(sub, path + ((i, b),))


def get(body, path):
    for i, b in path:
        body = body[i].bodies[b]
    return body


def edit(body, path, fn):
    """A copy of body with fn applied to the list at path."""
    if not path:
        return fn(list(body))
    (i, b), rest = path[0], path[1:]
    st = body[i]
    bodies = list(st.bodies)
    bodies[b] = edit(bodies[b], rest, fn)
    out = list(body)
    out[i] = S(st.kind, st.head, bodies)
    return out


# --- Mutators ----------------------------------------------------------------------------------------------------

def movable(st):
    return st.kind not in ("label", "pp") and not re.match(r"(return|break|continue|goto)\b", st.head)


def mut_swap(f, body):
    for p in lists(body):
        L = get(body, p)
        for i in range(len(L) - 1):
            if movable(L[i]) and movable(L[i + 1]):
                def fn(x, i=i):
                    x[i], x[i + 1] = x[i + 1], x[i]
                    return x
                yield "swap %s/%d %s <> %s" % (p, i, L[i].head[:40], L[i + 1].head[:40]), edit(body, p, fn)


def mut_move(f, body):
    for p in lists(body):
        L = get(body, p)
        for i in range(len(L)):
            for j in range(len(L)):
                if 2 <= abs(i - j) <= 6 and all(movable(L[k]) for k in range(min(i, j), max(i, j) + 1)):
                    def fn(x, i=i, j=j):
                        x.insert(j, x.pop(i))
                        return x
                    yield "move %s %d->%d %s" % (p, i, j, L[i].head[:50]), edit(body, p, fn)


DECL = re.compile(r"^(?:const\s+)?([A-Za-z_][\w:]*(?:<[^;=]*>)?(?:\s*[*&]+\s*|\s+)(?:const\s+)?)([A-Za-z_]\w*)\s*=\s*(.*);$")


def all_stmts(body):
    for p in lists(body):
        for i, st in enumerate(get(body, p)):
            yield p, i, st


def pointer_names(f, body):
    names = []
    params = f.sig[f.sig.find("(") + 1:f.sig.rfind(")")]
    for prm in params.split(","):
        m = re.search(r"\*\s*(?:const\s+)?([A-Za-z_]\w*)\s*$", prm)
        if m:
            names.append(m.group(1))
        m = re.search(r"&\s*([A-Za-z_]\w*)\s*$", prm)
        if m:
            names.append("&" + m.group(1))
        m = re.search(r"\b(?:int|float|s32|u32|short)\s+([A-Za-z_]\w*)\s*$", prm)
        if m:
            names.append(m.group(1) + " >= 0")
            names.append(m.group(1))
    for _, _, st in all_stmts(body):
        m = DECL.match(st.head) if st.kind == "simple" else None
        if m and "*" in m.group(1):
            names.append(m.group(2))
        for x in re.findall(r"\b([A-Za-z_]\w*(?:(?:->|\.)\w+)*)->", st.head):
            names.append(x)
    if "::" in f.sig:
        names.insert(0, "this")
    seen = []
    for n in names:
        if n not in seen:
            seen.append(n)
    return seen[:20]


def mut_assert(f, body):
    names = pointer_names(f, body)
    for p in lists(body):
        L = get(body, p)
        if any(st.kind == "label" for st in L):
            continue
        for i in ([len(L)] + list(range(len(L)))):
            declared_later = set()
            for st in L[i:]:
                m = DECL.match(st.head) if st.kind == "simple" else None
                if m:
                    declared_later.add(m.group(2))
            for n in names:
                if re.match(r"&?(\w+)", n).group(1) in declared_later:
                    continue
                new = S("simple", "ASSERT(%s);" % n)

                def fn(x, i=i, new=new):
                    x.insert(i, new)
                    return x
                yield "ASSERT(%s) at %s/%d" % (n, p, i), edit(body, p, fn)


def sub_word(lst, name, repl):
    pat = re.compile(r"(?<![\w.>])%s\b" % re.escape(name))
    return [S(st.kind, pat.sub(lambda m: repl, st.head), [sub_word(b, name, repl) for b in st.bodies]) for st in lst]


def mut_inline(f, body):
    """Removes a local and writes its expression at each use."""
    for p, i, st in all_stmts(body):
        m = DECL.match(st.head) if st.kind == "simple" else None
        if not m:
            continue
        type_, name, expr = m.groups()
        rest = get(body, p)[i + 1:]
        if re.search(r"(?<![\w.>])%s\s*(=[^=]|\+=|-=|\+\+|--)|(\+\+|--)\s*%s\b" % (name, name), render(rest)):
            continue
        repl = expr if re.match(r"^[\w.>\-\[\]]+$|^[\w:]+\([^()]*\)$", expr) else "(%s)" % expr

        def fn(x, i=i, name=name, repl=repl):
            return x[:i] + sub_word(x[i + 1:], name, repl)
        yield "inline local %s" % name, edit(body, p, fn)


CHAIN = re.compile(r"(?<![\w.>])[A-Za-z_]\w*(?:(?:->|\.)[A-Za-z_]\w*(?:\(\))?)+(?![\w(])|\bD_[0-9A-F]{8}\b|\b\w+(?:::\w+)?\(\)")


def mut_extract(f, body):
    """Puts a repeated (or any) member chain or call in a local."""
    for p in lists(body):
        L = get(body, p)
        if any(st.kind == "label" for st in L):
            continue
        found = {}
        for i, st in enumerate(L):
            for c in CHAIN.findall(render([st])):
                found.setdefault(c, []).append(i)
        for c, at in found.items():
            if re.search(r"(?<![\w.>])%s\s*(=[^=]|\+=|-=)" % re.escape(c), render(L)):
                continue
            for kind in ("__typeof__(%s) tmp = %s;", "__typeof__(%s)& tmp = %s;"):
                if "&" in kind and "(" in c:
                    continue
                for where in {at[0], 0}:
                    def fn(x, c=c, where=where, kind=kind):
                        pat = re.compile(r"(?<![\w.>])%s(?![\w(])" % re.escape(c))

                        def go(lst):
                            return [S(s.kind, pat.sub("tmp", s.head), [go(b) for b in s.bodies]) for s in lst]
                        return x[:where] + [S("simple", kind % (c, c))] + go(x[where:])
                    yield "local for %s at %s/%d%s" % (c, p, where, " (ref)" if "&" in kind else ""), edit(body, p, fn)


def negate(c):
    c = c.strip()
    if c.startswith("!(") and match_close(c, 1) == len(c):
        return c[2:-1]
    if re.match(r"^![\w.>\-]+(\(\))?$", c):
        return c[1:]
    m = re.match(r"^([\w.>\-()]+) (==|!=) ([\w.>\-]+)$", c)
    if m:
        return "%s %s %s" % (m.group(1), "!=" if m.group(2) == "==" else "==", m.group(3))
    return "!(%s)" % c


def mut_if(f, body):
    for p, i, st in all_stmts(body):
        if st.kind != "if":
            continue

        def put(x, new, i=i):
            x[i:i + 1] = new
            return x
        if len(st.bodies) == 2:
            yield "swap arms of if (%s)" % st.head[:40], edit(body, p, lambda x: put(x, [S("if", negate(st.head), [st.bodies[1], st.bodies[0]])]))
            if st.bodies[0] and re.match(r"(return|continue|break)\b", st.bodies[0][-1].head):
                yield "drop else of if (%s)" % st.head[:40], edit(body, p, lambda x: put(x, [S("if", st.head, [st.bodies[0]])] + st.bodies[1]))
        if len(st.bodies) == 1 and "&&" in st.head and "||" not in st.head:
            parts = re.split(r" && ", st.head)
            for k in range(1, len(parts)):
                a, b = " && ".join(parts[:k]), " && ".join(parts[k:])
                if a.count("(") == a.count(")"):
                    yield "split && of if (%s)" % st.head[:40], edit(body, p, lambda x, a=a, b=b: put(x, [S("if", a, [[S("if", b, [st.bodies[0]])]])]))
        if len(st.bodies) == 2 and all(len(b) == 1 and b[0].kind == "simple" for b in st.bodies):
            a, b = (re.match(r"^([\w.>\-\[\]]+) = (.*);$", x[0].head) for x in st.bodies)
            if a and b and a.group(1) == b.group(1):
                t = "%s = %s ? %s : %s;" % (a.group(1), st.head, a.group(2), b.group(2))
                yield "ternary for if (%s)" % st.head[:40], edit(body, p, lambda x: put(x, [S("simple", t)]))
    for p, i, st in all_stmts(body):
        m = re.match(r"^([\w.>\-\[\]]+) = ([^?]+) \? ([^?:]+) : (.*);$", st.head) if st.kind == "simple" else None
        if m:
            def fn(x, i=i, m=m):
                x[i] = S("if", m.group(2), [[S("simple", "%s = %s;" % (m.group(1), m.group(3)))],
                                             [S("simple", "%s = %s;" % (m.group(1), m.group(4)))]])
                return x
            yield "if for ternary %s" % st.head[:40], edit(body, p, fn)


def mut_loop(f, body):
    for p, i, st in all_stmts(body):
        if st.kind == "for":
            parts = st.head.split(";")
            if len(parts) != 3:
                continue
            init, cond, step = (x.strip() for x in parts)

            def variant(new, p=p, i=i):
                def fn(x):
                    x[i:i + 1] = new
                    return x
                return edit(body, p, fn)
            stepst = [S("simple", step + ";")] if step else []
            initst = [S("simple", init + ";")] if init else []
            if not any(s.head == "continue;" for _, _, s in all_stmts(st.bodies[0])):
                yield "for->while %s" % st.head[:40], variant(initst + [S("while", cond or "1", [st.bodies[0] + stepst])])
                yield "for->do %s" % st.head[:40], variant(initst + [S("if", cond or "1", [[S("do", cond or "1", [st.bodies[0] + stepst])]])])
            for old, new in (("++", None), ("<", "!=")):
                if old == "++" and re.match(r"^\w+\+\+$", step):
                    yield "++i %s" % st.head[:40], variant([S("for", "%s; %s; ++%s" % (init, cond, step[:-2]), st.bodies)])
                if old == "<" and re.search(r" < ", cond):
                    yield "!= %s" % st.head[:40], variant([S("for", "%s; %s; %s" % (init, cond.replace(" < ", " != "), step), st.bodies)])
            m = re.match(r"int (\w+) = 0; \1 < ([\w.>\-()]+); (\1\+\+|\+\+\1)$", st.head)
            if m and not re.search(r"\b%s\b" % m.group(1), render(st.bodies[0])):
                n = m.group(2)
                yield "count down %s" % st.head[:40], variant([S("for", "int %s = %s - 1; %s >= 0; %s--" % (m.group(1), n, m.group(1), m.group(1)), st.bodies)])


def mut_expr(f, body):
    """Operand order of commutative float/int operations and compares, split declarations."""
    pats = [(r"(?<![\w.>)\]])([\w.>\-\[\]]+) (\*|\+) ([\w.>\-\[\]]+)(?![\w(\[.>]| *[*/])", lambda m: "%s %s %s" % (m.group(3), m.group(2), m.group(1))),
            (r"(?<![\w.>)\]])([\w.>\-\[\]]+) (==|!=) ([\w.>\-\[\]]+)(?![\w(\[.>])", lambda m: "%s %s %s" % (m.group(3), m.group(2), m.group(1)))]
    for p, i, st in all_stmts(body):
        if not st.head:
            continue
        for pat, repl in pats:
            for m in re.finditer(pat, st.head):
                new = st.head[:m.start()] + repl(m) + st.head[m.end():]

                def fn(x, i=i, new=new):
                    x[i] = S(x[i].kind, new, x[i].bodies)
                    return x
                yield "commute %s -> %s" % (m.group(0), repl(m)), edit(body, p, fn)
        m = DECL.match(st.head) if st.kind == "simple" else None
        if m and "&" not in m.group(1) and not st.head.startswith("const"):
            def fn(x, i=i, m=m):
                x[i:i + 1] = [S("simple", "%s%s;" % (m.group(1), m.group(2))), S("simple", "%s = %s;" % (m.group(2), m.group(3)))]
                return x
            yield "split decl %s" % m.group(2), edit(body, p, fn)

            def fn2(x, i=i, m=m):
                x.pop(i)
                x.insert(0, S("simple", "%s%s;" % (m.group(1), m.group(2))))
                x.insert(i + 1, S("simple", "%s = %s;" % (m.group(2), m.group(3))))
                return x
            yield "declare %s first" % m.group(2), edit(body, p, fn2)


def calls_in(text):
    """(start, end, [(a, b) argument spans]) of every call in a statement."""
    for m in re.finditer(r"(?<![\w])([A-Za-z_][\w:]*)\(", text):
        if m.group(1) in ("if", "while", "for", "switch", "sizeof", "static_cast", "reinterpret_cast", "return"):
            continue
        o = m.end() - 1
        try:
            end = match_close(text, o)
        except (ValueError, IndexError):
            continue
        spans, i, a = [], o + 1, o + 1
        while i < end - 1:
            if text[i] in "([{":
                i = match_close(text, i)
                continue
            if text[i] == ",":
                spans.append((a, i))
                a = i + 1
            i += 1
        spans.append((a, end - 1))
        yield m.start(), end, spans


def mut_args(f, body):
    """A call's argument in a local bound just before the statement: changes what is computed before what (an address
    or a comparison computed before a nested call is otherwise held in a saved register)."""
    for p, i, st in all_stmts(body):
        if st.kind not in ("simple", "if") or not st.head:
            continue
        if any(s.kind == "label" for s in get(body, p)) and DECL.match(st.head):
            continue
        for _, _, spans in calls_in(st.head):
            for a, b in spans:
                arg = st.head[a:b].strip()
                if re.match(r"^&?[\w.>\-]*$", arg):
                    continue
                new = st.head[:a] + (" tmp" if st.head[a] == " " else "tmp") + st.head[b:]

                def fn(x, i=i, new=new, arg=arg):
                    x[i:i + 1] = [S("simple", "__typeof__(%s) tmp = %s;" % (arg, arg)), S(x[i].kind, new, x[i].bodies)]
                    if any(s.kind == "label" for s in x):
                        x[i:i + 2] = [S("block", "", [x[i:i + 2]])]
                    return x
                yield "local for argument %s" % arg[:50], edit(body, p, fn)


def mut_cond(f, body):
    """A test's value in a bool local first: `if (x == 1)` as `bool tmp = x == 1; if (tmp)`."""
    for p, i, st in all_stmts(body):
        if st.kind != "if" or st.head == "tmp" or any(s.kind == "label" for s in get(body, p)):
            continue
        m = re.match(r"^([\w.>\-\[\]()]+) (==|!=|<|>|<=|>=) ([\w.>\-]+)$", st.head)
        if not m:
            continue

        def fn(x, i=i):
            x[i:i + 1] = [S("simple", "bool tmp = %s;" % x[i].head), S("if", "tmp", x[i].bodies)]
            return x
        yield "bool local for if (%s)" % st.head[:40], edit(body, p, fn)


def mut_compound(f, body):
    """`x = (x + a) * k;` as two compound assignments, `x = x + a;` as one, and back; a ternary argument as two
    calls in an if."""
    for p, i, st in all_stmts(body):
        if st.kind != "simple":
            continue

        def put(new, i=i, p=p):
            def fn(x):
                x[i:i + 1] = [S("simple", t) for t in new]
                return x
            return edit(body, p, fn)
        m = re.match(r"^([\w.>\-\[\]]+) = \((.*)\) ([*/+\-]) ([\w.]+);$", st.head)
        if m:
            v, inner, op, k = m.groups()
            for pat in (r"^%s ([+\-*/]) (.*)$" % re.escape(v), r"^(.*) ([+*]) %s$" % re.escape(v)):
                q = re.match(pat, inner)
                if q:
                    o, rest = (q.group(1), q.group(2)) if pat.startswith("^" + re.escape(v)) else (q.group(2), q.group(1))
                    yield "split compound %s" % v, put(["%s %s= %s;" % (v, o, rest), "%s %s= %s;" % (v, op, k)])
                    yield "split compound, assign %s" % v, put(["%s %s= %s;" % (v, o, rest), "%s = %s %s %s;" % (v, v, op, k)])
        m = re.match(r"^([\w.>\-\[\]]+) ([+\-*/])= (.*);$", st.head)
        if m:
            yield "expand %s=" % m.group(2), put(["%s = %s %s (%s);" % (m.group(1), m.group(1), m.group(2), m.group(3))])
        m = re.match(r"^([\w.>\-\[\]]+) = \1 ([+\-*/]) (.*);$", st.head)
        if m:
            yield "compound %s" % m.group(1), put(["%s %s= %s;" % m.groups()])
        m = re.match(r"^(.*)\(([^?()]*(?:\([^()]*\))?[^?()]*) \? ([^:?()]+) : ([^:?()]+)\);$", st.head)
        if m and "=" not in m.group(1):
            def fn(x, i=i, m=m):
                x[i] = S("if", m.group(2), [[S("simple", "%s(%s);" % (m.group(1), m.group(3)))],
                                             [S("simple", "%s(%s);" % (m.group(1), m.group(4)))]])
                return x
            yield "if for ternary argument %s" % st.head[:40], edit(body, p, fn)


MUTATORS = {"cond": mut_cond, "args": mut_args, "compound": mut_compound, "swap": mut_swap, "move": mut_move, "assert": mut_assert, "inline": mut_inline,
            "extract": mut_extract, "if": mut_if, "loop": mut_loop, "expr": mut_expr}


def expand(text):
    """All combinations of the @{ a @| b @} alternatives."""
    i = text.find("@{")
    if i < 0:
        yield "", text
        return
    depth, j, cuts = 0, i, [i + 2]
    while True:
        m = re.compile(r"@\{|@\||@\}").search(text, j)
        if not m:
            sys.exit("unbalanced @{ @}")
        j = m.end()
        if m.group() == "@{":
            depth += 1
        elif m.group() == "@}":
            depth -= 1
            if depth == 0:
                cuts.append(m.start())
                break
        elif depth == 1:
            cuts += [m.start(), m.end()]
    for n in range(len(cuts) // 2):
        alt = text[cuts[2 * n]:cuts[2 * n + 1]]
        for name, out in expand(text[:i] + alt + text[j:]):
            yield "%d%s" % (n, name), out


# --- Compiling and scoring ---------------------------------------------------------------------------------------

class Tester:
    def __init__(self, unit, symbol, jobs, at=None):
        self.unit, self.symbol, self.jobs = unit, symbol, jobs
        self.comp, self.asm, self.src = compile_command(unit)
        self.text = open(os.path.join(ROOT, self.src)).read()
        if at:
            m = re.search(r"^[^\n]*(?:%s)" % at, self.text, re.M)
            if not m:
                sys.exit("nothing matches --at " + at)
            self.a, self.b = m.start(), self.text.index("\n}\n", m.start()) + 3
        else:
            self.a, self.b = find_block(self.text, symbol)
        self.block = self.text[self.a:self.b]
        self.dir = os.path.join(ROOT, "rtl_dumps", "perm", "%d" % os.getpid())
        os.makedirs(self.dir, exist_ok=True)
        self.target = os.path.join(ROOT, "obj", "target", unit + ".o")
        subprocess.run(["ninja", os.path.relpath(self.target, ROOT)], cwd=ROOT, capture_output=True)
        if not os.path.exists(self.target):
            sys.exit("missing %s: run configure.py -c -a" % self.target)

    def prune(self):
        """Drops the other functions' C++ from the source that is compiled, when the score stays the same."""
        def drop(m):
            if re.search(r"^(inline|static|class|struct|typedef|template|enum|union|extern|namespace|const)\b|"
                         r"^[ \t]*#[ \t]*(define|include)|^[ \t]+static inline\b", m.group(1), re.M):
                return m.group(0)
            return ""
        pat = re.compile(r"^#ifdef SKIP_ASM[^\n]*\n((?:(?!^[ \t]*#[ \t]*(?:if|endif|else|elif)).*\n)*?)^#endif[^\n]*\n", re.M)
        full = self.text, self.a, self.b
        before, after = self.text[:self.a], self.text[self.b:]
        before, after = pat.sub(drop, before), pat.sub(drop, after)
        want = self.test(10 ** 6, self.block)
        self.text, self.a, self.b = before + self.block + after, len(before), len(before) + len(self.block)
        got = self.test(10 ** 6, self.block)
        if got != want:
            self.text, self.a, self.b = full

    deadline = None

    def test(self, n, block):
        """(matched, percent) of the function with the unit's block replaced, or None if it doesn't compile."""
        stem = os.path.join(self.dir, "v%d" % n)
        source = self.text[:self.a] + block + "\n" + self.text[self.b:]
        if "ASSERT(" in block and '"bxassert.h"' not in source:
            source = '#include "bxassert.h"\n' + source
        open(stem + os.path.splitext(self.src)[1], "w").write(source)
        comp = [c.replace("IN", stem + os.path.splitext(self.src)[1]) if c == "IN" else c.replace("OUT.s", stem + ".s") for c in self.comp]
        comp.insert(1, "-I" + os.path.dirname(os.path.join(ROOT, self.src)))
        asm = [c.replace("OUT.s", stem + ".s").replace("OUT.o", stem + ".o") for c in self.asm]
        try:
            r = subprocess.run(comp, capture_output=True, text=True, cwd=ROOT, timeout=60)
            if r.returncode:
                return None
            if subprocess.run(asm, capture_output=True, cwd=ROOT).returncode:
                return None
            r = subprocess.run([OBJDIFF, "diff", "-1", self.target, "-2", stem + ".o", "--format", "json", "-o", "-",
                                self.symbol], capture_output=True, text=True, cwd=ROOT)
            if r.returncode or not r.stdout.startswith("{"):
                return None
            data = json.loads(r.stdout)
            left = next(s for s in data["left"]["symbols"] if s["name"] == self.symbol)
            right = next((s for s in data["right"]["symbols"] if s["name"] == self.symbol), None)
            if right is None:
                return None
            matched, pct, _ = match_rules.compare(left, right, match_rules.local_statics(stem + ".o"))
            if matched:
                return True, 100.0
            rows = match_rules.rows(left), match_rules.rows(right)
            differing = sum(1 for x in rows[0] if x[1]) + sum(1 for x in rows[1] if x[1])
            # the percentage first; fewer differing rows breaks ties
            return False, pct - differing * 1e-4
        finally:
            for ext in (os.path.splitext(self.src)[1], ".s", ".o"):
                if os.path.exists(stem + ext):
                    os.unlink(stem + ext)

    def run(self, variants):
        """variants: list of (name, block). Returns [(score, matched, name, block)] best first."""
        with ThreadPoolExecutor(self.jobs) as ex:
            late = lambda: self.deadline and time.time() > self.deadline
            res = list(ex.map(lambda a: None if late() else self.test(a[0], a[1][1]), enumerate(variants)))
        out = [(r[1], r[0], n, b) for r, (n, b) in zip(res, variants) if r]
        out.sort(key=lambda x: (not x[1], -x[0]))
        return out, len(variants) - len(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("unit")
    ap.add_argument("symbol")
    ap.add_argument("--file", help="hand-written variants (@{ a @| b @})")
    ap.add_argument("--at", help="permute the function that starts on the line matching this regex (an inline "
                                 "function the symbol is compiled from) instead of the symbol's SKIP_ASM block")
    ap.add_argument("--time", type=int, help="stop starting new variants after this many seconds and report the best "
                                             "so far (large units compile slowly)")
    ap.add_argument("--only", help="comma-separated mutators: " + ",".join(MUTATORS))
    ap.add_argument("--depth", type=int, default=1)
    ap.add_argument("--beam", type=int, default=4)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--max", type=int, default=1500, help="variants per round")
    ap.add_argument("--apply", action="store_true", help="write the best variant into the source if it matches")
    ap.add_argument("--show", type=int, default=6)
    ap.add_argument("--out", help="where to write the best variant (default rtl_dumps/perm/best.cpp)")
    args = ap.parse_args()
    os.chdir(ROOT)
    t = Tester(args.unit, args.symbol, args.jobs, args.at)

    if args.time:
        t.deadline = time.time() + args.time
    original = t.text, t.a, t.b
    t.prune()
    if args.file:
        variants = [("alt " + n, b) for n, b in itertools.islice(expand(open(args.file).read()), 2000)]
    base = t.test(10 ** 6, t.block)
    if not base:
        sys.exit("the source as it is does not compile or does not define " + args.symbol)
    print("as written: %s" % ("MATCH" if base[0] else "%.2f" % base[1]))
    best = (base[1], base[0], "as written", t.block)

    if args.file:
        res, bad = t.run(variants)
        print("%d variants, %d did not compile" % (len(variants), bad))
        for score, m, name, _ in res[:args.show]:
            print("  %s  %s" % ("MATCH " if m else "%6.2f" % score, name))
        if res and (res[0][1] or res[0][0] > best[0]):
            best = res[0]
    else:
        f = Func(t.block)
        muts = [MUTATORS[m] for m in (args.only.split(",") if args.only else MUTATORS)]
        norm = t.test(10 ** 6 + 1, f.text(f.body))
        if not norm:
            sys.exit("the re-printed function does not compile (the parser does not handle this source)")
        print("re-printed: %s" % ("MATCH" if norm[0] else "%.2f" % norm[1]))
        frontier = [((), f.body)]
        seen = {render(f.body)}
        for depth in range(args.depth):
            if best[1]:
                break
            variants, bodies = [], []
            for names, body in frontier:
                for m in muts:
                    for name, new in m(f, body):
                        r = render(new)
                        if r not in seen:
                            seen.add(r)
                            variants.append((" + ".join(names + (name,)), f.text(new)))
                            bodies.append((names + (name,), new))
            if len(variants) > args.max:
                print("  (%d variants, only the first %d)" % (len(variants), args.max))
                variants = variants[:args.max]
            if not variants:
                break
            by_text = {v[1]: bodies[i] for i, v in enumerate(variants)}
            res, bad = t.run(variants)
            print("round %d: %d variants, %d did not compile" % (depth + 1, len(variants), bad))
            for score, m, name, _ in res[:args.show]:
                print("  %s  %s" % ("MATCH " if m else "%6.2f" % score, name))
            if res and (res[0][1] or res[0][0] > best[0]):
                best = res[0]
            frontier = [by_text[r[3]] for r in res[:args.beam]]

    out = args.out or os.path.join(ROOT, "rtl_dumps", "perm", "best.cpp")
    open(out, "w").write(best[3])
    print("best: %s  %s -> %s" % ("MATCH" if best[1] else "%.2f" % best[0], best[2], out))
    if best[3] != t.block:
        a = render(Func(t.block).body).split("\n")
        b = render(Func(best[3]).body).split("\n")
        print("\n".join(list(difflib.unified_diff(a, b, lineterm="", n=1))[2:60]))
        if best[1] and args.apply:
            t.text, t.a, t.b = original
            new = t.text[:t.a] + best[3].rstrip("\n") + "\n" + t.text[t.b:]
            if "ASSERT(" in best[3] and '"bxassert.h"' not in new:
                print("note: add #include \"bxassert.h\"")
            open(os.path.join(ROOT, t.src), "w").write(new)
            print("applied to %s (the block's comments were dropped: restore them)" % t.src)
    try:
        os.rmdir(t.dir)
    except OSError:
        pass


if __name__ == "__main__":
    main()
