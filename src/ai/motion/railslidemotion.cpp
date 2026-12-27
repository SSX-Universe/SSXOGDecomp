#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "ai/aiworld.h"
#include "math/eamath.h"
#include "math/quat.h"
#include "world/coursedata.h"
#include "ui/overlaycolours.h"
#include "bxassert.h"
#include "ai/riderplayer.h"
#include "ai/riderscore.h"
#include "intersect/intersect.h"
#include "sound/asyncsys.h"
#include "intersect/pointqueries.h"

#ifdef SKIP_ASM

#endif

#endif

INCLUDE_ASM("ai/motion/railslidemotion", gainFocus__16cRailSlideMotioni);
#ifdef SKIP_ASM
// How far he may lean before he falls: more when he slides across the rail.
void cRailSlideMotion::gainFocus(int previous)
{
    bool isShort = RailslideMode != kRSM_FS && RailslideMode != kRSM_BS;
    if (isShort) {
        cRailSlideMotionState::RailLeanAngle = 40.0f;
    } else {
        cRailSlideMotionState::RailLeanAngle = 103.0f;
    }
    RailTime = 0.0f;
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", resolve__16cRailSlideMotion);
#ifdef SKIP_ASM
// 99.2% (4 bytes short): only float registers differ (the reach and grip values, one product, the sine's argument).
// Descriptive name: makes it no rotation. An inline of the original, inferred: retail makes the zeros and the address again
// after the call, as after an inline function.
static inline tquat& identityRotation(tquat& q)
{
    q.set(1.0f, 0.0f, 0.0f, 0.0f);
    return q;
}

// Moves the rider one frame along the rail: keeps him on it, pushes him along and balances him, or lets him off.
void cRailSlideMotion::resolve()
{
    tIntersectInfo info;
    float time = TimeWarp * (1.0f / 60.0f);
    t4Vector direction = Velocity / Speed;
    bool onRail = false;
    if (findRailCrossing(&gCourseData, Position, direction, &info)) {
        SurfaceType = info.Stype;
        if (direction * info.Inorm < 0.0f) {
            info.Inorm *= -1.0f;
        }
        SurfacePos = info.Ipos;
        float grip = Speed < 555.55554f ? 0.5f : Speed * (0.5f / 555.55554f);
        bool isShort = RailslideMode != kRSM_FS && RailslideMode != kRSM_BS;
        float reach = 103.0f;
        float grip2 = grip * grip;
        if (isShort) {
            reach = 40.0f;
        }
        t4Vector toRail = info.Ipos - Position;
        float side = toRail * Side;
        if (EA::Math::fAbs(side) < reach) {
            onRail = true;
            RailTime += time;
            float along = bracket(-8.333333f, toRail * Up, 8.333333f);
            Position += Up * along;
            float blend = time * 30.0f;
            float speedAlong = Velocity * info.Inorm;
            t4Vector railVelocity = info.Inorm * speedAlong;
            Velocity = railVelocity * blend + Velocity * (1.0f - blend);

            static t4Vector gravity(0.0f, 0.0f, -980.0f, 0.0f);
            // No effect here or below where a local is set to 0 and never read again: the compiler drops these, and they are
            // only for the match (they split the block while registers are handed out).
            if (reach < grip) {
                along = 0.0f;
            }
            t4Vector accel = info.Inorm * (gravity * info.Inorm) - railVelocity * 0.0f;
            if (0.0f < BoostWarp) {
                accel += info.Inorm * (BoostWarp * (0.0f < speedAlong ? 2500.0f : -2500.0f));
            }
            Velocity += accel * time;
            Position += Velocity * time;

            float balance = bracket(0.5f, grip, 2.0f) * 186.786316f;
            float push = (Up.Vector.Z < 0.0f ? Lean.X : -Lean.X) * balance;
            bool steep = 0.92f < EA::Math::fAbs(info.Inorm.Vector.Z);
            float rate;
            if (RailTime < 0.6f || steep) {
                rate = -5.0f;
            } else {
                rate = 1.81535232f;
            }
            if (isShort && EA::Math::fAbs(side) < 3.0f) {
                rate = -0.2f < rate ? -0.2f : rate;
            }
            float scale = bracket(1.0f, 1.0f / grip2, 4.0f);
            float factor = rate * scale;
            scale = factor;
            float amount = side;
            if (0.0f <= rate && !isShort) {
                if (side < 0.0f) {
                    amount = side < -20.0f ? side : -20.0f;
                } else {
                    amount = 20.0f < side ? side : 20.0f;
                }
            }
            push -= amount * scale;
            if (steep) {
                grip = 0.0f; // no effect
            }
            Position += Side * (push * time);

            if (steep) {
                balance = 0.0f; // no effect
            }
            float sine;
            float cosine;
            // rate is used again for the angle: with a local of its own the angle is loaded into another register.
            rate = cRailSlideMotionState::RailLeanAngle;
            fSinCos(side * 0.261799395f / rate, &sine, &cosine);
            t4Vector normal;
            if (!steep) {
                normal = !(t4Vector(0.0f, 0.0f, 1.0f, 0.0f) - info.Inorm * info.Inorm.Vector.Z);
                if (normal * Up < 0.0f) {
                    normal *= -1.0f;
                }
            } else {
                t4Vector tangent = !(Up % info.Inorm);
                t4Vector upward = info.Inorm % tangent;
                normal = upward * cosine - tangent * sine;
            }
            GroundNormal = normal;
            t4Vector across = normal % info.Inorm;
            t4Vector facing = normal * cosine + across * sine;
            tquat rotation;
            identityRotation(rotation);
            rotation.prerotateto(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), facing);
            t4Vector ahead(0.0f, 1.0f, 0.0f, 0.0f);
            rotation.prerotateto(rotation.xform(ahead), info.Inorm);
            Rotation = slerp(Rotation, rotation, 1.0f / 12.0f);
            updateOrientationImplicit();
        } else {
            Velocity -= Side * (side * 1.81535232f);
        }
        Speed = ~Velocity;
    }
    if (!onRail) {
        bool fakie = IsRidingFakie != Entry->Goofy;
        flagEventBoostPowerUp(getScoring()->evTakeoff(fakie, RailslideMode, 0, 0));
        endRailslide();
        AirCycle.set(1.0f - Crouch.X);
        RiderAnim->playRailDismount();
        setMotionState(MS_Air);
        setControlState(CS_Air);
    } else {
        SphereTree.setSphMask(3);
        checkObjectCollisions();
        checkTerrainCollision();
        SphereTree.setSphMask(0xFFFFFFFF);
    }
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", writeToReplayFrame__16cRailSlideMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
// Writes its state to a frame of the replay.
void cRailSlideMotion::writeToReplayFrame(cBxReplayFrame* frame)
{
    cRailSlideMotionState* state = this;
    state->StateSize = sizeof(cRailSlideMotionState);
    state->StateMarker = 0xDEADBF15;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cRailSlideMotionState));
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", readFromReplayFrame__16cRailSlideMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
// Reads its state back from a frame of the replay.
void cRailSlideMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cRailSlideMotionState*>(this)), sizeof(cRailSlideMotionState));
    ASSERT(cRailSlideMotionState::StateSize == sizeof(cRailSlideMotionState));
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", _GLOBAL_$I$gainFocus__16cRailSlideMotioni);

INCLUDE_ASM("ai/motion/railslidemotion", assignComponents__5tquatffff);
#ifdef SKIP_ASM
// The file's copy of the quaternion's setComponents.
tquat& tquat::assignComponents(float w, float x, float y, float z)
{
    W = w;
    X = x;
    Y = y;
    Z = z;
    return *this;
}
#endif
