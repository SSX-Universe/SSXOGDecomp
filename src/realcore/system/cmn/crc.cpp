#include "common.h"

#ifdef SKIP_ASM
extern unsigned char kMemCRCTable[512];
#endif

INCLUDE_ASM("realcore/system/cmn/crc", MEM_checksum);
#ifdef SKIP_ASM
// 53.9%: the constants and offsets still differ (scripts/behaviour_diff.py)
// A 16-bit CRC over two byte tables.
extern "C" unsigned int MEM_checksum(const unsigned char* data, int size)
{
    const unsigned char* table = kMemCRCTable;
    unsigned int high = 0xFB;
    unsigned int low = 0xEA;

    for (size -= 4; size >= 0; size -= 4) {
        for (int i = 0; i < 2; i++) {
            unsigned int a = data[0] ^ low;
            unsigned int b = data[1] ^ (table[a] ^ high);

            low = table[b] ^ table[a + 256];
            high = table[b + 256];
            data += 2;
        }
    }
    for (size += 3; size >= 0; size--) {
        unsigned int a = *data++ ^ low;

        low = table[a] ^ high;
        high = table[a + 256];
    }
    return low | (high << 8);
}
#endif
