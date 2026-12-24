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
#include "object/scriptnode.h"
#include "_Unknown/tu_00198810.h"
#include "_Unknown/tu_00257DC0.h"
#include "intersect/worldsphtree.h"
#include "sound/bxaudio.h"
#include "main/loadmodules.h"
#include "ui/overlayman_callees.h"
#include "ui/overlaycolours.h"

extern int D_0032DE88; // the current track number
extern int D_0031D498[];
int bxStringHash(char* name);
void func_00200680(cObjUnknown346488* table, tInstanceRecord* inst, const t4Matrix* transform, tLightMats* lights); // draws it
// The course's light at a point: an ambient colour, three colours and three directions.
void func_0025A160(cObjUnknown346488* table, const t4vect* position, tBoarderRenderVector* ambient,
                   tBoarderRenderVector* colours, tBoarderRenderVector* directions);
// render/lightman's functions for a model's lights, as in _Unknown/tu_00198810.h.
void func_001BD888(tLightMats* lights, const t4Vector* ambient, const t4Vector* direction0, const t4Vector* colour0,
                   const t4Vector* direction1, const t4Vector* colour1, const t4Vector* direction2,
                   const t4Vector* colour2);
void func_001CE310(tLightMats* lights, const t4Matrix* transform); // turns the directions into the model's space
#endif

extern float D_0031D350[8]; // half a sine wave, the bend of a fence's grid

INCLUDE_ASM("object/railmannode", _$_11cRollerNode);
#ifdef SKIP_ASM
// 71%: SSX Tricky's source, not yet checked against this game's assembly.
cRollerNode::~cRollerNode()
{
    D_002852F8.getGame()->getBroadPhase()->func_00132160(&Unknown2C0);
    Instance->m_iFlags &= 0xFFFF0100;
    Instance->m_iFlags = Instance->m_iFlags | (Instance->m_iFlags >> 16) | 2;
}
#endif

INCLUDE_ASM("object/railmannode", updateMOI__11cRollerNode);
#ifdef SKIP_ASM
// 40%: SSX Tricky's source, not yet checked against this game's assembly.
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
// 45%: SSX Tricky's source, not yet checked against this game's assembly.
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
// 70%: SSX Tricky's source, not yet checked against this game's assembly.
// It tumbles under gravity and drag until its smoothed energy runs low or its last hit is ten seconds ago; then it
// stops and expires.
void cRollerNode::update()
{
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
    Unknown2A0 = Unknown150.transCenter
                 - t4Vector(Unknown150.GetRadius(), Unknown150.GetRadius(), Unknown150.GetRadius(), 0.0f);
    Unknown2B0 = Unknown150.transCenter
                 + t4Vector(Unknown150.GetRadius(), Unknown150.GetRadius(), Unknown150.GetRadius(), 0.0f);
    D_002852F8.getGame()->getBroadPhase()->func_001324E0(&Unknown2C0);
    func_00125B30();
}
#endif

INCLUDE_ASM("object/railmannode", func_00125AC0__11cRollerNodeRC8t4Vector);
#ifdef SKIP_ASM
// 90%: the order of the loads at the broad phase call, as in __10cBoostNodeiP14cBxReplayFrame, and s0/s1 swapped.
void cRollerNode::func_00125AC0(const t4Vector& offset)
{
    func_0012F0D0(offset);
    Unknown150.func_0020E810(offset);
    Unknown2A0 += offset;
    Unknown2B0 += offset;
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
// 73%: SSX Tricky's source, not yet checked against this game's assembly.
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
// 83%: SSX Tricky's source, not yet checked against this game's assembly: retail copies the three vectors of the hit in another order.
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
// 48%: SSX Tricky's source, not yet checked against this game's assembly.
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
            float turn = normal * ((getInvMOI() * (r % normal)) % r);
            float otherTurn = normal * ((other->getInvMOI() * (otherR % normal)) % otherR);
            t4Vector force = -(elastic + 1.0f) * vn / (getInvM() + other->getInvM() + turn + otherTurn) * normal;
            applyImpulse(r, force);
            other->applyImpulse(otherR, -1.0f * force);
            other->func_001261F8(0);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00126810__11cRollerNode);
#ifdef SKIP_ASM
void cRollerNode::func_0012A6B8()
{
    if (Instance->m_iFlags & 4) {
        if (D_00337C58->Unknown724->func_001E1B10(Unknown2A0, Unknown2B0) == 1) {
            return;
        }
        tLightMats lights;
        t4Matrix matrix = func_00125438().func_00217948();
        t4Vector ambient;
        t4Vector colours[3];
        t4Vector directions[3];
        t4Vector position = getMatrixPosition(matrix);
        func_0025A160(&D_00299CC8, &position, reinterpret_cast<tBoarderRenderVector*>(&ambient),
                      reinterpret_cast<tBoarderRenderVector*>(colours),
                      reinterpret_cast<tBoarderRenderVector*>(directions));
        func_001BD888(&lights, &ambient, &directions[0], &colours[0], &directions[1], &colours[1], &directions[2],
                      &colours[2]);
        func_001CE310(&lights, &matrix);
        func_00200680(&D_00299CC8, Instance, &matrix, &lights);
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
// 40%: SSX Tricky's source, not yet checked against this game's assembly.
cRailNode::cRailNode(const int bucket, tInstanceRecord* inst, tMakeRailData* data) : cControllerNode(bucket, 9, inst)
{
    StateRail = data->Rail;
    StateTime = EA::Math::floatToInt(data->Time * 60.0f);
    unsigned int flags = Instance->m_iFlags;
    flags &= ~2u;
    flags |= 4;
    flags &= ~0x20u;
    flags |= 0x40;
    StateEnable = data->Enable != 0;
    Instance->m_iFlags = flags;
    if (StateEnable) {
        func_00127188();
    } else {
        func_001271B8();
    }
}
#endif

INCLUDE_ASM("object/railmannode", __9cRailNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// 60%: SSX Tricky's source, not yet checked against this game's assembly.
cRailNode::cRailNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cRailNodeState*>(this)), sizeof(cRailNodeState));
    ASSERT(cRailNodeState::StateSize == sizeof(cRailNodeState));
    if (StateEnable) {
        func_00127188();
    } else {
        func_001271B8();
    }
}
#endif

INCLUDE_ASM("object/railmannode", _$_9cRailNode);
#ifdef SKIP_ASM
// 33%: SSX Tricky's source, not yet checked against this game's assembly.
cRailNode::~cRailNode()
{
    Instance->m_iFlags &= 0xFFFF0100;
    Instance->m_iFlags |= Instance->m_iFlags >> 16;
    Instance->m_iFlags |= 2;
    if (StateRail != -1) {
        tRailResource* rail = func_00223368(&D_00299CC8.Resolver.RefMan, StateRail);
        unsigned int flags = rail->Flags;
        rail->Flags = (flags & 0xFFFF0000) | (flags >> 16);
    }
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
// 43%: SSX Tricky's source, not yet checked against this game's assembly.
void cRailNode::func_00127188()
{
    if (StateRail != -1) {
        func_00223368(&D_00299CC8.Resolver.RefMan, StateRail)->Flags |= 1;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_001271B8__9cRailNode);
#ifdef SKIP_ASM
// 31%: SSX Tricky's source, not yet checked against this game's assembly.
void cRailNode::func_001271B8()
{
    if (StateRail != -1) {
        func_00223368(&D_00299CC8.Resolver.RefMan, StateRail)->Flags &= ~1;
    }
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
// 66%: SSX Tricky's source, not yet checked against this game's assembly.
cBoostNode::cBoostNode(const int bucket, const int type, tInstanceRecord* inst, tMakeBoostData* data)
    : cControllerNode(bucket, type, inst)
{
    Type = data->Type;
    BoostTime = EA::Math::floatToInt(data->BoostTime * 60.0f);
    Time = Type == 1 ? BoostTime : 0;
    Boost = t4Vector(data->BoostX, data->BoostY, data->BoostZ, 0.0f);
    Unknown70.setOwner(this);
    MaxSpeed = data->MaxSpeed * 100.0f;
    Drag = data->Drag;
    Unknown70.func_00132F40(&Instance->m_fvMin, &Instance->m_fvMax);
    D_002852F8.getGame()->getBroadPhase()->func_00132090(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", __10cBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// 87%: only the last call's order: retail loads the game and the broad phase, then puts the box in the delay slot; ours puts the broad phase's load there. Same in every function that adds or removes its box; 20 forms of the expression (getters, locals, wrappers) give ours.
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
// 63%: SSX Tricky's source, not yet checked against this game's assembly.
cBoostNode::~cBoostNode()
{
    D_002852F8.getGame()->getBroadPhase()->func_00132160(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", update__10cBoostNode);
#ifdef SKIP_ASM
// 83%: SSX Tricky's source: as update__17cTrickTriggerNode, and the boost virtuals are one slot later here (0xE8/0xF0).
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
            int other = !pair->func_00111098(&Unknown70);
            cBxSortObjNode* owner = pair->Boxes[other]->Owner;
            if (owner->ObjNodeType == 0x3EF) {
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
// 99%: cBoarder is SSX Tricky's layout (the velocity is at 0xD0 here, 0x150 there); v0/v1 swapped at the scale.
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

INCLUDE_ASM("object/railmannode", func_001276F8);

INCLUDE_ASM("object/railmannode", func_00127818);

INCLUDE_ASM("object/railmannode", func_001278C0);

INCLUDE_ASM("object/railmannode", func_00127918);

INCLUDE_ASM("object/railmannode", func_00127DA8);

INCLUDE_ASM("object/railmannode", func_00127DB0);

INCLUDE_ASM("object/railmannode", func_00127DC8);

INCLUDE_ASM("object/railmannode", func_00127E20);

INCLUDE_ASM("object/railmannode", func_00127F00);

INCLUDE_ASM("object/railmannode", func_00127F80);

INCLUDE_ASM("object/railmannode", func_001281A8);

INCLUDE_ASM("object/railmannode", func_001281B8);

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

INCLUDE_ASM("object/railmannode", func_00128270);

INCLUDE_ASM("object/railmannode", func_00128350);

INCLUDE_ASM("object/railmannode", func_001283F8);

INCLUDE_ASM("object/railmannode", func_00128450);

INCLUDE_ASM("object/railmannode", func_001286F0);

INCLUDE_ASM("object/railmannode", func_00128748);

INCLUDE_ASM("object/railmannode", func_00128800);

INCLUDE_ASM("object/railmannode", func_00128870);

INCLUDE_ASM("object/railmannode", func_001288C0);

INCLUDE_ASM("object/railmannode", func_00128C10);

INCLUDE_ASM("object/railmannode", func_00128E08);

INCLUDE_ASM("object/railmannode", func_00128FD0);

INCLUDE_ASM("object/railmannode", func_001290E8);

INCLUDE_ASM("object/railmannode", func_00129150);

INCLUDE_ASM("object/railmannode", func_00129170);

INCLUDE_ASM("object/railmannode", func_00129308);

INCLUDE_ASM("object/railmannode", func_001293C8);

INCLUDE_ASM("object/railmannode", func_00129498);

INCLUDE_ASM("object/railmannode", func_00129510);

INCLUDE_ASM("object/railmannode", func_00129548);

INCLUDE_ASM("object/railmannode", func_001295F8);

INCLUDE_ASM("object/railmannode", func_00129690);

INCLUDE_ASM("object/railmannode", func_00129808);

INCLUDE_ASM("object/railmannode", func_00129888);

INCLUDE_ASM("object/railmannode", func_00129AC8);

INCLUDE_ASM("object/railmannode", func_00129AD0);

INCLUDE_ASM("object/railmannode", func_00129BA8);

INCLUDE_ASM("object/railmannode", func_00129C00);

INCLUDE_ASM("object/railmannode", func_00129D70);

INCLUDE_ASM("object/railmannode", func_00129E60);

INCLUDE_ASM("object/railmannode", func_00129EC0);

INCLUDE_ASM("object/railmannode", makeNeighbour__10cFenceNodeP15tInstanceRecordb);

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
// 6%: SSX Tricky's source, not yet checked against this game's assembly.
void cFenceNode::update()
{
    if (NextPropTime > 0 && --NextPropTime == 0) {
        makeNeighbour(NextInstance, true);
    }
    if (PrevPropTime > 0 && --PrevPropTime == 0) {
        makeNeighbour(PrevInstance, false);
    }
    Force += ForceStep;
    if (ForceMax < 0.01f && __builtin_fabsf(Force) < 0.01f) {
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
    updateGrid();
}
#endif

INCLUDE_ASM("object/railmannode", updateGrid__10cFenceNode);
#ifdef SKIP_ASM
// 0%: SSX Tricky's source, not yet checked against this game's assembly.
// Bends the grid into a half sine wave across its eight columns, scaled by the force and the fence's flexibility.
// A type 1 fence moves both rows; any other moves only the first (the second stays fixed).
void cFenceNode::updateGrid()
{
    if (GridMesh) {
        t3Vector amplitude(200.0f, 0.0f, 0.0f);
        amplitude *= Force * Flexibility;
        t3Vector offsets[8];
        t3Vector* offset = offsets;
        for (int i = 0; i < 8; i++) {
            *offset++ = amplitude * D_0031D350[i];
        }
        t3Vector verts[16];
        t3Vector normals[16];
        if (Type == 1) {
            for (int i = 0; i < 8; i++) {
                verts[i] = Unknown58[i] + offsets[i];
                verts[i + 8] = Unknown58[i + 8] + offsets[i];
                normals[i] = Unknown198;
                normals[i + 8] = Unknown198;
            }
        } else {
            for (int i = 0; i < 8; i++) {
                verts[i] = Unknown58[i] + offsets[i];
                verts[i + 8] = Unknown58[i + 8];
                normals[i] = Unknown198;
                normals[i + 8] = Unknown198;
            }
        }
        GridMesh->Update(verts, normals, Unknown118);
    }
}
#endif

INCLUDE_ASM("object/railmannode", setupFence__10cFenceNode);
#ifdef SKIP_ASM
// 0%: SSX Tricky's source, not yet checked against this game's assembly.
// Builds the fence's 8 by 2 grid from the instance's first quad.
void cFenceNode::setupFence()
{
    NextInstance = 0;
    Type = FenceData->Type;
    Flexibility = FenceData->Flexibility;
    ForceMax = 0.0f;
    Force = 0.0f;
    ForceStep = 0.0f;
    PrevInstance = 0;
    if (!(Instance->m_iFlags & 0x400)) {
        NextInstance = Instance->UnknownC8;
    }
    if (!(Instance->m_iFlags & 0x200)) {
        PrevInstance = Instance->UnknownC4;
    }
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
    GridMesh = D_00337C58->Unknown724->CreateGridMesh(8, 2, 0x60000000);
    const tModelRecord* model = Instance->m_Model;
    const tModelMesh* mesh = model->m_Meshes;
    t3Vector pos[4];
    t3Vector normals[4];
    t2Vector quv[4];
    D_00337C58->Unknown724->func_001E2948(mesh->Data, pos, normals, quv);
    Unknown1A4 = model->Unknown18;
    if (Unknown1A4.Vector.X < 1.0f) {
        Unknown1A4.Vector.X = 1.0f;
    }
    Unknown1A4.Vector.X *= 250.0f;
    Flexibility /= Unknown1A4.Vector.X;
    for (int i = 0; i < 4; i++) {
        pos[i].Vector.X *= 0.004f;
    }
    for (int column = 0; column < 8; column++) {
        Unknown58[column] = pos[0] + (pos[1] - pos[0]) * static_cast<float>(column) * (1.0f / 7.0f);
        Unknown58[column + 8] = pos[2] + (pos[3] - pos[2]) * static_cast<float>(column) * (1.0f / 7.0f);
        Unknown118[column] = quv[0] + (quv[1] - quv[0]) * static_cast<float>(column) * (1.0f / 7.0f);
        Unknown118[column + 8] = quv[2] + (quv[3] - quv[2]) * static_cast<float>(column) * (1.0f / 7.0f);
    }
    Unknown198 = normals[0];
    updateGrid();
}
#endif

INCLUDE_ASM("object/railmannode", func_00122C68__10cFenceNodeP12tScriptRiderPC11tScriptPoseT2);
#ifdef SKIP_ASM
// 99%: the hit is this game's first argument (a1), so the virtual has one argument less here than in SSX Tricky; its real list needs the callers.
// Something hit the fence: it takes the force and passes it to both neighbours.
// It gets a rider's hit in the place of the poses.
void cFenceNode::func_00122C68(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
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

INCLUDE_ASM("object/railmannode", func_0012A6B8__10cFenceNode);
#ifdef SKIP_ASM
// 4%: SSX Tricky's source, not yet checked against this game's assembly.
void cFenceNode::func_0012A6B8()
{
    if (D_00337C58->Unknown724->func_001E1B10(t4Vector(Instance->m_fvMin, 1.0f), t4Vector(Instance->m_fvMax, 1.0f)) == 1) {
        return;
    }
    t4Matrix transform = Instance->m_fmTransform.scale(t4Vector(Unknown1A4, 1.0f));
    if (GridMesh) {
        GridMesh->Render(&transform, Instance->m_MaterialBlock, &Instance->Unknown40);
    } else {
        D_00337C58->Unknown724->RenderModel(Instance->m_Model, Instance->m_MaterialBlock, Instance->m_fmTransform,
                                            &Instance->Unknown40, 0, 0);
    }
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

INCLUDE_ASM("object/railmannode", func_0012AB00);

INCLUDE_ASM("object/railmannode", func_0012AD28);

INCLUDE_ASM("object/railmannode", func_0012AE18);

INCLUDE_ASM("object/railmannode", func_0012AE78);

INCLUDE_ASM("object/railmannode", func_0012AF68);

INCLUDE_ASM("object/railmannode", func_0012AFE0);

INCLUDE_ASM("object/railmannode", func_0012B368);

INCLUDE_ASM("object/railmannode", func_0012B3D0);

INCLUDE_ASM("object/railmannode", func_0012B4A0);

INCLUDE_ASM("object/railmannode", func_0012B520);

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

INCLUDE_ASM("object/railmannode", func_0012B720__12cCrackedNode);
#ifdef SKIP_ASM
void cCrackedNode::func_0012A6B8()
{
    Unknown40.func_00142DA8();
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

INCLUDE_ASM("object/railmannode", func_0012B768);

INCLUDE_ASM("object/railmannode", func_0012B788);

INCLUDE_ASM("object/railmannode", func_0012B800);

INCLUDE_ASM("object/railmannode", func_0012B858);

INCLUDE_ASM("object/railmannode", func_0012B918);

INCLUDE_ASM("object/railmannode", func_0012BA80);

INCLUDE_ASM("object/railmannode", func_0012BAF0);

INCLUDE_ASM("object/railmannode", func_0012BB88);

INCLUDE_ASM("object/railmannode", func_0012BC60);

INCLUDE_ASM("object/railmannode", func_0012BCE8);

INCLUDE_ASM("object/railmannode", func_0012C008);

INCLUDE_ASM("object/railmannode", func_0012C0B0);

INCLUDE_ASM("object/railmannode", func_0012C290);

INCLUDE_ASM("object/railmannode", func_0012C390);

INCLUDE_ASM("object/railmannode", func_0012C4A8);

INCLUDE_ASM("object/railmannode", func_0012C580);

INCLUDE_ASM("object/railmannode", func_0012C5A0);

INCLUDE_ASM("object/railmannode", func_0012C788);

INCLUDE_ASM("object/railmannode", func_0012C968);

INCLUDE_ASM("object/railmannode", func_0012CBC8);

INCLUDE_ASM("object/railmannode", func_0012CF38);

INCLUDE_ASM("object/railmannode", func_0012D048);

INCLUDE_ASM("object/railmannode", func_0012D1A0);

INCLUDE_ASM("object/railmannode", func_0012D230);

INCLUDE_ASM("object/railmannode", func_0012D368);

INCLUDE_ASM("object/railmannode", func_0012D3C0);

INCLUDE_ASM("object/railmannode", func_0012D4A0);

INCLUDE_ASM("object/railmannode", func_0012D4F8);

INCLUDE_ASM("object/railmannode", func_0012D750);

INCLUDE_ASM("object/railmannode", func_0012D870);

INCLUDE_ASM("object/railmannode", func_0012DC68);

INCLUDE_ASM("object/railmannode", func_0012DEA0);

INCLUDE_ASM("object/railmannode", func_0012DEA8);

INCLUDE_ASM("object/railmannode", func_0012DEB0);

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
// 86%: cBoarder is SSX Tricky's layout (0x390 and 0x83D0+0x70 here for 0x460 and 0x5910); then the call order of __10cBoostNodeiP14cBxReplayFrame.
cTrickTriggerNode::cTrickTriggerNode(const int bucket, tInstanceRecord* inst, tMakeTrickTriggerData* data,
                                     cBoarder* rider)
    : cControllerNode(bucket, 0x15, inst)
{
    StateUnknown08 = data->Unknown0C;
    StateUnknown0C = data->Unknown10;
    StateUnknown1C = EA::Math::floatToInt(data->Time * 60.0f);
    Unknown4C = rider;
    StateUnknown14 = rider->Unknown460;
    Unknown50.setOwner(this);
    StateUnknown10 = rider->Unknown5820.Unknown74.Unknown7C;
    Unknown50.func_00132F40(&Instance->m_fvMin, &Instance->m_fvMax);
    D_002852F8.getGame()->getBroadPhase()->func_00132090(&Unknown50);
}
#endif

INCLUDE_ASM("object/railmannode", __17cTrickTriggerNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// 86%: the order of the argument loads at the two calls through the application object, as in __10cBoostNodeiP14cBxReplayFrame.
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
// 63%: SSX Tricky's source, not yet checked against this game's assembly.
cTrickTriggerNode::~cTrickTriggerNode()
{
    D_002852F8.getGame()->getBroadPhase()->func_00132160(&Unknown50);
}
#endif

INCLUDE_ASM("object/railmannode", update__17cTrickTriggerNode);
#ifdef SKIP_ASM
// 90%: SSX Tricky's source: the node type is 0x1A here (0x3EF), the rider state 0x868 (0x82C), cBoarder's offsets differ, and the pair's other box is read inline.
// Runs the instance's script once the rider has scored enough inside the box, and expires when the rider leaves it.
void cTrickTriggerNode::update()
{
    if (Unknown4C) {
        cBroadPhasePair* pair = Unknown50.Pairs;
        while (pair) {
            int other = !pair->func_00111098(&Unknown50);
            cBxSortObjNode* owner = pair->Boxes[other]->Owner;
            if (owner->ObjNodeType == 0x3EF) {
                cBoarder* rider = static_cast<cBoarderHandler*>(owner);
                if (rider == Unknown4C) {
                    if (rider->Unknown424 == 1) {
                        return;
                    }
                    if (rider->Unknown5820.Unknown74.Unknown7C - StateUnknown10 >= StateUnknown0C) {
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
void cEmitterNode::func_0012A6B8()
{
    Effect.func_001D8BC8();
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
void cParticleNode::func_0012A6B8()
{
    Effect.func_001D8BC8();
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

INCLUDE_ASM("object/railmannode", func_0012EE28);

INCLUDE_ASM("object/railmannode", func_0012EE80);

INCLUDE_ASM("object/railmannode", func_0012EE98);

INCLUDE_ASM("object/railmannode", func_0012EEB0);

INCLUDE_ASM("object/railmannode", _$_12cCrackedNode);
#ifdef SKIP_ASM
cCrackedNode::~cCrackedNode()
{
}
#endif

INCLUDE_ASM("object/railmannode", func_0012EF18);

INCLUDE_ASM("object/railmannode", func_0012EF88);

INCLUDE_ASM("object/railmannode", _$_8cTexFlip);

INCLUDE_ASM("object/railmannode", func_0012F000);

INCLUDE_ASM("object/railmannode", func_0012F018);

INCLUDE_ASM("object/railmannode", func_0012F030);

INCLUDE_ASM("object/railmannode", func_0012F038);

INCLUDE_ASM("object/railmannode", func_0012F040);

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


INCLUDE_ASM("object/railmannode", func_0012F0C8);

INCLUDE_ASM("object/railmannode", func_0012F0D0__10cRigidBodyRC8t4Vector);

INCLUDE_ASM("object/railmannode", func_0012F0D8);

INCLUDE_ASM("object/railmannode", func_0012F0F8);

INCLUDE_ASM("object/railmannode", func_0012F1C8);

INCLUDE_ASM("object/railmannode", func_0012F1F8__FR8t4VectorRC8t4Vector);

INCLUDE_ASM("object/railmannode", func_0012F210);

INCLUDE_ASM("object/railmannode", func_0012F278);
