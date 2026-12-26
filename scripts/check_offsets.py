"""Checks the member offsets written in the headers and sources (`/* 0x1C */ int Foo;`) against the compiler's.

    python3 scripts/check_offsets.py [src/unit.cpp ...]     without arguments: every source file

Each file is preprocessed with its comments, every commented member is found with the struct it stands in, and the game's
compiler gives the offset of each. Prints the comments that are wrong and exits with 1 if there are any.

What it can't check: members that the compiler can't name from outside their unit's scope (types inside a class, anonymous
unions), bit fields, and lines that hold more than one member. The first two are listed as "not checked".
Two structs' comments give the offset in the whole object on purpose, not in the struct: WHOLE_OBJECT has the distance.
"""
import os
import re
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CC = "tools/cc/ee-991111/bin/ee-gcc"
FLAGS = ["-Iinclude", "-Isrc", "-Btools/cc/ee-991111-patched/", "-O2", "-DVERSION_US", "-fno-exceptions", "-fno-rtti",
         "-fno-access-control", "-DSKIP_ASM"]
WHOLE_OBJECT = {"cBoarderState": 0x10, "cSequenceRecord": 0x1D4}
MEMBER = re.compile(r"^\s*/\* (0x[0-9A-Fa-f]+) \*/\s*([^/;(:]*?[\s*&])(\w+)((?:\[[^\]]*\])*)\s*;")
TYPE = re.compile(r"\s*(?:typedef )?(?:struct|class|union)\s+(\w+)\s*(?::[^;{]*)?\{?[^;]*$")


def sources():
    found = []
    for folder, _, names in os.walk("src"):
        found += [os.path.join(folder, n) for n in names if n.endswith(".cpp")]
    return sorted(found)


def commented_members(text):
    """(struct, member, commented offset, file, line) of a preprocessed file."""
    name, line, depth, pending, stack, out = "", 0, 0, None, [], []
    for raw in text.split("\n"):
        m = re.match(r'# (\d+) "([^"]*)"', raw)
        if m:
            line, name = int(m[1]) - 1, m[2]
            continue
        line += 1
        code = re.sub(r"//.*", "", re.sub(r"/\*.*?\*/", "", raw))
        m = TYPE.match(code)
        if m and "(" not in code:
            pending = m[1]
        m = MEMBER.match(raw)
        if m and stack and stack[-1] and "{" not in raw:
            out.append((stack[-1], m[3], int(m[1], 16), name, line))
        for ch in re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', "", code):
            if ch == "{":
                stack.append(pending)
                pending = None
            elif ch == "}":
                if stack:
                    stack.pop()
            elif ch == ";":
                pending = None
    return out


def compiled_offsets(text, members, tmp):
    """({member: offset}, [members the compiler can't name]) by an array of offsets put behind the file's text."""
    left, failed = list(members), []
    for _ in range(8):
        if not left:
            break
        table = "\n".join("(int)&(((%s*)4096)->%s)-4096," % (m[0], m[1]) for m in left)
        source, result = os.path.join(tmp, "a.ii"), os.path.join(tmp, "a.s")
        with open(source, "w", encoding="latin1") as f:
            f.write(text + '\n# 1 "CHK"\nextern "C" const int zzchk[] = {\n' + table + "\n0};\n")
        r = subprocess.run([CC, "-xc++", "-S"] + FLAGS + [source, "-o", result], capture_output=True)
        if r.returncode == 0:
            asm = open(result, encoding="latin1").read()
            values = re.findall(r"\.word\s+(-?\w+)", asm[asm.index("zzchk:"):])[:len(left)]
            return dict(zip(left, (int(v, 0) for v in values))), failed
        wrong = {int(x) - 2 for x in re.findall(r"^CHK:(\d+):", r.stderr.decode("latin1"), re.M)}
        if not wrong:
            return None, r.stderr.decode("latin1").split("\n")[0]
        failed += [m for i, m in enumerate(left) if i in wrong]
        left = [m for i, m in enumerate(left) if i not in wrong]
    return {}, failed


def main():
    os.chdir(ROOT)
    checked, bad, skipped, broken = set(), [], set(), []
    key = lambda m: (m[0], m[1], m[3])
    with tempfile.TemporaryDirectory() as tmp:
        for unit in sys.argv[1:] or sources():
            r = subprocess.run([CC, "-xc++", "-E", "-C"] + FLAGS + [unit], capture_output=True)
            text = re.sub(r"(?m)^#pragma (implementation|interface).*$", "", r.stdout.decode("latin1"))
            new = [m for m in commented_members(text) if key(m) not in checked]
            offsets, failed = compiled_offsets(text, new, tmp) if new else ({}, [])
            if offsets is None:
                broken.append((unit, failed))
                continue
            for m, value in offsets.items():
                checked.add(key(m))
                if value + WHOLE_OBJECT.get(m[0], 0) != m[2]:
                    bad.append((m, value))
            skipped.update(key(m) for m in failed)
    for (struct, member, said, name, line), value in bad:
        print("%s:%d: %s::%s says 0x%X, is 0x%X" % (name, line, struct, member, said, value))
    for unit, why in broken:
        print("not checked: %s does not compile alone: %s" % (unit, why))
    left = {}
    for struct, member, name in skipped - checked:
        left.setdefault((name, struct), []).append(member)
    for (name, struct), names in sorted(left.items()):
        print("not checked: %s: %s (%d members)" % (name, struct, len(names)))
    print("%d offsets checked, %d wrong" % (len(checked), len(bad)))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
