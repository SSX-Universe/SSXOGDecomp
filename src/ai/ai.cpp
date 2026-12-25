#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaytextcolours.h"
#endif
#ifdef SKIP_ASM
// The header's inline constructors and destructors: retail's copies are in this unit.
#pragma implementation "aimanager.h"
#endif
#include "ai/ai.h"
#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "camera/camera.h"
#include "sound/bxaudio.h"
#include "input/input.h"
#include "input/padcache.h"
#include "main/game.h"
#include "ai/computer.h"
#include "ai/player.h"
#include "ai/boarder.h"
#include "replay/replay.h"
#include "ui/overlayman.h"
#include "ui/replayoverlay.h"
#include "bx/bxutil.h"
#include "bxassert.h"
#include "realmem.h"
#include "ssort.h"
#include "math/eamath.h"

// One of the race's riders as the settings hold it (descriptive name).
struct tRaceRider {
    /* 0x00 */ char Unknown00[0x54];
    /* 0x54 */ signed char Pad; // the pad that steers him, -1 for a computer rider
    /* 0x55 */ char Unknown55[0x68 - 0x55];
};

// The race that is set up: the part of the game's settings object (gGameData) from 0x1278, D_0027B810 by
// its own symbol.
struct tRaceSettings {
    /* 0x000 */ int Count;
    /* 0x004 */ tRaceRider Riders[6];
    /* 0x274 */ int Track;
    /* 0x278 */ int Mode;
    /* 0x27C */ unsigned int Seed;
};

// The part of a rider's run counts (rider 0x83D0) that the results keep.
struct tRaceCounts {
    int Unknown00[29];
};

// The end of the race's results, after the settings (from 0x3F8 of them).
struct tRaceResults {
    /* 0x00 */ int Places[6];
    /* 0x18 */ int Scores[6];
    /* 0x30 */ tRaceCounts Counts[6];
};

struct tRaceSettingsAll {
    /* 0x000 */ tRaceSettings Race;
    /* 0x280 */ char Unknown280[0x3F8 - 0x280];
    /* 0x3F8 */ int Unknown3F8;
    /* 0x3FC */ tRaceResults Results;
};

struct tGameSettingsView {
    /* 0x0000 */ char Unknown0000[0x1278];
    /* 0x1278 */ tRaceSettingsAll Race;
};

extern tRaceSettings D_0027B810;
extern cGameData gGameData;
extern cPadCache gPadCache;
extern cPathSys gPaths;
class cCourseData;
extern cCourseData gCourseData;
void restartScript(cCourseData* table, int script);
void seedAIRandom(unsigned int seed);

// The anim banks and the two pools (the object gAnimBankMan, animation/animbank).
class cUnknown146910 {
public:
    char Unknown0000[0x100]; // placeholder: the object is not small data
    int unloadBanks(int arg);
    int updateStreaming();
    int streamRaceBanks();
    int loadLessonBanks();
};
extern cUnknown146910 gAnimBankMan;
void loadStartGateBanks(void* self, int arg);
void streamStartGateBanks(void* self);
extern "C" void streamFinishBanks(void* self);
extern "C" int SYNCTASK_run(int arg);

// The settings object's race through a pointer: retail builds the object's address and adds 0x1278 to it.
static inline tRaceSettingsAll& raceSettings(cGameData& table)
{
    return reinterpret_cast<tGameSettingsView&>(table).Race;
}

// A record of the table of courses at gVenueRecords.
struct tAICourse {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Unknown0C; // the time limit, in hundredths
    /* 0x10 */ char Unknown10[8];
};
extern tAICourse gVenueRecords[];

// The names of the camera animations of each set the pre-race handler picks from.
struct tAIRaceCameras {
    const char* Names[6];
};
extern tAIRaceCameras D_00277AC8[];

struct tAIUnknown27E9A8 {
    int Unknown00;
    int Unknown04;
    int Unknown08;
};
extern tAIUnknown27E9A8 gNews[];
extern int gNumNews; // how many of gNews there are
extern int gNewRecords[]; // the first word of gNewRecords[0], the rider index (main/gamedata)

// The flags of a rider's parts, passed to the loader by value (_Unknown/tu_001E9xxx).
class tPartFlags {
public:
    void func_001E93D8();
    void func_001E93F0();
    void func_001E9428();
    void func_001E9448();

    int Unknown0;
};

extern "C" int queueRiderLoad(tUnknown1E8970* loader, cBoarder* rider, int flag, tPartFlags flags);
void func_001E9510(tUnknown1E8970* loader, int flags);
extern "C" void loadRiderNow(tUnknown1E8970* loader, cBoarder* rider, int flag, tPartFlags flags);
void debug_printf(const char* format, ...);
extern "C" void UpdateGroupAI(cRaceHandler* handler, cAI& ai);
extern "C" void updateBoarderPose(void* player);
extern "C" int func_00154078(cGameData* table);
int getShowoffMedal(int arg, int track);
int getRaceMedal(int place);
extern "C" void setDefaults(cInput* input, cPadDevice* pad);
extern "C" int func_00181638(cInput* input, int button);
extern "C" int func_00181688(cInput* input, int button);
extern "C" int isScriptPlaying(cBxCamera* camera);
extern "C" void stopScript(cBxCamera* camera);
extern "C" void holdPicture();
extern "C" void clearAllNew__9cGameData(cGameData* table);
extern "C" int MEM_totalunused();
int MEM_largestunused();
extern "C" void setCameraRider(cBxCamera* camera, cBoarder* rider);

// The sound banks' first instance, +0x8C (2 while it loads).
static inline int soundBankState()
{
    return reinterpret_cast<int*>(*reinterpret_cast<char**>(reinterpret_cast<char*>(gpBXAudio) + 0x351C4))[0x8C / 4];
}

// Whether the rider's models are loaded (cBoarderModel's flag, at 0x6580 of it in this game).
static inline int isRiderLoaded(cBoarder* rider)
{
    return rider->Model.InUse;
}

static inline cReplay* gameReplay()
{
    cGame* game = D_002852F8.getGame();
    cReplay* replay = game->Replay;
    ASSERT(game != 0);
    return replay;
}

static inline cBxCamera* gameCamera()
{
    return D_002852F8.getGame()->Views[0].Camera;
}

static inline tRaceRider* riderSettings(cBoarder* rider)
{
    return reinterpret_cast<tRaceRider*>(rider->Entry);
}

INCLUDE_ASM("ai/ai", init__3cAI);
#ifdef SKIP_ASM
void cAI::init()
{
    SortIndex = 1;
    NoSortIndex = 1;
    PreviousAIState = AIS_Null;
    PreviousAIStateHandler = 0;
    CurrentAIState = AIS_Null;
    CurrentAIStateHandler = 0;
    AIStateName = 0;
    IsRestart = 0;
    HasNewEntries = 0;
    IsLoading = 0;
    LoadingRider = -1;
    LoadingSlot = -1;
    Unknown504 = new ("AISoundBuf", 0) char[0x41000];
    for (int i = 3; i >= 0; i--) {
        Inputs[i] = 0;
    }
    InitPlayers();
}
#endif

INCLUDE_ASM("ai/ai", InitPlayers__3cAI);
#ifdef SKIP_ASM
// 93.8%: checked against the assembly; the behaviour is the same; the order in which the member addresses are kept
// on the stack, and two loads retail has (the rider count before the first open).
void cAI::InitPlayers()
{
    NumberOfPlayersAllocated = NumberOfComputersAllocated = NumberOfExtraPlayers = NumberOfRidersAllocated = 0;
    for (int i = 0; i < 4; i++) {
        Inputs[i] = new ("Controller", 0) cInput;
    }
    for (int i = 0; i < raceSettings(gGameData).Race.Count; i++) {
        tRaceRider* rider = &D_0027B810.Riders[i];
        if (rider->Pad < 0) {
            ASSERT(rider->Pad < 4);
            ASSERT(NumberOfComputersAllocated < 6);
            Computers[NumberOfComputersAllocated] = new ("Computer", 0x80000000) cComputer(kBucket_Riders);
            Computers[NumberOfComputersAllocated]->setEntry(NumberOfRidersAllocated, reinterpret_cast<tRosterEntry*>(rider));
            Boarders[NumberOfRidersAllocated++] = Computers[NumberOfComputersAllocated++];
        } else {
            setDefaults(Inputs[NumberOfPlayersAllocated], gPadCache.GetPad(rider->Pad));
            Players[NumberOfPlayersAllocated] = new ("Player", 0x80000000) cPlayer(kBucket_Riders);
            Players[NumberOfPlayersAllocated]->setEntry(NumberOfRidersAllocated, reinterpret_cast<tRosterEntry*>(rider));
            Players[NumberOfPlayersAllocated]->setInput(Inputs[NumberOfPlayersAllocated]);
            Boarders[NumberOfRidersAllocated++] = Players[NumberOfPlayersAllocated++];
        }
    }
    AsyncFile1.open("data/char/texps2.big", 0x10);
    AsyncFile0.open("data/char/mdlps2.big", 0x10);
    reinterpret_cast<tUnknown1E9478*>(&BoarderLoad)->func_001E9528(reinterpret_cast<int>(&AsyncFile0), reinterpret_cast<int>(&AsyncFile1));
}
#endif

INCLUDE_ASM("ai/ai", isPadInUse__3cAIi);
#ifdef SKIP_ASM
int cAI::isPadInUse(int pad)
{
    tRaceSettingsAll& settings = raceSettings(gGameData);
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        tRaceRider* rider = settings.Race.Riders + i;
        if (rider->Pad == pad) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/ai", shutdown__3cAI);
#ifdef SKIP_ASM
void cAI::shutdown()
{
    if (CurrentAIStateHandler) {
        CurrentAIStateHandler->OnLoseState(*this);
    }
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        delete Boarders[i];
        Players[i] = 0;
        Computers[i] = 0;
        UnknownB4[i] = 0;
        Boarders[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        if (Inputs[i]) {
            delete Inputs[i];
        }
        Inputs[i] = 0;
    }
    if (Unknown504) {
        gpBXAudio->BANK_UnLoad(5);
        delete[] Unknown504;
        Unknown504 = 0;
    }
    AsyncFile1.close();
    AsyncFile0.close();
    gAnimBankMan.unloadBanks(0);
}
#endif

INCLUDE_ASM("ai/ai", resetRace__3cAIii);
#ifdef SKIP_ASM
// 96.3%: checked against the assembly; the behaviour is the same; the order of the first stores and of a few loads.
void cAI::resetRace(int load, int restart)
{
    D_002852F8.getGame()->OverlayMan->hideAll();
    tRaceSettingsAll& settings = raceSettings(gGameData);
    LoadingRider = -1;
    IsLoading = 0;
    Tick = 0;
    EventTimer = 0.0f;
    PreviousAIState = AIS_Null;
    PreviousAIStateHandler = 0;
    CurrentAIState = AIS_Null;
    CurrentAIStateHandler = 0;
    AIStateName = 0;
    if (load) {
        for (int i = 0; i < settings.Race.Count; i++) {
            Boarders[i]->dropModel();
        }
        if (restart) {
            LoadingRider = -2;
            IsLoading = 1;
            if (!HasNewEntries && !IsRestart) {
                for (int i = 0; i < settings.Race.Count; i++) {
                    BoarderLoad.initRiderTextures(reinterpret_cast<char*>(Boarders[i]), 1);
                }
            }
        } else {
            int mirrored = 0;
            if (!isLessonMode() && !reinterpret_cast<int*>(&gGameData)[0x195C / 4]) {
                PreRaceHandler.chooseScriptSet(*this);
                mirrored = PreRaceHandler.func_00101818();
            }
            for (int i = 0; i < settings.Race.Count; i++) {
                tPartFlags flags;
                if (mirrored && riderSettings(Boarders[i])->Pad >= 0) {
                    flags.func_001E93D8();
                } else {
                    flags.func_001E9428();
                }
                if (HasNewEntries || IsRestart) {
                    loadRiderNow(&BoarderLoad, Boarders[i], 1, flags);
                } else {
                    loadRiderNow(&BoarderLoad, Boarders[i], 0, flags);
                }
            }
        }
    }
    seedAIRandom(settings.Race.Seed);
    cEventPath* path = gPaths.getMainPath();
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        Boarders[i]->clearHighlights();
        Boarders[i]->setPaths(path, gPaths.getStartPath(i));
        Boarders[i]->initAlways();
        cBxCamera* camera = Boarders[i]->getViewCamera();
        if (camera) {
            setCameraRider(camera, Boarders[i]);
        }
    }
    for (int j = 5; j >= 0; j--) {
        IsEyesViewHeld[j] = 0;
    }
    if (isLessonMode()) {
        if (load && !restart) {
            gAnimBankMan.loadLessonBanks();
        }
        setAIState(AIS_LoadLesson);
    } else {
        if (load && !restart) {
            loadStartGateBanks(&gAnimBankMan, 1);
        }
        setAIState(AIS_PreRace);
        if (load && !restart && PreRaceHandler.func_00101818()) {
            gpBXAudio->ASYNCSYS_QueueLoad("|data\\audio\\startcharsp.bnk", 5, Unknown504, 0x41000);
            if (soundBankState() == 2) {
                do {
                    SYNCTASK_run(0);
                    gpBXAudio->Update(1.0f / 60.0f);
                } while (soundBankState() == 2);
            }
        }
    }
    resetAllEffects();
}
#endif

INCLUDE_ASM("ai/ai", restart__3cAI);
#ifdef SKIP_ASM
void cAI::restart()
{
    gBucketMan.purgeBucket(kBucket_Objects);
    gBucketMan.purgeBucket(kBucket_Dead);
    gBucketMan.purgeBucket(kBucket_Emitters);
    raceSettings(gGameData).Race.Seed = BXrand();
    IsRestart = 1;
    HasNewEntries = 0;
    resetRace(0, 0);
}
#endif

INCLUDE_ASM("ai/ai", restartRiders__3cAI);
#ifdef SKIP_ASM
void cAI::restartRiders()
{
    gBucketMan.purgeBucket(3);
    gBucketMan.purgeBucket(0xD);
    gBucketMan.purgeBucket(4);
    raceSettings(gGameData).Race.Seed = BXrand();
    HasNewEntries = 1;
    IsRestart = 0;
    cBxObjNode* node;
    while ((node = gBucketMan.first(8)) != 0) {
        gBucketMan.remove(node);
    }
    tRaceSettingsAll& settings = raceSettings(gGameData);
    int numComputer = 0;
    int numHuman = 0;
    for (int i = 0; i < settings.Race.Count; i++) {
        tRaceRider* rider = &settings.Race.Riders[i];
        if (rider->Pad < 0) {
            ASSERT(numComputer < 6);
            Computers[numComputer]->setEntry(i, reinterpret_cast<tRosterEntry*>(rider));
            Boarders[i] = Computers[numComputer++];
        } else {
            ASSERT(rider->Pad < 4);
            Players[numHuman]->setEntry(i, reinterpret_cast<tRosterEntry*>(rider));
            Boarders[i] = Players[numHuman++];
        }
        gBucketMan.add(Boarders[i]->Handler, 8);
    }
    ASSERT(NumberOfRidersAllocated == numHuman + numComputer);
    resetRace(1, 1);
}
#endif

INCLUDE_ASM("ai/ai", startRace__3cAI);
#ifdef SKIP_ASM
void cAI::startRace()
{
    setAIState(AIS_StartRace);
}
#endif

INCLUDE_ASM("ai/ai", finishRace__3cAIi);
#ifdef SKIP_ASM
void cAI::finishRace(int arg)
{
    cReplay* replay = gameReplay();
    if (replay) {
        replay->endReplay();
        if (D_002852F8.getGame()->Replay->Loaded) {
            setAIState(AIS_ReplayEndRace);
            return;
        }
    }
    rankRiders(arg);
    setAIState(AIS_EndRace);
}
#endif

INCLUDE_ASM("ai/ai", endLesson__3cAI);
#ifdef SKIP_ASM
void cAI::endLesson()
{
    setAIState(AIS_EndLesson);
}
#endif

INCLUDE_ASM("ai/ai", rankRiders__3cAIi);
#ifdef SKIP_ASM
// 94.7%: checked against the assembly; the behaviour is the same; registers and the order of a few instructions.
void cAI::rankRiders(int arg)
{
    tRaceSettingsAll& settings = raceSettings(gGameData);
    tRaceResults& results = settings.Results;
    int order[6];
    int keys[6];
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        cBoarder* boarder = Boarders[i];
        int score = 50000;
        tRaceCounts& counts = *reinterpret_cast<tRaceCounts*>(&boarder->getUnknown83D0());
        if (boarder->FinishTime < 0 && riderSettings(boarder)->Pad >= 0) {
            boarder->FinishTime = 0;
        } else {
            score = boarder->estimateFinishTime();
        }
        int index = *reinterpret_cast<int*>(boarder->Entry);
        results.Scores[index] = score;
        results.Counts[index] = counts;
        order[i] = i;
        switch (settings.Race.Mode) {
        case 0:
            keys[i] = counts.Unknown00[0x44 / 4] - counts.Unknown00[0x48 / 4];
            break;
        case 3:
        case 5:
            keys[i] = counts.Unknown00[0x70 / 4];
            break;
        case 6:
            keys[i] = i;
            break;
        default:
            keys[i] = -score;
            break;
        }
    }
    SORT_shell(NumberOfRidersAllocated, keys, order);
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        results.Places[i] = order[*reinterpret_cast<int*>(Boarders[i]->Entry)];
    }
}
#endif

INCLUDE_ASM("ai/ai", startModeScripts__3cAI);
#ifdef SKIP_ASM
void cAI::startModeScripts()
{
    switch (D_0027B810.Mode) {
    case 1:
    case 6:
    case 7:
    default:
        restartScript(&gCourseData, 8);
        break;
    case 0:
    case 2:
    case 4:
    case 8:
        restartScript(&gCourseData, 6);
        break;
    case 3:
    case 5:
        restartScript(&gCourseData, 7);
        break;
    }
}
#endif

INCLUDE_ASM("ai/ai", setAIState__3cAI8tAIState);
#ifdef SKIP_ASM
void cAI::setAIState(tAIState state)
{
    if (state != CurrentAIState) {
        PreviousAIState = CurrentAIState;
        PreviousAIStateHandler = CurrentAIStateHandler;
        forceAIState(state);
        ASSERT(CurrentAIStateHandler);
    }
}
#endif

INCLUDE_ASM("ai/ai", forceAIState__3cAI8tAIState);
#ifdef SKIP_ASM
void cAI::forceAIState(tAIState state)
{
    switch (state) {
    case AIS_PreRace:
        CurrentAIState = AIS_PreRace;
        AIStateName = "PreRace";
        CurrentAIStateHandler = &PreRaceHandler;
        break;
    case AIS_StartRace:
        CurrentAIState = AIS_StartRace;
        AIStateName = "StartRace";
        CurrentAIStateHandler = &StartRaceHandler;
        break;
    case AIS_Countdown:
        CurrentAIState = AIS_Countdown;
        AIStateName = "Countdown";
        CurrentAIStateHandler = &CountdownHandler;
        break;
    case AIS_Race:
        CurrentAIState = AIS_Race;
        AIStateName = "Race";
        CurrentAIStateHandler = &RaceHandler;
        break;
    case AIS_EndRace:
        CurrentAIState = AIS_EndRace;
        AIStateName = "EndRace";
        CurrentAIStateHandler = &EndRaceHandler;
        break;
    case AIS_LoadLesson:
        CurrentAIState = AIS_LoadLesson;
        AIStateName = "LoadLesson";
        CurrentAIStateHandler = &LoadLessonHandler;
        break;
    case AIS_PreLesson:
        CurrentAIState = AIS_PreLesson;
        AIStateName = "PreLesson";
        CurrentAIStateHandler = &PreLessonHandler;
        break;
    case AIS_RestartLesson:
        CurrentAIState = AIS_RestartLesson;
        AIStateName = "RestartLesson";
        CurrentAIStateHandler = &RestartLessonHandler;
        break;
    case AIS_EndLesson:
        CurrentAIState = AIS_EndLesson;
        AIStateName = "EndLesson";
        CurrentAIStateHandler = &EndLessonHandler;
        break;
    case AIS_ReplayEndRace:
        CurrentAIState = AIS_ReplayEndRace;
        AIStateName = "ReplayEndRace";
        CurrentAIStateHandler = &ReplayEndRaceHandler;
        break;
    default:
        CurrentAIStateHandler = 0;
        AIStateName = 0;
        CurrentAIState = AIS_Null;
        break;
    }
}
#endif

INCLUDE_ASM("ai/ai", update__3cAI);
#ifdef SKIP_ASM
void cAI::update()
{
    if (PreviousAIState != CurrentAIState) {
        if (PreviousAIStateHandler != 0) {
            PreviousAIStateHandler->OnLoseState(*this);
        }
        CurrentAIStateHandler->OnGainState(*this);
        PreviousAIStateHandler = 0;
        PreviousAIState = CurrentAIState;
    }
    CurrentAIStateHandler->OnUpdate(*this);
    Tick++;
}
#endif

INCLUDE_ASM("ai/ai", writeToReplayFrame__3cAIP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAI::writeToReplayFrame(cBxReplayFrame* data)
{
    cAIState* state = this;
    state->StateSize = sizeof(cAIState);
    state->StateMarker = 0xDEADBEF1;
    data->write(reinterpret_cast<const char*>(state), sizeof(cAIState));
}
#endif

INCLUDE_ASM("ai/ai", readFromReplayFrame__3cAIP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAI::readFromReplayFrame(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(static_cast<cAIState*>(this)), sizeof(cAIState));
    ASSERT(StateSize == sizeof(cAIState));
    tAIState current = CurrentAIState;
    forceAIState(PreviousAIState);
    PreviousAIStateHandler = CurrentAIStateHandler;
    forceAIState(current);
}
#endif

INCLUDE_ASM("ai/ai", hasCountdown__3cAI);
#ifdef SKIP_ASM
int cAI::hasCountdown()
{
    tRaceSettingsAll& settings = raceSettings(gGameData);
    if (settings.Race.Track == 9) {
        return 0;
    }
    int mode = settings.Race.Mode;
    int result = 0;
    if (mode == 2 || mode == 4 || mode == 3 || mode == 5 || mode == 0 || mode == 6 || mode == 8) {
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("ai/ai", resetAllEffects__3cAI);
#ifdef SKIP_ASM
void cAI::resetAllEffects()
{
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        Boarders[i]->resetEffects();
    }
}
#endif

INCLUDE_ASM("ai/ai", updateModelLoad__3cAIi);
#ifdef SKIP_ASM
// 96.8%: checked against the assembly; the behaviour is the same; s0 and s1 are swapped (retail keeps the manager
// in s0) and the loader pointer is taken one instruction later.
void cAI::updateModelLoad(int arg)
{
    if (!IsLoading) {
        return;
    }
    int started = 0;
    int done = 1;
    if (LoadingRider == -2) {
        LoadingRider = 0;
        tPartFlags flags;
        if (arg && riderSettings(Boarders[0])->Pad >= 0) {
            flags.func_001E93D8();
        } else {
            flags.func_001E9428();
        }
        LoadingSlot = queueRiderLoad(&BoarderLoad, Boarders[LoadingRider], 1, flags);
    }
    if (LoadingSlot >= 0) {
        tUnknown1E8970* loader = &BoarderLoad;
        started = 1;
        if (!loader->isSlotLoaded(LoadingSlot)) {
            done = 0;
        } else if (LoadingRider >= 0) {
            loader->func_001E9AE8(LoadingSlot);
            loader->freeSlot(LoadingSlot);
            if (++LoadingRider < NumberOfRidersAllocated) {
                tPartFlags flags;
                if (arg && riderSettings(Boarders[LoadingRider])->Pad >= 0) {
                    flags.func_001E93D8();
                } else {
                    flags.func_001E9428();
                }
                done = 0;
                LoadingSlot = queueRiderLoad(loader, Boarders[LoadingRider], 1, flags);
            } else {
                LoadingSlot = -1;
                LoadingRider = -1;
            }
        }
    }
    int result = gAnimBankMan.updateStreaming();
    int showing = soundBankState() != 2;
    if (result && done && showing) {
        D_002852F8.getGame()->OverlayMan->hideOverlay(8, -1);
        if (started) {
            if (LoadingSlot >= 0) {
                tUnknown1E8970* loader = &BoarderLoad;
                loader->isSlotLoaded(LoadingSlot);
                loader->func_001E9AE8(LoadingSlot);
                loader->freeSlot(LoadingSlot);
            }
            LoadingSlot = -1;
        }
        IsLoading = 0;
    } else {
        D_002852F8.getGame()->OverlayMan->showOverlay(8, -1);
    }
}
#endif

INCLUDE_ASM("ai/ai", chooseScriptSet__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::chooseScriptSet(cAI& ai)
{
    cGameData* table = &gGameData;
    switch (reinterpret_cast<tGameSettingsView*>(table)->Race.Race.Mode) {
    case 4:
    {
        int result = func_00154078(table);
        if (result == 1) {
            Unknown08 = 6;
        } else if (result == 2) {
            Unknown08 = 7;
        } else {
            Unknown08 = 8;
        }
        break;
    }
    case 2:
        if (ai.NumberOfPlayersAllocated == 1) {
            Unknown08 = 4;
        } else {
            Unknown08 = 5;
        }
        break;
    case 3:
        if (ai.NumberOfPlayersAllocated == 1) {
            Unknown08 = 1;
        } else {
            Unknown08 = 2;
        }
        break;
    case 5:
        Unknown08 = 3;
        break;
    default:
        Unknown08 = 0;
        break;
    }
}
#endif

INCLUDE_ASM("ai/ai", func_00101818__15cPreRaceHandler);
#ifdef SKIP_ASM
int cPreRaceHandler::func_00101818()
{
    int result = 0;
    if (Unknown08 == 6 || Unknown08 == 3 || Unknown08 == 4 || Unknown08 == 1) {
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("ai/ai", OnGainState__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::OnGainState(cAI& ai)
{
    D_002852F8.getGame()->OverlayMan->hideAll();
    chooseScriptSet(ai);
    D_002852F8.getGame()->useOneView();
    if (ai.IsRestart) {
        func_001020D0(ai);
    } else if (ai.HasNewEntries) {
        func_00101D88(ai);
    } else {
        func_00101D28(ai);
    }
    if (!ai.hasCountdown()) {
        restartScript(&gCourseData, 3);
    }
    ai.startModeScripts();
}
#endif

INCLUDE_ASM("ai/ai", OnUpdate__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
// 90.9%: checked against the assembly; the behaviour is the same; the pad index and the pressed flag trade
// registers, retail sets the flag with a conditional move and lays out state 0's two exits differently.
// behaviour_diff: the "extra" call and load are retail's two tail jumps to func_00101E30, laid out differently.
void cPreRaceHandler::OnUpdate(cAI& ai)
{
    int mirrored = 0;
    if (static_cast<unsigned int>(State) < 2) {
        mirrored = func_00101818() != 0;
    }
    ai.updateModelLoad(mirrored);
    int done = isScriptPlaying(gameCamera()) ^ 1;
    int i = 0;
    int pressed = 0;
    for (; i < gPadCache.NumPads; i++) {
        if (ai.isPadInUse(i) && gPadCache.getKey(i)) {
            cPadDevice* pad = gPadCache.GetPad(i);
            int buttons = pad->Buttons & ~pad->LastButtons;
            pad->Key = 0;
            if (D_002852F8.Language == static_cast<tLanguage>(1)) {
                pressed = 1;
                if (!(buttons & 0xC0)) {
                    pressed = 0;
                }
            } else {
                pressed = 1;
                if (!(buttons & 0x880)) {
                    pressed = 0;
                }
            }
            break;
        }
    }
    switch (State) {
    case 0:
        if (ai.IsLoading) {
            if (done) {
                func_00101D88(ai);
            }
        } else {
            if (pressed) {
                holdPicture();
                gpBXAudio->STREAM_Purge(2);
                gpBXAudio->func_00209730(0);
            } else if (!done) {
                break;
            }
            func_00101E30(ai);
        }
        break;
    case 1:
        if (!ai.IsLoading) {
            func_00101E30(ai);
        }
        break;
    case 2:
        if (pressed || done) {
            ASSERT(!ai.IsLoading);
            func_00101EA8(ai);
        }
        break;
    case 3:
        if (!ai.IsLoading) {
            if (!Unknown08 || pressed) {
                D_002852F8.getGame()->OverlayMan->hideOverlay(3, -1);
                func_00101FD8(ai);
            }
        }
        break;
    case 4:
        ASSERT(!ai.IsLoading);
        gpBXAudio->SetAudioUpdateState(5);
        if (pressed) {
            gpBXAudio->STREAM_Purge(2);
            gpBXAudio->func_00209730(0);
            func_00102098(ai);
        } else if (done) {
            if (gpBXAudio->STREAM_Requests(2) < 2) {
                func_00102098(ai);
            }
        }
        break;
    case 5:
        ai.startRace();
        break;
    }
}
#endif

INCLUDE_ASM("ai/ai", OnLoseState__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::OnLoseState(cAI& ai)
{
    ASSERT(ai.IsLoading);
    D_002852F8.getGame()->restoreViews();
}
#endif

INCLUDE_ASM("ai/ai", func_00101D28__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::func_00101D28(cAI& ai)
{
    ai.IsLoading = 1;
    streamStartGateBanks(&gAnimBankMan);
    State = 0;
    {
        cBxCamera* camera = gameCamera();
        camera->startScript((D_00277AC8 + Unknown08)->Names[0]);
    }
}
#endif

INCLUDE_ASM("ai/ai", func_00101D88__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
// 96.6%: differing rows checked against the assembly; retail computes &Names[1] (addiu 4) and keeps the set number
// in v0, not v1.
void cPreRaceHandler::func_00101D88(cAI& ai)
{
    if (ai.HasNewEntries) {
        ai.IsLoading = 1;
        streamStartGateBanks(&gAnimBankMan);
        if (func_00101818()) {
            gpBXAudio->ASYNCSYS_QueueLoad("|data\\audio\\startcharsp.bnk", 5, ai.Unknown504, 0x41000);
        }
    }
    State = 1;
    {
        cBxCamera* camera = gameCamera();
        camera->startScript(D_00277AC8[Unknown08].Names[1]);
    }
}
#endif

INCLUDE_ASM("ai/ai", func_00101E30__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::func_00101E30(cAI& ai)
{
    State = 2;
    {
        cBxCamera* camera = gameCamera();
        camera->startScript((D_00277AC8 + Unknown08)->Names[2]);
    }
    debug_printf("Free Memory: %d, Largest Chunk: %d\n", MEM_totalunused(), MEM_largestunused());
}
#endif

INCLUDE_ASM("ai/ai", func_00101EA8__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
// 94.7%: checked against the assembly; the behaviour is the same; one extra nop before the call in the riders' loop
// and after it.
void cPreRaceHandler::func_00101EA8(cAI& ai)
{
    if (Unknown08) {
        D_002852F8.getGame()->OverlayMan->showOverlay(3, -1);
    }
    State = 3;
    {
        cBxCamera* camera = gameCamera();
        camera->startScript((D_00277AC8 + Unknown08)->Names[3]);
    }
    if (func_00101818()) {
        gpBXAudio->BANK_UnLoad(5);
        ai.IsLoading = 1;
        gAnimBankMan.streamRaceBanks();
        if (func_00101818()) {
            for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
                cBoarder* rider = ai.Boarders[i];
                if (riderSettings(rider)->Pad >= 0) {
                    rider->dropModel();
                    ASSERT(ai.LoadingSlot);
                    tPartFlags flags;
                    flags.func_001E93F0();
                    ai.LoadingSlot = queueRiderLoad(&ai.BoarderLoad, ai.Boarders[i], 1, flags);
                    break;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", func_00101FD8__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::func_00101FD8(cAI& ai)
{
    int skip = ai.hasCountdown();
    for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
        ai.Boarders[i]->putAtGate(skip);
    }
    State = 4;
    {
        cBxCamera* camera = gameCamera();
        camera->startScript((D_00277AC8 + Unknown08)->Names[4]);
    }
}
#endif

INCLUDE_ASM("ai/ai", func_00102098__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::func_00102098(cAI& ai)
{
    State = 5;
    {
        cBxCamera* camera = gameCamera();
        camera->startScript((D_00277AC8 + Unknown08)->Names[5]);
    }
}
#endif

INCLUDE_ASM("ai/ai", func_001020D0__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::func_001020D0(cAI& ai)
{
    int skip = ai.hasCountdown();
    for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
        ai.Boarders[i]->putAtGate(skip);
    }
    State = 5;
    {
        cBxCamera* camera = gameCamera();
        camera->startScript((D_00277AC8 + Unknown08)->Names[5]);
    }
}
#endif

INCLUDE_ASM("ai/ai", OnGainState__17cStartRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cStartRaceHandler::OnGainState(cAI& ai)
{
    debug_printf("Free Memory: %d, Largest Chunk: %d\n", MEM_totalunused(), MEM_largestunused());
    cReplay* replay = gameReplay();
    if (replay) {
        replay->startRace();
    }
}
#endif

INCLUDE_ASM("ai/ai", OnUpdate__17cStartRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cStartRaceHandler::OnUpdate(cAI& ai)
{
    ai.setAIState(AIS_Countdown);
}
#endif

INCLUDE_ASM("ai/ai", OnLoseState__17cStartRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cStartRaceHandler::OnLoseState(cAI& ai)
{
    if (!ai.hasCountdown()) {
        restartScript(&gCourseData, 3);
        ai.startModeScripts();
    }
}
#endif

INCLUDE_ASM("ai/ai", OnGainState__17cCountdownHandlerR3cAI);
#ifdef SKIP_ASM
void cCountdownHandler::OnGainState(cAI& ai)
{
    int skip = ai.hasCountdown();
    if (skip) {
        restartScript(&gCourseData, 0);
        ai.startModeScripts();
        if (!ai.isLessonMode()) {
            ai.EventTimer = -300.0f;
            D_002852F8.getGame()->OverlayMan->showOverlay(4, -1);
        }
    }
    for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
        ai.Boarders[i]->waitAtGate(skip);
    }
}
#endif

INCLUDE_ASM("ai/ai", OnUpdate__17cCountdownHandlerR3cAI);
#ifdef SKIP_ASM
void cCountdownHandler::OnUpdate(cAI& ai)
{
    ai.EventTimer = ai.EventTimer + 2.0f;
    if (ai.EventTimer >= 0.0f) {
        ai.setAIState(AIS_Race);
        if (ai.hasCountdown()) {
            restartScript(&gCourseData, 1);
            ai.startModeScripts();
        }
        cReplay* replay = gameReplay();
        if (!replay || !replay->isPlayback()) {
            gpBXAudio->StartEvent();
        }
    } else {
        cReplay* replay = gameReplay();
        if (!replay || !replay->isPlayback()) {
            if (EA::Math::floatToInt(ai.EventTimer) % 60 == 0) {
                gpBXAudio->CountdownBeep();
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", OnLoseState__17cCountdownHandlerR3cAI);
#ifdef SKIP_ASM
void cCountdownHandler::OnLoseState(cAI& ai)
{
}
#endif

INCLUDE_ASM("ai/ai", OnGainState__12cRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cRaceHandler::OnGainState(cAI& ai)
{
    int i;
    for (i = 5; i >= 0; i--) {
        ai.IsEyesViewHeld[i] = 0;
    }
    tRaceSettingsAll& settings = raceSettings(gGameData);
    if (settings.Race.Mode == 3 || settings.Race.Mode == 5) {
        ai.EventTimer = (gVenueRecords + settings.Race.Track)->Unknown0C / 100.0f;
    } else {
        ai.EventTimer = 0.0f;
    }
    for (i = 0; i < ai.NumberOfRidersAllocated; i++) {
        ai.Boarders[i]->launchFromGate();
    }
}
#endif

INCLUDE_ASM("ai/ai", OnUpdate__12cRaceHandlerR3cAI);
#ifdef SKIP_ASM
// 93.6%: differing rows checked against the assembly; one more saved register than retail.
void cRaceHandler::OnUpdate(cAI& ai)
{
    int i;
    for (i = 0; i < ai.NumberOfRidersAllocated; i++) {
        ai.Boarders[i]->updateBoost();
    }
    UpdateGroupAI(this, ai);
    UpdateRankingPlacement(ai);
    if (raceSettings(gGameData).Race.Mode == 3 || raceSettings(gGameData).Race.Mode == 5) {
        ai.EventTimer -= 1.0f / 60.0f;
        bool expired = ai.EventTimer <= 0.0f;
        int racing = 0;
        if (expired) {
            ai.EventTimer = 0.0f;
            for (i = 0; i < ai.NumberOfRidersAllocated; i++) {
                if (!(ai.Boarders[i]->FinishTime >= 0)) {
                    racing = 1;
                }
                ai.Boarders[i]->doFinishEvent();
            }
        }
        if (racing) {
            gpBXAudio->func_001F20D8();
        }
    } else {
        ai.EventTimer += 1.0f / 60.0f;
    }
    if (!D_002852F8.getGame()->LessonMan) {
        int finished = 1;
        if (ai.NumberOfPlayersAllocated > 0) {
            for (i = 0; i < ai.NumberOfPlayersAllocated && finished; i++) {
                finished = ai.Players[i]->hasFinishedWaiting();
            }
        } else {
            for (i = 0; i < ai.NumberOfRidersAllocated && finished; i++) {
                finished = ai.Boarders[i]->hasFinishedWaiting();
            }
        }
        if (finished) {
            ai.finishRace(-1);
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", updateEyesView__3cAI);
#ifdef SKIP_ASM
void cAI::updateEyesView()
{
    cGame* game = D_002852F8.getGame();
    if (game->AI->CurrentAIState != AIS_Race || (game->Replay && game->Replay->isPlayback())) {
        return;
    }
    for (int i = 0; i < NumberOfPlayersAllocated; i++) {
        cPlayer* player = Players[i];
        if (func_00181688(player->Input, 0x20)) {
            gpBXAudio->PlayReplayCameraChange();
            player->getViewCamera()->changeMode();
        } else if (IsEyesViewHeld[i] && func_00181638(player->Input, 0x21)) {
            player->getViewCamera()->setEyesView(1);
        } else {
            IsEyesViewHeld[i] = func_00181688(player->Input, 0x21);
            player->getViewCamera()->setEyesView(0);
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", endRaceGoOn__3cAI);
#ifdef SKIP_ASM
void cAI::endRaceGoOn()
{
    EndRaceHandler.goOn(*this);
}
#endif

INCLUDE_ASM("ai/ai", endRestartSameRace__3cAI);
#ifdef SKIP_ASM
void cAI::endRestartSameRace()
{
    EndRaceHandler.restartSameRace(*this);
}
#endif

INCLUDE_ASM("ai/ai", endRestart__3cAI);
#ifdef SKIP_ASM
void cAI::endRestart()
{
    EndRaceHandler.restart(*this);
}
#endif

INCLUDE_ASM("ai/ai", endWatchReplay__3cAI);
#ifdef SKIP_ASM
void cAI::endWatchReplay()
{
    EndRaceHandler.watchReplay(*this);
}
#endif

INCLUDE_ASM("ai/ai", loadForRestart__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
// 92.2%: checked against the assembly; the behaviour is the same; retail keeps a constant 1 in s3; the two
// assertions' loads are guessed from their offsets.
void cEndRaceHandler::loadForRestart(cAI& ai)
{
    gpBXAudio->BANK_UnLoad(5);
    {
        cBxCamera* camera = gameCamera();
        camera->startScript("EndRaceLoad");
    }
    for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
        ai.Boarders[i]->func_00107C60();
        if (riderSettings(ai.Boarders[i])->Pad >= 0) {
            ASSERT(ai.LoadingSlot);
            ASSERT(ai.NumberOfPlayersAllocated);
            ai.Boarders[i]->dropModel();
            tPartFlags flags;
            flags.func_001E9428();
            ai.LoadingSlot = queueRiderLoad(&ai.BoarderLoad, ai.Boarders[i], 1, flags);
        }
    }
    ai.IsLoading = 1;
    gAnimBankMan.streamRaceBanks();
}
#endif

INCLUDE_ASM("ai/ai", restartSameRace__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::restartSameRace(cAI& ai)
{
    if (static_cast<unsigned int>(Step - 2) < 2) {
        loadForRestart(ai);
    } else {
        D_002852F8.getGame()->Replay->stopAutoReplay();
    }
    Step = kEndRaceStep5;
}
#endif

INCLUDE_ASM("ai/ai", restart__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::restart(cAI& ai)
{
    D_002852F8.getGame()->Replay->stopAutoReplay();
    gGameData.clearAllNew();
    gGameData.setupRoster();
    D_002852F8.getGame()->restartRiders();
}
#endif

INCLUDE_ASM("ai/ai", watchReplay__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::watchReplay(cAI& ai)
{
    if (static_cast<unsigned int>(Step - 2) < 2) {
        loadForRestart(ai);
    } else {
        D_002852F8.getGame()->Replay->stopAutoReplay();
    }
    Step = kEndRaceStep4;
}
#endif

INCLUDE_ASM("ai/ai", goOn__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::goOn(cAI& ai)
{
    Step = kEndRaceStep6;
    D_002852F8.getGame()->Replay->stopAutoReplay();
    stopScript(gameCamera());
    gGameData.chooseNextScreen();
    if (raceSettings(gGameData).Unknown3F8 == 4) {
        D_002852F8.getGame()->restartRiders();
    } else {
        D_002852F8.getGame()->IsLeaving = 1;
    }
}
#endif

INCLUDE_ASM("ai/ai", OnGainState__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
// 89.70%: checked against the assembly; the behaviour is the same; registers differ.
void cEndRaceHandler::OnGainState(cAI& ai)
{
    clearTargets(ai);
    D_002852F8.getGame()->showLeaderFirst();
    D_002852F8.getGame()->useOneView();
    gpBXAudio->func_00207088(9);
    gGameData.endRace();
    FirstScene = 0;
    tRaceSettingsAll& settings = raceSettings(gGameData);
    if (ai.NumberOfPlayersAllocated == 1) {
        int mode = settings.Race.Mode;
        if (static_cast<unsigned int>(mode - 2) < 4) {
            int result = 3;
            if (mode == 3 || mode == 5) {
                result = getShowoffMedal(reinterpret_cast<int*>(&settings)[0x49C / 4], settings.Race.Track);
            } else {
                for (int i = 0; i < settings.Race.Count; i++) {
                    if (settings.Race.Riders[settings.Results.Places[i]].Pad >= 0) {
                        result = getRaceMedal(i);
                        break;
                    }
                }
            }
            if (result == 3) {
                FirstScene = 2;
            } else {
                if (gGameData.isLastCourse()) {
                    FirstScene = 3;
                } else {
                    FirstScene = 1;
                }
            }
            if (static_cast<unsigned int>(mode - 2) < 2 && result != 0) {
                FirstScene = 0;
            }
            if (mode == 4 && func_00154078(&gGameData) != 3 && result != 3) {
                FirstScene = 0;
            }
        }
    }
    D_002852F8.getGame()->OverlayMan->hideOverlay(0, -1);
    D_002852F8.getGame()->OverlayMan->hideOverlay(7, -1);
    if (gNewRecords[0] >= 0) {
        D_002852F8.getGame()->OverlayMan->showOverlay(2, -1);
    } else {
        int found = 0;
        for (int i = 0; i < gNumNews; i++) {
            if (static_cast<unsigned int>(gNews[i].Unknown04 - 6) >= 3) {
                found++;
            }
        }
        if (found) {
            D_002852F8.getGame()->OverlayMan->showOverlay(0xD, -1);
        } else {
            D_002852F8.getGame()->OverlayMan->showOverlay(1, -1);
        }
    }
    if (FirstScene == 0) {
        Step = kEndRaceStep0;
        return;
    }
    {
        cBxCamera* camera = gameCamera();
        camera->startScript("EndRaceLoad");
    }
    for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
        if (riderSettings(ai.Boarders[i])->Pad >= 0) {
            ASSERT(ai.LoadingSlot);
            ASSERT(ai.NumberOfPlayersAllocated);
            ai.Boarders[i]->stopRider(1);
            ai.Boarders[i]->dropModel();
            tPartFlags flags;
            flags.func_001E9448();
            ai.LoadingSlot = queueRiderLoad(&ai.BoarderLoad, ai.Boarders[i], 1, flags);
        } else {
            ai.Boarders[i]->stopRider(0);
        }
    }
    ai.IsLoading = 1;
    streamFinishBanks(&gAnimBankMan);
    if (FirstScene == 2) {
        gpBXAudio->ASYNCSYS_QueueLoad("|data\\audio\\losecharsp.bnk", 5, ai.Unknown504, 0x41000);
    } else if (FirstScene == 1) {
        gpBXAudio->ASYNCSYS_QueueLoad("|data\\audio\\wincharsp.bnk", 5, ai.Unknown504, 0x41000);
    }
    Step = kEndRaceStep1;
}
#endif

INCLUDE_ASM("ai/ai", OnUpdate__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
// 98.4%: differing rows checked against the assembly; the step is held in v1 where retail keeps it in s0, and
// loaded before the time.
void cEndRaceHandler::OnUpdate(cAI& ai)
{
    tEndRaceStep step = Step;
    ai.EventTimer += 1.0f / 60.0f;
    if (step == kEndRaceStep1) {
        ai.updateModelLoad(0);
        if (!ai.IsLoading) {
            if (FirstScene == 2) {
                {
                    cBxCamera* camera = gameCamera();
                    camera->startScript("EndRaceNeg");
                }
            } else if (FirstScene == 3) {
                {
                    cBxCamera* camera = gameCamera();
                    camera->startScript("EndRaceBF");
                }
            } else {
                {
                    cBxCamera* camera = gameCamera();
                    camera->startScript("EndRacePos");
                }
            }
            Step = kEndRaceStep2;
            debug_printf("Free Memory: %d, Largest Chunk: %d\n", MEM_totalunused(), MEM_largestunused());
        }
    } else if (step == kEndRaceStep2) {
        ASSERT(!ai.IsLoading);
        if (!isScriptPlaying(gameCamera())) {
            Step = kEndRaceStep3;
            {
                cBxCamera* camera = gameCamera();
                camera->startScript("PostHiRes");
            }
        }
    } else if (step == kEndRaceStep4) {
        ai.updateModelLoad(0);
        if (!ai.IsLoading) {
            cOverlayMan* overlays = D_002852F8.getGame()->OverlayMan;
            overlays->hideOverlay(1, -1);
            overlays->showOverlay(9, -1);
            reinterpret_cast<int*>(overlays->getReplayOverlay())[0x188 / 4] = 1;
            overlays->getReplayOverlay()->setState(1);
            stopScript(gameCamera());
            Step = kEndRaceStep0;
        }
    } else if (step == kEndRaceStep5) {
        ai.updateModelLoad(0);
        if (!ai.IsLoading) {
            D_002852F8.getGame()->restart();
        }
    } else if (step == kEndRaceStep0) {
        if (!D_002852F8.getGame()->Replay->AutoReplay) {
            for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
                if (riderSettings(ai.Boarders[i])->Pad >= 0 && ai.Boarders[i]->hasReacted()) {
                    D_002852F8.getGame()->useOneView();
                    D_002852F8.getGame()->Replay->startAutoReplay();
                    break;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", OnLoseState__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::OnLoseState(cAI& ai)
{
    gpBXAudio->BANK_UnLoad(5);
}
#endif

INCLUDE_ASM("ai/ai", update__6cPreAI);
#ifdef SKIP_ASM
void cPreAI::update()
{
    for (int i = 0; i < D_002852F8.getGame()->AI->getNumRiders(); i++) {
        D_002852F8.getGame()->getRider(i)->expireAnimation();
    }
}
#endif

INCLUDE_ASM("ai/ai", update__7cPostAI);
#ifdef SKIP_ASM
void cPostAI::update()
{
    for (int i = 0; i < D_002852F8.getGame()->AI->getNumRiders(); i++) {
        cBoarder* boarder = D_002852F8.getGame()->getRider(i);
        boarder->updateAnimation();
        if (isRiderLoaded(boarder)) {
            boarder->updateSkeleton();
        }
        boarder->updateCollideInfo();
        boarder->PrevGridCell = boarder->GridCell;
    }
    D_002852F8.getGame()->AI->updateEyesView();
}
#endif

INCLUDE_ASM("ai/ai", poseRiders__7cPostAI);
#ifdef SKIP_ASM
// 93.8%: checked against the assembly; the behaviour is the same; retail tests the loaded flag twice in a row
// (bnez, beqz).
void cPostAI::poseRiders()
{
    for (int i = 0; i < D_002852F8.getGame()->AI->getNumRiders(); i++) {
        cBoarder* boarder = D_002852F8.getGame()->getRider(i);
        if (isRiderLoaded(boarder)) {
            updateBoarderPose(boarder->Unknown6CF4);
            if (boarder->Unknown6CF8) {
                updateBoarderPose(boarder->Unknown6CF8);
            }
            boarder->updateSkeleton();
        }
        boarder->updateCollideInfo();
        boarder->PrevGridCell = boarder->GridCell;
    }
    D_002852F8.getGame()->OverlapMan->sortEdges();
    D_002852F8.getGame()->OverlapMan->sortPairs();
}
#endif

INCLUDE_ASM("ai/ai", isLessonMode__3cAI);
#ifdef SKIP_ASM
int cAI::isLessonMode()
{
    return D_0027B810.Mode == 6;
}
#endif

INCLUDE_ASM("ai/ai", _GLOBAL_$I$_$_6cPreAI);

INCLUDE_ASM("ai/ai", _$_7cPostAI);

INCLUDE_ASM("ai/ai", __7cPostAIi);

INCLUDE_ASM("ai/ai", _$_6cPreAI);

INCLUDE_ASM("ai/ai", __6cPreAIi);

INCLUDE_ASM("ai/ai", nextNoSortIndex__3cAI);
#ifdef SKIP_ASM
int cAI::nextNoSortIndex()
{
    return NoSortIndex++;
}
#endif

INCLUDE_ASM("ai/ai", nextSortIndex__3cAI);
#ifdef SKIP_ASM
int cAI::nextSortIndex()
{
    return SortIndex++;
}
#endif

INCLUDE_ASM("ai/ai", getNumAllPlayers__3cAI);
#ifdef SKIP_ASM
int cAI::getNumAllPlayers()
{
    return NumberOfPlayersAllocated + NumberOfExtraPlayers;
}
#endif

INCLUDE_ASM("ai/ai", getNumRidersWithoutExtra__3cAI);
#ifdef SKIP_ASM
int cAI::getNumRidersWithoutExtra()
{
    return NumberOfRidersAllocated - NumberOfExtraPlayers;
}
#endif

INCLUDE_ASM("ai/ai", getNumPadPlayers__3cAI);
#ifdef SKIP_ASM
int cAI::getNumPadPlayers()
{
    return NumberOfRidersAllocated - (NumberOfComputersAllocated + NumberOfExtraPlayers);
}
#endif

INCLUDE_ASM("ai/ai", getEventTimer__3cAI);
#ifdef SKIP_ASM
float cAI::getEventTimer()
{
    return EventTimer;
}
#endif

INCLUDE_ASM("ai/ai", getAITick__3cAI);
#ifdef SKIP_ASM
int cAI::getAITick()
{
    return Tick;
}
#endif

INCLUDE_ASM("ai/ai", getAIStateName__3cAI);
#ifdef SKIP_ASM
const char* cAI::getAIStateName()
{
    return AIStateName;
}
#endif

INCLUDE_ASM("ai/ai", getAIState__3cAI);
#ifdef SKIP_ASM
tAIState cAI::getAIState()
{
    return CurrentAIState;
}
#endif

INCLUDE_ASM("ai/ai", __3cAIi);
#ifdef SKIP_ASM
cAI::cAI(int bucket) : cBxObjNode(bucket)
{
    BoarderLoad.init();
}
#endif

INCLUDE_ASM("ai/ai", _$_3cAI);
#ifdef SKIP_ASM
cAI::~cAI()
{
    func_001E9510(&BoarderLoad, 2);
}
#endif

INCLUDE_ASM("ai/ai", OnLoseState__15cAIStateHandlerR3cAI);
#ifdef SKIP_ASM
void cAIStateHandler::OnLoseState(cAI& ai)
{
}
#endif

INCLUDE_ASM("ai/ai", restoreViews__5cGame);
#ifdef SKIP_ASM
void cGame::restoreViews()
{
    NumViews = UsualNumViews;
    divideScreen(this);
}
#endif

INCLUDE_ASM("ai/ai", useOneView__5cGame);
#ifdef SKIP_ASM
void cGame::useOneView()
{
    NumViews = 1;
    divideScreen(this);
}
#endif

INCLUDE_ASM("ai/ai", __builtin_vec_delete);
#ifdef SKIP_ASM
void operator delete[](void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("ai/ai", __builtin_delete);
#ifdef SKIP_ASM
void operator delete(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
tAIRaceCameras D_00277AC8[9] = {
    { { "RaceLoaded2", "PreLoad", "RacePreRace3", "LoadBlocks", "PreBlocks2", "RaceInBlocks2" } },
    { { "RaceLoaded", "PreLoad", "RacePreRace4", "LoadBlocks", "PreBlocks", "RaceInBlocks1" } },
    { { "RaceLoaded", "PreLoad", "RacePreRace2", "LoadBlocks", "PreBlocks", "RaceInBlocks1" } },
    { { "RaceLoaded", "PreLoad", "RacePreRace4", "LoadBlocks", "PreBlocks", "RaceInBlocks1" } },
    { { "RaceLoaded", "PreLoad", "RacePreRace4", "LoadBlocks", "PreBlocks", "RaceInBlocks1" } },
    { { "RaceLoaded", "PreLoad", "RacePreRace1", "LoadBlocks", "PreBlocks", "RaceInBlocks1" } },
    { { "RaceLoaded", "PreLoad", "RacePreRace4", "LoadBlocks", "PreBlocks", "RaceInBlocks1" } },
    { { "RaceLoaded", "PreLoad", "RacePreRace1", "LoadBlocks", "PreBlocks", "RaceInBlocks1" } },
    { { "RaceLoaded", "PreLoad", "RacePreRace1", "LoadBlocks", "PreBlocks", "RaceInBlocks1" } },
};
#endif
