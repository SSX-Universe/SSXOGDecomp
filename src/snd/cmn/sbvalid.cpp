#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sbvalid", SNDBANKI_valid);
#ifdef SKIP_ASM
extern "C" int SNDBANKI_valid(int bank)
{
    if (bank < 0 || bank >= sndgs.sso.set.maxbanks) {
    invalid:
        return -8;
    }
    if (sndgs.banklist[bank].phdr == 0) {
        goto invalid;
    }
    return sndgs.banklist[bank].locked ? -18 : 0;
}
#endif
