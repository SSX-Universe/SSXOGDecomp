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
extern void* gEndedThreadStack; // the stack of the last thread that ended, until THREAD_freeendedstack frees it
extern int TIMERhz;   // the timer's ticks a second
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
        if (libticks >= sleeper->tick) {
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
        releaseThreadLock(threadmutex);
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
        int ticks = ms * TIMERhz / 1000;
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
// Sets a thread's priority; 0 is the main thread, -1 the running one.
extern "C" void THREAD_setpriority(THREAD* thread, int priority)
{
    int id;

    if (thread == 0) {
        id = gMainThreadId;
    } else if (thread == reinterpret_cast<THREAD*>(-1)) {
        id = GetThreadId();
    } else {
        id = thread->id;
    }
    ChangeThreadPriority(id, priority);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", SEMA_delete);
#ifdef SKIP_ASM
extern "C" void SEMA_delete(int sema)
{
    DeleteSema(sema);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", SEMA_signal);
#ifdef SKIP_ASM
extern "C" void SEMA_signal(int sema)
{
    SignalSema(sema);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", SEMA_wait);
#ifdef SKIP_ASM
extern "C" void SEMA_wait(int sema)
{
    WaitSema(sema);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", destroyThreadLock);
#ifdef SKIP_ASM
extern "C" void destroyThreadLock(int sema)
{
    DeleteSema(sema);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", releaseThreadLock);
#ifdef SKIP_ASM
// Releases one lock of a mutex createThreadLock made; the last one signals the semaphore.
extern "C" void releaseThreadLock(int sema)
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
extern "C" int THREAD_freeendedstack(void);

extern "C" void THREAD_exit(void)
{
    struct ThreadParam status;

    ReferThreadStatus(GetThreadId(), &status);
    while (gEndedThreadStack != 0) {
        REAL__MEM_free(gEndedThreadStack); // THREAD_freeendedstack, inlined
        gEndedThreadStack = 0;
        SYNCTASK_del(THREAD_freeendedstack);
    }
    gEndedThreadStack = status.stack;
    SYNCTASK_add(THREAD_freeendedstack, 0, 0);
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

INCLUDE_ASM("realcore/system/ps2/threads", SEMA_poll);
#ifdef SKIP_ASM
extern "C" int SEMA_poll(int sema)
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

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_freeendedstack);
#ifdef SKIP_ASM
// The synchronous task THREAD_exit queues: frees the ended thread's stack.
extern "C" int THREAD_freeendedstack(void)
{
    REAL__MEM_free(gEndedThreadStack);
    gEndedThreadStack = 0;
    SYNCTASK_del(THREAD_freeendedstack);
    return 0;
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
tSleeper gSleepers[256] = { 0 };

int threadmutex = 0;

void* gEndedThreadStack = 0;
// Nothing in the program refers to these.
int D_002C5A48 = 0;
int D_002C5A4C = 0;
#endif

#ifdef SKIP_ASM
tSemaLock gSemaOwners[256] = { { 0, 0 } };

// Three records of 48 bytes, of which the first two hold 1 and 2 at offset 0x10. Nothing in the program refers to them.
int D_002A46C0[3][12] = { { 0, 0, 0, 0, 1 }, { 0, 0, 0, 0, 2 }, { 0 } };
#endif

#ifdef SKIP_ASM
// The unit's uninitialised data.
int gMainThreadId;
#endif
