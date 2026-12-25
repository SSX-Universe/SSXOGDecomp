#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern "C" int func_00233300(SFILTERNODE* node, int frames, short* temp, short* out, int offset);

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

INCLUDE_ASM("_Unknown/tu_00233300", func_00233300);
#ifdef SKIP_ASM
// 68.8%: same calls as retail; how some values are loaded, stored or computed differs, and registers
extern "C" int func_00233300(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    RSFSTATE* state = reinterpret_cast<RSFSTATE*>(node);
    SFILTERNODE* next = node->pfnnext;
    int i;
    int result = 1;

    if (state->step == 0x10000) {
        // no resampling: the source writes into the output
        short* dest = out;
        int count = frames;

        if (state->primed == 0) {
            count = frames + (state->taps - state->back);
        } else {
            for (i = 0; i < state->taps - state->back; i++) {
                out[i] = state->history[state->back + i];
            }
            dest = out + (state->taps - state->back);
        }
        if (next != 0) {
            result = next->filterfn(next, count, temp, dest, node->requester);
        }
        if (state->primed == 0) {
            state->primed = 1;
            for (i = 0; i < state->taps; i++) {
                state->history[i] = dest[frames - state->back + i];
            }
        } else {
            for (i = 0; i < state->taps; i++) {
                state->history[i] = dest[frames - state->taps + i];
            }
        }
        return result < 1 ? result : frames;
    }

    short* source = temp;
    unsigned int position = state->position;
    int count = (state->step * frames + position) >> 16;

    if (state->primed == 0) {
        count += state->taps - state->back;
        for (i = 0; i < state->back; i++) {
            *source++ = 0;
        }
    } else {
        for (i = 0; i < state->taps; i++) {
            source[i] = state->history[i];
        }
        source += state->taps;
    }
    if (count > 0 && next != 0) {
        result = next->filterfn(next, count, out, source, node->requester);
        if (result <= 0) {
            return result;
        }
    }
    if (state->primed != 0) {
        source -= state->taps - state->back;
    } else {
        state->primed = 1;
    }
    position = state->position;
    for (i = 0; i < frames; i += 4) {
        unsigned int at[4];

        at[0] = position;
        at[1] = position + state->step;
        at[2] = position + state->step2;
        at[3] = position + state->step3;
        for (int k = 0; k < 4; k++) {
            const short* sample = source + (at[k] >> 16);
            int difference = (sample[1] - sample[0]) * static_cast<int>(at[k] & 0xFFFF);

            out[i + k] = static_cast<unsigned short>(sample[0]) + (static_cast<unsigned int>(difference) >> 16);
        }
        position += state->step4;
        state->position = position;
    }
    for (i = 0; i < state->taps; i++) {
        state->history[i] = source[static_cast<int>(position >> 16) + i - state->back];
    }
    state->position = position & 0xFFFF;
    return frames;
}
#endif

INCLUDE_ASM("_Unknown/tu_00233300", func_00233790);
#ifdef SKIP_ASM
// Sets a resampler's node up; the higher quality keeps more history.
extern "C" void func_00233790(SFILTERNODE* node, int cpu, int highquality)
{
    RSFSTATE* state = reinterpret_cast<RSFSTATE*>(node);

    state->position = 0;
    state->sfn.filterfn = func_00233300;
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

INCLUDE_ASM("_Unknown/tu_00233300", func_00233800);
#ifdef SKIP_ASM
// 95.8%: registers and instruction order (behaviour_diff.py lists no difference)
extern "C" void func_00233800(SFILTERNODE* node, int pitch)
{
    RSFSTATE* state = reinterpret_cast<RSFSTATE*>(node);

    state->step4 = pitch << 2;
    state->step3 = pitch + (pitch << 1);
    state->step = pitch;
    state->step2 = pitch << 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00233300", func_00233820);
#ifdef SKIP_ASM
// 0.9%: the original is hand-written assembly; this C++ has the same behaviour
// The original is assembly (MMI). Adds samples to a mix buffer at a gain with 7 bits below the point: one at a time
// until both are aligned and a multiple of 16 is left, then 16 at a time.
extern "C" void func_00233820(int frames, const short* src, int* dest, float gain)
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
