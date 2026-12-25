#include "common.h"

#ifdef SKIP_ASM
#include "snd_mix.h"

extern "C" int func_002330E0(SFILTERNODE* node, int frames, short* temp, short* out, int offset);

// Each value is kept eight times over, for vector instructions.
struct CLIPSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ short low[8];
    /* 0x20 */ short high[8];
    /* 0x30 */ short gain[8]; // 7 bits below the point
};
#endif

INCLUDE_ASM("snd/mix/sfclip", func_002330E0);
#ifdef SKIP_ASM
// 42.4%: same calls as retail; how some values are loaded, stored or computed differs, and registers
// Clamps the samples of the filter below and scales them back up, four at a time.
extern "C" int func_002330E0(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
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
        for (int k = 0; k < 4; k++) {
            int x = in[k];

            if (state->high[0] < x) {
                x = state->high[0];
            } else if (x < state->low[0]) {
                x = state->low[0];
            }
            to[k] = (x * state->gain[0]) >> 7;
        }
        in += 4;
        to += 4;
    }
    return frames;
}
#endif

INCLUDE_ASM("snd/mix/sfclip", func_00233260);
#ifdef SKIP_ASM
extern "C" void func_00233260(SFILTERNODE* node)
{
    node->filterfn = func_002330E0;
}
#endif

INCLUDE_ASM("snd/mix/sfclip", func_00233270);
#ifdef SKIP_ASM
// 90.4%: same calls as retail; how some values are loaded, stored or computed differs, and registers
extern "C" void func_00233270(SFILTERNODE* node, int level)
{
    CLIPSTATE* state = reinterpret_cast<CLIPSTATE*>(node);
    int amount = (level * 0x7D00) >> 15;
    int high = 0x7FFF - amount;

    state->low[0] = amount - 0x8000;
    state->high[0] = high;
    state->gain[0] = 0x3FDE00 / static_cast<short>(high);
    for (int i = 0; i < 7; i++) {
        state->low[i + 1] = state->low[0];
        state->high[i + 1] = state->high[0];
        state->gain[i + 1] = state->gain[0];
    }
}
#endif
