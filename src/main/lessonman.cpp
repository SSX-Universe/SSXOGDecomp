#include "common.h"
#ifdef SKIP_ASM
#include "string.h"
#include "bxassert.h"
#include "realmem.h"
#include "filesys.h"
#include "main/loadmodules.h"
#include "main/gamedata.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "render/font.h"
#include "sound/bxaudio.h"
#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "bx/bxutil.h"
#include "camera/camera.h"
#include "util/menu.h"
#include "ui/overlayman.h"
#include "ui/overlays.h"
#include "render/unknown295e90.h"
#include "render/unknown337fe8.h"
#include "render/ps2graphicsman.h"
#include "_Unknown/tu_0019AA08.h"
#include "_Unknown/tu_001EC068.h"
#include "path/pathsys.h"
#include "ai/riderplayer.h"
#include "ai/ai.h"
#include "ai/boarder.h"
#include "main/game.h"
#include "main/gametable.h"
#include "main/lessonman.h"
#include "ui/overlaycolours.h"
#include "ui/overlaytextcolours.h"

// The unit of the lesson manager (descriptive file name; the real one isn't known).

class cUnknown146910 {
public:
    void streamLessonBanks();

    char Unknown00[0x20]; // larger than small data
};
extern cUnknown146910 D_002795B8;
extern cMenuSys gMenuSystem;
extern cPathSys gPaths;
extern cGameData gGameData;
extern const char D_002C4110[]; // the name the lesson's rider is allocated with
extern const char D_002AA108[]; // "RaceStart"
extern char D_002C4138[];       // "RaceEnd"
extern int D_0027BC08[];
// The clips the rider picks from, for each of four characters (descriptive account).
extern int D_002C4118[2];
extern int D_002C4120[2];
extern int D_002C4128[2];
extern int D_002C4130[2];
extern int D_002AA118[3];
extern int D_002AA128[3];
extern int D_002AA138[3];
extern int D_002AA148[3];

const unsigned short* func_00234E80(cUnknownTextTable* table, int id);
int func_0019A998(int id);
void setLightMats(tLightMats* mats, const t4Vector* ambient, const t4Vector* direction0, const t4Vector* colour0,
                   const t4Vector* direction1, const t4Vector* colour1, const t4Vector* direction2,
                   const t4Vector* colour2);
void resetWorld(cAIWorld* world);

// The flags of a rider's parts, passed to the loader by value.
struct tPartFlags {
    void func_001E93B8();

    int Unknown0;
};

// What the lesson reads of the human player (descriptive view): the rider, and his input at 0x8A0 of the handler.
struct tLessonPlayerView {
    /* 0x000 */ cBoarder* Rider;
    /* 0x004 */ char Unknown004[0x89C];
    /* 0x8A0 */ cInput* Input;
};

// The rider's roster entry, as far as used here: which character he is.
struct tLessonRosterView {
    /* 0x00 */ char Unknown00[0x24];
    /* 0x24 */ int Character;
};

// The pose of the rider's model that the close-up is framed on (descriptive view).
struct tLessonModelView {
    /* 0x0000 */ char Unknown0000[0x472C];
    /* 0x472C */ t3Vector Offset;
    /* 0x4738 */ int Unknown4738;
    /* 0x473C */ float Scale;
};

static inline int characterOf(cBoarder* rider)
{
    return reinterpret_cast<tLessonRosterView*>(rider->Entry)->Character;
}

static inline cUnknown151980* playerOf(cBoarder* rider)
{
    return static_cast<cUnknown151980*>(rider->Unknown6CF4);
}

static inline tLessonPlayerView* humanPlayer()
{
    return reinterpret_cast<tLessonPlayerView*>(D_002852F8.getGame()->AI->Players[0]);
}

// The second rider of the race being set up: the one who shows the tricks (descriptive account).
static inline tRacePlayer* lessonDemonstrator(cGameData* table)
{
    return &table->Roster.Players[1];
}

// Descriptive names (inlines of the original, inferred from the two asserted depths): the view and matrix stacks.
static inline void pushView(cUnknown295E90& graphics)
{
    ASSERT(graphics.View < 3);
    graphics.Views[graphics.View + 1] = graphics.Views[graphics.View];
    graphics.View++;
}

static inline void pushMatrix(cUnknown295E90& graphics)
{
    ASSERT(graphics.Unknown3D0 < 12);
    graphics.Unknown3D4[1] = *graphics.Unknown3D4;
    graphics.Unknown3D4++;
    graphics.Unknown3D0++;
}

static inline void popMatrix(cUnknown295E90& graphics)
{
    graphics.Unknown3D0--;
    graphics.Unknown3D4--;
    D_002913B0.setView(*graphics.Unknown3D4);
}

static inline cBackdropOverlay* backdrop()
{
    return static_cast<cBackdropOverlay*>(D_002852F8.getGame()->OverlayMan->func_001A3750());
}

extern "C" {
void updateBoarderAnim(void* player, float value);
void func_0014C0F0(void* player);
void func_001E9070(tUnknown1E8970* loader, cBoarder* rider, int flag, tPartFlags flags);
void func_001A90B8(cScreenOverlay* overlay, int picture, int flags, float x, float y, float width, float height);
void func_001AA9D8(cScreenOverlay* overlay, const unsigned short* title, const unsigned short** lines, int count,
                   int selected, int picture, float x, float y);
void func_00131848(cUnknown295E90* graphics);
void func_00131838(cUnknown295E90* graphics);
void func_00131958(cUnknown295E90* graphics, float fov, float zNear, float zFar);
}
void func_001BD328(cUnknown295E90* graphics, const t4Vector* position, float pitch, float yaw, float roll);

void func_00130728(cLessonMan* man, cScreenOverlay* overlay);
void func_00130860(cLessonMan* man, cScreenOverlay* overlay);
void func_00130868(cLessonMan* man, cScreenOverlay* overlay);
void func_00130870(cLessonMan* man, cScreenOverlay* overlay);
void func_00130990(cLessonMan* man, cScreenOverlay* overlay);
void func_00130AB0(cLessonMan* man);

#endif

INCLUDE_ASM("main/lessonman", func_0012F290__11tLessonAnim);
#ifdef SKIP_ASM
void tLessonAnim::func_0012F290()
{
    func_0012F298();
}
#endif

INCLUDE_ASM("main/lessonman", func_0012F298__11tLessonAnim);
#ifdef SKIP_ASM
void tLessonAnim::func_0012F298()
{
    Time = 0.0f;
    Frame = 0;
    State = 0;
}
#endif

INCLUDE_ASM("main/lessonman", func_0012F2A8__11tLessonAnim);
#ifdef SKIP_ASM
void tLessonAnim::func_0012F2A8()
{
    switch (State) {
    case 0:
        Time = 0.0f;
        Frame = 0;
        break;
    case 1:
        Frame = NumFrames - 1;
        Time = Duration;
        break;
    case 2:
        Time += 1.0f / 60.0f;
        if (Time >= Duration) {
            Time = Duration;
            State = 1;
        }
        Frame = static_cast<int>(EA::Math::fFloor(Time / Duration * (NumFrames - 1)));
        ASSERT(Frame >= 0 && Frame < NumFrames);
        break;
    case 3:
        Time -= 1.0f / 60.0f;
        if (Time <= 0.0f) {
            Time = 0.0f;
            State = 0;
        }
        Frame = static_cast<int>(EA::Math::fFloor(Time / Duration * (NumFrames - 1)));
        ASSERT(Frame >= 0 && Frame < NumFrames);
        break;
    }
}
#endif

INCLUDE_ASM("main/lessonman", func_0012F428__11tLessonAnim);
#ifdef SKIP_ASM
void tLessonAnim::func_0012F428()
{
    if (State != 1) {
        State = 2;
    }
}
#endif

INCLUDE_ASM("main/lessonman", func_0012F448__11tLessonAnim);
#ifdef SKIP_ASM
void tLessonAnim::func_0012F448()
{
    if (State != 0) {
        State = 3;
    }
}
#endif

INCLUDE_ASM("main/lessonman", func_0012F460__11tLessonAnimP14cScreenOverlayff);
#ifdef SKIP_ASM
void tLessonAnim::func_0012F460(cScreenOverlay* overlay, float x, float y)
{
    if (State != 0) {
        func_001A90B8(overlay, Frames[Frame], Flags, x + X, y + Y, 1.0f, 1.0f);
    }
}
#endif

INCLUDE_ASM("main/lessonman", func_0012F4B8__14tLessonAnimSetP14cScreenOverlay);
#ifdef SKIP_ASM
void tLessonAnimSet::func_0012F4B8(cScreenOverlay* overlay)
{
    for (int i = 0; i < 18; i++) {
        Anims[i]->func_0012F460(overlay, X, Y);
    }
}
#endif

INCLUDE_ASM("main/lessonman", func_0012F528__11cLessonCuesi);
#ifdef SKIP_ASM
void cLessonCues::func_0012F528(int cue)
{
    if (Current != cue) {
        Current = cue;
        if (static_cast<unsigned int>(cue) < 12) {
            tLessonCueList& list = kLessonCueLists[cue];
            tLessonCue& entry = list.Cues[BXrand() % list.Count];
            gpBXAudio->func_001F2850(entry.Speech);
            Script.func_0012F698();
            for (int i = 0; i < 4; i++) {
                if (entry.Scripts[i]) {
                    Script.func_0012F708(entry.Scripts[i]);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", __13cLessonScript);
#ifdef SKIP_ASM
cLessonScript::cLessonScript()
{
    func_0012F620();
}
#endif

INCLUDE_ASM("main/lessonman", func_0012F620__13cLessonScript);
#ifdef SKIP_ASM
void cLessonScript::func_0012F620()
{
    func_0012F628();
}
#endif

INCLUDE_ASM("main/lessonman", func_0012F628__13cLessonScript);
#ifdef SKIP_ASM
void cLessonScript::func_0012F628()
{
    Unknown00 = false;
    Unknown04 = false;
    Unknown08 = 0;
    MEM_fill(Tracks, 0, sizeof(Tracks));
    for (int i = 0; i < 18; i++) {
        gLessonAnims.Anims[i]->func_0012F298();
    }
}
#endif

INCLUDE_ASM("main/lessonman", func_0012F698__13cLessonScript);
#ifdef SKIP_ASM
void cLessonScript::func_0012F698()
{
    Unknown00 = false;
    Unknown04 = false;
    Unknown08 = 0;
    MEM_fill(Tracks, 0, sizeof(Tracks));
    for (int i = 0; i < 18; i++) {
        gLessonAnims.Anims[i]->func_0012F298();
    }
}
#endif

INCLUDE_ASM("main/lessonman", func_0012F708__13cLessonScriptPi);
#ifdef SKIP_ASM
void cLessonScript::func_0012F708(int* script)
{
    for (int i = 0; i < 32; i++) {
        if (!Tracks[i].Script) {
            Tracks[i].Script = script;
            Tracks[i].Wait = 0;
            Tracks[i].Pc = 0;
            Tracks[i].LoopPc = 0;
            Tracks[i].LoopCount = 0;
            return;
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", func_0012F748__13cLessonScript);
#ifdef SKIP_ASM
// 98.7%: in command 0x900000 the count and the program counter are stored in the other order
void cLessonScript::func_0012F748()
{
    for (int i = 0; i < 18; i++) {
        gLessonAnims.Anims[i]->func_0012F2A8();
    }
    tLessonTrack* track_ = Tracks;
    for (int i = 0; i < 32; i++, track_++) {
        tLessonTrack& track = *track_;
        while (track.Script != 0) {
            ASSERT(track.Pc < 0x40);
            if (track.Wait > 0) {
                track.Wait--;
                break;
            }
            int command = track.Script[track.Pc];
            switch (command & 0xFFFF0000) {
            default:
                track.Script = 0;
                break;
            case 0x100000:
                track.Pc++;
                func_0012FA08(command & 0xFFFF);
                break;
            case 0x200000:
                track.Pc++;
                func_0012FA30(command & 0xFFFF);
                break;
            case 0x300000:
                track.Pc++;
                track.Wait = track.Script[track.Pc++];
                break;
            case 0x400000:
                ASSERT(track.LoopPc == 0);
                ASSERT(track.LoopCount == 0);
                track.Script = 0;
                break;
            case 0x500000:
                track.Pc++;
                Unknown04 = 0;
                if (!Unknown00) {
                    Unknown00 = 1;
                    Unknown08 = 60 - Unknown08;
                    track.Wait = Unknown08;
                }
                break;
            case 0x600000:
                track.Pc++;
                Unknown04 = 1;
                if (!Unknown00) {
                    Unknown00 = 1;
                    Unknown08 = 60 - Unknown08;
                    track.Wait = Unknown08;
                }
                break;
            case 0x700000:
                track.Pc++;
                if (Unknown00 != 0) {
                    Unknown00 = 0;
                    Unknown08 = 60 - Unknown08;
                    track.Wait = Unknown08;
                }
                break;
            case 0x800000:
                ASSERT(track.LoopPc == 0);
                ASSERT(track.LoopCount == 0);
                track.Pc++;
                track.LoopCount = track.Script[track.Pc++];
                ASSERT(static_cast<unsigned int>(track.LoopCount) < 0x32);
                track.LoopPc = track.Pc;
                break;
            case 0x900000:
                if (track.LoopCount > 0) {
                    track.Pc = track.LoopPc;
                    track.LoopCount = track.LoopCount - 1;
                } else {
                    track.LoopPc = 0;
                    track.Pc++;
                    track.LoopCount = 0;
                }
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", func_0012F9E0__13cLessonScripti);
#ifdef SKIP_ASM
int cLessonScript::func_0012F9E0(int anim)
{
    if (anim == 0x13) {
        anim = 7;
    } else if (anim == 0x14) {
        anim = 4;
    }
    ASSERT(static_cast<unsigned int>(anim) < 0x12);
    return anim;
}
#endif

INCLUDE_ASM("main/lessonman", func_0012FA08__13cLessonScripti);
#ifdef SKIP_ASM
void cLessonScript::func_0012FA08(int anim)
{
    int index = func_0012F9E0(anim);
    gLessonAnims.func_00131B00(index);
}
#endif

INCLUDE_ASM("main/lessonman", func_0012FA30__13cLessonScripti);
#ifdef SKIP_ASM
void cLessonScript::func_0012FA30(int anim)
{
    int index = func_0012F9E0(anim);
    gLessonAnims.func_00131AC0(index);
}
#endif

INCLUDE_ASM("main/lessonman", func_0012FA58__13cLessonScriptP14cScreenOverlay);
#ifdef SKIP_ASM
void cLessonScript::func_0012FA58(cScreenOverlay* overlay)
{
    if (!Unknown00 && Unknown08 <= 0) {
        return;
    }
    {
        D_00295E90.func_0011ED18(0xE);
        D_00295E90.func_0011ED48(3);
        float alpha = 1.0f;
        if (Unknown08 > 0) {
            Unknown08--;
            alpha = Unknown08 / 60.0f;
            if (Unknown00) {
                alpha = 1.0f - alpha;
            }
            if (1.0f < alpha) {
                alpha = 1.0f;
            } else if (alpha < 0.0f) {
                alpha = 0.0f;
            }
        }
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        if (Unknown04) {
            func_001A90B8(overlay, 0x7E, 0, 20.0f, 20.0f, 1.0f, 1.0f);
        } else {
            func_001A90B8(overlay, 0x7D, 0, 20.0f, 20.0f, 1.0f, 1.0f);
        }
        D_00295E90.func_0011ED18(0xF);
        gLessonAnims.func_0012F4B8(overlay);
    }
}
#endif

INCLUDE_ASM("main/lessonman", __10cLessonManP14tUnknown1E8970i);
#ifdef SKIP_ASM
cLessonMan::cLessonMan(tUnknown1E8970* loader, int bucket) : cBxObjNode(bucket)
{
    func_0012FDC8();
    Font = D_002852F8.getGame()->MenuFont;
    cBoarder* rider = new (D_002C4110, 0) cBoarder;
    Unknown3C = 0;
    Rider = rider;
    rider->func_00105050(1, reinterpret_cast<tRosterEntry*>(lessonDemonstrator(&gGameData)));
    tPartFlags flags;
    flags.func_001E93B8();
    func_001E9070(loader, Rider, 0, flags);
}
#endif

INCLUDE_ASM("main/lessonman", _$_10cLessonMan);
#ifdef SKIP_ASM
cLessonMan::~cLessonMan()
{
    Rider->func_00104FA8();
    delete Rider;
}
#endif

INCLUDE_ASM("main/lessonman", func_0012FD90__10cLessonMan);
#ifdef SKIP_ASM
bool cLessonMan::func_0012FD90()
{
    switch (State) {
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("main/lessonman", func_0012FDC8__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::func_0012FDC8()
{
    PreviousState = 0;
    PreviousHandler = 0;
    State = 0;
    NextState = 0;
    CurrentHandler = 0;
    Cues.Script.func_0012F620();
    Cues.Current = -1;
    Unknown2DC = 0;
    Selected = 0;
    NumChoices = 0;
    MEM_fill(Choices, 0, sizeof(Choices));
    func_0012FF48(1);
}
#endif

INCLUDE_ASM("main/lessonman", func_0012FE30__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::func_0012FE30()
{
    Unknown2DC = 0;
    Cues.Script.func_0012F628();
    Cues.Current = -1;
}
#endif

INCLUDE_ASM("main/lessonman", update__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::update()
{
    if (D_002852F8.getGame()->OverlayMan->getPauseMenuOverlay()->Flags) {
        return;
    }
    if (gMenuSystem.isActive()) {
        return;
    }
    if (NextState) {
        changeState(NextState);
        NextState = 0;
    }
    if (PreviousState != State) {
        if (PreviousHandler) {
            PreviousHandler->OnLoseState(*this);
        }
        CurrentHandler->OnGainState(*this);
        PreviousHandler = 0;
        PreviousState = State;
    }
    CurrentHandler->OnUpdate(*this);
}
#endif

INCLUDE_ASM("main/lessonman", func_0012FF48__10cLessonMani);
#ifdef SKIP_ASM
void cLessonMan::func_0012FF48(int state)
{
    if (state == 7) {
        D_002852F8.getGame()->OverlayMan->func_001A32C8(0xA, -1);
    }
    NextState = state;
}
#endif

INCLUDE_ASM("main/lessonman", changeState__10cLessonMani);
#ifdef SKIP_ASM
void cLessonMan::changeState(int state)
{
    if (state == State) {
        return;
    }
    PreviousState = State;
    PreviousHandler = CurrentHandler;
    switch (state) {
    case 1:
        State = 1;
        CurrentHandler = &InitHandler;
        break;
    case 2:
        State = 2;
        CurrentHandler = &IntroHandler;
        break;
    case 3:
        State = 3;
        CurrentHandler = &StartHandler;
        break;
    case 4:
        State = 4;
        CurrentHandler = &WaitHandler;
        break;
    case 5:
        State = 5;
        CurrentHandler = &PracticeHandler;
        break;
    case 6:
        State = 6;
        CurrentHandler = &EndHandler;
        break;
    case 7:
        State = 7;
        CurrentHandler = &ExitHandler;
        break;
    default:
        CurrentHandler = 0;
        State = 0;
        break;
    }
    ASSERT(CurrentHandler);
}
#endif

INCLUDE_ASM("main/lessonman", render__10cLessonMan);
#ifdef SKIP_ASM
// 79.3%: the draw state, the graphics manager and this are in other registers, and the offset's copy to the
//    vector goes through memory once
void cLessonMan::render()
{
    if (Unknown3C) {
        cUnknown2913B0* draw = &D_002913B0;
        cUnknown295E90* graphics = &D_00295E90;
        float width = draw->Unknown240;
        float height = draw->Unknown244;
        pushView(*graphics);
        graphics->func_001319B0(width * 0.018565060570836067f, height * 0.1f, width * 0.2828017473220825f,
                                height * 0.3933350443840027f);
        func_00131958(graphics, 0.37021636962890625f, 10.0f, 100000.0f);
        pushMatrix(*graphics);
        t4Vector vector(73.99202728271484f, 8.805580139160156f, 121.15090942382812f, 1.0f);
        func_001BD328(graphics, &vector, -0.005178770516067743f, -1.5723919868469238f, 0.0f);
        t4Matrix matrix;
        reinterpret_cast<tDrawMatrix*>(&matrix)->identity();
        tLessonModelView* view = reinterpret_cast<tLessonModelView*>(Rider);
        const t3Vector& offset = view->Scale * view->Offset;
        vector.Vector.X = offset.Vector.X;
        vector.Vector.Y = offset.Vector.Y;
        vector.Vector.Z = offset.Vector.Z;
        vector.Vector.W = 1.0f;
        matrix.translate(vector);
        Rider->Model.func_001EF098(reinterpret_cast<int>(&matrix));
        Rider->Model.func_001EF0B0(2);
        func_00131838(graphics);
        int layer = draw->Unknown14;
        graphics->func_0011ED48(0);
        graphics->func_0011ED18(3);
        tLightMats lights;
        t4Vector ambient(1.0f, 0.4f, 0.4f, 0.4f);
        t4Vector direction0(0.0f, 0.0f, 0.0f, 0.0f);
        t4Vector colour0(0.0f, 0.0f, 0.0f, 0.0f);
        t4Vector direction1(0.707f, -0.707f, 0.0f, 0.0f);
        t4Vector colour1(0.0f, 1.0f, 1.0f, 1.0f);
        t4Vector direction2(0.0f, 0.0f, 0.0f, 0.0f);
        t4Vector colour2(0.0f, 0.0f, 0.0f, 0.0f);
        setLightMats(&lights, &ambient, &direction0, &colour0, &direction1, &colour1, &direction2, &colour2);
        draw->LightMats = *reinterpret_cast<const tDrawLightMats*>(&lights);
        Rider->Model.func_001EED60(0);
        Rider->Model.func_001EEE30();
        graphics->func_0011ED18(layer);
        popMatrix(*graphics);
        func_00131848(graphics);
        draw->func_001CB238(0, 0);
        func_00131838(graphics);
    }
}
#endif

INCLUDE_ASM("main/lessonman", func_001304E8__10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void cLessonMan::func_001304E8(cScreenOverlay* overlay)
{
    if (D_002852F8.getGame()->OverlayMan->getPauseMenuOverlay()->Flags) {
        return;
    }
    if (gMenuSystem.isActive()) {
        return;
    }
    switch (State) {
    case 2:
        func_00130860(this, overlay);
        break;
    case 3:
        func_00130868(this, overlay);
        break;
    case 4:
        func_00130870(this, overlay);
        break;
    case 5:
        Cues.func_00131A38(overlay);
        break;
    case 6:
        func_00130990(this, overlay);
        break;
    case 7:
        break;
    }
    if (backdrop()->UnknownCC) {
        D_00295E90.func_0011ED18(0x11);
        D_00295E90.func_0011ED48(3);
        D_00295E90.func_0011ECD8(-1, 1);
        gShapeRenderer.setColour(0.8f, 0.1f, 0.1f, 0.1f);
        gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
        D_00295E90.func_0011ED18(0x12);
        backdrop()->func_001AA010();
    }
}
#endif

INCLUDE_ASM("main/lessonman", func_00130688__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void func_00130688(cLessonMan* man, cScreenOverlay* overlay)
{
    if (D_002852F8.getGame()->OverlayMan->getPauseMenuOverlay()->Flags) {
        return;
    }
    if (gMenuSystem.isActive()) {
        return;
    }
    switch (man->State) {
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        man->Cues.func_00131A38(overlay);
        break;
    case 6:
    case 7:
        break;
    }
}
#endif

INCLUDE_ASM("main/lessonman", func_00130720);
#ifdef SKIP_ASM
extern "C" void func_00130720()
{
}
#endif

INCLUDE_ASM("main/lessonman", func_00130728__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void func_00130728(cLessonMan* man, cScreenOverlay* overlay)
{
    static_cast<cBackdropOverlay*>(overlay)->func_001A9810();
    D_00295E90.func_0011ED18(5);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 0.0f);
    func_001A90B8(overlay, 0x91, 4, 40.0f, 70.0f, 1.0f, 1.0f);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    D_00295E90.func_0011ECD8(-1, 1);
    D_00295E90.func_0011ED48(3);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    gShapeRenderer.drawRect(100.0f, 78.5f, 500.0f, 3.0f);
    func_001A90B8(overlay, 0x6C, 0x20, 100.0f, 80.0f, 0.5f, 0.5f);
}
#endif

INCLUDE_ASM("main/lessonman", func_00130860__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void func_00130860(cLessonMan* man, cScreenOverlay* overlay)
{
}
#endif

INCLUDE_ASM("main/lessonman", func_00130868__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void func_00130868(cLessonMan* man, cScreenOverlay* overlay)
{
}
#endif

INCLUDE_ASM("main/lessonman", func_00130870__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void func_00130870(cLessonMan* man, cScreenOverlay* overlay)
{
    func_00130728(man, overlay);
    cFont* font = D_002852F8.getGame()->MenuFont;
    cUnknown19AA08 box;
    box.func_0019AF18(font);
    box.func_0019AE30();
    box.Unknown1430 = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    box.func_0019B0B8(1.1f, 1.1f);
    box.Unknown1420 = 1;
    box.Unknown1424 = 0;
    box.func_0019AF40(130.0f, 200.0f, 360.0f, 150.0f);
    box.func_0019AF58(func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x6B));
    box.func_0019B0E0();
    box.func_0019AA58();
    func_00130AB0(man);
}
#endif

INCLUDE_ASM("main/lessonman", func_00130990__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void func_00130990(cLessonMan* man, cScreenOverlay* overlay)
{
    func_00130728(man, overlay);
    cFont* font = D_002852F8.getGame()->MenuFont;
    cUnknown19AA08 box;
    box.func_0019AF18(font);
    box.func_0019AE30();
    box.Unknown1430 = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    box.func_0019B0B8(1.1f, 1.1f);
    box.Unknown1420 = 1;
    box.Unknown1424 = 0;
    box.func_0019AF40(130.0f, 200.0f, 360.0f, 150.0f);
    box.func_0019AF58(func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x6C));
    box.func_0019B0E0();
    box.func_0019AA58();
    func_00130AB0(man);
}
#endif

INCLUDE_ASM("main/lessonman", func_00130AB0__FP10cLessonMan);
#ifdef SKIP_ASM
void func_00130AB0(cLessonMan* man)
{
    if (!backdrop()->UnknownCC) {
        D_00295E90.func_0011ED18(0xF);
        float x = 490.0f;
        for (int i = 0; i < 4; i++) {
            if (man->Choices[i]) {
                float left = 640.0f - (man->Font->textExtent(man->Choices[i], 0, 1.0f) + 65.0f);
                if (left < x) {
                    x = left;
                }
            }
        }
        float height = 100.0f;
        if (man->NumChoices == 1) {
            height = 65.0f;
        }
        D_00295E90.func_0011ED18(0x10);
        func_001AA9D8(backdrop(), 0, man->Choices, man->NumChoices, man->Selected, 0x58, x, 480.0f - height);
    }
}
#endif

INCLUDE_ASM("main/lessonman", func_00130C18__10cLessonMan);
#ifdef SKIP_ASM
int cLessonMan::func_00130C18()
{
    if (backdrop()->UnknownCC) {
        int answer = backdrop()->getMessageAnswer(-1);
        if (answer == 0) {
            return 0;
        }
        if (answer == 2) {
            return 0;
        }
        D_002852F8.getGame()->LessonMan->func_0012FF48(7);
        return 0;
    }
    cPadDevice* pad = humanPlayer()->Input->Pad;
    int pressed = pad->Buttons & ~pad->LastButtons;
    pad->LastButtons |= pad->Buttons & pressed;
    if (pressed & 1) {
        if (Selected > 0) {
            backdrop()->func_001A9498();
            Selected--;
        }
    } else if (pressed & 2) {
        if (Selected < NumChoices - 1) {
            backdrop()->func_001A9498();
            Selected++;
        }
    }
    return pressed;
}
#endif

INCLUDE_ASM("main/lessonman", func_00130D50__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::func_00130D50()
{
    gBucketMan.purgeBucket(3);
    gBucketMan.purgeBucket(0xD);
    gBucketMan.purgeBucket(4);
    resetWorld(D_002852F8.getGame()->AIWorld);
    D_002852F8.getGame()->LessonMan->resetPlayer();
    restartView(D_002852F8.getGame()->Views[0].Camera);
}
#endif

INCLUDE_ASM("main/lessonman", resetPlayer__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::resetPlayer()
{
    tLessonPlayerView* player = humanPlayer();
    cPathSys* paths = &gPaths;
    cEventPath* first = paths->getMainPath();
    ASSERT(first);
    cAIPath* second = paths->getStartPath(0);
    player->Rider->func_00106578(first, second);
    player->Rider->initAlways();
    player->Rider->putAtLessonGate();
}
#endif

INCLUDE_ASM("main/lessonman", func_00130E40__10cLessonMani);
#ifdef SKIP_ASM
void cLessonMan::func_00130E40(int cue)
{
    Cues.func_0012F528(cue - 1);
}
#endif

INCLUDE_ASM("main/lessonman", func_00130E50__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::func_00130E50()
{
    if (!Unknown2DC) {
        Unknown2E0 = 0.0f;
        Unknown2DC = 1;
    }
}
#endif

INCLUDE_ASM("main/lessonman", func_00130E70__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::func_00130E70()
{
    Selected = 0;
    NumChoices = 2;
    MEM_fill(Choices, 0, sizeof(Choices));
    Choices[0] = func_001316F0(0x70);
    Choices[1] = func_001316F0(0x72);
}
#endif

INCLUDE_ASM("main/lessonman", func_00130ED0__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::func_00130ED0()
{
    Selected = 0;
    NumChoices = 1;
    MEM_fill(Choices, 0, sizeof(Choices));
    Choices[0] = func_001316F0(0x70);
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__18cLessonInitHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonInitHandler::OnGainState(cLessonMan& man)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__19cLessonIntroHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonIntroHandler::OnGainState(cLessonMan& man)
{
    cBxCamera* camera = D_002852F8.getGame()->Views[0].Camera;
    camera->func_0015DA00(D_002AA108);
    man.func_0012FE30();
    int clip;
    switch (characterOf(man.Rider)) {
    case 3:
    default:
        clip = D_002C4118[BXrand() & 1];
        break;
    case 4:
        clip = D_002C4120[BXrand() & 1];
        break;
    case 6:
        clip = D_002C4128[BXrand() & 1];
        break;
    case 2:
        clip = D_002C4130[BXrand() & 1];
        break;
    }
    playBoarderClip(reinterpret_cast<int>(man.Rider->Unknown6CF4), clip, 0, 5);
    if (characterOf(man.Rider) != 1) {
        man.Unknown3C = 1;
    }
    D_002852F8.getGame()->OverlayMan->showOverlay(0xA, -1);
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__19cLessonIntroHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonIntroHandler::OnUpdate(cLessonMan& man)
{
    updateBoarderAnim(man.Rider->Unknown6CF4, 1.0f);
    func_0014C0F0(man.Rider->Unknown6CF4);
    if (playerOf(man.Rider)->isClipFinished()) {
        man.Unknown3C = 0;
        man.func_0012FF48(3);
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__19cLessonStartHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonStartHandler::OnGainState(cLessonMan& man)
{
    man.Cues.Script.func_0012F628();
    man.Cues.Current = -1;
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__19cLessonStartHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonStartHandler::OnUpdate(cLessonMan& man)
{
    if (!isScriptPlaying(D_002852F8.getGame()->Views[0].Camera)) {
        man.func_0012FF48(4);
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__18cLessonWaitHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonWaitHandler::OnGainState(cLessonMan& man)
{
    man.func_00130ED0();
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__18cLessonWaitHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonWaitHandler::OnUpdate(cLessonMan& man)
{
    if (man.func_00130C18() & 0x800) {
        if (man.Selected == 0) {
            backdrop()->playConfirmSound();
            man.func_0012FF48(5);
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__22cLessonPracticeHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPracticeHandler::OnGainState(cLessonMan& man)
{
    D_002852F8.getGame()->OverlayMan->func_001A32C8(0xA, -1);
    D_002852F8.getGame()->OverlayMan->showOverlay(0xE, -1);
    D_002852F8.getGame()->AI->setAIState(AIS_Countdown);
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__22cLessonPracticeHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPracticeHandler::OnUpdate(cLessonMan& man)
{
    man.Cues.func_00131A40();
    if (man.Unknown2DC) {
        if (man.Unknown2E0 == 0.0f) {
            int clip;
            switch (characterOf(man.Rider)) {
            case 3:
            default:
                clip = D_002AA118[BXrand() % 3];
                break;
            case 4:
                clip = D_002AA128[BXrand() % 3];
                break;
            case 6:
                clip = D_002AA138[BXrand() % 3];
                break;
            case 2:
                clip = D_002AA148[BXrand() % 3];
                break;
            }
            playBoarderClip(reinterpret_cast<int>(man.Rider->Unknown6CF4), clip, 0, 5);
            if (characterOf(man.Rider) != 1) {
                man.Unknown3C = 1;
            }
        } else if (playerOf(man.Rider)->isClipFinished()) {
            man.Unknown3C = 0;
        } else {
            updateBoarderAnim(man.Rider->Unknown6CF4, 1.0f);
            func_0014C0F0(man.Rider->Unknown6CF4);
        }
        man.Unknown2E0 += 1.0f / 60.0f;
        if (man.Unknown2E0 >= 8.0f) {
            if (playerOf(man.Rider)->isClipFinished()) {
                man.Unknown3C = 0;
                man.func_0012FF48(6);
            }
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnLoseState__22cLessonPracticeHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPracticeHandler::OnLoseState(cLessonMan& man)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__17cLessonEndHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonEndHandler::OnGainState(cLessonMan& man)
{
    D_002852F8.getGame()->OverlayMan->showOverlay(0xA, -1);
    D_002852F8.getGame()->OverlayMan->func_001A32C8(0xE, -1);
    cBxCamera* camera = D_002852F8.getGame()->Views[0].Camera;
    camera->func_0015DA00(D_002C4138);
    D_002852F8.getGame()->AI->endLesson();
    tLessonPlayerView* player = humanPlayer();
    player->Input->Pad->Key = 0;
    player->Rider->func_0010A1B8();
    man.func_00130E70();
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__17cLessonEndHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonEndHandler::OnUpdate(cLessonMan& man)
{
    if (man.func_00130C18() & 0x800) {
        if (man.Selected == 1) {
            backdrop()->playConfirmSound();
            man.func_00130D50();
            D_002852F8.getGame()->AI->setAIState(AIS_RestartLesson);
        } else if (man.Selected == 0) {
            D_0027BC08[0] = 0x10;
            backdrop()->playConfirmSound();
            D_002852F8.getGame()->LessonMan->func_0012FF48(7);
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__18cLessonExitHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonExitHandler::OnGainState(cLessonMan& man)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__18cLessonExitHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonExitHandler::OnUpdate(cLessonMan& man)
{
    D_002852F8.getGame()->IsLeaving = true;
    D_002852F8.getGame()->OverlayMan->func_001A32C8(0xA, -1);
    D_002852F8.getGame()->OverlayMan->func_001A32C8(0xE, -1);
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__21cRestartLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cRestartLessonHandler::OnGainState(cAI& ai)
{
    D_002852F8.getGame()->LessonMan->func_0012FF48(2);
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__18cLoadLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cLoadLessonHandler::OnGainState(cAI& ai)
{
    D_002795B8.streamLessonBanks();
    ai.IsLoading = 1;
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__18cLoadLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cLoadLessonHandler::OnUpdate(cAI& ai)
{
    ai.func_001014F0(0);
    if (ai.IsLoading == 0) {
        D_002852F8.getGame()->LessonMan->resetPlayer();
        D_002852F8.getGame()->LessonMan->func_0012FF48(2);
        ai.forceAIState(AIS_PreLesson);
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__17cPreLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cPreLessonHandler::OnGainState(cAI& ai)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__17cPreLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cPreLessonHandler::OnUpdate(cAI& ai)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__17cEndLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cEndLessonHandler::OnGainState(cAI& ai)
{
    humanPlayer()->Input->Pad->Key = 0;
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__17cEndLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cEndLessonHandler::OnUpdate(cAI& ai)
{
    ai.EventTimer += 1.0f / 60.0f;
}
#endif

INCLUDE_ASM("main/lessonman", func_001316F0__10cLessonMani);
#ifdef SKIP_ASM
const unsigned short* cLessonMan::func_001316F0(int id)
{
    return reinterpret_cast<const unsigned short*>(func_0019A998(id));
}
#endif

INCLUDE_ASM("main/lessonman", _GLOBAL_$I$func_0012F290__11tLessonAnim);

INCLUDE_ASM("main/lessonman", func_001317F8);
#ifdef SKIP_ASM
extern "C" void func_001317F8(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("main/lessonman", func_00131818);
#ifdef SKIP_ASM
extern "C" void func_00131818(cUnknown295E90* graphics, int layer)
{
    D_002913B0.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("main/lessonman", func_00131828);
#ifdef SKIP_ASM
extern "C" void func_00131828(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("main/lessonman", func_00131838);
#ifdef SKIP_ASM
extern "C" void func_00131838(cUnknown295E90* graphics)
{
    D_002913B0.ApplyView();
}
#endif

INCLUDE_ASM("main/lessonman", func_00131848);
#ifdef SKIP_ASM
// 95.3%: the decrement and the loading of the view's size are in the other order
// Goes back to the view before.
extern "C" void func_00131848(cUnknown295E90* graphics)
{
    ASSERT(graphics);
    graphics->View--;
    cUnknown295E90::tView& view = graphics->Views[graphics->View];
    graphics->func_001319B0(view.X, view.Y, view.W, view.H);
    if (view.Unknown00 == 0) {
        func_00131958(graphics, view.Unknown1C, view.Unknown14, view.Unknown18);
    } else {
        float left = view.Unknown20;
        float top = view.Unknown24;
        float right = view.Unknown28;
        float bottom = view.Unknown2C;
        float zNear = view.Unknown14;
        float zFar = view.Unknown18;
        cUnknown295E90::tView& current = graphics->Views[graphics->View];
        current.Unknown00 = 1;
        current.Unknown20 = left;
        current.Unknown24 = top;
        current.Unknown28 = right;
        current.Unknown2C = bottom;
        current.Unknown14 = zNear;
        current.Unknown18 = zFar;
        D_002913B0.SetViewportOrthographic(current.X, current.Y, current.W, current.H, current.Unknown14, current.Unknown18,
                                 current.Unknown20, current.Unknown24, current.Unknown28, current.Unknown2C);
    }
}
#endif

INCLUDE_ASM("main/lessonman", func_00131958);
#ifdef SKIP_ASM
extern "C" void func_00131958(cUnknown295E90* graphics, float fov, float zNear, float zFar)
{
    cUnknown295E90::tView& view = graphics->Views[graphics->View];
    view.Unknown00 = 0;
    view.Unknown14 = zNear;
    view.Unknown18 = zFar;
    view.Unknown1C = fov;
    D_002913B0.SetViewportPerspective(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("main/lessonman", func_001319B0__14cUnknown295E90ffff);
#ifdef SKIP_ASM
void cUnknown295E90::func_001319B0(float x, float y, float w, float h)
{
    Views[View].X = x;
    Views[View].Y = y;
    Views[View].W = w;
    Views[View].H = h;
    D_002913B0.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("main/lessonman", func_00131A00__10cLessonMani);
#ifdef SKIP_ASM
void cLessonMan::func_00131A00(int value)
{
    Unknown3C = value;
}
#endif

INCLUDE_ASM("main/lessonman", func_00131A08__10cLessonMan);
#ifdef SKIP_ASM
int cLessonMan::func_00131A08()
{
    return characterOf(Rider);
}
#endif

INCLUDE_ASM("main/lessonman", func_00131A18__10cLessonMan);
#ifdef SKIP_ASM
int cLessonMan::func_00131A18()
{
    return State != 5;
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__18cLessonInitHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonInitHandler::OnUpdate(cLessonMan& man)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnLoseState__19cLessonStateHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonStateHandler::OnLoseState(cLessonMan& man)
{
}
#endif

INCLUDE_ASM("main/lessonman", func_00131A38__11cLessonCuesP14cScreenOverlay);
#ifdef SKIP_ASM
void cLessonCues::func_00131A38(cScreenOverlay* overlay)
{
    Script.func_0012FA58(overlay);
}
#endif

INCLUDE_ASM("main/lessonman", func_00131A40__11cLessonCues);
#ifdef SKIP_ASM
void cLessonCues::func_00131A40()
{
    Script.func_0012F748();
}
#endif

INCLUDE_ASM("main/lessonman", _$_11cLessonCues);
#ifdef SKIP_ASM
cLessonCues::~cLessonCues()
{
}
#endif

INCLUDE_ASM("main/lessonman", _$_13cLessonScript);
#ifdef SKIP_ASM
cLessonScript::~cLessonScript()
{
}
#endif

INCLUDE_ASM("main/lessonman", func_00131AC0__14tLessonAnimSeti);
#ifdef SKIP_ASM
void tLessonAnimSet::func_00131AC0(int index)
{
    ASSERT(static_cast<unsigned int>(index) < 0x12 && Anims[index]);
    Anims[index]->func_0012F448();
}
#endif

INCLUDE_ASM("main/lessonman", func_00131B00__14tLessonAnimSeti);
#ifdef SKIP_ASM
void tLessonAnimSet::func_00131B00(int index)
{
    ASSERT(static_cast<unsigned int>(index) < 0x12 && Anims[index]);
    Anims[index]->func_0012F428();
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__21cRestartLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cRestartLessonHandler::OnUpdate(cAI& ai)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnLoseState__21cRestartLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cRestartLessonHandler::OnLoseState(cAI& ai)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnLoseState__17cPreLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cPreLessonHandler::OnLoseState(cAI& ai)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnLoseState__18cLoadLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cLoadLessonHandler::OnLoseState(cAI& ai)
{
}
#endif

INCLUDE_ASM("main/lessonman", func_00131B60);
#ifdef SKIP_ASM
extern "C" void func_00131B60()
{
}
#endif

INCLUDE_ASM("main/lessonman", func_00131B68__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void func_00131B68(void* block)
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
// A tLessonAnim as it is written out, with room for eight frames (descriptive name).
struct tLessonAnimData {
    int NumFrames;
    float X;
    float Y;
    int Flags;
    float Duration;
    int Frame;
    int State;
    float Time;
    int Frames[8];
};
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
tLessonAnimData D_00277BE8 = { 1, 38.0f, 37.0f, 0, 0.0f, 0, 0, 0.0f, { 136, 0, 0, 0, 0, 0, 0, 0 } };

tLessonAnimData D_00277C28 = { 1, 38.0f, 68.0f, 0, 0.0f, 0, 0, 0.0f, { 138, 0, 0, 0, 0, 0, 0, 0 } };

tLessonAnimData D_00277C68 = { 1, 22.0f, 54.0f, 0, 0.0f, 0, 0, 0.0f, { 135, 0, 0, 0, 0, 0, 0, 0 } };

tLessonAnimData D_00277CA8 = { 1, 51.0f, 54.0f, 0, 0.0f, 0, 0, 0.0f, { 137, 0, 0, 0, 0, 0, 0, 0 } };

tLessonAnimData D_00277CE8 = { 1, 179.0f, 54.0f, 0, 0.0f, 0, 0, 0.0f, { 127, 0, 0, 0, 0, 0, 0, 0 } };

tLessonAnimData D_00277D28 = { 1, 196.0f, 31.0f, 0, 0.0f, 0, 0, 0.0f, { 128, 0, 0, 0, 0, 0, 0, 0 } };

tLessonAnimData D_00277D68 = { 1, 216.0f, 54.0f, 0, 0.0f, 0, 0, 0.0f, { 129, 0, 0, 0, 0, 0, 0, 0 } };

tLessonAnimData D_00277DA8 = { 1, 196.0f, 75.0f, 0, 0.0f, 0, 0, 0.0f, { 130, 0, 0, 0, 0, 0, 0, 0 } };

tLessonAnimData D_00277DE8 = { 1, 192.0f, 12.0f, 0, 0.0f, 0, 0, 0.0f, { 139, 0, 0, 0, 0, 0, 0, 0 } };

tLessonAnimData D_00277E28 = { 1, 37.0f, 12.0f, 0, 0.0f, 0, 0, 0.0f, { 141, 0, 0, 0, 0, 0, 0, 0 } };

tLessonAnimData D_00277E68 = { 1, 194.0f, 31.0f, 0, 0.0f, 0, 0, 0.0f, { 140, 0, 0, 0, 0, 0, 0, 0 } };

tLessonAnimData D_00277EA8 = { 1, 38.0f, 31.0f, 0, 0.0f, 0, 0, 0.0f, { 142, 0, 0, 0, 0, 0, 0, 0 } };

tLessonAnimData D_00277EE8 = { 1, 71.0f, 68.0f, 0, 0.0f, 0, 0, 0.0f, { 132, 0, 0, 0, 0, 0, 0, 0 } };

tLessonAnimData D_00277F28 = { 1, 71.0f, 8e+01f, 0, 0.0f, 0, 0, 0.0f, { 134, 0, 0, 0, 0, 0, 0, 0 } };

tLessonAnimData D_00277F68 = { 1, 55.0f, 79.0f, 0, 0.0f, 0, 0, 0.0f, { 131, 0, 0, 0, 0, 0, 0, 0 } };

tLessonAnimData D_00277FA8 = { 1, 75.0f, 79.0f, 0, 0.0f, 0, 0, 0.0f, { 133, 0, 0, 0, 0, 0, 0, 0 } };

tLessonAnimData D_00277FE8 = { 1, 95.0f, 51.0f, 0, 0.0f, 0, 0, 0.0f, { 143, 0, 0, 0, 0, 0, 0, 0 } };

tLessonAnimData D_00278028 = { 1, 144.0f, 51.0f, 0, 0.0f, 0, 0, 0.0f, { 144, 0, 0, 0, 0, 0, 0, 0 } };

tLessonAnimSet gLessonAnims = { 2e+01f, 2e+01f, { reinterpret_cast<tLessonAnim*>(&D_00277BE8), reinterpret_cast<tLessonAnim*>(&D_00277C28), reinterpret_cast<tLessonAnim*>(&D_00277C68), reinterpret_cast<tLessonAnim*>(&D_00277CA8), reinterpret_cast<tLessonAnim*>(&D_00277CE8), reinterpret_cast<tLessonAnim*>(&D_00277D28), reinterpret_cast<tLessonAnim*>(&D_00277D68), reinterpret_cast<tLessonAnim*>(&D_00277DA8), reinterpret_cast<tLessonAnim*>(&D_00277EE8), reinterpret_cast<tLessonAnim*>(&D_00277F28), reinterpret_cast<tLessonAnim*>(&D_00277F68), reinterpret_cast<tLessonAnim*>(&D_00277FA8), reinterpret_cast<tLessonAnim*>(&D_00277FE8), reinterpret_cast<tLessonAnim*>(&D_00278028), reinterpret_cast<tLessonAnim*>(&D_00277DE8), reinterpret_cast<tLessonAnim*>(&D_00277E28), reinterpret_cast<tLessonAnim*>(&D_00277E68), reinterpret_cast<tLessonAnim*>(&D_00277EA8) } };

int D_002AA698[18] = {
    0x500000, 0x800000, 5, 0x10000A, 0x300000, 0x12, 0x20000A, 0x300000, 0, 0x10000B, 0x300000, 0x12, 0x20000B,
    0x300000, 0, 0x900000, 0x700000, 0x400000,
};

int D_002AA6E0[12] = {
    0x500000, 0x800000, 5, 0x100008, 0x300000, 0x1E, 0x200008, 0x300000, 0x1E, 0x900000, 0x700000, 0x400000,
};

int D_002AA710[14] = {
    0x500000, 0x800000, 2, 0x100002, 0x100003, 0x300000, 0x1E, 0x200002, 0x200003, 0x300000, 0x1E, 0x900000,
    0x700000, 0x400000,
};

int D_002AA748[12] = {
    0x500000, 0x800000, 3, 0x100013, 0x300000, 0x1E, 0x200013, 0x300000, 0x1E, 0x900000, 0x700000, 0x400000,
};

int D_002AA778[12] = {
    0x500000, 0x800000, 3, 0x100013, 0x300000, 0x78, 0x200013, 0x300000, 0x1E, 0x900000, 0x700000, 0x400000,
};

int D_002AA7A8[18] = {
    0x600000, 0x800000, 5, 0x10000E, 0x10000F, 0x100010, 0x100011, 0x300000, 0x1E, 0x20000E, 0x20000F, 0x200010,
    0x200011, 0x300000, 0x1E, 0x900000, 0x700000, 0x400000,
};

int D_002AA7F0[25] = {
    0x600000, 0x10000E, 0x300000, 0x78, 0x20000E, 0x300000, 0x1E, 0x100010, 0x10000F, 0x300000, 0x78, 0x200010,
    0x20000F, 0x300000, 0x1E, 0x10000E, 0x100011, 0x300000, 0x78, 0x20000E, 0x200011, 0x300000, 0x1E, 0x700000,
    0x400000,
};

int D_002AA858[41] = {
    0x600000, 0x10000E, 0x300000, 0x3C, 0x20000E, 0x300000, 0x1E, 0x100010, 0x10000F, 0x300000, 0x3C, 0x200010,
    0x20000F, 0x300000, 0x1E, 0x10000E, 0x100011, 0x300000, 0x3C, 0x20000E, 0x200011, 0x300000, 0x1E, 0x10000E,
    0x100010, 0x300000, 0x3C, 0x20000E, 0x200010, 0x300000, 0x1E, 0x10000F, 0x100011, 0x300000, 0x3C, 0x20000F,
    0x200011, 0x300000, 0x1E, 0x700000, 0x400000,
};

int D_002AA900[23] = {
    0x500000, 0x100013, 0x100002, 0x300000, 0x78, 0x200013, 0x300000, 0x78, 0x200002, 0x300000, 0x1E, 0x100013,
    0x100003, 0x300000, 0x78, 0x200013, 0x300000, 0x78, 0x200003, 0x300000, 0x1E, 0x700000, 0x400000,
};

int D_002AA960[23] = {
    0x500000, 0x100013, 0x300000, 0x78, 0x200013, 0x100002, 0x300000, 0x78, 0x200002, 0x300000, 0x1E, 0x100013,
    0x300000, 0x78, 0x200013, 0x100003, 0x300000, 0x78, 0x200003, 0x300000, 0x1E, 0x700000, 0x400000,
};

int D_002AA9C0[12] = {
    0x500000, 0x800000, 5, 0x100014, 0x300000, 0x1E, 0x200014, 0x300000, 0x1E, 0x900000, 0x700000, 0x400000,
};

int D_002AA9F0[23] = {
    0x500000, 0x100013, 0x100000, 0x300000, 0x78, 0x200013, 0x300000, 0x78, 0x200000, 0x300000, 0x1E, 0x100013,
    0x100001, 0x300000, 0x78, 0x200013, 0x300000, 0x78, 0x200001, 0x300000, 0x1E, 0x700000, 0x400000,
};

int D_002AAA50[18] = {
    0x500000, 0x800000, 2, 0x100013, 0x100000, 0x100002, 0x300000, 0x78, 0x200013, 0x300000, 0x3C, 0x200000,
    0x200002, 0x300000, 0x1E, 0x900000, 0x700000, 0x400000,
};

int D_002AAA98[16] = {
    0x500000, 0x800000, 2, 0x100013, 0x100001, 0x300000, 0x78, 0x200013, 0x300000, 0x78, 0x200001, 0x300000, 0x1E,
    0x900000, 0x700000, 0x400000,
};

int D_002AAAD8[27] = {
    0x500000, 0x100013, 0x100000, 0x300000, 0x78, 0x200013, 0x200000, 0x100002, 0x300000, 0x78, 0x200002, 0x300000,
    0x1E, 0x100013, 0x100001, 0x300000, 0x78, 0x200013, 0x200001, 0x100003, 0x300000, 0x78, 0x200003, 0x300000,
    0x1E, 0x700000, 0x400000,
};

int D_002C4140[1] = { 0x400000 };

tLessonCue D_002AA308[3] = {
    { 4, { D_002AA698, 0, 0, 0 } }, { 5, { D_002AA698, 0, 0, 0 } }, { 6, { D_002AA698, 0, 0, 0 } },
};

tLessonCue D_002AA348[5] = {
    { 7, { D_002AA6E0, 0, 0, 0 } }, { 8, { D_002AA6E0, 0, 0, 0 } }, { 9, { D_002C4140, 0, 0, 0 } },
    { 10, { D_002C4140, 0, 0, 0 } }, { 11, { D_002C4140, 0, 0, 0 } },
};

tLessonCue D_002AA3B0[5] = {
    { 12, { D_002C4140, 0, 0, 0 } }, { 13, { D_002AA710, 0, 0, 0 } }, { 14, { D_002AA748, 0, 0, 0 } },
    { 15, { D_002AA748, 0, 0, 0 } }, { 16, { D_002C4140, 0, 0, 0 } },
};

tLessonCue D_002AA418[1] = { { 17, { D_002AA710, 0, 0, 0 } } };

tLessonCue D_002AA430[3] = {
    { 18, { D_002AA748, 0, 0, 0 } }, { 19, { D_002AA778, 0, 0, 0 } }, { 20, { D_002AA778, 0, 0, 0 } },
};

tLessonCue D_002AA470[3] = {
    { 21, { D_002AA7A8, 0, 0, 0 } }, { 22, { D_002AA7F0, 0, 0, 0 } }, { 23, { D_002AA858, 0, 0, 0 } },
};

tLessonCue D_002AA4B0[7] = {
    { 24, { D_002C4140, 0, 0, 0 } }, { 25, { D_002AA900, 0, 0, 0 } }, { 26, { D_002C4140, 0, 0, 0 } },
    { 27, { D_002C4140, 0, 0, 0 } }, { 28, { D_002AA960, 0, 0, 0 } }, { 29, { D_002C4140, 0, 0, 0 } },
    { 30, { D_002C4140, 0, 0, 0 } },
};

tLessonCue D_002AA540[4] = {
    { 31, { D_002C4140, 0, 0, 0 } }, { 32, { D_002AA9C0, 0, 0, 0 } }, { 33, { D_002AA7A8, 0, 0, 0 } },
    { 34, { D_002C4140, 0, 0, 0 } },
};

tLessonCue D_002AA590[4] = {
    { 35, { D_002C4140, 0, 0, 0 } }, { 36, { D_002AAAD8, 0, 0, 0 } }, { 37, { D_002C4140, 0, 0, 0 } },
    { 38, { D_002AA9F0, 0, 0, 0 } },
};

tLessonCue D_002AA5E0[2] = { { 39, { D_002AAA50, 0, 0, 0 } }, { 40, { D_002C4140, 0, 0, 0 } } };

tLessonCue D_002AA608[2] = { { 41, { D_002AAA98, 0, 0, 0 } }, { 42, { D_002AA9F0, 0, 0, 0 } } };

tLessonCue D_002AA630[5] = {
    { 43, { D_002AAA50, 0, 0, 0 } }, { 44, { D_002AA7A8, 0, 0, 0 } }, { 45, { D_002C4140, 0, 0, 0 } },
    { 46, { D_002C4140, 0, 0, 0 } }, { 47, { D_002C4140, 0, 0, 0 } },
};

// The lines and picture scripts of each cue.
tLessonCueList kLessonCueLists[12] = {
    { 3, D_002AA308 }, { 5, D_002AA348 }, { 5, D_002AA3B0 }, { 1, D_002AA418 }, { 3, D_002AA430 },
    { 3, D_002AA470 }, { 7, D_002AA4B0 }, { 4, D_002AA540 }, { 4, D_002AA590 }, { 2, D_002AA5E0 },
    { 2, D_002AA608 }, { 5, D_002AA630 },
};
#endif
