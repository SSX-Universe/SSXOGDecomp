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
// 74.4%: same logic, checked against the assembly (all four lanes use entry 0, as in retail); register use differs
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
        int x0 = in[0];
        if (state->high[0] < x0) {
            x0 = state->high[0];
        } else if (x0 < state->low[0]) {
            x0 = state->low[0];
        }
        int x1 = in[1];
        if (state->high[0] < x1) {
            x1 = state->high[0];
        } else if (x1 < state->low[0]) {
            x1 = state->low[0];
        }
        int x2 = in[2];
        if (state->high[0] < x2) {
            x2 = state->high[0];
        } else if (x2 < state->low[0]) {
            x2 = state->low[0];
        }
        int x3 = in[3];
        if (state->high[0] < x3) {
            x3 = state->high[0];
        } else if (x3 < state->low[0]) {
            x3 = state->low[0];
        }
        to[0] = (x0 * state->gain[0]) >> 7;
        to[1] = (x1 * state->gain[0]) >> 7;
        to[2] = (x2 * state->gain[0]) >> 7;
        to[3] = (x3 * state->gain[0]) >> 7;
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
// 96.3%: same logic, checked against the assembly; register choice and instruction order differ
extern "C" void SFILTER_clipsetlevel(SFILTERNODE* node, int level)
{
    CLIPSTATE* state = reinterpret_cast<CLIPSTATE*>(node);
    int amount = (level * 0x7D00) >> 15;
    int high = 0x7FFF - amount;

    state->low[0] = amount - 0x8000;
    state->high[0] = high;
    state->gain[0] = 0x3FDE00 / static_cast<short>(high);
    for (int i = 6, j = 0; i >= 0; i--, j++) {
        state->low[j + 1] = state->low[0];
        state->high[j + 1] = state->high[0];
        state->gain[j + 1] = state->gain[0];
    }
}
#endif
