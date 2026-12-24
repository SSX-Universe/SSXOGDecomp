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
#endif

INCLUDE_ASM("_Unknown/tu_0011EF20", calcTilt__9cComputerRC6t4vect);
#ifdef SKIP_ASM
// The turn towards a target, measured flat on the rider's plane.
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

INCLUDE_ASM("_Unknown/tu_0011EF20", func_0011F270);

INCLUDE_ASM("_Unknown/tu_0011EF20", func_0011F4A8);

INCLUDE_ASM("_Unknown/tu_0011EF20", func_0011F620);

INCLUDE_ASM("_Unknown/tu_0011EF20", func_0011F940);

INCLUDE_ASM("_Unknown/tu_0011EF20", func_0011FC60);
