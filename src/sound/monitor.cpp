#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "monitor.h"
#endif
#include "realmem.h"
#include "snd.h"
#include "snd2.h"
#include "sound/monitor.h"

INCLUDE_ASM("sound/monitor", __16cMonitorInstance);
#ifdef SKIP_ASM
cMonitorInstance::cMonitorInstance()
{
    mEnabled = 0;
    mCountReset = -1;
}
#endif

INCLUDE_ASM("sound/monitor", _$_16cMonitorInstance);
#ifdef SKIP_ASM
cMonitorInstance::~cMonitorInstance()
{
}
#endif

INCLUDE_ASM("sound/monitor", Create__16cMonitorInstanceiPM11cControllerFP11cControllerP16cMonitorInstance_iPviiii);
#ifdef SKIP_ASM
// Calls the callback in delayMs, and again after mCountReset for as long as it returns 0.
void cMonitorInstance::Create(int delayMs, tMonitorCallback callback, void* ptr, int data1, int data2, int data3,
                              int data4)
{
    Reset();
    CountReset(delayMs);
    mCallback = callback;
    mPtr = ptr;
    mData1 = data1;
    mData2 = data2;
    mData3 = data3;
    mData4 = data4;
    Enable();
}
#endif

INCLUDE_ASM("sound/monitor", IsFree__16cMonitorInstance);
#ifdef SKIP_ASM
// A slot with no count to reload is free.
bool cMonitorInstance::IsFree()
{
    return mCountReset == -1;
}
#endif

INCLUDE_ASM("sound/monitor", Reset__16cMonitorInstance);
#ifdef SKIP_ASM
void cMonitorInstance::Reset()
{
    Disable();
    CountReset(-1);
}
#endif

INCLUDE_ASM("sound/monitor", CountReset__16cMonitorInstancei);
#ifdef SKIP_ASM
// Sets the time to the next call and between the calls after it.
void cMonitorInstance::CountReset(int count)
{
    mCountReset = count;
    mCountdown = count;
}
#endif

INCLUDE_ASM("sound/monitor", Enable__16cMonitorInstance);
#ifdef SKIP_ASM
void cMonitorInstance::Enable()
{
    mEnabled = 1;
}
#endif

INCLUDE_ASM("sound/monitor", Disable__16cMonitorInstance);
#ifdef SKIP_ASM
void cMonitorInstance::Disable()
{
    mEnabled = 0;
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_Callback__Fv);
#ifdef SKIP_ASM
// The sound library calls this 100 times a second.
void MONITOR_Callback()
{
    gMonitor->MONITOR_Update();
}
#endif

INCLUDE_ASM("sound/monitor", __8cMonitor);
#ifdef SKIP_ASM
// 96.1%: $v0 and $v1 are swapped between the address of the members past 0x30000 and the address of the slots.
cMonitor::cMonitor()
    : cSndPlayOpts(), mCounter(0), mLastCounter(0), mReEntryCheck(0)
{
    gMonitor = this;
    SNDSYS_add100hzclient(MONITOR_Callback);
}
#endif

INCLUDE_ASM("sound/monitor", _$_8cMonitor);
#ifdef SKIP_ASM
cMonitor::~cMonitor()
{
    SNDSYS_remove100hzclient(MONITOR_Callback);
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_Update__8cMonitor);
#ifdef SKIP_ASM
// Counts the 100 Hz ticks while not paused.
void cMonitor::MONITOR_Update()
{
    if (!mPaused) {
        mCounter++;
    }
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_GetFreeInstance__8cMonitori);
#ifdef SKIP_ASM
// The nth free slot (from 1), or -1.
int cMonitor::MONITOR_GetFreeInstance(int nth)
{
    for (int i = 0; i < 48; i++) {
        if (mMonitorInstance[i].IsFree()) {
            if (--nth == 0) {
                return i;
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_Create__8cMonitoriPM11cControllerFP11cControllerP16cMonitorInstance_iPviiii);
#ifdef SKIP_ASM
// Posts the callback in a free slot. Nested calls take successive free slots.
int cMonitor::MONITOR_Create(int time, tMonitorCallback callback, void* ptr, int a, int b, int c, int d)
{
    int slot = MONITOR_GetFreeInstance(++mReEntryCheck);
    if (slot >= 0) {
        mMonitorInstance[slot].Create(time, callback, ptr, a, b, c, d);
    }
    mReEntryCheck--;
    return slot;
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_Destroy__8cMonitori);
#ifdef SKIP_ASM
void cMonitor::MONITOR_Destroy(int slot)
{
    mMonitorInstance[slot].Reset();
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_DestroyAll__8cMonitor);
#ifdef SKIP_ASM
void cMonitor::MONITOR_DestroyAll()
{
    for (int i = 0; i < 48; i++) {
        mMonitorInstance[i].Reset();
    }
}
#endif

INCLUDE_ASM("sound/monitor", MONITOR_DestroyAll__8cMonitorPM11cControllerFP11cControllerP16cMonitorInstance_i);
#ifdef SKIP_ASM
// Resets every slot that calls callback.
void cMonitor::MONITOR_DestroyAll(tMonitorCallback callback)
{
    for (int i = 0; i < 48; i++) {
        if (mMonitorInstance[i].Calls(callback)) {
            mMonitorInstance[i].Reset();
        }
    }
}
#endif

// The copies of the header's inline functions.

INCLUDE_ASM("sound/monitor", MONITOR_Delta__8cMonitor);


INCLUDE_ASM("sound/monitor", MONITOR_Counter__8cMonitor);


INCLUDE_ASM("sound/monitor", MONITOR_Paused__8cMonitor);


INCLUDE_ASM("sound/monitor", MONITOR_Resume__8cMonitor);


INCLUDE_ASM("sound/monitor", MONITOR_Pause__8cMonitor);


// This file's copy of the inline that frees a block: to the pool it came from, or to REAL.
INCLUDE_ASM("sound/monitor", monitorFreeBlock__FPv);
#ifdef SKIP_ASM
void monitorFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's uninitialised data.
cMonitor* gMonitor;
#endif
