#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern float gXaSampleTable[16][16]; // a 4-bit sample at each shift (0 to 12)

extern "C" {
void SFILTER_unpackxafinit(SFILTERNODE* node, UNPACKINITPARAMS* params);
void SFILTER_unpackxalfinit(SFILTERNODE* node, UNPACKINITPARAMS* params);
void SFILTER_unpackxapfinit(SFILTERNODE* node, UNPACKINITPARAMS* params);
}
#endif

INCLUDE_ASM("snd/mix/sinitxa", MIXI_initunpackxa);
#ifdef SKIP_ASM
// Builds the shift table and registers the XA unpackers: once, looped and from packets.
extern "C" void MIXI_initunpackxa(void)
{
    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 16; j++) {
            gXaSampleTable[i][j] = static_cast<short>(j << 12) >> i;
        }
    }
    sndmix.unpackinit[6] = SFILTER_unpackxafinit;
    sndmix.unpackinit[7] = SFILTER_unpackxalfinit;
    sndmix.unpackinit[8] = SFILTER_unpackxapfinit;
    sndmix.unpacksize[6] = 0x6C;
    sndmix.unpacksize[7] = 0xB4;
    sndmix.unpacksize[8] = 0x74;
}
#endif

INCLUDE_ASM("snd/mix/sinitxa", SNDI_initxatable);
#ifdef SKIP_ASM
// The shift table alone.
extern "C" void SNDI_initxatable(void)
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
// The XA filters' coefficient pairs as floats: the first of each pair, then the second (SSX 3's name). Nothing in the
// program refers to it; the decoder has its own kXaPredictors.
float xafilterf[8] = { 0.0f, 0.9375f, 1.796875f, 1.53125f, 0.0f, 0.0f, -0.8125f, -0.859375f };

float gXaSampleTable[16][16] = { 0 };
#endif
