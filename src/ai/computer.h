// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// ai/boarderrender compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
// Descriptive file name (the real one isn't known).
#ifndef AI_COMPUTER_H
#define AI_COMPUTER_H

#include "ai/boarderhandler.h"
#include "replay/recordheader.h"

// Descriptive names (SSX Tricky's); only the values this game's code was seen to share.
enum tCruiseLogicID {
    kCruise_JumpSetup = 0,
    kCruise_FollowPath = 1,
    kCruise_AvoidTarget = 2,
    kCruise_AttackTarget = 3,
};

// Saved immediately after the boarder handler, starting at 0x860.
class cComputerState : public cReplayRecordHeader {
public:
    /* 0x08 */ float mDesiredSpeed;
    /* 0x0C */ float mAccuracy;
    /* 0x10 */ float BaseAccuracy; // descriptive name
    /* 0x14 */ float LeadAccuracy; // descriptive name
    /* 0x18 */ int mGrabID;
    /* 0x1C */ int mIsSpinTrick;
    /* 0x20 */ int mIsGonnaMessUp;
    /* 0x24 */ int mIsNaturalAir;
    /* 0x28 */ float mSpinAxis;
    /* 0x2C */ float mFlipAxis;
    /* 0x30 */ int mTargetID;
    /* 0x34 */ int mWanderTime;
    /* 0x38 */ int mBadHeadingTime;
    /* 0x3C */ short HandlerIndex;
    /* 0x3E */ char Unknown89E[2];
};

class cComputer : public cBoarderHandler, public cComputerState {
public:
    typedef void (cComputer::*CruiseLogic)(tControlCmd*);
    cComputer(const int bucket);
    virtual ~cComputer();
    float calcTurn(const t4vect& target);
    void Init();
    virtual void initAlways();
    virtual void getControlCmd(tControlCmd* cmd);
    virtual float getSkill();
    void getCruiseCmd(tControlCmd* cmd);
    void getGateCmd(tControlCmd* cmd);
    void getPrewindCmd(tControlCmd* cmd);
    void getJumpCmd(tControlCmd* cmd);
    void getNaturalAirCmd(tControlCmd* cmd);
    void getWipeoutCmd(tControlCmd* cmd);
    void getAirControlCmd(tControlCmd* cmd);
    void getRailslideCmd(tControlCmd* cmd);
    void getSpinCmd(tControlCmd* cmd);
    // The handlers of _9cComputer$mCruiseLogic (SSX 3 names), in ai/cmpturn.
    void followPathCruise(tControlCmd* cmd);
    void jumpSetupCruise(tControlCmd* cmd);
    void attackTargetCruise(tControlCmd* cmd);
    void avoidTargetCruise(tControlCmd* cmd);
    float calcTilt(const t4vect& target);
    int checkForRail();
    bool checkForTargets(int* value); // whether a rider is near enough to attack (value 1) or to avoid (0)
    bool checkForJumpEvent(float* speed, int* passed, int* wantsSpin, int* wantsFlip);
    bool checkForSpeedZone(float* speed, int* passed);
    bool checkForPunching(int* value);
    bool checkForAttack(int index);
    void setupPrewindState(int wantsSpin, int wantsFlip);
    int isFarBehind();
    int isFarAhead();
    bool checkForReset();
    float setupWarp();
    void setupCrouch(tControlCmd* cmd);
    void setupRecklessCrouch(tControlCmd* cmd);
    void updateSkill();
    void initSkill();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    void setCruiseLogic(int index);

    /* 0x8D0 */ CruiseLogic CurrentHandler;
};

extern cComputer::CruiseLogic _9cComputer$mCruiseLogic[];

// Inlined into readFromReplayFrame; the compiler also emits the out-of-line copy at 0x13A5A0.
inline void cComputer::setCruiseLogic(int index)
{
    CurrentHandler = _9cComputer$mCruiseLogic[index];
    HandlerIndex = index;
}

#endif /* AI_COMPUTER_H */
