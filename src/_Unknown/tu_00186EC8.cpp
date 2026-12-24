#include "common.h"
#ifdef SKIP_ASM
#include "camera/camera.h"
#include "ai/ai.h"
#include "ai/aiworld.h"
#include "bx/appman.h"
#include "bxassert.h"
#include "ui/overlayman.h"
#include "ui/overlaycolours.h"
#include "ui/overlaytextcolours.h"
#include "ui/replayoverlay.h"
#include "main/game.h"
#include "object/broadphasebox.h"
#include "main/lessonman.h"
#include "math/vector.h"
#include "math/matrix3.h"
#include "object/objunknown346488.h"
#include "realmem.h"
#include "render/font.h"
#include "render/unknown295e90.h"
#include "replay/replay.h"
#include "sound/bxaudio.h"
#include "bx/blockman.h"
#include "bx/bxutil.h"
#include "render/particleman.h"
#include "util/debugmenu.h"
#include "string.h"
#include "util/menu.h"

// The running game (SSX Tricky's _Unknown/tu_0017E0F8), written from this game's code.

extern cMenuSys D_0028ABE0;

#include "main/gametable.h"
extern tAIUnknownTable D_0027A598;

extern "C" {
extern "C" void func_0015F258(cBxCamera* camera);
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
    cUnknownGame34(int count);
    ~cUnknownGame34();
    char Unknown0[8];
};
extern "C" {
// Not named yet, in units that are not split.
void func_0015DAC8(cBxCamera* camera);
void func_0015C980();
}
extern tAIUnknownRoster D_0027B810;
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
void func_0015BBE0(cBxCamera* camera, cBoarder* rider);
void func_001957C8__7cReplay(cReplay* replay);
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
    if (view < ai->Unknown7C) {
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

// What Init makes (SSX Tricky's Init). These classes are in other units: as far as this file makes them.
static const int kZeroFill = 0x80000000; // descriptive name
extern const tBlockPoolDesc D_002B37C0[12];
extern const tBlockPoolDesc D_002B3820[4];

// The nodes this file makes with their constructors in line.
class cUnknown2B6E00 : public cBxObjNode { // the models
public:
    cUnknown2B6E00(int bucket) : cBxObjNode(bucket) {}
    virtual ~cUnknown2B6E00();
    char Unknown0C[0];
};
class cUnknown2B6E50 : public cBxObjNode { // the terrain
public:
    cUnknown2B6E50(int bucket) : cBxObjNode(bucket) {}
    virtual ~cUnknown2B6E50();
};
class cUnknown2B6D60 : public cBxObjNode { // the lens flares
public:
    cUnknown2B6D60(int bucket) : cBxObjNode(bucket) {}
    virtual ~cUnknown2B6D60();
};
class cUnknown2B6DB0 { // the sky (_Unknown/tu_001BF300)
public:
    cUnknown2B6DB0(int bucket);
    char Unknown00[0x3C];
};
class cSnowFallMan : public cBxObjNode { // visualfx/snowfall
public:
    cSnowFallMan(int bucket);
    void func_001C1EF0(float density);
    void func_001C1FD8(float first, float second);
    char Unknown0C[0x4D0 - 0xC];
};
class cUnknown1D7CE8 { // _Unknown/tu_001D7CE8
public:
    cUnknown1D7CE8();
    char Unknown00[0x78];
    int Unknown78[3]; // texture handles
    char Unknown84[4];
};
extern "C" {
void func_0021BE10(cAIUnknown28* courses);
void func_00221B88(cObjUnknown346488* table, int course);
void func_001934D0(cReplay* replay, int riders);
}

inline cAI::cAI(int bucket) : cBxObjNode(bucket)
{
    Unknown124.func_001E94D0();
}

// The part of the game-data table at 0x714 Init reads: whether each pad rumbles (SSX Tricky's Unknown1670 and
// Unknown1674).
struct tUnknownPadOptions {
    char Unknown00[0x1C];
    int Rumble[2];
};
// The texture manager's three effect textures.
struct tUnknownEffectTextures {
    char Unknown00[0x5C];
    int Effect[3];
};
// The two settings objects, as far as their sizes go (main/game.h has SSX Tricky's).
struct tUnknownNewSnowCache {
    char Unknown0[0x6C0];
};
struct tUnknownNewWorldConf {
    char Unknown0[0x554];
};

// What a camera's shot says (func_0015BBB0).
struct tUnknownShot {
    float Position[3];
    float Heading; // the three angles (descriptive)
    float Pitch;
    float Roll;
    float FieldOfView;
    float Unknown1C;
    float Unknown20;
};
char* func_0015BBB0(char* camera);

// The list cUnknown195440 is, as this file makes it.
struct tUnknownNewList {
    cUnknown18A0E0 List;
    tUnknownNewList() { List.func_0018A0E0(); }
};

// The replay, with its constructor in line here (the layout is replay.h's cReplay).
struct tUnknownNewReplay {
    struct tFrame {
        char Block[0x30]; // a cBxReplayFrame
        int Unknown30;
        char Unknown34[8];
        tFrame()
        {
            reinterpret_cast<cBxReplayFrame*>(Block)->func_00197218();
            Unknown30 = 0;
        }
    };

    char Unknown0000[0x50];
    cUnknown194D18 Unknown50[4];
    tUnknownNewList Unknown38E0;
    char Unknown3928[0x40];
    cUnknown193A78 Unknown3968[64];
    char Unknown3E68[0x100];
    tFrame Unknown3F68[128];
    char Unknown5D68[0x40];
};
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00186EC8__5cGame);
#ifdef SKIP_ASM
// 91.9%: saved registers and the order of the first stores; retail forms the pad options' address before the first call,
// the list at 0x38E0 is made before the 64 slots, and the vtable stores name this unit's vtables by address.
// Loads a race: makes the game's managers, its views, its fonts and overlays (SSX Tricky's Init).
void cGame::func_00186EC8()
{
    tUnknownPadOptions* options = reinterpret_cast<tUnknownPadOptions*>(reinterpret_cast<char*>(&D_0027A598) + 0x714);
    D_002C5938.func_0021B630();
    D_00295E90.func_00168750(0);
    D_00285290.GetPad(0)->func_00182890(options->Rumble[0] != 0);
    D_00285290.GetPad(1)->func_00182890(options->Rumble[1] != 0);
    Unknown68 = 0;
    Unknown48 = 0;
    DynamicLOD = false;
    Unknown6C_ = 1.0f;
    func_002109D0(D_0027B810.Unknown280);
    Unknown70 = -1.0f;
    Unknown54 = false;
    Unknown50 = 0;
    reinterpret_cast<cBlockMan*>(&D_00298590)->init(12, D_002B37C0);
    reinterpret_cast<cBlockMan*>(&D_0028AC20)->init(4, D_002B3820);
    gBucketMan.init(14);
    gBucketMan.setsortflag(3);
    Unknown14 = new ("AIWorld", kZeroFill) cAIWorld(2);
    Unknown1C = new ("AI", kZeroFill) cAI(7);
    PreAI = new ("PREAI", kZeroFill) cPreAI(5);
    if (D_0027B810.Mode != 6) {
        tUnknownNewReplay* replay = new ("ReplayMan", kZeroFill) tUnknownNewReplay;
        Unknown40 = reinterpret_cast<cReplay*>(replay);
        Unknown40->init();
    } else {
        Unknown40 = 0;
    }
    Unknown24 = reinterpret_cast<cAIUnknown24*>(new ("SnowCache", kZeroFill) tUnknownNewSnowCache);
    Unknown24->func_0021AA98();
    Unknown30 = new ("OverlapMan", kZeroFill) cAIUnknown30;
    Unknown10 = D_002852F8.Unknown64.func_0018AE70(D_0027B810.Track);
    Unknown28 = reinterpret_cast<cAIUnknown28*>(new ("WorldConf", kZeroFill) tUnknownNewWorldConf);
    func_0021BE10(Unknown28);
    int course = bracket(0, D_0027A598.getTrack(), 10);
    ASSERT((unsigned int)course < 11);
    // A course's record is 0x7C bytes in this game (main/game.h's cAIUnknown2C is SSX Tricky's).
    Unknown2C = reinterpret_cast<cAIUnknown2C*>(reinterpret_cast<char*>(Unknown28) + course * 0x7C);
    Unknown5C = tRGB(Unknown2C->Unknown48[0] / 255.0f, Unknown2C->Unknown48[1] / 255.0f,
                     Unknown2C->Unknown48[2] / 255.0f);
    func_00104018(Unknown14);
    Unknown1C->func_00100130();
    Unknown29C = 0;
    func_00188D40();
    if (Unknown40) {
        func_001934D0(Unknown40, Unknown1C->Unknown88);
    }
    cUnknown1D7CE8* loader = new ("EffectsLoader", 0) cUnknown1D7CE8;
    Unknown7C_ = loader;
    tUnknownEffectTextures* textures = *reinterpret_cast<tUnknownEffectTextures**>(&D_002913B0);
    textures->Effect[0] = loader->Unknown78[0];
    textures->Effect[1] = loader->Unknown78[1];
    textures->Effect[2] = loader->Unknown78[2];
    PostAI = new ("PostAI", 0) cPostAI(11);
    ParticleMan = new ("PowerFX Particles", 0) cParticleMan(2);
    if (Unknown1C->Unknown88 < 3) {
        Unknown74 = frand(0.0f, 1.0f) < Unknown2C->Unknown54;
    } else {
        Unknown74 = false;
    }
    cSnowFallMan* snow = new ("SnowFallMan", 0) cSnowFallMan(2);
    Unknown78 = frand(0.0f, 1.0f) * 0.15f + 0.05f;
    snow->func_001C1EF0(Unknown78);
    float slow = frand(0.0f, 1.0f) + 5.0f;
    snow->func_001C1FD8(slow, 7.0f - frand(0.0f, 1.0f));
    TitleFont = new ("HudFont", 0) cFont;
    TitleFont->loadFont("data/fonts/hemi.sfn", 0);
    MenuFont = new ("LocaleFont", 0) cFont;
    MenuFont->loadFont("data/fonts/locale.sfn", 0);
    MenuFont->ScaleY = 1.0f;
    MenuFont->ScaleX = 1.25f;
    D_0028ABE0.init();
    D_0028ABE0.Font = TitleFont;
    D_002852F8.func_00183A08(Unknown10);
    func_00221B88(&D_00299CC8, Unknown10);
    int patchSet = *reinterpret_cast<int*>(reinterpret_cast<char*>(&D_00299CC8) + 0xAE0);
    if (patchSet >= 0) {
        D_002852F8.Unknown6D8->Unknown020 = 1;
        D_002852F8.Unknown6D8->Unknown5BC = patchSet;
        D_002852F8.Unknown6D8->Unknown024 = 1;
    } else {
        D_002852F8.Unknown6D8->Unknown024 = 0;
    }
    char name[0x40];
    libc__strcpy_newlib_(name, func_0018ADA0(&D_002852F8.Unknown64, Unknown10));
    for (int i = 0; name[i]; i++) {
        int c = name[i]; // to upper case
        name[i] = static_cast<unsigned int>(c - 'a') < 26 ? c - 0x20 : c;
    }
    D_002C56E8->func_00206A00(name);
    if (D_0027B810.Mode == 6) {
        LessonMan = new ("LessonMan", 0) cLessonMan(&Unknown1C->Unknown124, 6);
    } else {
        LessonMan = 0;
    }
    Unknown38 = new ("OverlayNode", 0) cOverlayMan(12);
    new ("ModelsNode", 0) cUnknown2B6E00(1);
    new ("SkyNode", 0) cUnknown2B6DB0(0);
    new ("TerrainNode", 0) cUnknown2B6E50(0);
    new ("LensFlares", 0) cUnknown2B6D60(1);
    Unknown3C = new ("FlexPanelMan", 0) cUnknownGame34(0x28);
    func_00187DD8(func_00187DC8());
    func_00187E10(func_00187E00());
    func_001880A0(func_00188090());
    D_002852F8.func_0018A188();
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", _$_5cGame);
#ifdef SKIP_ASM
// 97.1%: the temporaries of the clear colour take 0x10 bytes more in retail; func_00258848 is the float to unsigned conversion (fptoui).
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
    tRGB black(0.0f, 0.0f, 0.0f);
    setClearColour(&D_002913B0, black);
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
    if (Unknown48 || D_0028ABE0.isActive() || (Unknown40 && Unknown40->isPauseAI()) || Unknown38->func_001A3260()) {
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
    if (Unknown48 || D_0028ABE0.isActive() || Unknown38->func_001A3260()) {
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
#ifdef SKIP_ASM
// 76.3%: registers and the frame's layout (retail reaches the matrices through saved registers, ours from sp); one
// extra copy of the product.
// The views' matrices from their cameras' shots.
void cGame::func_00188270()
{
    for (int i = 0; i < Unknown298; i++) {
        tUnknownShot* shot =
            reinterpret_cast<tUnknownShot*>(func_0015BBB0(reinterpret_cast<char*>(Views[i].Unknown10)));
        t3Vector forward(0.0f, -1.0f, 0.0f);
        t3Matrix rotation(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        rotation.rotate(t3Vector(0.0f, 0.0f, 1.0f), -shot->Heading - 1.5707964f);
        rotation.rotate(t3Vector(1.0f, 0.0f, 0.0f), shot->Pitch);
        forward = rotation * forward;
        t3Vector up(0.0f, 0.0f, 1.0f);
        t3Vector side(0.0f, 1.0f, 0.0f);
        rotation.rotate(side, shot->Roll);
        up = rotation * up;
        // Makes the up vector stand square to the forward one.
        float dot = up.Vector.X * forward.Vector.X + up.Vector.Y * forward.Vector.Y +
                    up.Vector.Z * forward.Vector.Z;
        t3Vector along(forward.Vector.X * dot, forward.Vector.Y * dot, forward.Vector.Z * dot);
        up = t3Vector(up.Vector.X - along.Vector.X, up.Vector.Y - along.Vector.Y, up.Vector.Z - along.Vector.Z);
        float length = EA::Math::fSqrt(static_cast<const t3vect&>(up) * up);
        if (length != 0.0f) {
            up = static_cast<const t3vect&>(up) / length;
        }
        t3Vector right(forward.Vector.Y * up.Vector.Z - forward.Vector.Z * up.Vector.Y,
                       forward.Vector.Z * up.Vector.X - forward.Vector.X * up.Vector.Z,
                       forward.Vector.X * up.Vector.Y - forward.Vector.Y * up.Vector.X);
        t3Vector position(shot->Position[0], shot->Position[1], shot->Position[2]);
        t4Matrix basis(right.Vector.X, up.Vector.X, forward.Vector.X, 0.0f,
                       right.Vector.Y, up.Vector.Y, forward.Vector.Y, 0.0f,
                       right.Vector.Z, up.Vector.Z, forward.Vector.Z, 0.0f,
                       0.0f, 0.0f, 0.0f, 1.0f);
        t4Matrix move(1.0f, 0.0f, 0.0f, 0.0f,
                      0.0f, 1.0f, 0.0f, 0.0f,
                      0.0f, 0.0f, 1.0f, 0.0f,
                      -position.Vector.X, -position.Vector.Y, -position.Vector.Z, 1.0f);
        t4Matrix view = basis * move;
        view.transpose();
        *reinterpret_cast<tViewMatrix*>(&Views[i].View.Matrix) = *reinterpret_cast<const tViewMatrix*>(&view);
        Views[i].View.Unknown50 = bracket(0.054831136f, shot->FieldOfView * 0.5f, 1.3962634f);
        Views[i].View.Position = t4Vector(shot->Position[0], shot->Position[1], shot->Position[2], 1.0f);
        Views[i].View.Unknown54 = shot->Unknown1C < 1.0f ? shot->Unknown1C : 1.0f;
        Views[i].View.Unknown58 = shot->Unknown20;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00188D40__5cGame);
#ifdef SKIP_ASM
// Makes the cameras (SSX Tricky's func_00180030).
void cGame::func_00188D40()
{
    if (Unknown1C->Unknown7C >= 0) {
        if (Unknown1C->Unknown7C < 2) {
            Unknown298 = 1;
        } else if (Unknown1C->Unknown7C < 4) {
            Unknown298 = 2;
        }
    }
    Unknown294 = Unknown298;
    CamControl = new ("CamController", 0x80000000) cCamControl(9);
    ASSERT(Unknown298 <= 4);
    for (int i = 0; i < Unknown298; i++) {
        Views[i].Unknown10 = new ("Camera", 0x80000000) cBxCamera;
        func_0015F500(CamControl, Views[i].Unknown10);
        if (i < Unknown1C->Unknown7C) {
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
    if (D_0027B810.Mode == 5 || D_0027B810.Mode == 3) {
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
    D_002852F8.func_001839D0(0);
    func_001890D0();
    for (int i = 0; i < Unknown294; i++) {
        func_00181D40(i)->Unknown10->func_0015B980();
    }
    func_0015DAC8(func_00181D40(0)->Unknown10);
    func_0015C980();
    if (Unknown40) {
        Unknown40->reset();
    }
    if (LessonMan) {
        LessonMan->func_0012FDC8();
    }
    Unknown1C->func_00100B30();
    func_00104920(Unknown14);
    D_002C56E8->func_001FA9F0();
    D_002852F8.func_001839D0(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189730__5cGame);
#ifdef SKIP_ASM
void cGame::func_00189730()
{
    D_002852F8.func_001839D0(0);
    func_001890D0();
    for (int i = 0; i < Unknown294; i++) {
        func_00181D40(i)->Unknown10->func_0015B980();
    }
    func_0015DAC8(func_00181D40(0)->Unknown10);
    func_0015C980();
    if (Unknown40) {
        Unknown40->reset();
    }
    if (LessonMan) {
        LessonMan->func_0012FDC8();
    }
    Unknown1C->func_00100BB8();
    func_00104920(Unknown14);
    D_002C56E8->func_001FA9F0();
    D_002852F8.func_001839D0(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00186EC8", func_00189820__5cGame);
#ifdef SKIP_ASM
void cGame::func_00189820()
{
    DebugMenu->func_0018CF28();
    Unknown1C->func_001006F0(1, 0);
    func_00104020(Unknown14);
    if (Unknown40) {
        D_0027A598.func_00156E40();
        if (Unknown40->Loaded) {
            D_002C56E8->func_001FCDF0();
            D_002C56E8->PauseAudio();
            Unknown38->func_001A32E0(D_0027A598.Unknown1668);
            Unknown38->func_001A32B0(9, -1);
            Unknown38->func_001A36E8()->func_001E5608(1);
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
    D_002852F8.func_00184088();
    D_00295E90.func_00168740();
    setClearColour(&D_002913B0, Unknown5C);
    func_00188F68(this);
    Unknown6C = D_002852F8.Unknown6DC;
    D_002852F8.func_001839D0(1);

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
    D_002852F8.func_001839D0(0);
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
    } else if (!Unknown38->func_001A3210() && reinterpret_cast<tUnknownAI*>(Unknown1C)->Unknown24 != 1 &&
               reinterpret_cast<tUnknownAI*>(Unknown1C)->Unknown24 != 6) {
        bool found = false;
        if (!Unknown40 || !Unknown40->Loaded) {
            for (int i = 0; i < Unknown1C->Unknown7C; i++) {
                if (!(*reinterpret_cast<tUnknownPlayer*>(Unknown1C->Unknown8C[i])->Unknown8A0)->Unknown04) {
                    found = true;
                }
            }
        }
        int pad = 0;
        if (found || (D_00285290.func_00182690(&pad) == 0xD && Unknown1C->func_00100528(pad))) {
            if (D_002852F8.getGame()->Unknown38->func_001A36E8()->Flags) {
                D_002852F8.getGame()->Unknown38->func_001A36E8()->func_001E5998(pad);
            } else {
                D_0028ABE0.setActivePad(pad);
                Unknown38->func_001A32E0(pad);
                if (D_0028ABE0.MenuDepth) {
                    D_0028ABE0.activate(1);
                } else {
                    Unknown38->func_001A32B0(6, -1);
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

INCLUDE_ASM("_Unknown/tu_00186EC8", _GLOBAL_$I$func_00186EC8__5cGame);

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
