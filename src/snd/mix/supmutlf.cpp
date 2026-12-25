#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern "C" int SFILTER_unpackmtpf(SFILTERNODE* node, int frames, short* temp, short* out, int offset);

typedef int (*CONVERTFN)(SFILTERNODE* node, int frames, float* src, short* out, int offset);
#endif

INCLUDE_ASM("snd/mix/supmutlf", SFILTER_unpackmtpf);
#ifdef SKIP_ASM
// 0.0%: same logic, checked against the assembly; register choice and instruction order differ
// Decodes speech from a packet player's packets. A packet starts with a flag: a new stream, or more of the last one.
extern "C" int SFILTER_unpackmtpf(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    UNPACKMUTPSTATE* state = reinterpret_cast<UNPACKMUTPSTATE*>(node);

    if (state->played != 0) {
        SNDPKTPLAYI_freeframes(state->channel, state->platchan, state->played);
        state->played = 0;
    }
    while (frames > 0) {
        if (state->curframe >= state->totalframes) {
            const unsigned char* packet =
                reinterpret_cast<const unsigned char*>(SNDPKTPLAYI_get(state->channel, state->platchan,
                                                                  &state->totalframes));

            state->curframe = 0;
            state->psamples = packet;
            if (packet == 0) {
                if (state->played != 0) {
                    SNDI_memclear(out, frames * 4);
                }
                state->totalframes = 0;
                break;
            }
            if (packet[0] != 0) {
                state->bufframes = 0;
                MUT_initdecoder(packet + 1, &state->decoder);
            } else {
                state->decoder.bitcount = 8;
                state->decoder.src = packet + 2;
                state->decoder.bits = packet[1];
            }
        }
        if (state->bufframes == 0) {
            MUT_decodeframe(&state->decoder, 0);
            state->bufframes = 432;
        }
        int n = state->totalframes - state->curframe;
        if (frames < n) {
            n = frames;
        }
        if (state->bufframes < n) {
            n = state->bufframes;
        }
        reinterpret_cast<CONVERTFN>(state->convert.filterfn)(&state->convert, n,
                                                             &state->samples[432 - state->bufframes], out, 0);
        frames -= n;
        out += n;
        state->curframe += n;
        state->bufframes -= n;
        state->played += n;
    }
    return state->played;
}
#endif

INCLUDE_ASM("snd/mix/supmutlf", SFILTER_unpackmtpfinit);
#ifdef SKIP_ASM
extern "C" void SFILTER_unpackmtpfinit(SFILTERNODE* node, UNPACKINITPARAMS* params)
{
    UNPACKMUTPSTATE* state = reinterpret_cast<UNPACKMUTPSTATE*>(node);

    state->sfn.filterfn = SFILTER_unpackmtpf;
    state->channel = SNDPKTPLAYI_voicetopackethandle(SNDDRV_getmastervoice(params->voice));
    int platchan = SNDDRV_getsamplechan(params->voice);
    state->psamples = 0;
    state->totalframes = 0;
    state->curframe = 0;
    state->bufframes = 0;
    state->played = 0;
    state->convert.pfnnext = 0;
    state->platchan = platchan;
    SFILTER_ft16init(&state->convert);
}
#endif
