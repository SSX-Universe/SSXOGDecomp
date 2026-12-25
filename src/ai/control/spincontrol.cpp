#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "ui/overlaycolours.h"
#include "sound/soundsys.h"
#include "math/quat.h"
#include "bxassert.h"
#include "ai/riderplayer.h"
#include "ai/riderscore.h"
#include "sound/bxaudio.h"
#include "ai/ai.h"

#ifdef SKIP_ASM
void func_00150460(cUnknown151980* player);
extern "C" void func_00150A10(cUnknown151980* player);

// The spin command as this game lays it out (descriptive names).
struct tSpinCmdView {
    unsigned int Unknown0 : 8;
    unsigned int Reset : 1;
    unsigned int Unknown9 : 1;
    unsigned int Unknown10 : 1;
    unsigned int Unknown11 : 1;
    int Spin : 6;
    int Flip : 6;
    int SpinButtons : 2;
    int FlipButtons : 2;
    // Single bits as ints: retail shifts them out of the word with an arithmetic shift, as the cruise flags.
    int getUnknown9() const { return (*reinterpret_cast<const int*>(this) >> 9) & 1; }
    int getUnknown11() const { return (*reinterpret_cast<const int*>(this) >> 11) & 1; }
    float getSpin() const { return Spin / 31.0f; }
    float getFlip() const { return Flip / 31.0f; }
};

extern "C" void turnBoardBySticks(cUnknown7E0Control* control, const tControlCmd& cmd, int active);

// Descriptive name: keeps the pair of ends at least the limit from zero, on the side the first is on.
static inline void keepTurning(float& high, float& low, float limit)
{
    if (high < 0.0f) {
        if (-limit < low) {
            low = -limit;
            if (-limit < high) {
                high = -limit;
            }
        }
    } else {
        if (high < limit) {
            high = limit;
            if (low < limit) {
                low = limit;
            }
        }
    }
}

// Descriptive name: the angle of the vector (x, y), from fATan.
static inline float arcTangent(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) {
            return y;
        }
        if (0.0f <= y) {
            return 1.57079637f;
        }
        return -1.57079637f;
    }
    float angle = EA::Math::fATan(y / x);
    if (x < 0.0f) {
        if (0.0f < y) {
            angle += 3.1415927f;
        } else {
            angle -= 3.1415927f;
        }
    }
    return angle;
}

// Descriptive name.
static inline bool isClipType(int clip, int type) { return D_002AC2C0[clip].Unknown04 == type; }
tquat multiplyQuats(const tquat& a, const tquat& b); // the quaternion product, out of line

// The part of the rider's model object that his middle is worked out from (descriptive name).
struct tRiderRootView {
    char Unknown0000[0x472C];
    t3Vector Unknown472C;
    char Unknown4738[4];
    float Unknown473C;
};

// The inverse rotation in line, the form this game's tquat::xform has (math/quat.h's invxform calls out of line).
static inline t4Vector unrotate(const tquat& q, const t4Vector& v)
{
    ASSERT(v.Vector.W == 0.0f);
    const t3Vector& axis = q.imaginary();
    const t3Vector& p = reinterpret_cast<const t3Vector&>(v);
    t3Vector cross = axis % p;
    t3Vector cross2 = axis % cross;
    return t4Vector(p - (q.W + q.W) * cross + 2.0f * cross2, 0.0f);
}
#endif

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
    } else if (getUnknown46C0().func_001512F0(0) != 0x1FD) {
        func_0011F610(MS_Ground);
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
    float highest = getUnknown46C0().func_0015FDE0(1, 0);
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
    float rate = (rider->Unknown464->Unknown0E[kAbility_GateStart] * 0.71808594f * (1.0f / 255.0f) + 0.4875571f) * 4.437673f;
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

INCLUDE_ASM("ai/control/spincontrol", update__18cNaturalAirControlRC11tControlCmd);
#ifdef SKIP_ASM
void cNaturalAirControl::update(const tControlCmd& cmd)
{
    int animation = reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08;
    if (animation == 0x53) {
        Crouch.set(1.0f);
    } else {
        moveCrouch(cmd.NaturalAirCmd.getUnknown2());
    }
    int flag = cmd.NaturalAirCmd.Unknown0;
    if (Brake.X == 0.0f && Lean.X == 0.0f && PrewindSpin.X == 0.0f && PrewindFlip.X == 0.0f) {
        if (cmd.NaturalAirCmd.getUnknown8() != 0.0f || Crouch.X < 0.5f || flag) {
            if (animation != 0x53) {
                AirCycle.set(1.0f - Crouch.X);
                if (AirPredictor.getUnknown44() > 0.35f) {
                    func_00150460(reinterpret_cast<cUnknown151980*>(Unknown6CF4));
                }
                setControlState(0x13);
            }
        }
    } else if (flag) {
        Lean.RateSlide(0.0f, 4.0f);
        PrewindSpin.RateSlide(0.0f, 4.0f);
        PrewindFlip.RateSlide(0.0f, 4.0f);
    } else if (Lean.Z == 0.0f) {
        Lean.RateSlide(0.0f, 4.0f);
        if (PrewindSpin.X != 0.0f && cmd.NaturalAirCmd.getUnknown14() == 0.0f) {
            PrewindSpin.RateSlide(0.0f, 4.0f);
        }
        if (PrewindFlip.X != 0.0f && cmd.NaturalAirCmd.getUnknown20() == 0.0f) {
            PrewindFlip.RateSlide(0.0f, 4.0f);
        }
    } else {
        setupLean(cmd.NaturalAirCmd.getUnknown8());
        if (EA::Math::fAbs(cNaturalAirControlState::StartLean) <= EA::Math::fAbs(Lean.X)) {
            Lean.X = cNaturalAirControlState::StartLean;
        } else {
            Lean.RateSlide(0.0f, 4.0f);
        }
    }
    if (cmd.NaturalAirCmd.Reset) {
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("ai/control/spincontrol", writeToReplayFrame__18cNaturalAirControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cNaturalAirControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cNaturalAirControlState& state = *this;
    state.StateMarker = 0xDEADBF0F;
    state.StateSize = sizeof(cNaturalAirControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cNaturalAirControlState));
}
#endif

INCLUDE_ASM("ai/control/spincontrol", readFromReplayFrame__18cNaturalAirControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cNaturalAirControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cNaturalAirControlState*>(this)), sizeof(cNaturalAirControlState));
    ASSERT(cNaturalAirControlState::StateSize == sizeof(cNaturalAirControlState));
}
#endif

INCLUDE_ASM("ai/control/spincontrol", gainFocus__12cSpinControli);
#ifdef SKIP_ASM
void cSpinControl::gainFocus(int previous)
{
    ASSERT(SpinAngle == 0.0f);
    ASSERT(FlipAngle == 0.0f);
    if (0.0f < TrickBoostSec) {
        SpinSpeed *= 1.6f;
        FlipSpeed *= 1.6f;
        TrickBoostSec = 0.0f;
    }
    if (IsRidingFakie != reinterpret_cast<tRiderEntryView*>(Entry)->Unknown28) {
        SpinSpeed *= 0.8f;
        FlipSpeed *= 0.8f;
    }
    if (SpinSpeed > 0.0f) {
        cSpinControlState::MaxSpinSpeed = SpinSpeed;
        cSpinControlState::MinSpinSpeed = SpinSpeed * 0.3f;
        cSpinControlState::LeastSpinSpeed = SpinSpeed < 1.39626336f ? SpinSpeed : 1.39626336f;
        gpBXAudio->func_00200780(this);
    } else if (SpinSpeed < 0.0f) {
        cSpinControlState::MinSpinSpeed = SpinSpeed;
        cSpinControlState::MaxSpinSpeed = SpinSpeed * 0.3f;
        cSpinControlState::LeastSpinSpeed = -SpinSpeed < 1.39626336f ? -SpinSpeed : 1.39626336f;
        gpBXAudio->func_00200780(this);
    } else {
        cSpinControlState::LeastSpinSpeed = 0.0f;
        cSpinControlState::MaxSpinSpeed = 0.0f;
        cSpinControlState::MinSpinSpeed = 0.0f;
    }
    if (FlipSpeed > 0.0f) {
        cSpinControlState::MaxFlipSpeed = FlipSpeed;
        cSpinControlState::MinFlipSpeed = FlipSpeed * 0.3f;
        cSpinControlState::LeastFlipSpeed = FlipSpeed < 1.39626336f ? FlipSpeed : 1.39626336f;
        gpBXAudio->func_002004E8(this);
    } else if (FlipSpeed < 0.0f) {
        cSpinControlState::MinFlipSpeed = FlipSpeed;
        cSpinControlState::MaxFlipSpeed = FlipSpeed * 0.3f;
        cSpinControlState::LeastFlipSpeed = -FlipSpeed < 1.39626336f ? -FlipSpeed : 1.39626336f;
        gpBXAudio->func_002004E8(this);
    } else {
        LeastFlipSpeed = 0.0f;
        cSpinControlState::MaxFlipSpeed = 0.0f;
        cSpinControlState::MinFlipSpeed = 0.0f;
    }
    cSpinControlState::SpinState = 0;
    getAirTurn(&static_cast<cSpinControlState*>(this)->LandTurnAxis.Vector.X, &static_cast<cSpinControlState*>(this)->LandTurnAngle);
}
#endif

INCLUDE_ASM("ai/control/spincontrol", update__12cSpinControlRC11tControlCmd);
#ifdef SKIP_ASM
// 99.4%: differing rows checked against the assembly; float registers in floatToInt and in the decay of the four
// ends, whose last two stores are swapped (4 bytes long).
// Spins and flips the rider by the sticks, and brings him round to land when they are let go.
void cSpinControl::update(const tControlCmd& cmd)
{
    float time = TimeWarp * (1.0f / 60.0f);
    if (0.0f < AirPredictor.getUnknown08() && cSpinControlState::LandTurnAngle != 0.0f) {
        float sine;
        float cosine;
        fSinCos(cSpinControlState::LandTurnAngle *
                          (time / (AirPredictor.getUnknown08() + AirPredictor.getUnknown4C())) * 0.5f,
                      &sine, &cosine);
        tquat turn(cosine, sine * LandTurnAxis.Vector.X, sine * LandTurnAxis.Vector.Y, sine * LandTurnAxis.Vector.Z);
        Rotation *= turn;
        updateOrientationImplicit();
    }
    SpinAngle += SpinSpeed * time;
    FlipAngle += FlipSpeed * time;
    if (reinterpret_cast<tRiderEntryView*>(Entry)->Unknown28) {
        getScoring()->evSpin(EA::Math::floatToInt(-SpinAngle * 57.2957764f));
    } else {
        getScoring()->evSpin(EA::Math::floatToInt(SpinAngle * 57.2957764f));
    }
    getScoring()->evFlip(EA::Math::floatToInt(FlipAngle * 57.2957764f));

    const tSpinCmdView& stick = reinterpret_cast<const tSpinCmdView&>(cmd);
    float spin = stick.getSpin();
    float flip = stick.getFlip();
    if (IsLateSpin && !stick.Unknown10) {
        spin = stick.SpinButtons;
        flip = stick.FlipButtons;
    }
    if ((spin == 0.0f && flip == 0.0f) || cSpinControlState::SpinState == 2) {
        if (cSpinControlState::SpinState != 2) {
            cUnknown151980* clip = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
            clip->Unknown10Rate = Entry->Stats[12] * 0.674178123f * (1.0f / 255.0f) + 0.544913888f;
            func_00150A10(clip);
            reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown10Rate = 1.0f;
            cSpinControlState::SpinState = 2;
            if (cSpinControlState::MaxSpinSpeed < 0.0f) {
                cSpinControlState::MaxSpinSpeed = 0.0f;
            } else {
                cSpinControlState::MinSpinSpeed = 0.0f;
            }
            cSpinControlState::LeastSpinSpeed = 0.0f;
            if (cSpinControlState::MaxFlipSpeed < cSpinControlState::LeastSpinSpeed) {
                cSpinControlState::MaxFlipSpeed = cSpinControlState::LeastSpinSpeed;
            } else {
                cSpinControlState::MinFlipSpeed = cSpinControlState::LeastSpinSpeed;
            }
            LeastFlipSpeed = 0.0f;
            int animation = reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08;
            if (animation == 0x6B || animation == 0x6C) {
                cSpinControlState::OutOfSpinPercent = 0.0f;
                cSpinControlState::OutOfSpinAngle = 3.1415927f;
                if (IsRidingFakie) {
                    cSpinControlState::OutOfSpinAngle = -cSpinControlState::OutOfSpinAngle;
                }
                if (animation == 0x6C) {
                    cSpinControlState::OutOfSpinAngle = -cSpinControlState::OutOfSpinAngle;
                }
            } else {
                cSpinControlState::OutOfSpinAngle = 0.0f;
            }
        } else {
            cUnknown151980* player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
            int animation = player->Unknown08;
            if (animation == 0x6B || animation == 0x6C) {
                float frame = player->getClipProgress();
                float turned = (frame - cSpinControlState::OutOfSpinPercent) * 3.1415927f;
                cSpinControlState::OutOfSpinPercent = frame;
                if (IsRidingFakie) {
                    turned = -turned;
                }
                if (animation == 0x6C) {
                    turned = -turned;
                }
                SpinAngle += turned;
                cSpinControlState::OutOfSpinAngle -= turned;
            }
        }
        float spinLeft = minradian(SpinAngle + cSpinControlState::OutOfSpinAngle);
        if (EA::Math::fAbs(spinLeft) < 0.698131681f) {
            spinLeft = -spinLeft;
        } else if (2.44346094f < EA::Math::fAbs(spinLeft)) {
            spinLeft = -minradian(spinLeft - 3.1415927f);
        } else if (0.0f < cSpinControlState::MaxSpinSpeed) {
            if (spinLeft < 0.0f) {
                spinLeft += 3.1415927f;
            }
        } else {
            if (0.0f < spinLeft) {
                spinLeft -= 3.1415927f;
            }
        }
        float flipLeft = minradian(FlipAngle);
        if (EA::Math::fAbs(flipLeft) < 0.698131681f) {
            flipLeft = -flipLeft;
        } else if (0.0f < cSpinControlState::MaxFlipSpeed) {
            if (flipLeft < 0.0f) {
                flipLeft += 6.2831855f;
            }
        } else {
            if (0.0f < flipLeft) {
                flipLeft -= 6.2831855f;
            }
        }
        float speed = (Entry->Stats[kAbility_Spin] * 0.674178123f * (1.0f / 255.0f) + 0.544913888f) * 150.536652f;
        SpinSpeed = speed * spinLeft * time;
        FlipSpeed = speed * flipLeft * time;
    } else {
        spin *= EA::Math::fAbs(cSpinControlState::MinSpinSpeed + cSpinControlState::MaxSpinSpeed);
        flip *= -EA::Math::fAbs(cSpinControlState::MinFlipSpeed + cSpinControlState::MaxFlipSpeed);
        SpinSpeed = rateslide(SpinSpeed, spin, time * 75.0f);
        FlipSpeed = rateslide(FlipSpeed, flip, time * 75.0f);
    }

    float decay = Entry->Stats[kAbility_Spin] * 0.00201433897f * (1.0f / 255.0f) + 0.99301171f;
    cSpinControlState::MinSpinSpeed *= decay;
    cSpinControlState::MaxSpinSpeed *= decay;
    cSpinControlState::MinFlipSpeed *= decay;
    cSpinControlState::MaxFlipSpeed *= decay;
    keepTurning(cSpinControlState::MinSpinSpeed, cSpinControlState::MaxSpinSpeed, cSpinControlState::LeastSpinSpeed);
    keepTurning(cSpinControlState::MinFlipSpeed, cSpinControlState::MaxFlipSpeed, LeastFlipSpeed);
    SpinSpeed = bracket(cSpinControlState::MinSpinSpeed, SpinSpeed, cSpinControlState::MaxSpinSpeed);
    FlipSpeed = bracket(cSpinControlState::MinFlipSpeed, FlipSpeed, cSpinControlState::MaxFlipSpeed);

    switch (cSpinControlState::SpinState) {
    case 0:
        if (isClipType(reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08, 0xD)) {
            cSpinControlState::SpinState = 1;
        }
        break;
    case 2:
        if (EA::Math::fAbs(SpinSpeed) < 0.7f && EA::Math::fAbs(FlipSpeed) < 0.7f) {
            cUnknown151980* player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
            if (player->Unknown08 == 0x6B || player->Unknown08 == 0x6C) {
                if (!player->isClipFinished()) {
                    break;
                }
            }
            if (isClipType(reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08, 0xC) ||
                isClipType(reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08, 0xD)) {
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x52, 0, 5);
            }
            getScoring()->func_001377B8();
            AirCycle.clear();
            setControlState(0x13);
        }
        // fall through
    case 1:
        if (updateTweak(stick.getUnknown9(), stick.Unknown0)) {
            AirCycle.clear();
        }
        break;
    }
    if (stick.Reset) {
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("ai/control/spincontrol", loseFocus__12cSpinControli);
#ifdef SKIP_ASM
// 98.3%: differing rows checked against the assembly; the two quaternion temporaries are placed and copied in
// another order (ours uses 0x30 more bytes of stack).
// Takes the spin and the flip into the rider's rotation, and moves him so that he turns about his middle.
void cSpinControl::loseFocus(int next)
{
    if (SpinAngle == 0.0f && FlipAngle == 0.0f) {
        return;
    }
    float sine;
    float cosine;
    fSinCos(SpinAngle * -0.5f, &sine, &cosine);
    tquat rotation(cosine, 0.0f, 0.0f, sine);
    fSinCos(FlipAngle * -0.5f, &sine, &cosine);
    tquat flip(cosine, sine, 0.0f, 0.0f);
    tquat combined = multiplyQuats(rotation, flip);
    rotation = combined;
    Rotation = multiplyQuats(Rotation, rotation);
    ASSERT(this);
    updateOrientationImplicit();
    const tRiderRootView* root = reinterpret_cast<const tRiderRootView*>(static_cast<cBoarder*>(this));
    t3Vector middle = root->Unknown473C * root->Unknown472C;
    t4Vector pivot(0.0f, 0.0f, middle.Vector.Z, 0.0f);
    Position += Rotation.xform(unrotate(rotation, pivot) - pivot);
    SpinAngle = 0.0f;
    FlipAngle = 0.0f;
}
#endif

INCLUDE_ASM("ai/control/spincontrol", writeToReplayFrame__12cSpinControlP14cBxReplayFrame);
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
    Unknown238.RateSlide(1.0f, (Unknown464->Unknown0E[kAbility_GateStart] * 0.71808594f * (1.0f / 255.0f) + 0.4875571f) * 4.437673f * 0.2146618f);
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
        if (rider->getUnknown46C0().func_0015FDE0(2, 0) <= rider->Unknown238.X) {
            cBoarder* mover = this;
            mover->Unknown150 = mover->Unknown180 *
                ((mover->Unknown464->Unknown0E[kAbility_GateStart] * 0.71808594f * (1.0f / 255.0f) + 0.4875571f) * mover->Unknown1C8);
            func_0011F610(MS_Ground);
        }
        rider = this;
    }
    if (rider->Unknown238.X == 1.0f) {
        if (rider->Unknown424 != MS_Ground) {
            rider->setMotionState(MS_Ground);
            rider = this;
        }
        rider->getUnknown46C0().func_001514E0(0x1FD, 0, 5);
        func_0011F608(7);
    }
    Unknown1C0 = func_0011E9D8();
}
#endif
#endif

INCLUDE_ASM("ai/control/spincontrol", readFromReplayFrame__12cSpinControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSpinControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cSpinControlState*>(this)), sizeof(cSpinControlState));
    ASSERT(cSpinControlState::StateSize == sizeof(cSpinControlState));
}
#endif

INCLUDE_ASM("ai/control/spincontrol", gainFocus__18cUnknown7E0Controli);
#ifdef SKIP_ASM
void cUnknown7E0Control::gainFocus(int previous)
{
    tUnknown7E0ControlState::Unknown08 = 0.0f;
    tUnknown7E0ControlState::Unknown10 = 1;
    tUnknown7E0ControlState::Unknown0C = 0.0f;
    tUnknown7E0ControlState::Unknown14 = 0.0f;
    tUnknown7E0ControlState::Unknown18 = tUnknown7E0ControlState::Unknown08 < Velocity * Forward || Up.Vector.Z < tUnknown7E0ControlState::Unknown08;
    BoostPulse.clear();
    BoostPulseHold.clear();
    getAirTurn(&this->tUnknown7E0ControlState::Unknown20, &this->tUnknown7E0ControlState::Unknown1C);
}
#endif

INCLUDE_ASM("ai/control/spincontrol", update__18cUnknown7E0ControlRC11tControlCmd);
#ifdef SKIP_ASM
// 95.5%: checked against the assembly; the behaviour is the same; the heading offset is picked in another order,
// the stick values are read with other registers and branches, and the float registers differ from there on (20
// bytes long).
// Holds the rider's pose while the sticks move him, starts a flip or a spin from it and turns him back.
void cUnknown7E0Control::update(const tControlCmd& cmd)
{
    const tSpinCmdView& stick = reinterpret_cast<const tSpinCmdView&>(cmd);
    int animation = reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08;
    if (animation != 0x52 && animation != 0x45) {
        AirCycle.clear();
        if (animation == 0x54) {
            if (stick.Reset) {
                resetToPath(101.46069f);
            }
            return;
        }
        if (animation == 0x51) {
            func_00111E20();
        }
    } else if (Velocity * Forward < 0.0f && !tUnknown7E0ControlState::Unknown14 && BoardKind != 2) {
        tUnknown7E0ControlState::Unknown18 ^= 1;
        IsRidingFakie ^= 1;
        rotateOrientation(Up, 3.1415927f);
        cUnknown151980* player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
        player->setHeadingOffset(IsRidingFakie ? 3.1415927f : 0.0f);
        player->Unknown0C = IsRidingFakie != 0;
        playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x54, 0, 5);
    } else {
        func_00111E20();
        if (0.0f < Velocity.Vector.Z) {
            AirCycle.RateSlide(0.0f, 2.16666675f);
        } else {
            float left = AirPredictor.getUnknown08() - 0.25f;
            if (0.0f < left) {
                AirCycle.RateSlide(1.0f - left / (left + EA::Math::fAbs(AirPredictor.getUnknown50())), 3.33333325f);
            } else {
                AirCycle.RateSlide(1.0f, 3.33333325f);
            }
        }
    }

    bool moving = cmd.NaturalAirCmd.getUnknown14() != 0.0f || cmd.NaturalAirCmd.getUnknown20() != 0.0f;
    bool free = !updateTweak(stick.getUnknown9(), stick.Unknown0);
    if (free) {
        playPunchAnim(stick.getUnknown11(), (*reinterpret_cast<const int*>(&cmd) >> 12) & 1);
        if (tUnknown7E0ControlState::Unknown10) {
            if (moving) {
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x51, 0, 5);
                tUnknown7E0ControlState::Unknown10 = 0;
            } else {
                free = false;
            }
        } else if (!tUnknown7E0ControlState::Unknown14) {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x51, 0, 5);
        }
        float x;
        float y;
        if (stick.Unknown10) {
            x = cmd.NaturalAirCmd.getUnknown14();
            y = -cmd.NaturalAirCmd.getUnknown20();
        } else if (static_cast<float>(cmd.NaturalAirCmd.Unknown26) != 0.0f ||
                   static_cast<float>(cmd.NaturalAirCmd.Unknown28) != 0.0f) {
            x = cmd.NaturalAirCmd.Unknown26;
            y = -static_cast<float>(cmd.NaturalAirCmd.Unknown28);
        } else {
            x = 0.0f;
            y = 0.0f;
        }
        if (x != 0.0f || y != 0.0f) {
            float angle = arcTangent(EA::Math::fAbs(y), EA::Math::fAbs(x));
            if (1.39622557f < angle) {
                x = 0.0f;
            } else if (angle < 0.174570724f) {
                y = 0.0f;
            }
            if (IsRidingFakie) {
                y = -y;
            }
            float scale = Entry->Stats[12] * 0.674178123f * (1.0f / 255.0f) + 0.544913888f;
            float flip = scale * y * 5.25308037f;
            float spin = scale * x * 5.25308037f;
            if (IsRidingFakie) {
                flip = -flip;
            }
            Handler->SpinSpeed = spin;
            Handler->FlipSpeed = flip;
            Handler->cSpinControl::IsLateSpin = 1;

            if (IsRidingFakie) {
                angle = arcTangent(-y, -x);
            } else {
                angle = arcTangent(y, x);
            }
            if (2.3561945f < angle || angle < -2.3561945f) {
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x5C, 0, 5);
            } else if (1.57079637f < angle && angle < 3.1415927f) {
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x58, 0, 5);
            } else if (0.785398185f < angle && angle < 2.3561945f) {
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x56, 0, 5);
            } else if (0.0f < angle && angle < 1.57079637f) {
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x57, 0, 5);
            } else if (-0.785398185f < angle && angle < 0.785398185f) {
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x5B, 0, 5);
            } else if (-1.57079637f < angle && angle < 0.0f) {
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x59, 0, 5);
            } else if (-2.3561945f < angle && angle < -0.785398185f) {
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x55, 0, 5);
            } else if (-3.1415927f < angle && angle < -1.57079637f) {
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x5A, 0, 5);
            }
            flagEventBoostPowerUp(getScoring()->evLateSpin(IsRidingFakie));
            setControlState(0x10);
            return;
        }
    } else if (tUnknown7E0ControlState::Unknown1C != 0.0f) {
        float limit = 0.0261799414f;
        float step = bracket(-limit, tUnknown7E0ControlState::Unknown1C, limit);
        float sine;
        float cosine;
        fSinCos(step * 0.5f, &sine, &cosine);
        tquat turn(cosine, sine * tUnknown7E0ControlState::Unknown20, sine * tUnknown7E0ControlState::Unknown24,
                   sine * tUnknown7E0ControlState::Unknown28);
        Rotation *= turn;
        updateOrientationImplicit();
        tUnknown7E0ControlState::Unknown1C -= step;
        AirCycle.clear();
    }
    tUnknown7E0ControlState::Unknown14 = free;
    if (!moving && AirPredictor.getUnknown08() < 0.25f) {
        free = false;
    }
    turnBoardBySticks(this, cmd, free);
    if (stick.Reset) {
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("ai/control/spincontrol", turnBoardBySticks);
#ifdef SKIP_ASM
// Turns the board by the two sticks while they are held, and lets it swing back when they aren't.
extern "C" void turnBoardBySticks(cUnknown7E0Control* control, const tControlCmd& cmd, int active)
{
    float rate = (control->Entry->Stats[2] * 0.654503107f * (1.0f / 255.0f) + 0.54741764f) * 1.50271153f;
    float first = control->BoostPulse.X;
    float second = control->BoostPulseHold.X;
    control->BoostPulse.update();
    control->BoostPulseHold.update();
    if (active) {
        float b = cmd.NaturalAirCmd.getUnknown20();
        float a = cmd.NaturalAirCmd.getUnknown14();
        if (control->tUnknown7E0ControlState::Unknown18) {
            b = -b;
        }
        control->func_0013CA88(b, rate, control->tUnknown7E0ControlState::Unknown0C, control->BoostPulseHold);
        control->func_0013CA88(a, rate, control->tUnknown7E0ControlState::Unknown08, control->BoostPulse);
        if (second != control->BoostPulseHold.X) {
            control->rotateOrientation(control->Side, (second - control->BoostPulseHold.X) * 1.74532926f);
        }
        if (first != control->BoostPulse.X) {
            control->rotateOrientation(control->Up, (first - control->BoostPulse.X) * 1.74532926f);
            control->rotateOrientation(control->Forward, (first - control->BoostPulse.X) * -0.34906584f);
        }
    } else {
        control->BoostPulse.RateSlide(0.0f, rate);
        control->BoostPulseHold.RateSlide(0.0f, rate);
    }
}
#endif

INCLUDE_ASM("ai/control/spincontrol", func_0013CA88__18cUnknown7E0ControlffRfR13tBoarderValue);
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

INCLUDE_ASM("ai/control/spincontrol", writeToReplayFrame__18cUnknown7E0ControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cUnknown7E0Control::writeToReplayFrame(cBxReplayFrame* frame)
{
    tUnknown7E0ControlState& state = *this;
    state.StateMarker = 0xDEADBF1F;
    state.StateSize = sizeof(tUnknown7E0ControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(tUnknown7E0ControlState));
}
#endif

INCLUDE_ASM("ai/control/spincontrol", readFromReplayFrame__18cUnknown7E0ControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cUnknown7E0Control::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<tUnknown7E0ControlState*>(this)), sizeof(tUnknown7E0ControlState));
    ASSERT(tUnknown7E0ControlState::StateSize == sizeof(tUnknown7E0ControlState));
}
#endif

INCLUDE_ASM("ai/control/spincontrol", _GLOBAL_$I$update__18cNaturalAirControlRC11tControlCmd);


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
        getUnknown46C0().func_001514E0(0x1FE, 0, 5);
        func_0011F610(MS_WipeoutRecover);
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
    int id = getUnknown46C0().func_001512F0(0);
    if (id == 0x1FF || id == 0x221 || getUnknown46C0().func_0015FF40(0)) {
        if (id != 0x221) {
            getUnknown46C0().func_001514E0(0x221, 0, 5);
        }
        func_0011F608(3);
        func_0011F610(MS_Ground);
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

INCLUDE_ASM("ai/control/spincontrol", func_0013CBD8);
#ifdef SKIP_ASM
// The quaternion product, out of line (a header inline's copy).
extern "C" tquat func_0013CBD8(const tquat& a, const tquat& b)
{
    return multiply(a, b);
}
#endif
