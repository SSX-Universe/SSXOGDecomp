#!/usr/bin/env python3
"""List functions whose switch tables send the cases somewhere else than retail's.

    python3 scripts/check_jump_tables.py          after a build

objdiff doesn't compare jump tables, so a wrong case label can sit in a function that scores 98%. Targets are compared by
their order in the function: a difference can also mean that the blocks are laid out differently, so read the assembly.
"""
import json,re,glob,struct,subprocess,sys,os
# retail tables
tables={}
for f in glob.glob('asm/**/*.s',recursive=True):
    if '/nonmatchings/' in f: continue
    cur=None
    for l in open(f,errors='replace'):
        m=re.match(r'dlabel (jtbl_\w+)',l)
        if m: cur=m.group(1); tables[cur]=[]; continue
        if cur:
            m=re.search(r'\.word \.L([0-9A-F]{8})',l)
            if m: tables[cur].append(int(m.group(1),16))
            elif l.startswith('enddlabel'): cur=None
# nonmatching .s may carry their own tables
for f in glob.glob('asm/nonmatchings/**/*.s',recursive=True):
    cur=None
    for l in open(f,errors='replace'):
        m=re.match(r'dlabel (jtbl_\w+)',l)
        if m: cur=m.group(1); tables[cur]=[]; continue
        if cur:
            m=re.search(r'\.word \.L([0-9A-F]{8})',l)
            if m: tables[cur].append(int(m.group(1),16))
            elif l.startswith('enddlabel'): cur=None
def pat(t):
    u=sorted(set(t)); return tuple(u.index(x) for x in t)
def elf(p):
    b=open(p,'rb').read()
    shoff=struct.unpack_from('<I',b,32)[0]; n=struct.unpack_from('<H',b,48)[0]; sx=struct.unpack_from('<H',b,50)[0]
    sh=[struct.unpack_from('<10I',b,shoff+40*i) for i in range(n)]
    def cstr(off): return b[off:b.index(b'\0',off)].decode('latin1')
    names=[cstr(sh[sx][4]+s[0]) for s in sh]
    st=[i for i,s in enumerate(sh) if s[1]==2][0]
    strt=sh[sh[st][6]][4]
    syms=[]
    for o in range(sh[st][4],sh[st][4]+sh[st][5],16):
        nm,val,size,info,oth,shn=struct.unpack_from('<IIIBBH',b,o)
        syms.append((cstr(strt+nm),val,size,info,shn))
    return b,sh,names,syms
units=json.load(open('objdiff.json'))['units']
total=0
for un in units:
    bp=un.get('base_path')
    if not bp or not os.path.exists(bp): continue
    b,sh,names,syms=elf(bp)
    text={i for i,n in enumerate(names) if n.startswith('.text')}
    ent={}
    for i,s in enumerate(sh):
        if s[1]==9 and names[s[7]].startswith('.rodata'):
            base=sh[s[7]][4]
            for o in range(s[4],s[4]+s[5],8):
                off,info=struct.unpack_from('<II',b,o)
                sym=syms[info>>8]
                if info&255==2 and sym[4] in text:
                    ent[(s[7],off)]=(sym[4],sym[1]+struct.unpack_from('<I',b,base+off)[0])
    funcs=sorted((v,v+sz,sec,nm) for nm,v,sz,info,sec in syms if info&15==2 and sec in text and sz)
    for start,end,sec,nm in funcs:
        keys=sorted(k for k,(s,a) in ent.items() if s==sec and start<a<end)
        fs=glob.glob('asm/nonmatchings/%s/%s.s'%(un['name'],nm))
        if not fs: continue
        refs=sorted(set(re.findall(r'jtbl_[0-9A-F]+',open(fs[0]).read())))
        if not keys and not refs: continue
        ours=[]
        for k in keys:
            if ours and k==(ours[-1][-1][0],ours[-1][-1][1]+4): ours[-1].append(k)
            else: ours.append([k])
        op=[pat([ent[k][1] for k in t]) for t in ours]
        rp=[pat(tables[r]) for r in refs if tables.get(r)]
        total+=1
        # tables padded or adjacent: compare as sorted lists, then flat
        flat=lambda x:[v for t in x for v in t]
        if sorted(op)!=sorted(rp):
            print(un['name'],nm,'retail',rp,'ours',op)
print('functions with tables:',total)
