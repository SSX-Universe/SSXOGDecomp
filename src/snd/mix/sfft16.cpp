#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern "C" int SFILTER_ft16(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
#endif

INCLUDE_ASM("snd/mix/sfft16", SFILTER_ft16init);
#ifdef SKIP_ASM
extern "C" void SFILTER_ft16init(SFILTERNODE* node)
{
    node->filterfn = SFILTER_ft16;
}
#endif

INCLUDE_ASM("snd/mix/sfft16", SFILTER_ft16);
#ifdef SKIP_ASM
// Turns the floats of its source into 16 bits.
extern "C" int SFILTER_ft16(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    if (node->pfnnext != 0) {
        int result = node->pfnnext->filterfn(node->pfnnext, frames, out, temp, node->requester);

        if (result <= 0) {
            return result;
        }
    }
    MIXI_convertfloatto16(frames, reinterpret_cast<const float*>(temp), out);
    return frames;
}
#endif

INCLUDE_ASM("snd/mix/sfft16", MIXI_convertfloatto16);
#ifdef SKIP_ASM
// 0.0%: the original is hand-written assembly; this C++ does the same, checked against the assembly
// The original is assembly. Clamps floats to 16 bits: the odd ones one at a time, then four at a time, at least four.
extern "C" void MIXI_convertfloatto16(int count, const float* src, short* dest)
{
    for (int odd = count & 3; odd > 0; odd--, count--) {
        float x = *src++;

        x = x < -32768.0f ? -32768.0f : x;
        x = x > 32767.0f ? 32767.0f : x;
        *dest++ = static_cast<int>(x);
    }
    do {
        for (int i = 0; i < 4; i++) {
            float x = src[i];

            x = x < -32768.0f ? -32768.0f : x;
            x = x > 32767.0f ? 32767.0f : x;
            dest[i] = static_cast<int>(x);
        }
        src += 4;
        dest += 4;
        count -= 4;
    } while (count > 0);
}
#endif

INCLUDE_ASM("snd/mix/sfft16", MIXI_convertmixto16);
#ifdef SKIP_ASM
// 0.0%: the original is hand-written assembly; this C++ does the same, checked against the assembly
// The original is assembly (MMI). Turns mix samples into 16 bits, 16 at a time: drops the 7 fraction bits and clamps.
extern "C" void MIXI_convertmixto16(int frames, const int* src, short* dest)
{
    do {
        for (int i = 0; i < 16; i++) {
            int x = src[i] >> 7;

            if (x > 0x7FFF) {
                x = 0x7FFF;
            }
            if (x < -0x8000) {
                x = -0x8000;
            }
            dest[i] = x;
        }
        frames -= 16;
        src += 16;
        dest += 16;
    } while (frames > 0);
}
#endif
