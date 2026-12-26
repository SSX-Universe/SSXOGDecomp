#include "common.h"

#ifdef SKIP_ASM
#include "snd_patch.h"
#endif

INCLUDE_ASM("snd/cmn/sgettag", SNDI_gettag);
#ifdef SKIP_ASM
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
    if (static_cast<unsigned int>(psti->tagsize) <= 4) {
        psti->tagval = SNDI_getb(psti->ptag, psti->tagsize);
    }
    psti->ptag += psti->tagsize;
    return 1;
}
#endif
