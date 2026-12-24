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
struct tSpeechGameData1278 {
    /* 0x000 */ char Unknown000[0x274];
    /* 0x274 */ int Track;
    /* 0x278 */ int Mode;

    int getTrack() const { return Track; }
    int getMode() const { return Mode; }
};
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
extern "C" int func_00154078(tAudioGameData* data);

// What the rider keeps at 0x394 (ai/boarderstate.h declares it as another type).
struct tSpeechRiderInfo {
    /* 0x00 */ char Unknown00[0x4C];
    /* 0x4C */ unsigned char Unknown4C; // which character the rider is
};

// Descriptive name: the game's replay (as in sound/bxspeech).
static inline cReplay* getReplay()
{
    cGame* game = D_002852F8.getGame();
    cReplay* replay = game->Unknown40;
    ASSERT(game != 0);
    return replay;
}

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
#ifdef SKIP_ASM
void cBXAudio::func_001F2DD8()
{
    switch (D_0027A598.getMode()) {
    case 0:
    case 2:
    case 4: {
        int tracks = 0;
        int places = 0;
        int events = 0;
        tracks |= func_001F2D78(D_0027A598.getTrack());
        switch (func_00154078(&D_0027A598)) {
        case 0:
        case 1:
            places |= 1;
            break;
        case 2:
        case 3:
            places |= 2;
            break;
        default:
            places |= 1;
            break;
        }
        switch (D_0027A598.getTrack()) {
        case 0:
            events |= 4;
            break;
        case 1:
            events |= 0x10;
            break;
        case 2:
            events |= 8;
            break;
        case 3:
            events |= 0x800;
            break;
        case 4:
            events |= 1;
            break;
        case 5:
            events |= 0x20;
            break;
        case 6:
            events |= 0x40;
            break;
        case 7:
            events |= 0x800;
            break;
        case 8:
            events |= 2;
            break;
        case 9:
            events |= 0x800;
            break;
        case 10:
            events |= 0x200;
            break;
        }
        events |= 0xC00;
        func_001F2B68(&tracks, &places, &events);
        break;
    }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F2AB0", func_001F2F68__8cBXAudio);
#ifdef SKIP_ASM
// Descriptive name. An inline: retail forms the object's address and then the part's.
static inline tSpeechGameData1278& getCourse(tAudioGameData& data)
{
    return *reinterpret_cast<tSpeechGameData1278*>(&data.Unknown0000[0x1278]);
}
void cBXAudio::func_001F2F68()
{
    if (getCourse(D_0027A598).getMode() == 4) {
        int tracks = 0;
        int places = 0;
        int position = 0;
        tracks |= func_001F2D78(getCourse(D_0027A598).getTrack());
        int place = func_00154078(&D_0027A598);
        switch (place) {
        case 0:
        case 1:
            places |= 1;
            break;
        case 2:
        case 3:
            places |= 2;
            break;
        }
        switch (place) {
        case 0:
            position |= 1;
            break;
        case 1:
            position |= 2;
            break;
        case 2:
            position |= 4;
            break;
        case 3:
            position |= 8;
            break;
        }
        func_001F2AB0(&tracks, &places, &position);
    }
}
#endif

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

INCLUDE_ASM("_Unknown/tu_001F2AB0", func_001F30F0__8cBXAudioi);
#ifdef SKIP_ASM
// 80%: retail forms D_002852F8's address for each read of the game, and tests kind 10 and 11 in another block order
void cBXAudio::func_001F30F0(int kind)
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        if (D_002852F8.getGame()->Unknown1C->getNumRiders() != 1) {
            int tracks = 0;
            int kinds = 0;
            int events = 0;
            int surfaces = 0;
            tracks |= func_001F2D78(D_0027A598.getTrack());
            if (kind == 10) {
                kinds |= 4;
            } else if (kind == 11) {
                kinds |= 9;
            }
            cBoarder* rider = GetFocusRider();
            int character = reinterpret_cast<tSpeechRiderInfo*>(rider->Unknown464)->Unknown4C;
            events |= 2;
            switch (rider->Unknown110) {
            case 0:
                surfaces |= 1;
                break;
            case 1:
                surfaces |= 2;
                break;
            case 2:
                surfaces |= 4;
                break;
            case 3:
                surfaces |= 8;
                break;
            case 4:
                surfaces |= 0x2000;
                break;
            case 5:
                surfaces |= 0x4000;
                break;
            case 7:
                surfaces |= 0x10;
                break;
            }
            func_001F2D00(&tracks, &kinds, character, &events, &surfaces);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F2AB0", _GLOBAL_$I$func_001F2AB0);
#ifdef SKIP_ASM
// Emitted for the statics of ui/overlaycolours.h (as sound/bxaudio's is: splat leaves the address of the third
// as raw numbers in retail's listing, which the checker can't pair with OverlayYellow).
#include "ui/overlaycolours.h"
#endif
