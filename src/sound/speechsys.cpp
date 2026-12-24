#include "common.h"
#include "filesys.h"
#include "realmem.h"
#include "snd.h"
#include "snd2.h"
#include "stdarg.h"
#include "string.h"
#include "sound/controller.h"

int func_0025BCF8(const char* text); // the length of a text
void func_0018DB98(const char* format, ...); // a print (unnamed)

// The speech library and libc (unnamed here). By their use against Tricky's code: func_002432A8 is
// SPCH_AddBank, func_00243090 SPCH_FreeBank, func_00241108 SPCH_Play, func_00242D40 SPCH_GetSampleDataRate,
// func_00242E70 SPCH_Init, func_00242CB0 SPCH_Deinit; func_00243820 takes a loaded event file and the channel.
extern "C" {
int func_0025B630(char* out, const char* format, ...); // libc's sprintf
int func_0025E858(char* dest, const char* format, va_list args); // vsprintf
void* func_0023BD30(void* dest, const void* src, int size);
int func_002432A8(void* header);
void func_00243090(int bank);
void func_00241108(int index);
int func_00242D40(int rate, int bits, int channels);
void func_00242E70(int (*play)(tSpeechSample*), int random, int sampleDataRate);
void func_00242E28(int count);
void func_00242CB0();
void func_00243820(void* events, int index);
}

INCLUDE_ASM("sound/speechsys", func_00208850__FPce);
#ifdef SKIP_ASM
// 71.4%: retail's variadic prologue also stores the float argument registers, which no compiler build tried
// emits (docs/notes/tricky_differences.md, point 50).
// A print that is compiled out.
void func_00208850(char* format, ...)
{
}
#endif

INCLUDE_ASM("sound/speechsys", func_00208888__FPce);
#ifdef SKIP_ASM
// 76.7%: a variadic function (point 50, as above).
// Formats a message and prints it.
void func_00208888(char* format, ...)
{
    if (format) {
        char text[0x100];
        va_list args;
        va_start(args, format);
        func_0025E858(text, format, args);
        func_0018DB98(text);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_002088E8__FPvPCvl);
#ifdef SKIP_ASM
// A copy function for the speech library.
void func_002088E8(void* dest, const void* src, long size)
{
    func_0023BD30(dest, src, size);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002088F8__FP13tSpeechSample);
#ifdef SKIP_ASM
// The speech library's play function: hands the sample to the speech system.
int func_002088F8(tSpeechSample* sample)
{
    return D_002C5BCC->func_00209660(sample);
}
#endif

INCLUDE_ASM("sound/speechsys", func_00208920__FlPCc);
#ifdef SKIP_ASM
// An allocation function for the speech library.
void* func_00208920(long size, const char* name)
{
    return REAL__MEM_alloc(name, size, 0x10);
}
#endif

INCLUDE_ASM("sound/speechsys", func_00208950__FPv);
#ifdef SKIP_ASM
void func_00208950(void* block)
{
    if (block) {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", __11cSpeechBankPCcT1);
#ifdef SKIP_ASM
cSpeechBank::cSpeechBank(const char* path, const char* name)
{
    D_002C5778->Unknown_2(func_0025BCF8(name) < 0x40, "strlen(Name) < SNDMAXPATHLEN",
                          "source/sound/newsound/speechsys.cpp", 35);
    func_0025B630(mName, "%s%s", path, name);
    char file[0x100];
    func_0025B630(file, "%s.hdr", mName);
    mHeader = REAL__loadfileadr_(file, 0);
    D_002C5778->Unknown_2(mHeader != 0, "mHeader != 0", "source/sound/newsound/speechsys.cpp", 42);
    mBank = func_002432A8(mHeader);
}
#endif

INCLUDE_ASM("sound/speechsys", _$_11cSpeechBank);
#ifdef SKIP_ASM
cSpeechBank::~cSpeechBank()
{
    func_00243090(mBank);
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
cSpeechInstance::cSpeechInstance(int index, int stream, const char* section, float* volControl, int a5)
{
    mStream = stream;
    Unknown004 = a5;
    mNumEventData = 0;
    mNumBanks = 0;
    Unknown190 = 0;
    Unknown194 = 0;
    Unknown008[0] = 0;
    D_002C5BCC->STREAM_Create(mStream, volControl, 0, 0x20000);
    LoadConfig(index, section);
}
#endif

INCLUDE_ASM("sound/speechsys", LoadConfig__15cSpeechInstanceiPCc);
#ifdef SKIP_ASM
// 98.5%: the count of event files is incremented through $v0 where retail uses $v1 (three instructions).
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
                D_002C5BCC->STREAM_SetBigFile(mStream, value);
            }
            if (stricmp_("BASEPATH", key) == 0) {
                file.AssignString("BASEPATH", mBasePath);
                func_0025B630(path, "%seventdat\\event.dat", mBasePath);
                mEventData[mNumEventData] = REAL__loadfileadr_(path, 0);
                func_00243820(mEventData[mNumEventData], index);
                mNumEventData++;
            }
            if (stricmp_("BANK", key) == 0) {
                D_002C5778->Unknown_2(mNumBanks < 60, "mNumBanks < MAXSPCHBANKS",
                                      "source/sound/newsound/speechsys.cpp", 109);
                file.AssignString("BANK", value);
                AddBank(value);
            }
            if (stricmp_("BANKPATH", key) == 0) {
                D_002C5778->Unknown_2(mNumBanks < 60, "mNumBanks < MAXSPCHBANKS",
                                      "source/sound/newsound/speechsys.cpp", 119);
                file.AssignString("BANKPATH", value);
                func_0025B630(path, "%s%s*.hdr", mBasePath, value);
                D_002C5778->Unknown_2(0, "0", "source/sound/newsound/speechsys.cpp", 145);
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
    D_002C5BCC->STREAM_Destroy(mStream);
}
#endif

INCLUDE_ASM("sound/speechsys", func_00208F00__15cSpeechInstance);
#ifdef SKIP_ASM
int cSpeechInstance::func_00208F00()
{
    int state = D_002C5BCC->STREAM_Requests(mStream);
    if (state == 0) {
        return 1;
    }
    if (state == 1) {
        if (D_002C5BCC->STREAM_Playing(mStream)) {
            if (static_cast<int>(D_002C5BCC->STREAM_TimeRemaining(mStream)) < 500) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_00208F80__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::func_00208F80(int value)
{
    if (func_00208F00()) {
        func_00241108(value);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", AddBank__15cSpeechInstancePCc);
#ifdef SKIP_ASM
void cSpeechInstance::AddBank(const char* name)
{
    D_002C5778->Unknown_2(mNumBanks < 60, "mNumBanks < MAXSPCHBANKS", "source/sound/newsound/speechsys.cpp", 225);
    mBanks[mNumBanks] = new ("SpeechBank", 0) cSpeechBank(mBasePath, name);
    mNumBanks++;
}
#endif

INCLUDE_ASM("sound/speechsys", func_00209090__15cSpeechInstanceP13tSpeechSample);
#ifdef SKIP_ASM
// 98.9%: the three values kept in registers across the loop (-1, the vtable's offset and the callback's
// address) sit in $s7, $s6 and $fp where retail has $s6, $s7 and $fp.
int cSpeechInstance::func_00209090(tSpeechSample* sample)
{
    for (int i = 0; i < mNumBanks; i++) {
        if (mBanks[i]->IsBank(sample->mBank)) {
            char name[0x100];
            func_0025B630(name, "%s.dat", mBanks[i]->mName);
            int handle;
            int length = static_cast<int>(D_002C5BCC->STREAM_RequestLength(Unknown004));
            int otherTime = static_cast<int>(D_002C5BCC->STREAM_TimeRemaining(Unknown004));
            int time = static_cast<int>(D_002C5BCC->STREAM_TimeRemaining(mStream));
            int difference = abs(time - otherTime);
            if (D_002C5BCC->STREAM_Requests(mStream) && Unknown190 && Unknown004 != -1) {
                if (D_002C5BCC->STREAM_Playing(mStream)) {
                    if (otherTime > 300) {
                        if (difference >= 40) {
                            int wait = otherTime;
                            if (otherTime - 30 < time) {
                                wait += length;
                            }
                            wait -= 30;
                            handle = D_002C5BCC->STREAM_Queue(mStream, -1, name, sample->mOffset);
                            D_002C5BCC->MONITOR_Create(
                                wait, static_cast<tMonitorCallback>(&cStreamSys::STREAM_ReleaseHoldCallback), 0,
                                handle, 0, 0, 0);
                            return handle;
                        }
                        return D_002C5BCC->PlayPositional(mStream, name, sample->mOffset, Unknown194);
                    } else {
                        otherTime -= 30;
                        otherTime += length;
                        handle = D_002C5BCC->STREAM_Queue(mStream, -1, name, sample->mOffset);
                        D_002C5BCC->MONITOR_Create(
                            otherTime, static_cast<tMonitorCallback>(&cStreamSys::STREAM_ReleaseHoldCallback), 0, handle,
                            0, 0, 0);
                        return handle;
                    }
                } else {
                    return D_002C5BCC->PlayPositional(mStream, name, sample->mOffset, Unknown194);
                }
            } else if (Unknown190 && Unknown004 != -1) {
                otherTime -= 30;
                if (otherTime < 300) {
                    otherTime += length;
                }
                handle = D_002C5BCC->STREAM_Queue(mStream, -1, name, sample->mOffset);
                D_002C5BCC->MONITOR_Create(otherTime,
                                           static_cast<tMonitorCallback>(&cStreamSys::STREAM_ReleaseHoldCallback), 0,
                                           handle, 0, 0, 0);
                return handle;
            }
            return D_002C5BCC->PlayPositional(mStream, name, sample->mOffset, Unknown194);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_00209300__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::func_00209300(int value)
{
    Unknown190 = value;
}
#endif

INCLUDE_ASM("sound/speechsys", Purge__15cSpeechInstance);
#ifdef SKIP_ASM
void cSpeechInstance::Purge()
{
    D_002C5BCC->STREAM_Purge(mStream);
}
#endif

INCLUDE_ASM("sound/speechsys", __10cSpeechSysii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cSpeechSys::cSpeechSys(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode)
    : cMusicSys(MaxBanks, numStreams, audioMode)
{
    D_002C5BCC = this;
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
    int sampleDataRate = func_00242D40(0x5622, 0x10, 1);
    int random = D_002C5BCC->SndRand();
    func_0018DB98("SPCH_Init: rNum=%d\n", random);
    func_00242E70(func_002088F8, random, sampleDataRate);
    func_00242E28(60);
}
#endif

INCLUDE_ASM("sound/speechsys", func_00209428__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::func_00209428()
{
    for (int i = 0; i < 2; i++) {
        if (mSpeechInstance[i]) {
            delete mSpeechInstance[i];
        }
        mSpeechInstance[i] = 0;
    }
    func_00242CB0();
}
#endif

INCLUDE_ASM("sound/speechsys", func_00209480__10cSpeechSysi);
#ifdef SKIP_ASM
int cSpeechSys::func_00209480(int index)
{
    if (mSpeechInstance[index]) {
        return mSpeechInstance[index]->func_00208F00();
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002094C8__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::func_002094C8()
{
    for (int i = 0; i < 2; i++) {
        if (mSpeechInstance[i]) {
            mSpeechInstance[i]->func_00208F80(i);
        }
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_00209530__10cSpeechSysiiPCcPfi);
#ifdef SKIP_ASM
void cSpeechSys::func_00209530(int index, int stream, const char* section, float* volControl, int a5)
{
    D_002C5778->Unknown_2(!mSpeechInstance[index], "!mSpeechInstance[Channel]", "source/sound/newsound/speechsys.cpp",
                          448);
    mSpeechInstance[index] = new ("SpeechInstance", 0) cSpeechInstance(index, stream, section, volControl, a5);
}
#endif

INCLUDE_ASM("sound/speechsys", func_00209630__10cSpeechSysiPCc);
#ifdef SKIP_ASM
void cSpeechSys::func_00209630(int index, const char* section)
{
    if (mSpeechInstance[index]) {
        mSpeechInstance[index]->LoadConfig(index, section);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_00209660__10cSpeechSysP13tSpeechSample);
#ifdef SKIP_ASM
// Offers the sample to each channel until one takes it; returns what that channel did.
int cSpeechSys::func_00209660(tSpeechSample* sample)
{
    for (int i = 0; i < 2; i++) {
        if (mSpeechInstance[i]) {
            int result = mSpeechInstance[i]->func_00209090(sample);
            if (result != 0) {
                return result;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002096D0__10cSpeechSysii);
#ifdef SKIP_ASM
void cSpeechSys::func_002096D0(int index, int value)
{
    if (mSpeechInstance[index]) {
        mSpeechInstance[index]->func_00209300(value);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_00209700__10cSpeechSysii);
#ifdef SKIP_ASM
void cSpeechSys::func_00209700(int index, int value)
{
    if (mSpeechInstance[index]) {
        mSpeechInstance[index]->Unknown194 = value;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_00209728__10cSpeechSysi);
#ifdef SKIP_ASM
void cSpeechSys::func_00209728(int index)
{
    func_00241108(index);
}
#endif

INCLUDE_ASM("sound/speechsys", func_00209730__10cSpeechSysi);
#ifdef SKIP_ASM
void cSpeechSys::func_00209730(int index)
{
    if (mSpeechInstance[index]) {
        func_00209728(index);
        mSpeechInstance[index]->Purge();
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_00209788__FPv);
#ifdef SKIP_ASM
// The same code as operator delete (the block goes back to the pool it lies in). Nothing in this file calls it:
// the destructors call __builtin_delete.
void func_00209788(void* block)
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
