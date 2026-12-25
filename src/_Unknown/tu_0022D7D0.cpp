#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"

// The sound library's copy and clear. The originals are assembly; they move 128 bytes a turn where they can.
typedef int quad __attribute__((mode(TI))); // 128 bits: lq and sq
#endif

INCLUDE_ASM("_Unknown/tu_0022D7D0", func_0022D7D0);
#ifdef SKIP_ASM
// 5.4%: the original is hand-written assembly; this C++ does the same, checked against the assembly
// The original is assembly (lq/sq), with a second entry (func_0022D8A0) for an unaligned destination.
extern "C" void func_0022D7D0(void* dest, const void* src, int size)
{
    char* to = static_cast<char*>(dest);
    const char* from = static_cast<const char*>(src);

    if (size >= 18) {
        while (reinterpret_cast<int>(to) & 0xF) {
            if (--size <= 0) {
                return;
            }
            *to++ = *from++;
        }
        if ((reinterpret_cast<int>(from) & 0xF) == 0) {
            for (size -= 128; size >= 0; size -= 128) {
                const quad* in = reinterpret_cast<const quad*>(from);
                quad* out = reinterpret_cast<quad*>(to);

                for (int i = 0; i < 8; i++) {
                    out[i] = in[i];
                }
                from += 128;
                to += 128;
            }
            for (size += 120; size >= 0; size -= 8) {
                *reinterpret_cast<long*>(to) = *reinterpret_cast<const long*>(from);
                from += 8;
                to += 8;
            }
            size += 8;
        }
    }
    while (--size >= 0) {
        *to++ = *from++;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0022D7D0", func_0022D8C8);
#ifdef SKIP_ASM
// 0.0%: the original is hand-written assembly; this C++ does the same, checked against the assembly
// The original is assembly (sq, and sdr/sdl for the unaligned ends).
extern "C" void func_0022D8C8(void* dest, int size)
{
    char* to = static_cast<char*>(dest);

    if (size >= 18) {
        while (reinterpret_cast<int>(to) & 0xF) {
            *to++ = 0;
            size--;
        }
        for (size -= 128; size >= 0; size -= 128) {
            quad* out = reinterpret_cast<quad*>(to);

            for (int i = 0; i < 8; i++) {
                out[i] = 0;
            }
            to += 128;
        }
        for (size += 120; size >= 0; size -= 8) {
            *reinterpret_cast<long*>(to) = 0;
            to += 8;
        }
        size += 8;
    }
    while (--size >= 0) {
        *to++ = 0;
    }
}
#endif
