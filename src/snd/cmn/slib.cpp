#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"
#endif

INCLUDE_ASM("snd/cmn/slib", iSNDcalcvol);
#ifdef SKIP_ASM
// A voice's volume: the patch, programmed, envelope and master volumes, then the volume LFO and the volume table.
extern "C" void iSNDcalcvol(int key)
{
    CHANPUB* chan = &sndgs.chan[key];

    chan->finalvol = chan->builtinvol * (chan->programmedVol >> 16) * (chan->envvol >> 16) * sndgs.mastervol /
                     (127 * 127 * 127);
    if (chan->pvollfo != 0) {
        chan->finalvol = chan->finalvol * chan->pvollfo->value[chan->curvollfoentry] / 127;
    }
    if (chan->pvoltable != 0) {
        chan->finalvol = chan->pvoltable->value[chan->finalvol];
    }
}
#endif
