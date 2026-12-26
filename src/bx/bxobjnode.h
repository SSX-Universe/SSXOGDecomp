// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), reworked for this game:
// the node classes, their vtables and cBucketMan are checked against bx/bxobjnode's code here. cBxReplayFrame is
// Tricky's and only its read and write are used. Placeholder names carry this game's addresses.
#ifndef BX_BXOBJNODE_H
#define BX_BXOBJNODE_H

// Inline functions have out-of-line copies in this unit (#pragma implementation in the .cpp).
#pragma interface

#include "replay/recordheader.h"
#include "common.h"
#include "bxassert.h"

// Descriptive names (SSX Tricky's); only the values this game's code was seen to share.
enum tBucket {
    kBucket_Background = 0,
    kBucket_Models = 1,
    kBucket_Effects = 2,
    kBucket_Objects = 3,
    kBucket_Emitters = 4,
    kBucket_PreAI = 5,
    kBucket_Lesson = 6,
    kBucket_AI = 7,
    kBucket_Riders = 8,
    kBucket_Cameras = 9,
    kBucket_PostAI = 11,
    kBucket_Overlays = 12,
    kBucket_Dead = 13,
    kNumBuckets = 14,
};

// The types of object node: what a script's command asks for and what a replay frame stores. The type's name and the
// prefix are SSX 3's, the names are the classes' (as in SSX Tricky, whose numbers are the same up to PARTICLE). The
// ones
// with 0x100 are the animated objects.
enum tObjNodeType {
    ATYPE_ROLLER = 0,
    ATYPE_DEBOUNCE = 2,
    ATYPE_DEAD = 5,
    ATYPE_COUNTER = 6,
    ATYPE_BOOST = 7,
    ATYPE_TIMER = 8,
    ATYPE_RAIL = 9,
    ATYPE_UVSCROLL = 10,
    ATYPE_TEXFLIP = 11,
    ATYPE_FENCE = 12,
    ATYPE_FLAG = 13,
    ATYPE_CRACKED = 14,
    ATYPE_LAPBOOST = 15,
    ATYPE_RANDOMBOOST = 16,
    ATYPE_CROWDBOX = 17,
    ATYPE_ZBOOST = 18,
    ATYPE_UVSCROLLTEXFLIP = 19,
    ATYPE_MESHANIM = 20,
    ATYPE_TRICKTRIGGER = 21,
    ATYPE_PARTICLE = 22,
    ATYPE_SCRIPT = 23,
    ATYPE_SPLINEPATH = 24,
    ATYPE_EMITTER = 25,
    ATYPE_BOARDER = 26,
    ATYPE_ANIMOBJECT = 0x100,
    ATYPE_ANIMDELTA = 0x101,
    ATYPE_ANIMCOMBO = 0x102,
    ATYPE_ANIMTEXFLIP = 0x103,
};

// The saved form of a replay block's first word (SSX 3's tFramePtrSave).
struct tFramePtrSave {
    /* 0x0 */ int Type;
};
// A position in a replay frame's chain of blocks.
struct tReplayFrameCursor {
    /* 0x0 */ struct tReplayFrameBlock* Block;
    /* 0x4 */ char* Data;
};

// One block of a replay frame's data: the link, then 0x3FC bytes. Size 0x400.
struct tReplayFrameBlock {
    /* 0x0 */ tReplayFrameBlock* Next;
    /* 0x4 */ char Data[0x3FC];
};

// What a frame's blocks are saved after. Size 0x10.
struct tReplayBlocksSave {
    /* 0x0 */ int Marker; // 0x11111111
    /* 0x4 */ int Size; // bytes written
    /* 0x8 */ int Count; // of blocks
    /* 0xC */ int Offset; // of the write cursor in the last block
};

// A replay frame (the SSX 3 decomp's cBxReplayFrame): the node state is written to it and read back.
// In this game the data is a chain of 0x400-byte blocks with separate write and read cursors (Tricky has one
// block). Size 0x28. Layout from this game's functions at 0x197218-0x197C30.
class cBxReplayFrame {
public:
    cBxReplayFrame();
    void write(const char* data, int size); // 0x001973F0
    void read(char* data, int size);        // 0x001978A0
    void peekReplayData(char* data, int size); // reads without moving the read cursor
    void clear(); // zeroes it
    void readRewind(); // puts the read cursor at the start
    void writeRewind(); // puts the write cursor at the start, with a first block
    void copyFrom(cBxReplayFrame* from, int size); // copies size bytes from another frame
    void overwrite(const char* data, int size); // writes over what is there, without new blocks
    void writeSkip(int size); // moves the write cursor on
    void readSkip(int size); // moves the read cursor on
    int peekObjNodeType(); // the third word of the record at the read cursor
    int getCapacity(); // the room in its blocks
    bool loadBlock(char** data, const char* header); // reads a saved frame's blocks
    tReplayFrameBlock* allocBlock(); // a new block; frees the oldest replay frame if there is no room
    tReplayFrameBlock* newBlock(); // a new block
    void purgeBlock(); // frees the blocks
    void takeFrom(cBxReplayFrame* from); // takes over another frame's blocks
    // replay/replay's copies of three inline functions (they end in a call, so they are not inlined).
    void beginRead();
    void beginWrite();
    void dropBlocks();
    // Descriptive names; the four are inline in retail (write and read repeat them).
    // The room left in a block from the cursor on.
    static int blockRoom(tReplayFrameBlock* block, char* cursor) { return 0x3FC - (cursor - block->Data); }
    // The room left in the block being written. The tests survive from assertions.
    int writeRoom()
    {
        ASSERT(Block != 0);
        ASSERT(WriteBlock != 0);
        return blockRoom(WriteBlock, WriteData);
    }
    int readRoom()
    {
        ASSERT(Block != 0);
        ASSERT(ReadBlock != 0);
        return blockRoom(ReadBlock, ReadData);
    }
    void nextWriteBlock()
    {
        WriteBlock->Next = allocBlock();
        WriteBlock = WriteBlock->Next;
        WriteData = WriteBlock->Data;
    }
    void nextReadBlock()
    {
        ReadBlock = ReadBlock->Next;
        ReadData = ReadBlock->Data;
    }

    /* 0x00 */ tReplayFrameBlock* Block; // the first block
    /* 0x04 */ tReplayFrameBlock* WriteBlock;
    /* 0x08 */ tReplayFrameBlock* ReadBlock;
    /* 0x0C */ char* WriteData;
    /* 0x10 */ char* ReadData;
    /* 0x14 */ int Size; // bytes written
    /* 0x18 */ tReplayFrameCursor Cursor18; // the read cursor peekObjNodeType keeps
    /* 0x20 */ tReplayFrameCursor Cursor20;
};

// The saved state of a node with a type, written to the replay as one block. Size 0xC.
class cBxTypeObjNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ int ObjNodeType; // a tObjNodeType; bit 8 is a flag (isAnimObject)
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
    virtual void render() {} // slot 3; cBucketMan::renderBucket calls it on every node of a bucket
    virtual bool compare(cBxObjNode* node) const { return false; }
    virtual bool equal(cBxObjNode* node) const { return false; }
    virtual unsigned int getSortIndex() const { return 0; }
    virtual unsigned int getCreatedTick() { return 0; }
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
    virtual void render() {}
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual int shouldRebound() { return ObjNodeType != ATYPE_ROLLER; } // slot 10
    virtual int getInstance() { return 0; }                // slot 11; cControllerNode returns its instance

    bool isType(int type) { return ObjNodeType == type; }
    bool isAnimObject() { return (ObjNodeType >> 8) & 1; }
};

// The base of the world's objects that update each frame (cBxSortObjNodeState). Size 0x28. Its retail vtable
// (0x002B36A0) adds no slots.
class cBxSortObjNode : public cBxTypeObjNode, public cBxSortObjNodeState {
public:
    cBxSortObjNode(const int bucket, const int type);
    cBxSortObjNode(const int bucket, cBxReplayFrame* data);
    virtual ~cBxSortObjNode();
    virtual void update() {}
    virtual void render() {}
    virtual bool compare(cBxObjNode* node) const { return SortIndex <= node->getSortIndex(); }
    virtual bool equal(cBxObjNode* node) const { return SortIndex == node->getSortIndex(); }
    virtual unsigned int getSortIndex() const { return SortIndex; }
    virtual unsigned int getCreatedTick() { return SectionId; }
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
    void renderBucket(int bucket); // calls virtual slot 3 on every node
    void updateBucket(int bucket);
    void init(int numBuckets);
    void setsortflag(int bucket);
    void remove(cBxObjNode* node);
    void unlink(cBxObjNode* node);
    void moveToBucket(cBxObjNode* node, int bucket); // remove, then add
    void moveBucket(int bucket, int fromBucket);
    void limitBucket(int bucket, int count);
    void purge();

    /* 0x0 */ int NumBuckets;
    /* 0x4 */ tBucketHeader* Buckets;
};

// The one bucket manager.
extern cBucketMan gBucketMan;

#endif /* BX_BXOBJNODE_H */
