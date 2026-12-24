#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/boarderhandler.h"
#include "ui/overlaycolours.h"
#include "bxassert.h"

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_001055F0__15cPrewindControl (_Unknown/tu_001055F0): no function of this game is paired with it
#ifdef SKIP_ASM
// Starts the animation for the direction of the prewind, one column for each value of Unknown1DC.
void cPrewindControl::func_001055F0()
{
    int animations[9][5] = {
        { 0x218, 0x218, 0x218, 0x261, 0x260 },
        { 0x220, 0x262, 0x262, 0x268, 0x26C },
        { 0x21C, 0x21C, 0x21C, 0x268, 0x26C },
        { 0x21A, 0x264, 0x264, 0x266, 0x26B },
        { 0x21B, 0x21B, 0x21B, 0x269, 0x26D },
        { 0x21E, 0x21E, 0x21E, 0x268, 0x26C },
        { 0x219, 0x265, 0x265, 0x267, 0x26A },
        { 0x21D, 0x21D, 0x21D, 0x269, 0x26D },
        { 0x21F, 0x263, 0x263, 0x269, 0x26D },
    };
    float angle;
    if (Unknown1B4) {
        angle = EA::Math::fATan2(-Unknown22C.X, -Unknown220.X);
    } else {
        angle = EA::Math::fATan2(Unknown22C.X, Unknown220.X);
    }
    if (Unknown22C.X == 0.0f && Unknown220.X == 0.0f) {
        Unknown46C0.func_001514E0(animations[0][Unknown1DC], 0, 5);
    } else if (EA::Math::fAbs(angle) > 2.7488935f) {
        Unknown46C0.func_001514E0(animations[1][Unknown1DC], 0, 5);
    } else if (angle > 1.9634954f) {
        Unknown46C0.func_001514E0(animations[2][Unknown1DC], 0, 5);
    } else if (angle > 1.1780972f) {
        Unknown46C0.func_001514E0(animations[3][Unknown1DC], 0, 5);
    } else if (angle > 0.3926991f) {
        Unknown46C0.func_001514E0(animations[4][Unknown1DC], 0, 5);
    } else if (angle < -1.9634954f) {
        Unknown46C0.func_001514E0(animations[5][Unknown1DC], 0, 5);
    } else if (angle < -1.1780972f) {
        Unknown46C0.func_001514E0(animations[6][Unknown1DC], 0, 5);
    } else if (angle < -0.3926991f) {
        Unknown46C0.func_001514E0(animations[7][Unknown1DC], 0, 5);
    } else {
        Unknown46C0.func_001514E0(animations[8][Unknown1DC], 0, 5);
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00105A60__15cPrewindControlfiP13tBoarderValuef (_Unknown/tu_00105A60): no function of this game is paired with it
#ifdef SKIP_ASM
void cPrewindControl::func_00105A60(float target, int flip, tBoarderValue* value, float rate)
{
    if (flip) {
        target = -target;
    }
    value->RateSlide(target, rate * EA::Math::fAbs(target - value->X) *
                                 (Unknown464->Unknown0E[10] * 0.32901537f * (1.0f / 255.0f) + 0.8124317f));
}
#endif
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0013A380", update__18cSitAndWaitControlRC11tControlCmd);

INCLUDE_ASM("_Unknown/tu_0013A380", update__20cGetupFromSitControlRC11tControlCmd);

INCLUDE_ASM("_Unknown/tu_0013A380", gainFocus__17cGate2BaseControli);

INCLUDE_ASM("_Unknown/tu_0013A380", update__17cGate2BaseControlRC11tControlCmd);

INCLUDE_ASM("_Unknown/tu_0013A380", gainFocus__22cGateAnticipateControli);

INCLUDE_ASM("_Unknown/tu_0013A380", update__22cGateAnticipateControlRC11tControlCmd);

INCLUDE_ASM("_Unknown/tu_0013A380", loseFocus__22cGateAnticipateControli);

INCLUDE_ASM("_Unknown/tu_0013A380", writeToReplayFrame__15cPrewindControlP14cBxReplayFrame);
#ifdef SKIP_ASM
// 99.7%: 3 rows differ only in constants or offsets; the control classes and the rider in src/ai/ still have SSX
//   Tricky's layout.
void cPrewindControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cPrewindControlState& state = *this;
    state.StateMarker = 0xDEADBF12;
    state.StateSize = sizeof(cPrewindControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cPrewindControlState));
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's readFromReplayFrame__15cPrewindControlP14cBxReplayFrame (_Unknown/tu_00105A60): no function of this game is paired with it
#ifdef SKIP_ASM
void cPrewindControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cPrewindControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cPrewindControlState));
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0013A380", readFromReplayFrame__15cPrewindControlP14cBxReplayFrame);
#ifdef SKIP_ASM
// 99.9%: 2 rows differ only in constants or offsets; the control classes and the rider in src/ai/ still have SSX
//   Tricky's layout.
void cPrewindControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cPrewindControlState*>(this)), sizeof(cPrewindControlState));
    ASSERT(cPrewindControlState::StateSize == sizeof(cPrewindControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0013A380", update__18cGateLaunchControlRC11tControlCmd);

INCLUDE_ASM("_Unknown/tu_0013A380", func_0013A9F8);


#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00105B90__FfRC8t4Vector (_Unknown/tu_00105A60): no function of this game is paired with it
#ifdef SKIP_ASM
// A second copy of __ml__FfRC8t4Vector, probably of the same inline function.
t4Vector func_00105B90(float scale, const t4Vector& a) { return a * scale; }
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0013A380", gainFocus__18cNaturalAirControli);
