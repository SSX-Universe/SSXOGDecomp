// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef AI_SKELSEQUENCE_H
#define AI_SKELSEQUENCE_H

#pragma interface

#include "replay/recordheader.h"
#include "bx/bxobjnode.h"

class cSkelSequenceState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Weight;
    /* 0x0C */ float FadeSpeed;
    /* 0x10 */ float FrameRateFactor;
    /* 0x14 */ float HeadingOffset;
    /* 0x18 */ unsigned int GraftingMask;
    /* 0x1C */ char Unknown1C;
    /* 0x20 */ int IsLooping;
    /* 0x24 */ int HasExpired;
    /* 0x28 */ int Unknown28;
};

class cSkelSequence : public cSkelSequenceState {
public:
    cSkelSequence() { unknownSlot1(); }
    virtual void unknownSlot0();
    virtual void unknownSlot1();
    virtual void unknownSlot2();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    void func_00203C90(cSkelSequence* node);
    void func_00203C98(cSkelSequence* node);
    cSkelSequence* func_00203CA0();
    cSkelSequence* func_00203CA8();
    void func_00203CB0();
    void func_00203CD8(cSkelSequence* node);

    /* 0x2C */ cSkelSequence* Previous;
    /* 0x30 */ cSkelSequence* Next;
};

// The two sentinel nodes are 0x38 bytes apart. The list type name is unknown.
class cBoarderSequence;
// descriptive name
class tSkelSequenceList {
public:
    tSkelSequenceList() { func_00203B48(); }
    void func_0015A600(int frames);
    void func_0015A658(float delta);
    void func_0015A690(int value);
    cBoarderSequence* func_0015A6C8(int id);
    cBoarderSequence* func_0015A700();
    void func_0015A760();
    void func_0015A798(cBxReplayFrame* data);
    void func_0015A818(cBxReplayFrame* data);
    void func_00203AE0(cSkelSequence* node);
    void func_00203B00(cSkelSequence* node);
    void func_00203B48();
    cSkelSequence* func_00203B60(int index);
    int func_00203B98();
    void func_00203BD8(cSkelSequence* node);
    void func_00203C20();

    /* 0x00 */ cSkelSequence Head;
    /* 0x38 */ cSkelSequence Tail;
};

#endif
