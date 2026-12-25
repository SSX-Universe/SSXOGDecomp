#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern "C" {
void func_00230278(SFILTERNODE* node, UNPACKINITPARAMS* params);
void func_00230600(SFILTERNODE* node, UNPACKINITPARAMS* params);
}
#endif

INCLUDE_ASM("snd/mix/sinitut", func_00230240);
#ifdef SKIP_ASM
// Registers the MicroTalk speech unpackers.
extern "C" void func_00230240(void)
{
    D_002A1B30.unpackinit[9] = func_00230278;
    D_002A1B30.unpackinit[11] = func_00230600;
    D_002A1B30.unpacksize[9] = 0xD6C;
    D_002A1B30.unpacksize[11] = 0xD78;
}
#endif
