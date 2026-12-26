#include "common.h"
#include "ai/boarderanim.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "replay/replay.h"
#include "bxassert.h"
#include "bx/appman.h"
#include "main/game.h"
#include "ui/overlayman.h"
#include "ui/overlaytextcolours.h"
#include "main/gametable.h"
#include "sound/asyncsys.h"
#endif

#ifdef SKIP_ASM
// This game's offsets of the rider members the controls here use (src/ai/boarder.h still has Tricky's layout).
struct tFinishRiderView {
    /* 0x0000 */ char Unknown0[0x24];
    /* 0x0024 */ int Unknown24;
    /* 0x0028 */ char Unknown28[0xE0 - 0x28];
    /* 0x00E0 */ float Speed;
    /* 0x00E4 */ char UnknownE4[0x370 - 0xE4];
    /* 0x0370 */ float Unknown370;
    /* 0x0374 */ float Unknown374;
    /* 0x0378 */ char Unknown378[0x6CF4 - 0x378];
    /* 0x6CF4 */ cRiderAnim* RiderAnim;
};
extern cGameData gGameData;
extern int gReplayCameraRider;
extern int gReplayCamera[];
extern "C" int isScriptPlaying(void* camera);
extern "C" void stopScript(void* camera);
extern "C" void putAtDistance__8cBoarderffi(cBoarder* rider, float first, float second);
extern "C" void playFinishHoldClip(cFinishLineControl* control);
int getShowoffMedal(int value, int track);
// Descriptive names.
static inline tRaceRoster& getRace(cGameData& table) { return table.Roster; }
static inline cReplay* getReplay()
{
    cGame* game = gApplication.getGame();
    cReplay* replay = game->Replay;
    ASSERT(game != 0);
    return replay;
}
static inline bool isPlayback(const cReplay* replay) { return replay->State && replay->State < 0xA; }
int func_0013D320(cFinishLineControl& control, int rider);
int func_0013D3C0(cFinishLineControl& control, int rider);
extern int kFinishClips[];
extern int kRiderFinishClipMasks[];

unsigned int _AIrand();
static inline tFinishRiderView* riderView(cBoarder* rider) { return reinterpret_cast<tFinishRiderView*>(rider); }
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", isFinishWaitOver__18cFinishLineControl);
#ifdef SKIP_ASM
int cFinishLineControl::isFinishWaitOver()
{
    return cFinishLineControlState::FinishState > 1 && FinishFrames > 0xF0;
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", isReactionDone__18cFinishLineControl);
#ifdef SKIP_ASM
int cFinishLineControl::isReactionDone()
{
    return cFinishLineControlState::FinishState == 4;
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", gainFocus__18cFinishLineControli);
#ifdef SKIP_ASM
void cFinishLineControl::gainFocus(int previous)
{
    ASSERT(previous != 3);
    if (riderView(this)->Speed > 277.77777f) {
        cFinishLineControlState::FinishState = 0;
    } else {
        cFinishLineControlState::FinishState = 1;
    }
    FinishFrames = 0;
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", update__18cFinishLineControlRC11tControlCmd);
#ifdef SKIP_ASM
// What a rider does after the line: slows down, stops, and shows how he took his place.
void cFinishLineControl::update(const tControlCmd& cmd)
{
    FinishFrames++;
    bool isLate = FinishFrames > 0x12C;
    switch (cFinishLineControlState::FinishState) {
    case 0:
        setupCrouchBrake(0.0f, 1.0f);
        if (isLate || EA::Math::fAbs(Brake.X) == 1.0f || Speed < 277.77777f) {
            setupLean(0.0f);
            cFinishLineControlState::FinishState = 1;
        }
        break;
    case 1:
        moveCrouch(0.0f);
        setupLean(0.0f);
        moveBrake(0.0f);
        Velocity *= 0.93f;
        Speed *= 0.93f;
        if (isLate || (Brake.X == 0.0f && Lean.X == 0.0f)) {
            RiderAnim->play(kAID_R_CRUISE2FINISH, 0, 5);
            cFinishLineControlState::FinishState = 2;
            Velocity = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
            Speed = 0.0f;
        }
        break;
    case 2:
        Velocity = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        Speed = 0.0f;
        if (isLate || RiderAnim->isClipFinished()) {
            tRaceRoster& race = getRace(gGameData);
            int mode = race.Mode;
            if (mode == kGameModeCircuitShowoff || mode == kGameModePracticeShowoff) {
                if (getShowoffMedal(*reinterpret_cast<int*>(reinterpret_cast<char*>(&getRaceStats()) + 0x70),
                                  race.Track) == 3) {
                    func_0013D3C0(*this, Entry->Unknown44);
                } else {
                    func_0013D320(*this, Entry->Unknown44);
                }
            } else {
                if (RaceRanking < (*reinterpret_cast<int*>(&getRace(gGameData)) + 1) / 2) {
                    func_0013D320(*this, Entry->Unknown44);
                } else {
                    func_0013D3C0(*this, Entry->Unknown44);
                }
            }
            setMotionState(MS_Static);
            cFinishLineControlState::FinishState = 3;
        }
        break;
    case 3:
        if (RiderAnim->isClipFinished()) {
            playFinishHoldClip(this);
            cFinishLineControlState::FinishState = 4;
        }
        break;
    case 4:
        break;
    }
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", func_0013D320__FR18cFinishLineControli);
#ifdef SKIP_ASM
// Whether the rider has the line.
static inline int riderHasLine(int rider, int line)
{
    ASSERT(line >= 0);
    return (kRiderFinishClipMasks[rider] >> line) & 1;
}

// Says one of the lines the rider has, picked at random.
int func_0013D320(cFinishLineControl& control, int rider)
{
    int line = _AIrand() % 7;
    while (!riderHasLine(rider, line)) {
        line++;
        if (line == 7) {
            line = 0;
        }
    }
    return riderView(&static_cast<cBoarder&>(control))->RiderAnim->play(kFinishClips[line], 0, 5);
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", func_0013D3C0__FR18cFinishLineControli);
#ifdef SKIP_ASM
// Says one of the lines the rider has, picked at random.
int func_0013D3C0(cFinishLineControl& control, int rider)
{
    int line = _AIrand() % 9 + 7;
    while (!riderHasLine(rider, line)) {
        line++;
        if (line == 9) {
            line = 7;
        }
    }
    return riderView(&static_cast<cBoarder&>(control))->RiderAnim->play(kFinishClips[line], 0, 5);
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", func_0013D468__FR18cFinishLineControli);
#ifdef SKIP_ASM
// Says one of the lines the rider has, picked at random.
int func_0013D468(cFinishLineControl& control, int rider)
{
    int line = (_AIrand() & 3) + 9;
    while (!riderHasLine(rider, line)) {
        line++;
        if (line == 4) {
            line = 9;
        }
    }
    return riderView(&static_cast<cBoarder&>(control))->RiderAnim->play(kFinishClips[line], 0, 5);
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", playFinishHoldClip);
#ifdef SKIP_ASM
// Starts the second half of the pose he holds at the finish.
extern "C" void playFinishHoldClip(cFinishLineControl* control)
{
    switch (control->RiderAnim->CurrentAnimID) {
    case 0xED:
        control->RiderAnim->play(0xEE, 0, 5);
        break;
    case 0xEF:
        control->RiderAnim->play(0xF0, 0, 5);
        break;
    case 0xF1:
        control->RiderAnim->play(0xF2, 0, 5);
        break;
    case 0xF3:
        control->RiderAnim->play(0xF4, 0, 5);
        break;
    case 0xF5:
        control->RiderAnim->play(0xF6, 0, 5);
        break;
    case 0xF7:
        control->RiderAnim->play(0xF8, 0, 5);
        break;
    case 0xF9:
        control->RiderAnim->play(0xFA, 0, 5);
        break;
    case 0xFB:
        control->RiderAnim->play(0xFC, 0, 5);
        break;
    case 0xFD:
        control->RiderAnim->play(0xFE, 0, 5);
        break;
    case 0xFF:
        control->RiderAnim->play(0x100, 0, 5);
        break;
    case 0x101:
        control->RiderAnim->play(0x102, 0, 5);
        break;
    case 0x103:
        control->RiderAnim->play(0x104, 0, 5);
        break;
    case 0x105:
        control->RiderAnim->play(0x106, 0, 5);
        break;
    case 0x107:
        control->RiderAnim->play(0x108, 0, 5);
        break;
    case 0x109:
        control->RiderAnim->play(0x10A, 0, 5);
        break;
    case 0x10B:
        control->RiderAnim->play(0x10C, 0, 5);
        break;
    case 0x10D:
        control->RiderAnim->play(0x10E, 0, 5);
        break;
    case 0x10F:
        control->RiderAnim->play(0x110, 0, 5);
        break;
    case 0x111:
        control->RiderAnim->play(0x112, 0, 5);
        break;
    case 0x113:
        control->RiderAnim->play(0x114, 0, 5);
        break;
    }
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", writeToReplayFrame__18cFinishLineControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFinishLineControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cFinishLineControlState& state = *this;
    state.StateMarker = 0xDEADBF0A;
    state.StateSize = sizeof(cFinishLineControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cFinishLineControlState));
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", readFromReplayFrame__18cFinishLineControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFinishLineControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cFinishLineControlState*>(this)), sizeof(cFinishLineControlState));
    ASSERT(cFinishLineControlState::StateSize == sizeof(cFinishLineControlState));
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", update__12cVoidControlRC11tControlCmd);
#ifdef SKIP_ASM
void cVoidControl::update(const tControlCmd& cmd)
{
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", loseFocus__17cResetWaitControli);
#ifdef SKIP_ASM
void cResetWaitControl::loseFocus(int next)
{
    tFinishRiderView* rider = riderView(this);
    rider->Unknown370 = 1.0f;
    rider->Unknown374 = 0.0f;
    if (rider->Unknown24 >= 0) {
        gApplication.getGame()->OverlayMan->hideOverlay(kOverlayBlackFade, rider->Unknown24);
    }
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", gainFocus__17cResetWaitControli);
#ifdef SKIP_ASM
void cResetWaitControl::gainFocus(int previous)
{
    cResetWaitControlState::WaitSec = 0.0f;
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", update__17cResetWaitControlRC11tControlCmd);
#ifdef SKIP_ASM
// Fades the picture out and in again around the reset, and puts the rider back.
void cResetWaitControl::update(const tControlCmd& cmd)
{
    cResetWaitControlState::WaitSec += 1.0f / 60.0f;
    Opacity = bracket(0.0f, (0.5f - cResetWaitControlState::WaitSec) * 2.0f, 1.0f);
    if (cResetWaitControlState::WaitSec > 0.2f) {
        if (ViewIndex >= 0) {
            gApplication.getGame()->OverlayMan->showOverlay(kOverlayBlackFade, ViewIndex);
        }
        FadeAlpha = bracket(0.0f, 1.0f - (0.5f - cResetWaitControlState::WaitSec) / 0.3f, 1.0f);
    }
    if (cResetWaitControlState::WaitSec > 0.8f) {
        cReplay* replay = getReplay();
        if (replay) {
            if (isPlayback(replay) && gReplayCameraRider == AIIndex) {
                if (isScriptPlaying(gReplayCamera) || gReplayCamera[0xC]) {
                    stopScript(gReplayCamera);
                }
                if (isScriptPlaying(gApplication.getGame()->Views[0].Camera) ||
                    reinterpret_cast<int*>(gApplication.getGame()->Views[0].Camera)[0xC]) {
                    stopScript(gApplication.getGame()->Views[0].Camera);
                }
            }
        }
        if (ResetAhead < 0.0f) {
            putAtPath(ResetHeight);
        } else {
            putAtDistance__8cBoarderffi(this, ResetAhead, ResetHeight);
        }
    }
    if (gApplication.getGame()->Replay && gApplication.getGame()->Replay->AutoReplay) {
        FadeAlpha = 0.0f;
    }
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", writeToReplayFrame__17cResetWaitControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cResetWaitControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cResetWaitControlState& state = *this;
    state.StateMarker = 0xDEADBF0B;
    state.StateSize = sizeof(cResetWaitControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cResetWaitControlState));
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", readFromReplayFrame__17cResetWaitControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cResetWaitControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cResetWaitControlState*>(this)), sizeof(cResetWaitControlState));
    ASSERT(cResetWaitControlState::StateSize == sizeof(cResetWaitControlState));
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", _GLOBAL_$I$isFinishWaitOver__18cFinishLineControl);

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
int kFinishClips[20] = {
    237, 239, 241, 243, 245, 247, 249, 251, 253, 255, 257, 259, 261, 263, 265, 267, 269, 271, 273, 275,
};

// A bit for each of kFinishClips's lines that a rider has.
int kRiderFinishClipMasks[8] = { 0xF7FBF, 0xF7FEB, 0xF7FBB, 0xFFFFF, 0xFFFFF, 0xF7FEF, 0xFFFFF, 0xF7FEB };
#endif
