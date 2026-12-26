#include "bxassert.h"
#include "common.h"

#ifdef SKIP_ASM
#include "snd_mix.h"
#include "snd_patch.h"
#endif

INCLUDE_ASM("snd/mix/sfxrevc", MIX_initreverb);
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

    MIX_restorereverb();
    line = 0;
    for (stage = 0; stage < 3; stage++) {
        sndfxnumdelays[stage] = config->numdelays[stage];
        for (i = 0; i < sndfxnumdelays[stage]; i++) {
            // only an integer sum gives retail's operand order
            const SNDFXDELAYCONFIG* entry = reinterpret_cast<const SNDFXDELAYCONFIG*>(line * 4 + reinterpret_cast<int>(pconfig));

            sndfxdelaylines[line].gain = (entry->leakage << 7) / 127;
            sndfxdelaylines[line].lastgain = 128 - sndfxdelaylines[line].gain;
            sndfxdelaylines[line].gain = sndfxdelaylines[line].gain * (config->gain + 100) / 350;
            sndfxdelaylines[line].lastgain = sndfxdelaylines[line].lastgain * (config->gain + 100) / 350;
            sndfxdelaylines[line].feedback = (entry->feedback << 7) / 127;
            sndfxdelaylines[line].feedforward = -sndfxdelaylines[line].feedback;

            samples = static_cast<int>(static_cast<float>(SNDI_getb(entry->time, 2)) / 1000.0f * static_cast<float>(rate));
            samples = mixPrime(samples);
            sndfxdelaylines[line].buffer = static_cast<int*>(SNDMEMI_allocz(samples * 4));
            for (int k = 0; k < samples; k++) {
                sndfxdelaylines[line].buffer[k] = 0;
            }
            sndfxdelaylines[line].size = samples;
            sndfxdelaylines[line].outpos = samples;
            sndfxdelaylines[line].inpos = 0;
            sndfxdelaylines[line].last = 0;
            line++;
        }
    }
    MIXI_clearfx();
}
#endif

INCLUDE_ASM("snd/mix/sfxrevc", MIX_restorereverb);
#ifdef SKIP_ASM
extern "C" void MIX_restorereverb(void)
{
    SNDFXDELAY* line = sndfxdelaylines;
    int** block = &line->buffer;

    for (int i = 10; i >= 0; i--) {
        if (*block != 0) {
            SNDMEMI_free(*block);
            *block = 0;
        }
        block = reinterpret_cast<int**>(reinterpret_cast<char*>(block) + sizeof(SNDFXDELAY));
    }
    // Never fails and compiles to no code; only this gives retail's registers.
    ASSERT(block);
}
#endif

INCLUDE_ASM("snd/mix/sfxrevc", MIXI_nextprime);
#ifdef SKIP_ASM
// The first prime number that isn't below scale times count: the length of a delay line.
extern "C" int MIXI_nextprime(int count, float scale)
{
    int samples = static_cast<int>(scale * static_cast<float>(count));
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
#endif

INCLUDE_ASM("snd/mix/sfxrevc", MIXI_combfilter);
#ifdef SKIP_ASM
// A comb filter with a low-pass in its feedback, over a delay line read and written downwards. Unrolled by hand,
// as retail: count % 4 samples first, then four a turn.
extern "C" void MIXI_combfilter(SNDFXDELAY* filter, int count, const int* in, int* out)
{
    int* write = filter->buffer + filter->inpos;
    int* read = filter->buffer + filter->outpos;
    int state;
    int i;
    int delayed;
    int rem = count & 3;

    if (rem) {
        for (i = 0; i < rem; i++) {
            read--;
            write--;
            delayed = ((in[i] * filter->feedforward) >> 7) + *read;
            *write = ((delayed * filter->feedback) >> 7) + in[i];
            out[i] = delayed;
            filter->last = (filter->lastgain * *write + filter->last * filter->gain) >> 7;
            *write = filter->last;
        }
        count -= rem;
        in += rem;
        out += rem;
    }
    state = filter->last;
    for (i = 0; i < count; i += 4) {
        read -= 4;
        write -= 4;
        int sample0 = in[0];
        delayed = ((sample0 * filter->feedforward) >> 7) + read[3];
        rem = ((delayed * filter->feedback) >> 7) + sample0;
        out[0] = delayed;
        state = (filter->lastgain * rem + state * filter->gain) >> 7;
        write[3] = state;
        int sample1 = in[1];
        delayed = ((sample1 * filter->feedforward) >> 7) + read[2];
        rem = ((delayed * filter->feedback) >> 7) + sample1;
        out[1] = delayed;
        state = (filter->lastgain * rem + state * filter->gain) >> 7;
        write[2] = state;
        int sample2 = in[2];
        delayed = ((sample2 * filter->feedforward) >> 7) + read[1];
        rem = ((delayed * filter->feedback) >> 7) + sample2;
        out[2] = delayed;
        state = (filter->lastgain * rem + state * filter->gain) >> 7;
        write[1] = state;
        int sample3 = in[3];
        delayed = ((sample3 * filter->feedforward) >> 7) + read[0];
        rem = ((delayed * filter->feedback) >> 7) + sample3;
        out[3] = delayed;
        state = (filter->lastgain * rem + state * filter->gain) >> 7;
        write[0] = state;
        in += 4;
        out += 4;
    }
    filter->last = state;
}
#endif

INCLUDE_ASM("snd/mix/sfxrevc", MIXI_addbuffer);
#ifdef SKIP_ASM
// The original is hand-written assembly; this C++ does the same, checked against the assembly
// Adds source into dest, 16 words at a time, saturating. The original is assembly (the 128-bit paddsw).
extern "C" void MIXI_addbuffer(int count, const int* source, int* dest)
{
    do {
        for (int i = 0; i < 16; i++) {
            long long sum = static_cast<long long>(source[i]) + dest[i];
            if (sum > 0x7FFFFFFFLL) {
                sum = 0x7FFFFFFFLL;
            } else if (sum < -0x80000000LL) {
                sum = -0x80000000LL;
            }
            dest[i] = sum;
        }
        count -= 0x10;
        source += 16;
        dest += 16;
    } while (count > 0);
}
#endif

#ifdef SKIP_ASM
// The delay lines of the effect stages; as many as fit before sndfxnumdelays.
SNDFXDELAY sndfxdelaylines[11] = { { 0 } };
#endif
