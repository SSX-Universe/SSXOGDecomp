#include "common.h"

#ifdef SKIP_ASM
extern unsigned char D_002A3408[512];
#endif

INCLUDE_ASM("realcore/system/cmn/crc", func_0023B924);
#ifdef SKIP_ASM
// 0.0%: checked against the assembly; the same logic. The original is hand-written assembly
// A 16-bit CRC over two byte tables.
extern "C" unsigned int func_0023B924(const unsigned char* data, int size)
{
    const unsigned char* table = D_002A3408;
    unsigned int high = 0xFB;
    unsigned int low = 0xEA;

    for (size -= 4; size >= 0; size -= 4) {
        unsigned int a;

        a = data[0] ^ low;
        low = table[a] ^ high;
        high = table[a + 256];
        a = data[1] ^ low;
        low = table[a] ^ high;
        high = table[a + 256];
        a = data[2] ^ low;
        low = table[a] ^ high;
        high = table[a + 256];
        a = data[3] ^ low;
        low = table[a] ^ high;
        high = table[a + 256];
        data += 4;
    }
    for (size += 3; size >= 0; size--) {
        unsigned int a = *data++ ^ low;

        low = table[a] ^ high;
        high = table[a + 256];
    }
    return low | (high << 8);
}
#endif
