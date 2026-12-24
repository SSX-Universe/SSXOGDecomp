#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "ui/overlaycolours.h"
#include "sound/soundsys.h"
#include "math/quat.h"
#include "bxassert.h"

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's update__17cGate2BaseControlRC11tControlCmd (_Unknown/tu_00105DC0): no function of this game is paired with it
#ifdef SKIP_ASM
void cGate2BaseControl::update(const tControlCmd& cmd)
{
    func_0011D038(cmd.CruiseCmd.Unknown3, cmd.CruiseCmd.Unknown4);
    func_00126948(cmd.CruiseCmd.getUnknown5());
    func_00127918(cmd.CruiseCmd.getUnknown23(), cmd.CruiseCmd.getUnknown25());
    if (cmd.CruiseCmd.Reset || !Unknown290) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        func_00118F10(101.46069f);
    } else if (Unknown46C0.func_001512F0(0) != 0x1FD) {
        func_0011F610(2);
        func_0011F608(3);
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's gainFocus__22cGateAnticipateControli (_Unknown/tu_00105DC0): no function of this game is paired with it
#ifdef SKIP_ASM
void cGateAnticipateControl::gainFocus(int previous)
{
    HeldAtExtremeSec = 0.0f;
    CurThrustMin = 0.0f;
    CurThrustMax = 0.0f;
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's update__22cGateAnticipateControlRC11tControlCmd (_Unknown/tu_00105DC0): no function of this game is paired with it
#ifdef SKIP_ASM
// Rocks back and forth in the gate with the stick, and keeps the last two ends (SSX 3's cGateControl::doGateRock).
void cGateAnticipateControl::update(const tControlCmd& cmd)
{
    float previous = Unknown238.X;
    float highest = Unknown46C0.func_0015FDE0(1, 0);
    float target;
    if (cmd.GateCmd.getUnknown0() > 0.0f) {
        target = highest;
    } else if (cmd.GateCmd.getUnknown0() < 0.0f) {
        target = 0.0f;
    } else {
        target = highest * 0.5f;
    }
    Unknown1C0 = func_0011E9D8();
    cBoarder* rider = this;
    float rate = (rider->Unknown464->Unknown0E[7] * 0.71808594f * (1.0f / 255.0f) + 0.4875571f) * 4.437673f;
    float difference = EA::Math::fAbs(target - rider->Unknown238.X);
    rider->Unknown238.RateSlide(target, rate * (difference < 0.2146618f ? 0.2146618f : difference));
    rider->Unknown238.update();
    float current = rider->Unknown238.X;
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
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's loseFocus__22cGateAnticipateControli (_Unknown/tu_00105DC0): no function of this game is paired with it
#ifdef SKIP_ASM
void cGateAnticipateControl::loseFocus(int next)
{
    cBoarder* rider = this;
    rider->Unknown1C8 = 555.55554f;
    if (rider->Unknown238.Z < 0.5f && HeldAtExtremeSec < 1.0f / 150.0f) {
        rider->Unknown1C8 = (CurThrustMax - CurThrustMin) * 2024.8037f * (1.0f - rider->Unknown238.X) /
            (HeldAtExtremeSec + 1.0f);
        if (rider->Unknown1C8 < 555.55554f) {
            rider->Unknown1C8 = 555.55554f;
        }
    }
}
#endif
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0013AA78", update__18cNaturalAirControlRC11tControlCmd);

INCLUDE_ASM("_Unknown/tu_0013AA78", writeToReplayFrame__18cNaturalAirControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cNaturalAirControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cNaturalAirControlState& state = *this;
    state.StateMarker = 0xDEADBF0F;
    state.StateSize = sizeof(cNaturalAirControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cNaturalAirControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0013AA78", readFromReplayFrame__18cNaturalAirControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cNaturalAirControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cNaturalAirControlState*>(this)), sizeof(cNaturalAirControlState));
    ASSERT(cNaturalAirControlState::StateSize == sizeof(cNaturalAirControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0013AA78", gainFocus__12cSpinControli);

INCLUDE_ASM("_Unknown/tu_0013AA78", update__12cSpinControlRC11tControlCmd);

INCLUDE_ASM("_Unknown/tu_0013AA78", loseFocus__12cSpinControli);

INCLUDE_ASM("_Unknown/tu_0013AA78", writeToReplayFrame__12cSpinControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSpinControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cSpinControlState& state = *this;
    state.StateMarker = 0xDEADBF1A;
    state.StateSize = sizeof(cSpinControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cSpinControlState));
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's readFromReplayFrame__22cGateAnticipateControlP14cBxReplayFrame (_Unknown/tu_00105DC0): no function of this game is paired with it
#ifdef SKIP_ASM
void cGateAnticipateControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cGateAnticipateControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cGateAnticipateControlState));
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's gainFocus__18cGateLaunchControli (_Unknown/tu_00105DC0): no function of this game is paired with it
#ifdef SKIP_ASM
void cGateLaunchControl::gainFocus(int previous)
{
    Unknown238.RateSlide(1.0f, (Unknown464->Unknown0E[7] * 0.71808594f * (1.0f / 255.0f) + 0.4875571f) * 4.437673f * 0.2146618f);
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's update__18cGateLaunchControlRC11tControlCmd (_Unknown/tu_00105DC0): no function of this game is paired with it
#ifdef SKIP_ASM
// 98.8%, see doc/problematic_functions.md
void cGateLaunchControl::update(const tControlCmd& cmd)
{
    Unknown238.update();
    cBoarder* rider = this;
    if (~Unknown150 == 0.0f) {
        if (rider->Unknown46C0.func_0015FDE0(2, 0) <= rider->Unknown238.X) {
            cBoarder* mover = this;
            mover->Unknown150 = mover->Unknown180 *
                ((mover->Unknown464->Unknown0E[7] * 0.71808594f * (1.0f / 255.0f) + 0.4875571f) * mover->Unknown1C8);
            func_0011F610(2);
        }
        rider = this;
    }
    if (rider->Unknown238.X == 1.0f) {
        if (rider->Unknown424 != 2) {
            rider->func_0010B340(2);
            rider = this;
        }
        rider->Unknown46C0.func_001514E0(0x1FD, 0, 5);
        func_0011F608(7);
    }
    Unknown1C0 = func_0011E9D8();
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0013AA78", readFromReplayFrame__12cSpinControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSpinControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cSpinControlState*>(this)), sizeof(cSpinControlState));
    ASSERT(cSpinControlState::StateSize == sizeof(cSpinControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0013AA78", gainFocus__18cUnknown7E0Controli);
#ifdef SKIP_ASM
void cUnknown7E0Control::gainFocus(int previous)
{
    tUnknown7E0ControlState::Unknown08 = 0.0f;
    tUnknown7E0ControlState::Unknown10 = 1;
    tUnknown7E0ControlState::Unknown0C = 0.0f;
    tUnknown7E0ControlState::Unknown14 = 0.0f;
    tUnknown7E0ControlState::Unknown18 = tUnknown7E0ControlState::Unknown08 < Unknown150 * Unknown180 || Unknown1A0.Vector.Z < tUnknown7E0ControlState::Unknown08;
    Unknown250.clear();
    Unknown25C.clear();
    func_0010A2C0(&this->tUnknown7E0ControlState::Unknown20, &this->tUnknown7E0ControlState::Unknown1C);
}
#endif

INCLUDE_ASM("_Unknown/tu_0013AA78", update__18cUnknown7E0ControlRC11tControlCmd);

INCLUDE_ASM("_Unknown/tu_0013AA78", func_0013C838);

INCLUDE_ASM("_Unknown/tu_0013AA78", func_0013CA88__18cUnknown7E0ControlffRfR13tBoarderValue);
#ifdef SKIP_ASM
void cUnknown7E0Control::func_0013CA88(float input, float rate, float& direction, tBoarderValue& value)
{
    float current = direction;
    if (input * current > 0.0f) {
        value.Z = current;
        value.Y = rate;
    } else if (input * current < 0.0f) {
        value.Z = 0.0f;
        value.Y = rate;
        direction = value.X;
    } else if (input < 0.0f) {
        direction = -1.0f;
    } else if (0.0f < input) {
        direction = 1.0f;
    } else {
        value.Y = 0.0f;
        value.Z = value.X;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0013AA78", writeToReplayFrame__18cUnknown7E0ControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cUnknown7E0Control::writeToReplayFrame(cBxReplayFrame* frame)
{
    tUnknown7E0ControlState& state = *this;
    state.StateMarker = 0xDEADBF1F;
    state.StateSize = sizeof(tUnknown7E0ControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(tUnknown7E0ControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0013AA78", readFromReplayFrame__18cUnknown7E0ControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cUnknown7E0Control::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<tUnknown7E0ControlState*>(this)), sizeof(tUnknown7E0ControlState));
    ASSERT(tUnknown7E0ControlState::StateSize == sizeof(tUnknown7E0ControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0013AA78", func_0013CB80);


#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's update__18cSitAndWaitControlRC11tControlCmd (_Unknown/tu_00105BC0): no function of this game is paired with it
#ifdef SKIP_ASM
void cSitAndWaitControl::update(const tControlCmd& cmd)
{
    cGame* game = D_00337C58->Unknown730;
    if (game->Unknown1C->CurrentAIState == 4) {
        if (Unknown38 >= 0) {
            (game->Views + Unknown38)->Unknown10->func_00175DE0("RaceStarted2", 0);
        }
        Unknown46C0.func_001514E0(0x1FE, 0, 5);
        func_0011F610(6);
        func_0011F608(0x12);
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's update__20cGetupFromSitControlRC11tControlCmd (_Unknown/tu_00105BC0): no function of this game is paired with it
#ifdef SKIP_ASM
void cGetupFromSitControl::update(const tControlCmd& cmd)
{
    int id = Unknown46C0.func_001512F0(0);
    if (id == 0x1FF || id == 0x221 || Unknown46C0.func_0015FF40(0)) {
        if (id != 0x221) {
            Unknown46C0.func_001514E0(0x221, 0, 5);
        }
        func_0011F608(3);
        func_0011F610(2);
        cBoarder* rider = this;
        rider->Unknown150 += rider->Unknown180 * 416.66666f;
    } else {
        Unknown150 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    }
    cBoarder* rider = this;
    rider->Unknown208.clear();
    rider->Unknown1FC.clear();
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's gainFocus__17cGate2BaseControli (_Unknown/tu_00105BC0): no function of this game is paired with it
#ifdef SKIP_ASM
void cGate2BaseControl::gainFocus(int previous)
{
    if (Unknown38 >= 0) {
        (D_00337C58->Unknown730->Views + Unknown38)->Unknown10->func_00175DE0("RaceStarted", 0);
    }
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0013AA78", func_0013CBD8);
#ifdef SKIP_ASM
// The quaternion product, out of line (a header inline's copy).
extern "C" tquat func_0013CBD8(const tquat& a, const tquat& b)
{
    return multiply(a, b);
}
#endif
