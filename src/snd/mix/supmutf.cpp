#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern "C" {
int SFILTER_unpackmtf(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
int SFILTER_unpackgetframemtf(UNPACKMUTSTATE* state);
}

// The converter's filter function takes the decoder's floats.
typedef int (*CONVERTFN)(SFILTERNODE* node, int frames, float* src, short* out, int offset);
#endif

INCLUDE_ASM("snd/mix/supmutf", SFILTER_unpackmtfinit);
#ifdef SKIP_ASM
extern "C" void SFILTER_unpackmtfinit(SFILTERNODE* node, UNPACKINITPARAMS* params)
{
    UNPACKMUTSTATE* state = reinterpret_cast<UNPACKMUTSTATE*>(node);
    MUT_initdecoder(params->psample, &state->decoder);
    state->sfn.filterfn = SFILTER_unpackmtf;
    state->totalframes = params->totalframes;
    state->bufframes = 0;
    state->curframe = 0;
    state->convert.pfnnext = 0;
    params->unpackgetframe = reinterpret_cast<int (*)(void*)>(SFILTER_unpackgetframemtf);
    SFILTER_ft16init(&state->convert);
}
#endif

INCLUDE_ASM("snd/mix/supmutf", SFILTER_unpackmtf);
#ifdef SKIP_ASM
// Decodes speech, clearing what lies past the end of the sample; -1 once it has ended.
extern "C" int SFILTER_unpackmtf(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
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
    int first = 432 - state->bufframes;
    float* from = &state->samples[first];
    reinterpret_cast<CONVERTFN>(state->convert.filterfn)(&state->convert, n, from, out, 0);
    // No effect: nothing reads the two again, and the test is gone from the compiled code. It is here only for the
    // match: it ends the block at the call, so the first scheduling leaves the arguments in their own order.
    if (silent > 0) {
        first = 0;
        from = 0;
    }
    frames -= n;
    out += n;
    state->bufframes -= n;
    while (frames > 0) {
        MUT_decodeframe(&state->decoder, 0);
        state->bufframes = 432;
        n = state->bufframes; // read back, as retail keeps the 432 in a register of its own
        if (frames < n) {
            n = frames;
        }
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

INCLUDE_ASM("snd/mix/supmutf", SFILTER_unpackgetframemtf);
#ifdef SKIP_ASM
extern "C" int SFILTER_unpackgetframemtf(UNPACKMUTSTATE* state)
{
    return state->curframe;
}
#endif
