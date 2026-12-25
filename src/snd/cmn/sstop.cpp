#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"
#endif

INCLUDE_ASM("snd/cmn/sstop", SNDstop);
#ifdef SKIP_ASM
extern "C" int SNDstop(int handle)
{
    int voice;
    int key;

    if (!D_0029A808.installed) {
        return -10;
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
