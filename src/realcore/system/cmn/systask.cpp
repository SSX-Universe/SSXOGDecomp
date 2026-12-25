#include "common.h"

#ifdef SKIP_ASM
#include "synctask.h"
#include "realtimer.h"

// One slot of the synchronous task table. Size 0x10.
struct SYNCTASK {
    /* 0x0 */ int (*func)(void);
    /* 0x4 */ int interval;
    /* 0x8 */ int due;     // the tick to run at
    /* 0xC */ int running; // set during the call, so a task can call SYNCTASK_run
};

extern SYNCTASK D_002D0418[16]; // the task table (SSX 3's systemtasksubs)
extern int D_002C5A38;          // how many SYNCTASK_add calls are in progress (reentry)
extern int D_002C5A3C;          // the tick of the last SYNCTASK_run (lastsystemtask)
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_run);
#ifdef SKIP_ASM
// Runs every task that is due, once a tick at most.
extern "C" int SYNCTASK_run(int arg)
{
    int result = 0;

    if (D_002C5A3C != D_002C5AA0) {
        D_002C5A3C = D_002C5AA0;
        for (int i = 0; i < 16; i++) {
            int (*func)(void) = D_002D0418[i].func;
            if (func != 0 && D_002C5AA0 >= D_002D0418[i].due && D_002D0418[i].running == 0) {
                D_002D0418[i].running = 1;
                result |= reinterpret_cast<int (*)(int, int)>(func)(arg, D_002C5AA0 - D_002D0418[i].due);
                D_002D0418[i].due = D_002C5AA0 + D_002D0418[i].interval;
                D_002D0418[i].running = 0;
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_add);
#ifdef SKIP_ASM
// 86.6%: checked against the assembly; the same logic. Registers, instruction order or layout differ
extern "C" void SYNCTASK_add(int (*func)(void), int interval, int delay)
{
    int skip;
    int slot = -1;
    int i;
    // A nested call skips one free slot per level, so it doesn't take the slot the outer call is filling.
    skip = D_002C5A38++;
    for (i = 0; i < 16; i++) {
        if (D_002D0418[i].func == func) {
            slot = i;
        } else if (D_002D0418[i].func == 0 && slot == -1) {
            if (skip != 0) {
                skip--;
            } else {
                slot = i;
            }
        }
    }
    if (slot != -1) {
        D_002D0418[slot].func = func;
        D_002D0418[slot].interval = interval;
        D_002D0418[slot].due = D_002C5AA0 + delay;
        D_002D0418[slot].running = 0;
    }
    D_002C5A38--;
}
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_del);
#ifdef SKIP_ASM
extern "C" void SYNCTASK_del(int (*func)(void))
{
    int i;

    for (i = 0; i < 16 && D_002D0418[i].func != func; i++) {
    }
    if (i < 16 && D_002D0418[i].func == func) {
        D_002D0418[i].func = 0;
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_runticks);
#ifdef SKIP_ASM
// Runs the tasks for up to the given time, or until one reports something.
extern "C" int SYNCTASK_runticks(int ticks)
{
    int result = 0;
    int end = TIMER_gettick() + ticks;

    while (TIMER_gettick() < end && !result) {
        result = SYNCTASK_run(0);
    }
    return result;
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int D_002C5A38 = 0;
int D_002C5A3C = 0;
#endif
