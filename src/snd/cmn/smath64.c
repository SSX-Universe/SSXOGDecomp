#include "common.h"

#ifdef SKIP_ASM
#include "smath64.h"
#endif

INCLUDE_ASM("snd/cmn/smath64", iSNDmulu64);
#ifdef SKIP_ASM
// Multiplies two unsigned 32-bit values into 64 bits from the four 16 x 16-bit partial products. The grouping of the
// last sum decides the order of two shifts.
tSndU64 iSNDmulu64(unsigned int a, unsigned int b)
{
    unsigned long al = a & 0xFFFF;
    unsigned long bl = b & 0xFFFF;
    unsigned long ah = (a >> 16) & 0xFFFF;
    unsigned long bh = (b >> 16) & 0xFFFF;
    unsigned long ll;
    unsigned long lh;
    unsigned long hl;
    unsigned long hh;
    unsigned long lo;
    tSndU64 product;
    ll = al * bl;
    lh = al * bh;
    hl = ah * bl;
    hh = ah * bh;
    lo = (unsigned int)ll;
    ll >>= 16;
    ll += lh & 0xFFFF;
    lo += lh << 16;
    ll += hl & 0xFFFF;
    lo += hl << 16;
    product.lo = lo;
    product.hi = (unsigned int)(lh >> 16) + ((ll >> 16) + (hh + (hl >> 16)));
    return product;
}
#endif

INCLUDE_ASM("snd/cmn/smath64", iSNDdivu64);
#ifdef SKIP_ASM
// Divides a 64-bit value by a 32-bit one, a bit of the quotient at a time.
unsigned int iSNDdivu64(tSndU64 x, unsigned int divisor)
{
    unsigned int lo, hi, quotient;
    int i;
    lo = x.lo;
    hi = x.hi;
    quotient = 0;
    i = 32;
    do {
        hi <<= 1;
        hi += lo >> 31;
        i--;
        quotient <<= 1;
        lo <<= 1;
        if (hi >= divisor) {
            hi -= divisor;
            quotient++;
        }
    } while (i != 0);
    return quotient;
}
#endif
