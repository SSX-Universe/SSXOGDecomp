#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern "C" int func_00230790(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
#endif

INCLUDE_ASM("snd/mix/suplf", func_00230790);
#ifdef SKIP_ASM
// Reads looped 16-bit PCM.
extern "C" int func_00230790(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    UNPACKLFSTATE* state = reinterpret_cast<UNPACKLFSTATE*>(node);

    while (frames > 0) {
        int n = state->loopend - state->curframe + 1;

        if (frames < n) {
            n = frames;
        }
        if (state->bits16 != 0) {
            func_0022D7D0(out, state->psample + state->curframe, n * 2);
        }
        state->curframe += n;
        out += n;
        frames -= n;
        if (state->loopend < state->curframe) {
            state->curframe = state->loopstart;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/suplf", func_00230858);
#ifdef SKIP_ASM
extern "C" void func_00230858(SFILTERNODE* node, UNPACKINITPARAMS* params)
{
    UNPACKLFSTATE* state = reinterpret_cast<UNPACKLFSTATE*>(node);

    state->curframe = 0;
    state->sfn.filterfn = func_00230790;
    state->loopstart = params->sustainstart;
    state->psample = static_cast<const short*>(params->psample);
    state->loopend = params->sustainend;
    state->bits16 = params->bits16;
}
#endif
