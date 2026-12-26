#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/riderplayer.h"
#include "bx/appman.h"
#include "main/game.h"
#include "sound/bxaudio.h"
#include "object/broadphasebox.h"
#include "intersect/worldboarder.h"
#include "ai/computer.h"
#include "bxassert.h"
#include "math/eamath.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("ai/cmpturn", calcTilt__9cComputerRC6t4vect);
#ifdef SKIP_ASM
// How far to tilt to land along a direction. A weak computer rider tilts too little.
float cComputer::calcTilt(const t4vect& target)
{
    const t4Vector& v = static_cast<const t4Vector&>(target);
    t4Vector side = v - Side * (v * Side);
    float tilt = !side * Forward;
    if (mAccuracy != 1.0f) {
        tilt *= mAccuracy / 3.4743004f;
    }
    return tilt;
}
#endif

INCLUDE_ASM("ai/cmpturn", calcTurn__9cComputerRC6t4vect);
#ifdef SKIP_ASM
// The stick that turns him to a place, -0.97 to 0.97 and nothing for little. A weak computer rider turns too little.
float cComputer::calcTurn(const t4vect& target)
{
    const t4Vector& v = static_cast<const t4Vector&>(target);
    t4Vector to = !(v - Position);
    to = !(to - Up * (to * Up));
    float y = to * Side;
    float x = to * Forward;
    float angle = -EA::Math::fATan2(y, x);
    float turn = EA::Math::fAbs(angle) * 6.2897024f;
    if (mAccuracy != 1.0f) {
        turn *= mAccuracy / 1.0123689f;
    }
    if (turn < 0.2f) {
        turn = 0.0f;
    } else {
        if (0.9705659f < turn) {
            turn = 0.9705659f;
        }
        if (angle < 0.0f) {
            turn = -turn;
        }
    }
    return turn;
}
#endif

#ifdef SKIP_ASM
static inline float scaleByAccuracy(float accuracy, float value)
{
    if (accuracy != 1.0f) {
        return accuracy / 1.4103198f * value;
    }
    return value;
}
#endif

INCLUDE_ASM("ai/cmpturn", followPathCruise__9cComputerP11tControlCmd);
#ifdef SKIP_ASM
// Steers along the path at the speed its marker asks for, then picks who to go after.
void cComputer::followPathCruise(tControlCmd* input)
{
    input->CruiseCmd.CruiseTurn = static_cast<int>(calcTurn(IntersectPos) * 31.0f);
    int marked;
    if (checkForSpeedZone(&mDesiredSpeed, &marked)) {
        if (mDesiredSpeed + 138.88889f < Speed) {
            if (marked) {
                input->CruiseCmd.CruiseBrake = kFullStick;
            }
        } else if (Speed < scaleByAccuracy(mAccuracy, mDesiredSpeed - 138.88889f)) {
            if (marked) {
                setupRecklessCrouch(input);
            } else {
                setupCrouch(input);
            }
        }
    } else {
        float level = BoostPowerBar;
        if (mAccuracy != 1.0f ? level * (mAccuracy / 1.4103198f) >= 1.0f : level >= 1.0f) {
            input->CruiseCmd.BoostHeld = 1;
        }
        setupCrouch(input);
    }
    int passed;
    int wantsSpin;
    int wantsFlip;
    if (checkForJumpEvent(&mDesiredSpeed, &passed, &wantsSpin, &wantsFlip)) {
        mTargetID = -1;
        setCruiseLogic(kCruise_JumpSetup);
    } else {
        int attack;
        if (checkForTargets(&attack)) {
            if (attack) {
                setCruiseLogic(kCruise_AttackTarget);
            } else {
                setCruiseLogic(kCruise_AvoidTarget);
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/cmpturn", jumpSetupCruise__9cComputerP11tControlCmd);
#ifdef SKIP_ASM
// Makes for the jump ahead at the speed it asks for, and starts the prewind when he is there and faces along the path.
void cComputer::jumpSetupCruise(tControlCmd* input)
{
    int passed;
    int wantsSpin;
    int wantsFlip;
    if (!checkForJumpEvent(&mDesiredSpeed, &passed, &wantsSpin, &wantsFlip)) {
        setCruiseLogic(kCruise_FollowPath);
        followPathCruise(input);
        return;
    }
    float turn = calcTurn(IntersectPos);
    input->CruiseCmd.CruiseTurn = static_cast<int>(turn * 31.0f);
    if (passed && PathDistXY < 153.10213f && EA::Math::fAbs(turn) < 0.53616524f) {
        setupPrewindState(wantsSpin, wantsFlip);
        input->CruiseCmd.JumpPressed = 1;
    } else if (Speed < mDesiredSpeed - 138.88889f) {
        setupRecklessCrouch(input);
    } else if (mDesiredSpeed + 138.88889f < Speed) {
        input->CruiseCmd.CruiseBrake = kFullStick;
    }
}
#endif

INCLUDE_ASM("ai/cmpturn", attackTargetCruise__9cComputerP11tControlCmd);
#ifdef SKIP_ASM
// Goes after the rider it has picked to attack: beside and just ahead of him.
void cComputer::attackTargetCruise(tControlCmd* input)
{
    int index = mTargetID;
    ASSERT(input);
    cBoarder* target = gApplication.getGame()->getRider(index);
    float angle = minradian(Slots[mTargetID].Theta - PathHeading);
    float turn;
    if (1.5707964f < EA::Math::fAbs(angle)) {
        turn = calcTurn(IntersectPos);
        if (200.0f < Slots[mTargetID].XYDist && target->Speed + 277.77777f < Speed) {
            input->CruiseCmd.CruiseBrake = kFullStick;
        }
    } else {
        t4Vector direction = !target->Velocity;
        t4Vector point = target->Position + 300.0f * direction;
        if (EA::Math::fAbs(angle) < 0.87266463f) {
            if (EA::Math::fAbs(angle) < 0.2617994f) {
                setupRecklessCrouch(input);
            } else {
                setupCrouch(input);
            }
        } else if (Speed < target->Speed - 277.77777f) {
            setupCrouch(input);
        } else if (target->Speed + 277.77777f < Speed) {
            input->CruiseCmd.CruiseBrake = kFullStick;
        }
        turn = calcTurn(point);
    }
    input->CruiseCmd.CruiseTurn = static_cast<int>(turn * 31.0f);
    int attack = 1;
    int passed;
    int wantsSpin;
    int wantsFlip;
    if (checkForJumpEvent(&mDesiredSpeed, &passed, &wantsSpin, &wantsFlip)) {
        mTargetID = -1;
        setCruiseLogic(kCruise_JumpSetup);
    } else if (!checkForTargets(&attack)) {
        setCruiseLogic(kCruise_FollowPath);
    } else if (attack == 0) {
        setCruiseLogic(kCruise_AvoidTarget);
    }
}
#endif

INCLUDE_ASM("ai/cmpturn", avoidTargetCruise__9cComputerP11tControlCmd);
#ifdef SKIP_ASM
// Keeps clear of the rider it has picked: steers past him when he is in the way and slower.
void cComputer::avoidTargetCruise(tControlCmd* input)
{
    int index = mTargetID;
    ASSERT(index >= 0);
    cBoarder* target = gApplication.getGame()->getRider(index);
    float angle = minradian(Slots[mTargetID].Theta - PathHeading);
    float turn;
    if (1.5707964f < EA::Math::fAbs(angle)) {
        turn = calcTurn(IntersectPos);
        if (Speed < target->Speed) {
            setupRecklessCrouch(input);
        } else {
            setupCrouch(input);
        }
    } else {
        float limit = EA::Math::fATan2(150.0f, Slots[mTargetID].XYDist);
        if (limit < EA::Math::fAbs(angle) || Speed <= target->Speed) {
            turn = calcTurn(IntersectPos);
            setupCrouch(input);
        } else {
            limit = angle > 0.0f ? angle - limit : limit - angle;
            float sine;
            float cosine;
            fSinCos(limit, &sine, &cosine);
            float x = IntersectPos.Vector.X - Position.Vector.X;
            float y = IntersectPos.Vector.Y - Position.Vector.Y;
            t4Vector point;
            point.Vector.X = Position.Vector.X + x * cosine - y * sine;
            point.Vector.Y = Position.Vector.Y + x * sine + y * cosine;
            point.Vector.Z = IntersectPos.Vector.Z;
            point.Vector.W = 1.0f;
            turn = calcTurn(point);
            setupRecklessCrouch(input);
        }
    }
    input->CruiseCmd.CruiseTurn = static_cast<int>(turn * 31.0f);
    int attack = 0;
    int passed;
    int wantsSpin;
    int wantsFlip;
    if (checkForJumpEvent(&mDesiredSpeed, &passed, &wantsSpin, &wantsFlip)) {
        mTargetID = -1;
        setCruiseLogic(kCruise_JumpSetup);
    } else if (!checkForTargets(&attack)) {
        setCruiseLogic(kCruise_FollowPath);
    } else if (attack != 0) {
        setCruiseLogic(kCruise_AttackTarget);
    }
}
#endif

INCLUDE_ASM("ai/cmpturn", _GLOBAL_$I$calcTilt__9cComputerRC6t4vect);

#ifdef SKIP_ASM
cComputer::CruiseLogic _9cComputer$mCruiseLogic[] = { &cComputer::jumpSetupCruise, &cComputer::followPathCruise,
                                        &cComputer::avoidTargetCruise, &cComputer::attackTargetCruise };
#endif
