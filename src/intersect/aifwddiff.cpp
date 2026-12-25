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
    func_0021DCA8();
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_0021DBB8__8cBxCacheii);
#ifdef SKIP_ASM
void cBxCache::func_0021DBB8(int numSlots, int slotSize)
{
    func_0021DCA8();
    SlotSize = slotSize;
    NumSlots = numSlots;
    Data = new ("CacheBuffer", 0) char[numSlots * slotSize];
    Slots = new ("CacheHits", 0) tBxCacheSlot[numSlots];
    for (int i = 0; i < NumSlots; i++) {
        Slots[i].Hits = 0;
        Slots[i].Unknown4 = 0;
    }
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_0021DCA8__8cBxCache);
#ifdef SKIP_ASM
void cBxCache::func_0021DCA8()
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

INCLUDE_ASM("intersect/aifwddiff", func_0021DD00__8cBxCache);
#ifdef SKIP_ASM
void cBxCache::func_0021DD00()
{
    for (int i = 0; i < NumSlots; i++) {
        int hits = Slots[i].Hits;
        Slots[i].Hits = 0;
        Slots[i].Unknown4 = hits - 1;
    }
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_0021DD40__8cBxCache);
#ifdef SKIP_ASM
char* cBxCache::func_0021DD40()
{
    int smallest = 2000000000;
    int best = 0;
    tBxCacheSlot* slot = Slots;
    int i;
    for (i = 0; i < NumSlots; i++, slot++) {
        int sum = slot->Unknown4 + slot->Hits;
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

INCLUDE_ASM("intersect/aifwddiff", func_0021DDD0__8cBxCachei);
#ifdef SKIP_ASM
void cBxCache::func_0021DDD0(int slot)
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

INCLUDE_ASM("intersect/aifwddiff", func_0021DE68__15cAIFwdDiffCachei);
#ifdef SKIP_ASM
// Makes room for count patches, all of them free.
void cAIFwdDiffCache::func_0021DE68(int count)
{
    func_0021DBB8(count, sizeof(tAIFwdDiff));
    tAIFwdDiff* diff = reinterpret_cast<tAIFwdDiff*>(Data);
    for (int i = 0; i < NumSlots; i++, diff++) {
        diff->mPatch = 0;
    }
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_0021DEC0__15cAIFwdDiffCachePC12tPatchRecordPP10tAIFwdDiff);
#ifdef SKIP_ASM
// Returns the patch's cached forward differences; a patch that isn't there takes the least used slot (SSX 3's
// GetFwdDiff).
void cAIFwdDiffCache::func_0021DEC0(const tPatchRecord* patch, tAIFwdDiff** diff)
{
    tAIFwdDiff* entry = reinterpret_cast<tAIFwdDiff*>(Data);
    int i;
    for (i = 0; i < NumSlots; i++, entry++) {
        if (entry->mPatch == patch) {
            func_0021DDD0(i);
            break;
        }
    }
    if (i < NumSlots) {
        *diff = entry;
        return;
    }
    entry = reinterpret_cast<tAIFwdDiff*>(func_0021DD40());
    entry->mPatch = patch;
    D_002C5938.func_0021B6B8(&patch->m_fBm0);
    func_0021DF98(entry);
    D_002C5938.func_0021B7D8();
    D_002C5938.func_0021B718(entry->mVertex[0]);
    *diff = entry;
}
#endif

INCLUDE_ASM("intersect/aifwddiff", func_0021DF98__15cAIFwdDiffCacheP10tAIFwdDiff);
#ifdef SKIP_ASM
// Marks every cell of the patch as not yet computed (SSX 3's InitializeCache).
void cAIFwdDiffCache::func_0021DF98(tAIFwdDiff* diff)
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
