#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern "C" {
int SFILTER_unpackf(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
int func_00230788(UNPACKFSTATE* state);
}
#endif

INCLUDE_ASM("snd/mix/supf", func_00230678);
#ifdef SKIP_ASM
// 98.4%: registers and instruction order (behaviour_diff.py lists no difference)
extern "C" void func_00230678(SFILTERNODE* node, UNPACKINITPARAMS* params)
{
    UNPACKFSTATE* state = reinterpret_cast<UNPACKFSTATE*>(node);

    state->curframe = 0;
    state->sfn.filterfn = SFILTER_unpackf;
    state->psample = static_cast<const short*>(params->psample);
    state->totalframes = params->totalframes;
    params->unpackgetframe = reinterpret_cast<int (*)(void*)>(func_00230788);
    state->bits16 = params->bits16;
}
#endif

INCLUDE_ASM("snd/mix/supf", SFILTER_unpackf);
#ifdef SKIP_ASM
// Reads 16-bit PCM, clearing what lies past the end of the sample; -1 once it has ended.
extern "C" int SFILTER_unpackf(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    UNPACKFSTATE* state = reinterpret_cast<UNPACKFSTATE*>(node);
    unsigned int curframe = state->curframe;

    if (curframe >= state->totalframes) {
        return -1;
    }
    state->curframe = curframe + frames;
    if (curframe + frames < state->totalframes) {
        if (state->bits16 != 0) {
            SNDI_memcpy(out, state->psample + curframe, frames * 2);
        }
    } else {
        int n = state->totalframes - curframe;

        if (state->bits16 != 0) {
            SNDI_memcpy(out, state->psample + curframe, n * 2);
        }
        func_0022D8C8(out + n, (frames - n) * 2);
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/supf", func_00230788);
#ifdef SKIP_ASM
extern "C" int func_00230788(UNPACKFSTATE* state)
{
    return state->curframe;
}
#endif
