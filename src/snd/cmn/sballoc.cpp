#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sballoc", SNDBANKI_alloc);
#ifdef SKIP_ASM
// The first free bank slot, -9 when there is none.
extern "C" int SNDBANKI_alloc(void)
{
    int i;
    for (i = 0; i < sndgs.sso.set.maxbanks; i++) {
        if (sndgs.banklist[i].phdr == 0) {
            return i;
        }
    }
    return SNDERR_NONEFREE;
}
#endif
