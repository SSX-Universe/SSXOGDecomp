#include "common.h"

#ifdef SKIP_ASM
#include "eeasm.h"
#include "eekernel.h"
#include "realthread.h"
#include "realtimer.h"

extern void (*D_002A4750[8])(void);
int tmrint(int cause);
extern "C" void func_002353A0(unsigned long* registers); // saves the FPU registers
extern "C" void func_00235528(unsigned long* registers); // restores them

// EE timer 1.
#define T1_COUNT (*reinterpret_cast<volatile int*>(0x10000800))
#define T1_MODE (*reinterpret_cast<volatile int*>(0x10000810))
#define T1_COMP (*reinterpret_cast<volatile int*>(0x10000820))

extern int D_002C5990;            // AddIntcHandler's id (SSX 3's hTimerId)
extern unsigned short D_002C5994; // timer 1's compare step (uSecTime)
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", REAL__inittimer);
#ifdef SKIP_ASM
// 80.6%: the constants still differ (scripts/behaviour_diff.py)
// Starts timer 1 interrupting hz times a second (0 means 100) and returns the rate it got.
int REAL__inittimer(int hz)
{
    int clock;
    if (D_002C5990 == 0) {
        hz = hz ? hz : 100;
        if (hz < 3150) {
            if (hz < 196) {
                D_002C5994 = (0x8CA00 + hz / 2) / hz;
                D_002C5AB4 = 0x8CA00 / D_002C5994;
                clock = 2;
            } else {
                D_002C5994 = (0x8CA000 + hz / 2) / hz;
                D_002C5AB4 = 0x8CA000 / D_002C5994;
                clock = 1;
            }
        } else {
            D_002C5994 = (0x8CA0000 + hz / 2) / hz;
            D_002C5AB4 = 0x8CA0000 / D_002C5994;
            clock = 0;
        }
        T1_COUNT = 0;
        T1_COMP = D_002C5994;
        T1_MODE = clock | 0x180;
        D_002C5990 = AddIntcHandler(10, tmrint, 0);
        EnableIntc(10);
        REAL_addexit(TIMER_restore);
    }
    return D_002C5AB4;
}
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", TIMER_restore);
#ifdef SKIP_ASM
void TIMER_restore(void)
{
    if (D_002C5990 != 0) {
        D_002C5990 = 0;
        T1_MODE = 0;
        DisableIntc(10);
        RemoveIntcHandler(10, reinterpret_cast<int>(tmrint));
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", tmrint);
#ifdef SKIP_ASM
// 18.2%: the calls still differ (scripts/behaviour_diff.py)
// Timer 1's interrupt handler: moves the compare value on, advances the tick counts and calls the timer clients with
// the FPU registers saved (retail inlines the save).
int tmrint(int cause)
{
    unsigned long registers[32];
    int i;
    func_002353A0(registers);
    T1_COMP = D_002C5994 + T1_COMP - T1_COUNT;
    T1_COUNT = 0;
    T1_MODE |= 0x400;
    D_002C5A9C++;
    D_002C5AA0++;
    for (i = 0; i < 8; i++) {
        if (D_002A4750[i] != 0) {
            D_002A4750[i]();
        }
    }
    func_00235528(registers);
    return 0;
}
#endif

// The original is assembly: saves the 32 float registers, 8 bytes each. No C++ without inline assembly reaches them.
INCLUDE_ASM("realcore/system/ps2/inittmr", func_002353A0);

// The original is assembly: restores what func_002353A0 saved.
INCLUDE_ASM("realcore/system/ps2/inittmr", func_00235528);
