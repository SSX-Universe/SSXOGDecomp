#include "common.h"
#include "intersect/aifwddiff.h"
#include "_Unknown/tu_00256188.h"
#include "realmem.h"

INCLUDE_ASM("intersect/aifwddiff", __8cBxCache);
#ifdef SKIP_ASM
cBxCache::cBxCache()
{
    NumSlots = 0;
    SlotSize = 0;
    Data = 0;
    Slots = 0;
}
#endif

INCLUDE_ASM("intersect/aifwddiff", _$_8cBxCache);
#ifdef SKIP_ASM
cBxCache::~cBxCache()
{
    release();
}
#endif

INCLUDE_ASM("intersect/aifwddiff", allocate__8cBxCacheii);
#ifdef SKIP_ASM
// Makes room for numSlots entries of slotSize bytes, none of them used yet.
void cBxCache::allocate(int numSlots, int slotSize)
{
    release();
    SlotSize = slotSize;
    NumSlots = numSlots;
    Data = new ("CacheBuffer", 0) char[numSlots * slotSize];
    Slots = new ("CacheHits", 0) tBxCacheSlot[numSlots];
    for (int i = 0; i < NumSlots; i++) {
        Slots[i].Hits = 0;
        Slots[i].LastHits = 0;
    }
}
#endif

INCLUDE_ASM("intersect/aifwddiff", release__8cBxCache);
#ifdef SKIP_ASM
// Frees the buffers.
void cBxCache::release()
{
    if (Slots) {
        delete[] Slots;
    }
    if (Data) {
        delete[] Data;
    }
    NumSlots = 0;
    SlotSize = 0;
    Slots = 0;
    Data = 0;
}
#endif

INCLUDE_ASM("intersect/aifwddiff", ageHits__8cBxCache);
#ifdef SKIP_ASM
// Starts a new period: this one's hits become the last one's, less one, so that an entry nobody asks for soon counts
// as free.
void cBxCache::ageHits()
{
    for (int i = 0; i < NumSlots; i++) {
        int hits = Slots[i].Hits;
        Slots[i].Hits = 0;
        Slots[i].LastHits = hits - 1;
    }
}
#endif

INCLUDE_ASM("intersect/aifwddiff", takeSlot__8cBxCache);
#ifdef SKIP_ASM
// Returns the data of a slot to fill: the first one with no hits left, or else the one with the fewest. It starts
// with two hits.
char* cBxCache::takeSlot()
{
    int smallest = 2000000000;
    int best = 0;
    tBxCacheSlot* slot = Slots;
    int i;
    for (i = 0; i < NumSlots; i++, slot++) {
        int sum = slot->LastHits + slot->Hits;
        if (sum <= 0) {
            break;
        }
        if (sum < smallest) {
            smallest = sum;
            best = i;
        }
    }
    if (i >= NumSlots) {
        i = best;
    }
    Slots[i].Hits = 2;
    return i * SlotSize + Data;
}
#endif

INCLUDE_ASM("intersect/aifwddiff", countHit__8cBxCachei);
#ifdef SKIP_ASM
// Counts a use of the slot, up to 2,000,000,000.
void cBxCache::countHit(int slot)
{
    if (slot >= 0 && slot < NumSlots) {
        if (Slots[slot].Hits <= 1999999999) {
            Slots[slot].Hits++;
        }
    }
}
#endif

INCLUDE_ASM("intersect/aifwddiff", __15cAIFwdDiffCache);
#ifdef SKIP_ASM
cAIFwdDiffCache::cAIFwdDiffCache()
{
}
#endif

INCLUDE_ASM("intersect/aifwddiff", _$_15cAIFwdDiffCache);
#ifdef SKIP_ASM
cAIFwdDiffCache::~cAIFwdDiffCache()
{
}
#endif

INCLUDE_ASM("intersect/aifwddiff", Init__15cAIFwdDiffCachei);
#ifdef SKIP_ASM
// Makes room for count patches, all of them free.
void cAIFwdDiffCache::Init(int count)
{
    allocate(count, sizeof(tAIFwdDiff));
    tAIFwdDiff* diff = reinterpret_cast<tAIFwdDiff*>(Data);
    for (int i = 0; i < NumSlots; i++, diff++) {
        diff->mPatch = 0;
    }
}
#endif

INCLUDE_ASM("intersect/aifwddiff", GetFwdDiff__15cAIFwdDiffCachePC12tPatchRecordPP10tAIFwdDiff);
#ifdef SKIP_ASM
// Returns the patch's cached forward differences; a patch that isn't there takes the least used slot (SSX 3's
// GetFwdDiff).
void cAIFwdDiffCache::GetFwdDiff(const tPatchRecord* patch, tAIFwdDiff** diff)
{
    tAIFwdDiff* entry = reinterpret_cast<tAIFwdDiff*>(Data);
    int i;
    for (i = 0; i < NumSlots; i++, entry++) {
        if (entry->mPatch == patch) {
            countHit(i);
            break;
        }
    }
    if (i < NumSlots) {
        *diff = entry;
        return;
    }
    entry = reinterpret_cast<tAIFwdDiff*>(takeSlot());
    entry->mPatch = patch;
    gPatchTessellator.LoadBasis(&patch->m_fBm0);
    InitializeCache(entry);
    gPatchTessellator.GetVi1();
    gPatchTessellator.copyFromVu0(entry->mVertex[0]);
    *diff = entry;
}
#endif

INCLUDE_ASM("intersect/aifwddiff", InitializeCache__15cAIFwdDiffCacheP10tAIFwdDiff);
#ifdef SKIP_ASM
// Marks every cell of the patch as not yet computed (SSX 3's InitializeCache).
void cAIFwdDiffCache::InitializeCache(tAIFwdDiff* diff)
{
    tAIFwdInfo* info = &diff->mInfo[0][0];
    int n = 80;
    do {
        info->mNorm0.Vector.X = 1.0e10f;
        info->mNorm1.Vector.X = 1.0e10f;
        info->mMin.Vector.X = 1.0e10f;
        info++;
    } while (n-- > 0);
    info = &diff->mLowInfo[0][0];
    n = 8;
    do {
        info->mNorm0.Vector.X = 1.0e10f;
        info->mNorm1.Vector.X = 1.0e10f;
        info->mMin.Vector.X = 1.0e10f;
        info++;
    } while (n-- > 0);
}
#endif
