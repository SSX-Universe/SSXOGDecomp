#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#include "realmem.h"
#include "stdlib.h"
#endif

INCLUDE_ASM("mem/memstd", MEM_shutdown);
#ifdef SKIP_ASM
// At exit: removes every class and frees the default heap. The memory of the other classes is their makers'.
extern "C" void MEM_shutdown(void)
{
    for (int i = 0; i < NUMMEMCLASSES; i++) {
        if (memclass[i] != 0) {
            MEMCLASS_remove(i);
        }
    }
    if (gDefaultHeap != 0) {
        libc__free(gDefaultHeap);
    }
    gDefaultHeap = 0;
}
#endif

INCLUDE_ASM("mem/memstd", func_0023B458);
#ifdef SKIP_ASM
extern "C" int func_0023B458(void)
{
    return 0;
}
#endif

INCLUDE_ASM("mem/memstd", MEM_size);
#ifdef SKIP_ASM
// The size of an allocated block.
extern "C" int MEM_size(void* data)
{
    return (static_cast<MEMBLOCK*>(data) - 1)->size;
}
#endif

INCLUDE_ASM("mem/memstd", MEM_name);
#ifdef SKIP_ASM
// The name stored after a block's data, or 0.
extern "C" const char* MEM_name(void* data)
{
    MEMBLOCK* block = static_cast<MEMBLOCK*>(data) - 1;
    const char* name = 0;

    if (block->type & 0x100) {
        name = static_cast<char*>(data) + block->size + memclass[block->type & MEMF_CLASS]->infosize;
    }
    return name;
}
#endif

INCLUDE_ASM("mem/memstd", MEM_blocktype);
#ifdef SKIP_ASM
extern "C" int MEM_blocktype(void* data)
{
    return (static_cast<MEMBLOCK*>(data) - 1)->type;
}
#endif

INCLUDE_ASM("mem/memstd", MEM_tailsize);
#ifdef SKIP_ASM
extern "C" int MEM_tailsize(int type)
{
    return memclass[type & MEMF_CLASS]->infosize;
}
#endif

#ifdef SKIP_ASM
void* gDefaultHeap = 0;
// Nothing in the program refers to these.
int D_002C5AD8 = 160;
int D_002C5ADC = 100;
int D_002C5AE0 = 0;
int D_002C5AE4 = 0;
int D_002C5AE8 = 160;
int D_002C5AEC = 100;
int D_002C5AF0 = 0;
int D_002C5AF4 = 0;
int D_002C5AF8 = 0;
int D_002C5AFC = 0;
int D_002C5B00 = 65536;
#endif
