// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
// Descriptive file name. The handlers aren't in ai/ai.h because that's an interface header (#pragma interface): the unit
// that implements it emits the vtable of every class in it, and retail has none for cAIStateHandler itself.
#ifndef AI_AISTATEHANDLER_H
#define AI_AISTATEHANDLER_H

class cAI;

// The AI state handlers (RTTI names). Each is a vtable pointer, apart from the pre-race and end-of-race
// handlers; they live inside the cAI.
class cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cPreRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);

    void chooseScriptSet(cAI& ai); // picks ScriptSet
    int usesStartSpeech();
    void startRaceLoaded(cAI& ai);
    void startPreLoad(cAI& ai);
    void startPreRace(cAI& ai);
    void startLoadBlocks(cAI& ai);
    void startPreBlocks(cAI& ai);
    void startInBlocks(cAI& ai);
    void skipToInBlocks(cAI& ai);

    // The scenes before a race, in order: the places of their scripts in a row of gRaceCameraScripts (the scripts' names).
    enum {
        kPreRace_RaceLoaded = 0,
        kPreRace_PreLoad = 1,
        kPreRace_PreRace = 2,
        kPreRace_LoadBlocks = 3,
        kPreRace_PreBlocks = 4,
        kPreRace_InBlocks = 5
    };
    /* 0x4 */ int State;     // the scene that runs
    /* 0x8 */ int ScriptSet; // which of the table's sets of camera animations
};

class cStartRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cCountdownHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
    void UpdateRankingPlacement(cAI& ai) asm("UpdateRankingPlacement"); // _Unknown/tu_001037E0
};

// The step the end of a race is at (descriptive names; cEndRaceHandler::OnUpdate goes through them).
enum tEndRaceStep {
    kEndRace_Results = 0, // waits for the player; the replay starts by itself
    kEndRace_LoadScene = 1,
    kEndRace_Scene = 2, // the winner's or the loser's
    kEndRace_AfterScene = 3, // waits for the player, with the riders in their other models
    kEndRace_LoadReplay = 4,
    kEndRace_LoadRestart = 5,
    kEndRace_GoOn = 6
};

class cEndRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);

    void restartSameRace(cAI& ai);
    void clearTargets(cAI& ai); // _Unknown/tu_001037E0
    void loadForRestart(cAI& ai); // reloads the players' riders
    void restart(cAI& ai);
    void watchReplay(cAI& ai);
    void goOn(cAI& ai);

    /* 0x4 */ tEndRaceStep Step; // the step of the sequence; descriptive name
    // The scene after the race (descriptive names, after the camera scripts EndRacePos, EndRaceNeg and EndRaceBF).
    enum { kEndScene_None = 0, kEndScene_Positive = 1, kEndScene_Negative = 2, kEndScene_BigFinish = 3 };
    /* 0x8 */ int FirstScene; // descriptive name
};

// The lesson handlers and the replay one are defined in other files.
class cLoadLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};
class cPreLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};
class cRestartLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};
class cSelectLessonHandler : public cAIStateHandler { // not in this game's cAI
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};
class cEndLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};
class cReplayEndRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

#endif /* AI_AISTATEHANDLER_H */
