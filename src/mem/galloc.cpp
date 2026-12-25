#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#endif

INCLUDE_ASM("mem/galloc", MEM_gfree);
#ifdef SKIP_ASM
extern "C" int MEM_gfree(void* block)
{
    return REAL__MEM_free(block);
}
#endif
