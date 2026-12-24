#include "common.h"

struct tSleeper {
    /* 0x0 */ int tick; // when to wake it, or 0 for a free slot
    /* 0x4 */ int thread;
};
extern tSleeper D_0034F5F8[256];

#ifdef SKIP_ASM
#include "realthread.h"
#include "eekernel.h"
#include "realmem.h"
#include "realtimer.h"
#include "synctask.h"

// Descriptive name: a sleeping thread (THREAD_yieldticks).

extern "C" int func_0023EE10(void);
extern int D_003BBB30;   // the main thread's id
extern int D_003BBA48;   // the lock of D_0034F5F8
extern void* D_003BBA4C; // the stack of the last thread that ended, until func_002CEE88 frees it
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_0023E860);

INCLUDE_ASM("realcore/system/ps2/threads", func_0023E8F8);

INCLUDE_ASM("realcore/system/ps2/threads", func_0023E9A8);

INCLUDE_ASM("realcore/system/ps2/threads", func_0023E9E8);

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EA40);

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EA48);

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EA50);

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EA58);

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EA60);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_init);
#ifdef SKIP_ASM
void THREAD_init(int)
{
    D_003BBB30 = GetThreadId();
    ChangeThreadPriority(D_003BBB30, 100);
    D_003BBA48 = func_0023EE10();
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_create);
#ifdef SKIP_ASM
int THREAD_create(void (*entry)(void* arg), int stackSize, int priority, int arg4, THREAD* thread)
{
    return THREAD_createparam(entry, 0, stackSize, priority, arg4, thread);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EB08);

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EBE0);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_getpriority);
#ifdef SKIP_ASM
int THREAD_getpriority(THREAD* thread)
{
    struct ThreadParam status;
    int id;

    if (thread == 0) {
        id = D_003BBB30;
    } else if (thread == reinterpret_cast<THREAD*>(-1)) {
        id = GetThreadId();
    } else {
        id = thread->id;
    }
    ReferThreadStatus(id, &status);
    return status.currentPriority;
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EC88);

INCLUDE_ASM("realcore/system/ps2/threads", func_0023ECE8);

INCLUDE_ASM("realcore/system/ps2/threads", func_0023ED08);

INCLUDE_ASM("realcore/system/ps2/threads", func_0023ED48);

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EDC8);

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EDF0);

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EE10);
#ifdef SKIP_ASM
// Creates a semaphore for use as a mutex.
int func_0023EE10(void)
{
    struct SemaParam param;
    int sema;
    param.maxCount = 1;
    param.initCount = 1;
    sema = CreateSema(&param);
    D_0034FDF8[sema].count = 0;
    D_0034FDF8[sema].owner = 0;
    return sema;
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EE58);

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EED8);
