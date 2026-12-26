#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"
#endif

INCLUDE_ASM("snd/cmn/sover", SNDover);
#ifdef SKIP_ASM
extern "C" int SNDover(int handle)
{
    int voice;

    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    SNDSYS_entercritical();
    voice = SNDVOICEI_get(handle) < 0;
    SNDSYS_leavecritical();
    return voice;
}
#endif
