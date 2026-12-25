#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

extern int D_002C5B54;
extern unsigned short D_002A4FD0[32][2];
extern unsigned int D_002A4FB8[6];
#endif

INCLUDE_ASM("lib/spch/spchrand", iSPCH_EACrandom);
#ifdef SKIP_ASM
unsigned int iSPCH_EACrandom(void)
{
    unsigned int x = D_002A4FB8[5] + D_002A4FB8[4];
    unsigned int c = 0;

    if (x < D_002A4FB8[5] || x < D_002A4FB8[4]) {
        c = 1;
    }
    D_002A4FB8[4] = x;
    x = x + D_002A4FB8[3] + c;
    c = x < D_002A4FB8[3];
    D_002A4FB8[3] = x;
    x = x + D_002A4FB8[2] + c;
    c = x < D_002A4FB8[2];
    D_002A4FB8[2] = x;
    x = x + D_002A4FB8[1] + c;
    c = x < D_002A4FB8[1];
    D_002A4FB8[1] = x;
    x = x + D_002A4FB8[0] + c;
    D_002A4FB8[0] = x;
    if (++D_002A4FB8[5] == 0 && ++D_002A4FB8[4] == 0 && ++D_002A4FB8[3] == 0 && ++D_002A4FB8[2] == 0 &&
        ++D_002A4FB8[1] == 0) {
        D_002A4FB8[0] = x + 1;
        x = D_002A4FB8[0];
    }
    return x;
}
#endif

INCLUDE_ASM("lib/spch/spchrand", func_00243498);
#ifdef SKIP_ASM
void func_00243498(unsigned int seed)
{
    D_002A4FB8[0] = (seed += 0xF22D0E56);
    D_002A4FB8[1] = (seed += 0x96041893);
    D_002A4FB8[2] = (seed += 0x3DF3B646);
    D_002A4FB8[3] = (seed += 0x40DDE76D);
    D_002A4FB8[4] = (seed += 0x97327AE1);
    D_002A4FB8[5] = (seed += 0xD1A9FBE7);
}
#endif

INCLUDE_ASM("lib/spch/spchrand", func_00243508);
#ifdef SKIP_ASM
int func_00243508(unsigned short v, int n, unsigned short t)
{
    int pos;
    int found;
    int i;
    int j;
    int done;

    if (n > 32) {
        n = 32;
    }
    pos = D_002C5B54;
    found = -1;
    i = 0;
    j = 0;
    done = 0;
    do {
        if (i < n) {
            if (D_002A4FD0[pos][1] == t) {
                i++;
                if (D_002A4FD0[pos][0] == v) {
                    done = 1;
                    found = i - 1;
                }
            }
        } else {
            done = 1;
        }
        pos--;
        j++;
        if (pos < 0) {
            pos += 32;
        }
        if (j > 32) {
            done = 1;
        }
    } while (!done);
    return found;
}
#endif

INCLUDE_ASM("lib/spch/spchrand", func_002435B0);
#ifdef SKIP_ASM
void func_002435B0(unsigned short value, unsigned short tag)
{
    if (++D_002C5B54 >= 32) {
        D_002C5B54 = 0;
    }
    D_002A4FD0[D_002C5B54][0] = value;
    D_002A4FD0[D_002C5B54][1] = tag;
}
#endif

INCLUDE_ASM("lib/spch/spchrand", func_002435F8);
#ifdef SKIP_ASM
void func_002435F8(unsigned int seed)
{
    for (int i = 0; i < 32; i++) {
        D_002A4FD0[i][0] = 0xFFFF;
        D_002A4FD0[i][1] = 0xFFFF;
    }
    D_002C5B54 = 0;
    func_00243498(seed + (seed << 16));
}
#endif

INCLUDE_ASM("lib/spch/spchrand", func_00243638);
#ifdef SKIP_ASM
// 95.1%: same logic, checked against the assembly; register choice and instruction order differ
int func_00243638(int range, int tag)
{
    int lim = range / 2;
    int tries = 0;
    int stop = 0;
    int best = 0;
    int bestDist = -1;
    int v;

    if (lim > 10) {
        lim = 10;
    }
    do {
        int found;
        v = (iSPCH_EACrandom() >> 16) * range >> 16;
        found = func_00243508(v, lim, tag);
        if (found == -1) {
            best = v;
            stop = 1;
        } else if (bestDist < found) {
            bestDist = found;
            best = v;
        }
        if (++tries >= 32) {
            stop = 1;
        }
    } while (!stop);
    func_002435B0(best, tag);
    return v;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
extern unsigned int D_002A4FB8[6];
extern int D_002C5B54;
extern unsigned short D_002A4FD0[32][2];
