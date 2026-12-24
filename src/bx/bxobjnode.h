// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), reworked for this game:
// the node classes, their vtables and cBucketMan are checked against bx/bxobjnode's code here. cBxReplayFrame is
// Tricky's and only its read and write are used. Placeholder names carry this game's addresses.
#ifndef BX_BXOBJNODE_H
#define BX_BXOBJNODE_H

// Inline functions have out-of-line copies in this unit (#pragma implementation in the .cpp).
#pragma interface

#include "replay/recordheader.h"
#include "common.h"

// The saved form of a replay block's first word (SSX 3's tFramePtrSave).
struct tFramePtrSave {
    /* 0x0 */ int Type;
};
// A replay frame (the SSX 3 decomp's cBxReplayFrame): the node state is written to it and read back.
// A block of replay data with separate write and read cursors (SSX 3's cReplayFramePtr, without the vtable).
// Size 0x10. Tricky's layout, not checked here.
class cBxReplayFrame {
public:
    cBxReplayFrame();
    void write(const char* data, int size); // 0x001973F0
    void read(char* data, int size);        // 0x001978A0

    /* 0x0 */ char* Block;
    /* 0x4 */ char* WriteData;
    /* 0x8 */ char* ReadData;
    /* 0xC */ int Size; // bytes written
};

// The saved state of a node with a type, written to the replay as one block. Size 0xC.
class cBxTypeObjNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ int ObjNodeType; // bit 8 is a flag (func_00186CA0)
};

// The saved state of a node with a render sort index. Size 0x10.
class cBxSortObjNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ unsigned int SortIndex;
    /* 0x0C */ unsigned int SectionId;
};

// A node of the object buckets (the SSX 3 decomp's cObjNode; the name is from Tricky's symbol table). Size 0xC:
// the links, then the vtable pointer (GCC 2.x puts it after the data of the first base).
// Virtual order from the retail vtable (0x002B3760).
class cBxObjNode {
public:
    cBxObjNode()
    {
        Next = 0;
        Prev = 0;
    }
    cBxObjNode(const int bucket);
    cBxObjNode(const int bucket, cBxReplayFrame* data);
    virtual ~cBxObjNode();
    virtual void update() {}
    virtual void func_00186DC8() {} // slot 3; cBucketMan::func_00186990 calls it on every node of a bucket
    virtual bool compare(cBxObjNode* node) const { return false; }
    virtual bool equal(cBxObjNode* node) const { return false; }
    virtual unsigned int getSortIndex() const { return 0; }
    virtual unsigned int getSectionId() { return 0; }
    virtual void writeToReplayFrame(cBxReplayFrame* data) {}
    virtual void readFromReplayFrame(cBxReplayFrame* data) {}

    /* 0x00 */ cBxObjNode* Next;
    /* 0x04 */ cBxObjNode* Prev;
    /* 0x08 */ // vtable pointer
};

// A node with a type (cBxTypeObjNodeState). Size 0x18. Retail's vtable (0x002B3700) adds two slots to
// cBxObjNode's.
class cBxTypeObjNode : public cBxObjNode, public cBxTypeObjNodeState {
public:
    cBxTypeObjNode() {}
    cBxTypeObjNode(const int bucket, const int type);
    cBxTypeObjNode(const int bucket, cBxReplayFrame* data);
    virtual ~cBxTypeObjNode() {}
    virtual void update() {}
    virtual void func_00186DC8() {}
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual int func_00186CC8() { return ObjNodeType != 0; } // slot 10
    virtual int func_00186CC0() { return 0; }                // slot 11; cControllerNode returns its instance

    bool func_00186CB0(int type) { return ObjNodeType == type; }
    bool func_00186CA0() { return (ObjNodeType >> 8) & 1; }
};

// The base of the world's objects that update each frame (cBxSortObjNodeState). Size 0x28. Its retail vtable
// (0x002B36A0) adds no slots.
class cBxSortObjNode : public cBxTypeObjNode, public cBxSortObjNodeState {
public:
    cBxSortObjNode(const int bucket, const int type);
    cBxSortObjNode(const int bucket, cBxReplayFrame* data);
    virtual ~cBxSortObjNode();
    virtual void update() {}
    virtual void func_00186DC8() {}
    virtual bool compare(cBxObjNode* node) const { return SortIndex <= node->getSortIndex(); }
    virtual bool equal(cBxObjNode* node) const { return SortIndex == node->getSortIndex(); }
    virtual unsigned int getSortIndex() const { return SortIndex; }
    virtual unsigned int getSectionId() { return SectionId; }
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    // The next index of a node that is sorted, and of the dead nodes (type 5), which are numbered apart.
    // Tricky's names; there they are static inlines over two static counters. Here they are real functions that
    // get the node (and don't use it), and the counters are in the running game.
    unsigned int nextSortIndex();
    unsigned int nextNoSortIndex();
};

// Keeps the nodes in buckets (the SSX 3 decomp's cBucketMan). Each bucket has a main list (Head..Tail) and a
// list of nodes waiting to be added (AddHead..AddTail), each bounded by sentinel nodes. Size 0x8.
class cBucketMan {
public:
    // One bucket. Size 0x34.
    struct tBucketHeader {
        /* 0x00 */ int Flags;
        /* 0x04 */ cBxObjNode Head;
        /* 0x10 */ cBxObjNode Tail;
        /* 0x1C */ cBxObjNode AddHead;
        /* 0x28 */ cBxObjNode AddTail;
    };

    cBucketMan();
    cBxObjNode* first(int bucket);
    cBxObjNode* next(cBxObjNode* node, const int bucket);
    cBxObjNode* addfirst(int bucket);
    cBxObjNode* addnext(cBxObjNode* node, const int bucket);
    cBxObjNode* last(int bucket);
    cBxObjNode* prev(cBxObjNode* node, const int bucket);
    void add(cBxObjNode* node, const int bucket);
    void purgeBucket(int bucket);
    void mergeBucket(int bucket);
    void func_00186990(int bucket); // calls virtual slot 3 on every node
    void updateBucket(int bucket);
    void init(int numBuckets);
    void setsortflag(int bucket);
    void remove(cBxObjNode* node);
    void unlink(cBxObjNode* node);
    void func_001866A8(cBxObjNode* node, int bucket); // remove, then add
    void func_001866F8(int bucket, int fromBucket);
    void func_00186AE8(int bucket, int count);
    void purge();

    /* 0x0 */ int NumBuckets;
    /* 0x4 */ tBucketHeader* Buckets;
};

// The one bucket manager.
extern cBucketMan gBucketMan;

#endif /* BX_BXOBJNODE_H */
