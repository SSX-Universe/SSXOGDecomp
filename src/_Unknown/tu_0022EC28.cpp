#include "common.h"

#ifdef SKIP_ASM
#include "snd_patch.h"

extern "C" int SNDI_getb(const void* src, int size);
#endif

INCLUDE_ASM("_Unknown/tu_0022EC28", randrange);
#ifdef SKIP_ASM
// A random number from -range to range.
extern "C" int randrange(int range)
{
    if (range > 0x10000) {
        range = 0x10000;
    } else if (range < 0) {
        range = 0;
    }
    return static_cast<int>((iSNDrandom() & 0x7FFF) - 0x4000) * range >> 14;
}
#endif

INCLUDE_ASM("_Unknown/tu_0022EC28", SNDI_gettag);
#ifdef SKIP_ASM
// 99.0%: checked against the assembly
// Reads the next tag of a patch: 0 at the end, else 1, with its value or data.
extern "C" int SNDI_gettag(SNDTAGINFO* psti)
{
    while (*psti->ptag == 0xFC) {
        psti->ptag++;
    }
    psti->tagtype = *psti->ptag;
    if (psti->tagtype == 0xFF) {
        return 0;
    }
    psti->ptag++;
    if (psti->tagtype == 0xFD) {
        return 1;
    }
    if (psti->tagtype == 0xFE) {
        return 1;
    }
    psti->tagsize = *psti->ptag;
    if (psti->tagsize == 0xFF) {
        psti->tagsize = SNDI_getb(psti->ptag + 1, 4);
        psti->ptag += 4;
    }
    psti->ptag++;
    psti->tagptr = psti->ptag;
    if (psti->tagsize <= 4) {
        psti->tagval = SNDI_getb(psti->ptag, psti->tagsize);
    }
    psti->ptag += psti->tagsize;
    return 1;
}
#endif
