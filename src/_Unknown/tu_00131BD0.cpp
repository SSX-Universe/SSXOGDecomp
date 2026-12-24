#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "realmem.h"
#include "bx/bxobjnode.h"
#include "object/broadphasebox.h"
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", __12tOverlapPooli);
#ifdef SKIP_ASM
tOverlapPool::tOverlapPool(int count)
{
    ASSERT(count < 0x2000); // a pair's index has 13 bits
    Capacity = count;
    Used = 0;
    Items = new ("Overlaps", 0) cBroadPhasePair[count];
    Free = Items;
    for (int i = 0; i < Capacity - 1; i++) {
        Items[i].NextActive = Items + i + 1;
    }
    Items[Capacity - 1].NextActive = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", _$_12tOverlapPool);
#ifdef SKIP_ASM
tOverlapPool::~tOverlapPool()
{
    if (Items) {
        delete[] Items;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00131CF0__12tOverlapPool);
#ifdef SKIP_ASM
cBroadPhasePair* tOverlapPool::func_00131CF0()
{
    ASSERT(Used < Capacity);
    cBroadPhasePair* item = Free;
    Used++;
    Free = item->NextActive;
    return item;
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00131D18__12tOverlapPoolP15cBroadPhasePair);
#ifdef SKIP_ASM
void tOverlapPool::func_00131D18(cBroadPhasePair* item)
{
    ASSERT(Used > 0);
    Used--;
    item->NextActive = Free;
    Free = item;
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00131D38__12tOverlapPooli);
#ifdef SKIP_ASM
cBroadPhasePair* tOverlapPool::func_00131D38(int index)
{
    ASSERT(index >= 0 && index < Capacity);
    return &Items[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00131D58__12tOverlapPoolP15cBroadPhasePair);
#ifdef SKIP_ASM
// The place of a pair in the pool.
int tOverlapPool::func_00131D58(cBroadPhasePair* item)
{
    int index = item - Items;
    ASSERT(index >= 0 && index < Capacity && &Items[index] == item);
    return index;
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00131D88__12tOverlapListP15tBroadPhaseEdge);
#ifdef SKIP_ASM
void tOverlapList::func_00131D88(tBroadPhaseEdge* item)
{
    if (Last) {
        Last->Next = item;
    } else {
        First = item;
    }
    item->Previous = Last;
    item->Next = 0;
    Last = item;
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00131DB0__12tOverlapListP15tBroadPhaseEdge);
#ifdef SKIP_ASM
void tOverlapList::func_00131DB0(tBroadPhaseEdge* item)
{
    if (item->Previous) {
        item->Previous->Next = item->Next;
    } else {
        First = item->Next;
    }
    if (item->Next) {
        item->Next->Previous = item->Previous;
    } else {
        Last = item->Previous;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00131DE8__12tOverlapListP15tBroadPhaseEdge);
#ifdef SKIP_ASM
void tOverlapList::func_00131DE8(tBroadPhaseEdge* item)
{
    tBroadPhaseEdge* next = item->Next;
    if (next->Next) {
        next->Next->Previous = item;
    } else {
        Last = item;
    }
    if (item->Previous) {
        item->Previous->Next = next;
    } else {
        First = next;
    }
    item->Next = next->Next;
    next->Previous = item->Previous;
    item->Previous = next;
    next->Next = item;
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", __17tOverlapIndexPooli);
#ifdef SKIP_ASM
tOverlapIndexPool::tOverlapIndexPool(int count)
{
    Capacity = count;
    Used = 0;
    Indices = new ("OverlapIndex", 0) int[Capacity];
    for (int i = 0; i < Capacity; i++) {
        Indices[i] = i;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", _$_17tOverlapIndexPool);
#ifdef SKIP_ASM
tOverlapIndexPool::~tOverlapIndexPool()
{
    if (Indices) {
        delete[] Indices;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00131F20__17tOverlapIndexPool);
#ifdef SKIP_ASM
int tOverlapIndexPool::func_00131F20()
{
    ASSERT(Used < Capacity);
    return Indices[Used++];
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00131F50__17tOverlapIndexPooli);
#ifdef SKIP_ASM
void tOverlapIndexPool::func_00131F50(int index)
{
    ASSERT(index >= 0 && index < Capacity);
    ASSERT(Used > 0);
    Indices[--Used] = index;
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", __12cAIUnknown30);
#ifdef SKIP_ASM
cAIUnknown30::cAIUnknown30() : Indices(256), Pool(256)
{
    Capacity = 256;
    Overlaps = new ("OverlapFlags", 0) tBoxOverlap[256 * 255 / 2];
    MEM_fill(Overlaps, 0, 256 * 255 / 2 * sizeof(tBoxOverlap));
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", _$_12cAIUnknown30);
#ifdef SKIP_ASM
cAIUnknown30::~cAIUnknown30()
{
    if (Overlaps) {
        delete[] Overlaps;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00132090__12cAIUnknown30P14cBroadPhaseBox);
#ifdef SKIP_ASM
int cAIUnknown30::func_00132090(cBroadPhaseBox* box)
{
    ASSERT(box->Owner != 0);
    for (int i = 0; i < 3; i++) {
        ASSERT(box->Lower[i].Box == box);
        ASSERT(box->Upper[i].Box == box);
    }
    int index = Indices.func_00131F20();
    box->Index = index;
    for (int i = 0; i < 3; i++) {
        Edges[i].func_00131D88(&box->Lower[i]);
        Edges[i].func_00131D88(&box->Upper[i]);
    }
    func_001324E0(box);
    return index;
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00132160__12cAIUnknown30P14cBroadPhaseBox);
#ifdef SKIP_ASM
// Descriptive name: the pair's other box, with the checks that the box is in the pair.
static inline cBroadPhaseBox* otherBox(cBroadPhasePair* pair, cBroadPhaseBox* box)
{
    ASSERT(box == pair->Boxes[0] || box == pair->Boxes[1]);
    int index = pair->getIndex(box);
    ASSERT(pair->Boxes[index] == box);
    return pair->Boxes[!index];
}

// Takes a box out: ends its pairs, clears its row and column of the overlap triangle and unlinks its edges.
void cAIUnknown30::func_00132160(cBroadPhaseBox* box)
{
    int index = box->Index;
    int place = index - 1;
    int step = Capacity - 2;
    for (int i = 0; i < index; i++) {
        ASSERT(func_00132A10(i, index) == place);
        if (Overlaps[place].Axes == 7) {
            cBroadPhasePair* pair = Pool.func_00131D38(Overlaps[place].Pair);
            otherBox(pair, box)->func_00132E08(pair);
            func_001323F8(Pool.func_00131D38(Overlaps[place].Pair));
        }
        Overlaps[place].Axes = 0;
        place += step;
        step--;
    }
    for (int i = index + 1; i < Capacity; i++) {
        place++;
        ASSERT(func_00132A10(index, i) == place);
        if (Overlaps[place].Axes == 7) {
            cBroadPhasePair* pair = Pool.func_00131D38(Overlaps[place].Pair);
            otherBox(pair, box)->func_00132E08(pair);
            func_001323F8(Pool.func_00131D38(Overlaps[place].Pair));
        }
        Overlaps[place].Axes = 0;
    }
    for (int i = 0; i < 3; i++) {
        Edges[i].func_00131DB0(&box->Lower[i]);
        Edges[i].func_00131DB0(&box->Upper[i]);
    }
    Indices.func_00131F50(index);
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_001323F8__12cAIUnknown30P15cBroadPhasePair);
#ifdef SKIP_ASM
void cAIUnknown30::func_001323F8(cBroadPhasePair* pair)
{
    if (!pair->NextActive) {
        LastActive = pair->PreviousActive;
    } else {
        pair->NextActive->PreviousActive = pair->PreviousActive;
    }
    if (!pair->PreviousActive) {
        FirstActive = pair->NextActive;
    } else {
        pair->PreviousActive->NextActive = pair->NextActive;
    }
    Pool.func_00131D18(pair);
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00132430__12cAIUnknown30);
#ifdef SKIP_ASM
cBroadPhasePair* cAIUnknown30::func_00132430()
{
    cBroadPhasePair* pair = Pool.func_00131CF0();
    if (!LastActive) {
        FirstActive = pair;
        LastActive = pair;
        pair->PreviousActive = 0;
        pair->NextActive = 0;
    } else {
        LastActive->NextActive = pair;
        pair->NextActive = 0;
        pair->PreviousActive = LastActive;
        LastActive = pair;
    }
    return pair;
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00132490__12cAIUnknown30);
#ifdef SKIP_ASM
void cAIUnknown30::func_00132490()
{
    for (int i = 0; i < 3; i++) {
        func_00132540(i);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_001324E0__12cAIUnknown30P14cBroadPhaseBox);
#ifdef SKIP_ASM
void cAIUnknown30::func_001324E0(cBroadPhaseBox* box)
{
    for (int i = 0; i < 3; i++) {
        func_00132640(i, box);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00132540__12cAIUnknown30i);
#ifdef SKIP_ASM
// Sorts the edges along an axis: an insertion sort from the back.
void cAIUnknown30::func_00132540(int axis)
{
    if (Edges[axis].Last) {
        tBroadPhaseEdge* previous;
        for (tBroadPhaseEdge* edge = Edges[axis].Last->Previous; edge; edge = previous) {
            previous = edge->Previous;
            while (edge->Next && *edge->Coord > *edge->Next->Coord) {
                if (edge->IsLower != edge->Next->IsLower) {
                    func_001328A8(axis, edge);
                }
                Edges[axis].func_00131DE8(edge);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00132640__12cAIUnknown30iP14cBroadPhaseBox);
#ifdef SKIP_ASM
// Moves the two edges of a box on an axis to their new places: first those that make it larger, then those that make
// it smaller.
void cAIUnknown30::func_00132640(int axis, cBroadPhaseBox* box)
{
    tBroadPhaseEdge* upper = &box->Upper[axis];
    tBroadPhaseEdge* lower = &box->Lower[axis];
    while (upper->Next && *upper->Coord > *upper->Next->Coord) {
        if (upper->IsLower != upper->Next->IsLower) {
            func_001328A8(axis, upper);
        }
        Edges[axis].func_00131DE8(upper);
    }
    while (lower->Previous && *lower->Coord < *lower->Previous->Coord) {
        if (lower->IsLower != lower->Previous->IsLower) {
            func_001328A8(axis, lower->Previous);
        }
        Edges[axis].func_00131DE8(lower->Previous);
    }
    while (upper->Previous && *upper->Coord < *upper->Previous->Coord) {
        if (upper->IsLower != upper->Previous->IsLower) {
            func_001328A8(axis, upper->Previous);
        }
        Edges[axis].func_00131DE8(upper->Previous);
    }
    while (lower->Next && *lower->Coord > *lower->Next->Coord) {
        if (lower->IsLower != lower->Next->IsLower) {
            func_001328A8(axis, lower);
        }
        Edges[axis].func_00131DE8(lower);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_001328A8__12cAIUnknown30iP15tBroadPhaseEdge);
#ifdef SKIP_ASM
void cAIUnknown30::func_001328A8(int axis, tBroadPhaseEdge* edge)
{
    tBoxOverlap* overlap = func_00132A48(edge->Box->Index, edge->Next->Box->Index);
    bool overlapped = overlap->Axes == 7;
    overlap->Axes ^= 1 << axis;
    if (overlapped) {
        cBroadPhasePair* pair = Pool.func_00131D38(overlap->Pair);
        pair->Boxes[0]->func_00132E08(pair);
        pair->Boxes[1]->func_00132E08(pair);
        func_001323F8(pair);
    } else if (overlap->Axes == 7) {
        cBroadPhasePair* pair = func_00132430();
        overlap->Pair = Pool.func_00131D58(pair);
        pair->Boxes[0] = edge->Box;
        pair->Boxes[1] = edge->Next->Box;
        edge->Box->func_00132D78(pair);
        edge->Next->Box->func_00132D78(pair);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00132A10__12cAIUnknown30ii);
#ifdef SKIP_ASM
int cAIUnknown30::func_00132A10(int first, int second)
{
    ASSERT(first < second);
    return (Capacity - 1) * first - (first * first + first) / 2 + second - 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00132A48__12cAIUnknown30ii);
#ifdef SKIP_ASM
tBoxOverlap* cAIUnknown30::func_00132A48(int a, int b)
{
    ASSERT(a != b);
    return &Overlaps[a < b ? func_00132A10(a, b) : func_00132A10(b, a)];
}
#endif

#ifdef SKIP_ASM
// Descriptive name: a pair's place in the order, the smaller sort index of its two nodes first.
static inline unsigned long getPairKey(cBroadPhasePair* pair)
{
    unsigned int first = pair->Boxes[0]->Owner->getSortIndex();
    unsigned int second = pair->Boxes[1]->Owner->getSortIndex();
    return first < second ? (static_cast<unsigned long>(first) << 32) + second
                          : (static_cast<unsigned long>(second) << 32) + first;
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00132A98__12cAIUnknown30);
#ifdef SKIP_ASM
void cAIUnknown30::func_00132A98()
{
    for (tBroadPhaseEdge* edge = Edges[0].First; edge; edge = edge->Next) {
        if (edge->IsLower) {
            edge->Box->func_00132F70();
        }
    }
    if (LastActive) {
        cBroadPhasePair* before;
        for (cBroadPhasePair* pair = LastActive->PreviousActive; pair; pair = before) {
            before = pair->PreviousActive;
            cBroadPhasePair* next = pair->NextActive;
            cBroadPhasePair* previous = before;
            unsigned long key = getPairKey(pair);
            while (next && getPairKey(next) < key) {
                cBroadPhasePair* after = next->NextActive;
                if (previous) {
                    previous->NextActive = next;
                } else {
                    FirstActive = next;
                }
                if (after) {
                    after->PreviousActive = pair;
                } else {
                    LastActive = pair;
                }
                pair->PreviousActive = next;
                pair->NextActive = after;
                next->PreviousActive = previous;
                next->NextActive = pair;
                previous = next;
                next = after;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00131BD0", func_00132C60__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void func_00132C60(void* block)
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


INCLUDE_ASM("_Unknown/tu_00131BD0", func_00132CC8__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void func_00132CC8(void* block)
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
