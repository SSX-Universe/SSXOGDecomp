#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/aiworld.h"
#include "bx/appman.h"
#include "bxassert.h"
#include "main/game.h"
#include "object/broadphasebox.h"
#include "main/lessonman.h"
#include "math/vector.h"
#include "object/objunknown346488.h"
#include "realmem.h"
#include "render/font.h"
#include "render/unknown295e90.h"
#include "replay/replay.h"
#include "sound/bxaudio.h"
#include "util/debugmenu.h"
#include "string.h"
#include "util/menu.h"

// The running game (SSX Tricky's _Unknown/tu_0017E0F8), written from this game's code.

extern cMenuSys D_0028ABE0;

// The options in the game's data (SSX Tricky's D_0032B390; main/gamedata there). Only what is used here.
struct tUnknown27A598Options {
    /* 0x000 */ char Unknown000[0x73C];
    /* 0x73C */ int Unknown73C;
    /* 0x740 */ char Unknown740[0x1C];
    /* 0x75C */ int Unknown75C;
    /* 0x760 */ float Unknown760;
};
struct tUnknown27A598 {
    /* 0x000 */ int Unknown000;
    /* 0x004 */ tUnknown27A598Options Options;
    /* 0x768 */ char Unknown768[0xEFC];
    /* 0x1664 */ int Unknown1664; // set when an option changes
    /* 0x1668 */ int Unknown1668;

    tUnknown27A598Options* getOptions() { return &Options; } // descriptive name
};
extern tUnknown27A598 D_0027A598;

extern "C" {
int func_001A3260(cOverlayMan* overlays) asm("func_001A3260__11cOverlayMan"); // not named yet, in a unit that is not split
void func_0015F258(cBxCamera* camera);
}

// What the function at 0x188F68's neighbours read of a rider (the class in ai/boarder.h has not this game's layout).
struct tUnknownRider {
    /* 0x0000 */ char Unknown0000[0x9C];
    /* 0x009C */ int Unknown9C; // the place
    /* 0x00A0 */ char Unknown00A0[0x2A8];
    /* 0x0348 */ int Unknown0348;
    /* 0x034C */ char Unknown034C[0x44];
    /* 0x0390 */ int Unknown390; // the id
    /* 0x0394 */ char Unknown0394[0x7FDC];
    /* 0x8370 */ struct tScore {
        char Unknown000[0xD0];
        int Unknown0D0; // the score
    } Unknown8370;

    tScore& getScore() { return Unknown8370; } // descriptive name
};
// The classes of the two camera objects, as far as their destructors go (their vtable pointers follow their data).
class cUnknownCameraBase {
public:
    char Unknown000[0xF9C];
    virtual ~cUnknownCameraBase();
};
class cUnknownCamControlBase {
public:
    char Unknown0[0x8];
    virtual ~cUnknownCamControlBase();
};

class cUnknown146910 { // _Unknown/tu_00145CC8
public:
    void func_00146B60(int unused);
    void func_00147088();
};
class cUnknownGame34 { // the fence meshes (_Unknown/tu_001BF300)
public:
    ~cUnknownGame34();
};
extern "C" {
// Not named yet, in units that are not split.
void func_001839D0(cApplication* application, int value);
void func_0015B980(cBxCamera* camera);
void func_0015DAC8(cBxCamera* camera);
void func_0015C980();
void func_00156E40(tUnknown27A598* data) asm("func_00156E40__15tAIUnknownTable");
void func_001A32E0(cOverlayMan* overlays, int value) asm("func_001A32E0__11cOverlayMani");
void func_001A32B0(cOverlayMan* overlays, int id, int value) asm("func_001A32B0__11cOverlayManii");
void* func_001A36E8(cOverlayMan* overlays) asm("func_001A36E8__11cOverlayMan");
struct tUnknownReplayOverlay { // ui/replayoverlay
    void func_001E5608(int value);
    void func_001E5998(int port);
};
}
struct tUnknown27B810 {
    char Unknown000[0x278];
    int Unknown278; // the game's mode
};
extern tUnknown27B810 D_0027B810;
extern char D_002795B8[];
extern int D_00285A80[11]; // the buckets updated each frame, then merged, and those updated while paused
extern int D_00285AB0[3];
extern int D_002C4E40[1];
extern float D_0028AD40[];

// A player, as far as this file reads it.
struct tUnknownAI {
    char Unknown00[0x24];
    int Unknown24; // the race's state (SSX Tricky's CurrentAIState)
};
struct tUnknownPlayerPad {
    char Unknown0[4];
    int Unknown04; // whether the pad is plugged in
};
struct tUnknownPlayer {
    cBoarder* Boarder;
    char Unknown4[0x89C];
    tUnknownPlayerPad** Unknown8A0;
};
struct tUnknownRiderView {
    char Unknown00[0x24];
    int Unknown24; // which view follows him
};
struct tUnknownOverlayFlags {
    char Unknown000[0x174];
    int* Unknown174;
};
// The audio object, as far as its virtual table goes (the pointer is at 0x32000).
class cUnknownAudioBase {
public:
    char Unknown0[0x32000];
    virtual void unknownSlot1();
    virtual void unknownSlot2();
    virtual void unknownSlot3();
    virtual void unknownSlot4();
    virtual void unknownSlot5();
    virtual void unknownSlot6();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual void update(float seconds);
};
// The camera and the object that drives the cameras, as far as this file makes them.
struct tUnknownCamera {
    char Unknown000[0xFA0];
};
class cCamControl {
public:
    cCamControl(int count); // camera/camcontrol; only its size is needed here

    char Unknown0[0xC];
};

void func_0015F500(void* control, void* camera);
extern "C" {
cBxCamera* func_0015B6F8(void* camera);
void func_0015BBE0(cBxCamera* camera, cBoarder* rider);
void func_001957C8__7cReplay(cReplay* replay);
int func_001A3210(cOverlayMan* overlays) asm("func_001A3210__11cOverlayMan");
int func_00100528(cAI* ai, int pad);
void func_00184088(cApplication* application);
void func_001BF350(cGame* game);
void func_001CB670(cUnknown2913B0* state);
void func_0023E608(int value);
}
extern cPadCache D_00285290;

// Descriptive names: inlines of the original, inferred from the repeated code (also in the debug menu's file). The
// draw state's colour is read before the brightness is set and put back after it.
static inline tRGB getStateColour(cUnknown2913B0* state)
{
    return tRGB(state->Unknown22C[0] * (1.0f / 128.0f), state->Unknown22C[1] * (1.0f / 128.0f),
                state->Unknown22C[2] * (1.0f / 128.0f));
}
static inline void setStateColour(cUnknown2913B0* state, tRGB colour)
{
    state->Unknown22C[0] = static_cast<unsigned int>(bracket(0.0f, colour.R, 1.0f) * 128.0f);
    state->Unknown22C[1] = static_cast<unsigned int>(bracket(0.0f, colour.G, 1.0f) * 128.0f);
    state->Unknown22C[2] = static_cast<unsigned int>(bracket(0.0f, colour.B, 1.0f) * 128.0f);
}
// The colour the screen is cleared to, packed (SSX Tricky's SetScreenClearColour).
static inline void setClearColour(cUnknown2913B0* state, tRGB colour)
{
    state->Unknown12D4 = static_cast<unsigned int>(colour.R * 255.0f) |
                         (static_cast<unsigned int>(colour.G * 255.0f) << 8) |
                         (static_cast<unsigned int>(colour.B * 255.0f) << 16);
}
// The rider a view follows: a player's, else a computer's from the last one back.
static inline cBoarder* getViewRider(cAI* ai, int view)
{
    cBoarder* rider = ai->Boarders[0];
    if (view < ai->Unknown80) {
        tUnknownPlayer* player = reinterpret_cast<tUnknownPlayer*>(ai->Unknown8C[view]);
        rider = player ? player->Boarder : 0;
    } else if (view < ai->Unknown88) {
        rider = ai->Boarders[ai->Unknown88 - view - 1];
    }
    return rider;
}

extern "C" {
// Deleting destructors in units that are not split.
void func_0021B420__12cAIUnknown24(cAIUnknown24* object);
void func_0021C648(cAIUnknown2C* object);
void func_00222170(void* object);
void func_00210780__9cBlockMan(tMemPool* pool); // cBlockMan frees the pool's blocks
}
// The classes of the objects the game deletes, as far as their destructors go.
class cUnknownWorldBase {
public:
    char Unknown0[0x8];
    virtual ~cUnknownWorldBase();
};
class cUnknownAIBase {
public:
    char Unknown0[0x8];
    virtual void unknownSlot0();
    virtual void unknownSlot1();
    virtual void unknownSlot2();
    virtual void unknownSlot3();
    virtual void unknownSlot4();
    virtual void unknownSlot5();
    virtual void unknownSlot6();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual void unknownSlot10();
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    virtual void purge();
};
extern int D_0028AC18[];

// A fourth empty class (unnamed).
class cUnknown189FD8 {
public:
    ~cUnknown189FD8();
};
// Three more empty classes of the file whose deleting destructors are at its tail (unnamed).
class cUnknown18A190 {
public:
    ~cUnknown18A190();
};
class cUnknown18A100 {
public:
    ~cUnknown18A100();
    /* 0x00 */ char Unknown00[0x14];
};
class cUnknown18A120 {
public:
    ~cUnknown18A120();
    /* 0x00 */ cUnknown18A190 Unknown00;
    /* 0x01 */ char Unknown01[0x3B];
};
// The object those two classes' arrays are in (unnamed).
class cUnknown18A028 {
public:
    ~cUnknown18A028();
    /* 0x0000 */ char Unknown0000[0x3968];
    /* 0x3968 */ cUnknown18A100 Unknown3968[64];
    /* 0x3E68 */ char Unknown3E68[0x100];
    /* 0x3F68 */ cUnknown18A120 Unknown3F68[128];
};
// Two counts and a buffer (unnamed).
class cUnknown18A0E0 {
public:
    void func_0018A0E0();
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ char Unknown08[0x40];
};
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00186EC8);

INCLUDE_ASM("_Unknown/tu_00186EC8", _$_5cGame);
#ifdef SKIP_ASM
// 94.2%: the temporaries of the clear colour take 0x10 bytes more in retail; func_00258848 is the float to unsigned conversion (fptoui).
// The end of a race (the counterpart of SSX Tricky's destructor).
cGame::~cGame()
{
    if (Unknown40) {
        Unknown40->purge();
    }
    delete reinterpret_cast<cUnknown18A028*>(Unknown40);
    delete reinterpret_cast<cUnknownWorldBase*>(Unknown38);
    D_0028AC18[0] = 0;
    TitleFont->purge();
    delete TitleFont;
    MenuFont->purge();
    delete MenuFont;
    D_00295E90.func_00168730();
    setClearColour(&D_002913B0, tRGB(0.0f, 0.0f, 0.0f));
    func_00104048(Unknown14);
    delete reinterpret_cast<cUnknownWorldBase*>(Unknown14);
    delete reinterpret_cast<cUnknownWorldBase*>(PreAI);
    reinterpret_cast<cUnknownAIBase*>(Unknown1C)->purge();
    delete reinterpret_cast<cUnknownWorldBase*>(Unknown1C);
    func_00188ED0();
    func_0021B420__12cAIUnknown24(Unknown24);
    delete Unknown24;
    Unknown2C = 0;
    func_0021C648(reinterpret_cast<cAIUnknown2C*>(Unknown28));
    delete Unknown28;
    Unknown28 = 0;
    delete reinterpret_cast<cUnknownWorldBase*>(PostAI);
    delete reinterpret_cast<cUnknownWorldBase*>(LessonMan);
    delete reinterpret_cast<cUnknownWorldBase*>(ParticleMan);
    gBucketMan.purge();
    ParticleMan = 0;
    func_00210780__9cBlockMan(&D_00298590);
    delete Unknown30;
    delete reinterpret_cast<cUnknown189FD8*>(Unknown7C_);
    Unknown7C_ = 0;
    func_00222170(&D_00299CC8);
    delete reinterpret_cast<cUnknownGame34*>(Unknown3C);
    func_00210780__9cBlockMan(&D_0028AC20);
    D_002913B0.Unknown298 = 1;
    reinterpret_cast<cUnknown146910*>(D_002795B8)->func_00146B60(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00187CE8__5cGame);
#ifdef SKIP_ASM
bool cGame::func_00187CE8()
{
    bool paused = false;
    if (Unknown48 || D_0028ABE0.isActive() || (Unknown40 && Unknown40->isPauseAI()) || func_001A3260(Unknown38)) {
        paused = true;
    }
    return paused;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00187D68__5cGame);
#ifdef SKIP_ASM
bool cGame::func_00187D68()
{
    bool paused = false;
    if (Unknown48 || D_0028ABE0.isActive() || func_001A3260(Unknown38)) {
        paused = true;
    }
    return paused;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00187DC8__5cGame);
#ifdef SKIP_ASM
int cGame::func_00187DC8()
{
    return D_0027A598.getOptions()->Unknown75C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00187DD8__5cGamei);
#ifdef SKIP_ASM
void cGame::func_00187DD8(int value)
{
    if (value != D_0027A598.getOptions()->Unknown75C) {
        D_0027A598.getOptions()->Unknown75C = value;
        D_0027A598.Unknown1664 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00187E00__5cGame);
#ifdef SKIP_ASM
float cGame::func_00187E00()
{
    return D_0027A598.getOptions()->Unknown760;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00187E10__5cGamef);
#ifdef SKIP_ASM
// 90.7%: retail builds the saved colour at sp+0x10 and copies it to sp+0 (as in the render options handler).
// Sets the screen's brightness and remembers it.
void cGame::func_00187E10(float brightness)
{
    tRGB colour = getStateColour(&D_002913B0);
    D_002913B0.Brightness = bracket(0.0f, brightness + 0.5f, 2.0f);
    setStateColour(&D_002913B0, colour);
    if (brightness != D_0027A598.getOptions()->Unknown760) {
        D_0027A598.getOptions()->Unknown760 = brightness;
        D_0027A598.Unknown1664 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00188090__5cGame);
#ifdef SKIP_ASM
bool cGame::func_00188090()
{
    return D_0027A598.getOptions()->Unknown73C != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_001880A0__5cGamei);
#ifdef SKIP_ASM
void cGame::func_001880A0(int value)
{
    Unknown29C = value ^ 1;
    func_00188F68(this);
    if (value != D_0027A598.getOptions()->Unknown73C) {
        D_0027A598.getOptions()->Unknown73C = value;
        D_0027A598.Unknown1664 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_001880F0__5cGamei);
#ifdef SKIP_ASM
// Whether the rider with this id is the one to follow (SSX Tricky's func_0017F1F0).
bool cGame::func_001880F0(int id)
{
    if (D_002852F8.getGame()->Unknown40 && D_002852F8.getGame()->Unknown40->isPlayback()) {
        for (int i = 0; i < D_002852F8.getGame()->Unknown1C->Unknown88; i++) {
            if (D_002852F8.getGame()->Unknown40->func_00198A28(D_002852F8.getGame()->func_00189B78(i)) &&
                reinterpret_cast<tUnknownRider*>(D_002852F8.getGame()->func_00189B78(i))->Unknown390 == id) {
                return true;
            }
        }
        return false;
    }
    int best = 0;
    int bestValue = 30000;
    for (int i = 0; i < Unknown298; i++) {
        tUnknownRider* rider = reinterpret_cast<tUnknownRider*>(func_00181D40(i)->Unknown14);
        if (rider->Unknown9C < bestValue) {
            best = rider->Unknown390;
            bestValue = rider->Unknown9C;
        }
    }
    return id == best;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00188208__5cGame);
#ifdef SKIP_ASM
void cGame::func_00188208()
{
    for (int i = 0; i < Unknown298; i++) {
        func_0015F258(Views[i].Unknown10);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00188270__5cGame);

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00188D40__5cGame);
#ifdef SKIP_ASM
// Makes the cameras (SSX Tricky's func_00180030).
void cGame::func_00188D40()
{
    if (Unknown1C->Unknown80 >= 0) {
        if (Unknown1C->Unknown80 < 2) {
            Unknown298 = 1;
        } else if (Unknown1C->Unknown80 < 4) {
            Unknown298 = 2;
        }
    }
    Unknown294 = Unknown298;
    CamControl = new ("CamController", 0x80000000) cCamControl(9);
    ASSERT(Unknown298 <= 4);
    for (int i = 0; i < Unknown298; i++) {
        Views[i].Unknown10 = func_0015B6F8(new ("Camera", 0x80000000) tUnknownCamera);
        func_0015F500(CamControl, Views[i].Unknown10);
        if (i < Unknown1C->Unknown80) {
            tUnknownPlayer* player = reinterpret_cast<tUnknownPlayer*>(Unknown1C->Unknown8C[i]);
            Views[i].Unknown14 = player ? player->Boarder : 0;
        } else if (i < Unknown1C->Unknown88) {
            Views[i].Unknown14 = Unknown1C->Boarders[Unknown1C->Unknown88 - i - 1];
        } else {
            Views[i].Unknown14 = Unknown1C->Boarders[0];
        }
        reinterpret_cast<tUnknownRiderView*>(Views[i].Unknown14)->Unknown24 = i;
        func_0015BBE0(Views[i].Unknown10, Views[i].Unknown14);
    }
    func_00188F68(this);
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00188ED0__5cGame);
#ifdef SKIP_ASM
// Deletes the cameras.
void cGame::func_00188ED0()
{
    for (int i = 0; i < Unknown298; i++) {
        delete reinterpret_cast<cUnknownCameraBase*>(func_00181D40(i)->Unknown10);
    }
    delete reinterpret_cast<cUnknownCamControlBase*>(CamControl);
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00188F68__FP5cGame);
#ifdef SKIP_ASM
// Divides the screen between the views.
void func_00188F68(cGame* game)
{
    int width = D_002913B0.Unknown240;
    int height = D_002913B0.Unknown244;
    switch (game->Unknown298) {
    case 1:
        game->func_00181D40(0)->Window = tRect(0, 0, width, height);
        break;
    case 2:
        if (game->Unknown29C) {
            game->func_00181D40(0)->Window = tRect(0, 0, width / 2 - 2, height);
            game->func_00181D40(1)->Window = tRect(width / 2 + 2, 0, width / 2 - 2, height);
        } else {
            game->func_00181D40(0)->Window = tRect(0, 0, width, height / 2 - 2);
            game->func_00181D40(1)->Window = tRect(0, height / 2 + 2, width, height / 2 - 2);
        }
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_001890D0__5cGame);
#ifdef SKIP_ASM
// 87.9%: retail computes the second view's address after the copy, reading the index again.
// Puts the views back in their order and the cameras on their riders (SSX Tricky's func_00180518).
void cGame::func_001890D0()
{
    if (Unknown68 > 0) {
        tGameView view = Views[0];
        Views[0] = Views[Unknown68];
        Views[Unknown68] = view;
    }
    for (int i = 0; i < Unknown298; i++) {
        cBoarder* rider = getViewRider(Unknown1C, i);
        reinterpret_cast<tUnknownRiderView*>(Views[i].Unknown14)->Unknown24 = i;
        func_0015BBE0(Views[i].Unknown10, rider);
    }
    Unknown68 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189350__5cGame);
#ifdef SKIP_ASM
// The view of the leading rider (SSX Tricky's func_00180760).
int cGame::func_00189350()
{
    int leader = -1;
    if (D_0027B810.Unknown278 == 5 || D_0027B810.Unknown278 == 3) {
        float best = 0.0f;
        for (int i = 0; i < Unknown298; i++) {
            float score = reinterpret_cast<tUnknownRider*>(func_00181D40(i)->Unknown14)->getScore().Unknown0D0;
            if (best < score || leader == -1) {
                best = score;
                leader = i;
            }
        }
    } else {
        float best = 0.0f;
        for (int i = 0; i < Unknown298; i++) {
            float value = reinterpret_cast<tUnknownRider*>(func_00181D40(i)->Unknown14)->Unknown0348;
            if (value < best || leader == -1) {
                best = value;
                leader = i;
            }
        }
    }
    return leader;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189438__5cGame);
#ifdef SKIP_ASM
// 83.6%: retail computes the second view's address after the copy, reading the index again.
// Gives the leading rider the first view (SSX Tricky's func_00180848).
void cGame::func_00189438()
{
    Unknown68 = 0;
    if (Unknown298 >= 2) {
        int leader = func_00189350();
        if (leader > 0) {
            Unknown68 = leader;
            tGameView view = Views[0];
            Views[0] = Views[Unknown68];
            Views[Unknown68] = view;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189640__5cGame);
#ifdef SKIP_ASM
// Restarts the race.
void cGame::func_00189640()
{
    func_001839D0(&D_002852F8, 0);
    func_001890D0();
    for (int i = 0; i < Unknown294; i++) {
        func_0015B980(func_00181D40(i)->Unknown10);
    }
    func_0015DAC8(func_00181D40(0)->Unknown10);
    func_0015C980();
    if (Unknown40) {
        Unknown40->reset();
    }
    if (LessonMan) {
        LessonMan->func_0012FDC8();
    }
    Unknown1C->func_001114D0();
    func_00104920(Unknown14);
    D_002C56E8->func_001FA9F0();
    func_001839D0(&D_002852F8, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189730__5cGame);
#ifdef SKIP_ASM
void cGame::func_00189730()
{
    func_001839D0(&D_002852F8, 0);
    func_001890D0();
    for (int i = 0; i < Unknown294; i++) {
        func_0015B980(func_00181D40(i)->Unknown10);
    }
    func_0015DAC8(func_00181D40(0)->Unknown10);
    func_0015C980();
    if (Unknown40) {
        Unknown40->reset();
    }
    if (LessonMan) {
        LessonMan->func_0012FDC8();
    }
    Unknown1C->func_00111560();
    func_00104920(Unknown14);
    D_002C56E8->func_001FA9F0();
    func_001839D0(&D_002852F8, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189820__5cGame);
#ifdef SKIP_ASM
void cGame::func_00189820()
{
    DebugMenu->func_0018CF28();
    Unknown1C->func_00111108(1, 0);
    func_00104020(Unknown14);
    if (Unknown40) {
        func_00156E40(&D_0027A598);
        if (Unknown40->Loaded) {
            D_002C56E8->func_001FCDF0();
            D_002C56E8->PauseAudio();
            func_001A32E0(Unknown38, D_0027A598.Unknown1668);
            func_001A32B0(Unknown38, 9, -1);
            reinterpret_cast<tUnknownReplayOverlay*>(func_001A36E8(Unknown38))->func_001E5608(1);
            reinterpret_cast<cUnknown146910*>(D_002795B8)->func_00147088();
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189900__5cGame);
#ifdef SKIP_ASM
// 79.2%: one register more is saved here: the loop keeps the addresses differently. func_00258848 is the float to unsigned conversion (fptoui).
// Runs the race until it is left.
void cGame::func_00189900()
{
    DebugMenu = new ("DebugMenu", 0x80000000) cDebugMenu;
    func_00189820();
    D_002C56E8->func_001FA0C8();
    func_00184088(&D_002852F8);
    D_00295E90.func_00168740();
    setClearColour(&D_002913B0, Unknown5C);
    func_00188F68(this);
    Unknown6C = D_002852F8.Unknown6DC;
    func_001839D0(&D_002852F8, 1);

    int frames = 0;
    while (!Unknown54) {
        if (D_00285290.GetInputs()) {
            func_00189C70();
            frames++;
        } else if (!Unknown54 && frames) {
            if (D_002913B0.func_001C3A08() && !Unknown54) {
                func_001BF350(this);
                func_0023E608(0);
                reinterpret_cast<cUnknownAudioBase*>(D_002C56E8)->update(frames / 60.0f);
                frames = 0;
            }
        }
    }
    while (!D_002913B0.func_001C3A58()) {
    }
    func_001CB670(&D_002913B0);
    D_002C56E8->func_001FA8A8();
    func_001839D0(&D_002852F8, 0);
    delete DebugMenu;
    DebugMenu = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189B48__Fi);
#ifdef SKIP_ASM
cBxCamera* func_00189B48(int index)
{
    cGame* game = D_002852F8.getGame();
    if (index < game->Unknown298) {
        return game->func_00181D40(index)->Unknown10;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189B78__5cGamei);
#ifdef SKIP_ASM
cBoarder* cGame::func_00189B78(int index)
{
    ASSERT(index >= 0 && index < Unknown1C->Unknown88);
    return Unknown1C->Boarders[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189BA8__5cGame);
#ifdef SKIP_ASM
// Updates the buckets (SSX Tricky's func_001814C0).
void cGame::func_00189BA8()
{
    if (func_00187CE8()) {
        for (int i = 0; i < 3; i++) {
            gBucketMan.updateBucket(D_00285AB0[i]);
        }
    } else {
        for (int i = 0; i < 11; i++) {
            gBucketMan.updateBucket(D_00285A80[i]);
        }
        for (int i = 0; i < 1; i++) {
            gBucketMan.mergeBucket(D_002C4E40[i]);
        }
        gBucketMan.updateBucket(12);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189C70__5cGame);
#ifdef SKIP_ASM
// One frame (SSX Tricky's func_00181638).
void cGame::func_00189C70()
{
    if (Unknown40) {
        func_001957C8__7cReplay(Unknown40);
    }
    func_00189BA8();
    if (D_0028ABE0.isActive()) {
        D_0028ABE0.input();
    } else if (!func_001A3210(Unknown38) && reinterpret_cast<tUnknownAI*>(Unknown1C)->Unknown24 != 1 &&
               reinterpret_cast<tUnknownAI*>(Unknown1C)->Unknown24 != 6) {
        bool found = false;
        if (!Unknown40 || !Unknown40->Loaded) {
            for (int i = 0; i < Unknown1C->Unknown80; i++) {
                if (!(*reinterpret_cast<tUnknownPlayer*>(Unknown1C->Unknown8C[i])->Unknown8A0)->Unknown04) {
                    found = true;
                }
            }
        }
        int pad = 0;
        if (found || (D_00285290.func_00182690(&pad) == 0xD && func_00100528(Unknown1C, pad))) {
            if (*reinterpret_cast<tUnknownOverlayFlags*>(func_001A36E8(D_002852F8.getGame()->Unknown38))->Unknown174) {
                reinterpret_cast<tUnknownReplayOverlay*>(func_001A36E8(D_002852F8.getGame()->Unknown38))->func_001E5998(pad);
            } else {
                D_0028ABE0.setActivePad(pad);
                func_001A32E0(Unknown38, pad);
                if (D_0028ABE0.MenuDepth) {
                    D_0028ABE0.activate(1);
                } else {
                    func_001A32B0(Unknown38, 6, -1);
                }
            }
        }
    }
    gBucketMan.updateBucket(9);
    func_00188270();
    Unknown50++;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189E40__Fv);
#ifdef SKIP_ASM
// SSX Tricky's func_001818C0.
void func_00189E40()
{
    D_00295E90.Unknown3D4->identity();
    D_002913B0.setView(*D_00295E90.Unknown3D4);
    D_0028AD40[0] = 0.002f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189EF0);

INCLUDE_ASM("_Unknown/tu_00186EC8", _$_14cUnknown189FD8);
#ifdef SKIP_ASM
cUnknown189FD8::~cUnknown189FD8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189FF8__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::func_00189FF8()
{
    D_002913B0.func_001C4F10();
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A008__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::func_0018A008()
{
    D_002913B0.func_001C4EF0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A018__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_0018A018(int value)
{
    D_002913B0.func_001C4EE8(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", _$_14cUnknown18A028);
#ifdef SKIP_ASM
cUnknown18A028::~cUnknown18A028()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A0E0__14cUnknown18A0E0);
#ifdef SKIP_ASM
void cUnknown18A0E0::func_0018A0E0()
{
    Unknown00 = 0;
    Unknown04 = 0;
    MEM_fill(Unknown08, 0, sizeof(Unknown08));
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", _$_14cUnknown18A100);
#ifdef SKIP_ASM
cUnknown18A100::~cUnknown18A100()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", _$_14cUnknown18A120);
#ifdef SKIP_ASM
cUnknown18A120::~cUnknown18A120()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A170__Fv);
#ifdef SKIP_ASM
void func_0018A170()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A178__Fv);
#ifdef SKIP_ASM
void func_0018A178()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A180__Fv);
#ifdef SKIP_ASM
void func_0018A180()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A188__12cApplication);
#ifdef SKIP_ASM
void cApplication::func_0018A188()
{
    Unknown698.func_002192D8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", _$_14cUnknown18A190);
#ifdef SKIP_ASM
cUnknown18A190::~cUnknown18A190()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A1B0__FRC8t3Vectorf);
#ifdef SKIP_ASM
// Descriptive: a vector divided by a number, component by component.
t3Vector func_0018A1B0(const t3Vector& v, float scale)
{
    return t3Vector(v.Vector.X / scale, v.Vector.Y / scale, v.Vector.Z / scale);
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A1E0__FRC8t3VectorT0);
#ifdef SKIP_ASM
// Descriptive: the dot product.
float func_0018A1E0(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_0018A210__FPv);
#ifdef SKIP_ASM
// The file's copy of the memory header's delete (see bx/bxobjnode.cpp).
void func_0018A210(void* block)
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
