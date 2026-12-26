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
// Unpacks a "btree" file: some byte values stand for a pair of others, which may be pairs too. One value says that
// the next byte is meant as it is, or, before a 0, that this is the end. Returns the unpacked size.
extern "C" int UNBTREE_decode(const unsigned char* src, unsigned char* dest)
{
    signed char flags[256];
    unsigned char first[256];
    unsigned char second[256];
    int size = 0;

    gUnbtreeSrc = src;
    gUnbtreeDest = dest;
    gUnbtreeFlags = flags;
    gUnbtreeFirst = first;
    gUnbtreeSecond = second;
    if (src != 0) {
        int type = *gUnbtreeSrc++;
        type = (type << 8) + *gUnbtreeSrc;
        gUnbtreeSrc = src + 2;
        if (type == 0x47FB) {
            gUnbtreeSrc = src + 5;
        }

        size = *gUnbtreeSrc++;
        size = (size << 8) + *gUnbtreeSrc++;
        size = (size << 8) + *gUnbtreeSrc++;
        unsigned char node;
        int i;

        for (i = 0; i < 256; i++) {
            gUnbtreeFlags[i] = 0;
        }
        unsigned char escape = *gUnbtreeSrc++;
        gUnbtreeFlags[escape] = 1;
        int count = *gUnbtreeSrc++;
        i = 0;
        if (i < count) do {
            node = *gUnbtreeSrc++;
            gUnbtreeFirst[node] = *gUnbtreeSrc++;
            gUnbtreeSecond[node] = *gUnbtreeSrc++;
            gUnbtreeFlags[node] = -1;
            i++;
        } while (i < count);
        while (true) {
            node = *gUnbtreeSrc++;
            int flag = gUnbtreeFlags[node];
            if (flag == 0) {
                *gUnbtreeDest++ = node;
            } else if (flag < 0) {
                UNBTREE_write(gUnbtreeFirst[node]);
                UNBTREE_write(gUnbtreeSecond[node]);
            } else {
                node = *gUnbtreeSrc++;
                if (node == 0) {
                    break;
                }
                *gUnbtreeDest++ = node;
            }
        }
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
