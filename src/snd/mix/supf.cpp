#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern "C" {
int SFILTER_unpackf(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
int SFILTER_unpackfgetframe(UNPACKFSTATE* state);
}
#endif

INCLUDE_ASM("snd/mix/supf", SFILTER_unpackfinit);
#ifdef SKIP_ASM
extern "C" void SFILTER_unpackfinit(SFILTERNODE* node, UNPACKINITPARAMS* params)
{
    UNPACKFSTATE* state = reinterpret_cast<UNPACKFSTATE*>(node);

    state->curframe = 0;
    state->sfn.filterfn = SFILTER_unpackf;
    state->psample = static_cast<const short*>(params->psample);
    state->totalframes = params->totalframes;
    state->bits16 = params->bits16;
    params->unpackgetframe = reinterpret_cast<int (*)(void*)>(SFILTER_unpackfgetframe);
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
        SNDI_memclear(out + n, (frames - n) * 2);
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/supf", SFILTER_unpackfgetframe);
#ifdef SKIP_ASM
extern "C" int SFILTER_unpackfgetframe(UNPACKFSTATE* state)
{
    return state->curframe;
}
#endif
