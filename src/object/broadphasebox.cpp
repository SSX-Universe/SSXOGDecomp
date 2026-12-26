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
class cPadRumble {
public:
    cPadRumble(cPadDevice* pad);
    void addHit(const t4Vector& velocity, const t4Vector& normal); // a hit
    void addAmount(float amount);
    void update(); // passes the level to the pad and lets it fade

    /* 0x0 */ cPadDevice* Pad;
    /* 0x4 */ float Level; // the rumble's level; descriptive name
};
#endif

INCLUDE_ASM("object/broadphasebox", __14cBroadPhaseBox);
#ifdef SKIP_ASM
// A box without bounds: setBounds has to follow. Each axis has two ends, the lower and the upper one.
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

INCLUDE_ASM("object/broadphasebox", addPair__14cBroadPhaseBoxP15cBroadPhasePair);
#ifdef SKIP_ASM
// Descriptive name: the pair's side the box is on, checked afterwards.
static inline int pairSide(cBroadPhasePair* pair, cBroadPhaseBox* box)
{
    int index = pair->getIndex(box);
    ASSERT(pair->Boxes[index] == box);
    return index;
}

void cBroadPhaseBox::addPair(cBroadPhasePair* pair)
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

INCLUDE_ASM("object/broadphasebox", removePair__14cBroadPhaseBoxP15cBroadPhasePair);
#ifdef SKIP_ASM
// Takes a pair out of this box's list. A pair is in the lists of both its boxes, so it has two links each way.
void cBroadPhaseBox::removePair(cBroadPhasePair* pair)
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

INCLUDE_ASM("object/broadphasebox", setBounds__14cBroadPhaseBoxPC6t4vectT1);
#ifdef SKIP_ASM
// The box's ends point at its owner's bounds, so they move with it.
void cBroadPhaseBox::setBounds(const t4vect* min, const t4vect* max)
{
    Lower[0].Coord = &min->Vector.X;
    Upper[0].Coord = &max->Vector.X;
    Lower[1].Coord = &min->Vector.Y;
    Upper[1].Coord = &max->Vector.Y;
    Lower[2].Coord = &min->Vector.Z;
    Upper[2].Coord = &max->Vector.Z;
}
#endif


INCLUDE_ASM("object/broadphasebox", setBounds__14cBroadPhaseBoxPC6t3vectT1);
#ifdef SKIP_ASM
// The same for bounds of three parts.
void cBroadPhaseBox::setBounds(const t3vect* min, const t3vect* max)
{
    Lower[0].Coord = &min->Vector.X;
    Upper[0].Coord = &max->Vector.X;
    Lower[1].Coord = &min->Vector.Y;
    Upper[1].Coord = &max->Vector.Y;
    Lower[2].Coord = &min->Vector.Z;
    Upper[2].Coord = &max->Vector.Z;
}
#endif

INCLUDE_ASM("object/broadphasebox", sortPairs__14cBroadPhaseBox);
#ifdef SKIP_ASM
// Sorts the pairs by the sort index of the other box's owner, lowest first: an insertion sort from the end of the
// list.
void cBroadPhaseBox::sortPairs()
{
    if (LastPair) {
        ASSERT(this == LastPair->Boxes[0] || this == LastPair->Boxes[1]);
        cBroadPhasePair* before;
        for (cBroadPhasePair* pair = LastPair->Previous[LastPair->isSecond(this)]; pair; pair = before) {
            ASSERT(this == pair->Boxes[0] || this == pair->Boxes[1]);
            cBroadPhasePair* next = pair->Next[pair->isSecond(this)];
            before = pair->Previous[pair->isSecond(this)];
            cBroadPhasePair* previous = before;
            unsigned int key = pair->Boxes[!pairSide(pair, this)]->Owner->getSortIndex();
            ASSERT(this == next->Boxes[0] || this == next->Boxes[1]);
            do {
                if (!(next->Boxes[!pairSide(next, this)]->Owner->getSortIndex() < key)) {
                    break;
                }
                ASSERT(this == next->Boxes[0] || this == next->Boxes[1]);
                cBroadPhasePair* after = next->Next[next->isSecond(this)];
                if (previous) {
                    ASSERT(this == previous->Boxes[0] || this == previous->Boxes[1]);
                    previous->Next[previous->isSecond(this)] = next;
                } else {
                    Pairs = next;
                }
                if (after) {
                    ASSERT(this == after->Boxes[0] || this == after->Boxes[1]);
                    after->Previous[after->isSecond(this)] = pair;
                } else {
                    LastPair = pair;
                }
                ASSERT(this == pair->Boxes[0] || this == pair->Boxes[1]);
                pair->Next[pair->isSecond(this)] = after;
                pair->Previous[pair->isSecond(this)] = next;
                ASSERT(this == next->Boxes[0] || this == next->Boxes[1]);
                next->Next[next->isSecond(this)] = pair;
                next->Previous[next->isSecond(this)] = previous;
                previous = next;
                next = after;
            } while (next);
        }
    }
}
#endif

INCLUDE_ASM("object/broadphasebox", isSecondBox__15cBroadPhasePairP14cBroadPhaseBox);
#ifdef SKIP_ASM
// 1 if the box is the pair's second one.
int cBroadPhasePair::isSecondBox(cBroadPhaseBox* box)
{
    int index = getIndex(box);
    ASSERT(Boxes[index] == box);
    return index;
}
#endif

INCLUDE_ASM("object/broadphasebox", __10cPadRumbleP10cPadDevice);
#ifdef SKIP_ASM
// Shakes a player's pad.
cPadRumble::cPadRumble(cPadDevice* pad)
{
    Pad = pad;
    Level = 0.0f;
}
#endif

INCLUDE_ASM("object/broadphasebox", addHit__10cPadRumbleRC8t4VectorT1);
#ifdef SKIP_ASM
// A hit against a surface: a hard one runs the small motor for 0.1 seconds (the limits leave nothing else), and the
// large motor's level goes up to the hit's.
void cPadRumble::addHit(const t4Vector& velocity, const t4Vector& normal)
{
    float level = bracket(0.0f, velocity * normal * -1.3888888f, 2.0f);
    if (level > 0.3f && !(gApplication.getGame()->Replay && gApplication.getGame()->Replay->isPlayback())) {
        Pad->setSmallMotor(1, static_cast<int>(bracket(0.02f, level * 1.6666666f, 0.1f) * 60.0f));
    }
    if (Level < level) {
        Level = level;
    }
}
#endif

INCLUDE_ASM("object/broadphasebox", addAmount__10cPadRumblef);
#ifdef SKIP_ASM
// A knock. One over half runs the small motor for 0.1 seconds (the limits leave nothing else); the large one is given
// 0.8 more than the knock, 2 at most. The small motor is still in a replay.
void cPadRumble::addAmount(float amount)
{
    if (amount > 0.5f && !(gApplication.getGame()->Replay && gApplication.getGame()->Replay->isPlayback())) {
        Pad->setSmallMotor(1, static_cast<int>(bracket(0.02f, amount * 1.6666666f, 0.1f) * 60.0f));
    }
    Level = bracket(Level, amount + 0.8f, 2.0f);
}
#endif

INCLUDE_ASM("object/broadphasebox", update__10cPadRumble);
#ifdef SKIP_ASM
// Runs the large motor for the next two frames, at a strength that dies away.
void cPadRumble::update()
{
    if (Level > 0.0f && !(gApplication.getGame()->Replay && gApplication.getGame()->Replay->isPlayback())) {
        Pad->setLargeMotor(2, Level > 1.0f ? 1.0f : Level);
        Level = Level * 0.98333335f - 0.025f;
        if (Level <= 0.0f) {
            Pad->setLargeMotor(-1, 0.0f);
        }
    } else {
        Pad->setLargeMotor(-1, 0.0f);
    }
}
#endif
