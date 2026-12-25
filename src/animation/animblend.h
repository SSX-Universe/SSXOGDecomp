// Descriptive file name (the real one isn't known): what animation/animblend has that other units use.
#ifndef ANIMATION_ANIMBLEND_H
#define ANIMATION_ANIMBLEND_H

#include "math/vector.h"

class cBxReplayFrame;

// An entry with an empty constructor (tRiderModelPose).
struct tUnknownListEntry {
    tUnknownListEntry() {}
    int Unknown0;
};

// One joint's three angles, as a clip's frames hold them (descriptive names).
struct tJointAngles {
    short X;
    short Y;
    short Z;
};

// The base of an animation sequence (vtable D_002BBD98, size 0x1D4): what it blends and where it is in its list.
// The animation player's sequences are cBoarderSequence (animation/animbank.h); the sentinels of its list and the
// rider model's two lists are this class itself. The calls retail makes directly are written qualified.
struct tUnknown1EAAF0 {
    tUnknown1EAAF0(); // in line (ai/sequencelist.h)
    virtual void release();                                  // empty here
    virtual void reset();                                    // resets the state
    virtual void writeToReplayFrame(cBxReplayFrame* frame);  // writes its first 0x30 bytes to a replay
    virtual void readFromReplayFrame(cBxReplayFrame* frame); // reads them back
    void advanceBlend();
    /* 0x000 */ int StateSize; // the replay keeps the first 0x30 bytes
    /* 0x004 */ int StateMarker;
    /* 0x008 */ float Weight;
    /* 0x00C */ float FadeSpeed;
    /* 0x010 */ float FrameRateFactor;
    /* 0x014 */ float HeadingOffset;
    /* 0x018 */ unsigned int GraftingMask;
    /* 0x01C */ char JointCount;
    /* 0x020 */ int IsLooping;
    /* 0x024 */ int HasExpired;
    /* 0x028 */ int Unknown28;
    /* 0x02C */ int HasExtras; // descriptive name
    /* 0x030 */ class cBoarderSequence* Previous; // descriptive name
    /* 0x034 */ class cBoarderSequence* Next;     // descriptive name
    /* 0x038 */ tJointAngles Joints[22];          // descriptive name: the pose the sequence blends to
    /* 0x0BC */ t3Vector Extras[22];              // descriptive name: the joints' offsets
    /* 0x1C4 */ t3Vector Position;                // descriptive name: the root's
};

#endif
