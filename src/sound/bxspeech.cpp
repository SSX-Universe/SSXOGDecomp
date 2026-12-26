#include "common.h"
#include "bx/appman.h"
#include "ai/ai.h"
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
int addFrontEndLineEvent(int* p0, int* p1, int* p2);
int addTrickNameEvent(int* p0, int* p1, int* p2, int* p3, int* p4, int p5, int p6, int* p7);
int addLateGrabEvent(int p0);
int addSweetTakeoffEvent(int* p0, int* p1, int* p2);
int addLandEvent(int* p0, int* p1, int* p2, int* p3);
int addRepeatedTrickEvent();
int func_001EFB68();
int addTrickRemarkEvent(int* p0, int* p1, int* p2, int* p3);
int addGoEvent();
int addRoundEvent(int* p0, int* p1, int* p2);
int addFirstRoundEvent(int* p0, int* p1, int* p2);
int func_001EFD38();
int addPassEvent();
int addPositioningEvent(int* p0);
int addPunchEvent();
int func_001EFE60();
int addWipeoutEvent();
int addSlowEvent();
int func_001EFF38();
int func_001EFF80();
int func_001EFFC8();
int addTurboDenyEvent(int* p0);
int addCheckpointEvent();
int addCheckpointRecordEvent();
int addTenSecondsLeftEvent();
int addTimeUpEvent();
int func_001F0180(int* p0, int* p1);
int func_001F01D8(int* p0, int* p1);
int func_001F0230(int* p0);
int func_001F0280(int* p0, int* p1);
int addMedalResultEvent(int* p0, int* p1, int* p2);
int addNoMedalResultEvent(int* p0, int* p1);
int addUnlockedTrackEvent(int* p0, int* p1);
int addUnlockedEvent(int* p0, int* p1);
int func_001F0448();
int addRankingResultEvent(int* p0, int* p1);
int addRankingEvent(int* p0, int* p1);
int addTurboUseEvent(int* p0);
int addSpeedBoostEvent(int* p0);
int addTrickBoostEvent(int* p0);
int func_001F0630(int* p0, int* p1);
int func_001F0688(int* p0);
int addBumpedEvent(int* p0);
int addLiftEvent(int* p0);
int addCelebrationEvent(int* p0);
int addCollisionEvent(int* p0);
int addHurtEvent(int* p0);
int func_001F0868(int* p0);
int addLessonLineEvent(int p0, int* p1);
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
int addFrontEndLineEvent(int* p0, int* p1, int* p2)
{
    tSpeechEvent event;
    event.Data[0] = 0;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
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
int addTrickNameEvent(int* p0, int* p1, int* p2, int* p3, int* p4, int p5, int p6, int* p7)
{
    tSpeechEvent event;
    event.Data[0] = 0xF;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    event.Data[4] = *p3;
    event.Data[5] = *p4;
    event.Data[6] = p5;
    event.Data[7] = p6;
    event.Data[8] = *p7;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addLateGrabEvent);
#ifdef SKIP_ASM
int addLateGrabEvent(int p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x10;
    event.Data[1] = p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addSweetTakeoffEvent);
#ifdef SKIP_ASM
int addSweetTakeoffEvent(int* p0, int* p1, int* p2)
{
    tSpeechEvent event;
    event.Data[0] = 0x12;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addLandEvent);
#ifdef SKIP_ASM
int addLandEvent(int* p0, int* p1, int* p2, int* p3)
{
    tSpeechEvent event;
    event.Data[0] = 0x13;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    event.Data[4] = *p3;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addRepeatedTrickEvent);
#ifdef SKIP_ASM
int addRepeatedTrickEvent()
{
    tSpeechEvent event;
    event.Data[0] = 0x1A;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFB68);
#ifdef SKIP_ASM
int func_001EFB68()
{
    tSpeechEvent event;
    event.Data[0] = 0x1B;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addTrickRemarkEvent);
#ifdef SKIP_ASM
int addTrickRemarkEvent(int* p0, int* p1, int* p2, int* p3)
{
    tSpeechEvent event;
    event.Data[0] = 0x1C;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    event.Data[4] = *p3;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addGoEvent);
#ifdef SKIP_ASM
int addGoEvent()
{
    tSpeechEvent event;
    event.Data[0] = 0x1E;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addRoundEvent);
#ifdef SKIP_ASM
int addRoundEvent(int* p0, int* p1, int* p2)
{
    tSpeechEvent event;
    event.Data[0] = 0x1F;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addFirstRoundEvent);
#ifdef SKIP_ASM
int addFirstRoundEvent(int* p0, int* p1, int* p2)
{
    tSpeechEvent event;
    event.Data[0] = 0x20;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFD38);
#ifdef SKIP_ASM
int func_001EFD38()
{
    tSpeechEvent event;
    event.Data[0] = 0x21;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addPassEvent);
#ifdef SKIP_ASM
int addPassEvent()
{
    tSpeechEvent event;
    event.Data[0] = 0x2A;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addPositioningEvent);
#ifdef SKIP_ASM
int addPositioningEvent(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x2B;
    event.Data[1] = *p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addPunchEvent);
#ifdef SKIP_ASM
int addPunchEvent()
{
    tSpeechEvent event;
    event.Data[0] = 0x2C;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFE60);
#ifdef SKIP_ASM
int func_001EFE60()
{
    tSpeechEvent event;
    event.Data[0] = 0x2D;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addWipeoutEvent);
#ifdef SKIP_ASM
int addWipeoutEvent()
{
    tSpeechEvent event;
    event.Data[0] = 0x2E;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addSlowEvent);
#ifdef SKIP_ASM
int addSlowEvent()
{
    tSpeechEvent event;
    event.Data[0] = 0x2F;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFF38);
#ifdef SKIP_ASM
int func_001EFF38()
{
    tSpeechEvent event;
    event.Data[0] = 0x30;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFF80);
#ifdef SKIP_ASM
int func_001EFF80()
{
    tSpeechEvent event;
    event.Data[0] = 0x31;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001EFFC8);
#ifdef SKIP_ASM
int func_001EFFC8()
{
    tSpeechEvent event;
    event.Data[0] = 0x32;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addTurboDenyEvent);
#ifdef SKIP_ASM
int addTurboDenyEvent(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x33;
    event.Data[1] = *p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addCheckpointEvent);
#ifdef SKIP_ASM
int addCheckpointEvent()
{
    tSpeechEvent event;
    event.Data[0] = 0x34;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addCheckpointRecordEvent);
#ifdef SKIP_ASM
int addCheckpointRecordEvent()
{
    tSpeechEvent event;
    event.Data[0] = 0x35;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addTenSecondsLeftEvent);
#ifdef SKIP_ASM
int addTenSecondsLeftEvent()
{
    tSpeechEvent event;
    event.Data[0] = 0x36;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addTimeUpEvent);
#ifdef SKIP_ASM
int addTimeUpEvent()
{
    tSpeechEvent event;
    event.Data[0] = 0x37;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0180);
#ifdef SKIP_ASM
int func_001F0180(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x38;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F01D8);
#ifdef SKIP_ASM
int func_001F01D8(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x39;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0230);
#ifdef SKIP_ASM
int func_001F0230(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x3A;
    event.Data[1] = *p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0280);
#ifdef SKIP_ASM
int func_001F0280(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x3B;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addMedalResultEvent);
#ifdef SKIP_ASM
int addMedalResultEvent(int* p0, int* p1, int* p2)
{
    tSpeechEvent event;
    event.Data[0] = 0x3D;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    event.Data[3] = *p2;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addNoMedalResultEvent);
#ifdef SKIP_ASM
int addNoMedalResultEvent(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x3E;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addUnlockedTrackEvent);
#ifdef SKIP_ASM
int addUnlockedTrackEvent(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x3F;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addUnlockedEvent);
#ifdef SKIP_ASM
int addUnlockedEvent(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x40;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0448);
#ifdef SKIP_ASM
int func_001F0448()
{
    tSpeechEvent event;
    event.Data[0] = 0x41;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addRankingResultEvent);
#ifdef SKIP_ASM
int addRankingResultEvent(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x43;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addRankingEvent);
#ifdef SKIP_ASM
int addRankingEvent(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x44;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addTurboUseEvent);
#ifdef SKIP_ASM
int addTurboUseEvent(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x46;
    event.Data[1] = *p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addSpeedBoostEvent);
#ifdef SKIP_ASM
int addSpeedBoostEvent(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x47;
    event.Data[1] = *p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addTrickBoostEvent);
#ifdef SKIP_ASM
int addTrickBoostEvent(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x48;
    event.Data[1] = *p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0630);
#ifdef SKIP_ASM
int func_001F0630(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x6000;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0688);
#ifdef SKIP_ASM
int func_001F0688(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6001;
    event.Data[1] = *p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addBumpedEvent);
#ifdef SKIP_ASM
int addBumpedEvent(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6002;
    event.Data[1] = *p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addLiftEvent);
#ifdef SKIP_ASM
int addLiftEvent(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6003;
    event.Data[1] = *p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addCelebrationEvent);
#ifdef SKIP_ASM
int addCelebrationEvent(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6004;
    event.Data[1] = *p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addCollisionEvent);
#ifdef SKIP_ASM
int addCollisionEvent(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6005;
    event.Data[1] = *p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addHurtEvent);
#ifdef SKIP_ASM
int addHurtEvent(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6006;
    event.Data[1] = *p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0868);
#ifdef SKIP_ASM
int func_001F0868(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x6008;
    event.Data[1] = *p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", addLessonLineEvent);
#ifdef SKIP_ASM
int addLessonLineEvent(int p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x6009;
    event.Data[1] = p0;
    event.Data[2] = *p1;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0918);
#ifdef SKIP_ASM
int func_001F0918(int* p0)
{
    tSpeechEvent event;
    event.Data[0] = 0x8000;
    event.Data[1] = *p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0968);
#ifdef SKIP_ASM
int func_001F0968(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x8001;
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
    event.Data[0] = 0x8002;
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
    event.Data[0] = 0x8003;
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
    event.Data[0] = 0x8004;
    event.Data[1] = *p0;
    return iSPCH_AddEvent(&event);
}
#endif

INCLUDE_ASM("sound/bxspeech", func_001F0AD0);
#ifdef SKIP_ASM
int func_001F0AD0(int* p0, int* p1)
{
    tSpeechEvent event;
    event.Data[0] = 0x8005;
    event.Data[1] = *p0;
    event.Data[2] = *p1;
    return iSPCH_AddEvent(&event);
}
#endif

// What SayTrick is told about a rider's trick (unnamed): three numbers in the first word's bytes and two words
// of flags.
struct tSpeechTrick {
    union {
        unsigned char Unknown00[4];
        unsigned int Unknown00Flags;
    };
    /* 0x4 */ unsigned int Unknown04;
};

// What the AI manager keeps at 0x24 (ai/ai.h does not declare it yet).
struct tSpeechAIManager {
    /* 0x00 */ char Unknown00[0x24];
    /* 0x24 */ int Unknown24;
};

// Descriptive name: sets event to the announcer's number for a trick's second byte, or leaves it. Macros, as retail
// assigns the caller's variable directly: an inline function's result gets a register of its own.
#define TRICK_EVENT_A(id, event) \
    switch (id) { \
    case 0: \
        break; \
    case 53: \
        event = 0x1E; \
        break; \
    case 1: \
    case 2: \
        event = 0xF; \
        break; \
    case 3: \
    case 4: \
        event = 0x15; \
        break; \
    case 5: \
    case 6: \
        event = 0x10; \
        break; \
    case 7: \
    case 8: \
        event = 0x2C; \
        break; \
    case 9: \
    case 10: \
        event = 0x19; \
        break; \
    case 11: \
    case 12: \
        event = 7; \
        break; \
    case 13: \
    case 14: \
        event = 0x11; \
        break; \
    case 15: \
    case 16: \
        event = 4; \
        break; \
    case 17: \
    case 18: \
        event = 0xA; \
        break; \
    case 19: \
    case 20: \
        event = 0x12; \
        break; \
    case 21: \
    case 22: \
        event = 0x13; \
        break; \
    case 23: \
    case 24: \
        event = 5; \
        break; \
    case 25: \
    case 26: \
        event = 3; \
        break; \
    case 27: \
    case 28: \
        event = 1; \
        break; \
    case 29: \
    case 30: \
        event = 0x16; \
        break; \
    case 31: \
    case 32: \
        event = 0x17; \
        break; \
    case 33: \
    case 34: \
        event = 0xB; \
        break; \
    case 35: \
    case 36: \
        event = 9; \
        break; \
    case 37: \
    case 38: \
        event = 0x68; \
        break; \
    case 39: \
    case 40: \
        event = 0xC; \
        break; \
    case 41: \
    case 42: \
        event = 0x18; \
        break; \
    case 43: \
    case 44: \
        event = 8; \
        break; \
    case 45: \
    case 46: \
        event = 6; \
        break; \
    case 47: \
    case 48: \
        event = 0x14; \
        break; \
    case 49: \
    case 50: \
        event = 0xE; \
        break; \
    case 51: \
    case 52: \
        event = 2; \
        break; \
    }

// Descriptive name: the same for its first byte.
#define TRICK_EVENT_B(id, event) \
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


INCLUDE_ASM("sound/bxspeech", SayTrick__8cBXAudioP12tSpeechTricki);
#ifdef SKIP_ASM
// 99.6%: checked against the assembly; only the two registers of the read of NumTrickNamesSaid are swapped; agrees
// with retail when run (200 trials, 47% covered).
void cBXAudio::SayTrick(tSpeechTrick* trick, int points)
{
    cReplay* replay = getReplay();
    ASSERT(replay);
    if (replay != 0 && replay->AutoReplay != 0) {
        return;
    }
    if (Unknown8BB3C == 0) {
        return;
    }
    if (reinterpret_cast<tSpeechAIManager*>(gApplication.getGame()->AI)->Unknown24 == 5) {
        return;
    }
    int a = 4;
    int b = 2;
    int c = 2;
    int d;
    if (points < 0xABE) {
        d = 1;
    } else {
        d = 2;
    }
    addTrickRemarkEvent(&a, &b, &c, &d);
    if (NumTrickNamesSaid != 0) {
        return;
    }

    int first = -1;
    int e5 = 0;
    int second = -1;
    int e0 = 0;
    int e1 = 0;
    int e2 = 0;
    int e3 = 0;
    int e4 = 0;
    switch ((trick->Unknown04 >> 16) & 0xF) {
    case 0:
        e1 = 2;
        break;
    case 1:
        e1 = 2;
        break;
    case 2:
        e1 = 1;
        break;
    case 3:
        e1 = 1;
        break;
    }
    if ((trick->Unknown04 & 0xF0F0) || (trick->Unknown00Flags & 0x0F000000) || (trick->Unknown04 & 0xF00) || (trick->Unknown00Flags & 0xFFFF)) {
        switch ((trick->Unknown04 >> 27) & 7) {
        case 1:
            e5 = 1;
            break;
        case 2:
            e5 = 2;
            break;
        case 0:
            break;
        }
        switch ((trick->Unknown04 >> 12) & 0xF) {
        case 0:
            e1 = 2;
            break;
        case 1:
            e1 = 4;
            e5 |= 4;
            break;
        case 2:
            e1 = 1;
            e5 |= 4;
            break;
        case 3:
            e1 = 1;
            e5 |= 4;
            break;
        case 4:
            e1 = 1;
            e5 |= 4;
            break;
        }
        switch ((trick->Unknown00Flags >> 24) & 0xF) {
        case 0:
            e0 = 1;
            break;
        case 1:
            e0 = 2;
            break;
        case 2:
            e0 = 4;
            break;
        case 3:
            e0 = 8;
            break;
        case 4:
            e0 = 0x10;
            break;
        case 5:
            e0 = 0x20;
            break;
        case 6:
            e0 = 0x40;
            break;
        case 7:
            e0 = 0x80;
            break;
        case 8:
            e0 = 0x100;
            break;
        case 9:
            e0 = 0x200;
            break;
        case 10:
            e0 = 0x400;
            break;
        }
        switch ((trick->Unknown04 >> 24) & 7) {
        case 0:
            e4 = 1;
            break;
        case 1:
            e4 = 2;
            break;
        case 2:
            e4 = 4;
            break;
        case 3:
            e4 = 8;
            break;
        }
        switch ((trick->Unknown04 >> 8) & 0xF) {
        case 0:
            break;
        case 1:
            e2 = 1;
            break;
        case 2:
            e2 = 2;
            break;
        case 3:
            e3 = 1;
            break;
        case 4:
            e3 = 2;
            break;
        }
        TRICK_EVENT_A(trick->Unknown00[1], first)
        TRICK_EVENT_B(trick->Unknown00[0], second)
        if (trick->Unknown00[0] == 0x5C) {
            second = 0x3D;
        }
        if (trick->Unknown00Flags & 0xF0000000) {
            switch (trick->Unknown00Flags >> 28) {
            case 0:
                e0 = 1;
                break;
            case 1:
                e0 = 2;
                break;
            case 2:
                e0 = 4;
                break;
            case 3:
                e0 = 8;
                break;
            case 4:
                e0 = 0x10;
                break;
            case 5:
                e0 = 0x20;
                break;
            case 6:
                e0 = 0x40;
                break;
            case 7:
                e0 = 0x80;
                break;
            case 8:
                e0 = 0x100;
                break;
            case 9:
                e0 = 0x200;
                break;
            case 10:
                e0 = 0x400;
                break;
            }
        }
        Unknown8BB3C = addTrickNameEvent(&e0, &e1, &e2, &e3, &e4, first, second, &e5);
        if (Unknown8BB3C != 0) {
            NumTrickNamesSaid++;
            if (trick->Unknown00[2] != 0) {
                first = -1;
                TRICK_EVENT_A(trick->Unknown00[2], first)
                if (first == -1) {
                    TRICK_EVENT_B(trick->Unknown00[2], second) // retail does not use it
                }
                addLateGrabEvent(first);
            }
        }
    }
    if (!(trick->Unknown04 & 0xF00F)) {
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

INCLUDE_ASM("sound/bxspeech", func_001F1698__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_001F1698()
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
            addFirstRoundEvent(&modeFlags, &trackFlags, &extra);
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
            addRankingEvent(&flags, &player);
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
        addPunchEvent();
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
                addRankingResultEvent(&surfaceFlags, &language);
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
                            addUnlockedEvent(&event, &language);
                            int trackFlags;
                            SetTrackBits(&trackFlags, news[i].Unknown08);
                            addUnlockedTrackEvent(&trackFlags, &language);
                            break;
                        case 3:
                            event = 0x10;
                            addUnlockedEvent(&event, &language);
                            break;
                        case 4:
                            event = 2;
                            addUnlockedEvent(&event, &language);
                            break;
                        case 5:
                            event = 4;
                            addUnlockedEvent(&event, &language);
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
                addNoMedalResultEvent(&flags, &language);
            } else {
                addMedalResultEvent(&otherFlags, &surfaceFlags, &language);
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
            addLiftEvent(&who);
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
            addCelebrationEvent(&who);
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
            addCollisionEvent(&who);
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
            addHurtEvent(&who);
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
    addLessonLineEvent(speaker, &language);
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
