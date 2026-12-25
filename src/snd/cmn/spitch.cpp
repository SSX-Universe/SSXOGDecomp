#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"

// Retail has this inside SNDpitchmult as well as in func_00228870.
static inline int setpitch(int handle, int pitch)
{
    int voice;
    int key;

    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            CHANPUB* chan = &D_0029A808.chan[key];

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

    if (!D_0029A808.installed) {
        return -10;
    }
    SNDSYS_entercritical();
    voice = setpitch(handle, pitch);
    SNDSYS_leavecritical();
    return voice;
}
#endif

INCLUDE_ASM("snd/cmn/spitch", func_00228870);
#ifdef SKIP_ASM
// SNDpitchmult's work without the checks and the lock.
extern "C" int func_00228870(int handle, int pitch)
{
    return setpitch(handle, pitch);
}
#endif
