#include "common.h"

#ifdef SKIP_ASM
#include "snd_mix.h"

typedef int quad __attribute__((mode(TI)));

extern "C" {
int SFILTER_lpfRC(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
void SFILTER_lpfRCprocess(void* state, int frames, short* data);
int SFILTER_highpass(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
double func_002520B8(double x); // tan
double func_002521D0(double x); // sqrt
}

struct LOWPASSSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ short last;
    /* 0x12 */ char Unknown12[2];
    /* 0x14 */ unsigned short lastgain; // 15-bit fractions
    /* 0x16 */ unsigned short gain;
    /* 0x18 */ void (*process)(void* state, int frames, short* data);
};

// A second-order section: y = b0 x + b1 x1 + b2 x2 - a1 y1 - a2 y2.
struct BIQUAD {
    /* 0x00 */ float cutoff; // a fraction of the sample rate, and the one in use
    /* 0x04 */ float current;
    /* 0x08 */ float step;
    /* 0x0C */ float b0;
    /* 0x10 */ float b1;
    /* 0x14 */ float b2;
    /* 0x18 */ float a1;
    /* 0x1C */ float a2;
    /* 0x20 */ float x1;
    /* 0x24 */ float x2;
    /* 0x28 */ float y1;
    /* 0x2C */ float y2;
};

struct HIGHPASSSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ BIQUAD biquad;
};

static inline void runbiquad(BIQUAD* filter, int frames, const short* in, short* out)
{
    float b0 = filter->b0;
    float b1 = filter->b1;
    float b2 = filter->b2;
    float a1 = filter->a1;
    float a2 = filter->a2;

    for (int i = 0; i < frames; i++) {
        float x1 = filter->x1;
        float y1 = filter->y1;
        float y = b0 * static_cast<float>(in[i]) + b1 * x1 + b2 * filter->x2 - a1 * y1 - a2 * filter->y2;
        short sample = static_cast<int>(y);

        filter->x2 = x1;
        out[i] = sample;
        filter->y2 = y1;
        filter->y1 = sample;
        filter->x1 = in[i];
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00232A94", MIXI_convertfloatto16);
#ifdef SKIP_ASM
// 0.0%: the original is hand-written assembly; this C++ does the same, checked against the assembly
// The original is assembly. Clamps floats to 16 bits: the odd ones one at a time, then four at a time, at least four.
extern "C" void MIXI_convertfloatto16(int count, const float* src, short* dest)
{
    for (int odd = count & 3; odd > 0; odd--, count--) {
        float x = *src++;

        x = x < -32768.0f ? -32768.0f : x;
        x = x > 32767.0f ? 32767.0f : x;
        *dest++ = static_cast<int>(x);
    }
    do {
        for (int i = 0; i < 4; i++) {
            float x = src[i];

            x = x < -32768.0f ? -32768.0f : x;
            x = x > 32767.0f ? 32767.0f : x;
            dest[i] = static_cast<int>(x);
        }
        src += 4;
        dest += 4;
        count -= 4;
    } while (count > 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00232A94", MIXI_convertmixto16);
#ifdef SKIP_ASM
// 0.0%: the original is hand-written assembly; this C++ does the same, checked against the assembly
// The original is assembly (MMI). Turns mix samples into 16 bits, 16 at a time: drops the 7 fraction bits and clamps.
extern "C" void MIXI_convertmixto16(int frames, const int* src, short* dest)
{
    do {
        for (int i = 0; i < 16; i++) {
            int x = src[i] >> 7;

            if (x > 0x7FFF) {
                x = 0x7FFF;
            }
            if (x < -0x8000) {
                x = -0x8000;
            }
            dest[i] = x;
        }
        frames -= 16;
        src += 16;
        dest += 16;
    } while (frames > 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00232A94", SFILTER_createLPFRC);
#ifdef SKIP_ASM
// Sets a low-pass filter's node up.
extern "C" void SFILTER_createLPFRC(SFILTERNODE* node)
{
    LOWPASSSTATE* state = reinterpret_cast<LOWPASSSTATE*>(node);

    state->sfn.filterfn = SFILTER_lpfRC;
    state->process = SFILTER_lpfRCprocess;
    state->last = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00232A94", SFILTER_modifyLPFRC);
#ifdef SKIP_ASM
extern "C" void SFILTER_modifyLPFRC(SFILTERNODE* node, float cutoff)
{
    LOWPASSSTATE* state = reinterpret_cast<LOWPASSSTATE*>(node);
    int gain = static_cast<int>(cutoff * 32768.0f);

    int rest = 0x8000 - gain;

    state->gain = gain;
    state->lastgain = rest;
}
#endif

INCLUDE_ASM("_Unknown/tu_00232A94", SFILTER_lpfRC);
#ifdef SKIP_ASM
extern "C" int SFILTER_lpfRC(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    LOWPASSSTATE* state = reinterpret_cast<LOWPASSSTATE*>(node);

    if (node->pfnnext != 0) {
        int result = node->pfnnext->filterfn(node->pfnnext, frames, out, temp, node->requester);

        if (result <= 0) {
            return result;
        }
    }
    SNDI_memcpy(out, temp, frames * 2);
    state->process(&state->last, frames, out);
    return frames;
}
#endif

INCLUDE_ASM("_Unknown/tu_00232A94", SFILTER_lpfRCprocess);
#ifdef SKIP_ASM
// The low-pass itself: a one-pole filter, in place.
extern "C" void SFILTER_lpfRCprocess(void* state, int frames, short* data)
{
    short* values = static_cast<short*>(state);

    for (int i = 0; i < frames; i++) {
        int y = (values[0] * static_cast<unsigned short>(values[2]) +
                 static_cast<unsigned short>(values[3]) * data[i]) >>
                15;

        values[0] = y;
        data[i] = y;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00232A94", SFILTER_highpass);
#ifdef SKIP_ASM
// 79.1%: same logic, checked against the assembly; register choice and instruction order differ
// Members are reached through state, not a BIQUAD pointer, as retail's offsets are. Still different: the inlined
// filter loop, where retail reloads the history from memory each time round. Flags tried on the unit (-O1, -O3,
// -fno-strict-aliasing, the scheduling, loop and gcse switches) don't give it.
// The high-pass filter: a Butterworth section whose cutoff moves towards the one asked for a step a slice.
extern "C" int SFILTER_highpass(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    HIGHPASSSTATE* state = reinterpret_cast<HIGHPASSSTATE*>(node);

    if (node->pfnnext != 0) {
        int result = node->pfnnext->filterfn(node->pfnnext, frames, out, temp, node->requester);

        if (result <= 0) {
            return result;
        }
    }
    if (state->biquad.current != state->biquad.cutoff) {
        state->biquad.current += state->biquad.step;
        if (state->biquad.step < 0.0f ? state->biquad.current < state->biquad.cutoff : state->biquad.cutoff < state->biquad.current) {
            state->biquad.current = state->biquad.cutoff;
        }
        float k = static_cast<float>(func_002520B8(state->biquad.current * 3.14159265f));
        float k2 = k * k;
        float scale = 1.0f / (static_cast<float>(func_002521D0(2.0)) * k + 1.0f + k2);
        float a1 = (k2 - 1.0f + (k2 - 1.0f)) * scale;

        state->biquad.b0 = scale;
        state->biquad.b2 = scale;
        state->biquad.a1 = a1;
        state->biquad.b1 = scale * -2.0f;
        state->biquad.a2 = (1.0f - static_cast<float>(func_002521D0(2.0)) * k + k2) * state->biquad.b0;
    }
    runbiquad(&state->biquad, frames, temp, out);
    return frames;
}
#endif

INCLUDE_ASM("_Unknown/tu_00232A94", SFILTER_highpassinit);
#ifdef SKIP_ASM
// Sets a high-pass filter's node up.
extern "C" void SFILTER_highpassinit(SFILTERNODE* node)
{
    HIGHPASSSTATE* state = reinterpret_cast<HIGHPASSSTATE*>(node);

    state->sfn.filterfn = SFILTER_highpass;
    state->biquad.x1 = 0;
    state->biquad.x2 = 0;
    state->biquad.y1 = 0;
    state->biquad.y2 = 0;
    state->biquad.current = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00232A94", SFILTER_highpasscutoff);
#ifdef SKIP_ASM
// 96.5%: same logic, checked against the assembly; register choice and instruction order differ
extern "C" void SFILTER_highpasscutoff(SFILTERNODE* node, int cutoff, int samplerate)
{
    HIGHPASSSTATE* state = reinterpret_cast<HIGHPASSSTATE*>(node);

    state->biquad.cutoff = static_cast<float>(cutoff) / static_cast<float>(samplerate);
    if (0.49f < state->biquad.cutoff) {
        state->biquad.cutoff = 0.49f;
    }
    if (state->biquad.current < state->biquad.cutoff) {
        state->biquad.step = 0.1f;
    } else {
        state->biquad.step = -0.1f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00232A94", SFILTER_biquad);
#ifdef SKIP_ASM
// 52.2%: same logic, checked against the assembly; register choice and instruction order differ
// The biquad on its own.
extern "C" void SFILTER_biquad(BIQUAD* filter, int frames, const short* in, short* out)
{
    runbiquad(filter, frames, in, out);
}
#endif
