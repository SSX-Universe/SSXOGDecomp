#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sbnkuse", SNDbankinuse);
#ifdef SKIP_ASM
// 1 while any sound from the bank is still playing, 0 when none is, -8 when bank isn't a usable bank, -10 when the
// library isn't installed.
extern "C" int SNDbankinuse(int bank)
{
    int inuse = 0;
    int i;

    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    if (SNDBANKI_valid(bank) != 0) {
        return SNDERR_BADPARAM;
    }
    for (i = 0; i < sndgs.voicestotal; i++) {
        CHANPUB* chan = &sndgs.chan[i];
        if (chan->bhandle == bank && SNDover(chan->handle) == 0) {
            inuse = 1;
            break;
        }
    }
    return inuse;
}
#endif
