#include "common.h"

#ifdef SKIP_ASM
#include "eeasm.h"
#include "eekernel.h"
#include "realthread.h"
#include "realtimer.h"

#define MAXTIMERSUBS 8 // descriptive name

// EE timer 1. Its mode register: the clock, and bits to count (CUE), to interrupt when the count is T1_COMP (CMPE), and
// that say it did (EQUF).
#define TIMER_BUSCLOCK 0
#define TIMER_BUSCLOCK16 1  // a 16th of it
#define TIMER_BUSCLOCK256 2 // a 256th
#define TIMER_CUE 0x80
#define TIMER_CMPE 0x100
#define TIMER_EQUF 0x400
#define BUSCLOCK 147456000 // Hz
#define INTC_TIMER1 10

extern void (*tmrsub[MAXTIMERSUBS])(void);
extern "C" void savefloatregisters(unsigned long* registers); // saves the FPU registers
extern "C" void loadfloatregs(unsigned long* registers); // restores them

// EE timer 1.
#define T1_COUNT (*reinterpret_cast<volatile int*>(0x10000800))
#define T1_MODE (*reinterpret_cast<volatile int*>(0x10000810))
#define T1_COMP (*reinterpret_cast<volatile int*>(0x10000820))

// The handler's inline FPU save and restore. Retail writes $2 by hand when saving and $18 when restoring, between the
// calls' own registers, so it isn't compiled code: each register goes through a general register to a doubleword.
#define TMR_SAVE_FPR(n, slot) asm volatile("mfc1 $2, $f" #n "\n\tsd $2, %0" : "=m"(slot) : : "$2")
#define TMR_LOAD_FPR(n, slot) asm volatile("ld %0, %1\n\tmtc1 %0, $f" #n : "+r"(scratch) : "m"(slot))

extern int hTimerId;            // set while the handler is installed (SSX 3's hTimerId)
extern unsigned short uSecTime; // timer 1's compare step (uSecTime)
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", REAL__inittimer);
#ifdef SKIP_ASM
// Starts timer 1 interrupting hz times a second (0 means 100) and returns the rate it got.
int REAL__inittimer(int hz)
{
    int clock;
    if (hTimerId == 0) {
        hz = hz ? hz : 100;
        if (hz < 3150) {
            if (hz < 196) {
                uSecTime = (0x8CA00 + hz / 2) / hz;
                TIMERhz = 0x8CA00 / uSecTime;
                clock = TIMER_BUSCLOCK256;
            } else {
                uSecTime = (0x8CA000 + hz / 2) / hz;
                TIMERhz = 0x8CA000 / uSecTime;
                clock = TIMER_BUSCLOCK16;
            }
        } else {
            uSecTime = (BUSCLOCK + hz / 2) / hz;
            TIMERhz = BUSCLOCK / uSecTime;
            clock = TIMER_BUSCLOCK;
        }
        T1_COUNT = 0;
        T1_COMP = uSecTime;
        T1_MODE = clock | TIMER_CMPE | TIMER_CUE;
        AddIntcHandler(10, tmrint, 0);
        EnableIntc(INTC_TIMER1);
        hTimerId = 1;
        REAL_addexit(TIMER_restore);
    }
    return TIMERhz;
}
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", TIMER_restore);
#ifdef SKIP_ASM
// Stops the timer and takes its interrupt handler away.
void TIMER_restore(void)
{
    if (hTimerId != 0) {
        hTimerId = 0;
        T1_MODE = 0;
        DisableIntc(INTC_TIMER1);
        RemoveIntcHandler(10, reinterpret_cast<int>(tmrint));
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/inittmr", tmrint);
#ifdef SKIP_ASM
// Timer 1's interrupt handler: moves the compare value on, advances the tick counts and calls the timer clients with
// the FPU registers saved (the save and restore are inline asm, above).
int tmrint(int cause)
{
    unsigned long registers[32];
    int i;
    register unsigned long scratch asm("$18"); // the restores go through $18
    TMR_SAVE_FPR(0, registers[0]);
    TMR_SAVE_FPR(1, registers[1]);
    TMR_SAVE_FPR(2, registers[2]);
    TMR_SAVE_FPR(3, registers[3]);
    TMR_SAVE_FPR(4, registers[4]);
    TMR_SAVE_FPR(5, registers[5]);
    TMR_SAVE_FPR(6, registers[6]);
    TMR_SAVE_FPR(7, registers[7]);
    TMR_SAVE_FPR(8, registers[8]);
    TMR_SAVE_FPR(9, registers[9]);
    TMR_SAVE_FPR(10, registers[10]);
    TMR_SAVE_FPR(11, registers[11]);
    TMR_SAVE_FPR(12, registers[12]);
    TMR_SAVE_FPR(13, registers[13]);
    TMR_SAVE_FPR(14, registers[14]);
    TMR_SAVE_FPR(15, registers[15]);
    TMR_SAVE_FPR(16, registers[16]);
    TMR_SAVE_FPR(17, registers[17]);
    TMR_SAVE_FPR(18, registers[18]);
    TMR_SAVE_FPR(19, registers[19]);
    TMR_SAVE_FPR(20, registers[20]);
    TMR_SAVE_FPR(21, registers[21]);
    TMR_SAVE_FPR(22, registers[22]);
    TMR_SAVE_FPR(23, registers[23]);
    TMR_SAVE_FPR(24, registers[24]);
    TMR_SAVE_FPR(25, registers[25]);
    TMR_SAVE_FPR(26, registers[26]);
    TMR_SAVE_FPR(27, registers[27]);
    TMR_SAVE_FPR(28, registers[28]);
    TMR_SAVE_FPR(29, registers[29]);
    TMR_SAVE_FPR(30, registers[30]);
    TMR_SAVE_FPR(31, registers[31]);
    T1_COMP = uSecTime + T1_COMP - T1_COUNT;
    T1_COUNT = 0;
    T1_MODE |= TIMER_EQUF;
    ticks++;
    libticks++;
    for (i = 0; i < MAXTIMERSUBS; i++) {
        if (tmrsub[i] != 0) {
            tmrsub[i]();
        }
    }
    TMR_LOAD_FPR(0, registers[0]);
    TMR_LOAD_FPR(1, registers[1]);
    TMR_LOAD_FPR(2, registers[2]);
    TMR_LOAD_FPR(3, registers[3]);
    TMR_LOAD_FPR(4, registers[4]);
    TMR_LOAD_FPR(5, registers[5]);
    TMR_LOAD_FPR(6, registers[6]);
    TMR_LOAD_FPR(7, registers[7]);
    TMR_LOAD_FPR(8, registers[8]);
    TMR_LOAD_FPR(9, registers[9]);
    TMR_LOAD_FPR(10, registers[10]);
    TMR_LOAD_FPR(11, registers[11]);
    TMR_LOAD_FPR(12, registers[12]);
    TMR_LOAD_FPR(13, registers[13]);
    TMR_LOAD_FPR(14, registers[14]);
    TMR_LOAD_FPR(15, registers[15]);
    TMR_LOAD_FPR(16, registers[16]);
    TMR_LOAD_FPR(17, registers[17]);
    TMR_LOAD_FPR(18, registers[18]);
    TMR_LOAD_FPR(19, registers[19]);
    TMR_LOAD_FPR(20, registers[20]);
    TMR_LOAD_FPR(21, registers[21]);
    TMR_LOAD_FPR(22, registers[22]);
    TMR_LOAD_FPR(23, registers[23]);
    TMR_LOAD_FPR(24, registers[24]);
    TMR_LOAD_FPR(25, registers[25]);
    TMR_LOAD_FPR(26, registers[26]);
    TMR_LOAD_FPR(27, registers[27]);
    TMR_LOAD_FPR(28, registers[28]);
    TMR_LOAD_FPR(29, registers[29]);
    TMR_LOAD_FPR(30, registers[30]);
    TMR_LOAD_FPR(31, registers[31]);
    return 0;
}
#endif

// The original is assembly: saves the 32 float registers, 8 bytes each. No C++ without inline assembly reaches them
// (include/eeasm.h).
INCLUDE_ASM("realcore/system/ps2/inittmr", savefloatregisters);
#ifdef SKIP_ASM
void savefloatregisters(unsigned long* registers)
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

// The original is assembly: restores what savefloatregisters saved.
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
int hTimerId = 0;
unsigned short uSecTime = 0;
volatile int ticks = 0;
volatile int libticks = 0;
// Nothing in the program refers to these.
int D_002C5AA4 = 0;
int D_002C5AA8 = 0;
int D_002C5AAC = 0;
int D_002C5AB0 = 0;
int TIMERhz = 0;
// Nothing in the program refers to these.
int D_002C5AB8 = 0;
int D_002C5ABC = 0;
#endif
