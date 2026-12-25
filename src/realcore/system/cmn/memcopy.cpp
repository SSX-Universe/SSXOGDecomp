// Descriptive file name (the real one isn't known).
#include "common.h"
INCLUDE_ASM("realcore/system/cmn/memcopy", MEM_copy);
#ifdef SKIP_ASM
// 0.0%: checked against the assembly; the same logic. The original is hand-written assembly
// The original is assembly. Copies size bytes forwards: a byte at a time until dest is 16-byte aligned, then, when src
// is aligned too, 0x80 bytes a pass and 8 at a time. Blocks under 18 bytes, and blocks whose src isn't aligned then,
// go byte by byte. Declared in string.h.
extern "C" void MEM_copy(void* dest, const void* src, int size)
{
    unsigned char* d = static_cast<unsigned char*>(dest);
    const unsigned char* s = static_cast<const unsigned char*>(src);

    if (size >= 0x12) {
        while (reinterpret_cast<unsigned int>(d) & 0xF) {
            size--;
            if (size <= 0) {
                return;
            }
            *d++ = *s++;
        }
        if ((reinterpret_cast<unsigned int>(s) & 0xF) == 0) {
            unsigned long* dl = reinterpret_cast<unsigned long*>(d);
            const unsigned long* sl = reinterpret_cast<const unsigned long*>(s);
            for (; size >= 0x80; size -= 0x80) {
                // (retail moves this block with eight 128-bit loads and stores)
                for (int i = 0; i < 16; i++) {
                    *dl++ = *sl++;
                }
            }
            for (; size >= 8; size -= 8) {
                *dl++ = *sl++;
            }
            d = reinterpret_cast<unsigned char*>(dl);
            s = reinterpret_cast<const unsigned char*>(sl);
        }
    }
    while (--size >= 0) {
        *d++ = *s++;
    }
}
#endif
