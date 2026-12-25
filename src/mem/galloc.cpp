#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#endif

INCLUDE_ASM("mem/galloc", func_0023A428);
#ifdef SKIP_ASM
// 17.5%: same calls, offsets and constants; registers, instruction order or layout differ
extern "C" void func_0023A428(void* block)
{
    REAL__MEM_free(block);
}
#endif
