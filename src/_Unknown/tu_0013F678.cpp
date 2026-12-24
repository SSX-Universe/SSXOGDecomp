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
float D_0031D308 = D_0031D304 / 30.0f;
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's gainFocus__13cGroundMotioni (_Unknown/tu_00109858): no function of this game is paired with it
#ifdef SKIP_ASM
void cGroundMotion::gainFocus(int previous)
{
    Unknown1DC = 0;
    Unknown08 = 0.0f;
    D_00343050->func_00218B68(this);
}
#endif
#endif
#endif

#ifdef SKIP_ASM
void func_00110148(cBoarder* rider) asm("func_00110148");
void func_0010F4D8(cBoarder* rider) asm("func_0010F4D8");
int func_00110940(cBoarder* rider) asm("func_00110940");
float func_00218328(float angle);


static inline const tAIUnknown24* getSurface(const cAIUnknown24* table, int surface)
{
    ASSERT(static_cast<unsigned int>(surface) < 0x12);
    return &table->Unknown000[surface];
}
#endif

INCLUDE_ASM("_Unknown/tu_0013F678", getSnowForce__13cGroundMotionPC12tAIUnknown24fff);
#ifdef SKIP_ASM
// 89.4%: 3 rows differ only in constants or offsets, 1 row differs in registers, 1 row differs in symbols, 7 rows
//   differ in code (208 bytes for 224); not yet worked over with this game's layouts.
// The snow's push at a depth (negative is under the surface): spring and damping.
float cGroundMotion::getSnowForce(const tAIUnknown24* surface, float depth, float depthSpeed, float time)
{
    float force;
    if (depth > 0.0f) {
        force = -(surface->Unknown00 / 30.0f) * depth;
        if (depthSpeed > 0.0f) {
            force += -surface->Unknown20 * depthSpeed;
        }
    } else if (depth > -Unknown294) {
        force = -surface->Unknown00 * depth / Unknown294;
        force += -surface->Unknown20 * depthSpeed;
    } else {
        float lowest = -Unknown298 < depth ? depth : -Unknown298;        force = surface->Unknown00 * (1.0f - (lowest + Unknown294) * 2.0f / (Unknown298 - Unknown294));
        force += -surface->Unknown20 * depthSpeed;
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

INCLUDE_ASM("_Unknown/tu_0013F678", getBoostForce__13cGroundMotionPC12tAIUnknown24);
#ifdef SKIP_ASM
// 86.8%: retail subtracts the angle wrap in other registers and lays the two minimum tests out the other way.
// The push of the rider's boost and of his carving, towards the speed the surface lets him reach.
float cGroundMotion::getBoostForce(const tAIUnknown24* surface)
{
    if (Unknown1FC.X > 0.0f || Unknown428 == 0xB || Unknown428 == 0xC) {
        return 0.0f;
    }
    if (Unknown150 * Unknown180 < 0.0f) {
        return 0.0f;
    }
    float boost = 0.0f;
    float angle = Unknown1B0 - Unknown370;
    float aim = (1.0471976f - EA::Math::fAbs(angle - EA::Math::fFloor(angle * 0.15915494f + 0.5f) * 6.2831855f)) / 0.52359879f;
    aim = aim < 1.0f ? aim : 1.0f;
    float drive = Unknown130;
    if (Unknown134 > 0.0f) {
        float least = aim * 5.5f;
        drive = drive < least ? least : drive;
    }
    if (drive > 0.0f) {
        float turn = 0.08823055f - EA::Math::fAbs(Unknown214.X);
        if (turn > 0.0f) {
            drive *= turn;
            boost += drive *
                     (Unknown320.Vector.Z < 0.0f ? 2300.334f : Unknown320.Vector.Z * 1053.4484f + 2300.334f);
        }
    }
    float room = surface->Unknown28 * 27.777777f - Unknown160;
    room = room < 1111.1111f ? room : 1111.1111f;
    if (room > 0.0f) {
        float push = 0.0f;
        float carve = Unknown464->Unknown0E[0] * 0.27690744f * (1.0f / 255.0f) + 0.7380923f;
        float board = push;
        if (0.0f <= aim) {
            board = aim * carve * room + push;
        }
        if (reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08 == 0x50) {
            push += carve * 0.2f * room;
        }
        boost += push < board ? board : push;
    }
    return surface->Unknown2C * boost;
}
#endif

INCLUDE_ASM("_Unknown/tu_0013F678", getSlipForce__13cGroundMotionPC12tAIUnknown24ff);
#ifdef SKIP_ASM
// The friction against slipping at slipSpeed.
float cGroundMotion::getSlipForce(const tAIUnknown24* surface, float slipSpeed, float grip)
{
    grip = grip < 1.0f ? 1.0f : grip;
    float speed = EA::Math::fAbs(slipSpeed) * 0.001f;
    float fast = Unknown464->Unknown0E[11] * -0.29035342f * (1.0f / 255.0f) + 1.2848105f;
    float slow = Unknown464->Unknown0E[0] * -0.30845523f * (1.0f / 255.0f) + 1.0649822f;
    float brake = Unknown464->Unknown0E[3] * 0.9181778f * (1.0f / 255.0f) + 0.6150995f;
    // The entry's word at 0x28 (which foot is forward) is Unknown20[2] in main/gamedata.h.
    if (Unknown1B4 != *reinterpret_cast<const int*>(&Unknown464->Unknown20[2]) && Unknown420 != 1) {
        float scale = Unknown420 == 0 ? 0.84998363f : 0.69987833f;
        fast *= scale;
        slow *= scale;
        brake *= scale;
    }
    float braking = (Unknown130 + 1.0f) * 1.7513076f * Unknown1FC.X * Unknown1FC.X * brake;
    float a = grip * surface->Unknown04 * slow;
    float c = grip * surface->Unknown0C * fast;
    float crouch = (1.0f - Unknown208.X) * 0.10572864f;
    float b = grip * surface->Unknown08;
    float powder = 1.0f;
    if (Unknown290 == 3 || Unknown290 == 4) {
        powder = 0.5f - Unknown1BC / Unknown298;
    }
    return -slipSpeed * powder * (a + crouch + braking + speed * (b + speed * c));
}
#endif

INCLUDE_ASM("_Unknown/tu_0013F678", getDigForce__13cGroundMotionPC12tAIUnknown24fff);
#ifdef SKIP_ASM
// The sideways push of a dug-in edge, by the forward speed and the lean.
float cGroundMotion::getDigForce(const tAIUnknown24* surface, float speed, float slipSpeed, float lean)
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
    float attribute = Unknown464->Unknown0E[5] * 1.1412175f * (1.0f / 255.0f) + 0.001f;
    speed *= -surface->Unknown10;
    if (Unknown1B4 != *reinterpret_cast<const int*>(&Unknown464->Unknown20[2]) && Unknown420 != 1) {
        attribute *= Unknown420 == 0 ? 0.84998363f : 0.69987833f;
    }
    speed *= attribute;
    if (Unknown130 > 0.0f) {
        speed *= 1.0f / (Unknown130 * 0.0f + 1.0f);
    }
    return speed;
}
#endif

extern unsigned int D_0031D300; // the spheres to test on the ground

#ifdef SKIP_ASM
#endif

INCLUDE_ASM("_Unknown/tu_0013F678", resolve__13cGroundMotion);
#ifdef SKIP_ASM
// 99.3%: retail keeps `this` in s0 and the surface's record in s1, ours the other way round (4 bytes).
// Moves the rider one frame over the ground: the forces along the normal, the slide and the edge, the turn of the board
// by the lean, and what the board does close to the surface.
void cGroundMotion::resolve()
{
    float time = Unknown12C * (1.0f / 60.0f);
    const tAIUnknown24* surface = getSurface(D_002852F8.getGame()->Unknown24, Unknown290);
    float lean = Unknown214.X;
    float slipSpeed = Unknown150 * Unknown320;
    float digSpeed = Unknown150 * Unknown330;
    float normalSpeed = Unknown150 * Unknown2A0;
    float snowForce = getSnowForce(surface, Unknown1BC, normalSpeed, time);
    float boostForce = getBoostForce(surface);
    float slipForce = getSlipForce(surface, slipSpeed, snowForce / surface->Unknown00);
    float digForce = getDigForce(surface, digSpeed, slipSpeed, lean);
    if (Unknown2A0.Vector.Z < 0.0f && snowForce < 0.0f) {
        snowForce = 0.0f;
    }
    float sine;
    float cosine;
    UnknownE4 = slipForce;
    func_00218128(Unknown1D8, &sine, &cosine);
    float leanForce;
    if (surface->Unknown00 * 2.0f < snowForce) {
        leanForce = surface->Unknown00 * 2.0f / cosine;
    } else {
        leanForce = snowForce / cosine;
    }
    snowForce -= leanForce;
    t4Vector leanDirection = Unknown2A0 * cosine + Unknown330 * sine;
    if (Unknown1FC.X == 0.0f && slipSpeed < -111.11111f &&
        (Unknown428 == 3 || Unknown428 == 5 || Unknown428 == 0xC)) {
        func_0010B330(4);
    }
    t4Vector accel = Unknown2A0 * snowForce + leanDirection * leanForce + Unknown320 * (slipForce + boostForce) +
                     Unknown330 * digForce + t4Vector(0.0f, 0.0f, -surface->Unknown00, 0.0f);

    // Keep the board out of the packed snow under the powder.
    float depth = Unknown298 + Unknown1BC;
    depth = depth < -10.0f ? -10.0f : depth;
    if (depth < 0.0f) {
        Unknown140 -= Unknown2A0 * depth;
        Unknown1BC -= depth;
        Unknown150 -= Unknown2A0 * normalSpeed;
        float into = accel * Unknown2A0;
        if (into < 0.0f) {
            accel -= Unknown2A0 * into;
        }
    }
    float height = Unknown140 * Unknown2C0;
    Unknown140 += Unknown150 * time;
    Unknown150 += accel * time;
    Unknown160 = ~Unknown150;

    // The knees soak up the change in height.
    Unknown1C0 = (Unknown1C0 + (height - Unknown140 * Unknown2C0)) * (1.0f - time * 4.6840196f);
    float low;
    float high;
    if (Unknown420 == 2) {
        low = -10.0f * (1.0f - Unknown208.X);
        high = 15.0f * Unknown208.X;
    } else {
        low = -20.0f * (1.0f - Unknown208.X);
        high = 10.0f * Unknown208.X;
    }
    Unknown1C0 = bracket(low, Unknown1C0, high);

    // Turning: the lean kicks the board round, more slowly the further it faces downhill.
    if (Unknown428 != 0xE || Unknown214.X != 0.0f) {
        t4Vector up = Unknown150 % Unknown320 / Unknown160;
        float side = bracket(-0.99999f, up * Unknown2A0, 0.99999f);
        float angle = -EA::Math::fASin(side);
        float flare;
        float kickAngle;
        if (Unknown420 == 2) {
            flare = 0.20833896f;
            kickAngle = 0.2622103f;
        } else if (Unknown420 == 0) {
            flare = 0.3001892f;
            kickAngle = 0.34918553f;
        } else {
            flare = 0.4f;
            kickAngle = 0.5239824f;
        }
        angle += (flare * 0.5f * (1.0f - lean * lean) + 1.0f) * lean * kickAngle / (Unknown208.X * 0.01f + 1.0f);
        if (Unknown150 * Unknown320 < 0.0f) {
            angle = -angle;
        }
        float turn = Unknown160 * 2.0029847e-05f * Unknown160 * time;
        float rate = 1.0f < turn ? 1.0f : turn;
        float across = EA::Math::fAbs(Unknown150 * Unknown2B0) / Unknown160;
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
        func_001129E8(Unknown2A0, angle * rate);
    }
    Unknown470.setSphMask(D_0031D300);
    int hit = func_00110940(this);
    Unknown470.setSphMask(0xFFFFFFFF);
    bool onGround = func_001125E8();

    // Hard surfaces take some of the speed into the ground away, keeping the speed.
    if (Unknown290 != 3 && Unknown290 != 4) {
        Unknown160 = ~Unknown150;
        Unknown150 -= Unknown2A0 * (Unknown150 * Unknown2A0 * 0.4f);
        float newSpeed = ~Unknown150;
        if (newSpeed != 0.0f) {
            Unknown150 *= Unknown160 / newSpeed;
        }
    }
    if (!hit && (!onGround || surface->Unknown14 < Unknown1BC)) {
        func_00111F98();
        return;
    }
    bool safe = Unknown290 != 6 && Unknown290 != 9 && Unknown290 != 0xA;
    if (!safe) {
        tAIUnknownWipeOut wipeOut;
        wipeOut.Unknown00 = Unknown140;
        wipeOut.Unknown10 = !Unknown150;
        wipeOut.Velocity = Unknown2A0;
        wipeOut.Unknown30 = Unknown2A0 * Unknown150;
        func_00107A40(Unknown140, Unknown150, Unknown2A0);
        func_0010A088(reinterpret_cast<const tRiderFrame*>(&wipeOut));
        func_00107CB0(getScoring()->func_00137A48(false));
        return;
    }

    // Close to the surface the board turns to lie along it.
    t4Vector target = !(Unknown2A0 + t4Vector(0.0f, 0.0f, Unknown2A0.Vector.Z * 0.5f, 0.0f));
    t4Vector axis = target % Unknown1A0;
    float tilt = ~axis;
    if (tilt > 1e-05f) {
        axis /= tilt;
        if (0.99999f < tilt) {
            tilt = 0.99999f;
        }
        func_001129E8(axis, -EA::Math::fASin(tilt) * 0.23333861f);
    }

    // The board chatters with speed, lean and braking.
    float shake = EA::Math::fAbs(lean) + EA::Math::fAbs(Unknown1FC.X) + 0.1f;
    float chatter = Unknown160 * 0.00036000003f;
    if (chatter > 1.0f) {
        chatter = 1.0f;
    }
    float amount = chatter * shake;
    Unknown08 += amount * 2.65f;
    if (Unknown08 >= 6.2831855f) {
        Unknown08 -= 6.2831855f;
    }
    Unknown1CC = amount * 7.5f * func_00218328(Unknown08);
    func_00110148(this);
    func_0010F4D8(this);
}
#endif

INCLUDE_ASM("_Unknown/tu_0013F678", loseFocus__13cGroundMotioni);
#ifdef SKIP_ASM
void cGroundMotion::loseFocus(int next)
{
    Unknown1CC = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0013F678", writeToReplayFrame__13cGroundMotionP14cBxReplayFrame);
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

INCLUDE_ASM("_Unknown/tu_0013F678", readFromReplayFrame__13cGroundMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cGroundMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cGroundMotionState*>(this)), sizeof(cGroundMotionState));
    ASSERT(cGroundMotionState::StateSize == sizeof(cGroundMotionState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0013F678", _GLOBAL_$I$getSnowForce__13cGroundMotionPC12tAIUnknown24fff);


INCLUDE_ASM("_Unknown/tu_0013F678", resolve__13cStaticMotion);
