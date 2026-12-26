#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"
#endif

INCLUDE_ASM("snd/cmn/sstop", SNDstop);
#ifdef SKIP_ASM
// Stops every channel that the sound plays on.
extern "C" int SNDstop(int handle)
{
    int voice;
    int key;

    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    SNDSYS_entercritical();
    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            SNDPLATFORM_stop(key);
        }
    }
    SNDSYS_leavecritical();
    return voice;
}
#endif
