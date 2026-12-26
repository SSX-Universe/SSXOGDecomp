#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"

// Retail has this inside SNDpitchmult as well as in SNDI_pitchmult.
static inline int setpitch(int handle, int pitch)
{
    int voice;
    int key;

    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            CHANPUB* chan = &sndgs.chan[key];

            if (chan->progpitch == pitch) {
                return 0;
            }
            chan->progpitch = pitch;
            iSNDcalcpitch(key);
            SNDPLATFORM_setpitch(key);
        }
    }
    return voice;
}
#endif

INCLUDE_ASM("snd/cmn/spitch", SNDpitchmult);
#ifdef SKIP_ASM
extern "C" int SNDpitchmult(int handle, int pitch)
{
    int voice;

    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    SNDSYS_entercritical();
    voice = setpitch(handle, pitch);
    SNDSYS_leavecritical();
    return voice;
}
#endif

INCLUDE_ASM("snd/cmn/spitch", SNDI_pitchmult);
#ifdef SKIP_ASM
// SNDpitchmult's work without the checks and the lock.
extern "C" int SNDI_pitchmult(int handle, int pitch)
{
    return setpitch(handle, pitch);
}
#endif
