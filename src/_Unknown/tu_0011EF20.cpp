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

INCLUDE_ASM("_Unknown/tu_0011EF20", func_0011F270__9cComputerP14tComputerInput);

INCLUDE_ASM("_Unknown/tu_0011EF20", func_0011F4A8__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// Follows the path at the speed its next marker gives (a descriptive reading).
void cComputer::func_0011F4A8(tComputerInput* input)
{
    int passed;
    int left;
    int right;
    if (!func_00120CF0(&Unknown868, &passed, &left, &right)) {
        func_00121F50(1);
        func_0011F270(input);
        return;
    }
    float turn = calcTurn(Unknown360);
    input->Sit.Unknown8 = static_cast<int>(turn * 31.0f);
    if (passed && Unknown348 < 153.10213f && EA::Math::fAbs(turn) < 0.53616524f) {
        func_001217D8(left, right);
        input->Steer.Unknown1 = 1;
    } else if (Unknown160 < Unknown868 - 138.88889f) {
        func_00121A60(input);
    } else if (Unknown868 + 138.88889f < Unknown160) {
        input->Tuck.Unknown20 = 31;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0011EF20", func_0011F620);

INCLUDE_ASM("_Unknown/tu_0011EF20", func_0011F940);

INCLUDE_ASM("_Unknown/tu_0011EF20", _GLOBAL_$I$calcTilt__9cComputerRC6t4vect);
