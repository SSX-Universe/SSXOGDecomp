#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sbhdrsze", SNDbankheadersize);
#ifdef SKIP_ASM
extern "C" int SNDbankheadersize(int bank)
{
    if (!D_0029A808.installed) {
        return -10;
    }
    return D_0029A808.banklist[bank].phdr->hdrsize;
}
#endif
