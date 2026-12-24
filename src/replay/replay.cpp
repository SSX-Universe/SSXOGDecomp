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
#include "ui/overlaytextcolours.h"
#include <huff.h>
#include <string.h>

// The base the replay saves pointers into the game's table of references against (unnamed).
extern char* D_0034649C;

// How a reference to a table entry is saved in a replay frame: its index, and what the entry holds.
struct tReplayRefRecord {
    int Id;
    unsigned short Flags;
    unsigned short Valid;
};

int func_00192D20(cBxReplayFrame* frame);

// The buckets a replay frame restores node by node.
extern const int D_0038AAC0[4];

void func_0023D5B0(cBxReplayFrame* data);
void func_0023D5C0(cBxReplayFrame* data);
void func_0015F700(int a, int b);
void func_0015F830(int value);
int func_0015F828();
// Set while the replay keeps more than one camera setting per player (unnamed).
extern int D_0032CA4C;
void func_0015C970();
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

INCLUDE_ASM("replay/replay", func_00193C38__7cReplayii);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
cReplayFrame* cReplay::func_00193C38(int ticks, int arg)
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
    D_00337C58->Unknown730->Unknown30->func_0014FE18();
    D_00337C58->Unknown730->Unknown30->func_00150428();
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
        D_00337C58->Unknown730->Unknown38->func_001A7860(7, -1);
        D_00337C58->Unknown730->Unknown38->func_001A7860(4, -1);
        D_00337C58->Unknown730->Unknown1C->func_001128B8();
        if (AutoReplay && Unknown3928) {
            int index = Unknown38E0.func_0019A3C0()->Unknown18;
            cBoarder* rider = D_00337C58->Unknown730->Unknown1C->Unknown8C[index];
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
        D_00337C58->Unknown730->PostAI->func_001147F8();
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
                Unknown1C = D_00337C58->Unknown730->Unknown68;
                if (Unknown1C < 0) {
                    Unknown1C = 0;
                }
                Unknown3928 = 0;
                Unknown2C = 0;
                func_001939F8();
                func_00194DE8(1);
                cBoarder* rider = D_00337C58->Unknown730->Unknown1C->Unknown8C[Unknown1C];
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
        D_00337C58->Unknown730->PostAI->func_001147F8();
    } else if (Unknown2C % 10 == 0) {
        D_00337C58->Unknown730->Unknown30->func_0014FE18();
        D_00337C58->Unknown730->Unknown30->func_00150428();
    }
    Unknown2C++;
}
#endif

INCLUDE_ASM("replay/replay", func_00195188__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00195188()
{
    Unknown50[Unknown1C].func_0019A348();
}
#endif

INCLUDE_ASM("replay/replay", func_001951A8__7cReplayUi);
#ifdef SKIP_ASM
int cReplay::func_001951A8(unsigned int tick)
{
    return Unknown50[Unknown1C].func_00199CE8(tick);
}
#endif

INCLUDE_ASM("replay/replay", func_001951E0__7cReplayUi);
#ifdef SKIP_ASM
void cReplay::func_001951E0(unsigned int tick)
{
    Unknown50[Unknown1C].func_0019A018(tick);
}
#endif

INCLUDE_ASM("replay/replay", func_00195200__7cReplay);
#ifdef SKIP_ASM
int cReplay::func_00195200()
{
    return Unknown50[Unknown1C].func_0019A140();
}
#endif

INCLUDE_ASM("replay/replay", func_00195238__7cReplayi);
#ifdef SKIP_ASM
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
void cReplay::func_001952C8()
{
    for (int i = 0; i < 4; i++) {
        Unknown50[i].func_00199CA0(i);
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
    if (D_00337C58->Unknown730->func_0017F0F8()) {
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
        D_00337C58->Unknown730->Unknown14->func_00115DF0();
        func_00115FE8(D_00337C58->Unknown730->Unknown14);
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
                D_00337C58->Unknown730->Unknown30->func_0014FE18();
                D_00337C58->Unknown730->Unknown30->func_00150428();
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
        D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175EB8(1);
        Unknown38E0.func_0019A688();
        Unknown1C = D_00337C58->Unknown730->Unknown68;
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
// Makes the record of a player in the first free place, or gives 0 when all four are taken.
cUnknown193118* cReplay::func_00195E20(int player)
{
    for (int i = 0; i < 4; i++) {
        if (Unknown392C[i] == 0) {
            Unknown392C[i] = new ("PlayerSnapShot", 0x40000000) cUnknown193118(player);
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
#ifdef SKIP_ASM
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
            D_00337C58->Unknown730->PostAI->func_001147F8();
            State = 13;
        } else {
            if (Unknown14) {
                freeReplayFrame(Unknown14);
                Unknown14 = 0;
            }
            D_00337C58->Unknown730->PostAI->func_001147F8();
            State = 0;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", addCache__7cReplay);
#ifdef SKIP_ASM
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
#ifdef SKIP_ASM
// Gives a player's slot back to the free ones.
void cReplay::func_001963E0(int player, cUnknown193A78* slot)
{
    if (slot->Unknown00) {
        slot->Unknown00->Unknown30--;
        D_00337C58->Unknown730->Unknown40->func_00191728(slot->Unknown00);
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
#ifdef SKIP_ASM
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
#ifdef SKIP_ASM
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

INCLUDE_ASM("replay/replay", reset__12cReplayCache);

INCLUDE_ASM("replay/replay", func_00196A58);

INCLUDE_ASM("replay/replay", func_00196A80);

INCLUDE_ASM("replay/replay", moveTo__12cReplayCacheUi);

INCLUDE_ASM("replay/replay", updateControlCmd__12cReplayCacheR11tControlCmd);
#ifdef SKIP_ASM
bool cReplayCache::updateControlCmd(tControlCmd& cmd)
{
    bool ret = false;
    switch (D_00337C58->Unknown730->Unknown40->State) {
    case 0:
        if (D_00337C58->Unknown730->Unknown40->EndReplay || D_00337C58->Unknown730->Unknown40->Loaded
            || D_00337C58->Unknown730->Unknown40->ReplayError) {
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

INCLUDE_ASM("replay/replay", func_00196CE0);

INCLUDE_ASM("replay/replay", func_00196D58);

INCLUDE_ASM("replay/replay", addControlCmd__12cReplayCacheRC11tControlCmd);

INCLUDE_ASM("replay/replay", getControlCmd__12cReplayCacheR11tControlCmd);
#ifdef SKIP_ASM
bool cReplayCache::getControlCmd(tControlCmd& cmd)
{
    MEM_fill(&cmd, 0, 4);
    if (PlaybackCursor >= RecordCursor) {
        return false;
    }
    if (PlaybackLeft <= 0) {
        PlaybackLeft = Counts[PlaybackCursor];
    }
    cmd = Commands[PlaybackCursor];
    if (--PlaybackLeft <= 0) {
        PlaybackCursor++;
    }
    return true;
}
#endif

INCLUDE_ASM("replay/replay", func_00196FE8);

INCLUDE_ASM("replay/replay", func_00197008);

INCLUDE_ASM("replay/replay", func_00197040);

INCLUDE_ASM("replay/replay", func_00197110);

INCLUDE_ASM("replay/replay", func_00197148);

INCLUDE_ASM("replay/replay", func_00197190);

INCLUDE_ASM("replay/replay", func_001971D8);

INCLUDE_ASM("replay/replay", func_00197218__14cBxReplayFrame);

INCLUDE_ASM("replay/replay", func_00197248__14cBxReplayFrame);

INCLUDE_ASM("replay/replay", func_00197320__14cBxReplayFrame);

INCLUDE_ASM("replay/replay", func_00197388__14cBxReplayFrame);

INCLUDE_ASM("replay/replay", func_001973A0__14cBxReplayFrame);

INCLUDE_ASM("replay/replay", write__14cBxReplayFramePCci);

INCLUDE_ASM("replay/replay", func_00197578__14cBxReplayFrameP14cBxReplayFramei);

INCLUDE_ASM("replay/replay", func_00197610__14cBxReplayFramePCci);

INCLUDE_ASM("replay/replay", func_00197738__14cBxReplayFramei);

INCLUDE_ASM("replay/replay", read__14cBxReplayFramePci);

INCLUDE_ASM("replay/replay", func_001979A0__14cBxReplayFramePci);
#ifdef SKIP_ASM
void cBxReplayFrame::func_001979A0(char* data, int size)
{
    char* save = ReadData;
    read(data, size);
    ReadData = save;
}
#endif

INCLUDE_ASM("replay/replay", func_001979E8__14cBxReplayFramei);

INCLUDE_ASM("replay/replay", func_00197A98__14cBxReplayFrame);

INCLUDE_ASM("replay/replay", func_00197B20__14cBxReplayFrame);

INCLUDE_ASM("replay/replay", func_00197B58__14cBxReplayFramePPcPCc);

INCLUDE_ASM("replay/replay", func_00197C30__FP14cBxReplayFrameT0);

INCLUDE_ASM("replay/replay", func_00197CA0__FP14cBxReplayFrameP10cBxObjNodeT0);

INCLUDE_ASM("replay/replay", func_00197D48__FP14cBxReplayFrameT0);
#ifdef SKIP_ASM
char* func_00197D48(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    int offset;
    data->read(reinterpret_cast<char*>(&offset), 4);
    return D_0034649C + offset;
}
#endif

INCLUDE_ASM("replay/replay", func_00197D80__FP14cBxReplayFrameT0);
#ifdef SKIP_ASM
char* func_00197D80(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    int offset;
    data->read(reinterpret_cast<char*>(&offset), 4);
    return D_0034649C + offset;
}
#endif

INCLUDE_ASM("replay/replay", func_00197DB8__FP14cBxReplayFrameP17cAIUnknownRefItemT0);

INCLUDE_ASM("replay/replay", func_00197E00__FP14cBxReplayFrameP10cBxObjNodeP17cAIUnknownRefItemT0);

INCLUDE_ASM("replay/replay", func_00197E68__FP14cBxReplayFramePcT0);
#ifdef SKIP_ASM
void func_00197E68(cBxReplayFrame* unused, char* pointer, cBxReplayFrame* data)
{
    int offset = pointer - D_0034649C;
    data->write(reinterpret_cast<const char*>(&offset), 4);
}
#endif

INCLUDE_ASM("replay/replay", func_00197EA0__FP14cBxReplayFramePcT0);
#ifdef SKIP_ASM
void func_00197EA0(cBxReplayFrame* unused, char* pointer, cBxReplayFrame* data)
{
    int offset = pointer - D_0034649C;
    data->write(reinterpret_cast<const char*>(&offset), 4);
}
#endif

INCLUDE_ASM("replay/replay", func_00197ED8);

INCLUDE_ASM("replay/replay", func_00197F28);

INCLUDE_ASM("replay/replay", func_00197F88);

INCLUDE_ASM("replay/replay", clearFrame__12cReplayFrame);

INCLUDE_ASM("replay/replay", func_00197FD8__12cReplayFrame);

INCLUDE_ASM("replay/replay", func_00198008);

INCLUDE_ASM("replay/replay", func_00198028);

INCLUDE_ASM("replay/replay", __14cUnknown193118i);
#ifdef SKIP_ASM
cUnknown193118::cUnknown193118(int player)
{
    Unknown00 = player;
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
    Unknown04 = 0;
    Unknown18 = 0;
    int n = 3;
    cUnknown193A78** p = &Unknown08[3];
    do {
        *p = 0;
        n--;
        p--;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("replay/replay", func_00198168__14cUnknown193118);
#ifdef SKIP_ASM
void cUnknown193118::func_00198168()
{
    func_001982E0();
    for (int i = 0; i < 4; i++) {
        if (Unknown08[i]) {
            D_00337C58->Unknown730->Unknown40->func_001963E0(Unknown00, Unknown08[i]);
            Unknown08[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001981F8);

INCLUDE_ASM("replay/replay", func_00198208);

INCLUDE_ASM("replay/replay", func_001982B8__14cUnknown193118);

INCLUDE_ASM("replay/replay", func_001982E0__14cUnknown193118);

INCLUDE_ASM("replay/replay", func_00198338);

INCLUDE_ASM("replay/replay", func_00198398);

INCLUDE_ASM("replay/replay", func_001983E8);

INCLUDE_ASM("replay/replay", func_00198460);

INCLUDE_ASM("replay/replay", func_00198598__14cUnknown193118P14cUnknown193A78);
#ifdef SKIP_ASM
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

INCLUDE_ASM("replay/replay", func_001985C0);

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
#ifdef SKIP_ASM
// Reads what func_00198620 saved.
bool cUnknown193118::func_001986F8(char** data)
{
    char* src = *data;
    tUnknown193118Save save;
    *data = src + sizeof(save);
    MEM_copy(&save, src, sizeof(save));
    for (int i = 0; i < save.Count; i++) {
        Unknown08[i] = D_00337C58->Unknown730->Unknown40->func_001964A8(Unknown00, save.Ticks[i]);
        Unknown08[i]->func_00198900(data);
    }
    Unknown04 = 0;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", func_001987D0);

INCLUDE_ASM("replay/replay", func_00198810__14cUnknown193A78i);
#ifdef SKIP_ASM
void cUnknown193A78::func_00198810(int frames)
{
    Unknown04 = D_00337C58->Unknown730->Unknown40->Unknown2C - frames + 60;
}
#endif

INCLUDE_ASM("replay/replay", func_00198840);

INCLUDE_ASM("replay/replay", func_00198848__14cUnknown193A78PPc);
#ifdef SKIP_ASM
void cUnknown193A78::func_00198848(char** data)
{
    char* dest = *data;
    tUnknown193A78Save save;
    save.Marker = 0x11111115;
    *data = dest + 0x20;
    if (Unknown00) {
        save.Type = Unknown08;
        save.Tick = Unknown00->Unknown38;
        save.Unknown04 = Unknown04;
        save.Unknown0C = Unknown0C;
        save.Unknown10 = Unknown10;
        save.Index = D_00337C58->Unknown730->Unknown40->func_00191038(Unknown00);
        save.Player = Unknown18;
    } else {
        Unknown08 = 0;
        save.Tick = 0xFFFFFFFF;
        save.Index = -1;
        save.Unknown04 = 0;
        save.Unknown0C = 0.0f;
        save.Unknown10 = 0.0f;
        save.Player = 0;
    }
    MEM_copy(dest, &save, 0x20);
}
#endif

INCLUDE_ASM("replay/replay", func_00198900__14cUnknown193A78PPc);
#ifdef SKIP_ASM
bool cUnknown193A78::func_00198900(char** data)
{
    char* src = *data;
    tUnknown193A78Save save;
    *data = src + 0x20;
    MEM_copy(&save, src, 0x20);
    if (save.Index != -1) {
        Unknown00 = D_00337C58->Unknown730->Unknown40->func_00195308(save.Index);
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
        if (!D_00337C58->Unknown730->Unknown40->Loaded) {
            func_00196768();
            Unknown14 = func_00193C38(Unknown24, 1);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00198AF0);

INCLUDE_ASM("replay/replay", initSave__7cReplay);
#ifdef SKIP_ASM
void cReplay::initSave()
{
    WriteBlock = static_cast<char*>(operator new(0x4000, "WriteBlock", 0x10));
    WriteTmp = new ("WriteTmp", 0x10) char[0xC800];
    WriteState = 0;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteSize = 0;
    WriteData = 0;
    WriteIndex = 0;
    WriteIndexMax = 0;
    WriteFrame = 0;
    WriteBlockData = 0;
    WriteBlockDataSize = 0;
    WriteCmdFrame = 0;
    Unknown5DAC = 0;
    WriteCacheSave = 0;
    WriteSaveSize = 0;
    WriteRemaining = 0;
    WriteCheckSum.Size = 0;
    WriteCheckSum.CheckSum = 0xDEADBEEF;
}
#endif

INCLUDE_ASM("replay/replay", writeBuffered__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeBuffered()
{
    if (WriteSrc && WriteSrcSize > 0) {
        int size = WriteSrcSize <? (0x4000 - WriteSize);
        if (size > 0) {
            MEM_copy(WriteData, WriteSrc, size);
            WriteData += size;
            WriteSrc += size;
            WriteSrcSize -= size;
            WriteSize += size;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", getSaveData__7cReplayPPcRi);
#ifdef SKIP_ASM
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
void cReplay::writeHeaderStart()
{
    tReplayManSaveHeader* header = reinterpret_cast<tReplayManSaveHeader*>(WriteTmp);
    header->NumSaveFrames = func_00195598();
    header->SaveFrameTicks = Unknown30;
    header->ReplayError = ReplayError;
    header->RecordTick = Unknown24;
    header->EndRecordTick = Unknown28;
    header->Players = D_00337C58->Unknown730->Unknown1C->Unknown7C;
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

INCLUDE_ASM("replay/replay", func_001990C0__7cReplay);
#ifdef SKIP_ASM
// Gets ready to save the players' camera records.
void cReplay::func_001990C0()
{
    WriteIndex = 0;
    WriteIndexMax = D_00337C58->Unknown730->Unknown1C->Unknown7C;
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
        int index = WriteIndex++;
        writeSetup(reinterpret_cast<char*>(&Unknown50[index]), sizeof(cUnknown194D18));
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
    WriteCacheSave = 0;
    Unknown5DAC = 0;
    WriteCmdFrame = 0;
    WriteCmdFrameSize = 0;
    Unknown5DB0 = 0;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeInput__7cReplay);
#ifdef SKIP_ASM
// Queues the next piece of the input caches: each cache's header, then its commands and their run lengths,
// Huffman-compressed.
void cReplay::writeInput()
{
    if (WriteCacheSave) {
        writeSetup(reinterpret_cast<char*>(WriteCacheSave), sizeof(tReplayCacheSave));
        WriteCacheSave = 0;
    } else if (WriteCmdFrame) {
        int options = 0;
        int size = HUFF_encode(WriteCmdFrame, WriteCmdFrameSize, WriteTmp + 4, &options);
        *reinterpret_cast<int*>(WriteTmp) = size;
        writeSetup(WriteTmp, size + 4);
        WriteCmdFrame = 0;
    } else if (Unknown5DAC) {
        int options = 0;
        int size = HUFF_encode(Unknown5DAC, Unknown5DB0, WriteTmp + 4, &options);
        *reinterpret_cast<int*>(WriteTmp) = size;
        writeSetup(WriteTmp, size + 4);
        Unknown5DAC = 0;
    } else if (WriteIndex < WriteIndexMax) {
        WriteCmdFrame = 0;
        Unknown5DAC = 0;
        WriteCacheSave = 0;
        WriteCmdFrameSize = 0;
        Unknown5DB0 = 0;
        cReplayCache*& slot = Caches[WriteIndex];
        cReplayCache* cache = slot;
        if (cache) {
            WriteCmdFrame = cache->Commands;
            WriteCmdFrameSize = sizeof(cache->Commands);
            Unknown5DAC = cache->Counts;
            Unknown5DB0 = 0x1999;
            WriteCacheSave = reinterpret_cast<tReplayCacheSave*>(WriteTmp);
            WriteCacheSave->Type = 0x11111112;
            WriteCacheSave->RecordCursor = cache->RecordCursor;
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
    writeSetup(WriteTmp, data - WriteTmp);
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writePadStart__7cReplay);

INCLUDE_ASM("replay/replay", writePad__7cReplay);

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
    if (header->Players != D_00337C58->Unknown730->Unknown1C->Unknown7C) {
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
    for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->Unknown7C; i++) {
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
    for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->Unknown88; i++) {
        D_00337C58->Unknown730->func_001814A8(i)->Unknown5AE0->func_00135EB8();
    }
    return true;
}
#endif

INCLUDE_ASM("replay/replay", func_00199C10__14cUnknown194D18);
#ifdef SKIP_ASM
// The tick of the last entry, or 0.
unsigned int cUnknown194D18::func_00199C10()
{
    if (D_0032CA4C && Count > 0) {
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

INCLUDE_ASM("replay/replay", func_00199CA0__14cUnknown194D18i);
#ifdef SKIP_ASM
// Starts the record with the replay camera's first settings for the player.
void cUnknown194D18::func_00199CA0(int player)
{
    func_00199C98();
    func_0015F700(1, player);
    func_00199CE8(0);
    func_0015F700(0, player);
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
    if (D_0032CA4C) {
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
    if (D_0032CA4C) {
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
    if (D_0032CA4C) {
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
    if (D_0032CA4C) {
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
// Moves to the next entry once its tick is reached.
int cUnknown194D18::func_0019A2A8(unsigned int tick)
{
    if (D_0032CA4C) {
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
    if (D_0032CA4C) {
        return Entries[index].Tick;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_0019A348__14cUnknown194D18);
#ifdef SKIP_ASM
// Gives the current entry's settings to the replay camera.
void cUnknown194D18::func_0019A348()
{
    tUnknown194D18Entry* entry = &Default;
    if (D_0032CA4C) {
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
    return Slots[Current];
}
#endif

INCLUDE_ASM("replay/replay", func_0019A3E0__14cUnknown195440);
#ifdef SKIP_ASM
// The tick the current slot's frame starts at.
unsigned int cUnknown195440::func_0019A3E0()
{
    return Slots[Current]->Unknown00->Unknown38;
}
#endif

INCLUDE_ASM("replay/replay", func_0019A400__14cUnknown195440);
#ifdef SKIP_ASM
// The tick the current slot ends at.
unsigned int cUnknown195440::func_0019A400()
{
    return Slots[Current]->Unknown00->Unknown38 + Slots[Current]->Unknown04;
}
#endif

INCLUDE_ASM("replay/replay", func_0019A428__14cUnknown195440);
#ifdef SKIP_ASM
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
cReplayFrame* cUnknown195440::func_0019A540()
{
    return Slots[Current]->Unknown00;
}
#endif

INCLUDE_ASM("replay/replay", func_0019A558__14cUnknown195440P14cUnknown193A78);
#ifdef SKIP_ASM
void cUnknown195440::func_0019A558(cUnknown193A78* slot)
{
    if (Count < 10) {
        Slots[Count++] = slot;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_0019A580);

INCLUDE_ASM("replay/replay", func_0019A598);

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
    MEM_fill(this, 0, sizeof(cUnknown1956B0));
}
#endif

INCLUDE_ASM("replay/replay", func_0019A6B8);

INCLUDE_ASM("replay/replay", func_0019A6C0__14cUnknown193A78);
#ifdef SKIP_ASM
void cUnknown193A78::func_0019A6C0()
{
    func_00193A78();
}
#endif

INCLUDE_ASM("replay/replay", _$_14cUnknown193A78);
#ifdef SKIP_ASM
cUnknown193A78::~cUnknown193A78()
{
}
#endif

INCLUDE_ASM("replay/replay", func_0019A6E8);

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

