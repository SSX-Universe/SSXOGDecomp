#include "common.h"

#ifdef SKIP_ASM
extern signed char* D_002C5BF4;     // per byte: 0 a literal, 1 the escape, -1 a pair
extern unsigned char* D_002C5BF8;   // a pair's first byte
extern unsigned char* D_002C5BFC;   // a pair's second byte
extern const unsigned char* D_002C5C00; // the data being read
extern unsigned char* D_002C5C04;   // where the output goes
extern "C" void func_0023F090(unsigned char code);
#endif

INCLUDE_ASM("realcore/codec/cmn/unbtree", func_0023F090);
#ifdef SKIP_ASM
// Writes what a code stands for.
extern "C" void func_0023F090(unsigned char code)
{
    if (D_002C5BF4[code] != 0) {
        func_0023F090(D_002C5BF8[code]);
        func_0023F090(D_002C5BFC[code]);
    } else {
        *D_002C5C04++ = code;
    }
}
#endif

INCLUDE_ASM("realcore/codec/cmn/unbtree", func_0023F100);
#ifdef SKIP_ASM
// 39.5%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Unpacks byte-pair (BTree) data; returns the unpacked size.
extern "C" int func_0023F100(const unsigned char* src, unsigned char* dest)
{
    signed char flags[256];
    unsigned char first[256];
    unsigned char second[256];
    int size = 0;
    int i;

    D_002C5C00 = src;
    D_002C5C04 = dest;
    D_002C5BF4 = flags;
    D_002C5BF8 = first;
    D_002C5BFC = second;
    if (src == 0) {
        return 0;
    }
    if (((src[0] << 8) | src[1]) == 0x47FB) {
        D_002C5C00 = src + 5;
    } else {
        D_002C5C00 = src + 2;
    }
    size = D_002C5C00[0] << 16;
    size |= D_002C5C00[1] << 8;
    size |= D_002C5C00[2];
    D_002C5C00 += 3;
    for (i = 0; i < 256; i++) {
        flags[i] = 0;
    }
    flags[*D_002C5C00++] = 1;
    int pairs = *D_002C5C00++;
    for (i = 0; i < pairs; i++) {
        unsigned char code = *D_002C5C00++;

        first[code] = *D_002C5C00++;
        second[code] = *D_002C5C00++;
        flags[code] = -1;
    }
    for (;;) {
        unsigned char code = *D_002C5C00++;
        int flag = D_002C5BF4[code];

        if (flag != 0) {
            if (flag < 0) {
                func_0023F090(D_002C5BF8[code]);
                func_0023F090(D_002C5BFC[code]);
                continue;
            }
            code = *D_002C5C00++;
            if (code == 0) {
                break;
            }
        }
        *D_002C5C04++ = code;
    }
    return size;
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
signed char* D_002C5BF4;
unsigned char* D_002C5BF8;
unsigned char* D_002C5BFC;
const unsigned char* D_002C5C00;
unsigned char* D_002C5C04;
#endif
