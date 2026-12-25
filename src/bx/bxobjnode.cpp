// Descriptive file name (the real one isn't known; it is the SSX Tricky decomp's name for the same code).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "bxobjnode.h"
#endif
#include "bx/bxobjnode.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "object/counternode.h"
#include "realmem.h"

// The application object and the running game, as far as this file uses them. In this game the application is
// a global object (0x002852F8, 0x788 bytes), not something reached through a pointer as in Tricky, so retail
// reads its members at absolute addresses; the running game is its member at 0x6EC (0x730 in Tricky's
// cApplication, which is 0x44 bytes longer). These stand in for cApplication and cGame until their headers are
// brought over and checked. (The real names of the two game structs aren't known.)
struct tGameUnknown14 {
    /* 0x00 */ char Unknown00[0x18];
    /* 0x18 */ unsigned int Unknown18; // what a new node takes as its section id (Tricky: the game's tick)
    /* 0x1C */ unsigned int ObjNodeSortIndex; // Tricky's names: static members of cBxSortObjNode there
    /* 0x20 */ unsigned int ObjNodeNoSortIndex;
};
struct tGameUnknown {
    /* 0x00 */ char Unknown00[0x14];
    /* 0x14 */ tGameUnknown14* Unknown14;
};
struct tApplicationUnknown {
    /* 0x000 */ char Unknown000[0x6EC];
    /* 0x6EC */ tGameUnknown* Unknown6EC; // the running game
    /* 0x6F0 */ char Unknown6F0[0x98];
};
extern tApplicationUnknown D_002852F8;

// An animating course object, as far as func_00186198 needs it (Tricky's classes: the state precedes the
// controller node, and is 0x30 bytes here too).
class cAnimObjectNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ char Unknown08[0x28];
};
class cAnimObjectNode : public cAnimObjectNodeState, public cControllerNode {
public:
    cAnimObjectNode(int bucket, cBxReplayFrame* data);
};


// Their definitions: the bucket manager.
cBucketMan gBucketMan;
#endif

INCLUDE_ASM("bx/bxobjnode", __10cBxObjNodei);
#ifdef SKIP_ASM
cBxObjNode::cBxObjNode(const int bucket)
{
    gBucketMan.add(this, bucket);
}
#endif

INCLUDE_ASM("bx/bxobjnode", __10cBxObjNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cBxObjNode::cBxObjNode(const int bucket, cBxReplayFrame* data)
{
    gBucketMan.add(this, bucket);
}
#endif

INCLUDE_ASM("bx/bxobjnode", _$_10cBxObjNode);
#ifdef SKIP_ASM
cBxObjNode::~cBxObjNode()
{
    gBucketMan.remove(this);
}
#endif

INCLUDE_ASM("bx/bxobjnode", __14cBxTypeObjNodeii);
#ifdef SKIP_ASM
cBxTypeObjNode::cBxTypeObjNode(const int bucket, const int type) : cBxObjNode(bucket)
{
    ObjNodeType = type;
}
#endif

INCLUDE_ASM("bx/bxobjnode", __14cBxTypeObjNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cBxTypeObjNode::cBxTypeObjNode(const int bucket, cBxReplayFrame* data) : cBxObjNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cBxTypeObjNodeState*>(this)), sizeof(cBxTypeObjNodeState));
    ASSERT(StateSize == sizeof(cBxTypeObjNodeState));
}
#endif

INCLUDE_ASM("bx/bxobjnode", __14cBxSortObjNodeii);
#ifdef SKIP_ASM
// Dead nodes (type 5) are numbered separately from the others.
cBxSortObjNode::cBxSortObjNode(const int bucket, const int type) : cBxTypeObjNode(bucket, type)
{
    if (type == 5) {
        SortIndex = nextNoSortIndex();
    } else {
        SortIndex = nextSortIndex();
    }
    tGameUnknown* game = D_002852F8.Unknown6EC;
    ASSERT(game);
    SectionId = game->Unknown14->Unknown18;
}
#endif

INCLUDE_ASM("bx/bxobjnode", __14cBxSortObjNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cBxSortObjNode::cBxSortObjNode(const int bucket, cBxReplayFrame* data) : cBxTypeObjNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cBxSortObjNodeState*>(this)), sizeof(cBxSortObjNodeState));
    ASSERT(cBxSortObjNodeState::StateSize == sizeof(cBxSortObjNodeState));
}
#endif

INCLUDE_ASM("bx/bxobjnode", _$_14cBxSortObjNode);
#ifdef SKIP_ASM
cBxSortObjNode::~cBxSortObjNode()
{
}
#endif

INCLUDE_ASM("bx/bxobjnode", nextSortIndex__14cBxSortObjNode);
#ifdef SKIP_ASM
unsigned int cBxSortObjNode::nextSortIndex()
{
    tGameUnknown* game = D_002852F8.Unknown6EC;
    ASSERT(game);
    return game->Unknown14->ObjNodeSortIndex++;
}
#endif

INCLUDE_ASM("bx/bxobjnode", nextNoSortIndex__14cBxSortObjNode);
#ifdef SKIP_ASM
unsigned int cBxSortObjNode::nextNoSortIndex()
{
    tGameUnknown* game = D_002852F8.Unknown6EC;
    ASSERT(game);
    return game->Unknown14->ObjNodeNoSortIndex++;
}
#endif

INCLUDE_ASM("bx/bxobjnode", func_00186198__FR15cControllerNode);
#ifdef SKIP_ASM
// The animated object a controller node is part of. The node must have bit 8 of its type set.
cAnimObjectNode& func_00186198(cControllerNode& node)
{
    ASSERT(node.func_00186CA0());
    return static_cast<cAnimObjectNode&>(node);
}
#endif

INCLUDE_ASM("bx/bxobjnode", func_001861B0__FR14cBxTypeObjNode);
#ifdef SKIP_ASM
// Nothing calls it. Perhaps the same cast as func_00186198 for a class that begins with its node: it reads the
// node's type for an assert and returns the node. What the assert compares the type with isn't in the code
// any more; it is nothing that needed loading, so zero is the likeliest.
cBxTypeObjNode& func_001861B0(cBxTypeObjNode& node)
{
    ASSERT(node.func_00186CB0(0));
    return node;
}
#endif

INCLUDE_ASM("bx/bxobjnode", writeToReplayFrame__14cBxTypeObjNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxTypeObjNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxTypeObjNodeState* state = this;
    state->StateSize = sizeof(cBxTypeObjNodeState);
    state->StateMarker = 0xDEADBEFC;
    data->write(reinterpret_cast<const char*>(state), sizeof(cBxTypeObjNodeState));
}
#endif

INCLUDE_ASM("bx/bxobjnode", writeToReplayFrame__14cBxSortObjNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxSortObjNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxTypeObjNode::writeToReplayFrame(data);
    cBxSortObjNodeState* state = this;
    state->StateSize = sizeof(cBxSortObjNodeState);
    state->StateMarker = 0xDEADBEFB;
    data->write(reinterpret_cast<const char*>(state), sizeof(cBxSortObjNodeState));
}
#endif

INCLUDE_ASM("bx/bxobjnode", __10cBucketMan);
#ifdef SKIP_ASM
cBucketMan::cBucketMan()
{
    Buckets = 0;
    NumBuckets = 0;
}
#endif

INCLUDE_ASM("bx/bxobjnode", init__10cBucketMani);
#ifdef SKIP_ASM
void cBucketMan::init(int numBuckets)
{
    Buckets = new ("Buckets", 0) tBucketHeader[numBuckets];
    NumBuckets = numBuckets;
    for (int i = 0; i < NumBuckets; i++) {
        tBucketHeader* b = &Buckets[i];
        b->Flags = 0;
        b->Head.Next = &b->Tail;
        b->Tail.Prev = &b->Head;
        b->AddHead.Next = &b->AddTail;
        b->AddTail.Prev = &b->AddHead;
        b->Head.Prev = 0;
        b->Tail.Next = 0;
        b->AddHead.Prev = 0;
        b->AddTail.Next = 0;
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", purge__10cBucketMan);
#ifdef SKIP_ASM
void cBucketMan::purge()
{
    for (int i = 0; i < NumBuckets; i++) {
        purgeBucket(i);
    }
    delete[] Buckets;
    Buckets = 0;
    NumBuckets = 0;
}
#endif

INCLUDE_ASM("bx/bxobjnode", add__10cBucketManP10cBxObjNodei);
#ifdef SKIP_ASM
// Links a node in at the front of the main list of a bucket, or of its waiting list while flag 1 is set.
void cBucketMan::add(cBxObjNode* node, const int bucket)
{
    ASSERT(bucket >= 0 && bucket < NumBuckets);
    if (Buckets[bucket].Flags & 1) {
        node->Next = Buckets[bucket].AddHead.Next;
        Buckets[bucket].AddHead.Next->Prev = node;
        node->Prev = &Buckets[bucket].AddHead;
        Buckets[bucket].AddHead.Next = node;
    } else {
        node->Next = Buckets[bucket].Head.Next;
        Buckets[bucket].Head.Next->Prev = node;
        node->Prev = &Buckets[bucket].Head;
        Buckets[bucket].Head.Next = node;
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", mergeBucket__10cBucketMani);
#ifdef SKIP_ASM
// Moves the waiting nodes into the main list in sorted order; a node equal to one already there replaces it.
void cBucketMan::mergeBucket(int bucket)
{
    cBxObjNode* node = addfirst(bucket);
    while (node != 0) {
        cBxObjNode* waiting = addnext(node, bucket);
        node->Prev->Next = node->Next;
        node->Next->Prev = node->Prev;
        cBxObjNode* other;
        for (other = last(bucket); other != 0; other = prev(other, bucket)) {
            if (node->compare(other)) {
                if (node->equal(other)) {
                    node->Next = other->Next;
                    other->Next->Prev = node;
                    node->Prev = other->Prev;
                    other->Prev->Next = node;
                    other->Next = 0;
                    other->Prev = 0;
                    delete other;
                } else {
                    node->Next = other->Next;
                    other->Next->Prev = node;
                    node->Prev = other;
                    other->Next = node;
                }
                break;
            }
        }
        if (other == 0) {
            node->Next = Buckets[bucket].Head.Next;
            Buckets[bucket].Head.Next->Prev = node;
            node->Prev = &Buckets[bucket].Head;
            Buckets[bucket].Head.Next = node;
        }
        node = waiting;
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", remove__10cBucketManP10cBxObjNode);
#ifdef SKIP_ASM
// Unlinks a node from its bucket list; nodes that aren't linked are left alone.
void cBucketMan::remove(cBxObjNode* node)
{
    if (node->Next != 0 && node->Prev != 0) {
        node->Prev->Next = node->Next;
        node->Next->Prev = node->Prev;
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", unlink__10cBucketManP10cBxObjNode);
#ifdef SKIP_ASM
void cBucketMan::unlink(cBxObjNode* node)
{
    remove(node);
    node->Next = 0;
    node->Prev = 0;
}
#endif

INCLUDE_ASM("bx/bxobjnode", func_001866A8__10cBucketManP10cBxObjNodei);
#ifdef SKIP_ASM
void cBucketMan::func_001866A8(cBxObjNode* node, int bucket)
{
    ASSERT(node);
    remove(node);
    add(node, bucket);
}
#endif

INCLUDE_ASM("bx/bxobjnode", func_001866F8__10cBucketManii);
#ifdef SKIP_ASM
// Moves every node of fromBucket to bucket, then merges the bucket if it is collecting new nodes.
void cBucketMan::func_001866F8(int bucket, int fromBucket)
{
    cBxObjNode* node = first(fromBucket);
    while (node != 0) {
        cBxObjNode* nextNode = next(node, fromBucket);
        remove(node);
        add(node, bucket);
        node = nextNode;
    }
    if (Buckets[bucket].Flags & 1) {
        mergeBucket(bucket);
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", first__10cBucketMani);
#ifdef SKIP_ASM
// Returns the first node in a bucket's main list, or 0 when the list is empty.
cBxObjNode* cBucketMan::first(int bucket)
{
    ASSERT(bucket >= 0 && bucket < NumBuckets);
    cBxObjNode* n = Buckets[bucket].Head.Next;

    if (n == &Buckets[bucket].Tail) {
        return 0;
    }
    return n;
}
#endif

INCLUDE_ASM("bx/bxobjnode", last__10cBucketMani);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::last(int bucket)
{
    ASSERT(bucket >= 0 && bucket < NumBuckets);
    cBxObjNode* n = Buckets[bucket].Tail.Prev;
    return n == &Buckets[bucket].Head ? 0 : n;
}
#endif

INCLUDE_ASM("bx/bxobjnode", next__10cBucketManP10cBxObjNodei);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::next(cBxObjNode* node, const int bucket)
{
    ASSERT(bucket >= 0 && bucket < NumBuckets);
    cBxObjNode* n = node->Next;
    return n == &Buckets[bucket].Tail ? 0 : n;
}
#endif

INCLUDE_ASM("bx/bxobjnode", prev__10cBucketManP10cBxObjNodei);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::prev(cBxObjNode* node, const int bucket)
{
    ASSERT(bucket >= 0 && bucket < NumBuckets);
    cBxObjNode* n = node->Prev;
    return n == &Buckets[bucket].Head ? 0 : n;
}
#endif

INCLUDE_ASM("bx/bxobjnode", addfirst__10cBucketMani);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::addfirst(int bucket)
{
    ASSERT(bucket >= 0 && bucket < NumBuckets);
    cBxObjNode* n = Buckets[bucket].AddHead.Next;
    if (n == &Buckets[bucket].AddTail) {
        return 0;
    }
    return n;
}
#endif

INCLUDE_ASM("bx/bxobjnode", addnext__10cBucketManP10cBxObjNodei);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::addnext(cBxObjNode* node, const int bucket)
{
    ASSERT(bucket >= 0 && bucket < NumBuckets);
    cBxObjNode* n = node->Next;
    return n == &Buckets[bucket].AddTail ? 0 : n;
}
#endif

INCLUDE_ASM("bx/bxobjnode", updateBucket__10cBucketMani);
#ifdef SKIP_ASM
// Each node may remove itself while updating, so the next node is fetched first.
void cBucketMan::updateBucket(int bucket)
{
    cBxObjNode* node = first(bucket);
    while (node) {
        cBxObjNode* nextNode = next(node, bucket);
        node->update();
        node = nextNode;
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", func_00186990__10cBucketMani);
#ifdef SKIP_ASM
void cBucketMan::func_00186990(int bucket)
{
    for (cBxObjNode* node = first(bucket); node; node = next(node, bucket)) {
        node->func_00186DC8();
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", purgeBucket__10cBucketMani);
#ifdef SKIP_ASM
// Deletes every node in the bucket. Nothing may be waiting to be added to it.
void cBucketMan::purgeBucket(int bucket)
{
    ASSERT(bucket >= 0 && bucket < NumBuckets);
    ASSERT(addfirst(bucket) == 0);
    cBxObjNode* node = first(bucket);
    while (node) {
        cBxObjNode* nextNode = next(node, bucket);
        delete node;
        node = nextNode;
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", setsortflag__10cBucketMani);
#ifdef SKIP_ASM
void cBucketMan::setsortflag(int bucket)
{
    ASSERT(bucket >= 0 && bucket < NumBuckets);
    Buckets[bucket].Flags |= 1;
}
#endif

INCLUDE_ASM("bx/bxobjnode", func_00186AE8__10cBucketManii);
#ifdef SKIP_ASM
// Deletes the nodes with the lowest section ids until fewer than count nodes are left in the bucket.
void cBucketMan::func_00186AE8(int bucket, int count)
{
    int numNodes;
    do {
        numNodes = 0;
        cBxObjNode* lowest = first(bucket);
        for (cBxObjNode* node = lowest; node != 0; node = next(node, bucket)) {
            numNodes++;
            unsigned int id = node->getSectionId();
            unsigned int lowestId = lowest->getSectionId();
            if (!(lowestId < id)) {
                lowest = node;
            }
        }
        if (numNodes < count) {
            return;
        }
        delete lowest;
        numNodes--;
    } while (numNodes >= count);
}
#endif

// The static initialiser: constructs gBucketMan. GCC names it after the first global the file defines, which with
// bxobjnode.h's inline functions emitted here is cBxTypeObjNode's destructor (in Tricky, whose header doesn't
// define that destructor, it is _GLOBAL_$I$gBucketMan).
INCLUDE_ASM("bx/bxobjnode", _GLOBAL_$I$_$_14cBxTypeObjNode);
#ifdef SKIP_ASM
// Emitted for the definition of gBucketMan.
#endif

// The rest are the inline functions of bxobjnode.h, emitted here by #pragma implementation, last declared first.
INCLUDE_ASM("bx/bxobjnode", getSectionId__14cBxSortObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", getSortIndex__C14cBxSortObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", equal__C14cBxSortObjNodeP10cBxObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", compare__C14cBxSortObjNodeP10cBxObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", func_00186DC8__14cBxSortObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", update__14cBxSortObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", func_00186CA0__14cBxTypeObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", func_00186CB0__14cBxTypeObjNodei);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", func_00186CC0__14cBxTypeObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", func_00186CC8__14cBxTypeObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", func_00186DC8__14cBxTypeObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", update__14cBxTypeObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", _$_14cBxTypeObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", __14cBxTypeObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", _$_Q210cBucketMan13tBucketHeader);
#ifdef SKIP_ASM
// The implicit destructor, emitted for cBucketMan::purge's delete[].
#endif

INCLUDE_ASM("bx/bxobjnode", readFromReplayFrame__10cBxObjNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", writeToReplayFrame__10cBxObjNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", getSectionId__10cBxObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", getSortIndex__C10cBxObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", equal__C10cBxObjNodeP10cBxObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", compare__C10cBxObjNodeP10cBxObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", func_00186DC8__10cBxObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", update__10cBxObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", __10cBxObjNode);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bxobjnode.h".
#endif

INCLUDE_ASM("bx/bxobjnode", func_00186DF8__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool it came from, otherwise to REAL. In retail this and the next function
// follow the header's inline functions, so they are inline functions of an earlier header that this file needed
// copies of (the unit before object/counternode ends with one copy too, 0x1220C0).
void func_00186DF8(void* block)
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

INCLUDE_ASM("bx/bxobjnode", func_00186E60__FPv);
#ifdef SKIP_ASM
// The same code again.
void func_00186E60(void* block)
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
