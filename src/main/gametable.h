#ifndef MAIN_GAMETABLE_H
#define MAIN_GAMETABLE_H

#include "common.h"

// The game-data table gGameData, this game's layout (SSX Tricky's cGameData, its D_0032B390): the one
// declaration of the class, included by every unit that reads it (src/main/gamedata.h includes it too). Each file
// declares `extern cGameData gGameData;` itself. Only what decompiled code uses is declared.

// The base of the table (its constructor and destructor are in main/riderstats; which members are the
// base's isn't known beyond the first).
class cUnknown1572D0 {
public:
    cUnknown1572D0();
    ~cUnknown1572D0();

    /* 0x0000 */ int Unknown0000;
};

// The sub-object at 0x1648 (SSX Tricky's cWorldCircuit; defined in main/raceprogress).
// Six places, then six times (hundredths, as drawn for the riders nobody plays).
struct tHeatResults {
    /* 0x00 */ int Places[6];
    /* 0x18 */ int Times[6];
};

class cWorldCircuit : public cUnknown1572D0 {
public:
    cWorldCircuit();
    ~cWorldCircuit();
    void init(struct tRiderSlot* slot);
    int isLastCourse();
    int hasOpenedUntracked();
    void setup();
    void restartHeats();
    void endRace();
    int nextRace();

    /* 0x04 */ struct tTableOptions* Options; // the table's 0x4
    /* 0x08 */ struct tRaceRoster* Race;
    /* 0x0C */ struct tHeatResults* Results; // the table's 0x1674
    /* 0x10 */ struct tRiderSlot* Slot;
    /* 0x14 */ int Heat;
    /* 0x18 */ float Unknown18;
};

// The riders, by their place in gRiderRecords (descriptive names, from the records). An enum: retail loads a rider's
// number ahead of earlier stores to ints (raiseStat and lowerStat of cGameData, tRaceRider's constructor).
enum tGameRider {
    kRiderNone = -1,
    kRiderHiro = 0,
    kRiderKaori = 1,
    kRiderJurgen = 2,
    kRiderMac = 3,
    kRiderMoby = 4,
    kRiderZoe = 5,
    kRiderJP = 6,
    kRiderElise = 7,
    kRiderLuther = 8,
    kRiderAnton = 9,
    kRiderClaude = 10,
    kRiderMoses = 11,
    kRiderGuy = 12,
    kRiderSpike = 13,
    kRiderMike = 14,
    kRiderRon = 15,
    kRiderTroy = 16,
    kRiderWilly = 17,
    kRiderPolly = 18,
    kRiderMacy = 19,
    kRiderMolly = 20,
    kRiderChase = 21,
    kRiderSaskia = 22,
    kRiderRuby = 23
};

// Descriptive names, all of these: retail's loads and stores of the members pass each other, so they are enums of
// different types (loadRiderModel of cFE3DBoardObject, resetRecord and setupRacePlayer of cGameData). The constants only
// give the range of the values.
enum tRiderStance { kStanceRegular, kStanceGoofy };
// Which of three kinds a board is (descriptive name; the values are only numbered).
enum tBoardKind { tBoardKind_0, tBoardKind_1, tBoardKind_2 };
// Descriptive names; enums because retail's stores of these members don't wait for loads of ints (setupRacePlayer).
enum tSpecialBoard { kSpecialBoard0, kSpecialBoardNone = 8 };
enum tTrickInputs { kTrickInputs0 }; // the table of kTrickInputs a rider's tricks use
enum tControllerSetup { kControllerSetupNone = -1, kControllerSetup0 }; // the options screen's "Controller 1P" and "Controller 2P"
enum tRiderTexture { kRiderTextureNone = -1, kRiderTexture0 };
enum tRiderModel { kRiderModelNone = -1, kRiderModel0 };
enum tRiderVoice { kRiderVoiceNone = -1, kRiderVoice0 }; // what the member is isn't known

// A rider's record (0x18 bytes): eight of them in the options, and two copies in each player slot.
struct tRiderRecord {
    /* 0x00 */ tGameRider Rider;
    /* 0x04 */ unsigned char Unknown04;
    /* 0x08 */ tRiderStance Unknown08;
    /* 0x0C */ tRiderVoice Unknown0C;
    /* 0x10 */ int Outfit; // descriptive name
    /* 0x14 */ int Board; // descriptive name
};

// Four bytes a rider has for each course.
struct tRiderCourseBytes {
    /* 0x0 */ unsigned int A : 8;
    /* 0x1 */ unsigned int B : 8;
    /* 0x2 */ tBool C : 8;
    /* 0x3 */ tBool D : 8;
};

struct tRiderShorts {
    /* 0x0 */ int A : 16;
    /* 0x2 */ int B : 16;
};

// What the game keeps for each of the eight riders (0xC4 bytes at 0xCC).
struct tRiderCareer {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ unsigned char Unknown0C[4];
    /* 0x10 */ unsigned char Unknown10[4];
    /* 0x14 */ tSpecialBoard SpecialBoard; // the board override, 8 for none // descriptive name
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ int Unknown24[2]; // bit sets
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ tRiderCourseBytes Unknown30[11];
    /* 0x5C */ int OpenBoards; // a bit for each board // descriptive name
    /* 0x60 */ int OpenOutfits; // a bit for each outfit // descriptive name
    /* 0x64 */ tRiderShorts Unknown64[24];
};

// One of the four player slots (0x50 bytes at 0x1508).
struct tRiderSlot {
    /* 0x00 */ signed char Index; // -1 when unused
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ char* Name;
    /* 0x10 */ int Unknown10[2]; // bit sets
    /* 0x18 */ tRiderRecord* Record;
    /* 0x1C */ tRiderCareer* Career;
    /* 0x20 */ tRiderRecord Copy;
    /* 0x38 */ tRiderRecord Saved;
};

// An entry of a course's best list (0x18 bytes).
struct tCourseEntry {
    /* 0x00 */ char Name[0xC];
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Rider; // the rider, in gRiderRecords; descriptive name
    /* 0x14 */ int Value;
};

// A best list (0x80 bytes); two for each course.
struct tCoursePart {
    void resetPart(int lowest, int unknown);

    /* 0x00 */ tCourseEntry Entries[5];
    /* 0x78 */ int Unknown78; // whether the lower value is the better one
    /* 0x7C */ int IsTime; // whether the values are times; descriptive name
};

struct tCourseRecords {
    /* 0x00 */ tCoursePart A;
    /* 0x80 */ tCoursePart B;
};

// One of the six players of a race (0x68 bytes at 0x127C).
struct tRacePlayer {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ char Name[0x20];
    /* 0x24 */ int RiderRecord; // the rider's place in gRiderRecords; descriptive name
    // What the rider's model is made from (descriptive names).
    /* 0x28 */ tRiderStance Goofy;
    /* 0x2C */ tBoardKind BoardKind;
    /* 0x30 */ tRiderTexture BoardTextureId;
    /* 0x34 */ tRiderTexture SuitTextureId;
    /* 0x38 */ tRiderModel BodyModelId;
    /* 0x3C */ tRiderTexture HeadTextureId;
    /* 0x40 */ tRiderModel HeadModelId;
    /* 0x44 */ int Unknown44;
    /* 0x48 */ float Unknown48;
    /* 0x4C */ int Unknown4C;
    /* 0x50 */ int Unknown50;
    /* 0x54 */ signed char Rider;
    /* 0x55 */ char Unknown55[7];
    /* 0x5C */ float Unknown5C;
    /* 0x60 */ char Unknown60[8];
};

// Descriptive names: the courses, by their place in gVenueRecords (Tricky's enum, with this game's order: the texts of
// the course screen tell the same). An enum, as retail's stores of one move past stores of ints
// (func_001C0050__23cSelectNextVenueOverlayi).
enum tVenue {
    kVenueNone = -1,
    kVenueSnowdream = 0,
    kVenueMesablanca = 1,
    kVenueRamstein = 2, // cut: it has a record, but no files on the disc
    kVenuePipedream = 3,
    kVenueTokyoMegaplex = 4,
    kVenueElysiumAlps = 5,
    kVenueAlohaIceJam = 6,
    kVenueBigAirDome = 7, // cut too: no menu has it
    kVenueMerquryCity = 8,
    kVenueUntracked = 9,
    kVenueWarmUp = 10 // the lessons' course
};

// The game's modes. The names are SSX Tricky's, from its own table of them; this game has no table, but the results'
// titles (getResultsTitle in ui/overlayman.cpp) name the same modes by the same numbers: single event for 2 and 8,
// knockdown for 0, showoff for 3 and 5, freeride for 1, the lessons for 6 and the circuit's rounds for 4. 7 and 9 are
// Tricky's alone. An enum for the same reason as tVenue; func_00163BB8 has a mask of venues for each.
enum tGameMode {
    kGameModePracticeKnockdown = 0,
    kGameModePracticeFreeride = 1,
    kGameModePracticeRace = 2,
    kGameModePracticeShowoff = 3,
    kGameModeCircuitRace = 4,
    kGameModeCircuitShowoff = 5,
    kGameModeLesson = 6,
    kGameModePracticeTimedRace = 7,
    kGameModeDemo = 8,
    kGameModeTest = 9
};

// The part of the table from 0x1278, gRoster by its own symbol (0x290 bytes: the replay saves it as one
// block): the race being set up. SSX Tricky's tRaceRoster; the second name of a member is the one Tricky's
// offsets give it, which src/ai still uses.
struct tRaceRoster {
    // Descriptive names.
    int getCourse() const { return Track; }
    int getTrack() const { return Track; }
    int getMode() const { return Mode; }

    /* 0x000 */ int NumPlayers;
    /* 0x004 */ tRacePlayer Players[6];
    /* 0x274 */ tVenue Track;
    /* 0x278 */ tGameMode Mode;
    /* 0x27C */ int Unknown27C;
    /* 0x280 */ int Unknown280;
    /* 0x284 */ int Unknown284; // the heat in the low half
    /* 0x288 */ char Unknown288[4];
    /* 0x28C */ int Unknown28C;
};

// A rider's statistics of a race (0x74 bytes): cRiderMetrix keeps them from its 0x60 on. Descriptive names,
// from the text that the result screens show beside each.
struct tRiderResult {
    /* 0x00 */ int SpinDegrees; // shown divided by 180
    /* 0x04 */ int FlipDegrees; // shown divided by 360
    /* 0x08 */ int NumGrabs;
    /* 0x0C */ int NumRails;
    /* 0x10 */ int TricksLanded;
    /* 0x14 */ int Resets;
    /* 0x18 */ int Wipeouts;
    /* 0x1C */ char Unknown1C[0x28];
    /* 0x44 */ int Hits; // riders knocked down (evFrag), and times knocked down
    /* 0x48 */ int Falls;
    /* 0x4C */ float AirTime; // times in seconds
    /* 0x50 */ float GrabTime;
    /* 0x54 */ float RailTime;
    /* 0x58 */ float LongestAir;
    /* 0x5C */ float SpeedSum; // divided by SpeedCount: the average speed shown
    /* 0x60 */ float SpeedCount;
    /* 0x64 */ char Unknown64[4];
    /* 0x68 */ char TrickName[8]; // a tTrickNameDef: what gGenTrickName spells
    /* 0x70 */ int Score;
};

// What a race left: the riders' places and times, then their statistics (name from SSX Tricky).
struct tRaceResults : public tHeatResults {
    /* 0x30 */ tRiderResult Records[6];
};

// The entries of gRiderRecords (0x3C bytes each): the riders.
struct tRiderDef {
    /* 0x00 */ tGameRider Unknown00;
    /* 0x04 */ const char* Name; // the rider's name
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ unsigned char Unknown18[4];
    /* 0x1C */ unsigned char Unknown1C;
    /* 0x1D */ char Unknown1D[3];
    /* 0x20 */ int Unknown20;
    /* 0x24 */ tRiderStance Unknown24;
    /* 0x28 */ int Unknown28;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ tRiderVoice Unknown34;
    /* 0x38 */ int Unknown38;
};

// The entries of kBoardDefs (0x10 bytes each).
struct tBoardDef {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ unsigned char Unknown0C[4];
};

// gBoardInfo: what each rider has for each course (0xDC bytes a rider).
struct tRiderCourseDef {
    /* 0x00 */ int Unknown00[4];
    /* 0x10 */ unsigned char Unknown10[4];
};
struct tRiderCourseDefs {
    /* 0x00 */ tRiderCourseDef Courses[11];
};

struct tAIUnknownStat {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10;
};

// Some of the options, offsets from the table's 0x4: retail reaches these from that address.
struct tTableOptions {
    /* 0x000 */ char Unknown000[0x73C];
    /* 0x73C */ int Unknown73C; // the table's Unknown0740
    /* 0x740 */ int Unknown740[4];
    /* 0x750 */ char Unknown750[0xC];
    /* 0x75C */ int Unknown75C; // the table's Unknown0760
    /* 0x760 */ float Unknown760; // the table's Unknown0764
};

// The part of the table from 0x714 (descriptive name; 0x5C bytes, to the course records).
struct tTableSettings {
    /* 0x00 */ char Unknown00[0x1C];
    /* 0x1C */ int Rumble[2]; // whether each pad rumbles (SSX Tricky's Unknown1670 and Unknown1674)
    /* 0x24 */ char Unknown24[0x30];
    /* 0x54 */ int NumPlayers; // cGameData::Unknown0768
};

// Descriptive names: what cGameData::EventKind has the track screen offer.
enum tEventKind { kEventKind_Single = 0, kEventKind_Circuit = 1, kEventKind_None = 2 };

// Descriptive names: what runs next (cGameData::NextModule); the front end, except for a race.
enum tNextModule {
    kNext_Start = 1, // the front end as the game starts
    kNext_FrontEnd = 2,
    kNext_Race = 4,
    kNext_CharCustom = 8,    // the front end at the rider's screen, between the circuit's races
    kNext_TrackSelect = 0x10 // the front end at the track screen
};

class cGameData : public cUnknown1572D0 {
public:
    cGameData();
    ~cGameData();
    void init();
    void shuffleTips();
    const unsigned short* getNextTip();
    void clearAllNew();
    int isLastCourse();
    int hasOpenedUntracked();
    bool hasCareer(int player);
    int takeSoundOptions();
    void applyOptions();
    void resetOptions();
    tCoursePart* getRecords(int type, int course);
    const unsigned short* getPlaceText(int place);
    void setupSlot(int player, int rider);
    void clearSlot(int player);
    void saveRecords();
    void setupRoster();
    void chooseNextScreen();
    int isRiderOpen(int bit);
    int isCourseExcluded(int bit);
    int isCourseOpen(int course);
    int isThisCourseOpen(int course);
    int hasBoard(int player, int bit);
    int hasOutfit(int player, int bit);
    int hasSpecialBoard(int player, int board);
    bool isSingleEvent();
    int getMedal(int course);
    void resetRider(int player);
    int* getTrickBook(int player);
    int* getNewTricks(int player);
    int countNew(int player);
    tRiderCareer* getProgress(int player);
    int getRiderId(int player);
    int getPoints(int player);
    int raiseStat(int player, int stat);
    int lowerStat(int player, int stat);
    void getStats(int player, tAIUnknownStat* stat);
    void getStatsWithBoard(int player, int course, tAIUnknownStat* stat);
    void getStatsWithSpecialBoard(int player, int board, tAIUnknownStat* stat);
    const unsigned short* getRankText(int player);
    int getRank(int player);
    char* getPlayerName(int player);
    char* setPlayerName(int player, const char* name);
    int getSlotBoardTextureId(int player);
    int getSlotBoardTextureId(int player, int value);
    int getSlotBoardTextureIdWithSpecialBoard(int player, int board);
    int getSlotSuitTextureId(int player);
    int getSlotSuitTextureId(int player, int value);
    int getSlotSuitTextureIdWithSpecialBoard(int player, int board);
    int getSlotBodyModelId(int player);
    int getSlotBodyModelId(int player, int value);
    int getSlotBodyModelIdWithSpecialBoard(int player, int board);
    int getSlotHeadTextureId(int player);
    int getSlotHeadTextureId(int player, int value);
    int getSlotHeadTextureIdWithSpecialBoard(int player, int board);
    int getSlotHeadModelId(int player);
    int getSlotHeadModelId(int player, int value);
    int getSlotHeadModelIdWithSpecialBoard(int player, int board);
    int func_00155A30(int player);
    void func_00155A68(int player, unsigned char value);
    int getOutfit(int player);
    void setOutfit(int player, int value);
    int getBoard(int player);
    void setBoard(int player, int value);
    int func_00155BB0(int player);
    void func_00155BE8(int player, int value);
    int func_00155C30(int player);
    void func_00155C68(int player, int value);
    int getSpecialBoard(int player);
    void setSpecialBoard(int player, int value);
    void endRace();
    void clearNew(int player);
    void fillStats(tRiderSlot* slot, tBoardDef* board, tRiderCourseDef* course, tAIUnknownStat* stat);
    void setupEvent();
    void resetRecord(tRiderDef* rider, tRiderRecord* record);
    void func_00156388();
    void setupLesson();
    void setupRandomRoster();
    void setupComputers();
    void setupRace();
    void setupVersus();
    int getLastRider(int player);
    int findSlot(int player);
    void resetProgress(int rider);
    void allocReplayFile();
    void freeReplayFile();
    void loadReplayRoster();
    void loadReplayFile();
    void initStatPoints();
    void resetTrickBooks();

    // defined in main/riderstats
    bool isShowoffMode(); // descriptive name
    void setupRacePlayer(tRiderSlot* slot, tRacePlayer* player);
    void setupRacePlayer(tRiderDef* rider, const char* name, tRacePlayer* player);
    int getBoardTextureId(int rider, int board, int value);
    int getSuitTextureId(int rider, int board, int value);
    int getBodyModelId(int rider, int board, int value);
    int getHeadTextureId(int rider, int board, int value);
    int getHeadModelId(int rider, int board, int value);
    void averageStats(unsigned char* out, const int* values);

    // Descriptive names; retail forms the address of the table or of the roster first.
    tRaceRoster* getRoster() { return &Roster; }
    tRaceResults* getResults() { return &Results; }
    tTableOptions* getOptions() { return reinterpret_cast<tTableOptions*>(&Unknown0004); }
    tTableSettings* getSettings() { return reinterpret_cast<tTableSettings*>(&MasterVolume); }
    // Where the option menus change them (retail keeps the table's address in a register, so in line).
    int* getIsMono() { return &IsMono; }
    int* getVibration1() { return &Vibration1; }
    int* getVibration2() { return &Vibration2; }
    int* getIsMetric() { return &IsMetric; }
    int* getWidescreen() { return &Widescreen; }
    int* getSplitHorizontal() { return &SplitHorizontal; }
    int* getPadConfig(int i) { return &PadConfigs[i]; }
    int* getAutoLoad() { return &AutoLoad; }
    float* getBrightness() { return &Brightness; }
    int* getMaxBoarders() { return &MaxBoarders; }
    int* getAdvancedReplay() { return &AdvancedReplay; }
    int getTrack() const { return Roster.Track; }
    int getMode() const { return Roster.Mode; }

    // 0x0004-0x1278: the options (0x1274 bytes, cleared as one block)
    /* 0x0004 */ int Unknown0004;
    /* 0x0008 */ int OpenRiders; // a bit set
    /* 0x000C */ tRiderRecord Records[8];
    /* 0x00CC */ tRiderCareer Careers[8];
    /* 0x06EC */ char Names[4][10];
    /* 0x0714 */ float MasterVolume;
    /* 0x0718 */ float MusicVolume;
    /* 0x071C */ float SpeechVolume;
    /* 0x0720 */ float Unknown0720;
    /* 0x0724 */ float SFXVolume;
    /* 0x0728 */ int Unknown0728;
    /* 0x072C */ int IsMono;
    /* 0x0730 */ int Vibration1;
    /* 0x0734 */ int Vibration2;
    /* 0x0738 */ int IsMetric;
    /* 0x073C */ int Widescreen;
    /* 0x0740 */ int SplitHorizontal;
    /* 0x0744 */ int PadConfigs[4];
    /* 0x0754 */ int Unknown0754;
    /* 0x0758 */ int Unknown0758;
    /* 0x075C */ int AutoLoad;
    /* 0x0760 */ int Unknown0760;
    /* 0x0764 */ float Brightness;
    /* 0x0768 */ int MaxBoarders;
    /* 0x076C */ int AdvancedReplay;
    /* 0x0770 */ tCourseRecords Courses[11];
    /* 0x1270 */ char Unknown1270[8];
    /* 0x1278 */ tRaceRoster Roster;
    /* 0x1508 */ tRiderSlot Slots[4];
    /* 0x1648 */ cWorldCircuit Circuit;
    /* 0x1664 */ int HasUnsavedChanges; // set when there is something to save; descriptive name
    /* 0x1668 */ int ReplayPad;
    /* 0x166C */ int EventKind; // a tEventKind
    /* 0x1670 */ int NextModule; // a tNextModule
    /* 0x1674 */ tRaceResults Results; // the race's places and times, and each rider's statistics
    /* 0x195C */ char* ReplayBuffer; // the replay's save buffer
    /* 0x1960 */ int Unknown1960[4];
    /* 0x1970 */ int Unknown1970[4];
    /* 0x1980 */ int Unknown1980[4];
    /* 0x1990 */ int Unknown1990[4][4];
    /* 0x19D0 */ int Unknown19D0[4][4];
    /* 0x1A10 */ int Unknown1A10[4][4];
};

// Descriptive names: the rounds of the circuit. An int: getCircuitRound gives them.
enum tCircuitRound { kRoundTimeTrial = 0, kRoundQuarterFinal = 1, kRoundSemiFinal = 2, kRoundFinal = 3 };
extern "C" int getCircuitRound(cGameData* table); // main/gamedata

// The time of a rider who didn't finish; descriptive name.
enum { kDidNotFinishTime = 50000 };

#endif /* MAIN_GAMETABLE_H */
