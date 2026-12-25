#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern "C" {
void func_00230278(SFILTERNODE* node, UNPACKINITPARAMS* params);
void func_00230600(SFILTERNODE* node, UNPACKINITPARAMS* params);
}
#endif

INCLUDE_ASM("snd/mix/sinitut", MIXI_initunpackmt);
#ifdef SKIP_ASM
// Registers the MicroTalk speech unpackers.
extern "C" void MIXI_initunpackmt(void)
{
    sndmix.unpackinit[9] = func_00230278;
    sndmix.unpackinit[11] = func_00230600;
    sndmix.unpacksize[9] = 0xD6C;
    sndmix.unpacksize[11] = 0xD78;
}
#endif
