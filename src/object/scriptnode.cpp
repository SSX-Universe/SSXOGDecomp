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
// Starts a script, for an instance (or 0) and the rider and the hit that set it off (or 0).
cScriptNode::cScriptNode(const int bucket, const int script, void* unknown, tScriptRider* rider,
                         const tScriptPose* start, const tScriptPose* end)
    : cBxSortObjNode(bucket, ATYPE_SCRIPT)
{
    Instance = static_cast<tInstanceRecord*>(unknown);
    Rider = rider;
    HasStart = 0;
    HasEnd = 0;
    ScriptId = script;
    if (start) {
        MEM_copy(&Start, start, sizeof(tScriptPose));
        HasStart = 1;
    } else {
        MEM_fill(&Start, 0, sizeof(tScriptPose));
    }
    if (end) {
        MEM_copy(&End, end, sizeof(tScriptPose));
        HasEnd = 1;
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
// Empty; the base classes have theirs.
cScriptNode::~cScriptNode()
{
}
#endif

INCLUDE_ASM("object/scriptnode", update__11cScriptNode);
#ifdef SKIP_ASM
// Goes on with the script, unless the game is paused.
void cScriptNode::update()
{
    if (!gApplication.getGame()->isPaused()) {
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
// Counts the delay down, then runs the script's commands until one has to wait or the script ends; then deletes the
// node.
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
        if (result == kScriptResult_Wait) {
            CommandOffset += reinterpret_cast<tScriptCommand*>(Script->Commands + CommandOffset)->Size;
            CommandIndex++;
            bool more = CommandIndex < Script->NumCommands;
            ASSERT(this);
            if (more) {
                return;
            }
            break;
        }
        if (result == kScriptResult_End) {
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
    case kScript_MakeNode:
        ASSERT(Instance != 0);
        makeNode(command);
        break;
    case kScript_MakeEffect:
        ASSERT(Instance != 0);
        makeEffect(command);
        break;
    case kScript_Signal:
        if (Instance) {
            cControllerNode* node = Instance->m_pActiveNode;
            if (node) {
                node->signal(command->Args[0].Integer, command->Args[1].Real);
            }
        }
        break;
    case kScript_SignalUnchecked: {
        cControllerNode* node = Instance->m_pActiveNode;
        if (node) {
            node->signal(command->Args[0].Integer, command->Args[1].Real);
            ASSERT(this);
        }
        break;
    }
    case kScript_Expire: {
        // The node is read before the instance is tested, here and in the next command.
        cControllerNode* node = Instance->m_pActiveNode;
        if (Instance && node) {
            if (command->Args[0].Integer == 0) {
                node->expire(false);
            } else if (command->Args[0].Integer == 1) {
                node->expire(true);
            }
        }
        return kScriptResult_GoOn;
    }
    case kScript_LoseFocus: {
        cControllerNode* node = Instance->m_pActiveNode;
        if (Instance && node && command->Args[0].Integer == 0) {
            node->loseFocus();
        }
        break;
    }
    case kScript_Wait:
        Delay = command->Args[0].Real;
        return kScriptResult_Wait;
    case kScript_Check:
        switch (command->Args[0].Integer) {
        case kScriptCheck_Speed:
            if (Rider) {
                if (command->Args[1].Integer == kScriptLimit_AtMost) {
                    if (Rider->Speed > command->Args[2].Real) {
                        return kScriptResult_End;
                    }
                } else if (command->Args[1].Integer == kScriptLimit_AtLeast) {
                    // In km/h; the upper limit above isn't converted, as in retail.
                    if (Rider->Speed < command->Args[2].Real * 27.777777f) {
                        return kScriptResult_End;
                    }
                }
            }
            break;
        case kScriptCheck_Random:
            if (command->Args[1].Integer == kScriptLimit_AtMost) {
                if (AIfrand(0.0f, 1.0f) > command->Args[2].Real) {
                    return kScriptResult_End;
                }
            } else if (command->Args[1].Integer == kScriptLimit_AtLeast) {
                if (AIfrand(0.0f, 1.0f) < command->Args[2].Real) {
                    return kScriptResult_End;
                }
            }
            break;
        }
        break;
    case kScript_AddPoints:
        reinterpret_cast<cBoarder*>(Rider)->flagEventAddPoints(command->Args[0].Integer);
        break;
    case kScript_RunScriptOnOther: {
        tInstanceId id;
        id.Section = command->Args[0].Integer;
        id.Index = command->Args[1].Integer;
        tInstanceRecord* other = findCourseInstance(&gCourseData, id);
        if (other) {
            const tScriptPose* start = HasStart ? &Start : 0;
            const tScriptPose* end = HasEnd ? &End : 0;
            new ("Script", 0x40000000) cScriptNode(kBucket_Objects, command->Args[2].Integer, other, Rider, start, end);
        }
        break;
    }
    case kScript_PlaySound:
        gpBXAudio->WorldSound(Instance, command->Args[0].Integer);
        break;
    case 11:
        if (Instance->m_pActiveNode) {
            gpBXAudio->AskInstanceBounds(Instance, command->Args[0].Integer);
        }
        break;
    case kScript_ResetRider:
        Rider->WantsReset = 1;
        reinterpret_cast<cBoarder*>(Rider)->resetToPath(101.460693f);
        break;
    case kScript_TrickMultiplier:
        reinterpret_cast<cBoarder*>(Rider)->flagEventTrickMultiplier(command->Args[0].Real);
        break;
    case kScript_BoostPowerUp:
        reinterpret_cast<cBoarder*>(Rider)->addShowoffBoost(command->Args[0].Real);
        break;
    case kScript_TimeBonus:
        reinterpret_cast<cBoarder*>(Rider)->flagEventTimeBonus(command->Args[0].Real);
        break;
    case kScript_SpeedBoost:
        ASSERT(Rider != 0);
        reinterpret_cast<cBoarder*>(Rider)->extendSpeedBoost(command->Args[0].Real);
        gpBXAudio->SaySpeedBoost(reinterpret_cast<cBoarder*>(Rider));
        break;
    case kScript_TrickBoost:
        ASSERT(Rider != 0);
        reinterpret_cast<cBoarder*>(Rider)->extendTrickBoost(command->Args[0].Real);
        gpBXAudio->SayTrickBoost(reinterpret_cast<cBoarder*>(Rider));
        break;
    }
    return kScriptResult_GoOn;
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
        if (node->ObjNodeType == ATYPE_DEAD) {
            return;
        }
        if (node->isIdle()) {
            if (Instance->m_pActiveNode->isType(command->Args[0].Integer)) {
                Instance->m_pActiveNode->wakeUp();
                return;
            }
        } else if (Instance->m_pActiveNode->isType(command->Args[0].Integer)) {
            return;
        }
        delete Instance->m_pActiveNode;
    }
    const tCollideInfo* start = HasStart ? reinterpret_cast<const tCollideInfo*>(&Start) : 0;
    const tCollideInfo* collide = reinterpret_cast<const tCollideInfo*>(&Start);
    switch (command->Args[0].Integer) {
    case ATYPE_ROLLER:
        new ("Roller", 0x40000000)
            cRollerNode(kBucket_Objects, Instance, reinterpret_cast<cBoarder*>(Rider), collide, &End,
                        reinterpret_cast<tMakeRollerData*>(command));
        break;
    case ATYPE_DEBOUNCE:
        new ("Debounce", 0x40000000) cDebounceNode(kBucket_Objects, Instance,
                                                   reinterpret_cast<tMakeDebounceData*>(command));
        break;
    case ATYPE_ANIMOBJECT:
        new ("AnimObject", 0x40000000)
            cAnimObjectNode(kBucket_Objects, ATYPE_ANIMOBJECT, Instance, reinterpret_cast<tAnimObjectData*>(command),
                            reinterpret_cast<int>(start), 1);
        break;
    case ATYPE_ANIMDELTA:
        new ("AnimDelta", 0x40000000)
            cAnimDeltaNode(kBucket_Objects, Instance, reinterpret_cast<tAnimObjectData*>(command),
                           reinterpret_cast<int>(start));
        break;
    case ATYPE_ANIMCOMBO:
        new ("AnimCombo", 0x40000000)
            cAnimComboNode(kBucket_Objects, Instance, reinterpret_cast<tAnimObjectData*>(command),
                           reinterpret_cast<int>(start));
        break;
    case ATYPE_DEAD:
        makeDead(Instance, reinterpret_cast<tMakeDeadData*>(command));
        break;
    case ATYPE_COUNTER:
        new ("Counter", 0x40000000) cCounterNode(kBucket_Objects, Instance,
                                                 reinterpret_cast<tMakeCounterData*>(command));
        break;
    case ATYPE_BOOST:
        new ("Boost", 0x40000000) cBoostNode(kBucket_Objects, ATYPE_BOOST, Instance,
                                             reinterpret_cast<tMakeBoostData*>(command));
        break;
    case ATYPE_TIMER:
        new ("Timer", 0x40000000) cTimerNode(kBucket_Objects, Instance, reinterpret_cast<tMakeTimerData*>(command));
        break;
    case ATYPE_RAIL:
        new ("Rail", 0x40000000) cRailNode(kBucket_Objects, Instance, reinterpret_cast<tMakeRailData*>(command));
        break;
    case ATYPE_UVSCROLL:
        new ("UVScroll", 0x40000000) cUVScrollNode(kBucket_Objects, ATYPE_UVSCROLL, Instance,
                                                   reinterpret_cast<tMakeUVScrollData*>(command));
        break;
    case ATYPE_TEXFLIP:
        new ("TexFlip", 0x40000000) cTexFlipNode(kBucket_Objects, Instance,
                                                 reinterpret_cast<tMakeTexFlipData*>(command));
        break;
    case ATYPE_UVSCROLLTEXFLIP:
        new ("UVScrollTexFlip", 0x40000000)
            cUVScrollTexFlipNode(kBucket_Objects, Instance, reinterpret_cast<tMakeUVScrollTexFlipData*>(command));
        break;
    case ATYPE_FENCE:
        new ("Fence", 0x40000000) cFenceNode(kBucket_Objects, Instance, reinterpret_cast<tMakeFenceData*>(command),
                                             collide);
        break;
    case ATYPE_FLAG:
        new ("Flag", 0x40000000) cFlagNode(kBucket_Objects, Instance, reinterpret_cast<tMakeFlagData*>(command));
        break;
    case ATYPE_CRACKED:
        new ("Cracked", 0x40000000) cCrackedNode(kBucket_Objects, Instance,
                                                 reinterpret_cast<tMakeCrackedData*>(command),
                                                reinterpret_cast<const tCollideInfo*>(&Start));
        break;
    case ATYPE_LAPBOOST:
        new ("LapBoost", 0x40000000) cLapBoostNode(kBucket_Objects, Instance,
                                                   reinterpret_cast<tMakeLapBoostData*>(command));
        break;
    case ATYPE_RANDOMBOOST:
        new ("RandomBoost", 0x40000000)
            cRandomBoostNode(kBucket_Objects, Instance, reinterpret_cast<tMakeRandomBoostData*>(command));
        break;
    case ATYPE_CROWDBOX:
        new ("CrowdBox", 0x40000000) cCrowdBoxNode(kBucket_Objects, Instance,
                                                   reinterpret_cast<tMakeCrowdBoxData*>(command));
        break;
    case ATYPE_ZBOOST:
        new ("ZBoost", 0x40000000) cZBoostNode(kBucket_Objects, Instance, reinterpret_cast<tMakeZBoostData*>(command));
        break;
    case ATYPE_ANIMTEXFLIP:
        new ("AnimTexFlip", 0x40000000)
            cAnimTexFlipNode(kBucket_Objects, Instance, reinterpret_cast<tAnimObjectData*>(command),
                             reinterpret_cast<int>(start));
        break;
    case ATYPE_MESHANIM:
        new (new ("cMeshAnim", 0x60000000) char[sizeof(cMeshAnimNode)])
            cMeshAnimNode(kBucket_Objects, Instance, reinterpret_cast<tMakeMeshAnimData*>(command), start);
        break;
    case ATYPE_TRICKTRIGGER:
        if (Rider) {
            new ("TrickTrigger", 0x40000000)
                cTrickTriggerNode(kBucket_Objects, Instance, reinterpret_cast<tMakeTrickTriggerData*>(command),
                                  reinterpret_cast<cBoarder*>(Rider));
        }
        break;
    case ATYPE_PARTICLE:
        new ("Particle", 0x40000000) cParticleNode(kBucket_Objects, Instance,
                                                   reinterpret_cast<tMakeParticleData*>(command));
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
    if (Instance && Instance->m_pActiveNode && Instance->m_pActiveNode->ObjNodeType == ATYPE_DEAD) {
        return;
    }
    switch (command->Args[0].Integer) {
    case kScriptEffect_Emitter:
        new (new ("Emitter", 0x60000000) char[sizeof(cEmitterNode)])
            cEmitterNode(kBucket_Emitters, Instance, reinterpret_cast<tMakeParticleData*>(command));
        break;
    case kScriptEffect_SplinePath:
        new ("SplinePath", 0x40000000) cSplinePathNode(kBucket_Objects, Instance,
                                                       reinterpret_cast<tSplinePathData*>(command));
        break;
    case kScriptEffect_CrowdBox: {
        ASSERT(Instance != 0);
        cControllerNode* node = Instance->m_pActiveNode;
        if (node) {
            ASSERT(isNodeType(node, ATYPE_CROWDBOX));
            node->addScriptData(reinterpret_cast<tMakeNodeData*>(command));
        }
        break;
    }
    }
}
#endif

INCLUDE_ASM("object/scriptnode", __11cScriptNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// The node as a replay frame has it: the script is found again by its number.
cScriptNode::cScriptNode(const int bucket, cBxReplayFrame* data) : cBxSortObjNode(bucket, data)
{
    read(data);
    Script = getWScriptScript(&gCourseData, ScriptId);
    int rider;
    data->read(reinterpret_cast<char*>(&rider), sizeof(rider));
    if (rider == -1) {
        Rider = 0;
    } else {
        Rider = reinterpret_cast<tScriptRider*>(
            gApplication.getGame()->AI->Boarders[rider]);
    }
    Instance = reinterpret_cast<tInstanceRecord*>(readReplayInstance(data, data));
}
#endif

INCLUDE_ASM("object/scriptnode", writeToReplayFrame__11cScriptNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Writes the state block, with the pose's pointer made relative to its table, then the rider's index and
// whatever writeReplayInstance saves for the instance. The script is found again by its number (ScriptId).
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
    writeReplayInstance(data, Instance, data);
}
#endif

INCLUDE_ASM("object/scriptnode", _GLOBAL_$I$__11cScriptNodeiiPvP12tScriptRiderPC11tScriptPoseT5);

INCLUDE_ASM("object/scriptnode", startScript__FiPv);
#ifdef SKIP_ASM
// Starts a script for an instance, without a rider.
void startScript(int script, void* unknown)
{
    new ("Script", 0x40000000) cScriptNode(kBucket_Objects, script, unknown, 0, 0, 0);
}
#endif

INCLUDE_ASM("object/scriptnode", getRider__11cScriptNode);
#ifdef SKIP_ASM
// The rider the script is about, or 0.
tScriptRider* cScriptNode::getRider()
{
    return Rider;
}
#endif
