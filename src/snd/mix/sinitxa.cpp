#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern float D_002A2920[13][16]; // a 4-bit sample at each shift

extern "C" {
void func_00230C58(SFILTERNODE* node, UNPACKINITPARAMS* params);
void func_00231180(SFILTERNODE* node, UNPACKINITPARAMS* params);
void func_00231478(SFILTERNODE* node, UNPACKINITPARAMS* params);
}
#endif

INCLUDE_ASM("snd/mix/sinitxa", func_00230130);
#ifdef SKIP_ASM
// 96.1%: registers and instruction order (behaviour_diff.py lists no difference)
// Builds the shift table and registers the XA unpackers: once, looped and from packets.
extern "C" void func_00230130(void)
{
    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 16; j++) {
            D_002A2920[i][j] = static_cast<short>(j << 12) >> i;
        }
    }
    D_002A1B30.unpackinit[6] = func_00230C58;
    D_002A1B30.unpacksize[6] = 0x6C;
    D_002A1B30.unpackinit[7] = func_00231180;
    D_002A1B30.unpackinit[8] = func_00231478;
    D_002A1B30.unpacksize[7] = 0xB4;
    D_002A1B30.unpacksize[8] = 0x74;
}
#endif

INCLUDE_ASM("snd/mix/sinitxa", func_002301D8);
#ifdef SKIP_ASM
// The shift table alone.
extern "C" void func_002301D8(void)
{
    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 16; j++) {
            D_002A2920[i][j] = static_cast<short>(j << 12) >> i;
        }
    }
}
#endif
