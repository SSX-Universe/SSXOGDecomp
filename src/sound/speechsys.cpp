#include "common.h"
#include "filesys.h"
#include "realmem.h"
#include "snd.h"
#include "snd2.h"
#include "stdarg.h"
#include "string.h"
#include "sound/controller.h"

int libc__strlen(const char* text); // the length of a text
void bxLogPrint(const char* format, ...); // a print (unnamed)

// The speech library and libc (unnamed here). By their use against Tricky's code: SPCH_AddBank is
// SPCH_AddBank, SPCH_FreeBank SPCH_FreeBank, SPCH_Play SPCH_Play, SPCH_GetSampleDataRate SPCH_GetSampleDataRate,
// SPCH_Init SPCH_Init, SPCH_Deinit SPCH_Deinit; SPCH_AddEventDB takes a loaded event file and the channel.
extern "C" {
int sprintf(char* out, const char* format, ...); // libc
int libc__vsprintf(char* dest, const char* format, va_list args);
void* MEM_bcopy(void* dest, const void* src, int size);
int SPCH_AddBank(void* header);
void SPCH_FreeBank(int bank);
void SPCH_Play(int index);
int SPCH_GetSampleDataRate(int rate, int bits, int channels);
void SPCH_Init(int (*play)(tSpeechSample*), int random, int sampleDataRate);
int SPCH_InitBankTable(int count);
void SPCH_Deinit();
int SPCH_AddEventDB(void* events, int index);
}

INCLUDE_ASM("sound/speechsys", speechPrintNothing__FPce);
#ifdef SKIP_ASM
// A print for the speech library that prints nothing.
void speechPrintNothing(char* format, ...)
{
}
#endif

INCLUDE_ASM("sound/speechsys", speechPrint__FPce);
#ifdef SKIP_ASM
// A print for the speech library.
void speechPrint(char* format, ...)
{
    if (format) {
        char text[0x100];
        va_list args;
        va_start(args, format);
        libc__vsprintf(text, format, args);
        bxLogPrint(text);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", speechCopy__FPvPCvl);
#ifdef SKIP_ASM
// A copy function for the speech library.
void speechCopy(void* dest, const void* src, long size)
{
    MEM_bcopy(dest, src, size);
}
#endif

INCLUDE_ASM("sound/speechsys", speechFindBank__FP13tSpeechSample);
#ifdef SKIP_ASM
// The speech library's play function: hands the sample to the speech system.
int speechFindBank(tSpeechSample* sample)
{
    return gpSpeechSys->SPEECH_FindBank(sample);
}
#endif

INCLUDE_ASM("sound/speechsys", speechAlloc__FlPCc);
#ifdef SKIP_ASM
// An allocation function for the speech library.
void* speechAlloc(long size, const char* name)
{
    return REAL__MEM_alloc(name, size, 0x10);
}
#endif

INCLUDE_ASM("sound/speechsys", speechFree__FPv);
#ifdef SKIP_ASM
// A free function for the speech library.
void speechFree(void* block)
{
    if (block) {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", __11cSpeechBankPCcT1);
#ifdef SKIP_ASM
// Loads a bank's header and gives it to the speech library.
cSpeechBank::cSpeechBank(const char* path, const char* name)
{
    SoundSys->SndAssert(libc__strlen(name) < 0x40, "strlen(Name) < SNDMAXPATHLEN",
                          "source/sound/newsound/speechsys.cpp", 35);
    sprintf(mName, "%s%s", path, name);
    char file[0x100];
    sprintf(file, "%s.hdr", mName);
    mHeader = REAL__loadfileadr_(file, 0);
    SoundSys->SndAssert(mHeader != 0, "mHeader != 0", "source/sound/newsound/speechsys.cpp", 42);
    mBank = SPCH_AddBank(mHeader);
}
#endif

INCLUDE_ASM("sound/speechsys", _$_11cSpeechBank);
#ifdef SKIP_ASM
cSpeechBank::~cSpeechBank()
{
    SPCH_FreeBank(mBank);
    REAL__MEM_free(mHeader);
}
#endif

INCLUDE_ASM("sound/speechsys", IsBank__11cSpeechBanki);
#ifdef SKIP_ASM
int cSpeechBank::IsBank(int bank)
{
    return bank == mBank;
}
#endif

INCLUDE_ASM("sound/speechsys", __15cSpeechInstanceiiPCcPfi);
#ifdef SKIP_ASM
// A channel on the given stream, with what a section of speech.inf lists. With another stream to keep time with (-1
// for none), its samples can be made to start on that stream's ends (SetSync).
cSpeechInstance::cSpeechInstance(int index, int stream, const char* section, float* volControl, int syncStream)
{
    mStream = stream;
    mSyncStream = syncStream;
    mNumEventData = 0;
    mNumBanks = 0;
    mSync = 0;
    mPosition = 0;
    Unknown008[0] = 0;
    gpSpeechSys->STREAM_Create(mStream, volControl, 0, 0x20000);
    LoadConfig(index, section);
}
#endif

INCLUDE_ASM("sound/speechsys", LoadConfig__15cSpeechInstanceiPCc);
#ifdef SKIP_ASM
// Reads the section's file names, and loads its event file and banks.
void cSpeechInstance::LoadConfig(int index, const char* section)
{
    FileParser file("data/config/speech.inf", 0x10);
    if (file.FindPartialSection(section)) {
        file.SkipSectionNames();
        char path[0x100];
        char value[0x40];
        while (!file.IsEOF()) {
            char* key = file.GetName();
            if (stricmp_("BIGFILE", key) == 0) {
                file.AssignString("BIGFILE", value);
                gpSpeechSys->STREAM_SetBigFile(mStream, value);
            }
            if (stricmp_("BASEPATH", key) == 0) {
                file.AssignString("BASEPATH", mBasePath);
                sprintf(path, "%seventdat\\event.dat", mBasePath);
                mEventData[mNumEventData] = REAL__loadfileadr_(path, 0);
                SPCH_AddEventDB(mEventData[mNumEventData], index);
                mNumEventData++;
            }
            if (stricmp_("BANK", key) == 0) {
                SoundSys->SndAssert(mNumBanks < 60, "mNumBanks < MAXSPCHBANKS",
                                      "source/sound/newsound/speechsys.cpp", 109);
                file.AssignString("BANK", value);
                AddBank(value);
            }
            if (stricmp_("BANKPATH", key) == 0) {
                SoundSys->SndAssert(mNumBanks < 60, "mNumBanks < MAXSPCHBANKS",
                                      "source/sound/newsound/speechsys.cpp", 119);
                file.AssignString("BANKPATH", value);
                sprintf(path, "%s%s*.hdr", mBasePath, value);
                SoundSys->SndAssert(0, "0", "source/sound/newsound/speechsys.cpp", 145);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/speechsys", _$_15cSpeechInstance);
#ifdef SKIP_ASM
cSpeechInstance::~cSpeechInstance()
{
    int i;
    for (i = 0; i < mNumBanks; i++) {
        if (mBanks[i]) {
            delete mBanks[i];
        }
    }
    for (i = 0; i < mNumEventData; i++) {
        REAL__MEM_free(mEventData[i]);
    }
    gpSpeechSys->STREAM_Destroy(mStream);
}
#endif

INCLUDE_ASM("sound/speechsys", IsReady__15cSpeechInstance);
#ifdef SKIP_ASM
int cSpeechInstance::IsReady()
{
    int state = gpSpeechSys->STREAM_Requests(mStream);
    if (state == 0) {
        return 1;
    }
    if (state == 1) {
        if (gpSpeechSys->STREAM_Playing(mStream)) {
            if (static_cast<int>(gpSpeechSys->STREAM_TimeRemaining(mStream)) < 500) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", Update__15cSpeechInstancei);
#ifdef SKIP_ASM
// Plays the next event of the channel once it can take one.
void cSpeechInstance::Update(int value)
{
    if (IsReady()) {
        SPCH_Play(value);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", AddBank__15cSpeechInstancePCc);
#ifdef SKIP_ASM
// Loads one more bank.
void cSpeechInstance::AddBank(const char* name)
{
    SoundSys->SndAssert(mNumBanks < 60, "mNumBanks < MAXSPCHBANKS", "source/sound/newsound/speechsys.cpp", 225);
    mBanks[mNumBanks] = new ("SpeechBank", 0) cSpeechBank(mBasePath, name);
    mNumBanks++;
}
#endif

INCLUDE_ASM("sound/speechsys", FindBank__15cSpeechInstanceP13tSpeechSample);
#ifdef SKIP_ASM
// Plays a sample if its bank is one of the channel's; 0 if it isn't. With SetSync the sample is held back until 30 ms
// before the end of what the other stream plays, or of the next one when that is too near. The times are read before
// the test for a missing other stream, so without one the stream system is asked for stream -1, the word in front of
// its array.
int cSpeechInstance::FindBank(tSpeechSample* sample)
{
    for (int i = 0; i < mNumBanks; i++) {
        if (mBanks[i]->IsBank(sample->mBank)) {
            char name[0x100];
            sprintf(name, "%s.dat", mBanks[i]->mName);
            int handle;
            // A bug of retail's: mSyncStream is -1 for the front end's channel and the riders' (cBXAudio), and both calls
            // look at the pointer before the first of the streams. The two times aren't used then.
            int length = static_cast<int>(gpSpeechSys->STREAM_RequestLength(mSyncStream));
            int otherTime = static_cast<int>(gpSpeechSys->STREAM_TimeRemaining(mSyncStream));
            int time = static_cast<int>(gpSpeechSys->STREAM_TimeRemaining(mStream));
            int difference = abs(time - otherTime);
            if (gpSpeechSys->STREAM_Requests(mStream) && mSync && mSyncStream != -1) {
                if (!gpSpeechSys->STREAM_Playing(mStream)) {
                    return gpSpeechSys->PlayPositional(mStream, name, sample->mOffset, mPosition);
                } else {
                    if (otherTime > 300) {
                        if (difference >= 40) {
                            int wait = otherTime;
                            if (otherTime - 30 < time) {
                                wait += length;
                            }
                            wait -= 30;
                            handle = gpSpeechSys->STREAM_Queue(mStream, -1, name, sample->mOffset);
                            gpSpeechSys->MONITOR_Create(
                                wait, static_cast<tMonitorCallback>(&cStreamSys::STREAM_ReleaseHoldCallback), 0,
                                handle, 0, 0, 0);
                            return handle;
                        }
                        return gpSpeechSys->PlayPositional(mStream, name, sample->mOffset, mPosition);
                    } else {
                        otherTime -= 30;
                        otherTime += length;
                        handle = gpSpeechSys->STREAM_Queue(mStream, -1, name, sample->mOffset);
                        gpSpeechSys->MONITOR_Create(
                            otherTime, static_cast<tMonitorCallback>(&cStreamSys::STREAM_ReleaseHoldCallback), 0,
handle,
                            0, 0, 0);
                        return handle;
                    }
                }
            } else if (mSync && mSyncStream != -1) {
                otherTime -= 30;
                if (otherTime < 300) {
                    otherTime += length;
                }
                handle = gpSpeechSys->STREAM_Queue(mStream, -1, name, sample->mOffset);
                gpSpeechSys->MONITOR_Create(otherTime,
                                           static_cast<tMonitorCallback>(&cStreamSys::STREAM_ReleaseHoldCallback), 0,
                                           handle, 0, 0, 0);
                return handle;
            }
            return gpSpeechSys->PlayPositional(mStream, name, sample->mOffset, mPosition);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", SetSync__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::SetSync(int value)
{
    mSync = value;
}
#endif

INCLUDE_ASM("sound/speechsys", Purge__15cSpeechInstance);
#ifdef SKIP_ASM
void cSpeechInstance::Purge()
{
    gpSpeechSys->STREAM_Purge(mStream);
}
#endif

INCLUDE_ASM("sound/speechsys", __10cSpeechSysii);
#ifdef SKIP_ASM
cSpeechSys::cSpeechSys(int MaxBanks, int numStreams)
    : cMusicSys(MaxBanks, numStreams)
{
    gpSpeechSys = this;
    for (int i = 1; i >= 0; i--) {
        mSpeechInstance[i] = 0;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", _$_10cSpeechSys);
#ifdef SKIP_ASM
cSpeechSys::~cSpeechSys()
{
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_Init__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_Init()
{
    int sampleDataRate = SPCH_GetSampleDataRate(0x5622, 0x10, 1);
    int random = gpSpeechSys->SndRand();
    bxLogPrint("SPCH_Init: rNum=%d\n", random);
    SPCH_Init(speechFindBank, random, sampleDataRate);
    SPCH_InitBankTable(60);
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_Deinit__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_Deinit()
{
    for (int i = 0; i < 2; i++) {
        if (mSpeechInstance[i]) {
            delete mSpeechInstance[i];
        }
        mSpeechInstance[i] = 0;
    }
    SPCH_Deinit();
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_IsReady__10cSpeechSysi);
#ifdef SKIP_ASM
int cSpeechSys::SPEECH_IsReady(int index)
{
    if (mSpeechInstance[index]) {
        return mSpeechInstance[index]->IsReady();
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_Update__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_Update()
{
    for (int i = 0; i < 2; i++) {
        if (mSpeechInstance[i]) {
            mSpeechInstance[i]->Update(i);
        }
    }
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_CreateChannel__10cSpeechSysiiPCcPfi);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_CreateChannel(int index, int stream, const char* section, float* volControl, int syncStream)
{
    SoundSys->SndAssert(!mSpeechInstance[index], "!mSpeechInstance[Channel]", "source/sound/newsound/speechsys.cpp",
                          448);
    mSpeechInstance[index] = new ("SpeechInstance", 0) cSpeechInstance(index, stream, section, volControl, syncStream);
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_LoadConfig__10cSpeechSysiPCc);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_LoadConfig(int index, const char* section)
{
    if (mSpeechInstance[index]) {
        mSpeechInstance[index]->LoadConfig(index, section);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_FindBank__10cSpeechSysP13tSpeechSample);
#ifdef SKIP_ASM
// Offers the sample to each channel until one takes it; returns what that channel did.
int cSpeechSys::SPEECH_FindBank(tSpeechSample* sample)
{
    for (int i = 0; i < 2; i++) {
        if (mSpeechInstance[i]) {
            int result = mSpeechInstance[i]->FindBank(sample);
            if (result != 0) {
                return result;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_SetSync__10cSpeechSysii);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_SetSync(int index, int value)
{
    if (mSpeechInstance[index]) {
        mSpeechInstance[index]->SetSync(value);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_SetPosition__10cSpeechSysiPC6t4vect);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_SetPosition(int index, const t4vect* value)
{
    if (mSpeechInstance[index]) {
        mSpeechInstance[index]->mPosition = value;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_Play__10cSpeechSysi);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_Play(int index)
{
    SPCH_Play(index);
}
#endif

INCLUDE_ASM("sound/speechsys", ClearAndPurge__10cSpeechSysi);
#ifdef SKIP_ASM
// Lets the speech library choose and drop what is queued, then stops the stream.
void cSpeechSys::ClearAndPurge(int index)
{
    if (mSpeechInstance[index]) {
        SPEECH_Play(index);
        mSpeechInstance[index]->Purge();
    }
}
#endif

INCLUDE_ASM("sound/speechsys", speechFreeBlock__FPv);
#ifdef SKIP_ASM
// The same code as operator delete (the block goes back to the pool it lies in). Nothing in this file calls it:
// the destructors call __builtin_delete.
void speechFreeBlock(void* block)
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
cSpeechSys* gpSpeechSys;
#endif
