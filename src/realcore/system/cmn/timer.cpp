#include "common.h"

#ifdef SKIP_ASM
#include "realtimer.h"
#include "synctask.h"

extern int timertimeout; // the tick the timeout ends at (SSX 3's timertimeout)
extern int timerlastelapsed; // the tick of the last TIMER_elapsedticks call (timerlastelapsed)
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_reset);
#ifdef SKIP_ASM
extern "C" void TIMER_reset(void)
{
    ticks = 0;
    timertimeout = timerlastelapsed = ticks;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_gettick);
#ifdef SKIP_ASM
extern "C" int TIMER_gettick(void)
{
    return ticks;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_elapsedticks);
#ifdef SKIP_ASM
extern "C" int TIMER_elapsedticks(void)
{
    int last = timerlastelapsed;
    int now = ticks;

    timerlastelapsed = now;
    return now - last;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_waitticks);
#ifdef SKIP_ASM
extern "C" void TIMER_waitticks(int ticks)
{
    int end = ::ticks + ticks;

    while (::ticks - end < 0) {
        SYNCTASK_run(0);
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_settimeout);
#ifdef SKIP_ASM
extern "C" void TIMER_settimeout(int ticks)
{
    timertimeout = ::ticks + ticks;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_testtimeout);
#ifdef SKIP_ASM
// Whether the time set with TIMER_settimeout is up.
extern "C" int TIMER_testtimeout(void)
{
    if (ticks - timertimeout > -1) {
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
int timertimeout = 0;
int timerlastelapsed = 0;
#endif
