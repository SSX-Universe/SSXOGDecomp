// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// intersect/aifwddiff compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef INTERSECT_AIFWDDIFF_H
#define INTERSECT_AIFWDDIFF_H

#include "common.h"
#include "math/vector.h"

#include "math/matrix.h"

// A terrain patch (SSX 3 name), from Tricky's intersect/worldline.h: the x, y, z and w control rows multiplied by the
// bicubic basis (SSX 3 names), at the same offsets in this game (cWorldLine::IntersectSubPatch).
struct tPatchRecord {
    /* 0x000 */ char Unknown00[0x50];
    /* 0x050 */ t4Matrix m_fBm0;
    /* 0x090 */ t4Matrix m_fBm1;
    /* 0x0D0 */ t4Matrix m_fBm2;
    /* 0x110 */ t4Matrix m_fBm3;
    /* 0x150 */ char Unknown150[0x70]; // to the record's size, 0x1C0 (the course data's func_00223790 steps by it)
};

// One cell of the AI's forward-difference cache (SSX 3 name and layout). Size 0x40.
struct tAIFwdInfo {
    /* 0x00 */ t4Vector mNorm0;
    /* 0x10 */ t4Vector mNorm1;
    /* 0x20 */ t4Vector mMin;
    /* 0x30 */ t4Vector mMax;
};

// A patch's cached forward differences (SSX 3 name; cWorldIntersectType::IsPatchInt shows the three tables). Size
// 0x1CD0.
struct tAIFwdDiff {
    /* 0x0000 */ const tPatchRecord* mPatch; // the patch it belongs to; 0 while free (SSX 3 keeps a key here)
    /* 0x0004 */ char Unknown0004[0xC];
    /* 0x0010 */ t4Vector mVertex[10][10];
    /* 0x0650 */ tAIFwdInfo mInfo[9][9];
    /* 0x1A90 */ tAIFwdInfo mLowInfo[3][3];
};

// One slot of a cBxCache (the cache's bookkeeping; the data it describes is in the cache's buffer). Size 0x8.
struct tBxCacheSlot {
    /* 0x0 */ int Hits; // the string tag of its allocation is "CacheHits"
    /* 0x4 */ int Unknown4;
};

// A cache of fixed-size entries (the base of the AI's forward-difference cache). Size 0x14.
class cBxCache {
public:
    cBxCache();
    virtual ~cBxCache();
    void func_0021DBB8(int numSlots, int slotSize);
    void func_0021DCA8();
    void func_0021DD00();
    char* func_0021DD40();
    void func_0021DDD0(int slot);
    // Inline accessors: the copies are in the tail of _Unknown/tu_0021E000.
    int func_0021F778();
    char* func_0021F780();

    /* 0x00 */ int NumSlots;
    /* 0x04 */ int SlotSize;
    /* 0x08 */ tBxCacheSlot* Slots;
    /* 0x0C */ char* Data;
    // vtable pointer at 0x10
};

// The cache of the AI's forward differences (SSX 3 name). Tricky's holds no members of its own.
class cAIFwdDiffCache : public cBxCache {
public:
    cAIFwdDiffCache();
    virtual ~cAIFwdDiffCache();
    void func_0021DE68(int count);
    void func_0021DEC0(const tPatchRecord* patch, tAIFwdDiff** diff);
    void func_0021DF98(tAIFwdDiff* diff);
    tAIFwdDiff* func_0021F750(); // the least used slot
    tAIFwdDiff* func_0021F770(); // the slots
};

#endif /* INTERSECT_AIFWDDIFF_H */
