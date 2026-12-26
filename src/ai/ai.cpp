#include "common.h"
#include "ai/boarderanim.h"
#ifdef SKIP_ASM
#include "world/coursedata.h"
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
#include "main/gametable.h"
#include "main/news.h"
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

extern tRaceRoster gRoster; // gGameData.Roster by a symbol of its own
extern cGameData gGameData;
extern cPadCache gPadCache;
extern cPathSys gPaths;
class cCourseData;
extern cCourseData gCourseData;
void restartScript(cCourseData* table, int script);
void seedAIRandom(unsigned int seed);

// The anim banks and the two pools (the object gAnimBankMan, animation/animbank).
class cAnimBankMan {
public:
    char Unknown0000[0x100]; // placeholder: the object is not small data
    int unloadBanks(int arg);
    int updateStreaming();
    void streamRaceBanks();
    void loadLessonBanks();
};
extern cAnimBankMan gAnimBankMan;
void loadStartGateBanks(void* self, int arg);
void streamStartGateBanks(void* self);
extern "C" void streamFinishBanks(void* self);
extern "C" int SYNCTASK_run(int arg);

// The rows of gRaceCameraScripts: cPreRaceHandler::chooseScriptSet picks one by the mode, the round and the players
// (descriptive names).
enum {
    kScriptSet_Default = 0,
    kScriptSet_Showoff1P = 1,
    kScriptSet_Showoff2P = 2,
    kScriptSet_CircuitShowoff = 3,
    kScriptSet_Race1P = 4,
    kScriptSet_Race2P = 5,
    kScriptSet_CircuitRound1 = 6,
    kScriptSet_CircuitRound2 = 7,
    kScriptSet_CircuitRound3 = 8,
};

// The names of the camera animations of each set the pre-race handler picks from.
struct tAIRaceCameras {
    const char* Names[6];
};
extern tAIRaceCameras gRaceCameraScripts[]; // descriptive name

extern int gNewRecords[]; // the first word of gNewRecords[0], the rider index (main/gamedata)

// The flags of a rider's parts, passed to the loader by value (_Unknown/tu_001E9xxx).
void debug_printf(const char* format, ...);
extern "C" void UpdateGroupAI(cRaceHandler* handler, cAI& ai);
extern "C" int getCircuitRound(cGameData* table);
int getShowoffMedal(int arg, int track);
int getRaceMedal(int place);
extern "C" void setDefaults(cInput* input, cPadDevice* pad);
extern "C" int inputCheckExact(cInput* input, int button);
extern "C" int inputCheckExactPressed(cInput* input, int button);
extern "C" int isScriptPlaying(cBxCamera* camera);
extern "C" void stopScript(cBxCamera* camera);
extern "C" void holdPicture();
extern "C" void clearAllNew__9cGameData(cGameData* table);
extern "C" int MEM_totalunused();
int MEM_largestunused();
extern "C" void setCameraRider(cBxCamera* camera, cBoarder* rider);

enum { kCharacterBankSize = 0x41000 }; // of cAI::SoundBuffer (descriptive name)
// Whether the bank with the riders' voices is loaded (descriptive name).
static inline int soundBankState()
{
    return gpBXAudio->BANK_Status(SOUND_BANK_CHARACTER);
}

// Whether the rider's models are loaded (cBoarderModel's flag, at 0x6580 of it in this game).
static inline int isRiderLoaded(cBoarder* rider)
{
    return rider->Model.InUse;
}

static inline cReplay* gameReplay()
{
    cGame* game = gApplication.getGame();
    cReplay* replay = game->Replay;
    ASSERT(game != 0);
    return replay;
}

static inline cBxCamera* gameCamera()
{
    return gApplication.getGame()->Views[0].Camera;
}

INCLUDE_ASM("ai/ai", init__3cAI);
#ifdef SKIP_ASM
// Readies the AI manager for a race: no state yet, the buffer for the speech, and the riders.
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
    SoundBuffer = new ("AISoundBuf", 0) char[kCharacterBankSize];
    for (int i = 3; i >= 0; i--) {
        Inputs[i] = 0;
    }
    InitPlayers();
}
#endif

INCLUDE_ASM("ai/ai", InitPlayers__3cAI);
#ifdef SKIP_ASM
// Makes a pad for each player and a rider for each entry of the roster: a cPlayer or a cComputer.
void cAI::InitPlayers()
{
    NumberOfPlayersAllocated = NumberOfComputersAllocated = NumberOfExtraPlayers = NumberOfRidersAllocated = 0;
    for (int i = 0; i < 4; i++) {
        Inputs[i] = new ("Controller", 0) cInput;
    }
    tRaceRoster* race = gGameData.getRoster();
    for (int i = 0; i < race->NumPlayers; i++) {
        tRosterEntry* rider = &race->Players[i];
        ASSERT(rider->Rider < 4);
        if (rider->Rider < 0) {
            ASSERT(NumberOfComputersAllocated < 6);
            Computers[NumberOfComputersAllocated] = new ("Computer", 0x80000000) cComputer(kBucket_Riders);
            Computers[NumberOfComputersAllocated]->setEntry(NumberOfRidersAllocated,
                                                            rider);
            Boarders[NumberOfRidersAllocated++] = Computers[NumberOfComputersAllocated++];
        } else {
            setDefaults(Inputs[NumberOfPlayersAllocated], gPadCache.GetPad(rider->Rider));
            Players[NumberOfPlayersAllocated] = new ("Player", 0x80000000) cPlayer(kBucket_Riders);
            Players[NumberOfPlayersAllocated]->setEntry(NumberOfRidersAllocated,
                                                        rider);
            Players[NumberOfPlayersAllocated]->setInput(Inputs[NumberOfPlayersAllocated]);
            Boarders[NumberOfRidersAllocated++] = Players[NumberOfPlayersAllocated++];
        }
    }
    ASSERT(NumberOfRidersAllocated);
    AsyncFile1.open("data/char/texps2.big", 0x10);
    AsyncFile0.open("data/char/mdlps2.big", 0x10);
    BoarderLoad.setArchives(&AsyncFile0, &AsyncFile1);
}
#endif

INCLUDE_ASM("ai/ai", isPadInUse__3cAIi);
#ifdef SKIP_ASM
// Whether one of the race's players has this pad.
int cAI::isPadInUse(int pad)
{
    tRaceRoster& settings = *gGameData.getRoster();
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        tRosterEntry* rider = settings.Players + i;
        if (rider->Rider == pad) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/ai", shutdown__3cAI);
#ifdef SKIP_ASM
// Frees the riders, the pads and the sound buffer.
void cAI::shutdown()
{
    if (CurrentAIStateHandler) {
        CurrentAIStateHandler->OnLoseState(*this);
    }
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        delete Boarders[i];
        Players[i] = 0;
        Computers[i] = 0;
        Unknown0B8[i] = 0;
        Boarders[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        if (Inputs[i]) {
            delete Inputs[i];
        }
        Inputs[i] = 0;
    }
    if (SoundBuffer) {
        gpBXAudio->BANK_UnLoad(SOUND_BANK_CHARACTER);
        delete[] SoundBuffer;
        SoundBuffer = 0;
    }
    AsyncFile1.close();
    AsyncFile0.close();
    gAnimBankMan.unloadBanks(0);
}
#endif

INCLUDE_ASM("ai/ai", resetRace__3cAIii);
#ifdef SKIP_ASM
// Puts the race back to its beginning: the clock, the states and every rider.
void cAI::resetRace(int load, int restart)
{
    gApplication.getGame()->OverlayMan->hideAll();
    tRaceRoster& settings = *gGameData.getRoster();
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
        for (int i = 0; i < settings.NumPlayers; i++) {
            Boarders[i]->dropModel();
        }
        if (restart) {
            LoadingRider = -2;
            IsLoading = 1;
            if (!HasNewEntries && !IsRestart) {
                for (int i = 0; i < settings.NumPlayers; i++) {
                    BoarderLoad.createTextures(Boarders[i], 1);
                }
            }
        } else {
            int mirrored = 0;
            if (!isLessonMode() && !gGameData.ReplayBuffer) {
                PreRaceHandler.chooseScriptSet(*this);
                mirrored = PreRaceHandler.usesStartSpeech();
            }
            for (int i = 0; i < settings.NumPlayers; i++) {
                tBoarderLoadFlags flags;
                if (mirrored && Boarders[i]->Entry->Rider >= 0) {
                    flags.setForStartSpeech();
                } else {
                    flags.setForRace();
                }
                if (HasNewEntries || IsRestart) {
                    loadRiderNow(&BoarderLoad, Boarders[i], 1, flags);
                } else {
                    loadRiderNow(&BoarderLoad, Boarders[i], 0, flags);
                }
            }
        }
    }
    do { // the loop is only here for the match
        seedAIRandom(settings.RandomSeed);
    } while (0);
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
        IsReverseViewHeld[j] = 0;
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
        if (load && !restart && PreRaceHandler.usesStartSpeech()) {
            gpBXAudio->ASYNCSYS_QueueLoad("|data\\audio\\startcharsp.bnk", SOUND_BANK_CHARACTER, SoundBuffer,
                                          kCharacterBankSize);
            if (soundBankState() == LOADING) {
                do {
                    SYNCTASK_run(0);
                    gpBXAudio->Update(1.0f / 60.0f);
                } while (soundBankState() == LOADING);
            }
        }
    }
    resetAllEffects();
}
#endif

INCLUDE_ASM("ai/ai", restart__3cAI);
#ifdef SKIP_ASM
// Starts the same race again with the same riders.
void cAI::restart()
{
    gBucketMan.purgeBucket(kBucket_Objects);
    gBucketMan.purgeBucket(kBucket_Dead);
    gBucketMan.purgeBucket(kBucket_Emitters);
    gGameData.getRoster()->RandomSeed = BXrand();
    IsRestart = 1;
    HasNewEntries = 0;
    resetRace(0, 0);
}
#endif

INCLUDE_ASM("ai/ai", restartRiders__3cAI);
#ifdef SKIP_ASM
// Starts a race with the roster's new riders, on the riders there are.
void cAI::restartRiders()
{
    gBucketMan.purgeBucket(kBucket_Objects);
    gBucketMan.purgeBucket(kBucket_Dead);
    gBucketMan.purgeBucket(kBucket_Emitters);
    gGameData.getRoster()->RandomSeed = BXrand();
    HasNewEntries = 1;
    IsRestart = 0;
    cBxObjNode* node;
    while ((node = gBucketMan.first(kBucket_Riders)) != 0) {
        gBucketMan.remove(node);
    }
    tRaceRoster& settings = *gGameData.getRoster();
    int numComputer = 0;
    int numHuman = 0;
    for (int i = 0; i < settings.NumPlayers; i++) {
        tRosterEntry* rider = &settings.Players[i];
        if (rider->Rider < 0) {
            ASSERT(numComputer < 6);
            Computers[numComputer]->setEntry(i, rider);
            Boarders[i] = Computers[numComputer++];
        } else {
            ASSERT(rider->Rider < 4);
            Players[numHuman]->setEntry(i, rider);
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
// Ends the race: ranks the riders and goes to the end state, or to a loaded replay's.
void cAI::finishRace(int arg)
{
    cReplay* replay = gameReplay();
    if (replay) {
        replay->endReplay();
        if (gApplication.getGame()->Replay->Loaded) {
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
// Fills the race's results: every rider's time or score, and the places by them.
void cAI::rankRiders(int arg)
{
    tRaceRoster& settings = *gGameData.getRoster();
    tRaceResults& results = *gGameData.getResults();
    int order[6];
    int keys[6];
    int i;
    for (i = 0; i < NumberOfRidersAllocated; i++) {
        cBoarder* boarder = Boarders[i];
        int score = 50000;
        tRiderResult& counts = boarder->getRaceStats();
        if (!(boarder->FinishTime < 0 && boarder->Entry->Rider >= 0)) {
            score = boarder->estimateFinishTime();
        } else {
            boarder->FinishTime = 0;
        }
        int index = boarder->Entry->Index;
        results.Times[index] = score;
        results.Records[index] = counts;
        order[i] = i;
        switch (settings.Mode) {
        case kGameModePracticeKnockdown:
            keys[i] = counts.Hits - counts.Falls;
            break;
        case kGameModePracticeShowoff:
        case kGameModeCircuitShowoff:
            keys[i] = counts.Score;
            break;
        case kGameModeLesson:
            keys[i] = i;
            break;
        default:
            keys[i] = -score;
            break;
        }
    }
    SORT_shell(NumberOfRidersAllocated, keys, order);
    for (i = 0; i < NumberOfRidersAllocated; i++) {
        results.Places[i] = order[Boarders[i]->Entry->Index];
    }
}
#endif

INCLUDE_ASM("ai/ai", startModeScripts__3cAI);
#ifdef SKIP_ASM
// Starts the course's scripts for the kind of mode.
void cAI::startModeScripts()
{
    switch (gRoster.Mode) {
    case kGameModePracticeFreeride:
    case kGameModeLesson:
    case kGameModePracticeTimedRace:
    default:
        restartScript(&gCourseData, kCourseScript_Freeride);
        break;
    case kGameModePracticeKnockdown:
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
    case kGameModeDemo:
        restartScript(&gCourseData, kCourseScript_Race);
        break;
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        restartScript(&gCourseData, kCourseScript_Showoff);
        break;
    }
}
#endif

INCLUDE_ASM("ai/ai", setAIState__3cAI8tAIState);
#ifdef SKIP_ASM
// Changes the race's state; update tells the two handlers.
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
// Sets the state, its handler and its name, without a word to the old one.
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
// One step of the race: tells the handlers about a new state, and updates the one it is in.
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
// Writes its state to a frame of the replay.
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
// Reads the race's state from the replay, and finds the handlers of the two states again.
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
// Whether the race starts with a countdown: not in free ride or a timed practice, nor on Untracked.
int cAI::hasCountdown()
{
    tRaceRoster& settings = *gGameData.getRoster();
    if (settings.Track == kVenueUntracked) {
        return 0;
    }
    int mode = settings.Mode;
    int result = 0;
    if (mode == kGameModePracticeRace || mode == kGameModeCircuitRace || mode == kGameModePracticeShowoff ||
        mode == kGameModeCircuitShowoff || mode == kGameModePracticeKnockdown || mode == kGameModeLesson ||
        mode == kGameModeDemo) {
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("ai/ai", resetAllEffects__3cAI);
#ifdef SKIP_ASM
// Clears every rider's snow, spray and trails.
void cAI::resetAllEffects()
{
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        Boarders[i]->resetEffects();
    }
}
#endif

INCLUDE_ASM("ai/ai", updateModelLoad__3cAIi);
#ifdef SKIP_ASM
// Goes on loading the riders' models, one after the other.
void cAI::updateModelLoad(int arg)
{
    if (!IsLoading) {
        return;
    }
    int done = 1;
    int started = 0;
    if (LoadingRider == -2) {
        LoadingRider = 0;
        tBoarderLoadFlags flags;
        if (arg && Boarders[0]->Entry->Rider >= 0) {
            flags.setForStartSpeech();
        } else {
            flags.setForRace();
        }
        LoadingSlot = queueRiderLoad(&BoarderLoad, Boarders[LoadingRider], 1, flags);
    }
    if (LoadingSlot >= 0) {
        cAsyncBdrLoad* loader = &BoarderLoad;
        started = 1;
        if (!loader->isSlotLoaded(LoadingSlot)) {
            done = 0;
        } else if (LoadingRider >= 0) {
            loader->finishLoad(LoadingSlot);
            loader->freeSlot(LoadingSlot);
            if (++LoadingRider < NumberOfRidersAllocated) {
                tBoarderLoadFlags flags;
                if (arg && Boarders[LoadingRider]->Entry->Rider >= 0) {
                    flags.setForStartSpeech();
                } else {
                    flags.setForRace();
                }
                done = 0;
                LoadingSlot = queueRiderLoad(&BoarderLoad, Boarders[LoadingRider], 1, flags);
            } else {
                LoadingRider = -1;
                LoadingSlot = -1;
            }
        }
    }
    int result = gAnimBankMan.updateStreaming();
    int showing = soundBankState() != LOADING;
    if (result && done && showing) {
        gApplication.getGame()->OverlayMan->hideOverlay(kOverlayPopAsyncLoad, -1);
        if (started) {
            if (LoadingSlot >= 0) {
                cAsyncBdrLoad* loader = &BoarderLoad;
                ASSERT(LoadingSlot);
                loader->isSlotLoaded(LoadingSlot);
                loader->finishLoad(LoadingSlot);
                loader->freeSlot(LoadingSlot);
                LoadingSlot = -1;
            }
        }
        IsLoading = 0;
    } else {
        gApplication.getGame()->OverlayMan->showOverlay(kOverlayPopAsyncLoad, -1);
    }
}
#endif

INCLUDE_ASM("ai/ai", chooseScriptSet__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
// Picks the camera scripts of the start by the mode, the circuit's round and the number of players.
void cPreRaceHandler::chooseScriptSet(cAI& ai)
{
    cGameData* table = &gGameData;
    switch (table->getRoster()->Mode) {
    case kGameModeCircuitRace:
    {
        int result = getCircuitRound(table);
        if (result == 1) {
            ScriptSet = kScriptSet_CircuitRound1;
        } else if (result == 2) {
            ScriptSet = kScriptSet_CircuitRound2;
        } else {
            ScriptSet = kScriptSet_CircuitRound3;
        }
        break;
    }
    case kGameModePracticeRace:
        if (ai.NumberOfPlayersAllocated == 1) {
            ScriptSet = kScriptSet_Race1P;
        } else {
            ScriptSet = kScriptSet_Race2P;
        }
        break;
    case kGameModePracticeShowoff:
        if (ai.NumberOfPlayersAllocated == 1) {
            ScriptSet = kScriptSet_Showoff1P;
        } else {
            ScriptSet = kScriptSet_Showoff2P;
        }
        break;
    case kGameModeCircuitShowoff:
        ScriptSet = kScriptSet_CircuitShowoff;
        break;
    default:
        ScriptSet = kScriptSet_Default;
        break;
    }
}
#endif

INCLUDE_ASM("ai/ai", usesStartSpeech__15cPreRaceHandler);
#ifdef SKIP_ASM
// Whether the player's rider speaks in the chosen scenes.
int cPreRaceHandler::usesStartSpeech()
{
    int result = 0;
    if (ScriptSet == kScriptSet_CircuitRound1 || ScriptSet == kScriptSet_CircuitShowoff || ScriptSet == kScriptSet_Race1P || ScriptSet == kScriptSet_Showoff1P) {
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("ai/ai", OnGainState__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
// Starts the scenes before the race, or goes to the last of them for a restart.
void cPreRaceHandler::OnGainState(cAI& ai)
{
    gApplication.getGame()->OverlayMan->hideAll();
    chooseScriptSet(ai);
    gApplication.getGame()->useOneView();
    if (ai.IsRestart) {
        skipToInBlocks(ai);
    } else if (ai.HasNewEntries) {
        startPreLoad(ai);
    } else {
        startRaceLoaded(ai);
    }
    if (!ai.hasCountdown()) {
        restartScript(&gCourseData, kCourseScript_NoCountdown);
    }
    ai.startModeScripts();
}
#endif

INCLUDE_ASM("ai/ai", OnUpdate__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
// Loads the riders and goes from scene to scene as the camera's scripts end or a player skips them.
void cPreRaceHandler::OnUpdate(cAI& ai)
{
    int mirrored = 0;
    if (static_cast<unsigned int>(State) < 2) {
        mirrored = usesStartSpeech() != 0;
    }
    ai.updateModelLoad(mirrored);
    int done = isScriptPlaying(gameCamera()) ^ 1;
    int i = 0;
    int pressed = 0;
    for (; i < gPadCache.NumPads; i++) {
        if (ai.isPadInUse(i) && gPadCache.getKey(i)) {
            cPadDevice* pad = gPadCache.GetPad(i);
            pad->Key = 0;
            int hits = pad->Buttons & ~pad->LastButtons;
            if (gApplication.Language == static_cast<tLanguage>(1)) {
                if (hits & 0xC0) {
                    pressed = 1;
                }
            } else {
                if (hits & 0x880) {
                    pressed = 1;
                }
            }
            break;
        }
    }
    switch (State) {
    case kPreRace_RaceLoaded:
        if (ai.IsLoading) {
            if (done) {
                startPreLoad(ai);
            }
        } else {
            if (pressed || done) {
                if (pressed) {
                    holdPicture();
                    gpBXAudio->STREAM_Purge(SOUND_STREAM_AMBIENCE);
                    gpBXAudio->ClearAndPurge(SPEECH_NARRATOR);
                }
                startPreRace(ai);
            }
        }
        break;
    case kPreRace_PreLoad:
        if (!ai.IsLoading) {
            startPreRace(ai);
        }
        break;
    case kPreRace_PreRace:
        ASSERT(!ai.IsLoading);
        if (pressed || done) {
            startLoadBlocks(ai);
        }
        break;
    case kPreRace_LoadBlocks:
        if (!ai.IsLoading) {
            if (!ScriptSet || pressed) {
                gApplication.getGame()->OverlayMan->hideOverlay(kOverlayNextRace, -1);
                startPreBlocks(ai);
            }
        }
        break;
    case kPreRace_PreBlocks:
        ASSERT(!ai.IsLoading);
        gpBXAudio->SetAudioUpdateState(PRECOUNT_UPDATE);
        if (pressed) {
            gpBXAudio->STREAM_Purge(SOUND_STREAM_AMBIENCE);
            gpBXAudio->ClearAndPurge(SPEECH_NARRATOR);
            startInBlocks(ai);
        } else if (done) {
            if (gpBXAudio->STREAM_Requests(SOUND_STREAM_AMBIENCE) < 2) {
                startInBlocks(ai);
            }
        }
        break;
    case kPreRace_InBlocks:
        ai.startRace();
        break;
    }
}
#endif

INCLUDE_ASM("ai/ai", OnLoseState__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
// Gives the views back to the players after the scenes before the race.
void cPreRaceHandler::OnLoseState(cAI& ai)
{
    ASSERT(ai.IsLoading);
    gApplication.getGame()->restoreViews();
}
#endif

INCLUDE_ASM("ai/ai", startRaceLoaded__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
// The first scene, with everything of the race just loaded.
void cPreRaceHandler::startRaceLoaded(cAI& ai)
{
    ai.IsLoading = 1;
    streamStartGateBanks(&gAnimBankMan);
    State = 0;
    {
        cBxCamera* camera = gameCamera();
        camera->startScript((gRaceCameraScripts + ScriptSet)->Names[kPreRace_RaceLoaded]);
    }
}
#endif

INCLUDE_ASM("ai/ai", startPreLoad__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
// The second scene: the start gate's animations and speech load.
void cPreRaceHandler::startPreLoad(cAI& ai)
{
    if (ai.HasNewEntries) {
        ai.IsLoading = 1;
        streamStartGateBanks(&gAnimBankMan);
        if (usesStartSpeech()) {
            gpBXAudio->ASYNCSYS_QueueLoad("|data\\audio\\startcharsp.bnk", SOUND_BANK_CHARACTER, ai.SoundBuffer,
                                          kCharacterBankSize);
        }
    }
    State = 1;
    {
        cBxCamera* camera = gameCamera();
        int name = 1;
        camera->startScript(gRaceCameraScripts[ScriptSet].Names[name]);
    }
}
#endif

INCLUDE_ASM("ai/ai", startPreRace__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
// The third scene.
void cPreRaceHandler::startPreRace(cAI& ai)
{
    State = kPreRace_PreRace;
    {
        cBxCamera* camera = gameCamera();
        camera->startScript((gRaceCameraScripts + ScriptSet)->Names[kPreRace_PreRace]);
    }
    debug_printf("Free Memory: %d, Largest Chunk: %d\n", MEM_totalunused(), MEM_largestunused());
}
#endif

INCLUDE_ASM("ai/ai", startLoadBlocks__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
// The fourth scene, under the next race's overlay: the race's animations load.
void cPreRaceHandler::startLoadBlocks(cAI& ai)
{
    if (ScriptSet) {
        gApplication.getGame()->OverlayMan->showOverlay(kOverlayNextRace, -1);
    }
    State = kPreRace_LoadBlocks;
    {
        cBxCamera* camera = gameCamera();
        camera->startScript((gRaceCameraScripts + ScriptSet)->Names[kPreRace_LoadBlocks]);
    }
    if (usesStartSpeech()) {
        gpBXAudio->BANK_UnLoad(SOUND_BANK_CHARACTER);
    }
    ai.IsLoading = 1;
    gAnimBankMan.streamRaceBanks();
    if (usesStartSpeech()) {
        for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
            cBoarder* rider = ai.Boarders[i];
            if (rider->Entry->Rider >= 0) {
                ASSERT(ai.LoadingSlot < 0);
                rider->dropModel();
                tBoarderLoadFlags flags;
                flags.setForRaceModels();
                ai.LoadingSlot = queueRiderLoad(&ai.BoarderLoad, ai.Boarders[i], 1, flags);
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", startPreBlocks__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
// The fifth scene: the riders are in the gate.
void cPreRaceHandler::startPreBlocks(cAI& ai)
{
    int skip = ai.hasCountdown();
    for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
        ai.Boarders[i]->putAtGate(skip);
    }
    State = kPreRace_PreBlocks;
    {
        cBxCamera* camera = gameCamera();
        camera->startScript((gRaceCameraScripts + ScriptSet)->Names[kPreRace_PreBlocks]);
    }
}
#endif

INCLUDE_ASM("ai/ai", startInBlocks__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
// The last scene before the race.
void cPreRaceHandler::startInBlocks(cAI& ai)
{
    State = kPreRace_InBlocks;
    {
        cBxCamera* camera = gameCamera();
        camera->startScript((gRaceCameraScripts + ScriptSet)->Names[kPreRace_InBlocks]);
    }
}
#endif

INCLUDE_ASM("ai/ai", skipToInBlocks__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
// Puts the riders in the gate and goes to the last scene, for a restart.
void cPreRaceHandler::skipToInBlocks(cAI& ai)
{
    int skip = ai.hasCountdown();
    for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
        ai.Boarders[i]->putAtGate(skip);
    }
    State = kPreRace_InBlocks;
    {
        cBxCamera* camera = gameCamera();
        camera->startScript((gRaceCameraScripts + ScriptSet)->Names[kPreRace_InBlocks]);
    }
}
#endif

INCLUDE_ASM("ai/ai", OnGainState__17cStartRaceHandlerR3cAI);
#ifdef SKIP_ASM
// The replay starts to record.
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
// Without a countdown, runs the course's script for that and the mode's.
void cStartRaceHandler::OnLoseState(cAI& ai)
{
    if (!ai.hasCountdown()) {
        restartScript(&gCourseData, kCourseScript_NoCountdown);
        ai.startModeScripts();
    }
}
#endif

INCLUDE_ASM("ai/ai", OnGainState__17cCountdownHandlerR3cAI);
#ifdef SKIP_ASM
// Starts the countdown of the modes that have one: the clock runs from -300 by 2 a frame.
void cCountdownHandler::OnGainState(cAI& ai)
{
    int skip = ai.hasCountdown();
    if (skip) {
        restartScript(&gCourseData, kCourseScript_Countdown);
        ai.startModeScripts();
        if (!ai.isLessonMode()) {
            ai.EventTimer = -300.0f;
            gApplication.getGame()->OverlayMan->showOverlay(kOverlayCountdown, -1);
        }
    }
    for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
        ai.Boarders[i]->waitAtGate(skip);
    }
}
#endif

INCLUDE_ASM("ai/ai", OnUpdate__17cCountdownHandlerR3cAI);
#ifdef SKIP_ASM
// Counts down with a beep for every step, and starts the race at 0.
void cCountdownHandler::OnUpdate(cAI& ai)
{
    ai.EventTimer = ai.EventTimer + 2.0f;
    if (ai.EventTimer >= 0.0f) {
        ai.setAIState(AIS_Race);
        if (ai.hasCountdown()) {
            restartScript(&gCourseData, kCourseScript_Go);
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
// The race starts: sets the clock (which counts down in showoff) and lets the riders out of the gate.
void cRaceHandler::OnGainState(cAI& ai)
{
    int i;
    for (i = 5; i >= 0; i--) {
        ai.IsReverseViewHeld[i] = 0;
    }
    tRaceRoster& settings = *gGameData.getRoster();
    if (settings.Mode == kGameModePracticeShowoff || settings.Mode == kGameModeCircuitShowoff) {
        ai.EventTimer = (gVenueRecords + settings.Track)->ShowoffTime / 100.0f;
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
// One step of the race: the boosts, the computer riders as a group, the ranking and the clock, and whether it is
// over.
void cRaceHandler::OnUpdate(cAI& ai)
{
    int i;
    for (i = 0; i < ai.NumberOfRidersAllocated; i++) {
        ai.Boarders[i]->updateBoost();
    }
    UpdateGroupAI(this, ai);
    UpdateRankingPlacement(ai);
    if (gGameData.getRoster()->Mode == kGameModePracticeShowoff || gGameData.getRoster()->Mode == kGameModeCircuitShowoff) {
        ai.EventTimer -= 1.0f / 60.0f;
        bool expired = ai.EventTimer <= 0.0f;
        int racing = 0;
        if (expired) {
            ai.EventTimer = 0.0f;
            for (i = 0; i < ai.NumberOfRidersAllocated; i++) {
                bool done = ai.Boarders[i]->FinishTime >= 0;
                if (!done) {
                    racing = 1;
                }
                ai.Boarders[i]->doFinishEvent();
            }
        }
        if (racing) {
            gpBXAudio->SayTimeUp();
        }
    } else {
        ai.EventTimer += 1.0f / 60.0f;
    }
    if (!gApplication.getGame()->LessonMan) {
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

INCLUDE_ASM("ai/ai", updateReverseView__3cAI);
#ifdef SKIP_ASM
// The players' camera controls: change the camera, and look back while the button is held.
void cAI::updateReverseView()
{
    cGame* game = gApplication.getGame();
    if (game->AI->CurrentAIState != AIS_Race || (game->Replay && game->Replay->isPlayback())) {
        return;
    }
    for (int i = 0; i < NumberOfPlayersAllocated; i++) {
        cPlayer* player = Players[i];
        if (inputCheckExactPressed(player->Input, kIS_CameraToggle)) {
            gpBXAudio->PlayReplayCameraChange();
            player->getViewCamera()->changeMode();
        } else if (IsReverseViewHeld[i] && inputCheckExact(player->Input, kIS_CameraReverse)) {
            player->getViewCamera()->setReverseView(1);
        } else {
            IsReverseViewHeld[i] = inputCheckExactPressed(player->Input, kIS_CameraReverse);
            player->getViewCamera()->setReverseView(0);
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
// Loads the race's model of the player's rider again, for another race.
void cEndRaceHandler::loadForRestart(cAI& ai)
{
    gpBXAudio->BANK_UnLoad(SOUND_BANK_CHARACTER);
    {
        cBxCamera* camera = gameCamera();
        camera->startScript("EndRaceLoad");
    }
    for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
        ai.Boarders[i]->storeStance();
        if (ai.Boarders[i]->Entry->Rider >= 0) {
            ASSERT(ai.LoadingSlot);
            ASSERT(ai.NumberOfPlayersAllocated == 1);
            ai.Boarders[i]->dropModel();
            tBoarderLoadFlags flags;
            flags.setForRace();
            ai.LoadingSlot = queueRiderLoad(&ai.BoarderLoad, ai.Boarders[i], 1, flags);
        }
    }
    ai.IsLoading = 1;
    gAnimBankMan.streamRaceBanks();
}
#endif

INCLUDE_ASM("ai/ai", restartSameRace__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
// The player chose the same race again.
void cEndRaceHandler::restartSameRace(cAI& ai)
{
    if (static_cast<unsigned int>(Step - kEndRace_Scene) < 2) {
        loadForRestart(ai);
    } else {
        gApplication.getGame()->Replay->stopAutoReplay();
    }
    Step = kEndRace_LoadRestart;
}
#endif

INCLUDE_ASM("ai/ai", restart__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
// The race again with a new roster.
void cEndRaceHandler::restart(cAI& ai)
{
    gApplication.getGame()->Replay->stopAutoReplay();
    gGameData.clearAllNew();
    gGameData.setupRoster();
    gApplication.getGame()->restartRiders();
}
#endif

INCLUDE_ASM("ai/ai", watchReplay__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
// The player chose the replay.
void cEndRaceHandler::watchReplay(cAI& ai)
{
    if (static_cast<unsigned int>(Step - kEndRace_Scene) < 2) {
        loadForRestart(ai);
    } else {
        gApplication.getGame()->Replay->stopAutoReplay();
    }
    Step = kEndRace_LoadReplay;
}
#endif

INCLUDE_ASM("ai/ai", goOn__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
// The player goes on: to the next race, or out to the front end.
void cEndRaceHandler::goOn(cAI& ai)
{
    Step = kEndRace_GoOn;
    gApplication.getGame()->Replay->stopAutoReplay();
    stopScript(gameCamera());
    gGameData.chooseNextScreen();
    if (gGameData.NextModule == kNext_Race) {
        gApplication.getGame()->restartRiders();
    } else {
        gApplication.getGame()->IsLeaving = 1;
    }
}
#endif

INCLUDE_ASM("ai/ai", OnGainState__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
// The end of the race: the results go to the career, and the scene for how the player did starts.
void cEndRaceHandler::OnGainState(cAI& ai)
{
    clearTargets(ai);
    gApplication.getGame()->showLeaderFirst();
    gApplication.getGame()->useOneView();
    gpBXAudio->MUSIC_Event(9);
    gGameData.endRace();
    FirstScene = kEndScene_None;
    tRaceRoster* roster = gGameData.getRoster();
    int mode = roster->Mode;
    if (ai.NumberOfPlayersAllocated == 1) {
        if (static_cast<unsigned int>(mode - kGameModePracticeRace) < 4) {
            int result = kMedalNone;
            if (mode == kGameModeCircuitShowoff || mode == kGameModePracticeShowoff) {
                result = getShowoffMedal(gGameData.getResults()->Records[0].Score, roster->Track);
            } else {
                for (int i = 0; i < gGameData.Roster.NumPlayers; i++) {
                    tRaceRoster* race = gGameData.getRoster();
                    ASSERT(race);
                    if (race->Players[gGameData.getResults()->Places[i]].Rider >= 0) {
                        result = getRaceMedal(i);
                        break;
                    }
                }
            }
            if (result == kMedalNone) {
                FirstScene = kEndScene_Negative;
            } else if (gGameData.isLastCourse()) {
                FirstScene = kEndScene_BigFinish;
            } else {
                FirstScene = kEndScene_Positive;
            }
            if (static_cast<unsigned int>(mode - kGameModePracticeRace) < 2 && result != kMedalGold) {
                FirstScene = kEndScene_None;
            }
            if (mode == kGameModeCircuitRace && getCircuitRound(&gGameData) != 3 && result != kMedalNone) {
                FirstScene = kEndScene_None;
            }
        }
    }
    gApplication.getGame()->OverlayMan->hideOverlay(kOverlayHUD, -1);
    gApplication.getGame()->OverlayMan->hideOverlay(kOverlayPopFinish, -1);
    if (gNewRecords[0] >= 0) {
        gApplication.getGame()->OverlayMan->showOverlay(kOverlayHiScoreRecord, -1);
    } else {
        int found = 0;
        tNews* news = gNews;
        for (int i = 0; i < gNumNews; i++) {
            if (static_cast<unsigned int>(news[i].Type - kNewsBoardAffordable) >= 3) {
                found++;
            }
        }
        if (found) {
            gApplication.getGame()->OverlayMan->showOverlay(kOverlayUnlocked, -1);
        } else {
            gApplication.getGame()->OverlayMan->showOverlay(kOverlayRaceResults, -1);
        }
    }
    if (FirstScene == kEndScene_None) {
        Step = kEndRace_Results;
        return;
    }
    gameCamera()->startScript("EndRaceLoad");
    if (true) { }
    for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
        if (ai.Boarders[i]->Entry->Rider >= 0) {
            ASSERT(ai.LoadingSlot);
            ASSERT(ai.NumberOfPlayersAllocated == 1);
            ai.Boarders[i]->stopRider(1);
            ai.Boarders[i]->dropModel();
            tBoarderLoadFlags flags;
            flags.setForEndRace();
            ai.LoadingSlot = queueRiderLoad(&ai.BoarderLoad, ai.Boarders[i], 1, flags);
        } else {
            ai.Boarders[i]->stopRider(0);
        }
    }
    ai.IsLoading = 1;
    streamFinishBanks(&gAnimBankMan);
    if (FirstScene == kEndScene_Negative) {
        gpBXAudio->ASYNCSYS_QueueLoad("|data\\audio\\losecharsp.bnk", SOUND_BANK_CHARACTER, ai.SoundBuffer,
                                      kCharacterBankSize);
    } else if (FirstScene == kEndScene_Positive) {
        gpBXAudio->ASYNCSYS_QueueLoad("|data\\audio\\wincharsp.bnk", SOUND_BANK_CHARACTER, ai.SoundBuffer,
                                      kCharacterBankSize);
    }
    Step = kEndRace_LoadScene;
}
#endif

INCLUDE_ASM("ai/ai", OnUpdate__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
// Goes through the end's steps: the loading, the scenes, the results and what the player chose.
void cEndRaceHandler::OnUpdate(cAI& ai)
{
    tEndRaceStep step = Step;
    ai.EventTimer += 1.0f / 60.0f;
    if (step == kEndRace_LoadScene) {
        ai.updateModelLoad(0);
        if (!ai.IsLoading) {
            if (FirstScene == kEndScene_Negative) {
                {
                    cBxCamera* camera = gameCamera();
                    camera->startScript("EndRaceNeg");
                }
            } else if (FirstScene == kEndScene_BigFinish) {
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
        ASSERT(step);
            Step = kEndRace_Scene;
            debug_printf("Free Memory: %d, Largest Chunk: %d\n", MEM_totalunused(), MEM_largestunused());
        }
    } else if (step == kEndRace_Scene) {
        ASSERT(!ai.IsLoading);
        if (!isScriptPlaying(gameCamera())) {
            Step = kEndRace_AfterScene;
            {
                cBxCamera* camera = gameCamera();
                camera->startScript("PostHiRes");
            }
        }
    } else if (step == kEndRace_LoadReplay) {
        ai.updateModelLoad(0);
        if (!ai.IsLoading) {
            cOverlayMan* overlays = gApplication.getGame()->OverlayMan;
            overlays->hideOverlay(kOverlayRaceResults, -1);
            overlays->showOverlay(kOverlayReplay, -1);
            overlays->getReplayOverlay()->NextOverlay = 1;
            overlays->getReplayOverlay()->setState(1);
            stopScript(gameCamera());
            Step = kEndRace_Results;
        }
    } else if (step == kEndRace_LoadRestart) {
        ai.updateModelLoad(0);
        if (!ai.IsLoading) {
            gApplication.getGame()->restart();
        }
    } else if (step == kEndRace_Results) {
        if (!gApplication.getGame()->Replay->AutoReplay) {
            for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
                if (ai.Boarders[i]->Entry->Rider >= 0 && ai.Boarders[i]->hasReacted()) {
                    gApplication.getGame()->useOneView();
                    gApplication.getGame()->Replay->startAutoReplay();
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
    gpBXAudio->BANK_UnLoad(SOUND_BANK_CHARACTER);
}
#endif

INCLUDE_ASM("ai/ai", update__6cPreAI);
#ifdef SKIP_ASM
// Before the race's step: drops the riders' animations that have ended.
void cPreAI::update()
{
    for (int i = 0; i < gApplication.getGame()->AI->getNumRiders(); i++) {
        gApplication.getGame()->getRider(i)->expireAnimation();
    }
}
#endif

INCLUDE_ASM("ai/ai", update__7cPostAI);
#ifdef SKIP_ASM
// After the race's step: moves the riders' animations on, poses their bodies and updates their spheres.
void cPostAI::update()
{
    for (int i = 0; i < gApplication.getGame()->AI->getNumRiders(); i++) {
        cBoarder* boarder = gApplication.getGame()->getRider(i);
        boarder->updateAnimation();
        if (isRiderLoaded(boarder)) {
            boarder->updateSkeleton();
        }
        boarder->updateCollideInfo();
        boarder->PrevGridCell = boarder->GridCell;
    }
    gApplication.getGame()->AI->updateReverseView();
}
#endif

INCLUDE_ASM("ai/ai", poseRiders__7cPostAI);
#ifdef SKIP_ASM
// Poses all the riders again without moving their animations on.
void cPostAI::poseRiders()
{
    for (int i = 0; i < gApplication.getGame()->AI->getNumRiders(); i++) {
        cBoarder* boarder = gApplication.getGame()->getRider(i);
        ASSERT(boarder->Model.InUse != 0);
        if (isRiderLoaded(boarder)) {
            boarder->RiderAnim->setupAnimation();
            if (boarder->HairAnim) {
                boarder->HairAnim->setupAnimation();
            }
            boarder->updateSkeleton();
        }
        boarder->updateCollideInfo();
        boarder->PrevGridCell = boarder->GridCell;
    }
    gApplication.getGame()->OverlapMan->sortEdges();
    gApplication.getGame()->OverlapMan->sortPairs();
}
#endif

INCLUDE_ASM("ai/ai", isLessonMode__3cAI);
#ifdef SKIP_ASM
int cAI::isLessonMode()
{
    return gRoster.Mode == kGameModeLesson;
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
}
#endif

INCLUDE_ASM("ai/ai", _$_3cAI);
#ifdef SKIP_ASM
cAI::~cAI()
{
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
// Splits the screen for the players again.
void cGame::restoreViews()
{
    NumViews = UsualNumViews;
    divideScreen(this);
}
#endif

INCLUDE_ASM("ai/ai", useOneView__5cGame);
#ifdef SKIP_ASM
// One view on the whole screen.
void cGame::useOneView()
{
    NumViews = 1;
    divideScreen(this);
}
#endif

INCLUDE_ASM("ai/ai", __builtin_vec_delete);
#ifdef SKIP_ASM
// Gives a block back to the pool that it is in, or else to the heap.
void operator delete[](void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("ai/ai", __builtin_delete);
#ifdef SKIP_ASM
// Gives a block back to the pool that it is in, or else to the heap.
void operator delete(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
tAIRaceCameras gRaceCameraScripts[9] = {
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
