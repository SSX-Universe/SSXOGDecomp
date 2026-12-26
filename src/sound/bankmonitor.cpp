#include "common.h"
#include "math/eamath.h"
#include "realmem.h"
#include "snd.h"
#include "snd2.h"
#include "string.h"
#include "sound/bankmonitor.h"
#include "sound/streamsys.h"

// The sound library (unnamed here). By their use against Tricky's code: SNDover is SNDover, SND3dpos
// SND3dpos, SNDpitchmult SNDpitchmult, SNDstop SNDstop, SNDvol SNDvol, SNDautovol SNDautovol and
// SNDBANK_play SNDBANK_play.
extern "C" {
int SNDover(int handle);
int SND3dpos(int handle, int azimuth, int elevation);
int SNDpitchmult(int handle, int pitch);
int SNDstop(int handle);
int SNDvol(int handle, int volume);
int SNDautovol(int handle, int fadetime, int volume);
int SNDBANK_play(int bank, int patch, SNDPLAYOPTS* opts);
}

void bxLogPrint(const char* format, ...); // a print (unnamed)

// What every bank sound's volume is scaled by (unnamed; 1.0f in the executable).
extern float gSfxVolumeScale;

INCLUDE_ASM("sound/bankmonitor", __20cBankMonitorInstance);
#ifdef SKIP_ASM
cBankMonitorInstance::cBankMonitorInstance()
{
    mMonitorType = MONITOR_NONE;
    mFading = 0;
}
#endif

INCLUDE_ASM("sound/bankmonitor", _$_20cBankMonitorInstance);
#ifdef SKIP_ASM
cBankMonitorInstance::~cBankMonitorInstance()
{
}
#endif

INCLUDE_ASM("sound/bankmonitor", DonePlaying__20cBankMonitorInstance);
#ifdef SKIP_ASM
// Whether the sound has finished, asked of the library that plays this kind of sound.
bool cBankMonitorInstance::DonePlaying()
{
    switch (mMonitorType) {
    case MONITOR_BANK:
        return SNDover(mHandle) != 0;
    case MONITOR_STREAM: {
        SNDREQUESTSTATUS status;
        if (SNDSTRM_requeststatus(mHandle, &status) >= 0) {
            if (status.state == 3) {
                return true;
            }
            return false;
        }
        return true;
    }
    }
    return true;
}
#endif

INCLUDE_ASM("sound/bankmonitor", Reset__20cBankMonitorInstance);
#ifdef SKIP_ASM
void cBankMonitorInstance::Reset()
{
    StopSound();
    mMonitorType = MONITOR_NONE;
    mFading = 0;
}
#endif

INCLUDE_ASM("sound/bankmonitor", IsFree__20cBankMonitorInstance);
#ifdef SKIP_ASM
// A slot is free when it holds no sound, or when its sound has no radius (so it is never restarted) and has
// finished.
bool cBankMonitorInstance::IsFree()
{
    if (mMonitorType == MONITOR_NONE) {
        return true;
    }
    if (mRadius == 0.0f && DonePlaying()) {
        Reset();
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/bankmonitor", DistSq__20cBankMonitorInstanceRC6t4vectT1);
#ifdef SKIP_ASM
float cBankMonitorInstance::DistSq(const t4vect& a, const t4vect& b)
{
    float x = a.x() - b.x();
    float y = a.y() - b.y();
    float z = a.z() - b.z();
    return x * x + y * y + z * z;
}
#endif

INCLUDE_ASM("sound/bankmonitor", ExpScale__Fiff);
#ifdef SKIP_ASM
// Volume at a distance (given squared): a squared fall-off that reaches 0 at vanish.
int ExpScale(int Vol, float DistSq, float Vanish)
{
    float Dist = EA::Math::fSqrt(DistSq);
    Dist -= 0.5f;
    if (Dist < 0.0f) {
        Dist = 0.0f;
    }
    int result = 0;
    if (Dist < Vanish && 0.0f < Vanish) {
        float scale = (Vanish - Dist) / Vanish;
        result = (int)(scale * scale * Vol);
    }
    return result;
}
#endif

INCLUDE_ASM("sound/bankmonitor", Dist2Vol__20cBankMonitorInstanceiff);
#ifdef SKIP_ASM
int cBankMonitorInstance::Dist2Vol(int Vol, float DistSq, float Vanish)
{
    return ExpScale(Vol, DistSq, Vanish);
}
#endif

INCLUDE_ASM("sound/bankmonitor", Doppler__20cBankMonitorInstanceff);
#ifdef SKIP_ASM
// Pitch multiplier for a sound moving at delta / time, against the speed of sound (331 m/s). Tricky's clamps
// the speed; this game's does not.
float cBankMonitorInstance::Doppler(float Delta, float Time)
{
    return (Delta / Time + 331.0f) / 331.0f;
}
#endif

INCLUDE_ASM("sound/bankmonitor", SetBank__20cBankMonitorInstanceii);
#ifdef SKIP_ASM
void cBankMonitorInstance::SetBank(int Bank, int Patch)
{
    mRestartBank = Bank;
    mRestartPatch = Patch;
}
#endif

INCLUDE_ASM("sound/bankmonitor", SetStream__20cBankMonitorInstanceP15cStreamInstancePCci);
#ifdef SKIP_ASM
void cBankMonitorInstance::SetStream(cStreamInstance* stream, const char* name, int offset)
{
    mStream = stream;
    libc__strcpy_newlib_(mRestartName, name);
    mRestartOffset = offset;
}
#endif

INCLUDE_ASM("sound/bankmonitor", SetLastDistance__20cBankMonitorInstanceP12cBankMonitor);
#ifdef SKIP_ASM
void cBankMonitorInstance::SetLastDistance(cBankMonitor* Monitor)
{
    SNDPLAYOPTS opts;
    mLastDist = EA::Math::fSqrt(Monitor->Calc3DPos(this, &opts));
}
#endif

INCLUDE_ASM("sound/bankmonitor", PosUpdate__20cBankMonitorInstanceii);
#ifdef SKIP_ASM
void cBankMonitorInstance::PosUpdate(int Azimuth, int Elevation)
{
    switch (mMonitorType) {
    case MONITOR_BANK:
        SND3dpos(mHandle, Azimuth, Elevation);
        break;
    case MONITOR_STREAM:
        mStream->Set3DPosition(Azimuth, Elevation);
        break;
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", PitchUpdate__20cBankMonitorInstancei);
#ifdef SKIP_ASM
// Sets the pitch multiplier, kept between 1 and 0x3FFF.
void cBankMonitorInstance::PitchUpdate(int Pitch)
{
    Pitch = Pitch < 0x4000 ? Pitch : 0x3FFF;
    Pitch = Pitch > 0 ? Pitch : 1;
    switch (mMonitorType) {
    case MONITOR_BANK:
        SNDpitchmult(mHandle, Pitch);
        break;
    case MONITOR_STREAM:
        mStream->SetPitch(Pitch);
        break;
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", VolUpdate__20cBankMonitorInstancei);
#ifdef SKIP_ASM
// Sends the new volume; a volume of -1 stops the sound instead.
void cBankMonitorInstance::VolUpdate(int Vol)
{
    int vol = (Vol <? 127) >? 0;
    switch (mMonitorType) {
    case MONITOR_BANK:
        vol = (int)(gSfxVolumeScale * vol);
        if (Vol == -1) {
            SNDstop(mHandle);
        } else {
            SNDvol(mHandle, vol);
        }
        break;
    case MONITOR_STREAM:
        if (Vol == -1) {
            mStream->Purge();
        } else {
            mStream->SetBaseVolume(vol);
        }
        break;
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", StopSound__20cBankMonitorInstance);
#ifdef SKIP_ASM
// Fades a bank sound out; a volume target of -1 stops it.
void cBankMonitorInstance::StopSound()
{
    mActive = false;
    if (mMonitorType == MONITOR_BANK) {
        SNDautovol(mHandle, 25, -1);
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", RestartSound__20cBankMonitorInstanceP12cBankMonitor);
#ifdef SKIP_ASM
// Starts the instance's bank sound again, silent, with its own volume control.
void cBankMonitorInstance::RestartSound(cBankMonitor* Monitor)
{
    mActive = true;
    if (mMonitorType == MONITOR_BANK) {
        Monitor->OPTS_Open();
        Monitor->OPTS_VolControl(mVolControl);
        Monitor->OPTS_Vol(0);
        mHandle = SNDBANK_play(mRestartBank, mRestartPatch, Monitor->OPTS_Current());
        Monitor->OPTS_Close();
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", CheckActive__20cBankMonitorInstanceP12cBankMonitorf);
#ifdef SKIP_ASM
// Stops the sound when the listener is beyond its radius and restarts it when back inside; a zero radius
// means no limit. Returns whether the sound is active.
bool cBankMonitorInstance::CheckActive(cBankMonitor* Monitor, float Dist)
{
    if (mRadius == 0.0f) {
        return true;
    }
    if (mActive) {
        if (Dist > mRadius) {
            StopSound();
            return false;
        }
        return true;
    }
    if (Dist < mRadius) {
        RestartSound(Monitor);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/bankmonitor", Update3D__20cBankMonitorInstanceP12cBankMonitorf);
#ifdef SKIP_ASM
// Repositions a playing sound and updates its pitch and volume.
void cBankMonitorInstance::Update3D(cBankMonitor* Monitor, float Time)
{
    int vol;
    if (Monitor->mPositionalEnable && mPosition) {
        SNDPLAYOPTS opts;
        float distSq = Monitor->Calc3DPos(this, &opts);
        float dist = EA::Math::fSqrt(distSq);
        if (!CheckActive(Monitor, dist)) {
            return;
        }
        float pitch;
        if (mLastDist != -1.0f && Monitor->mDopplerEnable) {
            pitch = Doppler(mLastDist - dist, Time);
        } else {
            pitch = 1.0f;
        }
        PosUpdate(opts.azimuth, opts.elevation);
        PitchUpdate((int)(pitch * 4096.0f));
        if (mVanish == 0.0f) {
            vol = Dist2Vol(mBaseVol, distSq, 50.0f);
        } else {
            vol = Dist2Vol(mBaseVol, distSq, mVanish);
        }
        vol = vol < 128 ? vol : 127;
        vol = vol > -1 ? vol : 0;
        mLastDist = dist;
    } else {
        vol = mBaseVol;
    }
    if (!mFading) {
        if (mVolControl) {
            vol = (int)(vol * *mVolControl);
        }
        VolUpdate(vol);
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", Pause__20cBankMonitorInstance);
#ifdef SKIP_ASM
void cBankMonitorInstance::Pause()
{
    if (!IsFree()) {
        PitchUpdate(0);
        VolUpdate(0);
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", Resume__20cBankMonitorInstance);
#ifdef SKIP_ASM
void cBankMonitorInstance::Resume()
{
    if (!IsFree()) {
        PitchUpdate(0x1000);
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", Fade__20cBankMonitorInstancefi);
#ifdef SKIP_ASM
// Fades a sound out over time (100 library ticks per second) when the level is -1; otherwise sets its volume
// (0 to 127) at once.
void cBankMonitorInstance::Fade(float Duration, int Level)
{
    if (Level == -1) {
        mFading = 1;
    } else {
        Level = Level < 128 ? Level : 127;
        Level = Level > -1 ? Level : 0;
    }
    switch (mMonitorType) {
    case MONITOR_BANK:
        if (mFading) {
            SNDautovol(mHandle, (int)(Duration * 100.0f), Level);
        } else {
            SNDvol(mHandle, Level);
        }
        break;
    case MONITOR_STREAM:
        if (mFading) {
            mStream->Purge();
        } else {
            mStream->SetBaseVolume(Level);
        }
        break;
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", __12cBankMonitor);
#ifdef SKIP_ASM
cBankMonitor::cBankMonitor()
    : cMonitor(), mReEntry(0), mDopplerEnable(true), mPositionalEnable(true)
{
}
#endif

INCLUDE_ASM("sound/bankmonitor", _$_12cBankMonitor);
#ifdef SKIP_ASM
cBankMonitor::~cBankMonitor()
{
}
#endif

INCLUDE_ASM("sound/bankmonitor", FindFreeInstance__12cBankMonitori);
#ifdef SKIP_ASM
// The index of the SkipCount-th free instance (counting from 1), or -1.
int cBankMonitor::FindFreeInstance(int SkipCount)
{
    for (int i = 0; i < NUM_BANK_MONITORS; i++) {
        if (mBankMonitorInstance[i].IsFree() && --SkipCount == 0) {
            return i;
        }
    }
    SoundSys->SndAssert(0, "0", "source/sound/newsound/bankmonitor.cpp", 553);
    return -1;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Create__12cBankMonitorii12eMonitorType);
#ifdef SKIP_ASM
cBankMonitorInstance* cBankMonitor::BANKMONITOR_Create(int Handle, int Vol, eMonitorType Type)
{
    cBankMonitorInstance* instance = 0;
    mReEntry++;
    int index = FindFreeInstance(mReEntry);
    if (index >= 0) {
        instance = &mBankMonitorInstance[index];
        instance->Reset();
        instance->SetType(Type);
        instance->SetHandle(Handle);
        instance->SetVolControl(OPTS_GetVolControl());
        instance->SetBaseVol(Vol);
        instance->SetPosition(static_cast<const t4vect*>(OPTS_GetPos()));
        instance->SetCallback(OPTS_GetCallback());
        instance->SetPtr(OPTS_GetPtr());
        instance->SetViewport(OPTS_GetViewport());
        if (OPTS_GetStaticPos()) {
            instance->SetStatic();
        }
        instance->SetVanish(OPTS_GetVanish());
        instance->SetRadius(OPTS_GetRadius());
        if (OPTS_GetPos()) {
            instance->SetLastDistance(this);
        }
        instance->SetActive(Handle >= 0);
    } else {
        bxLogPrint("************* WARNING: Out of BankMonitor instances\n");
        if (Type == MONITOR_BANK) {
            SNDstop(Handle);
        }
    }
    mReEntry--;
    return instance;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Pause__12cBankMonitor);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_Pause()
{
    mPaused = 1;
    for (int i = 0; i < NUM_BANK_MONITORS; i++) {
        mBankMonitorInstance[i].Pause();
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Resume__12cBankMonitor);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_Resume()
{
    for (int i = 0; i < NUM_BANK_MONITORS; i++) {
        mBankMonitorInstance[i].Resume();
    }
    mPaused = 0;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_FadeOut__12cBankMonitorif);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_FadeOut(int handle, float fadeTime)
{
    cBankMonitorInstance* instance = BANKMONITOR_GetHandle(handle);
    if (instance) {
        instance->Fade(fadeTime, -1);
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Destroy__12cBankMonitori);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_Destroy(int Index)
{
    mBankMonitorInstance[Index].Reset();
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_DestroyAll__12cBankMonitor);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_DestroyAll()
{
    for (int i = 0; i < NUM_BANK_MONITORS; i++) {
        BANKMONITOR_Destroy(i);
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_DestroyAll__12cBankMonitorPM11cControllerFP11cControllerP20cBankMonitorInstancef_v);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_DestroyAll(tSndPlayCallback Callback)
{
    for (int i = 0; i < NUM_BANK_MONITORS; i++) {
        if (mBankMonitorInstance[i].Calls(Callback)) {
            mBankMonitorInstance[i].Reset();
        }
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_GetHandle__12cBankMonitori);
#ifdef SKIP_ASM
// The instance playing this bank sound, or 0.
cBankMonitorInstance* cBankMonitor::BANKMONITOR_GetHandle(int Handle)
{
    for (int i = 0; i < NUM_BANK_MONITORS; i++) {
        cBankMonitorInstance* instance = &mBankMonitorInstance[i];
        if (!instance->IsFree() && instance->mMonitorType == MONITOR_BANK && instance->mHandle == Handle) {
            return instance;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_StopHandle__12cBankMonitori);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_StopHandle(int Handle)
{
    cBankMonitorInstance* instance = BANKMONITOR_GetHandle(Handle);
    if (instance) {
        instance->Reset();
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Active__12cBankMonitor);
#ifdef SKIP_ASM
int cBankMonitor::BANKMONITOR_Active()
{
    int count = 0;
    for (int i = 0; i < NUM_BANK_MONITORS; i++) {
        cBankMonitorInstance* instance = &mBankMonitorInstance[i];
        if (!instance->IsFree() && instance->mActive) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Used__12cBankMonitor);
#ifdef SKIP_ASM
int cBankMonitor::BANKMONITOR_Used()
{
    int count = 0;
    for (int i = 0; i < NUM_BANK_MONITORS; i++) {
        if (!mBankMonitorInstance[i].IsFree()) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_CameraChange__12cBankMonitor);
#ifdef SKIP_ASM
// Forgets every instance's last distance, so the Doppler shift doesn't jump on the new camera.
void cBankMonitor::BANKMONITOR_CameraChange()
{
    for (int i = 0; i < NUM_BANK_MONITORS; i++) {
        mBankMonitorInstance[i].InvalidateDoppler();
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_PositionalEnabled__12cBankMonitor);
#ifdef SKIP_ASM
bool cBankMonitor::BANKMONITOR_PositionalEnabled()
{
    return mPositionalEnable;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_DopplerEnabled__12cBankMonitor);
#ifdef SKIP_ASM
bool cBankMonitor::BANKMONITOR_DopplerEnabled()
{
    return mDopplerEnable;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_SetPositional__12cBankMonitorb);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_SetPositional(bool Enable)
{
    mPositionalEnable = Enable;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_SetDoppler__12cBankMonitorb);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_SetDoppler(bool Enable)
{
    mDopplerEnable = Enable;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Paused__12cBankMonitor);
#ifdef SKIP_ASM
int cBankMonitor::BANKMONITOR_Paused()
{
    return mPaused;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_GetInstance__12cBankMonitori);
#ifdef SKIP_ASM
cBankMonitorInstance* cBankMonitor::BANKMONITOR_GetInstance(int Index)
{
    return &mBankMonitorInstance[Index];
}
#endif

INCLUDE_ASM("sound/bankmonitor", bankMonitorFreeBlock__FPv);
#ifdef SKIP_ASM
// The same code as operator delete (the block goes back to the pool it lies in). Nothing in this file calls it.
void bankMonitorFreeBlock(void* block)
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
// The unit's small variables.
float gSfxVolumeScale = 1.0f;
#endif

INCLUDE_ASM("sound/bankmonitor", printCompiledOut__FPce);
#ifdef SKIP_ASM
void printCompiledOut(char* format, ...)
{
}
#endif
