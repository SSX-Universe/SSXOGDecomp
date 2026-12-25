#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern "C" int SFILTER_unpackpf(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
#endif

INCLUDE_ASM("snd/mix/suppf", SFILTER_unpackpfinit);
#ifdef SKIP_ASM
extern "C" void SFILTER_unpackpfinit(SFILTERNODE* node, UNPACKINITPARAMS* params)
{
    UNPACKPFSTATE* state = reinterpret_cast<UNPACKPFSTATE*>(node);

    state->sfn.filterfn = SFILTER_unpackpf;
    state->channel = SNDPKTPLAYI_voicetopackethandle(SNDDRV_getmastervoice(params->voice));
    state->platchan = SNDDRV_getsamplechan(params->voice);
    state->totalframes = -1;
    state->psample = 0;
    state->curframe = 0;
    state->bits16 = params->bits16;
    state->played = 0;
}
#endif

INCLUDE_ASM("snd/mix/suppf", SFILTER_unpackpf);
#ifdef SKIP_ASM
// 43.7%: same logic, checked against the assembly; register choice and instruction order differ
// Reads 16-bit PCM from a packet player's packets.
extern "C" int SFILTER_unpackpf(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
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
                    SNDI_memclear(out, frames * 4);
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
            SNDI_memcpy(out, state->psample + state->curframe, n * 2);
        }
        state->curframe += n;
        out += n;
        state->played += n;
        frames -= n;
    }
    return state->played;
}
#endif
