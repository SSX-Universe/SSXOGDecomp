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
extern cPadCache D_00285290;
extern cPathSys gPaths;
class cCourseData;
extern cCourseData gCourseData;
void restartScript(cCourseData* table, int script);
void seedAIRandom(unsigned int seed);

// The anim banks and the two pools (the object D_002795B8, _Unknown/tu_00145CC8).
class cUnknown146910 {
public:
    char Unknown0000[0x100]; // placeholder: the object is not small data
    int func_00146B60(int arg);
    int func_00146C50();
    int func_00146DF0();
    int func_00146FB0();
};
extern cUnknown146910 D_002795B8;
void func_00147138(void* self, int arg);
void func_00147438(void* self);
extern "C" void func_00147440(void* self);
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
extern tAIUnknown27E9A8 D_0027E9A8[];
extern int D_002C4694; // how many of D_0027E9A8 there are
extern int D_0027C330;

// The flags of a rider's parts, passed to the loader by value (_Unknown/tu_001E9xxx).
class tPartFlags {
public:
    void func_001E93D8();
    void func_001E93F0();
    void func_001E9428();
    void func_001E9448();

    int Unknown0;
};

extern "C" int func_001E9718(tUnknown1E8970* loader, cBoarder* rider, int flag, tPartFlags flags);
void func_001E9510(tUnknown1E8970* loader, int flags);
extern "C" void func_001E9070(tUnknown1E8970* loader, cBoarder* rider, int flag, tPartFlags flags);
void debug_printf(const char* format, ...);
extern "C" void func_00103DF8(cRaceHandler* handler, cAI& ai);
extern "C" void func_0014CB38(void* player);
extern "C" int func_00154078(cGameData* table);
int func_00159328(int arg, int track);
int func_00159388(int place);
extern "C" void setDefaults(cInput* input, cPadDevice* pad);
extern "C" int func_00181638(cInput* input, int button);
extern "C" int func_00181688(cInput* input, int button);
extern "C" int isScriptPlaying(cBxCamera* camera);
extern "C" void stopScript(cBxCamera* camera);
extern "C" void func_0015C980();
extern "C" void func_00152DF8__9cGameData(cGameData* table);
extern "C" int MEM_totalunused();
int MEM_largestunused();
extern "C" void func_0015BBE0(cBxCamera* camera, cBoarder* rider);

// The sound banks' first instance, +0x8C (2 while it loads).
static inline int soundBankState()
{
    return reinterpret_cast<int*>(*reinterpret_cast<char**>(reinterpret_cast<char*>(D_002C56E8) + 0x351C4))[0x8C / 4];
}

// Whether the rider's models are loaded (cBoarderModel's flag, at 0x6580 of it in this game).
static inline int isRiderLoaded(cBoarder* rider)
{
    return rider->Unknown79C.Unknown6580;
}

static inline cReplay* gameReplay()
{
    cGame* game = D_002852F8.getGame();
    cReplay* replay = game->Unknown38;
    ASSERT(game != 0);
    return replay;
}

static inline cBxCamera* gameCamera()
{
    return D_002852F8.getGame()->Views[0].Unknown10;
}

static inline tRaceRider* riderSettings(cBoarder* rider)
{
    return reinterpret_cast<tRaceRider*>(rider->Unknown464);
}

INCLUDE_ASM("ai/ai", func_00100130__3cAI);
#ifdef SKIP_ASM
void cAI::func_00100130()
{
    SortIndex = 1;
    NoSortIndex = 1;
    PreviousAIState = AIS_Null;
    PreviousAIStateHandler = 0;
    CurrentAIState = AIS_Null;
    CurrentAIStateHandler = 0;
    AIStateName = 0;
    UnknownDC = 0;
    UnknownE0 = 0;
    Unknown4F8 = 0;
    Unknown4FC = -1;
    Unknown500 = -1;
    Unknown504 = new ("AISoundBuf", 0) char[0x41000];
    for (int i = 3; i >= 0; i--) {
        Unknown6C[i] = 0;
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
    Unknown7C = Unknown80 = Unknown84 = Unknown88 = 0;
    for (int i = 0; i < 4; i++) {
        Unknown6C[i] = new ("Controller", 0) cInput;
    }
    for (int i = 0; i < raceSettings(gGameData).Race.Count; i++) {
        tRaceRider* rider = &D_0027B810.Riders[i];
        if (rider->Pad < 0) {
            ASSERT(rider->Pad < 4);
            ASSERT(Unknown80 < 6);
            Unknown9C[Unknown80] = new ("Computer", 0x80000000) cComputer(8);
            Unknown9C[Unknown80]->func_00105050(Unknown88, reinterpret_cast<tRosterEntry*>(rider));
            Boarders[Unknown88++] = Unknown9C[Unknown80++];
        } else {
            setDefaults(Unknown6C[Unknown7C], D_00285290.GetPad(rider->Pad));
            Unknown8C[Unknown7C] = new ("Player", 0x80000000) cPlayer(8);
            Unknown8C[Unknown7C]->func_00105050(Unknown88, reinterpret_cast<tRosterEntry*>(rider));
            Unknown8C[Unknown7C]->setInput(Unknown6C[Unknown7C]);
            Boarders[Unknown88++] = Unknown8C[Unknown7C++];
        }
    }
    AsyncFile1.open("data/char/texps2.big", 0x10);
    AsyncFile0.open("data/char/mdlps2.big", 0x10);
    reinterpret_cast<tUnknown1E9478*>(&Unknown124)->func_001E9528(reinterpret_cast<int>(&AsyncFile0), reinterpret_cast<int>(&AsyncFile1));
}
#endif

INCLUDE_ASM("ai/ai", func_00100528__3cAIi);
#ifdef SKIP_ASM
int cAI::func_00100528(int pad)
{
    tRaceSettingsAll& settings = raceSettings(gGameData);
    for (int i = 0; i < Unknown88; i++) {
        tRaceRider* rider = settings.Race.Riders + i;
        if (rider->Pad == pad) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/ai", func_00100570__3cAI);
#ifdef SKIP_ASM
void cAI::func_00100570()
{
    if (CurrentAIStateHandler) {
        CurrentAIStateHandler->OnLoseState(*this);
    }
    for (int i = 0; i < Unknown88; i++) {
        delete Boarders[i];
        Unknown8C[i] = 0;
        Unknown9C[i] = 0;
        UnknownB4[i] = 0;
        Boarders[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        if (Unknown6C[i]) {
            delete Unknown6C[i];
        }
        Unknown6C[i] = 0;
    }
    if (Unknown504) {
        D_002C56E8->BANK_UnLoad(5);
        delete[] Unknown504;
        Unknown504 = 0;
    }
    AsyncFile1.close();
    AsyncFile0.close();
    D_002795B8.func_00146B60(0);
}
#endif

INCLUDE_ASM("ai/ai", func_001006F0__3cAIii);
#ifdef SKIP_ASM
// 96.3%: checked against the assembly; the behaviour is the same; the order of the first stores and of a few loads.
void cAI::func_001006F0(int load, int restart)
{
    D_002852F8.getGame()->Unknown30->hideAll();
    tRaceSettingsAll& settings = raceSettings(gGameData);
    Unknown4FC = -1;
    Unknown4F8 = 0;
    Tick = 0;
    Unknown08 = 0.0f;
    PreviousAIState = AIS_Null;
    PreviousAIStateHandler = 0;
    CurrentAIState = AIS_Null;
    CurrentAIStateHandler = 0;
    AIStateName = 0;
    if (load) {
        for (int i = 0; i < settings.Race.Count; i++) {
            Boarders[i]->func_00104FA8();
        }
        if (restart) {
            Unknown4FC = -2;
            Unknown4F8 = 1;
            if (!UnknownE0 && !UnknownDC) {
                for (int i = 0; i < settings.Race.Count; i++) {
                    Unknown124.func_001E8970(reinterpret_cast<char*>(Boarders[i]), 1);
                }
            }
        } else {
            int mirrored = 0;
            if (!isLessonMode() && !reinterpret_cast<int*>(&gGameData)[0x195C / 4]) {
                PreRaceHandler.func_00101730(*this);
                mirrored = PreRaceHandler.func_00101818();
            }
            for (int i = 0; i < settings.Race.Count; i++) {
                tPartFlags flags;
                if (mirrored && riderSettings(Boarders[i])->Pad >= 0) {
                    flags.func_001E93D8();
                } else {
                    flags.func_001E9428();
                }
                if (UnknownE0 || UnknownDC) {
                    func_001E9070(&Unknown124, Boarders[i], 1, flags);
                } else {
                    func_001E9070(&Unknown124, Boarders[i], 0, flags);
                }
            }
        }
    }
    seedAIRandom(settings.Race.Seed);
    cEventPath* path = gPaths.getMainPath();
    for (int i = 0; i < Unknown88; i++) {
        Boarders[i]->clearHighlights();
        Boarders[i]->func_00106578(path, gPaths.getStartPath(i));
        Boarders[i]->initAlways();
        cBxCamera* camera = Boarders[i]->getViewCamera();
        if (camera) {
            func_0015BBE0(camera, Boarders[i]);
        }
    }
    for (int j = 5; j >= 0; j--) {
        UnknownE4[j] = 0;
    }
    if (isLessonMode()) {
        if (load && !restart) {
            D_002795B8.func_00146FB0();
        }
        setAIState(AIS_LoadLesson);
    } else {
        if (load && !restart) {
            func_00147138(&D_002795B8, 1);
        }
        setAIState(AIS_PreRace);
        if (load && !restart && PreRaceHandler.func_00101818()) {
            D_002C56E8->ASYNCSYS_QueueLoad("|data\\audio\\startcharsp.bnk", 5, Unknown504, 0x41000);
            if (soundBankState() == 2) {
                do {
                    SYNCTASK_run(0);
                    D_002C56E8->Update(1.0f / 60.0f);
                } while (soundBankState() == 2);
            }
        }
    }
    func_00101488();
}
#endif

INCLUDE_ASM("ai/ai", restart__3cAI);
#ifdef SKIP_ASM
void cAI::restart()
{
    gBucketMan.purgeBucket(3);
    gBucketMan.purgeBucket(0xD);
    gBucketMan.purgeBucket(4);
    raceSettings(gGameData).Race.Seed = BXrand();
    UnknownDC = 1;
    UnknownE0 = 0;
    func_001006F0(0, 0);
}
#endif

INCLUDE_ASM("ai/ai", func_00100BB8__3cAI);
#ifdef SKIP_ASM
void cAI::func_00100BB8()
{
    gBucketMan.purgeBucket(3);
    gBucketMan.purgeBucket(0xD);
    gBucketMan.purgeBucket(4);
    raceSettings(gGameData).Race.Seed = BXrand();
    UnknownE0 = 1;
    UnknownDC = 0;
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
            Unknown9C[numComputer]->func_00105050(i, reinterpret_cast<tRosterEntry*>(rider));
            Boarders[i] = Unknown9C[numComputer++];
        } else {
            ASSERT(rider->Pad < 4);
            Unknown8C[numHuman]->func_00105050(i, reinterpret_cast<tRosterEntry*>(rider));
            Boarders[i] = Unknown8C[numHuman++];
        }
        gBucketMan.add(Boarders[i]->Unknown5AE0, 8);
    }
    ASSERT(Unknown88 == numHuman + numComputer);
    func_001006F0(1, 1);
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
        if (D_002852F8.getGame()->Unknown38->Loaded) {
            setAIState(AIS_ReplayEndRace);
            return;
        }
    }
    func_00100E90(arg);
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

INCLUDE_ASM("ai/ai", func_00100E90__3cAIi);
#ifdef SKIP_ASM
// 94.7%: checked against the assembly; the behaviour is the same; registers and the order of a few instructions.
void cAI::func_00100E90(int arg)
{
    tRaceSettingsAll& settings = raceSettings(gGameData);
    tRaceResults& results = settings.Results;
    int order[6];
    int keys[6];
    for (int i = 0; i < Unknown88; i++) {
        cBoarder* boarder = Boarders[i];
        int score = 50000;
        tRaceCounts& counts = *reinterpret_cast<tRaceCounts*>(&boarder->getUnknown83D0());
        if (boarder->Unknown418 < 0 && riderSettings(boarder)->Pad >= 0) {
            boarder->Unknown418 = 0;
        } else {
            score = boarder->estimateFinishTime();
        }
        int index = *reinterpret_cast<int*>(boarder->Unknown464);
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
    SORT_shell(Unknown88, keys, order);
    for (int i = 0; i < Unknown88; i++) {
        results.Places[i] = order[*reinterpret_cast<int*>(Boarders[i]->Unknown464)];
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

INCLUDE_ASM("ai/ai", func_00101488__3cAI);
#ifdef SKIP_ASM
void cAI::func_00101488()
{
    for (int i = 0; i < Unknown88; i++) {
        Boarders[i]->func_00107A58();
    }
}
#endif

INCLUDE_ASM("ai/ai", func_001014F0__3cAIi);
#ifdef SKIP_ASM
// 96.8%: checked against the assembly; the behaviour is the same; s0 and s1 are swapped (retail keeps the manager
// in s0) and the loader pointer is taken one instruction later.
void cAI::func_001014F0(int arg)
{
    if (!Unknown4F8) {
        return;
    }
    int started = 0;
    int done = 1;
    if (Unknown4FC == -2) {
        Unknown4FC = 0;
        tPartFlags flags;
        if (arg && riderSettings(Boarders[0])->Pad >= 0) {
            flags.func_001E93D8();
        } else {
            flags.func_001E9428();
        }
        Unknown500 = func_001E9718(&Unknown124, Boarders[Unknown4FC], 1, flags);
    }
    if (Unknown500 >= 0) {
        tUnknown1E8970* loader = &Unknown124;
        started = 1;
        if (!loader->func_001E95F8(Unknown500)) {
            done = 0;
        } else if (Unknown4FC >= 0) {
            loader->func_001E9AE8(Unknown500);
            loader->func_001E9538(Unknown500);
            if (++Unknown4FC < Unknown88) {
                tPartFlags flags;
                if (arg && riderSettings(Boarders[Unknown4FC])->Pad >= 0) {
                    flags.func_001E93D8();
                } else {
                    flags.func_001E9428();
                }
                done = 0;
                Unknown500 = func_001E9718(loader, Boarders[Unknown4FC], 1, flags);
            } else {
                Unknown500 = -1;
                Unknown4FC = -1;
            }
        }
    }
    int result = D_002795B8.func_00146C50();
    int showing = soundBankState() != 2;
    if (result && done && showing) {
        D_002852F8.getGame()->Unknown30->func_001A32C8(8, -1);
        if (started) {
            if (Unknown500 >= 0) {
                tUnknown1E8970* loader = &Unknown124;
                loader->func_001E95F8(Unknown500);
                loader->func_001E9AE8(Unknown500);
                loader->func_001E9538(Unknown500);
            }
            Unknown500 = -1;
        }
        Unknown4F8 = 0;
    } else {
        D_002852F8.getGame()->Unknown30->showOverlay(8, -1);
    }
}
#endif

INCLUDE_ASM("ai/ai", func_00101730__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::func_00101730(cAI& ai)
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
        if (ai.Unknown7C == 1) {
            Unknown08 = 4;
        } else {
            Unknown08 = 5;
        }
        break;
    case 3:
        if (ai.Unknown7C == 1) {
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
    D_002852F8.getGame()->Unknown30->hideAll();
    func_00101730(ai);
    D_002852F8.getGame()->func_00103700();
    if (ai.UnknownDC) {
        func_001020D0(ai);
    } else if (ai.UnknownE0) {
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
    ai.func_001014F0(mirrored);
    int done = isScriptPlaying(gameCamera()) ^ 1;
    int i = 0;
    int pressed = 0;
    for (; i < D_00285290.NumPads; i++) {
        if (ai.func_00100528(i) && D_00285290.getKey(i)) {
            cPadDevice* pad = D_00285290.GetPad(i);
            int buttons = pad->Unknown0C & ~pad->Unknown08;
            pad->Unknown28 = 0;
            if (D_002852F8.Unknown58 == static_cast<tLanguage>(1)) {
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
        if (ai.Unknown4F8) {
            if (done) {
                func_00101D88(ai);
            }
        } else {
            if (pressed) {
                func_0015C980();
                D_002C56E8->STREAM_Purge(2);
                D_002C56E8->func_00209730(0);
            } else if (!done) {
                break;
            }
            func_00101E30(ai);
        }
        break;
    case 1:
        if (!ai.Unknown4F8) {
            func_00101E30(ai);
        }
        break;
    case 2:
        if (pressed || done) {
            ASSERT(!ai.Unknown4F8);
            func_00101EA8(ai);
        }
        break;
    case 3:
        if (!ai.Unknown4F8) {
            if (!Unknown08 || pressed) {
                D_002852F8.getGame()->Unknown30->func_001A32C8(3, -1);
                func_00101FD8(ai);
            }
        }
        break;
    case 4:
        ASSERT(!ai.Unknown4F8);
        D_002C56E8->func_001F8B30(5);
        if (pressed) {
            D_002C56E8->STREAM_Purge(2);
            D_002C56E8->func_00209730(0);
            func_00102098(ai);
        } else if (done) {
            if (D_002C56E8->STREAM_Requests(2) < 2) {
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
    ASSERT(ai.Unknown4F8);
    D_002852F8.getGame()->func_001036F0();
}
#endif

INCLUDE_ASM("ai/ai", func_00101D28__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::func_00101D28(cAI& ai)
{
    ai.Unknown4F8 = 1;
    func_00147438(&D_002795B8);
    State = 0;
    {
        cBxCamera* camera = gameCamera();
        camera->func_0015DA00((D_00277AC8 + Unknown08)->Names[0]);
    }
}
#endif

INCLUDE_ASM("ai/ai", func_00101D88__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
// 96.6%: differing rows checked against the assembly; retail computes &Names[1] (addiu 4) and keeps the set number
// in v0, not v1.
void cPreRaceHandler::func_00101D88(cAI& ai)
{
    if (ai.UnknownE0) {
        ai.Unknown4F8 = 1;
        func_00147438(&D_002795B8);
        if (func_00101818()) {
            D_002C56E8->ASYNCSYS_QueueLoad("|data\\audio\\startcharsp.bnk", 5, ai.Unknown504, 0x41000);
        }
    }
    State = 1;
    {
        cBxCamera* camera = gameCamera();
        camera->func_0015DA00(D_00277AC8[Unknown08].Names[1]);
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
        camera->func_0015DA00((D_00277AC8 + Unknown08)->Names[2]);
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
        D_002852F8.getGame()->Unknown30->showOverlay(3, -1);
    }
    State = 3;
    {
        cBxCamera* camera = gameCamera();
        camera->func_0015DA00((D_00277AC8 + Unknown08)->Names[3]);
    }
    if (func_00101818()) {
        D_002C56E8->BANK_UnLoad(5);
        ai.Unknown4F8 = 1;
        D_002795B8.func_00146DF0();
        if (func_00101818()) {
            for (int i = 0; i < ai.Unknown88; i++) {
                cBoarder* rider = ai.Boarders[i];
                if (riderSettings(rider)->Pad >= 0) {
                    rider->func_00104FA8();
                    ASSERT(ai.Unknown500);
                    tPartFlags flags;
                    flags.func_001E93F0();
                    ai.Unknown500 = func_001E9718(&ai.Unknown124, ai.Boarders[i], 1, flags);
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
    for (int i = 0; i < ai.Unknown88; i++) {
        ai.Boarders[i]->func_00107AF0(skip);
    }
    State = 4;
    {
        cBxCamera* camera = gameCamera();
        camera->func_0015DA00((D_00277AC8 + Unknown08)->Names[4]);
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
        camera->func_0015DA00((D_00277AC8 + Unknown08)->Names[5]);
    }
}
#endif

INCLUDE_ASM("ai/ai", func_001020D0__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::func_001020D0(cAI& ai)
{
    int skip = ai.hasCountdown();
    for (int i = 0; i < ai.Unknown88; i++) {
        ai.Boarders[i]->func_00107AF0(skip);
    }
    State = 5;
    {
        cBxCamera* camera = gameCamera();
        camera->func_0015DA00((D_00277AC8 + Unknown08)->Names[5]);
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
            ai.Unknown08 = -300.0f;
            D_002852F8.getGame()->Unknown30->showOverlay(4, -1);
        }
    }
    for (int i = 0; i < ai.Unknown88; i++) {
        ai.Boarders[i]->waitAtGate(skip);
    }
}
#endif

INCLUDE_ASM("ai/ai", OnUpdate__17cCountdownHandlerR3cAI);
#ifdef SKIP_ASM
void cCountdownHandler::OnUpdate(cAI& ai)
{
    ai.Unknown08 = ai.Unknown08 + 2.0f;
    if (ai.Unknown08 >= 0.0f) {
        ai.setAIState(AIS_Race);
        if (ai.hasCountdown()) {
            restartScript(&gCourseData, 1);
            ai.startModeScripts();
        }
        cReplay* replay = gameReplay();
        if (!replay || !replay->isPlayback()) {
            D_002C56E8->StartEvent();
        }
    } else {
        cReplay* replay = gameReplay();
        if (!replay || !replay->isPlayback()) {
            if (EA::Math::floatToInt(ai.Unknown08) % 60 == 0) {
                D_002C56E8->func_001FEB30();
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
        ai.UnknownE4[i] = 0;
    }
    tRaceSettingsAll& settings = raceSettings(gGameData);
    if (settings.Race.Mode == 3 || settings.Race.Mode == 5) {
        ai.Unknown08 = (gVenueRecords + settings.Race.Track)->Unknown0C / 100.0f;
    } else {
        ai.Unknown08 = 0.0f;
    }
    for (i = 0; i < ai.Unknown88; i++) {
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
    for (i = 0; i < ai.Unknown88; i++) {
        ai.Boarders[i]->func_00107DB8();
    }
    func_00103DF8(this, ai);
    func_001037F0(ai);
    if (raceSettings(gGameData).Race.Mode == 3 || raceSettings(gGameData).Race.Mode == 5) {
        ai.Unknown08 -= 1.0f / 60.0f;
        bool expired = ai.Unknown08 <= 0.0f;
        int racing = 0;
        if (expired) {
            ai.Unknown08 = 0.0f;
            for (i = 0; i < ai.Unknown88; i++) {
                if (!(ai.Boarders[i]->Unknown418 >= 0)) {
                    racing = 1;
                }
                ai.Boarders[i]->func_0010A1B8();
            }
        }
        if (racing) {
            D_002C56E8->func_001F20D8();
        }
    } else {
        ai.Unknown08 += 1.0f / 60.0f;
    }
    if (!D_002852F8.getGame()->LessonMan) {
        int finished = 1;
        if (ai.Unknown7C > 0) {
            for (i = 0; i < ai.Unknown7C && finished; i++) {
                finished = ai.Unknown8C[i]->hasFinishedWaiting();
            }
        } else {
            for (i = 0; i < ai.Unknown88 && finished; i++) {
                finished = ai.Boarders[i]->hasFinishedWaiting();
            }
        }
        if (finished) {
            ai.finishRace(-1);
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", func_00102778__3cAI);
#ifdef SKIP_ASM
void cAI::func_00102778()
{
    cGame* game = D_002852F8.getGame();
    if (game->Unknown14->CurrentAIState != AIS_Race || (game->Unknown38 && game->Unknown38->isPlayback())) {
        return;
    }
    for (int i = 0; i < Unknown7C; i++) {
        cPlayer* player = Unknown8C[i];
        if (func_00181688(player->Unknown870, 0x20)) {
            D_002C56E8->func_001FC4C0();
            player->getViewCamera()->func_0015F100();
        } else if (UnknownE4[i] && func_00181638(player->Unknown870, 0x21)) {
            player->getViewCamera()->func_0015F170(1);
        } else {
            UnknownE4[i] = func_00181688(player->Unknown870, 0x21);
            player->getViewCamera()->func_0015F170(0);
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", func_001028C8__3cAI);
#ifdef SKIP_ASM
void cAI::func_001028C8()
{
    EndRaceHandler.func_00102AF8(*this);
}
#endif

INCLUDE_ASM("ai/ai", func_001028D8__3cAI);
#ifdef SKIP_ASM
void cAI::func_001028D8()
{
    EndRaceHandler.func_001029F0(*this);
}
#endif

INCLUDE_ASM("ai/ai", func_001028E8__3cAI);
#ifdef SKIP_ASM
void cAI::func_001028E8()
{
    EndRaceHandler.func_00102A48(*this);
}
#endif

INCLUDE_ASM("ai/ai", func_001028F8__3cAI);
#ifdef SKIP_ASM
void cAI::func_001028F8()
{
    EndRaceHandler.func_00102AA0(*this);
}
#endif

INCLUDE_ASM("ai/ai", func_00102908__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
// 92.2%: checked against the assembly; the behaviour is the same; retail keeps a constant 1 in s3; the two
// assertions' loads are guessed from their offsets.
void cEndRaceHandler::func_00102908(cAI& ai)
{
    D_002C56E8->BANK_UnLoad(5);
    {
        cBxCamera* camera = gameCamera();
        camera->func_0015DA00("EndRaceLoad");
    }
    for (int i = 0; i < ai.Unknown88; i++) {
        ai.Boarders[i]->func_00107C60();
        if (riderSettings(ai.Boarders[i])->Pad >= 0) {
            ASSERT(ai.Unknown500);
            ASSERT(ai.Unknown7C);
            ai.Boarders[i]->func_00104FA8();
            tPartFlags flags;
            flags.func_001E9428();
            ai.Unknown500 = func_001E9718(&ai.Unknown124, ai.Boarders[i], 1, flags);
        }
    }
    ai.Unknown4F8 = 1;
    D_002795B8.func_00146DF0();
}
#endif

INCLUDE_ASM("ai/ai", func_001029F0__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::func_001029F0(cAI& ai)
{
    if (static_cast<unsigned int>(Unknown04 - 2) < 2) {
        func_00102908(ai);
    } else {
        D_002852F8.getGame()->Unknown38->stopAutoReplay();
    }
    Unknown04 = kEndRaceStep5;
}
#endif

INCLUDE_ASM("ai/ai", func_00102A48__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::func_00102A48(cAI& ai)
{
    D_002852F8.getGame()->Unknown38->stopAutoReplay();
    gGameData.func_00152DF8();
    gGameData.func_001543F0();
    D_002852F8.getGame()->func_00189730();
}
#endif

INCLUDE_ASM("ai/ai", func_00102AA0__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::func_00102AA0(cAI& ai)
{
    if (static_cast<unsigned int>(Unknown04 - 2) < 2) {
        func_00102908(ai);
    } else {
        D_002852F8.getGame()->Unknown38->stopAutoReplay();
    }
    Unknown04 = kEndRaceStep4;
}
#endif

INCLUDE_ASM("ai/ai", func_00102AF8__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::func_00102AF8(cAI& ai)
{
    Unknown04 = kEndRaceStep6;
    D_002852F8.getGame()->Unknown38->stopAutoReplay();
    stopScript(gameCamera());
    gGameData.func_00154518();
    if (raceSettings(gGameData).Unknown3F8 == 4) {
        D_002852F8.getGame()->func_00189730();
    } else {
        D_002852F8.getGame()->Unknown44 = 1;
    }
}
#endif

INCLUDE_ASM("ai/ai", OnGainState__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
// 86.8%: checked against the assembly; the behaviour is the same; registers, and the choice of the result is
// branched where ours uses a conditional move.
void cEndRaceHandler::OnGainState(cAI& ai)
{
    func_00103DB8(ai);
    D_002852F8.getGame()->func_00189438();
    D_002852F8.getGame()->func_00103700();
    D_002C56E8->func_00207088(9);
    gGameData.func_00155D30();
    Unknown08 = 0;
    tRaceSettingsAll& settings = raceSettings(gGameData);
    if (ai.Unknown7C == 1) {
        int mode = settings.Race.Mode;
        if (static_cast<unsigned int>(mode - 2) < 4) {
            int result = 3;
            if (mode == 3 || mode == 5) {
                result = func_00159328(reinterpret_cast<int*>(&settings)[0x49C / 4], settings.Race.Track);
            } else {
                for (int i = 0; i < settings.Race.Count; i++) {
                    if (settings.Race.Riders[settings.Results.Places[i]].Pad >= 0) {
                        result = func_00159388(i);
                        break;
                    }
                }
            }
            if (result == 3) {
                Unknown08 = 2;
            } else {
                Unknown08 = gGameData.isLastCourse() ? 3 : 1;
            }
            if (static_cast<unsigned int>(mode - 2) < 2 && result != 0) {
                Unknown08 = 0;
            }
            if (mode == 4 && func_00154078(&gGameData) != 3 && result != 3) {
                Unknown08 = 0;
            }
        }
    }
    D_002852F8.getGame()->Unknown30->func_001A32C8(0, -1);
    D_002852F8.getGame()->Unknown30->func_001A32C8(7, -1);
    if (D_0027C330 >= 0) {
        D_002852F8.getGame()->Unknown30->showOverlay(2, -1);
    } else {
        int found = 0;
        for (int i = 0; i < D_002C4694; i++) {
            if (static_cast<unsigned int>(D_0027E9A8[i].Unknown04 - 6) >= 3) {
                found++;
            }
        }
        if (found) {
            D_002852F8.getGame()->Unknown30->showOverlay(0xD, -1);
        } else {
            D_002852F8.getGame()->Unknown30->showOverlay(1, -1);
        }
    }
    if (Unknown08 == 0) {
        Unknown04 = kEndRaceStep0;
        return;
    }
    {
        cBxCamera* camera = gameCamera();
        camera->func_0015DA00("EndRaceLoad");
    }
    for (int i = 0; i < ai.Unknown88; i++) {
        if (riderSettings(ai.Boarders[i])->Pad >= 0) {
            ASSERT(ai.Unknown500);
            ASSERT(ai.Unknown7C);
            ai.Boarders[i]->func_00107BC8(1);
            ai.Boarders[i]->func_00104FA8();
            tPartFlags flags;
            flags.func_001E9448();
            ai.Unknown500 = func_001E9718(&ai.Unknown124, ai.Boarders[i], 1, flags);
        } else {
            ai.Boarders[i]->func_00107BC8(0);
        }
    }
    ai.Unknown4F8 = 1;
    func_00147440(&D_002795B8);
    if (Unknown08 == 2) {
        D_002C56E8->ASYNCSYS_QueueLoad("|data\\audio\\losecharsp.bnk", 5, ai.Unknown504, 0x41000);
    } else if (Unknown08 == 1) {
        D_002C56E8->ASYNCSYS_QueueLoad("|data\\audio\\wincharsp.bnk", 5, ai.Unknown504, 0x41000);
    }
    Unknown04 = kEndRaceStep1;
}
#endif

INCLUDE_ASM("ai/ai", OnUpdate__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
// 98.4%: differing rows checked against the assembly; the step is held in v1 where retail keeps it in s0, and
// loaded before the time.
void cEndRaceHandler::OnUpdate(cAI& ai)
{
    tEndRaceStep step = Unknown04;
    ai.Unknown08 += 1.0f / 60.0f;
    if (step == kEndRaceStep1) {
        ai.func_001014F0(0);
        if (!ai.Unknown4F8) {
            if (Unknown08 == 2) {
                {
                    cBxCamera* camera = gameCamera();
                    camera->func_0015DA00("EndRaceNeg");
                }
            } else if (Unknown08 == 3) {
                {
                    cBxCamera* camera = gameCamera();
                    camera->func_0015DA00("EndRaceBF");
                }
            } else {
                {
                    cBxCamera* camera = gameCamera();
                    camera->func_0015DA00("EndRacePos");
                }
            }
            Unknown04 = kEndRaceStep2;
            debug_printf("Free Memory: %d, Largest Chunk: %d\n", MEM_totalunused(), MEM_largestunused());
        }
    } else if (step == kEndRaceStep2) {
        ASSERT(!ai.Unknown4F8);
        if (!isScriptPlaying(gameCamera())) {
            Unknown04 = kEndRaceStep3;
            {
                cBxCamera* camera = gameCamera();
                camera->func_0015DA00("PostHiRes");
            }
        }
    } else if (step == kEndRaceStep4) {
        ai.func_001014F0(0);
        if (!ai.Unknown4F8) {
            cOverlayMan* overlays = D_002852F8.getGame()->Unknown30;
            overlays->func_001A32C8(1, -1);
            overlays->showOverlay(9, -1);
            reinterpret_cast<int*>(overlays->getReplayOverlay())[0x188 / 4] = 1;
            overlays->getReplayOverlay()->func_001E5608(1);
            stopScript(gameCamera());
            Unknown04 = kEndRaceStep0;
        }
    } else if (step == kEndRaceStep5) {
        ai.func_001014F0(0);
        if (!ai.Unknown4F8) {
            D_002852F8.getGame()->func_00189640();
        }
    } else if (step == kEndRaceStep0) {
        if (!D_002852F8.getGame()->Unknown38->AutoReplay) {
            for (int i = 0; i < ai.Unknown88; i++) {
                if (riderSettings(ai.Boarders[i])->Pad >= 0 && ai.Boarders[i]->hasReacted()) {
                    D_002852F8.getGame()->func_00103700();
                    D_002852F8.getGame()->Unknown38->startAutoReplay();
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
    D_002C56E8->BANK_UnLoad(5);
}
#endif

INCLUDE_ASM("ai/ai", update__6cPreAI);
#ifdef SKIP_ASM
void cPreAI::update()
{
    for (int i = 0; i < D_002852F8.getGame()->Unknown14->getNumRiders(); i++) {
        D_002852F8.getGame()->func_00189B78(i)->func_00105828();
    }
}
#endif

INCLUDE_ASM("ai/ai", update__7cPostAI);
#ifdef SKIP_ASM
void cPostAI::update()
{
    for (int i = 0; i < D_002852F8.getGame()->Unknown14->getNumRiders(); i++) {
        cBoarder* boarder = D_002852F8.getGame()->func_00189B78(i);
        boarder->func_001057D0();
        if (isRiderLoaded(boarder)) {
            boarder->func_00113180();
        }
        boarder->func_00110E58();
        boarder->Unknown42C = boarder->Unknown16C;
    }
    D_002852F8.getGame()->Unknown14->func_00102778();
}
#endif

INCLUDE_ASM("ai/ai", func_001032D0__7cPostAI);
#ifdef SKIP_ASM
// 93.8%: checked against the assembly; the behaviour is the same; retail tests the loaded flag twice in a row
// (bnez, beqz).
void cPostAI::func_001032D0()
{
    for (int i = 0; i < D_002852F8.getGame()->Unknown14->getNumRiders(); i++) {
        cBoarder* boarder = D_002852F8.getGame()->func_00189B78(i);
        if (isRiderLoaded(boarder)) {
            func_0014CB38(boarder->Unknown6CF4);
            if (boarder->Unknown6CF8) {
                func_0014CB38(boarder->Unknown6CF8);
            }
            boarder->func_00113180();
        }
        boarder->func_00110E58();
        boarder->Unknown42C = boarder->Unknown16C;
    }
    D_002852F8.getGame()->Unknown28->sortEdges();
    D_002852F8.getGame()->Unknown28->sortPairs();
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

INCLUDE_ASM("ai/ai", func_00103530__3cAI);
#ifdef SKIP_ASM
int cAI::func_00103530()
{
    return NoSortIndex++;
}
#endif

INCLUDE_ASM("ai/ai", func_00103548__3cAI);
#ifdef SKIP_ASM
int cAI::func_00103548()
{
    return SortIndex++;
}
#endif

INCLUDE_ASM("ai/ai", func_00103560__3cAI);
#ifdef SKIP_ASM
int cAI::func_00103560()
{
    return Unknown7C + Unknown84;
}
#endif

INCLUDE_ASM("ai/ai", func_00103570__3cAI);
#ifdef SKIP_ASM
int cAI::func_00103570()
{
    return Unknown88 - Unknown84;
}
#endif

INCLUDE_ASM("ai/ai", getNumPadPlayers__3cAI);
#ifdef SKIP_ASM
int cAI::getNumPadPlayers()
{
    return Unknown88 - (Unknown80 + Unknown84);
}
#endif

INCLUDE_ASM("ai/ai", func_00103598__3cAI);
#ifdef SKIP_ASM
float cAI::func_00103598()
{
    return Unknown08;
}
#endif

INCLUDE_ASM("ai/ai", func_001035A0__3cAI);
#ifdef SKIP_ASM
int cAI::func_001035A0()
{
    return Tick;
}
#endif

INCLUDE_ASM("ai/ai", func_001035A8__3cAI);
#ifdef SKIP_ASM
const char* cAI::func_001035A8()
{
    return AIStateName;
}
#endif

INCLUDE_ASM("ai/ai", func_001035B0__3cAI);
#ifdef SKIP_ASM
tAIState cAI::func_001035B0()
{
    return CurrentAIState;
}
#endif

INCLUDE_ASM("ai/ai", __3cAIi);
#ifdef SKIP_ASM
cAI::cAI(int bucket) : cBxObjNode(bucket)
{
    Unknown124.func_001E94D0();
}
#endif

INCLUDE_ASM("ai/ai", _$_3cAI);
#ifdef SKIP_ASM
cAI::~cAI()
{
    func_001E9510(&Unknown124, 2);
}
#endif

INCLUDE_ASM("ai/ai", OnLoseState);
#ifdef SKIP_ASM
extern "C" void OnLoseState()
{
}
#endif

INCLUDE_ASM("ai/ai", func_001036F0__5cGame);
#ifdef SKIP_ASM
void cGame::func_001036F0()
{
    Unknown298 = Unknown294;
    divideScreen(this);
}
#endif

INCLUDE_ASM("ai/ai", func_00103700__5cGame);
#ifdef SKIP_ASM
void cGame::func_00103700()
{
    Unknown298 = 1;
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
