#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/boarderhandler.h"
#include "bx/appman.h"
#include "camera/camera.h"
#include "main/game.h"
#include "ui/overlaycolours.h"
#include "bxassert.h"
#include "ai/riderplayer.h"

// The AI manager's race state is at 0x24 here; src/ai/aimanager.h has it at 0x1C.
struct tAIManagerView {
    char Unknown00[0x24];
    tAIState CurrentAIState;
};
#endif

INCLUDE_ASM("ai/control/gatecontrol", update__18cSitAndWaitControlRC11tControlCmd);
#ifdef SKIP_ASM
// 92.8%: checked against the assembly; the behaviour is the same; retail has the state in a1 and fills the branch
// delay slot with an unused load of 1.
void cSitAndWaitControl::update(const tControlCmd& cmd)
{
    cGame* game = D_002852F8.getGame();
    ASSERT(game->AI != 0);
    if (reinterpret_cast<tAIManagerView*>(game->AI)->CurrentAIState == AIS_Race) {
        if (ViewIndex >= 0) {
            {
                cBxCamera* camera = game->func_00181D40(ViewIndex)->Camera;
                camera->func_0015DA00("RaceStarted2");
            }
        }
        playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 3, 0, 5);
        setMotionState(6);
        setControlState(0x12);
    }
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", update__20cGetupFromSitControlRC11tControlCmd);
#ifdef SKIP_ASM
void cGetupFromSitControl::update(const tControlCmd& cmd)
{
    cUnknown151980* player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
    int anim = player->Unknown08;
    if (anim == 0x34 || anim == 0x50 || player->isClipFinished()) {
        if (anim != 0x50) {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x50, 0, 5);
        }
        setControlState(3);
        setMotionState(MS_Ground);
        Velocity += Forward * 416.66666f;
        Unknown160 = ~Velocity;
    } else {
        Velocity[0] = 0.0f;
        Velocity[1] = 0.0f;
        Velocity[2] = 0.0f;
        Unknown160 = 0.0f;
    }
    Lean.clear();
    Crouch.clear();
    Brake.clear();
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", gainFocus__17cGate2BaseControli);
#ifdef SKIP_ASM
void cGate2BaseControl::gainFocus(int previous)
{
    if (ViewIndex >= 0) {
        {
            cBxCamera* camera = D_002852F8.getGame()->func_00181D40(ViewIndex)->Camera;
            camera->func_0015DA00("RaceStarted");
        }
    }
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", update__17cGate2BaseControlRC11tControlCmd);
#ifdef SKIP_ASM
void cGate2BaseControl::update(const tControlCmd& cmd)
{
    if (reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08 != 2) {
        setMotionState(MS_Ground);
        setControlState(3);
    }
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", gainFocus__22cGateAnticipateControli);
#ifdef SKIP_ASM
void cGateAnticipateControl::gainFocus(int previous)
{
    HeldAtExtremeSec = 0.0f;
    CurThrustMin = 0.0f;
    CurThrustMax = 0.0f;
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", update__22cGateAnticipateControlRC11tControlCmd);
#ifdef SKIP_ASM
// Rocks back and forth in the gate with the stick, and keeps the last two ends (SSX 3's cGateControl::doGateRock).
void cGateAnticipateControl::update(const tControlCmd& cmd)
{
    float previous = GateRock.X;
    float target = 0.5f - cmd.GateCmd.getUnknown0() * 0.5f;
    KneeOffset = getStartGateKneeOffset();
    float rate = (Entry->Stats[kAbility_GateStart] * 0.71808594f * (1.0f / 255.0f) + 0.4875571f) * 4.437673f;
    float difference = EA::Math::fAbs(target - GateRock.X);
    GateRock.RateSlide(target, rate * (difference < 0.2146618f ? 0.2146618f : difference));
    GateRock.update();
    float current = GateRock.X;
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

INCLUDE_ASM("ai/control/gatecontrol", loseFocus__22cGateAnticipateControli);
#ifdef SKIP_ASM
void cGateAnticipateControl::loseFocus(int next)
{
    LaunchAmount = 555.55554f;
    if (GateRock.Z < 0.5f && HeldAtExtremeSec < 1.0f / 150.0f) {
        LaunchAmount = (CurThrustMax - CurThrustMin) * 2024.8037f * (1.0f - GateRock.X) / (HeldAtExtremeSec + 1.0f);
        if (LaunchAmount < 0.0f) {
            LaunchAmount = 0.0f;
        }
    }
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", writeToReplayFrame__22cGateAnticipateControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cGateAnticipateControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cGateAnticipateControlState& state = *this;
    state.StateMarker = 0xDEADBF08;
    state.StateSize = sizeof(cGateAnticipateControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cGateAnticipateControlState));
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", readFromReplayFrame__22cGateAnticipateControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cGateAnticipateControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cGateAnticipateControlState*>(this)), sizeof(cGateAnticipateControlState));
    ASSERT(cGateAnticipateControlState::StateSize == sizeof(cGateAnticipateControlState));
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", update__18cGateLaunchControlRC11tControlCmd);
#ifdef SKIP_ASM
void cGateLaunchControl::update(const tControlCmd& cmd)
{
    int anim = reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08;
    KneeOffset = getStartGateKneeOffset();
    float scale = Entry->Stats[7] * 0.71808594f * (1.0f / 255.0f) + 0.4875571f;
    if (anim == 0) {
        playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 1, 0, 5);
        GateRock.RateSlide(1.0f, scale * 4.437673f * 0.2146618f);
    } else if (anim != 1) {
        setMotionState(2);
        setControlState(7);
        Velocity = Forward * (scale * LaunchAmount);
        Unknown160 = ~Velocity;
    }
    GateRock.update();
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", _GLOBAL_$I$update__18cSitAndWaitControlRC11tControlCmd);


INCLUDE_ASM("ai/control/gatecontrol", gainFocus__18cNaturalAirControli);
#ifdef SKIP_ASM
void cNaturalAirControl::gainFocus(int previous)
{
    Brake.RateSlide(0.0f, 4.0f);
    StartLean = Lean.X;
    ASSERT(RailslideMode);
}
#endif
