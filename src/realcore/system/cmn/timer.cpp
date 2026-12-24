#include "common.h"

#ifdef SKIP_ASM
#include "realtimer.h"
#include "synctask.h"

extern int D_003BBABC; // the tick the timeout ends at (SSX 3's timertimeout)
extern int D_003BBAC0; // the tick of the last TIMER_elapsedticks call (timerlastelapsed)
#endif

INCLUDE_ASM("realcore/system/cmn/timer", func_0023EF10);

INCLUDE_ASM("realcore/system/cmn/timer", func_0023EF70);

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_reset);
#ifdef SKIP_ASM
void TIMER_reset(void)
{
    D_003BBA8C = 0;
    D_003BBABC = D_003BBAC0 = D_003BBA8C;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_gettick);
#ifdef SKIP_ASM
int TIMER_gettick(void)
{
    return D_003BBA8C;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", func_0023EFD0);

INCLUDE_ASM("realcore/system/cmn/timer", func_0023EFE8);

INCLUDE_ASM("realcore/system/cmn/timer", func_0023F030);

INCLUDE_ASM("realcore/system/cmn/timer", func_0023F040);

INCLUDE_ASM("realcore/system/cmn/timer", func_0023F058);
