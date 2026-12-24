#include "common.h"

#ifdef SKIP_ASM
#include "eeasm.h"
#include "eekernel.h"
#include "realthread.h"
#include "realtimer.h"

extern void (*D_00350688[8])(void);

// EE timer 1.
#define T1_COUNT (*reinterpret_cast<volatile int*>(0x10000800))
#define T1_MODE (*reinterpret_cast<volatile int*>(0x10000810))
#define T1_COMP (*reinterpret_cast<volatile int*>(0x10000820))

extern int D_003BBAB4;            // AddIntcHandler's id (SSX 3's hTimerId)
extern unsigned short D_003BBAB8; // timer 1's compare step (uSecTime)
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", REAL__inittimer);
#ifdef SKIP_ASM
// Partial (96.0%, SN compiler): only the order and one register of AddIntcHandler's arguments differ.
// Starts timer 1 interrupting hz times a second (0 means 100) and returns the rate it got.
int REAL__inittimer(int hz)
{
    int clock;
    if (D_003BBAB4 == 0) {
        hz = hz ? hz : 100;
        if (hz < 3150) {
            if (hz < 196) {
                D_003BBAB8 = (0x8CA00 + hz / 2) / hz;
                D_003BBA9C = 0x8CA00 / D_003BBAB8;
                clock = 2;
            } else {
                D_003BBAB8 = (0x8CA000 + hz / 2) / hz;
                D_003BBA9C = 0x8CA000 / D_003BBAB8;
                clock = 1;
            }
        } else {
            D_003BBAB8 = (0x8CA0000 + hz / 2) / hz;
            D_003BBA9C = 0x8CA0000 / D_003BBAB8;
            clock = 0;
        }
        T1_COUNT = 0;
        T1_COMP = D_003BBAB8;
        T1_MODE = clock | 0x180;
        D_003BBAB4 = AddIntcHandler(10, tmrint, 0);
        EnableIntc(10);
        REAL_addexit(TIMER_restore);
    }
    return D_003BBA9C;
}
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", func_00235020);
