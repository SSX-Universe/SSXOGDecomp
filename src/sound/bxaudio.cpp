#include "common.h"
#include "realmem.h"
#include "bx/bxutil.h"
#include "sound/bxaudio.h"

int func_00202B28(cBoarder* rider);
int func_00202B70(cBoarder* rider);
int func_00202BC0(cBoarder* rider);
int func_00202C08(cBoarder* rider);

INCLUDE_ASM("sound/bxaudio", SSXAUDIO_Init__Fv);
#ifdef SKIP_ASM
void SSXAUDIO_Init()
{
    if (D_002C56E8 == 0) {
        D_002C56E8 = new ("BXAudioSystem", 0x80000040) cBXAudio(7, 4);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", SSXAUDIO_DeInit__Fv);
#ifdef SKIP_ASM
void SSXAUDIO_DeInit()
{
    delete D_002C56E8;
    D_002C56E8 = 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", __8cBXAudioii);
#ifdef SKIP_ASM
cBXAudio::cBXAudio(int MaxBanks, int numStreams)
    : cController(MaxBanks, numStreams), Unknown8B6D0(0), Unknown8B6F0(0), mPlayHistory(0x50), Unknown8BB6C(0),
      Unknown8BB74(0)
{
    func_001FABC8(10.0f / 11.0f);
    Unknown8B6D4 = 0;
    func_00204108(Unknown8B6D4);
}
#endif

INCLUDE_ASM("sound/bxaudio", _$_8cBXAudio);
#ifdef SKIP_ASM
cBXAudio::~cBXAudio()
{
}
#endif

INCLUDE_ASM("sound/bxaudio", MusicBeatCallback__8cBXAudioP16cMonitorInstance);

INCLUDE_ASM("sound/bxaudio", PlayPositional__8cBXAudioiPCcii);

INCLUDE_ASM("sound/bxaudio", Calc3DPos__8cBXAudioPC20cBankMonitorInstanceP11SNDPLAYOPTS);

INCLUDE_ASM("sound/bxaudio", SFX_Play2D__8cBXAudioii);

INCLUDE_ASM("sound/bxaudio", func_001F8290);

INCLUDE_ASM("sound/bxaudio", Update__8cBXAudiof);

INCLUDE_ASM("sound/bxaudio", func_001F86C8);

INCLUDE_ASM("sound/bxaudio", func_001F87C8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_001F87C8()
{
    func_00207150(1.0f);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_001F87D8__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_001F87D8()
{
    return STREAM_Requests(0) == 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_001F87F8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_001F87F8()
{
    MUSIC_Stop();
    func_00209428();
    func_001F8B30(0);
    ASYNCSYS_CancelCurrent();
    BANK_UnLoad(6);
    BANK_UnLoad(5);
    BANK_UnLoad(0);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_001F8858);

INCLUDE_ASM("sound/bxaudio", func_001F8AA0);

INCLUDE_ASM("sound/bxaudio", func_001F8B30__8cBXAudioi);

INCLUDE_ASM("sound/bxaudio", func_001F8BC0);

INCLUDE_ASM("sound/bxaudio", func_001F8C70);

INCLUDE_ASM("sound/bxaudio", func_001F8D30);

INCLUDE_ASM("sound/bxaudio", func_001F8DF8);

INCLUDE_ASM("sound/bxaudio", func_001F8E40);

INCLUDE_ASM("sound/bxaudio", func_001F9190);

INCLUDE_ASM("sound/bxaudio", func_001F97D0);

INCLUDE_ASM("sound/bxaudio", func_001F9B30);

INCLUDE_ASM("sound/bxaudio", func_001F9BA8);

INCLUDE_ASM("sound/bxaudio", func_001F9C28);

INCLUDE_ASM("sound/bxaudio", func_001F9CB8);

INCLUDE_ASM("sound/bxaudio", func_001FA0C8);

INCLUDE_ASM("sound/bxaudio", func_001FA8A8);

INCLUDE_ASM("sound/bxaudio", func_001FA9F0);

INCLUDE_ASM("sound/bxaudio", func_001FABC8__8cBXAudiof);

INCLUDE_ASM("sound/bxaudio", func_001FAC48);

INCLUDE_ASM("sound/bxaudio", func_001FACA0);

INCLUDE_ASM("sound/bxaudio", func_001FAD00);

INCLUDE_ASM("sound/bxaudio", func_001FAD60);

INCLUDE_ASM("sound/bxaudio", func_001FAD80);

INCLUDE_ASM("sound/bxaudio", func_001FADC0);

INCLUDE_ASM("sound/bxaudio", func_001FADE0);

INCLUDE_ASM("sound/bxaudio", func_001FAE00);

INCLUDE_ASM("sound/bxaudio", func_001FAE20);

INCLUDE_ASM("sound/bxaudio", func_001FAE60);

INCLUDE_ASM("sound/bxaudio", func_001FAE80);

INCLUDE_ASM("sound/bxaudio", func_001FAEA0);

INCLUDE_ASM("sound/bxaudio", func_001FAED8);

INCLUDE_ASM("sound/bxaudio", func_001FAF10);

INCLUDE_ASM("sound/bxaudio", func_001FAF48);

INCLUDE_ASM("sound/bxaudio", func_001FAFA8);

INCLUDE_ASM("sound/bxaudio", func_001FAFE0);

INCLUDE_ASM("sound/bxaudio", func_001FB018);

INCLUDE_ASM("sound/bxaudio", func_001FB050);

INCLUDE_ASM("sound/bxaudio", func_001FB0E8);

INCLUDE_ASM("sound/bxaudio", func_001FB4F0);

INCLUDE_ASM("sound/bxaudio", func_001FBC78);

INCLUDE_ASM("sound/bxaudio", func_001FBEA0);

INCLUDE_ASM("sound/bxaudio", func_001FC0A0);

INCLUDE_ASM("sound/bxaudio", func_001FC2C0);

INCLUDE_ASM("sound/bxaudio", func_001FC4C0);

INCLUDE_ASM("sound/bxaudio", func_001FC6C0__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", func_001FC918__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", func_001FC948);

INCLUDE_ASM("sound/bxaudio", func_001FC950);

INCLUDE_ASM("sound/bxaudio", func_001FC990);

INCLUDE_ASM("sound/bxaudio", func_001FCD40);

INCLUDE_ASM("sound/bxaudio", func_001FCDA0);

INCLUDE_ASM("sound/bxaudio", func_001FCDF0);

INCLUDE_ASM("sound/bxaudio", func_001FCEB8);

INCLUDE_ASM("sound/bxaudio", func_001FCEC0);

INCLUDE_ASM("sound/bxaudio", func_001FD340);

INCLUDE_ASM("sound/bxaudio", func_001FD358);

INCLUDE_ASM("sound/bxaudio", func_001FD3C8);

INCLUDE_ASM("sound/bxaudio", func_001FD400);

INCLUDE_ASM("sound/bxaudio", func_001FD470);

INCLUDE_ASM("sound/bxaudio", func_001FD5F8);

INCLUDE_ASM("sound/bxaudio", func_001FD948);

INCLUDE_ASM("sound/bxaudio", func_001FDC00);

INCLUDE_ASM("sound/bxaudio", func_001FDF10);

INCLUDE_ASM("sound/bxaudio", func_001FDF58);

INCLUDE_ASM("sound/bxaudio", func_001FDFA0);

INCLUDE_ASM("sound/bxaudio", func_001FE1A8);

INCLUDE_ASM("sound/bxaudio", func_001FE538);

INCLUDE_ASM("sound/bxaudio", func_001FE808);

INCLUDE_ASM("sound/bxaudio", func_001FE810__FP8cBXAudioP15tInstanceRecordi);

INCLUDE_ASM("sound/bxaudio", func_001FEAF8__FP8cBXAudioP15tInstanceRecordi);

INCLUDE_ASM("sound/bxaudio", func_001FEB30);

INCLUDE_ASM("sound/bxaudio", func_001FEB68);

INCLUDE_ASM("sound/bxaudio", func_001FEDD0__8cBXAudioP8cBoarderP15tInstanceRecord);

INCLUDE_ASM("sound/bxaudio", func_001FF1F0);

INCLUDE_ASM("sound/bxaudio", func_001FF988);

INCLUDE_ASM("sound/bxaudio", func_00200148);

INCLUDE_ASM("sound/bxaudio", func_002004E8);

INCLUDE_ASM("sound/bxaudio", func_00200780);

INCLUDE_ASM("sound/bxaudio", func_00200A18);

INCLUDE_ASM("sound/bxaudio", func_00200A20);

INCLUDE_ASM("sound/bxaudio", func_00200AA8);

INCLUDE_ASM("sound/bxaudio", func_00200AB0);

INCLUDE_ASM("sound/bxaudio", func_00200CA0);

INCLUDE_ASM("sound/bxaudio", func_00200E98);

INCLUDE_ASM("sound/bxaudio", func_00201088);

INCLUDE_ASM("sound/bxaudio", func_00201138);

INCLUDE_ASM("sound/bxaudio", func_00201318);

INCLUDE_ASM("sound/bxaudio", func_002013F0);

INCLUDE_ASM("sound/bxaudio", func_00201448);

INCLUDE_ASM("sound/bxaudio", func_00201890);

INCLUDE_ASM("sound/bxaudio", func_00201948);

INCLUDE_ASM("sound/bxaudio", func_00201B78);

INCLUDE_ASM("sound/bxaudio", func_00201DC0);

INCLUDE_ASM("sound/bxaudio", func_00201FE0);

INCLUDE_ASM("sound/bxaudio", func_00202200);

INCLUDE_ASM("sound/bxaudio", func_002023F0);

INCLUDE_ASM("sound/bxaudio", func_002023F8);

INCLUDE_ASM("sound/bxaudio", func_00202430);

INCLUDE_ASM("sound/bxaudio", func_00202518);

INCLUDE_ASM("sound/bxaudio", func_00202B28__FP8cBoarder);

INCLUDE_ASM("sound/bxaudio", func_00202B70__FP8cBoarder);

INCLUDE_ASM("sound/bxaudio", func_00202B90);

INCLUDE_ASM("sound/bxaudio", func_00202BC0__FP8cBoarder);
#ifdef SKIP_ASM
int func_00202BC0(cBoarder* rider)
{
    int a = func_00202B28(rider);
    int b = func_00202B70(rider);
    return (a >> 2) + (b << 1);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00202C08__FP8cBoarder);
#ifdef SKIP_ASM
int func_00202C08(cBoarder* rider)
{
    int a = func_00202BC0(rider);
    return a + func_00202B28(rider);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00202C48);

INCLUDE_ASM("sound/bxaudio", func_00203310);

INCLUDE_ASM("sound/bxaudio", func_002038A0);

INCLUDE_ASM("sound/bxaudio", func_00203930);

INCLUDE_ASM("sound/bxaudio", func_002039B0);

INCLUDE_ASM("sound/bxaudio", func_00203B28);

INCLUDE_ASM("sound/bxaudio", func_00203CA0);

INCLUDE_ASM("sound/bxaudio", func_00203D78);

INCLUDE_ASM("sound/bxaudio", Unknown_2__8cBXAudioiPCcT2i);
#ifdef SKIP_ASM
void cBXAudio::Unknown_2(int passed, const char* test, const char* file, int line)
{
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00204090__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00204090()
{
    if (Unknown8B6D4 == 0) {
        Unknown8B6D4 = 5;
    } else {
        Unknown8B6D4--;
    }
    func_00204108(Unknown8B6D4);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002040D0__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_002040D0()
{
    if (++Unknown8B6D4 == 6) {
        Unknown8B6D4 = 0;
    }
    func_00204108(Unknown8B6D4);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00204108__8cBXAudioi);

INCLUDE_ASM("sound/bxaudio", func_002042B8);

INCLUDE_ASM("sound/bxaudio", _GLOBAL_$I$SSXAUDIO_Init__Fv);
#ifdef SKIP_ASM
// 98%: the same code. Emitted for the statics of ui/overlaycolours.h; splat leaves the address of the third
// as raw numbers in retail's listing, which the checker can't pair with OverlayYellow.
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("sound/bxaudio", func_00204348__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00204348()
{
    Unknown8BB38 = 0;
    Unknown8BB3C = 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00204368__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_00204368(int value)
{
    UnknownA4218 = value;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00204378__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_00204378()
{
    return Unknown8BB6C;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00204390__8cBXAudio);
#ifdef SKIP_ASM
int* cBXAudio::func_00204390()
{
    return &Unknown8B6D4;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002043A0__8cBXAudio);
#ifdef SKIP_ASM
float* cBXAudio::func_002043A0()
{
    return &Unknown8B6E4;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002043B0__8cBXAudio);
#ifdef SKIP_ASM
float* cBXAudio::func_002043B0()
{
    return &Unknown8B6E0;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002043C0__8cBXAudio);
#ifdef SKIP_ASM
float* cBXAudio::func_002043C0()
{
    return &Unknown8B6DC;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002043D0__8cBXAudio);
#ifdef SKIP_ASM
float* cBXAudio::func_002043D0()
{
    return &Unknown8B6D8;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002043E0__8cBXAudio);
#ifdef SKIP_ASM
float cBXAudio::func_002043E0()
{
    return Unknown8B6E4;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002043F8__8cBXAudio);
#ifdef SKIP_ASM
float cBXAudio::func_002043F8()
{
    return Unknown8B6E0;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00204410__8cBXAudio);
#ifdef SKIP_ASM
float cBXAudio::func_00204410()
{
    return Unknown8B6DC;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00204428__8cBXAudio);
#ifdef SKIP_ASM
float cBXAudio::func_00204428()
{
    return Unknown8B6D8;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00204440__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_00204440()
{
    return Unknown8B6D4;
}
#endif

INCLUDE_ASM("sound/bxaudio", SndRand__8cBXAudio);
#ifdef SKIP_ASM
unsigned int cBXAudio::SndRand()
{
    return BXrand();
}
#endif

INCLUDE_ASM("sound/bxaudio", _$_15tAudioUnknown50);
#ifdef SKIP_ASM
tAudioUnknown50::~tAudioUnknown50()
{
    delete Unknown00;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002044C8);

INCLUDE_ASM("sound/bxaudio", func_00204520);

INCLUDE_ASM("sound/bxaudio", func_00204528__FPv);
#ifdef SKIP_ASM
// The same code as operator delete (the block goes back to the pool it lies in).
void func_00204528(void* block)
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

INCLUDE_ASM("sound/bxaudio", func_00204590__FPv);
#ifdef SKIP_ASM
// The same code as operator delete (the block goes back to the pool it lies in).
void func_00204590(void* block)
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
