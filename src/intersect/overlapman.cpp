#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "realmem.h"
#include "bx/bxobjnode.h"
#include "object/broadphasebox.h"
#endif

INCLUDE_ASM("intersect/overlapman", __12tOverlapPooli);
#ifdef SKIP_ASM
// Makes count pairs and strings them together as the free list (by NextActive).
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

INCLUDE_ASM("intersect/overlapman", _$_12tOverlapPool);
#ifdef SKIP_ASM
tOverlapPool::~tOverlapPool()
{
    if (Items) {
        delete[] Items;
    }
}
#endif

INCLUDE_ASM("intersect/overlapman", allocate__12tOverlapPool);
#ifdef SKIP_ASM
// Takes a pair from the free list.
cBroadPhasePair* tOverlapPool::allocate()
{
    ASSERT(Used < Capacity);
    cBroadPhasePair* item = Free;
    Used++;
    Free = item->NextActive;
    return item;
}
#endif

INCLUDE_ASM("intersect/overlapman", free__12tOverlapPoolP15cBroadPhasePair);
#ifdef SKIP_ASM
// Puts a pair back at the front of the free list.
void tOverlapPool::free(cBroadPhasePair* item)
{
    ASSERT(Used > 0);
    Used--;
    item->NextActive = Free;
    Free = item;
}
#endif

INCLUDE_ASM("intersect/overlapman", getPair__12tOverlapPooli);
#ifdef SKIP_ASM
// The pair at a place in the pool.
cBroadPhasePair* tOverlapPool::getPair(int index)
{
    ASSERT(index >= 0 && index < Capacity);
    return &Items[index];
}
#endif

INCLUDE_ASM("intersect/overlapman", getIndex__12tOverlapPoolP15cBroadPhasePair);
#ifdef SKIP_ASM
// The place of a pair in the pool.
int tOverlapPool::getIndex(cBroadPhasePair* item)
{
    int index = item - Items;
    ASSERT(index >= 0 && index < Capacity && &Items[index] == item);
    return index;
}
#endif

INCLUDE_ASM("intersect/overlapman", addLast__12tOverlapListP15tBroadPhaseEdge);
#ifdef SKIP_ASM
// Adds an edge at the end of the list.
void tOverlapList::addLast(tBroadPhaseEdge* item)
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

INCLUDE_ASM("intersect/overlapman", remove__12tOverlapListP15tBroadPhaseEdge);
#ifdef SKIP_ASM
// Unlinks an edge from the list.
void tOverlapList::remove(tBroadPhaseEdge* item)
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

INCLUDE_ASM("intersect/overlapman", swapWithNext__12tOverlapListP15tBroadPhaseEdge);
#ifdef SKIP_ASM
// Swaps an edge with the one after it, which there has to be.
void tOverlapList::swapWithNext(tBroadPhaseEdge* item)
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

INCLUDE_ASM("intersect/overlapman", __17tOverlapIndexPooli);
#ifdef SKIP_ASM
// All the numbers from 0 to count - 1 are free.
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

INCLUDE_ASM("intersect/overlapman", _$_17tOverlapIndexPool);
#ifdef SKIP_ASM
tOverlapIndexPool::~tOverlapIndexPool()
{
    if (Indices) {
        delete[] Indices;
    }
}
#endif

INCLUDE_ASM("intersect/overlapman", allocate__17tOverlapIndexPool);
#ifdef SKIP_ASM
// Takes the next free number.
int tOverlapIndexPool::allocate()
{
    ASSERT(Used < Capacity);
    return Indices[Used++];
}
#endif

INCLUDE_ASM("intersect/overlapman", free__17tOverlapIndexPooli);
#ifdef SKIP_ASM
// Gives a number back.
void tOverlapIndexPool::free(int index)
{
    ASSERT(index >= 0 && index < Capacity);
    ASSERT(Used > 0);
    Indices[--Used] = index;
}
#endif

INCLUDE_ASM("intersect/overlapman", __11cOverlapMan);
#ifdef SKIP_ASM
// Makes the pools and clears the table with an entry for every two boxes (n * (n - 1) / 2 of them).
cOverlapMan::cOverlapMan() : Indices(MAX_BROAD_PHASE_BOXES), Pool(MAX_BROAD_PHASE_BOXES)
{
    Capacity = MAX_BROAD_PHASE_BOXES;
    Overlaps = new ("OverlapFlags", 0) tBoxOverlap[MAX_BROAD_PHASE_BOXES * 255 / 2];
    MEM_fill(Overlaps, 0, MAX_BROAD_PHASE_BOXES * 255 / 2 * sizeof(tBoxOverlap));
}
#endif

INCLUDE_ASM("intersect/overlapman", _$_11cOverlapMan);
#ifdef SKIP_ASM
cOverlapMan::~cOverlapMan()
{
    if (Overlaps) {
        delete[] Overlaps;
    }
}
#endif

INCLUDE_ASM("intersect/overlapman", addBox__11cOverlapManP14cBroadPhaseBox);
#ifdef SKIP_ASM
// Gives a box a number, puts its six edges at the ends of the three axes and sorts them into place, which finds the
// boxes it overlaps. Returns the number.
int cOverlapMan::addBox(cBroadPhaseBox* box)
{
    ASSERT(box->Owner != 0);
    for (int i = 0; i < 3; i++) {
        ASSERT(box->Lower[i].Box == box);
        ASSERT(box->Upper[i].Box == box);
    }
    int index = Indices.allocate();
    box->Index = index;
    for (int i = 0; i < 3; i++) {
        Edges[i].addLast(&box->Lower[i]);
        Edges[i].addLast(&box->Upper[i]);
    }
    updateBox(box);
    return index;
}
#endif

INCLUDE_ASM("intersect/overlapman", removeBox__11cOverlapManP14cBroadPhaseBox);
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
void cOverlapMan::removeBox(cBroadPhaseBox* box)
{
    int index = box->Index;
    int place = index - 1;
    int step = Capacity - 2;
    for (int i = 0; i < index; i++) {
        ASSERT(getOverlapIndex(i, index) == place);
        if (Overlaps[place].Axes == OVERLAP_ALL_AXES) {
            cBroadPhasePair* pair = Pool.getPair(Overlaps[place].Pair);
            otherBox(pair, box)->removePair(pair);
            removePair(Pool.getPair(Overlaps[place].Pair));
        }
        Overlaps[place].Axes = 0;
        place += step;
        step--;
    }
    for (int i = index + 1; i < Capacity; i++) {
        place++;
        ASSERT(getOverlapIndex(index, i) == place);
        if (Overlaps[place].Axes == OVERLAP_ALL_AXES) {
            cBroadPhasePair* pair = Pool.getPair(Overlaps[place].Pair);
            otherBox(pair, box)->removePair(pair);
            removePair(Pool.getPair(Overlaps[place].Pair));
        }
        Overlaps[place].Axes = 0;
    }
    for (int i = 0; i < 3; i++) {
        Edges[i].remove(&box->Lower[i]);
        Edges[i].remove(&box->Upper[i]);
    }
    Indices.free(index);
}
#endif

INCLUDE_ASM("intersect/overlapman", removePair__11cOverlapManP15cBroadPhasePair);
#ifdef SKIP_ASM
// Takes a pair out of the active ones and frees it.
void cOverlapMan::removePair(cBroadPhasePair* pair)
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
    Pool.free(pair);
}
#endif

INCLUDE_ASM("intersect/overlapman", addPair__11cOverlapMan);
#ifdef SKIP_ASM
// Takes a pair from the pool and puts it at the end of the active ones.
cBroadPhasePair* cOverlapMan::addPair()
{
    cBroadPhasePair* pair = Pool.allocate();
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

INCLUDE_ASM("intersect/overlapman", sortEdges__11cOverlapMan);
#ifdef SKIP_ASM
// Sorts the edges of all boxes again on each axis.
void cOverlapMan::sortEdges()
{
    for (int i = 0; i < 3; i++) {
        sortAxis(i);
    }
}
#endif

INCLUDE_ASM("intersect/overlapman", updateBox__11cOverlapManP14cBroadPhaseBox);
#ifdef SKIP_ASM
// Sorts a box's edges into place on each axis after it has moved.
void cOverlapMan::updateBox(cBroadPhaseBox* box)
{
    for (int i = 0; i < 3; i++) {
        updateBoxAxis(i, box);
    }
}
#endif

INCLUDE_ASM("intersect/overlapman", sortAxis__11cOverlapMani);
#ifdef SKIP_ASM
// Sorts the edges along an axis: an insertion sort from the back.
void cOverlapMan::sortAxis(int axis)
{
    if (Edges[axis].Last) {
        tBroadPhaseEdge* previous;
        for (tBroadPhaseEdge* edge = Edges[axis].Last->Previous; edge; edge = previous) {
            previous = edge->Previous;
            while (edge->Next && *edge->Coord > *edge->Next->Coord) {
                if (edge->IsLower != edge->Next->IsLower) {
                    changeOverlap(axis, edge);
                }
                Edges[axis].swapWithNext(edge);
            }
        }
    }
}
#endif

INCLUDE_ASM("intersect/overlapman", updateBoxAxis__11cOverlapManiP14cBroadPhaseBox);
#ifdef SKIP_ASM
// Moves the two edges of a box on an axis to their new places: first those that make it larger, then those that make
// it smaller.
void cOverlapMan::updateBoxAxis(int axis, cBroadPhaseBox* box)
{
    tBroadPhaseEdge* upper = &box->Upper[axis];
    tBroadPhaseEdge* lower = &box->Lower[axis];
    while (upper->Next && *upper->Coord > *upper->Next->Coord) {
        if (upper->IsLower != upper->Next->IsLower) {
            changeOverlap(axis, upper);
        }
        Edges[axis].swapWithNext(upper);
    }
    while (lower->Previous && *lower->Coord < *lower->Previous->Coord) {
        if (lower->IsLower != lower->Previous->IsLower) {
            changeOverlap(axis, lower->Previous);
        }
        Edges[axis].swapWithNext(lower->Previous);
    }
    while (upper->Previous && *upper->Coord < *upper->Previous->Coord) {
        if (upper->IsLower != upper->Previous->IsLower) {
            changeOverlap(axis, upper->Previous);
        }
        Edges[axis].swapWithNext(upper->Previous);
    }
    while (lower->Next && *lower->Coord > *lower->Next->Coord) {
        if (lower->IsLower != lower->Next->IsLower) {
            changeOverlap(axis, lower);
        }
        Edges[axis].swapWithNext(lower);
    }
}
#endif

INCLUDE_ASM("intersect/overlapman", changeOverlap__11cOverlapManiP15tBroadPhaseEdge);
#ifdef SKIP_ASM
// The edge and the next one are about to change places, so their boxes begin or stop to overlap on this axis. Boxes
// that overlap on all three axes get a pair; it goes when they no longer do.
void cOverlapMan::changeOverlap(int axis, tBroadPhaseEdge* edge)
{
    tBoxOverlap* overlap = getOverlap(edge->Box->Index, edge->Next->Box->Index);
    bool overlapped = overlap->Axes == OVERLAP_ALL_AXES;
    overlap->Axes ^= 1 << axis;
    if (overlapped) {
        cBroadPhasePair* pair = Pool.getPair(overlap->Pair);
        pair->Boxes[0]->removePair(pair);
        pair->Boxes[1]->removePair(pair);
        removePair(pair);
    } else if (overlap->Axes == OVERLAP_ALL_AXES) {
        cBroadPhasePair* pair = addPair();
        overlap->Pair = Pool.getIndex(pair);
        pair->Boxes[0] = edge->Box;
        pair->Boxes[1] = edge->Next->Box;
        edge->Box->addPair(pair);
        edge->Next->Box->addPair(pair);
    }
}
#endif

INCLUDE_ASM("intersect/overlapman", getOverlapIndex__11cOverlapManii);
#ifdef SKIP_ASM
// The place of two boxes in the overlap table, which holds the upper triangle of a square, row by row. first has to
// be the smaller number.
int cOverlapMan::getOverlapIndex(int first, int second)
{
    ASSERT(first < second);
    return (Capacity - 1) * first - (first * first + first) / 2 + second - 1;
}
#endif

INCLUDE_ASM("intersect/overlapman", getOverlap__11cOverlapManii);
#ifdef SKIP_ASM
// The entry of two boxes in the overlap table, in either order.
tBoxOverlap* cOverlapMan::getOverlap(int a, int b)
{
    ASSERT(a != b);
    return &Overlaps[a < b ? getOverlapIndex(a, b) : getOverlapIndex(b, a)];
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

INCLUDE_ASM("intersect/overlapman", sortPairs__11cOverlapMan);
#ifdef SKIP_ASM
// Sorts the pairs of every box, then the active ones by getPairKey (an insertion sort from the back), so that the
// collisions are handled in the same order whatever the boxes' history was.
void cOverlapMan::sortPairs()
{
    for (tBroadPhaseEdge* edge = Edges[0].First; edge; edge = edge->Next) {
        if (edge->IsLower) {
            edge->Box->sortPairs();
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

INCLUDE_ASM("intersect/overlapman", overlapManFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void overlapManFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif


INCLUDE_ASM("intersect/overlapman", overlapManFreeArray__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void overlapManFreeArray(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
