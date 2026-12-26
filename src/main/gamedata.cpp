// Descriptive file name (SSX Tricky's). This game's table is gGameData; its code is Tricky's tu_00161720,
// main/gamedata and tu_00166840 in one file. The layout is this game's (main/gametable.h).
#include "common.h"
#ifdef SKIP_ASM
#include "main/gametable.h"
#include "ui/overlays.h"
#include "main/textids.h"
#include "ssort.h"
#include "memfill.h"
#include "sound/bxaudio.h"

// Descriptive names: when a tip is shown, by the player's rank and the mode.
enum tTipMask {
    kTip_LowRank = 0x1,
    kTip_MiddleRank = 0x2,
    kTip_HighRank = 0x4,
    kTip_Race = 0x10,
    kTip_Showoff = 0x20,
    kTip_OtherMode = 0x40,
    kTip_AnyMode = kTip_Race | kTip_Showoff | kTip_OtherMode
};
struct tTip {
    /* 0x0 */ const unsigned short* Text;
    /* 0x4 */ int Mask; // of tTipMask
    /* 0x8 */ int Order; // the sort key, then whether the tip has been shown
};

struct tAudioVolumes {
    /* 0x00000 */ char Unknown00000[0x8B6D8];
    /* 0x8B6D8 */ float Volume[4];
};

extern tTip gTips[70];
extern cBXAudio* gpBXAudio;
extern "C" int sprintf(char* out, const char* format, ...);
tRecordEntry* addEntry(struct tRecordTable* part, int value, const struct tRecordEntry* source);
extern int D_002C4680;
extern "C" int MEM_checksum(const void* data, int size);
int libc__strlen(const char* text);
extern "C" char* libc__strcpy_newlib_(char* to, const char* from);
int compareTips(const tTip* first, const tTip* second);
extern "C" void qsort(void* base, int count, int size, int (*compare)(const void*, const void*));
#include "ai/ai.h"
#include "ai/boarder.h"
#include "bx/appman.h"
#include "main/game.h"
#include "replay/replay.h"
#include "bx/bxutil.h"
#include "realmem.h"
#include "string.h"
#include "bxassert.h"
#include "ui/overlaycolours.h"

class cTextTable;
const unsigned short* LOCALE_getstr(cTextTable* table, int id); // the text of a string id

extern int gCheatUnlockAll; // a flag that unlocks everything
extern tBool gMaxStats;

cGameData gGameData;

static inline const unsigned short* getText(int id)
{
    return LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), id);
}

static inline const unsigned short* getTextOf(cApplication* app, int id)
{
    return LOCALE_getstr(static_cast<cTextTable*>(app->TextTable), id);
}

#endif

INCLUDE_ASM("main/gamedata", compareTips__FPC4tTipT0);
#ifdef SKIP_ASM
// The order of two of the tips, as a sort wants it.
int compareTips(const tTip* first, const tTip* second)
{
    return first->Order - second->Order;
}
#endif

INCLUDE_ASM("main/gamedata", __9cGameData);
#ifdef SKIP_ASM
// Empty: init sets the table up.
cGameData::cGameData()
{
}
#endif

INCLUDE_ASM("main/gamedata", _$_9cGameData);
#ifdef SKIP_ASM
cGameData::~cGameData()
{
}
#endif

INCLUDE_ASM("main/gamedata", init__9cGameData);
#ifdef SKIP_ASM
// Sets the table up as the game starts, before any save is loaded.
void cGameData::init()
{
    resetOptions();
    initStatPoints();
    NextModule = kNext_Start;
    EventKind = kEventKind_None;
    ReplayPad = 0;
}
#endif

INCLUDE_ASM("main/gamedata", shuffleTips__9cGameData);
#ifdef SKIP_ASM
// Fills the list of the loading screen's tips, sorts it by random numbers and marks all as not shown. The texts are the
// strings 0x1E8 to 0x22F.
#define SET_TIP(i, text, mask)                             \
    gTips[i].Text = getTextOf(&gApplication, text);        \
    gTips[i].Mask = mask;                                  \
    gTips[i].Order = BXrand()

void cGameData::shuffleTips()
{
    SET_TIP(0, 0x1EB, kTip_LowRank | kTip_AnyMode);
    SET_TIP(1, 0x1FB, kTip_LowRank | kTip_AnyMode);
    SET_TIP(2, 0x202, kTip_LowRank | kTip_AnyMode);
    SET_TIP(3, 0x1F6, kTip_LowRank | kTip_AnyMode);
    SET_TIP(4, 0x1FF, kTip_LowRank | kTip_AnyMode);
    SET_TIP(5, 0x206, kTip_LowRank | kTip_AnyMode);
    SET_TIP(6, 0x207, kTip_LowRank | kTip_AnyMode);
    SET_TIP(7, 0x208, kTip_LowRank | kTip_AnyMode);
    SET_TIP(8, 0x209, kTip_LowRank | kTip_AnyMode);
    SET_TIP(9, 0x20A, kTip_LowRank | kTip_AnyMode);
    SET_TIP(10, 0x20B, kTip_LowRank | kTip_AnyMode);
    SET_TIP(11, 0x20C, kTip_LowRank | kTip_AnyMode);
    SET_TIP(12, 0x20D, kTip_LowRank | kTip_AnyMode);
    SET_TIP(13, 0x20E, kTip_LowRank | kTip_AnyMode);
    SET_TIP(14, 0x20F, kTip_LowRank | kTip_AnyMode);
    SET_TIP(15, 0x210, kTip_LowRank | kTip_AnyMode);
    SET_TIP(16, 0x211, kTip_LowRank | kTip_AnyMode);
    SET_TIP(17, 0x212, kTip_LowRank | kTip_AnyMode);
    SET_TIP(18, 0x213, kTip_LowRank | kTip_AnyMode);
    SET_TIP(19, 0x214, kTip_LowRank | kTip_AnyMode);
    SET_TIP(20, 0x215, kTip_LowRank | kTip_AnyMode);
    SET_TIP(21, 0x216, kTip_LowRank | kTip_AnyMode);
    SET_TIP(22, 0x205, kTip_LowRank | kTip_AnyMode);
    SET_TIP(23, 0x1FD, kTip_LowRank | kTip_AnyMode);
    SET_TIP(24, 0x1FC, kTip_LowRank | kTip_AnyMode);
    SET_TIP(25, 0x1FA, kTip_LowRank | kTip_AnyMode);
    SET_TIP(26, 0x1F8, kTip_LowRank | kTip_AnyMode);
    SET_TIP(27, 0x217, kTip_LowRank | kTip_Showoff);
    SET_TIP(28, 0x1E8, kTip_LowRank | kTip_Showoff);
    SET_TIP(29, 0x21F, kTip_MiddleRank | kTip_AnyMode);
    SET_TIP(30, 0x1F5, kTip_MiddleRank | kTip_AnyMode);
    SET_TIP(31, 0x1F7, kTip_MiddleRank | kTip_AnyMode);
    SET_TIP(32, 0x218, kTip_MiddleRank | kTip_AnyMode);
    SET_TIP(33, 0x21A, kTip_MiddleRank | kTip_AnyMode);
    SET_TIP(34, 0x21B, kTip_MiddleRank | kTip_AnyMode);
    SET_TIP(35, 0x21C, kTip_MiddleRank | kTip_AnyMode);
    SET_TIP(36, 0x21D, kTip_MiddleRank | kTip_AnyMode);
    SET_TIP(37, 0x21E, kTip_MiddleRank | kTip_AnyMode);
    SET_TIP(38, 0x220, kTip_MiddleRank | kTip_Showoff);
    SET_TIP(39, 0x200, kTip_MiddleRank | kTip_Showoff);
    SET_TIP(40, 0x203, kTip_MiddleRank | kTip_Showoff);
    SET_TIP(41, 0x1F9, kTip_HighRank | kTip_AnyMode);
    SET_TIP(42, 0x1FE, kTip_HighRank | kTip_AnyMode);
    SET_TIP(43, 0x201, kTip_HighRank | kTip_AnyMode);
    SET_TIP(44, 0x204, kTip_HighRank | kTip_AnyMode);
    SET_TIP(45, 0x221, kTip_HighRank | kTip_AnyMode);
    SET_TIP(46, 0x222, kTip_HighRank | kTip_AnyMode);
    SET_TIP(47, 0x223, kTip_HighRank | kTip_AnyMode);
    SET_TIP(48, 0x224, kTip_HighRank | kTip_AnyMode);
    SET_TIP(49, 0x225, kTip_HighRank | kTip_AnyMode);
    SET_TIP(50, 0x226, kTip_HighRank | kTip_AnyMode);
    SET_TIP(51, 0x227, kTip_HighRank | kTip_AnyMode);
    SET_TIP(52, 0x228, kTip_HighRank | kTip_AnyMode);
    SET_TIP(53, 0x229, kTip_HighRank | kTip_AnyMode);
    SET_TIP(54, 0x22A, kTip_HighRank | kTip_AnyMode);
    SET_TIP(55, 0x22B, kTip_HighRank | kTip_AnyMode);
    SET_TIP(56, 0x22C, kTip_HighRank | kTip_AnyMode);
    SET_TIP(57, 0x22D, kTip_HighRank | kTip_AnyMode);
    SET_TIP(58, 0x22E, kTip_HighRank | kTip_AnyMode);
    SET_TIP(59, 0x22F, kTip_HighRank | kTip_AnyMode);
    SET_TIP(60, 0x1EC, kTip_HighRank | kTip_AnyMode);
    SET_TIP(61, 0x1ED, kTip_HighRank | kTip_AnyMode);
    SET_TIP(62, 0x1EE, kTip_HighRank | kTip_AnyMode);
    SET_TIP(63, 0x1EF, kTip_HighRank | kTip_AnyMode);
    SET_TIP(64, 0x1F0, kTip_HighRank | kTip_AnyMode);
    SET_TIP(65, 0x1F1, kTip_HighRank | kTip_AnyMode);
    SET_TIP(66, 0x1F2, kTip_HighRank | kTip_AnyMode);
    SET_TIP(67, 0x219, kTip_HighRank | kTip_AnyMode);
    SET_TIP(68, 0x1F3, kTip_HighRank | kTip_Race);
    SET_TIP(69, 0x1F4, kTip_HighRank | kTip_OtherMode);
    int* order = &gTips[69].Order;
    qsort(gTips, 70, sizeof(tTip),
                  reinterpret_cast<int (*)(const void*, const void*)>(compareTips));
    for (int i = 69; i >= 0; i--) {
        *order = 0;
        order -= 3;
    }
}
#endif

INCLUDE_ASM("main/gamedata", getNextTip__9cGameData);
#ifdef SKIP_ASM
// The next tip not shown yet for the first player's rank and the mode; starts again when all have been.
const unsigned short* cGameData::getNextTip()
{
    int level = 0;
    int group;
    if (Roster.Mode == kGameModePracticeRace || Roster.Mode == kGameModeCircuitRace) {
        group = kTip_Race;
    } else if (Roster.Mode == kGameModePracticeShowoff || Roster.Mode == kGameModeCircuitShowoff) {
        group = kTip_Showoff;
    } else {
        group = kTip_OtherMode;
    }
    int i;
    for (i = 0; i < 4; i++) {
        if (Slots[i].Index >= 0) {
            int rank = getRank(Slots[i].Index);
            if (rank >= kRank_Contender) {
                level = kTip_LowRank;
            } else if (rank >= kRank_Veteran) {
                level = kTip_MiddleRank;
            } else {
                level = kTip_HighRank;
            }
            break;
        }
    }
    i = 0;
    for (;;) {
        if (!gTips[i].Order && (gTips[i].Mask & level) && (gTips[i].Mask & group)) {
            gTips[i].Order = 1;
            return gTips[i].Text;
        }
        i++;
        if (i == 70) {
            for (i = 69; i >= 0; i--) {
                gTips[i].Order = 0;
            }
            i = 0;
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", clearAllNew__9cGameData);
#ifdef SKIP_ASM
// Leaves a race for the menus: the circuit starts again, and what was won in the race isn't new any more. In the
// circuit the rider's screen comes first when there are points to give.
void cGameData::clearAllNew()
{
    Circuit.restartHeats();
    NextModule = kNext_FrontEnd;
    if (Roster.Mode == kGameModeCircuitRace || Roster.Mode == kGameModeCircuitShowoff) {
        int i = 0;
        do {
            if (Slots[i].Index >= 0) {
                ASSERT(Slots[i].Career);
                if (Slots[i].Career->ScaledPoints > 0) {
                    NextModule = kNext_CharCustom;
                    initStatPoints();
                    break;
                }
            }
        } while (++i < 4);
    }
    for (int j = 0; j < 4; j++) {
        clearNew(j);
    }
}
#endif

INCLUDE_ASM("main/gamedata", isLastCourse__9cGameData);
#ifdef SKIP_ASM
// Whether the circuit's course is the last one.
int cGameData::isLastCourse()
{
    return Circuit.isLastCourse();
}
#endif

INCLUDE_ASM("main/gamedata", hasOpenedUntracked__9cGameData);
#ifdef SKIP_ASM
// Whether the last race opened Untracked.
int cGameData::hasOpenedUntracked()
{
    return Circuit.hasOpenedUntracked();
}
#endif

INCLUDE_ASM("main/gamedata", hasCareer__9cGameDatai);
#ifdef SKIP_ASM
// Whether a player has a rider whose progress is kept.
bool cGameData::hasCareer(int player)
{
    return Slots[findSlot(player)].Career != 0;
}
#endif

INCLUDE_ASM("main/gamedata", takeSoundOptions__9cGameData);
#ifdef SKIP_ASM
// Copies the volumes from the audio into the settings; returns whether there is something to save.
int cGameData::takeSoundOptions()
{
    tAudioVolumes* audio = reinterpret_cast<tAudioVolumes*>(gpBXAudio);
    if (audio->Volume[0] != MasterVolume) {
        MasterVolume = audio->Volume[0];
        HasUnsavedChanges = 1;
    }
    if (audio->Volume[1] != MusicVolume) {
        MusicVolume = audio->Volume[1];
        HasUnsavedChanges = 1;
    }
    if (audio->Volume[2] != SpeechVolume) {
        SpeechVolume = audio->Volume[2];
        HasUnsavedChanges = 1;
    }
    if (audio->Volume[3] != SFXVolume) {
        SFXVolume = audio->Volume[3];
        HasUnsavedChanges = 1;
    }
    return HasUnsavedChanges;
}
#endif

INCLUDE_ASM("main/gamedata", applyOptions__9cGameData);
#ifdef SKIP_ASM
// Gives the settings' volumes to the audio.
void cGameData::applyOptions()
{
    gpBXAudio->SetMasterVolume(MasterVolume);
    gpBXAudio->SetMusicVolume(MusicVolume);
    gpBXAudio->SetSpeechVolume(SpeechVolume);
    gpBXAudio->SetSFXVolume(SFXVolume);
    HasUnsavedChanges = 0;
    initStatPoints();
}
#endif

INCLUDE_ASM("main/gamedata", resetOptions__9cGameData);
#ifdef SKIP_ASM
// Puts the settings, the riders' progress and the records of all courses back to those of a new game.
void cGameData::resetOptions()
{
    MEM_fill(&OpenCourses, 0, 0x1274);
    IsMono = 0;
    Vibration1 = 1;
    Vibration2 = 1;
    IsMetric = 1;
    Widescreen = 0;
    SplitHorizontal = 0;
    Unknown0754 = 0;
    Unknown0758 = 0;
    AutoLoad = 1;
    HUDDetail = 0;
    Brightness = 0.5f;
    MaxBoarders = 6;
    AdvancedReplay = 0;
    for (int i = 0; i < 4; i++) {
        PadConfigs[i] = 0;
        sprintf(Names[i], "PLAYER%d", i + 1);
    }
    for (int j = 0; j < 4; j++) {
        Slots[j].Index = -1;
        Slots[j].LastIndex = -1;
        Slots[j].Record = 0;
        Slots[j].Career = 0;
        Slots[j].PadConfig = 0;
        Slots[j].Name = 0;
    }
    for (int k = 0; k < 8; k++) {
        resetProgress(k);
    }
    for (int c = 0; c < 11; c++) {
        Courses[c].Race.init(0, 1);
        Courses[c].Showoff.init(1, 0);
    }
    Courses[kVenueSnowdream].Race.Entries[0].Value = 12000;
    Courses[kVenueSnowdream].Showoff.Entries[0].Value = 100000;
    strcpy(Courses[kVenueSnowdream].Race.Entries[0].Name, "KAHN");
    strcpy(Courses[kVenueSnowdream].Showoff.Entries[0].Name, "KAHN");
    Courses[kVenueSnowdream].Race.Entries[1].Value = 13000;
    Courses[kVenueSnowdream].Showoff.Entries[1].Value = 70000;
    strcpy(Courses[kVenueSnowdream].Race.Entries[1].Name, "JUANCHO");
    strcpy(Courses[kVenueSnowdream].Showoff.Entries[1].Name, "JUANCHO");
    Courses[kVenueSnowdream].Race.Entries[2].Value = 15000;
    Courses[kVenueSnowdream].Showoff.Entries[2].Value = 50000;
    strcpy(Courses[kVenueSnowdream].Race.Entries[2].Name, "TRIANIM");
    strcpy(Courses[kVenueSnowdream].Showoff.Entries[2].Name, "TRIANIM");
    Courses[kVenueSnowdream].Race.Entries[3].Value = 19000;
    Courses[kVenueSnowdream].Showoff.Entries[3].Value = 30000;
    strcpy(Courses[kVenueSnowdream].Race.Entries[3].Name, "I Z M");
    strcpy(Courses[kVenueSnowdream].Showoff.Entries[3].Name, "I Z M");
    Courses[kVenueSnowdream].Race.Entries[4].Value = 21000;
    Courses[kVenueSnowdream].Showoff.Entries[4].Value = 10000;
    strcpy(Courses[kVenueSnowdream].Race.Entries[4].Name, "POUTINE");
    strcpy(Courses[kVenueSnowdream].Showoff.Entries[4].Name, "POUTINE");
    Courses[kVenueMesablanca].Race.Entries[0].Value = 20000;
    Courses[kVenueMesablanca].Showoff.Entries[0].Value = 120000;
    strcpy(Courses[kVenueMesablanca].Race.Entries[0].Name, "HAMMER");
    strcpy(Courses[kVenueMesablanca].Showoff.Entries[0].Name, "HAMMER");
    Courses[kVenueMesablanca].Race.Entries[1].Value = 21500;
    Courses[kVenueMesablanca].Showoff.Entries[1].Value = 80000;
    strcpy(Courses[kVenueMesablanca].Race.Entries[1].Name, "JUNGLEMAN");
    strcpy(Courses[kVenueMesablanca].Showoff.Entries[1].Name, "JUNGLEMAN");
    Courses[kVenueMesablanca].Race.Entries[2].Value = 23000;
    Courses[kVenueMesablanca].Showoff.Entries[2].Value = 60000;
    strcpy(Courses[kVenueMesablanca].Race.Entries[2].Name, "ASH");
    strcpy(Courses[kVenueMesablanca].Showoff.Entries[2].Name, "ASH");
    Courses[kVenueMesablanca].Race.Entries[3].Value = 25000;
    Courses[kVenueMesablanca].Showoff.Entries[3].Value = 30000;
    strcpy(Courses[kVenueMesablanca].Race.Entries[3].Name, "YAKIMO");
    strcpy(Courses[kVenueMesablanca].Showoff.Entries[3].Name, "YAKIMO");
    Courses[kVenueMesablanca].Race.Entries[4].Value = 27000;
    Courses[kVenueMesablanca].Showoff.Entries[4].Value = 15000;
    strcpy(Courses[kVenueMesablanca].Race.Entries[4].Name, "T-REV");
    strcpy(Courses[kVenueMesablanca].Showoff.Entries[4].Name, "T-REV");
    Courses[kVenueRamstein].Race.Entries[0].Value = 18000;
    Courses[kVenueRamstein].Showoff.Entries[0].Value = 200000;
    strcpy(Courses[kVenueRamstein].Race.Entries[0].Name, "MAXNAMLEN");
    strcpy(Courses[kVenueRamstein].Showoff.Entries[0].Name, "MAXNAMLEN");
    Courses[kVenueRamstein].Race.Entries[1].Value = 19000;
    Courses[kVenueRamstein].Showoff.Entries[1].Value = 190000;
    strcpy(Courses[kVenueRamstein].Race.Entries[1].Name, "MAXNAMLEN");
    strcpy(Courses[kVenueRamstein].Showoff.Entries[1].Name, "MAXNAMLEN");
    Courses[kVenueRamstein].Race.Entries[2].Value = 20000;
    Courses[kVenueRamstein].Showoff.Entries[2].Value = 180000;
    strcpy(Courses[kVenueRamstein].Race.Entries[2].Name, "MAXNAMLEN");
    strcpy(Courses[kVenueRamstein].Showoff.Entries[2].Name, "MAXNAMLEN");
    Courses[kVenueRamstein].Race.Entries[3].Value = 21000;
    Courses[kVenueRamstein].Showoff.Entries[3].Value = 170000;
    strcpy(Courses[kVenueRamstein].Race.Entries[3].Name, "MAXNAMLEN");
    strcpy(Courses[kVenueRamstein].Showoff.Entries[3].Name, "MAXNAMLEN");
    Courses[kVenueRamstein].Race.Entries[4].Value = 22000;
    Courses[kVenueRamstein].Showoff.Entries[4].Value = 160000;
    strcpy(Courses[kVenueRamstein].Race.Entries[4].Name, "MAXNAMLEN");
    strcpy(Courses[kVenueRamstein].Showoff.Entries[4].Name, "MAXNAMLEN");
    Courses[kVenuePipedream].Race.Entries[0].Value = 7500;
    Courses[kVenuePipedream].Showoff.Entries[0].Value = 200000;
    strcpy(Courses[kVenuePipedream].Race.Entries[0].Name, "PIPEDRAGN");
    strcpy(Courses[kVenuePipedream].Showoff.Entries[0].Name, "PIPEDRAGN");
    Courses[kVenuePipedream].Race.Entries[1].Value = 9000;
    Courses[kVenuePipedream].Showoff.Entries[1].Value = 166000;
    strcpy(Courses[kVenuePipedream].Race.Entries[1].Name, "SPINATACK");
    strcpy(Courses[kVenuePipedream].Showoff.Entries[1].Name, "SPINATACK");
    Courses[kVenuePipedream].Race.Entries[2].Value = 10000;
    Courses[kVenuePipedream].Showoff.Entries[2].Value = 111000;
    strcpy(Courses[kVenuePipedream].Race.Entries[2].Name, "TAZ");
    strcpy(Courses[kVenuePipedream].Showoff.Entries[2].Name, "TAZ");
    Courses[kVenuePipedream].Race.Entries[3].Value = 11000;
    Courses[kVenuePipedream].Showoff.Entries[3].Value = 99000;
    strcpy(Courses[kVenuePipedream].Race.Entries[3].Name, "J J F");
    strcpy(Courses[kVenuePipedream].Showoff.Entries[3].Name, "J J F");
    Courses[kVenuePipedream].Race.Entries[4].Value = 12000;
    Courses[kVenuePipedream].Showoff.Entries[4].Value = 55000;
    strcpy(Courses[kVenuePipedream].Race.Entries[4].Name, "MIXMASTER");
    strcpy(Courses[kVenuePipedream].Showoff.Entries[4].Name, "MIXMASTER");
    Courses[kVenueTokyoMegaplex].Race.Entries[0].Value = 20000;
    Courses[kVenueTokyoMegaplex].Showoff.Entries[0].Value = 200000;
    strcpy(Courses[kVenueTokyoMegaplex].Race.Entries[0].Name, "COWBOY");
    strcpy(Courses[kVenueTokyoMegaplex].Showoff.Entries[0].Name, "COWBOY");
    Courses[kVenueTokyoMegaplex].Race.Entries[1].Value = 21500;
    Courses[kVenueTokyoMegaplex].Showoff.Entries[1].Value = 150000;
    strcpy(Courses[kVenueTokyoMegaplex].Race.Entries[1].Name, "AGENT 84");
    strcpy(Courses[kVenueTokyoMegaplex].Showoff.Entries[1].Name, "AGENT 84");
    Courses[kVenueTokyoMegaplex].Race.Entries[2].Value = 23000;
    Courses[kVenueTokyoMegaplex].Showoff.Entries[2].Value = 130000;
    strcpy(Courses[kVenueTokyoMegaplex].Race.Entries[2].Name, "THE WORM");
    strcpy(Courses[kVenueTokyoMegaplex].Showoff.Entries[2].Name, "THE WORM");
    Courses[kVenueTokyoMegaplex].Race.Entries[3].Value = 25500;
    Courses[kVenueTokyoMegaplex].Showoff.Entries[3].Value = 90000;
    strcpy(Courses[kVenueTokyoMegaplex].Race.Entries[3].Name, "ACIDBURN");
    strcpy(Courses[kVenueTokyoMegaplex].Showoff.Entries[3].Name, "ACIDBURN");
    Courses[kVenueTokyoMegaplex].Race.Entries[4].Value = 27500;
    Courses[kVenueTokyoMegaplex].Showoff.Entries[4].Value = 60000;
    strcpy(Courses[kVenueTokyoMegaplex].Race.Entries[4].Name, "LOVE");
    strcpy(Courses[kVenueTokyoMegaplex].Showoff.Entries[4].Name, "LOVE");
    Courses[kVenueElysiumAlps].Race.Entries[0].Value = 26000;
    Courses[kVenueElysiumAlps].Showoff.Entries[0].Value = 100000;
    strcpy(Courses[kVenueElysiumAlps].Race.Entries[0].Name, "CAPTAIN");
    strcpy(Courses[kVenueElysiumAlps].Showoff.Entries[0].Name, "CAPTAIN");
    Courses[kVenueElysiumAlps].Race.Entries[1].Value = 28000;
    Courses[kVenueElysiumAlps].Showoff.Entries[1].Value = 75000;
    strcpy(Courses[kVenueElysiumAlps].Race.Entries[1].Name, "TAZ");
    strcpy(Courses[kVenueElysiumAlps].Showoff.Entries[1].Name, "TAZ");
    Courses[kVenueElysiumAlps].Race.Entries[2].Value = 30000;
    Courses[kVenueElysiumAlps].Showoff.Entries[2].Value = 50000;
    strcpy(Courses[kVenueElysiumAlps].Race.Entries[2].Name, "PRETTYBOY");
    strcpy(Courses[kVenueElysiumAlps].Showoff.Entries[2].Name, "PRETTYBOY");
    Courses[kVenueElysiumAlps].Race.Entries[3].Value = 33000;
    Courses[kVenueElysiumAlps].Showoff.Entries[3].Value = 30000;
    strcpy(Courses[kVenueElysiumAlps].Race.Entries[3].Name, "JUANCHO");
    strcpy(Courses[kVenueElysiumAlps].Showoff.Entries[3].Name, "JUANCHO");
    Courses[kVenueElysiumAlps].Race.Entries[4].Value = 36000;
    Courses[kVenueElysiumAlps].Showoff.Entries[4].Value = 10000;
    strcpy(Courses[kVenueElysiumAlps].Race.Entries[4].Name, "AIONIC");
    strcpy(Courses[kVenueElysiumAlps].Showoff.Entries[4].Name, "AIONIC");
    Courses[kVenueAlohaIceJam].Race.Entries[0].Value = 12000;
    Courses[kVenueAlohaIceJam].Showoff.Entries[0].Value = 200000;
    strcpy(Courses[kVenueAlohaIceJam].Race.Entries[0].Name, "SCARFACE");
    strcpy(Courses[kVenueAlohaIceJam].Showoff.Entries[0].Name, "SCARFACE");
    Courses[kVenueAlohaIceJam].Race.Entries[1].Value = 16000;
    Courses[kVenueAlohaIceJam].Showoff.Entries[1].Value = 160000;
    strcpy(Courses[kVenueAlohaIceJam].Race.Entries[1].Name, "RACERX");
    strcpy(Courses[kVenueAlohaIceJam].Showoff.Entries[1].Name, "RACERX");
    Courses[kVenueAlohaIceJam].Race.Entries[2].Value = 20000;
    Courses[kVenueAlohaIceJam].Showoff.Entries[2].Value = 120000;
    strcpy(Courses[kVenueAlohaIceJam].Race.Entries[2].Name, "J MONTOYA");
    strcpy(Courses[kVenueAlohaIceJam].Showoff.Entries[2].Name, "J MONTOYA");
    Courses[kVenueAlohaIceJam].Race.Entries[3].Value = 25000;
    Courses[kVenueAlohaIceJam].Showoff.Entries[3].Value = 80000;
    strcpy(Courses[kVenueAlohaIceJam].Race.Entries[3].Name, "SLINKY");
    strcpy(Courses[kVenueAlohaIceJam].Showoff.Entries[3].Name, "SLINKY");
    Courses[kVenueAlohaIceJam].Race.Entries[4].Value = 28000;
    Courses[kVenueAlohaIceJam].Showoff.Entries[4].Value = 40000;
    strcpy(Courses[kVenueAlohaIceJam].Race.Entries[4].Name, "SPUD");
    strcpy(Courses[kVenueAlohaIceJam].Showoff.Entries[4].Name, "SPUD");
    Courses[kVenueBigAirDome].Race.Entries[0].Value = 18000;
    Courses[kVenueBigAirDome].Showoff.Entries[0].Value = 200000;
    strcpy(Courses[kVenueBigAirDome].Race.Entries[0].Name, "MAXNAMLEN");
    strcpy(Courses[kVenueBigAirDome].Showoff.Entries[0].Name, "MAXNAMLEN");
    Courses[kVenueBigAirDome].Race.Entries[1].Value = 19000;
    Courses[kVenueBigAirDome].Showoff.Entries[1].Value = 190000;
    strcpy(Courses[kVenueBigAirDome].Race.Entries[1].Name, "MAXNAMLEN");
    strcpy(Courses[kVenueBigAirDome].Showoff.Entries[1].Name, "MAXNAMLEN");
    Courses[kVenueBigAirDome].Race.Entries[2].Value = 20000;
    Courses[kVenueBigAirDome].Showoff.Entries[2].Value = 180000;
    strcpy(Courses[kVenueBigAirDome].Race.Entries[2].Name, "MAXNAMLEN");
    strcpy(Courses[kVenueBigAirDome].Showoff.Entries[2].Name, "MAXNAMLEN");
    Courses[kVenueBigAirDome].Race.Entries[3].Value = 21000;
    Courses[kVenueBigAirDome].Showoff.Entries[3].Value = 170000;
    strcpy(Courses[kVenueBigAirDome].Race.Entries[3].Name, "MAXNAMLEN");
    strcpy(Courses[kVenueBigAirDome].Showoff.Entries[3].Name, "MAXNAMLEN");
    Courses[kVenueBigAirDome].Race.Entries[4].Value = 22000;
    Courses[kVenueBigAirDome].Showoff.Entries[4].Value = 160000;
    strcpy(Courses[kVenueBigAirDome].Race.Entries[4].Name, "MAXNAMLEN");
    strcpy(Courses[kVenueBigAirDome].Showoff.Entries[4].Name, "MAXNAMLEN");
    Courses[kVenueMerquryCity].Race.Entries[0].Value = 18000;
    Courses[kVenueMerquryCity].Showoff.Entries[0].Value = 200000;
    strcpy(Courses[kVenueMerquryCity].Race.Entries[0].Name, "QUANTUM");
    strcpy(Courses[kVenueMerquryCity].Showoff.Entries[0].Name, "QUANTUM");
    Courses[kVenueMerquryCity].Race.Entries[1].Value = 20000;
    Courses[kVenueMerquryCity].Showoff.Entries[1].Value = 150000;
    strcpy(Courses[kVenueMerquryCity].Race.Entries[1].Name, "NIMBUS");
    strcpy(Courses[kVenueMerquryCity].Showoff.Entries[1].Name, "NIMBUS");
    Courses[kVenueMerquryCity].Race.Entries[2].Value = 22000;
    Courses[kVenueMerquryCity].Showoff.Entries[2].Value = 120000;
    strcpy(Courses[kVenueMerquryCity].Race.Entries[2].Name, "WHATEVER");
    strcpy(Courses[kVenueMerquryCity].Showoff.Entries[2].Name, "WHATEVER");
    Courses[kVenueMerquryCity].Race.Entries[3].Value = 24000;
    Courses[kVenueMerquryCity].Showoff.Entries[3].Value = 75000;
    strcpy(Courses[kVenueMerquryCity].Race.Entries[3].Name, "EASE2");
    strcpy(Courses[kVenueMerquryCity].Showoff.Entries[3].Name, "EASE2");
    Courses[kVenueMerquryCity].Race.Entries[4].Value = 30000;
    Courses[kVenueMerquryCity].Showoff.Entries[4].Value = 50000;
    strcpy(Courses[kVenueMerquryCity].Race.Entries[4].Name, "WHARLGOUL");
    strcpy(Courses[kVenueMerquryCity].Showoff.Entries[4].Name, "WHARLGOUL");
    Courses[kVenueUntracked].Race.Entries[0].Value = 30000;
    Courses[kVenueUntracked].Showoff.Entries[0].Value = 200000;
    strcpy(Courses[kVenueUntracked].Race.Entries[0].Name, "PRETTYBOY");
    strcpy(Courses[kVenueUntracked].Showoff.Entries[0].Name, "PRETTYBOY");
    Courses[kVenueUntracked].Race.Entries[1].Value = 39000;
    Courses[kVenueUntracked].Showoff.Entries[1].Value = 160000;
    strcpy(Courses[kVenueUntracked].Race.Entries[1].Name, "JESTER");
    strcpy(Courses[kVenueUntracked].Showoff.Entries[1].Name, "JESTER");
    Courses[kVenueUntracked].Race.Entries[2].Value = 43000;
    Courses[kVenueUntracked].Showoff.Entries[2].Value = 140000;
    strcpy(Courses[kVenueUntracked].Race.Entries[2].Name, "SILVERSRF");
    strcpy(Courses[kVenueUntracked].Showoff.Entries[2].Name, "SILVERSRF");
    Courses[kVenueUntracked].Race.Entries[3].Value = 44000;
    Courses[kVenueUntracked].Showoff.Entries[3].Value = 120000;
    strcpy(Courses[kVenueUntracked].Race.Entries[3].Name, "SICKBOY");
    strcpy(Courses[kVenueUntracked].Showoff.Entries[3].Name, "SICKBOY");
    Courses[kVenueUntracked].Race.Entries[4].Value = 45500;
    Courses[kVenueUntracked].Showoff.Entries[4].Value = 100000;
    strcpy(Courses[kVenueUntracked].Race.Entries[4].Name, "NEOPOLITN");
    strcpy(Courses[kVenueUntracked].Showoff.Entries[4].Name, "NEOPOLITN");
    OpenCourses = 1 << kVenueSnowdream | 1 << kVenueElysiumAlps | 1 << kVenueWarmUp;
    OpenRiders = 1 << kRiderKaori | 1 << kRiderMac | 1 << kRiderMoby | 1 << kRiderElise;
    ReplayBuffer = 0;
    NextModule = kNext_FrontEnd;
    takeSoundOptions();
    applyOptions();
    Roster.Difficulty = kDifficulty_SemiPro;
    shuffleTips();
    resetTrickBooks();
}
#endif

INCLUDE_ASM("main/gamedata", getRecords__9cGameDataii);
#ifdef SKIP_ASM
// A course's list of records: 0 for the races' times, 1 for the showoffs' scores.
tRecordTable* cGameData::getRecords(int type, int course)
{
    if (type == 0) {
        return &Courses[course].Race;
    }
    if (type == 1) {
        return &Courses[course].Showoff;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", getPlaceText__9cGameDatai);
#ifdef SKIP_ASM
// The name of a rank.
const unsigned short* cGameData::getPlaceText(int rank)
{
    if (rank == kRank_Master) {
        return getText(kText_RankMaster);
    }
    if (rank == kRank_Superstar) {
        return getText(kText_RankSuperstar);
    }
    if (rank == kRank_Champ) {
        return getText(kText_RankChamp);
    }
    if (rank == kRank_Veteran) {
        return getText(kText_RankVeteran);
    }
    if (rank == kRank_Star) {
        return getText(kText_RankStar);
    }
    if (rank == kRank_Natural) {
        return getText(kText_RankNatural);
    }
    if (rank == kRank_Contender) {
        return getText(kText_RankContender);
    }
    if (rank == kRank_Sensei) {
        return getText(kText_RankSensei);
    }
    if (rank == kRank_Rookie) {
        return getText(kText_RankRookie);
    }
    if (rank == kRank_Newbie) {
        return getText(kText_RankNewbie);
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", getCircuitRound);
#ifdef SKIP_ASM
// 1, 2 or 3 for a heat number up to 3, 4 or 5, or beyond.
extern "C" int getCircuitRound(cGameData* table)
{
    int heat = static_cast<unsigned short>(table->Roster.HeatAndCourse);
    if (heat < 4) return 1;
    if (heat <= 5) return 2;
    return 3;
}
#endif

INCLUDE_ASM("main/gamedata", setupSlot__9cGameDataii);
#ifdef SKIP_ASM
// Gives a player one of the eight riders, as last set up in this session or as saved.
void cGameData::setupSlot(int player, int rider)
{
    ASSERT(static_cast<unsigned int>(rider) < 8);
    int index = findSlot(player);
    if (getLastRider(player) != rider) {
        Slots[index].Copy = Records[rider];
    } else {
        Slots[index].Copy = Slots[index].Saved;
    }
    Slots[index].Record = &Slots[index].Copy;
    Slots[index].Career = &Careers[rider];
    Slots[index].Index = player;
    Slots[index].Name = Names[index];
    Slots[index].PadConfig = PadConfigs[player];
    Slots[index].NewTricks[0] = 0;
    Slots[index].NewTricks[1] = 0;
    Circuit.init(&Slots[index]);
    initStatPoints();
}
#endif

INCLUDE_ASM("main/gamedata", clearSlot__9cGameDatai);
#ifdef SKIP_ASM
// Takes a player's rider away.
void cGameData::clearSlot(int player)
{
    int index = findSlot(player);
    Slots[index].Index = -1;
    Slots[index].Record = 0;
    Slots[index].Career = 0;
}
#endif

INCLUDE_ASM("main/gamedata", saveRecords__9cGameData);
#ifdef SKIP_ASM
// Keeps the set-up of the riders that the players have; for a rider two players have, the first player's.
void cGameData::saveRecords()
{
    int best[8];
    tRiderRecord* records[8];
    int i;

    for (i = 0; i < 8; i++) {
        best[i] = 4;
        records[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        if (Slots[i].Index >= 0) {
            int rider = Slots[i].Record->Rider;
            if (Slots[i].Index < best[rider]) {
                best[rider] = Slots[i].Index;
                records[rider] = &Slots[i].Copy;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (best[i] != 4) {
            ASSERT(records[i]);
            if (MEM_checksum(&Records[i], 0x18) != MEM_checksum(records[i], 0x18)) {
                Records[i] = *records[i];
                HasUnsavedChanges = 1;
            }
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", setupRoster__9cGameData);
#ifdef SKIP_ASM
// Sets the roster up for the race that was chosen, and keeps the players' set-up for getLastRider.
void cGameData::setupRoster()
{
    if (Roster.Track == kVenueWarmUp) {
        Roster.Mode = kGameModeLesson;
    }
    setupEvent();
    int i;
    for (i = 0; i < Roster.NumPlayers; i++) {
        Roster.Players[i].Index = i;
    }
    for (; i < 6; i++) {
        Roster.Players[i].Index = -1;
    }
    saveRecords();
    for (i = 0; i < 4; i++) {
        Slots[i].LastIndex = Slots[i].Index;
        Slots[i].Saved = Slots[i].Copy;
    }
    Roster.AIRandomSeed = BXrand();
    Roster.RandomSeed = BXrand();
}
#endif

INCLUDE_ASM("main/gamedata", chooseNextScreen__9cGameData);
#ifdef SKIP_ASM
// Chooses what comes after a race: the next race of the circuit, or the front end.
void cGameData::chooseNextScreen()
{
    if (Roster.Mode == kGameModeCircuitRace || Roster.Mode == kGameModeCircuitShowoff) {
        NextModule = Circuit.nextRace();
    } else {
        if (Roster.Mode == kGameModeLesson) {
            Roster.Mode = kGameModeCircuitRace;
        }
        NextModule = kNext_FrontEnd;
    }
    initStatPoints();
}
#endif

INCLUDE_ASM("main/gamedata", isRiderOpen__9cGameDatai);
#ifdef SKIP_ASM
// Whether one of the eight riders may be chosen.
int cGameData::isRiderOpen(int bit)
{
    if (gCheatUnlockAll) {
        return 1;
    }
    return (OpenRiders >> bit) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", isCourseExcluded__9cGameDatai);
#ifdef SKIP_ASM
// Whether the mode doesn't offer a course. One bit set of courses a mode.
int cGameData::isCourseExcluded(int bit)
{
    int bits[9] = { 0x400, 0x400, 0x608, 0x640, 0x608, 0x640, 0x37B, 0x400, 0 };
    return (bits[Roster.Mode] >> bit) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", isCourseOpen__9cGameDatai);
#ifdef SKIP_ASM
// Whether a course may be chosen in the mode: in the circuit, whether the rider has opened it.
int cGameData::isCourseOpen(int course)
{
    int bits[9] = { -0x401, -0x401, -0x609, -0x641, -0x609, -0x641, -0x37C, -0x401, -1 };
    if (gCheatUnlockAll) {
        return (bits[Roster.Mode] >> course) & 1;
    }
    if (Roster.Mode >= kGameModeCircuitRace && Roster.Mode <= kGameModeLesson) {
        if (course == kVenueWarmUp) {
            return 1;
        }
        if (Slots[0].Index < 0) {
            return 0;
        }
        if (Roster.Mode == kGameModeCircuitRace) {
            return Slots[0].Career->Courses[course].IsRaceOpen;
        }
        return Slots[0].Career->Courses[course].IsShowoffOpen;
    }
    return (OpenCourses & (1 << course) & bits[Roster.Mode]) != 0;
}
#endif

INCLUDE_ASM("main/gamedata", isThisCourseOpen__9cGameDatai);
#ifdef SKIP_ASM
// Whether the course of the last race may be ridden in a mode.
int cGameData::isThisCourseOpen(int mode)
{
    if (gCheatUnlockAll) {
        return 1;
    }
    if (mode == kGameModeCircuitRace || mode == kGameModeCircuitShowoff) {
        if (Slots[0].Index < 0) {
            return 0;
        }
        if (mode == kGameModeCircuitRace) {
            return Slots[0].Career->Courses[Roster.Track].IsRaceOpen;
        }
        return Slots[0].Career->Courses[Roster.Track].IsShowoffOpen;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/gamedata", hasBoard__9cGameDataii);
#ifdef SKIP_ASM
// Whether a player's rider has opened a board.
int cGameData::hasBoard(int player, int bit)
{
    if (gCheatUnlockAll) {
        return 1;
    }
    int index = findSlot(player);
    ASSERT(Slots[index].Index == player);
    ASSERT(bit < 11);
    return (Slots[index].Career->OpenBoards >> bit) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", hasOutfit__9cGameDataii);
#ifdef SKIP_ASM
// Whether a player's rider has opened an outfit.
int cGameData::hasOutfit(int player, int bit)
{
    if (gCheatUnlockAll) {
        return 1;
    }
    int index = findSlot(player);
    ASSERT(Slots[index].Index == player);
    ASSERT(bit < 4);
    return (Slots[index].Career->OpenOutfits >> bit) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", hasSpecialBoard__9cGameDataii);
#ifdef SKIP_ASM
// Whether the rank points of a player's rider reach a special board.
int cGameData::hasSpecialBoard(int player, int board)
{
    if (gCheatUnlockAll) {
        return 1;
    }
    int index = findSlot(player);
    ASSERT(Slots[index].Index == player);
    ASSERT(board < 8);
    tRiderProgress* career = Slots[index].Career;
    return career->RacePoints + career->ShowoffPoints >= kBoardDefs[board].PointsToOpen;
}
#endif

INCLUDE_ASM("main/gamedata", isSingleEvent__9cGameData);
#ifdef SKIP_ASM
// Whether the mode isn't part of the circuit or the lessons.
bool cGameData::isSingleEvent()
{
    return Roster.Mode != kGameModeLesson && Roster.Mode != kGameModeCircuitRace && Roster.Mode != kGameModeCircuitShowoff;
}
#endif

INCLUDE_ASM("main/gamedata", getMedal__9cGameDatai);
#ifdef SKIP_ASM
// The medal the first player's rider has for a course in the mode of the circuit, kMedalNone for none.
int cGameData::getMedal(int course)
{
    if (Slots[0].Index < 0) {
    none:
        return kMedalNone;
    }
    if (Roster.Mode == kGameModeCircuitRace) {
        return Slots[0].Career->Courses[course].RaceMedal;
    }
    if (Roster.Mode == kGameModeCircuitShowoff) {
        return Slots[0].Career->Courses[course].ShowoffMedal;
    }
    goto none;
}
#endif

INCLUDE_ASM("main/gamedata", resetRider__9cGameDatai);
#ifdef SKIP_ASM
// Clears the progress of a player's rider.
void cGameData::resetRider(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    resetProgress(Slots[index].Record->Rider);
    Slots[index].Copy = Records[Slots[index].Record->Rider];
    initStatPoints();
}
#endif

INCLUDE_ASM("main/gamedata", getTrickBook__9cGameDatai);
#ifdef SKIP_ASM
// The trick book of a player's rider.
tTrickBook* cGameData::getTrickBook(int player)
{
    tRiderProgress* career = Slots[findSlot(player)].Career;
    ASSERT(career != 0);
    return &career->TrickBook;
}
#endif

INCLUDE_ASM("main/gamedata", getNewTricks__9cGameDatai);
#ifdef SKIP_ASM
// The tricks a player's rider did first in this race: two words, as tTrickBook::New.
int* cGameData::getNewTricks(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Career != 0);
    return Slots[index].NewTricks;
}
#endif

INCLUDE_ASM("main/gamedata", countNew__9cGameDatai);
#ifdef SKIP_ASM
// How many tricks a player's rider did first in this race.
int cGameData::countNew(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    int count = 0;
    for (int i = 0; i < 2; i++) {
        unsigned int bits = Slots[index].NewTricks[i];
        while (bits != 0) {
            count += bits & 1;
            bits >>= 1;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("main/gamedata", getProgress__9cGameDatai);
#ifdef SKIP_ASM
// The progress of a player's rider.
tRiderProgress* cGameData::getProgress(int player)
{
    tRiderProgress* career = Slots[findSlot(player)].Career;
    ASSERT(career != 0);
    return career;
}
#endif

INCLUDE_ASM("main/gamedata", isTrickPageComplete);
#ifdef SKIP_ASM

extern int kRiderTrickIndex[]; // per rider: which run of 50 entries of gTrickBookNames is theirs
struct tTrickBookEntry { // fe/fe3dflipbookscreen's tFE3DTrickName
    /* 0x0 */ const char* Name;
    /* 0x4 */ int Kind;
};
extern tTrickBookEntry gTrickBookNames[];

static inline bool isClear(const int* set, int bit)
{
    int word = bit > 30;
    if (word) {
        bit -= 30;
    }
    set += word;
    return !((*set >> bit) & 1);
}

extern "C" int isTrickPageComplete(const tTrickBook* set, int id)
{
    ASSERT(set);
    int group = kRiderTrickIndex[set->Rider];
    for (int i = group * 50; i < (group + 1) * 50; i++) {
        if (gTrickBookNames[i].Kind == id) {
            int bit = i % 50;
            if (isClear(set->New, bit) && isClear(set->Seen, bit)) {
                return 0;
            }
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("main/gamedata", getRiderId__9cGameDatai);
#ifdef SKIP_ASM
// Which rider a player has, a tGameRider.
int cGameData::getRiderId(int player)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    return record->Rider;
}
#endif

INCLUDE_ASM("main/gamedata", getPoints__9cGameDatai);
#ifdef SKIP_ASM
// The points a player may still give to stats, as the menus show them.
int cGameData::getPoints(int player)
{
    return AvailablePoints[findSlot(player)];
}
#endif

INCLUDE_ASM("main/gamedata", raiseStat__9cGameDataii);
#ifdef SKIP_ASM
// Gives a point to one of the four stats (tShownStat); returns whether it could.
int cGameData::raiseStat(int player, int stat)
{
    int index = findSlot(player);
    tRiderProgress* career = Slots[index].Career;
    ASSERT(this);
    if (AvailablePoints[index] > 0 && CurrentStats[index][stat] < MaxStats[index][stat]) {
        AvailablePoints[index]--;
        CurrentStats[index][stat]++;
        career->Stats[stat]++;
        int rider = Slots[index].Record->Rider;
        float ratio = static_cast<float>(AvailablePoints[index]) / static_cast<float>(MaxPoints[index]);
        Slots[index].Career->ScaledPoints = static_cast<int>(ratio * static_cast<float>(PointScale[index]));
        ratio = static_cast<float>(CurrentStats[index][stat]) /
            static_cast<float>(MaxStats[index][stat]);
        Slots[index].Career->ScaledStats[stat] = static_cast<int>(ratio * gRiderRecords[rider].StatScale[stat]);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", lowerStat__9cGameDataii);
#ifdef SKIP_ASM
// Takes a point back that was given on this visit to the screen; returns whether it could.
int cGameData::lowerStat(int player, int stat)
{
    int index = findSlot(player);
    tRiderProgress* career = Slots[index].Career;
    ASSERT(this);
    if (MinStats[index][stat] < CurrentStats[index][stat]) {
        AvailablePoints[index]++;
        CurrentStats[index][stat]--;
        career->Stats[stat]--;
        int rider = Slots[index].Record->Rider;
        float ratio = static_cast<float>(AvailablePoints[index]) / static_cast<float>(MaxPoints[index]);
        Slots[index].Career->ScaledPoints = static_cast<int>(ratio * static_cast<float>(PointScale[index]));
        ratio = static_cast<float>(CurrentStats[index][stat]) /
            static_cast<float>(MaxStats[index][stat]);
        Slots[index].Career->ScaledStats[stat] = static_cast<int>(ratio * gRiderRecords[rider].StatScale[stat]);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", getStats__9cGameDataiP10tRiderStat);
#ifdef SKIP_ASM
// The four stats of a player's rider with their set-up.
void cGameData::getStats(int player, tRiderStat* stat)
{
    int index = findSlot(player);
    tRiderRecord* record = Slots[index].Record;
    ASSERT(record != 0);
    int board = Slots[index].Career->SpecialBoard;
    tBoardDef* def = board != kSpecialBoardNone ? &kBoardDefs[board] : 0;
    tBoardInfo* course = &gBoardInfo[record->Rider].Boards[record->Board];
    fillStats(&Slots[index], def, course, stat);
}
#endif

INCLUDE_ASM("main/gamedata", getStatsWithBoard__9cGameDataiiP10tRiderStat);
#ifdef SKIP_ASM
// The four stats of a player's rider, had they another of the rider's boards.
void cGameData::getStatsWithBoard(int player, int course, tRiderStat* stat)
{
    int index = findSlot(player);
    tRiderRecord* record = Slots[index].Record;
    ASSERT(record != 0);
    int board = Slots[index].Career->SpecialBoard;
    tBoardDef* def = board != kSpecialBoardNone ? &kBoardDefs[board] : 0;
    __typeof__(&gBoardInfo[record->Rider].Boards[course]) courseInfo = &gBoardInfo[record->Rider].Boards[course];
    fillStats(&Slots[index], def, courseInfo, stat);
}
#endif

INCLUDE_ASM("main/gamedata", getStatsWithSpecialBoard__9cGameDataiiP10tRiderStat);
#ifdef SKIP_ASM
// The four stats of a player's rider, had they another special board.
void cGameData::getStatsWithSpecialBoard(int player, int board, tRiderStat* stat)
{
    int index = findSlot(player);
    tRiderRecord* record = Slots[index].Record;
    ASSERT(record != 0);
    tBoardInfo* course = &gBoardInfo[record->Rider].Boards[record->Board];
    tBoardDef* def = board != kSpecialBoardNone ? &kBoardDefs[board] : 0;
    fillStats(&Slots[index], def, course, stat);
}
#endif

INCLUDE_ASM("main/gamedata", getRankText__9cGameDatai);
#ifdef SKIP_ASM
// The name of the rank of a player's rider.
const unsigned short* cGameData::getRankText(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    int points = Slots[index].Career->RacePoints + Slots[index].Career->ShowoffPoints;
    if (points >= kRankPoints_Master) {
        return getText(kText_RankMaster);
    }
    if (points >= kRankPoints_Superstar) {
        return getText(kText_RankSuperstar);
    }
    if (points >= kRankPoints_Champ) {
        return getText(kText_RankChamp);
    }
    if (points >= kRankPoints_Veteran) {
        return getText(kText_RankVeteran);
    }
    if (points >= kRankPoints_Star) {
        return getText(kText_RankStar);
    }
    if (points >= kRankPoints_Natural) {
        return getText(kText_RankNatural);
    }
    if (points >= kRankPoints_Contender) {
        return getText(kText_RankContender);
    }
    if (points >= kRankPoints_Sensei) {
        return getText(kText_RankSensei);
    }
    if (points >= kRankPoints_Rookie) {
        return getText(kText_RankRookie);
    }
    if (points >= kRankPoints_Newbie) {
        return getText(kText_RankNewbie);
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", getRank__9cGameDatai);
#ifdef SKIP_ASM
// The rank of a player's rider, by the points of the medals in the circuit.
int cGameData::getRank(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    int points = Slots[index].Career->RacePoints + Slots[index].Career->ShowoffPoints;
    if (points >= kRankPoints_Master) {
        return kRank_Master;
    }
    if (points >= kRankPoints_Superstar) {
        return kRank_Superstar;
    }
    if (points >= kRankPoints_Champ) {
        return kRank_Champ;
    }
    if (points >= kRankPoints_Veteran) {
        return kRank_Veteran;
    }
    if (points >= kRankPoints_Star) {
        return kRank_Star;
    }
    if (points >= kRankPoints_Natural) {
        return kRank_Natural;
    }
    if (points >= kRankPoints_Contender) {
        return kRank_Contender;
    }
    if (points >= kRankPoints_Sensei) {
        return kRank_Sensei;
    }
    if (points >= kRankPoints_Rookie) {
        return kRank_Rookie;
    }
    if (points >= kRankPoints_Newbie) {
        return kRank_Newbie;
    }
    ASSERT(0);
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", getPlayerName__9cGameDatai);
#ifdef SKIP_ASM
// A player's name.
char* cGameData::getPlayerName(int player)
{
    return Slots[findSlot(player)].Name;
}
#endif

INCLUDE_ASM("main/gamedata", setPlayerName__9cGameDataiPCc);
#ifdef SKIP_ASM
// Sets a player's name, unless the new one is empty or only spaces.
char* cGameData::setPlayerName(int player, const char* name)
{
    ASSERT(libc__strlen(name) < 10);
    int index = findSlot(player);
    char* to = Slots[index].Name;
    if (*name == 0) {
        return to;
    }
    const char* from = name;
    while (*from == ' ') {
        from++;
        if (*from == 0) {
            return to;
        }
    }
    if (*from == 0) {
        return to;
    }
    for (; *name != 0; name++, to++) {
        if (*to != *name) {
            HasUnsavedChanges = 1;
        }
        *to = *name;
    }
    *to = 0;
    for (int i = 0; i < Roster.NumPlayers; i++) {
        if (Roster.Players[i].Rider == player) {
            libc__strcpy_newlib_(Roster.Players[i].Name, Slots[index].Name);
            break;
        }
    }
    return Slots[index].Name;
}
#endif

INCLUDE_ASM("main/gamedata", getSlotBoardTextureId__9cGameDatai);
#ifdef SKIP_ASM
// The board texture of a player's rider; the next two functions are the same for another board and another special
// board, and the four groups after them for the suit, the body, the head's texture and the head.
int cGameData::getSlotBoardTextureId(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getBoardTextureId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, Slots[index].Record->Board);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotBoardTextureId__9cGameDataii);
#ifdef SKIP_ASM
// The board texture of a player's rider; the next two functions are the same for another board and another special
// board, and the four groups after them for the suit, the body, the head's texture and the head.
int cGameData::getSlotBoardTextureId(int player, int value)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getBoardTextureId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, value);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotBoardTextureIdWithSpecialBoard__9cGameDataii);
#ifdef SKIP_ASM
// The texture of the player's board if he had this special board.
int cGameData::getSlotBoardTextureIdWithSpecialBoard(int player, int board)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getBoardTextureId(Slots[index].Record->Rider, board, Slots[index].Record->Board);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotSuitTextureId__9cGameDatai);
#ifdef SKIP_ASM
// The files for a player's rider come in three kinds from here on: as he is, in another outfit, and with another
// special board, which has a suit of its own.
int cGameData::getSlotSuitTextureId(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getSuitTextureId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, Slots[index].Record->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotSuitTextureId__9cGameDataii);
#ifdef SKIP_ASM
// The same in another outfit.
int cGameData::getSlotSuitTextureId(int player, int outfit)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getSuitTextureId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotSuitTextureIdWithSpecialBoard__9cGameDataii);
#ifdef SKIP_ASM
// The same with another special board.
int cGameData::getSlotSuitTextureIdWithSpecialBoard(int player, int board)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getSuitTextureId(Slots[index].Record->Rider, board, Slots[index].Record->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotBodyModelId__9cGameDatai);
#ifdef SKIP_ASM
// The model of the body, as he is.
int cGameData::getSlotBodyModelId(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getBodyModelId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, Slots[index].Record->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotBodyModelId__9cGameDataii);
#ifdef SKIP_ASM
// The same in another outfit.
int cGameData::getSlotBodyModelId(int player, int outfit)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getBodyModelId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotBodyModelIdWithSpecialBoard__9cGameDataii);
#ifdef SKIP_ASM
// The same with another special board.
int cGameData::getSlotBodyModelIdWithSpecialBoard(int player, int board)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getBodyModelId(Slots[index].Record->Rider, board, Slots[index].Record->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadTextureId__9cGameDatai);
#ifdef SKIP_ASM
// The texture of the head, as he is.
int cGameData::getSlotHeadTextureId(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getHeadTextureId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, Slots[index].Record->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadTextureId__9cGameDataii);
#ifdef SKIP_ASM
// The same in another outfit.
int cGameData::getSlotHeadTextureId(int player, int outfit)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getHeadTextureId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadTextureIdWithSpecialBoard__9cGameDataii);
#ifdef SKIP_ASM
// The same with another special board.
int cGameData::getSlotHeadTextureIdWithSpecialBoard(int player, int board)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getHeadTextureId(Slots[index].Record->Rider, board, Slots[index].Record->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadModelId__9cGameDatai);
#ifdef SKIP_ASM
// The model of the head, as he is.
int cGameData::getSlotHeadModelId(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getHeadModelId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, Slots[index].Record->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadModelId__9cGameDataii);
#ifdef SKIP_ASM
// The same in another outfit.
int cGameData::getSlotHeadModelId(int player, int outfit)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getHeadModelId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadModelIdWithSpecialBoard__9cGameDataii);
#ifdef SKIP_ASM
// The same with another special board.
int cGameData::getSlotHeadModelIdWithSpecialBoard(int player, int board)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getHeadModelId(Slots[index].Record->Rider, board, Slots[index].Record->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", func_00155A30__9cGameDatai);
#ifdef SKIP_ASM
// A byte of the rider's record that is 0 for all riders. Nothing calls this or the next.
int cGameData::func_00155A30(int player)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    return record->Unknown04;
}
#endif

INCLUDE_ASM("main/gamedata", func_00155A68__9cGameDataiUc);
#ifdef SKIP_ASM
void cGameData::func_00155A68(int player, unsigned char value)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    record->Unknown04 = value;
}
#endif

INCLUDE_ASM("main/gamedata", getOutfit__9cGameDatai);
#ifdef SKIP_ASM
// The outfit of a player's rider, and its setter.
int cGameData::getOutfit(int player)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    return record->Outfit;
}
#endif

INCLUDE_ASM("main/gamedata", setOutfit__9cGameDataii);
#ifdef SKIP_ASM
void cGameData::setOutfit(int player, int outfit)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    record->Outfit = outfit;
}
#endif

INCLUDE_ASM("main/gamedata", getBoard__9cGameDatai);
#ifdef SKIP_ASM
// Which of the rider's boards a player has, and its setter.
int cGameData::getBoard(int player)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    return record->Board;
}
#endif

INCLUDE_ASM("main/gamedata", setBoard__9cGameDataii);
#ifdef SKIP_ASM
void cGameData::setBoard(int player, int board)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    record->Board = board;
}
#endif

INCLUDE_ASM("main/gamedata", getBloodType__9cGameDatai);
#ifdef SKIP_ASM
// The blood type of a player's rider, and its setter.
int cGameData::getBloodType(int player)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    return record->BloodType;
}
#endif

INCLUDE_ASM("main/gamedata", setBloodType__9cGameDataii);
#ifdef SKIP_ASM
void cGameData::setBloodType(int player, int bloodType)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    record->BloodType = static_cast<tBloodType>(bloodType);
}
#endif

INCLUDE_ASM("main/gamedata", getStance__9cGameDatai);
#ifdef SKIP_ASM
// Which foot a player's rider has in front, and its setter.
int cGameData::getStance(int player)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    return record->Stance;
}
#endif

INCLUDE_ASM("main/gamedata", setStance__9cGameDataii);
#ifdef SKIP_ASM
void cGameData::setStance(int player, int stance)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    record->Stance = static_cast<tRiderStance>(stance);
}
#endif

INCLUDE_ASM("main/gamedata", getSpecialBoard__9cGameDatai);
#ifdef SKIP_ASM
// The special board of a player's rider, kSpecialBoardNone for none, and its setter.
int cGameData::getSpecialBoard(int player)
{
    tRiderProgress* career = Slots[findSlot(player)].Career;
    ASSERT(career != 0);
    return career->SpecialBoard;
}
#endif

INCLUDE_ASM("main/gamedata", setSpecialBoard__9cGameDataii);
#ifdef SKIP_ASM
void cGameData::setSpecialBoard(int player, int board)
{
    tRiderProgress* career = Slots[findSlot(player)].Career;
    ASSERT(career != 0);
    career->SpecialBoard = static_cast<tSpecialBoard>(board);
}
#endif

INCLUDE_ASM("main/gamedata", endRace__9cGameData);
#ifdef SKIP_ASM
// The new best-list entries of the race just run, noted for the overlay.
enum tRecordListKind { kRecordList_Race, kRecordList_Showoff };
struct tNewRecord {
    /* 0x0 */ int Index; // the rider, -1 when unused
    /* 0x4 */ tRecordListKind Kind;
    /* 0x8 */ tRecordTable* Records;
    /* 0xC */ tRecordEntry* New;
};
extern tNewRecord gNewRecords[5];

// Descriptive name: enters a player's result in a record table, and in the list of new records if it is one.
#define ENTER_RECORD(rider, board, table, kind, value, entry, count) \
    {                                                               \
        int slot = findSlot(rider);                                 \
        libc__strcpy_newlib_((entry).Name, getPlayerName(rider));   \
        (entry).SpecialBoard = (board);                                 \
        (entry).Rider = Slots[slot].Record->Rider;              \
        tRecordEntry* added = addEntry(table, value, &(entry));     \
        if (added) {                                                \
            gNewRecords[count].Index = (rider);                     \
            gNewRecords[count].Kind = static_cast<tRecordListKind>(kind);                   \
            gNewRecords[count].Records = (table);                   \
            gNewRecords[count].New = added;                         \
            (count)++;                                              \
        }                                                           \
    }

void cGameData::endRace()
{
    int i;
    tRosterEntry* player;
    if (getMode() == kGameModePracticeShowoff || getMode() == kGameModeCircuitShowoff) {
        for (i = 0; i < Roster.NumPlayers; i++) {
            if (Roster.Players[i].Rider >= 0) {
                if (gApplication.getGame()->getRider(i)->FinishTime <= 0) {
                    clearNew(Roster.Players[i].Rider);
                }
            }
        }
    }
    Circuit.endRace();
    for (i = 0; i < 4; i++) {
        for (int j = 0; j < 2; j++) {
            if (Slots[i].NewTricks[j]) {
                HasUnsavedChanges = 1;
            }
            Slots[i].NewTricks[j] = 0;
        }
    }
    for (i = 0; i < 5; i++) {
        gNewRecords[i].Index = -1;
    }
    int count = 0;
    tCourseRecords* records = &Courses[Roster.Track];
    switch (Roster.Mode) {
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        for (i = 0; i < Roster.NumPlayers; i++) {
            int place = Results.Places[i];
            player = &Roster.Players[place];
            if (player->Rider >= 0) {
                tRecordEntry entry;
                ENTER_RECORD(player->Rider, player->SpecialBoard, &records->Showoff, 1, Results.Records[place].Score, entry,
                             count);
            }
        }
        break;
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
        for (i = 0; i < Roster.NumPlayers; i++) {
            int place = Results.Places[i];
            player = &Roster.Players[place];
            if (player->Rider >= 0) {
                tRecordEntry entry;
                ENTER_RECORD(player->Rider, player->SpecialBoard, &records->Race, 0, Results.Times[place], entry,
                             count);
            }
        }
        break;
    }
    if (count > 0) {
        HasUnsavedChanges = 1;
    }
}
#endif

INCLUDE_ASM("main/gamedata", clearNew__9cGameDatai);
#ifdef SKIP_ASM
// Forgets the tricks a player's rider did first in this race, for a race that doesn't count.
void cGameData::clearNew(int player)
{
    int index = findSlot(player);
    if (Slots[index].Index >= 0) {
        for (int i = 0; i < 2; i++) {
            Slots[index].Career->TrickBook.New[i] &= ~Slots[index].NewTricks[i];
            Slots[index].NewTricks[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", fillStats__9cGameDataP11tPlayerSlotP9tBoardDefP10tBoardInfoP10tRiderStat);
#ifdef SKIP_ASM
// Fills the four stats from the points given, the board's bonus and the special board's.
void cGameData::fillStats(tPlayerSlot* slot, tBoardDef* board, tBoardInfo* course,
                                    tRiderStat* stat)
{
    int index = findSlot(slot->Index);
    for (int i = 0; i < 4; i++) {
        int fromCourse = static_cast<int>(course->Bonuses[i] * 0.0600000024f);
        int fromBoard = 0;
        if (board != 0) {
            fromBoard = static_cast<int>(board->Bonuses[i] * 0.0400000028f);
        }
        stat[i].Min = MinStats[index][i];
        stat[i].Current = slot->Career->Stats[i];
        stat[i].SpecialBoardBonus = fromBoard;
        stat[i].BoardBonus = fromCourse;
        stat[i].Total = MaxStats[index][i] + fromCourse + fromBoard;
        if (gMaxStats) {
            stat[i].Current = MaxStats[index][i];
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", setupEvent__9cGameData);
#ifdef SKIP_ASM
// Fills the roster by the mode.
void cGameData::setupEvent()
{
    MEM_fill(&Results, 0, 0x2E8);
    switch (Roster.Mode) {
    case kGameModeCircuitRace:
    case kGameModeCircuitShowoff:
        Circuit.setup();
        break;
    case kGameModePracticeRace:
        setupRace();
        break;
    case kGameModeLesson:
        setupLesson();
        break;
    case kGameModePracticeTimedRace:
        setupRandomRoster();
        break;
    case kGameModeDemo:
        setupComputers();
        break;
    case kGameModePracticeKnockdown:
        Roster.NumPlayers = 6;
        setupRace();
        break;
    case kGameModePracticeShowoff:
        setupVersus();
        break;
    case kGameModePracticeFreeride:
    default:
        setupVersus();
        break;
    }
}
#endif

INCLUDE_ASM("main/gamedata", resetRecord__9cGameDataP9tRiderDefP12tRiderRecord);
#ifdef SKIP_ASM
// A rider's set-up as it is in a new game.
void cGameData::resetRecord(tRiderDef* rider, tRiderRecord* record)
{
    record->Rider = rider->Rider;
    record->Unknown04 = rider->Unknown1C;
    record->Board = 0;
    record->Stance = rider->Stance;
    record->BloodType = rider->BloodType;
    record->Outfit = 0;
}
#endif

INCLUDE_ASM("main/gamedata", setupFirstPlayer__9cGameData);
#ifdef SKIP_ASM
// Sets the race up for the first player that has a rider, alone. Nothing calls it.
void cGameData::setupFirstPlayer()
{
    for (int i = 0; i < 4; i++) {
        if (Slots[i].Index >= 0) {
            Slots[i].PadConfig = PadConfigs[Slots[i].Index];
            setupRacePlayer(&Slots[i], Roster.Players);
            Roster.NumPlayers = 1;
            break;
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", setupLesson__9cGameData);
#ifdef SKIP_ASM
// Sets the race up for a lesson: the player, and as a second rider the one who demonstrates, by the language.
void cGameData::setupLesson()
{
    for (int i = 0; i < 4; i++) {
        if (Slots[i].Index >= 0) {
            Slots[i].PadConfig = PadConfigs[Slots[i].Index];
            setupRacePlayer(&Slots[i], Roster.Players);
            break;
        }
    }
    switch (gApplication.Language) {
    case kLanguageBritish:
    default:
        setupRacePlayer(&gRiderRecords[kRiderKaori], 0, &Roster.Players[1]);
        break;
    case kLanguageFrench:
        setupRacePlayer(&gRiderRecords[kRiderJP], 0, &Roster.Players[1]);
        break;
    case kLanguageGerman:
        setupRacePlayer(&gRiderRecords[kRiderJurgen], 0, &Roster.Players[1]);
        break;
    case kLanguageAmerican:
        setupRacePlayer(&gRiderRecords[kRiderMac], 0, &Roster.Players[1]);
        break;
    }
    Roster.NumPlayers = 1;
}
#endif

INCLUDE_ASM("main/gamedata", setupRandomRoster__9cGameData);
#ifdef SKIP_ASM
// Fills the roster with six riders at random.
void cGameData::setupRandomRoster()
{
    int order[24];
    int keys[24];

    Roster.NumPlayers = 6;
    int i;
    for (i = 0; i < 24; i++) {
        order[i] = i;
        keys[i] = BXrand();
    }
    SORT_shell(24, keys, order);
    for (i = 0; i < Roster.NumPlayers; i++) {
        setupRacePlayer(&gRiderRecords[order[i]], 0, &Roster.Players[i]);
    }
}
#endif

INCLUDE_ASM("main/gamedata", setupComputers__9cGameData);
#ifdef SKIP_ASM
// Fills the roster with riders at random, as many as the settings allow.
void cGameData::setupComputers()
{
    int order[24];
    int keys[24];

    Roster.NumPlayers = MaxBoarders;
    ASSERT(MaxBoarders >= 1 && MaxBoarders <= 6);
    int i;
    for (i = 0; i < 24; i++) {
        order[i] = i;
        keys[i] = BXrand();
    }
    SORT_shell(24, keys, order);
    for (i = 0; i < Roster.NumPlayers; i++) {
        setupRacePlayer(&gRiderRecords[order[i]], 0, &Roster.Players[i]);
    }
    D_002C4680 = 0;
}
#endif

INCLUDE_ASM("main/gamedata", setupRace__9cGameData);
#ifdef SKIP_ASM
// Descriptive name. The assertion is why GCC forms the address anew at each use.
static inline const tRiderDef& riderRecord(int k)
{
    ASSERT(k >= 0);
    return gRiderRecords[k];
}

// As setupVersus, then fills the rest of the race with riders nobody plays.
void cGameData::setupRace()
{
    ASSERT(Roster.NumPlayers);
    tRiderProgress* career = 0;
    int used = 0;
    int count = 0;
    int i = 0;
    for (; i < 4; i++) {
        if (Slots[i].Index >= 0) {
            int saved = Slots[i].Record->Outfit;
            if (count > 0) {
                for (int j = 0; j < 4;) {
                    if (j != i && Slots[j].Index >= 0 && Slots[j].Record->Rider == Slots[i].Record->Rider &&
                        Slots[j].Record->Outfit == Slots[i].Record->Outfit) {
                        Slots[i].Record->Outfit = (Slots[j].Record->Outfit + 1) % 4;
                    } else {
                        j++;
                    }
                }
            }
            used |= 1 << Slots[i].Record->Rider;
            career = Slots[i].Career;
            Slots[i].PadConfig = PadConfigs[Slots[i].Index];
            setupRacePlayer(&Slots[i], &Roster.Players[count]);
            count++;
            Slots[i].Record->Outfit = saved;
            if (count > Roster.NumPlayers - 1) {
                return;
            }
        }
    }
    for (int k = 0; k < 24; k++) {
        if ((used & (1 << riderRecord(k).Rider)) == 0) {
            if (career) {
                setupRacePlayer(&gRiderRecords[k], reinterpret_cast<const char*>(&career->Rivals[k]),
                              &Roster.Players[count]);
            } else {
                setupRacePlayer(&gRiderRecords[k], 0, &Roster.Players[count]);
            }
            count++;
            if (count > Roster.NumPlayers - 1) {
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", setupVersus__9cGameData);
#ifdef SKIP_ASM
// Fills the roster with the players' riders. Two with the same rider and outfit get different outfits for the race.
void cGameData::setupVersus()
{
    int count = 0;
    for (int i = 0; i < 4; i++) {
        if (Slots[i].Index >= 0) {
            int saved = Slots[i].Record->Outfit;
            if (count > 0) {
                for (int j = 0; j < 4;) {
                    if (j != i && Slots[j].Index >= 0 && Slots[j].Record->Rider == Slots[i].Record->Rider &&
                        Slots[j].Record->Outfit == Slots[i].Record->Outfit) {
                        Slots[i].Record->Outfit = (Slots[j].Record->Outfit + 1) % 4;
                    } else {
                        j++;
                    }
                }
            }
            Slots[i].PadConfig = PadConfigs[Slots[i].Index];
            setupRacePlayer(&Slots[i], &Roster.Players[count]);
            Slots[i].Record->Outfit = saved;
            count++;
        }
    }
    Roster.NumPlayers = count;
}
#endif

INCLUDE_ASM("main/gamedata", getLastRider__9cGameDatai);
#ifdef SKIP_ASM
// The rider a player had in the last race, -1 for none.
int cGameData::getLastRider(int player)
{
    ASSERT(player >= 0);
    int index = findSlot(player);
    if (Slots[index].LastIndex == player) {
        ASSERT(player >= 0);
        ASSERT(static_cast<unsigned int>(Slots[index].Saved.Rider) < 8);
        return Slots[index].Saved.Rider;
    }
    return -1;
}
#endif

INCLUDE_ASM("main/gamedata", findSlot__9cGameDatai);
#ifdef SKIP_ASM
// The number of a player's slot: the player's own.
int cGameData::findSlot(int player)
{
    ASSERT(static_cast<unsigned int>(player) < 4);
    return player;
}
#endif

INCLUDE_ASM("main/gamedata", resetProgress__9cGameDatai);
#ifdef SKIP_ASM
// A rider's progress as it is in a new game: the first course, and the boards and outfits that need no points.
void cGameData::resetProgress(int rider)
{
    resetRecord(&gRiderRecords[rider], &Records[rider]);
    tRiderProgress* career = &Careers[rider];
    for (int i = 0; i < 11; i++) {
        career->Courses[i].IsRaceOpen = kFalse;
        career->Courses[i].IsShowoffOpen = kFalse;
        career->Courses[i].RaceMedal = kMedalNone;
        career->Courses[i].ShowoffMedal = kMedalNone;
    }
    career->Courses[kVenueSnowdream].IsRaceOpen = kTrue;
    career->Courses[kVenueSnowdream].IsShowoffOpen = kTrue;
    career->SpecialBoard = kSpecialBoardNone;
    career->RacePoints = 0;
    career->ShowoffPoints = 0;
    career->ScaledPoints = 0;
    career->OpenBoards = 0;
    career->OpenOutfits = 0;
    for (int i = 0; i < 11; i++) {
        const tBoardInfo* def = &gBoardInfo[rider].Boards[i];
        if (def->PointsToOpen == 0) {
            career->OpenBoards |= 1 << i;
        }
    }
    for (int i = 0; i < 4; i++) {
        const tOutfitDef* outfit = &kOutfits[rider][i];
        if (outfit->PointsToOpen == 0) {
            career->OpenOutfits |= 1 << i;
        }
    }
    averageStats(career->ScaledStats, gRiderRecords[rider].Stats);
    for (int i = 0; i < 4; i++) {
        career->Stats[i] = static_cast<int>(career->ScaledStats[i] * 0.3f + 0.5f);
    }
    for (int i = 0; i < 24; i++) {
        career->Rivals[i].PointsWon = 0;
        career->Rivals[i].SpecialBoard = kSpecialBoardNone;
    }
    HasUnsavedChanges = 1;
}
#endif

INCLUDE_ASM("main/gamedata", allocReplayFile__9cGameData);
#ifdef SKIP_ASM
// Makes the buffer that a replay is loaded into from the memory card.
void cGameData::allocReplayFile()
{
    ASSERT(ReplayBuffer == 0);
    ReplayBuffer = static_cast<char*>(REAL__MEM_alloc("Replay load", 0x177000, 0x10));
}
#endif

INCLUDE_ASM("main/gamedata", freeReplayFile__9cGameData);
#ifdef SKIP_ASM
// Frees it.
void cGameData::freeReplayFile()
{
    REAL__MEM_free(ReplayBuffer);
    ReplayBuffer = 0;
}
#endif

INCLUDE_ASM("main/gamedata", loadReplayRoster__9cGameData);
#ifdef SKIP_ASM
// Takes the roster from the start of a loaded replay.
void cGameData::loadReplayRoster()
{
    int size;
    MEM_copy(&Roster, ReplayBuffer, 0x290);
    // Retail keeps a frame here (no tail call): an assignment to a dead local after the call gives it.
    size = 0x290;
}
#endif

INCLUDE_ASM("main/gamedata", loadReplayFile__9cGameData);
#ifdef SKIP_ASM
// Gives the rest of a loaded replay to the game's replay, and frees the buffer.
void cGameData::loadReplayFile()
{
    if (ReplayBuffer != 0) {
        char* data = ReplayBuffer + 0x290;
        gApplication.getGame()->Replay->load(&data);
        freeReplayFile();
    }
}
#endif

INCLUDE_ASM("main/gamedata", init__12tRecordTableii);
#ifdef SKIP_ASM
// Clears the list, with random riders and no values.
void tRecordTable::init(int highestIsBest, int areTimes)
{
    HighestIsBest = highestIsBest;
    IsTime = areTimes;
    for (int i = 0; i < 5; i++) {
        Entries[i].Name[0] = 0;
        Entries[i].Value = 0;
        Entries[i].SpecialBoard = kSpecialBoardNone;
        Entries[i].Rider = BXrand() & 7;
    }
}
#endif

INCLUDE_ASM("main/gamedata", addEntry__FP12tRecordTableiPC12tRecordEntry);
#ifdef SKIP_ASM
// Enters a value in a course's list; returns the new entry, 0 when the value isn't good enough.
tRecordEntry* addEntry(tRecordTable* part, int value, const tRecordEntry* source)
{
    for (int i = 0; i < 5; i++) {
        tRecordEntry* entry = &part->Entries[i];
        if (part->HighestIsBest) {
            if (entry->Value < value) {
                goto insert;
            }
        } else if (value < entry->Value) {
            goto insert;
        }
        continue;
    insert:
        for (int j = 3; j >= i; j--) {
            part->Entries[j + 1] = part->Entries[j];
        }
        *entry = *source;
        entry->Value = value;
        return entry;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", initStatPoints__9cGameData);
#ifdef SKIP_ASM
void cGameData::initStatPoints()
{
    for (int i = 0; i < 4; i++) {
        if (Slots[i].Index >= 0) {
            tRiderProgress* career = Slots[i].Career;
            ASSERT(career);
            int scaled = career->ScaledPoints;
            PointScale[i] = scaled;
            int points = static_cast<int>(scaled * 0.3f + 0.5f);
            AvailablePoints[i] = points;
            MaxPoints[i] = points;
            if (gMaxStats) {
                MaxPoints[i] = AvailablePoints[i] = 0;
            }
            int left = 0;
            for (int j = 0; j < 4; j++) {
                int stat = career->Stats[j];
                MinStats[i][j] = stat;
                CurrentStats[i][j] = stat;
                MaxStats[i][j] = static_cast<int>(gRiderRecords[Slots[i].Record->Rider].StatScale[j] * 0.3f + 0.5f);
                if (gMaxStats) {
                    CurrentStats[i][j] = MaxStats[i][j];
                    MinStats[i][j] = MaxStats[i][j];
                }
                left += MaxStats[i][j] - CurrentStats[i][j];
            }
            if (left < MaxPoints[i]) {
                MaxPoints[i] = left;
                AvailablePoints[i] = left;
            }
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", resetTrickBooks__9cGameData);
#ifdef SKIP_ASM
// Clears the trick books of all riders.
void cGameData::resetTrickBooks()
{
    for (int i = 0; i < 8; i++) {
        Careers[i].TrickBook.Rider = i;
        Careers[i].TrickBook.Seen[0] = 0;
        Careers[i].TrickBook.Seen[1] = 0;
        Careers[i].TrickBook.New[0] = 0;
        Careers[i].TrickBook.New[1] = 0;
    }
}
#endif

INCLUDE_ASM("main/gamedata", _GLOBAL_$D$gGameData);

INCLUDE_ASM("main/gamedata", _GLOBAL_$I$gGameData);

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
tTip gTips[70] = { 0 };

tNewRecord gNewRecords[5] = { 0 };

// The riders.
tRiderDef gRiderRecords[24] = {
    { kRiderHiro, "Hiro", { 48, 88, 80, 40, 24, 42, 24, 64, 20, 56, 40, 42, 27, 64, 48, 24 },
      { 90, 99, 64, 60 }, 0, 163, 80, 0.8f, kStanceRegular, kBoard_Alpine, 0, static_cast<tTrickInputs>(0),
      kBloodType_APlus, 5 },
    { kRiderKaori, "Kaori", { 24, 48, 94, 20, 30, 32, 44, 72, 40, 72, 94, 32, 46, 48, 50, 36 },
      { 73, 76, 63, 99 }, 0, 150, 60, 0.7f, kStanceRegular, kBoard_Freestyle, 11, static_cast<tTrickInputs>(1),
      kBloodType_BPlus, 2 },
    { kRiderJurgen, "Jurgen", { 20, 40, 80, 47, 46, 21, 22, 64, 28, 40, 48, 36, 25, 94, 95, 25 },
      { 72, 82, 99, 50 }, 0, 195, 95, 1.0f, kStanceRegular, kBoard_BX, 22, static_cast<tTrickInputs>(2),
      kBloodType_ABPlus, 8 },
    { kRiderMac, "Mac", { 28, 56, 88, 32, 32, 28, 47, 40, 48, 94, 88, 26, 41, 40, 56, 47 },
      { 68, 70, 85, 99 }, 0, 165, 65, 0.84f, kStanceRegular, kBoard_Freestyle, 33, static_cast<tTrickInputs>(3),
      kBloodType_OPlus, 7 },
    { kRiderMoby, "Moby", { 44, 95, 72, 36, 42, 36, 28, 61, 22, 48, 80, 26, 28, 66, 84, 25 },
      { 65, 78, 74, 93 }, 0, 172, 75, 0.87f, kStanceGoofy, kBoard_BX, 44, static_cast<tTrickInputs>(4),
      kBloodType_AMinus, 1 },
    { kRiderZoe, "Zoe", { 32, 72, 60, 28, 40, 40, 36, 82, 36, 66, 62, 36, 44, 56, 82, 40 },
      { 84, 84, 78, 80 }, 0, 168, 65, 0.85f, kStanceRegular, kBoard_BX, 55, static_cast<tTrickInputs>(5),
      kBloodType_BMinus, 4 },
    { kRiderJP, "JP", { 36, 55, 56, 20, 28, 20, 40, 88, 50, 80, 56, 38, 42, 80, 72, 44 },
      { 77, 72, 75, 94 }, 0, 177, 85, 0.9f, kStanceGoofy, kBoard_Freestyle, 66, static_cast<tTrickInputs>(6),
      kBloodType_ABMinus, 3 },
    { kRiderElise, "Elise", { 40, 64, 48, 44, 28, 44, 24, 48, 44, 64, 56, 40, 36, 88, 64, 27 },
      { 99, 91, 64, 75 }, 0, 180, 70, 0.94f, kStanceGoofy, kBoard_BX, 77, static_cast<tTrickInputs>(7),
      kBloodType_OMinus, 6 },
    { kRiderLuther, "Luther", { 20, 20, 30, 30, 20, 20, 30, 10, 30, 10, 30, 40, 30, 10, 10, 30 },
      { 65, 65, 65, 65 }, 0, 160, 50, 0.75f, kStanceGoofy, kBoard_BX, 96, static_cast<tTrickInputs>(1),
      kBloodType_OMinus, 0 },
    { kRiderAnton, "Anton", { 30, 30, 20, 20, 30, 30, 30, 30, 30, 30, 10, 30, 10, 30, 20, 30 },
      { 65, 60, 65, 65 }, 0, 150, 55, 0.8f, kStanceRegular, kBoard_BX, 97, static_cast<tTrickInputs>(7),
      kBloodType_OMinus, 0 },
    { kRiderClaude, "Claude", { 20, 30, 30, 30, 20, 20, 30, 10, 30, 30, 30, 40, 30, 30, 10, 30 },
      { 65, 55, 65, 65 }, 0, 140, 40, 0.95f, kStanceRegular, kBoard_Alpine, 98, static_cast<tTrickInputs>(7),
      kBloodType_OMinus, 0 },
    { kRiderMoses, "Moses", { 30, 30, 30, 30, 30, 30, 20, 20, 30, 30, 30, 30, 30, 30, 10, 30 },
      { 60, 55, 65, 65 }, 0, 177, 80, 0.75f, kStanceGoofy, kBoard_Freestyle, 99, static_cast<tTrickInputs>(5),
      kBloodType_OMinus, 0 },
    { kRiderGuy, "Guy", { 30, 30, 10, 30, 10, 30, 30, 20, 20, 20, 20, 50, 30, 30, 10, 10 },
      { 60, 55, 60, 65 }, 0, 175, 60, 0.8f, kStanceRegular, kBoard_Alpine, 100, static_cast<tTrickInputs>(4),
      kBloodType_OMinus, 0 },
    { kRiderSpike, "Spike", { 30, 30, 30, 20, 20, 30, 30, 20, 10, 30, 20, 50, 30, 30, 20, 10 },
      { 50, 55, 65, 65 }, 0, 155, 85, 0.95f, kStanceRegular, kBoard_BX, 101, static_cast<tTrickInputs>(6),
      kBloodType_OMinus, 0 },
    { kRiderMike, "Mike", { 40, 30, 30, 10, 30, 30, 10, 10, 30, 10, 30, 60, 10, 30, 10, 30 },
      { 55, 60, 65, 65 }, 0, 195, 105, 1.0f, kStanceGoofy, kBoard_BX, 102, static_cast<tTrickInputs>(2),
      kBloodType_OMinus, 0 },
    { kRiderRon, "Ron", { 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 10, 30 },
      { 55, 65, 60, 50 }, 0, 180, 103, 0.75f, kStanceRegular, kBoard_Alpine, 103, static_cast<tTrickInputs>(5),
      kBloodType_OMinus, 0 },
    { kRiderTroy, "Troy", { 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 40, 20, 20, 20, 20 },
      { 60, 65, 55, 50 }, 0, 175, 83, 0.8f, kStanceGoofy, kBoard_BX, 104, static_cast<tTrickInputs>(7),
      kBloodType_OMinus, 0 },
    { kRiderWilly, "Willy", { 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 50, 20, 20, 20, 20 },
      { 60, 60, 55, 55 }, 0, 195, 105, 0.9f, kStanceGoofy, kBoard_Freestyle, 105, static_cast<tTrickInputs>(2),
      kBloodType_OMinus, 0 },
    { kRiderPolly, "Polly", { 20, 20, 10, 20, 20, 20, 20, 10, 20, 20, 10, 20, 20, 20, 10, 20 },
      { 55, 55, 55, 55 }, 0, 200, 88, 0.75f, kStanceRegular, kBoard_Alpine, 106, static_cast<tTrickInputs>(1),
      kBloodType_OMinus, 0 },
    { kRiderMacy, "Macy", { 30, 20, 20, 20, 10, 20, 10, 20, 20, 10, 20, 30, 20, 20, 10, 20 },
      { 50, 60, 60, 55 }, 0, 175, 99, 0.9f, kStanceRegular, kBoard_BX, 107, static_cast<tTrickInputs>(0),
      kBloodType_OMinus, 0 },
    { kRiderMolly, "Molly", { 30, 20, 10, 20, 10, 20, 10, 20, 20, 10, 10, 20, 10, 20, 10, 20 },
      { 55, 65, 50, 50 }, 0, 180, 88, 0.75f, kStanceGoofy, kBoard_BX, 108, static_cast<tTrickInputs>(1),
      kBloodType_OMinus, 0 },
    { kRiderChase, "Chase", { 20, 10, 20, 10, 10, 20, 10, 10, 10, 10, 20, 20, 20, 10, 10, 20 },
      { 50, 55, 50, 55 }, 0, 175, 73, 0.8f, kStanceRegular, kBoard_Freestyle, 109, static_cast<tTrickInputs>(5),
      kBloodType_OMinus, 0 },
    { kRiderSaskia, "Saskia", { 30, 10, 10, 10, 10, 10, 20, 10, 20, 10, 10, 20, 10, 20, 10, 10 },
      { 55, 50, 50, 50 }, 0, 160, 55, 0.9f, kStanceRegular, kBoard_Alpine, 110, static_cast<tTrickInputs>(5),
      kBloodType_OMinus, 0 },
    { kRiderRuby, "Ruby", { 40, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 30, 10, 10, 10, 10 },
      { 50, 50, 50, 50 }, 0, 150, 55, 0.8f, kStanceGoofy, kBoard_Freestyle, 111, static_cast<tTrickInputs>(7),
      kBloodType_OMinus, 0 },
};

// The boards each rider can have.
tRiderBoards gBoardInfo[24] = {
    { {
        { "Absolute Zero (Alpine)", 0, kBoard_Alpine, 0, { 40, 41, 26, 25 } },
        { "Titanium TX (Alpine)", 1, kBoard_Alpine, 0, { 40, 41, 26, 25 } },
        { "Graphiter (Alpine)", 2, kBoard_Alpine, 5, { 55, 57, 37, 35 } },
        { "Shogun Slinger (Alpine)", 3, kBoard_Alpine, 10, { 73, 74, 48, 45 } },
        { "Magnate Split (Freestyle)", 4, kBoard_Freestyle, 20, { 38, 49, 59, 88 } },
        { "SSX Chromium (Alpine)", 5, kBoard_Alpine, 35, { 88, 90, 58, 56 } },
        { "Corporate (Freestyle)", 6, kBoard_Freestyle, 45, { 59, 62, 78, 93 } },
        { "Hiranimo C-Type (Alpine)", 7, kBoard_Alpine, 60, { 99, 99, 80, 76 } },
        { "Metal Opus (Alpine)", 8, kBoard_Alpine, 90, { 99, 99, 80, 76 } },
        { "Technician AK (Alpine)", 9, kBoard_Alpine, 120, { 99, 99, 80, 76 } },
        { "Sunflakez (Alpine)", 10, kBoard_Alpine, 180, { 99, 99, 99, 99 } },
    } },
    { {
        { "Neo-Vixen (Freestyle)", 0, kBoard_Freestyle, 0, { 27, 28, 35, 42 } },
        { "Lady Love Bug (Freestyle)", 1, kBoard_Freestyle, 0, { 27, 28, 35, 42 } },
        { "Skyhopper (Freestyle)", 2, kBoard_Freestyle, 5, { 38, 39, 49, 58 } },
        { "Moo Moo 22 (Freestyle)", 3, kBoard_Freestyle, 10, { 49, 51, 64, 76 } },
        { "Alpha (BX)", 4, kBoard_BX, 20, { 67, 74, 60, 43 } },
        { "Princes Pie (Freestyle)", 5, kBoard_Freestyle, 35, { 59, 62, 78, 93 } },
        { "Corporate (BX)", 6, kBoard_BX, 45, { 75, 69, 80, 68 } },
        { "Kaori-animai (Freestyle)", 7, kBoard_Freestyle, 60, { 81, 85, 99, 99 } },
        { "Banana Peeler (Freestyle)", 8, kBoard_Freestyle, 90, { 81, 85, 99, 99 } },
        { "Sumo Trick Stick (Freestyle)", 9, kBoard_Freestyle, 120, { 81, 85, 99, 99 } },
        { "Perpa Traitor (Freestyle)", 10, kBoard_Freestyle, 180, { 99, 99, 99, 99 } },
    } },
    { {
        { "RedBase (BX)", 0, kBoard_BX, 0, { 34, 31, 36, 31 } },
        { "German Scissor (BX)", 1, kBoard_BX, 0, { 34, 31, 36, 31 } },
        { "Otis (BX)", 2, kBoard_BX, 5, { 47, 44, 50, 43 } },
        { "Metaplate (BX)", 3, kBoard_BX, 10, { 62, 57, 65, 56 } },
        { "Alpenshusser (Alpine)", 4, kBoard_Alpine, 20, { 75, 77, 37, 45 } },
        { "Chaotic Crippler (BX)", 5, kBoard_BX, 35, { 75, 69, 80, 68 } },
        { "Corporate (Alpine)", 6, kBoard_Alpine, 45, { 88, 90, 58, 56 } },
        { "Jurganim (BX)", 7, kBoard_BX, 60, { 99, 95, 99, 93 } },
        { "Aionic (BX)", 8, kBoard_BX, 90, { 99, 95, 99, 93 } },
        { "The Boot (BX)", 9, kBoard_BX, 120, { 99, 95, 99, 93 } },
        { "HairSuit (BX)", 10, kBoard_BX, 180, { 99, 99, 99, 99 } },
    } },
    { {
        { "Weiner (Freestyle)", 0, kBoard_Freestyle, 0, { 27, 28, 35, 42 } },
        { "Devilstick (Freestyle)", 1, kBoard_Freestyle, 0, { 27, 28, 35, 42 } },
        { "Razorwire (Freestyle)", 2, kBoard_Freestyle, 5, { 38, 39, 49, 58 } },
        { "Boo Boo (Freestyle)", 3, kBoard_Freestyle, 10, { 49, 51, 64, 76 } },
        { "Spirit (Alpine)", 4, kBoard_Alpine, 20, { 55, 77, 67, 35 } },
        { "Benjamin (Freestyle)", 5, kBoard_Freestyle, 35, { 59, 62, 78, 93 } },
        { "Buzzsaw (BX)", 6, kBoard_BX, 45, { 75, 69, 80, 68 } },
        { "AnimMac (Freestyle)", 7, kBoard_Freestyle, 60, { 81, 85, 99, 99 } },
        { "VeloCity (Freestyle)", 8, kBoard_Freestyle, 90, { 81, 85, 99, 99 } },
        { "WildWest (Freestyle)", 9, kBoard_Freestyle, 120, { 81, 85, 99, 99 } },
        { "Interrupting Pirate (Freestyle)", 10, kBoard_Freestyle, 180, { 99, 99, 99, 99 } },
    } },
    { {
        { "Plasmatic (BX)", 0, kBoard_BX, 0, { 34, 31, 36, 31 } },
        { "Patriot (BX)", 1, kBoard_BX, 0, { 34, 31, 36, 31 } },
        { "Cutting (BX)", 2, kBoard_BX, 5, { 47, 44, 50, 43 } },
        { "Entomology (BX)", 3, kBoard_BX, 10, { 62, 57, 65, 56 } },
        { "Essence (Freestyle)", 4, kBoard_Freestyle, 20, { 78, 49, 69, 88 } },
        { "Greenblade (BX)", 5, kBoard_BX, 35, { 75, 69, 80, 68 } },
        { "Kinoptic (Alpine)", 6, kBoard_Alpine, 45, { 88, 50, 58, 86 } },
        { "AnimMoby (BX)", 7, kBoard_BX, 60, { 99, 95, 99, 93 } },
        { "Datum (BX)", 8, kBoard_BX, 90, { 99, 95, 99, 93 } },
        { "Sloppy Bite (BX)", 9, kBoard_BX, 120, { 99, 95, 99, 93 } },
        { "BlooGoo (BX)", 10, kBoard_BX, 180, { 99, 99, 99, 99 } },
    } },
    { {
        { "Seratonin Screwball (BX)", 0, kBoard_BX, 0, { 34, 31, 36, 31 } },
        { "Anarchy (BX)", 1, kBoard_BX, 0, { 34, 31, 36, 31 } },
        { "Bad Girl (BX)", 2, kBoard_BX, 5, { 47, 44, 50, 43 } },
        { "Lethium Surprise (BX)", 3, kBoard_BX, 10, { 62, 57, 65, 56 } },
        { "Plastic You (Freestyle)", 4, kBoard_Freestyle, 20, { 48, 69, 79, 88 } },
        { "Alien Blues (BX)", 5, kBoard_BX, 35, { 75, 69, 80, 68 } },
        { "Chaos (Freestyle)", 6, kBoard_Freestyle, 45, { 59, 62, 78, 93 } },
        { "Zoanim (BX)", 7, kBoard_BX, 60, { 99, 95, 99, 93 } },
        { "Atomic Crush (BX)", 8, kBoard_BX, 90, { 99, 95, 99, 93 } },
        { "Bomb Dropper (BX)", 9, kBoard_BX, 120, { 99, 95, 99, 93 } },
        { "Righteous Path (BX)", 10, kBoard_BX, 180, { 99, 99, 99, 99 } },
    } },
    { {
        { "ShowStopper (Freestyle)", 0, kBoard_Freestyle, 0, { 27, 28, 35, 42 } },
        { "JetSetter (Freestyle)", 1, kBoard_Freestyle, 0, { 27, 38, 35, 42 } },
        { "Magnate Split (Freestyle)", 2, kBoard_Freestyle, 5, { 38, 39, 49, 58 } },
        { "Eurotech (Freestyle)", 3, kBoard_Freestyle, 10, { 49, 51, 64, 76 } },
        { "Suave (BX)", 4, kBoard_BX, 20, { 77, 44, 50, 73 } },
        { "Resonance (Freestyle)", 5, kBoard_Freestyle, 35, { 59, 62, 78, 93 } },
        { "Chaos Crippler (BX)", 6, kBoard_BX, 45, { 75, 69, 80, 68 } },
        { "JP Ego-anim (Freestyle)", 7, kBoard_Freestyle, 60, { 81, 85, 99, 99 } },
        { "Hucker Special (Freestyle)", 8, kBoard_Freestyle, 90, { 81, 85, 99, 99 } },
        { "Big Poppa (Freestyle)", 9, kBoard_Freestyle, 120, { 81, 85, 99, 99 } },
        { "Crazy Ates (Freestyle)", 10, kBoard_Freestyle, 180, { 99, 99, 99, 99 } },
    } },
    { {
        { "Kamoniwana (BX)", 0, kBoard_BX, 0, { 40, 41, 26, 25 } },
        { "Angel (BX)", 1, kBoard_BX, 0, { 40, 41, 26, 25 } },
        { "SmoothMaker (BX)", 2, kBoard_BX, 5, { 55, 57, 37, 35 } },
        { "Butterfly High (BX)", 3, kBoard_BX, 10, { 73, 74, 48, 45 } },
        { "True Colours (Alpine)", 4, kBoard_Alpine, 20, { 47, 94, 50, 33 } },
        { "Buttercup (BX)", 5, kBoard_BX, 35, { 88, 90, 58, 56 } },
        { "Baby Doll (Freestyle)", 6, kBoard_Freestyle, 45, { 59, 62, 78, 93 } },
        { "Eliseanime (BX)", 7, kBoard_BX, 60, { 99, 99, 80, 76 } },
        { "First Date (BX)", 8, kBoard_BX, 90, { 99, 99, 80, 76 } },
        { "Last Date (BX)", 9, kBoard_BX, 120, { 99, 99, 80, 76 } },
        { "Snobubbles (BX)", 10, kBoard_BX, 180, { 99, 99, 99, 99 } },
    } },
    // The riders nobody plays have none.
};

tBoardDef kBoardDefs[8] = {
    { 0, "Rammstein", 5, { 0, 0, 99, 0 } },
    { 1, "Volt", 20, { 0, 39, 0, 0 } },
    { 2, "Vite 2", 35, { 0, 0, 0, 39 } },
    { 3, "Jacked", 50, { 0, 0, 0, 99 } },
    { 4, "Kikomota", 65, { 39, 0, 0, 0 } },
    { 5, "Omatic", 80, { 0, 0, 39, 0 } },
    { 6, "Peel", 95, { 99, 0, 0, 0 } },
    { 7, "Merqury Wax", 100, { 0, 99, 0, 0 } },
};

// The courses (other units read the same table through their own views of it).
tVenueRecord gVenueRecords[11] = {
    { 0, "Snow Dream", "SNOWDREAM", 8845, "snowdream", "snow" },
    { 1, "Mesa Blanca", "MESABLANCA", 8345, "mesablanca", "mesa" },
    { 2, "Ramstein Blitzschlag", "RAMBL", 8345, "ramstein_blitzschlag", "ramstein" },
    { 3, "Pipe Dream", "PIPEDREAM", 15456, "pipedream", "pipe" },
    { 4, "Tokyo Megaplex", "MEGAPLEX", 6000, "tokyo_megaplex", "megaplex" },
    { 5, "Elysium Alps", "ELYSIUM", 8345, "elysium_alps", "elysium" },
    { 6, "Aloha Ice Jam", "ICEJAM", 8345, "aloha_ice_jam", "aloha" },
    { 7, "Big Air Dome", "BIGAD", 30000, "big_air_dome", "bigair" },
    { 8, "Merquery City", "MERQCITY", 14000, "merquery_city", "merquery" },
    { 9, "Untracked", "UNTRACKED", 66000, "untracked", "untrack" },
    { 10, "Warm Up", "WARMUP", 30000, "warmup", "warmup" },
};

// The grabs of the button combinations, by trick set (tRosterEntry::TrickSet) and board kind.
int kTrickInputs[8][3][15] = {
    {
        { 7, 11, 12, 22, 13, 25, 14, 9, 5, 8, 21, 0, 2, 16, 4 },
        { 7, 11, 12, 22, 13, 25, 14, 9, 5, 8, 2, 0, 6, 16, 4 },
        { 11, 7, 22, 12, 25, 13, 14, 8, 5, 9, 4, 18, 2, 16, 3 },
    },
    {
        { 7, 11, 12, 22, 13, 25, 17, 15, 5, 0, 24, 10, 8, 16, 4 },
        { 11, 7, 22, 12, 25, 13, 14, 5, 21, 10, 0, 8, 2, 16, 4 },
        { 11, 7, 22, 12, 25, 13, 14, 8, 5, 9, 4, 18, 2, 6, 21 },
    },
    {
        { 11, 7, 22, 12, 25, 13, 14, 5, 21, 9, 2, 8, 19, 16, 4 },
        { 7, 11, 12, 22, 13, 25, 20, 21, 6, 9, 16, 1, 2, 8, 19 },
        { 11, 7, 22, 12, 25, 13, 14, 8, 5, 9, 4, 18, 2, 16, 3 },
    },
    {
        { 7, 11, 12, 22, 13, 25, 0, 21, 15, 16, 2, 9, 14, 8, 4 },
        { 11, 7, 22, 12, 25, 13, 24, 5, 21, 23, 20, 19, 9, 2, 4 },
        { 11, 7, 22, 12, 25, 13, 14, 8, 5, 9, 4, 18, 2, 16, 3 },
    },
    {
        { 11, 7, 22, 12, 25, 13, 1, 5, 21, 23, 0, 16, 2, 8, 4 },
        { 7, 11, 12, 22, 13, 25, 23, 15, 5, 8, 2, 10, 19, 9, 4 },
        { 11, 7, 22, 12, 25, 13, 14, 8, 5, 9, 4, 18, 2, 16, 3 },
    },
    {
        { 11, 7, 22, 12, 25, 13, 15, 5, 21, 10, 2, 19, 8, 24, 4 },
        { 7, 11, 12, 22, 13, 25, 17, 0, 5, 24, 6, 10, 2, 23, 4 },
        { 11, 7, 22, 12, 25, 13, 14, 8, 5, 9, 4, 18, 2, 6, 21 },
    },
    {
        { 7, 11, 12, 22, 13, 25, 20, 14, 15, 8, 1, 9, 2, 16, 19 },
        { 11, 7, 22, 12, 25, 13, 15, 5, 21, 9, 2, 16, 6, 8, 4 },
        { 11, 7, 22, 12, 25, 13, 14, 8, 5, 9, 4, 18, 2, 16, 3 },
    },
    {
        { 7, 11, 12, 22, 13, 25, 16, 21, 6, 8, 2, 0, 9, 15, 4 },
        { 7, 11, 12, 22, 13, 25, 16, 21, 6, 8, 2, 0, 9, 15, 4 },
        { 11, 7, 22, 12, 25, 13, 14, 8, 5, 9, 4, 18, 2, 6, 21 },
    },
};

tOutfitDef kOutfits[24][4] = {
    { { "Vapour", 0 }, { "Archtype", 0 }, { "Stealth", 50 }, { "Nemesis", 120 } },
    { { "Blush", 0 }, { "Tango", 0 }, { "Day-Z", 50 }, { "BumbleBee", 120 } },
    { { "November", 0 }, { "Fallout", 0 }, { "Tracker", 50 }, { "Autumn", 120 } },
    { { "Sunday Best", 0 }, { "Camorade", 0 }, { "Macjacket", 50 }, { "G.I.Mojo", 120 } },
    { { "Emperor", 0 }, { "Entomolo", 0 }, { "Anarchist", 50 }, { "EagleEye", 120 } },
    { { "Vivid", 0 }, { "Livid", 0 }, { "Viper", 50 }, { "Olio", 120 } },
    { { "Atlantic", 0 }, { "FlyBoy", 0 }, { "Bandit", 50 }, { "Revolution", 120 } },
    { { "Venus", 0 }, { "Aphrodite", 0 }, { "DoubleTake", 50 }, { "2nd Skin", 120 } },
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
};
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int gFillEquipment = 1;
int gCheatUnlockAll = 0;
int gRidersWalk = 0;
int gUnusedRiderFlag = 0;
tBool gMaxStats = kFalse;
int gCheatBoard = 0;
int gCheatCharacterA = 0;
int gCheatCharacterB = 0;
int D_002C4680 = 0;
#endif
