#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
extern int gMemReserve;         // bytes left to the rest of the program
extern const char D_002C5A28[]; // the main class's name
extern void* gDefaultHeap;       // the memory the classes were set up in
extern char D_002D8807[];      // the end of the program
extern "C" {
void* func_002645C0(void); // the end of memory
void* func_00259AC0(int size);
void REAL_addexit(void (*function)(void));
void func_0023B3E8(void);
int func_0023B458(void);
}
int MEMCLASS_create(int classID, const char* name, void* memory, int size, int minBlock, int alignment, int infosize,
                  int endmarks, int arg9, int names, int lock, int (*arg12)(void));
#endif

INCLUDE_ASM("mem/meminit", func_0023B1C8);
#ifdef SKIP_ASM
// 77.2%: checked against the assembly; the same logic. Registers and instruction order differ; agrees with retail when run (100 trials, 98% covered)
// Sets up the main memory class in all the free memory.
extern "C" int func_0023B1C8(void)
{
    int size = reinterpret_cast<char*>(func_002645C0()) - D_002D8807 - gMemReserve;
    REAL_addexit(func_0023B3E8);
    void* memory = func_00259AC0(size);
    int free;

    if (memory != 0) {
        gDefaultHeap = memory;
        free = MEMCLASS_create(0, D_002C5A28, memory, size, 0x40, 0x80, 0, 0, 0, 0, 1, func_0023B458);
        memclass[1] = memclass[0];
        if (gDefaultHeap == 0) {
            gDefaultHeap = memory;
        }
    } else {
        gDefaultHeap = 0;
        free = 0;
    }
    return free;
}
#endif

INCLUDE_ASM("mem/meminit", MEM_initadr);
#ifdef SKIP_ASM
// 99.8%: checked against the assembly; the same logic. Registers and instruction order differ
// Sets up the main memory class in the caller's memory.
extern "C" int MEM_initadr(void* memory, int size)
{
    int free = MEMCLASS_create(0, D_002C5A28, memory, size, 0x40, 0x80, 0, 0, 0, 0, 1, func_0023B458);

    memclass[1] = memclass[0];
    if (gDefaultHeap == 0) {
        gDefaultHeap = memory;
    }
    return free;
}
#endif

INCLUDE_ASM("mem/meminit", func_0023B328);
#ifdef SKIP_ASM
// 84.2%: checked against the assembly; the same logic. Registers and instruction order differ; agrees with retail when run (100 trials, 98% covered)
// Sets up the main memory class in an allocation of the given size.
extern "C" int func_0023B328(int size)
{
    REAL_addexit(func_0023B3E8);
    void* memory = func_00259AC0(size);
    int free;

    if (memory != 0) {
        gDefaultHeap = memory;
        free = MEMCLASS_create(0, D_002C5A28, memory, size, 0x40, 0x80, 0, 0, 0, 0, 1, func_0023B458);
        memclass[1] = memclass[0];
        if (gDefaultHeap == 0) {
            gDefaultHeap = memory;
        }
    } else {
        gDefaultHeap = 0;
        free = 0;
    }
    return free;
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int gMemReserve = 0x2000;
#endif
