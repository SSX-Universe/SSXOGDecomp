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
// 83.3%: same calls as retail; how some values are loaded, stored or computed differs, and registers
// Reads the next tag of a patch: 0 at the end, else 1, with its value or data.
extern "C" int SNDI_gettag(SNDTAGINFO* info)
{
    while (*info->ptag == 0xFC) {
        info->ptag++;
    }
    info->tagtype = *info->ptag;
    if (info->tagtype == 0xFF) {
        return 0;
    }
    unsigned char* tag = info->ptag++;

    if (info->tagtype == 0xFD || info->tagtype == 0xFE) {
        return 1;
    }
    info->tagsize = tag[1];
    if (info->tagsize == 0xFF) {
        info->tagsize = SNDI_getb(tag + 2, 4);
        info->ptag += 4;
    }
    info->tagptr = ++info->ptag;
    if (static_cast<unsigned int>(info->tagsize) <= 4) {
        info->tagval = SNDI_getb(info->tagptr, info->tagsize);
    }
    info->ptag += info->tagsize;
    return 1;
}
#endif
