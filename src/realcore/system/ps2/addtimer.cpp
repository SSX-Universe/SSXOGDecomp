#include "common.h"

#ifdef SKIP_ASM
#include "realthread.h"
extern void (*tmrsub[8])(void); // the functions the timer interrupt calls (SSX 3's tmrsub)
#endif

INCLUDE_ASM("realcore/system/ps2/addtimer", TIMER_addtask);
#ifdef SKIP_ASM
// Adds func to the timer's client functions, unless it is there already or all eight slots are taken.
extern "C" void TIMER_addtask(void (*func)(void))
{
    int i;

    for (i = 0; i < 8; i++) {
        if (tmrsub[i] == func) {
            return;
        }
    }
    for (i = 0; i < 8; i++) {
        if (tmrsub[i] == 0) {
            tmrsub[i] = func;
            return;
        }
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/addtimer", TIMER_removetask);
#ifdef SKIP_ASM
extern "C" void TIMER_removetask(void (*func)(void))
{
    for (int i = 0; i < 8; i++) {
        if (tmrsub[i] == func) {
            tmrsub[i] = 0;
            return;
        }
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
void (*tmrsub[8])(void) = { 0 };

// Nothing in the program refers to this.
int D_002A4770[8] = { 0 };
#endif
