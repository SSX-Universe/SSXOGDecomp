#include "common.h"
#include "bx/appman.h"
#include "ai/ai.h"
#include "main/game.h"
#include "replay/replay.h"
#include "sound/bxaudio.h"
#include "sound/bxspeech.h"

int getShowoffMedal(int value, int track); // main/raceprogress

// The riders' and the announcer's speech: the events the speech library takes, and the members of cBXAudio that
// send them. The unit's bounds: it starts after the copies of operator delete that end the file before it
// (0x1EF768 and 0x1EF7D0) and ends with its static initialiser (0x1F2A20) and one tail inline (0x1F2A78); its
// name is in the assertions of 0x1F28D0 and 0x1F2978. The event functions at its start (0x1EF968-0x1F0B28) may
// be a generated C file of their own: nothing marks a file's end between them and the code that calls them.
//
// SSX Tricky's speech (_Unknown/tu_002307F0) is another implementation: nothing here was ported from it.

// The event functions take their values by address, as generated C code does; they keep C names here.
extern "C" {
void func_001EF838(int* p0, int* p1, int* p2);
int func_001EF968(int* p0, int* p1, int* p2, int* p3, int* p4, int p5, int p6, int* p7);
int func_001EF9F8(int p0);
void func_001EFA48(int* p0, int* p1, int* p2);
void func_001EFAB0(int* p0, int* p1, int* p2, int* p3);
void func_001EFB20();
void func_001EFB68();
void func_001EFBB0(int* p0, int* p1, int* p2, int* p3);
void func_001EFC20();
void func_001EFC68(int* p0, int* p1, int* p2);
void func_001EFCD0(int* p0, int* p1, int* p2);
void func_001EFD38();
void func_001EFD80();
void func_001EFDC8(int* p0);
int func_001EFE18();
void func_001EFE60();
int func_001EFEA8();
void func_001EFEF0();
void func_001EFF38();
void func_001EFF80();
void func_001EFFC8();
void func_001F0010(int* p0);
int func_001F0060();
void func_001F00A8();
void func_001F00F0();
void func_001F0138();
void func_001F0180(int* p0, int* p1);
void func_001F01D8(int* p0, int* p1);
void func_001F0230(int* p0);
void func_001F0280(int* p0, int* p1);
void func_001F02D8(int* p0, int* p1, int* p2);
void func_001F0340(int* p0, int* p1);
void func_001F0398(int* p0, int* p1);
void func_001F03F0(int* p0, int* p1);
void func_001F0448();
void func_001F0490(int* p0, int* p1);
void func_001F04E8(int* p0, int* p1);
void func_001F0540(int* p0);
void func_001F0590(int* p0);
void func_001F05E0(int* p0);
void func_001F0630(int* p0, int* p1);
void func_001F0688(int* p0);
void func_001F06D8(int* p0);
void func_001F0728(int* p0);
void func_001F0778(int* p0);
void func_001F07C8(int* p0);
void func_001F0818(int* p0);
void func_001F0868(int* p0);
void func_001F08B8(int p0, int* p1);
void func_001F0918(int* p0);
void func_001F0968(int* p0, int* p1);
void func_001F09C0(int* p0, int* p1);
void func_001F0A18(int* p0, int* p1, int* p2);
void func_001F0A80(int* p0);
void func_001F0AD0(int* p0, int* p1);
}

// The game's settings object (see sound/bxaudio.cpp). The track and the mode are reached through the object at 0x1278
// in most of this file's functions.
#include "main/gametable.h"
extern cGameData gGameData;

// A list the game keeps (unnamed): SayResultsScreen sends an event for each kind in it.
struct tSpeechUnknown27E9A8 {
    /* 0x0 */ int Unknown00;
    /* 0x4 */ unsigned int Unknown04; // the kind
    /* 0x8 */ int Unknown08;
};
extern tSpeechUnknown27E9A8 gNews[];
extern int gNumNews; // how many entries gNews has

// What the rider keeps at 0x394 (ai/boarderstate.h declares it as another type).
struct tSpeechRiderInfo {
    /* 0x00 */ char Unknown00[0x4C];
    /* 0x4C */ unsigned char Unknown4C; // which character the rider is
};

extern "C" {
void func_001F1460(int* flags, int place, int track, int mode);
void func_001F1550(int* flags, int place, int track, int mode);
void func_001F1608(int* flags, int track);
void SetRankingBits(int* flags, int surface, int kind);
int getSpeakerRiderBit(cBoarder* rider);
int func_001F28D0(int value);
int func_001F2978(int value);
}
void bxLogPrint(const char* format, ...); // a print (unnamed)

// Descriptive name: the speech library's number for the game's language in SayLessonLine.
static inline int getSpeechLanguage()
{
    switch (D_002852F8.Language) {
    case 1:
        return 4;
    case 0:
    case 2:
    case 3:
        return 1;
    }
    return 1;
}

// Descriptive name: the game's replay. An inline: retail keeps the pointer apart from the game's, as a function's
// result is.
static inline cReplay* getReplay()
{
    cGame* game = D_002852F8.getGame();
    cReplay* replay = game->Replay;
    ASSERT(game != 0);
    return replay;
}

int getSpeechLanguageId();

INCLUDE_ASM("sound/bxspeech", func_001EF838);
#ifdef SKIP_ASM
void func_001EF838(int* p0, int* p1, int* p2)
{
    tSpeechEvent event;
    event.Data[0] = 0;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", getSpeechLanguageId__Fv);
#ifdef SKIP_ASM
// The speech library's number for the game's language (4 for the fourth, else 1).
int getSpeechLanguageId()
{
    switch (D_002852F8.Language) {
    case 0:
        return 1;
    case 2:
        return 1;
    case 3:
        return 4;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/bxspeech", SayFrontEndLine__8cBXAudioii);
#ifdef SKIP_ASM
// 80.00%: checked against the assembly; the behaviour is the same; retail stores the language in the delay slot of the
// call to func_001EF838
// Sends event 0 with a value, a channel as a bit and the language, then plays what the speech library chose.
void cBXAudio::SayFrontEndLine(int value, int channel)
{
    int mask = 1 << channel;
    int language = getSpeechLanguageId();
    func_001EF838(&value, &mask, &language);
    SPEECH_Update();
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EF940__FP8cBXAudioi);
#ifdef SKIP_ASM
void func_001EF940(cBXAudio* unused, int channel)
{
    gpBXAudio->SayFrontEndLine(0x100, channel);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EF950__FP8cBXAudioi);
#ifdef SKIP_ASM
void func_001EF950(cBXAudio* unused, int channel)
{
    gpBXAudio->SayFrontEndLine(0x200, channel);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EF960__Fv);
#ifdef SKIP_ASM
void func_001EF960()
{
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EF968);
#ifdef SKIP_ASM
int func_001EF968(int* p0, int* p1, int* p2, int* p3, int* p4, int p5, int p6, int* p7)
{
    tSpeechEvent event;
    event.Data[0] = 0xF;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    event.Data[4] = *p3;
    event.Data[5] = *p4;
    event.Data[6] = p5;
    event.Data[7] = p6;
    event.Data[8] = *p7;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EF9F8);
#ifdef SKIP_ASM
int func_001EF9F8(int p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x10;
    event.Data[1] = p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFA48);
#ifdef SKIP_ASM
void func_001EFA48(int* p0, int* p1, int* p2)
{
    tSpeechEvent event;
    event.Data[0] = 0x12;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFAB0);
#ifdef SKIP_ASM
void func_001EFAB0(int* p0, int* p1, int* p2, int* p3)
{
    tSpeechEvent event;
    event.Data[0] = 0x13;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    event.Data[4] = *p3;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFB20);
#ifdef SKIP_ASM
void func_001EFB20()
{
    tSpeechEvent event;
    event.Data[0] = 0x1A;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFB68);
#ifdef SKIP_ASM
void func_001EFB68()
{
    tSpeechEvent event;
    event.Data[0] = 0x1B;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFBB0);
#ifdef SKIP_ASM
void func_001EFBB0(int* p0, int* p1, int* p2, int* p3)
{
    tSpeechEvent event;
    event.Data[0] = 0x1C;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    event.Data[4] = *p3;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFC20);
#ifdef SKIP_ASM
void func_001EFC20()
{
    tSpeechEvent event;
    event.Data[0] = 0x1E;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFC68);
#ifdef SKIP_ASM
void func_001EFC68(int* p0, int* p1, int* p2)
{
    tSpeechEvent event;
    event.Data[0] = 0x1F;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFCD0);
#ifdef SKIP_ASM
void func_001EFCD0(int* p0, int* p1, int* p2)
{
    tSpeechEvent event;
    event.Data[0] = 0x20;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFD38);
#ifdef SKIP_ASM
void func_001EFD38()
{
    tSpeechEvent event;
    event.Data[0] = 0x21;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFD80);
#ifdef SKIP_ASM
void func_001EFD80()
{
    tSpeechEvent event;
    event.Data[0] = 0x2A;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFDC8);
#ifdef SKIP_ASM
void func_001EFDC8(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x2B;
    event.Data[1] = *p0;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFE18);
#ifdef SKIP_ASM
int func_001EFE18()
{
    tSpeechEvent event;
    event.Data[0] = 0x2C;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFE60);
#ifdef SKIP_ASM
void func_001EFE60()
{
    tSpeechEvent event;
    event.Data[0] = 0x2D;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFEA8);
#ifdef SKIP_ASM
int func_001EFEA8()
{
    tSpeechEvent event;
    event.Data[0] = 0x2E;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFEF0);
#ifdef SKIP_ASM
void func_001EFEF0()
{
    tSpeechEvent event;
    event.Data[0] = 0x2F;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFF38);
#ifdef SKIP_ASM
void func_001EFF38()
{
    tSpeechEvent event;
    event.Data[0] = 0x30;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFF80);
#ifdef SKIP_ASM
void func_001EFF80()
{
    tSpeechEvent event;
    event.Data[0] = 0x31;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFFC8);
#ifdef SKIP_ASM
void func_001EFFC8()
{
    tSpeechEvent event;
    event.Data[0] = 0x32;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0010);
#ifdef SKIP_ASM
void func_001F0010(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x33;
    event.Data[1] = *p0;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0060);
#ifdef SKIP_ASM
int func_001F0060()
{
    tSpeechEvent event;
    event.Data[0] = 0x34;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F00A8);
#ifdef SKIP_ASM
void func_001F00A8()
{
    tSpeechEvent event;
    event.Data[0] = 0x35;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F00F0);
#ifdef SKIP_ASM
void func_001F00F0()
{
    tSpeechEvent event;
    event.Data[0] = 0x36;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0138);
#ifdef SKIP_ASM
void func_001F0138()
{
    tSpeechEvent event;
    event.Data[0] = 0x37;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0180);
#ifdef SKIP_ASM
void func_001F0180(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x38;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F01D8);
#ifdef SKIP_ASM
void func_001F01D8(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x39;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0230);
#ifdef SKIP_ASM
void func_001F0230(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x3A;
    event.Data[1] = *p0;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0280);
#ifdef SKIP_ASM
void func_001F0280(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x3B;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F02D8);
#ifdef SKIP_ASM
void func_001F02D8(int* p0, int* p1, int* p2)
{
    tSpeechEvent event;
    event.Data[0] = 0x3D;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0340);
#ifdef SKIP_ASM
void func_001F0340(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x3E;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0398);
#ifdef SKIP_ASM
void func_001F0398(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x3F;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F03F0);
#ifdef SKIP_ASM
void func_001F03F0(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x40;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0448);
#ifdef SKIP_ASM
void func_001F0448()
{
    tSpeechEvent event;
    event.Data[0] = 0x41;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0490);
#ifdef SKIP_ASM
void func_001F0490(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x43;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F04E8);
#ifdef SKIP_ASM
void func_001F04E8(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x44;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0540);
#ifdef SKIP_ASM
void func_001F0540(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x46;
    event.Data[1] = *p0;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0590);
#ifdef SKIP_ASM
void func_001F0590(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x47;
    event.Data[1] = *p0;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F05E0);
#ifdef SKIP_ASM
void func_001F05E0(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x48;
    event.Data[1] = *p0;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0630);
#ifdef SKIP_ASM
void func_001F0630(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x6000;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0688);
#ifdef SKIP_ASM
void func_001F0688(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6001;
    event.Data[1] = *p0;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F06D8);
#ifdef SKIP_ASM
void func_001F06D8(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6002;
    event.Data[1] = *p0;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0728);
#ifdef SKIP_ASM
void func_001F0728(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6003;
    event.Data[1] = *p0;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0778);
#ifdef SKIP_ASM
void func_001F0778(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6004;
    event.Data[1] = *p0;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F07C8);
#ifdef SKIP_ASM
void func_001F07C8(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6005;
    event.Data[1] = *p0;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0818);
#ifdef SKIP_ASM
void func_001F0818(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6006;
    event.Data[1] = *p0;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0868);
#ifdef SKIP_ASM
void func_001F0868(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6008;
    event.Data[1] = *p0;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F08B8);
#ifdef SKIP_ASM
void func_001F08B8(int p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x6009;
    event.Data[1] = p0;
    event.Data[2] = *p1;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0918);
#ifdef SKIP_ASM
void func_001F0918(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x8000;
    event.Data[1] = *p0;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0968);
#ifdef SKIP_ASM
void func_001F0968(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x8001;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F09C0);
#ifdef SKIP_ASM
void func_001F09C0(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x8002;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0A18);
#ifdef SKIP_ASM
void func_001F0A18(int* p0, int* p1, int* p2)
{
    tSpeechEvent event;
    event.Data[0] = 0x8003;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0A80);
#ifdef SKIP_ASM
void func_001F0A80(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x8004;
    event.Data[1] = *p0;
    iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0AD0);
#ifdef SKIP_ASM
void func_001F0AD0(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x8005;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    iSPCH_AddEvent(&event);
}
#endif

// What SayTrick is told about a rider's trick (unnamed): three numbers in the first word's bytes and two words
// of flags.
struct tSpeechTrick {
    union {
        unsigned char Unknown00[4];
        unsigned int Unknown00Flags;
    };
    /* 0x4 */ unsigned int Unknown04;
};

// What the AI manager keeps at 0x24 (ai/ai.h does not declare it yet).
struct tSpeechAIManager {
    /* 0x00 */ char Unknown00[0x24];
    /* 0x24 */ int Unknown24;
};

// Descriptive name: the announcer's number for a trick's second byte.
static inline int getTrickEventA(int id)
{
    switch (id) {
    case 0:
        return -1;
    case 53:
        return 0x1E;
    case 1:
    case 2:
        return 0xF;
    case 3:
    case 4:
        return 0x15;
    case 5:
    case 6:
        return 0x10;
    case 7:
    case 8:
        return 0x2C;
    case 9:
    case 10:
        return 0x19;
    case 11:
    case 12:
        return 7;
    case 13:
    case 14:
        return 0x11;
    case 15:
    case 16:
        return 4;
    case 17:
    case 18:
        return 0xA;
    case 19:
    case 20:
        return 0x12;
    case 21:
    case 22:
        return 0x13;
    case 23:
    case 24:
        return 5;
    case 25:
    case 26:
        return 3;
    case 27:
    case 28:
        return 1;
    case 29:
    case 30:
        return 0x16;
    case 31:
    case 32:
        return 0x17;
    case 33:
    case 34:
        return 0xB;
    case 35:
    case 36:
        return 9;
    case 37:
    case 38:
        return 0x68;
    case 39:
    case 40:
        return 0xC;
    case 41:
    case 42:
        return 0x18;
    case 43:
    case 44:
        return 8;
    case 45:
    case 46:
        return 6;
    case 47:
    case 48:
        return 0x14;
    case 49:
    case 50:
        return 0xE;
    case 51:
    case 52:
        return 2;
    }
    return -1;
}

// Descriptive name: the same for its first byte.
static inline int getTrickEventB(int id)
{
    switch (id) {
    case 0:
        return -1;
    case 1:
        return 0x67;
    case 2:
        return 0x69;
    case 3:
        return 0x6A;
    case 4:
        return 0x6B;
    case 5:
        return 0x6C;
    case 6:
        return 0x48;
    case 7:
        return 0x44;
    case 8:
        return 0x45;
    case 9:
        return 0x3A;
    case 10:
        return 0x46;
    case 11:
        return 0x49;
    case 12:
        return 0x24;
    case 13:
        return 0x3B;
    case 14:
        return 0x25;
    case 15:
        return 0x34;
    case 16:
        return 0x26;
    case 17:
        return 0x28;
    case 18:
        return 0x3C;
    case 19:
        return 0x2F;
    case 20:
        return 0x41;
    case 21:
        return 0x35;
    case 22:
        return 0x36;
    case 23:
        return 0x42;
    case 24:
        return 0x40;
    case 25:
        return 0x47;
    case 26:
        return 0x4E;
    case 27:
        return 0x4D;
    case 28:
        return 0x4C;
    case 29:
        return 0x4B;
    case 30:
        return 0x2A;
    case 31:
        return 0x27;
    case 32:
        return 0x4F;
    case 33:
        return 0x37;
    case 34:
        return 0x38;
    case 35:
        return 0x31;
    case 36:
        return 0x2E;
    case 37:
        return 0x30;
    case 38:
        return 0x3D;
    case 39:
        return 0x3F;
    case 40:
        return 0x3E;
    case 41:
        return 0x4A;
    case 42:
        return 0x43;
    case 43:
        return 0x29;
    case 44:
        return 0x6F;
    case 45:
        return 0x70;
    case 46:
        return 0x71;
    case 47:
        return 0x72;
    case 48:
        return 0x73;
    case 49:
        return 0x74;
    case 50:
        return 0x75;
    case 51:
        return 0x76;
    case 52:
        return 0x77;
    case 53:
        return 0x78;
    case 54:
        return 0x79;
    case 55:
        return 0x7A;
    case 56:
        return 0x7B;
    case 57:
        return 0x7C;
    case 58:
        return 0x7D;
    case 59:
        return 0x7E;
    case 60:
        return 0x7F;
    case 61:
        return 0x80;
    case 62:
        return 0x81;
    case 63:
        return 0x82;
    case 64:
        return 0x83;
    case 65:
        return 0x84;
    case 66:
        return 0x85;
    case 67:
        return 0x86;
    case 68:
        return 0x87;
    case 69:
        return 0x88;
    case 70:
        return 0x89;
    case 71:
        return 0x8A;
    case 72:
        return 0x8B;
    case 73:
        return 0x8C;
    case 74:
        return 0x8D;
    case 75:
        return 0x8E;
    case 76:
        return 0x8F;
    case 77:
        return 0x90;
    case 78:
        return 0x91;
    case 79:
        return 0x92;
    case 80:
        return 0x93;
    case 81:
        return 0x94;
    case 82:
        return 0x95;
    case 83:
        return 0x96;
    case 84:
        return 0x97;
    case 85:
        return 0x98;
    case 86:
        return 0x99;
    case 87:
        return 0x9A;
    case 88:
        return 0x9B;
    case 89:
        return 0x9C;
    case 90:
        return 0x9D;
    case 91:
        return 0x9E;
    case 92:
        return -1;
    }
    return -1;
}

INCLUDE_ASM("sound/bxspeech", SayTrick__8cBXAudioP12tSpeechTricki);
#ifdef SKIP_ASM
// 95.37%: checked against the assembly; the behaviour is the same; retail forms the address of D_002852F8 again for
// its second read of the game, and builds the first words of the event in another order; agrees with retail when run (600 trials, 52% covered).
void cBXAudio::SayTrick(tSpeechTrick* trick, int points)
{
    cReplay* replay = getReplay();
    if (replay != 0 && replay->AutoReplay != 0) {
        return;
    }
    if (Unknown8BB3C == 0) {
        return;
    }
    if (reinterpret_cast<tSpeechAIManager*>(D_002852F8.getGame()->AI)->Unknown24 == 5) {
        return;
    }
    int a = 4;
    int b = 2;
    int c = 2;
    int d;
    if (points < 0xABE) {
        d = 1;
    } else {
        d = 2;
    }
    func_001EFBB0(&a, &b, &c, &d);
    if (NumTrickNamesSaid != 0) {
        return;
    }

    int first = -1;
    int e5 = 0;
    int second = -1;
    unsigned int flags = trick->Unknown04;
    int e0 = 0;
    int e1 = 0;
    int e2 = 0;
    int e3 = 0;
    int e4 = 0;
    switch ((flags >> 16) & 0xF) {
    case 0:
        e1 = 2;
        break;
    case 1:
        e1 = 2;
        break;
    case 2:
        e1 = 1;
        break;
    case 3:
        e1 = 1;
        break;
    }
    unsigned int word = trick->Unknown00Flags;
    if ((flags & 0xF0F0) || (word & 0x0F000000) || (flags & 0xF00) || (word & 0xFFFF)) {
        switch ((flags >> 27) & 7) {
        case 1:
            e5 = 1;
            break;
        case 2:
            e5 = 2;
            break;
        case 0:
            break;
        }
        switch ((flags >> 12) & 0xF) {
        case 0:
            e1 = 2;
            break;
        case 1:
            e1 = 4;
            e5 |= 4;
            break;
        case 2:
            e1 = 1;
            e5 |= 4;
            break;
        case 3:
            e1 = 1;
            e5 |= 4;
            break;
        case 4:
            e1 = 1;
            e5 |= 4;
            break;
        }
        switch ((word >> 24) & 0xF) {
        case 0:
            e0 = 1;
            break;
        case 1:
            e0 = 2;
            break;
        case 2:
            e0 = 4;
            break;
        case 3:
            e0 = 8;
            break;
        case 4:
            e0 = 0x10;
            break;
        case 5:
            e0 = 0x20;
            break;
        case 6:
            e0 = 0x40;
            break;
        case 7:
            e0 = 0x80;
            break;
        case 8:
            e0 = 0x100;
            break;
        case 9:
            e0 = 0x200;
            break;
        case 10:
            e0 = 0x400;
            break;
        }
        switch ((flags >> 24) & 7) {
        case 0:
            e4 = 1;
            break;
        case 1:
            e4 = 2;
            break;
        case 2:
            e4 = 4;
            break;
        case 3:
            e4 = 8;
            break;
        }
        switch ((trick->Unknown04 >> 8) & 0xF) {
        case 0:
            break;
        case 1:
            e2 = 1;
            break;
        case 2:
            e2 = 2;
            break;
        case 3:
            e3 = 1;
            break;
        case 4:
            e3 = 2;
            break;
        }
        first = getTrickEventA(trick->Unknown00[1]);
        second = getTrickEventB(trick->Unknown00[0]);
        if (trick->Unknown00[0] == 0x5C) {
            second = 0x3D;
        }
        if (word & 0xF0000000) {
            switch (word >> 28) {
            case 0:
                e0 = 1;
                break;
            case 1:
                e0 = 2;
                break;
            case 2:
                e0 = 4;
                break;
            case 3:
                e0 = 8;
                break;
            case 4:
                e0 = 0x10;
                break;
            case 5:
                e0 = 0x20;
                break;
            case 6:
                e0 = 0x40;
                break;
            case 7:
                e0 = 0x80;
                break;
            case 8:
                e0 = 0x100;
                break;
            case 9:
                e0 = 0x200;
                break;
            case 10:
                e0 = 0x400;
                break;
            }
        }
        Unknown8BB3C = func_001EF968(&e0, &e1, &e2, &e3, &e4, first, second, &e5);
        if (Unknown8BB3C != 0) {
            NumTrickNamesSaid++;
            int id = trick->Unknown00[2];
            if (id != 0) {
                int event = getTrickEventA(id);
                if (event == -1) {
                    second = getTrickEventB(id);
                }
                func_001EF9F8(event);
            }
        }
    }
    if (!(trick->Unknown04 & 0xF00F)) {
        func_00200E98();
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F1460);
#ifdef SKIP_ASM
extern "C" void func_001F1460(int* flags, int place, int track, int mode)
{
    switch (mode) {
    case 2:
    case 4:
        switch (place) {
        case 1:
            *flags = 2;
            break;
        case 2:
            *flags = 4;
            break;
        case 3:
            if (track == 6) {
                *flags = 0x10;
            } else {
                *flags = 8;
            }
            break;
        default:
            *flags = 0;
            break;
        }
        if (mode == 4) {
            *flags |= 0x200;
        }
        break;
    case 3:
    case 5:
        if (track == 3) {
            *flags = 0x40;
        } else {
            *flags = 0x20;
        }
        if (mode == 5) {
            *flags |= 0x400;
        }
        break;
    default:
        *flags = 0;
        break;
    }
    *flags |= 1;
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F1550);
#ifdef SKIP_ASM
extern "C" void func_001F1550(int* flags, int place, int track, int mode)
{
    switch (mode) {
    case 4:
        switch (place) {
        case 1:
            *flags = 0x84;
            break;
        case 2:
            *flags = 0x88;
            break;
        case 3:
            *flags = 0;
            if (track == 4) {
                *flags = 0x10;
            } else if (track != 6) {
                *flags = 0x100;
            }
            break;
        default:
            *flags = 0;
            break;
        }
        break;
    case 5:
        *flags = 0;
        if (track == 4) {
            *flags = 0x40;
        } else if (track != 3) {
            *flags = 0x120;
        }
        break;
    default:
        *flags = 0;
        return;
    }
    *flags |= 0x400;
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F1608);
#ifdef SKIP_ASM
extern "C" void func_001F1608(int* flags, int track)
{
    switch (track) {
    case 0:
        *flags = 1;
        break;
    case 1:
        *flags = 4;
        break;
    case 3:
        *flags = 0x40;
        break;
    case 4:
        *flags = 0x10;
        break;
    case 5:
        *flags = 2;
        break;
    case 6:
        *flags = 0x20;
        break;
    case 8:
        *flags = 8;
        break;
    case 9:
        *flags = 0x80;
        break;
    default:
        *flags = 0;
        break;
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F1698__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_001F1698()
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        int a = 0;
        int b = 0;
        int c = 0;
        int d = 0;
        int e = 0;
        int f = 0;
        func_001EF968(&a, &b, &c, &d, &e, 0x1E, -1, &f);
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F1708__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_001F1708()
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        func_001EFB20();
        func_00200E98();
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayEventStart__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::SayEventStart()
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        int flags;
        int modeFlags;
        int trackFlags;
        int extra;
        switch (gGameData.Roster.Mode) {
        case 2:
            modeFlags = 2;
            extra = 1;
            break;
        case 3:
            modeFlags = 2;
            extra = 2;
            break;
        case 4:
            modeFlags = 4;
            extra = 1;
            break;
        case 5:
            modeFlags = 4;
            extra = 2;
            break;
        default:
            modeFlags = 0;
            extra = 0;
            break;
        }
        modeFlags |= 1;
        switch (gGameData.Roster.Track) {
        case 0:
            trackFlags = 1;
            break;
        case 5:
            trackFlags = 2;
            break;
        case 1:
            trackFlags = 4;
            break;
        case 8:
            trackFlags = 8;
            break;
        case 4:
            trackFlags = 0x10;
            break;
        case 6:
            trackFlags = 0x20;
            break;
        case 3:
            trackFlags = 0x40;
            break;
        case 9:
            trackFlags = 0x80;
            break;
        default:
            trackFlags = 0;
            break;
        }
        int place = func_00154078(&gGameData);
        func_001F1460(&flags, place, gGameData.Roster.getTrack(), gGameData.Roster.getMode());
        if (flags & 2) {
            func_001EFCD0(&modeFlags, &trackFlags, &extra);
        } else {
            func_001EFC68(&modeFlags, &extra, &flags);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SetRankingBits);
#ifdef SKIP_ASM
extern "C" void SetRankingBits(int* flags, int surface, int kind)
{
    int next = surface + 1;
    switch (kind) {
    case 0:
        *flags = 1;
        if (next == 6) {
            *flags = 0x101;
        }
        *flags |= 0x400000;
        break;
    case 1:
        *flags = 2;
        if (next == 1) {
            *flags = 0x22;
        }
        *flags |= 0x400000;
        break;
    case 2:
        *flags = 0x400004;
        break;
    case 3:
        *flags = 8;
        break;
    case 4:
        *flags = 0x2000;
        break;
    case 5:
        *flags = 0x4010;
        if (next == 1) {
            *flags = 0x4090;
        }
        break;
    default:
        *flags = 0;
        break;
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F19D0__8cBXAudioP8cBoarderii);
#ifdef SKIP_ASM
// 74.44%: checked against the assembly; the behaviour is the same; retail forms the address of D_002852F8 again for
// the second read of the game and keeps a second copy of the game's pointer
void cBXAudio::func_001F19D0(cBoarder* rider, int surface, int kind)
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        cGame* game = D_002852F8.getGame();
        if (game->AI->getNumRiders() >= 2 && rider->Driver == 1) {
            int flags;
            int player = 0;
            if (game->NumViews >= 2) {
                if (game->Views[0].Boarder == rider) {
                    player = 1;
                } else if (game->Views[1].Boarder == rider) {
                    player = 2;
                }
            }
            SetRankingBits(&flags, surface, kind);
            func_001F04E8(&flags, &player);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F1A90__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_001F1A90(cBoarder* rider)
{
    cReplay* replay = getReplay();
    if (replay != 0 && replay->AutoReplay != 0) {
        return;
    }
    if (rider->Driver == 1 && rider == GetFocusRider()) {
        func_001EFE18();
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F1AF8__Fv);
#ifdef SKIP_ASM
cReplay* func_001F1AF8()
{
    return D_002852F8.Game->Replay;
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F1B08__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_001F1B08(cBoarder* rider)
{
    cReplay* replay = getReplay();
    if (replay != 0 && replay->AutoReplay != 0) {
        return;
    }
    if (rider->Driver == 1 && rider == GetFocusRider()) {
        func_001EFEA8();
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayTurboUse__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayTurboUse(cBoarder* rider)
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        int value = 1;
        func_001F0540(&value);
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayTurboDeny__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::SayTurboDeny()
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        int value = 2;
        func_001F0010(&value);
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F1C00__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_001F1C00(cBoarder* rider)
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        if (rider->Driver == 1) {
            SFX_Begin(1, 0x73);
            OPTS_VolControl(&Unknown8B6E4);
            SFX_End();
            int value = 2;
            func_001F0590(&value);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F1E28__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_001F1E28(cBoarder* rider)
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        if (rider->Driver == 1) {
            SFX_Begin(1, 0x72);
            OPTS_VolControl(&Unknown8B6E4);
            SFX_End();
            int value = 1;
            func_001F05E0(&value);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F2050__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_001F2050()
{
    cReplay* replay = getReplay();
    if (replay != 0 && replay->AutoReplay != 0) {
        return;
    }
    if (gGameData.Roster.Mode == 3 || gGameData.Roster.Mode == 5) {
        func_001F0060();
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F20A8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_001F20A8()
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        func_001F00F0();
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F20D8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_001F20D8()
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        func_001F0138();
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F2108__Fv);
#ifdef SKIP_ASM
cReplay* func_001F2108()
{
    return D_002852F8.Game->Replay;
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F2118__Fv);
#ifdef SKIP_ASM
cReplay* func_001F2118()
{
    return D_002852F8.Game->Replay;
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F2128__Fv);
#ifdef SKIP_ASM
cReplay* func_001F2128()
{
    return D_002852F8.Game->Replay;
}
#endif

INCLUDE_ASM("sound/bxspeech", getAnnouncerLanguageId__Fv);
#ifdef SKIP_ASM
// The speech library's number for the game's language in the announcer's events (2 for the fourth, else 1).
int getAnnouncerLanguageId()
{
    switch (D_002852F8.Language) {
    case 0:
        return 1;
    case 2:
        return 1;
    case 3:
        return 2;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/bxspeech", SayResultsScreen__8cBXAudio);
#ifdef SKIP_ASM
// 85.75%: checked against the assembly; the behaviour is the same; the saved registers and the code of the kind test
// in the inner loop
// Descriptive name. An inline: retail forms the object's address and then the part's.
static inline tRaceRoster& getCourse(cGameData& data)
{
    return data.Roster;
}

void cBXAudio::SayResultsScreen()
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        int language = getAnnouncerLanguageId();
        int mode = getCourse(gGameData).getMode();
        switch (mode) {
        case 4:
        case 5: {
            int surface = GetFocusRider()->RaceRanking;
            if (mode == 5) {
                if (GetFocusRider()->FinishTime > 0.0f) {
                    switch (getShowoffMedal(gGameData.Results[0].Score, getCourse(gGameData).getTrack())) {
                    case 0:
                        surface = 0;
                        break;
                    case 1:
                        surface = 1;
                        break;
                    case 2:
                        surface = 2;
                        break;
                    default:
                        surface = 5;
                        break;
                    }
                } else {
                    surface = 5;
                }
            }
            int surfaceFlags;
            int flags;
            int otherFlags;
            SetRankingBits(&surfaceFlags, surface, surface);
            int place = func_00154078(&gGameData);
            func_001F1460(&flags, place, getCourse(gGameData).getTrack(), getCourse(gGameData).getMode());
            place = func_00154078(&gGameData);
            func_001F1550(&otherFlags, place, getCourse(gGameData).getTrack(), getCourse(gGameData).getMode());
            if (flags & 0x78) {
                func_001F0490(&surfaceFlags, &language);
                SPEECH_Play(0);
                int count = gNumNews;
                for (int i = 0; i < count; i++) {
                    int found = 0;
                    for (int j = 0; j < i; j++) {
                        unsigned int kind = gNews[i].Unknown04;
                        unsigned int other = gNews[j].Unknown04;
                        if (kind == other) {
                            found = 1;
                        }
                        if (kind < 3 && other < 3) {
                            found = 1;
                        }
                    }
                    if (!found) {
                        int event;
                        switch (gNews[i].Unknown04) {
                        case 0:
                        case 1:
                        case 2:
                            event = 8;
                            func_001F03F0(&event, &language);
                            int trackFlags;
                            func_001F1608(&trackFlags, gNews[i].Unknown08);
                            func_001F0398(&trackFlags, &language);
                            break;
                        case 3:
                            event = 0x10;
                            func_001F03F0(&event, &language);
                            break;
                        case 4:
                            event = 2;
                            func_001F03F0(&event, &language);
                            break;
                        case 5:
                            event = 4;
                            func_001F03F0(&event, &language);
                            break;
                        case 6:
                        case 7:
                            break;
                        }
                        SPEECH_Play(0);
                    }
                }
            }
            if (surface >= 3) {
                func_001F0340(&flags, &language);
            } else {
                func_001F02D8(&otherFlags, &surfaceFlags, &language);
            }
            SPEECH_Play(0);
            break;
        }
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", getSpeakerRiderBit);
#ifdef SKIP_ASM
extern "C" int getSpeakerRiderBit(cBoarder* rider)
{
    switch (reinterpret_cast<tSpeechRiderInfo*>(rider->Entry)->Unknown4C) {
    case 5:
        return 0x10;
    case 2:
        return 0x20;
    case 8:
        return 0x40;
    case 7:
        return 1;
    case 1:
        return 2;
    case 4:
        return 8;
    case 3:
        return 0x80;
    case 6:
        return 4;
    }
    return 0x100;
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F2550__8cBXAudioP8cBoarderf);
#ifdef SKIP_ASM
void cBXAudio::func_001F2550(cBoarder* rider, float force)
{
    if (rider->FinishTime < 0 && SPEECH_IsReady(1)) {
        int who = getSpeakerRiderBit(rider);
        if (CameraInRange(rider->Position, 20.0f)) {
            bxLogPrint("Boarder: %d in range. force = %f\n", who, force);
            SPEECH_SetPosition(1, static_cast<const t4vect*>(&rider->Position));
            func_001F06D8(&who);
            SPEECH_Play(1);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F2610__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_001F2610(cBoarder* rider)
{
    if (rider->FinishTime < 0 && SPEECH_IsReady(1)) {
        int who = getSpeakerRiderBit(rider);
        if (CameraInRange(rider->Position, 20.0f)) {
            SPEECH_SetPosition(1, static_cast<const t4vect*>(&rider->Position));
            func_001F0728(&who);
            SPEECH_Play(1);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F26A0__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_001F26A0(cBoarder* rider)
{
    if (rider->FinishTime < 0 && SPEECH_IsReady(1)) {
        int who = getSpeakerRiderBit(rider);
        if (CameraInRange(rider->Position, 20.0f)) {
            SPEECH_SetPosition(1, static_cast<const t4vect*>(&rider->Position));
            func_001F0778(&who);
            SPEECH_Play(1);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F2730__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_001F2730(cBoarder* rider)
{
    if (rider->FinishTime < 0 && SPEECH_IsReady(1)) {
        int who = getSpeakerRiderBit(rider);
        if (CameraInRange(rider->Position, 20.0f)) {
            SPEECH_SetPosition(1, static_cast<const t4vect*>(&rider->Position));
            func_001F07C8(&who);
            SPEECH_Play(1);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F27C0__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_001F27C0(cBoarder* rider)
{
    if (rider->FinishTime < 0 && SPEECH_IsReady(1)) {
        int who = getSpeakerRiderBit(rider);
        if (CameraInRange(rider->Position, 8.0f)) {
            SPEECH_SetPosition(1, static_cast<const t4vect*>(&rider->Position));
            func_001F0818(&who);
            SPEECH_Play(1);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayLessonLine__8cBXAudioi);
#ifdef SKIP_ASM
// 93.56%: checked against the assembly; the behaviour is the same; the order of the language switch's last two blocks
void cBXAudio::SayLessonLine(int speaker)
{
    int language = getSpeechLanguage();
    SPEECH_SetPosition(1, 0);
    func_001F08B8(speaker, &language);
    SPEECH_Play(1);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F28D0);
#ifdef SKIP_ASM
extern "C" int func_001F28D0(int value)
{
    switch (value) {
    case 0:
        return 1;
    case 1:
        return 2;
    case 2:
        return 4;
    case 3:
        return 0x20;
    }
    SoundSys->Unknown_2(0, "0", "source/sound/bxspeech.cpp", 0x4F1);
    return 0;
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F2978);
#ifdef SKIP_ASM
extern "C" int func_001F2978(int value)
{
    switch (value) {
    case 0:
        return 1;
    case 1:
        return 2;
    case 2:
        return 4;
    case 3:
        return 8;
    }
    SoundSys->Unknown_2(0, "0", "source/sound/bxspeech.cpp", 0x4FF);
    return 0;
}
#endif

INCLUDE_ASM("sound/bxspeech", _GLOBAL_$I$func_001EF838);
#ifdef SKIP_ASM
// Emitted for the statics of ui/overlaycolours.h (as sound/bxaudio's is: splat leaves the address of the third
// as raw numbers in retail's listing, which the checker can't pair with OverlayYellow).
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("sound/bxspeech", func_001F2A78);
#ifdef SKIP_ASM
// 71.43%: checked against the assembly; the behaviour is the same; retail's empty variadic function also saves the
// float argument registers (docs/notes/compiler_versions.md)
// An empty variadic function: retail saves the float argument registers too, which no compiler tried does
// (docs/notes/compiler_versions.md).
extern "C" void func_001F2A78(const char* format, ...)
{
}
#endif
