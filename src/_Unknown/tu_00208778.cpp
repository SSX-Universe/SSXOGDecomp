#include "common.h"
#ifdef SKIP_ASM
#include "realmem.h"
#endif

// Seven callbacks between sound/soundsys and sound/speechsys: the file and memory functions that library code at
// 0x240000-0x243000 calls. The argument types of the pass-through ones are not known.

#ifdef SKIP_ASM
extern "C" {
int FILE_exists(const char* name);
int FILESYS_opensync(const char* name, int mode, int priority, int unknown);
int FILESYS_writesync(int a, int b, int c, int d, int priority);
int FILESYS_closesync(int a, int priority);
int TIMER_gettick(int a);
}
#endif

INCLUDE_ASM("_Unknown/tu_00208778", spchFileExists);
#ifdef SKIP_ASM
extern "C" int spchFileExists(const char* name)
{
    return FILE_exists(name);
}
#endif

INCLUDE_ASM("_Unknown/tu_00208778", spchFileOpen);
#ifdef SKIP_ASM
extern "C" int spchFileOpen(const char* name, int unknown)
{
    return FILESYS_opensync(name, 2, 100, unknown);
}
#endif

INCLUDE_ASM("_Unknown/tu_00208778", spchFileWrite);
#ifdef SKIP_ASM
extern "C" int spchFileWrite(int a, int b, int c, int d)
{
    return FILESYS_writesync(a, b, c, d, 100);
}
#endif

INCLUDE_ASM("_Unknown/tu_00208778", spchFileClose);
#ifdef SKIP_ASM
extern "C" int spchFileClose(int a)
{
    return FILESYS_closesync(a, 100);
}
#endif

INCLUDE_ASM("_Unknown/tu_00208778", spchGetTick);
#ifdef SKIP_ASM
extern "C" int spchGetTick(int a)
{
    return TIMER_gettick(a);
}
#endif

INCLUDE_ASM("_Unknown/tu_00208778", spchAlloc);
#ifdef SKIP_ASM
extern "C" void* spchAlloc(const char* name, long size)
{
    return REAL__MEM_alloc(name, size, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00208778", spchFree);
#ifdef SKIP_ASM
extern "C" void spchFree(void* block)
{
    REAL__MEM_free(block);
}
#endif
