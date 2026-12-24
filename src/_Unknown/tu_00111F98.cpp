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
#include "math/quat.h"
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
#ifdef SKIP_ASM
// Turns the rider's rotation by an angle about a unit axis. The four checks are taken to be a test for a bad number.
void cBoarder::func_001129E8(const t4Vector& axis, float angle)
{
    float sine;
    float cosine;
    func_00218128(angle * 0.5f, &sine, &cosine);
    Unknown170 = multiply(tquat(cosine, sine * axis.Vector.X, sine * axis.Vector.Y, sine * axis.Vector.Z), Unknown170);
    ASSERT(Unknown170.W > -1e30f && Unknown170.W < 1e30f);
    ASSERT(Unknown170.X > -1e30f && Unknown170.X < 1e30f);
    ASSERT(Unknown170.Y > -1e30f && Unknown170.Y < 1e30f);
    ASSERT(Unknown170.Z > -1e30f && Unknown170.Z < 1e30f);
    func_00112BD8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00111F98", func_00112BD8__8cBoarder);

INCLUDE_ASM("_Unknown/tu_00111F98", func_00113040__8cBoarder);
#ifdef SKIP_ASM
// Lets the lean's value follow the turn, and leans the up vector towards the ground's normal (descriptive reading).
void cBoarder::func_00113040()
{
    Unknown1D8 = Unknown214.X * 1.0173614f;
    if (reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08 == 0x50 || Unknown424 == 3 || Unknown428 == 0xB ||
        Unknown428 == 2 || Unknown428 == 0x14 || Unknown428 == 0x15 || Unknown428 == 4 || Unknown428 == 5) {
        Unknown244.RateSlide(0.0f, 66.666664f);
    } else {
        float speed = Unknown160 * 0.6944444f;
        float target = Unknown214.X * -60.0f;
        if (speed < 1.0f) {
            target *= speed;
        }
        Unknown244.RateSlide(target, 66.666664f);
    }
    Unknown2C0 = !(Unknown2C0 + Unknown2A0 * 0.5f);
}
#endif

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
