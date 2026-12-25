#!/usr/bin/env python3
"""List string and float constants that differ from retail's in functions that don't match.

    python3 scripts/check_constants.py [unit ...]      after a build; every unit when none is named

check_func.py checks literals only where the code matches. Constants are paired by position here, so a pair can be mere
load order: read the assembly before changing anything.
"""
import json, os, subprocess, sys, tempfile
sys.path.insert(0,'scripts')
import check_func as cf, check_strings, check_pmfs
units={u['name']:u for u in json.load(open('objdiff.json'))['units']}
retail=open(check_strings.ELF,'rb').read()
for name in sys.argv[1:] or sorted(units):
    u=units.get(name)
    if not u or not u.get('base_path') or not os.path.exists(u['base_path']): continue
    out=tempfile.mktemp()
    if subprocess.run([cf.OBJDIFF,'diff','-p','.','-u',name,'-o',out,'--format','json'],capture_output=True).returncode: continue
    d=json.load(open(out)); os.unlink(out)
    secs=check_strings.sections(u['base_path'])
    right={s['name']:s for s in d['right']['symbols']}
    for l in d['left']['symbols']:
        r=right.get(l['name'])
        if l.get('kind')!='SYMBOL_FUNCTION' or not r or not r.get('instructions'): continue
        for w in (check_strings.wrong_literals,check_strings.wrong_floats):
            try: x=w(l,r,secs,retail)
            except Exception as e: continue
            if x: print(name,l['name'],w.__name__,'; '.join(x)[:300])
