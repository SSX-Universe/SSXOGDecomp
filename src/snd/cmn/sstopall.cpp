#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"
#endif

INCLUDE_ASM("snd/cmn/sstopall", SNDstopall);
#ifdef SKIP_ASM
extern "C" void SNDstopall(void)
{
    int i;

    for (i = 0; i < sndgs.voicestotal; i++) {
        SNDstop(sndgs.chan[i].handle);
    }
}
#endif
