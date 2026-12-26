#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"

// Retail has this inside SNDvol as well as in SNDI_vol (snd/cmn/svol).
static inline int setvol(int handle, int volume)
{
    int voice;
    int key;

    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            CHANPUB* chan = &sndgs.chan[key];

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

INCLUDE_ASM("snd/cmn/svol", SNDvol);
#ifdef SKIP_ASM
extern "C" int SNDvol(int handle, int volume)
{
    int voice;

    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    SNDSYS_entercritical();
    voice = setvol(handle, volume);
    SNDSYS_leavecritical();
    return voice;
}
#endif

INCLUDE_ASM("snd/cmn/svol", SNDI_vol);
#ifdef SKIP_ASM
// SNDvol's work without the checks and the lock.
extern "C" int SNDI_vol(int handle, int volume)
{
    return setvol(handle, volume);
}
#endif
