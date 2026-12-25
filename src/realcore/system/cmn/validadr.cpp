#include "common.h"

INCLUDE_ASM("realcore/system/cmn/validadr", func_0023BFE8);
#ifdef SKIP_ASM
// Every address but 0 passes.
extern "C" int func_0023BFE8(const void* address, int size, int flags)
{
    return address != 0;
}
#endif
