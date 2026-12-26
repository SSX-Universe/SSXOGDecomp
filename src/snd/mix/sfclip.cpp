#include "common.h"

#ifdef SKIP_ASM
#include "snd_mix.h"

extern "C" int SFILTER_clip(SFILTERNODE* node, int frames, short* temp, short* out, int offset);

// Each value is kept eight times over, for vector instructions.
struct CLIPSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ short low[8];
    /* 0x20 */ short high[8];
    /* 0x30 */ short gain[8]; // 7 bits below the point
};
#endif

INCLUDE_ASM("snd/mix/sfclip", SFILTER_clip);
#ifdef SKIP_ASM
// Kept between the node's limits; state is the node.
#define CLAMP_SAMPLE(clipped, sample)       \
    if ((sample) > state->high[0]) {        \
        clipped = state->high[0];           \
    } else if ((sample) < state->low[0]) {  \
        clipped = state->low[0];            \
    } else {                                \
        clipped = (sample);                 \
    }

// All four lanes use entry 0, as in retail.
// Clamps the samples of the filter below and scales them back up, four at a time.
extern "C" int SFILTER_clip(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    CLIPSTATE* state = reinterpret_cast<CLIPSTATE*>(node);

    if (node->pfnnext != 0) {
        int result = node->pfnnext->filterfn(node->pfnnext, frames, out, temp, node->requester);

        if (result <= 0) {
            return result;
        }
    }
    const short* in = temp;
    short* to = out;

    for (int i = 0; i < frames; i += 4) {
        int x0, x1, x2, x3;
        short c0, c1, c2, c3;

        x0 = in[0];
        CLAMP_SAMPLE(c0, x0);
        x1 = in[1];
        CLAMP_SAMPLE(c1, x1);
        x2 = in[2];
        CLAMP_SAMPLE(c2, x2);
        x3 = in[3];
        CLAMP_SAMPLE(c3, x3);
        to[0] = c0 * state->gain[0] >> 7;
        to[1] = c1 * state->gain[0] >> 7;
        to[2] = c2 * state->gain[0] >> 7;
        to[3] = c3 * state->gain[0] >> 7;
        in += 4;
        to += 4;
    }
    return frames;
}
#endif

INCLUDE_ASM("snd/mix/sfclip", SFILTER_clipinit);
#ifdef SKIP_ASM
extern "C" void SFILTER_clipinit(SFILTERNODE* node)
{
    node->filterfn = SFILTER_clip;
}
#endif

INCLUDE_ASM("snd/mix/sfclip", SFILTER_clipsetlevel);
#ifdef SKIP_ASM
// Sets how much of the range is cut off, 1.15 fixed point, and the gain that brings what is left back to full
// range: 32700 is what the loudest sample becomes. The range and the gain are stored eight times, for a SIMD
// register.
extern "C" void SFILTER_clipsetlevel(SFILTERNODE* node, int level)
{
    CLIPSTATE* state = reinterpret_cast<CLIPSTATE*>(node);
    int amount = (level * 0x7D00) >> 15;
    int high = 0x7FFF - amount;

    state->low[0] = amount - 0x8000;
    state->high[0] = high;
    state->gain[0] = 0x3FDE00 / static_cast<short>(high);
    for (int i = 1; i < 8; i++) {
        state->low[i] = state->low[0];
        state->high[i] = state->high[0];
        state->gain[i] = state->gain[0];
    }
}
#endif
