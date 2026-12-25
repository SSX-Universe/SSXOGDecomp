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
// 79.2%: same logic, checked against the assembly; register choice and instruction order differ
// Decodes XA played once, keeping what the last block gives beyond the request; -1 once the sample has ended.
extern "C" int SFILTER_unpackxaf(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    UNPACKXASTATE* state = reinterpret_cast<UNPACKXASTATE*>(node);
    int i;
    int n;

    if (state->curframe >= state->totalframes) {
        return -1;
    }
    state->xa.dest = out;
    int buffered = state->buffered;
    if (frames <= buffered) {
        for (i = 0; i < frames; i++) {
            *state->xa.dest++ = state->buffer[i];
        }
        for (n = 0; i < buffered; i++, n++) {
            state->buffer[n] = state->buffer[i];
        }
        state->buffered = n;
        return 1;
    }
    for (i = 0; i < buffered; i++) {
        *state->xa.dest++ = state->buffer[i];
    }
    int left = state->totalframes - state->curframe;
    if (left < 0) {
        left = 0;
    }
    frames -= buffered;
    n = frames < left ? frames : left;
    state->xa.frames = n;
    state->xa.src = state->psample + state->curframe * 15 / 28;
    state->decode(&state->xa);
    state->curframe += n - state->xa.frames;
    if (left == n) {
        for (frames -= n + (state->curframe - state->totalframes); frames > 0; frames--) {
            *state->xa.dest++ = 0;
        }
    } else {
        int past = state->xa.frames;

        for (i = 0; past < 0; past++, i++) {
            state->buffer[i] = state->xa.dest[past];
        }
        state->buffered = i;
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
// 85.3%: same logic, checked against the assembly; register choice and instruction order differ
// Decodes XA inside the loop: at its end the rest of the block is buffered, the history of the loop's start restored
// and the part of that block from the start on buffered too.
extern "C" int SFILTER_unpackxalfloop(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    UNPACKXALSTATE* state = reinterpret_cast<UNPACKXALSTATE*>(node);
    short block[30];

    state->xa.dest = out;
    while (frames > 0) {
        if (state->buffered != 0) {
            int n = SFILTER_takeframes(state->buffered, state->buffer, frames, &state->xa.dest);

            frames -= n;
            state->buffered -= n;
        } else if (state->curframe + 27 < state->loopend) {
            state->xa.frames = 28;
            state->xa.src = state->psample + state->curframe * 15 / 28;
            state->decode(&state->xa);
            frames -= 28;
            state->curframe += 28;
        } else {
            state->xa.frames = 28;
            state->xa.src = state->psample + state->curframe * 15 / 28;
            short* dest = state->xa.dest;
            state->xa.dest = state->buffer;
            state->decode(&state->xa);
            state->xa.history[0] = state->loophistory[0];
            state->xa.history[1] = state->loophistory[1];
            state->buffered = 28 - (state->curframe + 28 - state->loopend) + 1;
            int skip = state->loopstart % 28;
            state->curframe = state->loopstart / 28 * 28;
            if (skip != 0) {
                state->xa.frames = 28;
                state->xa.src = state->psample + state->curframe * 15 / 28;
                state->xa.dest = block + 2;
                state->decode(&state->xa);
                state->curframe += 28;
                int count = state->curframe - state->loopstart;
                const short* from = block + 30 - count;

                while (count > 0) {
                    state->buffer[state->buffered++] = *from++;
                    count--;
                }
            }
            state->xa.dest = dest;
        }
    }
    state->xa.dest += frames;
    while (frames < 0) {
        state->buffer[state->buffered++] = *state->xa.dest++;
        frames++;
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxalf);
#ifdef SKIP_ASM
// 83.34%: same logic, checked against the assembly; register choice and instruction order differ. compare_run.py's
// "differs" is from the tool: it compares scratch registers at the decode callback, and cannot map our object's local
// SFILTER_unpackxalfloop (.text+0x280) to retail's address.
// Decodes looped XA up to the loop's start block, then saves the history and hands over to SFILTER_unpackxalfloop.
extern "C" int SFILTER_unpackxalf(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    UNPACKXALSTATE* state = reinterpret_cast<UNPACKXALSTATE*>(node);
    int i;
    int n;

    state->xa.dest = out;
    int buffered = state->buffered;
    if (frames <= buffered) {
        for (i = 0; i < frames; i++) {
            *state->xa.dest++ = state->buffer[i];
        }
        for (n = 0; i < buffered; i++, n++) {
            state->buffer[n] = state->buffer[i];
        }
        state->buffered = n;
        return 1;
    }
    for (i = 0; i < buffered; i++) {
        *state->xa.dest++ = state->buffer[i];
    }
    frames -= buffered;
    int before = state->loopstart - state->curframe - 27;
    if (frames < before) {
        n = frames;
    } else {
        n = before;
    }
    if (n < 0) {
        n = 0;
    }
    state->xa.frames = n;
    state->xa.src = state->psample + state->curframe * 15 / 28;
    state->decode(&state->xa);
    state->curframe += n - state->xa.frames;
    int past = state->xa.frames;
    for (i = 0; past < 0; past++, i++) {
        state->buffer[i] = state->xa.dest[past];
    }
    frames -= n;
    state->xa.dest -= i;
    state->buffered = i;
    if (state->loopstart - state->curframe < 28) {
        state->loophistory[0] = state->xa.history[0];
        state->loophistory[1] = state->xa.history[1];
        state->sfn.filterfn = SFILTER_unpackxalfloop;
        if (frames > 0) {
            state->sfn.filterfn(node, frames, temp, state->xa.dest, state->sfn.requester);
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/mix/supxaf", SFILTER_unpackxalfinit);
#ifdef SKIP_ASM
// 94.4%: same logic, checked against the assembly; register choice and instruction order differ
extern "C" void SFILTER_unpackxalfinit(SFILTERNODE* node, UNPACKINITPARAMS* params)
{
    UNPACKXALSTATE* state = reinterpret_cast<UNPACKXALSTATE*>(node);

    state->decode = SNDI_decodexa;
    state->totalframes = params->totalframes;
    state->curframe = 0;
    state->loopstart = params->sustainstart;
    state->psample = static_cast<const unsigned char*>(params->psample);
    state->loopend = params->sustainend;
    state->xa.history[0] = 0;
    state->xa.history[1] = 0;
    state->sfn.filterfn = SFILTER_unpackxalf;
    state->buffered = 0;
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
// 92.7%: same logic, checked against the assembly; register choice and instruction order differ
// Copies up to max of the buffered samples out and moves the rest to the front; returns how many.
extern "C" int SFILTER_takeframes(int count, short* buffer, int max, short** dest)
{
    int n = count < max ? count : max;
    short* out = *dest;
    int i;

    for (i = 0; i < n; i++) {
        *out++ = buffer[i];
    }
    for (int j = 0; i < count; i++, j++) {
        buffer[j] = buffer[i];
    }
    *dest = out;
    return n;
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
