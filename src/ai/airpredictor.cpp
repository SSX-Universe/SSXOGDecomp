#include "common.h"
#include "ai/ai.h"
#include "bx/bxobjnode.h"
#include "bxassert.h"
#include "_Unknown/tu_00257DC0.h"
#include "intersect/worldline.h"
#include "world/coursedata.h"
#include "ai/riderscore.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

// Descriptive name: the rider of the prediction with this game's layout.
#define rider() (reinterpret_cast<cBoarder*>(Rider))

INCLUDE_ASM("ai/airpredictor", __13cAirPredictor);
#ifdef SKIP_ASM
// Without a rider yet.
cAirPredictor::cAirPredictor()
{
    Rider = 0;
    reset();
}
#endif

INCLUDE_ASM("ai/airpredictor", reset__13cAirPredictor);
#ifdef SKIP_ASM
// Clears the prediction (SSX 3's cAirPredictor::reset).
void cAirPredictor::reset()
{
    AirTimeLeft = 0.0f;
    CurAirTime = 0.0f;
    TotalAirTime = 0.0f;
    ApexTimeLeft = 0.0f;
    ApexTime = 0.0f;
    GuessLandNormal = t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
    GuessLandVelocity = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("ai/airpredictor", startLaunchIntoAir__13cAirPredictor);
#ifdef SKIP_ASM
// Predicts the flight of a rider who leaves the ground: the time of its highest point, then where, when and how fast he
// lands, from line tests along steps that grow (compare SSX 3's cAirPredictor::startLaunchIntoAir and simStep).
void cAirPredictor::startLaunchIntoAir()
{
    t4Vector position;
    t4Vector velocity;
    reset();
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
            rider()->predictFlight(time, position, velocity);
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
        ApexTime = time;
    }

    float step = 8.0f / 60.0f;
    position = rider()->Position;
    velocity = rider()->Velocity;
    AirTimeLeft = step;
    rider()->predictFlight(step, position, velocity);
    t4Vector lastPosition = position;
    t4Vector lastVelocity = velocity;
    float scale = 1.0f;
    for (int i = 0; i < 25; i++) {
        step = scale * (1.0f / 60.0f);
        AirTimeLeft += step;
        rider()->predictFlight(step, position, velocity);
        t4Vector start = lastPosition;
        t4Vector end = position;
        t4Vector extension = end - start;
        extension *= 0.02f;
        start -= extension;
        end += extension;
        tIntersectInfo info;
        cWorldLine line(start, end, 0.0f, kIntPrecision_Low);
        float depth = terrainIntersect(&gCourseData, &line, &info, 0);
        if (depth >= 0.0f) {
            AirTimeLeft -= step * (1.0f - depth);
            GuessLandPosition = info.Ipos;
            GuessLandVelocity = lastVelocity * depth + velocity * (1.0f - depth);
            GuessLandNormal = info.Inorm;
            GuessLandSurface = info.Stype;
            TotalAirTime = AirTimeLeft;
            ApexTimeLeft = ApexTime;
            ASSERT(GuessLandVelocity.w() == 0.0f);
            return;
        }
        lastPosition = position;
        lastVelocity = velocity;
        scale *= 1.25f;
    }
    AirTimeLeft = 0.0f;
    GuessLandPosition = rider()->Position;
    GuessLandVelocity = rider()->Velocity;
    GuessLandNormal = rider()->GroundNormal;
    GuessLandSurface = -1;
    ApexTimeLeft = 0.0f;
    TotalAirTime = 0.0f;
    ASSERT(GuessLandVelocity.w() == 0.0f);
}
#endif

INCLUDE_ASM("ai/airpredictor", updateTimes__13cAirPredictor);
#ifdef SKIP_ASM
// Moves the prediction's times on by a frame.
void cAirPredictor::updateTimes()
{
    CurAirTime += 1.0f / 60.0f;
    AirTimeLeft = TotalAirTime - CurAirTime;
    ApexTimeLeft = ApexTime - CurAirTime;
}
#endif

INCLUDE_ASM("ai/airpredictor", land__13cAirPredictor);
#ifdef SKIP_ASM
void cAirPredictor::land()
{
    TotalAirTime = 0.0f;
}
#endif

INCLUDE_ASM("ai/airpredictor", writeToReplayFrame__13cAirPredictorP14cBxReplayFrame);
#ifdef SKIP_ASM
// Writes its state to a frame of the replay.
void cAirPredictor::writeToReplayFrame(cBxReplayFrame* frame)
{
    StateSize = 0x60;
    StateMarker = 0xDEADBEF9;
    frame->write(reinterpret_cast<const char*>(this), 0x60);
}
#endif

INCLUDE_ASM("ai/airpredictor", readFromReplayFrame__13cAirPredictorP14cBxReplayFrame);
#ifdef SKIP_ASM
// Reads its state back from a frame of the replay.
void cAirPredictor::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(this), 0x60);
    ASSERT(StateSize == 0x60);
}
#endif

INCLUDE_ASM("ai/airpredictor", _GLOBAL_$I$__13cAirPredictor);
