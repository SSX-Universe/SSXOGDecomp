#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "replay/replay.h"
#include "bxassert.h"
#include "bx/appman.h"
#include "main/game.h"
#include "ui/overlayman.h"
#include "ui/overlaytextcolours.h"
#include "main/gametable.h"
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
    /* 0x6CF4 */ int Unknown6CF4;
};
// The rider's voice (unnamed; 0x0014CD18): plays a sound.
// The animation player at 0x6CF4 of the rider (ai/riderplayer.h declares func_0014CD18 as this file can't).
class cUnknown151980 {
public:
    int func_00150F10(); // whether the clip has ended

    char Unknown00[8];
    int Unknown08; // the clip's id
};
extern cGameData gGameData;
extern int D_002C4738;
extern int gReplayCamera[];
extern "C" int isScriptPlaying(void* camera);
extern "C" void stopScript(void* camera);
extern "C" void func_00107408__8cBoarderffi(cBoarder* rider, float first, float second);
extern "C" void func_0013D500(cFinishLineControl* control);
int func_00159328(int value, int track);
// Descriptive names.
static inline tRaceRoster& getRace(cGameData& table) { return table.Roster; }
static inline cReplay* getReplay()
{
    cGame* game = D_002852F8.getGame();
    cReplay* replay = game->Unknown38;
    ASSERT(game != 0);
    return replay;
}
static inline bool isPlayback(const cReplay* replay) { return replay->State && replay->State < 0xA; }
int func_0014CD18(int voice, int sound, int delay, int priority);
int func_0013D320(cFinishLineControl& control, int rider);
int func_0013D3C0(cFinishLineControl& control, int rider);
extern int D_00279548[];
extern int D_00279598[];

unsigned int _AIrand();
static inline tFinishRiderView* riderView(cBoarder* rider) { return reinterpret_cast<tFinishRiderView*>(rider); }
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", isFinishWaitOver__18cFinishLineControl);
#ifdef SKIP_ASM
int cFinishLineControl::isFinishWaitOver()
{
    return cFinishLineControlState::Unknown08 > 1 && Unknown0C > 0xF0;
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", isReactionDone__18cFinishLineControl);
#ifdef SKIP_ASM
int cFinishLineControl::isReactionDone()
{
    return cFinishLineControlState::Unknown08 == 4;
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", gainFocus__18cFinishLineControli);
#ifdef SKIP_ASM
void cFinishLineControl::gainFocus(int previous)
{
    ASSERT(previous != 3);
    if (riderView(this)->Speed > 277.77777f) {
        cFinishLineControlState::Unknown08 = 0;
    } else {
        cFinishLineControlState::Unknown08 = 1;
    }
    Unknown0C = 0;
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", update__18cFinishLineControlRC11tControlCmd);
#ifdef SKIP_ASM
// What a rider does after the line: slows down, stops, and shows how he took his place.
void cFinishLineControl::update(const tControlCmd& cmd)
{
    Unknown0C++;
    bool isLate = Unknown0C > 0x12C;
    switch (cFinishLineControlState::Unknown08) {
    case 0:
        setupCrouchBrake(0.0f, 1.0f);
        if (isLate || EA::Math::fAbs(Unknown1FC.X) == 1.0f || Unknown160 < 277.77777f) {
            setupLean(0.0f);
            cFinishLineControlState::Unknown08 = 1;
        }
        break;
    case 1:
        moveCrouch(0.0f);
        setupLean(0.0f);
        moveBrake(0.0f);
        Unknown150 *= 0.93f;
        Unknown160 *= 0.93f;
        if (isLate || (Unknown1FC.X == 0.0f && Unknown214.X == 0.0f)) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xEC, 0, 5);
            cFinishLineControlState::Unknown08 = 2;
            Unknown150 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
            Unknown160 = 0.0f;
        }
        break;
    case 2:
        Unknown150 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        Unknown160 = 0.0f;
        if (isLate || reinterpret_cast<cUnknown151980*>(Unknown6CF4)->func_00150F10()) {
            tRaceRoster& race = getRace(gGameData);
            int mode = race.Mode;
            if (mode == 5 || mode == 3) {
                if (func_00159328(*reinterpret_cast<int*>(reinterpret_cast<char*>(&getUnknown83D0()) + 0x70),
                                  race.Track) == 3) {
                    func_0013D3C0(*this, Unknown464->Unknown44);
                } else {
                    func_0013D320(*this, Unknown464->Unknown44);
                }
            } else {
                if (Unknown110 < (*reinterpret_cast<int*>(&getRace(gGameData)) + 1) / 2) {
                    func_0013D320(*this, Unknown464->Unknown44);
                } else {
                    func_0013D3C0(*this, Unknown464->Unknown44);
                }
            }
            setMotionState(4);
            cFinishLineControlState::Unknown08 = 3;
        }
        break;
    case 3:
        if (reinterpret_cast<cUnknown151980*>(Unknown6CF4)->func_00150F10()) {
            func_0013D500(this);
            cFinishLineControlState::Unknown08 = 4;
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
    return (D_00279598[rider] >> line) & 1;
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
    return func_0014CD18(riderView(&static_cast<cBoarder&>(control))->Unknown6CF4, D_00279548[line], 0, 5);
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
    return func_0014CD18(riderView(&static_cast<cBoarder&>(control))->Unknown6CF4, D_00279548[line], 0, 5);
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
    return func_0014CD18(riderView(&static_cast<cBoarder&>(control))->Unknown6CF4, D_00279548[line], 0, 5);
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", func_0013D500);
#ifdef SKIP_ASM
// Starts the second half of the pose he holds at the finish.
extern "C" void func_0013D500(cFinishLineControl* control)
{
    switch (reinterpret_cast<cUnknown151980*>(control->Unknown6CF4)->Unknown08) {
    case 0xED:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0xEE, 0, 5);
        break;
    case 0xEF:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0xF0, 0, 5);
        break;
    case 0xF1:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0xF2, 0, 5);
        break;
    case 0xF3:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0xF4, 0, 5);
        break;
    case 0xF5:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0xF6, 0, 5);
        break;
    case 0xF7:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0xF8, 0, 5);
        break;
    case 0xF9:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0xFA, 0, 5);
        break;
    case 0xFB:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0xFC, 0, 5);
        break;
    case 0xFD:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0xFE, 0, 5);
        break;
    case 0xFF:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x100, 0, 5);
        break;
    case 0x101:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x102, 0, 5);
        break;
    case 0x103:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x104, 0, 5);
        break;
    case 0x105:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x106, 0, 5);
        break;
    case 0x107:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x108, 0, 5);
        break;
    case 0x109:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x10A, 0, 5);
        break;
    case 0x10B:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x10C, 0, 5);
        break;
    case 0x10D:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x10E, 0, 5);
        break;
    case 0x10F:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x110, 0, 5);
        break;
    case 0x111:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x112, 0, 5);
        break;
    case 0x113:
        func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x114, 0, 5);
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
        D_002852F8.getGame()->Unknown30->func_001A32C8(0xC, rider->Unknown24);
    }
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", gainFocus__17cResetWaitControli);
#ifdef SKIP_ASM
void cResetWaitControl::gainFocus(int previous)
{
    cResetWaitControlState::Unknown08 = 0.0f;
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", update__17cResetWaitControlRC11tControlCmd);
#ifdef SKIP_ASM
// Fades the picture out and in again around the reset, and puts the rider back.
void cResetWaitControl::update(const tControlCmd& cmd)
{
    cResetWaitControlState::Unknown08 += 1.0f / 60.0f;
    Unknown448 = bracket(0.0f, (0.5f - cResetWaitControlState::Unknown08) * 2.0f, 1.0f);
    if (cResetWaitControlState::Unknown08 > 0.2f) {
        if (Unknown38 >= 0) {
            D_002852F8.getGame()->Unknown30->showOverlay(0xC, Unknown38);
        }
        Unknown44C = bracket(0.0f, 1.0f - (0.5f - cResetWaitControlState::Unknown08) / 0.3f, 1.0f);
    }
    if (cResetWaitControlState::Unknown08 > 0.8f) {
        cReplay* replay = getReplay();
        if (replay) {
            if (isPlayback(replay) && D_002C4738 == Unknown460) {
                if (isScriptPlaying(gReplayCamera) || gReplayCamera[0xC]) {
                    stopScript(gReplayCamera);
                }
                if (isScriptPlaying(D_002852F8.getGame()->Views[0].Unknown10) ||
                    reinterpret_cast<int*>(D_002852F8.getGame()->Views[0].Unknown10)[0xC]) {
                    stopScript(D_002852F8.getGame()->Views[0].Unknown10);
                }
            }
        }
        if (Unknown10 < 0.0f) {
            func_001071F0(Unknown0C);
        } else {
            func_00107408__8cBoarderffi(this, Unknown10, Unknown0C);
        }
    }
    if (D_002852F8.getGame()->Unknown38 && D_002852F8.getGame()->Unknown38->AutoReplay) {
        Unknown44C = 0.0f;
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
