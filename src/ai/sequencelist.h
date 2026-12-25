#ifndef AI_SEQUENCELIST_H
#define AI_SEQUENCELIST_H

// The list of the animation sequences a player runs (descriptive file name). SSX Tricky's tSkelSequenceList; this
// game's nodes and layout differ, and ai/skelsequence.h (copied from Tricky) has that name, so it is cSkelSequenceList
// here.

#include "animation/animblend.h"

class cBoarderSequence;
class cAnimPlayer;
class cUnknownRider;

// The methods a sequence and its list share as nodes of a ring (the unsplit code at 0x1EAxxx). No members of its own.
class tUnknown1EAC20 {
public:
    int getCount();
    cBoarderSequence* getNode(int index);
    void func_001EACB0(tUnknown1EAC20* other); // takes the node out of the list
    void insertBefore(tUnknown1EAC20* other);
    void removeAll();
    void initList();
};

// The list's two sentinel nodes are whole sequence bases (tUnknown1EAAF0, 0x1D4 bytes each); the first one's next
// pointer is the list's head.
// The sequence base's constructor, which retail has in line wherever one is made.
inline tUnknown1EAAF0::tUnknown1EAAF0()
{
    tUnknown1EAAF0::reset();
}

class cSkelSequenceNodes {
public:
    // The methods of tUnknown1EAC20: called on the object itself, but it cannot be a base class, as this compiler
    // gives an empty base class room.
    tUnknown1EAC20* ring() { return reinterpret_cast<tUnknown1EAC20*>(this); }
    int getCount() { return ring()->getCount(); }
    cBoarderSequence* getNode(int index) { return ring()->getNode(index); }

    cSkelSequenceNodes()
    {
        ring()->initList();
        Player = 0;
        Rider = 0;
    }

    /* 0x000 */ tUnknown1EAAF0 First;
    /* 0x1D4 */ tUnknown1EAAF0 Last;
    /* 0x3A8 */ cUnknownRider* Rider; // descriptive name
    /* 0x3AC */ cAnimPlayer* Player;  // descriptive name
};

class cSkelSequenceList : public cSkelSequenceNodes {
public:
    // Its virtual table is at 0x2AC220.
    virtual cBoarderSequence* newSequence();
    cBoarderSequence* findState(int id);
    cBoarderSequence* getState(int id);
    void changeHeadingOffset(float amount);
    void func_00148798(int value);
    void clearHoldFrames();
    void clearHoldFramesOfType(int value);
    void clearAllExpired();
    void fadeOutAll(int frames);
    void setOwner(cUnknownRider* rider, cAnimPlayer* player); // descriptive name

    cBoarderSequence* head() const { return First.Next; }
    cBoarderSequence* end() { return reinterpret_cast<cBoarderSequence*>(&Last); }
    cBoarderSequence* rend() { return reinterpret_cast<cBoarderSequence*>(&First); } // the end going backwards
};

#endif
