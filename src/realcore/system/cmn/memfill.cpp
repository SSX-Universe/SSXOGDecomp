#include "common.h"

INCLUDE_ASM("realcore/system/cmn/memfill", MEM_fill);
#ifdef SKIP_ASM
// 0.0%: checked against the assembly; the same logic. The original is hand-written assembly
// The original is assembly (128-bit stores). Fills with the value's bytes; under 18 bytes only its low byte is used.
extern "C" void MEM_fill(void* dest, unsigned int value, int size)
{
    unsigned char* out = static_cast<unsigned char*>(dest);
    unsigned char pattern[8];
    int i;

    for (i = 0; i < 8; i++) {
        pattern[i] = value >> ((i & 3) * 8);
    }
    if (size < 18) {
        for (i = 0; i < size; i++) {
            out[i] = pattern[0];
        }
        return;
    }
    if (reinterpret_cast<unsigned int>(out) & 0xF) {
        int head = 8 - (reinterpret_cast<unsigned int>(out) & 7);

        for (i = 0; i < head; i++) {
            *out++ = pattern[i];
        }
        size -= head;
    }
    for (; size >= 8; size -= 8) {
        for (i = 0; i < 8; i++) {
            *out++ = pattern[i];
        }
    }
    for (i = 8 - size; i < 8; i++) {
        *out++ = pattern[i];
    }
}
#endif
