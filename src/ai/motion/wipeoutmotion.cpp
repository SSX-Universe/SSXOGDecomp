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
#include "world/coursedata.h"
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
    setupBody();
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
    Unknown1DC = kRSM_None;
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
void getMassProperties(const cBoarderSphereTree* spheres, float& mass, t4Vector& center, float* inertia);
t4Vector getDownHill(const t4Vector& v, const t4Vector& fallback);

// What a hit is made of here (tCollideInfo's four vectors, position, direction, reflection and speed).
// Descriptive name: the dot product in line.
static inline float dot3(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}

static inline const tSurfData* getSurface(const cSurfPropCache* table, int surface)
{
    ASSERT(static_cast<unsigned int>(surface) < 0x12);
    return &table->Unknown000[surface];
}
tquat slerp(const tquat& from, const tquat& to, float amount);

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
void onInstanceCollide(tInstanceRecord* inst, tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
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

INCLUDE_ASM("ai/motion/wipeoutmotion", gainFocus__14cWipeOutMotioni);
#ifdef SKIP_ASM
void cWipeOutMotion::gainFocus(int previous)
{
    setupBody();
    reinterpret_cast<cUnknown151980*>(Unknown6CF4)->func_slot1();
    if (reinterpret_cast<tRiderEntryView*>(Entry)->Unknown28 && BoardKind == 2) {
        reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown0C = 1;
        reinterpret_cast<cUnknown151980*>(Unknown6CF4)->setHeadingOffset(3.1415927f);
        IsRidingFakie = 1;
    } else {
        reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown0C = 0;
        reinterpret_cast<cUnknown151980*>(Unknown6CF4)->setHeadingOffset(0.0f);
        IsRidingFakie = 0;
    }
    cWipeoutMotionState::InAirSec = 0.0f;
    cWipeoutMotionState::WipeoutSec = 0.0f;
    cWipeoutMotionState::OnGroundSec = 0.0f;
    SurfaceType = 0xA;
    RailslideMode = kRSM_None;
    func_00144DF0();
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", resolve__14cWipeOutMotion);
#ifdef SKIP_ASM
// Lets the rider fall, or slide on his back or belly, until he can get up.
void cWipeOutMotion::resolve()
{
    float time = TimeWarp * (1.0f / 60.0f);
    int animation = reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08;
    cWipeoutMotionState::WipeoutSec += time;
    if (animation == 0x79 || animation == 0x7A) {
        cWipeoutMotionState::OnGroundSec += time;
        const tSurfData* surface = getSurface(D_002852F8.getGame()->SnowCache, SurfaceType);
        float along = GroundNormal.Vector.Z * surface->Gravity;
        t4Vector accel(GroundNormal.Vector.X * along, GroundNormal.Vector.Y * along, along - surface->Gravity, 0.0f);
        Position += Velocity * (1.0f / 60.0f);
        Velocity += accel * (1.0f / 60.0f);
        Velocity *= 0.98333335f;
        float offset = bracket(-8.333333f, SnowOffset + PowderDepth1G, 8.333333f);
        Position -= GroundNormal * offset;
        SnowOffset -= offset;
        Velocity -= GroundNormal * (Velocity * GroundNormal);
        Unknown160 = ~Velocity;
        if (!func_001450F8() || GroundNormal.Vector.Z < 0.3f || !isSafeSurface(SurfaceType)) {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x7B, 0, 5);
            WipeOut.Unknown00 = Position;
            WipeOut.Unknown10 = GroundNormal;
            WipeOut.Velocity = GroundNormal;
            WipeOut.Unknown30 = Unknown160;
            setupBody();
        }
        t4Vector side = GroundNormal % Forward;
        if (animation == 0x7A) {
            side = -side;
        }
        float sine = ~side;
        if (sine > 0.00001f) {
            side /= sine;
            if (sine > 0.99999f) {
                sine = 0.99999f;
            }
            float turn = -EA::Math::fASin(sine) * (1.0f / 12.0f);
            rotateOrientation(side, turn);
        }
        float slow = cWipeoutMotionState::OnGroundSec * 694.4444f + 833.3333f;
        slow = 2222.2222f < slow ? 2222.2222f : slow;
        if (sine < 0.1f && Unknown160 < slow && EA::Math::fAbs(Forward * GroundNormal) > 0.9f && updateGround()) {
            func_001446B8();
            return;
        }
        SphereTree.setSphMask(D_0031D310);
        checkObjectCollisions();
        checkTerrainCollision();
        SphereTree.setSphMask(0xFFFFFFFF);
    } else {
        bool damped = true;
        t4Vector push;
        float height = (PowderDepth1G + 10.0f) * 0.5f * (GroundNormal.Vector.Z < 0.0f ? 0.0f : GroundNormal.Vector.Z);
        if (height <= 0.0f) {
            height = 0.0f;
        } else {
            push = GroundNormal * height;
            func_00110EA8(push);
        }
        tIntersectInfo info;
        func_001430F8(time, &info);
        if (height > 0.0f) {
            func_00110EA8(-push);
        }
        bool grounded = func_001450F8();
        HitType = info.HitType;
        if (info.HitType != static_cast<tUnknown2E0>(3)) {
            if (!grounded || info.Inorm.Vector.Z > GroundNormal.Vector.Z) {
                GroundNormal = info.Inorm;
            }
            ASSERT(static_cast<unsigned int>(info.Stype) < 0x12);
            if (info.HitType == static_cast<tUnknown2E0>(0) || info.HitType == static_cast<tUnknown2E0>(2)) {
                SurfaceType = info.Stype;
            } else {
                SurfaceType = 0xA;
            }
            if ((cWipeoutMotionState::OnGroundSec == 0.0f && animation == 0x7C) || animation == 0x7B ||
                animation == 0x7D) {
                func_00144DF0();
                AirPredictor.land();
            }
            cWipeoutMotionState::InAirSec = 0.0f;
            cWipeoutMotionState::OnGroundSec += time;
        } else {
            if (cWipeoutMotionState::InAirSec > 0.1f) {
                if (animation == 0x7C) {
                    playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x7D, 0, 5);
                    AirPredictor.startLaunchIntoAir();
                } else {
                    AirPredictor.updateTimes();
                }
                if (AirPredictor.getUnknown08() > 0.1f && isSafeSurface(AirPredictor.getUnknown40())) {
                    cAirPredictor& predictor = AirPredictor;
                    const t4Vector& landing = predictor.GuessLandVelocity;
                    const t4Vector& normal = predictor.GuessLandNormal;
                    float facing = Up * normal;
                    if (EA::Math::fAbs(cWipeoutMotionState::InputFlip) < 0.5f &&
                        EA::Math::fAbs(cWipeoutMotionState::InputRoll) < 0.5f) {
                        t4Vector ahead = !(landing - normal * (landing * normal));
                        float turn = Forward * ahead;
                        t4Vector torque = time * 250951.34f * Body.getM() * (Up % normal);
                        if (turn > 0.0f) {
                            torque += time * 125475.67f * Body.getM() * (Forward % ahead);
                        } else {
                            torque += time * -125475.67f * Body.getM() * (Forward % ahead);
                        }
                        Body.setL((1.0f - time * 3.3475056f) * Body.getL() + torque);
                        damped = false;
                        float spin = ~Body.getW();
                        if (facing > 0.9f && spin < 4.0f) {
                            AirCycle.clear();
                            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x53, 0, 5);
                            setMotionState(MS_Air);
                            setControlState(0xD);
                            return;
                        }
                    }
                }
                cWipeoutMotionState::OnGroundSec = 0.0f;
            } else if (!grounded) {
                cWipeoutMotionState::OnGroundSec = 0.0f;
            } else {
                HitType = static_cast<tUnknown2E0>(0);
                cWipeoutMotionState::OnGroundSec += time;
            }
            cWipeoutMotionState::InAirSec += time;
        }
        if (grounded && cWipeoutMotionState::OnGroundSec > 0.25f && isSafeSurface(SurfaceType)) {
            float up = Forward * GroundNormal;
            if (GroundNormal.Vector.Z > 0.34906584f) {
                if (up > 0.75f) {
                    playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x79, 0, 5);
                } else if (up < -0.75f) {
                    playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x7A, 0, 5);
                } else {
                    t4Vector torque = Forward % GroundNormal;
                    torque *= time * (up < 0.0f ? -400000.0f : 400000.0f) * Body.getM();
                    Body.setL(Body.getL() + torque);
                }
            }
        }
        if (cWipeoutMotionState::WipeoutSec > 0.5f && cWipeoutMotionState::OnGroundSec > 0.1f &&
            isSafeSurface(SurfaceType) && ~Body.getW() < 7.0f && GroundNormal.Vector.Z > 0.34906584f) {
            t4Vector toPath = !(IntersectPos - Position);
            if (EA::Math::fAbs(toPath * Forward) > 0.8f && Up * GroundNormal > 0.85f && updateGround() &&
                isSafeSurface(SurfaceType)) {
                if (isClipType(reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08, 0x11)) {
                    playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x90, 0, 5);
                } else {
                    playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x91, 0, 5);
                }
                setMotionState(MS_Ground);
                setControlState(3);
                return;
            }
        }
        t4Vector torque = time * 75285.4f * Body.getM() * cWipeoutMotionState::InputFlip * Side;
        torque += time * -125475.67f * Body.getM() * cWipeoutMotionState::InputRoll * Forward;
        if (damped) {
            Body.setL((1.0f - time * 3.3475056f) * Body.getL() + torque);
        } else {
            Body.setL(Body.getL() + torque);
        }
        if (cWipeoutMotionState::OnGroundSec >= 3.0f || cWipeoutMotionState::WipeoutSec > 7.0f) {
            if (FinishTime >= 0) {
                if (Forward * GroundNormal > 0.0f) {
                    playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x79, 0, 5);
                } else {
                    playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x7A, 0, 5);
                }
                func_001446B8();
                return;
            }
            NormalDivergence = 1000000.0f;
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
    if (next != MS_WipeoutRecover) {
        D_00343050->func_00218B68(this);
    }
    func_0010DB80();
}
#endif
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", loseFocus__14cWipeOutMotioni);
#ifdef SKIP_ASM
void cWipeOutMotion::loseFocus(int next)
{
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", setupMass__14cWipeOutMotion);
#ifdef SKIP_ASM
// 97.5%: same size; the inversion's loads and multiplications are ordered differently.
// Gives the body the rider's mass and inertia, and returns the centre of them.
t4Vector cWipeOutMotion::setupMass()
{
    t4Vector centre;
    t3Matrix moi;
    float mass;
    getMassProperties(&SphereTree, mass, centre, moi.M[0]);
    moi *= 1.2f;
    t3Matrix inverse;
    inverse = moi;
    inverse.invert();
    Body.setM(mass);
    Body.setInvMOI(inverse * 0.8f);
    Body.updateImplicit();
    return centre;
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", setupBody__14cWipeOutMotion);
#ifdef SKIP_ASM
// Starts the body off where the rider is, moving as he does, and turns the wipe-out's hit round.
void cWipeOutMotion::setupBody()
{
    tPose pose;
    // The centre has a name of its own, as in SSX Tricky.
    t4Vector centre = setupMass();
    pose.Q = Rotation;
    pose.P = centre;
    Body.Pose = pose;
    Body.setV(Velocity);
    Body.setW(t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
    WipeOut.Velocity *= -1.0f;
    LastImpactNormal = WipeOut.Velocity;
    if (Body.pointVelocity(WipeOut.Unknown00) * WipeOut.Velocity < 0.0f) {
        Body.rigidImpact(0.15f, 0.0f, WipeOut.Unknown00, WipeOut.Velocity);
    }
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", func_001430F8__14cWipeOutMotionfP14tIntersectInfo);
#ifdef SKIP_ASM
// Moves the body on by a time: gravity, damping and (early on) a pull towards the path, then puts the rider on it.
void cWipeOutMotion::func_001430F8(float time, tIntersectInfo* info)
{
    t4Vector centre = setupMass();
    float damping = 0.5f;
    t4Vector force = t4Vector(0.0f, 0.0f, -1900.8359f / Body.getInvM(), 0.0f) - damping * Body.getP();
    t4Vector torque = t4Vector(0.0f, 0.0f, 0.0f, 0.0f) - damping * Body.getL();
    if (cWipeoutMotionState::InAirSec < 0.15f) {
        t4Vector toPath = PathPos - centre;
        toPath = !(toPath - GroundNormal * (toPath * GroundNormal));
        force += 600.0f / Body.getInvM() * toPath;
    }
    Body.stepMotion(time, force, torque);
    Body.updateImplicit();
    resolveBody(time, info);
    t4Vector offset =
        unrotate(Rotation, t4Vector(centre.Vector.X, centre.Vector.Y, centre.Vector.Z, 1.0f) - Position);
    Rotation = Body.Pose.Q;
    Position = Body.Pose.P - Rotation.xform(offset);
    Velocity = Body.Vel;
    Unknown160 = ~Velocity;
    updateOrientationImplicit();
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", resolveBody__14cWipeOutMotionfP14tIntersectInfo);
#ifdef SKIP_ASM
// 99.5%: 4 bytes shorter; only where the friction argument of the last impact is loaded differs.
// Moves the body out of the ground and off the instances and riders it hits.
void cWipeOutMotion::resolveBody(float time, tIntersectInfo* result)
{
    SphereTree.setSphMask(D_0031D314);
    result->HitType = static_cast<tUnknown2E0>(3);
    tWipeOutContact info;
    cWorldBoarder world(&SphereTree, false);
    float depth = terrainIntersect(&gCourseData, &world, reinterpret_cast<tIntersectInfo*>(&info), 0);
    if (depth > 0.0f) {
        t4Vector push = depth * info.Inorm;
        Body.move(push);
        SphereTree.ApplyOffset(push);
        t4Vector velocity = Body.pointVelocity(info.Ipos);
        if (velocity * info.Inorm < 0.0f) {
            addNormalDivergence(info.Inorm);
            rumbleOnHit(info.Ipos, Body.Vel, info.Inorm);
            float steep = EA::Math::fAbs(info.Inorm.Vector.Z);
            float elastic = 0.8f - steep * 0.7f;
            float friction = steep * 0.15f;
            if (~Body.Vel < 100.0f) {
                elastic = friction = 0.0f;
            }
            Body.rigidImpact(elastic, friction, info.Ipos, info.Inorm);
            Body.setP(0.95f * Body.getP());
            Body.setL(0.95f * Body.getL());
            *reinterpret_cast<tWipeOutContact*>(result) = info;
        }
        t4Vector normal = info.Inorm;
        world.setUnknown2E0(normal);
        depth = terrainIntersect(&gCourseData, &world, reinterpret_cast<tIntersectInfo*>(&info), 0);
        if (depth > 0.0f) {
            float along = info.Inorm * normal;
            if (along < 0.0f) {
                info.Inorm = !(info.Inorm - along * normal);
            }
            t4Vector push = depth * info.Inorm;
            Body.move(push);
            SphereTree.ApplyOffset(push);
            t4Vector velocity = Body.pointVelocity(info.Ipos);
            if (velocity * info.Inorm < 0.0f) {
                addNormalDivergence(info.Inorm);
                float steep = EA::Math::fAbs(info.Inorm.Vector.Z);
                float elastic = 0.8f - steep * 0.7f;
                float friction = steep * 0.15f;
                if (~Body.Vel < 100.0f) {
                    elastic = friction = 0.0f;
                }
                Body.rigidImpact(elastic, friction, info.Ipos, info.Inorm);
                Body.setP(0.95f * Body.getP());
                Body.setL(0.95f * Body.getL());
                *reinterpret_cast<tWipeOutContact*>(result) = info;
            }
        }
    }
    world.setUnknown2F0(1);
    depth = staticObjectIntersect(&gCourseData, &world, reinterpret_cast<tIntersectInfo*>(&info));
    if (depth > 0.0f) {
        info.Inorm = !(info.Inorm - info.Inorm * GroundNormal * GroundNormal);
        tInstanceRecord* inst = func_002237F8(&gCourseData, info.Inst);
        if (inst->m_iFlags & 0x80) {
            t4Vector push = depth * info.Inorm;
            Body.move(push);
            SphereTree.ApplyOffset(push);
        }
        if (Body.pointVelocity(info.Ipos) * info.Inorm < 0.0f) {
            tWipeOutHit collide;
            collide.Pos = info.Ipos;
            collide.Direct = !Body.Vel;
            collide.Reflect = info.Inorm;
            collide.Vel = ~Body.Vel;
            onInstanceCollide(inst, reinterpret_cast<tScriptRider*>(static_cast<cBoarder*>(this)),
                          reinterpret_cast<const tScriptPose*>(&collide), reinterpret_cast<const tScriptPose*>(&info));
            if (inst->m_iFlags & 0x80) {
                addNormalDivergence(info.Inorm);
                Body.rigidImpact(0.5f, 0.0f, info.Ipos, info.Inorm);
            }
            gpBXAudio->CollisionSound(this, inst);
        }
    }
    for (cBroadPhasePair* pair = BroadPhaseBox.Pairs; pair; pair = pair->Next[pair->isSecond(&BroadPhaseBox)]) {
        ASSERT(&BroadPhaseBox == pair->Boxes[0] || &BroadPhaseBox == pair->Boxes[1]);
        int other = !pair->isSecond(&BroadPhaseBox);
        cBxSortObjNode* node = pair->Boxes[other]->Owner;
        switch (node->ObjNodeType) {
        case 0:
            hitRoller(static_cast<cRollerNode*>(node));
            break;
        case 0x1A:
            hitRider(static_cast<cBoarderHandler*>(node));
            break;
        }
    }
    SphereTree.setSphMask(0xFFFFFFFF);
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", hitRider__14cWipeOutMotionP8cBoarder);
#ifdef SKIP_ASM
void cWipeOutMotion::hitRider(cBoarder* other)
{
}
#endif
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cWipeOutMotion::hitRider(cBoarder* rider)
{
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", hitNode__14cWipeOutMotionP15cControllerNode);
#ifdef SKIP_ASM
// The body against an object that a controller node drives.
void cWipeOutMotion::hitNode(cControllerNode* node)
{
    tIntersectInfo info;
    cWorldBoarder world(&SphereTree, true);
    if (node->intersectInstance(&world, &info) > 0.0f) {
        float speed = Body.pointVelocity(info.Ipos) * info.Inorm;
        if (speed < 0.0f) {
            Body.rigidImpact(0.9f, 0.0f, info.Ipos, info.Inorm);
            if (node->isIdle()) {
                tWipeOutHit collide;
                collide.Pos = info.Ipos;
                collide.Direct = info.Inorm;
                collide.Reflect = info.Inorm;
                collide.Vel = ~Body.Vel;
                node->bump(reinterpret_cast<const tCollideInfo*>(&collide),
                                    reinterpret_cast<const tCollideInfo*>(&info));
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", hitRoller__14cWipeOutMotionP11cRollerNode);
#ifdef SKIP_ASM
// The body against a roller: both bounce off, and the roller is set off.
void cWipeOutMotion::hitRoller(cRollerNode* roller)
{
    t4Vector normal;
    t4Vector point;
    if (roller->SphTree.IsRiderTreeCollision(&SphereTree, normal, point)) {
        t4Vector direction = !normal;
        t4Vector mine = Body.pointVelocity(point);
        t4Vector its = roller->pointVelocity(point);
        float speed = (mine - its) * direction;
        if (speed < 0.0f) {
            t4Vector r1 = point - Body.Pose.P;
            t4Vector r2 = point - roller->Pose.P;
            float mine2 = dot3(asVector3(direction), (Body.getInvMOI() * asVector3(r1 % direction)) % asVector3(r1));
            float its2 = dot3(asVector3(direction), (roller->getInvMOI() * asVector3(r2 % direction)) % asVector3(r2));
            t4Vector impulse = speed * -1.5f / (Body.getInvM() + roller->getInvM() + mine2 + its2) * direction;
            Body.applyImpulse(r1, impulse);
            roller->applyImpulse(r2, -impulse);
            roller->startRolling(0);
        }
    }
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", func_001446B8__14cWipeOutMotion);
#ifdef SKIP_ASM
// Starts the animation for getting up. It depends on how he lies to the point he is to face; the rotation and the
// place are changed so that he doesn't jump.
void cWipeOutMotion::func_001446B8()
{
    const float limit = 0.70710677f;
    const tRiderRootView* root = reinterpret_cast<const tRiderRootView*>(static_cast<cBoarder*>(this));
    t4Vector pivot(root->Unknown473C * root->Unknown472C, 0.0f);
    t4Vector before = Rotation.xform(pivot);
    t4Vector ahead = !(IntersectPos - Position);
    float side = Up * ahead;
    float front = Side * ahead;
    if (reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08 == 0x7A) {
        rotateOrientation(Side, 1.5707964f);
        if (side > limit) {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x8E, 0, 5);
        } else if (front > limit) {
            if (reinterpret_cast<tRiderEntryView*>(Entry)->Unknown28 && BoardKind == 2) {
                rotateOrientation(Up, 1.5707964f);
                reinterpret_cast<cUnknown151980*>(Unknown6CF4)->setHeadingOffset(0.0f);
                IsRidingFakie = 0;
            } else {
                rotateOrientation(Up, -1.5707964f);
                reinterpret_cast<cUnknown151980*>(Unknown6CF4)->setHeadingOffset(3.1415927f);
                IsRidingFakie = 1;
            }
            if (BoardKind == 2) {
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x93, 0, 5);
            } else {
                reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown0C = 1;
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x8F, 0, 5);
            }
        } else if (side < -limit) {
            rotateOrientation(Up, 3.1415927f);
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x8D, 0, 5);
        } else {
            if (reinterpret_cast<tRiderEntryView*>(Entry)->Unknown28 && BoardKind == 2) {
                rotateOrientation(Up, -1.5707964f);
            } else {
                rotateOrientation(Up, 1.5707964f);
            }
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x8F, 0, 5);
        }
    } else {
        rotateOrientation(Side, -1.5707964f);
        if (side > limit) {
            rotateOrientation(Up, 3.1415927f);
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x8A, 0, 5);
        } else if (front > limit) {
            if (reinterpret_cast<tRiderEntryView*>(Entry)->Unknown28 && BoardKind == 2) {
                rotateOrientation(Up, 1.5707964f);
                reinterpret_cast<cUnknown151980*>(Unknown6CF4)->setHeadingOffset(0.0f);
                IsRidingFakie = 0;
            } else {
                rotateOrientation(Up, -1.5707964f);
                reinterpret_cast<cUnknown151980*>(Unknown6CF4)->setHeadingOffset(3.1415927f);
                IsRidingFakie = 1;
            }
            if (BoardKind == 2) {
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x92, 0, 5);
            } else {
                reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown0C = 1;
                playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x8C, 0, 5);
            }
        } else if (side < -limit) {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x8B, 0, 5);
        } else {
            if (reinterpret_cast<tRiderEntryView*>(Entry)->Unknown28 && BoardKind == 2) {
                rotateOrientation(Up, -1.5707964f);
            } else {
                rotateOrientation(Up, 1.5707964f);
            }
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x8C, 0, 5);
        }
    }
    unsigned int clip = func_001503F8(reinterpret_cast<cUnknown151980*>(Unknown6CF4));
    tUnknownAnimEntry* bank = D_002795B8 + (clip & 0x3F);
    t4Vector moved(*reinterpret_cast<const t3Vector*>(bank->func_001466F8((clip & 0xFFFF) >> 6)), 0.0f);
    t4Vector after = Rotation.xform(moved);
    Position += before - after;
    setMotionState(6);
    setControlState(0x15);
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00144DF0__14cWipeOutMotion);
#ifdef SKIP_ASM
// Starts the animation for the way he falls, by which way up he meets the ground.
void cWipeOutMotion::func_00144DF0()
{
    bool lying = D_002AC2C0[reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08].Unknown04 == 0x11;
    float along = Up * GroundNormal;
    if (along < -0.7f) {
        if (lying) {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x81, 0, 5);
        } else {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x87, 0, 5);
        }
        return;
    }
    if (along > 0.7f) {
        if (lying) {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x80, 0, 5);
        } else {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x86, 0, 5);
        }
        return;
    }
    along = Side * GroundNormal;
    if (along > 0.7f) {
        if (lying) {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x82, 0, 5);
        } else {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x88, 0, 5);
        }
        return;
    }
    if (along < -0.7f) {
        if (lying) {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x83, 0, 5);
        } else {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x89, 0, 5);
        }
        return;
    }
    along = Forward * GroundNormal;
    if (along > 0.0f) {
        if (lying) {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x7E, 0, 5);
        } else {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x84, 0, 5);
        }
    } else {
        if (lying) {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x7F, 0, 5);
        } else {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x85, 0, 5);
        }
    }
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", getSnowForce__14cWipeOutMotionPC9tSurfDataff);
#ifdef SKIP_ASM
// The snow's push on the body at a depth, like cGroundMotion::getSnowForce.
float cWipeOutMotion::getSnowForce(const tSurfData* surface, float depth, float depthSpeed)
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
        force = surface->Gravity * (1.0f - (depth + PowderDepth1G) / (PowderDepth3G - PowderDepth1G));
        if (depthSpeed < 0.0f) {
            force += -depthSpeed * 60.0f;
        } else {
            force += -surface->PowderDamping * depthSpeed;
        }
    }
    return force;
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", func_001450F8__14cWipeOutMotion);
#ifdef SKIP_ASM
// Looks for the ground under the body, 400 either way along the old normal.
bool cWipeOutMotion::func_001450F8()
{
    tIntersectInfo info;
    t4Vector reach = 400.0f * GroundNormal;
    const tRiderRootView* root = reinterpret_cast<const tRiderRootView*>(static_cast<cBoarder*>(this));
    t4Vector offset = Rotation.xform(t4Vector(root->Unknown473C * root->Unknown472C, 0.0f));
    t4Vector centre = Position + offset - offset * GroundNormal * GroundNormal;
    cWorldLine line(centre - reach, centre + reach, 0.5f, kIntPrecision_Med);
    if (terrainIntersect(&gCourseData, &line, &info, 0) < 0.0f) {
        GroundNormal = t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
        SlipDir = !(Up - Up * GroundNormal * GroundNormal);
        DownHill = Up;
        HitType = static_cast<tUnknown2E0>(3);
        return false;
    } else {
        ASSERT(static_cast<unsigned int>(info.Stype) < 0x12);
        SurfaceType = info.Stype;
        HitType = info.HitType;
        GroundNormal = info.Inorm;
        SlipDir = !(Up - Up * GroundNormal * GroundNormal);
        SnowOffset = (Position - info.Ipos) * GroundNormal;
        DownHill = getDownHill(GroundNormal, Up);
        SurfacePos = info.Ipos;
        return true;
    }
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", writeToReplayFrame__14cWipeOutMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cWipeOutMotion::writeToReplayFrame(cBxReplayFrame* frame)
{
    cWipeoutMotionState& state = *this;
    state.StateMarker = 0xDEADBF25;
    state.StateSize = sizeof(cWipeoutMotionState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cWipeoutMotionState));
    Body.writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", readFromReplayFrame__14cWipeOutMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cWipeOutMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    cWipeoutMotionState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cWipeoutMotionState));
    ASSERT(state.StateSize == sizeof(cWipeoutMotionState));
    Body.readFromReplayFrame(frame);
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", gainFocus__21cWipeOutRecoverMotioni);
#ifdef SKIP_ASM
void cWipeOutRecoverMotion::gainFocus(int previous)
{
    updateGround();
    cWipeOutRecoverMotionState::Unknown08 = 0;
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", loseFocus__21cWipeOutRecoverMotioni);
#ifdef SKIP_ASM
void cWipeOutRecoverMotion::loseFocus(int next)
{
    updateGround();
    cWipeOutRecoverMotionState::Unknown08 = 0;
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", resolve__21cWipeOutRecoverMotion);
#ifdef SKIP_ASM
// Descriptive name: makes it no rotation; in line, as math/quat.h's identity() is with the other copy.
static inline tquat& identityRotation(tquat& q)
{
    q.func_0010E158(1.0f, 0.0f, 0.0f, 0.0f);
    return q;
}

// 98.1%: a store into the first axis and the call's delay slot are in another order.
// Lets the rider slide on the ground while he gets up, and turns him to face down the course.
void cWipeOutRecoverMotion::resolve()
{
    const tSurfData* surface = getSurface(D_002852F8.getGame()->SnowCache, SurfaceType);
    float along = GroundNormal.Vector.Z * surface->Gravity;
    t4Vector accel(GroundNormal.Vector.X * along, GroundNormal.Vector.Y * along, along - surface->Gravity, 0.0f);
    Position += Velocity * (1.0f / 60.0f);
    Velocity += accel * (1.0f / 60.0f);
    Velocity *= 0.98333335f;
    Unknown160 = ~Velocity;
    updateGround();
    float offset = bracket(-8.333333f, SnowOffset + PowderDepth1G, 8.333333f);
    Position -= GroundNormal * offset;
    SnowOffset -= offset;
    Velocity -= GroundNormal * (Velocity * GroundNormal);
    Unknown160 = ~Velocity;
    tquat rotation;
    identityRotation(rotation);
    const t4Vector& normal = GroundNormal;
    rotation.prerotateto(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), normal);
    t4Vector ahead(0.0f, 1.0f, 0.0f, 0.0f);
    t4Vector facing = IntersectPos - Position;
    facing = !(facing - GroundNormal * (facing * GroundNormal));
    rotation.prerotateto(rotation.xform(ahead), facing);
    Rotation = slerp(Rotation, rotation, 1.0f / 12.0f);
    updateOrientationImplicit();
    SphereTree.setSphMask(D_0031D310);
    checkObjectCollisions();
    checkTerrainCollision();
    SphereTree.setSphMask(0xFFFFFFFF);
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", writeToReplayFrame__21cWipeOutRecoverMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cWipeOutRecoverMotion::writeToReplayFrame(cBxReplayFrame* frame)
{
    cWipeOutRecoverMotionState* state = this;
    state->StateSize = sizeof(cWipeOutRecoverMotionState);
    state->StateMarker = 0xDEADBF26;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cWipeOutRecoverMotionState));
}
#endif


INCLUDE_ASM("ai/motion/wipeoutmotion", readFromReplayFrame__21cWipeOutRecoverMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cWipeOutRecoverMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    cWipeOutRecoverMotionState* state = this;
    frame->read(reinterpret_cast<char*>(state), sizeof(cWipeOutRecoverMotionState));
    ASSERT(state->StateSize == sizeof(cWipeOutRecoverMotionState));
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", _GLOBAL_$I$gainFocus__14cWipeOutMotioni);


INCLUDE_ASM("ai/motion/wipeoutmotion", func_00145C18__10cRigidBodyRC8t4Vector);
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

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00145C20);
#ifdef SKIP_ASM
// Which of the pair's two boxes the argument is (a header inline's copy; descriptive).
extern "C" int func_00145C20(cBroadPhasePair* pair, cBroadPhaseBox* box)
{
    int isSecond = pair->Boxes[1] == box;
    ASSERT(pair->Boxes[isSecond] == box);
    return isSecond;
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00145C40);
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


INCLUDE_ASM("ai/motion/wipeoutmotion", func_00145C58);
#ifdef SKIP_ASM
// A header inline's copy, out of line: an empty constructor.
extern "C" void* func_00145C58(void* self)
{
    return self;
}
#endif


INCLUDE_ASM("ai/motion/wipeoutmotion", func_00145C60);
#ifdef SKIP_ASM
// A header inline's copy, out of line.
extern "C" t4Vector func_00145C60(const t4Vector& a, float scale)
{
    return a * scale;
}
#endif


INCLUDE_ASM("ai/motion/wipeoutmotion", func_00145C90);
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

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00145C98);
#ifdef SKIP_ASM
extern "C" void func_00145C98(t4Vector& a, const t4Vector& b)
{
    ASSERT(b.w() == 0.0f);
    func_0012F278(a, b);
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00145CB0);
#ifdef SKIP_ASM
// A header inline's copy, out of line.
extern "C" t4Vector& func_00145CB0(t4Vector& a, const t4Vector& b)
{
    return a += b;
}
#endif
