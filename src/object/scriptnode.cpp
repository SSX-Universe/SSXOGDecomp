// Descriptive file name (the real one isn't known).
#include "common.h"
#include "object/scriptnode.h"
#include "object/railmannode.h"
#include "object/animobject.h"
#include "bx/bxutil.h"
#include "sound/bxaudio.h"
#include "bx/appman.h"
#include "ai/ai.h"
#include "realmem.h"
#include "bxassert.h"
#include "main/game.h"
#include "string.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

// The STL's: throw() gives retail's null test.
inline void* operator new(unsigned int, void* place) throw() { return place; }

INCLUDE_ASM("object/scriptnode", __11cScriptNodeiiPvP12tScriptRiderPC11tScriptPoseT5);
#ifdef SKIP_ASM
cScriptNode::cScriptNode(const int bucket, const int script, void* unknown, tScriptRider* rider,
                         const tScriptPose* start, const tScriptPose* end)
    : cBxSortObjNode(bucket, 0x17)
{
    Instance = static_cast<tInstanceRecord*>(unknown);
    Rider = rider;
    Flag0D0 = 0;
    Flag0D4 = 0;
    Unknown44 = script;
    if (start) {
        MEM_copy(&Start, start, sizeof(tScriptPose));
        Flag0D0 = 1;
    } else {
        MEM_fill(&Start, 0, sizeof(tScriptPose));
    }
    if (end) {
        MEM_copy(&End, end, sizeof(tScriptPose));
        Flag0D4 = 1;
    } else {
        MEM_fill(&End, 0, sizeof(tScriptPose));
    }
    Script = getWScriptScript(&gCourseData, script);
    CommandOffset = 0;
    Delay = 0.0f;
    CommandIndex = 0;
    runCommands();
}
#endif

INCLUDE_ASM("object/scriptnode", _$_11cScriptNode);
#ifdef SKIP_ASM
cScriptNode::~cScriptNode()
{
}
#endif

INCLUDE_ASM("object/scriptnode", update__11cScriptNode);
#ifdef SKIP_ASM
void cScriptNode::update()
{
    if (!D_002852F8.getGame()->isPaused()) {
        runCommands();
    }
}
#endif

INCLUDE_ASM("object/scriptnode", onInstanceCollide__FP15tInstanceRecordP12tScriptRiderPC11tScriptPoseT2);
#ifdef SKIP_ASM
// Starts the collision script of an instance, or tells the node that drives it about the collision.
void onInstanceCollide(tInstanceRecord* inst, tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
{
    if (inst->m_pActiveNode == 0 || inst->m_pActiveNode->isIdle()) {
        int script = getWScriptHeaderId(&gCourseData, inst, kInstanceScript_OnCollide);
        if (script != -1) {
            new ("Script", 0x40000000) cScriptNode(kBucket_Objects, script, inst, rider, start, end);
        }
    } else {
        inst->m_pActiveNode->onCollide(start, end, rider);
    }
}
#endif

INCLUDE_ASM("object/scriptnode", runCommands__11cScriptNode);
#ifdef SKIP_ASM
// Counts the delay down, then runs the script's commands until one has to wait or the script ends; then deletes the node.
void cScriptNode::runCommands()
{
    if (Delay > 0.0f) {
        Delay = Delay - 1.0f / 60.0f;
        if (Delay >= 0.0f) {
            return;
        }
        Delay = 0.0f;
    }
    if (Script == 0 || !(CommandIndex < Script->NumCommands)) {
        delete this;
        return;
    }
    while (CommandIndex < Script->NumCommands) {
        int result = runCommand();
        if (result == 0) {
            CommandOffset += reinterpret_cast<tScriptCommand*>(Script->Commands + CommandOffset)->Size;
            CommandIndex++;
            bool more = CommandIndex < Script->NumCommands;
            ASSERT(this);
            if (more) {
                return;
            }
            break;
        }
        if (result == -1) {
            delete this;
            return;
        }
        CommandOffset += reinterpret_cast<tScriptCommand*>(Script->Commands + CommandOffset)->Size;
        CommandIndex++;
    }
    delete this;
}
#endif


INCLUDE_ASM("object/scriptnode", runCommand__11cScriptNode);
#ifdef SKIP_ASM
// Runs the current command. Returns 1 to go on with the next one, 0 to wait and -1 to end the script.
// The command numbers are this game's: Tricky's 1 (the camera) and 21 onwards are missing and the rest are one lower
// from Tricky's 2 on.
int cScriptNode::runCommand()
{
    tScriptArgCommand* command = reinterpret_cast<tScriptArgCommand*>(Script->Commands + CommandOffset);
    switch (command->Type) {
    case 0:
        ASSERT(Instance != 0);
        makeNode(command);
        break;
    case 1:
        ASSERT(Instance != 0);
        makeEffect(command);
        break;
    case 2:
        if (Instance) {
            cControllerNode* node = Instance->m_pActiveNode;
            if (node) {
                node->signal(command->Args[0].Integer, command->Args[1].Real);
            }
        }
        break;
    case 8: {
        cControllerNode* node = Instance->m_pActiveNode;
        if (node) {
            node->signal(command->Args[0].Integer, command->Args[1].Real);
            ASSERT(this);
        }
        break;
    }
    case 9: {
        // The node is read before the instance is tested, here and in the next command.
        cControllerNode* node = Instance->m_pActiveNode;
        if (Instance && node) {
            if (command->Args[0].Integer == 0) {
                node->expire(false);
            } else if (command->Args[0].Integer == 1) {
                node->expire(true);
            }
        }
        return 1;
    }
    case 10: {
        cControllerNode* node = Instance->m_pActiveNode;
        if (Instance && node && command->Args[0].Integer == 0) {
            node->loseFocus();
        }
        break;
    }
    case 3:
        Delay = command->Args[0].Real;
        return 0;
    case 4:
        switch (command->Args[0].Integer) {
        case 0:
            if (Rider) {
                if (command->Args[1].Integer == 0) {
                    if (Rider->Speed > command->Args[2].Real) {
                        return -1;
                    }
                } else if (command->Args[1].Integer == 1) {
                    if (Rider->Speed < command->Args[2].Real * 27.777777f) {
                        return -1;
                    }
                }
            }
            break;
        case 1:
            if (command->Args[1].Integer == 0) {
                if (AIfrand(0.0f, 1.0f) > command->Args[2].Real) {
                    return -1;
                }
            } else if (command->Args[1].Integer == 1) {
                if (AIfrand(0.0f, 1.0f) < command->Args[2].Real) {
                    return -1;
                }
            }
            break;
        }
        break;
    case 5:
        reinterpret_cast<cBoarder*>(Rider)->flagEventAddPoints(command->Args[0].Integer);
        break;
    case 6: {
        tInstanceId id;
        id.Section = command->Args[0].Integer;
        id.Index = command->Args[1].Integer;
        tInstanceRecord* other = findCourseInstance(&gCourseData, id);
        if (other) {
            const tScriptPose* start = Flag0D0 ? &Start : 0;
            const tScriptPose* end = Flag0D4 ? &End : 0;
            new ("Script", 0x40000000) cScriptNode(kBucket_Objects, command->Args[2].Integer, other, Rider, start, end);
        }
        break;
    }
    case 7:
        gpBXAudio->WorldSound(Instance, command->Args[0].Integer);
        break;
    case 11:
        if (Instance->m_pActiveNode) {
            gpBXAudio->func_001FEAF8(Instance, command->Args[0].Integer);
        }
        break;
    case 12:
        Rider->Unknown284 = 1;
        reinterpret_cast<cBoarder*>(Rider)->resetToPath(101.460693f);
        break;
    case 13:
        reinterpret_cast<cBoarder*>(Rider)->flagEventTrickMultiplier(command->Args[0].Real);
        break;
    case 14:
        reinterpret_cast<cBoarder*>(Rider)->addShowoffBoost(command->Args[0].Real);
        break;
    case 15:
        reinterpret_cast<cBoarder*>(Rider)->flagEventTimeBonus(command->Args[0].Real);
        break;
    case 16:
        ASSERT(Rider != 0);
        reinterpret_cast<cBoarder*>(Rider)->extendSpeedBoost(command->Args[0].Real);
        gpBXAudio->func_001F1C00(reinterpret_cast<cBoarder*>(Rider));
        break;
    case 17:
        ASSERT(Rider != 0);
        reinterpret_cast<cBoarder*>(Rider)->extendTrickBoost(command->Args[0].Real);
        gpBXAudio->func_001F1E28(reinterpret_cast<cBoarder*>(Rider));
        break;
    }
    return 1;
}
#endif

INCLUDE_ASM("object/scriptnode", makeNode__11cScriptNodeP17tScriptArgCommand);
#ifdef SKIP_ASM
// Makes the node a command asks for on the script's instance, in place of the one that drives it now.
// This game has no movie and no tube-end boost node, and replaces a mesh animation like any other node.
void cScriptNode::makeNode(tScriptArgCommand* command)
{
    ASSERT(Instance != 0);
    cControllerNode* node = Instance->m_pActiveNode;
    if (node) {
        if (node->ObjNodeType == 5) {
            return;
        }
        if (node->isIdle()) {
            if (Instance->m_pActiveNode->func_00186CB0(command->Args[0].Integer)) {
                Instance->m_pActiveNode->wakeUp();
                return;
            }
        } else if (Instance->m_pActiveNode->func_00186CB0(command->Args[0].Integer)) {
            return;
        }
        delete Instance->m_pActiveNode;
    }
    const tCollideInfo* start = Flag0D0 ? reinterpret_cast<const tCollideInfo*>(&Start) : 0;
    const tCollideInfo* collide = reinterpret_cast<const tCollideInfo*>(&Start);
    switch (command->Args[0].Integer) {
    case 0:
        new ("Roller", 0x40000000)
            cRollerNode(kBucket_Objects, Instance, reinterpret_cast<cBoarder*>(Rider), collide, &End,
                        reinterpret_cast<tMakeRollerData*>(command));
        break;
    case 2:
        new ("Debounce", 0x40000000) cDebounceNode(kBucket_Objects, Instance, reinterpret_cast<tMakeDebounceData*>(command));
        break;
    case 0x100:
        new ("AnimObject", 0x40000000)
            cAnimObjectNode(kBucket_Objects, 0x100, Instance, reinterpret_cast<tAnimObjectData*>(command),
                            reinterpret_cast<int>(start), 1);
        break;
    case 0x101:
        new ("AnimDelta", 0x40000000)
            cAnimDeltaNode(kBucket_Objects, Instance, reinterpret_cast<tAnimObjectData*>(command), reinterpret_cast<int>(start));
        break;
    case 0x102:
        new ("AnimCombo", 0x40000000)
            cAnimComboNode(kBucket_Objects, Instance, reinterpret_cast<tAnimObjectData*>(command), reinterpret_cast<int>(start));
        break;
    case 5:
        makeDead(Instance, reinterpret_cast<tMakeDeadData*>(command));
        break;
    case 6:
        new ("Counter", 0x40000000) cCounterNode(kBucket_Objects, Instance, reinterpret_cast<tMakeCounterData*>(command));
        break;
    case 7:
        new ("Boost", 0x40000000) cBoostNode(kBucket_Objects, 7, Instance, reinterpret_cast<tMakeBoostData*>(command));
        break;
    case 8:
        new ("Timer", 0x40000000) cTimerNode(kBucket_Objects, Instance, reinterpret_cast<tMakeTimerData*>(command));
        break;
    case 9:
        new ("Rail", 0x40000000) cRailNode(kBucket_Objects, Instance, reinterpret_cast<tMakeRailData*>(command));
        break;
    case 10:
        new ("UVScroll", 0x40000000) cUVScrollNode(kBucket_Objects, 10, Instance, reinterpret_cast<tMakeUVScrollData*>(command));
        break;
    case 11:
        new ("TexFlip", 0x40000000) cTexFlipNode(kBucket_Objects, Instance, reinterpret_cast<tMakeTexFlipData*>(command));
        break;
    case 19:
        new ("UVScrollTexFlip", 0x40000000)
            cUVScrollTexFlipNode(kBucket_Objects, Instance, reinterpret_cast<tMakeUVScrollTexFlipData*>(command));
        break;
    case 12:
        new ("Fence", 0x40000000) cFenceNode(kBucket_Objects, Instance, reinterpret_cast<tMakeFenceData*>(command), collide);
        break;
    case 13:
        new ("Flag", 0x40000000) cFlagNode(kBucket_Objects, Instance, reinterpret_cast<tMakeFlagData*>(command));
        break;
    case 14:
        new ("Cracked", 0x40000000) cCrackedNode(kBucket_Objects, Instance, reinterpret_cast<tMakeCrackedData*>(command),
                                                reinterpret_cast<const tCollideInfo*>(&Start));
        break;
    case 15:
        new ("LapBoost", 0x40000000) cLapBoostNode(kBucket_Objects, Instance, reinterpret_cast<tMakeLapBoostData*>(command));
        break;
    case 16:
        new ("RandomBoost", 0x40000000)
            cRandomBoostNode(kBucket_Objects, Instance, reinterpret_cast<tMakeRandomBoostData*>(command));
        break;
    case 17:
        new ("CrowdBox", 0x40000000) cCrowdBoxNode(kBucket_Objects, Instance, reinterpret_cast<tMakeCrowdBoxData*>(command));
        break;
    case 18:
        new ("ZBoost", 0x40000000) cZBoostNode(kBucket_Objects, Instance, reinterpret_cast<tMakeZBoostData*>(command));
        break;
    case 0x103:
        new ("AnimTexFlip", 0x40000000)
            cAnimTexFlipNode(kBucket_Objects, Instance, reinterpret_cast<tAnimObjectData*>(command), reinterpret_cast<int>(start));
        break;
    case 20:
        new (new ("cMeshAnim", 0x60000000) char[sizeof(cMeshAnimNode)])
            cMeshAnimNode(kBucket_Objects, Instance, reinterpret_cast<tMakeMeshAnimData*>(command), start);
        break;
    case 21:
        if (Rider) {
            new ("TrickTrigger", 0x40000000)
                cTrickTriggerNode(kBucket_Objects, Instance, reinterpret_cast<tMakeTrickTriggerData*>(command),
                                  reinterpret_cast<cBoarder*>(Rider));
        }
        break;
    case 22:
        new ("Particle", 0x40000000) cParticleNode(kBucket_Objects, Instance, reinterpret_cast<tMakeParticleData*>(command));
        break;
    }
}
#endif

INCLUDE_ASM("object/scriptnode", makeEffect__11cScriptNodeP17tScriptArgCommand);
#ifdef SKIP_ASM
// Makes the emitter or the spline path a command asks for, or hands the command to the instance's crowd box node.
// Tricky has a collide emitter for kind 2 and tests the spline path's number.
void cScriptNode::makeEffect(tScriptArgCommand* command)
{
    if (Instance && Instance->m_pActiveNode && Instance->m_pActiveNode->ObjNodeType == 5) {
        return;
    }
    switch (command->Args[0].Integer) {
    case 0:
        new (new ("Emitter", 0x60000000) char[sizeof(cEmitterNode)])
            cEmitterNode(kBucket_Emitters, Instance, reinterpret_cast<tMakeParticleData*>(command));
        break;
    case 1:
        new ("SplinePath", 0x40000000) cSplinePathNode(kBucket_Objects, Instance, reinterpret_cast<tSplinePathData*>(command));
        break;
    case 2: {
        ASSERT(Instance != 0);
        cControllerNode* node = Instance->m_pActiveNode;
        if (node) {
            ASSERT(isNodeType(node, 0x11));
            node->addScriptData(reinterpret_cast<tMakeNodeData*>(command));
        }
        break;
    }
    }
}
#endif

INCLUDE_ASM("object/scriptnode", __11cScriptNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cScriptNode::cScriptNode(const int bucket, cBxReplayFrame* data) : cBxSortObjNode(bucket, data)
{
    read(data);
    Script = getWScriptScript(&gCourseData, Unknown44);
    int rider;
    data->read(reinterpret_cast<char*>(&rider), sizeof(rider));
    if (rider == -1) {
        Rider = 0;
    } else {
        Rider = reinterpret_cast<tScriptRider*>(
            D_002852F8.getGame()->AI->Boarders[rider]);
    }
    Instance = reinterpret_cast<tInstanceRecord*>(readReplayInstance(data, data));
}
#endif

INCLUDE_ASM("object/scriptnode", writeToReplayFrame__11cScriptNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Writes the state block, with the pose's pointer made relative to its table, then the rider's index and
// whatever writeReplayInstance saves for the instance. The script is found again by its number (Unknown44).
void cScriptNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxSortObjNode::writeToReplayFrame(data);
    write(data);
    int rider;
    if (Rider) {
        rider = Rider->Index;
    } else {
        rider = -1;
    }
    data->write(reinterpret_cast<const char*>(&rider), sizeof(rider));
    writeReplayInstance(data, reinterpret_cast<cAIUnknownRefItem*>(Instance), data);
}
#endif

INCLUDE_ASM("object/scriptnode", _GLOBAL_$I$__11cScriptNodeiiPvP12tScriptRiderPC11tScriptPoseT5);

INCLUDE_ASM("object/scriptnode", startScript__FiPv);
#ifdef SKIP_ASM
void startScript(int script, void* unknown)
{
    new ("Script", 0x40000000) cScriptNode(3, script, unknown, 0, 0, 0);
}
#endif

INCLUDE_ASM("object/scriptnode", getRider__11cScriptNode);
#ifdef SKIP_ASM
tScriptRider* cScriptNode::getRider()
{
    return Rider;
}
#endif
