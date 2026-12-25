#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"

// Retail has this inside SNDvol as well as in func_002286F0 (snd/cmn/svol).
static inline int setvol(int handle, int volume)
{
    int voice;
    int key;

    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            CHANPUB* chan = &D_0029A808.chan[key];

            if (chan->programmedVol == volume << 16) {
                return 0;
            }
            chan->programmedVol = volume << 16;
            chan->fadePer100Hz = 0;
            iSNDcalcvol(key);
            SNDPLATFORM_setvol(key);
        }
    }
    return voice;
}
#endif

INCLUDE_ASM("_Unknown/tu_00228610", SNDvol);
#ifdef SKIP_ASM
extern "C" int SNDvol(int handle, int volume)
{
    int voice;

    if (!D_0029A808.installed) {
        return -10;
    }
    SNDSYS_entercritical();
    voice = setvol(handle, volume);
    SNDSYS_leavecritical();
    return voice;
}
#endif
