// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// intersect/aifwddiff compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef INTERSECT_AIFWDDIFF_H
#define INTERSECT_AIFWDDIFF_H

#include "common.h"
#include "math/vector.h"

#include "math/matrix.h"

// A terrain patch of the course (SSX 3 name). The x, y, z and w control rows multiplied by the bicubic basis (SSX 3
// names, from Tricky's intersect/worldline.h) are at the same offsets in this game (cWorldLine::IntersectSubPatch);
// the other members are what the patch renderer (render/ps2bezierman) reads. Size 0x1C0, which the course data's
// getPatch steps by.
struct tPatchRecord {
    /* 0x000 */ float m_fMapScale[4]; // its part of the light map: the start (0, 1) and the size (2)
    /* 0x010 */ float m_fUV0[4]; // SSX Tricky's name
    /* 0x020 */ char Unknown020[0x30];
    /* 0x050 */ t4Matrix m_fBm0;
    /* 0x090 */ t4Matrix m_fBm1;
    /* 0x0D0 */ t4Matrix m_fBm2;
    /* 0x110 */ t4Matrix m_fBm3;
    /* 0x150 */ float Unknown150[4][4]; // the corners' x, y and z are read
    /* 0x190 */ t4Vector m_fvMin; // the bounding box; SSX Tricky's names
    /* 0x1A0 */ t4Vector m_fvMax;
    /* 0x1B0 */ int Unknown1B0; // the material's index
    /* 0x1B4 */ unsigned short Unknown1B4; // the light map, before mLmapStart is added
    /* 0x1B8 */ int m_eSurfaceType; // SSX Tricky's name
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
    /* 0x4 */ int LastHits; // descriptive name
};

// A cache of fixed-size entries (the base of the AI's forward-difference cache). Size 0x14.
class cBxCache {
public:
    cBxCache();
    virtual ~cBxCache();
    void allocate(int numSlots, int slotSize);
    void release();
    void ageHits();
    char* takeSlot();
    void countHit(int slot);
    // Inline accessors: the copies are in the tail of intersect/intersect.
    int getNumSlots();
    char* getData();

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
    void Init(int count);
    void GetFwdDiff(const tPatchRecord* patch, tAIFwdDiff** diff);
    void InitializeCache(tAIFwdDiff* diff);
    tAIFwdDiff* takeDiff(); // the least used slot
    tAIFwdDiff* getDiffs(); // the slots
};

#endif /* INTERSECT_AIFWDDIFF_H */
