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

extern cMenuSys gMenuSystem;

#include "main/gametable.h"
extern cGameData gGameData;

extern "C" {
extern "C" void restartView(cBxCamera* camera);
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
class cUnknownGame34 { // the fence meshes (object/objnodes)
public:
    cUnknownGame34(int count);
    ~cUnknownGame34();
    char Unknown0[8];
};
extern "C" {
// Not named yet, in units that are not split.
void stopScript(cBxCamera* camera);
void func_0015C980();
}
extern tRaceRoster D_0027B810;
extern char D_002795B8[];
extern int kUpdateBuckets[11]; // the buckets updated each frame, then merged, and those updated while paused
extern int kPausedUpdateBuckets[3];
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
void func_001CB670(cUnknown2913B0* state);
int SYNCTASK_run(int value);
}
void func_001BF350(cGame* game);
extern cPadCache gPadCache;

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
    if (view < ai->NumberOfPlayersAllocated) {
        tUnknownPlayer* player = reinterpret_cast<tUnknownPlayer*>(ai->Players[view]);
        rider = player ? player->Boarder : 0;
    } else if (view < ai->NumberOfRidersAllocated) {
        rider = ai->Boarders[ai->NumberOfRidersAllocated - view - 1];
    }
    return rider;
}

extern "C" {
// Deleting destructors in units that are not split.
void func_0021B420__14cSurfPropCache(cSurfPropCache* object);
void func_0021C648(cAIUnknown2C* object);
void func_00222170(void* object);
void purge__9cBlockMan(tMemPool* pool); // cBlockMan frees the pool's blocks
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
class cModelsObjNode : public cBxObjNode { // the models
public:
    cModelsObjNode(int bucket) : cBxObjNode(bucket) {}
    virtual ~cModelsObjNode();
    char Unknown0C[0];
};
class cTerrainObjNode : public cBxObjNode { // the terrain
public:
    cTerrainObjNode(int bucket) : cBxObjNode(bucket) {}
    virtual ~cTerrainObjNode();
};
class cUnknown2B6D60 : public cBxObjNode { // the lens flares
public:
    cUnknown2B6D60(int bucket) : cBxObjNode(bucket) {}
    virtual ~cUnknown2B6D60();
};
class cUnknown2B6DB0 { // the sky (object/objnodes)
public:
    cUnknown2B6DB0(int bucket);
    char Unknown00[0x3C];
};
class cSnowFallMan : public cBxObjNode { // visualfx/snowfall
public:
    cSnowFallMan(int bucket);
    void setDensity(float density);
    void setRange(float first, float second);
    char Unknown0C[0x4D0 - 0xC];
};
class cUnknown1D7CE8 { // visualfx/fxloader
public:
    cUnknown1D7CE8();
    char Unknown00[0x78];
    int Unknown78[3]; // texture handles
    char Unknown84[4];
};
extern "C" {
void func_0021BE10(cWorldConf* courses);
void func_00221B88(cCourseData* table, int course);
void func_001934D0(cReplay* replay, int riders);
}

inline cAI::cAI(int bucket) : cBxObjNode(bucket)
{
    BoarderLoad.func_001E94D0();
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

// What a camera's shot says (getSharedShot).
struct tUnknownShot {
    float Position[3];
    float Heading; // the three angles (descriptive)
    float Pitch;
    float Roll;
    float FieldOfView;
    float Unknown1C;
    float Unknown20;
};
char* getSharedShot(char* camera);

// The list cHighlightPlaylist is, as this file makes it.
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
    cCameraTrack Unknown50[4];
    tUnknownNewList Unknown38E0;
    char Unknown3928[0x40];
    cHighlight Unknown3968[64];
    char Unknown3E68[0x100];
    tFrame Unknown3F68[128];
    char Unknown5D68[0x40];
};
#endif

INCLUDE_ASM("main/game", Init__5cGame);
#ifdef SKIP_ASM
// 92.2%: differing rows checked against the assembly; saved registers, the order of the first stores and of two
// stores that put 1 in the draw state, and the upper-casing loop's copies; retail forms the pad options' address
// before the first call and names this unit's vtables by address.
// Loads a race: makes the game's managers, its views, its fonts and overlays (SSX Tricky's Init).
void cGame::Init()
{
    tUnknownPadOptions* options = reinterpret_cast<tUnknownPadOptions*>(reinterpret_cast<char*>(&gGameData) + 0x714);
    D_002C5938.func_0021B630();
    D_00295E90.func_00168750(0);
    gPadCache.GetPad(0)->setMotorsOn(options->Rumble[0] != 0);
    gPadCache.GetPad(1)->setMotorsOn(options->Rumble[1] != 0);
    LeaderView = 0;
    AIPaused = 0;
    DynamicLOD = false;
    Unknown6C = 1.0f;
    seedAIRandom(D_0027B810.Unknown280);
    FrameRate = -1.0f;
    IsLeaving = false;
    UpdatesSinceAudio = 0;
    reinterpret_cast<cBlockMan*>(&D_00298590)->init(12, D_002B37C0);
    reinterpret_cast<cBlockMan*>(&gBlockMan)->init(4, D_002B3820);
    gBucketMan.init(kNumBuckets);
    gBucketMan.setsortflag(3);
    AIWorld = new ("AIWorld", kZeroFill) cAIWorld(kBucket_Effects);
    AI = new ("AI", kZeroFill) cAI(kBucket_AI);
    PreAI = new ("PREAI", kZeroFill) cPreAI(kBucket_PreAI);
    if (D_0027B810.Mode != 6) {
        tUnknownNewReplay* replay = new ("ReplayMan", kZeroFill) tUnknownNewReplay;
        Replay = reinterpret_cast<cReplay*>(replay);
        Replay->init();
    } else {
        Replay = 0;
    }
    SnowCache = reinterpret_cast<cSurfPropCache*>(new ("SnowCache", kZeroFill) tUnknownNewSnowCache);
    SnowCache->func_0021AA98();
    OverlapMan = new ("OverlapMan", kZeroFill) cOverlapMan;
    CourseIndex = D_002852F8.ModelNames.findId(D_0027B810.Track);
    WorldConf = reinterpret_cast<cWorldConf*>(new ("WorldConf", kZeroFill) tUnknownNewWorldConf);
    func_0021BE10(WorldConf);
    int course = bracket(0, gGameData.getTrack(), 10);
    ASSERT((unsigned int)course < 11);
    CourseConf = &WorldConf->Configs[course];
    ClearColour = tRGB(CourseConf->Unknown48[0] / 255.0f, CourseConf->Unknown48[1] / 255.0f,
                     CourseConf->Unknown48[2] / 255.0f);
    initWorld(AIWorld);
    AI->func_00100130();
    SideBySide = 0;
    createViews();
    if (Replay) {
        func_001934D0(Replay, AI->NumberOfRidersAllocated);
    }
    cUnknown1D7CE8* loader = new ("EffectsLoader", 0) cUnknown1D7CE8;
    Unknown7C = loader;
    tUnknownEffectTextures* textures = *reinterpret_cast<tUnknownEffectTextures**>(&D_002913B0);
    textures->Effect[0] = loader->Unknown78[0];
    textures->Effect[1] = loader->Unknown78[1];
    textures->Effect[2] = loader->Unknown78[2];
    PostAI = new ("PostAI", 0) cPostAI(kBucket_PostAI);
    ParticleMan = new ("PowerFX Particles", 0) cParticleMan(kBucket_Effects);
    if (AI->NumberOfRidersAllocated < 3) {
        IsSnowing = frand(0.0f, 1.0f) < CourseConf->Unknown54;
    } else {
        IsSnowing = false;
    }
    cSnowFallMan* snow = new ("SnowFallMan", 0) cSnowFallMan(kBucket_Effects);
    SnowDensity = frand(0.0f, 1.0f) * 0.15f + 0.05f;
    snow->setDensity(SnowDensity);
    float slow = frand(0.0f, 1.0f) + 5.0f;
    snow->setRange(slow, 7.0f - frand(0.0f, 1.0f));
    TitleFont = new ("HudFont", 0) cFont;
    TitleFont->loadFont("data/fonts/hemi.sfn", 0);
    MenuFont = new ("LocaleFont", 0) cFont;
    MenuFont->loadFont("data/fonts/locale.sfn", 0);
    MenuFont->ScaleY = 1.0f;
    MenuFont->ScaleX = 1.25f;
    gMenuSystem.init();
    gMenuSystem.Font = TitleFont;
    D_002852F8.openCourseArchive(CourseIndex);
    func_00221B88(&gCourseData, CourseIndex);
    int patchSet = *reinterpret_cast<int*>(reinterpret_cast<char*>(&gCourseData) + 0xAE0);
    if (patchSet >= 0) {
        D_002852F8.Unknown6D8->Unknown020 = 1;
        D_002852F8.Unknown6D8->Unknown5BC = patchSet;
        D_002852F8.Unknown6D8->Unknown024 = 1;
    } else {
        D_002852F8.Unknown6D8->Unknown024 = 0;
    }
    char name[0x40];
    libc__strcpy_newlib_(name, getModelEntryName(&D_002852F8.ModelNames, CourseIndex));
    for (int i = 0; name[i]; i++) {
        int c = name[i]; // to upper case
        name[i] = static_cast<unsigned int>(c - 'a') < 26 ? c - 0x20 : c;
    }
    gpBXAudio->func_00206A00(name);
    if (D_0027B810.Mode == 6) {
        LessonMan = new ("LessonMan", 0) cLessonMan(&AI->BoarderLoad, kBucket_Lesson);
    } else {
        LessonMan = 0;
    }
    OverlayMan = new ("OverlayNode", 0) cOverlayMan(12);
    new ("ModelsNode", 0) cModelsObjNode(kBucket_Models);
    new ("SkyNode", 0) cUnknown2B6DB0(kBucket_Background);
    new ("TerrainNode", 0) cTerrainObjNode(0);
    new ("LensFlares", 0) cUnknown2B6D60(kBucket_Models);
    Unknown34 = new ("FlexPanelMan", 0) cUnknownGame34(0x28);
    func_00187DD8(getHUDDetail());
    func_00187E10(getBrightness());
    setSplitMode(getSplitMode());
    D_002852F8.func_0018A188();
}
#endif

INCLUDE_ASM("main/game", _$_5cGame);
#ifdef SKIP_ASM
// 97.1%: differing rows checked against the assembly; the order of one load and store around the first font's
// purge, and retail forms gBucketMan's address without a relocation.
// The end of a race (the counterpart of SSX Tricky's destructor).
cGame::~cGame()
{
    if (Replay) {
        Replay->purge();
    }
    delete reinterpret_cast<cUnknown18A028*>(Replay);
    delete reinterpret_cast<cUnknownWorldBase*>(OverlayMan);
    D_0028AC18[0] = 0;
    TitleFont->purge();
    delete TitleFont;
    MenuFont->purge();
    delete MenuFont;
    D_00295E90.func_00168730();
    tRGB black(0.0f, 0.0f, 0.0f);
    setClearColour(&D_002913B0, black);
    shutdownWorld(AIWorld);
    delete reinterpret_cast<cUnknownWorldBase*>(AIWorld);
    delete reinterpret_cast<cUnknownWorldBase*>(PreAI);
    reinterpret_cast<cUnknownAIBase*>(AI)->purge();
    delete reinterpret_cast<cUnknownWorldBase*>(AI);
    deleteViews();
    func_0021B420__14cSurfPropCache(SnowCache);
    delete SnowCache;
    CourseConf = 0;
    func_0021C648(reinterpret_cast<cAIUnknown2C*>(WorldConf));
    delete WorldConf;
    WorldConf = 0;
    delete reinterpret_cast<cUnknownWorldBase*>(PostAI);
    delete reinterpret_cast<cUnknownWorldBase*>(LessonMan);
    delete reinterpret_cast<cUnknownWorldBase*>(ParticleMan);
    gBucketMan.purge();
    ParticleMan = 0;
    purge__9cBlockMan(&D_00298590);
    delete OverlapMan;
    delete reinterpret_cast<cUnknown189FD8*>(Unknown7C);
    Unknown7C = 0;
    func_00222170(&gCourseData);
    delete reinterpret_cast<cUnknownGame34*>(Unknown34);
    purge__9cBlockMan(&gBlockMan);
    D_002913B0.Unknown298 = 1;
    reinterpret_cast<cUnknown146910*>(D_002795B8)->func_00146B60(1);
}
#endif

INCLUDE_ASM("main/game", isPaused__5cGame);
#ifdef SKIP_ASM
bool cGame::isPaused()
{
    bool paused = false;
    if (AIPaused || gMenuSystem.isActive() || (Replay && Replay->isPauseAI()) || OverlayMan->isGamePaused()) {
        paused = true;
    }
    return paused;
}
#endif

INCLUDE_ASM("main/game", isPausedOrInMenu__5cGame);
#ifdef SKIP_ASM
bool cGame::isPausedOrInMenu()
{
    bool paused = false;
    if (AIPaused || gMenuSystem.isActive() || OverlayMan->isGamePaused()) {
        paused = true;
    }
    return paused;
}
#endif

INCLUDE_ASM("main/game", getHUDDetail__5cGame);
#ifdef SKIP_ASM
int cGame::getHUDDetail()
{
    return gGameData.getOptions()->Unknown75C;
}
#endif

INCLUDE_ASM("main/game", func_00187DD8__5cGamei);
#ifdef SKIP_ASM
void cGame::func_00187DD8(int value)
{
    if (value != gGameData.getOptions()->Unknown75C) {
        gGameData.getOptions()->Unknown75C = value;
        gGameData.HasUnsavedChanges = 1;
    }
}
#endif

INCLUDE_ASM("main/game", getBrightness__5cGame);
#ifdef SKIP_ASM
float cGame::getBrightness()
{
    return gGameData.getOptions()->Unknown760;
}
#endif

INCLUDE_ASM("main/game", func_00187E10__5cGamef);
#ifdef SKIP_ASM
// 90.8%: checked against the assembly; the behaviour is the same; retail builds the saved colour at sp+0x10 and
// copies it to sp+0 (as in the render options handler).
// Sets the screen's brightness and remembers it.
void cGame::func_00187E10(float brightness)
{
    tRGB colour = getStateColour(&D_002913B0);
    D_002913B0.Brightness = bracket(0.0f, brightness + 0.5f, 2.0f);
    setStateColour(&D_002913B0, colour);
    if (brightness != gGameData.getOptions()->Unknown760) {
        gGameData.getOptions()->Unknown760 = brightness;
        gGameData.HasUnsavedChanges = 1;
    }
}
#endif

INCLUDE_ASM("main/game", getSplitMode__5cGame);
#ifdef SKIP_ASM
bool cGame::getSplitMode()
{
    return gGameData.getOptions()->Unknown73C != 0;
}
#endif

INCLUDE_ASM("main/game", setSplitMode__5cGamei);
#ifdef SKIP_ASM
void cGame::setSplitMode(int value)
{
    SideBySide = value ^ 1;
    divideScreen(this);
    if (value != gGameData.getOptions()->Unknown73C) {
        gGameData.getOptions()->Unknown73C = value;
        gGameData.HasUnsavedChanges = 1;
    }
}
#endif

INCLUDE_ASM("main/game", func_001880F0__5cGamei);
#ifdef SKIP_ASM
// Whether the rider with this id is the one to follow (SSX Tricky's func_0017F1F0).
bool cGame::func_001880F0(int id)
{
    if (D_002852F8.getGame()->Replay && D_002852F8.getGame()->Replay->isPlayback()) {
        for (int i = 0; i < D_002852F8.getGame()->AI->NumberOfRidersAllocated; i++) {
            if (D_002852F8.getGame()->Replay->isCameraTarget(D_002852F8.getGame()->func_00189B78(i)) &&
                reinterpret_cast<tUnknownRider*>(D_002852F8.getGame()->func_00189B78(i))->Unknown390 == id) {
                return true;
            }
        }
        return false;
    }
    int best = 0;
    int bestValue = 30000;
    for (int i = 0; i < NumViews; i++) {
        tUnknownRider* rider = reinterpret_cast<tUnknownRider*>(func_00181D40(i)->Boarder);
        if (rider->Unknown9C < bestValue) {
            best = rider->Unknown390;
            bestValue = rider->Unknown9C;
        }
    }
    return id == best;
}
#endif

INCLUDE_ASM("main/game", restartCameras__5cGame);
#ifdef SKIP_ASM
void cGame::restartCameras()
{
    for (int i = 0; i < NumViews; i++) {
        restartView(Views[i].Camera);
    }
}
#endif

INCLUDE_ASM("main/game", func_00188270__5cGame);
#ifdef SKIP_ASM
// 76.3%: checked against the assembly; the behaviour is the same; registers, the frame's layout (retail reaches the
// matrices through saved registers, ours from sp) and one extra copy of the product.
// The views' matrices from their cameras' shots.
void cGame::func_00188270()
{
    for (int i = 0; i < NumViews; i++) {
        tUnknownShot* shot =
            reinterpret_cast<tUnknownShot*>(getSharedShot(reinterpret_cast<char*>(Views[i].Camera)));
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

INCLUDE_ASM("main/game", createViews__5cGame);
#ifdef SKIP_ASM
// Makes the cameras (SSX Tricky's func_00180030).
void cGame::createViews()
{
    if (AI->NumberOfPlayersAllocated >= 0) {
        if (AI->NumberOfPlayersAllocated < 2) {
            NumViews = 1;
        } else if (AI->NumberOfPlayersAllocated < 4) {
            NumViews = 2;
        }
    }
    UsualNumViews = NumViews;
    CamControl = new ("CamController", 0x80000000) cCamControl(kBucket_Cameras);
    ASSERT(NumViews <= 4);
    for (int i = 0; i < NumViews; i++) {
        Views[i].Camera = new ("Camera", 0x80000000) cBxCamera;
        func_0015F500(CamControl, Views[i].Camera);
        if (i < AI->NumberOfPlayersAllocated) {
            tUnknownPlayer* player = reinterpret_cast<tUnknownPlayer*>(AI->Players[i]);
            Views[i].Boarder = player ? player->Boarder : 0;
        } else if (i < AI->NumberOfRidersAllocated) {
            Views[i].Boarder = AI->Boarders[AI->NumberOfRidersAllocated - i - 1];
        } else {
            Views[i].Boarder = AI->Boarders[0];
        }
        reinterpret_cast<tUnknownRiderView*>(Views[i].Boarder)->Unknown24 = i;
        func_0015BBE0(Views[i].Camera, Views[i].Boarder);
    }
    divideScreen(this);
}
#endif

INCLUDE_ASM("main/game", deleteViews__5cGame);
#ifdef SKIP_ASM
// Deletes the cameras.
void cGame::deleteViews()
{
    for (int i = 0; i < NumViews; i++) {
        delete reinterpret_cast<cUnknownCameraBase*>(func_00181D40(i)->Camera);
    }
    delete reinterpret_cast<cUnknownCamControlBase*>(CamControl);
}
#endif

INCLUDE_ASM("main/game", divideScreen__FP5cGame);
#ifdef SKIP_ASM
// Divides the screen between the views.
void divideScreen(cGame* game)
{
    int width = D_002913B0.Unknown240;
    int height = D_002913B0.Unknown244;
    switch (game->NumViews) {
    case 1:
        game->func_00181D40(0)->Window = tRect(0, 0, width, height);
        break;
    case 2:
        if (game->SideBySide) {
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

INCLUDE_ASM("main/game", func_001890D0__5cGame);
#ifdef SKIP_ASM
// 87.9%: checked against the assembly; the behaviour is the same; retail computes the second view's address after
// the copy, reading the index again.
// Puts the views back in their order and the cameras on their riders (SSX Tricky's func_00180518).
void cGame::func_001890D0()
{
    if (LeaderView > 0) {
        tGameView view = Views[0];
        Views[0] = Views[LeaderView];
        Views[LeaderView] = view;
    }
    for (int i = 0; i < NumViews; i++) {
        cBoarder* rider = getViewRider(AI, i);
        reinterpret_cast<tUnknownRiderView*>(Views[i].Boarder)->Unknown24 = i;
        func_0015BBE0(Views[i].Camera, rider);
    }
    LeaderView = 0;
}
#endif

INCLUDE_ASM("main/game", getLeader__5cGame);
#ifdef SKIP_ASM
// The view of the leading rider (SSX Tricky's func_00180760).
int cGame::getLeader()
{
    int leader = -1;
    if (D_0027B810.Mode == 5 || D_0027B810.Mode == 3) {
        float best = 0.0f;
        for (int i = 0; i < NumViews; i++) {
            float score = reinterpret_cast<tUnknownRider*>(func_00181D40(i)->Boarder)->getScore().Unknown0D0;
            if (best < score || leader == -1) {
                best = score;
                leader = i;
            }
        }
    } else {
        float best = 0.0f;
        for (int i = 0; i < NumViews; i++) {
            float value = reinterpret_cast<tUnknownRider*>(func_00181D40(i)->Boarder)->Unknown0348;
            if (value < best || leader == -1) {
                best = value;
                leader = i;
            }
        }
    }
    return leader;
}
#endif

INCLUDE_ASM("main/game", func_00189438__5cGame);
#ifdef SKIP_ASM
// 83.6%: checked against the assembly; the behaviour is the same; retail computes the second view's address after
// the copy, reading the index again.
// Gives the leading rider the first view (SSX Tricky's func_00180848).
void cGame::func_00189438()
{
    LeaderView = 0;
    if (NumViews >= 2) {
        int leader = getLeader();
        if (leader > 0) {
            LeaderView = leader;
            tGameView view = Views[0];
            Views[0] = Views[LeaderView];
            Views[LeaderView] = view;
        }
    }
}
#endif

INCLUDE_ASM("main/game", func_00189640__5cGame);
#ifdef SKIP_ASM
// Restarts the race.
void cGame::func_00189640()
{
    D_002852F8.func_001839D0(0);
    func_001890D0();
    for (int i = 0; i < UsualNumViews; i++) {
        func_00181D40(i)->Camera->func_0015B980();
    }
    stopScript(func_00181D40(0)->Camera);
    func_0015C980();
    if (Replay) {
        Replay->reset();
    }
    if (LessonMan) {
        LessonMan->func_0012FDC8();
    }
    AI->restart();
    restartWorld(AIWorld);
    gpBXAudio->func_001FA9F0();
    D_002852F8.func_001839D0(1);
}
#endif

INCLUDE_ASM("main/game", func_00189730__5cGame);
#ifdef SKIP_ASM
void cGame::func_00189730()
{
    D_002852F8.func_001839D0(0);
    func_001890D0();
    for (int i = 0; i < UsualNumViews; i++) {
        func_00181D40(i)->Camera->func_0015B980();
    }
    stopScript(func_00181D40(0)->Camera);
    func_0015C980();
    if (Replay) {
        Replay->reset();
    }
    if (LessonMan) {
        LessonMan->func_0012FDC8();
    }
    AI->func_00100BB8();
    restartWorld(AIWorld);
    gpBXAudio->func_001FA9F0();
    D_002852F8.func_001839D0(1);
}
#endif

INCLUDE_ASM("main/game", func_00189820__5cGame);
#ifdef SKIP_ASM
void cGame::func_00189820()
{
    DebugMenu->func_0018CF28();
    AI->func_001006F0(1, 0);
    resetWorld(AIWorld);
    if (Replay) {
        gGameData.func_00156E40();
        if (Replay->Loaded) {
            gpBXAudio->StartEvent();
            gpBXAudio->PauseAudio();
            OverlayMan->func_001A32E0(gGameData.Unknown1668);
            OverlayMan->showOverlay(9, -1);
            OverlayMan->getReplayOverlay()->func_001E5608(1);
            reinterpret_cast<cUnknown146910*>(D_002795B8)->func_00147088();
        }
    }
}
#endif

INCLUDE_ASM("main/game", func_00189900__5cGame);
#ifdef SKIP_ASM
// 79.3%: checked against the assembly; the behaviour is the same; one register more is saved and the loop keeps the
// addresses differently.
// Runs the race until it is left.
void cGame::func_00189900()
{
    DebugMenu = new ("DebugMenu", 0x80000000) cDebugMenu;
    func_00189820();
    gpBXAudio->func_001FA0C8();
    D_002852F8.func_00184088();
    D_00295E90.func_00168740();
    setClearColour(&D_002913B0, ClearColour);
    divideScreen(this);
    LastDrawTick = D_002852F8.Unknown6DC;
    D_002852F8.func_001839D0(1);

    int frames = 0;
    while (!IsLeaving) {
        if (gPadCache.GetInputs()) {
            func_00189C70();
            frames++;
        } else if (!IsLeaving && frames) {
            if (D_002913B0.func_001C3A08() && !IsLeaving) {
                func_001BF350(this);
                SYNCTASK_run(0);
                reinterpret_cast<cUnknownAudioBase*>(gpBXAudio)->update(frames / 60.0f);
                frames = 0;
            }
        }
    }
    while (!D_002913B0.func_001C3A58()) {
    }
    func_001CB670(&D_002913B0);
    gpBXAudio->func_001FA8A8();
    D_002852F8.func_001839D0(0);
    delete DebugMenu;
    DebugMenu = 0;
}
#endif

INCLUDE_ASM("main/game", getCamera__Fi);
#ifdef SKIP_ASM
cBxCamera* getCamera(int index)
{
    cGame* game = D_002852F8.getGame();
    if (index < game->NumViews) {
        return game->func_00181D40(index)->Camera;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/game", func_00189B78__5cGamei);
#ifdef SKIP_ASM
cBoarder* cGame::func_00189B78(int index)
{
    ASSERT(index >= 0 && index < AI->NumberOfRidersAllocated);
    return AI->Boarders[index];
}
#endif

INCLUDE_ASM("main/game", func_00189BA8__5cGame);
#ifdef SKIP_ASM
// Updates the buckets (SSX Tricky's func_001814C0).
void cGame::func_00189BA8()
{
    if (isPaused()) {
        for (int i = 0; i < 3; i++) {
            gBucketMan.updateBucket(kPausedUpdateBuckets[i]);
        }
    } else {
        for (int i = 0; i < 11; i++) {
            gBucketMan.updateBucket(kUpdateBuckets[i]);
        }
        for (int i = 0; i < 1; i++) {
            gBucketMan.mergeBucket(D_002C4E40[i]);
        }
        gBucketMan.updateBucket(12);
    }
}
#endif

INCLUDE_ASM("main/game", func_00189C70__5cGame);
#ifdef SKIP_ASM
// One frame (SSX Tricky's func_00181638).
void cGame::func_00189C70()
{
    if (Replay) {
        func_001957C8__7cReplay(Replay);
    }
    func_00189BA8();
    if (gMenuSystem.isActive()) {
        gMenuSystem.input();
    } else if (!OverlayMan->isInputBlocked() && reinterpret_cast<tUnknownAI*>(AI)->Unknown24 != 1 &&
               reinterpret_cast<tUnknownAI*>(AI)->Unknown24 != 6) {
        bool found = false;
        if (!Replay || !Replay->Loaded) {
            for (int i = 0; i < AI->NumberOfPlayersAllocated; i++) {
                if (!(*reinterpret_cast<tUnknownPlayer*>(AI->Players[i])->Unknown8A0)->Unknown04) {
                    found = true;
                }
            }
        }
        int pad = 0;
        if (found || (gPadCache.func_00182690(&pad) == 0xD && AI->func_00100528(pad))) {
            if (D_002852F8.getGame()->OverlayMan->getReplayOverlay()->Flags) {
                D_002852F8.getGame()->OverlayMan->getReplayOverlay()->func_001E5998(pad);
            } else {
                gMenuSystem.setActivePad(pad);
                OverlayMan->func_001A32E0(pad);
                if (gMenuSystem.MenuDepth) {
                    gMenuSystem.activate(1);
                } else {
                    OverlayMan->showOverlay(6, -1);
                }
            }
        }
    }
    gBucketMan.updateBucket(9);
    func_00188270();
    UpdatesSinceAudio++;
}
#endif

INCLUDE_ASM("main/game", func_00189E40__Fv);
#ifdef SKIP_ASM
// SSX Tricky's func_001818C0.
void func_00189E40()
{
    D_00295E90.Unknown3D4->identity();
    D_002913B0.setView(*D_00295E90.Unknown3D4);
    D_0028AD40[0] = 0.002f;
}
#endif

INCLUDE_ASM("main/game", _GLOBAL_$I$Init__5cGame);

INCLUDE_ASM("main/game", _$_14cUnknown189FD8);
#ifdef SKIP_ASM
cUnknown189FD8::~cUnknown189FD8()
{
}
#endif

INCLUDE_ASM("main/game", func_00189FF8__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::func_00189FF8()
{
    D_002913B0.func_001C4F10();
}
#endif

INCLUDE_ASM("main/game", func_0018A008__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::func_0018A008()
{
    D_002913B0.func_001C4EF0();
}
#endif

INCLUDE_ASM("main/game", func_0018A018__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_0018A018(int value)
{
    D_002913B0.func_001C4EE8(value);
}
#endif

INCLUDE_ASM("main/game", _$_14cUnknown18A028);
#ifdef SKIP_ASM
cUnknown18A028::~cUnknown18A028()
{
}
#endif

INCLUDE_ASM("main/game", func_0018A0E0__14cUnknown18A0E0);
#ifdef SKIP_ASM
void cUnknown18A0E0::func_0018A0E0()
{
    Unknown00 = 0;
    Unknown04 = 0;
    MEM_fill(Unknown08, 0, sizeof(Unknown08));
}
#endif

INCLUDE_ASM("main/game", _$_14cUnknown18A100);
#ifdef SKIP_ASM
cUnknown18A100::~cUnknown18A100()
{
}
#endif

INCLUDE_ASM("main/game", _$_14cUnknown18A120);
#ifdef SKIP_ASM
cUnknown18A120::~cUnknown18A120()
{
}
#endif

INCLUDE_ASM("main/game", func_0018A170__Fv);
#ifdef SKIP_ASM
void func_0018A170()
{
}
#endif

INCLUDE_ASM("main/game", func_0018A178__Fv);
#ifdef SKIP_ASM
void func_0018A178()
{
}
#endif

INCLUDE_ASM("main/game", func_0018A180__Fv);
#ifdef SKIP_ASM
void func_0018A180()
{
}
#endif

INCLUDE_ASM("main/game", func_0018A188__12cApplication);
#ifdef SKIP_ASM
void cApplication::func_0018A188()
{
    CourseArchive.close();
}
#endif

INCLUDE_ASM("main/game", _$_14cUnknown18A190);
#ifdef SKIP_ASM
cUnknown18A190::~cUnknown18A190()
{
}
#endif

INCLUDE_ASM("main/game", func_0018A1B0__FRC8t3Vectorf);
#ifdef SKIP_ASM
// Descriptive: a vector divided by a number, component by component.
t3Vector func_0018A1B0(const t3Vector& v, float scale)
{
    return t3Vector(v.Vector.X / scale, v.Vector.Y / scale, v.Vector.Z / scale);
}
#endif

INCLUDE_ASM("main/game", func_0018A1E0__FRC8t3VectorT0);
#ifdef SKIP_ASM
// Descriptive: the dot product.
float func_0018A1E0(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
#endif

INCLUDE_ASM("main/game", func_0018A210__FPv);
#ifdef SKIP_ASM
// The file's copy of the memory header's delete (see bx/bxobjnode.cpp).
void func_0018A210(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
int kUpdateBuckets[11] = { 0, 1, 2, 3, 5, 6, 7, 8, 4, 10, 11 };

int kPausedUpdateBuckets[3] = { 8, 10, 12 };
#endif

#ifdef SKIP_ASM
// The block pools: how many blocks each has and their size.
extern const tBlockPoolDesc D_002B37C0[12] = {
    { 10, 32 },
    { 20, 48 },
    { 30, 64 },
    { 40, 96 },
    { 50, 128 },
    { 50, 512 },
    { 50, 960 },
    { 350, 1024 },
    { 32, 2048 },
    { 1, 4096 },
    { 1, 8192 },
    { 1, 16384 },
};
#endif
