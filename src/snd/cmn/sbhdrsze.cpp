#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sbhdrsze", SNDbankheadersize);
#ifdef SKIP_ASM
// How much of a bank has to stay in main memory once its samples are in sound memory.
extern "C" int SNDbankheadersize(int bank)
{
    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    return sndgs.banklist[bank].phdr->hdrsize;
}
#endif
