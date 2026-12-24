// Descriptive file name (the real one isn't known).
#include "common.h"
#include "object/scriptnode.h"
#include "object/railmannode.h"
#include "_Unknown/tu_0019CC48.h"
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
    Unknown0E4 = static_cast<tInstanceRecord*>(unknown);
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
    Script = func_002229B8(&D_00299CC8, script);
    Unknown3C = 0;
    Unknown40 = 0.0f;
    Unknown38 = 0;
    func_00122F48();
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
    if (!D_002852F8.getGame()->func_00187CE8()) {
        func_00122F48();
    }
}
#endif

INCLUDE_ASM("object/scriptnode", func_00122E10__FP15tInstanceRecordP12tScriptRiderPC11tScriptPoseT2);
#ifdef SKIP_ASM
// Starts the collision script of an instance, or tells the node that drives it about the collision.
void func_00122E10(tInstanceRecord* inst, tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
{
    if (inst->m_pActiveNode == 0 || inst->m_pActiveNode->func_00122CA0()) {
        int script = func_00222970(&D_00299CC8, inst, 1);
        if (script != -1) {
            new ("Script", 0x40000000) cScriptNode(3, script, inst, rider, start, end);
        }
    } else {
        inst->m_pActiveNode->func_00122C68(start, end, rider);
    }
}
#endif

INCLUDE_ASM("object/scriptnode", func_00122F48__11cScriptNode);
#ifdef SKIP_ASM
// 99.3%: $v1 and $a0 are swapped in the last step of the loop (Tricky's has the same difference).
// Counts the delay down, then runs the script's commands until one has to wait or the script ends; then deletes the node.
void cScriptNode::func_00122F48()
{
    if (Unknown40 > 0.0f) {
        Unknown40 = Unknown40 - 1.0f / 60.0f;
        if (Unknown40 >= 0.0f) {
            return;
        }
        Unknown40 = 0.0f;
    }
    if (Script == 0 || !(Unknown38 < Script->NumCommands)) {
        delete this;
        return;
    }
    while (Unknown38 < Script->NumCommands) {
        int result = func_00123098();
        if (result == 0) {
            Unknown3C += reinterpret_cast<tScriptCommand*>(Script->Commands + Unknown3C)->Size;
            Unknown38++;
            if (Unknown38 < Script->NumCommands) {
                return;
            }
            break;
        }
        if (result == -1) {
            delete this;
            return;
        }
        Unknown3C += reinterpret_cast<tScriptCommand*>(Script->Commands + Unknown3C)->Size;
        Unknown38++;
    }
    delete this;
}
#endif

#ifdef SKIP_ASM
// The sound system's functions the interpreter calls (members of cBXAudio, declared here until the sound code they
// are in is split). The first is Tricky's cBXAudio::WorldSound by its place in the interpreter.
void func_001FE810(cBXAudio* audio, tInstanceRecord* inst, int sound);
void func_001FEAF8(cBXAudio* audio, tInstanceRecord* inst, int sound);
void func_001F1C00(cBXAudio* audio, cBoarder* rider);
void func_001F1E28(cBXAudio* audio, cBoarder* rider);
#endif

INCLUDE_ASM("object/scriptnode", func_00123098__11cScriptNode);
#ifdef SKIP_ASM
// 97.5%: the two signal commands share their code the other way round: retail keeps command 2's and has command 8
// jump into it, the compiler here keeps command 8's.
// Runs the current command. Returns 1 to go on with the next one, 0 to wait and -1 to end the script.
// The command numbers are this game's: Tricky's 1 (the camera) and 21 onwards are missing and the rest are one lower
// from Tricky's 2 on.
int cScriptNode::func_00123098()
{
    tScriptArgCommand* command = reinterpret_cast<tScriptArgCommand*>(Script->Commands + Unknown3C);
    switch (command->Type) {
    case 0:
        ASSERT(Unknown0E4 != 0);
        func_001234C8(command);
        break;
    case 1:
        ASSERT(Unknown0E4 != 0);
        func_00123FB8(command);
        break;
    case 2:
        if (Unknown0E4) {
            cControllerNode* node = Unknown0E4->m_pActiveNode;
            if (node) {
                node->signal(command->Args[0].Integer, command->Args[1].Real);
            }
        }
        break;
    case 8: {
        cControllerNode* node = Unknown0E4->m_pActiveNode;
        if (node) {
            node->signal(command->Args[0].Integer, command->Args[1].Real);
        }
        break;
    }
    case 9: {
        // The node is read before the instance is tested, here and in the next command.
        cControllerNode* node = Unknown0E4->m_pActiveNode;
        if (Unknown0E4 && node) {
            if (command->Args[0].Integer == 0) {
                node->expire(false);
            } else if (command->Args[0].Integer == 1) {
                node->expire(true);
            }
        }
        return 1;
    }
    case 10: {
        cControllerNode* node = Unknown0E4->m_pActiveNode;
        if (Unknown0E4 && node && command->Args[0].Integer == 0) {
            node->loseFocus();
        }
        break;
    }
    case 3:
        Unknown40 = command->Args[0].Real;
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
        reinterpret_cast<cBoarder*>(Rider)->func_0010ABB0(command->Args[0].Integer);
        break;
    case 6: {
        tInstanceId id;
        id.Section = command->Args[0].Integer;
        id.Index = command->Args[1].Integer;
        tInstanceRecord* other = func_002237F8(&D_00299CC8, id);
        if (other) {
            const tScriptPose* start = Flag0D0 ? &Start : 0;
            const tScriptPose* end = Flag0D4 ? &End : 0;
            new ("Script", 0x40000000) cScriptNode(3, command->Args[2].Integer, other, Rider, start, end);
        }
        break;
    }
    case 7:
        func_001FE810(D_002C56E8, Unknown0E4, command->Args[0].Integer);
        break;
    case 11:
        if (Unknown0E4->m_pActiveNode) {
            func_001FEAF8(D_002C56E8, Unknown0E4, command->Args[0].Integer);
        }
        break;
    case 12:
        Rider->Unknown284 = 1;
        reinterpret_cast<cBoarder*>(Rider)->func_00107070(101.460693f);
        break;
    case 13:
        reinterpret_cast<cBoarder*>(Rider)->func_0010AC10(command->Args[0].Real);
        break;
    case 14:
        reinterpret_cast<cBoarder*>(Rider)->func_0010AEC0(command->Args[0].Real);
        break;
    case 15:
        reinterpret_cast<cBoarder*>(Rider)->func_0010AE08(command->Args[0].Real);
        break;
    case 16:
        ASSERT(Rider != 0);
        reinterpret_cast<cBoarder*>(Rider)->func_0010AE78(command->Args[0].Real);
        func_001F1C00(D_002C56E8, reinterpret_cast<cBoarder*>(Rider));
        break;
    case 17:
        ASSERT(Rider != 0);
        reinterpret_cast<cBoarder*>(Rider)->func_0010AE98(command->Args[0].Real);
        func_001F1E28(D_002C56E8, reinterpret_cast<cBoarder*>(Rider));
        break;
    }
    return 1;
}
#endif

INCLUDE_ASM("object/scriptnode", func_001234C8__11cScriptNodeP17tScriptArgCommand);
#ifdef SKIP_ASM
// Makes the node a command asks for on the script's instance, in place of the one that drives it now.
// This game has no movie and no tube-end boost node, and replaces a mesh animation like any other node.
void cScriptNode::func_001234C8(tScriptArgCommand* command)
{
    ASSERT(Unknown0E4 != 0);
    cControllerNode* node = Unknown0E4->m_pActiveNode;
    if (node) {
        if (node->ObjNodeType == 5) {
            return;
        }
        if (node->func_00122CA0()) {
            if (Unknown0E4->m_pActiveNode->func_00186CB0(command->Args[0].Integer)) {
                Unknown0E4->m_pActiveNode->func_00122C90();
                return;
            }
        } else if (Unknown0E4->m_pActiveNode->func_00186CB0(command->Args[0].Integer)) {
            return;
        }
        delete Unknown0E4->m_pActiveNode;
    }
    const tCollideInfo* start = Flag0D0 ? reinterpret_cast<const tCollideInfo*>(&Start) : 0;
    const tCollideInfo* collide = reinterpret_cast<const tCollideInfo*>(&Start);
    switch (command->Args[0].Integer) {
    case 0:
        new ("Roller", 0x40000000)
            cRollerNode(3, Unknown0E4, reinterpret_cast<cBoarder*>(Rider), collide, &End,
                        reinterpret_cast<tMakeRollerData*>(command));
        break;
    case 2:
        new ("Debounce", 0x40000000) cDebounceNode(3, Unknown0E4, reinterpret_cast<tMakeDebounceData*>(command));
        break;
    case 0x100:
        new ("AnimObject", 0x40000000)
            cAnimObjectNode(3, 0x100, Unknown0E4, reinterpret_cast<tAnimObjectData*>(command),
                            reinterpret_cast<int>(start), 1);
        break;
    case 0x101:
        new ("AnimDelta", 0x40000000)
            cAnimDeltaNode(3, Unknown0E4, reinterpret_cast<tAnimObjectData*>(command), reinterpret_cast<int>(start));
        break;
    case 0x102:
        new ("AnimCombo", 0x40000000)
            cAnimComboNode(3, Unknown0E4, reinterpret_cast<tAnimObjectData*>(command), reinterpret_cast<int>(start));
        break;
    case 5:
        makeDead(Unknown0E4, reinterpret_cast<tMakeDeadData*>(command));
        break;
    case 6:
        new ("Counter", 0x40000000) cCounterNode(3, Unknown0E4, reinterpret_cast<tMakeCounterData*>(command));
        break;
    case 7:
        new ("Boost", 0x40000000) cBoostNode(3, 7, Unknown0E4, reinterpret_cast<tMakeBoostData*>(command));
        break;
    case 8:
        new ("Timer", 0x40000000) cTimerNode(3, Unknown0E4, reinterpret_cast<tMakeTimerData*>(command));
        break;
    case 9:
        new ("Rail", 0x40000000) cRailNode(3, Unknown0E4, reinterpret_cast<tMakeRailData*>(command));
        break;
    case 10:
        new ("UVScroll", 0x40000000) cUVScrollNode(3, 10, Unknown0E4, reinterpret_cast<tMakeUVScrollData*>(command));
        break;
    case 11:
        new ("TexFlip", 0x40000000) cTexFlipNode(3, Unknown0E4, reinterpret_cast<tMakeTexFlipData*>(command));
        break;
    case 19:
        new ("UVScrollTexFlip", 0x40000000)
            cUVScrollTexFlipNode(3, Unknown0E4, reinterpret_cast<tMakeUVScrollTexFlipData*>(command));
        break;
    case 12:
        new ("Fence", 0x40000000) cFenceNode(3, Unknown0E4, reinterpret_cast<tMakeFenceData*>(command), collide);
        break;
    case 13:
        new ("Flag", 0x40000000) cFlagNode(3, Unknown0E4, reinterpret_cast<tMakeFlagData*>(command));
        break;
    case 14:
        new ("Cracked", 0x40000000) cCrackedNode(3, Unknown0E4, reinterpret_cast<tMakeCrackedData*>(command),
                                                reinterpret_cast<const tCollideInfo*>(&Start));
        break;
    case 15:
        new ("LapBoost", 0x40000000) cLapBoostNode(3, Unknown0E4, reinterpret_cast<tMakeLapBoostData*>(command));
        break;
    case 16:
        new ("RandomBoost", 0x40000000)
            cRandomBoostNode(3, Unknown0E4, reinterpret_cast<tMakeRandomBoostData*>(command));
        break;
    case 17:
        new ("CrowdBox", 0x40000000) cCrowdBoxNode(3, Unknown0E4, reinterpret_cast<tMakeCrowdBoxData*>(command));
        break;
    case 18:
        new ("ZBoost", 0x40000000) cZBoostNode(3, Unknown0E4, reinterpret_cast<tMakeZBoostData*>(command));
        break;
    case 0x103:
        new ("AnimTexFlip", 0x40000000)
            cAnimTexFlipNode(3, Unknown0E4, reinterpret_cast<tAnimObjectData*>(command), reinterpret_cast<int>(start));
        break;
    case 20:
        new (new ("cMeshAnim", 0x60000000) char[sizeof(cMeshAnimNode)])
            cMeshAnimNode(3, Unknown0E4, reinterpret_cast<tMakeMeshAnimData*>(command), start);
        break;
    case 21:
        if (Rider) {
            new ("TrickTrigger", 0x40000000)
                cTrickTriggerNode(3, Unknown0E4, reinterpret_cast<tMakeTrickTriggerData*>(command),
                                  reinterpret_cast<cBoarder*>(Rider));
        }
        break;
    case 22:
        new ("Particle", 0x40000000) cParticleNode(3, Unknown0E4, reinterpret_cast<tMakeParticleData*>(command));
        break;
    }
}
#endif

INCLUDE_ASM("object/scriptnode", func_00123FB8__11cScriptNodeP17tScriptArgCommand);
#ifdef SKIP_ASM
// Makes the emitter or the spline path a command asks for, or hands the command to the instance's crowd box node.
// Tricky has a collide emitter for kind 2 and tests the spline path's number.
void cScriptNode::func_00123FB8(tScriptArgCommand* command)
{
    if (Unknown0E4 && Unknown0E4->m_pActiveNode && Unknown0E4->m_pActiveNode->ObjNodeType == 5) {
        return;
    }
    switch (command->Args[0].Integer) {
    case 0:
        new (new ("Emitter", 0x60000000) char[sizeof(cEmitterNode)])
            cEmitterNode(4, Unknown0E4, reinterpret_cast<tMakeParticleData*>(command));
        break;
    case 1:
        new ("SplinePath", 0x40000000) cSplinePathNode(3, Unknown0E4, reinterpret_cast<tSplinePathData*>(command));
        break;
    case 2: {
        ASSERT(Unknown0E4 != 0);
        cControllerNode* node = Unknown0E4->m_pActiveNode;
        if (node) {
            ASSERT(isNodeType(node, 0x11));
            node->func_00122C20(reinterpret_cast<tMakeNodeData*>(command));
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
    Script = func_002229B8(&D_00299CC8, Unknown44);
    int rider;
    data->read(reinterpret_cast<char*>(&rider), sizeof(rider));
    if (rider == -1) {
        Rider = 0;
    } else {
        Rider = reinterpret_cast<tScriptRider*>(
            D_002852F8.getGame()->Unknown1C->Boarders[rider]);
    }
    Unknown0E4 = reinterpret_cast<tInstanceRecord*>(func_00197C30(data, data));
}
#endif

INCLUDE_ASM("object/scriptnode", writeToReplayFrame__11cScriptNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Writes the state block, with the pose's pointer made relative to its table, then the rider's index and
// whatever func_00197DB8 saves for the instance. The script is found again by its number (Unknown44).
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
    func_00197DB8(data, reinterpret_cast<cAIUnknownRefItem*>(Unknown0E4), data);
}
#endif

INCLUDE_ASM("object/scriptnode", _GLOBAL_$I$__11cScriptNodeiiPvP12tScriptRiderPC11tScriptPoseT5);

INCLUDE_ASM("object/scriptnode", func_00124338__FiPv);
#ifdef SKIP_ASM
void func_00124338(int script, void* unknown)
{
    new ("Script", 0x40000000) cScriptNode(3, script, unknown, 0, 0, 0);
}
#endif

INCLUDE_ASM("object/scriptnode", func_001243C8__11cScriptNode);
#ifdef SKIP_ASM
tScriptRider* cScriptNode::func_001243C8()
{
    return Rider;
}
#endif
