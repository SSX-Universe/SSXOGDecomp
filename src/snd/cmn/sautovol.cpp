#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"
#endif

INCLUDE_ASM("snd/cmn/sautovol", SNDautovol);
#ifdef SKIP_ASM
// Fades a sound to a volume over some 100 Hz ticks (at least one).
extern "C" int SNDautovol(int handle, int fadetime, int volume)
{
    int voice;
    int key;

    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    SNDSYS_entercritical();
    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        if (fadetime <= 0) {
            fadetime = 1;
        }
        int target = volume << 16;
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            CHANPUB* chan = &sndgs.chan[key];

            chan->fadeTargetVol = target;
            chan->fadePer100Hz = (target - chan->programmedVol) / fadetime;
        }
    }
    SNDSYS_leavecritical();
    return voice;
}
#endif
