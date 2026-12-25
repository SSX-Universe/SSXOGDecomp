// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
// Descriptive file name (the real one isn't known).
#ifndef AI_AIMANAGER_H
#define AI_AIMANAGER_H

// The AI manager and the two nodes that run before and after the game's update. Only ai/ai.h includes this, at its
// end. The inline members have out-of-line copies in ai/aistate and _Unknown/tu_00114C00 (#pragma implementation there).
#pragma interface

// The loader of the riders' models at cAI+0x128 (a class of _Unknown/tu_001E9xxx with no header yet). The AI
// calls its constructor, destructor and methods as they are named there. Size 0x310.
class tUnknown1E9478 {
public:
    void func_001E9528(int first, int second); // starts loading from the two archives
};
class tUnknown1E8970 {
public:
    void func_001E94D0(); // the constructor
    void func_001E8970(char* rider, int flag);
    int func_001E95F8(int request);
    void func_001E9AE8(int request);
    void func_001E9538(int request);

    char Unknown000[0x310];
};

// The AI manager, this game's layout (size 0x448): a cBxObjNode, then the state the replay saves (cAIState).
class cAI : public cBxObjNode, public cAIState {
public:
    // The four presses of the results screen (ui/overlayman calls them).
    void func_001028C8();
    void func_001028D8();
    void func_001028E8();
    void func_001028F8();
    cAI(int bucket);
    virtual ~cAI();
    virtual void update();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    virtual void setAIState(tAIState state);
    virtual void func_00100130();
    virtual void InitPlayers();
    virtual void startModeScripts();
    virtual void func_00100570();
    virtual void func_001006F0(int load, int restart);
    virtual void restart();
    virtual void func_00100BB8();
    virtual void func_00100E90(int arg);
    virtual void startRace();
    virtual void finishRace(int arg);
    void forceAIState(tAIState state);
    void endLesson();
    int func_00100528(int pad);
    int hasCountdown(); // whether this race has no countdown
    void func_00101488();
    void func_001014F0(int arg);
    void func_00102778(); // reads the players' pads for the replay
    int isLessonMode(); // whether the mode is 6
    int func_00103530();
    int func_00103548();

    // Header inlines in the original; ai/ai holds the copies (the order is the reverse of 0x103560-0x1035B0).
    tAIState func_001035B0();
    const char* func_001035A8();
    int func_001035A0();
    float func_00103598();
    int getNumPadPlayers();
    int func_00103570();
    int func_00103560();

    // How many riders there are (SSX 3's inline; its NumberOfRidersAllocated).
    int getNumRiders() const { return NumberOfRidersAllocated; }
    int getNumPlayers() { return NumberOfPlayersAllocated; } // PSP map; SSX 3's inline too

    /* 0x02C */ cPreRaceHandler PreRaceHandler;
    /* 0x038 */ cStartRaceHandler StartRaceHandler;
    /* 0x03C */ cCountdownHandler CountdownHandler;
    /* 0x040 */ cRaceHandler RaceHandler;
    /* 0x044 */ cEndRaceHandler EndRaceHandler;
    /* 0x050 */ cLoadLessonHandler LoadLessonHandler;
    /* 0x054 */ cPreLessonHandler PreLessonHandler;
    /* 0x058 */ cRestartLessonHandler RestartLessonHandler;
    /* 0x05C */ cEndLessonHandler EndLessonHandler;
    /* 0x060 */ cReplayEndRaceHandler ReplayEndRaceHandler;
    /* 0x064 */ cAIStateHandler* PreviousAIStateHandler;
    /* 0x068 */ cAIStateHandler* CurrentAIStateHandler;
    /* 0x06C */ const char* AIStateName;
    /* 0x070 */ cInput* Inputs[4]; // descriptive name
    /* 0x080 */ int NumberOfPlayersAllocated; // the number of players
    /* 0x084 */ int NumberOfComputersAllocated; // the number of computer riders
    /* 0x088 */ int NumberOfExtraPlayers; // descriptive name
    /* 0x08C */ int NumberOfRidersAllocated; // the number of riders
    /* 0x090 */ cPlayer* Players[4];
    /* 0x0A0 */ cComputer* Computers[6];
    /* 0x0B8 */ void* UnknownB4[4];
    /* 0x0C8 */ cBoarder* Boarders[6]; // the riders, NumberOfRidersAllocated of them
    /* 0x0E0 */ bool IsRestart; // descriptive name
    /* 0x0E4 */ bool HasNewEntries;
    /* 0x0E8 */ int IsEyesViewHeld[6];
    /* 0x100 */ cAsyncBigFile AsyncFile0;
    /* 0x114 */ cAsyncBigFile AsyncFile1;
    /* 0x128 */ tUnknown1E8970 BoarderLoad;
    /* 0x438 */ int IsLoading; // set while the riders' models load
    /* 0x43C */ int LoadingRider;
    /* 0x440 */ int LoadingSlot; // the load request
    /* 0x444 */ char* Unknown504; // a 0x41000-byte buffer for the sound bank
};

// An object driven by the AI before the game's update (RTTI name; vtable slot 1 is its update).
class cPreAI : public cBxObjNode {
public:
    cPreAI(int bucket) : cBxObjNode(bucket) {}
    virtual ~cPreAI() {}
    virtual void update();
};

// The same after it.
class cPostAI : public cBxObjNode {
public:
    cPostAI(int bucket) : cBxObjNode(bucket) {}
    virtual ~cPostAI() {}
    virtual void update();
    void func_001032D0();
};

#endif /* AI_AIMANAGER_H */
