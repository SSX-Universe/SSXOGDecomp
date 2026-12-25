#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#endif

INCLUDE_ASM("mem/galloc", func_0023A428);
#ifdef SKIP_ASM
extern "C" int func_0023A428(void* block)
{
    return REAL__MEM_free(block);
}
#endif
