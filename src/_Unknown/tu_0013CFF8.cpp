#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "replay/replay.h"
#include "bxassert.h"
#include "bx/appman.h"
#include "main/game.h"
#include "ui/overlayman.h"
#include "ui/overlaycolours.h"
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
extern "C" int func_0014CD18(int voice, int sound, int delay, int priority);
extern int D_00279548[];
extern int D_00279598[];

unsigned int func_002109E0();
static inline tFinishRiderView* riderView(cBoarder* rider) { return reinterpret_cast<tFinishRiderView*>(rider); }
#endif

INCLUDE_ASM("_Unknown/tu_0013CFF8", func_0013CFF8__18cFinishLineControl);
#ifdef SKIP_ASM
int cFinishLineControl::func_0013CFF8()
{
    return cFinishLineControlState::Unknown08 > 1 && Unknown0C > 0xF0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0013CFF8", func_0013D020__18cFinishLineControl);
#ifdef SKIP_ASM
int cFinishLineControl::func_0013D020()
{
    return cFinishLineControlState::Unknown08 == 4;
}
#endif

INCLUDE_ASM("_Unknown/tu_0013CFF8", gainFocus__18cFinishLineControli);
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

INCLUDE_ASM("_Unknown/tu_0013CFF8", update__18cFinishLineControlRC11tControlCmd);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cFinishLineControl::update(const tControlCmd& cmd)
{
    Unknown0C++;
    bool isLate = Unknown0C > 300;
    switch (cFinishLineControlState::Unknown08) {
    case 0:
        func_00126B38(0.0f, 1.0f);
        if (isLate || EA::Math::fAbs(Unknown1FC.X) == 1.0f || ~Unknown150 < 277.77777f) {
            func_00126948(0.0f);
            cFinishLineControlState::Unknown08 = 1;
        }
        break;
    case 1:
        func_00126C00(0.0f);
        func_00126948(0.0f);
        func_00126C78(0.0f);
        Unknown150 *= 0.93f;
        if (isLate || (Unknown1FC.X == 0.0f && Unknown214.X == 0.0f)) {
            Unknown46C0.func_0015FCF8(0x2EE, 0, 5);
            cFinishLineControlState::Unknown08 = 2;
            Unknown150 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        }
        break;
    case 2:
        Unknown150 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        if (isLate || Unknown46C0.func_0015FF40(0)) {
            tAIUnknownTable& data = D_0032B390;
            tAIUnknownRoster& roster = data.Roster;
            if (roster.Unknown320 == 5 || roster.Unknown320 == 3) {
                if (func_0016BAA8(Unknown5820.Unknown74.Unknown7C, roster.Unknown31C) == 3) {
                    func_0011F3F8(1);
                } else {
                    func_0011F3B8(1, 0.0f);
                }
            } else if (roster.Unknown320 == 7) {
                if (Unknown110 == 0 && static_cast<float>(Unknown418) < static_cast<float>(roster.Unknown32C)) {
                    func_0011F3B8(1, 0.0f);
                } else {
                    func_0011F3F8(1);
                }
            } else if (roster.Unknown320 == 6) {
                if (D_00337C58->Unknown730->LessonMan->Unknown64) {
                    func_0011F3B8(1, 0.0f);
                } else {
                    func_0011F3F8(1);
                }
            } else {
                if (Unknown110 < (data.Roster.Count + 1) / 2) {
                    func_0011F3B8(1, 0.0f);
                } else {
                    func_0011F3F8(1);
                }
            }
            Unknown46C0.func_0015FCF8(0x2EF, 0, 5);
            Unknown46C0.Unknown018 = 0.5f;
            func_00128150();
            func_00127E80();
            Unknown46C0.Unknown018 = 1.0f;
            func_0011F610(4);
            cFinishLineControlState::Unknown08 = 3;
        }
        break;
    case 3:
        if (Unknown46C0.func_0015EEC0(1) == 8) {
            cFinishLineControlState::Unknown08 = 4;
        }
        break;
    case 4:
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0013CFF8", func_0013D320__FR18cFinishLineControli);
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
    int line = func_002109E0() % 7;
    while (!riderHasLine(rider, line)) {
        line++;
        if (line == 7) {
            line = 0;
        }
    }
    return func_0014CD18(riderView(&static_cast<cBoarder&>(control))->Unknown6CF4, D_00279548[line], 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_0013CFF8", func_0013D3C0__FR18cFinishLineControli);
#ifdef SKIP_ASM
// Says one of the lines the rider has, picked at random.
int func_0013D3C0(cFinishLineControl& control, int rider)
{
    int line = func_002109E0() % 9 + 7;
    while (!riderHasLine(rider, line)) {
        line++;
        if (line == 9) {
            line = 7;
        }
    }
    return func_0014CD18(riderView(&static_cast<cBoarder&>(control))->Unknown6CF4, D_00279548[line], 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_0013CFF8", func_0013D468__FR18cFinishLineControli);
#ifdef SKIP_ASM
// Says one of the lines the rider has, picked at random.
int func_0013D468(cFinishLineControl& control, int rider)
{
    int line = (func_002109E0() & 3) + 9;
    while (!riderHasLine(rider, line)) {
        line++;
        if (line == 4) {
            line = 9;
        }
    }
    return func_0014CD18(riderView(&static_cast<cBoarder&>(control))->Unknown6CF4, D_00279548[line], 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_0013CFF8", func_0013D500);

INCLUDE_ASM("_Unknown/tu_0013CFF8", writeToReplayFrame__18cFinishLineControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFinishLineControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cFinishLineControlState& state = *this;
    state.StateMarker = 0xDEADBF0A;
    state.StateSize = sizeof(cFinishLineControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cFinishLineControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0013CFF8", readFromReplayFrame__18cFinishLineControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFinishLineControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cFinishLineControlState*>(this)), sizeof(cFinishLineControlState));
    ASSERT(cFinishLineControlState::StateSize == sizeof(cFinishLineControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0013CFF8", update__12cVoidControlRC11tControlCmd);
#ifdef SKIP_ASM
void cVoidControl::update(const tControlCmd& cmd)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0013CFF8", loseFocus__17cResetWaitControli);
#ifdef SKIP_ASM
// 99.9%: cResetWaitControlState is 4 bytes smaller in this game than src/ai/boarderstate.h says, so the rider's
//   virtual base pointer is at 0x14 here, not 0x18.
void cResetWaitControl::loseFocus(int next)
{
    tFinishRiderView* rider = riderView(this);
    rider->Unknown370 = 1.0f;
    rider->Unknown374 = 0.0f;
    if (rider->Unknown24 >= 0) {
        D_002852F8.getGame()->Unknown38->func_001A32C8(0xC, rider->Unknown24);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0013CFF8", gainFocus__17cResetWaitControli);
#ifdef SKIP_ASM
void cResetWaitControl::gainFocus(int previous)
{
    cResetWaitControlState::Unknown08 = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0013CFF8", update__17cResetWaitControlRC11tControlCmd);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Fades the picture out and in again around the reset.
void cResetWaitControl::update(const tControlCmd& cmd)
{
    cResetWaitControlState::Unknown08 += 1.0f / 60.0f;
    float level = (0.5f - cResetWaitControlState::Unknown08) * 2.0f;
    Unknown448 = bracket(0.0f, level, 1.0f);
    if (cResetWaitControlState::Unknown08 > 0.2f) {
        if (Unknown38 >= 0) {
            D_00337C58->Unknown730->Unknown38->func_001A7848(0xC, Unknown38);
        }
        float alpha = 1.0f - (0.5f - cResetWaitControlState::Unknown08) / 0.3f;
        Unknown44C = bracket(0.0f, alpha, 1.0f);
    }
    if (cResetWaitControlState::Unknown08 > 0.8f) {
        cReplay* replay = D_00337C58->Unknown730->Unknown40;
        if (replay && replay->isPlayback() && D_00337770 == Unknown460) {
            if (D_003368B0.func_00175E50() || D_003368B0.Unknown03C) {
                D_003368B0.func_00175EB8(1);
            }
            if (D_00337C58->Unknown730->Views[0].Unknown10->func_00175E50() || D_00337C58->Unknown730->Views[0].Unknown10->Unknown03C) {
                D_00337C58->Unknown730->Views[0].Unknown10->func_00175EB8(1);
            }
        }
        func_00118C08(Unknown10);
        func_00119220(Unknown0C, 0);
    }
    if (D_00337C58->Unknown730->Unknown40 && D_00337C58->Unknown730->Unknown40->AutoReplay) {
        Unknown44C = 0.0f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0013CFF8", writeToReplayFrame__17cResetWaitControlP14cBxReplayFrame);
#ifdef SKIP_ASM
// 99.8%: the state is 0x14 bytes here (0x18 in src/ai/boarderstate.h).
void cResetWaitControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cResetWaitControlState& state = *this;
    state.StateMarker = 0xDEADBF0B;
    state.StateSize = sizeof(cResetWaitControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cResetWaitControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0013CFF8", readFromReplayFrame__17cResetWaitControlP14cBxReplayFrame);
#ifdef SKIP_ASM
// 99.9%: the state is 0x14 bytes here (0x18 in src/ai/boarderstate.h).
void cResetWaitControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cResetWaitControlState*>(this)), sizeof(cResetWaitControlState));
    ASSERT(cResetWaitControlState::StateSize == sizeof(cResetWaitControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0013CFF8", func_0013DA58);
