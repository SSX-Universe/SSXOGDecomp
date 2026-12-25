#include "common.h"

INCLUDE_ASM("realcore/system/cmn/getm", func_0023B9EC);
#ifdef SKIP_ASM
// 30.7%: checked against the assembly; the same logic. The original is hand-written assembly
// Reads a big-endian number of 1 to 4 bytes.
extern "C" unsigned int func_0023B9EC(const unsigned char* data, int bytes)
{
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

INCLUDE_ASM("realcore/system/cmn/getm", func_0023BA54);
#ifdef SKIP_ASM
// 68.8%: checked against the assembly; the same logic. The original is hand-written assembly
// Reads a little-endian number of 1 to 4 bytes (the original loads it with lwl/lwr).
extern "C" unsigned int func_0023BA54(const unsigned char* data, int bytes)
{
    struct __attribute__((packed)) Word {
        unsigned int value;
    };
    int shift = 32 - bytes * 8;

    return (reinterpret_cast<const Word*>(data)->value << shift) >> shift;
}
#endif

INCLUDE_ASM("realcore/system/cmn/getm", func_0023BA74);
#ifdef SKIP_ASM
// 57.5%: checked against the assembly; the same logic. The original is hand-written assembly
// Writes a big-endian number.
extern "C" void func_0023BA74(void* dest, unsigned int value, int bytes)
{
    unsigned char* out = static_cast<unsigned char*>(dest) + (bytes - 1);

    for (bytes--; bytes >= 0; bytes--) {
        *out-- = value;
        value >>= 8;
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/getm", func_0023BA9C);
#ifdef SKIP_ASM
// 41.7%: checked against the assembly; the same logic. The original is hand-written assembly
// Writes a little-endian number.
extern "C" void func_0023BA9C(void* dest, unsigned int value, int bytes)
{
    unsigned char* out = static_cast<unsigned char*>(dest);

    for (bytes--; bytes >= 0; bytes--) {
        *out++ = value;
        value >>= 8;
    }
}
#endif
