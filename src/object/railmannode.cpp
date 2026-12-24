#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "railmannode.h"
#endif
#include "object/railmannode.h"
#include "bxassert.h"
#include "string.h"
#include <stdio.h>
#include "filesys_internal.h"
#include "ai/aiworld.h"

#include "bx/appman.h"
#include "realmem.h"
#include "bx/bxutil.h"
#include "math/eamath.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "render/ps2graphicsman.h"
#include "render/unknown295e90.h"
#include "object/scriptnode.h"
#include "_Unknown/tu_0019CC48.h"
#include "_Unknown/tu_00257DC0.h"
#include "intersect/worldsphtree.h"
#include "sound/bxaudio.h"
#include "main/loadmodules.h"
#include "ui/overlayman_callees.h"
#include "ui/overlaycolours.h"

extern int D_0032DE88; // the current track number
extern int D_0031D498[];
int bxStringHash(char* name);
void func_001E8420(cObjUnknown346488* table, tInstanceRecord* inst, const t4Matrix* transform, tLightMats* lights); // draws it
// The course's light at a point: an ambient colour, three colours and three directions.
void func_0021D410(cObjUnknown346488* table, const t4vect* position, tBoarderRenderVector* ambient,
                   tBoarderRenderVector* colours, tBoarderRenderVector* directions);
// render/lightman's func_001BD888 is declared in _Unknown/tu_0019CC48.h.
void func_001BDA58(tLightMats* lights, const t4Matrix* transform); // turns the directions into the model's space
#endif

t4Vector& func_0012F278(t4Vector& a, const t4Vector& b);
void func_0012F210(void* block);


INCLUDE_ASM("object/railmannode", __11cRollerNodeiP15tInstanceRecordP8cBoarderPC12tCollideInfoPC11tScriptPoseP15tMakeRollerData);
#ifdef SKIP_ASM
// Descriptive name: a matrix that is asserted to be aligned for the VU0 code. The assertion comes after the
// address of the object being made is taken, so it is part of the argument.
static inline const t4Matrix& checkAligned(const t4Matrix& m)
{
    ASSERT((reinterpret_cast<int>(&m) & 0xF) == 0);
    return m;
}

// Turns an instance into a loose roller: takes a copy of its collision tree, sets up the rigid body about the tree's
// centre of mass, and sends it off with the velocity asked for or, without one, with the rider's hit (SSX 3's
// cRollerModifier constructor).
cRollerNode::cRollerNode(const int bucket, tInstanceRecord* inst, cBoarder* rider, const tCollideInfo* collide,
                         const tScriptPose* end, tMakeRollerData* data)
    : cControllerNode(bucket, 0, inst)
{
    int hasVelocity = 0;
    Life = 0.0f;
    StateUnknown80 = 0;
    if (data->VelocityX == 0.0f && data->VelocityY == 0.0f && data->VelocityZ == 0.0f) {
        Unknown150 = *reinterpret_cast<const bxSphereTree*>(end->Unknown30);
    } else {
        hasVelocity = 1;
        Unknown150 = *func_002236E8(&D_00299CC8, inst->UnknownC0)->Trees;
    }
    Mass = data->Mass;
    Elast = data->Elast;
    setM(Mass);
    StateUnknown70 = t4Vector(Unknown150.GetCenterOfMass(), 0.0f);
    InvBodyMOI = Unknown150.GetInvMomentOfInertia();
    InvBodyMOI *= 0.075f;
    tPose pose(checkAligned(Instance->m_fmTransform));
    func_0012F1F8(pose.P, pose.Q.xform(StateUnknown70));
    setPose(pose);
    updateMOI();
    updateImplicit();
    ContactElastic = 0.0f;
    ViscousDrag = 0.0f;
    ContactFriction = 0.5f;
    StopContactSpeed = 277.77777f;
    Unknown2A0.MinPoint = Unknown150.transCenter
                 - t4Vector(Unknown150.GetRadius(), Unknown150.GetRadius(), Unknown150.GetRadius(), 0.0f);
    Unknown2A0.MaxPoint = Unknown150.transCenter
                 + t4Vector(Unknown150.GetRadius(), Unknown150.GetRadius(), Unknown150.GetRadius(), 0.0f);
    Instance->m_iFlags = (Instance->m_iFlags & 0xFFFFFFDF) | 0x40;
    Instance->m_iFlags = (Instance->m_iFlags & 0xFFFFFFFD) | 0x4;
    if (hasVelocity) {
        t4Vector velocity(data->VelocityX, data->VelocityY, data->VelocityZ, 0.0f);
        func_00124910(velocity);
    } else {
        Collision(collide, end);
    }
    Unknown2C0.setOwner(this);
    Unknown2C0.func_0010DDF0(reinterpret_cast<t4vect*>(&Unknown2A0));
    D_002852F8.getGame()->getBroadPhase()->func_00132090(&Unknown2C0);
}
#endif

INCLUDE_ASM("object/railmannode", func_00124910__11cRollerNodeR8t4Vector);
#ifdef SKIP_ASM
// Sends it off with a velocity, spinning against it.
void cRollerNode::func_00124910(t4Vector& velocity)
{
    StateUnknown30 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    HitFrequency = 0.0f;
    setV(velocity);
    velocity = velocity * -1.0f;
    velocity = !velocity;
    setW(velocity * 10.0f);
    StateUnknown08 = getKineticEnergy();
}
#endif

INCLUDE_ASM("object/railmannode", Collision__11cRollerNodePC12tCollideInfoPC11tScriptPose);
#ifdef SKIP_ASM
// Knocks it away with half the hit's velocity and an upward kick, spinning about the reflected direction (SSX 3's).
// The kick is always 600 in this game; Tricky makes it larger for light rollers.
void cRollerNode::Collision(const tCollideInfo* info, const tScriptPose* intersect)
{
    StateUnknown30 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    HitFrequency = 0.0f;
    setV(info->Vel * info->Direct / 2.0f + t4Vector(0.0f, 0.0f, 600.0f, 0.0f));
    setW(info->Reflect * 10.0f);
    StateUnknown08 = getKineticEnergy();
}
#endif

INCLUDE_ASM("object/railmannode", __11cRollerNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cRollerNode::cRollerNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cRollerNodeState*>(this)), sizeof(cRollerNodeState));
    ASSERT(cRollerNodeState::StateSize == sizeof(cRollerNodeState));
    cRigidBody::readFromReplayFrame(data);
    Unknown150 = *func_002236E8(&D_00299CC8, Instance->UnknownC0)->Trees;
    Unknown150.func_0020E858(func_00125438().func_00217948());
    Unknown2A0.MinPoint = Unknown150.transCenter
                 - t4Vector(Unknown150.GetRadius(), Unknown150.GetRadius(), Unknown150.GetRadius(), 0.0f);
    Unknown2A0.MaxPoint = Unknown150.transCenter
                 + t4Vector(Unknown150.GetRadius(), Unknown150.GetRadius(), Unknown150.GetRadius(), 0.0f);
    Unknown2C0.setOwner(this);
    Unknown2C0.func_0010DDF0(reinterpret_cast<t4vect*>(&Unknown2A0));
    D_002852F8.getGame()->getBroadPhase()->func_00132090(&Unknown2C0);
}
#endif

INCLUDE_ASM("object/railmannode", _$_11cRollerNode);
#ifdef SKIP_ASM
cRollerNode::~cRollerNode()
{
    D_002852F8.getGame()->getBroadPhase()->func_00132160(&Unknown2C0);
    Instance->m_iFlags &= 0xFFFF0100;
    Instance->m_iFlags = Instance->m_iFlags | (Instance->m_iFlags >> 16) | 2;
}
#endif

INCLUDE_ASM("object/railmannode", updateMOI__11cRollerNode);
#ifdef SKIP_ASM
// The inverse moment of inertia in world space: the body's, turned by its rotation.
void cRollerNode::updateMOI()
{
    t4Matrix rotation4;
    Pose.Q.matrix(rotation4);
    t3Matrix rotation;
    t3Matrix transposed;
    rotation = transposed = as3Matrix(rotation4);
    transposed.transpose();
    setInvMOI(rotation * InvBodyMOI * transposed);
}
#endif

INCLUDE_ASM("object/railmannode", func_00125438__11cRollerNode);
#ifdef SKIP_ASM
// The pose of the instance: the body's, moved back by the offset of its centre (SSX 3's getBodyPose).
tPose cRollerNode::func_00125438()
{
    tPose pose = Pose;
    func_0012F1F8(pose.P, -Pose.Q.xform(StateUnknown70));
    return pose;
}
#endif

INCLUDE_ASM("object/railmannode", expire__11cRollerNodeb);
#ifdef SKIP_ASM
void cRollerNode::expire(const bool runscript)
{
    ASSERT(Instance != 0);
    if (runscript && runExpireScript()) {
        return;
    }
    func_00122C98();
}
#endif

INCLUDE_ASM("object/railmannode", update__11cRollerNode);
#ifdef SKIP_ASM
// It tumbles under gravity and drag until its smoothed energy runs low or its last hit is ten seconds ago; then it
// stops and expires.
void cRollerNode::update()
{
    if (D_002852F8.getGame()->func_00187CE8()) {
        return;
    }
    if (func_00122CA0()) {
        return;
    }
    StateUnknown08 = StateUnknown08 * 0.95f + getKineticEnergy() * 0.05f / getM();
    Life += 1.0f / 60.0f;
    if (StateUnknown08 < 10000.0f || Life >= 10.0f) {
        Life = 0.0f;
        setP(t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        setL(t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        expire(true);
        return;
    }
    HitFrequency *= 5.0f / 6.0f;
    float hits = bracket(0.0f, HitFrequency * 10.0f, 2.0f);
    float drag = Life * 2.0f * hits + hits;
    t4Vector force = t4Vector(0.0f, 0.0f, -980.0f / getInvM(), 0.0f) - drag * BodyUnknown50;
    t4Vector torque = t4Vector(0.0f, 0.0f, 0.0f, 0.0f) - drag * BodyUnknown60;
    stepMotion(1.0f / 60.0f, force, torque);
    updateMOI();
    updateImplicit();
    Unknown150.func_0020E858(func_00125438().func_00217948());
    Unknown2A0.MinPoint = Unknown150.transCenter
                 - t4Vector(Unknown150.GetRadius(), Unknown150.GetRadius(), Unknown150.GetRadius(), 0.0f);
    Unknown2A0.MaxPoint = Unknown150.transCenter
                 + t4Vector(Unknown150.GetRadius(), Unknown150.GetRadius(), Unknown150.GetRadius(), 0.0f);
    D_002852F8.getGame()->getBroadPhase()->func_001324E0(&Unknown2C0);
    func_00125B30();
}
#endif

INCLUDE_ASM("object/railmannode", func_00125AC0__11cRollerNodeRC8t4Vector);
#ifdef SKIP_ASM
void cRollerNode::func_00125AC0(const t4Vector& offset)
{
    func_0012F0D0(offset);
    Unknown150.func_0020E810(offset);
    Unknown2A0.MinPoint += offset;
    Unknown2A0.MaxPoint += offset;
    D_002852F8.getGame()->getBroadPhase()->func_001324E0(&Unknown2C0);
}
#endif

#ifdef SKIP_ASM
// Descriptive name: how far to move out of something: the overlap, at least 2, along the normal.
static inline t4Vector pushOffset(float overlap, const t4Vector& normal)
{
    return (overlap < 2.0f ? 2.0f : overlap) * normal;
}
#endif

INCLUDE_ASM("object/railmannode", func_00125B30__11cRollerNode);
#ifdef SKIP_ASM
// Pushes the node out of the terrain and the instances it overlaps, damps it and bounces it off them (SSX 3's
// cRollerModifier::collide).
void cRollerNode::func_00125B30()
{
    tIntersectInfo hit;
    cWorldSphTree shape(&Unknown150, true);
    float overlap = func_0021E000(&D_00299CC8, &shape, &hit, 0);
    if (overlap > 0.0f) {
        t4Vector offset = pushOffset(overlap, hit.Inorm);
        func_00125AC0(offset);
        setL((29.0f / 30.0f) * getL());
        setV((29.0f / 30.0f) * getV());
        if (pointVelocity(hit.Ipos) * hit.Inorm < 0.0f) {
            float speed = ~Vel;
            float elastic = ContactElastic;
            float friction = ContactFriction;
            if (speed < StopContactSpeed) {
                elastic = 0.0f;
            }
            rigidImpact(elastic, friction, hit.Ipos, hit.Inorm);
            HitFrequency += 1.0f / 60.0f;
            if (Life > 5.0f) {
                Life = 10.0f;
            }
        }
    }
    {
        tIntersectInfo hit;
        cWorldSphTree shape(&Unknown150, true);
        float overlap = func_0021E828(&D_00299CC8, &shape, &hit);
        if (overlap > 0.0f) {
            t4Vector offset = pushOffset(overlap, hit.Inorm);
            func_00125AC0(offset);
            setL((29.0f / 30.0f) * getL());
            setV((29.0f / 30.0f) * getV());
            if (pointVelocity(hit.Ipos) * hit.Inorm < 0.0f) {
                rigidImpact(ContactElastic, ContactFriction, hit.Ipos, hit.Inorm);
                HitFrequency += 1.0f / 60.0f;
            }
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_001260D0__11cRollerNodeP15cControllerNode);
#ifdef SKIP_ASM
// Bounces off another instance, and tells its node about the hit if it can be set off.
void cRollerNode::func_001260D0(cControllerNode* node)
{
    tCollideInfo hit;
    cWorldSphTree shape(&Unknown150, true);
    if (node->func_001223C8(&shape, &hit) > 0.0f) {
        if (node->func_00122CA0()) {
            tCollideInfo collide;
            collide.Pos = hit.Direct;
            collide.Direct = hit.Reflect;
            collide.Reflect = hit.Reflect;
            collide.Vel = ~Vel;
            node->func_00122C40(&collide, &hit);
        }
        rigidImpact(0.9f, 0.0f, hit.Direct, hit.Reflect);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_001261F8__11cRollerNodeP8cBoarder);
#ifdef SKIP_ASM
// Starts it rolling: takes its energy, runs the instance's script (or sets the body going without one) and has
// the hit heard if a rider did it.
void cRollerNode::func_001261F8(cBoarder* rider)
{
    ASSERT(Instance != 0);
    if (func_00122CA0()) {
        Life = 0.0f;
        HitFrequency = 0.0f;
        StateUnknown08 = Vel * BodyUnknown50 + AngVel * BodyUnknown60;
        int script = func_00222970(&D_00299CC8, Instance, 1);
        if (script != -1) {
            new ("Script", 0x40000000) cScriptNode(3, script, Instance, 0, 0, 0);
        } else {
            func_00122C90();
        }
        if (rider) {
            D_002C56E8->func_001FEDD0(rider, Instance);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00126378__11cRollerNodeP11cRollerNode);
#ifdef SKIP_ASM
// Descriptive name: the dot product of two t3Vectors, in line here (t3Vector's own operator is a real function).
static inline float dot3(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}

// Bounces off another roller node with half of both nodes' elasticity, and sets the other one off.
void cRollerNode::func_00126378(cRollerNode* other)
{
    t4Vector away;
    t4Vector point;
    if (Unknown150.IsTreeCollision(other->Unknown150, away, point)) {
        t4Vector normal = !away;
        t4Vector v = pointVelocity(point);
        t4Vector otherV = other->pointVelocity(point);
        float vn = (v - otherV) * normal;
        if (vn < 0.0f) {
            t4Vector r = point - Pose.P;
            t4Vector otherR = point - other->Pose.P;
            float elastic = (ContactElastic + other->ContactElastic) * 0.5f;
            float turn = dot3(asVector3(normal), (getInvMOI() * asVector3(r % normal)) % asVector3(r));
            float otherTurn =
                dot3(asVector3(normal), (other->getInvMOI() * asVector3(otherR % normal)) % asVector3(otherR));
            t4Vector force = normal * (-(elastic + 1.0f) * vn / (getInvM() + other->getInvM() + turn + otherTurn));
            applyImpulse(r, force);
            other->applyImpulse(otherR, -force);
            other->func_001261F8(0);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00186DC8__11cRollerNode);
#ifdef SKIP_ASM
void cRollerNode::func_00186DC8()
{
    if (Instance->m_iFlags & 4) {
        if (D_00295E90.func_001BE110(Unknown2A0.MinPoint, Unknown2A0.MaxPoint) == 1) {
            return;
        }
        tLightMats lights;
        t4Matrix matrix = func_00125438().func_00217948();
        t4Vector ambient;
        t4Vector colours[3];
        t4Vector directions[3];
        t4Vector position = getMatrixPosition(matrix);
        func_0021D410(&D_00299CC8, &position, reinterpret_cast<tBoarderRenderVector*>(&ambient),
                      reinterpret_cast<tBoarderRenderVector*>(colours),
                      reinterpret_cast<tBoarderRenderVector*>(directions));
        func_001BD888(&lights, &ambient, &directions[0], &colours[0], &directions[1], &colours[1], &directions[2],
                      &colours[2]);
        func_001BDA58(&lights, &matrix);
        // This game passes the instance from its model on (0xC0).
        func_001E8420(&D_00299CC8, reinterpret_cast<tInstanceRecord*>(&Instance->m_iModel), &matrix, &lights);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__11cRollerNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRollerNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cRollerNodeState* state = this;
    state->StateSize = sizeof(cRollerNodeState);
    state->StateMarker = 0xDEADBF05;
    data->write(reinterpret_cast<const char*>(state), sizeof(cRollerNodeState));
    cRigidBody::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/railmannode", __13cDebounceNodeiP15tInstanceRecordPC17tMakeDebounceData);
#ifdef SKIP_ASM
cDebounceNode::cDebounceNode(const int bucket, tInstanceRecord* inst, const tMakeDebounceData* data)
    : cControllerNode(bucket, 2, inst)
{
    Life = EA::Math::floatToInt(data->Time * 60.0f);
}
#endif

INCLUDE_ASM("object/railmannode", __13cDebounceNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cDebounceNode::cDebounceNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(&Life), 4);
}
#endif

INCLUDE_ASM("object/railmannode", update__13cDebounceNode);
#ifdef SKIP_ASM
// Expires the node once its time has run out.
void cDebounceNode::update()
{
    if (Life > 0 && --Life == 0) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__13cDebounceNode);
#ifdef SKIP_ASM
void cDebounceNode::loseFocus()
{
    if (Life >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", expire__13cDebounceNodeb);
#ifdef SKIP_ASM
void cDebounceNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    if (Life >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cDebounceNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cDebounceNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(&Life), 4);
}
#endif

INCLUDE_ASM("object/railmannode", __10cTimerNodeiP15tInstanceRecordP14tMakeTimerData);
#ifdef SKIP_ASM
cTimerNode::cTimerNode(const int bucket, tInstanceRecord* inst, tMakeTimerData* data)
    : cControllerNode(bucket, 8, inst)
{
    StateUnknown08 = EA::Math::floatToInt(data->Unknown0C * 60.0f);
    StateUnknown0C = EA::Math::floatToInt(data->Unknown10 * 60.0f);
}
#endif

INCLUDE_ASM("object/railmannode", __10cTimerNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cTimerNode::cTimerNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cTimerNodeState*>(this)), sizeof(cTimerNodeState));
    ASSERT(cTimerNodeState::StateSize == sizeof(cTimerNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", update__10cTimerNode);
#ifdef SKIP_ASM
// Starts the instance's timer script each time the timer runs out, and expires with its life.
void cTimerNode::update()
{
    StateUnknown0C--;
    if (StateUnknown0C <= 0) {
        int script = func_00222970(&D_00299CC8, Instance, 4);
        if (script != -1) {
            new ("Script", 0x40000000) cScriptNode(3, script, Instance, 0, 0, 0);
        }
        expire(false);
    }
    if (StateUnknown08 > 0) {
        if (--StateUnknown08 == 0) {
            expire(true);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__10cTimerNode);
#ifdef SKIP_ASM
void cTimerNode::loseFocus()
{
    if (StateUnknown08 >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", expire__10cTimerNodeb);
#ifdef SKIP_ASM
void cTimerNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    if (StateUnknown08 >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__10cTimerNodeif);
#ifdef SKIP_ASM
void cTimerNode::signal(int signal, float arg)
{
    if (signal == 1) {
        StateUnknown0C = EA::Math::floatToInt(arg * 60.0f);
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__10cTimerNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cTimerNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cTimerNodeState* state = this;
    state->StateSize = sizeof(cTimerNodeState);
    state->StateMarker = 0xDEADBF22;
    data->write(reinterpret_cast<const char*>(state), sizeof(cTimerNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __9cRailNodeiP15tInstanceRecordP13tMakeRailData);
#ifdef SKIP_ASM
cRailNode::cRailNode(const int bucket, tInstanceRecord* inst, tMakeRailData* data) : cControllerNode(bucket, 9, inst)
{
    StateRail = data->Rail;
    StateTime = EA::Math::floatToInt(data->Time * 60.0f);
    if (data->Enable) {
        func_00127188();
    } else {
        func_001271B8();
    }
}
#endif

INCLUDE_ASM("object/railmannode", __9cRailNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cRailNode::cRailNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cRailNodeState*>(this)), sizeof(cRailNodeState));
    ASSERT(cRailNodeState::StateSize == sizeof(cRailNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", _$_9cRailNode);
#ifdef SKIP_ASM
// Shows the instance again and puts the rail's flags back.
cRailNode::~cRailNode()
{
    Instance->m_iFlags &= 0xFFFF0100;
    Instance->m_iFlags = Instance->m_iFlags | (Instance->m_iFlags >> 16) | 2;
    tRailResource* rail = func_00223368(&D_00299CC8.Resolver.RefMan, StateRail.Rail);
    rail->Flags = rail->SavedFlags;
}
#endif

INCLUDE_ASM("object/railmannode", update__9cRailNode);
#ifdef SKIP_ASM
// Expires the node once its time has run out.
void cRailNode::update()
{
    if (StateTime > 0 && --StateTime == 0) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__9cRailNode);
#ifdef SKIP_ASM
void cRailNode::loseFocus()
{
    if (StateTime >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", expire__9cRailNodeb);
#ifdef SKIP_ASM
void cRailNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    if (StateTime >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__9cRailNodeif);
#ifdef SKIP_ASM
void cRailNode::signal(int signal, float arg)
{
    if (signal == 0) {
        func_001271B8();
    } else if (signal == 1) {
        func_00127188();
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00127188__9cRailNode);
#ifdef SKIP_ASM
void cRailNode::func_00127188()
{
    func_00223368(&D_00299CC8.Resolver.RefMan, StateRail.Rail)->Flags |= 1;
}
#endif

INCLUDE_ASM("object/railmannode", func_001271B8__9cRailNode);
#ifdef SKIP_ASM
void cRailNode::func_001271B8()
{
    func_00223368(&D_00299CC8.Resolver.RefMan, StateRail.Rail)->Flags &= ~1;
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__9cRailNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cRailNodeState* state = this;
    state->StateSize = sizeof(cRailNodeState);
    state->StateMarker = 0xDEADBF13;
    data->write(reinterpret_cast<const char*>(state), sizeof(cRailNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __10cBoostNodeiiP15tInstanceRecordP14tMakeBoostData);
#ifdef SKIP_ASM
cBoostNode::cBoostNode(const int bucket, const int type, tInstanceRecord* inst, tMakeBoostData* data)
    : cControllerNode(bucket, type, inst)
{
    Type = data->Type;
    BoostTime = EA::Math::floatToInt(data->BoostTime * 60.0f);
    Boost = t4Vector(data->BoostX, data->BoostY, data->BoostZ, 0.0f);
    MaxSpeed = data->MaxSpeed * 100.0f;
    Drag = data->Drag;
    Time = Type == 1 ? BoostTime : 0;
    Unknown70.setOwner(this);
    Unknown70.func_00132F40(&Instance->m_fvMin, &Instance->m_fvMax);
    D_002852F8.getGame()->getBroadPhase()->func_00132090(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", __10cBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cBoostNode::cBoostNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cBoostNodeState*>(this)), sizeof(cBoostNodeState));
    ASSERT(cBoostNodeState::StateSize == sizeof(cBoostNodeState));
    Unknown70.setOwner(this);
    Unknown70.func_00132F40(&Instance->m_fvMin, &Instance->m_fvMax);
    D_002852F8.getGame()->getBroadPhase()->func_00132090(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", _$_10cBoostNode);
#ifdef SKIP_ASM
cBoostNode::~cBoostNode()
{
    D_002852F8.getGame()->getBroadPhase()->func_00132160(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", update__10cBoostNode);
#ifdef SKIP_ASM
// Type 0 stays for good. The others work while their time runs out (type 1 from the start) and expire on a tick
// when it has run out and no rider touches them.
void cBoostNode::update()
{
    bool alive;
    switch (Type) {
    case 0:
        alive = true;
        break;
    default:
        alive = false;
        break;
    }
    if (Time > 0) {
        if (--Time > 0) {
            alive = true;
        }
    }
    boostStart();
    if (Type == 1 || Time <= 0) {
        cBroadPhasePair* pair = Unknown70.Pairs;
        while (pair) {
            cBxSortObjNode* owner = pair->getOtherChecked(&Unknown70)->Owner;
            if (owner->ObjNodeType == 0x1A) {
                cBoarder* rider = static_cast<cBoarderHandler*>(owner);
                tCollideInfo collide;
                cWorldBoarder shape(&rider->Unknown470, true);
                if (func_001223C8(&shape, &collide) > 0.0f) {
                    alive = true;
                    applyBoost(rider);
                }
            }
            pair = pair->Next[pair->func_00111098(&Unknown70)];
        }
    }
    boostEnd();
    if (!alive) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/railmannode", applyBoost__10cBoostNodeP8cBoarder);
#ifdef SKIP_ASM
// Pushes a rider until it moves at the node's top speed along the push.
void cBoostNode::applyBoost(cBoarder* rider)
{
    t4Vector& velocity = static_cast<t4Vector&>(rider->Unknown150);
    float speed = MaxSpeed - velocity * Boost;
    if (speed > 0.0f) {
        t4Vector push = Boost * (speed * Drag * (1.0f / 60.0f));
        velocity += push;
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__10cBoostNodeif);
#ifdef SKIP_ASM
// Signal 1 restarts the boost timer.
void cBoostNode::signal(int signal, float arg)
{
    if (signal == 1) {
        Time = BoostTime;
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__10cBoostNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBoostNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cBoostNodeState* state = this;
    state->StateSize = sizeof(cBoostNodeState);
    state->StateMarker = 0xDEADBEFA;
    data->write(reinterpret_cast<const char*>(state), sizeof(cBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __13cLapBoostNodeiP15tInstanceRecordP17tMakeLapBoostData);
#ifdef SKIP_ASM
cLapBoostNode::cLapBoostNode(const int bucket, tInstanceRecord* inst, tMakeLapBoostData* data)
    : cControllerNode(bucket, 15, inst)
{
    StateUnknown10 = t4Vector(data->X, data->Y, data->Z, 0.0f);
    StateMaxSpeed = data->Unknown10 * 100.0f;
    StateDrag = data->Unknown0C;
    for (int i = 0; i < D_002852F8.getGame()->Unknown1C->getNumRiders(); i++) {
        StateUnknown28[i] = D_002852F8.getGame()->func_00189B78(i)->Unknown114;
        StateUnknown34[i] = 0;
    }
    Unknown70.setOwner(this);
    Unknown70.func_00132F40(&Instance->m_fvMin, &Instance->m_fvMax);
    D_002852F8.getGame()->getBroadPhase()->func_00132090(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", __13cLapBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cLapBoostNode::cLapBoostNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cLapBoostNodeState*>(this)), sizeof(cLapBoostNodeState));
    ASSERT(cLapBoostNodeState::StateSize == sizeof(cLapBoostNodeState));
    Unknown70.setOwner(this);
    Unknown70.func_00132F40(&Instance->m_fvMin, &Instance->m_fvMax);
    D_002852F8.getGame()->getBroadPhase()->func_00132090(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", _$_13cLapBoostNode);
#ifdef SKIP_ASM
cLapBoostNode::~cLapBoostNode()
{
    D_002852F8.getGame()->getBroadPhase()->func_00132160(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", update__13cLapBoostNode);
#ifdef SKIP_ASM
// Carries the riders that touch it over the lap line: pulls each one to its middle once, slows him sideways and pushes
// him along.
void cLapBoostNode::update()
{
    short touched[6];
    for (int i = 0; i < D_002852F8.getGame()->Unknown1C->getNumRiders(); i++) {
        touched[i] = 0;
    }
    for (cBroadPhasePair* pair = Unknown70.Pairs; pair; pair = pair->Next[pair->func_00111098(&Unknown70)]) {
        cBxSortObjNode* owner = pair->getOtherChecked(&Unknown70)->Owner;
        if (owner->ObjNodeType != 0x1A) {
            continue;
        }
        cBoarder* rider = static_cast<cBoarderHandler*>(owner);
        if (StateUnknown28[rider->Unknown460] >= rider->Unknown114) {
            StateUnknown28[rider->Unknown460]--;
        }
        touched[rider->Unknown460] = 1;
        if (StateUnknown28[rider->Unknown460] < 0) {
            continue;
        }
        if (rider->Unknown424 == 6) {
            static_cast<t4Vector&>(rider->Unknown150) *= 0.95f;
            continue;
        }
        if (rider->Unknown424 == 5) {
            rider->Unknown150.Vector.X *= 0.95f;
            rider->Unknown150.Vector.Y *= 0.95f;
            // The rider's body while he wipes out.
            rider->Unknown5AE0->cWipeOutMotion::Unknown70.setV(static_cast<t4Vector&>(rider->Unknown150));
        }
        t4Vector offset((Instance->m_fvMax + Instance->m_fvMin) * 0.5f, 1.0f);
        offset -= static_cast<t4Vector&>(rider->Unknown140);
        offset.Vector.Z = 0.0f;
        if (~offset <= 1000.0f || StateUnknown34[rider->Unknown460]) {
            if (StateUnknown34[rider->Unknown460] == 0) {
                offset = !offset;
                offset *= 20.0f;
                offset.Vector.Z = 10.0f;
                static_cast<t4Vector&>(rider->Unknown140) += offset;
            }
            rider->Unknown150[0] *= 0.92f;
            rider->Unknown150[1] *= 0.92f;
            StateUnknown34[rider->Unknown460] = 1;
            t4Vector& velocity = static_cast<t4Vector&>(rider->Unknown150);
            float speed = StateMaxSpeed - velocity * StateUnknown10;
            if (speed > 0.0f) {
                t4Vector push = StateUnknown10 * (speed * StateDrag * (1.0f / 60.0f));
                velocity += push;
                rider->Unknown160 = ~velocity;
            }
        }
    }
    for (int i = 0; i < D_002852F8.getGame()->Unknown1C->getNumRiders(); i++) {
        if (touched[i] == 0) {
            StateUnknown34[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__13cLapBoostNode);
#ifdef SKIP_ASM
void cLapBoostNode::loseFocus()
{
}
#endif

INCLUDE_ASM("object/railmannode", expire__13cLapBoostNodeb);
#ifdef SKIP_ASM
void cLapBoostNode::expire(const bool runscript)
{
    ASSERT(Instance != 0);
    if (runscript) {
        runExpireScript();
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cLapBoostNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cLapBoostNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cLapBoostNodeState* state = this;
    state->StateSize = sizeof(cLapBoostNodeState);
    state->StateMarker = 0xDEADBF0D;
    data->write(reinterpret_cast<const char*>(state), sizeof(cLapBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __16cRandomBoostNodeiP15tInstanceRecordP20tMakeRandomBoostData);
#ifdef SKIP_ASM
cRandomBoostNode::cRandomBoostNode(const int bucket, tInstanceRecord* inst, tMakeRandomBoostData* data)
    : cBoostNode(bucket, 0x10, inst, data)
{
    StateUnknown10 = t4Vector(data->X, data->Y, data->Z, 0.0f);
    MEM_fill(StateUnknown80, 0, 6);
    for (int i = 0; i < 6; i++) {
        StateUnknown20[i] = t4Vector(1e10f, 1e10f, 1e10f, 1e10f);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __16cRandomBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cRandomBoostNode::cRandomBoostNode(const int bucket, cBxReplayFrame* data) : cBoostNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cRandomBoostNodeState*>(this)), sizeof(cRandomBoostNodeState));
    ASSERT(cRandomBoostNodeState::StateSize == sizeof(cRandomBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", applyBoost__16cRandomBoostNodeP8cBoarder);
#ifdef SKIP_ASM
// Pushes a rider along a direction of its own: one picked at random between the node's two when it first gets here.
void cRandomBoostNode::applyBoost(cBoarder* rider)
{
    t4Vector& direction = StateUnknown20[rider->Unknown460];
    if (direction.Vector.X == 1e10f) {
        t4Vector range = Boost - StateUnknown10;
        direction = (Boost + StateUnknown10) * 0.5f;
        range.Vector.X = EA::Math::fAbs(range.Vector.X) * 0.5f;
        range.Vector.Y = EA::Math::fAbs(range.Vector.Y) * 0.5f;
        range.Vector.Z = EA::Math::fAbs(range.Vector.Z) * 0.5f;
        if (range.Vector.X > 0.005f) {
            direction.Vector.X += AIfrand(-range.Vector.X, range.Vector.X);
        }
        if (range.Vector.Y > 0.005f) {
            direction.Vector.Y += AIfrand(-range.Vector.Y, range.Vector.Y);
        }
        if (range.Vector.Z > 0.005f) {
            direction.Vector.Z += AIfrand(-range.Vector.Z, range.Vector.Z);
        }
        direction = !direction;
    }
    t4Vector& velocity = static_cast<t4Vector&>(rider->Unknown150);
    float speed = MaxSpeed - velocity * direction;
    if (speed > 0.0f) {
        t4Vector push = direction * (speed * Drag * (1.0f / 60.0f));
        velocity += push;
    }
    StateUnknown80[rider->Unknown460] = 1;
}
#endif

INCLUDE_ASM("object/railmannode", boostStart__16cRandomBoostNode);
#ifdef SKIP_ASM
void cRandomBoostNode::boostStart()
{
    MEM_fill(StateUnknown80, 0, 6);
}
#endif

INCLUDE_ASM("object/railmannode", boostEnd__16cRandomBoostNode);
#ifdef SKIP_ASM
void cRandomBoostNode::boostEnd()
{
    if (Time <= 0) {
        for (int i = 0; i < D_002852F8.getGame()->Unknown1C->getNumRiders(); i++) {
            if (StateUnknown80[i] == 0) {
                StateUnknown20[i].Vector.X = 1e10f;
            }
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__16cRandomBoostNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRandomBoostNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBoostNode::writeToReplayFrame(data);
    cRandomBoostNodeState* state = this;
    state->StateSize = sizeof(cRandomBoostNodeState);
    state->StateMarker = 0xDEADBF16;
    data->write(reinterpret_cast<const char*>(state), sizeof(cRandomBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __11cZBoostNodeiP15tInstanceRecordP15tMakeZBoostData);
#ifdef SKIP_ASM
cZBoostNode::cZBoostNode(const int bucket, tInstanceRecord* inst, tMakeZBoostData* data) : cControllerNode(bucket, 0x12, inst)
{
    StateUnknown10 = t4Vector(data->BoostX, data->BoostY, data->BoostZ, 0.0f);
    StateMaxSpeed = data->MaxSpeed * 100.0f;
    StateDrag = data->Drag;
    StateUnknown2C = data->Unknown20;
    MEM_fill(StateUnknown34, 0, 6);
    Unknown70.setOwner(this);
    Unknown70.func_00132F40(&Instance->m_fvMin, &Instance->m_fvMax);
    D_002852F8.getGame()->getBroadPhase()->func_00132090(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", __11cZBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cZBoostNode::cZBoostNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cZBoostNodeState*>(this)), sizeof(cZBoostNodeState));
    ASSERT(cZBoostNodeState::StateSize == sizeof(cZBoostNodeState));
    Unknown70.setOwner(this);
    Unknown70.func_00132F40(&Instance->m_fvMin, &Instance->m_fvMax);
    D_002852F8.getGame()->getBroadPhase()->func_00132090(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", _$_11cZBoostNode);
#ifdef SKIP_ASM
cZBoostNode::~cZBoostNode()
{
    D_002852F8.getGame()->getBroadPhase()->func_00132160(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", update__11cZBoostNode);
#ifdef SKIP_ASM
// 96%: retail loads 0.0f again inside the first loop; ours keeps it in $f20 across both loops. Loop forms and the pair accessor in line were tried.
// Lifts the riders that touch it to its height, then pushes them along until they are above it. Expires when nobody
// is being lifted.
void cZBoostNode::update()
{
    bool alive = false;
    cBroadPhasePair* pair = Unknown70.Pairs;
    while (pair) {
        ASSERT(&Unknown70 == pair->Boxes[0] || &Unknown70 == pair->Boxes[1]);
        int other = !pair->func_00111098(&Unknown70);
        cBxSortObjNode* owner = pair->Boxes[other]->Owner;
        if (owner->ObjNodeType == 0x1A) {
            cBoarder* rider = static_cast<cBoarderHandler*>(owner);
            tCollideInfo collide;
            cWorldBoarder shape(&rider->Unknown470, true);
            if (func_001223C8(&shape, &collide) > 0.0f) {
                StateUnknown34[rider->Unknown460] = 1;
            }
        }
        pair = pair->Next[pair->func_00111098(&Unknown70)];
    }
    for (int i = 0; i < D_002852F8.getGame()->Unknown1C->getNumRiders(); i++) {
        if (StateUnknown34[i]) {
            cBoarder* rider = D_002852F8.getGame()->Unknown1C->Boarders[i];
            float height = rider->Unknown140.Vector.Z;
            if (height < StateUnknown2C) {
                if (StateUnknown2C - height < 40000.0f) {
                    rider->Unknown140.Vector.Z = StateUnknown2C;
                } else {
                    if (rider->Unknown424 == 5) {
                        rider->func_00109448(t4Vector(rider->Unknown140), t4Vector(rider->Unknown150), 0,
                                             rider->Unknown1B0, 0.0f);
                    }
                    t4Vector& velocity = rider->Unknown150;
                    float speed = StateMaxSpeed - velocity * StateUnknown10;
                    if (speed > 0.0f) {
                        t4Vector push = StateUnknown10 * (speed * StateDrag * (1.0f / 60.0f));
                        velocity += push;
                    }
                    rider->Unknown150.Vector.X = 0.0f;
                    rider->Unknown150.Vector.Y = 0.0f;
                }
                alive = true;
            } else {
                StateUnknown34[i] = 0;
            }
        }
    }
    if (!alive) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__11cZBoostNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cZBoostNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cZBoostNodeState* state = this;
    state->StateSize = sizeof(cZBoostNodeState);
    state->StateMarker = 0xDEADBF27;
    data->write(reinterpret_cast<const char*>(state), sizeof(cZBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __13cUVScrollNodeiiP15tInstanceRecordP17tMakeUVScrollData);
#ifdef SKIP_ASM
// 88%: same instructions; the stores to 0x44, 0x48 and 0x60 and two loads from the data come in another order.
cUVScrollNode::cUVScrollNode(const int bucket, const int type, tInstanceRecord* inst, tMakeUVScrollData* data)
    : cControllerNode(bucket, type, inst)
{
    Unknown50 = data;
    StateUnknown0C = EA::Math::floatToInt(data->Unknown20 * 60.0f);
    UVOffset.Vector.X = 0;
    UVOffset.Vector.Y = 0;
    Unknown64 = 0;
    TimeOn = data->TimeOn;
    StateUnknown1C = 1;
    TimeOff = data->TimeOff;
    StateUnknown18 = 0;
    StateUnknown08 = data->Unknown0C;
    func_00128870();
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/railmannode", __13cUVScrollNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cUVScrollNode::cUVScrollNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cUVScrollNodeState*>(this)), sizeof(cUVScrollNodeState));
    ASSERT(cUVScrollNodeState::StateSize == sizeof(cUVScrollNodeState));
    Unknown50 = reinterpret_cast<tMakeUVScrollData*>(func_00197D80(data, data));
    func_00128870();
}
#endif

INCLUDE_ASM("object/railmannode", func_00128870__13cUVScrollNode);
#ifdef SKIP_ASM
// 76%: same instructions in another order: retail reads the model's table, the model and its mesh count one by one between the four copies from the data (35 statement orders tried; this is the nearest).
// Takes the scroll and the times from the script data, and the count of the model's meshes.
void cUVScrollNode::func_00128870()
{
    tMakeUVScrollData* data = Unknown50;
    UVScroll.Vector.X = data->ScrollU;
    tUVScrollModel* model = getWorldModel(Instance);
    UVScroll.Vector.Y = data->ScrollV;
    TimeOn = data->TimeOn;
    TimeOff = data->TimeOff;
    Unknown64 = model->NumMeshes;
    ASSERT(Unknown64 < 128);
}
#endif

INCLUDE_ASM("object/railmannode", update__13cUVScrollNode);
#ifdef SKIP_ASM
// 98%: ours reads the flag at 0x48 once more after the turn-round, and two branches are not the likely form.
// Scrolls the texture for TimeOn seconds and rests for TimeOff. Types 1 and 2 turn round each time; type 1 also
// speeds up and slows down.
void cUVScrollNode::update()
{
    if (StateUnknown0C > 0) {
        if (--StateUnknown0C == 0) {
            expire(true);
            return;
        }
    }
    if (TimeOn <= 0.0f && TimeOff <= 0.0f) {
        return;
    }
    StateUnknown18 += 1.0f / 60.0f;
    if (StateUnknown1C) {
        if (TimeOn <= StateUnknown18) {
            StateUnknown18 = 0.0f;
            if (TimeOff > 0.0f) {
                StateUnknown1C = 0;
            }
            if (StateUnknown08 == 1 || StateUnknown08 == 2) {
                UVScroll = -UVScroll;
            }
        }
        if (StateUnknown1C) {
            if (StateUnknown08 == 1) {
                if (UVScroll.Vector.X < 0.0f) {
                    if (StateUnknown18 < TimeOn * 0.5f) {
                        UVOffset += UVScroll * StateUnknown18 / TimeOn;
                    } else {
                        UVOffset += UVScroll * (TimeOn - StateUnknown18) / TimeOn;
                    }
                } else {
                    float left = TimeOn - StateUnknown18;
                    if (left < TimeOn * 0.5f) {
                        UVOffset += UVScroll * left / TimeOn;
                    } else {
                        UVOffset += UVScroll * (TimeOn - left) / TimeOn;
                    }
                }
            } else {
                UVOffset += UVScroll;
            }
            if (UVOffset.Vector.X > 1.0f) {
                UVOffset.Vector.X -= 1.0f;
            } else if (UVOffset.Vector.X < -1.0f) {
                UVOffset.Vector.X += 1.0f;
            }
            if (UVOffset.Vector.Y > 1.0f) {
                UVOffset.Vector.Y -= 1.0f;
            } else if (UVOffset.Vector.Y < -1.0f) {
                UVOffset.Vector.Y += 1.0f;
            }
        }
    } else if (TimeOff <= StateUnknown18) {
        StateUnknown18 = 0.0f;
        if (TimeOn > 0.0f) {
            StateUnknown1C = 1;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00186DC8__13cUVScrollNode);
#ifdef SKIP_ASM
// 75%: the order of the box's corners against the model lookup, and the registers of the loop counters.
// Draws the instance with its scrolled UVs. Out of view it writes the offsets into the model's packets instead.
void cUVScrollNode::func_00186DC8()
{
    t2Vector offsets[128];
    tInstanceRecord* inst = Instance;
    for (int i = 0; i < Unknown64; i++) {
        offsets[i] = UVOffset;
    }
    tUVScrollModel* model = getWorldModel(inst);
    cUnknown295E90* graphics = &D_00295E90;
    t4Vector min(inst->m_fvMin, 1.0f);
    t4Vector max(inst->m_fvMax, 1.0f);
    if (graphics->func_001BE110(min, max) == 1) {
        tUVScrollMesh* mesh = model->Meshes[0];
        for (int i = 0; i < model->NumMeshes; i++) {
            tUVScrollPacketWord* word = mesh->Unknown34;
            word->Value = 0x3000000005000001;
            word++;
            word->Value = static_cast<long>(EA::Math::floatToInt(offsets[i].Vector.X * 4096.0f))
                          | (static_cast<long>(EA::Math::floatToInt(offsets[i].Vector.Y * 4096.0f)) << 32);
        }
    } else {
        D_002913B0.func_001CB238(5, 0);
        tWorldMaterial* materials = getWorldMaterials();
        ASSERT((reinterpret_cast<int>(Instance) & 0xF) == 0);
        graphics->func_001BE6D8(model, materials, Instance, &Instance->Unknown40, 0, offsets);
        D_002913B0.func_001CB238(0, 0);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00128E08__13cUVScrollNodePii);
#ifdef SKIP_ASM
// 97%: the loop's copy of the mesh count is in another register ($t0 in retail).
// Draws the instance with only the listed meshes scrolled (the list is in rising order).
void cUVScrollNode::func_00128E08(int* meshes, int count)
{
    {
        t4Vector min(Instance->m_fvMin, 1.0f);
        t4Vector max(Instance->m_fvMax, 1.0f);
        if (D_00295E90.func_001BE110(min, max) == 1) {
            return;
        }
    }
    int numMeshes = Unknown64;
    t2Vector offsets[128];
    t2Vector zero(0.0f, 0.0f);
    int next = 0;
    for (int i = 0; i < numMeshes; i++) {
        if (next < count && meshes[next] == i) {
            offsets[i] = UVOffset;
            next++;
        } else {
            offsets[i] = zero;
        }
    }
    D_002913B0.func_001CB238(5, 0);
    cUnknown295E90* graphics = &D_00295E90;
    tUVScrollModel* model = getWorldModel(Instance);
    tWorldMaterial* materials = getWorldMaterials();
    ASSERT((reinterpret_cast<int>(Instance) & 0xF) == 0);
    graphics->func_001BE6D8(model, materials, Instance, &Instance->Unknown40, 0, offsets);
    D_002913B0.func_001CB238(0, 0);
}
#endif

INCLUDE_ASM("object/railmannode", signal__13cUVScrollNodeif);
#ifdef SKIP_ASM
// The signals set the scroll speed (1, 2), the on and off times (3, 4) and the offset (5, 6); values out of
// range are ignored.
void cUVScrollNode::signal(int signal, float arg)
{
    if (signal == 1 || signal == 2) {
        if (arg >= -1.0f && arg <= 1.0f) {
            if (signal == 1) {
                UVScroll.Vector.X = arg;
            } else {
                UVScroll.Vector.Y = arg;
            }
        }
    } else if (signal == 3 || signal == 4) {
        if (arg >= 0.0f && arg <= 60.0f) {
            if (signal == 3) {
                TimeOn = arg;
            } else {
                TimeOff = arg;
            }
        }
    } else if (signal == 5 || signal == 6) {
        if (arg >= -4.0f && arg <= 4.0f) {
            if (signal == 5) {
                UVOffset.Vector.X = arg;
            } else {
                UVOffset.Vector.Y = arg;
            }
        }
    }
    if (signal < 1 || signal > 6) {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cUVScrollNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cUVScrollNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cUVScrollNodeState* state = this;
    state->StateSize = sizeof(cUVScrollNodeState);
    state->StateMarker = 0xDEADBF23;
    data->write(reinterpret_cast<const char*>(state), sizeof(cUVScrollNodeState));
    func_00197EA0(data, reinterpret_cast<char*>(Unknown50), data);
}
#endif

INCLUDE_ASM("object/railmannode", __8cTexFlip);
#ifdef SKIP_ASM
cTexFlip::cTexFlip()
{
    Instance = 0;
    TexIndex = 0;
    NumMaterials = 0;
}
#endif

INCLUDE_ASM("object/railmannode", func_00129170__8cTexFlipP15tInstanceRecordi);
#ifdef SKIP_ASM
// 85%: retail keeps the address of Materials in a register through the loop and texIndex on the stack; ours keeps texIndex in the register.
// Finds the materials of the instance's model that flip, four at most, and picks the texture.
void cTexFlip::func_00129170(tInstanceRecord* inst, int texIndex)
{
    Instance = inst;
    tUVScrollModel* model = getWorldModel(inst);
    NumMaterials = 0;
    tUVScrollMesh** mesh = model->Meshes;
    for (int i = 0; i < model->NumMeshes && NumMaterials < 4; i++, mesh++) {
        tWorldMaterial* material = &getWorldMaterials()[(*mesh)->Material];
        if (material->TexFlip != -1) {
            int j;
            for (j = 0; j < NumMaterials; j++) {
                if (Materials[j] == material) {
                    break;
                }
            }
            if (j >= NumMaterials) {
                Flips[NumMaterials] = func_00223350(&D_00299CC8.Resolver.RefMan, material->TexFlip);
                Materials[NumMaterials] = material;
                NumMaterials++;
            }
        }
    }
    func_001293C8(texIndex);
    ASSERT(NumMaterials != 0);
    ASSERT(TexIndex >= 0 && TexIndex < Flips[0]->NumTextures);
}
#endif

INCLUDE_ASM("object/railmannode", func_00129308__8cTexFlipPiT1);
#ifdef SKIP_ASM
// 90%: the registers of the loop counter and the count found are swapped.
// Lists the meshes of the instance's model whose material flips, nine at most.
void cTexFlip::func_00129308(int* meshes, int* count)
{
    int i;
    for (i = 8; i >= 0; i--) {
        meshes[i] = -1;
    }
    tUVScrollModel* model = getWorldModel(Instance);
    int found = 0;
    for (i = 0; i < model->NumMeshes && found < 9; i++) {
        if (getWorldMaterials()[model->Meshes[i]->Material].TexFlip != -1) {
            *meshes++ = i;
            found++;
        }
    }
    *count = found;
}
#endif

INCLUDE_ASM("object/railmannode", func_001293C8__8cTexFlipi);
#ifdef SKIP_ASM
// Picks the texture to show: a negative index is a random one, then it is kept inside the flip's textures.
void cTexFlip::func_001293C8(int index)
{
    ASSERT(Instance != 0);
    if (index < 0) {
        if (Flips[0]->NumTextures >= 3) {
            index = EA::Math::floatToInt(EA::Math::fCeil(frand(1.0f, static_cast<float>(Flips[0]->NumTextures))));
        } else {
            index = 1;
        }
    }
    if (index >= Flips[0]->NumTextures) {
        index = Flips[0]->NumTextures - 1;
    }
    TexIndex = index;
}
#endif

INCLUDE_ASM("object/railmannode", func_00129498__8cTexFlipPi);
#ifdef SKIP_ASM
// Gives the materials the flip's texture; saved gets the textures they had.
void cTexFlip::func_00129498(int* saved)
{
    for (int i = 0; i < NumMaterials; i++) {
        saved[i] = Materials[i]->Texture;
    }
    for (int j = 0; j < NumMaterials; j++) {
        Materials[j]->Texture = Flips[j]->Textures[TexIndex];
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00129510__8cTexFlipPi);
#ifdef SKIP_ASM
void cTexFlip::func_00129510(int* saved)
{
    for (int i = 0; i < NumMaterials; i++) {
        Materials[i]->Texture = saved[i];
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00129548__8cTexFlip);
#ifdef SKIP_ASM
// 64%: the manager's address and the box's second corner are set up in another order.
// Draws the instance with the flip's texture, if it is in view.
void cTexFlip::func_00129548()
{
    {
        t4Vector min(Instance->m_fvMin, 1.0f);
        t4Vector max(Instance->m_fvMax, 1.0f);
        if (D_00295E90.func_001BE110(min, max) == 1) {
            return;
        }
    }
    int saved[4];
    func_00129498(saved);
    func_001295F8();
    func_00129510(saved);
}
#endif

INCLUDE_ASM("object/railmannode", func_001295F8__8cTexFlip);
#ifdef SKIP_ASM
void cTexFlip::func_001295F8()
{
    D_002913B0.func_001CB238(5, 0);
    cUnknown295E90* graphics = &D_00295E90;
    tUVScrollModel* model = getWorldModel(Instance);
    tWorldMaterial* materials = getWorldMaterials();
    ASSERT((reinterpret_cast<int>(Instance) & 0xF) == 0);
    graphics->func_001BE6D8(model, materials, Instance, &Instance->Unknown40, 0, 0);
    D_002913B0.func_001CB238(0, 0);
}
#endif

INCLUDE_ASM("object/railmannode", __12cTexFlipNodeiP15tInstanceRecordP16tMakeTexFlipData);
#ifdef SKIP_ASM
// 99%: only the register that holds 0x3F800000 in the random number ($a0 in retail, $a1 in ours).
cTexFlipNode::cTexFlipNode(const int bucket, tInstanceRecord* inst, tMakeTexFlipData* data)
    : cControllerNode(bucket, 0xB, inst)
{
    StateUnknown0C = EA::Math::floatToInt(data->Unknown18 * 60.0f);
    StateUnknown14 = data->Unknown14 * (1.0f / 60.0f);
    StateUnknown10 = 0;
    if (data->StartId < StateUnknown10) {
        StateUnknown1C = EA::Math::floatToInt(EA::Math::fCeil(frand(StateUnknown10, StateUnknown10 + 7.0f)));
    } else {
        StateUnknown1C = data->StartId;
    }
    if (data->StartId == -2.0f) {
        StateUnknown28 = 1;
    } else {
        StateUnknown28 = 0;
    }
    ASSERT(StateUnknown1C >= 0 && StateUnknown1C < 8);
    Unknown58.func_00129170(Instance, StateUnknown1C);
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/railmannode", __12cTexFlipNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cTexFlipNode::cTexFlipNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cTexFlipNodeState*>(this)), sizeof(cTexFlipNodeState));
    ASSERT(cTexFlipNodeState::StateSize == sizeof(cTexFlipNodeState));
    Unknown58.func_00129170(Instance, StateUnknown1C);
}
#endif

INCLUDE_ASM("object/railmannode", update__12cTexFlipNode);
#ifdef SKIP_ASM
// Shows the next texture each time the rate has added up to one: the next or the one before, or any at random.
void cTexFlipNode::update()
{
    if (StateUnknown0C > 0) {
        if (--StateUnknown0C == 0) {
            expire(true);
            return;
        }
    }
    if (StateUnknown14 > 0.0f) {
        StateUnknown10 += StateUnknown14;
        if (StateUnknown10 >= 1.0f) {
            StateUnknown10 -= 1.0f;
            if (StateUnknown20 == 0) {
                if (StateUnknown28 && Unknown58.getNumTextures() >= 2) {
                    StateUnknown1C = EA::Math::floatToInt(EA::Math::fCeil(frand(0.0f, static_cast<float>(Unknown58.getNumTextures() - 1))));
                } else {
                    StateUnknown1C++;
                    if (StateUnknown1C >= Unknown58.getNumTextures()) {
                        StateUnknown1C = 0;
                    }
                }
            } else {
                if (StateUnknown28 && Unknown58.getNumTextures() >= 2) {
                    StateUnknown1C = EA::Math::floatToInt(EA::Math::fCeil(frand(0.0f, static_cast<float>(Unknown58.getNumTextures() - 1))));
                } else {
                    StateUnknown1C--;
                    if (StateUnknown1C < 0) {
                        StateUnknown1C = Unknown58.getNumTextures() - 1;
                    }
                }
            }
            Unknown58.func_001293C8(StateUnknown1C);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00186DC8__12cTexFlipNode);
#ifdef SKIP_ASM
void cTexFlipNode::func_00186DC8()
{
    Unknown58.func_00129548();
}
#endif

INCLUDE_ASM("object/railmannode", signal__12cTexFlipNodeif);
#ifdef SKIP_ASM
// Signal 1 sets the rate, 2 the texture, 3 shows the next one.
void cTexFlipNode::signal(int signal, float arg)
{
    if (signal == 1) {
        StateUnknown14 = arg;
    } else if (signal == 2) {
        if (arg >= 0.0f && arg <= 7.0f) {
            StateUnknown1C = EA::Math::floatToInt(EA::Math::fCeil(arg));
            Unknown58.func_001293C8(StateUnknown1C);
        }
    } else if (signal == 3) {
        StateUnknown1C++;
        if (StateUnknown1C >= Unknown58.getNumTextures()) {
            StateUnknown1C = 1;
        }
        Unknown58.func_001293C8(StateUnknown1C);
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__12cTexFlipNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cTexFlipNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cTexFlipNodeState* state = this;
    state->StateSize = sizeof(cTexFlipNodeState);
    state->StateMarker = 0xDEADBF1E;
    data->write(reinterpret_cast<const char*>(state), sizeof(cTexFlipNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __10cFenceNodeiP15tInstanceRecordP14tMakeFenceDataPC12tCollideInfo);
#ifdef SKIP_ASM
// A hit makes it: the force is the hit's speed along the mesh's normal (or the hit's own normal without a mesh), and
// both neighbours are set off at once.
cFenceNode::cFenceNode(const int bucket, tInstanceRecord* inst, tMakeFenceData* data, const tCollideInfo* collide)
    : cControllerNode(bucket, 0xC, inst)
{
    FenceData = data;
    setupFence();
    float force;
    if (GridMesh) {
        force = GridMesh->Unknown40 * collide->Direct;
        force *= EA::Math::fAbs(collide->Vel) * 0.001f;
    } else {
        force = collide->Reflect * collide->Direct;
        force *= EA::Math::fAbs(collide->Vel) * 0.001f;
    }
    setForce(force);
    if (NextInstance) {
        makeNeighbour(NextInstance, true);
    }
    if (PrevInstance) {
        makeNeighbour(PrevInstance, false);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __10cFenceNodeiP15tInstanceRecordP14tMakeFenceDatabf);
#ifdef SKIP_ASM
cFenceNode::cFenceNode(const int bucket, tInstanceRecord* inst, tMakeFenceData* data, bool next, float force)
    : cControllerNode(bucket, 0xC, inst)
{
    FenceData = data;
    setupFence();
    setForce(force);
    NextPropTime = 4;
    PrevPropTime = 4;
}
#endif

INCLUDE_ASM("object/railmannode", _$_10cFenceNode);
#ifdef SKIP_ASM
cFenceNode::~cFenceNode()
{
    if (GridMesh) {
        reinterpret_cast<cUnknownGame34*>(D_002852F8.getGame()->Unknown3C)->func_001BFED8(GridMesh);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __10cFenceNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cFenceNode::cFenceNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    cFenceNodeState* state = this;
    FenceData = reinterpret_cast<tMakeFenceData*>(func_00197D80(data, data));
    setupFence();
    data->read(reinterpret_cast<char*>(state), sizeof(cFenceNodeState));
    ASSERT(cFenceNodeState::StateSize == sizeof(cFenceNodeState));
    NextPropTime = 4;
    PrevPropTime = 4;
}
#endif

INCLUDE_ASM("object/railmannode", makeNeighbour__10cFenceNodeP15tInstanceRecordb);
#ifdef SKIP_ASM
// Passes half the force on to a neighbour: to its fence node if it has one, or to a new one.
void cFenceNode::makeNeighbour(tInstanceRecord* pInst, bool bNext)
{
    if (pInst) {
        float force;
        if (ForceStep < 0.0f) {
            force = ForceMax * 0.5f;
        } else {
            force = ForceMax * -0.5f;
        }
        cControllerNode* node = pInst->m_pActiveNode;
        if (node) {
            if (isNodeType(node, 0xC) && EA::Math::fAbs(force) >= 0.25f) {
                if (bNext) {
                    if (NextInstance && NextInstance->m_pActiveNode) {
                        static_cast<cFenceNode*>(NextInstance->m_pActiveNode)->neighbourCollide(bNext, force);
                    }
                } else {
                    if (PrevInstance && PrevInstance->m_pActiveNode) {
                        static_cast<cFenceNode*>(PrevInstance->m_pActiveNode)->neighbourCollide(false, force);
                    }
                }
            }
        } else {
            new ("Fence", 0x40000000) cFenceNode(3, pInst, FenceData, bNext, force);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", neighbourCollide__10cFenceNodebf);
#ifdef SKIP_ASM
void cFenceNode::neighbourCollide(bool bNext, float force)
{
    setForce(force);
    if (bNext) {
        if (!NextPropTime) {
            NextPropTime = 4;
        }
    } else {
        if (!PrevPropTime) {
            PrevPropTime = 4;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", update__10cFenceNode);
#ifdef SKIP_ASM
void cFenceNode::update()
{
    if (NextPropTime > 0 && --NextPropTime == 0) {
        makeNeighbour(NextInstance, true);
    }
    if (PrevPropTime > 0 && --PrevPropTime == 0) {
        makeNeighbour(PrevInstance, false);
    }
    Force += ForceStep;
    if (ForceMax < 0.01f && EA::Math::fAbs(Force) < 0.01f) {
        expire(true);
        return;
    }
    if (ForceStep >= 0.0f) {
        if (Force >= ForceMax) {
            Force = ForceMax;
            ForceMax *= 0.5f;
            ForceStep = -ForceMax * 0.1f;
        }
    } else {
        if (Force <= -ForceMax) {
            Force = -ForceMax;
            ForceMax *= 0.5f;
            ForceStep = ForceMax * 0.1f;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", setupFence__10cFenceNode);
#ifdef SKIP_ASM
// Finds the neighbours, makes the mesh and takes the instance's points for it.
void cFenceNode::setupFence()
{
    MEM_fill(Offsets, 0, sizeof(Offsets));
    Type = FenceData->Type;
    NextInstance = 0;
    Flexibility = FenceData->Flexibility;
    ForceMax = 0.0f;
    Force = 0.0f;
    ForceStep = 0.0f;
    PrevInstance = 0;
    GridMesh = 0;
    if (!(Instance->m_iFlags & 0x400)) {
        NextInstance = func_002237F8(&D_00299CC8, Instance->UnknownC8);
    }
    if (!(Instance->m_iFlags & 0x200)) {
        PrevInstance = func_002237F8(&D_00299CC8, Instance->UnknownC4);
    }
    Instance->m_iFlags = (Instance->m_iFlags & ~4u) | 2;
    GridMesh = reinterpret_cast<cUnknownGame34*>(D_002852F8.getGame()->Unknown3C)->func_001BFE80();
    if (GridMesh) {
        Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
        GridMesh->func_001BFF98(Instance, Top, Base);
        Flexibility *= 1.0f / getWorldModel(Instance)->Unknown10 * 32768.0f;
    }
}
#endif

INCLUDE_ASM("object/railmannode", updateGrid__10cFenceNode);
#ifdef SKIP_ASM
// Bends the fence into a half sine wave along its length, scaled by the force and the fence's flexibility. The
// first and the last point stay where they are.
void cFenceNode::updateGrid()
{
    t4Vector amplitude(200.0f, 0.0f, -5.0f, 0.0f);
    amplitude *= Force * Flexibility;
    t4Vector* offset = &Offsets[1];
    int i;
    for (i = 1; i < 8; i++) {
        *offset++ = amplitude * D_00277BC0[i];
    }
    for (int j = 0; j < 7; j++) {
        *offset++ = amplitude * D_00277BC0[8 - j];
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00122C68__10cFenceNodePC11tScriptPoseT1P12tScriptRider);
#ifdef SKIP_ASM
// Something hit the fence: it takes the force and passes it to both neighbours.
// tScriptPose is the collision record that this file knows as tCollideInfo.
void cFenceNode::func_00122C68(const tScriptPose* start, const tScriptPose* end, tScriptRider* rider)
{
    const tCollideInfo* collide = reinterpret_cast<const tCollideInfo*>(start);
    if (ForceMax >= 1.0f) {
        return;
    }
    setForce(collide->Reflect * collide->Direct * (collide->Vel * 0.001f));
    if (NextPropTime == 0) {
        NextPropTime = 4;
    }
    // This game sets the first timer here too (SSX Tricky sets PrevPropTime).
    if (PrevPropTime == 0) {
        NextPropTime = 4;
    }
}
#endif

INCLUDE_ASM("object/railmannode", setForce__10cFenceNodef);
#ifdef SKIP_ASM
void cFenceNode::setForce(float force)
{
    ForceMax += EA::Math::fAbs(force);
    if (ForceMax > 1.0f) {
        ForceMax = 1.0f;
    }
    if (ForceStep == 0.0f) {
        if (force < 0.0f) {
            ForceStep = ForceMax * -0.1f;
        } else {
            ForceStep = ForceMax * 0.1f;
        }
    } else if (ForceStep < 0.0f) {
        ForceStep = ForceMax * -0.1f;
    } else {
        ForceStep = ForceMax * 0.1f;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00186DC8__10cFenceNode);
#ifdef SKIP_ASM
// 94%: only the store of the point's z to the stack comes too early in each of the eight copies (retail has it after the three short stores).
// Draws the mesh when it is in view: twelve columns along the points and then five more from the twelfth on, each
// point moved by its offset (the offsets are taken from the last one back). Only a type 1 fence moves its base.
void cFenceNode::func_00186DC8()
{
    if (!GridMesh) {
        return;
    }
    {
        t4Vector min(Instance->m_fvMin, 1.0f);
        t4Vector max(Instance->m_fvMax, 1.0f);
        if (D_00295E90.func_001BE110(min, max) == 1) {
            return;
        }
    }
    updateGrid();
    tFenceColumn* column = GridMesh->func_001C06D0();
    t4Vector* top = Top;
    t4Vector* base = Base;
    t3Vector point;
    int i;
    if (Type == 1) {
        for (i = 11; i >= 0; i--) {
            point = *base + Offsets[i + 4];
            column->setBase(static_cast<short>(point.Vector.X), static_cast<short>(point.Vector.Y),
                            static_cast<short>(point.Vector.Z));
            base++;
            point = *top + Offsets[i + 4];
            column->setTop(static_cast<short>(point.Vector.X), static_cast<short>(point.Vector.Y),
                           static_cast<short>(point.Vector.Z));
            top++;
            column++;
        }
        base--;
        top--;
        for (i = 4; i >= 0; i--) {
            point = *base + Offsets[i];
            column->setBase(static_cast<short>(point.Vector.X), static_cast<short>(point.Vector.Y),
                            static_cast<short>(point.Vector.Z));
            base++;
            point = *top + Offsets[i];
            column->setTop(static_cast<short>(point.Vector.X), static_cast<short>(point.Vector.Y),
                           static_cast<short>(point.Vector.Z));
            top++;
            column++;
        }
    } else {
        for (i = 11; i >= 0; i--) {
            column->setBase(static_cast<short>(base->Vector.X), static_cast<short>(base->Vector.Y),
                            static_cast<short>(base->Vector.Z));
            base++;
            point = *top + Offsets[i + 4];
            column->setTop(static_cast<short>(point.Vector.X), static_cast<short>(point.Vector.Y),
                           static_cast<short>(point.Vector.Z));
            top++;
            column++;
        }
        base--;
        top--;
        for (i = 4; i >= 0; i--) {
            column->setBase(static_cast<short>(base->Vector.X), static_cast<short>(base->Vector.Y),
                            static_cast<short>(base->Vector.Z));
            base++;
            point = *top + Offsets[i];
            column->setTop(static_cast<short>(point.Vector.X), static_cast<short>(point.Vector.Y),
                           static_cast<short>(point.Vector.Z));
            top++;
            column++;
        }
    }
    tInstanceRecord* inst = Instance;
    ASSERT((reinterpret_cast<int>(inst) & 0xF) == 0);
    ASSERT((reinterpret_cast<int>(&inst->Unknown40) & 0xF) == 0);
    GridMesh->func_001C06F0(inst, &inst->Unknown40);
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__10cFenceNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFenceNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    func_00197EA0(data, reinterpret_cast<char*>(FenceData), data);
    cFenceNodeState* state = this;
    state->StateSize = sizeof(cFenceNodeState);
    state->StateMarker = 0xDEADBF03;
    data->write(reinterpret_cast<const char*>(state), sizeof(cFenceNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __9cFlagNodeiP15tInstanceRecordP13tMakeFlagData);
#ifdef SKIP_ASM
// A height or a rate of -1 in the script data is a random one; the wave starts at a random phase, and the height
// is scaled to the model's units.
cFlagNode::cFlagNode(const int bucket, tInstanceRecord* inst, tMakeFlagData* data) : cControllerNode(bucket, 0xD, inst)
{
    FlagData = data;
    func_0012AE78();
    if (StateHeight == -1.0f) {
        StateHeight = frand(5.0f, 50.0f) * (1.0f / 60.0f);
    }
    if (Unknown3C == -1.0f) {
        Unknown3C = frand(0.5f, 2.0f) * (1.0f / 60.0f);
    }
    StateUnknown44 = frand(0.0f, 1.0f);
    StateHeight *= 1.0f / getWorldModel(inst)->Unknown10 * 32768.0f;
}
#endif

INCLUDE_ASM("object/railmannode", __9cFlagNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cFlagNode::cFlagNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    cFlagNodeState* state = this;
    FlagData = reinterpret_cast<tMakeFlagData*>(func_00197D80(data, data));
    func_0012AE78();
    data->read(reinterpret_cast<char*>(state), sizeof(cFlagNodeState));
    ASSERT(cFlagNodeState::StateSize == sizeof(cFlagNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", _$_9cFlagNode);
#ifdef SKIP_ASM
cFlagNode::~cFlagNode()
{
    if (GridMesh) {
        reinterpret_cast<cUnknownGame34*>(D_002852F8.getGame()->Unknown3C)->func_001BFED8(GridMesh);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0012AE78__9cFlagNode);
#ifdef SKIP_ASM
void cFlagNode::func_0012AE78()
{
    MEM_fill(Offsets, 0, sizeof(Offsets));
    Type = FlagData->Type;
    Unknown3C = FlagData->Unknown10 * (1.0f / 60.0f);
    StateHeight = FlagData->Unknown14;
    StateUnknown08 = EA::Math::floatToInt(FlagData->Time * 60.0f);
    StateUnknown44 = 0.0f;
    GridMesh = 0;
    Instance->m_iFlags = (Instance->m_iFlags & ~4u) | 2;
    GridMesh = reinterpret_cast<cUnknownGame34*>(D_002852F8.getGame()->Unknown3C)->func_001BFE80();
    if (GridMesh) {
        Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
        GridMesh->func_001BFF98(Instance, Top, Base);
    }
}
#endif

INCLUDE_ASM("object/railmannode", update__9cFlagNode);
#ifdef SKIP_ASM
void cFlagNode::update()
{
    if (StateUnknown08 > 0) {
        if (--StateUnknown08 == 0) {
            expire(true);
            return;
        }
    }
    StateUnknown44 += Unknown3C;
    if (StateUnknown44 >= 1.0f) {
        StateUnknown44 -= 1.0f;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00186DC8__9cFlagNode);
#ifdef SKIP_ASM
// 96%: only the store of the point's z to the stack comes too early in each of the four copies (retail has it after the three short stores).
// Draws the mesh when it is in view, as cFenceNode does, with a sine wave along the flag that grows towards its
// free end.
void cFlagNode::func_00186DC8()
{
    if (!GridMesh) {
        return;
    }
    {
        t4Vector min(Instance->m_fvMin, 1.0f);
        t4Vector max(Instance->m_fvMax, 1.0f);
        if (D_00295E90.func_001BE110(min, max) == 1) {
            return;
        }
    }
    float phase = StateUnknown44 * -(2.0f * EA::Math::kPi);
    t4Vector* wave;
    float i;
    if (Type == 0) {
        wave = &Offsets[1];
        for (i = 1.0f; i < 16.0f; i += 1.0f) {
            float along = i * (1.0f / 16.0f);
            wave->Vector.X = StateHeight * along * func_00218240(phase + along * (2.0f * EA::Math::kPi));
            wave++;
        }
    } else {
        wave = &Offsets[15];
        for (i = 1.0f; i < 16.0f; i += 1.0f) {
            float along = i * (1.0f / 16.0f);
            wave->Vector.X = StateHeight * along * func_00218240(phase + along * (2.0f * EA::Math::kPi));
            wave--;
        }
    }
    tFenceColumn* column = GridMesh->func_001C06D0();
    t4Vector* top = Top;
    t4Vector* base = Base;
    t3Vector point;
    int j;
    for (j = 11; j >= 0; j--) {
        point = *base + Offsets[j + 4];
        column->setBase(static_cast<short>(point.Vector.X), static_cast<short>(point.Vector.Y),
                        static_cast<short>(point.Vector.Z));
        base++;
        point = *top + Offsets[j + 4];
        column->setTop(static_cast<short>(point.Vector.X), static_cast<short>(point.Vector.Y),
                       static_cast<short>(point.Vector.Z));
        top++;
        column++;
    }
    base--;
    top--;
    for (j = 4; j >= 0; j--) {
        point = *base + Offsets[j];
        column->setBase(static_cast<short>(point.Vector.X), static_cast<short>(point.Vector.Y),
                        static_cast<short>(point.Vector.Z));
        base++;
        point = *top + Offsets[j];
        column->setTop(static_cast<short>(point.Vector.X), static_cast<short>(point.Vector.Y),
                       static_cast<short>(point.Vector.Z));
        top++;
        column++;
    }
    tInstanceRecord* inst = Instance;
    ASSERT((reinterpret_cast<int>(inst) & 0xF) == 0);
    ASSERT((reinterpret_cast<int>(&inst->Unknown40) & 0xF) == 0);
    GridMesh->func_001C06F0(inst, &inst->Unknown40);
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__9cFlagNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFlagNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    func_00197EA0(data, reinterpret_cast<char*>(FlagData), data);
    cFlagNodeState* state = this;
    state->StateSize = sizeof(cFlagNodeState);
    state->StateMarker = 0xDEADBF04;
    data->write(reinterpret_cast<const char*>(state), sizeof(cFlagNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __12cCrackedNodeiP15tInstanceRecordP16tMakeCrackedDataPC12tCollideInfo);
#ifdef SKIP_ASM
cCrackedNode::cCrackedNode(const int bucket, tInstanceRecord* inst, tMakeCrackedData* data, const tCollideInfo* collide)
    : cControllerNode(bucket, 14, inst)
{
    ASSERT(collide != 0);
    StateUnknown08 = EA::Math::floatToInt(data->Time * 60.0f);
    StateUnknown10 = data->Unknown10;
    StateUnknown0C = 30;
    func_0012B788(collide);
    Instance->m_iFlags &= ~2u;
    Instance->m_iFlags |= 4;
    Unknown40.func_00129170(Instance, -1);
}
#endif

INCLUDE_ASM("object/railmannode", __12cCrackedNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cCrackedNode::cCrackedNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cCrackedNodeState*>(this)), sizeof(cCrackedNodeState));
    ASSERT(cCrackedNodeState::StateSize == sizeof(cCrackedNodeState));
    Unknown40.func_00129170(Instance, -1);
}
#endif

INCLUDE_ASM("object/railmannode", update__12cCrackedNode);
#ifdef SKIP_ASM
// Counts the node's times down; once its strength is used up it runs the instance's script or dies.
void cCrackedNode::update()
{
    if (StateUnknown08 > 0) {
        if (--StateUnknown08 == 0) {
            expire(true);
            return;
        }
    }
    if (StateUnknown0C > 0) {
        StateUnknown0C--;
    }
    if (StateUnknown10 <= 0.0f) {
        int script = func_00222970(&D_00299CC8, Instance, 4);
        if (script != -1) {
            new ("Script", 0x40000000) cScriptNode(3, script, Instance, 0, 0, 0);
        } else {
            func_001223F0();
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", expire__12cCrackedNodeb);
#ifdef SKIP_ASM
void cCrackedNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    if (StateUnknown08 >= 0) {
        Instance->m_iFlags &= 0xFFFF0100;
        Instance->m_iFlags |= Instance->m_iFlags >> 16;
        Instance->m_iFlags |= 2;
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__12cCrackedNode);
#ifdef SKIP_ASM
void cCrackedNode::loseFocus()
{
    if (StateUnknown08 >= 0) {
        Instance->m_iFlags &= 0xFFFF0000;
        Instance->m_iFlags |= Instance->m_iFlags >> 16;
        Instance->m_iFlags |= 2;
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00186DC8__12cCrackedNode);
#ifdef SKIP_ASM
void cCrackedNode::func_00186DC8()
{
    Unknown40.func_00129548();
}
#endif

INCLUDE_ASM("object/railmannode", signal__12cCrackedNodeif);
#ifdef SKIP_ASM
void cCrackedNode::signal(int signal, float arg)
{
    if (signal == 1) {
        StateUnknown08 = EA::Math::floatToInt(arg * 60.0f);
    } else if (signal == 2) {
        StateUnknown10 = arg;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00122C68__12cCrackedNodePC11tScriptPoseT1P12tScriptRider);
#ifdef SKIP_ASM
void cCrackedNode::func_00122C68(const tScriptPose* start, const tScriptPose* end, tScriptRider* rider)
{
    if (StateUnknown0C == 0) {
        func_0012B788(reinterpret_cast<const tCollideInfo*>(start));
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0012B788__12cCrackedNodePC12tCollideInfo);
#ifdef SKIP_ASM
// A hit wears the ice out by its force along the surface normal.
void cCrackedNode::func_0012B788(const tCollideInfo* collide)
{
    if (collide != 0 && StateUnknown10 > 0.0f) {
        StateUnknown10 -= __builtin_fabsf(collide->Direct * collide->Reflect * collide->Vel) * (36.0f * 0.001f);
        StateUnknown0C = 30;
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__12cCrackedNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cCrackedNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cCrackedNodeState* state = this;
    state->StateSize = 0x14;
    state->StateMarker = 0xDEADBEFF;
    data->write(reinterpret_cast<const char*>(state), sizeof(cCrackedNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __13cCrowdBoxNodeiP15tInstanceRecordP17tMakeCrowdBoxData);
#ifdef SKIP_ASM
cCrowdBoxNode::cCrowdBoxNode(const int bucket, tInstanceRecord* inst, tMakeCrowdBoxData* data)
    : cControllerNode(bucket, 0x11, inst)
{
    StateActive = 0;
    StateDepth = data->Depth * 100.0f;
    func_0012BA80();
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/railmannode", __13cCrowdBoxNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cCrowdBoxNode::cCrowdBoxNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    func_0012BA80();
    data->read(reinterpret_cast<char*>(static_cast<cCrowdBoxNodeState*>(this)), sizeof(cCrowdBoxNodeState));
    ASSERT(cCrowdBoxNodeState::StateSize == sizeof(cCrowdBoxNodeState));
    for (int i = 0; i < StateNumSingles; i++) {
        Singles[i] = reinterpret_cast<tMakeCrowdBoxData*>(func_00197D48(data, data));
    }
    for (int j = 0; j < StateNumDoubles; j++) {
        Doubles[j] = reinterpret_cast<tMakeCrowdBoxData*>(func_00197D48(data, data));
    }
    for (int k = 0; k < StateNumQuads; k++) {
        Quads[k] = reinterpret_cast<tMakeCrowdBoxData*>(func_00197D48(data, data));
    }
    if (StateActive) {
        func_0012BCE8();
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0012BA80__13cCrowdBoxNode);
#ifdef SKIP_ASM
void cCrowdBoxNode::func_0012BA80()
{
    MEM_fill(Rows, 0, sizeof(Rows));
    StateNumSingles = 0;
    StateNumDoubles = 0;
    StateNumQuads = 0;
    StateDetail = 0;
    DrawCount = 0;
    MEM_fill(Singles, 0, sizeof(Singles));
    MEM_fill(Doubles, 0, sizeof(Doubles));
    MEM_fill(Quads, 0, sizeof(Quads));
}
#endif

INCLUDE_ASM("object/railmannode", update__13cCrowdBoxNode);
#ifdef SKIP_ASM
// A crowd with no kinds goes; a set-up one moves to its next frames every fifth tick.
void cCrowdBoxNode::update()
{
    if (StateNumSingles <= 0 && StateNumDoubles <= 0 && StateNumQuads <= 0) {
        expire(false);
        return;
    }
    if (StateActive) {
        if (D_002852F8.getGame()->Unknown1C->Tick % 5 == 0) {
            func_0012BB88();
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0012BB88__13cCrowdBoxNode);
#ifdef SKIP_ASM
// Every model of every row goes to its next frame; after the ninth it starts again as a new kind.
void cCrowdBoxNode::func_0012BB88()
{
    tCrowdRow* row = Rows;
    for (int i = 0; i < 3; i++, row++) {
        tCrowdBlock* block = row->Blocks;
        for (int j = 0; j < 4; j += row->Width, block += row->Width) {
            if (block->Frame == 0) {
                block->Kind = func_0012C008(row);
                block->Frame = 1;
            }
            block->Frame++;
            if (block->Frame >= 9) {
                block->Frame = 0;
            }
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00122C20__13cCrowdBoxNodeP13tMakeNodeData);
#ifdef SKIP_ASM
// Adds a kind of spectator to the list of its type; each list takes four.
void cCrowdBoxNode::func_00122C20(tMakeNodeData* data)
{
    tMakeCrowdBoxData* kind = static_cast<tMakeCrowdBoxData*>(data);
    if (kind->Type == 2) {
        if (StateNumSingles < 4) {
            Singles[StateNumSingles++] = kind;
        }
    } else if (kind->Type == 1) {
        if (StateNumDoubles < 4) {
            Doubles[StateNumDoubles++] = kind;
        }
    } else {
        if (StateNumQuads < 4) {
            Quads[StateNumQuads++] = kind;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0012BCE8__13cCrowdBoxNode);
#ifdef SKIP_ASM
// Takes the instance's matrices and lays the rows out along it, then gives every block a random kind, frame and
// pictures.
void cCrowdBoxNode::func_0012BCE8()
{
    if (StateNumSingles <= 0 && StateNumDoubles <= 0 && StateNumQuads <= 0) {
        StateActive = 0;
        return;
    }
    tInstanceRecord* inst = Instance;
    ASSERT((reinterpret_cast<int>(inst) & 0xF) == 0);
    Transforms[0] = asCrowdMatrix(inst->m_fmTransform);
    Transforms[0].M[2][0] = -Transforms[0].M[2][0];
    Transforms[0].M[2][1] = -Transforms[0].M[2][1];
    Transforms[0].M[1][2] = 1.0f;
    Transforms[0].M[1][0] = 0.0f;
    Transforms[0].M[1][1] = 0.0f;
    Transforms[0].M[0][2] = 0.0f;
    Transforms[0].M[3][2] = 0.0f;
    Across = t4Vector(inst->m_fmTransform.Rows[0].Vector.X, inst->m_fmTransform.Rows[0].Vector.Y,
                      inst->m_fmTransform.Rows[0].Vector.Z, inst->m_fmTransform.Rows[0].Vector.W) * 200.0f;
    Back = t4Vector(inst->m_fmTransform.Rows[2].Vector.X, inst->m_fmTransform.Rows[2].Vector.Y,
                    inst->m_fmTransform.Rows[2].Vector.Z, inst->m_fmTransform.Rows[2].Vector.W) * -StateDepth;
    Origin = getMatrixPosition(inst->m_fmTransform);
    tInstanceRecord* inst2 = Instance;
    const tCrowdMatrix* second = &asCrowdMatrix(inst2->Unknown40);
    ASSERT((reinterpret_cast<int>(second) & 0xF) == 0);
    Transforms[1] = *second;
    Transforms[1].M[0][0] = -Transforms[1].M[0][0];
    Transforms[1].M[1][0] = -Transforms[1].M[1][0];
    Transforms[1].M[2][0] = -Transforms[1].M[2][0];
    Transforms[1].M[0][2] = -Transforms[1].M[0][2];
    Transforms[1].M[1][2] = -Transforms[1].M[1][2];
    Transforms[1].M[2][2] = -Transforms[1].M[2][2];
    const tCrowdMatrix* third = reinterpret_cast<const tCrowdMatrix*>(inst2->Unknown80);
    ASSERT((reinterpret_cast<int>(third) & 0xF) == 0);
    Transforms[2] = *third;
    func_0012C0B0(StateDetail);
    tCrowdRow* row = Rows;
    for (int i = 0; i < 3; i++, row++) {
        tCrowdBlock* block = row->Blocks;
        for (int j = 0; j < 4; j++, block++) {
            block->Kind = func_0012C008(row);
            block->Frame = BXrand() % row->NumKinds;
            block->Texture[0] = BXrand() & 7;
            block->Texture[1] = BXrand() & 7;
        }
    }
    func_0012BB88();
    StateActive = 1;
}
#endif

INCLUDE_ASM("object/railmannode", func_0012C008__13cCrowdBoxNodeP9tCrowdRow);
#ifdef SKIP_ASM
// A kind of the row's, by the kinds' chances; the first when none takes the draw.
int cCrowdBoxNode::func_0012C008(tCrowdRow* row)
{
    float draw = frand(0.0f, 1000.0f);
    for (int i = 0; i < row->NumKinds; i++) {
        if (draw <= row->Kinds[i]->Chance) {
            return i;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("object/railmannode", func_0012C0B0__13cCrowdBoxNodei);
#ifdef SKIP_ASM
// Picks the type each row is drawn with: the further away, the wider the models. A type the node has no kinds of
// is replaced by another.
void cCrowdBoxNode::func_0012C0B0(int detail)
{
    int fine = 0;
    int medium = 1;
    int coarse = 2;
    StateDetail = detail;
    if (StateNumSingles == 0) {
        fine = 1;
        if (StateNumDoubles == 0) {
            fine = 2;
            medium = 2;
        }
    } else if (StateNumDoubles == 0) {
        medium = 2;
        if (StateNumQuads == 0) {
            medium = 0;
            coarse = 0;
        }
    } else if (StateNumQuads == 0) {
        coarse = medium;
    }
    int row0;
    int row1;
    int row2;
    switch (StateDetail) {
    case 0:
        row0 = medium;
        row1 = fine;
        row2 = fine;
        break;
    case 1:
        row0 = medium;
        row1 = medium;
        row2 = fine;
        break;
    case 2:
        row0 = coarse;
        row1 = medium;
        row2 = fine;
        break;
    case 3:
        row0 = coarse;
        row1 = medium;
        row2 = medium;
        break;
    case 4:
        row0 = coarse;
        row1 = coarse;
        row2 = medium;
        break;
    case 5:
    default:
        row0 = coarse;
        row1 = coarse;
        row2 = coarse;
        break;
    }
    if (row0 == 1) {
        func_0012C390(0);
    } else if (row0 == 2) {
        func_0012C4A8(0);
    } else {
        func_0012C290(0);
    }
    if (row1 == 1) {
        func_0012C390(1);
    } else if (row1 == 2) {
        func_0012C4A8(1);
    } else {
        func_0012C290(1);
    }
    if (row2 == 1) {
        func_0012C390(2);
    } else if (row2 == 2) {
        func_0012C4A8(2);
    } else {
        func_0012C290(2);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0012C290__13cCrowdBoxNodei);
#ifdef SKIP_ASM
void cCrowdBoxNode::func_0012C290(int rowIndex)
{
    tCrowdRow* row = &Rows[rowIndex];
    if (StateNumSingles != 0) {
        row->NumModels = 4;
        row->Width = 1;
        row->NumKinds = StateNumSingles;
        row->Kinds = Singles;
        row->Visible = 1;
        t4Vector position = Back * static_cast<float>(rowIndex);
        position -= Across * 1.5f;
        tCrowdBlock* block = row->Blocks;
        for (int i = 0; i < 4; i++, block++) {
            block->Position = Origin + position;
            position += Across;
        }
    } else {
        row->Visible = 0;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0012C390__13cCrowdBoxNodei);
#ifdef SKIP_ASM
void cCrowdBoxNode::func_0012C390(int rowIndex)
{
    tCrowdRow* row = &Rows[rowIndex];
    if (StateNumDoubles != 0) {
        row->Width = 2;
        row->NumModels = 2;
        row->NumKinds = StateNumDoubles;
        row->Kinds = Doubles;
        row->Visible = 1;
        t4Vector position = Back * static_cast<float>(rowIndex);
        position -= Across;
        tCrowdBlock* block = row->Blocks;
        for (int i = 0; i < 4; i += 2, block += 2) {
            block->Position = Origin + position;
            position += Across * 2.0f;
            block->Kind %= row->NumKinds;
        }
    } else {
        row->Visible = 0;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0012C4A8__13cCrowdBoxNodei);
#ifdef SKIP_ASM
void cCrowdBoxNode::func_0012C4A8(int rowIndex)
{
    tCrowdRow* row = &Rows[rowIndex];
    if (StateNumQuads != 0) {
        row->Width = 4;
        row->NumModels = 1;
        row->NumKinds = StateNumQuads;
        row->Kinds = Quads;
        row->Visible = 1;
        t4Vector position = Back * static_cast<float>(rowIndex);
        tCrowdBlock* block = row->Blocks;
        for (int i = 0; i < 4; i += 4, block += 4) {
            block->Position = Origin + position;
            block->Kind %= row->NumKinds;
        }
    } else {
        row->Visible = 0;
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__13cCrowdBoxNodeif);
#ifdef SKIP_ASM
void cCrowdBoxNode::signal(int signal, float arg)
{
    if (signal == 1) {
        func_0012BCE8();
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00186DC8__13cCrowdBoxNode);
#ifdef SKIP_ASM
// Draws the rows when the instance is in view. Every sixteenth time it sets the detail by the distance to the
// camera.
void cCrowdBoxNode::func_00186DC8()
{
    if (!StateActive) {
        return;
    }
    {
        t4Vector min(Instance->m_fvMin, 1.0f);
        t4Vector max(Instance->m_fvMax, 1.0f);
        if (D_00295E90.func_001BE110(min, max) == 1) {
            return;
        }
    }
    if ((DrawCount++ & 0xF) == 0) {
        ASSERT((reinterpret_cast<int>(Instance) & 0xF) == 0);
        t4Vector distance = getMatrixPosition(Instance->m_fmTransform);
        cGame* game = D_002852F8.getGame();
        distance -= game->func_00181D28()->View.Position;
        int detail = EA::Math::floatToInt(~distance * 0.00128f);
        if (detail > 5) {
            detail = 5;
        }
        if (detail != StateDetail) {
            func_0012C0B0(detail);
        }
    }
    tCrowdRow* row = Rows;
    for (int i = 0; i < 3; i++, row++) {
        if (row->Visible) {
            if (row->Width == 1) {
                func_0012C788(row);
            } else if (row->Width == 2) {
                func_0012C968(row);
            } else {
                func_0012CBC8(row);
            }
        }
    }
}
#endif

#ifdef SKIP_ASM
// Descriptive name: the model a block shows now, that of the instance its kind names for the frame.
static inline tUVScrollModel* getCrowdModel(const tCrowdRow* row, const tCrowdBlock* block)
{
    return getWorldModel(func_002237F8(&D_00299CC8, row->Kinds[block->Kind]->Frames[block->Frame]));
}
#endif

INCLUDE_ASM("object/railmannode", func_0012C788__13cCrowdBoxNodeP9tCrowdRow);
#ifdef SKIP_ASM
// Draws a row of four models, each with two meshes.
void cCrowdBoxNode::func_0012C788(tCrowdRow* row)
{
    D_002913B0.func_001CB238(5, 0);
    tCrowdBlock* block = row->Blocks;
    for (int i = 0; i < 4; i++, block++) {
        setCrowdPosition(Transforms[0], block->Position);
        tUVScrollModel* model = getCrowdModel(row, block);
        ASSERT(model->NumMeshes == 2);
        tWorldMaterial* material;
        tTexFlipRecord* flip;
        tUVScrollMesh* mesh;
        mesh = model->Meshes[0];
        material = &getWorldMaterials()[mesh->Material];
        flip = func_00223350(&D_00299CC8.Resolver.RefMan, material->TexFlip);
        ASSERT(block->Texture[0] < flip->NumTextures);
        material->Texture = flip->Textures[block->Texture[0]];
        mesh = model->Meshes[1];
        material = &getWorldMaterials()[mesh->Material];
        flip = func_00223350(&D_00299CC8.Resolver.RefMan, material->TexFlip);
        ASSERT(block->Texture[1] < flip->NumTextures);
        material->Texture = flip->Textures[block->Texture[1]];
        D_00295E90.func_001BE6D8(model, getWorldMaterials(), reinterpret_cast<const tInstanceRecord*>(&Transforms[0]),
                                 reinterpret_cast<const t4Matrix*>(&Transforms[1]), 0, 0);
    }
    D_002913B0.func_001CB238(0, 0);
}
#endif

INCLUDE_ASM("object/railmannode", func_0012C968__13cCrowdBoxNodeP9tCrowdRow);
#ifdef SKIP_ASM
// Draws a row of two models, each with four meshes: two for each block it covers.
void cCrowdBoxNode::func_0012C968(tCrowdRow* row)
{
    D_002913B0.func_001CB238(5, 0);
    tCrowdBlock* block = row->Blocks;
    for (int i = 0; i < 4; i += 2, block++) {
        setCrowdPosition(Transforms[0], block->Position);
        tUVScrollModel* model = getCrowdModel(row, block);
        ASSERT(model->NumMeshes == 4);
        tWorldMaterial* material;
        tTexFlipRecord* flip;
        tUVScrollMesh* mesh;
        mesh = model->Meshes[0];
        material = &getWorldMaterials()[mesh->Material];
        flip = func_00223350(&D_00299CC8.Resolver.RefMan, material->TexFlip);
        ASSERT(block->Texture[0] < flip->NumTextures);
        material->Texture = flip->Textures[block->Texture[0]];
        mesh = model->Meshes[1];
        material = &getWorldMaterials()[mesh->Material];
        flip = func_00223350(&D_00299CC8.Resolver.RefMan, material->TexFlip);
        ASSERT(block->Texture[1] < flip->NumTextures);
        material->Texture = flip->Textures[block->Texture[1]];
        block++;
        mesh = model->Meshes[2];
        material = &getWorldMaterials()[mesh->Material];
        flip = func_00223350(&D_00299CC8.Resolver.RefMan, material->TexFlip);
        ASSERT(block->Texture[0] < flip->NumTextures);
        material->Texture = flip->Textures[block->Texture[0]];
        mesh = model->Meshes[3];
        material = &getWorldMaterials()[mesh->Material];
        flip = func_00223350(&D_00299CC8.Resolver.RefMan, material->TexFlip);
        ASSERT(block->Texture[1] < flip->NumTextures);
        material->Texture = flip->Textures[block->Texture[1]];
        D_00295E90.func_001BE6D8(model, getWorldMaterials(), reinterpret_cast<const tInstanceRecord*>(&Transforms[0]),
                                 reinterpret_cast<const t4Matrix*>(&Transforms[1]), 0, 0);
    }
    D_002913B0.func_001CB238(0, 0);
}
#endif

INCLUDE_ASM("object/railmannode", func_0012CBC8__13cCrowdBoxNodeP9tCrowdRow);
#ifdef SKIP_ASM
// Draws a row that is one model of eight meshes.
void cCrowdBoxNode::func_0012CBC8(tCrowdRow* row)
{
    D_002913B0.func_001CB238(5, 0);
    tCrowdBlock* block = row->Blocks;
    for (int i = 0; i < 4; i += 4, block++) {
        setCrowdPosition(Transforms[0], block->Position);
        tUVScrollModel* model = getCrowdModel(row, block);
        ASSERT(model->NumMeshes == 8);
        tWorldMaterial* material;
        tTexFlipRecord* flip;
        tUVScrollMesh* mesh;
        mesh = model->Meshes[0];
        material = &getWorldMaterials()[mesh->Material];
        flip = func_00223350(&D_00299CC8.Resolver.RefMan, material->TexFlip);
        ASSERT(block->Texture[0] < flip->NumTextures);
        material->Texture = flip->Textures[block->Texture[0]];
        mesh = model->Meshes[1];
        material = &getWorldMaterials()[mesh->Material];
        flip = func_00223350(&D_00299CC8.Resolver.RefMan, material->TexFlip);
        ASSERT(block->Texture[1] < flip->NumTextures);
        material->Texture = flip->Textures[block->Texture[1]];
        block++;
        mesh = model->Meshes[2];
        material = &getWorldMaterials()[mesh->Material];
        flip = func_00223350(&D_00299CC8.Resolver.RefMan, material->TexFlip);
        ASSERT(block->Texture[0] < flip->NumTextures);
        material->Texture = flip->Textures[block->Texture[0]];
        mesh = model->Meshes[3];
        material = &getWorldMaterials()[mesh->Material];
        flip = func_00223350(&D_00299CC8.Resolver.RefMan, material->TexFlip);
        ASSERT(block->Texture[1] < flip->NumTextures);
        material->Texture = flip->Textures[block->Texture[1]];
        block++;
        mesh = model->Meshes[4];
        material = &getWorldMaterials()[mesh->Material];
        flip = func_00223350(&D_00299CC8.Resolver.RefMan, material->TexFlip);
        ASSERT(block->Texture[0] < flip->NumTextures);
        material->Texture = flip->Textures[block->Texture[0]];
        mesh = model->Meshes[5];
        material = &getWorldMaterials()[mesh->Material];
        flip = func_00223350(&D_00299CC8.Resolver.RefMan, material->TexFlip);
        ASSERT(block->Texture[1] < flip->NumTextures);
        material->Texture = flip->Textures[block->Texture[1]];
        block++;
        mesh = model->Meshes[6];
        material = &getWorldMaterials()[mesh->Material];
        flip = func_00223350(&D_00299CC8.Resolver.RefMan, material->TexFlip);
        ASSERT(block->Texture[0] < flip->NumTextures);
        material->Texture = flip->Textures[block->Texture[0]];
        mesh = model->Meshes[7];
        material = &getWorldMaterials()[mesh->Material];
        flip = func_00223350(&D_00299CC8.Resolver.RefMan, material->TexFlip);
        ASSERT(block->Texture[1] < flip->NumTextures);
        material->Texture = flip->Textures[block->Texture[1]];
        D_00295E90.func_001BE6D8(model, getWorldMaterials(), reinterpret_cast<const tInstanceRecord*>(&Transforms[0]),
                                 reinterpret_cast<const t4Matrix*>(&Transforms[1]), 0, 0);
    }
    D_002913B0.func_001CB238(0, 0);
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cCrowdBoxNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// The kinds are written after the state, as the pointers they are.
void cCrowdBoxNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cCrowdBoxNodeState* state = this;
    state->StateSize = sizeof(cCrowdBoxNodeState);
    state->StateMarker = 0xDEADBF00;
    data->write(reinterpret_cast<const char*>(state), sizeof(cCrowdBoxNodeState));
    for (int i = 0; i < StateNumSingles; i++) {
        func_00197E68(data, reinterpret_cast<char*>(Singles[i]), data);
    }
    for (int j = 0; j < StateNumDoubles; j++) {
        func_00197E68(data, reinterpret_cast<char*>(Doubles[j]), data);
    }
    for (int k = 0; k < StateNumQuads; k++) {
        func_00197E68(data, reinterpret_cast<char*>(Quads[k]), data);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __20cUVScrollTexFlipNodeiP15tInstanceRecordP24tMakeUVScrollTexFlipData);
#ifdef SKIP_ASM
// 98%: only the register that holds 0x3F800000 in the random number ($a0 in retail, $a1 in ours).
cUVScrollTexFlipNode::cUVScrollTexFlipNode(const int bucket, tInstanceRecord* inst, tMakeUVScrollTexFlipData* data)
    : cUVScrollNode(bucket, 0x13, inst, data)
{
    StateFlipRate = data->Unknown28 * (1.0f / 60.0f);
    StateFlipTime = 0;
    if (data->StartId < StateFlipTime) {
        StateFlipTexture = EA::Math::floatToInt(EA::Math::fCeil(frand(StateFlipTime, StateFlipTime + 7.0f)));
    } else {
        StateFlipTexture = data->StartId;
    }
    if (data->StartId == -2.0f) {
        StateFlipRandom = 1;
    } else {
        StateFlipRandom = 0;
    }
    ASSERT(StateFlipTexture >= 0 && StateFlipTexture < 8);
    Unknown90.func_00129170(Instance, StateFlipTexture);
    Unknown90.func_00129308(Unknown30C, &Unknown308);
}
#endif

INCLUDE_ASM("object/railmannode", __20cUVScrollTexFlipNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cUVScrollTexFlipNode::cUVScrollTexFlipNode(const int bucket, cBxReplayFrame* data) : cUVScrollNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cUVScrollTexFlipNodeState*>(this)),
               sizeof(cUVScrollTexFlipNodeState));
    ASSERT(cUVScrollTexFlipNodeState::StateSize == sizeof(cUVScrollTexFlipNodeState));
    Unknown90.func_00129170(Instance, StateFlipTexture);
    Unknown90.func_00129308(Unknown30C, &Unknown308);
}
#endif

INCLUDE_ASM("object/railmannode", update__20cUVScrollTexFlipNode);
#ifdef SKIP_ASM
void cUVScrollTexFlipNode::update()
{
    if (StateFlipRate > 0.0f) {
        StateFlipTime += StateFlipRate;
        if (StateFlipTime >= 1.0f) {
            StateFlipTime -= 1.0f;
            if (StateFlipRandom && Unknown90.getNumTextures() >= 2) {
                StateFlipTexture = EA::Math::floatToInt(EA::Math::fCeil(frand(0.0f, static_cast<float>(Unknown90.getNumTextures() - 1))));
            } else {
                StateFlipTexture++;
                if (StateFlipTexture >= Unknown90.getNumTextures()) {
                    StateFlipTexture = 0;
                }
            }
            Unknown90.func_001293C8(StateFlipTexture);
        }
    }
    cUVScrollNode::update();
}
#endif

INCLUDE_ASM("object/railmannode", func_00186DC8__20cUVScrollTexFlipNode);
#ifdef SKIP_ASM
void cUVScrollTexFlipNode::func_00186DC8()
{
    int saved[4];
    Unknown90.func_00129498(saved);
    func_00128E08(Unknown30C, Unknown308);
    Unknown90.func_00129510(saved);
}
#endif

INCLUDE_ASM("object/railmannode", signal__20cUVScrollTexFlipNodeif);
#ifdef SKIP_ASM
// Signals 0x15 to 0x17 are the texture flip node's 1 to 3.
void cUVScrollTexFlipNode::signal(int signal, float arg)
{
    if (signal == 0x15) {
        StateFlipRate = arg;
    } else if (signal == 0x16) {
        if (arg >= 0.0f && arg <= 7.0f) {
            StateFlipTexture = EA::Math::floatToInt(EA::Math::fCeil(arg));
            Unknown90.func_001293C8(StateFlipTexture);
        }
    } else if (signal == 0x17) {
        StateFlipTexture++;
        if (StateFlipTexture >= Unknown90.getNumTextures()) {
            StateFlipTexture = 1;
        }
        Unknown90.func_001293C8(StateFlipTexture);
    } else {
        cUVScrollNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__20cUVScrollTexFlipNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cUVScrollTexFlipNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cUVScrollNode::writeToReplayFrame(data);
    cUVScrollTexFlipNodeState* state = this;
    state->StateSize = sizeof(cUVScrollTexFlipNodeState);
    state->StateMarker = 0xDEADBF24;
    data->write(reinterpret_cast<const char*>(state), sizeof(cUVScrollTexFlipNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __13cMeshAnimNodeiP15tInstanceRecordP17tMakeMeshAnimDataPC12tCollideInfoP15cControllerNode);
#ifdef SKIP_ASM
// The pieces fly off with the script's velocity, or with the hit's when the script gives none.
cMeshAnimNode::cMeshAnimNode(const int bucket, tInstanceRecord* inst, tMakeMeshAnimData* data,
                             const tCollideInfo* collide, cControllerNode* parent)
    : cControllerNode(bucket, 0x14, inst)
{
    Type = data->Type;
    StateLife = EA::Math::floatToInt(data->Life * 60.0f);
    Drag = data->Drag;
    Unknown6D0 = 0;
    Disperse = t4Vector(data->DisperseX, data->DisperseY, data->DisperseZ, 0.0f);
    if (data->VelX == 0.0f && data->VelY == 0.0f && data->VelZ == 0.0f) {
        if (collide) {
            InitVel = collide->Direct * EA::Math::fAbs(collide->Vel);
        } else {
            InitVel = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        }
        InitVel *= 0.8f;
    } else {
        InitVel = t4Vector(data->VelX, data->VelY, data->VelZ, 0.0f);
    }
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
    ASSERT(StateLife != 0);
    init();
}
#endif

INCLUDE_ASM("object/railmannode", __13cMeshAnimNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cMeshAnimNode::cMeshAnimNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cMeshAnimNodeState*>(this)), sizeof(cMeshAnimNodeState));
    ASSERT(cMeshAnimNodeState::StateSize == sizeof(cMeshAnimNodeState));
    Unknown6CC = 0;
}
#endif

INCLUDE_ASM("object/railmannode", init__13cMeshAnimNode);
#ifdef SKIP_ASM
// Gives each mesh one of four rotations, which start as the instance's and get a random spin (rate and unit
// axis), and a velocity: the initial velocity per tick plus a random spread of up to Disperse per second (x and
// y in either direction).
void cMeshAnimNode::init()
{
    Unknown6CC = 1;
    for (int k = 0; k < 32; k++) {
        Rotation[k] = BXrand() & 3;
    }
    tPose pose(checkAligned(Instance->m_fmTransform));
    for (int i = 0; i < 4; i++) {
        Qrot[i] = pose.Q;
        Angle[i] = frand(2.0f, 10.0f) * (1.0f / 60.0f);
        Axis[i] = t4Vector(frand(-1.0f, 1.0f), frand(-1.0f, 1.0f), frand(-1.0f, 1.0f), 0.0f);
        Axis[i] = !Axis[i];
    }
    tUVScrollModel* model = getWorldModel(Instance);
    tUVScrollMesh** meshes = model->Meshes;
    ASSERT(model->NumMeshes <= 32);
    for (int j = 0; j < model->NumMeshes; j++, meshes++) {
        const tUVScrollMesh* mesh = *meshes;
        Center[j] = t4Vector(mesh->Max + mesh->Min, 0.0f) * 0.5f;
        Pos[j] = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        float vx = frand(0.0f, Disperse.Vector.X) * (1.0f / 60.0f);
        if (BXrand() & 1) {
            vx = -vx;
        }
        float vy = frand(0.0f, Disperse.Vector.Y) * (1.0f / 60.0f);
        if (BXrand() & 1) {
            vy = -vy;
        }
        float vz = frand(0.0f, Disperse.Vector.Z) * (1.0f / 60.0f);
        Vel[j] = InitVel * (1.0f / 60.0f);
        Vel[j] += t4Vector(vx, vy, vz, 0.0f);
    }
}
#endif

INCLUDE_ASM("object/railmannode", update__13cMeshAnimNode);
#ifdef SKIP_ASM
// tquat::rotate as this game has it, with this file's copy of the quaternion product (descriptive name).
static inline void rotateQuat(tquat& q, const t4Vector& axis, float angle)
{
    float sine;
    float cosine;
    func_00218128(angle * 0.5f, &sine, &cosine);
    ASSERT(axis.Vector.W == 0.0f);
    tquat rotation(cosine, sine * axis.Vector.X, sine * axis.Vector.Y, sine * axis.Vector.Z);
    q = func_0012F0F8(q, rotation);
}

// Counts the life down (going at zero), then spins the four rotations about their axes and lets the meshes fall.
void cMeshAnimNode::update()
{
    if (--StateLife <= 0) {
        func_001223F0();
        return;
    }
    if (Unknown6CC) {
        for (int i = 0; i < 4; i++) {
            rotateQuat(Qrot[i], Axis[i], Angle[i]);
            Qrot[i].normalize();
        }
        tUVScrollModel* model = getWorldModel(Instance);
        for (int j = 0; j < model->NumMeshes; j++) {
            Pos[j] += Vel[j];
            Vel[j] += t4Vector(0.0f, 0.0f, Drag * (-980.0f * (1.0f / 60.0f)), 0.0f);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", expire__13cMeshAnimNodeb);
#ifdef SKIP_ASM
void cMeshAnimNode::expire(const bool runscript)
{
    func_001223F0();
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__13cMeshAnimNode);
#ifdef SKIP_ASM
void cMeshAnimNode::loseFocus()
{
    func_001223F0();
}
#endif

INCLUDE_ASM("object/railmannode", func_00186DC8__13cMeshAnimNode);
#ifdef SKIP_ASM
// 83%: the stack slots of the loop's vectors and of the lights' vectors, and the order of some loads; the calls and what they are given are retail's.
// Draws each mesh turned about the middle of its box by its rotation and moved by how far it has flown, lit by
// the course's lights at the instance.
void cMeshAnimNode::func_00186DC8()
{
    if (!Unknown6CC) {
        return;
    }
    if (!Unknown6D0) {
        t4Vector min(Instance->m_fvMin, 1.0f);
        t4Vector max(Instance->m_fvMax, 1.0f);
        if (D_00295E90.func_001BE110(min, max) == 1) {
            return;
        }
    }
    tInstanceRecord* inst = Instance;
    Unknown6D0 = 1;
    const t4Matrix* matrix = &inst->m_fmTransform;
    ASSERT((reinterpret_cast<int>(inst) & 0xF) == 0);
    tUVScrollModel* model = getWorldModel(inst);
    t4Matrix rotations[4];
    for (int i = 0; i < 4; i++) {
        Qrot[i].matrix(rotations[i]);
    }
    t4Matrix* meshRotations[32];
    t4Vector offsets[32];
    for (int j = 0; j < model->NumMeshes; j++) {
        int rotation = Rotation[j];
        meshRotations[j] = &rotations[rotation];
        ASSERT((reinterpret_cast<int>(matrix) & 0xF) == 0);
        t4Vector place = inst->m_fmTransform * Center[j];
        t4Vector delta = place - Qrot[rotation].xform(Center[j]);
        offsets[j] = getMatrixPosition(*matrix) + Pos[j] + delta;
    }
    {
        t4Vector ambient;
        t4Vector colours[3];
        t4Vector directions[3];
        t4Vector position = getMatrixPosition(inst->m_fmTransform);
        tLightMats lights;
        func_0021D410(&D_00299CC8, &position, reinterpret_cast<tBoarderRenderVector*>(&ambient),
                      reinterpret_cast<tBoarderRenderVector*>(colours),
                      reinterpret_cast<tBoarderRenderVector*>(directions));
        func_001BD888(&lights, &ambient, &directions[0], &colours[0], &directions[1], &colours[1], &directions[2],
                      &colours[2]);
        func_001BDA58(&lights, &inst->m_fmTransform);
        D_002913B0.func_001CB238(5, 0);
        int flags = model->Flags;
        model->Flags = flags & ~1;
        position = getMatrixPosition(inst->m_fmTransform);
        D_00295E90.func_001BED58(model, getWorldMaterials(), &position, &lights, meshRotations, offsets);
        model->Flags = flags;
        D_002913B0.func_001CB238(0, 0);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cMeshAnimNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cMeshAnimNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cMeshAnimNodeState* state = this;
    state->StateSize = sizeof(cMeshAnimNodeState);
    state->StateMarker = 0xDEADBF10;
    data->write(reinterpret_cast<const char*>(state), sizeof(cMeshAnimNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __17cTrickTriggerNodeiP15tInstanceRecordP21tMakeTrickTriggerDataP8cBoarder);
#ifdef SKIP_ASM
cTrickTriggerNode::cTrickTriggerNode(const int bucket, tInstanceRecord* inst, tMakeTrickTriggerData* data,
                                     cBoarder* rider)
    : cControllerNode(bucket, 0x15, inst)
{
    ASSERT(rider != 0);
    StateUnknown08 = data->Unknown0C;
    StateUnknown0C = data->Unknown10;
    StateUnknown1C = EA::Math::floatToInt(data->Time * 60.0f);
    Unknown4C = rider;
    StateUnknown14 = rider->Unknown460;
    Unknown50.setOwner(this);
    StateUnknown10 = rider->getUnknown83D0().Unknown70;
    Unknown50.func_00132F40(&Instance->m_fvMin, &Instance->m_fvMax);
    D_002852F8.getGame()->getBroadPhase()->func_00132090(&Unknown50);
}
#endif

INCLUDE_ASM("object/railmannode", __17cTrickTriggerNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cTrickTriggerNode::cTrickTriggerNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cTrickTriggerNodeState*>(this)), sizeof(cTrickTriggerNodeState));
    ASSERT(cTrickTriggerNodeState::StateSize == sizeof(cTrickTriggerNodeState));
    Unknown4C = D_002852F8.getGame()->func_00189B78(StateUnknown14);
    Unknown50.setOwner(this);
    Unknown50.func_00132F40(&Instance->m_fvMin, &Instance->m_fvMax);
    D_002852F8.getGame()->getBroadPhase()->func_00132090(&Unknown50);
}
#endif

INCLUDE_ASM("object/railmannode", _$_17cTrickTriggerNode);
#ifdef SKIP_ASM
cTrickTriggerNode::~cTrickTriggerNode()
{
    D_002852F8.getGame()->getBroadPhase()->func_00132160(&Unknown50);
}
#endif

INCLUDE_ASM("object/railmannode", update__17cTrickTriggerNode);
#ifdef SKIP_ASM
// Runs the instance's script once the rider has scored enough inside the box, and expires when the rider leaves it.
void cTrickTriggerNode::update()
{
    if (Unknown4C) {
        cBroadPhasePair* pair = Unknown50.Pairs;
        while (pair) {
            cBxSortObjNode* owner = pair->getOtherChecked(&Unknown50)->Owner;
            if (owner->ObjNodeType == 0x1A) {
                cBoarder* rider = static_cast<cBoarderHandler*>(owner);
                if (rider == Unknown4C) {
                    if (rider->Unknown424 == 1) {
                        return;
                    }
                    if (rider->getUnknown83D0().Unknown70 - StateUnknown10 >= StateUnknown0C) {
                        int script = func_00222970(&D_00299CC8, Instance, 4);
                        if (script != -1) {
                            new ("Script", 0x40000000) cScriptNode(3, script, Instance, 0, 0, 0);
                            Unknown4C = 0;
                            return;
                        }
                    }
                }
            }
            pair = pair->Next[pair->func_00111098(&Unknown50)];
        }
        expire(true);
    } else if (StateUnknown1C > 0) {
        if (--StateUnknown1C == 0) {
            expire(false);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__17cTrickTriggerNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cTrickTriggerNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cTrickTriggerNodeState* state = this;
    state->StateSize = sizeof(cTrickTriggerNodeState);
    state->StateMarker = 0xDEADBF21;
    data->write(reinterpret_cast<const char*>(state), sizeof(cTrickTriggerNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __12cEmitterNodeiP15tInstanceRecordP17tMakeParticleData);
#ifdef SKIP_ASM
cEmitterNode::cEmitterNode(const int bucket, tInstanceRecord* inst, tMakeParticleData* data)
    : cBxTypeObjNode(bucket, 0x19)
{
    Unknown18 = inst;
    Unknown1C = data;
    Effect.func_001DFB38(inst->m_fmTransform, data);
}
#endif

INCLUDE_ASM("object/railmannode", __12cEmitterNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cEmitterNode::cEmitterNode(const int bucket, cBxReplayFrame* data) : cBxTypeObjNode(bucket, data)
{
    Unknown18 = reinterpret_cast<tInstanceRecord*>(func_00197C30(data, data));
    Unknown1C = reinterpret_cast<tMakeParticleData*>(func_00197D48(data, data));
    Effect.readFromReplayFrame(data);
    Effect.func_001DFB38(Unknown18->m_fmTransform, Unknown1C);
}
#endif

INCLUDE_ASM("object/railmannode", _$_12cEmitterNode);
#ifdef SKIP_ASM
cEmitterNode::~cEmitterNode()
{}
#endif

INCLUDE_ASM("object/railmannode", update__12cEmitterNode);
#ifdef SKIP_ASM
void cEmitterNode::update()
{
    if ((Unknown18->m_iFlags & 0x900) != 0x100) {
        delete this;
        return;
    }
    if (Effect.Unknown00 < 0.0f) {
        Effect.func_001E0200();
    } else {
        Effect.func_001E0200();
        if (Effect.Unknown00 <= 0.0f) {
            delete this;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0012EB38__12cEmitterNode);
#ifdef SKIP_ASM
void cEmitterNode::func_00186DC8()
{
    Effect.func_001E0298();
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__12cEmitterNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cEmitterNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxTypeObjNode::writeToReplayFrame(data);
    func_00197DB8(data, reinterpret_cast<cAIUnknownRefItem*>(Unknown18), data);
    func_00197E68(data, reinterpret_cast<char*>(Unknown1C), data);
    Effect.writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/railmannode", __13cParticleNodeiP15tInstanceRecordP17tMakeParticleData);
#ifdef SKIP_ASM
cParticleNode::cParticleNode(const int bucket, tInstanceRecord* inst, tMakeParticleData* data)
    : cControllerNode(bucket, 0x16, inst)
{
    Unknown2C = data;
    Effect.func_001DFB38(inst->m_fmTransform, data);
    if (Effect.Unknown00 < 0.0f) {
        Effect.func_001E01A8(0.0f);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __13cParticleNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cParticleNode::cParticleNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    Unknown2C = reinterpret_cast<tMakeParticleData*>(func_00197D80(data, data));
    Effect.readFromReplayFrame(data);
    Effect.func_001DFB38(Instance->m_fmTransform, Unknown2C);
}
#endif

INCLUDE_ASM("object/railmannode", _$_13cParticleNode);
#ifdef SKIP_ASM
cParticleNode::~cParticleNode()
{}
#endif

INCLUDE_ASM("object/railmannode", update__13cParticleNode);
#ifdef SKIP_ASM
void cParticleNode::update()
{
    if (Effect.Unknown00 < 0.0f) {
        Effect.func_001E0200();
        return;
    }
    Effect.func_001E0200();
    if (Effect.Unknown00 <= 0.0f) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__13cParticleNodeif);
#ifdef SKIP_ASM
void cParticleNode::signal(int signal, float arg)
{
    if (signal == 1) {
        if (Effect.Unknown00 < 0.0f) {
            Effect.func_001E01A8(arg);
        }
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0012EDD8__13cParticleNode);
#ifdef SKIP_ASM
void cParticleNode::func_00186DC8()
{
    Effect.func_001E0298();
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cParticleNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cParticleNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    func_00197EA0(data, reinterpret_cast<char*>(Unknown2C), data);
    Effect.writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/railmannode", _GLOBAL_$I$__11cRollerNodeiP15tInstanceRecordP8cBoarderPC12tCollideInfoPC11tScriptPoseP15tMakeRollerData);

INCLUDE_ASM("object/railmannode", _$_13cMeshAnimNode);
#ifdef SKIP_ASM
cMeshAnimNode::~cMeshAnimNode()
{
}
#endif

INCLUDE_ASM("object/railmannode", _$_13cCrowdBoxNode);
#ifdef SKIP_ASM
cCrowdBoxNode::~cCrowdBoxNode()
{
}
#endif

INCLUDE_ASM("object/railmannode", _$_13cDebounceNode);
#ifdef SKIP_ASM
cDebounceNode::~cDebounceNode()
{
}
#endif

INCLUDE_ASM("object/railmannode", _$_12cCrackedNode);
#ifdef SKIP_ASM
cCrackedNode::~cCrackedNode()
{
}
#endif

INCLUDE_ASM("object/railmannode", _$_20cUVScrollTexFlipNode);
#ifdef SKIP_ASM
cUVScrollTexFlipNode::~cUVScrollTexFlipNode()
{
}
#endif

INCLUDE_ASM("object/railmannode", _$_12cTexFlipNode);
#ifdef SKIP_ASM
cTexFlipNode::~cTexFlipNode()
{
}
#endif

INCLUDE_ASM("object/railmannode", _$_8cTexFlip);
#ifdef SKIP_ASM
cTexFlip::~cTexFlip()
{
}
#endif

INCLUDE_ASM("object/railmannode", _$_13cUVScrollNode);
#ifdef SKIP_ASM
cUVScrollNode::~cUVScrollNode()
{
}
#endif

INCLUDE_ASM("object/railmannode", _$_16cRandomBoostNode);
#ifdef SKIP_ASM
cRandomBoostNode::~cRandomBoostNode()
{
}
#endif

INCLUDE_ASM("object/railmannode", boostEnd__10cBoostNode);
#ifdef SKIP_ASM
void cBoostNode::boostEnd()
{
}
#endif

INCLUDE_ASM("object/railmannode", boostStart__10cBoostNode);
#ifdef SKIP_ASM
void cBoostNode::boostStart()
{
}
#endif

INCLUDE_ASM("object/railmannode", _$_10cTimerNode);
#ifdef SKIP_ASM
cTimerNode::~cTimerNode()
{
}
#endif

INCLUDE_ASM("object/railmannode", func_00122C90__11cRollerNode);
#ifdef SKIP_ASM
void cRollerNode::func_00122C90()
{
    StateUnknown80 = 0;
}
#endif

INCLUDE_ASM("object/railmannode", func_00122C98__11cRollerNode);
#ifdef SKIP_ASM
void cRollerNode::func_00122C98()
{
    StateUnknown80 = 1;
}
#endif

INCLUDE_ASM("object/railmannode", func_00122CA0__11cRollerNode);
#ifdef SKIP_ASM
int cRollerNode::func_00122CA0()
{
    return StateUnknown80;
}
#endif

INCLUDE_ASM("object/railmannode", func_0012F078__11cRollerNode);
#ifdef SKIP_ASM
float cRollerNode::func_0012F078()
{
    return Elast;
}
#endif

INCLUDE_ASM("object/railmannode", func_0012F080__11cRollerNode);
#ifdef SKIP_ASM
float cRollerNode::func_0012F080()
{
    return Mass;
}
#endif

INCLUDE_ASM("object/railmannode", func_0012F088__11cRollerNode);
#ifdef SKIP_ASM
bxSphereTree* cRollerNode::func_0012F088()
{
    return &Unknown150;
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__11cRollerNode);
#ifdef SKIP_ASM
void cRollerNode::loseFocus()
{
    delete this;
}
#endif


INCLUDE_ASM("object/railmannode", func_0012F0C8__14cBroadPhaseBoxP6t4vect);
#ifdef SKIP_ASM
// This file's copy of a function in line: gives the box the two corners of an array.
void cBroadPhaseBox::func_0012F0C8(t4vect* box)
{
    func_00132F10(&box[0], &box[1]);
}
#endif

INCLUDE_ASM("object/railmannode", func_0012F0D0__10cRigidBodyRC8t4Vector);
#ifdef SKIP_ASM
void cRigidBody::func_0012F0D0(const t4Vector& offset)
{
    func_0012F1F8(Pose.P, offset);
}
#endif

INCLUDE_ASM("object/railmannode", func_0012F0D8__15cBroadPhasePairP14cBroadPhaseBox);
#ifdef SKIP_ASM
// This file's copy of cBroadPhasePair::func_00111098, which the calls go to.
int cBroadPhasePair::func_0012F0D8(cBroadPhaseBox* box)
{
    int index = Boxes[1] == box;
    ASSERT(Boxes[index] == box);
    return index;
}
#endif

INCLUDE_ASM("object/railmannode", func_0012F0F8__FRC5tquatT0);
#ifdef SKIP_ASM
tquat func_0012F0F8(const tquat& a, const tquat& b)
{
    tquat q(a.W * b.W - a.X * b.X - a.Y * b.Y - a.Z * b.Z, a.W * b.X + a.X * b.W + a.Y * b.Z - a.Z * b.Y,
            a.W * b.Y + a.Y * b.W + a.Z * b.X - a.X * b.Z, a.W * b.Z + a.Z * b.W + a.X * b.Y - a.Y * b.X);
    return q;
}
#endif

INCLUDE_ASM("object/railmannode", func_0012F1C8__FRC8t4Vectorf);
#ifdef SKIP_ASM
t4Vector func_0012F1C8(const t4Vector& a, float scale)
{
    return a * scale;
}
#endif

INCLUDE_ASM("object/railmannode", func_0012F1F8__FR8t4VectorRC8t4Vector);
#ifdef SKIP_ASM
// Adds a direction to a vector.
void func_0012F1F8(t4Vector& a, const t4Vector& b)
{
    ASSERT(b.w() == 0.0f);
    func_0012F278(a, b);
}
#endif

INCLUDE_ASM("object/railmannode", func_0012F210__FPv);
#ifdef SKIP_ASM
// This file's copy of the game's free: back to the pool the block lies in, or to REAL.
void func_0012F210(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0012F278__FR8t4VectorRC8t4Vector);
#ifdef SKIP_ASM
// vector.h's operator+= as a function of its own.
t4Vector& func_0012F278(t4Vector& a, const t4Vector& b)
{
    a += b;
    return a;
}
#endif
