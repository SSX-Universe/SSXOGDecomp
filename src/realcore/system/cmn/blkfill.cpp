#include "common.h"

#ifdef SKIP_ASM
extern "C" void MEM_fill(void* dest, unsigned int value, int size);
#endif

INCLUDE_ASM("realcore/system/cmn/blkfill", func_0023B8C8);
#ifdef SKIP_ASM
// 65.0%: checked against the assembly; the same logic. Registers, instruction order or layout differ
extern "C" void func_0023B8C8(void* dest, int size, unsigned char value)
{
    unsigned int byte = value;

    MEM_fill(dest, ((byte << 24) | byte) | ((byte << 8) | (byte << 16)), size);
}
#endif

INCLUDE_ASM("realcore/system/cmn/blkfill", func_0023B8F0);
#ifdef SKIP_ASM
extern "C" void func_0023B8F0(void* dest, int size, unsigned short value)
{
    MEM_fill(dest, value | (value << 16), size);
}
#endif

INCLUDE_ASM("realcore/system/cmn/blkfill", func_0023B908);
#ifdef SKIP_ASM
extern "C" void func_0023B908(void* dest, int size, unsigned int value)
{
    MEM_fill(dest, value, size);
}
#endif

INCLUDE_ASM("realcore/system/cmn/blkfill", func_0023B918);
#ifdef SKIP_ASM
extern "C" void func_0023B918(void* dest, int size)
{
    MEM_fill(dest, 0, size);
}
#endif
