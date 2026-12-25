#!/usr/bin/env python3
"""Stubs whose C++ already exists under a mangled name (func_XXXXXXXX against func_XXXXXXXX__...): renames them in
config/symbol_addrs.txt and in the INCLUDE_ASM line, so that the report judges them. Reads MATCHING.md and obj/, so run
scripts/matching_report.py first; afterwards scripts/sort_symbols.py, configure and a clean build. Run from the repo
root with the venv active. A function that several classes define is only listed."""
import json,re,subprocess,sys,os
rows=[re.match(r'\| `([^`]+)` \| `(.+?)` \| \d+ \| stub \|$',l) for l in open('MATCHING.md')]
stubs={}
for m in rows:
    if m: stubs.setdefault(m[1],set()).add(m[2])
units={u['name']:u for u in json.load(open('objdiff.json'))['units']}
found=[]
for u,names in stubs.items():
    p=units[u].get('base_path')
    if not p or not os.path.exists(p): continue
    syms=[l.split()[-1] for l in subprocess.run(['mips-linux-gnu-nm',p],capture_output=True,text=True).stdout.splitlines() if ' T ' in l or ' W ' in l]
    for n in names:
        m=re.match(r'(?:func_)([0-9A-F]{8})',n)
        if not m: continue
        c=[s for s in syms if s.startswith('func_'+m[1]) and s!=n]
        if len(c)==1: found.append((m[1],n,c[0],u))
        elif c: print('several',n,c)
sy=open('config/symbol_addrs.txt').read()
for a,old,new,u in sorted(found):
    if re.search(rf'(?m)^{re.escape(new)} = ',sy): continue   # named already; MATCHING.md is older
    print(u,old,'->',new)
    line=f'{new} = 0x{a}; //type:func\n'
    sy,k=re.subn(rf'(?m)^{re.escape(old)} = 0x{a};.*\n',lambda m:line,sy)
    if not k: sy+=line
    f=f'src/{u}.cpp'
    if not os.path.exists(f): f=f'src/{u}.c'
    s=open(f).read()
    s,k=re.subn(rf'(INCLUDE_ASM\("[^"]+", ){re.escape(old)}\)',lambda m:m[1]+new+')',s)
    if k!=1: print('  stub lines changed:',k)
    open(f,'w').write(s)
open('config/symbol_addrs.txt','w').write(sy)
