#include "common.h"
#ifdef SKIP_ASM
#include "realmem.h"
#endif

// Seven callbacks between sound/soundsys and sound/speechsys: the file and memory functions that library code at
// 0x240000-0x243000 calls. The argument types of the pass-through ones are not known.

#ifdef SKIP_ASM
extern "C" {
int func_002368E8(const char* name);
int func_00239FB0(const char* name, int mode, int priority, int unknown);
int func_0023A0D0(int a, int b, int c, int d, int priority);
int func_0023A180(int a, int priority);
int func_0023EFC0(int a);
}
#endif

INCLUDE_ASM("_Unknown/tu_00208778", func_00208778);
#ifdef SKIP_ASM
extern "C" int func_00208778(const char* name)
{
    return func_002368E8(name);
}
#endif

INCLUDE_ASM("_Unknown/tu_00208778", func_00208798);
#ifdef SKIP_ASM
extern "C" int func_00208798(const char* name, int unknown)
{
    return func_00239FB0(name, 2, 100, unknown);
}
#endif

INCLUDE_ASM("_Unknown/tu_00208778", func_002087C0);
#ifdef SKIP_ASM
extern "C" int func_002087C0(int a, int b, int c, int d)
{
    return func_0023A0D0(a, b, c, d, 100);
}
#endif

INCLUDE_ASM("_Unknown/tu_00208778", func_002087E0);
#ifdef SKIP_ASM
extern "C" int func_002087E0(int a)
{
    return func_0023A180(a, 100);
}
#endif

INCLUDE_ASM("_Unknown/tu_00208778", func_00208800);
#ifdef SKIP_ASM
extern "C" int func_00208800(int a)
{
    return func_0023EFC0(a);
}
#endif

INCLUDE_ASM("_Unknown/tu_00208778", func_00208820);
#ifdef SKIP_ASM
extern "C" void* func_00208820(const char* name, long size)
{
    return REAL__MEM_alloc(name, size, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00208778", func_00208848);
#ifdef SKIP_ASM
extern "C" void func_00208848(void* block)
{
    REAL__MEM_free(block);
}
#endif
