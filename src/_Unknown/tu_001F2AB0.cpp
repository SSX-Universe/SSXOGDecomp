#include "common.h"
#include "bx/appman.h"
#include "ai/ai.h"
#include "main/game.h"
#include "replay/replay.h"
#include "sound/bxaudio.h"
#include "sound/bxspeech.h"

// A file of its own between sound/bxspeech and sound/asyncsys (the name isn't known): bxspeech's static
// initialiser and tail inline end at 0x1F2AB0, and this file's static initialiser is at 0x1F3258. It has seven
// more event functions for the speech library and four members of cBXAudio that send them.

// The game's settings object (see sound/bxaudio.cpp).
struct tAudioGameData {
    /* 0x0000 */ char Unknown0000[0x14EC];
    /* 0x14EC */ int Track;
    /* 0x14F0 */ int Mode;

    int getTrack() const { return Track; }
    int getMode() const { return Mode; }
};
extern tAudioGameData D_0027A598;

// The event functions take their values by address, as generated C code does; they keep C names here.
extern "C" {
void func_001F2AB0(int* p0, int* p1, int* p2);
void func_001F2B18(int* p0);
void func_001F2B68(int* p0, int* p1, int* p2);
void func_001F2BD0(int* p0, int* p1, int* p2, int* p3);
void func_001F2C40(int* p0, int* p1, int* p2);
void func_001F2CA8(int* p0, int* p1);
void func_001F2D00(int* p0, int* p1, int p2, int* p3, int* p4);
}

int func_001F2D78(int value);

INCLUDE_ASM("_Unknown/tu_001F2AB0", func_001F2AB0);
#ifdef SKIP_ASM
void func_001F2AB0(int* p0, int* p1, int* p2)
{
    tSpeechEvent event;
    event.Data[0] = 0x400C;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("_Unknown/tu_001F2AB0", func_001F2B18);
#ifdef SKIP_ASM
void func_001F2B18(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x400D;
    event.Data[1] = *p0;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("_Unknown/tu_001F2AB0", func_001F2B68);
#ifdef SKIP_ASM
void func_001F2B68(int* p0, int* p1, int* p2)
{
    tSpeechEvent event;
    event.Data[0] = 0x400E;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("_Unknown/tu_001F2AB0", func_001F2BD0);
#ifdef SKIP_ASM
void func_001F2BD0(int* p0, int* p1, int* p2, int* p3)
{
    tSpeechEvent event;
    event.Data[0] = 0x4014;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    event.Data[4] = *p3;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("_Unknown/tu_001F2AB0", func_001F2C40);
#ifdef SKIP_ASM
void func_001F2C40(int* p0, int* p1, int* p2)
{
    tSpeechEvent event;
    event.Data[0] = 0x4017;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("_Unknown/tu_001F2AB0", func_001F2CA8);
#ifdef SKIP_ASM
void func_001F2CA8(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x4018;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("_Unknown/tu_001F2AB0", func_001F2D00);
#ifdef SKIP_ASM
void func_001F2D00(int* p0, int* p1, int p2, int* p3, int* p4)
{
    tSpeechEvent event;
    event.Data[0] = 0x4019;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = p2;
    event.Data[4] = *p3;
    event.Data[5] = *p4;
    func_002407D0(&event);
}
#endif

INCLUDE_ASM("_Unknown/tu_001F2AB0", func_001F2D78__Fi);
#ifdef SKIP_ASM
// The speech library's bit for a track.
int func_001F2D78(int value)
{
    switch (value) {
    case 0:
        return 0x40;
    case 5:
        return 0x80;
    case 4:
        return 0x100;
    case 1:
        return 1;
    case 3:
    case 6:
    case 7:
    case 9:
    case 10:
        return 0x10;
    case 8:
        return 4;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001F2AB0", func_001F2DD8__8cBXAudio);

INCLUDE_ASM("_Unknown/tu_001F2AB0", func_001F2F68__8cBXAudio);

INCLUDE_ASM("_Unknown/tu_001F2AB0", func_001F3078__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_001F3078()
{
    switch (D_0027A598.getMode()) {
    case 0:
    case 2:
    case 4: {
        int tracks = 0;
        tracks |= func_001F2D78(D_0027A598.getTrack());
        func_001F2B18(&tracks);
        break;
    }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F2AB0", func_001F30F0);

INCLUDE_ASM("_Unknown/tu_001F2AB0", _GLOBAL_$I$func_001F2AB0);
#ifdef SKIP_ASM
// Emitted for the statics of ui/overlaycolours.h (as sound/bxaudio's is: splat leaves the address of the third
// as raw numbers in retail's listing, which the checker can't pair with OverlayYellow).
#include "ui/overlaycolours.h"
#endif
