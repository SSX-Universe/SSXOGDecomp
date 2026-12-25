#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern "C" {
void func_00230678(SFILTERNODE* node, UNPACKINITPARAMS* params);
void func_00230858(SFILTERNODE* node, UNPACKINITPARAMS* params);
void func_00230890(SFILTERNODE* node, UNPACKINITPARAMS* params);
}
#endif

INCLUDE_ASM("snd/mix/sinit16", func_002300E8);
#ifdef SKIP_ASM
// Registers the 16-bit PCM unpackers: once, looped and from packets.
extern "C" void func_002300E8(void)
{
    D_002A1B30.unpackinit[3] = func_00230678;
    D_002A1B30.unpacksize[3] = 0x20;
    D_002A1B30.unpackinit[4] = func_00230858;
    D_002A1B30.unpacksize[4] = 0x24;
    D_002A1B30.unpackinit[5] = func_00230890;
    D_002A1B30.unpacksize[5] = 0x28;
}
#endif
