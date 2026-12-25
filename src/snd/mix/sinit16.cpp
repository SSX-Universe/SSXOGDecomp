#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern "C" {
void func_00230678(SFILTERNODE* node, UNPACKINITPARAMS* params);
void func_00230858(SFILTERNODE* node, UNPACKINITPARAMS* params);
void func_00230890(SFILTERNODE* node, UNPACKINITPARAMS* params);
}
#endif

INCLUDE_ASM("snd/mix/sinit16", MIXI_initunpack16);
#ifdef SKIP_ASM
// Registers the 16-bit PCM unpackers: once, looped and from packets.
extern "C" void MIXI_initunpack16(void)
{
    sndmix.unpackinit[3] = func_00230678;
    sndmix.unpacksize[3] = 0x20;
    sndmix.unpackinit[4] = func_00230858;
    sndmix.unpacksize[4] = 0x24;
    sndmix.unpackinit[5] = func_00230890;
    sndmix.unpacksize[5] = 0x28;
}
#endif
