#include "bxassert.h"
#include "common.h"

#ifdef SKIP_ASM
// Sound-side helpers of an unidentified file. Placeholder layouts.
struct Unknown233BE8Entry {
    int unused00[3];
    void* block; // 0x0C
    int unused10[5];
};
extern char D_002A31B8[];

// The delay line of MIXI_combfilter.
struct Unknown233CC8 {
    /* 0x00 */ int writepos;
    /* 0x04 */ int readpos;
    /* 0x08 */ int unused08;
    /* 0x0C */ int* buffer;
    /* 0x10 */ int feedback;  // of 128
    /* 0x14 */ int feedin;    // of 128
    /* 0x18 */ int lowpass;
    /* 0x1C */ int lowpassA;
    /* 0x20 */ int lowpassB;
};

// A voice record of the sound state (0x6C bytes).
struct UnknownSoundVoice {
    /* 0x00 */ int unused00;
    /* 0x04 */ short ids[4];
    /* 0x0C */ int unknown0C;
    /* 0x10 */ int unused10;
    /* 0x14 */ unsigned short unknown14;
    /* 0x16 */ short unused16;
    /* 0x18 */ short master; // the voice this one belongs to, or -1
    /* 0x1A */ char unused1A[0x52];
};

struct UnknownSoundState {
    /* 0x00 */ char unused00[0x22];
    /* 0x22 */ unsigned char base;
    /* 0x23 */ char unused23[0xC5];
    /* 0xE8 */ UnknownSoundVoice* voices;
};
extern UnknownSoundState sndgs;

struct UnknownSoundChannel {
    /* 0x00 */ char unused00[0x10];
    /* 0x10 */ volatile unsigned char flags;
    /* 0x11 */ volatile unsigned char count;
    /* 0x12 */ char unused12[2];
};
extern UnknownSoundChannel gSndVoiceFlags[];
extern void** sndpps[8];

extern "C" {
void SNDMEMI_free(void* block);
int SNDVOICEI_get(void* stream);
int SNDPLATFORM_setpitch(int voice);
void SNDPLATFORM_set3dpos(int voice);
int SNDPLATFORM_setfxlevel(int voice, int arg1);
void SNDPLATFORM_timemult(int voice, int arg1);
void SNDPLATFORM_setclip(int voice, int arg1);
void SNDPLATFORM_lowpass(int voice, int arg1);
void SNDPLATFORM_highpass(int voice, int arg1);
void MIX_playinit(int voice, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8,
                   int arg9);
void MIX_play(int voice);
}
#endif

INCLUDE_ASM("_Unknown/tu_00233BE8", MIX_freereverb);
#ifdef SKIP_ASM
extern "C" void MIX_freereverb(void)
{
    Unknown233BE8Entry* entry = reinterpret_cast<Unknown233BE8Entry*>(D_002A31B8);
    void** block = &entry->block;

    for (int i = 10; i >= 0; i--) {
        if (*block != 0) {
            SNDMEMI_free(*block);
            *block = 0;
        }
        block = reinterpret_cast<void**>(reinterpret_cast<char*>(block) + sizeof(*entry));
    }
    // Never fails and compiles to no code; only this gives retail's registers.
    ASSERT(block);
}
#endif

INCLUDE_ASM("_Unknown/tu_00233BE8", MIXI_nextprime);
#ifdef SKIP_ASM
extern "C" int MIXI_nextprime(int count, float scale)
{
    int samples = static_cast<int>(scale * static_cast<float>(count));
    int divisor;

    while (1) {
        for (divisor = 2; divisor <= samples && samples % divisor != 0; divisor++) {
        }
        if (divisor == samples) {
            break;
        }
        samples++;
    }
    return samples;
}
#endif

INCLUDE_ASM("_Unknown/tu_00233BE8", MIXI_combfilter);
#ifdef SKIP_ASM
// 88%: registers (retail's sample is in a1, the filter in t1) and two instructions.
// A comb filter with a low-pass in its feedback, over a delay line read and written downwards. Unrolled by hand,
// as retail: count % 4 samples first, then four a turn.
extern "C" void MIXI_combfilter(Unknown233CC8* filter, int count, const int* in, int* out)
{
    int* write = filter->buffer + filter->writepos;
    int* read = filter->buffer + filter->readpos;
    int state;
    int i;
    int sample;
    int delayed;
    int next;
    int rem = count & 3;

    if (rem) {
        for (i = 0; i < rem; i++) {
            read--;
            write--;
            delayed = ((in[i] * filter->feedin) >> 7) + *read;
            *write = ((delayed * filter->feedback) >> 7) + in[i];
            out[i] = delayed;
            filter->lowpass = (filter->lowpassB * *write + filter->lowpass * filter->lowpassA) >> 7;
            *write = filter->lowpass;
        }
        count -= rem;
        out += rem;
        in += rem;
    }
    state = filter->lowpass;
    for (i = 0; i < count; i += 4) {
        read -= 4;
        write -= 4;
        sample = in[0];
        delayed = ((sample * filter->feedin) >> 7) + read[3];
        next = ((delayed * filter->feedback) >> 7) + sample;
        out[0] = delayed;
        state = (filter->lowpassB * next + state * filter->lowpassA) >> 7;
        write[3] = state;
        sample = in[1];
        delayed = ((sample * filter->feedin) >> 7) + read[2];
        next = ((delayed * filter->feedback) >> 7) + sample;
        out[1] = delayed;
        state = (filter->lowpassB * next + state * filter->lowpassA) >> 7;
        write[2] = state;
        sample = in[2];
        delayed = ((sample * filter->feedin) >> 7) + read[1];
        next = ((delayed * filter->feedback) >> 7) + sample;
        out[2] = delayed;
        state = (filter->lowpassB * next + state * filter->lowpassA) >> 7;
        write[1] = state;
        sample = in[3];
        delayed = ((sample * filter->feedin) >> 7) + read[0];
        next = ((delayed * filter->feedback) >> 7) + sample;
        out[3] = delayed;
        state = (filter->lowpassB * next + state * filter->lowpassA) >> 7;
        write[0] = state;
        in += 4;
        out += 4;
    }
    filter->lowpass = state;
}
#endif

INCLUDE_ASM("_Unknown/tu_00233BE8", MIXI_addbuffer);
#ifdef SKIP_ASM
// 0.0%: the original is hand-written assembly; this C++ does the same, checked against the assembly
// Adds source into dest, 16 words at a time, saturating. The original is assembly (the 128-bit paddsw).
extern "C" void MIXI_addbuffer(int count, const int* source, int* dest)
{
    do {
        for (int i = 0; i < 16; i++) {
            long long sum = static_cast<long long>(source[i]) + dest[i];
            if (sum > 0x7FFFFFFFLL) {
                sum = 0x7FFFFFFFLL;
            } else if (sum < -0x80000000LL) {
                sum = -0x80000000LL;
            }
            dest[i] = sum;
        }
        count -= 0x10;
        source += 16;
        dest += 16;
    } while (count > 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00233BE8", func_00233F78);
#ifdef SKIP_ASM
extern "C" int func_00233F78(void)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00233BE8", func_00233F80);
#ifdef SKIP_ASM
extern "C" int func_00233F80(void)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00233BE8", SNDPLATFORM_startvoices);
#ifdef SKIP_ASM
// Starts a sound's voices. header: a 16-bit value, the voice count and another byte.
extern "C" int SNDPLATFORM_startvoices(int unused, int slot, int flags, int arg3, int arg4, int arg5, int arg6,
                             const unsigned char* header, int arg8, const int* data)
{
    UnknownSoundVoice* voice = &sndgs.voices[slot];
    UnknownSoundChannel* channel = &gSndVoiceFlags[slot];
    int i;

    voice->unknown14 = *reinterpret_cast<const unsigned short*>(header);
    voice->unknown0C = 0;
    channel->flags = flags;
    channel->count = header[2];
    if (!(channel->flags & 8) && (channel->flags & 4)) {
        for (i = 0; i < channel->count; i++) {
            MIX_playinit(voice->ids[i] - sndgs.base, header[3], 0, 0, data[i], channel->count,
                          voice->unknown0C, -1, -1, i);
        }
        SNDPLATFORM_setpitch(voice->ids[0]);
        SNDPLATFORM_set3dpos(voice->ids[0]);
        SNDPLATFORM_setfxlevel(voice->ids[0], 0);
        SNDPLATFORM_timemult(voice->ids[0], arg3);
        SNDPLATFORM_setclip(voice->ids[0], arg4);
        SNDPLATFORM_lowpass(voice->ids[0], arg5);
        SNDPLATFORM_highpass(voice->ids[0], arg6);
        for (i = 0; i < channel->count; i++) {
            MIX_play(voice->ids[i] - sndgs.base);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00233BE8", func_00234160);
#ifdef SKIP_ASM
extern "C" int func_00234160(void)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00233BE8", SNDDRV_getmastervoice);
#ifdef SKIP_ASM
// 96.2%: same logic, checked against the assembly; register choice and instruction order differ
// Tried base + voice for the index: worse.
// The voice that owns a voice (itself when it has no owner).
extern "C" int SNDDRV_getmastervoice(int voice)
{
    int index = voice + sndgs.base;
    int master = sndgs.voices[index].master;
    return master == -1 ? index : master;
}
#endif

INCLUDE_ASM("_Unknown/tu_00233BE8", SNDDRV_getsamplechan);
#ifdef SKIP_ASM
// 96.3%: same logic, checked against the assembly; register choice and instruction order differ
// Tried base + voice for the index: worse.
// Which of its owner's extra channels a voice is (0 if none).
extern "C" int SNDDRV_getsamplechan(int voice)
{
    int index = voice + sndgs.base;
    int master = sndgs.voices[index].master;

    if (master == -1) {
        return 0;
    }
    UnknownSoundVoice* owner = &sndgs.voices[master];
    for (int i = 1; i < 2; i++) {
        if (owner->ids[i] == index) {
            return i;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00233BE8", func_00234210);
#ifdef SKIP_ASM
extern "C" void func_00234210(void)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00233BE8", SNDPKTPLAYI_voicetopackethandle);
#ifdef SKIP_ASM
// The slot whose stream has this handle, or -1.
extern "C" int SNDPKTPLAYI_voicetopackethandle(int handle)
{
    for (int i = 0; i < 8; i++) {
        if (sndpps[i] != 0 && SNDVOICEI_get(*static_cast<void* volatile*>(sndpps[i])) == handle) {
            return i;
        }
    }
    return -1;
}
#endif
