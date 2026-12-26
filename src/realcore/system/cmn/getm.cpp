#include "common.h"

INCLUDE_ASM("realcore/system/cmn/getm", getm);
#ifdef SKIP_ASM
// 30.7%: checked against the assembly; the same logic. The original is hand-written assembly
// Reads a big-endian number of 1 to 4 bytes.
extern "C" unsigned int getm(const void* source, int bytes)
{
    const unsigned char* data = static_cast<const unsigned char*>(source);

    if (bytes >= 3) {
        unsigned int value = (data[0] << 8) | data[1];
        if (bytes == 3) {
            return (value << 8) | data[2];
        }
        return (value << 16) | ((data[2] << 8) | data[3]);
    }
    if (bytes >= 2) {
        return (data[0] << 8) | data[1];
    }
    return data[0];
}
#endif

INCLUDE_ASM("realcore/system/cmn/getm", geti);
#ifdef SKIP_ASM
// 68.8%: checked against the assembly; the same logic. The original is hand-written assembly
// Reads a little-endian number of 1 to 4 bytes (the original loads it with lwl/lwr).
extern "C" unsigned int geti(const void* data, int bytes)
{
    struct __attribute__((packed)) Word {
        unsigned int value;
    };
    int shift = 32 - bytes * 8;

    return (static_cast<const Word*>(data)->value << shift) >> shift;
}
#endif

INCLUDE_ASM("realcore/system/cmn/getm", putm);
#ifdef SKIP_ASM
// 57.5%: checked against the assembly; the same logic. The original is hand-written assembly
// Writes a big-endian number.
extern "C" void putm(void* dest, unsigned int value, int bytes)
{
    unsigned char* out = static_cast<unsigned char*>(dest) + (bytes - 1);

    for (bytes--; bytes >= 0; bytes--) {
        *out-- = value;
        value >>= 8;
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/getm", puti);
#ifdef SKIP_ASM
// 41.7%: checked against the assembly; the same logic. The original is hand-written assembly
// Writes a little-endian number.
extern "C" void puti(void* dest, unsigned int value, int bytes)
{
    unsigned char* out = static_cast<unsigned char*>(dest);

    for (bytes--; bytes >= 0; bytes--) {
        *out++ = value;
        value >>= 8;
    }
}
#endif
