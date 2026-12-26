#include "common.h"

#ifdef SKIP_ASM
#include "snd_patch.h"
#endif

INCLUDE_ASM("snd/cmn/srrange", randrange);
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
