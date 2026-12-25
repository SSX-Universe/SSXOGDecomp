#include "common.h"

#ifdef SKIP_ASM
#include "realthread.h"
#include "eeasm.h"
extern void (*D_002A3640[32])(void);
#endif

INCLUDE_ASM("realcore/system/cmn/exit", REAL_exit);
#ifdef SKIP_ASM
// Runs the exit functions, newest first, and stops.
extern "C" void REAL_exit(void)
{
    for (int i = 31; i >= 0; i--) {
        if (D_002A3640[i] != 0) {
            D_002A3640[i]();
        }
        D_002A3640[i] = 0;
    }
    EE_BREAK(63, 1023);
}
#endif

INCLUDE_ASM("realcore/system/cmn/exit", REAL_addexit);
#ifdef SKIP_ASM
extern "C" void REAL_addexit(void (*func)(void))
{
    int i;

    for (i = 0; i < 32; i++) {
        if (D_002A3640[i] == func) {
            return;
        }
    }
    for (i = 0; i < 32; i++) {
        if (D_002A3640[i] == 0) {
            D_002A3640[i] = func;
            break;
        }
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/exit", REAL_removeexit);
#ifdef SKIP_ASM
extern "C" void REAL_removeexit(void (*func)(void))
{
    for (int i = 0; i < 32; i++) {
        if (D_002A3640[i] == func) {
            D_002A3640[i] = 0;
            break;
        }
    }
}
#endif
