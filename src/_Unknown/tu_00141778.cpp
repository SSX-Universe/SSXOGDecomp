#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "sound/bxaudio.h"
#include "math/quat.h"
#include "object/scriptnode.h"
#include "object/objunknown346488.h"
#include "object/railmannode.h"
#include "intersect/worldboarder.h"
#include "intersect/worldline.h"
#include "math/eamath.h"
#include "ui/overlaycolours.h"
#include "bxassert.h"
#include "ai/riderplayer.h"
#include "intersect/bxtree.h"
#include "_Unknown/tu_00257DC0.h"
#include "math/matrix3.h"
#include "object/broadphasebox.h"
#include "_Unknown/tu_00221A08.h"
#include "main/game.h"
#include "bx/appman.h"

#ifdef SKIP_ASM

t4Vector func_00128A18(const t4Vector& direction, const t4Vector& other);
tquat func_00250A48(const tquat& from, const tquat& to, float amount);
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's gainFocus__14cWipeOutMotioni (_Unknown/tu_0010C198): no function of this game is paired with it
#ifdef SKIP_ASM
void cWipeOutMotion::gainFocus(int previous)
{
    func_00142F28();
    Unknown1B4 = Unknown464->Unknown40 && Unknown420 == 2;
    float heading = Unknown1B4 ? 3.1415927f : 0.0f;
    Unknown46C0.setHeadingOffset(heading);
    Unknown46C0.setUnknown014(Unknown1B4);
    Unknown46C0.func_0015F050();
    cWipeoutMotionState::Unknown08 = 0.0f;
    cWipeoutMotionState::Unknown0C = 0.0f;
    cWipeoutMotionState::Unknown10 = 0.0f;
    Unknown310 = Unknown290;
    Unknown290 = 10;
    Unknown1DC = 0;
    func_00144DF0();
    cBoarder* rider = this;
    rider->Unknown208.RateSlide(0.0f, 2.0f);
    rider->Unknown1FC.RateSlide(0.0f, 2.0f);
    rider->Unknown214.RateSlide(0.0f, 2.0f);
    rider->Unknown268.RateSlide(0.0f, 2.0f);
    rider->Unknown244.RateSlide(0.0f, 2.0f);
    rider->Unknown1F0.RateSlide(0.0f, 2.0f);
    D_00343050->func_00218318(rider);
}
#endif
#endif
#endif

#ifdef SKIP_ASM
void func_0020B318(const cBoarderSphereTree* spheres, float& mass, t4Vector& center, float* inertia);
t4Vector func_00112510(const t4Vector& v, const t4Vector& fallback);

// What a hit is made of here (tCollideInfo's four vectors, position, direction, reflection and speed).
// Descriptive name: the dot product in line.
static inline float dot3(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}

static inline const tAIUnknown24* getSurface(const cAIUnknown24* table, int surface)
{
    ASSERT(static_cast<unsigned int>(surface) < 0x12);
    return &table->Unknown000[surface];
}
tquat func_00217F58(const tquat& from, const tquat& to, float amount);

// The inverse rotation in line, the form this game's tquat::xform has (math/quat.h's invxform calls out of line).
static inline t4Vector unrotate(const tquat& q, const t4Vector& v)
{
    ASSERT(v.Vector.W == 0.0f);
    const t3Vector& axis = q.imaginary();
    const t3Vector& p = reinterpret_cast<const t3Vector&>(v);
    t3Vector cross = axis % p;
    t3Vector cross2 = axis % cross;
    return t4Vector(p - (q.W + q.W) * cross + 2.0f * cross2, 0.0f);
}

extern "C" unsigned int func_001503F8(cUnknown151980* player);
// One entry of the animation banks' table (_Unknown/tu_00145CC8.h, which doesn't go with ai/asyncbigfile.h).
class tUnknownAnimEntry {
public:
    char* func_001466F8(int index);

    char Unknown00[0x10];
};
extern tUnknownAnimEntry D_002795B8[];

extern int D_0031D314; // the spheres to test while he lies
void func_00122E10(tInstanceRecord* inst, tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
// tIntersectInfo as this function copies it: the instance is a 4-byte reference, copied unaligned.
struct tWipeOutContact {
    int HitType;
    t4Vector Ipos;
    t4Vector Inorm;
    void* SphTree;
    int Stype;
    tInstanceId Inst;
};

extern int D_0031D310;
// Descriptive name: surfaces 6, 9 and 10 can't be got up on.
static inline bool isSafeSurface(int type)
{
    return type != 6 && type != 9 && type != 0xA;
}

// Descriptive name.
static inline bool isClipType(int clip, int type) { return D_002AC2C0[clip].Unknown04 == type; }

struct tWipeOutHit {
    t4Vector Pos;
    t4Vector Direct;
    t4Vector Reflect;
    float Vel;
};

// The part of the rider's model object that the body's centre is worked out from (descriptive name).
struct tRiderRootView {
    char Unknown0000[0x472C];
    t3Vector Unknown472C;
    char Unknown4738[4];
    float Unknown473C;
};
#endif

#ifdef SKIP_ASM
t4Vector& func_0012F278(t4Vector& a, const t4Vector& b);
#endif

INCLUDE_ASM("_Unknown/tu_00141778", gainFocus__14cWipeOutMotioni);
#ifdef SKIP_ASM
void cWipeOutMotion::gainFocus(int previous)
{
    func_00142F28();
    reinterpret_cast<cUnknown151980*>(Unknown6CF4)->func_slot1();
    if (reinterpret_cast<tRiderEntryView*>(Unknown464)->Unknown28 && Unknown420 == 2) {
        reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown0C = 1;
        reinterpret_cast<cUnknown151980*>(Unknown6CF4)->setHeadingOffset(3.1415927f);
        Unknown1B4 = 1;
    } else {
        reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown0C = 0;
        reinterpret_cast<cUnknown151980*>(Unknown6CF4)->setHeadingOffset(0.0f);
        Unknown1B4 = 0;
    }
    cWipeoutMotionState::Unknown08 = 0.0f;
    cWipeoutMotionState::Unknown0C = 0.0f;
    cWipeoutMotionState::Unknown10 = 0.0f;
    Unknown290 = 0xA;
    Unknown1DC = 0;
    func_00144DF0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", resolve__14cWipeOutMotion);
#ifdef SKIP_ASM
// 99.3% (4 bytes long): retail keeps `this` in s0 and the clip's id in s1, ours the other way round, and the address
// of `side` in a register differs.
// Lets the rider fall, or slide on his back or belly, until he can get up.
void cWipeOutMotion::resolve()
{
    float time = Unknown12C * (1.0f / 60.0f);
    int animation = reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08;
    cWipeoutMotionState::Unknown0C += time;
    if (animation == 0x79 || animation == 0x7A) {
        cWipeoutMotionState::Unknown10 += time;
        const tAIUnknown24* surface = getSurface(D_002852F8.getGame()->Unknown24, Unknown290);
        float along = Unknown2A0.Vector.Z * surface->Unknown00;
        t4Vector accel(Unknown2A0.Vector.X * along, Unknown2A0.Vector.Y * along, along - surface->Unknown00, 0.0f);
        Unknown140 += Unknown150 * (1.0f / 60.0f);
        Unknown150 += accel * (1.0f / 60.0f);
        Unknown150 *= 0.98333335f;
        float offset = bracket(-8.333333f, Unknown1BC + Unknown294, 8.333333f);
        Unknown140 -= Unknown2A0 * offset;
        Unknown1BC -= offset;
        Unknown150 -= Unknown2A0 * (Unknown150 * Unknown2A0);
        Unknown160 = ~Unknown150;
        if (!func_001450F8() || Unknown2A0.Vector.Z < 0.3f || !isSafeSurface(Unknown290)) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x7B, 0, 5);
            WipeOut.Unknown00 = Unknown140;
            WipeOut.Unknown10 = Unknown2A0;
            WipeOut.Velocity = Unknown2A0;
            WipeOut.Unknown30 = Unknown160;
            func_00142F28();
        }
        t4Vector side = Unknown2A0 % Unknown180;
        if (animation == 0x7A) {
            side = -side;
        }
        float sine = ~side;
        if (sine > 0.00001f) {
            side /= sine;
            if (sine > 0.99999f) {
                sine = 0.99999f;
            }
            func_001129E8(side, -EA::Math::fASin(sine) * (1.0f / 12.0f));
        }
        float slow = cWipeoutMotionState::Unknown10 * 694.4444f + 833.3333f;
        slow = 2222.2222f < slow ? 2222.2222f : slow;
        if (sine < 0.1f && Unknown160 < slow && EA::Math::fAbs(Unknown180 * Unknown2A0) > 0.9f && func_001125E8()) {
            func_001446B8();
            return;
        }
        Unknown470.setSphMask(D_0031D310);
        func_0010F4D8();
        func_00110940();
        Unknown470.setSphMask(0xFFFFFFFF);
    } else {
        bool damped = true;
        t4Vector push;
        float height = (Unknown294 + 10.0f) * 0.5f * (Unknown2A0.Vector.Z < 0.0f ? 0.0f : Unknown2A0.Vector.Z);
        if (height <= 0.0f) {
            height = 0.0f;
        } else {
            push = Unknown2A0 * height;
            func_00110EA8(push);
        }
        tIntersectInfo info;
        func_001430F8(time, &info);
        if (height > 0.0f) {
            func_00110EA8(-push);
        }
        bool grounded = func_001450F8();
        Unknown2E0 = info.HitType;
        if (info.HitType != static_cast<tUnknown2E0>(3)) {
            if (!grounded || info.Inorm.Vector.Z > Unknown2A0.Vector.Z) {
                Unknown2A0 = info.Inorm;
            }
            ASSERT(static_cast<unsigned int>(info.Stype) < 0x12);
            if (info.HitType == static_cast<tUnknown2E0>(0) || info.HitType == static_cast<tUnknown2E0>(2)) {
                Unknown290 = info.Stype;
            } else {
                Unknown290 = 0xA;
            }
            if ((cWipeoutMotionState::Unknown10 == 0.0f && animation == 0x7C) || animation == 0x7B ||
                animation == 0x7D) {
                func_00144DF0();
                Unknown57B0.func_0010E618();
            }
            cWipeoutMotionState::Unknown08 = 0.0f;
            cWipeoutMotionState::Unknown10 += time;
        } else {
            if (cWipeoutMotionState::Unknown08 > 0.1f) {
                if (animation == 0x7C) {
                    func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x7D, 0, 5);
                    Unknown57B0.func_0010E260();
                } else {
                    Unknown57B0.func_0010E5E8();
                }
                if (Unknown57B0.getUnknown08() > 0.1f && isSafeSurface(Unknown57B0.getUnknown40())) {
                    cAirPredictor& predictor = Unknown57B0;
                    const t4Vector& landing = predictor.Unknown20;
                    const t4Vector& normal = predictor.Unknown30;
                    float facing = Unknown1A0 * normal;
                    if (EA::Math::fAbs(cWipeoutMotionState::Unknown14) < 0.5f &&
                        EA::Math::fAbs(cWipeoutMotionState::Unknown18) < 0.5f) {
                        t4Vector ahead = !(landing - normal * (landing * normal));
                        float turn = Unknown180 * ahead;
                        t4Vector torque = time * 250951.34f * Unknown70.getM() * (Unknown1A0 % normal);
                        if (turn > 0.0f) {
                            torque += time * 125475.67f * Unknown70.getM() * (Unknown180 % ahead);
                        } else {
                            torque += time * -125475.67f * Unknown70.getM() * (Unknown180 % ahead);
                        }
                        Unknown70.setL((1.0f - time * 3.3475056f) * Unknown70.getL() + torque);
                        damped = false;
                        float spin = ~Unknown70.getW();
                        if (facing > 0.9f && spin < 4.0f) {
                            Unknown1F0.clear();
                            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x53, 0, 5);
                            func_0010B340(1);
                            func_0010B330(0xD);
                            return;
                        }
                    }
                }
                cWipeoutMotionState::Unknown10 = 0.0f;
            } else if (!grounded) {
                cWipeoutMotionState::Unknown10 = 0.0f;
            } else {
                Unknown2E0 = static_cast<tUnknown2E0>(0);
                cWipeoutMotionState::Unknown10 += time;
            }
            cWipeoutMotionState::Unknown08 += time;
        }
        if (grounded && cWipeoutMotionState::Unknown10 > 0.25f && isSafeSurface(Unknown290)) {
            float up = Unknown180 * Unknown2A0;
            if (Unknown2A0.Vector.Z > 0.34906584f) {
                if (up > 0.75f) {
                    func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x79, 0, 5);
                } else if (up < -0.75f) {
                    func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x7A, 0, 5);
                } else {
                    t4Vector torque = Unknown180 % Unknown2A0;
                    torque *= time * (up < 0.0f ? -400000.0f : 400000.0f) * Unknown70.getM();
                    Unknown70.setL(Unknown70.getL() + torque);
                }
            }
        }
        if (cWipeoutMotionState::Unknown0C > 0.5f && cWipeoutMotionState::Unknown10 > 0.1f &&
            isSafeSurface(Unknown290) && ~Unknown70.getW() < 7.0f && Unknown2A0.Vector.Z > 0.34906584f) {
            t4Vector toPath = !(Unknown360 - Unknown140);
            if (EA::Math::fAbs(toPath * Unknown180) > 0.8f && Unknown1A0 * Unknown2A0 > 0.85f && func_001125E8() &&
                isSafeSurface(Unknown290)) {
                if (isClipType(reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08, 0x11)) {
                    func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x90, 0, 5);
                } else {
                    func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x91, 0, 5);
                }
                func_0010B340(2);
                func_0010B330(3);
                return;
            }
        }
        t4Vector torque = time * 75285.4f * Unknown70.getM() * cWipeoutMotionState::Unknown14 * Unknown190;
        torque += time * -125475.67f * Unknown70.getM() * cWipeoutMotionState::Unknown18 * Unknown180;
        if (damped) {
            Unknown70.setL((1.0f - time * 3.3475056f) * Unknown70.getL() + torque);
        } else {
            Unknown70.setL(Unknown70.getL() + torque);
        }
        if (cWipeoutMotionState::Unknown10 >= 3.0f || cWipeoutMotionState::Unknown0C > 7.0f) {
            if (Unknown418 >= 0) {
                if (Unknown180 * Unknown2A0 > 0.0f) {
                    func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x79, 0, 5);
                } else {
                    func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x7A, 0, 5);
                }
                func_001446B8();
                return;
            }
            Unknown2E4 = 1000000.0f;
        }
    }
    ASSERT(isClipType(reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08, 0x12) ||
           isClipType(reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08, 0x11));
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's loseFocus__14cWipeOutMotioni (_Unknown/tu_0010C198): no function of this game is paired with it
#ifdef SKIP_ASM
void cWipeOutMotion::loseFocus(int next)
{
    D_00343050->WipeoutSlideEnd(this);
    if (next != 6) {
        D_00343050->func_00218B68(this);
    }
    func_0010DB80();
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_00141778", loseFocus__14cWipeOutMotioni);
#ifdef SKIP_ASM
void cWipeOutMotion::loseFocus(int next)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", func_00142BE8__14cWipeOutMotion);
#ifdef SKIP_ASM
// 97.5%: same size; the inversion's loads and multiplications are ordered differently.
// Gives the body the rider's mass and inertia, and returns the centre of them.
t4Vector cWipeOutMotion::func_00142BE8()
{
    t4Vector centre;
    t3Matrix moi;
    float mass;
    func_0020B318(&Unknown470, mass, centre, moi.M[0]);
    moi *= 1.2f;
    t3Matrix inverse;
    inverse = moi;
    inverse.invert();
    Unknown70.setM(mass);
    Unknown70.setInvMOI(inverse * 0.8f);
    Unknown70.updateImplicit();
    return centre;
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", func_00142F28__14cWipeOutMotion);
#ifdef SKIP_ASM
// Starts the body off where the rider is, moving as he does, and turns the wipe-out's hit round.
void cWipeOutMotion::func_00142F28()
{
    tPose pose;
    // The centre has a name of its own, as in SSX Tricky.
    t4Vector centre = func_00142BE8();
    pose.Q = Unknown170;
    pose.P = centre;
    Unknown70.Pose = pose;
    Unknown70.setV(Unknown150);
    Unknown70.setW(t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
    WipeOut.Velocity *= -1.0f;
    Unknown2F0 = WipeOut.Velocity;
    if (Unknown70.pointVelocity(WipeOut.Unknown00) * WipeOut.Velocity < 0.0f) {
        Unknown70.rigidImpact(0.15f, 0.0f, WipeOut.Unknown00, WipeOut.Velocity);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", func_001430F8__14cWipeOutMotionfP14tIntersectInfo);
#ifdef SKIP_ASM
// Moves the body on by a time: gravity, damping and (early on) a pull towards the path, then puts the rider on it.
void cWipeOutMotion::func_001430F8(float time, tIntersectInfo* info)
{
    t4Vector centre = func_00142BE8();
    float damping = 0.5f;
    t4Vector force = t4Vector(0.0f, 0.0f, -1900.8359f / Unknown70.getInvM(), 0.0f) - damping * Unknown70.getP();
    t4Vector torque = t4Vector(0.0f, 0.0f, 0.0f, 0.0f) - damping * Unknown70.getL();
    if (cWipeoutMotionState::Unknown08 < 0.15f) {
        t4Vector toPath = Unknown350 - centre;
        toPath = !(toPath - Unknown2A0 * (toPath * Unknown2A0));
        force += 600.0f / Unknown70.getInvM() * toPath;
    }
    Unknown70.stepMotion(time, force, torque);
    Unknown70.updateImplicit();
    func_001435F0(time, info);
    t4Vector offset =
        unrotate(Unknown170, t4Vector(centre.Vector.X, centre.Vector.Y, centre.Vector.Z, 1.0f) - Unknown140);
    Unknown170 = Unknown70.Pose.Q;
    Unknown140 = Unknown70.Pose.P - Unknown170.xform(offset);
    Unknown150 = Unknown70.Vel;
    Unknown160 = ~Unknown150;
    func_00112BD8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", func_001435F0__14cWipeOutMotionfP14tIntersectInfo);
#ifdef SKIP_ASM
// 99.5%: 4 bytes shorter; only where the friction argument of the last impact is loaded differs.
// Moves the body out of the ground and off the instances and riders it hits.
void cWipeOutMotion::func_001435F0(float time, tIntersectInfo* result)
{
    Unknown470.setSphMask(D_0031D314);
    result->HitType = static_cast<tUnknown2E0>(3);
    tWipeOutContact info;
    cWorldBoarder world(&Unknown470, false);
    float depth = func_0021E000(&D_00299CC8, &world, reinterpret_cast<tIntersectInfo*>(&info), 0);
    if (depth > 0.0f) {
        t4Vector push = depth * info.Inorm;
        Unknown70.func_0012F0D0(push);
        Unknown470.ApplyOffset(push);
        t4Vector velocity = Unknown70.pointVelocity(info.Ipos);
        if (velocity * info.Inorm < 0.0f) {
            func_001100D8(info.Inorm);
            func_00107A40(info.Ipos, Unknown70.Vel, info.Inorm);
            float steep = EA::Math::fAbs(info.Inorm.Vector.Z);
            float elastic = 0.8f - steep * 0.7f;
            float friction = steep * 0.15f;
            if (~Unknown70.Vel < 100.0f) {
                elastic = friction = 0.0f;
            }
            Unknown70.rigidImpact(elastic, friction, info.Ipos, info.Inorm);
            Unknown70.setP(0.95f * Unknown70.getP());
            Unknown70.setL(0.95f * Unknown70.getL());
            *reinterpret_cast<tWipeOutContact*>(result) = info;
        }
        t4Vector normal = info.Inorm;
        world.setUnknown2E0(normal);
        depth = func_0021E000(&D_00299CC8, &world, reinterpret_cast<tIntersectInfo*>(&info), 0);
        if (depth > 0.0f) {
            float along = info.Inorm * normal;
            if (along < 0.0f) {
                info.Inorm = !(info.Inorm - along * normal);
            }
            t4Vector push = depth * info.Inorm;
            Unknown70.func_0012F0D0(push);
            Unknown470.ApplyOffset(push);
            t4Vector velocity = Unknown70.pointVelocity(info.Ipos);
            if (velocity * info.Inorm < 0.0f) {
                func_001100D8(info.Inorm);
                float steep = EA::Math::fAbs(info.Inorm.Vector.Z);
                float elastic = 0.8f - steep * 0.7f;
                float friction = steep * 0.15f;
                if (~Unknown70.Vel < 100.0f) {
                    elastic = friction = 0.0f;
                }
                Unknown70.rigidImpact(elastic, friction, info.Ipos, info.Inorm);
                Unknown70.setP(0.95f * Unknown70.getP());
                Unknown70.setL(0.95f * Unknown70.getL());
                *reinterpret_cast<tWipeOutContact*>(result) = info;
            }
        }
    }
    world.setUnknown2F0(1);
    depth = func_0021E828(&D_00299CC8, &world, reinterpret_cast<tIntersectInfo*>(&info));
    if (depth > 0.0f) {
        info.Inorm = !(info.Inorm - info.Inorm * Unknown2A0 * Unknown2A0);
        tInstanceRecord* inst = func_002237F8(&D_00299CC8, info.Inst);
        if (inst->m_iFlags & 0x80) {
            t4Vector push = depth * info.Inorm;
            Unknown70.func_0012F0D0(push);
            Unknown470.ApplyOffset(push);
        }
        if (Unknown70.pointVelocity(info.Ipos) * info.Inorm < 0.0f) {
            tWipeOutHit collide;
            collide.Pos = info.Ipos;
            collide.Direct = !Unknown70.Vel;
            collide.Reflect = info.Inorm;
            collide.Vel = ~Unknown70.Vel;
            func_00122E10(inst, reinterpret_cast<tScriptRider*>(static_cast<cBoarder*>(this)),
                          reinterpret_cast<const tScriptPose*>(&collide), reinterpret_cast<const tScriptPose*>(&info));
            if (inst->m_iFlags & 0x80) {
                func_001100D8(info.Inorm);
                Unknown70.rigidImpact(0.5f, 0.0f, info.Ipos, info.Inorm);
            }
            D_002C56E8->func_001FEDD0(this, inst);
        }
    }
    for (cBroadPhasePair* pair = Unknown700.Pairs; pair; pair = pair->Next[pair->func_00111098(&Unknown700)]) {
        ASSERT(&Unknown700 == pair->Boxes[0] || &Unknown700 == pair->Boxes[1]);
        int other = !pair->func_00111098(&Unknown700);
        cBxSortObjNode* node = pair->Boxes[other]->Owner;
        switch (node->ObjNodeType) {
        case 0:
            func_00144240(static_cast<cRollerNode*>(node));
            break;
        case 0x1A:
            func_00144090(static_cast<cBoarderHandler*>(node));
            break;
        }
    }
    Unknown470.setSphMask(0xFFFFFFFF);
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", func_00144090__14cWipeOutMotionP8cBoarder);
#ifdef SKIP_ASM
void cWipeOutMotion::func_00144090(cBoarder* other)
{
}
#endif
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cWipeOutMotion::func_00144090(cBoarder* rider)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", func_00144098__14cWipeOutMotionP15cControllerNode);
#ifdef SKIP_ASM
// The body against an object that a controller node drives.
void cWipeOutMotion::func_00144098(cControllerNode* node)
{
    tIntersectInfo info;
    cWorldBoarder world(&Unknown470, true);
    if (node->func_001223C8(&world, &info) > 0.0f) {
        float speed = Unknown70.pointVelocity(info.Ipos) * info.Inorm;
        if (speed < 0.0f) {
            Unknown70.rigidImpact(0.9f, 0.0f, info.Ipos, info.Inorm);
            if (node->func_00122CA0()) {
                tWipeOutHit collide;
                collide.Pos = info.Ipos;
                collide.Direct = info.Inorm;
                collide.Reflect = info.Inorm;
                collide.Vel = ~Unknown70.Vel;
                node->func_00122C40(reinterpret_cast<const tCollideInfo*>(&collide),
                                    reinterpret_cast<const tCollideInfo*>(&info));
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", func_00144240__14cWipeOutMotionP11cRollerNode);
#ifdef SKIP_ASM
// The body against a roller: both bounce off, and the roller is set off.
void cWipeOutMotion::func_00144240(cRollerNode* roller)
{
    t4Vector normal;
    t4Vector point;
    if (roller->Unknown150.IsRiderTreeCollision(&Unknown470, normal, point)) {
        t4Vector direction = !normal;
        t4Vector mine = Unknown70.pointVelocity(point);
        t4Vector its = roller->pointVelocity(point);
        float speed = (mine - its) * direction;
        if (speed < 0.0f) {
            t4Vector r1 = point - Unknown70.Pose.P;
            t4Vector r2 = point - roller->Pose.P;
            float mine2 = dot3(asVector3(direction), (Unknown70.getInvMOI() * asVector3(r1 % direction)) % asVector3(r1));
            float its2 = dot3(asVector3(direction), (roller->getInvMOI() * asVector3(r2 % direction)) % asVector3(r2));
            t4Vector impulse = speed * -1.5f / (Unknown70.getInvM() + roller->getInvM() + mine2 + its2) * direction;
            Unknown70.applyImpulse(r1, impulse);
            roller->applyImpulse(r2, -impulse);
            roller->func_001261F8(0);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", func_001446B8__14cWipeOutMotion);
#ifdef SKIP_ASM
// Starts the animation for getting up. It depends on how he lies to the point he is to face; the rotation and the
// place are changed so that he doesn't jump.
void cWipeOutMotion::func_001446B8()
{
    const float limit = 0.70710677f;
    const tRiderRootView* root = reinterpret_cast<const tRiderRootView*>(static_cast<cBoarder*>(this));
    t4Vector pivot(root->Unknown473C * root->Unknown472C, 0.0f);
    t4Vector before = Unknown170.xform(pivot);
    t4Vector ahead = !(Unknown360 - Unknown140);
    float side = Unknown1A0 * ahead;
    float front = Unknown190 * ahead;
    if (reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08 == 0x7A) {
        func_001129E8(Unknown190, 1.5707964f);
        if (side > limit) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x8E, 0, 5);
        } else if (front > limit) {
            if (reinterpret_cast<tRiderEntryView*>(Unknown464)->Unknown28 && Unknown420 == 2) {
                func_001129E8(Unknown1A0, 1.5707964f);
                reinterpret_cast<cUnknown151980*>(Unknown6CF4)->setHeadingOffset(0.0f);
                Unknown1B4 = 0;
            } else {
                func_001129E8(Unknown1A0, -1.5707964f);
                reinterpret_cast<cUnknown151980*>(Unknown6CF4)->setHeadingOffset(3.1415927f);
                Unknown1B4 = 1;
            }
            if (Unknown420 == 2) {
                func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x93, 0, 5);
            } else {
                reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown0C = 1;
                func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x8F, 0, 5);
            }
        } else if (side < -limit) {
            func_001129E8(Unknown1A0, 3.1415927f);
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x8D, 0, 5);
        } else {
            if (reinterpret_cast<tRiderEntryView*>(Unknown464)->Unknown28 && Unknown420 == 2) {
                func_001129E8(Unknown1A0, -1.5707964f);
            } else {
                func_001129E8(Unknown1A0, 1.5707964f);
            }
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x8F, 0, 5);
        }
    } else {
        func_001129E8(Unknown190, -1.5707964f);
        if (side > limit) {
            func_001129E8(Unknown1A0, 3.1415927f);
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x8A, 0, 5);
        } else if (front > limit) {
            if (reinterpret_cast<tRiderEntryView*>(Unknown464)->Unknown28 && Unknown420 == 2) {
                func_001129E8(Unknown1A0, 1.5707964f);
                reinterpret_cast<cUnknown151980*>(Unknown6CF4)->setHeadingOffset(0.0f);
                Unknown1B4 = 0;
            } else {
                func_001129E8(Unknown1A0, -1.5707964f);
                reinterpret_cast<cUnknown151980*>(Unknown6CF4)->setHeadingOffset(3.1415927f);
                Unknown1B4 = 1;
            }
            if (Unknown420 == 2) {
                func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x92, 0, 5);
            } else {
                reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown0C = 1;
                func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x8C, 0, 5);
            }
        } else if (side < -limit) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x8B, 0, 5);
        } else {
            if (reinterpret_cast<tRiderEntryView*>(Unknown464)->Unknown28 && Unknown420 == 2) {
                func_001129E8(Unknown1A0, -1.5707964f);
            } else {
                func_001129E8(Unknown1A0, 1.5707964f);
            }
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x8C, 0, 5);
        }
    }
    unsigned int clip = func_001503F8(reinterpret_cast<cUnknown151980*>(Unknown6CF4));
    tUnknownAnimEntry* bank = D_002795B8 + (clip & 0x3F);
    t4Vector moved(*reinterpret_cast<const t3Vector*>(bank->func_001466F8((clip & 0xFFFF) >> 6)), 0.0f);
    t4Vector after = Unknown170.xform(moved);
    Unknown140 += before - after;
    func_0010B340(6);
    func_0010B330(0x15);
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", func_00144DF0__14cWipeOutMotion);
#ifdef SKIP_ASM
// Starts the animation for the way he falls, by which way up he meets the ground.
void cWipeOutMotion::func_00144DF0()
{
    bool lying = D_002AC2C0[reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08].Unknown04 == 0x11;
    float along = Unknown1A0 * Unknown2A0;
    if (along < -0.7f) {
        if (lying) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x81, 0, 5);
        } else {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x87, 0, 5);
        }
        return;
    }
    if (along > 0.7f) {
        if (lying) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x80, 0, 5);
        } else {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x86, 0, 5);
        }
        return;
    }
    along = Unknown190 * Unknown2A0;
    if (along > 0.7f) {
        if (lying) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x82, 0, 5);
        } else {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x88, 0, 5);
        }
        return;
    }
    if (along < -0.7f) {
        if (lying) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x83, 0, 5);
        } else {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x89, 0, 5);
        }
        return;
    }
    along = Unknown180 * Unknown2A0;
    if (along > 0.0f) {
        if (lying) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x7E, 0, 5);
        } else {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x84, 0, 5);
        }
    } else {
        if (lying) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x7F, 0, 5);
        } else {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x85, 0, 5);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", func_00145020__14cWipeOutMotionPC12tAIUnknown24ff);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
extern float D_0031D304;

// The snow's push on the body at a depth, like cGroundMotion::getSnowForce.
float cWipeOutMotion::func_00145020(const tAIUnknown24* surface, float depth, float depthSpeed)
{
    float force;
    if (depth > 0.0f) {
        force = -(surface->Unknown00 / D_0031D304) * depth;
        if (depthSpeed > 0.0f) {
            force += -surface->Unknown24 * depthSpeed;
        }
    } else if (depth > -Unknown294) {
        force = -surface->Unknown00 * depth / Unknown294;
        force += -surface->Unknown24 * depthSpeed;
    } else {
        force = surface->Unknown00 * (1.0f - (depth + Unknown294) / (Unknown298 - Unknown294));
        if (depthSpeed < 0.0f) {
            force += -depthSpeed * 60.0f;
        } else {
            force += -surface->Unknown24 * depthSpeed;
        }
    }
    return force;
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", func_001450F8__14cWipeOutMotion);
#ifdef SKIP_ASM
// Looks for the ground under the body, 400 either way along the old normal.
bool cWipeOutMotion::func_001450F8()
{
    tIntersectInfo info;
    t4Vector reach = 400.0f * Unknown2A0;
    const tRiderRootView* root = reinterpret_cast<const tRiderRootView*>(static_cast<cBoarder*>(this));
    t4Vector offset = Unknown170.xform(t4Vector(root->Unknown473C * root->Unknown472C, 0.0f));
    t4Vector centre = Unknown140 + offset - offset * Unknown2A0 * Unknown2A0;
    cWorldLine line(centre - reach, centre + reach, 0.5f, kIntPrecision_Med);
    if (func_0021E000(&D_00299CC8, &line, &info, 0) < 0.0f) {
        Unknown2A0 = t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
        Unknown320 = !(Unknown1A0 - Unknown1A0 * Unknown2A0 * Unknown2A0);
        Unknown2B0 = Unknown1A0;
        Unknown2E0 = static_cast<tUnknown2E0>(3);
        return false;
    } else {
        ASSERT(static_cast<unsigned int>(info.Stype) < 0x12);
        Unknown290 = info.Stype;
        Unknown2E0 = info.HitType;
        Unknown2A0 = info.Inorm;
        Unknown320 = !(Unknown1A0 - Unknown1A0 * Unknown2A0 * Unknown2A0);
        Unknown1BC = (Unknown140 - info.Ipos) * Unknown2A0;
        Unknown2B0 = func_00112510(Unknown2A0, Unknown1A0);
        Unknown2D0 = info.Ipos;
        return true;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", writeToReplayFrame__14cWipeOutMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cWipeOutMotion::writeToReplayFrame(cBxReplayFrame* frame)
{
    cWipeoutMotionState& state = *this;
    state.StateMarker = 0xDEADBF25;
    state.StateSize = sizeof(cWipeoutMotionState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cWipeoutMotionState));
    Unknown70.writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", readFromReplayFrame__14cWipeOutMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cWipeOutMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    cWipeoutMotionState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cWipeoutMotionState));
    ASSERT(state.StateSize == sizeof(cWipeoutMotionState));
    Unknown70.readFromReplayFrame(frame);
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", gainFocus__21cWipeOutRecoverMotioni);
#ifdef SKIP_ASM
void cWipeOutRecoverMotion::gainFocus(int previous)
{
    func_001125E8();
    cWipeOutRecoverMotionState::Unknown08 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", loseFocus__21cWipeOutRecoverMotioni);
#ifdef SKIP_ASM
void cWipeOutRecoverMotion::loseFocus(int next)
{
    func_001125E8();
    cWipeOutRecoverMotionState::Unknown08 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", resolve__21cWipeOutRecoverMotion);
#ifdef SKIP_ASM
// 90.7% (8 bytes long): the clamp branches the other way, and 0.0 and 1.0 sit in saved float registers.
// Lets the rider slide on the ground while he gets up, and turns him to face down the course.
void cWipeOutRecoverMotion::resolve()
{
    const tAIUnknown24* surface = getSurface(D_002852F8.getGame()->Unknown24, Unknown290);
    float along = Unknown2A0.Vector.Z * surface->Unknown00;
    t4Vector accel(Unknown2A0.Vector.X * along, Unknown2A0.Vector.Y * along, along - surface->Unknown00, 0.0f);
    Unknown140 += Unknown150 * (1.0f / 60.0f);
    Unknown150 += accel * (1.0f / 60.0f);
    Unknown150 *= 0.98333335f;
    Unknown160 = ~Unknown150;
    func_001125E8();
    float offset = bracket(-8.333333f, Unknown1BC + Unknown294, 8.333333f);
    Unknown140 -= Unknown2A0 * offset;
    Unknown1BC -= offset;
    Unknown150 -= Unknown2A0 * (Unknown150 * Unknown2A0);
    Unknown160 = ~Unknown150;
    tquat rotation;
    rotation.func_0010E158(1.0f, 0.0f, 0.0f, 0.0f);
    rotation.prerotateto(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), Unknown2A0);
    t4Vector ahead(0.0f, 1.0f, 0.0f, 0.0f);
    t4Vector facing = Unknown360 - Unknown140;
    facing = !(facing - Unknown2A0 * (facing * Unknown2A0));
    rotation.prerotateto(rotation.xform(ahead), facing);
    Unknown170 = func_00217F58(Unknown170, rotation, 1.0f / 12.0f);
    func_00112BD8();
    Unknown470.setSphMask(D_0031D310);
    func_0010F4D8();
    func_00110940();
    Unknown470.setSphMask(0xFFFFFFFF);
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", writeToReplayFrame__21cWipeOutRecoverMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cWipeOutRecoverMotion::writeToReplayFrame(cBxReplayFrame* frame)
{
    cWipeOutRecoverMotionState* state = this;
    state->StateSize = sizeof(cWipeOutRecoverMotionState);
    state->StateMarker = 0xDEADBF26;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cWipeOutRecoverMotionState));
}
#endif


INCLUDE_ASM("_Unknown/tu_00141778", readFromReplayFrame__21cWipeOutRecoverMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cWipeOutRecoverMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    cWipeOutRecoverMotionState* state = this;
    frame->read(reinterpret_cast<char*>(state), sizeof(cWipeOutRecoverMotionState));
    ASSERT(state->StateSize == sizeof(cWipeOutRecoverMotionState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", _GLOBAL_$I$gainFocus__14cWipeOutMotioni);


INCLUDE_ASM("_Unknown/tu_00141778", func_00145C18__10cRigidBodyRC8t4Vector);
#ifdef SKIP_ASM
void cRigidBody::func_00145C18(const t4Vector& offset)
{
    func_0012F1F8(Pose.P, offset);
}
#endif
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cRigidBody::func_00145C18(const t4Vector& offset)
{
    func_001108D0(Pose.P, offset);
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00110838__15cBroadPhasePairP14cBroadPhaseBox (_Unknown/tu_0010C198): no function of this game is paired with it
#ifdef SKIP_ASM
int cBroadPhasePair::func_00110838(cBroadPhaseBox* box)
{
    return Boxes[1] == box;
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_00141778", func_00145C20);
#ifdef SKIP_ASM
// 97.5%: retail keeps the flag in $a2 where ours has $a1, and adds the offset to $a0 in place.
// Which of the pair's two boxes the argument is (a header inline's copy; descriptive).
extern "C" int func_00145C20(cBroadPhaseBox** boxes, cBroadPhaseBox* box)
{
    int isSecond = boxes[1] == box;
    ASSERT(boxes[isSecond] == box);
    return isSecond;
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", func_00145C40);
#ifdef SKIP_ASM
// A header inline's copy, out of line: sets the four parts.
extern "C" tquat& func_00145C40(tquat& q, float w, float x, float y, float z)
{
    q.W = w;
    q.X = x;
    q.Y = y;
    q.Z = z;
    return q;
}
#endif


INCLUDE_ASM("_Unknown/tu_00141778", func_00145C58);
#ifdef SKIP_ASM
// A header inline's copy, out of line: an empty constructor.
extern "C" void* func_00145C58(void* self)
{
    return self;
}
#endif


INCLUDE_ASM("_Unknown/tu_00141778", func_00145C60);
#ifdef SKIP_ASM
// A header inline's copy, out of line.
extern "C" t4Vector func_00145C60(const t4Vector& a, float scale)
{
    return a * scale;
}
#endif


INCLUDE_ASM("_Unknown/tu_00141778", func_00145C90);
#ifdef SKIP_ASM
// A header inline's copy, out of line: an empty constructor.
extern "C" void* func_00145C90(void* self)
{
    return self;
}
#endif


#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_001108D8__FR8t4VectorRC8t4Vector (_Unknown/tu_0010C198): no function of this game is paired with it
// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
unsigned int D_0031D310 = 0xFC3; // the spheres to test while he gets up
int D_0031D314 = 0x273C3;        // the spheres to test while he lies
#endif

INCLUDE_ASM("_Unknown/tu_00141778", func_00145C98);
#ifdef SKIP_ASM
extern "C" void func_00145C98(t4Vector& a, const t4Vector& b)
{
    ASSERT(b.w() == 0.0f);
    func_0012F278(a, b);
}
#endif

INCLUDE_ASM("_Unknown/tu_00141778", func_00145CB0);
#ifdef SKIP_ASM
// A header inline's copy, out of line.
extern "C" t4Vector& func_00145CB0(t4Vector& a, const t4Vector& b)
{
    return a += b;
}
#endif
