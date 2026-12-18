#!/usr/bin/env python3
"""Print the slots of a retail vtable (the order to declare a class's virtual functions in).

    python3 scripts/vtable_slots.py <class>          its _vt$ symbol, e.g. cTransformModifier
    python3 scripts/vtable_slots.py 0x0048F250       a vtable address (D_XXXXXXXX)
    python3 scripts/vtable_slots.py --has <symbol>   every vtable that contains that function

GCC 2.95 vtables: slot 0 is the RTTI/offset entry, then one 8-byte entry per virtual function
(a halfword this-delta, a halfword index, then the function pointer). The slot number N here is the one
check_func.py shows as a load from vtable + N*8. Names come from config/symbol_addrs.txt, so they are as
current as main. A vtable ends at the first entry whose pointer isn't in .text.
"""
import os, re, struct, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ELF = os.path.join(ROOT, "disc", "SLUS_200.95")
SYMS = os.path.join(ROOT, "config", "symbol_addrs.txt")
FILE_DELTA = 0x00100000 - 0x1000   # VRAM = file offset + this, in the main segment
TEXT = (0x00100000, 0x003F0000)


def symbols():
    by_addr, by_name = {}, {}
    for line in open(SYMS, encoding="utf-8", errors="replace"):
        m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", line)
        if m:
            a = int(m.group(2), 16)
            by_addr.setdefault(a, m.group(1))
            by_name[m.group(1)] = a
    return by_addr, by_name


def word(data, addr):
    return struct.unpack_from("<I", data, addr - FILE_DELTA)[0]


def slots(data, vt):
    out = []
    n = 1
    while True:
        a = vt + n * 8
        delta, = struct.unpack_from("<h", data, a - FILE_DELTA)
        fn = word(data, a + 4)
        if not (TEXT[0] <= fn < TEXT[1]):
            break
        out.append((n, delta, fn))
        n += 1
    return out


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    data = open(ELF, "rb").read()
    by_addr, by_name = symbols()
    name = lambda a: by_addr.get(a, f"func_{a:08X}")
    if sys.argv[1] == "--has":
        t = sys.argv[2]
        target = by_name.get(t)
        if target is None:
            try:
                target = int(t.replace("func_", "0x"), 16)
            except ValueError:
                sys.exit(f"don't know {t}: pass a name from config/symbol_addrs.txt, func_XXXXXXXX or 0xADDRESS")
        needle = struct.pack("<I", target)
        start = 0x00380000 - FILE_DELTA   # .rodata/.data: where vtables live
        i = data.find(needle, start)
        while i != -1:
            entry = i + FILE_DELTA - 4          # this entry's delta/index halfwords
            vt = entry
            while TEXT[0] <= word(data, vt - 4) < TEXT[1]:
                vt -= 8                          # walk back over the earlier slots
            vt -= 8                              # slot 0 (offset/RTTI)
            n = (entry - vt) // 8
            print(f"0x{vt:08X} {by_addr.get(vt, '')} slot {n} (+0x{n * 8:X})")
            i = data.find(needle, i + 4)
        return
    arg = sys.argv[1]
    if arg.lower().startswith("0x"):
        vt = int(arg, 16)
    else:
        cand = [n for n in by_name if n.startswith("_vt$") and n.endswith(arg) and re.fullmatch(r"_vt\$\d+" + re.escape(arg), n)]
        if not cand:
            sys.exit(f"no _vt$ symbol for {arg}; pass the vtable address (the D_ symbol a constructor stores)")
        vt = by_name[cand[0]]
    print(f"vtable 0x{vt:08X} {by_addr.get(vt, '')}")
    for n, delta, fn in slots(data, vt):
        d = f"  this{delta:+#x}" if delta else ""
        print(f"  slot {n:2d} (+0x{n * 8:03X})  {name(fn)}{d}")


if __name__ == "__main__":
    main()
