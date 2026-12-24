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
#include "ui/overlaycolours.h"

class cUnknown148998 {
public:
    void func_00148760(float value);
};
#endif

INCLUDE_ASM("_Unknown/tu_00111F98", func_00111F98__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00111F98()
{
    func_0010B340(1);
    if (Unknown428 == 0xA) {
        func_00112008(0.0f);
        func_00111500();
    } else {
        Unknown1C8 = Unknown208.X;
        func_00112008(0.0f);
        func_0010B330(0xD);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00111F98", func_00112008__8cBoarderf);

INCLUDE_ASM("_Unknown/tu_00111F98", func_00112510__FRC8t4VectorT0);
#ifdef SKIP_ASM
// v turned at right angles to the up axis, or the fallback when v points along it.
t4Vector func_00112510(const t4Vector& v, const t4Vector& fallback)
{
    t4Vector axis = v % t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
    float length = ~axis;
    if (length > 0.0001f) {
        axis /= length;
        return v % axis;
    }
    return fallback;
}
#endif

INCLUDE_ASM("_Unknown/tu_00111F98", func_001125E8__8cBoarder);

INCLUDE_ASM("_Unknown/tu_00111F98", func_00112980__8cBoarder);
#ifdef SKIP_ASM
// 44.9%: retail builds the constants again for the axis instead of keeping them over the call.
void cBoarder::func_00112980()
{
    Unknown170.func_0010E158(1.0f, 0.0f, 0.0f, 0.0f);
    func_001129E8(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), -1.5707964f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00111F98", func_001129E8__8cBoarderRC8t4Vectorf);

INCLUDE_ASM("_Unknown/tu_00111F98", func_00112BD8);

INCLUDE_ASM("_Unknown/tu_00111F98", func_00113040);

INCLUDE_ASM("_Unknown/tu_00111F98", func_00113180);

INCLUDE_ASM("_Unknown/tu_00111F98", func_00114270);

INCLUDE_ASM("_Unknown/tu_00111F98", func_001148C8__8cBoarderfR8t4VectorT2);

INCLUDE_ASM("_Unknown/tu_00111F98", func_00114F78);

INCLUDE_ASM("_Unknown/tu_00111F98", func_00115308__8cBoarder);
#ifdef SKIP_ASM
// 88.8%: retail keeps the last call as a jal (no sibling call) and loads the player later.
void cBoarder::func_00115308()
{
    if (Unknown1DC) {
        cUnknown151980* player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
        player->setHeadingOffset(Unknown1B4 ? 3.1415927f : 0.0f);
        if (static_cast<unsigned int>(player->Unknown08 - 0xAA) < 2) {
            player->func_001110B8(-3.1415927f);
            func_001129E8(Unknown1A0, 3.1415927f);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00111F98", _GLOBAL_$I$func_00111F98__8cBoarder);

INCLUDE_ASM("_Unknown/tu_00111F98", func_00115420__14cUnknown151980f);
#ifdef SKIP_ASM
void cUnknown151980::func_00115420(float value)
{
    reinterpret_cast<cUnknown148998*>(Unknown20)->func_00148760(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00111F98", func_00115428__5tquatffff);
#ifdef SKIP_ASM
tquat& tquat::func_00115428(float w, float x, float y, float z)
{
    W = w;
    X = x;
    Y = y;
    Z = z;
    return *this;
}
#endif
