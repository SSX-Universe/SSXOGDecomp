#include "common.h"

INCLUDE_ASM("realcore/system/cmn/nullfunc", returnZero);
#ifdef SKIP_ASM
extern "C" int returnZero(void)
{
    return 0;
}
#endif
