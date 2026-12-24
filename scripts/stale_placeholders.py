#!/usr/bin/env python3
"""List C-linkage placeholder declarations (func_<addr>) of functions whose symbol now has another name.

    python3 scripts/stale_placeholders.py        (from the repo root)

Such a call no longer matches retail's, so its caller drops out of the matches: declare the function properly, as a
member when its class is known. Run it after merging a branch that named functions."""
import glob, re
names = {}
for f in ('config/symbol_addrs.txt', 'config/lib_symbol_addrs.txt'):
    for l in open(f):
        m = re.match(r'(\S+) = 0x([0-9A-Fa-f]+);', l)
        if m: names[int(m.group(2), 16)] = m.group(1)
n = 0
for p in sorted(glob.glob('src/**/*.[ch]*', recursive=True) + glob.glob('include/*.h')):
    s = open(p, errors='replace').read()
    decl = []
    for blk in re.findall(r'extern "C" \{(.*?)\n\}', s, re.S):
        decl += re.findall(r'^[^/\s][^/\n]*?\bfunc_[0-9A-F]{8}\([^\n]*\);', blk, re.M)
    decl += re.findall(r'^extern "C" [^\n{]*?\bfunc_[0-9A-F]{8}\([^\n]*\);', s, re.M)
    for d in decl:
        if ' asm(' in d: continue
        q = re.search(r'\bfunc_([0-9A-F]{8})\(', d)
        a = int(q.group(1), 16)
        name = names.get(a)
        if name and name != 'func_%08X' % a:
            uses = len(re.findall(r'\bfunc_%08X\(' % a, s)) - 1
            if uses > 0:
                n += 1; print(f'{p}: {d.strip()}  => {name}  ({uses} uses)')
print(n, 'stale')
