#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern "C" int func_00230908(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
#endif

INCLUDE_ASM("snd/mix/suppf", func_00230890);
#ifdef SKIP_ASM
// 83.3%: registers and instruction order (behaviour_diff.py lists no difference)
extern "C" void func_00230890(SFILTERNODE* node, UNPACKINITPARAMS* params)
{
    UNPACKPFSTATE* state = reinterpret_cast<UNPACKPFSTATE*>(node);

    state->sfn.filterfn = func_00230908;
    state->channel = func_00234218(func_00234168(params->voice));
    state->platchan = func_00234198(params->voice);
    state->totalframes = -1;
    state->psample = 0;
    state->curframe = 0;
    state->played = 0;
    state->bits16 = params->bits16;
}
#endif

INCLUDE_ASM("snd/mix/suppf", func_00230908);
#ifdef SKIP_ASM
// 43.7%: same calls as retail; how some values are loaded, stored or computed differs, and registers
// Reads 16-bit PCM from a packet player's packets.
extern "C" int func_00230908(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    UNPACKPFSTATE* state = reinterpret_cast<UNPACKPFSTATE*>(node);
    int packetframes;

    if (state->played != 0) {
        SNDPKTPLAYI_freeframes(state->channel, state->platchan, state->played);
        state->played = 0;
    }
    while (frames > 0) {
        if (state->curframe >= state->totalframes) {
            state->psample =
                reinterpret_cast<const short*>(SNDPKTPLAYI_get(state->channel, state->platchan, &packetframes));
            if (state->psample == 0) {
                if (state->played != 0) {
                    func_0022D8C8(out, frames * 4);
                }
                break;
            }
            state->curframe = 0;
            state->totalframes = packetframes;
        }
        int n = state->totalframes - state->curframe;

        if (frames < n) {
            n = frames;
        }
        if (state->bits16 != 0) {
            func_0022D7D0(out, state->psample + state->curframe, n * 2);
        }
        state->curframe += n;
        out += n;
        state->played += n;
        frames -= n;
    }
    return state->played;
}
#endif
