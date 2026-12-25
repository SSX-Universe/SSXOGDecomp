#include "common.h"

#ifdef SKIP_ASM
#include "eeasm.h"
#include "eekernel.h"
#include "realthread.h"
#include "realtimer.h"

extern void (*tmrsub[8])(void);
int tmrint(int cause);
extern "C" void func_002353A0(unsigned long* registers); // saves the FPU registers
extern "C" void loadfloatregs(unsigned long* registers); // restores them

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
        if (tmrsub[i] != 0) {
            tmrsub[i]();
        }
    }
    loadfloatregs(registers);
    return 0;
}
#endif

// The original is assembly: saves the 32 float registers, 8 bytes each. No C++ without inline assembly reaches them
// (include/eeasm.h).
INCLUDE_ASM("realcore/system/ps2/inittmr", func_002353A0);
#ifdef SKIP_ASM
void func_002353A0(unsigned long* registers)
{
    EE_SAVE_FPR(0, 0, registers);
    EE_SAVE_FPR(1, 0x08, registers);
    EE_SAVE_FPR(2, 0x10, registers);
    EE_SAVE_FPR(3, 0x18, registers);
    EE_SAVE_FPR(4, 0x20, registers);
    EE_SAVE_FPR(5, 0x28, registers);
    EE_SAVE_FPR(6, 0x30, registers);
    EE_SAVE_FPR(7, 0x38, registers);
    EE_SAVE_FPR(8, 0x40, registers);
    EE_SAVE_FPR(9, 0x48, registers);
    EE_SAVE_FPR(10, 0x50, registers);
    EE_SAVE_FPR(11, 0x58, registers);
    EE_SAVE_FPR(12, 0x60, registers);
    EE_SAVE_FPR(13, 0x68, registers);
    EE_SAVE_FPR(14, 0x70, registers);
    EE_SAVE_FPR(15, 0x78, registers);
    EE_SAVE_FPR(16, 0x80, registers);
    EE_SAVE_FPR(17, 0x88, registers);
    EE_SAVE_FPR(18, 0x90, registers);
    EE_SAVE_FPR(19, 0x98, registers);
    EE_SAVE_FPR(20, 0xA0, registers);
    EE_SAVE_FPR(21, 0xA8, registers);
    EE_SAVE_FPR(22, 0xB0, registers);
    EE_SAVE_FPR(23, 0xB8, registers);
    EE_SAVE_FPR(24, 0xC0, registers);
    EE_SAVE_FPR(25, 0xC8, registers);
    EE_SAVE_FPR(26, 0xD0, registers);
    EE_SAVE_FPR(27, 0xD8, registers);
    EE_SAVE_FPR(28, 0xE0, registers);
    EE_SAVE_FPR(29, 0xE8, registers);
    EE_SAVE_FPR(30, 0xF0, registers);
    EE_SAVE_FPR(31, 0xF8, registers);
}
#endif

// The original is assembly: restores what func_002353A0 saved.
INCLUDE_ASM("realcore/system/ps2/inittmr", loadfloatregs);
#ifdef SKIP_ASM
void loadfloatregs(unsigned long* registers)
{
    EE_LOAD_FPR(0, 0, registers);
    EE_LOAD_FPR(1, 0x08, registers);
    EE_LOAD_FPR(2, 0x10, registers);
    EE_LOAD_FPR(3, 0x18, registers);
    EE_LOAD_FPR(4, 0x20, registers);
    EE_LOAD_FPR(5, 0x28, registers);
    EE_LOAD_FPR(6, 0x30, registers);
    EE_LOAD_FPR(7, 0x38, registers);
    EE_LOAD_FPR(8, 0x40, registers);
    EE_LOAD_FPR(9, 0x48, registers);
    EE_LOAD_FPR(10, 0x50, registers);
    EE_LOAD_FPR(11, 0x58, registers);
    EE_LOAD_FPR(12, 0x60, registers);
    EE_LOAD_FPR(13, 0x68, registers);
    EE_LOAD_FPR(14, 0x70, registers);
    EE_LOAD_FPR(15, 0x78, registers);
    EE_LOAD_FPR(16, 0x80, registers);
    EE_LOAD_FPR(17, 0x88, registers);
    EE_LOAD_FPR(18, 0x90, registers);
    EE_LOAD_FPR(19, 0x98, registers);
    EE_LOAD_FPR(20, 0xA0, registers);
    EE_LOAD_FPR(21, 0xA8, registers);
    EE_LOAD_FPR(22, 0xB0, registers);
    EE_LOAD_FPR(23, 0xB8, registers);
    EE_LOAD_FPR(24, 0xC0, registers);
    EE_LOAD_FPR(25, 0xC8, registers);
    EE_LOAD_FPR(26, 0xD0, registers);
    EE_LOAD_FPR(27, 0xD8, registers);
    EE_LOAD_FPR(28, 0xE0, registers);
    EE_LOAD_FPR(29, 0xE8, registers);
    EE_LOAD_FPR(30, 0xF0, registers);
    EE_LOAD_FPR(31, 0xF8, registers);
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int D_002C5990 = 0;
unsigned short D_002C5994 = 0;
volatile int D_002C5A9C = 0;
volatile int D_002C5AA0 = 0;
int D_002C5AB4 = 0;
#endif
