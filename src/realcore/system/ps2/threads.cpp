#include "common.h"

#ifdef SKIP_ASM
// Sony's kernel calls that have no name in this game's symbols yet.
#define ExitDeleteThread func_00264420
#define ChangeThreadPriority func_00264470
#define RotateThreadReadyQueue func_00264490
#define GetThreadId func_002644D0
#define ReferThreadStatus func_002644E0
#define SleepThread func_00264500
#define SignalSema func_00264600
#define PollSema func_00264630
#define iWakeupThread func_00265378

#include "realthread.h"
#include "eekernel.h"
#include "realmem.h"
#include "realtimer.h"
#include "synctask.h"

// Descriptive name: a sleeping thread (THREAD_yieldticks).
struct tSleeper {
    /* 0x0 */ int tick; // when to wake it, or 0 for a free slot
    /* 0x4 */ int thread;
};
extern tSleeper gSleepers[256];
extern int gMainThreadId;   // the main thread's id
extern int threadmutex;   // the lock of gSleepers
extern void* gEndedThreadStack; // the stack of the last thread that ended, until func_0023EED8 frees it
extern int D_002C5AB4;   // the timer's ticks a second
#endif

INCLUDE_ASM("realcore/system/ps2/threads", wakeSleepers);
#ifdef SKIP_ASM
// Runs in the timer interrupt. Wakes the first thread whose sleep is over (a free slot counts as one, so thread 0 is
// woken for it) and stops being a timer client once no slot before that one is waiting.
extern "C" void wakeSleepers(void)
{
    int waiting = 0;
    tSleeper* sleeper = gSleepers;

    for (int i = 0; i < 256; i++, sleeper++) {
        if (D_002C5AA0 >= sleeper->tick) {
            iWakeupThread(sleeper->thread);
            sleeper->thread = 0;
            sleeper->tick = 0;
            break;
        }
        if (sleeper->tick > 0) {
            waiting = 1;
        }
    }
    if (waiting == 0) {
        TIMER_removetask(wakeSleepers);
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_yieldticks);
#ifdef SKIP_ASM
extern "C" void THREAD_yieldticks(int ticks)
{
    tSleeper* sleeper = gSleepers;

    if (ticks > 0) {
        takeThreadLock(threadmutex);
        for (int i = 0; i < 256; i++, sleeper++) {
            if (sleeper->tick == 0) {
                sleeper->tick = TIMER_gettick() + ticks;
                sleeper->thread = GetThreadId();
                break;
            }
        }
        TIMER_addtask(wakeSleepers);
        func_0023EA60(threadmutex);
        SleepThread();
    } else {
        RotateThreadReadyQueue(128);
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_yield);
#ifdef SKIP_ASM
// Any time of a tick or more sleeps for just one tick.
extern "C" void THREAD_yield(int ms)
{
    if (ms != 0) {
        int ticks = ms * D_002C5AB4 / 1000;
        if (ticks > 1) {
            ticks = 1;
        }
        THREAD_yieldticks(ticks);
    } else {
        RotateThreadReadyQueue(128);
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_setpriority);
#ifdef SKIP_ASM
// 79.0%: same calls, offsets and constants; registers, instruction order or layout differ
extern "C" int THREAD_setpriority(THREAD* thread, int priority)
{
    int id;

    if (thread == 0) {
        id = gMainThreadId;
    } else if (thread == reinterpret_cast<THREAD*>(-1)) {
        id = GetThreadId();
    } else {
        id = thread->id;
    }
    return ChangeThreadPriority(id, priority);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EA40);
#ifdef SKIP_ASM
// 0.0%: same calls, offsets and constants; registers, instruction order or layout differ
extern "C" int func_0023EA40(int sema)
{
    return DeleteSema(sema);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EA48);
#ifdef SKIP_ASM
// 0.0%: same calls, offsets and constants; registers, instruction order or layout differ
extern "C" int func_0023EA48(int sema)
{
    return SignalSema(sema);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EA50);
#ifdef SKIP_ASM
// 0.0%: same calls, offsets and constants; registers, instruction order or layout differ
extern "C" int func_0023EA50(int sema)
{
    return WaitSema(sema);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EA58);
#ifdef SKIP_ASM
// 0.0%: same calls, offsets and constants; registers, instruction order or layout differ
extern "C" int func_0023EA58(int sema)
{
    return DeleteSema(sema);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EA60);
#ifdef SKIP_ASM
// Releases one lock of a mutex createThreadLock made; the last one signals the semaphore.
extern "C" void func_0023EA60(int sema)
{
    if (--gSemaOwners[sema].count == 0) {
        gSemaOwners[sema].owner = 0;
        SignalSema(sema);
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_init);
#ifdef SKIP_ASM
extern "C" void THREAD_init(int)
{
    gMainThreadId = GetThreadId();
    ChangeThreadPriority(gMainThreadId, 100);
    threadmutex = createThreadLock();
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_create);
#ifdef SKIP_ASM
extern "C" int THREAD_create(void (*entry)(void* arg), int stackSize, int priority, int arg4, THREAD* thread)
{
    return THREAD_createparam(entry, 0, stackSize, priority, arg4, thread);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_createparam);
#ifdef SKIP_ASM
extern "C" int THREAD_createparam(void (*entry)(void* arg), void* arg, int stackSize, int priority, int arg5,
                                  THREAD* thread)
{
    struct ThreadParam param;

    if (stackSize == 0) {
        stackSize = 0x2000;
    }
    void* stack = REAL__MEM_alloc("Thread stack", stackSize, 0x10);
    param.entry = entry;
    param.gpReg = &_gp;
    param.stack = stack;
    param.stackSize = stackSize;
    param.initPriority = priority;
    thread->priority = priority;
    thread->stackSize = stackSize;
    thread->Unknown00 = 0;
    thread->Unknown0C = 0;
    thread->Unknown14 = 0;
    thread->Unknown18 = 0;
    if ((thread->id = CreateThread(&param)) == 0) {
        REAL__MEM_free(stack);
        return 0;
    }
    StartThread(thread->id, arg);
    return thread->id;
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_iscurrent);
#ifdef SKIP_ASM
extern "C" int THREAD_iscurrent(THREAD* thread)
{
    int id = GetThreadId();

    if (thread == 0) {
        return id == gMainThreadId;
    }
    if (thread == reinterpret_cast<THREAD*>(-1)) {
        return 1;
    }
    return id == thread->id;
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_getpriority);
#ifdef SKIP_ASM
extern "C" int THREAD_getpriority(THREAD* thread)
{
    struct ThreadParam status;
    int id;

    if (thread == 0) {
        id = gMainThreadId;
    } else if (thread == reinterpret_cast<THREAD*>(-1)) {
        id = GetThreadId();
    } else {
        id = thread->id;
    }
    ReferThreadStatus(id, &status);
    return status.currentPriority;
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_destroy);
#ifdef SKIP_ASM
extern "C" void THREAD_destroy(THREAD* thread)
{
    struct ThreadParam status;
    int id;

    if (thread == reinterpret_cast<THREAD*>(-1)) {
        id = GetThreadId();
    } else {
        id = thread->id;
    }
    ReferThreadStatus(id, &status);
    void* stack = status.stack;
    TerminateThread(id);
    REAL__MEM_free(stack);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_testexit);
#ifdef SKIP_ASM
extern "C" int THREAD_testexit(THREAD* thread)
{
    struct ThreadParam status;

    return ReferThreadStatus(thread->id, &status);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_waitexit);
#ifdef SKIP_ASM
extern "C" int THREAD_waitexit(THREAD* thread)
{
    struct ThreadParam status;

    while (ReferThreadStatus(thread->id, &status) != 0) {
    }
    return 1;
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_exit);
#ifdef SKIP_ASM
extern "C" int func_0023EED8(void);

extern "C" void THREAD_exit(void)
{
    struct ThreadParam status;

    ReferThreadStatus(GetThreadId(), &status);
    while (gEndedThreadStack != 0) {
        REAL__MEM_free(gEndedThreadStack); // func_0023EED8, inlined
        gEndedThreadStack = 0;
        SYNCTASK_del(func_0023EED8);
    }
    gEndedThreadStack = status.stack;
    SYNCTASK_add(func_0023EED8, 0, 0);
    ExitDeleteThread();
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", createSemaphore);
#ifdef SKIP_ASM
// Creates a semaphore that starts taken.
extern "C" int createSemaphore(void)
{
    struct SemaParam param;

    param.initCount = 0;
    param.maxCount = 1;
    return CreateSema(&param);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EDF0);
#ifdef SKIP_ASM
extern "C" int func_0023EDF0(int sema)
{
    return PollSema(sema);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", createThreadLock);
#ifdef SKIP_ASM
// Creates a semaphore for use as a mutex.
extern "C" int createThreadLock(void)
{
    struct SemaParam param;

    param.maxCount = 1;
    param.initCount = 1;
    int sema = CreateSema(&param);
    gSemaOwners[sema].count = 0;
    gSemaOwners[sema].owner = 0;
    return sema;
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", takeThreadLock);
#ifdef SKIP_ASM
// Takes the mutex; the owning thread may take it again (the lock counts).
extern "C" void takeThreadLock(int sema)
{
    if (gSemaOwners[sema].owner == GetThreadId()) {
        gSemaOwners[sema].count++;
    } else {
        WaitSema(sema);
        gSemaOwners[sema].owner = GetThreadId();
        gSemaOwners[sema].count++;
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_0023EED8);
#ifdef SKIP_ASM
// The synchronous task THREAD_exit queues: frees the ended thread's stack.
extern "C" int func_0023EED8(void)
{
    REAL__MEM_free(gEndedThreadStack);
    gEndedThreadStack = 0;
    SYNCTASK_del(func_0023EED8);
    return 0;
}
#endif
