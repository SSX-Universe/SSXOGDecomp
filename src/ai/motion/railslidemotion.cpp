#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "ai/aiworld.h"
#include "math/eamath.h"
#include "math/quat.h"
#include "object/objunknown346488.h"
#include "ui/overlaycolours.h"
#include "bxassert.h"
#include "ai/riderplayer.h"
#include "ai/riderscore.h"
#include "_Unknown/tu_00257DC0.h"

#ifdef SKIP_ASM

tquat func_00250A48(const tquat& from, const tquat& to, float amount);
tquat slerp(const tquat& from, const tquat& to, float amount);
void func_00150460(cUnknown151980* player);
extern "C" int func_0021C970(cCourseData* table, const t4Vector& position, const t4Vector& direction,
                             tIntersectInfo* info);
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's gainFocus__16cRailSlideMotioni (_Unknown/tu_0010B068): no function of this game is paired with it
#ifdef SKIP_ASM
// 85.6%: retail has the range test as a value and inverts it (`xori`), not a branch on the test itself.
void cRailSlideMotion::gainFocus(int previous)
{
    Unknown08 = 0.0f;
    Unknown0C = 0.0f;
    Unknown284.RateSlide(0.0f, 1.6666666f);
}
#endif
#endif
#endif

INCLUDE_ASM("ai/motion/railslidemotion", gainFocus__16cRailSlideMotioni);
#ifdef SKIP_ASM
void cRailSlideMotion::gainFocus(int previous)
{
    bool isShort = Unknown1DC != 3 && Unknown1DC != 4;
    if (isShort) {
        cRailSlideMotionState::Unknown08 = 40.0f;
    } else {
        cRailSlideMotionState::Unknown08 = 103.0f;
    }
    Unknown0C = 0.0f;
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", resolve__16cRailSlideMotion);
#ifdef SKIP_ASM
// 99.2% (4 bytes short): only float registers differ (the reach and grip values, one product, the sine's argument).
// Descriptive name: makes it no rotation; in line, as math/quat.h's identity() is with this unit's copy.
static inline tquat& identityRotation(tquat& q)
{
    q.func_0010E158(1.0f, 0.0f, 0.0f, 0.0f);
    return q;
}

// Moves the rider one frame along the rail: keeps him on it, pushes him along and balances him, or lets him off.
void cRailSlideMotion::resolve()
{
    tIntersectInfo info;
    float time = Unknown12C * (1.0f / 60.0f);
    t4Vector direction = Unknown150 / Unknown160;
    bool onRail = false;
    if (func_0021C970(&gCourseData, Unknown140, direction, &info)) {
        Unknown290 = info.Stype;
        if (direction * info.Inorm < 0.0f) {
            info.Inorm *= -1.0f;
        }
        Unknown2D0 = info.Ipos;
        float grip = Unknown160 < 555.55554f ? 0.5f : Unknown160 * (0.5f / 555.55554f);
        bool isShort = Unknown1DC != 3 && Unknown1DC != 4;
        float reach = 103.0f;
        float grip2 = grip * grip;
        if (isShort) {
            reach = 40.0f;
        }
        t4Vector toRail = info.Ipos - Unknown140;
        float side = toRail * Unknown190;
        if (EA::Math::fAbs(side) < reach) {
            onRail = true;
            Unknown0C += time;
            float along = bracket(-8.333333f, toRail * Unknown1A0, 8.333333f);
            Unknown140 += Unknown1A0 * along;
            float blend = time * 30.0f;
            float speedAlong = Unknown150 * info.Inorm;
            t4Vector railVelocity = info.Inorm * speedAlong;
            Unknown150 = railVelocity * blend + Unknown150 * (1.0f - blend);

            static t4Vector gravity(0.0f, 0.0f, -980.0f, 0.0f);
            t4Vector accel = info.Inorm * (gravity * info.Inorm) - railVelocity * 0.0f;
            if (0.0f < Unknown130) {
                accel += info.Inorm * (Unknown130 * (0.0f < speedAlong ? 2500.0f : -2500.0f));
            }
            Unknown150 += accel * time;
            Unknown140 += Unknown150 * time;

            float balance = bracket(0.5f, grip, 2.0f) * 186.786316f;
            float push = (Unknown1A0.Vector.Z < 0.0f ? Unknown214.X : -Unknown214.X) * balance;
            bool steep = 0.92f < EA::Math::fAbs(info.Inorm.Vector.Z);
            float rate;
            if (Unknown0C < 0.6f || steep) {
                rate = -5.0f;
            } else {
                rate = 1.81535232f;
            }
            if (isShort && EA::Math::fAbs(side) < 3.0f) {
                rate = -0.2f < rate ? -0.2f : rate;
            }
            float scale = bracket(1.0f, 1.0f / grip2, 4.0f);
            float amount = side;
            scale = rate * scale;
            if (0.0f <= rate && !isShort) {
                if (side < 0.0f) {
                    amount = side < -20.0f ? side : -20.0f;
                } else {
                    amount = 20.0f < side ? side : 20.0f;
                }
            }
            push -= amount * scale;
            Unknown140 += Unknown190 * (push * time);

            float sine;
            float cosine;
            fSinCos(side * 0.261799395f / cRailSlideMotionState::Unknown08, &sine, &cosine);
            t4Vector normal;
            if (!steep) {
                normal = !(t4Vector(0.0f, 0.0f, 1.0f, 0.0f) - info.Inorm * info.Inorm.Vector.Z);
                if (normal * Unknown1A0 < 0.0f) {
                    normal *= -1.0f;
                }
            } else {
                t4Vector tangent = !(Unknown1A0 % info.Inorm);
                t4Vector upward = info.Inorm % tangent;
                normal = upward * cosine - tangent * sine;
            }
            Unknown2A0 = normal;
            t4Vector across = normal % info.Inorm;
            t4Vector facing = normal * cosine + across * sine;
            tquat rotation;
            identityRotation(rotation);
            rotation.prerotateto(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), facing);
            t4Vector ahead(0.0f, 1.0f, 0.0f, 0.0f);
            rotation.prerotateto(rotation.xform(ahead), info.Inorm);
            Unknown170 = slerp(Unknown170, rotation, 1.0f / 12.0f);
            updateOrientationImplicit();
        } else {
            Unknown150 -= Unknown190 * (side * 1.81535232f);
        }
        Unknown160 = ~Unknown150;
    }
    if (!onRail) {
        bool fakie = Unknown1B4 != reinterpret_cast<tRiderEntryView*>(Unknown464)->Unknown28;
        flagEventBoostPowerUp(getScoring()->evTakeoff(fakie, Unknown1DC, 0, 0));
        func_00115308();
        Unknown1F0.set(1.0f - Unknown208.X);
        func_00150460(reinterpret_cast<cUnknown151980*>(Unknown6CF4));
        setMotionState(1);
        setControlState(0x13);
    } else {
        Unknown470.setSphMask(3);
        checkObjectCollisions();
        checkTerrainCollision();
        Unknown470.setSphMask(0xFFFFFFFF);
    }
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", writeToReplayFrame__16cRailSlideMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailSlideMotion::writeToReplayFrame(cBxReplayFrame* frame)
{
    cRailSlideMotionState* state = this;
    state->StateSize = sizeof(cRailSlideMotionState);
    state->StateMarker = 0xDEADBF15;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cRailSlideMotionState));
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's readFromReplayFrame__16cRailSlideMotionP14cBxReplayFrame (_Unknown/tu_0010B068): no function of this game is paired with it
#ifdef SKIP_ASM
void cRailSlideMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cRailSlideMotionState*>(this)), sizeof(cRailSlideMotionState));
}
#endif
#endif

INCLUDE_ASM("ai/motion/railslidemotion", readFromReplayFrame__16cRailSlideMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailSlideMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cRailSlideMotionState*>(this)), sizeof(cRailSlideMotionState));
    ASSERT(cRailSlideMotionState::StateSize == sizeof(cRailSlideMotionState));
}
#endif

INCLUDE_ASM("ai/motion/railslidemotion", _GLOBAL_$I$gainFocus__16cRailSlideMotioni);


INCLUDE_ASM("ai/motion/railslidemotion", func_00141760__5tquatffff);
#ifdef SKIP_ASM
tquat& tquat::func_00141760(float w, float x, float y, float z)
{
    W = w;
    X = x;
    Y = y;
    Z = z;
    return *this;
}
#endif
