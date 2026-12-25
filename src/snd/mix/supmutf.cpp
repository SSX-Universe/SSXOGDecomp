#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern "C" {
int func_002302E0(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
int func_00230460(UNPACKMUTSTATE* state);
}

// The converter's filter function takes the decoder's floats.
typedef int (*CONVERTFN)(SFILTERNODE* node, int frames, float* src, short* out, int offset);
#endif

INCLUDE_ASM("snd/mix/supmutf", func_00230278);
#ifdef SKIP_ASM
// 86.5%: same logic, checked against the assembly; register choice and instruction order differ
extern "C" void func_00230278(SFILTERNODE* node, UNPACKINITPARAMS* params)
{
    UNPACKMUTSTATE* state = reinterpret_cast<UNPACKMUTSTATE*>(node);

    func_00231CE0(params->psample, &state->decoder);
    state->bufframes = 0;
    state->curframe = 0;
    state->convert.pfnnext = 0;
    params->unpackgetframe = reinterpret_cast<int (*)(void*)>(func_00230460);
    state->sfn.filterfn = func_002302E0;
    state->totalframes = params->totalframes;
    func_00232A10(&state->convert);
}
#endif

INCLUDE_ASM("snd/mix/supmutf", func_002302E0);
#ifdef SKIP_ASM
// 89.4%: same logic, checked against the assembly; register choice and instruction order differ
// Decodes speech, clearing what lies past the end of the sample; -1 once it has ended.
extern "C" int func_002302E0(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    UNPACKMUTSTATE* state = reinterpret_cast<UNPACKMUTSTATE*>(node);

    if (static_cast<unsigned int>(state->curframe) >= static_cast<unsigned int>(state->totalframes)) {
        return -1;
    }
    state->curframe += frames;
    int silent = state->curframe - state->totalframes;
    if (silent <= 0) {
        silent = 0;
    } else {
        frames -= silent;
    }
    int n = state->bufframes;
    if (frames < n) {
        n = frames;
    }
    reinterpret_cast<CONVERTFN>(state->convert.filterfn)(&state->convert, n, &state->samples[432 - state->bufframes],
                                                         out, 0);
    frames -= n;
    out += n;
    state->bufframes -= n;
    while (frames > 0) {
        func_00231EF8(&state->decoder, 0);
        n = frames > 432 ? 432 : frames;
        state->bufframes = 432;
        reinterpret_cast<CONVERTFN>(state->convert.filterfn)(&state->convert, n, state->samples, out, 0);
        frames -= n;
        out += n;
        state->bufframes -= n;
    }
    while (silent > 0) {
        *out++ = 0;
        silent--;
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/supmutf", func_00230460);
#ifdef SKIP_ASM
extern "C" int func_00230460(UNPACKMUTSTATE* state)
{
    return state->curframe;
}
#endif
