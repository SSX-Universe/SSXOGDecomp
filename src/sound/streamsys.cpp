#include "common.h"
#include "filesys.h"
#include "realmem.h"
#include "snd.h"
#include "snd2.h"
#include "string.h"
#include "sound/sndplayopts.h"
#include "sound/streamsys.h"

// The sound library and the file library (unnamed here). By their use against Tricky's code: SNDSTRM_overhead is
// SNDSTRM_overhead, SNDSTRM_create SNDSTRM_create, SNDSTRM_destroy SNDSTRM_destroy, SNDSTRM_setazimuth
// SNDSTRM_setazimuth, SNDSTRM_pitchmult SNDSTRM_pitchmult, SNDSTRM_vol SNDSTRM_vol, SNDSTRM_status SNDSTRM_status,
// SNDSTRM_queuefile SNDSTRM_queuefile, SNDSTRM_purge SNDSTRM_purge, SNDSTRM_modifyhold SNDSTRM_modifyhold,
// func_00236BB8 FILE_loadbigheader and func_00239D78 BIG_locateentry.
extern "C" {
int SNDSTRM_overhead(int requests, int packets);
int SNDSTRM_create(SNDPLAYOPTS* opts, int requests, int packets, void* buffer, int size);
int SNDSTRM_destroy(int stream);
int SNDSTRM_setazimuth(int stream, int azimuth, int elevation);
int SNDSTRM_pitchmult(int stream, int pitch);
int SNDSTRM_vol(int stream, int volume);
int SNDSTRM_status(int stream, SNDSTREAMSTATUS* status);
int SNDSTRM_queuefile(int stream, int holdtime, const char* name, int offset);
int SNDSTRM_purge(int stream);
int SNDSTRM_modifyhold(int request, int hold);
void* func_00236BB8(const char* name, int flags);
int func_00239D78(void* header, const char* name, int index, int* offset, int* size);
}

INCLUDE_ASM("sound/streamsys", func_002097F0__FPce);
#ifdef SKIP_ASM
// 71.4%: retail's variadic prologue also stores the float argument registers, which no compiler build tried
// emits (docs/notes/tricky_differences.md, point 50).
// A print that is compiled out.
void func_002097F0(char* format, ...)
{
}
#endif

INCLUDE_ASM("sound/streamsys", __15cStreamInstanceP12cSndPlayOptsii);
#ifdef SKIP_ASM
cStreamInstance::cStreamInstance(cSndPlayOpts* opts, int memflags, int size)
{
    mBigHeader = 0;
    mHandle = -1;
    mBigHandle = 0;
    mQueuedTimeout = 0;
    mVolumeScale = opts->OPTS_GetVolControl();
    mBaseVol = opts->OPTS_GetVol();
    if (mVolumeScale) {
        opts->OPTS_ScaleVol(*mVolumeScale);
    }
    int bytes = SNDSTRM_overhead(8, 300) + size;
    mBuffer = new ("Stream", memflags) char[bytes];
    mHandle = SNDSTRM_create(opts->OPTS_Current(), 8, 300, mBuffer, bytes);
}
#endif

INCLUDE_ASM("sound/streamsys", __15cStreamInstancei);
#ifdef SKIP_ASM
cStreamInstance::cStreamInstance(int handle)
{
    mHandle = handle;
    mBuffer = 0;
    mBigHeader = 0;
    mBigHandle = 0;
}
#endif

INCLUDE_ASM("sound/streamsys", _$_15cStreamInstance);
#ifdef SKIP_ASM
cStreamInstance::~cStreamInstance()
{
    if (mBuffer) {
        SNDSTRM_destroy(mHandle);
        if (mBuffer) {
            delete[] mBuffer;
        }
    }
    if (mBigHeader) {
        REAL__MEM_free(mBigHeader);
    }
}
#endif

INCLUDE_ASM("sound/streamsys", SetBigFile__15cStreamInstancePCc);
#ifdef SKIP_ASM
// Opens a sound file's header.
void cStreamInstance::SetBigFile(const char* path)
{
    D_002C5778->Unknown_2(!mBigHeader, "!mBigHeader", "source/sound/newsound/streamsys.cpp", 61);
    libc__strcpy_newlib_(mFileName, path);
    mBigHeader = func_00236BB8(mFileName, 0x10);
}
#endif

INCLUDE_ASM("sound/streamsys", func_00209C38__15cStreamInstancef);
#ifdef SKIP_ASM
// Scales the base volume.
void cStreamInstance::func_00209C38(float scale)
{
    float volume = mBaseVol * scale;
    volume = SNDOPTS_FMAX(SNDOPTS_MIN(volume, 127.0f), 0.0f);
    mBaseVol = static_cast<int>(volume);
}
#endif

INCLUDE_ASM("sound/streamsys", Set3DPosition__15cStreamInstanceii);
#ifdef SKIP_ASM
void cStreamInstance::Set3DPosition(int Azimuth, int Elevation)
{
    SNDSTRM_setazimuth(mHandle, Azimuth, Elevation);
}
#endif

INCLUDE_ASM("sound/streamsys", SetBaseVolume__15cStreamInstancei);
#ifdef SKIP_ASM
void cStreamInstance::SetBaseVolume(int Vol)
{
    mBaseVol = Vol;
}
#endif

INCLUDE_ASM("sound/streamsys", SetPitch__15cStreamInstancei);
#ifdef SKIP_ASM
void cStreamInstance::SetPitch(int Pitch)
{
    SNDSTRM_pitchmult(mHandle, Pitch);
}
#endif

INCLUDE_ASM("sound/streamsys", Update__15cStreamInstance);
#ifdef SKIP_ASM
// Purges a stream whose request has not started for over 120 updates, and applies the volume control.
void cStreamInstance::Update()
{
    SNDREQUESTSTATUS request;
    GetRequestStatus(&request);
    if (request.state == 0) {
        mQueuedTimeout++;
    } else if (request.state == 2) {
        mQueuedTimeout = 0;
    }
    if (0x78 < mQueuedTimeout) {
        Purge();
    } else if (mVolumeScale) {
        int volume = static_cast<int>(mBaseVol * *mVolumeScale);
        if (volume > 127) {
            volume = 127;
        }
        if (volume < 0) {
            volume = 0;
        }
        SNDSTRM_vol(mHandle, volume);
    }
}
#endif

INCLUDE_ASM("sound/streamsys", GetStatus__15cStreamInstanceP15SNDSTREAMSTATUS);
#ifdef SKIP_ASM
int cStreamInstance::GetStatus(SNDSTREAMSTATUS* status)
{
    return SNDSTRM_status(mHandle, status);
}
#endif

INCLUDE_ASM("sound/streamsys", GetRequestStatus__15cStreamInstanceP16SNDREQUESTSTATUS);
#ifdef SKIP_ASM
// The state of the request that is playing now.
int cStreamInstance::GetRequestStatus(SNDREQUESTSTATUS* request)
{
    SNDSTREAMSTATUS status;
    GetStatus(&status);
    return SNDSTRM_requeststatus(status.currentrequest, request);
}
#endif

INCLUDE_ASM("sound/streamsys", GetTime__15cStreamInstance);
#ifdef SKIP_ASM
float cStreamInstance::GetTime()
{
    SNDREQUESTSTATUS request;
    GetRequestStatus(&request);
    if (request.state == 2) {
        return request.currenttime;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/streamsys", GetTimeRemaining__15cStreamInstance);
#ifdef SKIP_ASM
float cStreamInstance::GetTimeRemaining()
{
    SNDREQUESTSTATUS request;
    GetRequestStatus(&request);
    if (request.state == 2) {
        return request.timetoend;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/streamsys", Playing__15cStreamInstance);
#ifdef SKIP_ASM
bool cStreamInstance::Playing()
{
    SNDREQUESTSTATUS request;
    GetRequestStatus(&request);
    return request.state == 2;
}
#endif

INCLUDE_ASM("sound/streamsys", GetRequestLength__15cStreamInstance);
#ifdef SKIP_ASM
float cStreamInstance::GetRequestLength()
{
    SNDREQUESTSTATUS request;
    GetRequestStatus(&request);
    if (request.state == 2) {
        return request.currenttime + request.timetoend;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/streamsys", Pause__15cStreamInstance);
#ifdef SKIP_ASM
// Stops playback by setting the pitch to zero.
void cStreamInstance::Pause()
{
    SNDSTRM_pitchmult(mHandle, 0);
}
#endif

INCLUDE_ASM("sound/streamsys", Resume__15cStreamInstance);
#ifdef SKIP_ASM
// Restores the normal pitch.
void cStreamInstance::Resume()
{
    SNDSTRM_pitchmult(mHandle, 0x1000);
}
#endif

INCLUDE_ASM("sound/streamsys", Queue__15cStreamInstanceiPCci);
#ifdef SKIP_ASM
// Queues a file, or the named entry of the opened sound file.
int cStreamInstance::Queue(int priority, const char* name, int offset)
{
    if (priority) {
        mQueuedTimeout = -10000;
    } else {
        mQueuedTimeout = 0;
    }
    if (mBigHeader) {
        int entryOffset;
        func_00239D78(mBigHeader, name, 0, &entryOffset, 0);
        return SNDSTRM_queuefile(mHandle, priority, mFileName, offset + entryOffset);
    }
    return SNDSTRM_queuefile(mHandle, priority, name, offset);
}
#endif

INCLUDE_ASM("sound/streamsys", Queue__15cStreamInstanceiii);
#ifdef SKIP_ASM
// Queues an entry of the opened sound file by number.
int cStreamInstance::Queue(int priority, int index, int offset)
{
    if (priority) {
        mQueuedTimeout = -10000;
    } else {
        mQueuedTimeout = 0;
    }
    int request;
    if (mBigHeader) {
        int entryOffset;
        func_00239D78(mBigHeader, 0, index, &entryOffset, 0);
        request = SNDSTRM_queuefile(mHandle, priority, mFileName, offset + entryOffset);
    } else {
        request = 0;
    }
    return request;
}
#endif

INCLUDE_ASM("sound/streamsys", Purge__15cStreamInstance);
#ifdef SKIP_ASM
void cStreamInstance::Purge()
{
    SNDSTRM_purge(mHandle);
    mQueuedTimeout = 0;
}
#endif

INCLUDE_ASM("sound/streamsys", Requests__15cStreamInstance);
#ifdef SKIP_ASM
int cStreamInstance::Requests()
{
    SNDSTREAMSTATUS status;
    GetStatus(&status);
    return status.outstandingrequests;
}
#endif

INCLUDE_ASM("sound/streamsys", __10cStreamSysii);
#ifdef SKIP_ASM
// 95.8%: retail copies numStreams and shifts it for the array's size before the base constructor's call; here
// both come after it (two instructions in other places).
cStreamSys::cStreamSys(int MaxBanks, int numStreams)
    : cAsyncSys(MaxBanks, numStreams)
{
    mNumStreams = numStreams;
    mStreamInstance = new ("StreamArray", 0) cStreamInstance*[numStreams];
    for (int i = 0; i < mNumStreams; i++) {
        mStreamInstance[i] = 0;
    }
}
#endif

INCLUDE_ASM("sound/streamsys", _$_10cStreamSys);
#ifdef SKIP_ASM
cStreamSys::~cStreamSys()
{
    for (int i = 0; i < mNumStreams; i++) {
        if (mStreamInstance[i] != 0) {
            delete mStreamInstance[i];
        }
    }
    if (mStreamInstance) {
        delete[] mStreamInstance;
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_CreateInstance__10cStreamSysiii);
#ifdef SKIP_ASM
void cStreamSys::STREAM_CreateInstance(int stream, int memflags, int size)
{
    mStreamInstance[stream] = new ("StreamBuffer", memflags) cStreamInstance(this, memflags, size);
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Create__10cStreamSysiPfii);
#ifdef SKIP_ASM
// Creates a stream under its own level of play options, with the given volume control.
void cStreamSys::STREAM_Create(int stream, float* volumeScale, int memflags, int size)
{
    OPTS_Open();
    OPTS_VolControl(volumeScale);
    STREAM_CreateInstance(stream, memflags, size);
    OPTS_Close();
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_SetBigFile__10cStreamSysiPCc);
#ifdef SKIP_ASM
void cStreamSys::STREAM_SetBigFile(int stream, const char* path)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->SetBigFile(path);
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Destroy__10cStreamSysi);
#ifdef SKIP_ASM
void cStreamSys::STREAM_Destroy(int stream)
{
    delete mStreamInstance[stream];
    mStreamInstance[stream] = 0;
}
#endif

INCLUDE_ASM("sound/streamsys", func_0020A598__10cStreamSysif);
#ifdef SKIP_ASM
void cStreamSys::func_0020A598(int stream, float scale)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->func_00209C38(scale);
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Update__10cStreamSys);
#ifdef SKIP_ASM
void cStreamSys::STREAM_Update()
{
    for (int i = 0; i < mNumStreams; i++) {
        if (mStreamInstance[i]) {
            mStreamInstance[i]->Update();
        }
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Pause__10cStreamSys);
#ifdef SKIP_ASM
void cStreamSys::STREAM_Pause()
{
    for (int i = 0; i < mNumStreams; i++) {
        if (mStreamInstance[i]) {
            mStreamInstance[i]->Pause();
        }
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Resume__10cStreamSys);
#ifdef SKIP_ASM
void cStreamSys::STREAM_Resume()
{
    for (int i = 0; i < mNumStreams; i++) {
        if (mStreamInstance[i]) {
            mStreamInstance[i]->Resume();
        }
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Queue__10cStreamSysiiPCci);
#ifdef SKIP_ASM
int cStreamSys::STREAM_Queue(int stream, int priority, const char* name, int offset)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->Queue(priority, name, offset);
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Queue__10cStreamSysiiii);
#ifdef SKIP_ASM
int cStreamSys::STREAM_Queue(int stream, int priority, int index, int offset)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->Queue(priority, index, offset);
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Requests__10cStreamSysi);
#ifdef SKIP_ASM
int cStreamSys::STREAM_Requests(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->Requests();
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Purge__10cStreamSysi);
#ifdef SKIP_ASM
void cStreamSys::STREAM_Purge(int stream)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->Purge();
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_TimeRemaining__10cStreamSysi);
#ifdef SKIP_ASM
float cStreamSys::STREAM_TimeRemaining(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->GetTimeRemaining();
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_RequestLength__10cStreamSysi);
#ifdef SKIP_ASM
float cStreamSys::STREAM_RequestLength(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->GetRequestLength();
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Playing__10cStreamSysi);
#ifdef SKIP_ASM
int cStreamSys::STREAM_Playing(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->Playing();
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_ReleaseHoldCallback__10cStreamSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cStreamSys::STREAM_ReleaseHoldCallback(cMonitorInstance* instance)
{
    SNDSTRM_modifyhold(instance->mData1, 0);
    return 1;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_SetVolControl__10cStreamSysiPf);
#ifdef SKIP_ASM
void cStreamSys::STREAM_SetVolControl(int stream, float* volumeScale)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->mVolumeScale = volumeScale;
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_SetBaseVolume__10cStreamSysii);
#ifdef SKIP_ASM
void cStreamSys::STREAM_SetBaseVolume(int stream, int volume)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->SetBaseVolume(volume);
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_GetHandle__10cStreamSysi);
#ifdef SKIP_ASM
int cStreamSys::STREAM_GetHandle(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->mHandle;
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_GetInstance__10cStreamSysi);
#ifdef SKIP_ASM
cStreamInstance* cStreamSys::STREAM_GetInstance(int stream)
{
    return mStreamInstance[stream];
}
#endif

INCLUDE_ASM("sound/streamsys", func_0020A9F0__FPv);
#ifdef SKIP_ASM
// The same code as operator delete (the block goes back to the pool it lies in). Nothing in this file calls
// either copy: the destructors call __builtin_delete and __builtin_vec_delete.
void func_0020A9F0(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("sound/streamsys", func_0020AA58__FPv);
#ifdef SKIP_ASM
void func_0020AA58(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
