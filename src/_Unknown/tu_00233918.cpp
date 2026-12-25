#include "common.h"

#ifdef SKIP_ASM
#include "snd_mix.h"

// A delay line of the software effect (0x24 bytes).
struct SNDFXDELAY {
    /* 0x00 */ int inpos;
    /* 0x04 */ int outpos;
    /* 0x08 */ int size;
    /* 0x0C */ int* buffer;
    /* 0x10 */ int feedforward; // 7 bits below the point, as are the rest
    /* 0x14 */ int feedback;
    /* 0x18 */ int last;
    /* 0x1C */ int gain;
    /* 0x20 */ int lastgain;
};

extern int D_002A3348[3];
extern SNDFXDELAY D_002A31B8[];

extern "C" {
int SNDI_getb(const void* src, int size);
void MIX_freereverb(void); // frees the delay lines
void MIXI_clearfx(void);
}
#endif

INCLUDE_ASM("_Unknown/tu_00233918", MIX_initreverb);
#ifdef SKIP_ASM
// 50.8%: same logic, checked against the assembly; register choice and instruction order differ
// Sets the software effect up from its parameters: the delay lines of each of three stages. A line's length, given in
// milliseconds, is rounded up to a prime number of samples.
extern "C" void MIX_initreverb(int rate, const void* params)
{
    const signed char* bytes = static_cast<const signed char*>(params);
    const unsigned char* counts = static_cast<const unsigned char*>(params) + 4;
    int line = 0;
    int stage;

    MIX_freereverb();
    for (stage = 0; stage < 3; stage++) {
        D_002A3348[stage] = counts[stage];
        for (int i = 0; i < D_002A3348[stage]; i++, line++) {
            SNDFXDELAY* delay = &D_002A31B8[line];
            const signed char* entry = bytes + 8 + line * 4;
            int scale = static_cast<unsigned char>(bytes[7]) + 100;

            delay->gain = (entry[3] << 7) / 127;
            delay->lastgain = 128 - delay->gain;
            delay->gain = delay->gain * scale / 350;
            delay->lastgain = delay->lastgain * scale / 350;
            delay->feedforward = (entry[2] << 7) / 127;
            delay->feedback = -delay->feedforward;

            int samples = static_cast<int>(static_cast<float>(SNDI_getb(entry, 2)) / 1000.0f *
                                           static_cast<float>(rate));
            for (;;) {
                int divisor = 2;

                while (divisor < samples && samples % divisor != 0) {
                    divisor++;
                }
                if (divisor == samples) {
                    break;
                }
                samples++;
            }
            delay->buffer = static_cast<int*>(SNDMEMI_allocz(samples * 4));
            for (int k = 0; k < samples; k++) {
                delay->buffer[k] = 0;
            }
            delay->size = samples;
            delay->outpos = samples;
            delay->inpos = 0;
            delay->last = 0;
        }
    }
    MIXI_clearfx();
}
#endif

#ifdef SKIP_ASM
// The delay lines of the effect stages; as many as fit before D_002A3348.
SNDFXDELAY D_002A31B8[11] = { { 0 } };
#endif
