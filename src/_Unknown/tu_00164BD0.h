#ifndef _UNKNOWN_TU_00164BD0_H
#define _UNKNOWN_TU_00164BD0_H

#include "bx/bxobjnode.h"

struct tSoundBox;

// Plays the sound of a sound box the rider is in. Named after its allocation "ActiveAudio"; the functions and members
// have
// descriptive names. Size 0x1C.
class cActiveAudio : public cBxObjNode {
public:
    cActiveAudio(int bucket);
    virtual ~cActiveAudio();
    virtual void update();
    virtual void render();
    virtual int setTarget(tSoundBox* target);
    virtual void releaseTarget();
    virtual int startTargetSound(tSoundBox* target);
    int countDown();
    // Nothing calls these.
    int getUnknown18();
    void setUnknown18(int value);
    int getSound();
    void setSound(int sound);
    int getTicksLeft();
    void setTicksLeft(int ticks);
    tSoundBox* getTarget();
    void putTarget(tSoundBox* target);

    /* 0x0C */ tSoundBox* Target;
    /* 0x10 */ int TicksLeft; // counts down once the rider has left the box
    /* 0x14 */ int Sound; // the sound's handle
    /* 0x18 */ int Unknown18; // nothing uses it
};

// Two derived classes (vtables 0x2AFEA8 and 0x2AFF10) that count down from the start. Nothing makes them.
class cUnknown164E60 : public cActiveAudio {
public:
    cUnknown164E60(int bucket);
    virtual ~cUnknown164E60();
    virtual void update();
};
class cUnknown164F60 : public cActiveAudio {
public:
    cUnknown164F60(int bucket);
    virtual ~cUnknown164F60();
    virtual void update();
};

#endif
