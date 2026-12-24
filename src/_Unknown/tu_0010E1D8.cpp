#include "common.h"
#include "ai/ai.h"
#include "bx/bxobjnode.h"
#include "bxassert.h"
#include "_Unknown/tu_00257DC0.h"
#include "intersect/worldline.h"
#include "_Unknown/tu_00221A08.h"
#include "ai/riderscore.h"
#include "ai/riderview.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

// Descriptive name: the rider of the prediction with this game's layout.
#define rider() (reinterpret_cast<tRiderView*>(Unknown60))

INCLUDE_ASM("_Unknown/tu_0010E1D8", __13cAirPredictor);
#ifdef SKIP_ASM
cAirPredictor::cAirPredictor()
{
    Unknown60 = 0;
    func_0010E208();
}
#endif

INCLUDE_ASM("_Unknown/tu_0010E1D8", func_0010E208__13cAirPredictor);
#ifdef SKIP_ASM
// Clears the prediction (SSX 3's cAirPredictor::reset).
void cAirPredictor::func_0010E208()
{
    Unknown08 = 0.0f;
    Unknown4C = 0.0f;
    Unknown44 = 0.0f;
    Unknown50 = 0.0f;
    Unknown48 = 0.0f;
    Unknown30 = t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
    Unknown20 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0010E1D8", func_0010E260__13cAirPredictor);
#ifdef SKIP_ASM
// Predicts the flight of a rider who leaves the ground: the time of its highest point, then where, when and how fast he
// lands, from line tests along steps that grow (compare SSX 3's cAirPredictor::startLaunchIntoAir and simStep).
void cAirPredictor::func_0010E260()
{
    t4Vector position;
    t4Vector velocity;
    func_0010E208();
    float time = 0.0f;
    if (rider()->Velocity.Vector.Z > 0.0f) {
        float low = 0.0f;
        float high = 4.0f;
        int i = 0;
        time = 2.0f;
        float range;
        do {
            position = rider()->Position;
            velocity = rider()->Velocity;
            rider()->func_001148C8(time, position, velocity);
            if (velocity.Vector.Z >= 0.0f) {
                low = time;
            } else {
                high = time;
            }
            i++;
            if (i >= 10) {
                break;
            }
            range = high - low;
            time = (high + low) * 0.5f;
        } while (!(range < 0.01f));
        Unknown48 = time;
    }

    float step = 8.0f / 60.0f;
    position = rider()->Position;
    velocity = rider()->Velocity;
    Unknown08 = step;
    rider()->func_001148C8(step, position, velocity);
    t4Vector lastPosition = position;
    t4Vector lastVelocity = velocity;
    float scale = 1.0f;
    for (int i = 0; i < 25; i++) {
        step = scale * (1.0f / 60.0f);
        Unknown08 += step;
        rider()->func_001148C8(step, position, velocity);
        t4Vector start = lastPosition;
        t4Vector end = position;
        t4Vector extension = end - start;
        extension *= 0.02f;
        start -= extension;
        end += extension;
        tIntersectInfo info;
        cWorldLine line(start, end, 0.0f, kIntPrecision_Low);
        float depth = func_0021E000(&D_00299CC8, &line, &info, 0);
        if (depth >= 0.0f) {
            Unknown08 -= step * (1.0f - depth);
            Unknown10 = info.Ipos;
            Unknown20 = lastVelocity * depth + velocity * (1.0f - depth);
            Unknown30 = info.Inorm;
            Unknown40 = info.Stype;
            Unknown44 = Unknown08;
            Unknown50 = Unknown48;
            ASSERT(Unknown20.w() == 0.0f);
            return;
        }
        lastPosition = position;
        lastVelocity = velocity;
        scale *= 1.25f;
    }
    Unknown08 = 0.0f;
    Unknown10 = rider()->Position;
    Unknown20 = rider()->Velocity;
    Unknown30 = rider()->Normal;
    Unknown40 = -1;
    Unknown50 = 0.0f;
    Unknown44 = 0.0f;
    ASSERT(Unknown20.w() == 0.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0010E1D8", func_0010E5E8__13cAirPredictor);
#ifdef SKIP_ASM
// Moves the prediction's times on by a frame.
void cAirPredictor::func_0010E5E8()
{
    Unknown4C += 1.0f / 60.0f;
    Unknown08 = Unknown44 - Unknown4C;
    Unknown50 = Unknown48 - Unknown4C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0010E1D8", func_0010E618__13cAirPredictor);
#ifdef SKIP_ASM
void cAirPredictor::func_0010E618()
{
    Unknown44 = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0010E1D8", func_0010E620__13cAirPredictorP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAirPredictor::func_0010E620(cBxReplayFrame* frame)
{
    StateSize = 0x60;
    StateMarker = 0xDEADBEF9;
    frame->write(reinterpret_cast<const char*>(this), 0x60);
}
#endif

INCLUDE_ASM("_Unknown/tu_0010E1D8", func_0010E648__13cAirPredictorP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAirPredictor::func_0010E648(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(this), 0x60);
    ASSERT(StateSize == 0x60);
}
#endif

INCLUDE_ASM("_Unknown/tu_0010E1D8", _GLOBAL_$I$__13cAirPredictor);
