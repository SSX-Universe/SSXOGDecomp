#include "common.h"
#include "bx/appman.h"
#include "ai/ai.h"
#include "ai/trickname.h"
#include "main/game.h"
#include "replay/replay.h"
#include "sound/bxaudio.h"
#include "sound/bxspeech.h"

int getShowoffMedal(int value, int track); // main/raceprogress

// The riders' and the announcer's speech: the events the speech library takes, and the members of cBXAudio that
// send them. The unit's bounds: it starts after the copies of operator delete that end the file before it
// (0x1EF768 and 0x1EF7D0) and ends with its static initialiser (0x1F2A20) and one tail inline (0x1F2A78); its
// name is in the assertions of 0x1F28D0 and 0x1F2978. The event functions at its start (0x1EF968-0x1F0B28) may
// be a generated C file of their own: nothing marks a file's end between them and the code that calls them.
//
// SSX Tricky's speech (_Unknown/tu_002307F0) is another implementation: nothing here was ported from it.

// The event functions take their values by address, as generated C code does; they keep C names here.
extern "C" {
int addFrontEndLineEvent(int* lists, int* lines, int* languages);
int addTrickNameEvent(int* spins, int* starts, int* flips, int* rodeos, int* reps, int grab, int special, int* orients);
int addLateGrabEvent(int grab);
int addSweetTakeoffEvent(int* p0, int* p1, int* p2);
int addLandEvent(int* p0, int* p1, int* p2, int* p3);
int addRepeatedTrickEvent();
int addUnknownTrickEvent();
int addLandingRemarkEvent(int* p0, int* p1, int* p2, int* sizes);
int addGoEvent();
int addRoundEvent(int* events, int* modes, int* rounds);
int addVenueIntroEvent(int* events, int* venues, int* modes);
int addHoleshotEvent();
int addPassEvent();
int addPositioningEvent(int* p0);
int addRideCloseEvent();
int addRideApproachEvent();
int addWipeoutEvent();
int addSlowEvent();
int addBigAirEvent();
int addComboTrickEvent();
int addBigComboTrickEvent();
int addTurboDenyEvent(int* lines);
int addCheckpointEvent();
int addCheckpointRecordEvent();
int addTenSecondsLeftEvent();
int addTimeUpEvent();
int addRecordTimeEvent(int* lines, int* languages);
int addRecordScoreEvent(int* lines, int* languages);
int addReplayEvent(int* languages);
int addRaceStatusEvent(int* places, int* languages);
int addAdvanceEvent(int* advances, int* places, int* languages);
int addLoseEvent(int* rounds, int* languages);
int addNextVenueEvent(int* venues, int* languages);
int addUnlockEvent(int* unlocks, int* languages);
int addExperienceEvent();
int addMedalRewardEvent(int* places, int* languages);
int addPositionEvent(int* places, int* players);
int addTurboUseEvent(int* lines);
int addSpeedBoostEvent(int* lines);
int addTrickBoostEvent(int* lines);
int addPassingEvent(int* p0, int* speakers);
int addPassedByEvent(int* speakers);
int addBumpedEvent(int* speakers);
int addHugeAirEvent(int* speakers);
int addSuccessfulTrickEvent(int* speakers);
int addObjectCollisionEvent(int* speakers);
int addPostWipeoutEvent(int* speakers);
int addSpinGruntEvent(int* speakers);
int addWarmUpEvent(int line, int* languages);
int func_001F0918(int* p0);
int func_001F0968(int* p0, int* p1);
int func_001F09C0(int* p0, int* p1);
int func_001F0A18(int* p0, int* p1, int* p2);
int func_001F0A80(int* p0);
int func_001F0AD0(int* p0, int* p1);
}

// The game's settings object (see sound/bxaudio.cpp). The track and the mode are reached through the object at 0x1278
// in most of this file's functions.
#include "main/gametable.h"
extern cGameData gGameData;

// A list the game keeps (unnamed): SayResultsScreen sends an event for each kind in it.
struct tSpeechUnknown27E9A8 {
    /* 0x0 */ int Unknown00;
    /* 0x4 */ unsigned int Unknown04; // the kind
    /* 0x8 */ int Unknown08;
};
extern tSpeechUnknown27E9A8 gNews[];
extern int gNumNews; // how many entries gNews has

// What the rider keeps at 0x394 (ai/boarderstate.h declares it as another type).
struct tSpeechRiderInfo {
    /* 0x00 */ char Unknown00[0x4C];
    /* 0x4C */ unsigned char Unknown4C; // which character the rider is
};

extern "C" {
void SetRoundBits(int* flags, int place, int track, int mode);
void SetRoundResultBits(int* flags, int place, int track, int mode);
void SetTrackBits(int* flags, int track);
void SetRankingBits(int* flags, int surface, int kind);
int getSpeakerRiderBit(cBoarder* rider);
int func_001F28D0(int value);
int func_001F2978(int value);
}
void bxLogPrint(const char* format, ...); // a print (unnamed)

// Descriptive name: the speech library's number for the game's language in SayLessonLine.
static inline int getSpeechLanguage()
{
    int id;
    switch (gApplication.Language) {
    case 0:
    case 2:
    case 3:
        id = 1;
        break;
    default:
        id = 1;
        break;
    case 1:
        id = 4;
        break;
    }
    return id;
}

// Descriptive name: the game's replay. An inline: retail keeps the pointer apart from the game's, as a function's
// result is.
static inline cReplay* getReplay()
{
    cGame* game = gApplication.getGame();
    cReplay* replay = game->Replay;
    ASSERT(game != 0);
    return replay;
}

short getSpeechLanguageId();

INCLUDE_ASM("sound/bxspeech", addFrontEndLineEvent);
#ifdef SKIP_ASM
int addFrontEndLineEvent(int* lists, int* lines, int* languages)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_FrontEndLine;
    event.Data[1] = *lists;
    event.Data[2] = *lines;
    event.Data[3] = *languages;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", getSpeechLanguageId__Fv);
#ifdef SKIP_ASM
// The speech library's number for the game's language (4 for the fourth, else 1).
short getSpeechLanguageId()
{
    switch (gApplication.Language) {
    case 0:
        return 1;
    case 2:
        return 1;
    case 3:
        return 4;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/bxspeech", SayFrontEndLine__8cBXAudioii);
#ifdef SKIP_ASM
// Sends event 0 with a value, a channel as a bit and the language, then plays what the speech library chose.
void cBXAudio::SayFrontEndLine(int value, int channel)
{
    int mask = 1 << channel;
    int language = getSpeechLanguageId();
    addFrontEndLineEvent(&value, &mask, &language);
    SPEECH_Update();
}
#endif

INCLUDE_ASM("sound/bxspeech", sayDifficultyLine__FP8cBXAudioi);
#ifdef SKIP_ASM
void sayDifficultyLine(cBXAudio* unused, int line)
{
    gpBXAudio->SayFrontEndLine(0x100, line);
}
#endif

INCLUDE_ASM("sound/bxspeech", sayModeLine__FP8cBXAudioi);
#ifdef SKIP_ASM
void sayModeLine(cBXAudio* unused, int line)
{
    gpBXAudio->SayFrontEndLine(0x200, line);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EF960__Fv);
#ifdef SKIP_ASM
void func_001EF960()
{
}
#endif

INCLUDE_ASM("sound/bxspeech", addTrickNameEvent);
#ifdef SKIP_ASM
// Names a trick, by its parts: banks spins, flip, rodeomisty and grab. The last holds the special tricks too.
int addTrickNameEvent(int* spins, int* starts, int* flips, int* rodeos, int* reps, int grab, int special, int* orients)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_TrickName;
    event.Data[1] = *spins;
    event.Data[2] = *starts;
    event.Data[3] = *flips;
    event.Data[4] = *rodeos;
    event.Data[5] = *reps;
    event.Data[6] = grab;
    event.Data[7] = special;
    event.Data[8] = *orients;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addLateGrabEvent);
#ifdef SKIP_ASM
// Names a trick's second grab, right after the trick's own event.
int addLateGrabEvent(int grab)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_LateGrab;
    event.Data[1] = grab;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addSweetTakeoffEvent);
#ifdef SKIP_ASM
// A remark on a take-off (banks sweet and takeoff). Nothing calls it.
int addSweetTakeoffEvent(int* p0, int* p1, int* p2)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_SweetTakeoff;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addLandEvent);
#ifdef SKIP_ASM
// A remark on a landing (bank land), right after the event before it. Nothing calls it.
int addLandEvent(int* p0, int* p1, int* p2, int* p3)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Land;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    event.Data[4] = *p3;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addRepeatedTrickEvent);
#ifdef SKIP_ASM
// The same trick again: bank trick_repeat_resolve.
int addRepeatedTrickEvent()
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_RepeatedTrick;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addUnknownTrickEvent);
#ifdef SKIP_ASM
// A trick without a name: bank trick_unknown. Nothing calls it.
int addUnknownTrickEvent()
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_UnknownTrick;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addLandingRemarkEvent);
#ifdef SKIP_ASM
// The remarks of addLandEvent (bank land) by themselves.
int addLandingRemarkEvent(int* p0, int* p1, int* p2, int* sizes)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_LandingRemark;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    event.Data[4] = *sizes;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addGoEvent);
#ifdef SKIP_ASM
// Go! Nothing calls it: the next two begin with the same bank.
int addGoEvent()
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Go;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addRoundEvent);
#ifdef SKIP_ASM
// Go!, and which round starts: banks sfinal, ffinal and showoff.
int addRoundEvent(int* events, int* modes, int* rounds)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Round;
    event.Data[1] = *events;
    event.Data[2] = *modes;
    event.Data[3] = *rounds;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addVenueIntroEvent);
#ifdef SKIP_ASM
// Go!, and a word on the course: bank venueintro.
int addVenueIntroEvent(int* events, int* venues, int* modes)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_VenueIntro;
    event.Data[1] = *events;
    event.Data[2] = *venues;
    event.Data[3] = *modes;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addHoleshotEvent);
#ifdef SKIP_ASM
// The first out of the gate: bank holeshot, which the game's settings leave out. Nothing calls it.
int addHoleshotEvent()
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Holeshot;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addPassEvent);
#ifdef SKIP_ASM
// A rider passes: bank pass, which the settings leave out. Nothing calls it.
int addPassEvent()
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Pass;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addPositioningEvent);
#ifdef SKIP_ASM
// Bank positioning, which doesn't look at the value. Nothing calls it.
int addPositioningEvent(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Positioning;
    event.Data[1] = *p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addRideCloseEvent);
#ifdef SKIP_ASM
// Another rider is close: bank rideclose.
int addRideCloseEvent()
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_RideClose;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addRideApproachEvent);
#ifdef SKIP_ASM
// Another rider comes nearer: bank rideaproach (its spelling). Nothing calls it.
int addRideApproachEvent()
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_RideApproach;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addWipeoutEvent);
#ifdef SKIP_ASM
// The rider falls: bank wipeout.
int addWipeoutEvent()
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Wipeout;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addSlowEvent);
#ifdef SKIP_ASM
// The rider is slow: bank slow. Nothing calls it.
int addSlowEvent()
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Slow;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addBigAirEvent);
#ifdef SKIP_ASM
// A high jump: bank big_air, which the settings leave out. Nothing calls it.
int addBigAirEvent()
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_BigAir;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addComboTrickEvent);
#ifdef SKIP_ASM
// Bank combo_trick, which the settings leave out. Nothing calls it.
int addComboTrickEvent()
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_ComboTrick;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addBigComboTrickEvent);
#ifdef SKIP_ASM
// Bank big_combo_trick, which the settings leave out. Nothing calls it.
int addBigComboTrickEvent()
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_BigComboTrick;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addTurboDenyEvent);
#ifdef SKIP_ASM
// No boost left: the second half of bank turbo.
int addTurboDenyEvent(int* lines)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_TurboDeny;
    event.Data[1] = *lines;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addCheckpointEvent);
#ifdef SKIP_ASM
// Bank checkpoint.
int addCheckpointEvent()
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Checkpoint;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addCheckpointRecordEvent);
#ifdef SKIP_ASM
// The best time to a checkpoint: bank checkpointrecord, which the settings leave out. Nothing calls it.
int addCheckpointRecordEvent()
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_CheckpointRecord;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addTenSecondsLeftEvent);
#ifdef SKIP_ASM
// Bank time_running_out.
int addTenSecondsLeftEvent()
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_TimeRunningOut;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addTimeUpEvent);
#ifdef SKIP_ASM
// Bank time_run_out.
int addTimeUpEvent()
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_TimeRunOut;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addRecordTimeEvent);
#ifdef SKIP_ASM
// A course's best time: bank recordtime. Nothing calls it.
int addRecordTimeEvent(int* lines, int* languages)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_RecordTime;
    event.Data[1] = *lines;
    event.Data[2] = *languages;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addRecordScoreEvent);
#ifdef SKIP_ASM
// A course's best score: bank recordscore. Nothing calls it.
int addRecordScoreEvent(int* lines, int* languages)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_RecordScore;
    event.Data[1] = *lines;
    event.Data[2] = *languages;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addReplayEvent);
#ifdef SKIP_ASM
// A replay starts: bank replay. Nothing calls it.
int addReplayEvent(int* languages)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Replay;
    event.Data[1] = *languages;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addRaceStatusEvent);
#ifdef SKIP_ASM
// How the race stands: bank racestatus. Nothing calls it.
int addRaceStatusEvent(int* places, int* languages)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_RaceStatus;
    event.Data[1] = *places;
    event.Data[2] = *languages;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addAdvanceEvent);
#ifdef SKIP_ASM
// The player goes on to the next round: bank advance.
int addAdvanceEvent(int* advances, int* places, int* languages)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Advance;
    event.Data[1] = *advances;
    event.Data[2] = *places;
    event.Data[3] = *languages;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addLoseEvent);
#ifdef SKIP_ASM
// The player is out: bank lose.
int addLoseEvent(int* rounds, int* languages)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Lose;
    event.Data[1] = *rounds;
    event.Data[2] = *languages;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addNextVenueEvent);
#ifdef SKIP_ASM
// Names a course that has opened: bank nextvenue.
int addNextVenueEvent(int* venues, int* languages)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_NextVenue;
    event.Data[1] = *venues;
    event.Data[2] = *languages;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addUnlockEvent);
#ifdef SKIP_ASM
// Something has opened: bank unlock.
int addUnlockEvent(int* unlocks, int* languages)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Unlock;
    event.Data[1] = *unlocks;
    event.Data[2] = *languages;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addExperienceEvent);
#ifdef SKIP_ASM
// Bank experience. Nothing calls it.
int addExperienceEvent()
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Experience;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addMedalRewardEvent);
#ifdef SKIP_ASM
// The medal won: bank metalreward (its spelling).
int addMedalRewardEvent(int* places, int* languages)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_MedalReward;
    event.Data[1] = *places;
    event.Data[2] = *languages;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addPositionEvent);
#ifdef SKIP_ASM
// The rider's new place: bank position, after a word on which player it is (bank pickbaorder, its spelling).
int addPositionEvent(int* places, int* players)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Position;
    event.Data[1] = *places;
    event.Data[2] = *players;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addTurboUseEvent);
#ifdef SKIP_ASM
// The rider boosts: the first half of bank turbo.
int addTurboUseEvent(int* lines)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_TurboUse;
    event.Data[1] = *lines;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addSpeedBoostEvent);
#ifdef SKIP_ASM
// A speed boost picked up: bank boost_icon.
int addSpeedBoostEvent(int* lines)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_SpeedBoost;
    event.Data[1] = *lines;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addTrickBoostEvent);
#ifdef SKIP_ASM
// A trick boost picked up: bank boost_icon.
int addTrickBoostEvent(int* lines)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_TrickBoost;
    event.Data[1] = *lines;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addPassingEvent);
#ifdef SKIP_ASM
// The rider passes another: bank 1B. Nothing calls it.
int addPassingEvent(int* p0, int* speakers)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Passing;
    event.Data[1] = *p0;
    event.Data[2] = *speakers;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addPassedByEvent);
#ifdef SKIP_ASM
// The rider is passed: bank 2B. Nothing calls it.
int addPassedByEvent(int* speakers)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_PassedBy;
    event.Data[1] = *speakers;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addBumpedEvent);
#ifdef SKIP_ASM
// Bank 3B.
int addBumpedEvent(int* speakers)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Bump;
    event.Data[1] = *speakers;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addHugeAirEvent);
#ifdef SKIP_ASM
// Bank 4B.
int addHugeAirEvent(int* speakers)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_HugeAir;
    event.Data[1] = *speakers;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addSuccessfulTrickEvent);
#ifdef SKIP_ASM
// Bank 5B.
int addSuccessfulTrickEvent(int* speakers)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_SuccessfulTrick;
    event.Data[1] = *speakers;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addObjectCollisionEvent);
#ifdef SKIP_ASM
// Bank 6B.
int addObjectCollisionEvent(int* speakers)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_ObjectCollision;
    event.Data[1] = *speakers;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addPostWipeoutEvent);
#ifdef SKIP_ASM
// Bank 7B.
int addPostWipeoutEvent(int* speakers)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_PostWipeout;
    event.Data[1] = *speakers;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addSpinGruntEvent);
#ifdef SKIP_ASM
// The rider's grunt as he spins: the bank isn't in the settings. Nothing calls it.
int addSpinGruntEvent(int* speakers)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_SpinGrunt;
    event.Data[1] = *speakers;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addWarmUpEvent);
#ifdef SKIP_ASM
// A line of the lessons: bank warm_up.
int addWarmUpEvent(int line, int* languages)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_WarmUp;
    event.Data[1] = line;
    event.Data[2] = *languages;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0918);
#ifdef SKIP_ASM
// The six events of the circuit's speech (failure, hints, intro, lesson, pass and time-up in the settings, all left
// out): it isn't on the disc, so which is which isn't known. Nothing calls them.
int func_001F0918(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Circuit0;
    event.Data[1] = *p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0968);
#ifdef SKIP_ASM
int func_001F0968(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Circuit1;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F09C0);
#ifdef SKIP_ASM
int func_001F09C0(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Circuit2;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0A18);
#ifdef SKIP_ASM
int func_001F0A18(int* p0, int* p1, int* p2)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Circuit3;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0A80);
#ifdef SKIP_ASM
int func_001F0A80(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Circuit4;
    event.Data[1] = *p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0AD0);
#ifdef SKIP_ASM
int func_001F0AD0(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = kSpeechEvent_Circuit5;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    return iSPCH_AddEvent(&event);
}
#endif

// Descriptive name: sets event to the part of bank grab that names a grab, or leaves it. Macros, as retail assigns
// the caller's variable directly: an inline function's result gets a register of its own.
#define TRICK_SPEECH_GRAB(id, event) \
    switch (id) { \
    case kGrab_None: \
        break; \
    case kGrab_Combo: \
        event = kSpeechGrab_Combo; \
        break; \
    case kGrab_CanadianBacon: \
    case kGrab_CanadianBackBacon: \
        event = kSpeechGrab_CanadianBacon; \
        break; \
    case kGrab_ChickenSalad: \
    case kGrab_RubberChickenSalad: \
        event = kSpeechGrab_ChickenSalad; \
        break; \
    case kGrab_Crail: \
    case kGrab_HolyCrail: \
        event = kSpeechGrab_Crail; \
        break; \
    case kGrab_Cross: \
    case kGrab_CrossTheRoad: \
        event = kSpeechGrab_Cross; \
        break; \
    case kGrab_Experimental: \
    case kGrab_UnethicalExperimental: \
        event = kSpeechGrab_Experimental; \
        break; \
    case kGrab_FlyingSquirrel: \
    case kGrab_SkinnedFlyingSquirrel: \
        event = kSpeechGrab_FlyingSquirrel; \
        break; \
    case kGrab_Iguana: \
    case kGrab_IguanaKabob: \
        event = kSpeechGrab_Iguana; \
        break; \
    case kGrab_Indy: \
    case kGrab_SinfulIndy: \
        event = kSpeechGrab_Indy; \
        break; \
    case kGrab_Japan: \
    case kGrab_MadeInJapan: \
        event = kSpeechGrab_Japan; \
        break; \
    case kGrab_Lein: \
    case kGrab_MeanLein: \
        event = kSpeechGrab_Lein; \
        break; \
    case kGrab_Melancholy: \
    case kGrab_GleefulMelancholy: \
        event = kSpeechGrab_Melancholy; \
        break; \
    case kGrab_Method: \
    case kGrab_MethodMadness: \
        event = kSpeechGrab_Method; \
        break; \
    case kGrab_Mute: \
    case kGrab_Mutation: \
        event = kSpeechGrab_Mute; \
        break; \
    case kGrab_Nosegrab: \
    case kGrab_Nosebleed: \
        event = kSpeechGrab_Nosegrab; \
        break; \
    case kGrab_Nuclear: \
    case kGrab_NuclearReactor: \
        event = kSpeechGrab_Nuclear; \
        break; \
    case kGrab_RoastBeef: \
    case kGrab_RoastBeefJerky: \
        event = kSpeechGrab_RoastBeef; \
        break; \
    case kGrab_Rocket: \
    case kGrab_RocketBooster: \
        event = kSpeechGrab_Rocket; \
        break; \
    case kGrab_Seatbelt: \
    case kGrab_BuckledSeatbelt: \
        event = kSpeechGrab_Seatbelt; \
        break; \
    case kGrab_Skunk: \
    case kGrab_FunkySkunk: \
        event = kSpeechGrab_Skunk; \
        break; \
    case kGrab_Slob: \
    case kGrab_TotalSlob: \
        event = kSpeechGrab_Slob; \
        break; \
    case kGrab_Spaghetti: \
    case kGrab_MeatballedSpaghetti: \
        event = kSpeechGrab_Spaghetti; \
        break; \
    case kGrab_Stiffy: \
    case kGrab_IffyStiffy: \
        event = kSpeechGrab_Stiffy; \
        break; \
    case kGrab_Stalefish: \
    case kGrab_FiletOStalefish: \
        event = kSpeechGrab_Stalefish; \
        break; \
    case kGrab_Stalemaskey: \
    case kGrab_FreshStalemaskey: \
        event = kSpeechGrab_Stalemaskey; \
        break; \
    case kGrab_SwissCheese: \
    case kGrab_RipeSwissCheese: \
        event = kSpeechGrab_SwissCheese; \
        break; \
    case kGrab_Tailgrab: \
    case kGrab_TailWag: \
        event = kSpeechGrab_Tailgrab; \
        break; \
    }

// Descriptive name: the same for a special trick, by its place in gStrTrickNameSpecial (-1 for none).
#define TRICK_SPEECH_SPECIAL(id, event) \
    switch (id) { \
    case 0: \
        event = -1; \
        break; \
    case 1: \
        event = 0x67; \
        break; \
    case 2: \
        event = 0x69; \
        break; \
    case 3: \
        event = 0x6A; \
        break; \
    case 4: \
        event = 0x6B; \
        break; \
    case 5: \
        event = 0x6C; \
        break; \
    case 6: \
        event = 0x48; \
        break; \
    case 7: \
        event = 0x44; \
        break; \
    case 8: \
        event = 0x45; \
        break; \
    case 9: \
        event = 0x3A; \
        break; \
    case 10: \
        event = 0x46; \
        break; \
    case 11: \
        event = 0x49; \
        break; \
    case 12: \
        event = 0x24; \
        break; \
    case 13: \
        event = 0x3B; \
        break; \
    case 14: \
        event = 0x25; \
        break; \
    case 15: \
        event = 0x34; \
        break; \
    case 16: \
        event = 0x26; \
        break; \
    case 17: \
        event = 0x28; \
        break; \
    case 18: \
        event = 0x3C; \
        break; \
    case 19: \
        event = 0x2F; \
        break; \
    case 20: \
        event = 0x41; \
        break; \
    case 21: \
        event = 0x35; \
        break; \
    case 22: \
        event = 0x36; \
        break; \
    case 23: \
        event = 0x42; \
        break; \
    case 24: \
        event = 0x40; \
        break; \
    case 25: \
        event = 0x47; \
        break; \
    case 26: \
        event = 0x4E; \
        break; \
    case 27: \
        event = 0x4D; \
        break; \
    case 28: \
        event = 0x4C; \
        break; \
    case 29: \
        event = 0x4B; \
        break; \
    case 30: \
        event = 0x2A; \
        break; \
    case 31: \
        event = 0x27; \
        break; \
    case 32: \
        event = 0x4F; \
        break; \
    case 33: \
        event = 0x37; \
        break; \
    case 34: \
        event = 0x38; \
        break; \
    case 35: \
        event = 0x31; \
        break; \
    case 36: \
        event = 0x2E; \
        break; \
    case 37: \
        event = 0x30; \
        break; \
    case 38: \
        event = 0x3D; \
        break; \
    case 39: \
        event = 0x3F; \
        break; \
    case 40: \
        event = 0x3E; \
        break; \
    case 41: \
        event = 0x4A; \
        break; \
    case 42: \
        event = 0x43; \
        break; \
    case 43: \
        event = 0x29; \
        break; \
    case 44: \
        event = 0x6F; \
        break; \
    case 45: \
        event = 0x70; \
        break; \
    case 46: \
        event = 0x71; \
        break; \
    case 47: \
        event = 0x72; \
        break; \
    case 48: \
        event = 0x73; \
        break; \
    case 49: \
        event = 0x74; \
        break; \
    case 50: \
        event = 0x75; \
        break; \
    case 51: \
        event = 0x76; \
        break; \
    case 52: \
        event = 0x77; \
        break; \
    case 53: \
        event = 0x78; \
        break; \
    case 54: \
        event = 0x79; \
        break; \
    case 55: \
        event = 0x7A; \
        break; \
    case 56: \
        event = 0x7B; \
        break; \
    case 57: \
        event = 0x7C; \
        break; \
    case 58: \
        event = 0x7D; \
        break; \
    case 59: \
        event = 0x7E; \
        break; \
    case 60: \
        event = 0x7F; \
        break; \
    case 61: \
        event = 0x80; \
        break; \
    case 62: \
        event = 0x81; \
        break; \
    case 63: \
        event = 0x82; \
        break; \
    case 64: \
        event = 0x83; \
        break; \
    case 65: \
        event = 0x84; \
        break; \
    case 66: \
        event = 0x85; \
        break; \
    case 67: \
        event = 0x86; \
        break; \
    case 68: \
        event = 0x87; \
        break; \
    case 69: \
        event = 0x88; \
        break; \
    case 70: \
        event = 0x89; \
        break; \
    case 71: \
        event = 0x8A; \
        break; \
    case 72: \
        event = 0x8B; \
        break; \
    case 73: \
        event = 0x8C; \
        break; \
    case 74: \
        event = 0x8D; \
        break; \
    case 75: \
        event = 0x8E; \
        break; \
    case 76: \
        event = 0x8F; \
        break; \
    case 77: \
        event = 0x90; \
        break; \
    case 78: \
        event = 0x91; \
        break; \
    case 79: \
        event = 0x92; \
        break; \
    case 80: \
        event = 0x93; \
        break; \
    case 81: \
        event = 0x94; \
        break; \
    case 82: \
        event = 0x95; \
        break; \
    case 83: \
        event = 0x96; \
        break; \
    case 84: \
        event = 0x97; \
        break; \
    case 85: \
        event = 0x98; \
        break; \
    case 86: \
        event = 0x99; \
        break; \
    case 87: \
        event = 0x9A; \
        break; \
    case 88: \
        event = 0x9B; \
        break; \
    case 89: \
        event = 0x9C; \
        break; \
    case 90: \
        event = 0x9D; \
        break; \
    case 91: \
        event = 0x9E; \
        break; \
    case 92: \
        event = -1; \
        break; \
    }


INCLUDE_ASM("sound/bxspeech", SayTrick__8cBXAudioPC13tTrickNameDefi);
#ifdef SKIP_ASM
// The announcer on a landed trick: a remark on the landing, then the trick's name, unless one has been said since the
// last allowTrickSpeech, and the name of its second grab.
void cBXAudio::SayTrick(const tTrickNameDef* trick, int points)
{
    cReplay* replay = getReplay();
    ASSERT(replay);
    if (replay != 0 && replay->AutoReplay != 0) {
        return;
    }
    if (Unknown8BB3C == 0) {
        return;
    }
    if (gApplication.getGame()->AI->CurrentAIState == AIS_EndRace) {
        return;
    }
    int p0 = 4;
    int p1 = 2;
    int p2 = 2;
    int sizes;
    if (points < 0xABE) {
        sizes = 1;
    } else {
        sizes = 2;
    }
    addLandingRemarkEvent(&p0, &p1, &p2, &sizes);
    if (NumTrickNamesSaid != 0) {
        return;
    }

    int grab = -1;
    int orients = 0;
    int special = -1;
    int spins = 0;
    int starts = 0;
    int flips = 0;
    int rodeos = 0;
    int reps = 0;
    switch (trick->takeoff) {
    case kTakeoff_None:
        starts = 2;
        break;
    case kTakeoff_Switch:
        starts = 2;
        break;
    case kTakeoff_RailTo:
        starts = 1;
        break;
    case kTakeoff_RailToSwitch:
        starts = 1;
        break;
    }
    if (trick->railSpin || trick->rail || trick->spin || trick->flip || trick->special || trick->grab) {
        switch (trick->orient) {
        case kOrient_FS:
            orients = 1;
            break;
        case kOrient_BS:
            orients = 2;
            break;
        case kOrient_None:
            break;
        }
        switch (trick->rail) {
        case 0:
            starts = 2;
            break;
        case 1:
            starts = 4;
            orients |= 4;
            break;
        case 2:
            starts = 1;
            orients |= 4;
            break;
        case 3:
            starts = 1;
            orients |= 4;
            break;
        case 4:
            starts = 1;
            orients |= 4;
            break;
        }
        switch (trick->spin) {
        case 0:
            spins = 1;
            break;
        case 1:
            spins = 2;
            break;
        case 2:
            spins = 4;
            break;
        case 3:
            spins = 8;
            break;
        case 4:
            spins = 0x10;
            break;
        case 5:
            spins = 0x20;
            break;
        case 6:
            spins = 0x40;
            break;
        case 7:
            spins = 0x80;
            break;
        case 8:
            spins = 0x100;
            break;
        case 9:
            spins = 0x200;
            break;
        case 10:
            spins = 0x400;
            break;
        }
        switch (trick->reps) {
        case 0:
            reps = 1;
            break;
        case 1:
            reps = 2;
            break;
        case 2:
            reps = 4;
            break;
        case 3:
            reps = 8;
            break;
        }
        switch (trick->flip) {
        case kFlip_None:
            break;
        case kFlip_Front:
            flips = 1;
            break;
        case kFlip_Back:
            flips = 2;
            break;
        case kFlip_Rodeo:
            rodeos = 1;
            break;
        case kFlip_Misty:
            rodeos = 2;
            break;
        }
        TRICK_SPEECH_GRAB(trick->grab, grab)
        TRICK_SPEECH_SPECIAL(trick->special, special)
        if (trick->special == kSpecial_Unnamed) {
            special = 0x3D; // as special trick 38
        }
        if (trick->postSpin) {
            switch (trick->postSpin) {
            case 0:
                spins = 1;
                break;
            case 1:
                spins = 2;
                break;
            case 2:
                spins = 4;
                break;
            case 3:
                spins = 8;
                break;
            case 4:
                spins = 0x10;
                break;
            case 5:
                spins = 0x20;
                break;
            case 6:
                spins = 0x40;
                break;
            case 7:
                spins = 0x80;
                break;
            case 8:
                spins = 0x100;
                break;
            case 9:
                spins = 0x200;
                break;
            case 10:
                spins = 0x400;
                break;
            }
        }
        Unknown8BB3C = addTrickNameEvent(&spins, &starts, &flips, &rodeos, &reps, grab, special, &orients);
        if (Unknown8BB3C != 0) {
            NumTrickNamesSaid++;
            if (trick->lateGrab) {
                grab = -1;
                TRICK_SPEECH_GRAB(trick->lateGrab, grab)
                if (grab == -1) {
                    TRICK_SPEECH_SPECIAL(trick->lateGrab, special) // retail does not use it
                }
                addLateGrabEvent(grab);
            }
        }
    }
    if (!trick->rail && !trick->monster) {
        PlayTrickLandedSound();
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SetRoundBits);
#ifdef SKIP_ASM
extern "C" void SetRoundBits(int* flags, int place, int track, int mode)
{
    switch (mode) {
    case 2:
    case 4:
        switch (place) {
        case 1:
            *flags = 2;
            break;
        case 2:
            *flags = 4;
            break;
        case 3:
            if (track == 6) {
                *flags = 0x10;
            } else {
                *flags = 8;
            }
            break;
        default:
            *flags = 0;
            break;
        }
        if (mode == 4) {
            *flags |= 0x200;
        }
        break;
    case 3:
    case 5:
        if (track == 3) {
            *flags = 0x40;
        } else {
            *flags = 0x20;
        }
        if (mode == 5) {
            *flags |= 0x400;
        }
        break;
    default:
        *flags = 0;
        break;
    }
    *flags |= 1;
}
#endif

INCLUDE_ASM("sound/bxspeech", SetRoundResultBits);
#ifdef SKIP_ASM
extern "C" void SetRoundResultBits(int* flags, int place, int track, int mode)
{
    switch (mode) {
    case 4:
        switch (place) {
        case 1:
            *flags = 0x84;
            break;
        case 2:
            *flags = 0x88;
            break;
        case 3:
            *flags = 0;
            if (track == 4) {
                *flags = 0x10;
            } else if (track != 6) {
                *flags = 0x100;
            }
            break;
        default:
            *flags = 0;
            break;
        }
        break;
    case 5:
        *flags = 0;
        if (track == 4) {
            *flags = 0x40;
        } else if (track != 3) {
            *flags = 0x120;
        }
        break;
    default:
        *flags = 0;
        return;
    }
    *flags |= 0x400;
}
#endif

INCLUDE_ASM("sound/bxspeech", SetTrackBits);
#ifdef SKIP_ASM
extern "C" void SetTrackBits(int* flags, int track)
{
    switch (track) {
    case 0:
        *flags = 1;
        break;
    case 1:
        *flags = 4;
        break;
    case 3:
        *flags = 0x40;
        break;
    case 4:
        *flags = 0x10;
        break;
    case 5:
        *flags = 2;
        break;
    case 6:
        *flags = 0x20;
        break;
    case 8:
        *flags = 8;
        break;
    case 9:
        *flags = 0x80;
        break;
    default:
        *flags = 0;
        break;
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayCombo__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::SayCombo()
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        int a = 0;
        int b = 0;
        int c = 0;
        int d = 0;
        int e = 0;
        int f = 0;
        addTrickNameEvent(&a, &b, &c, &d, &e, 0x1E, -1, &f);
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayRepeatedTrick__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::SayRepeatedTrick()
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        addRepeatedTrickEvent();
        PlayTrickLandedSound();
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayEventStart__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::SayEventStart()
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        int flags;
        int modeFlags;
        int trackFlags;
        int extra;
        switch (gGameData.Roster.Mode) {
        case 2:
            modeFlags = 2;
            extra = 1;
            break;
        case 3:
            modeFlags = 2;
            extra = 2;
            break;
        case 4:
            modeFlags = 4;
            extra = 1;
            break;
        case 5:
            modeFlags = 4;
            extra = 2;
            break;
        default:
            modeFlags = 0;
            extra = 0;
            break;
        }
        modeFlags |= 1;
        switch (gGameData.Roster.Track) {
        case 0:
            trackFlags = 1;
            break;
        case 5:
            trackFlags = 2;
            break;
        case 1:
            trackFlags = 4;
            break;
        case 8:
            trackFlags = 8;
            break;
        case 4:
            trackFlags = 0x10;
            break;
        case 6:
            trackFlags = 0x20;
            break;
        case 3:
            trackFlags = 0x40;
            break;
        case 9:
            trackFlags = 0x80;
            break;
        default:
            trackFlags = 0;
            break;
        }
        int place = getCircuitRound(&gGameData);
        SetRoundBits(&flags, place, gGameData.Roster.getTrack(), gGameData.Roster.getMode());
        if (flags & 2) {
            addVenueIntroEvent(&modeFlags, &trackFlags, &extra);
        } else {
            addRoundEvent(&modeFlags, &extra, &flags);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SetRankingBits);
#ifdef SKIP_ASM
extern "C" void SetRankingBits(int* flags, int surface, int kind)
{
    int next = surface + 1;
    switch (kind) {
    case 0:
        *flags = 1;
        if (next == 6) {
            *flags = 0x101;
        }
        *flags |= 0x400000;
        break;
    case 1:
        *flags = 2;
        if (next == 1) {
            *flags = 0x22;
        }
        *flags |= 0x400000;
        break;
    case 2:
        *flags = 0x400004;
        break;
    case 3:
        *flags = 8;
        break;
    case 4:
        *flags = 0x2000;
        break;
    case 5:
        *flags = 0x4010;
        if (next == 1) {
            *flags = 0x4090;
        }
        break;
    default:
        *flags = 0;
        break;
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayRankingChange__8cBXAudioP8cBoarderii);
#ifdef SKIP_ASM
// Descriptive names (inlines of the original: each looks the game up again and asserts it): the number of views and the
// rider a view follows.
static inline int getNumViews()
{
    cGame* game = gApplication.getGame();
    ASSERT(game);
    return game->NumViews;
}
static inline cBoarder* getViewedRider(int view)
{
    cGame* game = gApplication.getGame();
    cBoarder* rider = game->Views[view].Boarder;
    ASSERT(game);
    return rider;
}
void cBXAudio::SayRankingChange(cBoarder* rider, int surface, int kind)
{
    if (getReplay() == 0 || getReplay()->AutoReplay == 0) {
        cGame* game = gApplication.getGame();
        if (game->AI->getNumRiders() >= 2 && rider->Driver == kDriver_Player) {
            // The two terms matter: the join of their branches makes the compiler look the game up again.
            ASSERT(rider && rider->Driver);
            int flags;
            int player = 0;
            if (getNumViews() >= 2) {
                if (getViewedRider(0) == rider) {
                    player = 1;
                } else if (getViewedRider(1) == rider) {
                    player = 2;
                }
            }
            SetRankingBits(&flags, surface, kind);
            addPositionEvent(&flags, &player);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayPunch__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayPunch(cBoarder* rider)
{
    cReplay* replay = getReplay();
    if (replay != 0 && replay->AutoReplay != 0) {
        return;
    }
    if (rider->Driver == kDriver_Player && rider == GetFocusRider()) {
        addRideCloseEvent();
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F1AF8__Fv);
#ifdef SKIP_ASM
cReplay* func_001F1AF8()
{
    return gApplication.Game->Replay;
}
#endif

INCLUDE_ASM("sound/bxspeech", SayWipeout__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayWipeout(cBoarder* rider)
{
    cReplay* replay = getReplay();
    if (replay != 0 && replay->AutoReplay != 0) {
        return;
    }
    if (rider->Driver == kDriver_Player && rider == GetFocusRider()) {
        addWipeoutEvent();
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayTurboUse__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayTurboUse(cBoarder* rider)
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        int value = 1;
        addTurboUseEvent(&value);
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayTurboDeny__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::SayTurboDeny()
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        int value = 2;
        addTurboDenyEvent(&value);
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SaySpeedBoost__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SaySpeedBoost(cBoarder* rider)
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        if (rider->Driver == kDriver_Player) {
            SFX_Begin(1, 0x73);
            OPTS_VolControl(&SFXVolume);
            SFX_End();
            int value = 2;
            addSpeedBoostEvent(&value);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayTrickBoost__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayTrickBoost(cBoarder* rider)
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        if (rider->Driver == kDriver_Player) {
            SFX_Begin(1, 0x72);
            OPTS_VolControl(&SFXVolume);
            SFX_End();
            int value = 1;
            addTrickBoostEvent(&value);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayCheckpoint__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::SayCheckpoint()
{
    cReplay* replay = getReplay();
    if (replay != 0 && replay->AutoReplay != 0) {
        return;
    }
    if (gGameData.Roster.Mode == kGameModePracticeShowoff || gGameData.Roster.Mode == kGameModeCircuitShowoff) {
        addCheckpointEvent();
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayTenSecondsLeft__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::SayTenSecondsLeft()
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        addTenSecondsLeftEvent();
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayTimeUp__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::SayTimeUp()
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        addTimeUpEvent();
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F2108__Fv);
#ifdef SKIP_ASM
cReplay* func_001F2108()
{
    return gApplication.Game->Replay;
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F2118__Fv);
#ifdef SKIP_ASM
cReplay* func_001F2118()
{
    return gApplication.Game->Replay;
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F2128__Fv);
#ifdef SKIP_ASM
cReplay* func_001F2128()
{
    return gApplication.Game->Replay;
}
#endif

INCLUDE_ASM("sound/bxspeech", getAnnouncerLanguageId__Fv);
#ifdef SKIP_ASM
// The speech library's number for the game's language in the announcer's events (2 for the fourth, else 1).
int getAnnouncerLanguageId()
{
    switch (gApplication.Language) {
    case 0:
        return 1;
    case 2:
        return 1;
    case 3:
        return 2;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/bxspeech", SayResultsScreen__8cBXAudio);
#ifdef SKIP_ASM
// Descriptive name. An inline: retail forms the object's address and then the part's.
static inline tRaceRoster& getCourse(cGameData& data)
{
    return data.Roster;
}

void cBXAudio::SayResultsScreen()
{
    cReplay* replay = getReplay();
    if (replay == 0 || replay->AutoReplay == 0) {
        int language = getAnnouncerLanguageId();
        int mode = getCourse(gGameData).getMode();
        switch (mode) {
        case 4:
        case 5: {
            int surface = GetFocusRider()->RaceRanking;
            if (mode == 5) {
                if (GetFocusRider()->FinishTime > 0.0f) {
                    switch (getShowoffMedal(gGameData.getResults()->Records[0].Score, getCourse(gGameData).getTrack())) {
                    case 0:
                        surface = 0;
                        break;
                    case 1:
                        surface = 1;
                        break;
                    case 2:
                        surface = 2;
                        break;
                    default:
                        surface = 5;
                        break;
                    }
                } else {
                    surface = 5;
                }
            }
            int surfaceFlags;
            int flags;
            int otherFlags;
            SetRankingBits(&surfaceFlags, surface, surface);
            SetRoundBits(&flags, getCircuitRound(&gGameData), getCourse(gGameData).getTrack(),
                         getCourse(gGameData).getMode());
            SetRoundResultBits(&otherFlags, getCircuitRound(&gGameData), getCourse(gGameData).getTrack(),
                               getCourse(gGameData).getMode());
            if (flags & 0x78) {
                addMedalRewardEvent(&surfaceFlags, &language);
                SPEECH_Play(0);
                tSpeechUnknown27E9A8* news = gNews;
                int count = gNumNews;
                for (int i = 0; i < count; i++) {
                    int found = 0;
                    for (int j = 0; j < i; j++) {
                        unsigned int kind = (news + i)->Unknown04;
                        unsigned int other = news[j].Unknown04;
                        if (kind == other) {
                            found = 1;
                        }
                        if (kind < 3 && other < 3) {
                            found = 1;
                        }
                    }
                    if (!found) {
                        int event;
                        switch (news[i].Unknown04) {
                        case 0:
                        case 1:
                        case 2:
                            event = 8;
                            addUnlockEvent(&event, &language);
                            int trackFlags;
                            SetTrackBits(&trackFlags, news[i].Unknown08);
                            addNextVenueEvent(&trackFlags, &language);
                            break;
                        case 3:
                            event = 0x10;
                            addUnlockEvent(&event, &language);
                            break;
                        case 4:
                            event = 2;
                            addUnlockEvent(&event, &language);
                            break;
                        case 5:
                            event = 4;
                            addUnlockEvent(&event, &language);
                            break;
                        case 6:
                        case 7:
                            break;
                        }
                        SPEECH_Play(0);
                    }
                }
            }
            if (surface >= 3) {
                addLoseEvent(&flags, &language);
            } else {
                addAdvanceEvent(&otherFlags, &surfaceFlags, &language);
            }
            SPEECH_Play(0);
            break;
        }
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", getSpeakerRiderBit);
#ifdef SKIP_ASM
extern "C" int getSpeakerRiderBit(cBoarder* rider)
{
    switch (reinterpret_cast<tSpeechRiderInfo*>(rider->Entry)->Unknown4C) {
    case 5:
        return 0x10;
    case 2:
        return 0x20;
    case 8:
        return 0x40;
    case 7:
        return 1;
    case 1:
        return 2;
    case 4:
        return 8;
    case 3:
        return 0x80;
    case 6:
        return 4;
    }
    return 0x100;
}
#endif

INCLUDE_ASM("sound/bxspeech", SayBumped__8cBXAudioP8cBoarderf);
#ifdef SKIP_ASM
void cBXAudio::SayBumped(cBoarder* rider, float force)
{
    if (rider->FinishTime < 0 && SPEECH_IsReady(1)) {
        int who = getSpeakerRiderBit(rider);
        if (CameraInRange(rider->Position, 20.0f)) {
            bxLogPrint("Boarder: %d in range. force = %f\n", who, force);
            SPEECH_SetPosition(1, static_cast<const t4vect*>(&rider->Position));
            addBumpedEvent(&who);
            SPEECH_Play(1);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayLift__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayLift(cBoarder* rider)
{
    if (rider->FinishTime < 0 && SPEECH_IsReady(1)) {
        int who = getSpeakerRiderBit(rider);
        if (CameraInRange(rider->Position, 20.0f)) {
            SPEECH_SetPosition(1, static_cast<const t4vect*>(&rider->Position));
            addHugeAirEvent(&who);
            SPEECH_Play(1);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayCelebration__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayCelebration(cBoarder* rider)
{
    if (rider->FinishTime < 0 && SPEECH_IsReady(1)) {
        int who = getSpeakerRiderBit(rider);
        if (CameraInRange(rider->Position, 20.0f)) {
            SPEECH_SetPosition(1, static_cast<const t4vect*>(&rider->Position));
            addSuccessfulTrickEvent(&who);
            SPEECH_Play(1);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayCollision__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayCollision(cBoarder* rider)
{
    if (rider->FinishTime < 0 && SPEECH_IsReady(1)) {
        int who = getSpeakerRiderBit(rider);
        if (CameraInRange(rider->Position, 20.0f)) {
            SPEECH_SetPosition(1, static_cast<const t4vect*>(&rider->Position));
            addObjectCollisionEvent(&who);
            SPEECH_Play(1);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayHurt__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::SayHurt(cBoarder* rider)
{
    if (rider->FinishTime < 0 && SPEECH_IsReady(1)) {
        int who = getSpeakerRiderBit(rider);
        if (CameraInRange(rider->Position, 8.0f)) {
            SPEECH_SetPosition(1, static_cast<const t4vect*>(&rider->Position));
            addPostWipeoutEvent(&who);
            SPEECH_Play(1);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxspeech", SayLessonLine__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::SayLessonLine(int speaker)
{
    int language = getSpeechLanguage();
    ASSERT(this);
    SPEECH_SetPosition(1, 0);
    addWarmUpEvent(speaker, &language);
    SPEECH_Play(1);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F28D0);
#ifdef SKIP_ASM
extern "C" int func_001F28D0(int value)
{
    switch (value) {
    case 0:
        return 1;
    case 1:
        return 2;
    case 2:
        return 4;
    case 3:
        return 0x20;
    }
    SoundSys->Unknown_2(0, "0", "source/sound/bxspeech.cpp", 0x4F1);
    return 0;
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F2978);
#ifdef SKIP_ASM
extern "C" int func_001F2978(int value)
{
    switch (value) {
    case 0:
        return 1;
    case 1:
        return 2;
    case 2:
        return 4;
    case 3:
        return 8;
    }
    SoundSys->Unknown_2(0, "0", "source/sound/bxspeech.cpp", 0x4FF);
    return 0;
}
#endif

INCLUDE_ASM("sound/bxspeech", _GLOBAL_$I$addFrontEndLineEvent);
#ifdef SKIP_ASM
// Emitted for the statics of ui/overlaycolours.h (as sound/bxaudio's is: splat leaves the address of the third
// as raw numbers in retail's listing, which the checker can't pair with OverlayYellow).
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("sound/bxspeech", func_001F2A78);
#ifdef SKIP_ASM
// An empty variadic function.
extern "C" void func_001F2A78(const char* format, ...)
{
}
#endif
