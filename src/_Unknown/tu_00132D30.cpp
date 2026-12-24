#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "bx/appman.h"
#include "input/padcache.h"
#include "main/game.h"
#include "math/eamath.h"
#include "object/broadphasebox.h"
#include "bx/bxobjnode.h"
#include "replay/replay.h"

// The pad rumble of a player (unnamed; SSX 3 keeps its two levels in cPlayer itself).
class cUnknown133240 {
public:
    cUnknown133240(cPadDevice* pad);
    void func_00133250(const t4Vector& velocity, const t4Vector& normal); // a hit
    void func_00133388(float amount);
    void func_00133498(); // passes the level to the pad and lets it fade

    /* 0x0 */ cPadDevice* Pad;
    /* 0x4 */ float Unknown4; // the rumble's level
};
#endif

INCLUDE_ASM("_Unknown/tu_00132D30", __14cBroadPhaseBox);
#ifdef SKIP_ASM
cBroadPhaseBox::cBroadPhaseBox()
{
    LastPair = 0;
    Pairs = 0;
    for (int i = 0; i < 3; i++) {
        Lower[i].Box = this;
        Upper[i].Box = this;
        Lower[i].IsLower = 1;
        Upper[i].IsLower = 0;
        Lower[i].Coord = 0;
        Upper[i].Coord = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00132D30", func_00132D78__14cBroadPhaseBoxP15cBroadPhasePair);
#ifdef SKIP_ASM
// Descriptive name: the pair's side the box is on, checked afterwards.
static inline int pairSide(cBroadPhasePair* pair, cBroadPhaseBox* box)
{
    int index = pair->getIndex(box);
    ASSERT(pair->Boxes[index] == box);
    return index;
}

void cBroadPhaseBox::func_00132D78(cBroadPhasePair* pair)
{
    ASSERT(this == pair->Boxes[0] || this == pair->Boxes[1]);
    int side = pairSide(pair, this);
    pair->Previous[side] = LastPair;
    pair->Next[side] = 0;
    if (LastPair) {
        ASSERT(this == LastPair->Boxes[0] || this == LastPair->Boxes[1]);
        LastPair->Next[pairSide(LastPair, this)] = pair;
    } else {
        Pairs = pair;
    }
    LastPair = pair;
}
#endif

INCLUDE_ASM("_Unknown/tu_00132D30", func_00132E08__14cBroadPhaseBoxP15cBroadPhasePair);
#ifdef SKIP_ASM
void cBroadPhaseBox::func_00132E08(cBroadPhasePair* pair)
{
    ASSERT(this == pair->Boxes[0] || this == pair->Boxes[1]);
    int side = pairSide(pair, this);
    if (pair->Previous[side]) {
        ASSERT(this == pair->Previous[side]->Boxes[0] || this == pair->Previous[side]->Boxes[1]);
        pair->Previous[side]->Next[pairSide(pair->Previous[side], this)] = pair->Next[side];
    } else {
        Pairs = pair->Next[side];
    }
    if (pair->Next[side]) {
        ASSERT(this == pair->Next[side]->Boxes[0] || this == pair->Next[side]->Boxes[1]);
        pair->Next[side]->Previous[pairSide(pair->Next[side], this)] = pair->Previous[side];
    } else {
        LastPair = pair->Previous[side];
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00132D30", func_00132F10__14cBroadPhaseBoxPC6t4vectT1);
#ifdef SKIP_ASM
void cBroadPhaseBox::func_00132F10(const t4vect* min, const t4vect* max)
{
    Lower[0].Coord = &min->Vector.X;
    Upper[0].Coord = &max->Vector.X;
    Lower[1].Coord = &min->Vector.Y;
    Upper[1].Coord = &max->Vector.Y;
    Lower[2].Coord = &min->Vector.Z;
    Upper[2].Coord = &max->Vector.Z;
}
#endif


INCLUDE_ASM("_Unknown/tu_00132D30", func_00132F40__14cBroadPhaseBoxPC6t3vectT1);
#ifdef SKIP_ASM
void cBroadPhaseBox::func_00132F40(const t3vect* min, const t3vect* max)
{
    Lower[0].Coord = &min->Vector.X;
    Upper[0].Coord = &max->Vector.X;
    Lower[1].Coord = &min->Vector.Y;
    Upper[1].Coord = &max->Vector.Y;
    Lower[2].Coord = &min->Vector.Z;
    Upper[2].Coord = &max->Vector.Z;
}
#endif

INCLUDE_ASM("_Unknown/tu_00132D30", func_00132F70__14cBroadPhaseBox);
#ifdef SKIP_ASM
// 98.2%: retail keeps the branch of the box-in-pair assert at the top of the sort loop; ours loses it (676 of
// 688 bytes).
// Descriptive name: the check every use of a pair's box lists makes.
static inline cBroadPhaseBox* otherChecked(cBroadPhasePair* pair, cBroadPhaseBox* box)
{
    ASSERT(box == pair->Boxes[0] || box == pair->Boxes[1]);
    return pair->Boxes[!pairSide(pair, box)];
}

void cBroadPhaseBox::func_00132F70()
{
    if (LastPair) {
        ASSERT(this == LastPair->Boxes[0] || this == LastPair->Boxes[1]);
        cBroadPhasePair* before;
        for (cBroadPhasePair* pair = LastPair->Previous[LastPair->func_00111098(this)]; pair; pair = before) {
            ASSERT(this == pair->Boxes[0] || this == pair->Boxes[1]);
            cBroadPhasePair* next = pair->Next[pair->func_00111098(this)];
            before = pair->Previous[pair->func_00111098(this)];
            cBroadPhasePair* previous = before;
            unsigned int key = pair->Boxes[!pairSide(pair, this)]->Owner->getSortIndex();
            do {
                if (!(otherChecked(next, this)->Owner->getSortIndex() < key)) {
                    break;
                }
                ASSERT(this == next->Boxes[0] || this == next->Boxes[1]);
                cBroadPhasePair* after = next->Next[next->func_00111098(this)];
                if (previous) {
                    ASSERT(this == previous->Boxes[0] || this == previous->Boxes[1]);
                    previous->Next[previous->func_00111098(this)] = next;
                } else {
                    Pairs = next;
                }
                if (after) {
                    ASSERT(this == after->Boxes[0] || this == after->Boxes[1]);
                    after->Previous[after->func_00111098(this)] = pair;
                } else {
                    LastPair = pair;
                }
                ASSERT(this == pair->Boxes[0] || this == pair->Boxes[1]);
                pair->Next[pair->func_00111098(this)] = after;
                pair->Previous[pair->func_00111098(this)] = next;
                ASSERT(this == next->Boxes[0] || this == next->Boxes[1]);
                next->Next[next->func_00111098(this)] = pair;
                next->Previous[next->func_00111098(this)] = previous;
                previous = next;
                next = after;
            } while (next);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00132D30", func_00133220__15cBroadPhasePairP14cBroadPhaseBox);
#ifdef SKIP_ASM
// 1 if the box is the pair's second one.
int cBroadPhasePair::func_00133220(cBroadPhaseBox* box)
{
    int index = getIndex(box);
    ASSERT(Boxes[index] == box);
    return index;
}
#endif

INCLUDE_ASM("_Unknown/tu_00132D30", __14cUnknown133240P10cPadDevice);
#ifdef SKIP_ASM
cUnknown133240::cUnknown133240(cPadDevice* pad)
{
    Pad = pad;
    Unknown4 = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00132D30", func_00133250__14cUnknown133240RC8t4VectorT1);
#ifdef SKIP_ASM
// A hit against a surface: the faster it is, the longer the small motor runs.
void cUnknown133240::func_00133250(const t4Vector& velocity, const t4Vector& normal)
{
    float level = bracket(0.0f, velocity * normal * -1.3888888f, 2.0f);
    if (level > 0.3f && !(D_002852F8.getGame()->Unknown40 && D_002852F8.getGame()->Unknown40->isPlayback())) {
        Pad->func_0017AA58(1, static_cast<int>(bracket(0.02f, level * 1.6666666f, 0.1f) * 60.0f));
    }
    if (Unknown4 < level) {
        Unknown4 = level;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00132D30", func_00133388__14cUnknown133240f);
#ifdef SKIP_ASM
void cUnknown133240::func_00133388(float amount)
{
    if (amount > 0.5f && !(D_002852F8.getGame()->Unknown40 && D_002852F8.getGame()->Unknown40->isPlayback())) {
        Pad->func_0017AA58(1, static_cast<int>(bracket(0.02f, amount * 1.6666666f, 0.1f) * 60.0f));
    }
    Unknown4 = bracket(Unknown4, amount + 0.8f, 2.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00132D30", func_00133498__14cUnknown133240);
#ifdef SKIP_ASM
void cUnknown133240::func_00133498()
{
    if (Unknown4 > 0.0f && !(D_002852F8.getGame()->Unknown40 && D_002852F8.getGame()->Unknown40->isPlayback())) {
        Pad->func_0017AA60(2, Unknown4 > 1.0f ? 1.0f : Unknown4);
        Unknown4 = Unknown4 * 0.98333335f - 0.025f;
        if (Unknown4 <= 0.0f) {
            Pad->func_0017AA60(-1, 0.0f);
        }
    } else {
        Pad->func_0017AA60(-1, 0.0f);
    }
}
#endif
