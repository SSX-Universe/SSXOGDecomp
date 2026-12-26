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
#include "sound/asyncsys.h"

#endif

INCLUDE_ASM("ai/control/gatecontrol", update__18cSitAndWaitControlRC11tControlCmd);
#ifdef SKIP_ASM
// Gets up when the race is on.
void cSitAndWaitControl::update(const tControlCmd& cmd)
{
    cGame* game = gApplication.getGame();
    tAIState state = game->AI->CurrentAIState;
    ASSERT(state != AIS_PreRace); // leaves the unused load of 1 in the branch's delay slot
    ASSERT(game);
    if (state == AIS_Race) {
        if (ViewIndex >= 0) {
            game->getView(ViewIndex)->Camera->startScript("RaceStarted2");
        }
        RiderAnim->play(kAID_SG_FREERIDEGU, 0, kClipPoint_Start);
        setMotionState(MS_WipeoutRecover);
        setControlState(CS_GetupFromSit);
    }
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", update__20cGetupFromSitControlRC11tControlCmd);
#ifdef SKIP_ASM
// Rides off when he is up.
void cGetupFromSitControl::update(const tControlCmd& cmd)
{
    cRiderAnim* player = RiderAnim;
    int anim = player->CurrentAnimID;
    if (anim == kAID_RL_BASECYCLEFAST || anim == kAID_J_2GO || player->isClipFinished()) {
        if (anim != kAID_J_2GO) {
            RiderAnim->play(kAID_J_2GO, 0, kClipPoint_Start);
        }
        setControlState(CS_Cruise);
        setMotionState(MS_Ground);
        Velocity += Forward * 416.66666f;
        Speed = ~Velocity;
    } else {
        Velocity[0] = 0.0f;
        Velocity[1] = 0.0f;
        Velocity[2] = 0.0f;
        Speed = 0.0f;
    }
    Lean.clear();
    Crouch.clear();
    Brake.clear();
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", gainFocus__17cGate2BaseControli);
#ifdef SKIP_ASM
// Runs the camera's script for the start.
void cGate2BaseControl::gainFocus(int previous)
{
    if (ViewIndex >= 0) {
        {
            cBxCamera* camera = gApplication.getGame()->getView(ViewIndex)->Camera;
            camera->startScript("RaceStarted");
        }
    }
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", update__17cGate2BaseControlRC11tControlCmd);
#ifdef SKIP_ASM
// Rides on when the start has played.
void cGate2BaseControl::update(const tControlCmd& cmd)
{
    if (RiderAnim->CurrentAnimID != kAID_G_GATE2BASE) {
        setMotionState(MS_Ground);
        setControlState(CS_Cruise);
    }
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", gainFocus__22cGateAnticipateControli);
#ifdef SKIP_ASM
// Starts to measure how he rocks.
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
    float target = 0.5f - cmd.GateCmd.getAnticipate() * 0.5f;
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
// The speed he starts with: more the further he swung, if the gate opens while he still swings; a fixed one if he is
// holding still by then.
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
// Writes its state to a frame of the replay.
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
// Reads its state back from a frame of the replay.
void cGateAnticipateControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cGateAnticipateControlState*>(this)), sizeof(cGateAnticipateControlState));
    ASSERT(cGateAnticipateControlState::StateSize == sizeof(cGateAnticipateControlState));
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", update__18cGateLaunchControlRC11tControlCmd);
#ifdef SKIP_ASM
// Pushes off, as well as the rider's gate ability lets him.
void cGateLaunchControl::update(const tControlCmd& cmd)
{
    int anim = RiderAnim->CurrentAnimID;
    KneeOffset = getStartGateKneeOffset();
    float scale = Entry->Stats[kAbility_GateStart] * 0.71808594f * (1.0f / 255.0f) + 0.4875571f;
    if (anim == kAID_G_GATESTART) {
        RiderAnim->play(kAID_GateLaunch, 0, kClipPoint_Start);
        GateRock.RateSlide(1.0f, scale * 4.437673f * 0.2146618f);
    } else if (anim != 1) {
        setMotionState(MS_Ground);
        setControlState(CS_Gate2Base);
        Velocity = Forward * (scale * LaunchAmount);
        Speed = ~Velocity;
    }
    GateRock.update();
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", _GLOBAL_$I$update__18cSitAndWaitControlRC11tControlCmd);


INCLUDE_ASM("ai/control/gatecontrol", gainFocus__18cNaturalAirControli);
#ifdef SKIP_ASM
// Starts to let go of the brake.
void cNaturalAirControl::gainFocus(int previous)
{
    Brake.RateSlide(0.0f, 4.0f);
    StartLean = Lean.X;
    ASSERT(RailslideMode);
}
#endif
