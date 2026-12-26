#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

#endif

INCLUDE_ASM("snd/mix/sinitut", MIXI_initunpackmt);
#ifdef SKIP_ASM
// Registers the MicroTalk speech unpackers.
extern "C" void MIXI_initunpackmt(void)
{
    sndmix.unpackinit[9] = SFILTER_unpackmtfinit;
    sndmix.unpackinit[11] = SFILTER_unpackmtpfinit;
    sndmix.unpacksize[9] = 0xD6C;
    sndmix.unpacksize[11] = 0xD78;
}
#endif
