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
void func_001E8420(cObjUnknown346488* table, tInstanceRecord* inst, const t4Matrix* transform, tLightMats* lights); // draws it
// The course's light at a point: an ambient colour, three colours and three directions.
void func_0021D410(cObjUnknown346488* table, const t4vect* position, tBoarderRenderVector* ambient,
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

INCLUDE_ASM("object/railmannode", func_00186DC8__11cRollerNode);
#ifdef SKIP_ASM
// 85%: SSX Tricky's source, not yet checked against this game's assembly.
void cRollerNode::func_00186DC8()
{
    if (Instance->m_iFlags & 4) {
        if (D_002852F8.Unknown724->func_001E1B10(Unknown2A0, Unknown2B0) == 1) {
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
        func_001CE310(&lights, &matrix);
        func_001E8420(&D_00299CC8, Instance, &matrix, &lights);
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

INCLUDE_ASM("object/railmannode", __13cLapBoostNodeiP15tInstanceRecordP17tMakeLapBoostData);
#ifdef SKIP_ASM
// 51%: SSX Tricky's source, not yet checked against this game's assembly.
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
// 87%: SSX Tricky's source, not yet checked against this game's assembly.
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
// 63%: SSX Tricky's source, not yet checked against this game's assembly.
cLapBoostNode::~cLapBoostNode()
{
    D_002852F8.getGame()->getBroadPhase()->func_00132160(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", update__13cLapBoostNode);
#ifdef SKIP_ASM
// 37%: SSX Tricky's source, not yet checked against this game's assembly.
// Carries the riders that touch it over the lap line: pulls each one to its middle once, slows him sideways and pushes
// him along. Also notes on which side of the node he came in, for the boost at the end of the tube.
void cLapBoostNode::update()
{
    int touched[6];
    for (int i = 0; i < D_002852F8.getGame()->Unknown1C->getNumRiders(); i++) {
        touched[i] = 0;
    }
    for (cBroadPhasePair* pair = Unknown70.Pairs; pair; pair = pair->Next[pair->func_00111098(&Unknown70)]) {
        int other = !pair->func_00111098(&Unknown70);
        cBxSortObjNode* owner = pair->Boxes[other]->Owner;
        if (owner->ObjNodeType != 0x3EF) {
            continue;
        }
        cBoarder* rider = static_cast<cBoarderHandler*>(owner);
        touched[rider->Unknown460] = 1;
        if (StateUnknown28[rider->Unknown460] >= rider->Unknown114) {
            StateUnknown28[rider->Unknown460]--;
        }
        if (StateUnknown28[rider->Unknown460] < 0) {
            continue;
        }
        if (StateUnknown34[rider->Unknown460] == 0) {
            tInstanceRecord* inst = Instance;
            int type = 0;
            if (rider->Unknown140.Vector.Z - inst->m_fvMin.Vector.Z > 1000.0f) {
                type = 2;
                t4Vector min(inst->m_fvMin.Vector.X, inst->m_fvMin.Vector.Y, 0.0f, 1.0f);
                t4Vector max(inst->m_fvMax.Vector.X, inst->m_fvMax.Vector.Y, 0.0f, 1.0f);
                t4Vector center = min + (max - min) * 0.5f;
                t4Vector position(rider->Unknown140.Vector.X, rider->Unknown140.Vector.Y, 0.0f, 1.0f);
                t4Vector axis = inst->m_fmTransform * t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
                axis.Vector.Z = 0.0f;
                if ((position - center) * axis < 0.0f) {
                    type = 1;
                }
            }
            D_0031D338[rider->Unknown460] = type;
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
            StateUnknown34[rider->Unknown460] = 1;
            rider->Unknown150[0] *= 0.92f;
            rider->Unknown150[1] *= 0.92f;
            t4Vector& velocity = static_cast<t4Vector&>(rider->Unknown150);
            float speed = StateMaxSpeed - velocity * StateUnknown10;
            if (speed > 0.0f) {
                t4Vector push = StateUnknown10 * (speed * StateDrag * (1.0f / 60.0f));
                velocity += push;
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
// 90%: SSX Tricky's source, not yet checked against this game's assembly.
void cLapBoostNode::expire(const bool runscript)
{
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
// 81%: SSX Tricky's source, not yet checked against this game's assembly.
cRandomBoostNode::cRandomBoostNode(const int bucket, tInstanceRecord* inst, tMakeRandomBoostData* data)
    : cBoostNode(bucket, 0x10, inst, data)
{
    StateUnknown10 = t4Vector(data->X, data->Y, data->Z, 0.0f);
    MEM_fill(StateUnknown80, 0, 6);
    for (int i = 0; i < 6; i++) {
        StateUnknown20[i] = t4Vector(1e10f, 1e10f, 1e10f, 0.0f);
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
// 90%: SSX Tricky's source, not yet checked against this game's assembly.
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
// 3%: SSX Tricky's source, not yet checked against this game's assembly.
void cRandomBoostNode::boostEnd()
{
    if (Time <= 0) {
        for (int i = 0; i < D_002852F8.getGame()->Unknown1C->getNumRiders(); i++) {
            if (StateUnknown80[i] == 0) {
                (StateUnknown20 + i)->Vector.X = 1e10f;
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
// 82%: SSX Tricky's source, not yet checked against this game's assembly.
cZBoostNode::cZBoostNode(const int bucket, tInstanceRecord* inst, tMakeZBoostData* data) : cControllerNode(bucket, 0x12, inst)
{
    StateUnknown10 = t4Vector(data->BoostX, data->BoostY, data->BoostZ, 0.0f);
    StateMaxSpeed = data->MaxSpeed * 100.0f;
    StateDrag = data->Drag;
    StateUnknown2C = data->Unknown20;
    StateUnknown30 = data->Unknown24;
    MEM_fill(StateUnknown34, 0, 6);
    Unknown70.setOwner(this);
    Unknown70.func_00132F40(&Instance->m_fvMin, &Instance->m_fvMax);
    D_002852F8.getGame()->getBroadPhase()->func_00132090(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", __11cZBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// 87%: SSX Tricky's source, not yet checked against this game's assembly.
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
// 63%: SSX Tricky's source, not yet checked against this game's assembly.
cZBoostNode::~cZBoostNode()
{
    D_002852F8.getGame()->getBroadPhase()->func_00132160(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", update__11cZBoostNode);
#ifdef SKIP_ASM
// 76%: SSX Tricky's source, not yet checked against this game's assembly.
// Lifts the riders that touch it to its height, then pushes them along until they are above it. Expires when nobody
// is being lifted.
void cZBoostNode::update()
{
    bool alive = false;
    cBroadPhasePair* pair = Unknown70.Pairs;
    while (pair) {
        int other = !pair->func_00111098(&Unknown70);
        cBxSortObjNode* owner = pair->Boxes[other]->Owner;
        if (owner->ObjNodeType == 0x3EF) {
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
                if (StateUnknown2C - height < StateUnknown30) {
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
// 76%: SSX Tricky's source, not yet checked against this game's assembly.
cUVScrollNode::cUVScrollNode(const int bucket, const int type, tInstanceRecord* inst, tMakeUVScrollData* data)
    : cControllerNode(bucket, type, inst)
{
    Unknown50 = data;
    StateUnknown0C = EA::Math::floatToInt(data->Unknown20 * 60.0f);
    UVOffset.Vector.X = 0;
    UVOffset.Vector.Y = 0;
    Unknown64 = 0;
    TimeOn = data->TimeOn;
    StateUnknown1C = true;
    TimeOff = data->TimeOff;
    StateUnknown18 = 0;
    StateUnknown08 = data->Unknown0C;
    StateUnknown20 = 30;
    func_00128870();
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
    func_00142220();
}
#endif

INCLUDE_ASM("object/railmannode", __13cUVScrollNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// 92%: SSX Tricky's source, not yet checked against this game's assembly.
cUVScrollNode::cUVScrollNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cUVScrollNodeState*>(this)), sizeof(cUVScrollNodeState));
    ASSERT(cUVScrollNodeState::StateSize == sizeof(cUVScrollNodeState));
    Unknown50 = reinterpret_cast<tMakeUVScrollData*>(func_00197D80(data, data));
    func_00128870();
    func_00142220();
}
#endif

INCLUDE_ASM("object/railmannode", func_00128870__13cUVScrollNode);
#ifdef SKIP_ASM
// 0%: SSX Tricky's source, not yet checked against this game's assembly.
void cUVScrollNode::func_00128870()
{
    tMakeUVScrollData* data = Unknown50;
    UVScroll.Vector.X = data->ScrollU;
    UVScroll.Vector.Y = data->ScrollV;
    TimeOn = data->TimeOn;
    TimeOff = data->TimeOff;
    tModelRecord* model = Instance->m_Model;
    tModelMesh* mesh = model->m_Meshes;
    Unknown64 = 0;
    for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        if (mesh->Data) {
            Unknown64 += mesh->Data->Unknown20;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", update__13cUVScrollNode);
#ifdef SKIP_ASM
// 73%: SSX Tricky's source, not yet checked against this game's assembly.
// Scrolls the texture for TimeOn seconds and rests for TimeOff. Types 1 and 2 turn round each time; type 1 also
// speeds up and slows down.
void cUVScrollNode::update()
{
    if (StateUnknown20 > 0) {
        StateUnknown20--;
    }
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
                StateUnknown1C = false;
            }
            if (StateUnknown08 == 1 || StateUnknown08 == 2) {
                UVScroll = -UVScroll;
            }
        }
        if (StateUnknown1C) {
            if (StateUnknown08 == 1) {
                const t2Vector& scroll = UVScroll;
                if (UVScroll.Vector.X < 0.0f) {
                    if (StateUnknown18 < TimeOn * 0.5f) {
                        UVOffset += scroll * StateUnknown18 * (1.0f / TimeOn);
                    } else {
                        UVOffset += scroll * (TimeOn - StateUnknown18) * (1.0f / TimeOn);
                    }
                } else {
                    float left = TimeOn - StateUnknown18;
                    if (left < TimeOn * 0.5f) {
                        UVOffset += scroll * left * (1.0f / TimeOn);
                    } else {
                        UVOffset += scroll * (TimeOn - left) * (1.0f / TimeOn);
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
            StateUnknown1C = true;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00186DC8__13cUVScrollNode);
#ifdef SKIP_ASM
// 23%: SSX Tricky's source, not yet checked against this game's assembly.
// Draws the instance with its scrolled UVs; only the first node of a model scrolls it each frame.
void cUVScrollNode::func_00186DC8()
{
    const tModelRecord* model = Instance->m_Model;
    cPS2GraphicsMan* graphics = D_002852F8.Unknown724;
    t2Vector offsets[24];
    const t2Vector* scroll = offsets;
    for (int i = 0; i < Unknown64; i++) {
        offsets[i] = UVOffset;
    }
    if (Unknown68 >= 0) {
        int drawn = D_00295E90[Unknown68].Unknown8;
        D_00295E90[Unknown68].Unknown8 = kUVScrollDrawn;
        if (drawn) {
            scroll = 0;
        }
    }
    graphics->RenderModel(model, Instance->m_MaterialBlock,
                          Instance->m_fmTransform, &Instance->Unknown40, 0, scroll);
}
#endif

INCLUDE_ASM("object/railmannode", func_00128E08);

INCLUDE_ASM("object/railmannode", signal__13cUVScrollNodeif);
#ifdef SKIP_ASM
// 99%: only the members' offsets: this game's cUVScrollNodeState is 0x20 bytes (Tricky 0x24).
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
// 96%: SSX Tricky's source: this game's cUVScrollNodeState is 0x20 bytes (Tricky 0x24), so the node's own members are 4 lower.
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
// 87%: SSX Tricky's source, not yet checked against this game's assembly.
cTexFlip::cTexFlip()
{
    Instance = 0;
    TexIndex = 0;
    NumMaterials = 0;
    NumTexFlipMaterials = 0;
}
#endif

INCLUDE_ASM("object/railmannode", func_00129170__8cTexFlipP15tInstanceRecordi);
#ifdef SKIP_ASM
// 8%: , see doc/problematic_functions.md
void cTexFlip::func_00129170(tInstanceRecord* inst, int texIndex)
{
    Instance = inst;
    NumMaterials = inst->m_MaterialBlock->NumMaterials;
    int i;
    for (i = 0; i < NumMaterials; i++) {
        if (Instance->m_MaterialBlock->Materials[i].m_pMaterial->TextureFlip) {
            NumTexFlipMaterials = Instance->m_MaterialBlock->Materials[i].m_pMaterial->TextureFlip->NumTextures;
            break;
        }
    }
    func_00129308(texIndex);
    MEM_fill(&MaterialBlock, 0, sizeof(MaterialBlock));
    MaterialBlock.NumMaterials = NumMaterials;
    for (i = 0; i < NumMaterials; i++) {
        tMaterialRecord* material = Instance->m_MaterialBlock->Materials[i].m_pMaterial;
        if (material->TextureFlip) {
            tMaterialRecord* record = &MaterialBlock.MaterialRecords[i];
            MaterialBlock.Materials[i] = record;
            record->Unknown40 = material->Unknown40;
            for (int j = 0; j < 3; j++) {
                MaterialBlock.MaterialRecords[0].Unknown02[j] = -1;
            }
            MaterialBlock.MaterialRecords[i].Texture = material->TextureFlip->Textures[TexIndex].Texture;
        } else {
            MaterialBlock.Materials[i] = material;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00129308__8cTexFlipi);
#ifdef SKIP_ASM
// 0%: SSX Tricky's source, not yet checked against this game's assembly.
// Picks the texture to show: a negative index is a random one, then it is kept inside the flip's textures.
void cTexFlip::func_00129308(int index)
{
    if (index < 0) {
        if (NumTexFlipMaterials >= 3) {
            index = EA::Math::floatToInt(EA::Math::fCeil(frand(1.0f, static_cast<float>(NumTexFlipMaterials))));
        } else {
            index = 1;
        }
    }
    if (index >= NumTexFlipMaterials) {
        index = NumTexFlipMaterials - 1;
    }
    TexIndex = index;
}
#endif

INCLUDE_ASM("object/railmannode", func_001293C8);

INCLUDE_ASM("object/railmannode", setupMaterialRecords__8cTexFlip);

INCLUDE_ASM("object/railmannode", func_00129510);

INCLUDE_ASM("object/railmannode", func_00129548__8cTexFlip);

INCLUDE_ASM("object/railmannode", func_001295F8);

INCLUDE_ASM("object/railmannode", __12cTexFlipNodeiP15tInstanceRecordP16tMakeTexFlipData);
#ifdef SKIP_ASM
// 81%: , see doc/problematic_functions.md
cTexFlipNode::cTexFlipNode(const int bucket, tInstanceRecord* inst, tMakeTexFlipData* data)
    : cControllerNode(bucket, 0xB, inst)
{
    StateUnknown0C = EA::Math::floatToInt(data->Unknown18 * 60.0f);
    StateUnknown14 = data->Unknown14 * (1.0f / 60.0f);
    Unknown2D0 = true;
    StateUnknown20 = data->Unknown10;
    StateUnknown10 = 0;
    StateUnknown18 = StateUnknown14;
    StateUnknown08 = data->Unknown1C;
    StateUnknown24 = 30;
    if (data->StartId < StateUnknown10) {
        StateUnknown1C = EA::Math::floatToInt(EA::Math::fCeil(frand(StateUnknown10, StateUnknown10 + 8.0f)));
    } else {
        StateUnknown1C = data->StartId;
    }
    if (data->StartId == -2.0f) {
        StateUnknown28 = 1;
    } else {
        StateUnknown28 = 0;
    }
    Unknown58.func_00129170(Instance, StateUnknown1C);
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/railmannode", __12cTexFlipNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// 96%: SSX Tricky's source: this game's cTexFlipNodeState is 0x20 bytes (Tricky 0x2C).
cTexFlipNode::cTexFlipNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cTexFlipNodeState*>(this)), sizeof(cTexFlipNodeState));
    ASSERT(cTexFlipNodeState::StateSize == sizeof(cTexFlipNodeState));
    Unknown58.func_00129170(Instance, StateUnknown1C);
}
#endif

INCLUDE_ASM("object/railmannode", update__12cTexFlipNode);
#ifdef SKIP_ASM
// 44%: SSX Tricky's source, not yet checked against this game's assembly.
// Shows the next texture each time the timer passes 1. Type 0 steps forwards or backwards, or picks a random texture;
// types 1 and 2 take turns, a step at 10 frames a second and one after a random wait.
void cTexFlipNode::update()
{
    if (StateUnknown24 > 0) {
        StateUnknown24--;
    }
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
            if (StateUnknown08 == 0) {
                if (StateUnknown20 == 0) {
                    if (StateUnknown28 && Unknown58.getNumTextures() > 1) {
                        StateUnknown1C = EA::Math::floatToInt(EA::Math::fCeil(frand(0.0f, static_cast<float>(Unknown58.getNumTextures() - 1))));
                    } else {
                        StateUnknown1C++;
                        if (StateUnknown1C >= Unknown58.getNumTextures()) {
                            StateUnknown1C = 0;
                        }
                    }
                } else {
                    if (StateUnknown28 && Unknown58.getNumTextures() > 1) {
                        StateUnknown1C = EA::Math::floatToInt(EA::Math::fCeil(frand(0.0f, static_cast<float>(Unknown58.getNumTextures() - 1))));
                    } else {
                        StateUnknown1C--;
                        if (StateUnknown1C < 0) {
                            StateUnknown1C = Unknown58.getNumTextures() - 1;
                        }
                    }
                }
            } else if (StateUnknown08 == 1) {
                StateUnknown08 = 2;
                StateUnknown1C++;
                StateUnknown14 = 1.0f / 6.0f;
                if (StateUnknown1C >= Unknown58.getNumTextures()) {
                    StateUnknown1C = 0;
                }
            } else if (StateUnknown08 == 2) {
                StateUnknown14 = StateUnknown18 * frand(0.25f, 1.0f);
                StateUnknown08 = 1;
                StateUnknown1C++;
                if (StateUnknown1C >= Unknown58.getNumTextures()) {
                    StateUnknown1C = 0;
                }
            }
            Unknown58.func_00129308(StateUnknown1C);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00186DC8__12cTexFlipNode);
#ifdef SKIP_ASM
// 0%: SSX Tricky's source, not yet checked against this game's assembly.
void cTexFlipNode::func_00186DC8()
{
    if (Unknown2D0) {
        Unknown58.func_00129548();
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__12cTexFlipNodeif);
#ifdef SKIP_ASM
// 39%: SSX Tricky's source, not yet checked against this game's assembly.
void cTexFlipNode::signal(int signal, float arg)
{
    switch (signal) {
    case 1:
        StateUnknown14 = arg;
        break;
    case 2:
        if (arg >= 0.0f && arg < 9.0f) {
            StateUnknown1C = EA::Math::floatToInt(EA::Math::fCeil(arg));
            Unknown58.func_00129308(StateUnknown1C);
        }
        break;
    case 3:
        StateUnknown1C++;
        if (StateUnknown1C >= Unknown58.getNumTextures()) {
            StateUnknown1C = 1;
        }
        Unknown58.func_00129308(StateUnknown1C);
        break;
    case 4:
        Unknown2D0 = arg != 0.0f;
        break;
    default:
        cControllerNode::signal(signal, arg);
        break;
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__12cTexFlipNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// 95%: SSX Tricky's source: this game's cTexFlipNodeState is 0x20 bytes (Tricky 0x2C).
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
// 45%: SSX Tricky's source, not yet checked against this game's assembly.
// A fence that something hit.
cFenceNode::cFenceNode(const int bucket, tInstanceRecord* inst, tMakeFenceData* data, const tCollideInfo* collide)
    : cControllerNode(bucket, 0xC, inst)
{
    FenceData = data;
    setupFence();
    float force = 0.0f;
    NextPropTime = 0;
    PrevPropTime = 0;
    if (GridMesh) {
        t4Vector axis = !(Instance->m_fmTransform * t4Vector(1.0f, 0.0f, 0.0f, 0.0f));
        force = axis * collide->Direct;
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
// 81%: SSX Tricky's source, not yet checked against this game's assembly.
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
// 77%: SSX Tricky's source, not yet checked against this game's assembly.
cFenceNode::~cFenceNode()
{
    if (GridMesh) {
        D_002852F8.Unknown724->DeleteGridMesh(GridMesh);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __10cFenceNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// 74%: SSX Tricky's source, not yet checked against this game's assembly.
cFenceNode::cFenceNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    cFenceNodeState* state = this;
    FenceData = reinterpret_cast<tMakeFenceData*>(func_00197D80(data, data));
    setupFence();
    data->read(reinterpret_cast<char*>(state), sizeof(cFenceNodeState));
}
#endif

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
    GridMesh = D_002852F8.Unknown724->CreateGridMesh(8, 2, 0x60000000);
    const tModelRecord* model = Instance->m_Model;
    const tModelMesh* mesh = model->m_Meshes;
    t3Vector pos[4];
    t3Vector normals[4];
    t2Vector quv[4];
    D_002852F8.Unknown724->func_001E2948(mesh->Data, pos, normals, quv);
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

INCLUDE_ASM("object/railmannode", func_00186DC8__10cFenceNode);
#ifdef SKIP_ASM
// 4%: SSX Tricky's source, not yet checked against this game's assembly.
void cFenceNode::func_00186DC8()
{
    if (D_002852F8.Unknown724->func_001E1B10(t4Vector(Instance->m_fvMin, 1.0f), t4Vector(Instance->m_fvMax, 1.0f)) == 1) {
        return;
    }
    t4Matrix transform = Instance->m_fmTransform.scale(t4Vector(Unknown1A4, 1.0f));
    if (GridMesh) {
        GridMesh->Render(&transform, Instance->m_MaterialBlock, &Instance->Unknown40);
    } else {
        D_002852F8.Unknown724->RenderModel(Instance->m_Model, Instance->m_MaterialBlock, Instance->m_fmTransform,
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

INCLUDE_ASM("object/railmannode", __9cFlagNodeiP15tInstanceRecordP13tMakeFlagData);
#ifdef SKIP_ASM
// 28%: SSX Tricky's source, not yet checked against this game's assembly.
cFlagNode::cFlagNode(const int bucket, tInstanceRecord* inst, tMakeFlagData* data) : cControllerNode(bucket, 0xD, inst)
{
    FlagData = data;
    func_0012AE78();
}
#endif

INCLUDE_ASM("object/railmannode", __9cFlagNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// 83%: SSX Tricky's source, not yet checked against this game's assembly.
cFlagNode::cFlagNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    FlagData = reinterpret_cast<tMakeFlagData*>(func_00197D80(data, data));
    func_0012AE78();
    data->read(reinterpret_cast<char*>(static_cast<cFlagNodeState*>(this)), sizeof(cFlagNodeState));
    ASSERT(cFlagNodeState::StateSize == sizeof(cFlagNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", _$_9cFlagNode);
#ifdef SKIP_ASM
// 77%: SSX Tricky's source, not yet checked against this game's assembly.
cFlagNode::~cFlagNode()
{
    if (GridMesh) {
        D_002852F8.Unknown724->DeleteGridMesh(GridMesh);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0012AE78__9cFlagNode);

INCLUDE_ASM("object/railmannode", update__9cFlagNode);
#ifdef SKIP_ASM
// 37%: SSX Tricky's source, not yet checked against this game's assembly.
void cFlagNode::update()
{
    if (StateUnknown08 > 0) {
        if (--StateUnknown08 == 0) {
            expire(true);
            return;
        }
    }
    Unknown44 += Unknown3C;
    if (Unknown44 >= 1.0f) {
        Unknown44 -= 1.0f;
    }
    func_00144EC8();
}
#endif

INCLUDE_ASM("object/railmannode", func_0012AFE0);

INCLUDE_ASM("object/railmannode", writeToReplayFrame__9cFlagNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// 96%: SSX Tricky's source: this game's cFlagNodeState is 0x14 bytes (Tricky 0xC).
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
// 94%: SSX Tricky's source, not yet checked against this game's assembly.
cCrackedNode::cCrackedNode(const int bucket, tInstanceRecord* inst, tMakeCrackedData* data, const tCollideInfo* collide)
    : cControllerNode(bucket, 14, inst)
{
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
// 88%: SSX Tricky's source, not yet checked against this game's assembly.
// Counts the node's times down; once its strength is used up it runs the instance's script or dies.
void cCrackedNode::update()
{
    if (StateUnknown0C > 0) {
        StateUnknown0C--;
    }
    if (StateUnknown08 > 0) {
        if (--StateUnknown08 == 0) {
            expire(true);
            return;
        }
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

INCLUDE_ASM("object/railmannode", func_00122C68__12cCrackedNodeP12tScriptRiderPC11tScriptPoseT2);
#ifdef SKIP_ASM
// 80%: SSX Tricky's source, not yet checked against this game's assembly.
// It gets a rider's hit in the place of the poses.
void cCrackedNode::func_00122C68(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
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
// 46%: SSX Tricky's source, not yet checked against this game's assembly.
cCrowdBoxNode::cCrowdBoxNode(const int bucket, tInstanceRecord* inst, tMakeCrowdBoxData* data)
    : cControllerNode(bucket, 0x11, inst)
{
    StateUnknown08 = data->Unknown10;
    StateUnknown0C = data->Unknown14;
    StateUnknown10 = 0;
    func_00145C00();
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/railmannode", __13cCrowdBoxNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// 24%: SSX Tricky's source, not yet checked against this game's assembly.
cCrowdBoxNode::cCrowdBoxNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cCrowdBoxNodeState*>(this)), sizeof(cCrowdBoxNodeState));
    ASSERT(cCrowdBoxNodeState::StateSize == sizeof(cCrowdBoxNodeState));
    func_00145C00();
}
#endif

INCLUDE_ASM("object/railmannode", func_0012BA80);

INCLUDE_ASM("object/railmannode", update__13cCrowdBoxNode);
#ifdef SKIP_ASM
// 0%: SSX Tricky's source, not yet checked against this game's assembly.
// Every fifth tick, sets how lively the crowd is by the riders near it, and changes its pictures.
void cCrowdBoxNode::update()
{
    if (D_002852F8.getGame()->Unknown1C->Tick % 5 == 0) {
        StateUnknown10 = 7;
        if (D_002852F8.getGame()->Unknown1C->CurrentAIState != 1) {
            StateUnknown10 = 0;
            for (int i = 0; i < D_002852F8.getGame()->Unknown1C->getNumRiders(); i++) {
                cBoarder* rider = D_002852F8.getGame()->Unknown1C->Boarders[i];
                if (rider->Unknown41C == 1) {
                    if (~(static_cast<t4Vector&>(rider->Unknown140) - getMatrixPosition(Instance->m_fmTransform)) <= 20000.0f) {
                        StateUnknown10 = (D_002C56E8->func_002213F8(rider->Unknown38) + 4) & 7;
                    }
                }
            }
        }
        func_0012BB88();
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0012BB88__13cCrowdBoxNode);

INCLUDE_ASM("object/railmannode", func_0012BC60);

INCLUDE_ASM("object/railmannode", func_0012BCE8);

INCLUDE_ASM("object/railmannode", func_0012C008);

INCLUDE_ASM("object/railmannode", func_0012C0B0);

INCLUDE_ASM("object/railmannode", func_0012C290);

INCLUDE_ASM("object/railmannode", func_0012C390);

INCLUDE_ASM("object/railmannode", func_0012C4A8);

INCLUDE_ASM("object/railmannode", func_0012C580);

INCLUDE_ASM("object/railmannode", func_00186DC8__13cCrowdBoxNode);
#ifdef SKIP_ASM
// 29%: SSX Tricky's source, not yet checked against this game's assembly.
// Draws the crowd when it is in view.
void cCrowdBoxNode::func_00186DC8()
{
    cPS2GraphicsMan* graphics = D_002852F8.Unknown724;
    if (graphics->func_001E1B10(t4Vector(Instance->m_fvMin, 1.0f), t4Vector(Instance->m_fvMax, 1.0f)) != 1) {
        graphics->RenderModel(Instance->m_Model,
                              reinterpret_cast<const tMaterialBlockRecord*>(&Materials), Instance->m_fmTransform,
                              &Instance->Unknown40, 0, 0);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0012C788);

INCLUDE_ASM("object/railmannode", func_0012C968);

INCLUDE_ASM("object/railmannode", func_0012CBC8);

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cCrowdBoxNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// 24%: SSX Tricky's source, not yet checked against this game's assembly.
void cCrowdBoxNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cCrowdBoxNodeState* state = this;
    state->StateSize = sizeof(cCrowdBoxNodeState);
    state->StateMarker = 0xDEADBF00;
    data->write(reinterpret_cast<const char*>(state), sizeof(cCrowdBoxNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __20cUVScrollTexFlipNodeiP15tInstanceRecordP24tMakeUVScrollTexFlipData);
#ifdef SKIP_ASM
// 76%: , see doc/problematic_functions.md
cUVScrollTexFlipNode::cUVScrollTexFlipNode(const int bucket, tInstanceRecord* inst, tMakeUVScrollTexFlipData* data)
    : cUVScrollNode(bucket, 0x13, inst, data)
{
    cUVScrollTexFlipNodeState* state = this;
    state->StateUnknown08 = data->Unknown2C;
    state->StateUnknown18 = data->Unknown28 * (1.0f / 60.0f);
    state->StateUnknown1C = state->StateUnknown18;
    state->StateUnknown14 = 0.0f;
    state->StateUnknown0C = data->Unknown30;
    if (data->StartId < state->StateUnknown14) {
        state->StateUnknown10 = EA::Math::floatToInt(EA::Math::fCeil(frand(state->StateUnknown14, state->StateUnknown14 + 8.0f)));
    } else {
        state->StateUnknown10 = data->StartId;
    }
    if (data->StartId == -2.0f) {
        state->StateUnknown20 = 1;
    } else {
        state->StateUnknown20 = 0;
    }
    Unknown90.func_00129170(Instance, state->StateUnknown10);
}
#endif

INCLUDE_ASM("object/railmannode", __20cUVScrollTexFlipNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// 76%: SSX Tricky's source, not yet checked against this game's assembly.
cUVScrollTexFlipNode::cUVScrollTexFlipNode(const int bucket, cBxReplayFrame* data) : cUVScrollNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cUVScrollTexFlipNodeState*>(this)),
               sizeof(cUVScrollTexFlipNodeState));
    Unknown90.func_00129170(Instance, StateUnknown10);
}
#endif

INCLUDE_ASM("object/railmannode", update__20cUVScrollTexFlipNode);
#ifdef SKIP_ASM
// 0%: SSX Tricky's source, not yet checked against this game's assembly.
// Flips the texture as cTexFlipNode does, then scrolls it.
void cUVScrollTexFlipNode::update()
{
    cUVScrollTexFlipNodeState* flip = this;
    if (flip->StateUnknown18 > 0.0f) {
        flip->StateUnknown14 += flip->StateUnknown18;
        if (flip->StateUnknown14 >= 1.0f) {
            flip->StateUnknown14 -= 1.0f;
            if (flip->StateUnknown08 == 0) {
                if (flip->StateUnknown0C == 0) {
                    if (flip->StateUnknown20 && Unknown90.getNumTextures() > 1) {
                        flip->StateUnknown10 = EA::Math::floatToInt(EA::Math::fCeil(frand(0.0f, static_cast<float>(Unknown90.getNumTextures() - 1))));
                    } else {
                        flip->StateUnknown10++;
                        if (flip->StateUnknown10 >= Unknown90.getNumTextures()) {
                            flip->StateUnknown10 = 0;
                        }
                    }
                } else {
                    if (flip->StateUnknown20 && Unknown90.getNumTextures() > 1) {
                        flip->StateUnknown10 = EA::Math::floatToInt(EA::Math::fCeil(frand(0.0f, static_cast<float>(Unknown90.getNumTextures() - 1))));
                    } else {
                        flip->StateUnknown10--;
                        if (flip->StateUnknown10 < 0) {
                            flip->StateUnknown10 = Unknown90.getNumTextures() - 1;
                        }
                    }
                }
            } else if (flip->StateUnknown08 == 1) {
                flip->StateUnknown08 = 2;
                flip->StateUnknown10++;
                flip->StateUnknown18 = 1.0f / 6.0f;
                if (flip->StateUnknown10 >= Unknown90.getNumTextures()) {
                    flip->StateUnknown10 = 0;
                }
            } else if (flip->StateUnknown08 == 2) {
                flip->StateUnknown18 = flip->StateUnknown1C * frand(0.25f, 1.0f);
                flip->StateUnknown08 = 1;
                flip->StateUnknown10++;
                if (flip->StateUnknown10 >= Unknown90.getNumTextures()) {
                    flip->StateUnknown10 = 0;
                }
            }
            Unknown90.func_00129308(flip->StateUnknown10);
        }
    }
    cUVScrollNode::update();
}
#endif

INCLUDE_ASM("object/railmannode", func_00186DC8__20cUVScrollTexFlipNode);
#ifdef SKIP_ASM
// 52%: SSX Tricky's source, not yet checked against this game's assembly.
void cUVScrollTexFlipNode::func_00186DC8()
{
    Unknown90.setupMaterialRecords();
    func_001427B8(&Unknown90.MaterialBlock, Unknown308);
}
#endif

INCLUDE_ASM("object/railmannode", signal__20cUVScrollTexFlipNodeif);
#ifdef SKIP_ASM
// 91%: SSX Tricky's source, not yet checked against this game's assembly.
void cUVScrollTexFlipNode::signal(int signal, float arg)
{
    if (signal == 21) {
        cUVScrollTexFlipNodeState::StateUnknown18 = arg;
    } else if (signal == 22) {
        if (arg >= 0.0f && arg < 9.0f) {
            cUVScrollTexFlipNodeState::StateUnknown10 = EA::Math::floatToInt(EA::Math::fCeil(arg));
            Unknown90.func_00129308(cUVScrollTexFlipNodeState::StateUnknown10);
        }
    } else if (signal == 23) {
        cUVScrollTexFlipNodeState::StateUnknown10++;
        if (cUVScrollTexFlipNodeState::StateUnknown10 >= Unknown90.getNumTextures()) {
            cUVScrollTexFlipNodeState::StateUnknown10 = 1;
        }
        Unknown90.func_00129308(cUVScrollTexFlipNodeState::StateUnknown10);
    } else {
        cUVScrollNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__20cUVScrollTexFlipNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// 95%: SSX Tricky's source: this game's cUVScrollTexFlipNodeState is 0x18 bytes (Tricky 0x24).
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
// 0%: SSX Tricky's source, not yet checked against this game's assembly.
// Sets up the flying pieces of an instance: each mesh starts at its place in the world, with the frames of the
// animation that drove the instance if there was one, and init picks the spins and velocities.
cMeshAnimNode::cMeshAnimNode(const int bucket, tInstanceRecord* inst, tMakeMeshAnimData* data,
                             const tCollideInfo* collide, cControllerNode* parent)
    : cControllerNode(bucket, 0x14, inst)
{
    Type = data->Type;
    StateLife = EA::Math::floatToInt(data->Life * 60.0f);
    Drag = data->Drag;
    Unknown6D0 = 0;
    Unknown6C0 = 0;
    tModelRecord* model = Instance->m_Model;
    const tModelMesh* meshes = model->m_Meshes;
    t4Matrix matrices[24];
    if (parent && parent->func_00186CA0()) {
        const tModelMesh* mesh = meshes;
        cAnimObjectNode* anim = static_cast<cAnimObjectNode*>(parent);
        int frame = 0;
        anim->func_0019ADE8();
        for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
            if (mesh->Unknown10) {
                int parentMesh = mesh->Unknown00;
                if (parentMesh != -1) {
                    matrices[i] = *anim->func_001998D0(frame++) * matrices[parentMesh];
                } else {
                    matrices[i] = *anim->func_001998D0(frame++);
                }
            } else {
                if (mesh->Unknown14) {
                    matrices[i] = *mesh->Unknown14;
                } else {
                    matrices[i] = t4Matrix::Identity;
                }
                if (mesh->Unknown00 != -1) {
                    matrices[i] = matrices[i] * matrices[mesh->Unknown00];
                }
            }
        }
    } else {
        const tModelMesh* mesh = meshes;
        for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
            if (mesh->Unknown14) {
                matrices[i] = *mesh->Unknown14;
            } else {
                matrices[i] = t4Matrix::Identity;
            }
            if (mesh->Unknown00 != -1) {
                matrices[i] = matrices[i] * matrices[mesh->Unknown00];
            }
        }
    }
    for (int i = 0; i < model->m_iNumMeshes; i++) {
        tPose pose(matrices[i] * Instance->m_fmTransform);
        Qrot[i] = pose.Q;
        Pos[i] = pose.P;
    }
    Disperse = t4Vector(data->DisperseX, data->DisperseY, data->DisperseZ, 0.0f);
    if (data->VelX == 0.0f && data->VelY == 0.0f && data->VelZ == 0.0f) {
        if (collide) {
            InitVel = EA::Math::fAbs(collide->Vel) * collide->Direct;
        } else {
            InitVel = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        }
    } else {
        InitVel = Instance->m_fmTransform * t4Vector(data->VelX, data->VelY, data->VelZ, 0.0f);
    }
    InitVel *= data->VelScale;
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
    init();
}
#endif

INCLUDE_ASM("object/railmannode", __13cMeshAnimNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// 80%: SSX Tricky's source, not yet checked against this game's assembly.
cMeshAnimNode::cMeshAnimNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    cMeshAnimNodeState* state = this;
    data->read(reinterpret_cast<char*>(state), sizeof(cMeshAnimNodeState));
    Unknown6CC = 0;
    Unknown6C0 = 0;
}
#endif

INCLUDE_ASM("object/railmannode", init__13cMeshAnimNode);
#ifdef SKIP_ASM
// 63%: SSX Tricky's source, not yet checked against this game's assembly.
// Gives each mesh a random spin (rate and unit axis) and a velocity: the initial velocity per tick plus a random
// spread of up to Disperse per second (x and y in either direction).
void cMeshAnimNode::init()
{
    tModelRecord* model = Instance->m_Model;
    Unknown6CC = 1;
    for (int i = 0; i < model->m_iNumMeshes; i++) {
        Angle[i] = frand(2.0f, 10.0f) * (1.0f / 60.0f);
        Axis[i] = t4Vector(frand(-1.0f, 1.0f), frand(-1.0f, 1.0f), frand(-1.0f, 1.0f), 0.0f);
        Axis[i] = !Axis[i];
    }
    for (int j = 0; j < model->m_iNumMeshes; j++) {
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
// 66%: SSX Tricky's source, not yet checked against this game's assembly.
// Counts the life down (expiring at zero), then spins each mesh about its axis and lets it fall.
void cMeshAnimNode::update()
{
    if (StateLife <= 0 || --StateLife <= 0) {
        if (Type != 1) {
            expire(true);
        }
        Unknown6CC = 0;
        return;
    }
    if (Unknown6CC) {
        tModelRecord* model = Instance->m_Model;
        for (int i = 0; i < model->m_iNumMeshes; i++) {
            Qrot[i].rotate(Axis[i], Angle[i]);
            Qrot[i].normalize();
        }
        for (int i = 0; i < model->m_iNumMeshes; i++) {
            Pos[i] += Vel[i];
            Vel[i] += t4Vector(0.0f, 0.0f, Drag * (-980.0f * (1.0f / 60.0f)), 0.0f);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0012DEA0);

INCLUDE_ASM("object/railmannode", loseFocus__13cMeshAnimNode);
#ifdef SKIP_ASM
// 0%: SSX Tricky's source, not yet checked against this game's assembly.
void cMeshAnimNode::loseFocus()
{
    if (Type == 1) {
        Instance->m_iFlags &= 0xFFFF0100;
        Instance->m_iFlags |= Instance->m_iFlags >> 16;
        Instance->m_iFlags |= 2;
        delete this;
    } else {
        func_001223F0();
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00186DC8__13cMeshAnimNode);
#ifdef SKIP_ASM
// 26%: , see doc/problematic_functions.md
// Draws each mesh at its own place and rotation, lit by the course's lights unless the model has its own.
void cMeshAnimNode::func_00186DC8()
{
    if (!Unknown6CC) {
        return;
    }
    cPS2GraphicsMan* graphics = D_002852F8.Unknown724;
    if (!Unknown6D0) {
        if (graphics->func_001E1B10(t4Vector(Instance->m_fvMin, 1.0f), t4Vector(Instance->m_fvMax, 1.0f)) == 1) {
            return;
        }
    }
    Unknown6D0 = 1;
    tModelRecord* model = Instance->m_Model;
    t4Matrix matrices[24];
    for (int i = 0; i < model->m_iNumMeshes; i++) {
        Qrot[i].matrix(matrices[i], Pos[i]);
    }
    if (model->Unknown10 & 2) {
        graphics->RenderModel(model, Instance->m_MaterialBlock, t4Matrix::Identity, &Instance->Unknown40, matrices, 0);
    } else {
        tLightMats lights;
        t4Vector colours[3];
        t4Vector directions[3];
        t4Vector ambient;
        if (Unknown6C0) {
            t4Vector position = getMatrixPosition(*Unknown6C0);
            func_0021D410(&D_00299CC8, &position, reinterpret_cast<tBoarderRenderVector*>(&ambient), reinterpret_cast<tBoarderRenderVector*>(colours), reinterpret_cast<tBoarderRenderVector*>(directions));
        } else {
            t4Vector position = getMatrixPosition(Instance->m_fmTransform);
            func_0021D410(&D_00299CC8, &position, reinterpret_cast<tBoarderRenderVector*>(&ambient), reinterpret_cast<tBoarderRenderVector*>(colours), reinterpret_cast<tBoarderRenderVector*>(directions));
        }
        func_001BD888(&lights, &ambient, &directions[0], &colours[0], &directions[1], &colours[1], &directions[2], &colours[2]);
        func_001CE310(&lights, &Instance->m_fmTransform);
        graphics->RenderModel(model, Instance->m_MaterialBlock, t4Matrix::Identity, &lights.Matrix0, matrices, 0);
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
void cEmitterNode::func_00186DC8()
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
void cParticleNode::func_00186DC8()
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

INCLUDE_ASM("object/railmannode", _GLOBAL_$I$_$_11cRollerNode);

INCLUDE_ASM("object/railmannode", _$_13cMeshAnimNode);
#ifdef SKIP_ASM
// 0%: SSX Tricky's source, not yet checked against this game's assembly.
cMeshAnimNode::~cMeshAnimNode()
{
    if (Unknown6C0) {
        delete[] Unknown6C0;
    }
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
// 96%: only offsets: cUVScrollTexFlipNodeState is 0x18 bytes in this game.
cUVScrollTexFlipNode::~cUVScrollTexFlipNode()
{
}
#endif

INCLUDE_ASM("object/railmannode", _$_12cTexFlipNode);
#ifdef SKIP_ASM
// 95%: only the flip's offset (0x4C here): cTexFlipNodeState is 0x20 bytes in this game.
cTexFlipNode::~cTexFlipNode()
{
}
#endif

INCLUDE_ASM("object/railmannode", _$_8cTexFlip);

INCLUDE_ASM("object/railmannode", _$_13cUVScrollNode);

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


INCLUDE_ASM("object/railmannode", func_0012F0C8);

INCLUDE_ASM("object/railmannode", func_0012F0D0__10cRigidBodyRC8t4Vector);

INCLUDE_ASM("object/railmannode", func_0012F0D8);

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
// 75%: SSX Tricky's source, not yet checked against this game's assembly.
t4Vector func_0012F1C8(const t4Vector& a, float scale)
{
    return a * scale;
}
#endif

INCLUDE_ASM("object/railmannode", func_0012F1F8__FR8t4VectorRC8t4Vector);

INCLUDE_ASM("object/railmannode", func_0012F210);

INCLUDE_ASM("object/railmannode", func_0012F278__FR8t4VectorRC8t4Vector);
#ifdef SKIP_ASM
// vector.h's operator+= as a function of its own.
t4Vector& func_0012F278(t4Vector& a, const t4Vector& b)
{
    a += b;
    return a;
}
#endif
