#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sbhdrsze", SNDbankheadersize);
#ifdef SKIP_ASM
extern "C" int SNDbankheadersize(int bank)
{
    if (!sndgs.installed) {
        return -10;
    }
    return sndgs.banklist[bank].phdr->hdrsize;
}
#endif
