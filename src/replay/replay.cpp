#include "common.h"

#ifdef SKIP_ASM
#include "bxassert.h"
#include "ai/ai.h"
#include "sound/bxaudio.h"
#include "bx/bxobjnode.h"
#include "replay/replay.h"
#include "ai/aiworld.h"
#include "replay/frame.h"
#include "replay/replaycache.h"
#include "object/scriptnode.h"
#include "object/railmannode.h"
#include "object/counternode.h"
#include "realmem.h"
#include "bx/blockman.h"
#include "bx/appman.h"
#include "main/game.h"
#include "object/nodereplay.h"
#include "object/objunknown346488.h"
#include "ui/overlaytextcolours.h"
#include <huff.h>
#include <string.h>

// How a world instance is saved in a replay frame with its node: its id, its flags and whether the node drives it.
struct tReplayRefRecord {
    /* 0x0 */ tInstanceId Id;
    /* 0x4 */ unsigned short Flags;
    /* 0x8 */ int Valid;
};

// The base the replay saves pointers against: the word at 0x28 of the course data (object/objunknown346488.h
// still has Tricky's member there).
static inline char* replayPointerBase()
{
    return *reinterpret_cast<char**>(reinterpret_cast<char*>(&D_00299CC8) + 0x28);
}

int func_00192D20(cBxReplayFrame* frame);
extern "C" int func_00198AF0(cReplay* replay); // the bytes a save takes

// Descriptive name: the number of riders (the AI manager's word at 0x80; src/ai/aimanager.h is not yet right).
static inline int riderCount(cGame* game)
{
    return *reinterpret_cast<int*>(reinterpret_cast<char*>(game->Unknown1C) + 0x80);
}

// The rider the AI manager's view entry (from 0x90) leads to, 0 for none.
static inline cBoarder* replayViewRider(cGame* game, int player)
{
    cBoarder** entry = *reinterpret_cast<cBoarder***>(reinterpret_cast<char*>(game->Unknown1C) + 0x90 + player * 4);
    return entry ? *entry : 0;
}
static inline int replayRiderIndex(cBoarder* rider)
{
    return *reinterpret_cast<int*>(reinterpret_cast<char*>(rider) + 0x390);
}
void func_0015FAE0(float* a, float* b, float* c, float* d, int* mode);
void func_0015FBA0(float a, float b, float c, float d, int rider, int mode);

// Another file's copy of cUnknown195440's "empties the list".
class cUnknown18A0E0 {
public:
    void func_0018A0E0();
};

class cBxCamera;
void func_0015DAC8(cBxCamera* camera);

// The buckets a replay frame restores node by node.
extern const int D_0038AAC0[4];
void func_00210AB8(cBxReplayFrame* data);
void func_00210AC8(cBxReplayFrame* data);

void func_0023D5B0(cBxReplayFrame* data);
void func_0023D5C0(cBxReplayFrame* data);
void func_0015F700(int a, int b);
void func_0015F830(int value);
int func_0015F828();
// Unknown076C of the table is set while the replay keeps more than one camera setting per player.
#include "main/gametable.h"
extern tAIUnknownTable D_0027A598;
void func_0015C970();
extern "C" int func_00197110(const cReplayCache* cache);
extern "C" int func_00197148(const cReplayCache* cache);
extern char D_002B5090[]; // the name the dead nodes are allocated under
extern char D_002B5188[];
extern char D_002B5198[];
extern char D_002B5168[]; // the name the replay's blocks are allocated under
extern "C" tReplayCmdBlock* func_00196C30(cReplayCache* cache, const tControlCmd& cmd);
extern "C" tReplayCmdBlock* func_00196CE0(cReplayCache* cache);
extern "C" void func_00196A80(cReplayCache* cache);
extern "C" void func_00196D58(cReplayCache* cache, const tControlCmd& cmd);
extern "C" void func_00196FE8(cReplayCache* cache, tReplayCmdBlock* block);
extern "C" tReplayCmdBlock* func_00197190(tReplayCmdBlock* block, cReplayCache* cache, const tControlCmd* cmd);
extern "C" tReplayCmdBlock* func_001971D8(tReplayCmdBlock* block, cReplayCache* cache);
// The camera's saved offsets and rider.
void func_0015FAE0(float* a, float* b, float* c, float* d, int* rider);
void func_0015FBA0(float a, float b, float c, float d, int rider, int arg);
#endif

INCLUDE_ASM("replay/replay", isPauseAI__C7cReplay);
#ifdef SKIP_ASM
// Whether the AI should hold still for the current replay state (SSX 3's isPauseAI, older layout).
bool cReplay::isPauseAI() const
{
    bool ret = false;
    switch (State) {
    case 1:
    case 2:
    case 7:
        if (!Unknown40) {
            ret = true;
        }
        if (!(Unknown2C < Unknown28)) {
            ret = true;
        }
        if (Unknown3928 && !(Unknown2C < Unknown3928->func_0019A400())) {
            return true;
        }
        break;
    case 4:
        if (!(Unknown2C < Unknown28)) {
            ret = true;
        }
        break;
    case 3:
    case 5:
    case 6:
    case 8:
    case 9:
        ret = true;
        break;
    case 0:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    }
    return ret;
}
#endif

INCLUDE_ASM("replay/replay", func_001939F8__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_001939F8()
{
    Unknown40 = 0;
    if (Unknown3928) {
        Unknown2C = Unknown3928->func_0019A3E0();
        Unknown0C = Unknown3928->func_0019A540();
    } else {
        Unknown2C = 0;
        Unknown0C = Unknown00;
    }
    for (int i = 0; i < 4; i++) {
        cReplayCache*& cache = Caches[i];
        if (cache) {
            cache->moveTo(Unknown2C);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00193A88__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00193A88()
{
    Unknown40 = 0;
    if (Unknown3928) {
        Unknown2C = Unknown3928->func_0019A3E0();
        Unknown0C = Unknown3928->func_0019A540();
    } else {
        cReplayFrame* frame = func_00195330(100000000);
        Unknown0C = frame;
        Unknown2C = frame->Unknown38;
    }
    for (int i = 0; i < 4; i++) {
        cReplayCache*& cache = Caches[i];
        if (cache) {
            cache->moveTo(Unknown2C);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", purge__7cReplay);
#ifdef SKIP_ASM
// 90.6%: the table of the players' records is kept in another register
// Empties the replay: the players' slots, then the blocks of its frames.
void cReplay::purge()
{
    for (int i = 0; i < 4; i++) {
        cUnknown193118* record = Unknown392C[i];
        if (record) {
            record->func_00198168();
        }
        for (int j = 0; j < Unknown394C[i]; j++) {
            Unknown3E68[i][j]->func_001987D0();
        }
        Unknown394C[i] = 0;
    }
    for (cReplayFrame* frame = Unknown00; frame; frame = frame->Next) {
        frame->clearFrame();
    }
    Unknown00 = 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00193C38__7cReplayiii);
#ifdef SKIP_ASM
// 95%: register use differs
// Saves a new frame, after the last or (when asked) in tick order; 0 once the replay has failed.
cReplayFrame* cReplay::func_00193C38(int insert, int ticks, int arg)
{
    if (!ReplayError || arg) {
        cReplayFrame* frame = allocReplayFrame();
        if (insert) {
            ASSERT(Unknown08);
            cReplayFrame* p;
            for (p = Unknown00; p->Next; p = p->Next) {
                if (static_cast<unsigned int>(ticks) < p->Next->Unknown38) {
                    break;
                }
            }
            if (p->Next) {
                p->Next->Prev = frame;
            }
            frame->Next = p->Next;
            p->Next = frame;
            frame->Prev = p;
            if (!frame->Next) {
                Unknown08 = frame;
            }
        } else {
            if (Unknown08) {
                Unknown08->Next = frame;
                frame->Prev = Unknown08;
            } else {
                ASSERT(!Unknown00);
                Unknown00 = frame;
            }
            Unknown08 = frame;
        }
        func_00193D88(frame, insert, ticks);
        if (insert) {
            frame->Unknown30 = 1;
        }
        D_002852F8.getGame()->Unknown30->func_00132490();
        D_002852F8.getGame()->Unknown30->func_00132A98();
        return frame;
    }
    D_002852F8.getGame()->Unknown30->func_00132490();
    D_002852F8.getGame()->Unknown30->func_00132A98();
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00193D88__7cReplayP12cReplayFrameii);
#ifdef SKIP_ASM
// Writes the game's state into the frame's block (SSX 3's saveFrame, older layout).
void cReplay::func_00193D88(cReplayFrame* frame, int unused, int ticks)
{
    frame->Unknown34 = 1;
    frame->func_0019A6C0();
    func_00210AB8(frame);
    frame->Unknown38 = ticks;
    for (int i = 0; i < 4; i++) {
        for (cBxObjNode* node = gBucketMan.first(D_0038AAC0[i]); node; node = gBucketMan.next(node, D_0038AAC0[i])) {
            node->writeToReplayFrame(frame);
        }
    }
    saveBucket(frame, 3);
    saveBucket(frame, 4);
    saveDeadBucket(frame);
    frame->Unknown34 = 0;
}
#endif

INCLUDE_ASM("replay/replay", restoreFrame__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
void cReplay::restoreFrame(cReplayFrame* frame)
{
    ASSERT(State != 0xD);
    ASSERT(Unknown0C);
    restoreFrame(reinterpret_cast<cBxReplayFrame*>(frame));
}
#endif

INCLUDE_ASM("replay/replay", saveBucket__7cReplayP14cBxReplayFramei);
#ifdef SKIP_ASM
// Saves how many object nodes the bucket holds, then each node's state.
void cReplay::saveBucket(cBxReplayFrame* data, int bucket)
{
    tNumObj numobj;
    numobj.clear();
    cBxObjNode* node = gBucketMan.first(bucket);
    for (; node; node = gBucketMan.next(node, bucket)) {
        numobj.Count++;
    }
    data->write(reinterpret_cast<const char*>(&numobj), sizeof(numobj));
    if (numobj.Count > 0) {
        for (node = gBucketMan.first(bucket); node; node = gBucketMan.next(node, bucket)) {
            node->writeToReplayFrame(data);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", restoreFrame__7cReplayP14cBxReplayFrame);
#ifdef SKIP_ASM
// Puts the game back to the state the frame's block holds (SSX 3's restoreFrame).
void cReplay::restoreFrame(cBxReplayFrame* data)
{
    gBucketMan.purgeBucket(3);
    gBucketMan.purgeBucket(0xD);
    gBucketMan.purgeBucket(4);
    data->func_0019A6B8();
    func_00210AC8(data);
    for (int i = 0; i < 4; i++) {
        for (cBxObjNode* node = gBucketMan.first(D_0038AAC0[i]); node; node = gBucketMan.next(node, D_0038AAC0[i])) {
            node->readFromReplayFrame(data);
        }
    }
    restoreBucket(data, 3);
    restoreBucket(data, 4);
    restoreDeadBucket(data);
}
#endif

INCLUDE_ASM("replay/replay", restoreBucket__7cReplayP14cBxReplayFramei);
#ifdef SKIP_ASM
void cReplay::restoreBucket(cBxReplayFrame* data, int bucket)
{
    int header[2];
    data->read(reinterpret_cast<char*>(header), 8);
    for (int i = 0; i < header[0]; i++) {
        restoreObject(data, bucket);
    }
    gBucketMan.mergeBucket(bucket);
}
#endif

#ifdef SKIP_ASM
// The node classes' constructors, called on memory from gameAlloc (the classes' headers don't all have their sizes).
extern "C" void constructDebounceNode(void* node, int bucket, cBxReplayFrame* data) asm("__13cDebounceNodeiP14cBxReplayFrame");
extern const char D_002B4B98[];
extern "C" void constructRollerNode(void* node, int bucket, cBxReplayFrame* data) asm("__11cRollerNodeiP14cBxReplayFrame");
extern const char D_002C4F98[];
extern "C" void constructAnimObjectNode(void* node, int bucket, cBxReplayFrame* data) asm("__15cAnimObjectNodeiP14cBxReplayFrame");
extern const char D_002B4BA8[];
extern "C" void constructAnimDeltaNode(void* node, int bucket, cBxReplayFrame* data) asm("__14cAnimDeltaNodeiP14cBxReplayFrame");
extern const char D_002B4BB8[];
extern "C" void constructAnimComboNode(void* node, int bucket, cBxReplayFrame* data) asm("__14cAnimComboNodeiP14cBxReplayFrame");
extern const char D_002B4BC8[];
extern "C" void constructCounterNode(void* node, int bucket, cBxReplayFrame* data) asm("__12cCounterNodeiP14cBxReplayFrame");
extern const char D_002C4FA0[];
extern "C" void constructScriptNode(void* node, int bucket, cBxReplayFrame* data) asm("__11cScriptNodeiP14cBxReplayFrame");
extern const char D_002C4F80[];
extern "C" void constructSplinePathNode(void* node, int bucket, cBxReplayFrame* data) asm("__15cSplinePathNodeiP14cBxReplayFrame");
extern const char D_002B4BD8[];
extern "C" void constructBoostNode(void* node, int bucket, cBxReplayFrame* data) asm("__10cBoostNodeiP14cBxReplayFrame");
extern const char D_002C4FA8[];
extern "C" void constructEmitterNode(void* node, int bucket, cBxReplayFrame* data) asm("__12cEmitterNodeiP14cBxReplayFrame");
extern const char D_002C4FB0[];
extern "C" void constructTimerNode(void* node, int bucket, cBxReplayFrame* data) asm("__10cTimerNodeiP14cBxReplayFrame");
extern const char D_002C4FB8[];
extern "C" void constructRailNode(void* node, int bucket, cBxReplayFrame* data) asm("__9cRailNodeiP14cBxReplayFrame");
extern const char D_002C4FC0[];
extern "C" void constructUVScrollNode(void* node, int bucket, cBxReplayFrame* data) asm("__13cUVScrollNodeiP14cBxReplayFrame");
extern const char D_002B4BE8[];
extern "C" void constructTexFlipNode(void* node, int bucket, cBxReplayFrame* data) asm("__12cTexFlipNodeiP14cBxReplayFrame");
extern const char D_002C4FC8[];
extern "C" void constructUVScrollTexFlipNode(void* node, int bucket, cBxReplayFrame* data) asm("__20cUVScrollTexFlipNodeiP14cBxReplayFrame");
extern const char D_002B4BF8[];
extern "C" void constructFenceNode(void* node, int bucket, cBxReplayFrame* data) asm("__10cFenceNodeiP14cBxReplayFrame");
extern const char D_002C4FD0[];
extern "C" void constructFlagNode(void* node, int bucket, cBxReplayFrame* data) asm("__9cFlagNodeiP14cBxReplayFrame");
extern const char D_002C4FD8[];
extern "C" void constructCrackedNode(void* node, int bucket, cBxReplayFrame* data) asm("__12cCrackedNodeiP14cBxReplayFrame");
extern const char D_002C4FE0[];
extern "C" void constructLapBoostNode(void* node, int bucket, cBxReplayFrame* data) asm("__13cLapBoostNodeiP14cBxReplayFrame");
extern const char D_002B4C08[];
extern "C" void constructRandomBoostNode(void* node, int bucket, cBxReplayFrame* data) asm("__16cRandomBoostNodeiP14cBxReplayFrame");
extern const char D_002B4C18[];
extern "C" void constructCrowdBoxNode(void* node, int bucket, cBxReplayFrame* data) asm("__13cCrowdBoxNodeiP14cBxReplayFrame");
extern const char D_002B4C28[];
extern "C" void constructZBoostNode(void* node, int bucket, cBxReplayFrame* data) asm("__11cZBoostNodeiP14cBxReplayFrame");
extern const char D_002C4FE8[];
extern "C" void constructAnimTexFlipNode(void* node, int bucket, cBxReplayFrame* data) asm("__16cAnimTexFlipNodeiP14cBxReplayFrame");
extern const char D_002B4C38[];
extern "C" void constructMeshAnimNode(void* node, int bucket, cBxReplayFrame* data) asm("__13cMeshAnimNodeiP14cBxReplayFrame");
extern const char D_002B4C48[];
extern "C" void constructTrickTriggerNode(void* node, int bucket, cBxReplayFrame* data) asm("__17cTrickTriggerNodeiP14cBxReplayFrame");
extern const char D_002B4C58[];
extern "C" void constructParticleNode(void* node, int bucket, cBxReplayFrame* data) asm("__13cParticleNodeiP14cBxReplayFrame");
extern const char D_002B4C68[];
#endif

INCLUDE_ASM("replay/replay", restoreObject__7cReplayP14cBxReplayFramei);
#ifdef SKIP_ASM
// Makes the node the frame's next object record describes; the node's constructor reads the record.
void cReplay::restoreObject(cBxReplayFrame* data, int bucket)
{
    switch (data->func_00197A98()) {
    case 0x2:
        constructDebounceNode(gameAlloc(0x30, D_002B4B98, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x0:
        constructRollerNode(gameAlloc(0x350, D_002C4F98, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x100:
        constructAnimObjectNode(gameAlloc(0x68, D_002B4BA8, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x101:
        constructAnimDeltaNode(gameAlloc(0x6C, D_002B4BB8, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x102:
        constructAnimComboNode(gameAlloc(0x88, D_002B4BC8, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x6:
        constructCounterNode(gameAlloc(0x3C, D_002C4FA0, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x17:
        constructScriptNode(gameAlloc(0xF0, D_002C4F80, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x18:
        constructSplinePathNode(gameAlloc(0xB0, D_002B4BD8, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x7:
        constructBoostNode(gameAlloc(0x100, D_002C4FA8, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x19:
        constructEmitterNode(gameAlloc(0x190, D_002C4FB0, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x8:
        constructTimerNode(gameAlloc(0x3C, D_002C4FB8, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x9:
        constructRailNode(gameAlloc(0x40, D_002C4FC0, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0xA:
        constructUVScrollNode(gameAlloc(0x64, D_002B4BE8, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0xB:
        constructTexFlipNode(gameAlloc(0x7C, D_002C4FC8, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x13:
        constructUVScrollTexFlipNode(gameAlloc(0xD4, D_002B4BF8, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0xC:
        constructFenceNode(gameAlloc(0x370, D_002C4FD0, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0xD:
        constructFlagNode(gameAlloc(0x350, D_002C4FD8, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0xE:
        constructCrackedNode(gameAlloc(0x70, D_002C4FE0, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0xF:
        constructLapBoostNode(gameAlloc(0x100, D_002B4C08, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x10:
        constructRandomBoostNode(gameAlloc(0x190, D_002B4C18, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x11:
        constructCrowdBoxNode(gameAlloc(0x360, D_002B4C28, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x12:
        constructZBoostNode(gameAlloc(0x100, D_002C4FE8, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x103:
        constructAnimTexFlipNode(gameAlloc(0xB0, D_002B4C38, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x14:
        constructMeshAnimNode(gameAlloc(0x780, D_002B4C48, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x15:
        constructTrickTriggerNode(gameAlloc(0xD8, D_002B4C58, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    case 0x16:
        constructParticleNode(gameAlloc(0x1A0, D_002B4C68, 0x40000000, 0xDEADC0DE), bucket, data);
        break;
    }
}
#endif

INCLUDE_ASM("replay/replay", saveDeadBucket__7cReplayP14cBxReplayFrame);
#ifdef SKIP_ASM
void cReplay::saveDeadBucket(cBxReplayFrame* data)
{
    tNumObj numobj;
    numobj.clear();
    cBxObjNode* node = gBucketMan.first(0xD);
    for (; node; node = gBucketMan.next(node, 0xD)) {
        numobj.Count++;
    }
    data->write(reinterpret_cast<const char*>(&numobj), sizeof(numobj));
    if (numobj.Count > 0) {
        for (node = gBucketMan.first(0xD); node; node = gBucketMan.next(node, 0xD)) {
            // Slot 11 gives the instance a controller node drives; its id is at 0xC0.
            const char* instance =
                reinterpret_cast<const char*>(static_cast<cBxTypeObjNode*>(node)->func_00186CC0());
            data->write(instance + 0xC0, 4);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", restoreDeadBucket__7cReplayP14cBxReplayFrame);
#ifdef SKIP_ASM
void cReplay::restoreDeadBucket(cBxReplayFrame* data)
{
    tNumObj numobj;
    data->read(reinterpret_cast<char*>(&numobj), sizeof(numobj));
    for (int i = 0; i < numobj.Count; i++) {
        tInstanceId id;
        data->read(reinterpret_cast<char*>(&id), sizeof(id));
        new (D_002B5090, 0x40000000) cDeadNode(func_002237F8(&D_00299CC8, id), 0);
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00194DE8__7cReplayi);
#ifdef SKIP_ASM
// 94%: register use differs
// Plays the replay on by one frame; when asked, first restores the frame the playback starts from.
void cReplay::func_00194DE8(int restart)
{
    ASSERT(static_cast<unsigned int>(Unknown1C) < 4);
    if (restart) {
        if (Unknown3928) {
            Unknown0C = Unknown3928->func_0019A540();
        } else {
            Unknown0C = func_00195330(Unknown2C);
        }
        Unknown2C = Unknown0C->Unknown38;
        for (int i = 0; i < 4; i++) {
            if (Caches[i]) {
                Caches[i]->moveTo(Unknown2C);
            }
        }
        restoreFrame(Unknown0C);
        D_002852F8.getGame()->Unknown38->func_001A32C8(7, -1);
        D_002852F8.getGame()->Unknown38->func_001A32C8(4, -1);
        D_002852F8.getGame()->Unknown1C->func_00101488();
        if (AutoReplay && Unknown3928) {
            int player = Unknown38E0.func_0019A3C0()->Unknown10;
            ASSERT(static_cast<unsigned int>(player) < 4);
            cBoarder* rider = replayViewRider(D_002852F8.getGame(), player);
            float camera[4];
            int mode;
            func_0015FAE0(&camera[0], &camera[1], &camera[2], &camera[3], &mode);
            func_0015FBA0(camera[0], camera[1], camera[2], camera[3], replayRiderIndex(rider), 0);
            func_0015F830(7);
        } else {
            Unknown50[Unknown1C].func_0019A240(Unknown2C);
            func_00195188();
        }
        if (Unknown3928) {
            func_0015C970();
        }
        D_002852F8.getGame()->PostAI->func_001032D0();
        return;
    }
    if (Unknown2C >= Unknown28) {
        if (AutoReplay) {
            Unknown3928 = 0;
            func_001939F8();
            Unknown2C = 0;
            func_00194DE8(1);
        } else {
            Unknown2C = Unknown28;
            State = 3;
        }
        return;
    }
    if (Unknown3928 && Unknown2C >= Unknown3928->func_0019A400()) {
        if (!Unknown3928->func_0019A428()) {
            if (AutoReplay) {
                cGame* game = D_002852F8.getGame();
                Unknown1C = game->Unknown68;
                if (Unknown1C < 0) {
                    Unknown1C = 0;
                }
                Unknown3928 = 0;
                func_001939F8();
                Unknown2C = 0;
                func_00194DE8(1);
                cBoarder* rider = replayViewRider(D_002852F8.getGame(), Unknown1C);
                float camera[4];
                int mode;
                func_0015FAE0(&camera[0], &camera[1], &camera[2], &camera[3], &mode);
                func_0015FBA0(camera[0], camera[1], camera[2], camera[3], replayRiderIndex(rider), 0);
            } else {
                State = 3;
            }
            return;
        }
        func_001939F8();
        func_00194DE8(1);
    }
    if (Unknown50[Unknown1C].func_0019A2A8(Unknown2C)) {
        func_00195188();
    }
    if (Unknown2C % Unknown30 == 0) {
        D_002852F8.getGame()->PostAI->func_001032D0();
    } else if (Unknown2C % 10 == 0) {
        D_002852F8.getGame()->Unknown30->func_00132490();
        D_002852F8.getGame()->Unknown30->func_00132A98();
    }
    Unknown2C++;
}
#endif

INCLUDE_ASM("replay/replay", func_00195188__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00195188()
{
    ASSERT(static_cast<unsigned int>(Unknown1C) < 4);
    Unknown50[Unknown1C].func_0019A348();
}
#endif

INCLUDE_ASM("replay/replay", func_001951A8__7cReplayUi);
#ifdef SKIP_ASM
int cReplay::func_001951A8(unsigned int tick)
{
    ASSERT(static_cast<unsigned int>(Unknown1C) < 4);
    return Unknown50[Unknown1C].func_00199CE8(tick);
}
#endif

INCLUDE_ASM("replay/replay", func_001951E0__7cReplayUi);
#ifdef SKIP_ASM
void cReplay::func_001951E0(unsigned int tick)
{
    ASSERT(static_cast<unsigned int>(Unknown1C) < 4);
    Unknown50[Unknown1C].func_0019A018(tick);
}
#endif

INCLUDE_ASM("replay/replay", func_00195200__7cReplay);
#ifdef SKIP_ASM
int cReplay::func_00195200()
{
    ASSERT(static_cast<unsigned int>(Unknown1C) < 4);
    return Unknown50[Unknown1C].func_0019A140();
}
#endif

INCLUDE_ASM("replay/replay", func_00195238__7cReplayi);
#ifdef SKIP_ASM
int cReplay::func_00195238(int arg)
{
    ASSERT(static_cast<unsigned int>(Unknown1C) < 4);
    if (Unknown50[Unknown1C].func_0019A168(arg)) {
        if (Unknown50[Unknown1C].func_0019A2A8(arg)) {
            func_00195188();
        }
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_001952C8__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_001952C8()
{
    for (int i = 0; i < 4; i++) {
        Unknown50[i].func_00199CA0();
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00195308__7cReplayi);
#ifdef SKIP_ASM
cReplayFrame* cReplay::func_00195308(int index)
{
    cReplayFrame* frame = Unknown00;
    while (index && frame) {
        frame = frame->Next;
        index--;
    }
    return frame;
}
#endif

INCLUDE_ASM("replay/replay", func_00195330__7cReplayUi);
#ifdef SKIP_ASM
cReplayFrame* cReplay::func_00195330(unsigned int ticks)
{
    cReplayFrame* p;
    for (p = Unknown00; p->Next; p = p->Next) {
        if (p->Unknown38 == ticks) {
            if (!p->Unknown30 || func_001954C8(Unknown1C, p)) {
                break;
            }
        }
        if (p->Unknown38 < ticks && ticks < p->Next->Unknown38) {
            if (!p->Unknown30 || func_001954C8(Unknown1C, p)) {
                break;
            }
        }
    }
    return p;
}
#endif

INCLUDE_ASM("replay/replay", func_001953E8__7cReplayUi);
#ifdef SKIP_ASM
cReplayFrame* cReplay::func_001953E8(unsigned int ticks)
{
    cReplayFrame* found = func_00195330(ticks);
    cReplayFrame* p = found->Next;
    while (p) {
        if (!p->Unknown30 || func_001954C8(Unknown1C, p)) {
            break;
        }
        p = p->Next;
    }
    return p ? p : found;
}
#endif

INCLUDE_ASM("replay/replay", func_00195458__7cReplayUi);
#ifdef SKIP_ASM
cReplayFrame* cReplay::func_00195458(unsigned int ticks)
{
    cReplayFrame* found = func_00195330(ticks);
    cReplayFrame* p = found->Prev;
    while (p) {
        if (!p->Unknown30 || func_001954C8(Unknown1C, p)) {
            break;
        }
        p = p->Prev;
    }
    return p ? p : found;
}
#endif

INCLUDE_ASM("replay/replay", func_001954C8__7cReplayiP12cReplayFrame);
#ifdef SKIP_ASM
// 86.4%: SSX Tricky's source, not yet checked against this game's assembly.
int cReplay::func_001954C8(int player, cReplayFrame* frame)
{
    for (int i = 0; i < Unknown394C[player]; i++) {
        if (Unknown3E68[player][i]->Unknown00 == frame) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00195520__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
int cReplay::func_00195520(cReplayFrame* frame)
{
    int index = 0;
    for (cReplayFrame* p = Unknown00; p; p = p->Next) {
        if (p == frame) {
            return index;
        }
        index++;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00195550__7cReplay);
#ifdef SKIP_ASM
int cReplay::func_00195550()
{
    if (!Unknown08) {
        return 0;
    }
    int count = 0;
    for (cReplayFrame* p = Unknown00; p; p = p->Next) {
        count++;
    }
    return count;
}
#endif

INCLUDE_ASM("replay/replay", func_00195598__7cReplay);
#ifdef SKIP_ASM
int cReplay::func_00195598()
{
    if (!Unknown08) {
        return 0;
    }
    int count = 0;
    for (cReplayFrame* p = Unknown00; p; p = p->Next) {
        if (p != Unknown14) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("replay/replay", func_001955E0__7cReplay);
#ifdef SKIP_ASM
int cReplay::func_001955E0()
{
    if (!Unknown08) {
        return 0;
    }
    int index = 0;
    for (cReplayFrame* p = Unknown00; p && p != Unknown08; p = p->Next) {
        index++;
    }
    return index;
}
#endif

INCLUDE_ASM("replay/replay", func_00195628__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00195628()
{
    if (Unknown3928) {
        Unknown0C = Unknown3928->func_0019A540();
    } else {
        Unknown0C = func_00195330(Unknown2C);
    }
    Unknown2C = Unknown0C->Unknown38;
    for (int i = 0; i < 4; i++) {
        cReplayCache*& cache = Caches[i];
        if (cache) {
            cache->moveTo(Unknown2C);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001956B8__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_001956B8()
{
    if (!Unknown3928) {
        cReplayFrame* frame = func_001953E8(Unknown2C);
        Unknown0C = frame;
        Unknown2C = frame->Unknown38;
        func_00195628();
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00195708__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00195708()
{
    if (!Unknown3928) {
        cReplayFrame* frame = func_00195458(Unknown2C);
        Unknown0C = frame;
        Unknown2C = frame->Unknown38;
        func_00195628();
    }
}
#endif

INCLUDE_ASM("replay/replay", endReplay__7cReplay);
#ifdef SKIP_ASM
void cReplay::endReplay()
{
    if (!EndReplay && !Loaded) {
        ASSERT(Unknown14);
        func_00196720();
    }
    EndReplay = 1;
}
#endif

INCLUDE_ASM("replay/replay", startRace__7cReplay);
#ifdef SKIP_ASM
void cReplay::startRace()
{
    if (State == 10) {
        State = 11;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001957C8__7cReplay);
#ifdef SKIP_ASM
// 98%: register use differs; func_0015F700 is passed a second value retail leaves unset
// The replay's step, once a frame.
void cReplay::func_001957C8()
{
    if (D_002852F8.getGame()->func_00187D68()) {
        return;
    }
    if (ShowError > 0) {
        ShowError--;
    }
    int asked = Unknown20;
    Unknown40 = 0;
    if (asked == 7) {
        State = 3;
    }
    switch (State) {
    case 12:
        gBucketMan.purgeBucket(3);
        gBucketMan.purgeBucket(0xD);
        gBucketMan.purgeBucket(4);
        D_002852F8.getGame()->Unknown14->func_00104050();
        func_00104210(D_002852F8.getGame()->Unknown14);
        func_001952C8();
        State = 12;
        break;
    case 0:
    case 13:
        State = 0;
        Unknown14 = 0;
        if (EndReplay) {
            if (Loaded) {
                break;
            }
            func_00193C38(0, Unknown24, 1);
            State = 13;
        } else {
            if (Unknown24 % Unknown30 == 0) {
                func_00193C38(0, Unknown24, 0);
            } else if (Unknown24 % 10 == 0 && !func_00195D60()) {
                D_002852F8.getGame()->Unknown30->func_00132490();
                D_002852F8.getGame()->Unknown30->func_00132A98();
            }
            if (!ReplayError) {
                Unknown28++;
            }
            Unknown24++;
        }
        break;
    case 3:
        func_00196768();
        func_00195B78();
        break;
    case 2:
        if (Unknown2C % Unknown30 != 0 && Unknown2C % 10 == 0) {
            State = func_001965B8() ? 1 : 3;
        }
        func_00195B78();
        break;
    case 9: {
        ASSERT(Loaded || EndReplay);
        reinterpret_cast<cUnknown18A0E0*>(&Unknown38E0)->func_0018A0E0();
        int player = D_002852F8.getGame()->Unknown68;
        if (player < 0) {
            Unknown1C = 0;
        } else {
            Unknown1C = player;
        }
        int count = 0;
        cUnknown193118** record = &Unknown392C[Unknown1C];
        if (*record) {
            for (int j = 0; j < 3; j++) {
                if ((*record)->Unknown0C[j]) {
                    Unknown38E0.func_0019A558((*record)->Unknown0C[j]);
                    count++;
                }
            }
        }
        for (int i = 0; i < 4; i++) {
            if (i != Unknown1C) {
                cUnknown193118** other = &Unknown392C[i];
                if (*other) {
                    for (int j = 0; j < 3; j++) {
                        if ((*other)->Unknown0C[j]) {
                            Unknown38E0.func_0019A558((*other)->Unknown0C[j]);
                            count++;
                        }
                    }
                }
            }
        }
        func_001952C8();
        func_0015F700(1, Unknown1C);
        if (count > 0) {
            func_00195F68(0, &Unknown38E0);
        } else {
            func_00195F68(0, 0);
        }
        AutoReplay = 1;
        State = 1;
        break;
    }
    case 8:
        func_00195B78();
        State = 3;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        State = 3;
        break;
    case 1:
        func_00195B78();
        break;
    case 10:
    case 11:
        break;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00195B78__7cReplay);
#ifdef SKIP_ASM
// Carries out the command given in Unknown20, or plays the next tick.
void cReplay::func_00195B78()
{
    switch (Unknown20) {
    case 9:
    case 10:
        func_001939F8();
        func_00194DE8(1);
        State = 5;
        break;
    case 1:
        Unknown3928 = 0;
        func_001939F8();
        func_00194DE8(1);
        if (Unknown2C) {
            State = 5;
        } else {
            State = 6;
        }
        func_0015C970();
        break;
    case 2:
        Unknown3928 = 0;
        func_00193A88();
        func_00194DE8(1);
        if (Unknown2C) {
            State = 5;
        } else {
            State = 6;
        }
        func_0015C970();
        break;
    case 3: {
        Unknown3928 = 0;
        cReplayFrame* frame = func_00195330(Unknown2C);
        Unknown0C = frame;
        if (Unknown2C == frame->Unknown38) {
            func_00195708();
        } else if (frame->Next && frame->Next->Unknown38 == Unknown2C) {
            func_00195708();
        }
        func_00194DE8(1);
        if (Unknown2C) {
            State = 5;
        } else {
            State = 6;
        }
        func_0015C970();
        break;
    }
    case 4:
        Unknown3928 = 0;
        if (Unknown0C->Next) {
            func_001956B8();
            func_00194DE8(1);
            State = 5;
            func_0015C970();
        }
        break;
    case 5:
        Unknown3928 = 0;
        func_00194DE8(0);
        State = 4;
        break;
    case 7:
        State = 3;
        break;
    case 6:
        if (State == 3) {
            State = 1;
        } else {
            State = 3;
        }
        break;
    case 8:
        State = 2;
        break;
    default:
        if (State != 3) {
            Unknown40 = 1;
            func_00194DE8(0);
        }
        break;
    }
    Unknown20 = 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00195D60__7cReplay);
#ifdef SKIP_ASM
// Starts marking the highlight a player's record asks for; whether one did.
int cReplay::func_00195D60()
{
    ASSERT(State);
    ASSERT(Unknown24 % Unknown30);
    ASSERT(Unknown24 % 10);
    for (int i = 0; i < 4; i++) {
        if (Unknown392C[i] && Unknown392C[i]->func_00198208()) {
            cReplayFrame* frame = func_00193C38(1, Unknown24, 0);
            Unknown392C[i]->func_001983E8(frame);
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00195E20__7cReplayi);
#ifdef SKIP_ASM
// Makes the record of a player in the first free place, or gives 0 when all four are taken.
cUnknown193118* cReplay::func_00195E20(int player)
{
    for (int i = 0; i < 4; i++) {
        if (Unknown392C[i] == 0) {
            Unknown392C[i] = new ("PlayerSnapShot", 0x08000000) cUnknown193118(player);
            return Unknown392C[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00195EC8__7cReplayP14cUnknown193118);
#ifdef SKIP_ASM
void cReplay::func_00195EC8(cUnknown193118* player)
{
    int i = 0;
    cUnknown193118** p = Unknown392C;
    do {
        if (*p == player) {
            if (*p) {
                delete *p;
            }
            *p = 0;
            break;
        }
        i++;
        p++;
    } while (i < 4);
}
#endif

INCLUDE_ASM("replay/replay", func_00195F20__7cReplayP14cUnknown195440);
#ifdef SKIP_ASM
void cReplay::func_00195F20(cUnknown195440* arg)
{
    Unknown3928 = arg;
    if (arg) {
        func_001939F8();
        func_00194DE8(1);
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00195F68__7cReplayiP14cUnknown195440);
#ifdef SKIP_ASM
// Starts an instant replay, of the whole run or of the slots listed.
void cReplay::func_00195F68(int unused, cUnknown195440* list)
{
    func_00196720();
    if (!Loaded && !Unknown14) {
        Unknown14 = func_00193C38(1, Unknown24, 1);
    }
    Unknown3928 = list;
    Unknown20 = 0;
    AutoReplay = 0;
    State = 7;
    func_001939F8();
    func_00194DE8(1);
}
#endif

INCLUDE_ASM("replay/replay", func_00195FF0__7cReplay);
#ifdef SKIP_ASM
// 85.0%: SSX Tricky's source, not yet checked against this game's assembly.
void cReplay::func_00195FF0()
{
    if (AutoReplay) {
        Unknown1C = 0;
        func_0015F700(0, 0);
    }
    AutoReplay = 0;
    func_00196720();
    if (!Loaded) {
        ASSERT(State != 0xD);
        Unknown3928 = 0;
        restoreFrame(Unknown14);
        if (EndReplay) {
            D_002852F8.getGame()->PostAI->func_001032D0();
            State = 13;
        } else {
            freeReplayFrame(Unknown14);
            Unknown14 = 0;
            D_002852F8.getGame()->PostAI->func_001032D0();
            State = 0;
        }
    } else {
        ASSERT(Unknown14);
    }
}
#endif

INCLUDE_ASM("replay/replay", addCache__7cReplay);
#ifdef SKIP_ASM
cReplayCache* cReplay::addCache()
{
    for (int i = 0; i < 4; i++) {
        if (Caches[i] == 0) {
            Caches[i] = new ("ReplayCache", 0x08000000) cReplayCache;
            return Caches[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", removeCache__7cReplayP12cReplayCache);
#ifdef SKIP_ASM
void cReplay::removeCache(cReplayCache* cache)
{
    int i = 0;
    cReplayCache** p = Caches;
    do {
        if (*p == cache) {
            if (*p) {
                delete *p;
            }
            *p = 0;
            break;
        }
        i++;
        p++;
    } while (i < 4);
}
#endif

INCLUDE_ASM("replay/replay", func_00196198__7cReplayP14cUnknown1956B0);
#ifdef SKIP_ASM
// 78.4%: SSX Tricky's source, not yet checked against this game's assembly.
void cReplay::func_00196198(cUnknown1956B0* info)
{
    info->func_0019A6A8();
    info->FrameCount = func_00195550();
    info->Unknown04 = Unknown28;
    int i = 0;
    for (cReplayFrame* p = Unknown00; p; p = p->Next) {
        if (!p->Unknown30 || p == Unknown14) {
            info->FrameTicks[i] = p->getFrameStartTick();
        }
        i++;
    }
    info->SlotCount = 0;
    for (int j = 0; j < Unknown394C[Unknown1C]; j++) {
        info->Slots[info->SlotCount++] = Unknown3E68[Unknown1C][j];
    }
    info->Unknown74 = &Unknown50[Unknown1C];
}
#endif

INCLUDE_ASM("replay/replay", func_001962B0__7cReplayUii);
#ifdef SKIP_ASM
// 91%: register use differs
// Takes a free slot for the player and puts it in tick order; 0 when the player holds sixteen already.
cUnknown193A78* cReplay::func_001962B0(unsigned int tick, int player)
{
    ASSERT(static_cast<unsigned int>(player) < 4);
    if (Unknown394C[player] >= 16) {
        return 0;
    }
    for (int i = 0; i < Unknown394C[player]; i++) {
        if (Unknown3E68[player][i]->Unknown00->Unknown38 >= tick) {
            cUnknown193A78* slot = Unknown3964;
            slot->Unknown10 = player;
            slot->Unknown04 = 0;
            Unknown3964 = slot->Unknown0C;
            slot->Unknown08 = 0.0f;
            slot->Unknown00 = 0;
            slot->Unknown0C = 0;
            for (int j = Unknown394C[player] - 1; j >= i; j--) {
                Unknown3E68[player][j + 1] = Unknown3E68[player][j];
            }
            Unknown3E68[player][i] = slot;
            Unknown394C[player]++;
            return slot;
        }
    }
    cUnknown193A78* slot = Unknown3964;
    slot->Unknown10 = player;
    slot->Unknown04 = 0;
    Unknown3964 = slot->Unknown0C;
    slot->Unknown0C = 0;
    Unknown3E68[player][Unknown394C[player]++] = slot;
    slot->Unknown08 = 0.0f;
    slot->Unknown00 = 0;
    return slot;
}
#endif

INCLUDE_ASM("replay/replay", func_001963E0__7cReplayiP14cUnknown193A78);
#ifdef SKIP_ASM
// Gives a player's slot back to the free ones.
void cReplay::func_001963E0(int player, cUnknown193A78* slot)
{
    for (int i = 0; i < Unknown394C[player]; i++) {
        if (slot == Unknown3E68[player][i]) {
            slot->Unknown0C = Unknown3964;
            Unknown3964 = slot;
            for (int j = i; j < Unknown394C[player] - 1; j++) {
                Unknown3E68[player][j] = Unknown3E68[player][j + 1];
            }
            Unknown394C[player]--;
            return;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001964A8__7cReplayiUi);
#ifdef SKIP_ASM
cUnknown193A78* cReplay::func_001964A8(int player, unsigned int ticks)
{
    for (int i = 0; i < Unknown394C[player]; i++) {
        cUnknown193A78* slot = Unknown3E68[player][i];
        if (slot->Unknown00->Unknown38 == ticks) {
            return slot;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00196500__7cReplay);
#ifdef SKIP_ASM
// Whether the current tick can go into a slot: -1 at the end, 1 inside one the player holds, else whether a slot
// is left.
int cReplay::func_00196500()
{
    if (Unknown2C == Unknown28) {
        return -1;
    }
    ASSERT(static_cast<unsigned int>(Unknown1C) < 4);
    int i;
    for (i = 0; i < Unknown394C[Unknown1C]; i++) {
        int ticks = Unknown2C - Unknown3E68[Unknown1C][i]->Unknown00->Unknown38;
        if (ticks >= 0 && ticks <= Unknown3E68[Unknown1C][i]->Unknown04) {
            break;
        }
    }
    if (i < Unknown394C[Unknown1C]) {
        return 1;
    }
    return Unknown394C[Unknown1C] < 16;
}
#endif

INCLUDE_ASM("replay/replay", func_001965B8__7cReplay);
#ifdef SKIP_ASM
// 68%: register use differs
// Starts keeping a slot for the player being watched, from the current tick; whether it did.
int cReplay::func_001965B8()
{
    if (Unknown395C) {
        return 0;
    }
    if (Unknown2C == Unknown28) {
        return 0;
    }
    int player = Unknown1C;
    ASSERT(static_cast<unsigned int>(player) < 4);
    int i;
    for (i = 0; i < Unknown394C[player]; i++) {
        cUnknown193A78* slot = Unknown3E68[player][i];
        int ticks = Unknown2C - slot->Unknown00->Unknown38;
        if (ticks >= 0 && slot->Unknown04 + 11 >= ticks) {
            break;
        }
    }
    if (i < Unknown394C[player]) {
        Unknown3960 = Unknown2C;
        Unknown395C = Unknown3E68[player][i];
        Unknown395C->Unknown04 = Unknown2C - Unknown395C->Unknown00->Unknown38;
        return 1;
    }
    cUnknown193A78* slot = func_001962B0(Unknown2C, Unknown1C);
    if (slot) {
        Unknown395C = slot;
        Unknown3960 = Unknown2C;
        cReplayFrame* frame = func_00193C38(1, Unknown2C, 0);
        slot->Unknown04 = 0;
        slot->Unknown00 = frame;
        slot->Unknown08 = 0.0f;
        slot->Unknown10 = Unknown1C;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00196720__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00196720()
{
    for (int i = 0; i < 4; i++) {
        cUnknown193118*& player = Unknown392C[i];
        if (player) {
            player->func_001982B8();
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00196768__7cReplay);
#ifdef SKIP_ASM
// 95%: register use differs
// Ends the slot being recorded, taking in the later slots it now covers.
void cReplay::func_00196768()
{
    if (Unknown395C) {
        int player = Unknown395C->Unknown10;
        ASSERT(static_cast<unsigned int>(player) < 4);
        ASSERT(Unknown2C >= Unknown3960);
        Unknown395C->Unknown04 += Unknown2C - Unknown3960;
        unsigned int start = Unknown395C->Unknown00->Unknown38;
        unsigned int end = Unknown2C;
        for (int i = 0; i < Unknown394C[player]; i++) {
            cUnknown193A78* other = Unknown3E68[player][i];
            if (other != Unknown395C) {
                unsigned int tick = other->Unknown00->Unknown38;
                if (tick >= start && tick < end) {
                    int over = other->Unknown04 - static_cast<int>(end - tick);
                    if (over > 0) {
                        Unknown395C->Unknown04 += over;
                    }
                    Unknown392C[player]->func_00198598(Unknown3E68[player][i]);
                    Unknown3E68[player][i]->func_001987D0();
                    func_001963E0(player, Unknown3E68[player][i]);
                    i--;
                }
            }
        }
    }
    Unknown395C = 0;
}
#endif

INCLUDE_ASM("replay/replay", func_001968C0__7cReplay);
#ifdef SKIP_ASM
// 90%: register use differs
// Gives up the slot that covers the current tick; whether there was one.
int cReplay::func_001968C0()
{
    ASSERT(static_cast<unsigned int>(Unknown1C) < 4);
    for (int i = 0; i < Unknown394C[Unknown1C]; i++) {
        cUnknown193A78* slot = Unknown3E68[Unknown1C][i];
        int ticks = Unknown2C - slot->Unknown00->Unknown38;
        if (slot->Unknown04 >= ticks) {
            Unknown392C[Unknown1C]->func_00198598(slot);
            Unknown3E68[Unknown1C][i]->func_001987D0();
            func_001963E0(Unknown1C, Unknown3E68[Unknown1C][i]);
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", __12cReplayCache);
#ifdef SKIP_ASM
cReplayCache::cReplayCache()
{
    reset();
}
#endif

INCLUDE_ASM("replay/replay", _$_12cReplayCache);
#ifdef SKIP_ASM
cReplayCache::~cReplayCache()
{
    func_00196A80(this);
}
#endif

INCLUDE_ASM("replay/replay", reset__12cReplayCache);
#ifdef SKIP_ASM
void cReplayCache::reset()
{
    Current = 0;
    RecordCursor = 0;
    PlaybackBlock = 0;
    PlaybackCursor = 0;
    PlaybackLeft = 0;
    Last = 0;
    First = 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00196A58);
#ifdef SKIP_ASM
extern "C" void func_00196A58(cReplayCache* cache)
{
    func_00196A80(cache);
    cache->reset();
}
#endif

INCLUDE_ASM("replay/replay", func_00196A80);
#ifdef SKIP_ASM
extern "C" void func_00196A80(cReplayCache* cache)
{
    tReplayCmdBlock* block;
    while ((block = cache->First) != 0) {
        cache->First = block->Next;
        delete reinterpret_cast<cUnknown193A78*>(block);
    }
    cache->Last = 0;
    cache->First = 0;
}
#endif

INCLUDE_ASM("replay/replay", moveTo__12cReplayCacheUi);
#ifdef SKIP_ASM
bool cReplayCache::moveTo(unsigned int ticks)
{
    tReplayCmdBlock* block;
    int count = 0;
    unsigned int total = 0;
    for (block = First; block; block = block->Next) {
        int i;
        for (i = 0; i < 200 && count < RecordCursor; i++, count++) {
            total += block->Counts[i];
            if (ticks < total) {
                break;
            }
        }
        if (i < 200) {
            break;
        }
    }
    if (!block || count >= RecordCursor) {
        return false;
    }
    PlaybackLeft = total - ticks;
    PlaybackCursor = count;
    PlaybackBlock = block;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", updateControlCmd__12cReplayCacheR11tControlCmd);
#ifdef SKIP_ASM
bool cReplayCache::updateControlCmd(tControlCmd& cmd)
{
    bool ret = false;
    switch (D_002852F8.getGame()->Unknown40->State) {
    case 0:
        if (D_002852F8.getGame()->Unknown40->EndReplay || D_002852F8.getGame()->Unknown40->Loaded
            || D_002852F8.getGame()->Unknown40->ReplayError) {
            break;
        }
        addControlCmd(cmd);
        ret = true;
    case 3:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    case 1:
    case 2:
    case 4:
        ret = getControlCmd(cmd);
        break;
    }
    return ret;
}
#endif

INCLUDE_ASM("replay/replay", func_00196C30);
#ifdef SKIP_ASM
// Descriptive name: marks the replay as failed for want of room.
static inline void replayFull(cReplay* replay)
{
    replay->ReplayError = true;
    replay->ShowError = 0xB4;
}

// A new block that carries the command on, or 0 (and the replay marked as failed) with the pool used up.
extern "C" tReplayCmdBlock* func_00196C30(cReplayCache* cache, const tControlCmd& cmd)
{
    tReplayCmdBlock* block = func_00197190(
        static_cast<tReplayCmdBlock*>(operator new(sizeof(tReplayCmdBlock), D_002B5168, 0x28000000)), cache, &cmd);
    if (!block) {
        replayFull(D_002852F8.getGame()->Unknown40);
    }
    return block;
}
#endif

INCLUDE_ASM("replay/replay", func_00196CE0);
#ifdef SKIP_ASM
// An empty block at the end of the cache.
extern "C" tReplayCmdBlock* func_00196CE0(cReplayCache* cache)
{
    return func_001971D8(
        static_cast<tReplayCmdBlock*>(operator new(sizeof(tReplayCmdBlock), D_002B5168, 0x8000000)), cache);
}
#endif

INCLUDE_ASM("replay/replay", func_00196D58);
#ifdef SKIP_ASM
extern "C" void func_00196D58(cReplayCache* cache, const tControlCmd& cmd)
{
    int index = cache->RecordCursor % 200;
    if ((cache->RecordCursor - 1) % 200 == 199) {
        if (cache->RecordCursor >= 0x6338) {
            replayFull(D_002852F8.getGame()->Unknown40);
            return;
        }
        tReplayCmdBlock* block = func_00196C30(cache, cmd);
        if (!block) {
            return;
        }
        cache->Current = block;
    } else {
        cache->Current->Counts[index] = 1;
        cache->Current->Commands[index] = cmd;
    }
    cache->RecordCursor++;
}
#endif

INCLUDE_ASM("replay/replay", addControlCmd__12cReplayCacheRC11tControlCmd);
#ifdef SKIP_ASM
// Descriptive name: the command is one word.
// 82.28%: the compare of the two commands is laid out differently
static inline bool differ(const tControlCmd& a, const tControlCmd& b)
{
    for (int i = 0; i < 1; i++) {
        if (reinterpret_cast<const int*>(&a)[i] != reinterpret_cast<const int*>(&b)[i]) {
            return true;
        }
    }
    return false;
}

bool cReplayCache::addControlCmd(const tControlCmd& cmd)
{
    if (RecordCursor > 0) {
        int index = (RecordCursor - 1) % 200;
        if (!differ(cmd, Current->Commands[index]) && Current->Counts[index] < 0xFF) {
            Current->Counts[index]++;
        } else {
            func_00196D58(this, cmd);
        }
        return true;
    }
    ASSERT(First == 0);
    tReplayCmdBlock* block = func_00196C30(this, cmd);
    if (block) {
        Current = block;
        RecordCursor = 1;
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("replay/replay", getControlCmd__12cReplayCacheR11tControlCmd);
#ifdef SKIP_ASM
bool cReplayCache::getControlCmd(tControlCmd& cmd)
{
    MEM_fill(&cmd, 0, 4);
    if (PlaybackCursor >= RecordCursor) {
        return false;
    }
    int index = PlaybackCursor % 200;
    if (PlaybackLeft <= 0) {
        PlaybackLeft = PlaybackBlock->Counts[index];
    }
    cmd = PlaybackBlock->Commands[index];
    if (--PlaybackLeft <= 0) {
        PlaybackCursor++;
        if (PlaybackCursor % 200 == 0) {
            PlaybackBlock = PlaybackBlock->Next;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("replay/replay", func_00196FE8);
#ifdef SKIP_ASM
extern "C" void func_00196FE8(cReplayCache* self, tReplayCmdBlock* block)
{
    if (self->Last) {
        self->Last->Next = block;
        self->Last = block;
    } else {
        self->Last = block;
        self->First = block;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00197008);
#ifdef SKIP_ASM
// The bytes the cache takes when saved: a header and a thousand for each block.
extern "C" int func_00197008(const cReplayCache* cache)
{
    int size = 0x10;
    for (tReplayCmdBlock* block = cache->First; block; block = block->Next) {
        size += 0x3E8;
    }
    return size;
}
#endif

INCLUDE_ASM("replay/replay", func_00197040);
#ifdef SKIP_ASM
// 97.31%: the loop's counter and block pointer are in each other's registers
extern "C" bool func_00197040(cReplayCache* cache, char** data)
{
    int header[4];
    MEM_copy(header, *data, sizeof(header));
    *data += sizeof(header);
    ASSERT(header[0] == 0x11111112);
    cache->RecordCursor = header[1];
    int i;
    for (i = 0; i < header[2]; i++) {
        tReplayCmdBlock* block = func_00196CE0(cache);
        MEM_copy(block->Commands, *data, 0x3E8);
        *data += 0x3E8;
        if (i == header[3]) {
            cache->Current = block;
        }
    }
    ASSERT(cache->Current);
    return true;
}
#endif

INCLUDE_ASM("replay/replay", func_00197110);
#ifdef SKIP_ASM
extern "C" int func_00197110(const cReplayCache* cache)
{
    int count = 0;
    for (tReplayCmdBlock* block = cache->First; block; block = block->Next) {
        count++;
    }
    return count;
}
#endif

INCLUDE_ASM("replay/replay", func_00197148);
#ifdef SKIP_ASM
// The number of the block being recorded into, or -1.
extern "C" int func_00197148(const cReplayCache* cache)
{
    int result = -1;
    int index = 0;
    for (tReplayCmdBlock* block = cache->First; block; block = block->Next, index++) {
        if (block == cache->Current) {
            result = index;
            break;
        }
    }
    ASSERT(result != -1);
    return result;
}
#endif

INCLUDE_ASM("replay/replay", func_00197190);
#ifdef SKIP_ASM
extern "C" tReplayCmdBlock* func_00197190(tReplayCmdBlock* block, cReplayCache* cache, const tControlCmd* cmd)
{
    if (block) {
        block->Next = 0;
        block->Counts[0] = 1;
        block->Commands[0] = *cmd;
        func_00196FE8(cache, block);
    }
    return block;
}
#endif

INCLUDE_ASM("replay/replay", func_001971D8);
#ifdef SKIP_ASM
extern "C" tReplayCmdBlock* func_001971D8(tReplayCmdBlock* block, cReplayCache* cache)
{
    if (block) {
        block->Next = 0;
        block->Counts[0] = 0;
        *reinterpret_cast<int*>(&block->Commands[0]) = 0;
        func_00196FE8(cache, block);
    }
    return block;
}
#endif

INCLUDE_ASM("replay/replay", func_00197218__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::func_00197218()
{
    Block = 0;
    WriteBlock = 0;
    WriteData = 0;
    ReadBlock = 0;
    ReadData = 0;
    Size = 0;
    Cursor18.Block = 0;
    Cursor18.Data = 0;
    Cursor20.Block = 0;
    Cursor20.Data = 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00197248__14cBxReplayFrame);
#ifdef SKIP_ASM
// A new block. When the replay's pool is full, the oldest frame that can go is freed first.
tReplayFrameBlock* cBxReplayFrame::func_00197248()
{
    tReplayFrameBlock* block = new ("ReplayBlock", 0x28000000) tReplayFrameBlock;
    if (block == 0) {
        D_002852F8.getGame()->Unknown40->freeOneReplayFrame();
        block = new ("ReplayBlock", 0x08000000) tReplayFrameBlock;
    }
    block->Next = 0;
    return block;
}
#endif

INCLUDE_ASM("replay/replay", func_00197320__14cBxReplayFrame);
#ifdef SKIP_ASM
tReplayFrameBlock* cBxReplayFrame::func_00197320()
{
    tReplayFrameBlock* block = new ("ReplayBlock", 0x08000000) tReplayFrameBlock;
    block->Next = 0;
    return block;
}
#endif

INCLUDE_ASM("replay/replay", func_00197388__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::func_00197388()
{
    ReadBlock = Block;
    ReadData = Block->Data;
}
#endif

INCLUDE_ASM("replay/replay", func_001973A0__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::func_001973A0()
{
    if (Block == 0) {
        Block = func_00197248();
    }
    Size = 0;
    WriteBlock = Block;
    WriteData = Block->Data;
}
#endif

INCLUDE_ASM("replay/replay", write__14cBxReplayFramePCci);
#ifdef SKIP_ASM
// 97.7%: written from this game's assembly; the instructions still differ (see check_func.py).
// Appends to the frame, adding blocks as they fill up.
void cBxReplayFrame::write(const char* data, int size)
{
    int room = writeRoom();
    if (room == 0) {
        nextWriteBlock();
        room = 0x3FC;
    }
    if (room >= size) {
        MEM_copy(WriteData, data, size);
        WriteData += size;
        Size += size;
    } else {
        MEM_copy(WriteData, data, room);
        size -= room;
        data += room;
        WriteData += room;
        Size += room;
        while (size >= 0x3FC) {
            nextWriteBlock();
            MEM_copy(WriteData, data, 0x3FC);
            size -= 0x3FC;
            data += 0x3FC;
            WriteData += 0x3FC;
            Size += 0x3FC;
        }
        if (size > 0) {
            nextWriteBlock();
            MEM_copy(WriteData, data, size);
            WriteData += size;
            Size += size;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00197578__14cBxReplayFrameP14cBxReplayFramei);
#ifdef SKIP_ASM
// Copies size bytes from another frame's read cursor.
void cBxReplayFrame::func_00197578(cBxReplayFrame* from, int size)
{
    char buffer[0x400];
    while (size >= 0x400) {
        from->read(buffer, 0x400);
        size -= 0x400;
        write(buffer, 0x400);
    }
    if (size > 0) {
        from->read(buffer, size);
        write(buffer, size);
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00197610__14cBxReplayFramePCci);
#ifdef SKIP_ASM
// 67.7%: written from this game's assembly; the instructions still differ (see check_func.py).
// Writes over what the frame holds from the write cursor on; no blocks are added.
void cBxReplayFrame::func_00197610(const char* data, int size)
{
    int room = writeRoom();
    if (room == 0) {
        WriteBlock = WriteBlock->Next;
        WriteData = WriteBlock->Data;
        room = 0x3FC;
    }
    if (room >= size) {
        MEM_copy(WriteData, data, size);
        WriteData += size;
    } else {
        MEM_copy(WriteData, data, room);
        size -= room;
        data += room;
        WriteData += room;
        while (size >= 0x3FC) {
            WriteBlock = WriteBlock->Next;
            WriteData = WriteBlock->Data;
            MEM_copy(WriteData, data, 0x3FC);
            size -= 0x3FC;
            data += 0x3FC;
            WriteData += 0x3FC;
        }
        if (size > 0) {
            WriteBlock = WriteBlock->Next;
            WriteData = WriteBlock->Data;
            MEM_copy(WriteData, data, size);
            WriteData += size;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00197738__14cBxReplayFramei);
#ifdef SKIP_ASM
// 2.6%: written from this game's assembly; the instructions still differ (see check_func.py).
// Moves the write cursor on by size bytes, adding blocks where there are none.
void cBxReplayFrame::func_00197738(int size)
{
    int room = writeRoom();
    if (room == 0) {
        if (WriteBlock->Next == 0) {
            WriteBlock->Next = func_00197248();
        }
        WriteBlock = WriteBlock->Next;
        WriteData = WriteBlock->Data;
        room = 0x3FC;
    }
    if (room < size) {
        size -= room;
        WriteData += room;
        Size += room;
        while (size >= 0x3FC) {
            if (WriteBlock->Next == 0) {
                WriteBlock->Next = func_00197248();
            }
            size -= 0x3FC;
            Size += 0x3FC;
            WriteBlock = WriteBlock->Next;
            WriteData = reinterpret_cast<char*>(WriteBlock) + 0x400;
        }
        if (size > 0) {
            if (WriteBlock->Next == 0) {
                WriteBlock->Next = func_00197248();
            }
            Size += size;
            WriteBlock = WriteBlock->Next;
            WriteData = WriteBlock->Data + size;
        }
    } else {
        WriteData += size;
        Size += size;
    }
}
#endif

INCLUDE_ASM("replay/replay", read__14cBxReplayFramePci);
#ifdef SKIP_ASM
// 95.1%: written from this game's assembly; the instructions still differ (see check_func.py).
// Reads from the read cursor on, following the chain of blocks.
void cBxReplayFrame::read(char* data, int size)
{
    int room = readRoom();
    if (room == 0) {
        nextReadBlock();
        room = 0x3FC;
    }
    if (room < size) {
        MEM_copy(data, ReadData, room);
        size -= room;
        data += room;
        nextReadBlock();
        while (size >= 0x3FC) {
            ASSERT(ReadBlock != 0);
            MEM_copy(data, ReadData, 0x3FC);
            size -= 0x3FC;
            data += 0x3FC;
            nextReadBlock();
        }
        if (size > 0) {
            ASSERT(ReadBlock != 0);
            MEM_copy(data, ReadData, size);
            ReadData += size;
        }
    } else {
        MEM_copy(data, ReadData, size);
        ReadData += size;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001979A0__14cBxReplayFramePci);
#ifdef SKIP_ASM
// Reads without moving the read cursor.
void cBxReplayFrame::func_001979A0(char* data, int size)
{
    tReplayFrameBlock* readBlock = ReadBlock;
    char* readData = ReadData;
    read(data, size);
    ReadBlock = readBlock;
    ReadData = readData;
}
#endif

INCLUDE_ASM("replay/replay", func_001979E8__14cBxReplayFramei);
#ifdef SKIP_ASM
// 87.9%: written from this game's assembly; the instructions still differ (see check_func.py).
// Moves the read cursor on by size bytes.
void cBxReplayFrame::func_001979E8(int size)
{
    int room = readRoom();
    if (room == 0) {
        nextReadBlock();
        room = 0x3FC;
    }
    if (room < size) {
        size -= room;
        nextReadBlock();
        while (size >= 0x3FC) {
            size -= 0x3FC;
            nextReadBlock();
        }
        if (size > 0) {
            ASSERT(ReadBlock != 0);
            ReadData += size;
        }
    } else {
        ReadData += size;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00197A98__14cBxReplayFrame);
#ifdef SKIP_ASM
// 89.6%: written from this game's assembly; the instructions still differ (see check_func.py).
// The third word of the 12-byte record at the read cursor (a node's type), without moving the cursor.
int cBxReplayFrame::func_00197A98()
{
    int record[3];
    ASSERT(ReadBlock != 0 && ReadData != 0);
    Cursor18.Data = ReadData;
    Cursor18.Block = ReadBlock;
    read(reinterpret_cast<char*>(record), 0xC);
    ASSERT(Cursor18.Block != 0 && Cursor18.Data != 0);
    ReadData = Cursor18.Data;
    ReadBlock = Cursor18.Block;
    return record[2];
}
#endif

INCLUDE_ASM("replay/replay", func_00197B20__14cBxReplayFrame);
#ifdef SKIP_ASM
// The room in the frame's blocks.
int cBxReplayFrame::func_00197B20()
{
    int size = 0;
    for (tReplayFrameBlock* block = Block; block != 0; block = block->Next) {
        size += 0x3FC;
    }
    return size;
}
#endif

INCLUDE_ASM("replay/replay", func_00197B58__14cBxReplayFramePPcPCc);
#ifdef SKIP_ASM
// 95.4%: written from this game's assembly; the instructions still differ (see check_func.py).
// Reads a saved frame's blocks: header is what was saved before them, *data moves past them.
bool cBxReplayFrame::func_00197B58(char** data, const char* header)
{
    tReplayBlocksSave save;
    MEM_copy(&save, header, 0x10);
    ASSERT(save.Marker == 0x11111111);
    for (int i = 0; i < save.Count; i++) {
        tReplayFrameBlock* block = func_00197320();
        if (WriteBlock != 0) {
            WriteBlock->Next = block;
            WriteBlock = block;
        } else {
            WriteBlock = block;
            Block = block;
        }
        MEM_copy(block->Data, *data, 0x3FC);
        *data += 0x3FC;
    }
    Size = save.Size;
    WriteData = reinterpret_cast<char*>(WriteBlock) + (save.Offset + 4);
    func_00197388();
    return true;
}
#endif

INCLUDE_ASM("replay/replay", func_00197C30__FP14cBxReplayFrameT0);
#ifdef SKIP_ASM
// 84.9%: written from this game's assembly; the instructions still differ (see check_func.py).
// Reads the id of a world instance and gives the instance, or 0 for none.
cAIUnknownRefItem* func_00197C30(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    tInstanceId id;
    data->read(reinterpret_cast<char*>(&id), 4);
    tInstanceRecord* instance = 0;
    if (id.Index != 0xFFFF) {
        instance = func_002237F8(&D_00299CC8, id);
    }
    return reinterpret_cast<cAIUnknownRefItem*>(instance);
}
#endif

INCLUDE_ASM("replay/replay", func_00197CA0__FP14cBxReplayFrameP10cBxObjNodeT0);
#ifdef SKIP_ASM
// 86.7%: written from this game's assembly; the instructions still differ (see check_func.py).
// The same for an instance saved with its node: the node drives the instance again if it did when saved.
cAIUnknownRefItem* func_00197CA0(cBxReplayFrame* unused, cBxObjNode* node, cBxReplayFrame* data)
{
    tReplayRefRecord record;
    data->read(reinterpret_cast<char*>(&record), 0xC);
    tInstanceRecord* instance = 0;
    if (record.Id.Index != 0xFFFF) {
        instance = func_002237F8(&D_00299CC8, record.Id);
        ASSERT(instance->m_pActiveNode == 0);
        if (record.Valid) {
            instance->m_pActiveNode = static_cast<cControllerNode*>(node);
            instance->m_iFlags = (instance->m_iFlags & 0xFFFF0000) | record.Flags;
        }
    }
    return reinterpret_cast<cAIUnknownRefItem*>(instance);
}
#endif

INCLUDE_ASM("replay/replay", func_00197D48__FP14cBxReplayFrameT0);
#ifdef SKIP_ASM
char* func_00197D48(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    int offset;
    data->read(reinterpret_cast<char*>(&offset), 4);
    return replayPointerBase() + offset;
}
#endif

INCLUDE_ASM("replay/replay", func_00197D80__FP14cBxReplayFrameT0);
#ifdef SKIP_ASM
char* func_00197D80(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    int offset;
    data->read(reinterpret_cast<char*>(&offset), 4);
    return replayPointerBase() + offset;
}
#endif

INCLUDE_ASM("replay/replay", func_00197DB8__FP14cBxReplayFrameP17cAIUnknownRefItemT0);
#ifdef SKIP_ASM
// Writes the id of a world instance (an index of 0xFFFF for none).
void func_00197DB8(cBxReplayFrame* unused, cAIUnknownRefItem* item, cBxReplayFrame* data)
{
    tInstanceRecord* instance = reinterpret_cast<tInstanceRecord*>(item);
    tInstanceId id;
    if (instance != 0) {
        id = instance->UnknownC0;
    } else {
        id.Index = 0xFFFF;
    }
    data->write(reinterpret_cast<const char*>(&id), 4);
}
#endif

INCLUDE_ASM("replay/replay", func_00197E00__FP14cBxReplayFrameP10cBxObjNodeP17cAIUnknownRefItemT0);
#ifdef SKIP_ASM
// The same with the instance's flags and whether the node drives it.
void func_00197E00(cBxReplayFrame* unused, cBxObjNode* node, cAIUnknownRefItem* item, cBxReplayFrame* data)
{
    tInstanceRecord* instance = reinterpret_cast<tInstanceRecord*>(item);
    tReplayRefRecord record;
    if (instance != 0) {
        record.Id = instance->UnknownC0;
        record.Flags = instance->m_iFlags;
        record.Valid = instance->m_pActiveNode == node;
    } else {
        record.Id.Index = 0xFFFF;
        record.Valid = 0;
        record.Flags = 0;
    }
    data->write(reinterpret_cast<const char*>(&record), 0xC);
}
#endif

INCLUDE_ASM("replay/replay", func_00197E68__FP14cBxReplayFramePcT0);
#ifdef SKIP_ASM
void func_00197E68(cBxReplayFrame* unused, char* pointer, cBxReplayFrame* data)
{
    int offset = pointer - replayPointerBase();
    data->write(reinterpret_cast<const char*>(&offset), 4);
}
#endif

INCLUDE_ASM("replay/replay", func_00197EA0__FP14cBxReplayFramePcT0);
#ifdef SKIP_ASM
void func_00197EA0(cBxReplayFrame* unused, char* pointer, cBxReplayFrame* data)
{
    int offset = pointer - replayPointerBase();
    data->write(reinterpret_cast<const char*>(&offset), 4);
}
#endif

INCLUDE_ASM("replay/replay", func_00197ED8__14cBxReplayFrame);
#ifdef SKIP_ASM
// Frees the frame's blocks.
void cBxReplayFrame::func_00197ED8()
{
    while (Block != 0) {
        tReplayFrameBlock* block = Block;
        Block = block->Next;
        delete block;
    }
    func_00197218();
}
#endif

INCLUDE_ASM("replay/replay", func_00197F28__14cBxReplayFrameP14cBxReplayFrame);
#ifdef SKIP_ASM
// Takes over another frame's blocks and cursors.
void cBxReplayFrame::func_00197F28(cBxReplayFrame* from)
{
    func_00197218();
    Block = from->Block;
    WriteData = from->WriteData;
    WriteBlock = from->WriteBlock;
    ReadBlock = from->ReadBlock;
    ReadData = from->ReadData;
    Size = from->Size;
}
#endif

INCLUDE_ASM("replay/replay", func_00197F88__12cReplayFrame);
#ifdef SKIP_ASM
void cReplayFrame::func_00197F88()
{
    func_0019A6E8();
    func_00197FD8();
}
#endif

INCLUDE_ASM("replay/replay", clearFrame__12cReplayFrame);
#ifdef SKIP_ASM
// Frees the frame's blocks and clears its fields (SSX 3's cReplayFrame::clearFrame).
void cReplayFrame::clearFrame()
{
    func_00197ED8();
    func_00197FD8();
}
#endif

INCLUDE_ASM("replay/replay", func_00197FD8__12cReplayFrame);
#ifdef SKIP_ASM
void cReplayFrame::func_00197FD8()
{
    Unknown38 = 0;
    func_00197218();
    Unknown30 = 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00198008__12cReplayFrame);
#ifdef SKIP_ASM
// The size the frame is saved in.
int cReplayFrame::func_00198008()
{
    return func_00197B20() + 0x1C;
}
#endif

INCLUDE_ASM("replay/replay", loadFrame__12cReplayFramePPc);
#ifdef SKIP_ASM
// Reads a saved frame: its header, then its blocks (SSX 3's loadFrame).
bool cReplayFrame::loadFrame(char** d)
{
    tReplayFrameSave save;
    char* src = *d;
    *d = src + 0x1C;
    MEM_copy(&save, src, 0x1C);
    ASSERT(save.Marker == 0x11111113);
    func_00197B58(d, src + 0xC);
    Unknown38 = save.Tick;
    Unknown30 = save.Unknown0C;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", __14cUnknown193118i);
#ifdef SKIP_ASM
cUnknown193118::cUnknown193118(int player)
{
    ASSERT(player >= 0 && player < 4);
    Unknown04 = player;
    func_00198130();
}
#endif

INCLUDE_ASM("replay/replay", _$_14cUnknown193118);
#ifdef SKIP_ASM
cUnknown193118::~cUnknown193118()
{
    func_00198168();
}
#endif

INCLUDE_ASM("replay/replay", func_00198130__14cUnknown193118);
#ifdef SKIP_ASM
void cUnknown193118::func_00198130()
{
    Unknown00 = 0;
    Unknown08 = 0;
    for (int i = 0; i < 3; i++) {
        Unknown0C[i] = 0;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00198168__14cUnknown193118);
#ifdef SKIP_ASM
// Gives every slot back to the replay.
void cUnknown193118::func_00198168()
{
    func_001982E0();
    for (int i = 0; i < 3; i++) {
        if (Unknown0C[i]) {
            Unknown0C[i]->func_001987D0();
            ASSERT(Unknown04 >= 0 && Unknown04 < 4);
            D_002852F8.getGame()->Unknown40->func_001963E0(Unknown04, Unknown0C[i]);
            Unknown0C[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001981F8__14cUnknown193118);
#ifdef SKIP_ASM
void cUnknown193118::func_001981F8()
{
    Unknown00 = 0;
    func_00198168();
}
#endif

INCLUDE_ASM("replay/replay", func_00198208__14cUnknown193118);
#ifdef SKIP_ASM
// Moves the marking of a snapshot on a step; 1 when one was started.
int cUnknown193118::func_00198208()
{
    if (Unknown00 == 1) {
        if (D_002852F8.getGame()->Unknown40->ReplayError) {
            func_001982B8();
        } else {
            func_001982E0();
            Unknown00 = 2;
            return 1;
        }
    } else if (Unknown00 == 3) {
        if (D_002852F8.getGame()->Unknown40->ReplayError) {
            func_001982B8();
        } else {
            Unknown00 = 0;
            if (Unknown08) {
                Unknown08->func_00198810();
            }
            func_00198460();
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_001982B8__14cUnknown193118);
#ifdef SKIP_ASM
void cUnknown193118::func_001982B8()
{
    func_001982E0();
    Unknown00 = 0;
}
#endif

INCLUDE_ASM("replay/replay", func_001982E0__14cUnknown193118);
#ifdef SKIP_ASM
// Gives the slot being marked back to the replay.
void cUnknown193118::func_001982E0()
{
    if (Unknown08) {
        Unknown08->func_001987D0();
        ASSERT(Unknown04 >= 0 && Unknown04 < 4);
        D_002852F8.getGame()->Unknown40->func_001963E0(Unknown04, Unknown08);
        Unknown08 = 0;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00198338__14cUnknown193118);
#ifdef SKIP_ASM
// Starts marking a snapshot, if the replay is recording.
void cUnknown193118::func_00198338()
{
    if (!D_002852F8.getGame()->Unknown40->ReplayError && !D_002852F8.getGame()->Unknown40->isPlayback() &&
        !D_002852F8.getGame()->Unknown40->EndReplay) {
        if (Unknown00 != 0) {
            func_001982B8();
        } else {
            Unknown00 = 1;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00198398__14cUnknown193118);
#ifdef SKIP_ASM
// Ends the marking of a snapshot.
void cUnknown193118::func_00198398()
{
    if (!D_002852F8.getGame()->Unknown40->ReplayError && !D_002852F8.getGame()->Unknown40->isPlayback()) {
        if (Unknown00 != 2) {
            func_001982B8();
        } else {
            Unknown00 = 3;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001983E8__14cUnknown193118P12cReplayFrame);
#ifdef SKIP_ASM
// Takes a slot for the frame the snapshot starts at.
void cUnknown193118::func_001983E8(cReplayFrame* frame)
{
    ASSERT(Unknown04 >= 0 && Unknown04 < 4);
    Unknown08 = D_002852F8.getGame()->Unknown40->func_001962B0(frame->Unknown38, Unknown04);
    if (Unknown08 == 0) {
        frame->clearFrame();
        func_001982B8();
    } else {
        Unknown08->Unknown00 = frame;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00198460__14cUnknown193118);
#ifdef SKIP_ASM
// 91%: register use differs
// Keeps the marked slot if it is better than the worst of the three kept, then starts afresh.
void cUnknown193118::func_00198460()
{
    cUnknown193A78* slot = Unknown08;
    if (slot && slot->Unknown00) {
        int player = slot->Unknown10;
        if (slot->Unknown08 > 0.0f) {
            ASSERT(static_cast<unsigned int>(player) < 4);
            int worst = 0;
            for (int i = 0; i < 3; i++) {
                if (!Unknown0C[i]) {
                    Unknown0C[i] = slot;
                    Unknown08 = 0;
                    return;
                }
                if (Unknown0C[i]->Unknown08 < Unknown0C[worst]->Unknown08) {
                    worst = i;
                }
            }
            if (Unknown0C[worst]->Unknown08 < slot->Unknown08) {
                Unknown0C[worst]->func_001987D0();
                D_002852F8.getGame()->Unknown40->func_001963E0(player, Unknown0C[worst]);
                Unknown0C[worst] = Unknown08;
                Unknown08 = 0;
                return;
            }
        }
    }
    func_001982B8();
}
#endif

INCLUDE_ASM("replay/replay", func_00198598__14cUnknown193118P14cUnknown193A78);
#ifdef SKIP_ASM
void cUnknown193118::func_00198598(cUnknown193A78* slot)
{
    for (int i = 0; i < 3; i++) {
        if (Unknown0C[i] == slot) {
            Unknown0C[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001985C0__14cUnknown193118);
#ifdef SKIP_ASM
// The size the record is saved in.
int cUnknown193118::func_001985C0()
{
    int size = 0x14;
    for (int i = 0; i < 3; i++) {
        if (Unknown0C[i]) {
            size += Unknown0C[i]->func_00198840();
        }
    }
    return size;
}
#endif

INCLUDE_ASM("replay/replay", func_00198620__14cUnknown193118PPc);
#ifdef SKIP_ASM
// Saves what the player holds: a header (marker, how many slots, each slot's frame tick), then each slot.
void cUnknown193118::func_00198620(char** data)
{
    char* dest = *data;
    tUnknown193118Save save;
    save.Marker = 0x11111114;
    *data = dest + sizeof(save);
    save.Count = 0;
    for (int i = 0; i < 3; i++) {
        if (Unknown0C[i]) {
            save.Ticks[save.Count++] = Unknown0C[i]->Unknown00->Unknown38;
        }
    }
    MEM_copy(dest, &save, sizeof(save));
    for (int j = 0; j < 3; j++) {
        if (Unknown0C[j]) {
            Unknown0C[j]->func_00198848(data);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001986F8__14cUnknown193118PPc);
#ifdef SKIP_ASM
// 83%: the loads of the loop come in another order
// Reads what func_00198620 saved.
bool cUnknown193118::func_001986F8(char** data)
{
    char* src = *data;
    tUnknown193118Save save;
    *data = src + sizeof(save);
    MEM_copy(&save, src, sizeof(save));
    ASSERT(save.Marker == 0x11111114);
    for (int i = 0; i < save.Count; i++) {
        ASSERT(static_cast<unsigned int>(Unknown04) < 4);
        Unknown0C[i] = D_002852F8.getGame()->Unknown40->func_001964A8(Unknown04, save.Ticks[i]);
        Unknown0C[i]->func_00198900(data);
    }
    Unknown08 = 0;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", func_001987D0__14cUnknown193A78);
#ifdef SKIP_ASM
// Gives the slot's frame back to the replay.
void cUnknown193A78::func_001987D0()
{
    if (Unknown00) {
        D_002852F8.getGame()->Unknown40->freeReplayFrame(Unknown00);
        Unknown00 = 0;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00198810__14cUnknown193A78);
#ifdef SKIP_ASM
// Sets how long the snapshot runs: from its frame to now, and a second more.
void cUnknown193A78::func_00198810()
{
    ASSERT(Unknown00 != 0);
    Unknown04 = D_002852F8.getGame()->Unknown40->Unknown24 - Unknown00->Unknown38 + 0x3C;
}
#endif

INCLUDE_ASM("replay/replay", func_00198840__14cUnknown193A78);
#ifdef SKIP_ASM
// The size a slot is saved in.
int cUnknown193A78::func_00198840()
{
    return 0x18;
}
#endif

INCLUDE_ASM("replay/replay", func_00198848__14cUnknown193A78PPc);
#ifdef SKIP_ASM
void cUnknown193A78::func_00198848(char** data)
{
    char* dest = *data;
    tUnknown193A78Save save;
    save.Marker = 0x11111115;
    *data = dest + 0x18;
    if (Unknown00) {
        save.Tick = Unknown00->Unknown38;
        save.Unknown04 = Unknown04;
        save.Unknown08 = Unknown08;
        save.Index = D_002852F8.getGame()->Unknown40->func_00195520(Unknown00);
        save.Player = Unknown10;
    } else {
        save.Tick = 0xFFFFFFFF;
        save.Index = -1;
        save.Unknown04 = 0;
        save.Unknown08 = 0.0f;
        save.Player = 0;
    }
    MEM_copy(dest, &save, 0x18);
}
#endif

INCLUDE_ASM("replay/replay", func_00198900__14cUnknown193A78PPc);
#ifdef SKIP_ASM
// 86%: one load comes a little earlier
bool cUnknown193A78::func_00198900(char** data)
{
    char* src = *data;
    tUnknown193A78Save save;
    *data = src + sizeof(save);
    MEM_copy(&save, src, sizeof(save));
    ASSERT(save.Marker == 0x11111115);
    if (save.Index != -1) {
        Unknown00 = D_002852F8.getGame()->Unknown40->func_00195308(save.Index);
    } else {
        Unknown00 = 0;
    }
    Unknown04 = save.Unknown04;
    Unknown10 = save.Player;
    Unknown08 = save.Unknown08;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", startAutoReplay__7cReplay);
#ifdef SKIP_ASM
// 95%: the camera function is declared with a type here and has no name in retail
void cReplay::startAutoReplay()
{
    if (!AutoReplay && State != 9) {
        State = 9;
        func_0015DAC8(reinterpret_cast<cBxCamera**>(D_002852F8.getGame())[0xA0 / 4]);
        D_002C56E8->BeginAllRiderSound();
    }
}
#endif

INCLUDE_ASM("replay/replay", stopAutoReplay__7cReplay);
#ifdef SKIP_ASM
void cReplay::stopAutoReplay()
{
    if (AutoReplay) {
        func_00195FF0();
        D_002C56E8->StopAllRiderSounds();
    }
    State = 13;
}
#endif

INCLUDE_ASM("replay/replay", func_00198A28__7cReplayP8cBoarder);
#ifdef SKIP_ASM
// 74.8%: SSX Tricky's source, not yet checked against this game's assembly.
bool cReplay::func_00198A28(cBoarder* rider)
{
    if (rider) {
        float a, b, c, d;
        int index;
        func_0015FAE0(&a, &b, &c, &d, &index);
        if (rider->Unknown460 == index) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("replay/replay", func_00198A88__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00198A88()
{
    Unknown3928 = 0;
    if (!Unknown14) {
        if (!D_002852F8.getGame()->Unknown40->Loaded) {
            func_00196768();
            Unknown14 = func_00193C38(0, Unknown24, 0);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00198AF0);
#ifdef SKIP_ASM
// 93%: the two tables are kept in other registers
// The bytes a save takes.
extern "C" int func_00198AF0(cReplay* replay)
{
    int size = sizeof(tReplayManSaveHeader);
    for (int player = 0; player < riderCount(D_002852F8.getGame()); player++) {
        size += sizeof(cUnknown194D18);
    }
    for (cReplayFrame* frame = replay->Unknown00; frame; frame = frame->Next) {
        if (frame != replay->Unknown14) {
            size += frame->func_00198008();
        }
    }
    for (int i = 0; i < 4; i++) {
        if (replay->Caches[i]) {
            size += func_00197008(replay->Caches[i]);
        }
    }
    for (int owner = 0; owner < 4; owner++) {
        if (replay->Unknown392C[owner]) {
            size += replay->Unknown392C[owner]->func_001985C0();
        }
        for (int j = 0; j < replay->Unknown394C[owner]; j++) {
            size += replay->Unknown3968[j].func_00198840();
        }
    }
    size += (size + 0x3FF7) / 0x3FF8 * 8;
    ASSERT(size <= 0x10FD70);
    return size;
}
#endif

INCLUDE_ASM("replay/replay", initSave__7cReplay);
#ifdef SKIP_ASM
void cReplay::initSave()
{
    WriteBlock = static_cast<char*>(operator new(0x4000, D_002B5188, 0x4000000));
    WriteTmp = new (D_002B5198, 0x4000000) char[0x4000];
    WriteState = 0;
    WriteData = 0;
    WriteIndex = 0;
    WriteIndexMax = 0;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteSize = 0;
    WriteFrame = 0;
    WriteBlockData = 0;
    WriteCmdBlock = 0;
    WriteCacheSave = 0;
    WriteSaveSize = 0;
    WriteRemaining = 0;
    Unknown5D94 = 0;
}
#endif

INCLUDE_ASM("replay/replay", writeBuffered__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeBuffered()
{
    if (WriteSrc && WriteSrcSize > 0) {
        int size = WriteSrcSize <? (0x3FF8 - WriteSize);
        if (size > 0) {
            MEM_copy(WriteData, WriteSrc, size);
            WriteData += size;
            WriteSrc += size;
            WriteSrcSize -= size;
            WriteSize += size;
        }
    }
    ASSERT(WriteSize <= 0x3FF8);
    ASSERT(WriteSrcSize >= 0);
}
#endif

INCLUDE_ASM("replay/replay", getSaveData__7cReplayPPcRi);
#ifdef SKIP_ASM
// 92.84%: the loop is entered at its test where retail enters at its top
bool cReplay::getSaveData(char** data, int& size)
{
    if (WriteState == 15) {
        return false;
    }
    WriteSize = 0;
    WriteData = WriteBlock + 8;
    do {
        writeBuffered();
        if (WriteSize < 0x3FF8) {
        switch (WriteState) {
        case 0:
            writeHeaderStart();
            break;
        case 1:
            writeHeader();
            break;
        case 2:
            func_001990C0();
            break;
        case 3:
            func_001990F8();
            break;
        case 4:
            writeFramesStart();
            break;
        case 5:
            writeFrames();
            break;
        case 6:
            func_00199280();
            break;
        case 7:
            func_00199298();
            break;
        case 8:
            writeInputStart();
            break;
        case 9:
            writeInput();
            break;
        case 10:
            func_001994C0();
            break;
        case 11:
            func_001994D8();
            break;
        case 12:
            writePadStart();
            break;
        case 13:
            writePad();
            break;
        case 14:
            WriteState++;
            break;
        case 15:
            break;
        }
        }
    } while (WriteSize < 0x3FF8 && WriteState != 15);
    size = WriteSize + 8;
    *data = WriteBlock;
    reinterpret_cast<int*>(WriteBlock)[1] = WriteSize;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", writeHeaderStart__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeHeaderStart()
{
    tReplayManSaveHeader* header = reinterpret_cast<tReplayManSaveHeader*>(WriteTmp);
    header->SaveSize = WriteSaveSize = func_00198AF0(this);
    header->NumSaveFrames = func_00195598();
    header->SaveFrameTicks = Unknown30;
    header->ReplayError = ReplayError;
    header->RecordTick = Unknown24;
    header->EndRecordTick = Unknown28;
    header->Players = riderCount(D_002852F8.getGame());
    header->Version = 0x12300003;
    header->Player = Unknown1C;
    for (int i = 0; i < 4; i++) {
        header->SlotCounts[i] = Unknown394C[i];
    }
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeHeader__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeHeader()
{
    WriteSrcSize = 0x58;
    WriteSrc = WriteTmp;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", func_001990C0__7cReplay);
#ifdef SKIP_ASM
// Gets ready to save the players' camera records.
void cReplay::func_001990C0()
{
    WriteIndex = 0;
    WriteIndexMax = riderCount(D_002852F8.getGame());
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", func_001990F8__7cReplay);
#ifdef SKIP_ASM
// Saves the next player's camera record.
// 86.65%: the two stores of the queued data and the index are ordered differently
void cReplay::func_001990F8()
{
    if (WriteIndex < WriteIndexMax) {
        WriteSrcSize = sizeof(cUnknown194D18);
        WriteSrc = reinterpret_cast<char*>(&Unknown50[WriteIndex]);
        WriteIndex++;
    } else {
        WriteSrc = 0;
        WriteSrcSize = 0;
        WriteState++;
    }
}
#endif

INCLUDE_ASM("replay/replay", writeFramesStart__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeFramesStart()
{
    WriteFrame = Unknown00;
    if (WriteFrame && WriteFrame == Unknown14) {
        WriteFrame = WriteFrame->Next;
    }
    WriteBlockData = 0;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeFrames__7cReplay);
#ifdef SKIP_ASM
// 68%: the loads and stores of the header come in another order
// Gives the writer the next piece of the frames: a block of the current frame, or the next frame's header.
void cReplay::writeFrames()
{
    if (WriteBlockData) {
        char* block = WriteBlockData;
        WriteSrcSize = 0x3FC;
        WriteSrc = block + 4;
        WriteBlockData = *reinterpret_cast<char**>(block);
        return;
    }
    cReplayFrame* frame = WriteFrame;
    if (frame) {
        tReplayFrameSave* save = reinterpret_cast<tReplayFrameSave*>(WriteTmp);
        save->Marker = 0x11111113;
        save->Data.Marker = 0x11111111;
        save->Tick = frame->Unknown38;
        save->Unknown0C = frame->Unknown30;
        const int* words = reinterpret_cast<const int*>(frame);
        int size = words[0x14 / 4];
        int count = 0;
        for (tReplayFrameBlock* block = *reinterpret_cast<tReplayFrameBlock* const*>(frame); block;
             block = block->Next) {
            count++;
        }
        save->Data.Size = size;
        save->Data.Count = count;
        save->Data.Offset = words[0xC / 4] - 4 - words[1];
        WriteSrc = reinterpret_cast<char*>(save);
        WriteSrcSize = sizeof(tReplayFrameSave);
        WriteBlockData = *reinterpret_cast<char* const*>(frame);
        WriteFrame = frame->Next;
        if (WriteFrame && WriteFrame == Unknown14) {
            WriteFrame = WriteFrame->Next;
        }
        return;
    }
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", func_00199280__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00199280()
{
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", func_00199298__7cReplay);
#ifdef SKIP_ASM
// Saves the slots every player holds.
void cReplay::func_00199298()
{
    char* data = WriteTmp;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < Unknown394C[i]; j++) {
            Unknown3E68[i][j]->func_00198848(&data);
        }
    }
    int size = data - WriteTmp;
    ASSERT(size <= 0x3FF8);
    WriteSrc = WriteTmp;
    WriteSrcSize = size;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeInputStart__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeInputStart()
{
    WriteIndex = 0;
    WriteIndexMax = 4;
    WriteCmdBlock = 0;
    WriteCacheSave = 0;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeInput__7cReplay);
#ifdef SKIP_ASM
// Queues the next piece of the input caches: each cache's header, then its blocks.
void cReplay::writeInput()
{
    if (WriteCacheSave) {
        WriteSrc = reinterpret_cast<char*>(WriteCacheSave);
        WriteSrcSize = sizeof(tReplayCacheSave);
        WriteCacheSave = 0;
    } else if (WriteCmdBlock) {
        WriteSrc = reinterpret_cast<char*>(WriteCmdBlock->Commands);
        WriteSrcSize = sizeof(WriteCmdBlock->Commands) + sizeof(WriteCmdBlock->Counts);
        WriteCmdBlock = WriteCmdBlock->Next;
    } else if (WriteIndex < WriteIndexMax) {
        WriteCmdBlock = 0;
        WriteCacheSave = 0;
        cReplayCache*& cache = Caches[WriteIndex];
        if (cache) {
            tReplayCacheSave* header = reinterpret_cast<tReplayCacheSave*>(WriteTmp);
            header->Type = 0x11111112;
            WriteCmdBlock = cache->First;
            WriteCacheSave = header;
            WriteCacheSave->CurrentBlock = func_00197148(cache);
            WriteCacheSave->RecordCursor = cache->RecordCursor;
            WriteCacheSave->NumBlocks = func_00197110(cache);
            WriteIndex++;
        } else {
            WriteSrc = 0;
            WriteSrcSize = 0;
            WriteIndex++;
        }
    } else {
        WriteSrc = 0;
        WriteSrcSize = 0;
        WriteState++;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001994C0__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_001994C0()
{
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", func_001994D8__7cReplay);
#ifdef SKIP_ASM
// Saves the players' records.
void cReplay::func_001994D8()
{
    char* data = WriteTmp;
    for (int i = 0; i < 4; i++) {
        if (Unknown392C[i]) {
            Unknown392C[i]->func_00198620(&data);
        }
    }
    int size = data - WriteTmp;
    ASSERT(size <= 0x3FF8);
    WriteSrc = WriteTmp;
    WriteSrcSize = size;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writePadStart__7cReplay);
#ifdef SKIP_ASM
void cReplay::writePadStart()
{
    MEM_fill(WriteTmp, 0, 0x4000);
    Unknown5D94 = 0;
    if (WriteSize > 0) {
        Unknown5D94 = 0x3FF8 - WriteSize;
    }
    WriteRemaining = 0x10FD70 - WriteSaveSize;
    if (Unknown5D94 >= WriteRemaining) {
        Unknown5D94 = WriteRemaining;
        WriteRemaining = 0;
    } else {
        WriteRemaining -= Unknown5D94;
    }
    WriteRemaining -= (static_cast<unsigned int>(WriteRemaining + 0x3FFF) >> 14) * 8;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writePad__7cReplay);
#ifdef SKIP_ASM
void cReplay::writePad()
{
    if (Unknown5D94 > 0) {
        WriteSrcSize = Unknown5D94;
        WriteSrc = WriteTmp;
        Unknown5D94 = 0;
    } else if (WriteRemaining > 0) {
        int size = WriteRemaining <= 0x3FF8 ? WriteRemaining : 0x3FF8;
        WriteSrc = WriteTmp;
        WriteSrcSize = size;
        WriteRemaining -= size;
    } else {
        WriteState++;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00199660__7cReplay);
#ifdef SKIP_ASM
// Frees the save buffers.
void cReplay::func_00199660()
{
    if (WriteBlock) {
        delete[] WriteBlock;
    }
    if (WriteTmp) {
        delete[] WriteTmp;
    }
    WriteBlock = 0;
    WriteTmp = 0;
}
#endif

INCLUDE_ASM("replay/replay", func_001996B0__7cReplay);
#ifdef SKIP_ASM
// The same code as func_00199660 again.
void cReplay::func_001996B0()
{
    if (WriteBlock) {
        delete[] WriteBlock;
    }
    if (WriteTmp) {
        delete[] WriteTmp;
    }
    WriteBlock = 0;
    WriteTmp = 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00199700);
#ifdef SKIP_ASM
// 83%: register use differs
// Writes everything but the frames and the input of a save to *data, moving it past them.
extern "C" void func_00199700(cReplay* replay, char** data)
{
    tReplayManSaveHeader* header = reinterpret_cast<tReplayManSaveHeader*>(*data);
    header->SaveSize = func_00198AF0(replay);
    header->NumSaveFrames = replay->func_00195598();
    header->ReplayError = replay->ReplayError;
    header->SaveFrameTicks = replay->Unknown30;
    header->RecordTick = replay->Unknown24;
    header->EndRecordTick = replay->Unknown28;
    header->Players = riderCount(D_002852F8.getGame());
    for (int i = 0; i < 4; i++) {
        header->SlotCounts[i] = replay->Unknown394C[i];
    }
    *data = reinterpret_cast<char*>(header + 1);
    header->Version = 0x12300003;
    for (int owner = 0; owner < 4; owner++) {
        for (int j = 0; j < replay->Unknown394C[owner]; j++) {
            replay->Unknown3E68[owner][j]->func_00198848(data);
        }
    }
    for (int record = 0; record < 4; record++) {
        if (replay->Unknown392C[record]) {
            replay->Unknown392C[record]->func_00198620(data);
        }
    }
    header->Unknown00 = 0;
    int sum = 0;
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(header);
    for (unsigned int k = 0; k < static_cast<unsigned int>(header->SaveSize); k++) {
        sum += bytes[k];
    }
    header->Unknown00 = sum;
}
#endif

INCLUDE_ASM("replay/replay", load__7cReplayPPc);
#ifdef SKIP_ASM
// 95%: register use differs
// Loads a saved replay, moving *data past it, and gets ready to play it back. Fails if it was saved with a
// different number of riders.
bool cReplay::load(char** data)
{
    tReplayManSaveHeader* header = reinterpret_cast<tReplayManSaveHeader*>(*data);
    if (header->Players != riderCount(D_002852F8.getGame())) {
        return false;
    }
    ASSERT(header->Version == 0x12300003);
    Unknown30 = header->SaveFrameTicks;
    Loaded = 1;
    Unknown24 = header->RecordTick;
    ReplayError = header->ReplayError != 0;
    Unknown28 = header->EndRecordTick;
    for (int i = 0; i < 4; i++) {
        Unknown394C[i] = 0;
    }
    Unknown2C = 0;
    *data = reinterpret_cast<char*>(header + 1);
    Unknown1C = header->Player;
    Unknown08 = 0;
    Unknown14 = 0;
    for (int player = 0; player < riderCount(D_002852F8.getGame()); player++) {
        MEM_copy(&Unknown50[player], *data, sizeof(cUnknown194D18));
        *data += sizeof(cUnknown194D18);
    }
    for (int saved = 0; saved < header->NumSaveFrames; saved++) {
        cReplayFrame* frame = allocReplayFrame();
        if (Unknown08) {
            Unknown08->Next = frame;
            frame->Prev = Unknown08;
        } else {
            Unknown00 = frame;
        }
        Unknown08 = frame;
        frame->loadFrame(data);
    }
    for (int owner = 0; owner < 4; owner++) {
        Unknown394C[owner] = 0;
        while (Unknown394C[owner] < header->SlotCounts[owner]) {
            Unknown3E68[owner][Unknown394C[owner]] = Unknown3964;
            Unknown3964 = Unknown3964->Unknown0C;
            cUnknown193A78* slot = Unknown3E68[owner][Unknown394C[owner]];
            slot->Unknown10 = -1;
            slot->Unknown04 = 0;
            slot->Unknown0C = 0;
            slot->Unknown08 = 0.0f;
            slot->Unknown00 = 0;
            Unknown3E68[owner][Unknown394C[owner]]->func_00198900(data);
            Unknown394C[owner]++;
        }
    }
    for (int cache = 0; cache < header->Players; cache++) {
        if (Caches[cache]) {
            func_00197040(Caches[cache], data);
        }
    }
    for (int record = 0; record < header->Players; record++) {
        if (Unknown392C[record]) {
            Unknown392C[record]->func_001986F8(data);
        }
    }
    Unknown20 = 1;
    State = 8;
    Unknown3928 = 0;
    for (int rider = 0; rider < *reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->Unknown1C) + 0x8C);
         rider++) {
        char* boarder = reinterpret_cast<char*>(D_002852F8.getGame()->func_00189B78(rider));
        (*reinterpret_cast<cBoarderRender**>(boarder + 0x8584))->func_0011DA60();
    }
    return true;
}
#endif

INCLUDE_ASM("replay/replay", func_00199C10__14cUnknown194D18);
#ifdef SKIP_ASM
// The tick of the last entry, or 0.
unsigned int cUnknown194D18::func_00199C10()
{
    if (D_0027A598.Unknown076C && Count > 0) {
        return Entries[Count - 1].Tick;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00199C48__14cUnknown194D18);
#ifdef SKIP_ASM
void cUnknown194D18::func_00199C48()
{
    MEM_fill(Entries, 0, sizeof(Entries));
    MEM_fill(&Default, 0, sizeof(Default));
    Count = 0;
    Current = -1;
}
#endif

INCLUDE_ASM("replay/replay", func_00199C98__14cUnknown194D18);
#ifdef SKIP_ASM
void cUnknown194D18::func_00199C98()
{
    func_00199C48();
}
#endif

INCLUDE_ASM("replay/replay", func_00199CA0__14cUnknown194D18);
#ifdef SKIP_ASM
// 76.9%: SSX Tricky's source, not yet checked against this game's assembly.
// Starts the record with the replay camera's first settings.
void cUnknown194D18::func_00199CA0()
{
    func_00199C98();
    func_0015F700(1, 0);
    func_00199CE8(0);
    func_0015F700(0, 0);
    func_0019A240(0);
}
#endif

INCLUDE_ASM("replay/replay", func_00199CE8__14cUnknown194D18Ui);
#ifdef SKIP_ASM
// Records the camera's settings at the tick, in tick order. Gives whether an entry was added: one that is already
// there is changed instead.
int cUnknown194D18::func_00199CE8(unsigned int tick)
{
    float a, b, c, d;
    int rider;
    func_0015FAE0(&a, &b, &c, &d, &rider);
    if (!tick) {
        Default.Mode = func_0015F828();
        Default.Unknown00 = a;
        Default.Unknown04 = b;
        Default.Unknown08 = c;
        Default.Unknown0C = d;
        Default.Rider = rider;
    }
    for (int i = 0; i < Count; i++) {
        if (Entries[i].Tick == tick) {
            Entries[i].Mode = func_0015F828();
            Entries[i].Unknown00 = a;
            Entries[i].Unknown04 = b;
            Entries[i].Unknown08 = c;
            Entries[i].Unknown0C = d;
            Entries[i].Rider = rider;
            func_0019A240(tick);
            return 0;
        }
    }
    if (Count < 0x80) {
        for (int i = Count - 1; i >= 0; i--) {
            if (Entries[i].Tick < tick) {
                for (int j = Count - 1; j > i; j--) {
                    Entries[j + 1] = Entries[j];
                }
                i++;
                Entries[i].Mode = func_0015F828();
                Entries[i].Unknown00 = a;
                Entries[i].Unknown04 = b;
                Entries[i].Unknown08 = c;
                Entries[i].Unknown0C = d;
                Entries[i].Rider = rider;
                Entries[i].Tick = tick;
                Count++;
                func_0019A240(tick);
                return 1;
            }
        }
        Entries[Count].Mode = func_0015F828();
        Entries[Count].Unknown00 = a;
        Entries[Count].Unknown04 = b;
        Entries[Count].Unknown08 = c;
        Entries[Count].Unknown0C = d;
        Entries[Count].Rider = rider;
        Entries[Count++].Tick = tick;
        func_0019A240(tick);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_0019A018__14cUnknown194D18Ui);
#ifdef SKIP_ASM
// Changes the entry in use at the tick to the camera's settings.
void cUnknown194D18::func_0019A018(unsigned int tick)
{
    float a, b, c, d;
    int rider;
    func_0015FAE0(&a, &b, &c, &d, &rider);
    if (D_0027A598.Unknown076C) {
        for (int i = Count - 1; i >= 0; i--) {
            if (!(tick < Entries[i].Tick)) {
                Entries[i].Mode = func_0015F828();
                Entries[i].Unknown00 = a;
                Entries[i].Unknown04 = b;
                Entries[i].Unknown08 = c;
                Entries[i].Unknown0C = d;
                Entries[i].Rider = rider;
                break;
            }
        }
    } else {
        Default.Mode = func_0015F828();
        Default.Unknown00 = a;
        Default.Unknown04 = b;
        Default.Unknown08 = c;
        Default.Unknown0C = d;
        Default.Rider = rider;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_0019A140__14cUnknown194D18);
#ifdef SKIP_ASM
// Whether there is room for another entry.
int cUnknown194D18::func_0019A140()
{
    if (D_0027A598.Unknown076C) {
        return Count < 0x80;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_0019A168__14cUnknown194D18Ui);
#ifdef SKIP_ASM
// Removes the first entry at the tick or after it, except entry 0.
int cUnknown194D18::func_0019A168(unsigned int tick)
{
    if (D_0027A598.Unknown076C) {
        for (int i = 1; i < Count; i++) {
            if (!(Entries[i].Tick < tick)) {
                for (int j = i; j < Count - 1; j++) {
                    Entries[j] = Entries[j + 1];
                }
                Count--;
                return 1;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_0019A240__14cUnknown194D18Ui);
#ifdef SKIP_ASM
// Makes the last entry that is not after the tick the current one.
void cUnknown194D18::func_0019A240(unsigned int tick)
{
    if (D_0027A598.Unknown076C) {
        for (int i = Count - 1; i >= 0; i--) {
            if (!(tick < Entries[i].Tick)) {
                Current = i;
                return;
            }
        }
        Current = Count - 1;
    } else {
        Current = 0;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_0019A2A8__14cUnknown194D18Ui);
#ifdef SKIP_ASM
// 90.7%: SSX Tricky's source, not yet checked against this game's assembly.
// Moves to the next entry once its tick is reached.
int cUnknown194D18::func_0019A2A8(unsigned int tick)
{
    if (D_0027A598.Unknown076C) {
        if (Count <= 0 || Current + 1 >= Count) {
            return 0;
        }
        if (!(tick < Entries[Current + 1].Tick)) {
            Current++;
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_0019A310__14cUnknown194D18i);
#ifdef SKIP_ASM
unsigned int cUnknown194D18::func_0019A310(int index)
{
    ASSERT(index >= 0 && index < Count);
    if (D_0027A598.Unknown076C) {
        return Entries[index].Tick;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_0019A348__14cUnknown194D18);
#ifdef SKIP_ASM
// 72.1%: SSX Tricky's source, not yet checked against this game's assembly.
// Gives the current entry's settings to the replay camera.
void cUnknown194D18::func_0019A348()
{
    tUnknown194D18Entry* entry = &Default;
    if (D_0027A598.Unknown076C) {
        entry = &Entries[Current];
    }
    func_0015F830(entry->Mode);
    func_0015FBA0(entry->Unknown00, entry->Unknown04, entry->Unknown08, entry->Unknown0C, entry->Rider, 1);
}
#endif

INCLUDE_ASM("replay/replay", func_0019A3C0__14cUnknown195440);
#ifdef SKIP_ASM
cUnknown193A78* cUnknown195440::func_0019A3C0()
{
    ASSERT(Slots[Current]->Unknown00);
    return Slots[Current];
}
#endif

INCLUDE_ASM("replay/replay", func_0019A3E0__14cUnknown195440);
#ifdef SKIP_ASM
// 85.0%: SSX Tricky's source, not yet checked against this game's assembly.
// The tick the current slot's frame starts at.
unsigned int cUnknown195440::func_0019A3E0()
{
    return Slots[Current]->Unknown00->Unknown38;
}
#endif

INCLUDE_ASM("replay/replay", func_0019A400__14cUnknown195440);
#ifdef SKIP_ASM
// 86.3%: SSX Tricky's source, not yet checked against this game's assembly.
// The tick the current slot ends at.
unsigned int cUnknown195440::func_0019A400()
{
    return Slots[Current]->Unknown00->Unknown38 + Slots[Current]->Unknown04;
}
#endif

INCLUDE_ASM("replay/replay", func_0019A428__14cUnknown195440);
#ifdef SKIP_ASM
// 68.12%: the two returns are laid out the other way round
int cUnknown195440::func_0019A428()
{
    ASSERT(Slots[Current]->Unknown00);
    if (Current >= Count - 1) {
        return 0;
    }
    Current++;
    return 1;
}
#endif

INCLUDE_ASM("replay/replay", func_0019A468__14cUnknown195440Ui);
#ifdef SKIP_ASM
int cUnknown195440::func_0019A468(unsigned int tick)
{
    for (int i = 0; i < Count; i++) {
        if (tick < Slots[i]->Unknown00->Unknown38) {
            Current = i;
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_0019A4B8__14cUnknown195440Ui);
#ifdef SKIP_ASM
int cUnknown195440::func_0019A4B8(unsigned int tick)
{
    for (int i = Count - 1; i > 0; i--) {
        if (Slots[i]->Unknown00->Unknown38 == tick) {
            Current = i - 1;
            return 1;
        }
        if (Slots[i]->Unknown00->Unknown38 < tick) {
            Current = i;
            return 1;
        }
    }
    if (Slots[0]->Unknown00->Unknown38 < tick) {
        Current = 0;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_0019A540__14cUnknown195440);
#ifdef SKIP_ASM
cReplayFrame* cUnknown195440::func_0019A540()
{
    cUnknown193A78* slot = Slots[Current];
    ASSERT(slot != 0);
    return slot->Unknown00;
}
#endif

INCLUDE_ASM("replay/replay", func_0019A558__14cUnknown195440P14cUnknown193A78);
#ifdef SKIP_ASM
void cUnknown195440::func_0019A558(cUnknown193A78* slot)
{
    if (Count < 16) {
        Slots[Count++] = slot;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_0019A580__14cUnknown195440i);
#ifdef SKIP_ASM
// Makes a slot the current one.
void cUnknown195440::func_0019A580(int index)
{
    ASSERT(index >= 0 && index < Count);
    Current = index;
}
#endif

INCLUDE_ASM("replay/replay", _GLOBAL_$I$isPauseAI__C7cReplay);
#ifdef SKIP_ASM
// The pool the replay's blocks come from (the game's second pool, D_0028AC20) is defined in this file: the static
// initialiser ends in its constructor. The asm label is there because realmem.h declares the pool as a plain struct
// for the C callers (as bx/blockman.cpp does for the first pool).
cBlockMan ReplayBlockPool asm("D_0028AC20");
#endif

INCLUDE_ASM("replay/replay", func_0019A688__14cUnknown195440);
#ifdef SKIP_ASM
void cUnknown195440::func_0019A688()
{
    Count = 0;
    Current = 0;
    MEM_fill(Slots, 0, sizeof(Slots));
}
#endif

INCLUDE_ASM("replay/replay", func_0019A6A8__14cUnknown1956B0);
#ifdef SKIP_ASM
void cUnknown1956B0::func_0019A6A8()
{
    MEM_fill(this, 0, 0x250);
}
#endif

INCLUDE_ASM("replay/replay", func_0019A6B8__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::func_0019A6B8()
{
    func_00197388();
}
#endif

INCLUDE_ASM("replay/replay", func_0019A6C0__14cBxReplayFrame);
#ifdef SKIP_ASM
// The file's copies of three inline functions of the frame's header.
void cBxReplayFrame::func_0019A6C0()
{
    func_001973A0();
}
#endif

INCLUDE_ASM("replay/replay", _$_14cUnknown193A78);
#ifdef SKIP_ASM
cUnknown193A78::~cUnknown193A78()
{
}
#endif

INCLUDE_ASM("replay/replay", func_0019A6E8__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::func_0019A6E8()
{
    func_00197218();
}
#endif

INCLUDE_ASM("replay/replay", func_0019A6F0__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void func_0019A6F0(void* block)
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

INCLUDE_ASM("replay/replay", func_0019A758__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void func_0019A758(void* block)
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

// The buckets the replay saves and restores.
#ifdef SKIP_ASM
extern const int D_0038AAC0[4] = {
    2, 5, 7, 8,
};
#endif

