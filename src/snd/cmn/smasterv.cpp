#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"
#endif

INCLUDE_ASM("snd/cmn/smasterv", SNDmastervol);
#ifdef SKIP_ASM
extern "C" int SNDmastervol(int volume)
{
    int i;

    if (!D_0029A808.installed) {
        return -10;
    }
    SNDSYS_entercritical();
    D_0029A808.mastervol = volume;
    for (i = 0; i < D_0029A808.voicestotal; i++) {
        CHANPUB* chan = &D_0029A808.chan[i];

        if (chan->status == 1 && chan->handle >= 0) {
            iSNDcalcvol(i);
            SNDPLATFORM_setvol(i);
        }
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif
