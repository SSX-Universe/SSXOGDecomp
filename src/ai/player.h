// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// ai/boarderrender compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef AI_PLAYER_H
#define AI_PLAYER_H

#include "_Unknown/tu_00150670.h"
#include "ai/boarderhandler.h"
#include "replay/recordheader.h"

class cBxReplayFrame;
class cInput;
class cPadDevice;
class cReplayCache;
class cHighlightRecorder;
class cHighlight;
union tComputerInput;

class cPlayerState : public cReplayRecordHeader {
public:
    /* 0x08 */ int RandomGrab; // descriptive name
};

class cPlayer : public cBoarderHandler, public cPlayerState {
public:
    cPlayer(int bucket);
    virtual ~cPlayer();
    // These override the rider's virtuals of the same address (cPlayer's vtable of the rider is at 0x36F168).
    virtual void update();
    virtual void func_00122E50(tComputerInput* input);
    virtual void func_0011A798(const t4Vector& position, const t4Vector& a, const t4Vector& b);
    virtual void func_0011A7A0(float amount);
    virtual void func_00122D90(int value);
    virtual void func_00122D88(float value);
    virtual void func_00122D80(float value);
    virtual void func_00122D70();
    virtual void func_00122D68();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    // Whether an event of the type lies on the AI path up to this far ahead of the rider.
    bool func_00153220(int type, float distance);
    void setInput(cInput* input);
    void func_00152770(cInput* input);
    void func_00153130();
    cHighlight* func_00153538(int index);
    bool func_00153558(int index);
    cInput* func_00153660();

    /* 0x870 */ cInput* Input;
    /* 0x874 */ cUnknown150A70* Vibration; // descriptive name
    /* 0x878 */ cReplayCache* ReplayCache; // SSX 3 name
    /* 0x87C */ cHighlightRecorder* Recorder;
};

#endif /* AI_PLAYER_H */
