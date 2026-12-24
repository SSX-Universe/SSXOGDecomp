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

// The buckets a replay frame restores node by node.
extern const int D_0038AAC0[4];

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
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Empties the replay: the players' slots, then the blocks of its frames.
void cReplay::purge()
{
    int i;
    for (i = 0; i < 4; i++) {
        cUnknown193118*& record = Unknown392C[i];
        if (record) {
            record->func_00198168();
        }
        for (int j = 0; j < Unknown394C[i]; j++) {
            Unknown3E68[i][j]->func_00193AD0();
        }
        Unknown394C[i] = 0;
    }
    for (i = 0; i < NoUnknown08; i++) {
        Unknown3F68[i].purgeBlock();
    }
    Unknown00 = 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00193C38__7cReplayiii);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
cReplayFrame* cReplay::func_00193C38(int unknown, int ticks, int arg)
{
    cReplayFrame* frame = allocReplayFrame();
    if (!Unknown08) {
        Unknown00 = frame;
    } else {
        cReplayFrame* p;
        for (p = Unknown00; p->Next; p = p->Next) {
            if (ticks < p->Next->Unknown38) {
                break;
            }
        }
        if (p->Next) {
            p->Next->Prev = frame;
        }
        frame->Next = p->Next;
        p->Next = frame;
        frame->Prev = p;
    }
    func_00193D88(frame, ticks, arg);
    D_002852F8.getGame()->Unknown30->func_0014FE18();
    D_002852F8.getGame()->Unknown30->func_00132A98();
    if (NoUnknown58) {
        freeReplayFrame(frame);
        return 0;
    }
    if (!frame->Next) {
        Unknown08 = frame;
    }
    return frame;
}
#endif

INCLUDE_ASM("replay/replay", func_00193D88__7cReplayP12cReplayFrameii);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Writes the game's state into the frame's block (SSX 3's saveFrame, older layout).
void cReplay::func_00193D88(cReplayFrame* frame, int ticks, int purge)
{
    NoUnknown58 = 0;
    frame->writeRewind();
    func_0023D5B0(frame);
    frame->Unknown38 = ticks;
    for (int i = 0; i < 4; i++) {
        for (cBxObjNode* node = gBucketMan.first(D_0038AAC0[i]); node; node = gBucketMan.next(node, D_0038AAC0[i])) {
            node->writeToReplayFrame(frame);
        }
    }
    if (purge) {
        gBucketMan.purgeBucket(3);
        gBucketMan.purgeBucket(4);
    }
    saveBucket(frame, 3);
    saveBucket(frame, 4);
    saveDeadBucket(frame);
    if (!NoUnknown58) {
        frame->putFrameBlock(false);
    }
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
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Puts the game back to the state the frame's block holds (SSX 3's restoreFrame).
void cReplay::restoreFrame(cBxReplayFrame* data)
{
    data->getFrameBlock(true);
    gBucketMan.purgeBucket(3);
    gBucketMan.purgeBucket(0xD);
    gBucketMan.purgeBucket(4);
    data->readRewind();
    func_0023D5C0(data);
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

INCLUDE_ASM("replay/replay", restoreObject__7cReplayP14cBxReplayFramei);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Makes the node the frame's next object record describes; the node's constructor reads the record.
void cReplay::restoreObject(cBxReplayFrame* data, int bucket)
{
    switch (func_00192D20(data)) {
    case 0x2:
        new ("Debounce", 0x40000000) cDebounceNode(bucket, data);
        break;
    case 0x0:
        new ("Roller", 0x40000000) cRollerNode(bucket, data);
        break;
    case 0x100:
        new ("AnimObject", 0x40000000) cAnimObjectNode(bucket, data);
        break;
    case 0x101:
        new ("AnimDelta", 0x40000000) cAnimDeltaNode(bucket, data);
        break;
    case 0x102:
        new ("AnimCombo", 0x40000000) cAnimComboNode(bucket, data);
        break;
    case 0x6:
        new ("Counter", 0x40000000) cCounterNode(bucket, data);
        break;
    case 0x3E9:
        new ("Script", 0x40000000) cScriptNode(bucket, data);
        break;
    case 0x3EA:
        new ("Splinepath", 0x40000000) cSplinePathNode(bucket, data);
        break;
    case 0x7:
        new ("Boost", 0x40000000) cBoostNode(bucket, data);
        break;
    case 0x3EB:
        new ("Emitter", 0x40000000) cEmitterNode(bucket, data);
        break;
    case 0x8:
        new ("Timer", 0x40000000) cTimerNode(bucket, data);
        break;
    case 0x9:
        new ("Rail", 0x40000000) cRailNode(bucket, data);
        break;
    case 0xA:
        new ("UVScroll", 0x40000000) cUVScrollNode(bucket, data);
        break;
    case 0xB:
        new ("TexFlip", 0x40000000) cTexFlipNode(bucket, data);
        break;
    case 0x13:
        new ("UVScrollTexFlip", 0x40000000) cUVScrollTexFlipNode(bucket, data);
        break;
    case 0xC:
        new ("Fence", 0x40000000) cFenceNode(bucket, data);
        break;
    case 0xD:
        new ("Flag", 0x40000000) cFlagNode(bucket, data);
        break;
    case 0xE:
        new ("Cracked", 0x40000000) cCrackedNode(bucket, data);
        break;
    case 0xF:
        new ("LapBoost", 0x40000000) cLapBoostNode(bucket, data);
        break;
    case 0x10:
        new ("RandomBoost", 0x40000000) cRandomBoostNode(bucket, data);
        break;
    case 0x11:
        new ("CrowdBox", 0x40000000) cCrowdBoxNode(bucket, data);
        break;
    case 0x12:
        new ("ZBoost", 0x40000000) cZBoostNode(bucket, data);
        break;
    case 0x103:
        new ("AnimTexFlip", 0x40000000) cAnimTexFlipNode(bucket, data);
        break;
    case 0x14:
        new ("MeshAnim", 0x40000000) cMeshAnimNode(bucket, data);
        break;
    case 0x15:
        new ("TrickTrigger", 0x40000000) cTrickTriggerNode(bucket, data);
        break;
    case 0x16:
        new ("Particle", 0x40000000) cParticleNode(bucket, data);
        break;
    case 0x3EC:
        new ("CollideEmitter", 0x40000000) cCollideEmitterNode(bucket, data);
        break;
    case 0x17:
        new ("Movie", 0x40000000) cMovieNode(bucket, data);
        break;
    case 0x18:
        new ("TubeEndBoost", 0x40000000) cTubeEndBoostNode(bucket, data);
        break;
    case 0x3ED:
        new ("RailMan", 0x40000000) cRailManNode(bucket, data);
        break;
    case 0x3EE:
        new ("Restore", 0x40000000) cRestoreNode(bucket, data);
        break;
    }
}
#endif

INCLUDE_ASM("replay/replay", saveDeadBucket__7cReplayP14cBxReplayFrame);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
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
            // Slot 10 gives the instance a controller node drives.
            int id = reinterpret_cast<cAIUnknownRefItem*>(static_cast<cBxTypeObjNode*>(node)->func_0017DD98())
                - D_00346488.Resolver.RefMan.Header->Items;
            data->write(reinterpret_cast<const char*>(&id), sizeof(id));
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", restoreDeadBucket__7cReplayP14cBxReplayFrame);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cReplay::restoreDeadBucket(cBxReplayFrame* data)
{
    tNumObj numobj;
    data->read(reinterpret_cast<char*>(&numobj), sizeof(numobj));
    for (int i = 0; i < numobj.Count; i++) {
        int id;
        data->read(reinterpret_cast<char*>(&id), sizeof(id));
        new ("Dead Object", 0x40000000)
            cDeadNode(reinterpret_cast<tInstanceRecord*>(D_00346488.Resolver.RefMan.func_00254A28(id)), 0);
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00194DE8__7cReplayi);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Plays the replay on by a tick, or with a nonzero argument puts the game back to the current one.
void cReplay::func_00194DE8(int arg)
{
    if (arg) {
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
        restoreFrame(Unknown0C);
        D_002852F8.getGame()->Unknown38->func_001A7860(7, -1);
        D_002852F8.getGame()->Unknown38->func_001A7860(4, -1);
        D_002852F8.getGame()->Unknown1C->func_001128B8();
        if (AutoReplay && Unknown3928) {
            int index = Unknown38E0.func_0019A3C0()->Unknown18;
            cBoarder* rider = D_002852F8.getGame()->Unknown1C->Unknown8C[index];
            float a, b, c, d;
            int unused;
            func_0015FAE0(&a, &b, &c, &d, &unused);
            func_0015FBA0(a, b, c, d, rider->Unknown460, 0);
            func_0015F830(7);
        } else {
            Unknown50[Unknown1C].func_0019A240(Unknown2C);
            func_00195188();
        }
        if (Unknown3928) {
            func_0015C970();
        }
        D_002852F8.getGame()->PostAI->func_001147F8();
        return;
    }
    if (!(Unknown2C < Unknown28)) {
        if (AutoReplay) {
            Unknown3928 = 0;
            Unknown2C = 0;
            func_001939F8();
            func_00194DE8(1);
        } else {
            Unknown2C = Unknown28;
            State = 3;
        }
        return;
    }
    if (Unknown3928 && !(Unknown2C < Unknown3928->func_0019A400())) {
        if (!Unknown3928->func_0019A428()) {
            if (AutoReplay) {
                Unknown1C = D_002852F8.getGame()->Unknown68;
                if (Unknown1C < 0) {
                    Unknown1C = 0;
                }
                Unknown3928 = 0;
                Unknown2C = 0;
                func_001939F8();
                func_00194DE8(1);
                cBoarder* rider = D_002852F8.getGame()->Unknown1C->Unknown8C[Unknown1C];
                float a, b, c, d;
                int index;
                func_0015FAE0(&a, &b, &c, &d, &index);
                func_0015FBA0(a, b, c, d, rider->Unknown460, 0);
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
    if (Unknown2C % 60 == 0) {
        D_002852F8.getGame()->PostAI->func_001147F8();
    } else if (Unknown2C % 10 == 0) {
        D_002852F8.getGame()->Unknown30->func_0014FE18();
        D_002852F8.getGame()->Unknown30->func_00132A98();
    }
    Unknown2C++;
}
#endif

INCLUDE_ASM("replay/replay", func_00195188__7cReplay);
#ifdef SKIP_ASM
// 68.8%: SSX Tricky's source, not yet checked against this game's assembly.
void cReplay::func_00195188()
{
    ASSERT(static_cast<unsigned int>(Unknown1C) < 4);
    Unknown50[Unknown1C].func_0019A348();
}
#endif

INCLUDE_ASM("replay/replay", func_001951A8__7cReplayUi);
#ifdef SKIP_ASM
// 71.1%: SSX Tricky's source, not yet checked against this game's assembly.
int cReplay::func_001951A8(unsigned int tick)
{
    ASSERT(static_cast<unsigned int>(Unknown1C) < 4);
    return Unknown50[Unknown1C].func_00199CE8(tick);
}
#endif

INCLUDE_ASM("replay/replay", func_001951E0__7cReplayUi);
#ifdef SKIP_ASM
// 68.8%: SSX Tricky's source, not yet checked against this game's assembly.
void cReplay::func_001951E0(unsigned int tick)
{
    ASSERT(static_cast<unsigned int>(Unknown1C) < 4);
    Unknown50[Unknown1C].func_0019A018(tick);
}
#endif

INCLUDE_ASM("replay/replay", func_00195200__7cReplay);
#ifdef SKIP_ASM
// 71.1%: SSX Tricky's source, not yet checked against this game's assembly.
int cReplay::func_00195200()
{
    ASSERT(static_cast<unsigned int>(Unknown1C) < 4);
    return Unknown50[Unknown1C].func_0019A140();
}
#endif

INCLUDE_ASM("replay/replay", func_00195238__7cReplayi);
#ifdef SKIP_ASM
// 83.5%: SSX Tricky's source, not yet checked against this game's assembly.
int cReplay::func_00195238(int arg)
{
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
// 68.9%: SSX Tricky's source, not yet checked against this game's assembly.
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
// 84.4%: SSX Tricky's source, not yet checked against this game's assembly.
int cReplay::func_001955E0()
{
    cReplayFrame* last = Unknown08;
    if (!last) {
        return 0;
    }
    int index = 0;
    for (cReplayFrame* p = Unknown00; p; p = p->Next) {
        if (p == last) {
            break;
        }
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
// 87.0%: SSX Tricky's source, not yet checked against this game's assembly.
void cReplay::endReplay()
{
    if (!EndReplay && !Loaded) {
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
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Steps the replay by a frame, by its state.
void cReplay::func_001957C8()
{
    if (D_002852F8.getGame()->func_0017F0F8()) {
        return;
    }
    if (ShowError > 0) {
        ShowError--;
    }
    Unknown40 = 0;
    if (Unknown20 == 7) {
        State = 3;
    }
    switch (State) {
    case 11:
        gBucketMan.purgeBucket(3);
        gBucketMan.purgeBucket(0xD);
        gBucketMan.purgeBucket(4);
        D_002852F8.getGame()->Unknown14->func_00115DF0();
        func_00104210(D_002852F8.getGame()->Unknown14);
        func_001952C8();
        State = 12;
        break;
    case 0:
    case 12:
        State = 0;
        Unknown14 = 0;
        if (EndReplay) {
            if (!Loaded) {
                func_00191778(1);
                cReplayFrame* frame = func_00193C38(Unknown24, 0);
                if (frame) {
                    frame->Unknown34++;
                }
                State = 13;
            }
        } else {
            if (!ReplayError && Unknown24 % 60 == 0) {
                func_00191778(0);
                cReplayFrame* frame = func_00193C38(Unknown24, 0);
                if (Unknown24 % Unknown30 == 0) {
                    if (frame) {
                        frame->Unknown34++;
                    }
                }
            } else if (Unknown24 % 10 == 0) {
                D_002852F8.getGame()->Unknown30->func_0014FE18();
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
        if (Unknown2C % 10 == 0) {
            if (func_001965B8()) {
                State = 1;
            } else {
                State = 3;
            }
        }
        func_00195B78();
        break;
    case 9: {
        D_002852F8.getGame()->func_00181D40(0)->Unknown10->func_00175EB8(1);
        Unknown38E0.func_0019A688();
        Unknown1C = D_002852F8.getGame()->Unknown68;
        if (Unknown1C < 0) {
            Unknown1C = 0;
        }
        cUnknown193118** first = &Unknown392C[0];
        cUnknown193118** other = first + 1;
        if (Unknown1C) {
            other = first;
        }
        cUnknown193118** player = &Unknown392C[Unknown1C];
        int count = 0;
        if (*player) {
            for (int i = 0; i < 4; i++) {
                if ((*player)->Unknown08[i] && (*player)->Unknown08[i]->Unknown08 == 1) {
                    Unknown38E0.func_0019A558((*player)->Unknown08[i]);
                    count++;
                }
            }
        }
        if (*other) {
            for (int i = 0; i < 4; i++) {
                if ((*other)->Unknown08[i] && (*other)->Unknown08[i]->Unknown08 == 1) {
                    Unknown38E0.func_0019A558((*other)->Unknown08[i]);
                    count++;
                }
            }
        }
        if (*player) {
            for (int i = 0; i < 4; i++) {
                if ((*player)->Unknown08[i] && (*player)->Unknown08[i]->Unknown08 != 1) {
                    Unknown38E0.func_0019A558((*player)->Unknown08[i]);
                    count++;
                }
            }
        }
        if (*other) {
            for (int i = 0; i < 4; i++) {
                if ((*other)->Unknown08[i] && (*other)->Unknown08[i]->Unknown08 != 1) {
                    Unknown38E0.func_0019A558((*other)->Unknown08[i]);
                    count++;
                }
            }
        }
        func_001952C8();
        func_0015F700(1, Unknown1C);
        if (count > 0) {
            func_00195F68(&Unknown38E0);
        } else {
            func_00195F68(0);
        }
        State = 1;
        AutoReplay = 1;
        break;
    }
    case 8:
        func_00195B78();
    case 4:
    case 5:
    case 6:
    case 7:
        State = 3;
        break;
    case 10:
    case 13:
        break;
    default:
        func_00195B78();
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

INCLUDE_ASM("replay/replay", func_00195D60);

INCLUDE_ASM("replay/replay", func_00195E20__7cReplayi);
#ifdef SKIP_ASM
// 99.4%: SSX Tricky's source, not yet checked against this game's assembly.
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

INCLUDE_ASM("replay/replay", func_00195F68__7cReplayP14cUnknown195440);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// 93.7%: SSX Tricky's source, not yet checked against this game's assembly.
void cReplay::func_00195F68(cUnknown195440* arg)
{
    func_00196720();
    if (!Loaded && !Unknown14) {
        Unknown14 = func_00193C38(Unknown24, 1);
    }
    Unknown3928 = arg;
    Unknown20 = 0;
    AutoReplay = 0;
    State = 7;
    func_001939F8();
    func_00194DE8(1);
}
#endif

INCLUDE_ASM("replay/replay", func_00195FF0__7cReplay);
#ifdef SKIP_ASM
// 73.1%: SSX Tricky's source, not yet checked against this game's assembly.
void cReplay::func_00195FF0()
{
    if (AutoReplay) {
        Unknown1C = 0;
        func_0015F700(0, 0);
    }
    AutoReplay = 0;
    func_00196720();
    if (!Loaded) {
        Unknown3928 = 0;
        if (Unknown14) {
            restoreFrame(Unknown14);
        }
        if (EndReplay) {
            D_002852F8.getGame()->PostAI->func_001147F8();
            State = 13;
        } else {
            if (Unknown14) {
                freeReplayFrame(Unknown14);
                Unknown14 = 0;
            }
            D_002852F8.getGame()->PostAI->func_001147F8();
            State = 0;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", addCache__7cReplay);
#ifdef SKIP_ASM
// 83.2%: SSX Tricky's source, not yet checked against this game's assembly.
cReplayCache* cReplay::addCache()
{
    for (int i = 0; i < 4; i++) {
        if (Caches[i] == 0) {
            Caches[i] = new ("ReplayCache", 0) cReplayCache;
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
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Takes a free slot for the player and puts it in tick order; 0 when the player holds ten already, or one of them
// is at the tick.
cUnknown193A78* cReplay::func_001962B0(unsigned int tick, int player)
{
    if (Unknown394C[player] >= 10) {
        return 0;
    }
    for (int i = 0; i < Unknown394C[player]; i++) {
        if (Unknown3E68[player][i]->Unknown00->Unknown38 == tick) {
            return 0;
        }
        if (Unknown3E68[player][i]->Unknown00->Unknown38 >= tick) {
            cUnknown193A78* slot = Unknown3964;
            Unknown3964 = slot->Unknown14;
            slot->func_0019A6C0();
            slot->Unknown18 = player;
            for (int j = Unknown394C[player] - 1; j >= i; j--) {
                Unknown3E68[player][j + 1] = Unknown3E68[player][j];
            }
            Unknown394C[player]++;
            Unknown3E68[player][i] = slot;
            return slot;
        }
    }
    cUnknown193A78* slot = Unknown3964;
    Unknown3964 = slot->Unknown14;
    slot->func_0019A6C0();
    slot->Unknown18 = player;
    Unknown3E68[player][Unknown394C[player]++] = slot;
    return slot;
}
#endif

INCLUDE_ASM("replay/replay", func_001963E0__7cReplayiP14cUnknown193A78);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Gives a player's slot back to the free ones.
void cReplay::func_001963E0(int player, cUnknown193A78* slot)
{
    if (slot->Unknown00) {
        slot->Unknown00->Unknown30--;
        D_002852F8.getGame()->Unknown40->func_00191728(slot->Unknown00);
    }
    slot->func_00193AD0();
    for (int i = 0; i < Unknown394C[player]; i++) {
        if (slot == Unknown3E68[player][i]) {
            slot->Unknown14 = Unknown3964;
            Unknown3964 = slot;
            for (int j = i; j < Unknown394C[player] - 1; j++) {
                Unknown3E68[player][j] = Unknown3E68[player][j + 1];
            }
            Unknown394C[player]--;
            break;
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
// 84.0%: SSX Tricky's source, not yet checked against this game's assembly.
// Whether the current tick can go into a slot: -1 at the end, 1 inside one the player holds, else whether a slot
// is left.
int cReplay::func_00196500()
{
    if (Unknown2C == Unknown28) {
        return -1;
    }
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
    return Unknown394C[Unknown1C] < 10;
}
#endif

INCLUDE_ASM("replay/replay", func_001965B8__7cReplay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Starts recording a slot at the current tick, or goes on with the one that covers it.
int cReplay::func_001965B8()
{
    if (Unknown395C) {
        return 0;
    }
    if (Unknown2C != Unknown28) {
        int i;
        for (i = 0; i < Unknown394C[Unknown1C]; i++) {
            int ticks = Unknown2C - Unknown3E68[Unknown1C][i]->Unknown00->Unknown38;
            if (ticks >= 0 && ticks <= Unknown3E68[Unknown1C][i]->Unknown04 + 11) {
                break;
            }
        }
        if (i < Unknown394C[Unknown1C]) {
            Unknown3960 = Unknown2C;
            Unknown395C = Unknown3E68[Unknown1C][i];
            Unknown395C->Unknown04 = Unknown2C - Unknown3E68[Unknown1C][i]->Unknown00->Unknown38;
            return 1;
        }
        cUnknown193A78* slot = func_001962B0(Unknown2C, Unknown1C);
        if (slot) {
            Unknown395C = slot;
            Unknown3960 = Unknown2C;
            slot->Unknown00 = func_00195330(Unknown2C);
            if (slot->Unknown00->Unknown38 != Unknown3960) {
                slot->Unknown00 = func_00193C38(Unknown3960, 0);
                if (!slot->Unknown00) {
                    Unknown395C = 0;
                    func_001963E0(Unknown1C, slot);
                    return 0;
                }
            }
            slot->Unknown00->Unknown30++;
            slot->Unknown0C = 0.0f;
            slot->Unknown10 = 0.0f;
            slot->Unknown04 = 0;
            slot->Unknown18 = Unknown1C;
            return 1;
        }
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
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Ends the slot being recorded, and takes in the player's other slots that start inside it.
void cReplay::func_00196768()
{
    if (Unknown395C) {
        Unknown395C->Unknown04 += Unknown2C - Unknown3960;
        int player = Unknown395C->Unknown18;
        unsigned int start = Unknown395C->Unknown00->Unknown38;
        unsigned int end = Unknown2C;
        for (int i = 0; i < Unknown394C[player]; i++) {
            if (Unknown3E68[player][i] != Unknown395C) {
                unsigned int tick = Unknown3E68[player][i]->Unknown00->Unknown38;
                if (tick >= start && tick < end) {
                    int left = end - tick;
                    left = Unknown3E68[player][i]->Unknown04 - left;
                    if (left > 0) {
                        Unknown395C->Unknown04 += left;
                    }
                    cUnknown193118*& record = Unknown392C[player];
                    if (record) {
                        record->func_00198598(Unknown3E68[player][i]);
                    }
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
// 77.6%: SSX Tricky's source, not yet checked against this game's assembly.
// Gives up the slot that covers the current tick; whether there was one.
int cReplay::func_001968C0()
{
    for (int i = 0; i < Unknown394C[Unknown1C]; i++) {
        cUnknown193A78* slot = Unknown3E68[Unknown1C][i];
        int ticks = Unknown2C - slot->Unknown00->Unknown38;
        if (slot->Unknown04 >= ticks) {
            cUnknown193118*& record = Unknown392C[Unknown1C];
            if (record) {
                record->func_00198598(slot);
            }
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

INCLUDE_ASM("replay/replay", func_00198598__14cUnknown193118P14cUnknown193A78);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cUnknown193118::func_00198598(cUnknown193A78* slot)
{
    cUnknown193A78** p = Unknown08;
    int n = 3;
    do {
        if (*p == slot) {
            *p = 0;
        }
        n--;
        p++;
    } while (n >= 0);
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
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Saves what the player holds: a header (marker, how many slots, each slot's frame tick), then each slot.
void cUnknown193118::func_00198620(char** data)
{
    char* dest = *data;
    tUnknown193118Save save;
    save.Marker = 0x11111114;
    *data = dest + sizeof(save);
    save.Count = 0;
    for (int i = 0; i < 4; i++) {
        cUnknown193A78*& slot = Unknown08[i];
        if (slot) {
            save.Ticks[save.Count++] = slot->Unknown00->Unknown38;
        }
    }
    MEM_copy(dest, &save, sizeof(save));
    for (int i = 0; i < 4; i++) {
        cUnknown193A78* slot = Unknown08[i];
        if (slot) {
            slot->func_00198848(data);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001986F8__14cUnknown193118PPc);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Reads what func_00198620 saved.
bool cUnknown193118::func_001986F8(char** data)
{
    char* src = *data;
    tUnknown193118Save save;
    *data = src + sizeof(save);
    MEM_copy(&save, src, sizeof(save));
    for (int i = 0; i < save.Count; i++) {
        Unknown08[i] = D_002852F8.getGame()->Unknown40->func_001964A8(Unknown00, save.Ticks[i]);
        Unknown08[i]->func_00198900(data);
    }
    Unknown04 = 0;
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
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
bool cUnknown193A78::func_00198900(char** data)
{
    char* src = *data;
    tUnknown193A78Save save;
    *data = src + 0x20;
    MEM_copy(&save, src, 0x20);
    if (save.Index != -1) {
        Unknown00 = D_002852F8.getGame()->Unknown40->func_00195308(save.Index);
    } else {
        Unknown00 = 0;
    }
    Unknown08 = save.Type;
    Unknown04 = save.Unknown04;
    Unknown0C = save.Unknown0C;
    Unknown10 = save.Unknown10;
    Unknown18 = save.Player;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", startAutoReplay__7cReplay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cReplay::startAutoReplay()
{
    if (!AutoReplay && State != 9) {
        State = 9;
        D_00343050->BeginAllRiderSound();
    }
}
#endif

INCLUDE_ASM("replay/replay", stopAutoReplay__7cReplay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cReplay::stopAutoReplay()
{
    if (AutoReplay) {
        func_00195FF0();
        D_00343050->StopAllRiderSounds();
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
// 93.7%: SSX Tricky's source, not yet checked against this game's assembly.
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
// 86.6%: SSX Tricky's source, not yet checked against this game's assembly.
bool cReplay::getSaveData(char** data, int& size)
{
    if (WriteState == 17) {
        return false;
    }
    WriteSize = 0;
    WriteData = WriteBlock;
    do {
        writeBuffered();
        if (WriteSize < 0x4000) {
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
                writeCheckSumStart();
                break;
            case 15:
                writeCheckSum();
                break;
            case 16:
                WriteState++;
                break;
            case 17:
                break;
            }
        }
        if (WriteSize >= 0x4000) {
            break;
        }
    } while (WriteState != 17);
    size = WriteSize;
    *data = WriteBlock;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", writeHeaderStart__7cReplay);
#ifdef SKIP_ASM
// 90.0%: SSX Tricky's source, not yet checked against this game's assembly.
void cReplay::writeHeaderStart()
{
    tReplayManSaveHeader* header = reinterpret_cast<tReplayManSaveHeader*>(WriteTmp);
    header->NumSaveFrames = func_00195598();
    header->SaveFrameTicks = Unknown30;
    header->ReplayError = ReplayError;
    header->RecordTick = Unknown24;
    header->EndRecordTick = Unknown28;
    header->Players = D_002852F8.getGame()->Unknown1C->Unknown7C;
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
// 92.8%: SSX Tricky's source, not yet checked against this game's assembly.
// Gets ready to save the players' camera records.
void cReplay::func_001990C0()
{
    WriteIndex = 0;
    WriteIndexMax = D_002852F8.getGame()->Unknown1C->Unknown7C;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", func_001990F8__7cReplay);
#ifdef SKIP_ASM
// Saves the next player's camera record.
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
// 82.1%: SSX Tricky's source, not yet checked against this game's assembly.
// Saves the slots every player holds.
void cReplay::func_00199298()
{
    char* data = WriteTmp;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < Unknown394C[i]; j++) {
            Unknown3E68[i][j]->func_00198848(&data);
        }
    }
    writeSetup(WriteTmp, data - WriteTmp);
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

INCLUDE_ASM("replay/replay", load__7cReplayPPc);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Loads a saved replay, moving *data past it, and gets ready to play it back. Fails if it was saved with a
// different number of players.
bool cReplay::load(char** data)
{
    tReplayManSaveHeader* header = reinterpret_cast<tReplayManSaveHeader*>(*data);
    if (header->Players != D_002852F8.getGame()->Unknown1C->Unknown7C) {
        return false;
    }
    Unknown30 = header->SaveFrameTicks;
    Loaded = true;
    ReplayError = header->ReplayError != 0;
    Unknown24 = header->RecordTick;
    Unknown28 = header->EndRecordTick;
    for (int i = 0; i < 4; i++) {
        Unknown394C[i] = 0;
    }
    Unknown2C = 0;
    *data = reinterpret_cast<char*>(header + 1);
    Unknown1C = header->Player;
    Unknown08 = 0;
    Unknown14 = 0;
    for (int i = 0; i < D_002852F8.getGame()->Unknown1C->Unknown7C; i++) {
        MEM_copy(&Unknown50[i], *data, sizeof(cUnknown194D18));
        *data += sizeof(cUnknown194D18);
    }
    for (int i = 0; i < header->NumSaveFrames; i++) {
        cReplayFrame* frame = allocReplayFrame();
        if (Unknown08) {
            Unknown08->Next = frame;
            frame->Prev = Unknown08;
            Unknown08 = frame;
        } else {
            Unknown00 = frame;
            Unknown08 = frame;
        }
        frame->loadFrame(data);
    }
    for (int i = 0; i < 4; i++) {
        Unknown394C[i] = 0;
        while (Unknown394C[i] < header->SlotCounts[i]) {
            Unknown3E68[i][Unknown394C[i]] = Unknown3964;
            Unknown3964 = Unknown3964->Unknown14;
            Unknown3E68[i][Unknown394C[i]]->func_0019A6C0();
            Unknown3E68[i][Unknown394C[i]]->func_00198900(data);
            Unknown394C[i]++;
        }
    }
    for (int i = 0; i < header->Players; i++) {
        cReplayCache*& cache = Caches[i];
        if (cache) {
            cache->load(data);
        }
    }
    for (int i = 0; i < header->Players; i++) {
        cUnknown193118*& player = Unknown392C[i];
        if (player) {
            player->func_001986F8(data);
        }
    }
    Unknown3928 = 0;
    State = 8;
    Unknown20 = 1;
    for (int i = 0; i < D_002852F8.getGame()->Unknown1C->Unknown88; i++) {
        D_002852F8.getGame()->func_001814A8(i)->Unknown5AE0->func_00135EB8();
    }
    return true;
}
#endif

INCLUDE_ASM("replay/replay", func_00199C10__14cUnknown194D18);
#ifdef SKIP_ASM
// 92.1%: SSX Tricky's source, not yet checked against this game's assembly.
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
// 71.1%: SSX Tricky's source, not yet checked against this game's assembly.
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
// 97.0%: SSX Tricky's source, not yet checked against this game's assembly.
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
// 79.0%: SSX Tricky's source, not yet checked against this game's assembly.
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
// 94.1%: SSX Tricky's source, not yet checked against this game's assembly.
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
// 91.5%: SSX Tricky's source, not yet checked against this game's assembly.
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
// 71.4%: SSX Tricky's source, not yet checked against this game's assembly.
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
// 55.0%: SSX Tricky's source, not yet checked against this game's assembly.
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
    ASSERT(Slots[Current]->Unknown00);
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
// 68.0%: SSX Tricky's source, not yet checked against this game's assembly.
int cUnknown195440::func_0019A428()
{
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
// 98.3%: SSX Tricky's source, not yet checked against this game's assembly.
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
// 74.8%: SSX Tricky's source, not yet checked against this game's assembly.
void cUnknown1956B0::func_0019A6A8()
{
    MEM_fill(this, 0, sizeof(cUnknown1956B0));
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

