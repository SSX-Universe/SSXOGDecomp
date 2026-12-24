#include "common.h"
#include "bx/appman.h"
#include "ai/ai.h"
#include "main/game.h"
#include "replay/replay.h"
#include "sound/bxaudio.h"
#include "sound/bxspeech.h"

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
void func_001EF968(int* p0, int* p1, int* p2, int* p3, int* p4, int p5, int p6, int* p7);
void func_001EF9F8(int p0);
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
void func_001EFE18();
void func_001EFE60();
void func_001EFEA8();
void func_001EFEF0();
void func_001EFF38();
void func_001EFF80();
void func_001EFFC8();
void func_001F0010(int* p0);
void func_001F0060();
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

// Descriptive name: the game's replay. An inline: retail keeps the pointer apart from the game's, as a function's
// result is.
static inline cReplay* getReplay()
{
    cGame* game = D_002852F8.Unknown730;
    ASSERT(game != 0);
    return game->Unknown40;
}

int func_001EF898();

INCLUDE_ASM("sound/bxspeech", func_001EF838);
#ifdef SKIP_ASM
void func_001EF838(int* p0, int* p1, int* p2)
{
    tSpeechEvent event;
    event.Data[0] = 0;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EF898__Fv);
#ifdef SKIP_ASM
// The speech library's number for the game's language (4 for the fourth, else 1).
int func_001EF898()
{
    switch (D_002852F8.Unknown10) {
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

INCLUDE_ASM("sound/bxspeech", func_001EF8F0__8cBXAudioii);
#ifdef SKIP_ASM
// Sends event 0 with a value, a channel as a bit and the language, then plays what the speech library chose.
void cBXAudio::func_001EF8F0(int value, int channel)
{
    int mask = 1 << channel;
    int language = func_001EF898();
    func_001EF838(&value, &mask, &language);
    func_002094C8();
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EF940__Fii);
#ifdef SKIP_ASM
void func_001EF940(int unused, int channel)
{
    D_002C56E8->func_001EF8F0(0x100, channel);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EF950__Fii);
#ifdef SKIP_ASM
void func_001EF950(int unused, int channel)
{
    D_002C56E8->func_001EF8F0(0x200, channel);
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
void func_001EF968(int* p0, int* p1, int* p2, int* p3, int* p4, int p5, int p6, int* p7)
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
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EF9F8);
#ifdef SKIP_ASM
void func_001EF9F8(int p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x10;
    event.Data[1] = p0;
    func_002407D0(&event);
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
    func_002407D0(&event);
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
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFB20);
#ifdef SKIP_ASM
void func_001EFB20()
{
    tSpeechEvent event;
    event.Data[0] = 0x1A;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFB68);
#ifdef SKIP_ASM
void func_001EFB68()
{
    tSpeechEvent event;
    event.Data[0] = 0x1B;
    func_002407D0(&event);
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
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFC20);
#ifdef SKIP_ASM
void func_001EFC20()
{
    tSpeechEvent event;
    event.Data[0] = 0x1E;
    func_002407D0(&event);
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
    func_002407D0(&event);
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
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFD38);
#ifdef SKIP_ASM
void func_001EFD38()
{
    tSpeechEvent event;
    event.Data[0] = 0x21;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFD80);
#ifdef SKIP_ASM
void func_001EFD80()
{
    tSpeechEvent event;
    event.Data[0] = 0x2A;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFDC8);
#ifdef SKIP_ASM
void func_001EFDC8(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x2B;
    event.Data[1] = *p0;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFE18);
#ifdef SKIP_ASM
void func_001EFE18()
{
    tSpeechEvent event;
    event.Data[0] = 0x2C;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFE60);
#ifdef SKIP_ASM
void func_001EFE60()
{
    tSpeechEvent event;
    event.Data[0] = 0x2D;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFEA8);
#ifdef SKIP_ASM
void func_001EFEA8()
{
    tSpeechEvent event;
    event.Data[0] = 0x2E;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFEF0);
#ifdef SKIP_ASM
void func_001EFEF0()
{
    tSpeechEvent event;
    event.Data[0] = 0x2F;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFF38);
#ifdef SKIP_ASM
void func_001EFF38()
{
    tSpeechEvent event;
    event.Data[0] = 0x30;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFF80);
#ifdef SKIP_ASM
void func_001EFF80()
{
    tSpeechEvent event;
    event.Data[0] = 0x31;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFFC8);
#ifdef SKIP_ASM
void func_001EFFC8()
{
    tSpeechEvent event;
    event.Data[0] = 0x32;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0010);
#ifdef SKIP_ASM
void func_001F0010(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x33;
    event.Data[1] = *p0;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0060);
#ifdef SKIP_ASM
void func_001F0060()
{
    tSpeechEvent event;
    event.Data[0] = 0x34;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F00A8);
#ifdef SKIP_ASM
void func_001F00A8()
{
    tSpeechEvent event;
    event.Data[0] = 0x35;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F00F0);
#ifdef SKIP_ASM
void func_001F00F0()
{
    tSpeechEvent event;
    event.Data[0] = 0x36;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0138);
#ifdef SKIP_ASM
void func_001F0138()
{
    tSpeechEvent event;
    event.Data[0] = 0x37;
    func_002407D0(&event);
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
    func_002407D0(&event);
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
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0230);
#ifdef SKIP_ASM
void func_001F0230(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x3A;
    event.Data[1] = *p0;
    func_002407D0(&event);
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
    func_002407D0(&event);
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
    func_002407D0(&event);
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
    func_002407D0(&event);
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
    func_002407D0(&event);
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
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0448);
#ifdef SKIP_ASM
void func_001F0448()
{
    tSpeechEvent event;
    event.Data[0] = 0x41;
    func_002407D0(&event);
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
    func_002407D0(&event);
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
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0540);
#ifdef SKIP_ASM
void func_001F0540(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x46;
    event.Data[1] = *p0;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0590);
#ifdef SKIP_ASM
void func_001F0590(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x47;
    event.Data[1] = *p0;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F05E0);
#ifdef SKIP_ASM
void func_001F05E0(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x48;
    event.Data[1] = *p0;
    func_002407D0(&event);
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
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0688);
#ifdef SKIP_ASM
void func_001F0688(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6001;
    event.Data[1] = *p0;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F06D8);
#ifdef SKIP_ASM
void func_001F06D8(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6002;
    event.Data[1] = *p0;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0728);
#ifdef SKIP_ASM
void func_001F0728(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6003;
    event.Data[1] = *p0;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0778);
#ifdef SKIP_ASM
void func_001F0778(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6004;
    event.Data[1] = *p0;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F07C8);
#ifdef SKIP_ASM
void func_001F07C8(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6005;
    event.Data[1] = *p0;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0818);
#ifdef SKIP_ASM
void func_001F0818(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6006;
    event.Data[1] = *p0;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0868);
#ifdef SKIP_ASM
void func_001F0868(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6008;
    event.Data[1] = *p0;
    func_002407D0(&event);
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
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0918);
#ifdef SKIP_ASM
void func_001F0918(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x8000;
    event.Data[1] = *p0;
    func_002407D0(&event);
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
    func_002407D0(&event);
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
    func_002407D0(&event);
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
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0A80);
#ifdef SKIP_ASM
void func_001F0A80(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x8004;
    event.Data[1] = *p0;
    func_002407D0(&event);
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
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0B28);

INCLUDE_ASM("sound/bxspeech", func_001F1460);

INCLUDE_ASM("sound/bxspeech", func_001F1550);

INCLUDE_ASM("sound/bxspeech", func_001F1608);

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

INCLUDE_ASM("sound/bxspeech", func_001F1760__8cBXAudio);

INCLUDE_ASM("sound/bxspeech", func_001F1910);

INCLUDE_ASM("sound/bxspeech", func_001F19D0);

INCLUDE_ASM("sound/bxspeech", func_001F1A90__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_001F1A90(cBoarder* rider)
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        if (rider->Unknown41C == 1 && rider == GetFocusRider()) {
            func_001EFE18();
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F1AF8__Fv);
#ifdef SKIP_ASM
cReplay* func_001F1AF8()
{
    return D_002852F8.Unknown730->Unknown40;
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F1B08__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_001F1B08(cBoarder* rider)
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        if (rider->Unknown41C == 1 && rider == GetFocusRider()) {
            func_001EFEA8();
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F1B70__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_001F1B70(cBoarder* rider)
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        int value = 1;
        func_001F0540(&value);
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F1BB8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_001F1BB8()
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        int value = 2;
        func_001F0010(&value);
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F1C00__8cBXAudioP8cBoarder);

INCLUDE_ASM("sound/bxspeech", func_001F1E28__8cBXAudioP8cBoarder);

INCLUDE_ASM("sound/bxspeech", func_001F2050);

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
    return D_002852F8.Unknown730->Unknown40;
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F2118__Fv);
#ifdef SKIP_ASM
cReplay* func_001F2118()
{
    return D_002852F8.Unknown730->Unknown40;
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F2128__Fv);
#ifdef SKIP_ASM
cReplay* func_001F2128()
{
    return D_002852F8.Unknown730->Unknown40;
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F2138__Fv);
#ifdef SKIP_ASM
// The speech library's number for the game's language in the announcer's events (2 for the fourth, else 1).
int func_001F2138()
{
    switch (D_002852F8.Unknown10) {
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

INCLUDE_ASM("sound/bxspeech", func_001F2190);

INCLUDE_ASM("sound/bxspeech", func_001F24D8);

INCLUDE_ASM("sound/bxspeech", func_001F2550__8cBXAudioP8cBoarderf);

INCLUDE_ASM("sound/bxspeech", func_001F2610__8cBXAudioP8cBoarder);

INCLUDE_ASM("sound/bxspeech", func_001F26A0);

INCLUDE_ASM("sound/bxspeech", func_001F2730__8cBXAudioP8cBoarder);

INCLUDE_ASM("sound/bxspeech", func_001F27C0);

INCLUDE_ASM("sound/bxspeech", func_001F2850);

INCLUDE_ASM("sound/bxspeech", func_001F28D0);

INCLUDE_ASM("sound/bxspeech", func_001F2978);

INCLUDE_ASM("sound/bxspeech", _GLOBAL_$I$func_001EF838);
#ifdef SKIP_ASM
// Emitted for the statics of ui/overlaycolours.h (as sound/bxaudio's is: splat leaves the address of the third
// as raw numbers in retail's listing, which the checker can't pair with OverlayYellow).
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("sound/bxspeech", func_001F2A78);
