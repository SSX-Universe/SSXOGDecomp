#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

// The MicroTalk speech decoder.

// The decoder's state: the bit reader, the stream's settings, the filter and the last frames.
struct UTALKSTATE {
    /* 0x000 */ const unsigned char* dataptr;
    /* 0x004 */ unsigned int shiftreg;
    /* 0x008 */ int bitcount;
    /* 0x00C */ int voicingthreshold;
    /* 0x010 */ float stepval[64]; // the fixed-gain table
    /* 0x110 */ float coeff[12];   // the reflection coefficients
    /* 0x140 */ float output[12];  // the synthesis filter's history
    /* 0x170 */ float history[324];
    /* 0x680 */ float data[432]; // the decoded frame
};

struct DECODETABLEENTRY {
    /* 0x0 */ int next;    // the table the next code is looked up in
    /* 0x4 */ int bits;    // the bits the code used
    /* 0x8 */ float value; // the sample it stands for
};

extern unsigned int kBitMasks[9];      // the bit masks by count
extern float kReflectionCoefficients[64];            // the reflection coefficient values
extern unsigned char kDecodeCodeTable[2][256]; // the code for the next 8 bits, by table
extern DECODETABLEENTRY kDecodeTable[29];

extern "C" {
void MUT_decodeexcitation(UTALKSTATE* state, int voiced, float* sample, int stride);
void MUT_reftolpc(const float* ref, float* lpc);
void lpcsynthesis(int count, const float* lpc, float* history, float* data);
}

// Reads count bits, refilling a byte when fewer than 8 are left.
static inline unsigned int getbits(UTALKSTATE* state, int count)
{
    unsigned int result = state->shiftreg & kBitMasks[count];

    state->shiftreg >>= count;
    state->bitcount -= count;
    if (state->bitcount < 8) {
        state->shiftreg |= *state->dataptr++ << state->bitcount;
        state->bitcount += 8;
    }
    return result;
}

static inline void discardbits(UTALKSTATE* state, int count)
{
    state->shiftreg >>= count;
    state->bitcount -= count;
    if (state->bitcount < 8) {
        state->shiftreg |= *state->dataptr++ << state->bitcount;
        state->bitcount += 8;
    }
}

// A symmetric six-tap smoothing filter run in place over every other sample (54 outputs).
static inline void interpolate(float* sample)
{
    for (int i = 0x6A; i >= 0; i -= 2) {
        sample[0] = (sample[-1] + sample[1]) * 0.597385943f + (sample[-3] + sample[3]) * -0.114591561f +
                    (sample[-5] + sample[5]) * 0.0180326793f;
        sample += 2;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00231850", MUT_decodeexcitation);
#ifdef SKIP_ASM
// 96.2%: same logic, checked against the assembly; register choice and instruction order differ
// Decodes one subframe's excitation, 108 samples or every other one of them. Voiced frames use the variable-length
// code: symbols 4 and up are values, 2-3 a run of zeros, 0-1 an escape. Unvoiced frames use 2-bit codes.
extern "C" void MUT_decodeexcitation(UTALKSTATE* state, int voiced, float* sample, int stride)
{
    int table;
    int index;
    int code;
    int run;
    int i;

    if (voiced != 0) {
        table = 0;
        index = 0;
        do {
            code = kDecodeCodeTable[table][state->shiftreg & 0xFF];
            table = kDecodeTable[code].next;
            discardbits(state, kDecodeTable[code].bits);
            if (code >= 4) {
                sample[index] = kDecodeTable[code].value;
                index += stride;
            } else if (code >= 2) {
                run = getbits(state, 6) + 7;
                if (index + run * stride > 108) {
                    run = (108 - index) / stride;
                }
                for (i = 0; i < run; i++) {
                    sample[index] = 0.0f;
                    index += stride;
                }
            } else {
                i = 7;
                while (getbits(state, 1) == 1) {
                    i++;
                }
                if (getbits(state, 1) == 1) {
                    sample[index] = static_cast<float>(i);
                } else {
                    sample[index] = static_cast<float>(-i);
                }
                index += stride;
            }
        } while (index < 108);
    } else {
        for (i = 0; i < 108; i += stride) {
            switch (state->shiftreg & 3) {
            case 1:
                sample[i] = -2.0f;
                discardbits(state, 2);
                break;
            case 0:
            case 2:
                sample[i] = 0.0f;
                discardbits(state, 1);
                break;
            case 3:
                sample[i] = 2.0f;
                discardbits(state, 2);
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00231850", MUT_reftolpc);
#ifdef SKIP_ASM
// The 12 reflection coefficients into the synthesis filter's (lattice to direct form, through the impulse response).
extern "C" void MUT_reftolpc(const float* ref, float* lpc)
{
    float u[12];
    float y[12];
    int i;
    int j;
    float s;

    for (j = 10; j >= 0; j--) {
        u[j + 1] = ref[j];
    }
    u[0] = 1.0f;
    for (i = 0; i < 12; i++) {
        s = -ref[11] * u[11];
        for (j = 10; j >= 0; j--) {
            s -= ref[j] * u[j];
            u[j + 1] = ref[j] * s + u[j];
        }
        u[0] = s;
        y[i] = s;
        for (j = 0; j < i; j++) {
            s -= lpc[j] * y[i - j - 1];
        }
        lpc[i] = s;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00231850", MUT_initdecoder);
#ifdef SKIP_ASM
// 95.4%: same logic, checked against the assembly; register choice and instruction order differ
// With `as -G0` (float constants built with lui/ori, as retail's sound library does) this is a match.
// Starts the decoder on new data: the bit reader, the voicing threshold, the fixed-gain table and a clear filter.
extern "C" void MUT_initdecoder(const void* data, MUTDECODER* decoder)
{
    UTALKSTATE* state = reinterpret_cast<UTALKSTATE*>(decoder);
    const unsigned char* bytes = static_cast<const unsigned char*>(data);
    int i;

    state->shiftreg = *bytes;
    state->bitcount = 8;
    state->dataptr = bytes + 1;
    getbits(state, 1);
    state->voicingthreshold = 0x20 - getbits(state, 4);
    state->stepval[0] = static_cast<float>(getbits(state, 4) + 1) * 8.0f;
    float step = static_cast<float>(getbits(state, 6)) * 0.001f + 1.04f;
    for (i = 1; i < 64; i++) {
        state->stepval[i] = state->stepval[i - 1] * step;
    }
    for (i = 0; i < 12; i++) {
        state->coeff[i] = 0;
        state->output[i] = 0;
    }
    for (i = 323; i >= 0; i--) {
        state->history[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00231850", MUT_decodeframe);
#ifdef SKIP_ASM
// 92.6%: same logic, checked against the assembly; register choice and instruction order differ
// Decodes one frame (432 samples) in 4 subframes.
extern "C" void MUT_decodeframe(MUTDECODER* decoder, int flags)
{
    UTALKSTATE* state = reinterpret_cast<UTALKSTATE*>(decoder);
    float sample[118];
    float delta[12];
    float lpc[12];
    int i;
    int j;

    int first = getbits(state, 6);
    delta[0] = (kReflectionCoefficients[first] - state->coeff[0]) * 0.25f;
    int voiced = first < state->voicingthreshold;
    for (j = 1; j < 4; j++) {
        delta[j] = (kReflectionCoefficients[getbits(state, 6)] - state->coeff[j]) * 0.25f;
    }
    for (j = 4; j < 12; j++) {
        delta[j] = (kReflectionCoefficients[getbits(state, 5) + 16] - state->coeff[j]) * 0.25f;
    }
    for (i = 0; i < 4; i++) {
        int offset = (i + 2) * 108 - getbits(state, 8);
        float hgain = static_cast<float>(getbits(state, 4)) * 0.06666667f;
        float sgain = state->stepval[getbits(state, 6)];
        int imaging = getbits(state, 1);
        int subwin = getbits(state, 1);

        MUT_decodeexcitation(state, voiced, &sample[5 + imaging], 2);
        if (subwin) {
            for (j = 0; j < 108; j += 2) {
                sample[j + 6 - imaging] = 0.0f;
            }
        } else {
            for (j = 0; j < 5; j++) {
                sample[j] = 0.0f;
            }
            for (j = 113; j < 118; j++) {
                sample[j] = 0.0f;
            }
            interpolate(sample + 6 - imaging);
            sgain *= 0.5;
        }
        for (j = 0; j < 108; j++) {
            state->data[i * 108 + j] = hgain * state->history[offset + j] + sgain * sample[5 + j];
        }
    }
    SNDI_memcpy(state->history, &state->data[108], sizeof(state->history));
    for (j = 0; j < 12; j++) {
        state->coeff[j] += delta[j];
    }
    MUT_reftolpc(state->coeff, lpc);
    lpcsynthesis(1, lpc, state->output, &state->data[0]);
    for (j = 0; j < 12; j++) {
        state->coeff[j] += delta[j];
    }
    MUT_reftolpc(state->coeff, lpc);
    lpcsynthesis(1, lpc, state->output, &state->data[12]);
    for (j = 0; j < 12; j++) {
        state->coeff[j] += delta[j];
    }
    MUT_reftolpc(state->coeff, lpc);
    lpcsynthesis(1, lpc, state->output, &state->data[24]);
    for (j = 0; j < 12; j++) {
        state->coeff[j] += delta[j];
    }
    MUT_reftolpc(state->coeff, lpc);
    lpcsynthesis(33, lpc, state->output, &state->data[36]);
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// The bit masks by count.
unsigned int kBitMasks[9] = { 0, 1, 3, 7, 0x0000000F, 0x0000001F, 0x0000003F, 0x0000007F, 0x000000FF };

// The reflection coefficient values.
float kReflectionCoefficients[64] = {
    0.0f, -0.996776f, -0.990327f, -0.983879f, -0.977431f, -0.970982f, -0.964534f, -0.958085f, -0.951637f,
    -0.930754f, -0.90496f, -0.879167f, -0.853373f, -0.827579f, -0.801786f, -0.775992f, -0.750198f, -0.724405f,
    -0.698611f, -0.670635f, -0.619048f, -0.56746f, -0.515873f, -0.464286f, -0.412698f, -0.361111f, -0.309524f,
    -0.257937f, -0.206349f, -0.154762f, -0.103175f, -0.051587f, 0.0f, 0.051587f, 0.103175f, 0.154762f, 0.206349f,
    0.257937f, 0.309524f, 0.361111f, 0.412698f, 0.464286f, 0.515873f, 0.56746f, 0.619048f, 0.670635f, 0.698611f,
    0.724405f, 0.750198f, 0.775992f, 0.801786f, 0.827579f, 0.853373f, 0.879167f, 0.90496f, 0.930754f, 0.951637f,
    0.958085f, 0.964534f, 0.970982f, 0.977431f, 0.983879f, 0.990327f, 0.996776f,
};

// The code for the next 8 bits, by table.
unsigned char kDecodeCodeTable[2][256] = {
    { 4, 6, 5, 9, 4, 6, 5, 0xD, 4, 6, 5, 0xA, 4, 6, 5, 0x11, 4, 6, 5, 9, 4, 6, 5, 0xE, 4, 6, 5, 0xA, 4, 6, 5, 0x15, 4, 6, 5, 9, 4, 6, 5, 0xD, 4, 6, 5, 0xA, 4, 6, 5, 0x12, 4, 6, 5, 9, 4, 6, 5, 0xE, 4, 6, 5, 0xA, 4, 6, 5, 0x19, 4, 6, 5, 9, 4, 6, 5, 0xD, 4, 6, 5, 0xA, 4, 6, 5, 0x11, 4, 6, 5, 9, 4, 6, 5, 0xE, 4, 6, 5, 0xA, 4, 6, 5, 0x16, 4, 6, 5, 9, 4, 6, 5, 0xD, 4, 6, 5, 0xA, 4, 6, 5, 0x12, 4, 6, 5, 9, 4, 6, 5, 0xE, 4, 6, 5, 0xA, 4, 6, 5, 0, 4, 6, 5, 9, 4, 6, 5, 0xD, 4, 6, 5, 0xA, 4, 6, 5, 0x11, 4, 6, 5, 9, 4, 6, 5, 0xE, 4, 6, 5, 0xA, 4, 6, 5, 0x15, 4, 6, 5, 9, 4, 6, 5, 0xD, 4, 6, 5, 0xA, 4, 6, 5, 0x12, 4, 6, 5, 9, 4, 6, 5, 0xE, 4, 6, 5, 0xA, 4, 6, 5, 0x1A, 4, 6, 5, 9, 4, 6, 5, 0xD, 4, 6, 5, 0xA, 4, 6, 5, 0x11, 4, 6, 5, 9, 4, 6, 5, 0xE, 4, 6, 5, 0xA, 4, 6, 5, 0x16, 4, 6, 5, 9, 4, 6, 5, 0xD, 4, 6, 5, 0xA, 4, 6, 5, 0x12, 4, 6, 5, 9, 4, 6, 5, 0xE, 4, 6, 5, 0xA, 4, 6, 5, 2 },
    { 4, 0xB, 7, 0xF, 4, 0xC, 8, 0x13, 4, 0xB, 7, 0x10, 4, 0xC, 8, 0x17, 4, 0xB, 7, 0xF, 4, 0xC, 8, 0x14, 4, 0xB, 7, 0x10, 4, 0xC, 8, 0x1B, 4, 0xB, 7, 0xF, 4, 0xC, 8, 0x13, 4, 0xB, 7, 0x10, 4, 0xC, 8, 0x18, 4, 0xB, 7, 0xF, 4, 0xC, 8, 0x14, 4, 0xB, 7, 0x10, 4, 0xC, 8, 1, 4, 0xB, 7, 0xF, 4, 0xC, 8, 0x13, 4, 0xB, 7, 0x10, 4, 0xC, 8, 0x17, 4, 0xB, 7, 0xF, 4, 0xC, 8, 0x14, 4, 0xB, 7, 0x10, 4, 0xC, 8, 0x1C, 4, 0xB, 7, 0xF, 4, 0xC, 8, 0x13, 4, 0xB, 7, 0x10, 4, 0xC, 8, 0x18, 4, 0xB, 7, 0xF, 4, 0xC, 8, 0x14, 4, 0xB, 7, 0x10, 4, 0xC, 8, 3, 4, 0xB, 7, 0xF, 4, 0xC, 8, 0x13, 4, 0xB, 7, 0x10, 4, 0xC, 8, 0x17, 4, 0xB, 7, 0xF, 4, 0xC, 8, 0x14, 4, 0xB, 7, 0x10, 4, 0xC, 8, 0x1B, 4, 0xB, 7, 0xF, 4, 0xC, 8, 0x13, 4, 0xB, 7, 0x10, 4, 0xC, 8, 0x18, 4, 0xB, 7, 0xF, 4, 0xC, 8, 0x14, 4, 0xB, 7, 0x10, 4, 0xC, 8, 1, 4, 0xB, 7, 0xF, 4, 0xC, 8, 0x13, 4, 0xB, 7, 0x10, 4, 0xC, 8, 0x17, 4, 0xB, 7, 0xF, 4, 0xC, 8, 0x14, 4, 0xB, 7, 0x10, 4, 0xC, 8, 0x1C, 4, 0xB, 7, 0xF, 4, 0xC, 8, 0x13, 4, 0xB, 7, 0x10, 4, 0xC, 8, 0x18, 4, 0xB, 7, 0xF, 4, 0xC, 8, 0x14, 4, 0xB, 7, 0x10, 4, 0xC, 8, 3 },
};
#endif

#ifdef SKIP_ASM
DECODETABLEENTRY kDecodeTable[29] = {
    { 1, 8, 0.0f }, { 1, 7, 0.0f }, { 0, 8, 0.0f }, { 0, 7, 0.0f },
    { 0, 2, 0.0f }, { 0, 2, -1.0f }, { 0, 2, 1.0f }, { 0, 3, -1.0f },
    { 0, 3, 1.0f }, { 1, 4, -2.0f }, { 1, 4, 2.0f }, { 1, 3, -2.0f },
    { 1, 3, 2.0f }, { 1, 5, -3.0f }, { 1, 5, 3.0f }, { 1, 4, -3.0f },
    { 1, 4, 3.0f }, { 1, 6, -4.0f }, { 1, 6, 4.0f }, { 1, 5, -4.0f },
    { 1, 5, 4.0f }, { 1, 7, -5.0f }, { 1, 7, 5.0f }, { 1, 6, -5.0f },
    { 1, 6, 5.0f }, { 1, 8, -6.0f }, { 1, 8, 6.0f }, { 1, 7, -6.0f },
    { 1, 7, 6.0f },
};
#endif
