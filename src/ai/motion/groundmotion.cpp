#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "math/eamath.h"
#include "sound/bxaudio.h"
#include "ui/overlaycolours.h"
#include "bxassert.h"
#include "ai/riderplayer.h"
#include "ai/riderscore.h"
#include "main/game.h"
#include "bx/appman.h"
#include "math/quat.h"

extern float D_0031D304;
void func_00250C10(float angle, float* sine, float* cosine);
float func_00250E98(float angle); // the cosine (fCos in SSX 3)
#ifdef SKIP_ASM
extern float D_0031D308;
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's gainFocus__13cGroundMotioni (_Unknown/tu_00109858): no function of this game is paired with it
#ifdef SKIP_ASM
void cGroundMotion::gainFocus(int previous)
{
    Unknown1DC = kRSM_None;
    Unknown08 = 0.0f;
    D_00343050->func_00218B68(this);
}
#endif
#endif
#endif

#ifdef SKIP_ASM
float fCos(float angle);


static inline const tSurfData* getSurface(const cSurfPropCache* table, int surface)
{
    ASSERT(static_cast<unsigned int>(surface) < 0x12);
    return &table->Unknown000[surface];
}
#endif

INCLUDE_ASM("ai/motion/groundmotion", getSnowForce__13cGroundMotionPC9tSurfDatafff);
#ifdef SKIP_ASM
// The snow's push at a depth (negative is under the surface): spring and damping.
float cGroundMotion::getSnowForce(const tSurfData* surface, float depth, float depthSpeed, float time)
{
    float force;
    if (depth > 0.0f) {
        force = -(surface->Gravity / 30.0f) * depth;
        if (depthSpeed > 0.0f) {
            force += -surface->PowderDamping * depthSpeed;
        }
    } else if (depth > -PowderDepth1G) {
        force = -surface->Gravity * depth / PowderDepth1G;
        force += -surface->PowderDamping * depthSpeed;
    } else {
        float lowest = -PowderDepth3G < depth ? depth : -PowderDepth3G;        force = surface->Gravity * (1.0f - (lowest + PowderDepth1G) * 2.0f / (PowderDepth3G - PowderDepth1G));
        force += -surface->PowderDamping * depthSpeed;
    }
    return force;
}
#endif

#ifdef SKIP_ASM
// Descriptive name: the smaller of the two, taken to be a min helper of the original. With the comparison written in
// getBoostForce it matches less (99.2% as an if, 96.5% as a conditional, against 99.9%).
static inline float least(float a, float b)
{
    return !(a < b) ? b : a;
}
#endif

INCLUDE_ASM("ai/motion/groundmotion", getBoostForce__13cGroundMotionPC9tSurfData);
#ifdef SKIP_ASM
// 94.14%: retail subtracts the angle wrap in other registers and lays the two minimum tests out the other way.
// The push of the rider's boost and of his carving, towards the speed the surface lets him reach.
float cGroundMotion::getBoostForce(const tSurfData* surface)
{
    if (Brake.X > 0.0f || ControlState == 0xB || ControlState == 0xC) {
        return 0.0f;
    }
    if (Velocity * Forward < 0.0f) {
        return 0.0f;
    }
    float boost = 0.0f;
    float angle = Heading - PathHeading;
    float aim = (1.0471976f - EA::Math::fAbs(angle - EA::Math::fFloor(angle * 0.15915494f + 0.5f) * 6.2831855f)) / 0.52359879f;
    if (aim < 1.0f) {
        aim = aim;
    } else {
        aim = 1.0f;
    }
    float drive = BoostWarp;
    if (SpeedBoostSec > 0.0f) {
        float least = aim * 5.5f;
        if (drive < least) {
            drive = least;
        } else {
            drive = drive;
        }
    }
    if (drive > 0.0f) {
        float turn = 0.08823055f - EA::Math::fAbs(Lean.X);
        if (turn > 0.0f) {
            drive *= turn;
            boost += drive *
                     (SlipDir.Vector.Z < 0.0f ? 2300.334f : SlipDir.Vector.Z * 1053.4484f + 2300.334f);
        }
    }
    float room = surface->Unknown28 * 27.777777f - Unknown160;
    if (room < 1111.1111f) {
        room = room;
    } else {
        room = 1111.1111f;
    }
    if (room > 0.0f) {
        float push = 0.0f;
        float carve = Entry->Stats[0] * 0.27690744f * (1.0f / 255.0f) + 0.7380923f;
        float board = push;
        if (0.0f <= aim) {
            board = aim * carve * room + push;
        }
        if (reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08 == 0x50) {
            push += carve * 0.2f * room;
        }
        boost += push < board ? board : push;
    }
    return surface->AutoBoostFactor * boost;
}
#endif

INCLUDE_ASM("ai/motion/groundmotion", getSlipForce__13cGroundMotionPC9tSurfDataff);
#ifdef SKIP_ASM
// The friction against slipping at slipSpeed.
float cGroundMotion::getSlipForce(const tSurfData* surface, float slipSpeed, float grip)
{
    grip = grip < 1.0f ? 1.0f : grip;
    float speed = EA::Math::fAbs(slipSpeed) * 0.001f;
    float fast = Entry->Stats[kAbility_Speed] * -0.29035342f * (1.0f / 255.0f) + 1.2848105f;
    float slow = Entry->Stats[kAbility_Acceleration] * -0.30845523f * (1.0f / 255.0f) + 1.0649822f;
    float brake = Entry->Stats[3] * 0.9181778f * (1.0f / 255.0f) + 0.6150995f;
    // The entry's word at 0x28 (which foot is forward) is Unknown20[2] in main/gamedata.h.
    if (IsRidingFakie != *reinterpret_cast<const int*>(&Entry->Unknown20[2]) && BoardKind != 1) {
        float scale = BoardKind == 0 ? 0.84998363f : 0.69987833f;
        fast *= scale;
        slow *= scale;
        brake *= scale;
    }
    float braking = (BoostWarp + 1.0f) * 1.7513076f * Brake.X * Brake.X * brake;
    float a = grip * surface->Unknown04 * slow;
    float c = grip * surface->Unknown0C * fast;
    float crouch = (1.0f - Crouch.X) * 0.10572864f;
    float b = grip * surface->Unknown08;
    float powder = 1.0f;
    if (SurfaceType == 3 || SurfaceType == 4) {
        powder = 0.5f - SnowOffset / PowderDepth3G;
    }
    return -slipSpeed * powder * (a + crouch + braking + speed * (b + speed * c));
}
#endif

INCLUDE_ASM("ai/motion/groundmotion", getDigForce__13cGroundMotionPC9tSurfDatafff);
#ifdef SKIP_ASM
// The sideways push of a dug-in edge, by the forward speed and the lean.
float cGroundMotion::getDigForce(const tSurfData* surface, float speed, float slipSpeed, float lean)
{
    float size = EA::Math::fAbs(slipSpeed);
    if (size < 555.55554f) {
        speed *= (size - 0.0f) * 0.0008899726f + 0.20103703f;
    } else if (size < 1388.8888f) {
        speed *= (size - 555.55554f) * 0.00036129795f + 0.6954663f;
    } else {
        speed *= (size - 1388.8888f) * -0.00010441317f + 0.9965479f;
    }
    float edge = EA::Math::fAbs(lean) * 1.0001484f + 0.0f;
    speed *= edge < 1.0f ? 1.0f : edge;
    float attribute = Entry->Stats[kAbility_Edging] * 1.1412175f * (1.0f / 255.0f) + 0.001f;
    speed *= -surface->Dig;
    if (IsRidingFakie != *reinterpret_cast<const int*>(&Entry->Unknown20[2]) && BoardKind != 1) {
        attribute *= BoardKind == 0 ? 0.84998363f : 0.69987833f;
    }
    speed *= attribute;
    if (BoostWarp > 0.0f) {
        speed *= 1.0f / (BoostWarp * 0.0f + 1.0f);
    }
    return speed;
}
#endif

extern unsigned int gGroundSphereMask; // the spheres to test on the ground

#ifdef SKIP_ASM
#endif

INCLUDE_ASM("ai/motion/groundmotion", resolve__13cGroundMotion);
#ifdef SKIP_ASM
// 99.8%: retail copies the boarder pointer into $a4 before the turn's rate; ours reloads it (4 bytes).
// Moves the rider one frame over the ground: the forces along the normal, the slide and the edge, the turn of the board
// by the lean, and what the board does close to the surface.
void cGroundMotion::resolve()
{
    float time = TimeWarp * (1.0f / 60.0f);
    const tSurfData* surface = getSurface(D_002852F8.getGame()->SnowCache, SurfaceType);
    float lean = Lean.X;
    float slipSpeed = Velocity * SlipDir;
    float digSpeed = Velocity * DigDir;
    float normalSpeed = Velocity * GroundNormal;
    float snowForce = getSnowForce(surface, SnowOffset, normalSpeed, time);
    float boostForce = getBoostForce(surface);
    float slipForce = getSlipForce(surface, slipSpeed, snowForce / surface->Gravity);
    float digForce = getDigForce(surface, digSpeed, slipSpeed, lean);
    if (GroundNormal.Vector.Z < 0.0f && snowForce < 0.0f) {
        snowForce = 0.0f;
    }
    float sine;
    float cosine;
    DigForce = slipForce;
    fSinCos(LeanAngle, &sine, &cosine);
    float leanForce;
    if (surface->Gravity * 2.0f < snowForce) {
        leanForce = surface->Gravity * 2.0f / cosine;
    } else {
        leanForce = snowForce / cosine;
    }
    snowForce -= leanForce;
    t4Vector leanDirection = GroundNormal * cosine + DigDir * sine;
    if (Brake.X == 0.0f && slipSpeed < -111.11111f &&
        (ControlState == 3 || ControlState == 5 || ControlState == 0xC)) {
        setControlState(4);
    }
    t4Vector accel = GroundNormal * snowForce + leanDirection * leanForce + SlipDir * (slipForce + boostForce) +
                     DigDir * digForce + t4Vector(0.0f, 0.0f, -surface->Gravity, 0.0f);

    // Keep the board out of the packed snow under the powder.
    float depth = PowderDepth3G + SnowOffset;
    depth = depth < -10.0f ? -10.0f : depth;
    if (depth < 0.0f) {
        Position -= GroundNormal * depth;
        SnowOffset -= depth;
        Velocity -= GroundNormal * normalSpeed;
        float into = accel * GroundNormal;
        if (into < 0.0f) {
            accel -= GroundNormal * into;
        }
    }
    float height = Position * DampGroundNormal;
    Position += Velocity * time;
    Velocity += accel * time;
    Unknown160 = ~Velocity;

    // The knees soak up the change in height.
    KneeOffset = (KneeOffset + (height - Position * DampGroundNormal)) * (1.0f - time * 4.6840196f);
    float low;
    float high;
    if (BoardKind == 2) {
        low = -10.0f * (1.0f - Crouch.X);
        high = 15.0f * Crouch.X;
    } else {
        low = -20.0f * (1.0f - Crouch.X);
        high = 10.0f * Crouch.X;
    }
    KneeOffset = bracket(low, KneeOffset, high);

    // Turning: the lean kicks the board round, more slowly the further it faces downhill.
    if (ControlState != 0xE || Lean.X != 0.0f) {
        t4Vector up = Velocity % SlipDir / Unknown160;
        float side = bracket(-0.99999f, up * GroundNormal, 0.99999f);
        float angle = -EA::Math::fASin(side);
        float flare;
        float kickAngle;
        if (BoardKind == 2) {
            flare = 0.20833896f;
            kickAngle = 0.2622103f;
        } else if (BoardKind == 0) {
            flare = 0.3001892f;
            kickAngle = 0.34918553f;
        } else {
            flare = 0.4f;
            kickAngle = 0.5239824f;
        }
        angle += (flare * 0.5f * (1.0f - lean * lean) + 1.0f) * lean * kickAngle / (Crouch.X * 0.01f + 1.0f);
        if (Velocity * SlipDir < 0.0f) {
            angle = -angle;
        }
        float turn = Unknown160 * 2.0029847e-05f * Unknown160 * time;
        float rate = 1.0f < turn ? 1.0f : turn;
        float across = EA::Math::fAbs(Velocity * DownHill) / Unknown160;
        float headSpeed = Unknown160 / 555.55554f;
        headSpeed = 1.0f < headSpeed ? 1.0f : headSpeed;
        float head = headSpeed * (0.5f - across) * 40.0f;
        head = head < 0.0f ? 0.0f : head;
        head += 0.01004205f;
        head = 1.0f < head ? 1.0f : head;
        if (!(angle > 0.0f ? lean < head : -lean < head)) {
            if (angle > 0.0f) {
                rate *= lean;
            } else {
                rate *= -lean;
            }
        } else {
            rate *= head;
        }
        rotateOrientation(GroundNormal, angle * rate);
    }
    SphereTree.setSphMask(gGroundSphereMask);
    int hit = checkTerrainCollision();
    SphereTree.setSphMask(0xFFFFFFFF);
    bool onGround = updateGround();

    // Hard surfaces take some of the speed into the ground away, keeping the speed.
    if (SurfaceType != 3 && SurfaceType != 4) {
        Unknown160 = ~Velocity;
        Velocity -= GroundNormal * (Velocity * GroundNormal * 0.4f);
        float newSpeed = ~Velocity;
        if (newSpeed != 0.0f) {
            Velocity *= Unknown160 / newSpeed;
        }
    }
    if (!hit && (!onGround || surface->AirHeight < SnowOffset)) {
        leaveGround();
        return;
    }
    bool safe = SurfaceType != 6 && SurfaceType != 9 && SurfaceType != 0xA;
    if (!safe) {
        tAIUnknownWipeOut wipeOut;
        wipeOut.Unknown00 = Position;
        wipeOut.Unknown10 = !Velocity;
        wipeOut.Velocity = GroundNormal;
        wipeOut.Unknown30 = GroundNormal * Velocity;
        rumbleOnHit(Position, Velocity, GroundNormal);
        func_0010A088(reinterpret_cast<const tRiderFrame*>(&wipeOut));
        flagEventBoostPowerUp(getScoring()->evWipeout(false));
        return;
    }

    // Close to the surface the board turns to lie along it.
    t4Vector target = !(GroundNormal + t4Vector(0.0f, 0.0f, GroundNormal.Vector.Z * 0.5f, 0.0f));
    t4Vector axis = target % Up;
    float tilt = ~axis;
    if (tilt > 1e-05f) {
        axis /= tilt;
        if (0.99999f < tilt) {
            tilt = 0.99999f;
        }
        float turn = -EA::Math::fASin(tilt) * 0.23333861f;
        rotateOrientation(axis, turn);
    }

    // The board chatters with speed, lean and braking.
    float shake = EA::Math::fAbs(lean) + EA::Math::fAbs(Brake.X) + 0.1f;
    float chatter = Unknown160 * 0.00036000003f;
    if (chatter > 1.0f) {
        chatter = 1.0f;
    }
    float amount = chatter * shake;
    ChatterTime += amount * 2.65f;
    if (ChatterTime >= 6.2831855f) {
        ChatterTime -= 6.2831855f;
    }
    ChatterMag = amount * 7.5f * fCos(ChatterTime);
    func_00110148();
    checkObjectCollisions();
}
#endif

INCLUDE_ASM("ai/motion/groundmotion", loseFocus__13cGroundMotioni);
#ifdef SKIP_ASM
void cGroundMotion::loseFocus(int next)
{
    ChatterMag = 0;
}
#endif

INCLUDE_ASM("ai/motion/groundmotion", writeToReplayFrame__13cGroundMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cGroundMotion::writeToReplayFrame(cBxReplayFrame* frame)
{
    cGroundMotionState* state = this;
    state->StateSize = sizeof(cGroundMotionState);
    state->StateMarker = 0xDEADBF09;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cGroundMotionState));
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's readFromReplayFrame__13cGroundMotionP14cBxReplayFrame (_Unknown/tu_00109858): no function of this game is paired with it
#ifdef SKIP_ASM
void cGroundMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cGroundMotionState*>(this)), sizeof(cGroundMotionState));
}
#endif
#endif

INCLUDE_ASM("ai/motion/groundmotion", readFromReplayFrame__13cGroundMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cGroundMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cGroundMotionState*>(this)), sizeof(cGroundMotionState));
    ASSERT(cGroundMotionState::StateSize == sizeof(cGroundMotionState));
}
#endif

INCLUDE_ASM("ai/motion/groundmotion", _GLOBAL_$I$getSnowForce__13cGroundMotionPC9tSurfDatafff);


INCLUDE_ASM("ai/motion/groundmotion", resolve__13cStaticMotion);
#ifdef SKIP_ASM
void cStaticMotion::resolve()
{
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
unsigned int gGroundSphereMask = 3;        // the spheres to test on the ground
#endif
