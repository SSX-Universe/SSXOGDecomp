#include "common.h"
#ifdef SKIP_ASM
#include "realmem.h"
#include "filesys.h"
#include "filesys_internal.h"
#include "realtimer.h"
#endif

// Seven callbacks between sound/soundsys and sound/speechsys: the file and memory functions that library code at
// 0x240000-0x243000 calls. The argument types of the pass-through ones are not known.

#ifdef SKIP_ASM
#endif

INCLUDE_ASM("sound/speechcallbacks", spchFileExists);
#ifdef SKIP_ASM
extern "C" int spchFileExists(const char* name)
{
    return FILE_exists(name);
}
#endif

INCLUDE_ASM("sound/speechcallbacks", spchFileOpen);
#ifdef SKIP_ASM
extern "C" int spchFileOpen(const char* name, int* handle)
{
    return FILESYS_opensync(name, 2, 100, handle);
}
#endif

INCLUDE_ASM("sound/speechcallbacks", spchFileWrite);
#ifdef SKIP_ASM
extern "C" int spchFileWrite(int file, int offset, void* data, int size)
{
    return FILESYS_writesync(file, offset, data, size, 100);
}
#endif

INCLUDE_ASM("sound/speechcallbacks", spchFileClose);
#ifdef SKIP_ASM
extern "C" int spchFileClose(int a)
{
    return FILESYS_closesync(a, 100);
}
#endif

INCLUDE_ASM("sound/speechcallbacks", spchGetTick);
#ifdef SKIP_ASM
extern "C" int spchGetTick(int)
{
    return TIMER_gettick();
}
#endif

INCLUDE_ASM("sound/speechcallbacks", spchAlloc);
#ifdef SKIP_ASM
extern "C" void* spchAlloc(const char* name, long size)
{
    return REAL__MEM_alloc(name, size, 0);
}
#endif

INCLUDE_ASM("sound/speechcallbacks", spchFree);
#ifdef SKIP_ASM
extern "C" void spchFree(void* block)
{
    REAL__MEM_free(block);
}
#endif
