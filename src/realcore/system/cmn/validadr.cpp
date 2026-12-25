#include "common.h"

INCLUDE_ASM("realcore/system/cmn/validadr", MEM_validaddress);
#ifdef SKIP_ASM
// Every address but 0 passes.
extern "C" int MEM_validaddress(const void* address, int size, int flags)
{
    return address != 0;
}
#endif
