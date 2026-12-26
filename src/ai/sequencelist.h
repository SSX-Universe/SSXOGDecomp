#ifndef AI_SEQUENCELIST_H
#define AI_SEQUENCELIST_H

// The list of the animation sequences a player runs (descriptive file name). SSX Tricky's tSkelSequenceList; this
// game's nodes and layout differ, and ai/skelsequence.h (copied from Tricky) has that name, so it is cSkelSequenceList
// here.

#include "animation/animblend.h"

class cBoarderSequence;
class cAnimPlayer;
class cAnimatedRider;

// The methods a sequence and its list share as nodes of a ring (the unsplit code at 0x1EAxxx). No members of its own.
class tSequenceNode {
public:
    int getCount();
    cBoarderSequence* getNode(int index);
    void removeNode(tSequenceNode* other); // takes the node out of the list
    void insertBefore(tSequenceNode* other);
    void removeAll();
    void initList();
};

// The list's two sentinel nodes are whole sequence bases (cSkelSequence, 0x1D4 bytes each); the first one's next
// pointer is the list's head.
// The sequence base's constructor, which retail has in line wherever one is made.
inline cSkelSequence::cSkelSequence()
{
    cSkelSequence::reset();
}

class cSkelSequenceNodes {
public:
    // The methods of tSequenceNode: called on the object itself, but it cannot be a base class, as this compiler
    // gives an empty base class room.
    tSequenceNode* ring() { return reinterpret_cast<tSequenceNode*>(this); }
    int getCount() { return ring()->getCount(); }
    cBoarderSequence* getNode(int index) { return ring()->getNode(index); }

    cSkelSequenceNodes()
    {
        ring()->initList();
        Player = 0;
        Rider = 0;
    }

    /* 0x000 */ cSkelSequence First;
    /* 0x1D4 */ cSkelSequence Last;
    /* 0x3A8 */ cAnimatedRider* Rider; // descriptive name
    /* 0x3AC */ cAnimPlayer* Player;  // descriptive name
};

class cSkelSequenceList : public cSkelSequenceNodes {
public:
    // Its virtual table is at 0x2AC220.
    virtual cBoarderSequence* newSequence();
    cBoarderSequence* findState(int id);
    cBoarderSequence* getState(int id);
    void changeHeadingOffset(float amount);
    void setFlipped(int value);
    void clearHoldFrames();
    void clearHoldFramesOfType(int value);
    void clearAllExpired();
    void fadeOutAll(int frames);
    void setOwner(cAnimatedRider* rider, cAnimPlayer* player); // descriptive name

    cBoarderSequence* head() const { return First.Next; }
    cBoarderSequence* end() { return reinterpret_cast<cBoarderSequence*>(&Last); }
    cBoarderSequence* rend() { return reinterpret_cast<cBoarderSequence*>(&First); } // the end going backwards
};

#endif
