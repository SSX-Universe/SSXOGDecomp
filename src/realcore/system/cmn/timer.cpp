#include "common.h"

#ifdef SKIP_ASM
#include "realtimer.h"
#include "synctask.h"

extern int D_002C5B04; // the tick the timeout ends at (SSX 3's timertimeout)
extern int D_002C5B08; // the tick of the last TIMER_elapsedticks call (timerlastelapsed)
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_reset);
#ifdef SKIP_ASM
extern "C" void TIMER_reset(void)
{
    D_002C5A9C = 0;
    D_002C5B04 = D_002C5B08 = D_002C5A9C;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_gettick);
#ifdef SKIP_ASM
extern "C" int TIMER_gettick(void)
{
    return D_002C5A9C;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_elapsedticks);
#ifdef SKIP_ASM
extern "C" int TIMER_elapsedticks(void)
{
    int last = D_002C5B08;
    int now = D_002C5A9C;

    D_002C5B08 = now;
    return now - last;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_waitticks);
#ifdef SKIP_ASM
extern "C" void TIMER_waitticks(int ticks)
{
    int end = D_002C5A9C + ticks;

    while (D_002C5A9C - end < 0) {
        SYNCTASK_run(0);
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_settimeout);
#ifdef SKIP_ASM
extern "C" void TIMER_settimeout(int ticks)
{
    D_002C5B04 = D_002C5A9C + ticks;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_testtimeout);
#ifdef SKIP_ASM
extern "C" int TIMER_testtimeout(void)
{
    if (D_002C5A9C - D_002C5B04 > -1) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_waittimeout);
#ifdef SKIP_ASM
extern "C" void TIMER_waittimeout(void)
{
    while (!TIMER_testtimeout()) {
        SYNCTASK_run(0);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int D_002C5B04 = 0;
int D_002C5B08 = 0;
#endif
