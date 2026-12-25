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
// 95.8%: retail has the two dot products in other registers and returns the zero through the shared variable.
float cComputer::calcTurn(const t4vect& target)
{
    const t4Vector& v = static_cast<const t4Vector&>(target);
    t4Vector to = !(v - Position);
    to = !(to - Up * (to * Up));
    float x = to * Forward;
    float y = to * Side;
    float angle = -EA::Math::fATan2(y, x);
    float turn = EA::Math::fAbs(angle) * 6.2897024f;
    if (mAccuracy != 1.0f) {
        turn *= mAccuracy / 1.0123689f;
    }
    if (turn < 0.2f) {
        return 0.0f;
    }
    if (0.9705659f < turn) {
        turn = 0.9705659f;
    }
    if (angle < 0.0f) {
        turn = -turn;
    }
    return turn;
}
#endif

INCLUDE_ASM("ai/cmpturn", followPathCruise__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 93% (24 bytes short): the branch over the two boost tests is laid out differently and registers follow
// Steers along the path at the speed its marker asks for, then picks who to go after.
// behaviour_diff: retail reads the speed again and the charge from the rider's address (ours from the state at
// 0x10, offset 0xC: the same member); same behaviour.
void cComputer::followPathCruise(tComputerInput* input)
{
    input->Sit.Unknown8 = static_cast<int>(calcTurn(IntersectPos) * 31.0f);
    int marked;
    if (checkForSpeedZone(&mDesiredSpeed, &marked)) {
        float speed = mDesiredSpeed;
        if (speed + 138.88889f < Unknown160) {
            if (marked) {
                input->Tuck.Unknown20 = kFullStick;
            }
        } else {
            float limit = speed - 138.88889f;
            if (mAccuracy != 1.0f) {
                limit *= mAccuracy / 1.4103198f;
            }
            if (Unknown160 < limit) {
                if (marked) {
                    setupRecklessCrouch(input);
                } else {
                    setupCrouch(input);
                }
            }
        }
    } else {
        float weight = mAccuracy;
        float charge = cBoarder::BoostPowerBar;
        if (weight != 1.0f) {
            if (1.0f <= charge * (weight / 1.4103198f)) {
                input->Tuck.Unknown4 = 1;
            }
        } else if (1.0f <= charge) {
            input->Tuck.Unknown4 = 1;
        }
        setupCrouch(input);
    }
    int passed;
    int left;
    int right;
    if (checkForJumpEvent(&mDesiredSpeed, &passed, &left, &right)) {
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

INCLUDE_ASM("ai/cmpturn", jumpSetupCruise__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// Follows the path at the speed its next marker gives (a descriptive reading).
void cComputer::jumpSetupCruise(tComputerInput* input)
{
    int passed;
    int left;
    int right;
    if (!checkForJumpEvent(&mDesiredSpeed, &passed, &left, &right)) {
        setCruiseLogic(kCruise_FollowPath);
        followPathCruise(input);
        return;
    }
    float turn = calcTurn(IntersectPos);
    input->Sit.Unknown8 = static_cast<int>(turn * 31.0f);
    if (passed && PathDistXY < 153.10213f && EA::Math::fAbs(turn) < 0.53616524f) {
        setupPrewindState(left, right);
        input->Steer.Unknown1 = 1;
    } else if (Unknown160 < mDesiredSpeed - 138.88889f) {
        setupRecklessCrouch(input);
    } else if (mDesiredSpeed + 138.88889f < Unknown160) {
        input->Tuck.Unknown20 = kFullStick;
    }
}
#endif

INCLUDE_ASM("ai/cmpturn", attackTargetCruise__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// Goes after the rider it has picked to attack: beside and just ahead of him.
void cComputer::attackTargetCruise(tComputerInput* input)
{
    int index = mTargetID;
    ASSERT(input);
    cBoarder* target = D_002852F8.getGame()->getRider(index);
    float angle = minradian(Slots[mTargetID].Theta - PathHeading);
    float turn;
    if (1.5707964f < EA::Math::fAbs(angle)) {
        turn = calcTurn(IntersectPos);
        if (200.0f < Slots[mTargetID].XYDist && target->Unknown160 + 277.77777f < Unknown160) {
            input->Tuck.Unknown20 = kFullStick;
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
        } else if (Unknown160 < target->Unknown160 - 277.77777f) {
            setupCrouch(input);
        } else if (target->Unknown160 + 277.77777f < Unknown160) {
            input->Tuck.Unknown20 = kFullStick;
        }
        turn = calcTurn(point);
    }
    input->Sit.Unknown8 = static_cast<int>(turn * 31.0f);
    int attack = 1;
    int passed;
    int left;
    int right;
    if (checkForJumpEvent(&mDesiredSpeed, &passed, &left, &right)) {
        mTargetID = -1;
        setCruiseLogic(kCruise_JumpSetup);
    } else if (!checkForTargets(&attack)) {
        setCruiseLogic(kCruise_FollowPath);
    } else if (attack == 0) {
        setCruiseLogic(kCruise_AvoidTarget);
    }
}
#endif

INCLUDE_ASM("ai/cmpturn", avoidTargetCruise__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 97% (12 bytes long): the side picked for the turned point compiles with one more branch
// Keeps clear of the rider it has picked: steers past him, or falls in behind.
void cComputer::avoidTargetCruise(tComputerInput* input)
{
    int index = mTargetID;
    cBoarder* target = D_002852F8.getGame()->getRider(index);
    float angle = minradian(Slots[mTargetID].Theta - PathHeading);
    float turn;
    if (1.5707964f < EA::Math::fAbs(angle)) {
        turn = calcTurn(IntersectPos);
        if (Unknown160 < target->Unknown160) {
            setupRecklessCrouch(input);
        } else {
            setupCrouch(input);
        }
    } else {
        float limit = EA::Math::fATan2(150.0f, Slots[mTargetID].XYDist);
        if (limit < EA::Math::fAbs(angle) || Unknown160 <= target->Unknown160) {
            turn = calcTurn(IntersectPos);
            setupCrouch(input);
        } else {
            float away;
            if (0.0f < angle) {
                away = angle - limit;
            } else {
                away = limit - angle;
            }
            float sine;
            float cosine;
            fSinCos(away, &sine, &cosine);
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
    input->Sit.Unknown8 = static_cast<int>(turn * 31.0f);
    int attack = 0;
    int passed;
    int left;
    int right;
    if (checkForJumpEvent(&mDesiredSpeed, &passed, &left, &right)) {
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
