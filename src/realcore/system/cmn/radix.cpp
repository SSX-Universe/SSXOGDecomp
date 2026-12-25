#include "common.h"

#ifdef SKIP_ASM
extern "C" void MEM_fill(void* dest, unsigned int value, int size);
extern "C" void MEM_move(void* dest, const void* src, int size);
#endif

INCLUDE_ASM("realcore/system/cmn/radix", MEM_bcopy);
#ifdef SKIP_ASM
// MEM_move with the source first.
extern "C" void MEM_bcopy(const void* src, void* dest, int size)
{
    MEM_move(dest, src, size);
}
#endif

INCLUDE_ASM("realcore/system/cmn/radix", SORT_radix);
#ifdef SKIP_ASM
// Sorts words by their low 16 bits, highest first, with a radix sort that uses temp.
extern "C" void SORT_radix(int count, int* values, int* temp)
{
    int counts[512]; // of the low byte, then of the high byte
    int* next[256];
    int* p;
    int i;
    int value;
    MEM_fill(counts, 0, sizeof(counts));
    for (i = count - 1; i >= 0; i--) {
        value = values[i];
        counts[value & 0xFF]++;
        counts[256 + (static_cast<unsigned int>(value) << 16 >> 24)]++;
    }
    p = temp;
    for (i = 255; i >= 0; i--) {
        next[i] = p;
        p += counts[i];
    }
    for (i = 0; i < count; i++) {
        value = values[i];
        *next[value & 0xFF]++ = value;
    }
    p = values;
    for (i = 255; i >= 0; i--) {
        next[i] = p;
        p += counts[256 + i];
    }
    for (i = 0; i < count; i++) {
        value = temp[i];
        *next[static_cast<unsigned int>(value) << 16 >> 24]++ = value;
    }
}
#endif
