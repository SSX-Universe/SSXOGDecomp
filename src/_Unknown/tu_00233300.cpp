#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern "C" int SFILTER_rsf(SFILTERNODE* node, int frames, short* temp, short* out, int offset);

// A linear-interpolating resampler; positions and steps are 16.16.
struct RSFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ int step; // and its multiples
    /* 0x14 */ int step2;
    /* 0x18 */ int step3;
    /* 0x1C */ int step4;
    /* 0x20 */ unsigned int position; // the fraction left over
    /* 0x24 */ signed char primed;
    /* 0x25 */ signed char back; // samples of the history before the position
    /* 0x26 */ signed char taps; // samples of history kept
    /* 0x28 */ short history[4];
};
#endif

INCLUDE_ASM("_Unknown/tu_00233300", SFILTER_rsf);
#ifdef SKIP_ASM
inline void rsflinear(RSFSTATE* state, int frames, short* psrc, short* pdst)
{
    int i;
    unsigned int pos0;
    unsigned int pos1;
    unsigned int pos2;
    unsigned int pos3;
    unsigned int frac0;
    unsigned int frac1;
    unsigned int frac2;
    unsigned int frac3;
    int index0;
    int delta0;
    int delta1;
    int delta2;
    int delta3;

    for (i = 0; i < frames; i += 4) {
        pos0 = state->position;
        pos1 = state->position + state->step;
        pos2 = state->position + state->step2;
        pos3 = state->position + state->step3;
        frac0 = pos0 & 0xFFFF;
        frac1 = pos1 & 0xFFFF;
        frac2 = pos2 & 0xFFFF;
        frac3 = pos3 & 0xFFFF;
        index0 = pos0 >> 16;
        pos1 >>= 16;
        pos2 >>= 16;
        pos3 >>= 16;
        delta0 = psrc[index0 + 1] - psrc[index0];
        delta1 = psrc[pos1 + 1] - psrc[pos1];
        delta2 = psrc[pos2 + 1] - psrc[pos2];
        delta3 = psrc[pos3 + 1] - psrc[pos3];
        pdst[i] = psrc[index0] + (delta0 * frac0 >> 16);
        pdst[i + 1] = psrc[pos1] + (delta1 * frac1 >> 16);
        pdst[i + 2] = psrc[pos2] + (delta2 * frac2 >> 16);
        pdst[i + 3] = psrc[pos3] + (delta3 * frac3 >> 16);
        state->position += state->step4;
    }
}

// 98.3%: register choice: retail keeps the loop counter in t7, ours in a3
extern "C" int SFILTER_rsf(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    RSFSTATE* state = reinterpret_cast<RSFSTATE*>(node);
    short* psample = temp;
    short* pout = out;
    int result = 1;
    int need = frames;
    int i;

    if (state->step == 0x10000) {
        // no resampling: the source writes into the output
        if (!state->primed) {
            need += state->taps - state->back;
        } else {
            for (i = 0; i < state->taps - state->back; i++) {
                out[i] = state->history[i + state->back];
            }
            pout = out + (state->taps - state->back);
        }
        if (state->sfn.pfnnext != 0) {
            result = state->sfn.pfnnext->filterfn(state->sfn.pfnnext, need, temp, pout, state->sfn.requester);
        }
        if (!state->primed) {
            state->primed = 1;
            for (i = 0; i < state->taps; i++) {
                state->history[i] = pout[frames + i - state->back];
            }
        } else {
            for (i = 0; i < state->taps; i++) {
                state->history[i] = pout[frames + i - state->taps];
            }
        }
        return result < 1 ? result : frames;
    }

    need = static_cast<unsigned int>(state->step * frames + state->position) >> 16;
    if (!state->primed) {
        need += state->taps - state->back;
        for (i = 0; i < state->back; i++) {
            *psample++ = 0;
        }
    } else {
        for (i = 0; i < state->taps; i++) {
            psample[i] = state->history[i];
        }
        psample = temp + state->taps;
    }
    if (need > 0 && state->sfn.pfnnext != 0) {
        result = state->sfn.pfnnext->filterfn(state->sfn.pfnnext, need, out, psample, state->sfn.requester);
        if (result <= 0) {
            return result;
        }
    }
    if (state->primed) {
        psample -= state->taps - state->back;
    } else {
        state->primed = 1;
    }
    rsflinear(state, frames, psample, out);
    for (i = 0; i < state->taps; i++) {
        state->history[i] = psample[(state->position >> 16) + i - state->back];
    }
    state->position &= 0xFFFF;
    return frames;
}
#endif

INCLUDE_ASM("_Unknown/tu_00233300", SFILTER_rsfinit);
#ifdef SKIP_ASM
// Sets a resampler's node up; the higher quality keeps more history.
extern "C" void SFILTER_rsfinit(SFILTERNODE* node, int cpu, int highquality)
{
    RSFSTATE* state = reinterpret_cast<RSFSTATE*>(node);

    state->position = 0;
    state->sfn.filterfn = SFILTER_rsf;
    state->primed = 0;
    if (highquality == 1) {
        state->back = 1;
        state->taps = 4;
    } else {
        state->back = 0;
        state->taps = 2;
    }
    for (int i = 0; i < state->taps; i++) {
        state->history[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00233300", SFILTER_rsfsetpitch);
#ifdef SKIP_ASM
extern "C" void SFILTER_rsfsetpitch(SFILTERNODE* node, int pitch)
{
    RSFSTATE* state = reinterpret_cast<RSFSTATE*>(node);

    state->step4 = pitch << 2;
    state->step = pitch;
    state->step2 = pitch << 1;
    state->step3 = pitch + (pitch << 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00233300", MIXI_mixscaled);
#ifdef SKIP_ASM
// 0.9%: the original is hand-written assembly (MMI); this C++ does the same, checked against the assembly
// The original is assembly (MMI). Adds samples to a mix buffer at a gain with 7 bits below the point: one at a time
// until both are aligned and a multiple of 16 is left, then 16 at a time.
extern "C" void MIXI_mixscaled(int frames, const short* src, int* dest, float gain)
{
    short scaled = static_cast<int>(128.0f * gain);
    int count = frames & 0xFFFF;

    while ((count & 0xF) != 0 || (reinterpret_cast<int>(src) & 0xF) != 0 || (reinterpret_cast<int>(dest) & 0xF) != 0) {
        *dest++ += *src++ * scaled;
        if (--count <= 0) {
            return;
        }
    }
    do {
        for (int i = 0; i < 16; i++) {
            dest[i] += src[i] * scaled;
        }
        count -= 16;
        src += 16;
        dest += 16;
    } while (count > 0);
}
#endif
