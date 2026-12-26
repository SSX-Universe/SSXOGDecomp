#include "common.h"
#include "sound/monitor.h"
#include "sound/controller.h"

INCLUDE_ASM("sound/controller", __11cControllerii);
#ifdef SKIP_ASM
cController::cController(int MaxBanks, int numStreams)
    : cSpeechSys(MaxBanks, numStreams)
{
}
#endif

INCLUDE_ASM("sound/controller", _$_11cController);
#ifdef SKIP_ASM
cController::~cController()
{
}
#endif

INCLUDE_ASM("sound/controller", Update__20cBankMonitorInstanceP11cControllerf);
#ifdef SKIP_ASM
// Lets the sound's callback set its volume and pitch, then places it.
void cBankMonitorInstance::Update(cController* Monitor, float Time)
{
    if (IsFree()) {
        return;
    }
    if (Time > 0.0f) {
        if (mActive && mCallback != 0) {
            (Monitor->*mCallback)(this, Time);
        }
        Update3D(Monitor, Time);
    }
}
#endif

INCLUDE_ASM("sound/controller", BANKMONITOR_Update__11cControllerf);
#ifdef SKIP_ASM
// Checks the banks in use, then updates every bank monitor instance unless the monitor is paused.
void cController::BANKMONITOR_Update(float Time)
{
    BANK_Validate();
    if (!cBankMonitor::mPaused) {
        for (int i = 0; i < NUM_BANK_MONITORS; i++) {
            mBankMonitorInstance[i].Update(this, Time);
        }
    }
}
#endif

INCLUDE_ASM("sound/controller", Update__16cMonitorInstanceP11cController);
#ifdef SKIP_ASM
// A tick, 10 ms: calls the callback when the time is up (or nearer than half a tick) and frees the slot if it returns
// 1.
void cMonitorInstance::Update(cController* ControlPtr)
{
    if (mEnabled == 0) {
        return;
    }
    mCountdown -= 10;
    if (mCountdown < 5) {
        if ((ControlPtr->*mCallback)(this) != 0) {
            Reset();
            return;
        }
        mCountdown += mCountReset;
    }
}
#endif

INCLUDE_ASM("sound/controller", MONITOR_Update__11cController);
#ifdef SKIP_ASM
// Unless monitoring is paused, runs the monitor's own update and then every callback slot on this controller.
void cController::MONITOR_Update()
{
    if (!cMonitor::mPaused) {
        cMonitor::MONITOR_Update();
        for (int i = 0; i < 48; i++) {
            mMonitorInstance[i].Update(this);
        }
    }
}
#endif

INCLUDE_ASM("sound/controller", Update__11cControllerf);
#ifdef SKIP_ASM
// The frame's update of every sound system.
void cController::Update(float time)
{
    ASYNCSYS_Update();
    BANKMONITOR_Update(time);
    updateVolume();
    SPEECH_Update();
    STREAM_Update();
}
#endif
