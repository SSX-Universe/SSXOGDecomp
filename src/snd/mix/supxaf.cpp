#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern int kXaPredictors[4]; // the XA coefficient pairs, two 16-bit values each

extern "C" {
int SFILTER_unpackxaf(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
int SFILTER_unpackgetframexaf(UNPACKXASTATE* state);
int SFILTER_unpackxalfloop(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
int SFILTER_unpackxalf(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
int SFILTER_unpackxapf(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxaf);
#ifdef SKIP_ASM
// Decodes XA played once, keeping what the last block gives beyond the request; -1 once the sample has ended.
extern "C" int SFILTER_unpackxaf(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    UNPACKXASTATE* state = reinterpret_cast<UNPACKXASTATE*>(node);
    int i;
    int left;
    int n;

    if (state->curframe >= state->totalframes) {
        return -1;
    }
    state->xa.dest = out;
    if (frames <= state->buffered) {
        for (i = 0; i < frames; i++) {
            *state->xa.dest = state->buffer[i];
            state->xa.dest++;
        }
        for (n = 0; i < state->buffered; n++, i++) {
            state->buffer[n] = state->buffer[i];
        }
        state->buffered = n;
    } else {
        for (i = 0; i < state->buffered; i++) {
            *state->xa.dest = state->buffer[i];
            state->xa.dest++;
        }
        frames -= state->buffered;
        left = state->totalframes - state->curframe;
        if (left < 0) {
            left = 0;
        }
        if (frames < left) {
            n = frames;
        } else {
            n = left;
        }
        state->xa.frames = n;
        state->xa.src = state->psample + state->curframe * 15 / 28;
        state->decode(&state->xa);
        state->curframe += n;
        state->curframe -= state->xa.frames;
        if (left == n) {
            frames -= n;
            frames -= state->curframe - state->totalframes;
            while (frames > 0) {
                *state->xa.dest = 0;
                state->xa.dest++;
                frames--;
            }
        } else {
            frames = state->xa.frames;
            for (i = 0; frames < 0; frames++, i++) {
                state->buffer[i] = state->xa.dest[frames];
            }
            state->buffered = i;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxafinit);
#ifdef SKIP_ASM
extern "C" void SFILTER_unpackxafinit(SFILTERNODE* node, UNPACKINITPARAMS* params)
{
    UNPACKXASTATE* state = reinterpret_cast<UNPACKXASTATE*>(node);

    state->sfn.filterfn = SFILTER_unpackxaf;
    state->psample = static_cast<const unsigned char*>(params->psample);
    state->totalframes = params->totalframes;
    state->curframe = 0;
    state->buffered = 0;
    state->xa.history[0] = 0;
    state->xa.history[1] = 0;
    params->unpackgetframe = reinterpret_cast<int (*)(void*)>(SFILTER_unpackgetframexaf);
    state->decode = SNDI_decodexa;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackgetframexaf);
#ifdef SKIP_ASM
extern "C" int SFILTER_unpackgetframexaf(UNPACKXASTATE* state)
{
    return state->curframe;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxalfloop);
#ifdef SKIP_ASM
// Decodes XA inside the loop: at its end the rest of the block is buffered, the history of the loop's start restored
// and the part of that block from the start on buffered too.
extern "C" int SFILTER_unpackxalfloop(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    UNPACKXALSTATE* state = reinterpret_cast<UNPACKXALSTATE*>(node);
    short block[28 + 2];
    short* psaved;
    short* pframe;
    int n;
    int kept;
    int over;
    int i;

    state->xa.dest = out;
    while (frames > 0) {
        if (state->buffered != 0) {
            n = SFILTER_takeframes(state->buffered, state->buffer, frames, &state->xa.dest);
            frames -= n;
            state->buffered -= n;
        } else if (state->curframe + 28 - 1 < state->loopend) {
            state->xa.frames = 28;
            state->xa.src = state->psample + state->curframe * 15 / 28;
            frames -= 28;
            state->decode(&state->xa);
            state->curframe += 28;
        } else {
            psaved = state->xa.dest;
            state->xa.frames = 28;
            state->xa.src = state->psample + state->curframe * 15 / 28;
            state->xa.dest = state->buffer;
            state->decode(&state->xa);
            state->curframe += 28;
            kept = 28 - (state->curframe - state->loopend);
            state->buffered = kept + 1;
            state->xa.history[0] = state->loophistory[0];
            state->xa.history[1] = state->loophistory[1];
            state->curframe = state->loopstart / 28 * 28;
            if (state->loopstart % 28 != 0) {
                state->xa.frames = 28;
                state->xa.src = state->psample + state->curframe * 15 / 28;
                pframe = block + 2;
                state->xa.dest = pframe;
                state->decode(&state->xa);
                state->curframe += 28;
                over = state->curframe - state->loopstart;
                pframe = &block[28 + 2 - over];
                for (i = 0; i < over; i++) {
                    state->buffer[state->buffered] = *pframe++;
                    state->buffered++;
                }
            }
            state->xa.dest = psaved;
        }
    }
    state->xa.dest += frames;
    while (frames < 0) {
        state->buffer[state->buffered] = *state->xa.dest;
        state->xa.dest++;
        state->buffered++;
        frames++;
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxalf);
#ifdef SKIP_ASM
// Decodes looped XA up to the loop's start block, then saves the history and hands over to SFILTER_unpackxalfloop.
extern "C" int SFILTER_unpackxalf(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    UNPACKXALSTATE* state = reinterpret_cast<UNPACKXALSTATE*>(node);
    int i;
    int left;
    int over;
    int n;

    state->xa.dest = out;
    if (frames <= state->buffered) {
        for (i = 0; i < frames; i++) {
            *state->xa.dest = state->buffer[i];
            state->xa.dest++;
        }
        for (n = 0; i < state->buffered; n++, i++) {
            state->buffer[n] = state->buffer[i];
        }
        state->buffered = n;
    } else {
        for (i = 0; i < state->buffered; i++) {
            *state->xa.dest = state->buffer[i];
            state->xa.dest++;
        }
        frames -= state->buffered;
        left = state->loopstart - state->curframe;
        left -= 28 - 1;
        if (frames < left) {
            n = frames;
        } else {
            n = left;
        }
        if (n < 0) {
            n = 0;
        }
        state->xa.frames = n;
        state->xa.src = state->psample + state->curframe * 15 / 28;
        state->decode(&state->xa);
        state->curframe += n;
        state->curframe -= state->xa.frames;
        over = state->xa.frames;
        for (i = 0; over < 0; over++, i++) {
            state->buffer[i] = state->xa.dest[over];
        }
        frames -= n;
        state->xa.dest -= i;
        state->buffered = i;
        left = state->loopstart - state->curframe;
        if (left < 28) {
            state->loophistory[0] = state->xa.history[0];
            state->loophistory[1] = state->xa.history[1];
            state->sfn.filterfn = SFILTER_unpackxalfloop;
            if (frames > 0) {
                state->sfn.filterfn(node, frames, temp, state->xa.dest, state->sfn.requester);
                return 1;
            }
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxalfinit);
#ifdef SKIP_ASM
extern "C" void SFILTER_unpackxalfinit(SFILTERNODE* node, UNPACKINITPARAMS* params)
{
    UNPACKXALSTATE* state = reinterpret_cast<UNPACKXALSTATE*>(node);

    state->sfn.filterfn = SFILTER_unpackxalf;
    state->psample = static_cast<const unsigned char*>(params->psample);
    state->totalframes = params->totalframes;
    state->curframe = 0;
    state->loopstart = params->sustainstart;
    state->loopend = params->sustainend;
    state->buffered = 0;
    state->xa.history[0] = 0;
    state->xa.history[1] = 0;
    state->decode = SNDI_decodexa;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxapf);
#ifdef SKIP_ASM
// 92.0%: same logic, checked against the assembly; register choice and instruction order differ
// Decodes XA from a packet player's packets; each starts with its history.
extern "C" int SFILTER_unpackxapf(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    UNPACKXAPSTATE* state = reinterpret_cast<UNPACKXAPSTATE*>(node);

    state->xa.dest = out;
    if (state->played != 0) {
        SNDPKTPLAYI_freeframes(state->channel, state->platchan, state->played);
        state->played = 0;
    }
    while (frames > 0) {
        if (state->buffered != 0) {
            int n = SFILTER_takeframes(state->buffered, state->buffer, frames, &state->xa.dest);

            frames -= n;
            state->buffered -= n;
            state->played += n;
            continue;
        }
        if (state->curframe + 27 < state->totalframes) {
            int n = (state->totalframes - state->curframe) / 28 * 28;

            if (frames < n) {
                n = (frames + 27) / 28 * 28;
            }
            state->xa.frames = n;
            state->xa.src = state->psample + state->curframe * 15 / 28;
            state->decode(&state->xa);
            frames -= n;
            state->curframe += n;
            state->played += n;
            continue;
        }
        if (state->curframe < state->totalframes) {
            state->xa.frames = 28;
            state->xa.src = state->psample + state->curframe * 15 / 28;
            state->decode(&state->xa);
            int end = state->curframe + 28;
            int past = end - state->totalframes;

            state->xa.dest -= past;
            state->played += 28 - past;
            state->curframe = end;
            frames = frames - 28 + past;
        }
        const short* packet = reinterpret_cast<const short*>(SNDPKTPLAYI_get(state->channel, state->platchan,
                                                                        &state->totalframes));
        state->psample = reinterpret_cast<const unsigned char*>(packet);
        if (packet != 0) {
            state->xa.history[0] = static_cast<int>(static_cast<float>(packet[0]));
            state->xa.history[1] = static_cast<int>(static_cast<float>(packet[1]));
            state->psample = reinterpret_cast<const unsigned char*>(packet + 2);
            state->curframe = 0;
        } else if (frames > 0) {
            if (state->played != 0) {
                memset(state->xa.dest, 0, frames * 4);
            }
            state->xa.dest += frames;
            frames = 0;
        }
    }
    state->xa.dest += frames;
    if (frames < 0) {
        int past = -frames;

        SNDI_memcpy(&state->buffer[state->buffered], state->xa.dest, past * 2);
        state->buffered += past;
        state->played -= past;
    }
    return state->played;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxapfinit);
#ifdef SKIP_ASM
extern "C" void SFILTER_unpackxapfinit(SFILTERNODE* node, UNPACKINITPARAMS* params)
{
    UNPACKXAPSTATE* state = reinterpret_cast<UNPACKXAPSTATE*>(node);

    state->sfn.filterfn = SFILTER_unpackxapf;
    state->channel = SNDPKTPLAYI_voicetopackethandle(SNDDRV_getmastervoice(params->voice));
    state->platchan = SNDDRV_getsamplechan(params->voice);
    state->totalframes = params->totalframes;
    state->curframe = 0;
    state->buffered = 0;
    state->psample = 0;
    state->played = 0;
    state->xa.history[0] = 0;
    state->xa.history[1] = 0;
    state->decode = SNDI_decodexa;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_takeframes);
#ifdef SKIP_ASM
// Copies up to max of the buffered samples out and moves the rest to the front; returns how many.
extern "C" int SFILTER_takeframes(int have, short* pbuf, int want, short** ppdst)
{
    short* pdst = *ppdst;
    int i;
    int frames;
    int kept;

    frames = want;
    if (have < frames) {
        frames = have;
    }
    for (i = 0; i < frames; i++) {
        *pdst++ = pbuf[i];
    }
    for (kept = 0; i < have; kept++, i++) {
        pbuf[kept] = pbuf[i];
    }
    *ppdst = pdst;
    return frames;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SNDI_decodexa);
#ifdef SKIP_ASM
// 12.8%: the original is hand-written assembly (MMI); this C++ does the same, checked against the assembly
// The original is assembly (MMI). Decodes whole blocks of 28 samples: a byte choosing the coefficient pair and the
// shift, then 14 bytes of 4-bit differences.
extern "C" void SNDI_decodexa(XADECODE* xa)
{
    int frames = xa->frames;
    int history = *reinterpret_cast<int*>(xa->history); // the last sample in the low half, the one before in the high
    const unsigned char* src = xa->src;
    short* dest = xa->dest;

    while (frames > 0) {
        frames -= 28;
        int header = *src++;
        int coefficients = kXaPredictors[header >> 4];
        int shift = (header & 0xF) + 8;

        for (int i = 0; i < 14; i++) {
            int byte = *src++;

            for (int nibble = 0; nibble < 2; nibble++) {
                int difference = nibble == 0 ? (byte >> 4) << 28 : byte << 28;
                int predicted = static_cast<short>(history) * static_cast<short>(coefficients) +
                                (history >> 16) * (coefficients >> 16);
                int sample = ((difference >> shift) + predicted) >> 8;

                if (sample > 0x7FFF) {
                    sample = 0x7FFF;
                }
                if (sample < -0x8000) {
                    sample = -0x8000;
                }
                *dest++ = sample;
                history = (history << 16) | (sample & 0xFFFF);
            }
        }
    }
    *reinterpret_cast<int*>(xa->history) = history;
    xa->dest = dest;
    xa->frames = frames;
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// The XA coefficient pairs, two 16-bit values each.
int kXaPredictors[4] = { 0, 0xF0, 0xFF3001CC, 0xFF240188 };
#endif
