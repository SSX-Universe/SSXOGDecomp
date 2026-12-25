#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#endif

INCLUDE_ASM("snd/cmn/smath64", iSNDmulu64);
#ifdef SKIP_ASM
// 47.5%: retail inlines, unrolls or names some calls differently; registers and order differ too
// Multiplies two unsigned 32-bit values into 64 bits from the four 16 x 16-bit partial products.
extern "C" tSndU64 iSNDmulu64(unsigned int a, unsigned int b)
{
    unsigned long al = a & 0xFFFF;
    unsigned long bl = b & 0xFFFF;
    unsigned long ah = (a >> 16) & 0xFFFF;
    unsigned long bh = (b >> 16) & 0xFFFF;
    unsigned long ll;
    unsigned long lh;
    unsigned long hl;
    unsigned long hh;
    unsigned long mid;
    tSndU64 product;
    ll = (al * bl);
    lh = (al * bh);
    hl = (ah * bl);
    hh = (ah * bh);
    mid = (ll >> 16) + (lh & 0xFFFF) + (hl & 0xFFFF);
    product.lo = ll + (lh << 16) + (hl << 16);
    product.hi = (lh >> 16) + (hl >> 16) + hh + (mid >> 16);
    return product;
}
#endif

INCLUDE_ASM("snd/cmn/smath64", iSNDdivu64);
#ifdef SKIP_ASM
// 88.1%: same calls as retail; how some values are loaded, stored or computed differs, and registers
extern "C" unsigned int iSNDdivu64(tSndU64 x, unsigned int divisor)
{
    unsigned int lo, hi, quotient;
    int i;
    lo = x.lo;
    hi = x.hi;
    quotient = 0;
    for (i = 31; i >= 0; i--) {
        hi <<= 1;
        hi += lo >> 31;
        quotient <<= 1;
        lo <<= 1;
        if (hi >= divisor) {
            hi -= divisor;
            quotient++;
        }
    }
    return quotient;
}
#endif
