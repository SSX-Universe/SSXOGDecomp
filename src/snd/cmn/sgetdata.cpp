#include "common.h"

#ifdef SKIP_ASM
#include "snd_patch.h"
#endif

INCLUDE_ASM("snd/cmn/sgetdata", SNDI_getb);
#ifdef SKIP_ASM
// Reads a signed number of up to 4 bytes, the high one first.
extern "C" int SNDI_getb(const void* src, int size)
{
    const unsigned char* p = static_cast<const unsigned char*>(src);
    int value = 0;
    int count = size;

    while (count--) {
        value = (value << 8) + *p++;
    }
    if (size == 1 && value >= 0x80) {
        value -= 0x100;
    } else if (size == 2 && value >= 0x8000) {
        value -= 0x10000;
    } else if (size == 3 && value >= 0x800000) {
        value -= 0x1000000;
    }
    return value;
}
#endif
