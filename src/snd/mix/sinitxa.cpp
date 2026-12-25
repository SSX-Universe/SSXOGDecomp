#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern float gXaSampleTable[13][16]; // a 4-bit sample at each shift

extern "C" {
void func_00230C58(SFILTERNODE* node, UNPACKINITPARAMS* params);
void func_00231180(SFILTERNODE* node, UNPACKINITPARAMS* params);
void func_00231478(SFILTERNODE* node, UNPACKINITPARAMS* params);
}
#endif

INCLUDE_ASM("snd/mix/sinitxa", func_00230130);
#ifdef SKIP_ASM
// Builds the shift table and registers the XA unpackers: once, looped and from packets.
extern "C" void func_00230130(void)
{
    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 16; j++) {
            gXaSampleTable[i][j] = static_cast<short>(j << 12) >> i;
        }
    }
    sndmix.unpackinit[6] = func_00230C58;
    sndmix.unpackinit[7] = func_00231180;
    sndmix.unpackinit[8] = func_00231478;
    sndmix.unpacksize[6] = 0x6C;
    sndmix.unpacksize[7] = 0xB4;
    sndmix.unpacksize[8] = 0x74;
}
#endif

INCLUDE_ASM("snd/mix/sinitxa", func_002301D8);
#ifdef SKIP_ASM
// The shift table alone.
extern "C" void func_002301D8(void)
{
    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 16; j++) {
            gXaSampleTable[i][j] = static_cast<short>(j << 12) >> i;
        }
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
float gXaSampleTable[13][16] = { 0 };
#endif
