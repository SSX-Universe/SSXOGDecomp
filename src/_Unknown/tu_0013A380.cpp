#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/boarderhandler.h"
#include "bx/appman.h"
#include "camera/camera.h"
#include "main/game.h"
#include "ui/overlaycolours.h"
#include "bxassert.h"

// The animation player at 0x6CF4 of the rider (_Unknown/tu_001493F0).
class cUnknown151980 {
public:
    int func_00150F10();

    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08; // the clip's id
};

void func_0014CD18(int player, int anim, int arg, int layer);
// The camera's function that starts a script by name (cBxCamera's; camera/ has it unnamed).
extern "C" void func_0015DA00(cBxCamera* camera, const char* name);

// The AI manager's race state is at 0x24 here; src/ai/aimanager.h has it at 0x1C.
struct tAIManagerView {
    char Unknown00[0x24];
    tAIState CurrentAIState;
};
#endif

INCLUDE_ASM("_Unknown/tu_0013A380", update__18cSitAndWaitControlRC11tControlCmd);
#ifdef SKIP_ASM
// 92.9%: retail has the state in $a1 and fills the branch delay slot with an unused `addiu $v1, $zero, 1`.
void cSitAndWaitControl::update(const tControlCmd& cmd)
{
    cGame* game = D_002852F8.getGame();
    ASSERT(game->Unknown1C != 0);
    if (reinterpret_cast<tAIManagerView*>(game->Unknown1C)->CurrentAIState == AIS_Race) {
        if (Unknown38 >= 0) {
            func_0015DA00(game->func_00181D40(Unknown38)->Unknown10, "RaceStarted2");
        }
        func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 3, 0, 5);
        func_0010B340(6);
        func_0010B330(0x12);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0013A380", update__20cGetupFromSitControlRC11tControlCmd);
#ifdef SKIP_ASM
void cGetupFromSitControl::update(const tControlCmd& cmd)
{
    cUnknown151980* player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
    int anim = player->Unknown08;
    if (anim == 0x34 || anim == 0x50 || player->func_00150F10()) {
        if (anim != 0x50) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x50, 0, 5);
        }
        func_0010B330(3);
        func_0010B340(2);
        Unknown150 += Unknown180 * 416.66666f;
        Unknown160 = ~Unknown150;
    } else {
        Unknown150[0] = 0.0f;
        Unknown150[1] = 0.0f;
        Unknown150[2] = 0.0f;
        Unknown160 = 0.0f;
    }
    Unknown214.clear();
    Unknown208.clear();
    Unknown1FC.clear();
}
#endif

INCLUDE_ASM("_Unknown/tu_0013A380", gainFocus__17cGate2BaseControli);
#ifdef SKIP_ASM
void cGate2BaseControl::gainFocus(int previous)
{
    if (Unknown38 >= 0) {
        func_0015DA00(D_002852F8.getGame()->func_00181D40(Unknown38)->Unknown10, "RaceStarted");
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0013A380", update__17cGate2BaseControlRC11tControlCmd);
#ifdef SKIP_ASM
void cGate2BaseControl::update(const tControlCmd& cmd)
{
    if (reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08 != 2) {
        func_0010B340(2);
        func_0010B330(3);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0013A380", gainFocus__22cGateAnticipateControli);
#ifdef SKIP_ASM
void cGateAnticipateControl::gainFocus(int previous)
{
    HeldAtExtremeSec = 0.0f;
    CurThrustMin = 0.0f;
    CurThrustMax = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0013A380", update__22cGateAnticipateControlRC11tControlCmd);
#ifdef SKIP_ASM
// Rocks back and forth in the gate with the stick, and keeps the last two ends (SSX 3's cGateControl::doGateRock).
void cGateAnticipateControl::update(const tControlCmd& cmd)
{
    float previous = Unknown238.X;
    float target = 0.5f - cmd.GateCmd.getUnknown0() * 0.5f;
    Unknown1C0 = func_0010AF30();
    float rate = (Unknown464->Unknown0E[7] * 0.71808594f * (1.0f / 255.0f) + 0.4875571f) * 4.437673f;
    float difference = EA::Math::fAbs(target - Unknown238.X);
    Unknown238.RateSlide(target, rate * (difference < 0.2146618f ? 0.2146618f : difference));
    Unknown238.update();
    float current = Unknown238.X;
    if (previous == current) {
        HeldAtExtremeSec += 1.0f / 60.0f;
    } else {
        HeldAtExtremeSec = 0.0f;
        if (previous < current) {
            CurThrustMax = current;
        } else {
            CurThrustMin = current;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0013A380", loseFocus__22cGateAnticipateControli);
#ifdef SKIP_ASM
void cGateAnticipateControl::loseFocus(int next)
{
    Unknown1C8 = 555.55554f;
    if (Unknown238.Z < 0.5f && HeldAtExtremeSec < 1.0f / 150.0f) {
        Unknown1C8 = (CurThrustMax - CurThrustMin) * 2024.8037f * (1.0f - Unknown238.X) / (HeldAtExtremeSec + 1.0f);
        if (Unknown1C8 < 0.0f) {
            Unknown1C8 = 0.0f;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0013A380", writeToReplayFrame__22cGateAnticipateControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cGateAnticipateControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cGateAnticipateControlState& state = *this;
    state.StateMarker = 0xDEADBF08;
    state.StateSize = sizeof(cGateAnticipateControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cGateAnticipateControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0013A380", readFromReplayFrame__22cGateAnticipateControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cGateAnticipateControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cGateAnticipateControlState*>(this)), sizeof(cGateAnticipateControlState));
    ASSERT(cGateAnticipateControlState::StateSize == sizeof(cGateAnticipateControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0013A380", update__18cGateLaunchControlRC11tControlCmd);
#ifdef SKIP_ASM
void cGateLaunchControl::update(const tControlCmd& cmd)
{
    int anim = reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08;
    Unknown1C0 = func_0010AF30();
    float scale = Unknown464->Unknown0E[7] * 0.71808594f * (1.0f / 255.0f) + 0.4875571f;
    if (anim == 0) {
        func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 1, 0, 5);
        Unknown238.RateSlide(1.0f, scale * 4.437673f * 0.2146618f);
    } else if (anim != 1) {
        func_0010B340(2);
        func_0010B330(7);
        Unknown150 = Unknown180 * (scale * Unknown1C8);
        Unknown160 = ~Unknown150;
    }
    Unknown238.update();
}
#endif

INCLUDE_ASM("_Unknown/tu_0013A380", func_0013A9F8);


INCLUDE_ASM("_Unknown/tu_0013A380", gainFocus__18cNaturalAirControli);
#ifdef SKIP_ASM
void cNaturalAirControl::gainFocus(int previous)
{
    Unknown1FC.RateSlide(0.0f, 4.0f);
    Unknown08 = Unknown214.X;
    ASSERT(Unknown1DC);
}
#endif
