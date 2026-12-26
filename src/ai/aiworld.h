// Started as the SSX Tricky decomp's header (GlitcherOG/SSXTrickyDecomp, commit 14b0829): what no matching function of
// this game uses is Tricky's and unchecked.
#ifndef AI_AIWORLD_H
#define AI_AIWORLD_H

// The inline members have out-of-line copies in ai/aiworld.cpp (#pragma implementation there).
#pragma interface

#include "ai/ai.h"
#include "world/coursedata.h"

// A slot of cAIWorld's table: the object, how many updates it has left, and a flag.
struct tAIWorldEntry {
    /* 0x0 */ void* Object;
    /* 0x4 */ short Count;
    /* 0x6 */ short Flag;
};

// RTTI name; the node that keeps the objects the AI cars react to alive. Slot 1 is its update. Only what
// decompiled code uses is declared.
class cAIWorld : public cBxObjNode {
public:
    cAIWorld(int bucket) : cBxObjNode(bucket) {}
    virtual ~cAIWorld() {}
    virtual void update();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);

    void clear(); // clears both arrays
    void requestGroupsAround(const t4vect& position);
    void ageEntries();
    void updateGroups();
    void dropAll();
    void request(int id);

    /* 0x00C */ tAIWorldEntry Entries[0x6C];
    /* 0x36C */ int Slots[0x6C]; // the id of each entry's object (-1 for none)
};

void initWorld(cAIWorld* world); // the same as clear
// Called with a cAIWorld, which it doesn't use.
void resetCourseObjects(cAIWorld* world);
// Clears the entries, then calls resetCourseObjects; restartWorld forwards to it.
void resetWorld(cAIWorld* world);
void shutdownWorld(cAIWorld* world);
void restartWorld(cAIWorld* world);

#endif /* AI_AIWORLD_H */
