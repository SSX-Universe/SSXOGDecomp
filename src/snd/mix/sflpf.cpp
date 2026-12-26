#include "common.h"

#ifdef SKIP_ASM
#include "snd_mix.h"

extern "C" {
int SFILTER_lpfRC(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
void SNDI_lpfRC(void* state, int frames, short* data);
int SFILTER_highpass(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
double tan(double x);
double libm__sqrt(double x);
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

// The loop is a goto inside a for that runs once: only so does the compiler reload the history each time round and
// still align the loop, as retail does.
static inline void runbiquad(BIQUAD* filter, int frames, const short* in, short* out)
{
    int i = 0;

    for (; i < frames;) {
        float b0 = filter->b0;
        float b1 = filter->b1;
        float b2 = filter->b2;
        float a1 = filter->a1;
        float a2 = filter->a2;
    loop:
        float x1 = filter->x1;
        float y1 = filter->y1;
        float y = b0 * static_cast<float>(in[i]) + b1 * x1 + b2 * filter->x2 - a1 * y1 - a2 * filter->y2;
        int sample = static_cast<int>(y);

        out[i] = sample;
        filter->x2 = x1;
        filter->x1 = in[i];
        filter->y2 = y1;
        filter->y1 = static_cast<short>(sample);
        if (++i < frames) {
            goto loop;
        }
        break;
    }
}
#endif

INCLUDE_ASM("snd/mix/sflpf", SFILTER_createLPFRC);
#ifdef SKIP_ASM
// Sets a low-pass filter's node up.
extern "C" void SFILTER_createLPFRC(SFILTERNODE* node)
{
    LOWPASSSTATE* state = reinterpret_cast<LOWPASSSTATE*>(node);

    state->sfn.filterfn = SFILTER_lpfRC;
    state->process = SNDI_lpfRC;
    state->last = 0;
}
#endif

INCLUDE_ASM("snd/mix/sflpf", SFILTER_modifyLPFRC);
#ifdef SKIP_ASM
// Sets the share of each new sample in the output, up to 1.0 for no filtering. The rest is the last output's.
extern "C" void SFILTER_modifyLPFRC(SFILTERNODE* node, float cutoff)
{
    LOWPASSSTATE* state = reinterpret_cast<LOWPASSSTATE*>(node);
    int gain = static_cast<int>(cutoff * 32768.0f);

    int rest = 0x8000 - gain;

    state->gain = gain;
    state->lastgain = rest;
}
#endif

INCLUDE_ASM("snd/mix/sflpf", SFILTER_lpfRC);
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

INCLUDE_ASM("snd/mix/sflpf", SNDI_lpfRC);
#ifdef SKIP_ASM
// The low-pass itself: a one-pole filter, in place.
extern "C" void SNDI_lpfRC(void* state, int frames, short* data)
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

INCLUDE_ASM("snd/mix/sflpf", SFILTER_highpass);
#ifdef SKIP_ASM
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
        if (state->biquad.step < 0.0f) {
            if (state->biquad.current < state->biquad.cutoff) {
                state->biquad.current = state->biquad.cutoff;
            }
        } else if (state->biquad.cutoff < state->biquad.current) {
            state->biquad.current = state->biquad.cutoff;
        }
        float k = static_cast<float>(tan(state->biquad.current * 3.14159265f));
        float k2 = k * k;
        float scale = 1.0f / (static_cast<float>(libm__sqrt(2.0)) * k + 1.0f + k2);
        float a1 = (k2 - 1.0f + (k2 - 1.0f)) * scale;

        state->biquad.b2 = scale;
        state->biquad.a1 = a1;
        state->biquad.b1 = scale * -2.0f;
        state->biquad.b0 = scale;
        state->biquad.a2 = (1.0f - static_cast<float>(libm__sqrt(2.0)) * k + k2) * state->biquad.b0;
    }
    runbiquad(&state->biquad, frames, temp, out);
    return frames;
}
#endif

INCLUDE_ASM("snd/mix/sflpf", SFILTER_highpassinit);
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

INCLUDE_ASM("snd/mix/sflpf", SFILTER_highpasscutoff);
#ifdef SKIP_ASM
// Sets the cutoff frequency, 0.49 of the sample rate at most. The filter moves there in steps of 0.1.
extern "C" void SFILTER_highpasscutoff(SFILTERNODE* node, int cutoff, int samplerate)
{
    HIGHPASSSTATE* state = reinterpret_cast<HIGHPASSSTATE*>(node);

    state->biquad.cutoff = static_cast<float>(cutoff) / static_cast<float>(samplerate);
    if (0.49f < state->biquad.cutoff) {
        state->biquad.cutoff = 0.49f;
    }
    if (state->biquad.cutoff > state->biquad.current) {
        state->biquad.step = 0.1f;
    } else {
        state->biquad.step = -0.1f;
    }
}
#endif

INCLUDE_ASM("snd/mix/sflpf", SFILTER_biquad);
#ifdef SKIP_ASM
// The biquad on its own.
extern "C" void SFILTER_biquad(BIQUAD* filter, int frames, const short* in, short* out)
{
    runbiquad(filter, frames, in, out);
}
#endif
