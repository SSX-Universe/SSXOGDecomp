#include "object/scriptnode.h"
#include "common.h"
#include "object/counternode.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "math/eamath.h"
#include "realmem.h"
#include "ui/overlaycolours.h"

// The world's object tables (Tricky's placeholder class name; its object is at 0x00299CC8 here).
class cCourseData;
class cWorldIntersectType;
struct tIntersectInfo;
extern cCourseData gCourseData;
// The number of an instance's script of a kind, below zero for none.
int getWScriptHeaderId(cCourseData* table, tInstanceRecord* inst, int kind);
float instanceIntersect(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info, tInstanceRecord* inst);
// Starts a script on an instance (object/scriptnode).
void startScript(int script, void* unknown);

// Read an instance's reference from the replay and write it (the replay code's).
struct tInstanceRecord;
tInstanceRecord* readReplayInstance(cBxReplayFrame* unused, cBxObjNode* node, cBxReplayFrame* data);
void writeReplayInstance(cBxReplayFrame* unused, cBxObjNode* node, tInstanceRecord* item, cBxReplayFrame* data);
#endif

INCLUDE_ASM("object/counternode", __15cControllerNodeiiP15tInstanceRecord);
#ifdef SKIP_ASM
// Takes over the instance, which must have no node yet.
cControllerNode::cControllerNode(const int bucket, const int type, tInstanceRecord* inst)
    : cBxSortObjNode(bucket, type)
{
    ASSERT(inst);
    ASSERT(inst->m_pActiveNode == 0);
    Instance = inst;
    setActiveNode(inst);
}
#endif

INCLUDE_ASM("object/counternode", __15cControllerNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// The node as a replay frame has it.
cControllerNode::cControllerNode(const int bucket, cBxReplayFrame* data) : cBxSortObjNode(bucket, data)
{
    Instance = reinterpret_cast<tInstanceRecord*>(readReplayInstance(data, this, data));
}
#endif

INCLUDE_ASM("object/counternode", _$_15cControllerNode);
#ifdef SKIP_ASM
// Lets go of the instance.
cControllerNode::~cControllerNode()
{
    clearActiveNode(Instance);
}
#endif

INCLUDE_ASM("object/counternode", loseFocus__15cControllerNode);
#ifdef SKIP_ASM
// For kScript_LoseFocus (the script of an instance that no rider is near any more): the instance is as it started
// again, and the node goes.
void cControllerNode::loseFocus()
{
    ASSERT(Instance);
    Instance->m_iFlags &= INST_START_FLAGS;
    Instance->m_iFlags |= Instance->m_iFlags >> INST_START_SHIFT;
    Instance->m_iFlags |= INST_DRAWN_BY_COURSE;
    delete this;
}
#endif

INCLUDE_ASM("object/counternode", expire__15cControllerNodeb);
#ifdef SKIP_ASM
// Unless the expire script takes over, restores the instance flags from their upper half, has the course draw the
// instance again and deletes the node.
void cControllerNode::expire(const bool runscript)
{
    ASSERT(Instance);
    if (runscript && runExpireScript()) {
        return;
    }
    Instance->m_iFlags &= (INST_START_FLAGS | INST_GROUP_ACTIVE);
    Instance->m_iFlags |= Instance->m_iFlags >> INST_START_SHIFT;
    Instance->m_iFlags |= INST_DRAWN_BY_COURSE;
    delete this;
}
#endif

INCLUDE_ASM("object/counternode", runExpireScript__15cControllerNode);
#ifdef SKIP_ASM
// Runs the instance's script for the end of its node; whether it has one.
bool cControllerNode::runExpireScript()
{
    int script = getWScriptHeaderId(&gCourseData, Instance, kInstanceScript_OnExpire);
    if (script >= 0) {
        startScript(script, Instance);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("object/counternode", signal__15cControllerNodeif);
#ifdef SKIP_ASM
// A script's signal: the instance's emitters and spline path stop or go on.
void cControllerNode::signal(int signal, float arg)
{
    ASSERT(Instance);
    if (signal == kNodeSignal_Start) {
        Instance->m_iFlags &= ~INST_STOPPED;
    } else if (signal == kNodeSignal_Stop) {
        Instance->m_iFlags |= INST_STOPPED;
    }
}
#endif

INCLUDE_ASM("object/counternode", setActiveNode__15cControllerNodeP15tInstanceRecord);
#ifdef SKIP_ASM
// Attaches the instance to this node unless another node already drives it.
void cControllerNode::setActiveNode(tInstanceRecord* inst)
{
    if (inst != 0 && inst->m_pActiveNode == 0) {
        inst->m_pActiveNode = this;
    }
}
#endif

INCLUDE_ASM("object/counternode", clearActiveNode__15cControllerNodeP15tInstanceRecord);
#ifdef SKIP_ASM
// Detaches the instance from this node if this is the node driving it.
void cControllerNode::clearActiveNode(tInstanceRecord* inst)
{
    if (inst != 0 && inst->m_pActiveNode == this) {
        inst->m_pActiveNode = 0;
    }
}
#endif

INCLUDE_ASM("object/counternode", intersectInstance__15cControllerNodePvT1);
#ifdef SKIP_ASM
// Tests something that moves against the instance.
float cControllerNode::intersectInstance(void* input, void* output)
{
    return instanceIntersect(&gCourseData, static_cast<cWorldIntersectType*>(input),
                             static_cast<tIntersectInfo*>(output),
                         Instance);
}
#endif

INCLUDE_ASM("object/counternode", makeThisDead__15cControllerNode);
#ifdef SKIP_ASM
// Replaces this node with a dead node for its instance.
void cControllerNode::makeThisDead()
{
    tInstanceRecord* inst = Instance;
    delete this;
    new ("DeadNode", 0x40000000) cDeadNode(inst, 0);
}
#endif

INCLUDE_ASM("object/counternode", makeDead__FP15tInstanceRecordPC13tMakeDeadData);
#ifdef SKIP_ASM
// A script takes an instance out of use, in one of the ways of tMakeDeadType.
void makeDead(tInstanceRecord* inst, const tMakeDeadData* data)
{
    ASSERT(inst);
    ASSERT(data);
    switch (data->Type) {
    case kMakeDead_Remove:
        if (inst->m_pActiveNode != 0) {
            if (inst->m_pActiveNode->ObjNodeType == ATYPE_DEAD) {
                break;
            }
            delete inst->m_pActiveNode;
        }
        inst->m_iFlags &= (INST_START_FLAGS | INST_GROUP_ACTIVE);
        inst->m_iFlags = inst->m_iFlags | (inst->m_iFlags >> INST_START_SHIFT) | INST_DRAWN_BY_COURSE;
        break;
    case kMakeDead_Expire:
        if (inst->m_pActiveNode != 0) {
            inst->m_pActiveNode->expire(true);
        }
        break;
    case kMakeDead_Dead:
        if (inst->m_pActiveNode != 0) {
            if (inst->m_pActiveNode->ObjNodeType == ATYPE_DEAD) {
                break;
            }
            delete inst->m_pActiveNode;
        }
        new ("DeadNode", 0x40000000) cDeadNode(inst, 0);
        break;
    case kMakeDead_DeadAndStopped:
        if (inst->m_pActiveNode != 0) {
            if (inst->m_pActiveNode->ObjNodeType == ATYPE_DEAD) {
                break;
            }
            delete inst->m_pActiveNode;
        }
        new ("DeadNode", 0x40000000) cDeadNode(inst, 1);
        break;
    }
}
#endif

INCLUDE_ASM("object/counternode", writeToReplayFrame__15cControllerNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Saves the state.
void cControllerNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxSortObjNode::writeToReplayFrame(data);
    writeReplayInstance(data, this, Instance, data);
}
#endif

INCLUDE_ASM("object/counternode", __9cDeadNodeP15tInstanceRecordi);
#ifdef SKIP_ASM
// Takes the instance out of use: it can't be hit and the course doesn't draw it.
cDeadNode::cDeadNode(tInstanceRecord* inst, int flag) : cControllerNode(kBucket_Dead, ATYPE_DEAD, inst)
{
    ASSERT(inst);
    ASSERT(Instance->m_pActiveNode == this);
    Instance->m_iFlags &= ~INST_COLLISION;
    Instance->m_iFlags &= ~INST_DRAWN_BY_COURSE;
    Instance->m_iFlags |= INST_DRAWN_BY_NODE;
    if (flag) {
        Instance->m_iFlags |= INST_STOPPED;
    }
}
#endif

INCLUDE_ASM("object/counternode", _$_9cDeadNode);
#ifdef SKIP_ASM
// The instance stays out of use when the node goes.
cDeadNode::~cDeadNode()
{
    ASSERT(Instance);
    Instance->m_iFlags &= ~INST_COLLISION;
    Instance->m_iFlags &= ~INST_DRAWN_BY_COURSE;
    Instance->m_iFlags |= INST_DRAWN_BY_NODE;
}
#endif

INCLUDE_ASM("object/counternode", __12cCounterNodeiP15tInstanceRecordP16tMakeCounterData);
#ifdef SKIP_ASM
// The timeout comes in seconds. Retail converts it through $f4 (EA::Math::floatToInt), as at every other
// float-to-int conversion of a time by 60 in the object nodes.
cCounterNode::cCounterNode(const int bucket, tInstanceRecord* inst, tMakeCounterData* data)
    : cControllerNode(bucket, ATYPE_COUNTER, inst)
{
    Count = static_cast<short>(data->StartCount);
    Timeout = EA::Math::floatToInt(data->Timeout * 60.0f);
    Counted = 0;
}
#endif

INCLUDE_ASM("object/counternode", __12cCounterNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// The node as a replay frame has it.
cCounterNode::cCounterNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cCounterNodeState*>(this)), sizeof(cCounterNodeState));
    ASSERT(cCounterNodeState::StateSize == sizeof(cCounterNodeState));
}
#endif

INCLUDE_ASM("object/counternode", update__12cCounterNode);
#ifdef SKIP_ASM
// Runs the instance's trigger script and goes when the count is down to 0; expires when the time is up before that.
void cCounterNode::update()
{
    if (Count <= 0) {
        int script = getWScriptHeaderId(&gCourseData, Instance, kInstanceScript_OnTrigger);
        if (script >= 0) {
            startScript(script, Instance);
        }
        expire(false);
    } else if (Timeout > 0 && --Timeout == 0) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/counternode", loseFocus__12cCounterNode);
#ifdef SKIP_ASM
// A counter is dropped when no rider is near, and the instance is as it started; one with a time below 0 stays.
void cCounterNode::loseFocus()
{
    if (Timeout >= 0) {
        Instance->m_iFlags &= INST_START_FLAGS;
        Instance->m_iFlags |= Instance->m_iFlags >> INST_START_SHIFT;
        Instance->m_iFlags |= INST_DRAWN_BY_COURSE;
        delete this;
    }
}
#endif

INCLUDE_ASM("object/counternode", expire__12cCounterNodeb);
#ifdef SKIP_ASM
// The end of the node: runs the instance's script, or else puts the instance back as it started.
void cCounterNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    Instance->m_iFlags &= (INST_START_FLAGS | INST_GROUP_ACTIVE);
    Instance->m_iFlags |= Instance->m_iFlags >> INST_START_SHIFT;
    Instance->m_iFlags |= INST_DRAWN_BY_COURSE;
    delete this;
}
#endif

INCLUDE_ASM("object/counternode", signal__12cCounterNodeif);
#ifdef SKIP_ASM
// Signals 1 and 2 count the node down once per argument 1-4 (a bit each); 2 also needs the bit before it
// (except for argument 1), and 3 always counts. Any other signal goes to the controller node.
void cCounterNode::signal(int signal, float arg)
{
    int bit = 0;
    bool decrement = false;
    if (arg == 1.0f) {
        bit = 0x1;
    } else if (arg == 2.0f) {
        bit = 0x2;
    } else if (arg == 3.0f) {
        bit = 0x4;
    } else if (arg == 4.0f) {
        bit = 0x8;
    }
    if (signal == kCounterSignal_CountOnce) {
        if (!(Counted & bit)) {
            Counted |= bit;
            decrement = true;
        }
    } else if (signal == kCounterSignal_CountInOrder) {
        if (!(Counted & bit)) {
            if (arg == 1.0f) {
                Counted |= 1;
                decrement = true;
            } else if (Counted & (bit >> 1)) {
                Counted |= bit;
                decrement = true;
            }
        }
    } else if (signal == kCounterSignal_Count) {
        decrement = true;
    } else {
        cControllerNode::signal(signal, arg);
    }
    if (decrement && Count > 0) {
        Count--;
    }
}
#endif

INCLUDE_ASM("object/counternode", writeToReplayFrame__12cCounterNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Saves the state.
void cCounterNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cCounterNodeState* state = this;
    state->StateSize = 0x10;
    state->StateMarker = kStateMarker_CounterNode;
    data->write(reinterpret_cast<const char*>(state), sizeof(cCounterNodeState));
}
#endif

// The static initialiser: builds the three colours of ui/overlaycolours.h.
INCLUDE_ASM("object/counternode", _GLOBAL_$I$__15cControllerNodeiiP15tInstanceRecord);
#ifdef SKIP_ASM
// 100%: the same code. Emitted for the statics of ui/overlaycolours.h; splat leaves the address of the third
// (0x002C6150) as raw numbers in retail's listing, which the checker can't pair with OverlayYellow.
#endif

// The rest are the inline functions of counternode.h, emitted with the vtables, last declared first.
INCLUDE_ASM("object/counternode", _$_12cCounterNode);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif

INCLUDE_ASM("object/counternode", signal__9cDeadNodeif);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif

INCLUDE_ASM("object/counternode", loseFocus__9cDeadNode);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif

INCLUDE_ASM("object/counternode", expire__9cDeadNodeb);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif

INCLUDE_ASM("object/counternode", getTransform__15cControllerNodeP8t4Matrix);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif

INCLUDE_ASM("object/counternode", getBounds__15cControllerNode);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif

INCLUDE_ASM("object/counternode", addScriptData__15cControllerNodeP13tMakeNodeData);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif

INCLUDE_ASM("object/counternode", setPosition__15cControllerNodeRC8t4VectorRC8t3Vector);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif

INCLUDE_ASM("object/counternode", makeBounds__15cControllerNode);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif

INCLUDE_ASM("object/counternode", func_00122C38__15cControllerNode);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif

INCLUDE_ASM("object/counternode", bump__15cControllerNodePC12tCollideInfoT1);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif

INCLUDE_ASM("object/counternode", onCollide__15cControllerNodePC11tScriptPoseT1P12tScriptRider);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif

INCLUDE_ASM("object/counternode", func_00122C70__15cControllerNode);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif

INCLUDE_ASM("object/counternode", getInstance__15cControllerNode);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif

INCLUDE_ASM("object/counternode", hasBounds__15cControllerNode);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif

INCLUDE_ASM("object/counternode", canWakeUp__15cControllerNode);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif

INCLUDE_ASM("object/counternode", wakeUp__15cControllerNode);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif

INCLUDE_ASM("object/counternode", goIdle__15cControllerNode);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif

INCLUDE_ASM("object/counternode", isIdle__15cControllerNode);
#ifdef SKIP_ASM
// Inline in counternode.h.
#endif
