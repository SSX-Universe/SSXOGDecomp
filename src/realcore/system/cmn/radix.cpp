#include "common.h"

#ifdef SKIP_ASM
extern "C" void MEM_fill(void* dest, unsigned int value, int size);
extern "C" void MEM_move(void* dest, const void* src, int size);
#endif

INCLUDE_ASM("realcore/system/cmn/radix", func_0023BD30);
#ifdef SKIP_ASM
// MEM_move with the source first.
extern "C" void func_0023BD30(const void* src, void* dest, int size)
{
    MEM_move(dest, src, size);
}
#endif

INCLUDE_ASM("realcore/system/cmn/radix", func_0023BD40);
#ifdef SKIP_ASM
// 91.6%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Sorts words by their low 16 bits, highest first, with a radix sort that uses temp.
extern "C" void func_0023BD40(int count, unsigned int* data, unsigned int* temp)
{
    int counts[2][256];
    unsigned int* next[256];
    int i;

    MEM_fill(counts, 0, sizeof(counts));
    for (i = count - 1; i >= 0; i--) {
        unsigned int value = data[i];

        counts[0][value & 0xFF]++;
        counts[1][(value >> 8) & 0xFF]++;
    }

    unsigned int* out = temp;
    for (i = 255; i >= 0; i--) {
        next[i] = out;
        out += counts[0][i];
    }
    for (i = 0; i < count; i++) {
        unsigned int value = data[i];

        *next[value & 0xFF]++ = value;
    }

    out = data;
    for (i = 255; i >= 0; i--) {
        next[i] = out;
        out += counts[1][i];
    }
    for (i = 0; i < count; i++) {
        *next[(temp[i] >> 8) & 0xFF]++ = temp[i];
    }
}
#endif
