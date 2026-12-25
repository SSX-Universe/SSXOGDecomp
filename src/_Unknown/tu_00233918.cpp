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
// The software effect's settings.
struct SNDFXDELAYCONFIG {
    /* 0x0 */ signed char time[2];
    /* 0x2 */ signed char feedback;
    /* 0x3 */ signed char leakage;
};

struct SNDFXCONFIG {
    /* 0x0 */ char Unknown0[4];
    /* 0x4 */ unsigned char numdelays[3];
    /* 0x7 */ unsigned char gain;
    /* 0x8 */ SNDFXDELAYCONFIG delay[1];
};
inline int mixPrime(int samples)
{
    int divisor;

    while (1) {
        for (divisor = 2; divisor <= samples && samples % divisor != 0; divisor++) {
        }
        if (divisor == samples) {
            break;
        }
        samples++;
    }
    return samples;
}

// Sets the software effect up from its parameters: the delay lines of each of three stages. A line's length, given in
// milliseconds, is rounded up to a prime number of samples.
extern "C" void MIX_initreverb(int rate, const void* params)
{
    const SNDFXCONFIG* config = static_cast<const SNDFXCONFIG*>(params);
    const SNDFXDELAYCONFIG* pconfig = config->delay;
    int line;
    int stage;
    int i;
    int samples;

    MIX_freereverb();
    line = 0;
    for (stage = 0; stage < 3; stage++) {
        D_002A3348[stage] = config->numdelays[stage];
        for (i = 0; i < D_002A3348[stage]; i++) {
            // only an integer sum gives retail's operand order
            const SNDFXDELAYCONFIG* entry = reinterpret_cast<const SNDFXDELAYCONFIG*>(line * 4 + reinterpret_cast<int>(pconfig));

            D_002A31B8[line].gain = (entry->leakage << 7) / 127;
            D_002A31B8[line].lastgain = 128 - D_002A31B8[line].gain;
            D_002A31B8[line].gain = D_002A31B8[line].gain * (config->gain + 100) / 350;
            D_002A31B8[line].lastgain = D_002A31B8[line].lastgain * (config->gain + 100) / 350;
            D_002A31B8[line].feedforward = (entry->feedback << 7) / 127;
            D_002A31B8[line].feedback = -D_002A31B8[line].feedforward;

            samples = static_cast<int>(static_cast<float>(SNDI_getb(entry->time, 2)) / 1000.0f * static_cast<float>(rate));
            samples = mixPrime(samples);
            D_002A31B8[line].buffer = static_cast<int*>(SNDMEMI_allocz(samples * 4));
            for (int k = 0; k < samples; k++) {
                D_002A31B8[line].buffer[k] = 0;
            }
            D_002A31B8[line].size = samples;
            D_002A31B8[line].outpos = samples;
            D_002A31B8[line].inpos = 0;
            D_002A31B8[line].last = 0;
            line++;
        }
    }
    MIXI_clearfx();
}




#endif

#ifdef SKIP_ASM
// The delay lines of the effect stages; as many as fit before D_002A3348.
SNDFXDELAY D_002A31B8[11] = { { 0 } };
#endif
