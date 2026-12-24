// Descriptive file name (the real one isn't known).
#include "common.h"
#include "object/scriptnode.h"
#include "object/railmannode.h"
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

// The game's riders start at 0xC8 of the AI manager in this game (the replay constructor reads one from there);
// ai/aimanager.h has Tricky's layout, with Boarders at 0xC4, so this stands in for it. Descriptive names.
struct tAIManagerRiders {
    /* 0x00 */ char Unknown00[0xC8];
    /* 0xC8 */ cBoarder* Boarders[6];
};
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
// This game's func_00122C68 takes the two poses and then the rider; object/counternode.h still declares Tricky's
// order (rider first), hence the casts.
void func_00122E10(tInstanceRecord* inst, tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
{
    if (inst->m_pActiveNode == 0 || inst->m_pActiveNode->func_00122CA0()) {
        int script = func_00222970(&D_00299CC8, inst, 1);
        if (script != -1) {
            new ("Script", 0x40000000) cScriptNode(3, script, inst, rider, start, end);
        }
    } else {
        inst->m_pActiveNode->func_00122C68(reinterpret_cast<tScriptRider*>(const_cast<tScriptPose*>(start)), end,
                                           reinterpret_cast<const tScriptPose*>(rider));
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

// Not decompiled yet. Paired with SSX Tricky's func_0013BFD0__11cScriptNode (by its callers and callees), whose C++ is the
// starting point; this game's command records and node data differ (8-byte headers, a halfword size).
INCLUDE_ASM("object/scriptnode", func_00123098__11cScriptNode);

// Not decompiled yet. Paired with SSX Tricky's func_0013C5D0__11cScriptNodeP17tScriptArgCommand (by its callers and callees), whose C++ is the
// starting point; this game's command records and node data differ (8-byte headers, a halfword size).
INCLUDE_ASM("object/scriptnode", func_001234C8__11cScriptNodeP17tScriptArgCommand);

// Not decompiled yet. Paired with SSX Tricky's func_0013D130__11cScriptNodeP17tScriptArgCommand (by its callers and callees), whose C++ is the
// starting point; this game's command records and node data differ (8-byte headers, a halfword size).
INCLUDE_ASM("object/scriptnode", func_00123FB8__11cScriptNodeP17tScriptArgCommand);

INCLUDE_ASM("object/scriptnode", __11cScriptNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// 91.8%: the registers of the rider lookup differ (retail keeps the index in $v1 and walks game, AI manager and slot in $v0).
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
            reinterpret_cast<tAIManagerRiders*>(D_002852F8.getGame()->Unknown1C)->Boarders[rider]);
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
