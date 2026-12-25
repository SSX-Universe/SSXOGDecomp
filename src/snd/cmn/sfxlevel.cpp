#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"
#include "snd_patch.h"

extern "C" int SNDPLATFORM_setfxlevel(int key, int bus);
#endif

INCLUDE_ASM("snd/cmn/sfxlevel", SNDfxlevel);
#ifdef SKIP_ASM
// Sets the level a playing sound sends to an fx bus, on each of its channels.
extern "C" int SNDfxlevel(int handle, int bus, int value)
{
    if (!sndgs.installed) {
        return -10;
    }
    SNDSYS_entercritical();
    int voice = SNDVOICEI_get(handle);

    if (voice >= 0) {
        int key = -1;
        while (iSNDpatchkey(voice, &key)) {
            sndgs.chan[key].progfxlevel[bus] = value;
            SNDI_calcfxlevel(bus, key);
            SNDPLATFORM_setfxlevel(key, bus);
        }
    }
    SNDSYS_leavecritical();
    return voice;
}
#endif
