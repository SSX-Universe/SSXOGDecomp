#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sbvalid", SNDBANKI_valid);
#ifdef SKIP_ASM
// 0 for a bank that can be used, or else an error.
extern "C" int SNDBANKI_valid(int bank)
{
    if (bank < 0 || bank >= sndgs.sso.set.maxbanks) {
    invalid:
        return SNDERR_BADPARAM;
    }
    if (sndgs.banklist[bank].phdr == 0) {
        goto invalid;
    }
    return sndgs.banklist[bank].locked ? SNDERR_BANKLOCKED : 0;
}
#endif
