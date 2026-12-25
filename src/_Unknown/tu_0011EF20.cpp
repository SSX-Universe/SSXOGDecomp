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

INCLUDE_ASM("_Unknown/tu_0011EF20", calcTilt__9cComputerRC6t4vect);
#ifdef SKIP_ASM
// 99.7%: one instruction apart.
float cComputer::calcTilt(const t4vect& target)
{
    const t4Vector& v = static_cast<const t4Vector&>(target);
    t4Vector side = !(v - Unknown190 * (v * Unknown190));
    float tilt = side * Unknown180;
    if (Unknown86C != 1.0f) {
        tilt *= Unknown86C / 3.4743004f;
    }
    return tilt;
}
#endif

INCLUDE_ASM("_Unknown/tu_0011EF20", calcTurn__9cComputerRC6t4vect);
#ifdef SKIP_ASM
// 95.8%: retail has the two dot products in other registers and returns the zero through the shared variable.
float cComputer::calcTurn(const t4vect& target)
{
    const t4Vector& v = static_cast<const t4Vector&>(target);
    t4Vector to = !(v - Unknown140);
    to = !(to - Unknown1A0 * (to * Unknown1A0));
    float x = to * Unknown180;
    float y = to * Unknown190;
    float angle = -EA::Math::fATan2(y, x);
    float turn = EA::Math::fAbs(angle) * 6.2897024f;
    if (Unknown86C != 1.0f) {
        turn *= Unknown86C / 1.0123689f;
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

INCLUDE_ASM("_Unknown/tu_0011EF20", followPathCruise__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 93% (24 bytes short): the branch over the two boost tests is laid out differently and registers follow
// Steers along the path at the speed its marker asks for, then picks who to go after.
// behaviour_diff: retail reads the speed again and the charge from the rider's address (ours from the state at
// 0x10, offset 0xC: the same member); same behaviour.
void cComputer::followPathCruise(tComputerInput* input)
{
    input->Sit.Unknown8 = static_cast<int>(calcTurn(Unknown360) * 31.0f);
    int marked;
    if (checkForSpeedZone(&Unknown868, &marked)) {
        float speed = Unknown868;
        if (speed + 138.88889f < Unknown160) {
            if (marked) {
                input->Tuck.Unknown20 = 31;
            }
        } else {
            float limit = speed - 138.88889f;
            if (Unknown86C != 1.0f) {
                limit *= Unknown86C / 1.4103198f;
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
        float weight = Unknown86C;
        float charge = cBoarder::Unknown1C;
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
    if (checkForJumpEvent(&Unknown868, &passed, &left, &right)) {
        Unknown890 = -1;
        setCruiseLogic(0);
    } else {
        int attack;
        if (checkForTargets(&attack)) {
            if (attack) {
                setCruiseLogic(3);
            } else {
                setCruiseLogic(2);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0011EF20", jumpSetupCruise__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// Follows the path at the speed its next marker gives (a descriptive reading).
void cComputer::jumpSetupCruise(tComputerInput* input)
{
    int passed;
    int left;
    int right;
    if (!checkForJumpEvent(&Unknown868, &passed, &left, &right)) {
        setCruiseLogic(1);
        followPathCruise(input);
        return;
    }
    float turn = calcTurn(Unknown360);
    input->Sit.Unknown8 = static_cast<int>(turn * 31.0f);
    if (passed && Unknown348 < 153.10213f && EA::Math::fAbs(turn) < 0.53616524f) {
        setupPrewindState(left, right);
        input->Steer.Unknown1 = 1;
    } else if (Unknown160 < Unknown868 - 138.88889f) {
        setupRecklessCrouch(input);
    } else if (Unknown868 + 138.88889f < Unknown160) {
        input->Tuck.Unknown20 = 31;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0011EF20", attackTargetCruise__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 98% (4 bytes short): the rider is saved to its register a little later in retail's prologue
// Goes after the rider it has picked to attack: beside and just ahead of him.
void cComputer::attackTargetCruise(tComputerInput* input)
{
    int index = Unknown890;
    cBoarder* target = D_002852F8.getGame()->func_00189B78(index);
    float angle = minradian(Slots[Unknown890].Unknown04 - Unknown370);
    float turn;
    if (1.5707964f < EA::Math::fAbs(angle)) {
        turn = calcTurn(Unknown360);
        if (200.0f < Slots[Unknown890].Unknown00 && target->Unknown160 + 277.77777f < Unknown160) {
            input->Tuck.Unknown20 = 31;
        }
    } else {
        t4Vector direction = !target->Unknown150;
        t4Vector point = target->Unknown140 + 300.0f * direction;
        if (EA::Math::fAbs(angle) < 0.87266463f) {
            if (EA::Math::fAbs(angle) < 0.2617994f) {
                setupRecklessCrouch(input);
            } else {
                setupCrouch(input);
            }
        } else if (Unknown160 < target->Unknown160 - 277.77777f) {
            setupCrouch(input);
        } else if (target->Unknown160 + 277.77777f < Unknown160) {
            input->Tuck.Unknown20 = 31;
        }
        turn = calcTurn(point);
    }
    input->Sit.Unknown8 = static_cast<int>(turn * 31.0f);
    int attack = 1;
    int passed;
    int left;
    int right;
    if (checkForJumpEvent(&Unknown868, &passed, &left, &right)) {
        Unknown890 = -1;
        setCruiseLogic(0);
    } else if (!checkForTargets(&attack)) {
        setCruiseLogic(1);
    } else if (attack == 0) {
        setCruiseLogic(2);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0011EF20", avoidTargetCruise__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 97% (12 bytes long): the side picked for the turned point compiles with one more branch
// Keeps clear of the rider it has picked: steers past him, or falls in behind.
void cComputer::avoidTargetCruise(tComputerInput* input)
{
    int index = Unknown890;
    cBoarder* target = D_002852F8.getGame()->func_00189B78(index);
    float angle = minradian(Slots[Unknown890].Unknown04 - Unknown370);
    float turn;
    if (1.5707964f < EA::Math::fAbs(angle)) {
        turn = calcTurn(Unknown360);
        if (Unknown160 < target->Unknown160) {
            setupRecklessCrouch(input);
        } else {
            setupCrouch(input);
        }
    } else {
        float limit = EA::Math::fATan2(150.0f, Slots[Unknown890].Unknown00);
        if (limit < EA::Math::fAbs(angle) || Unknown160 <= target->Unknown160) {
            turn = calcTurn(Unknown360);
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
            float x = Unknown360.Vector.X - Unknown140.Vector.X;
            float y = Unknown360.Vector.Y - Unknown140.Vector.Y;
            t4Vector point;
            point.Vector.X = Unknown140.Vector.X + x * cosine - y * sine;
            point.Vector.Y = Unknown140.Vector.Y + x * sine + y * cosine;
            point.Vector.Z = Unknown360.Vector.Z;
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
    if (checkForJumpEvent(&Unknown868, &passed, &left, &right)) {
        Unknown890 = -1;
        setCruiseLogic(0);
    } else if (!checkForTargets(&attack)) {
        setCruiseLogic(1);
    } else if (attack != 0) {
        setCruiseLogic(3);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0011EF20", _GLOBAL_$I$calcTilt__9cComputerRC6t4vect);
