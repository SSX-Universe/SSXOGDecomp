#include "common.h"

#ifdef SKIP_ASM
#include "realthread.h"
#include "eeasm.h"
extern void (*exitfunctions[32])(void);
#endif

INCLUDE_ASM("realcore/system/cmn/exit", REAL_exit);
#ifdef SKIP_ASM
// Runs the exit functions, newest first, and stops.
extern "C" void REAL_exit(void)
{
    for (int i = 31; i >= 0; i--) {
        if (exitfunctions[i] != 0) {
            exitfunctions[i]();
        }
        exitfunctions[i] = 0;
    }
    EE_BREAK(63, 1023);
}
#endif

INCLUDE_ASM("realcore/system/cmn/exit", REAL_addexit);
#ifdef SKIP_ASM
// Has func called at exit, unless it is in the list already. A 33rd function is dropped without a word.
extern "C" void REAL_addexit(void (*func)(void))
{
    int i;

    for (i = 0; i < 32; i++) {
        if (exitfunctions[i] == func) {
            return;
        }
    }
    for (i = 0; i < 32; i++) {
        if (exitfunctions[i] == 0) {
            exitfunctions[i] = func;
            break;
        }
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/exit", REAL_removeexit);
#ifdef SKIP_ASM
// Takes func off the list again.
extern "C" void REAL_removeexit(void (*func)(void))
{
    for (int i = 0; i < 32; i++) {
        if (exitfunctions[i] == func) {
            exitfunctions[i] = 0;
            break;
        }
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
void (*exitfunctions[32])(void) = { 0 };
#endif
