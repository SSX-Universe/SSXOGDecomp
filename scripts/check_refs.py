#!/usr/bin/env python3
"""List the symbols our compiled C++ refers to where retail refers to another one, in functions whose relocations line up.

    python3 scripts/check_refs.py [--all]      after a build (reads obj/target and obj/current; a few seconds)

matching_report.py forgives a different name for unnamed data, so C++ that reads the wrong table can still count as a
match: that is what this finds. Unnamed data (D_...) is left out unless ours is a vtable, which gives the vtable's
name; --all lists it too. An address inside a named object shows up as well, and is fine if the offset agrees.
"""
import subprocess,re,glob,os,collections,shutil,sys
from concurrent.futures import ThreadPoolExecutor
OD=next(p for p in ('mips-ps2-decompals-objdump','mipsel-linux-gnu-objdump','mips-linux-gnu-objdump') if shutil.which(p))
def relocs(p):
    t=subprocess.run([OD,'-dr',p],capture_output=True,text=True,errors='replace').stdout
    d={};cur=None
    for l in t.split('\n'):
        m=re.match(r'[0-9a-f]+ <(.+)>:$',l)
        if m: cur=d.setdefault(m[1],[]); base=int(l.split()[0],16); continue
        m=re.match(r'\s+([0-9a-f]+): (R_\w+)\s+(\S+)',l)
        if m and cur is not None: cur.append((int(m[1],16)-base,m[2],m[3]))
    return d
def one(t):
    c=t.replace('obj/target','obj/current')
    if not os.path.exists(c): return []
    a,b=relocs(t),relocs(c); out=[]
    for f in a:
        if f in b and [(x[0],x[1]) for x in a[f]]==[(x[0],x[1]) for x in b[f]]:
            out+=[(x[2],y[2],f) for x,y in zip(a[f],b[f]) if x[2]!=y[2]]
    return out
D=collections.defaultdict(set)
with ThreadPoolExecutor(4) as ex:
    for r in ex.map(one,glob.glob('obj/target/**/*.o',recursive=True)):
        for x,y,f in r: D[x,y].add(f)
for (x,y),f in sorted(D.items()):
    if y.startswith(('.rodata','.data','.sdata','.bss','.sbss','.lit','.text')): continue
    if x.startswith('D_') and not y.startswith('_vt$') and '--all' not in sys.argv: continue
    print(x,'| ours',y,'|',len(f),sorted(f)[:2])
