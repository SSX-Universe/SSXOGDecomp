#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

#endif

INCLUDE_ASM("snd/mix/sinit16", MIXI_initunpack16);
#ifdef SKIP_ASM
// Registers the 16-bit PCM unpackers: once, looped and from packets.
extern "C" void MIXI_initunpack16(void)
{
    sndmix.unpackinit[3] = SFILTER_unpackfinit;
    sndmix.unpacksize[3] = 0x20;
    sndmix.unpackinit[4] = SFILTER_unpacklfinit;
    sndmix.unpacksize[4] = 0x24;
    sndmix.unpackinit[5] = SFILTER_unpackpfinit;
    sndmix.unpacksize[5] = 0x28;
}
#endif
