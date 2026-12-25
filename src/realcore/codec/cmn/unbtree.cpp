#include "common.h"

#ifdef SKIP_ASM
extern signed char* gUnbtreeFlags;     // per byte: 0 a literal, 1 the escape, -1 a pair
extern unsigned char* gUnbtreeFirst;   // a pair's first byte
extern unsigned char* gUnbtreeSecond;   // a pair's second byte
extern const unsigned char* gUnbtreeSrc; // the data being read
extern unsigned char* gUnbtreeDest;   // where the output goes
extern "C" void UNBTREE_write(unsigned char code);
#endif

INCLUDE_ASM("realcore/codec/cmn/unbtree", UNBTREE_write);
#ifdef SKIP_ASM
// Writes what a code stands for.
extern "C" void UNBTREE_write(unsigned char code)
{
    if (gUnbtreeFlags[code] != 0) {
        UNBTREE_write(gUnbtreeFirst[code]);
        UNBTREE_write(gUnbtreeSecond[code]);
    } else {
        *gUnbtreeDest++ = code;
    }
}
#endif

INCLUDE_ASM("realcore/codec/cmn/unbtree", UNBTREE_decode);
#ifdef SKIP_ASM
// 39.5%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Unpacks byte-pair (BTree) data; returns the unpacked size.
extern "C" int UNBTREE_decode(const unsigned char* src, unsigned char* dest)
{
    signed char flags[256];
    unsigned char first[256];
    unsigned char second[256];
    int size = 0;
    int i;

    gUnbtreeSrc = src;
    gUnbtreeDest = dest;
    gUnbtreeFlags = flags;
    gUnbtreeFirst = first;
    gUnbtreeSecond = second;
    if (src == 0) {
        return 0;
    }
    if (((src[0] << 8) | src[1]) == 0x47FB) {
        gUnbtreeSrc = src + 5;
    } else {
        gUnbtreeSrc = src + 2;
    }
    size = gUnbtreeSrc[0] << 16;
    size |= gUnbtreeSrc[1] << 8;
    size |= gUnbtreeSrc[2];
    gUnbtreeSrc += 3;
    for (i = 0; i < 256; i++) {
        flags[i] = 0;
    }
    flags[*gUnbtreeSrc++] = 1;
    int pairs = *gUnbtreeSrc++;
    for (i = 0; i < pairs; i++) {
        unsigned char code = *gUnbtreeSrc++;

        first[code] = *gUnbtreeSrc++;
        second[code] = *gUnbtreeSrc++;
        flags[code] = -1;
    }
    for (;;) {
        unsigned char code = *gUnbtreeSrc++;
        int flag = gUnbtreeFlags[code];

        if (flag != 0) {
            if (flag < 0) {
                UNBTREE_write(gUnbtreeFirst[code]);
                UNBTREE_write(gUnbtreeSecond[code]);
                continue;
            }
            code = *gUnbtreeSrc++;
            if (code == 0) {
                break;
            }
        }
        *gUnbtreeDest++ = code;
    }
    return size;
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
signed char* gUnbtreeFlags;
unsigned char* gUnbtreeFirst;
unsigned char* gUnbtreeSecond;
const unsigned char* gUnbtreeSrc;
unsigned char* gUnbtreeDest;
#endif
