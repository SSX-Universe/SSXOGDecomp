#ifndef MAIN_GAMETABLE_H
#define MAIN_GAMETABLE_H

#include "common.h"

// The game-data table gGameData, this game's layout (SSX Tricky's cGameData, its D_0032B390): the one
// declaration of the class, included by every unit that reads it (src/main/gamedata.h includes it too). Each file
// declares `extern cGameData gGameData;` itself. Only what decompiled code uses is declared.

// The base of the table (its constructor and destructor are in main/riderstats; which members are the
// base's isn't known beyond the first). Its constructor fills the equipment tables. The name is SSX Tricky's.
class cRosterFiller {
public:
    cRosterFiller();
    ~cRosterFiller();

    /* 0x0000 */ int Unknown0000; // nothing uses it: the class has no state
};

// The sub-object at 0x1648 (SSX Tricky's cWorldCircuit; defined in main/raceprogress).
// Six places, then six times (hundredths, as drawn for the riders nobody plays).
struct tHeatResults {
    /* 0x00 */ int Places[6];
    /* 0x18 */ int Times[6];
};

class cWorldCircuit : public cRosterFiller {
public:
    cWorldCircuit();
    ~cWorldCircuit();
    void init(struct tPlayerSlot* slot);
    int isLastCourse();
    int hasOpenedUntracked();
    void setup();
    void restartHeats();
    void endRace();
    int nextRace();

    /* 0x04 */ struct tTableOptions* Options; // the table's 0x4
    /* 0x08 */ struct tRaceRoster* Race;
    /* 0x0C */ struct tHeatResults* Results; // the table's 0x1674
    /* 0x10 */ struct tPlayerSlot* Slot;
    /* 0x14 */ int Heat; // 0x18 on: the heats of 24 riders before it are only drawn
    /* 0x18 */ float StartBoost; // what the boost bar holds at the next heat's start, by the place in this one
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
// different types (loadRiderModel of cFE3DBoardObject, resetRecord and setupRacePlayer of cGameData). The constants
// only
// give the range of the values.
enum tRiderStance { kStanceRegular, kStanceGoofy };
// The kinds of board (SSX Tricky's names; those of the boards in gBoardInfo tell the same).
enum tBoardKind { kBoard_BX = 0, kBoard_Freestyle = 1, kBoard_Alpine = 2 };
// Descriptive names; enums because retail's stores of these members don't wait for loads of ints (setupRacePlayer).
// The special boards, after their names in kBoardDefs.
enum tSpecialBoard {
    kSpecialBoardRammstein = 0,
    kSpecialBoardVolt = 1,
    kSpecialBoardVite2 = 2,
    kSpecialBoardJacked = 3,
    kSpecialBoardKikomota = 4,
    kSpecialBoardOmatic = 5,
    kSpecialBoardPeel = 6,
    kSpecialBoardMerquryWax = 7,
    kSpecialBoardNone = 8
};
enum tTrickInputs { kTrickInputs0 }; // the table of kTrickInputs a rider's tricks use
// The options screen's "Controller 1P" and "Controller 2P".
enum tControllerSetup { kControllerSetupNone = -1, kControllerSetup0 };
// Which file each part of a rider is loaded from. Descriptive names; five types and not one, for cRosterFiller's code
// is ordered as it is because the compiler knows that none of the five can be another.
enum tBoardTexture { kBoardTextureNone = -1, kBoardTexture0 };
enum tSuitTexture { kSuitTextureNone = -1, kSuitTexture0 };
enum tHeadTexture { kHeadTextureNone = -1, kHeadTexture0 };
enum tBodyModel { kBodyModelNone = -1, kBodyModel0 };
enum tHeadModel {
    kHeadModelNone = -1,
    // The heads (descriptive names): each rider has two.
    kHead_Hiro = 0,
    kHead_Kaori = 1,
    kHead_Jurgen = 2,
    kHead_Mac = 3,
    kHead_Moby = 4,
    kHead_Zoe = 5,
    kHead_JP = 6,
    kHead_Elise = 7,
    kHead_Hiro2 = 8,
    kHead_Kaori2 = 9,
    kHead_Jurgen2 = 10,
    kHead_Mac2 = 11,
    kHead_Moby2 = 12,
    kHead_Zoe2 = 13,
    kHead_JP2 = 14,
    kHead_Elise2 = 15
};
// The riders' blood types, after the texts of the rider's details (kBloodTypeNames in fe/fe3dtrackselectscreen).
enum tBloodType {
    kBloodType_APlus = 0,
    kBloodType_BPlus = 1,
    kBloodType_ABPlus = 2,
    kBloodType_OPlus = 3,
    kBloodType_AMinus = 4,
    kBloodType_BMinus = 5,
    kBloodType_ABMinus = 6,
    kBloodType_OMinus = 7
};

// A rider's record (0x18 bytes): eight of them in the options, and two copies in each player slot.
struct tRiderRecord {
    /* 0x00 */ tGameRider Rider;
    /* 0x04 */ unsigned char Unknown04; // tRiderDef::Unknown1C
    /* 0x08 */ tRiderStance Stance; // descriptive name
    /* 0x0C */ tBloodType BloodType; // descriptive name
    /* 0x10 */ int Outfit; // descriptive name
    /* 0x14 */ int Board; // descriptive name
};

// What a rider has won and opened on a course (SSX Tricky's names; the medals are tMedal's, in ui/overlays.h).
struct tCourseProgress {
    /* 0x0 */ unsigned int ShowoffMedal : 8;
    /* 0x1 */ unsigned int RaceMedal : 8;
    /* 0x2 */ tBool IsRaceOpen : 8;
    /* 0x3 */ tBool IsShowoffOpen : 8;
};

// How a rider nobody plays gets on in the career of one of the eight (SSX Tricky's names).
struct tRivalProgress {
    /* 0x0 */ int SpecialBoard : 16; // descriptive name
    /* 0x2 */ int PointsWon : 16;
};

// The trick book of a rider: which of its 50 tricks are done, 30 bits to a word (SSX Tricky's class).
struct tTrickBook {
    // Whether a trick, from 0 to 49, is done: both tests, for it is in only one of the sets.
    int isNew(int trick) const
    {
        int high = trick >= 31;
        int bit = high ? trick - 30 : trick;
        return New[high] >> bit & 1;
    }
    int isSeen(int trick) const
    {
        int high = trick >= 31;
        int bit = high ? trick - 30 : trick;
        return Seen[high] >> bit & 1;
    }

    /* 0x00 */ int Rider;
    /* 0x04 */ int Seen[2]; // done and looked at in the trick book since (descriptive name)
    /* 0x0C */ int New[2]; // done, not looked at yet (descriptive name)
    /* 0x14 */ int IsComplete; // set once the news of the whole book has been given
};

// What has been won and opened with each of the eight riders (0xC4 bytes at 0xCC; SSX Tricky's names). "Scaled" are
// the values the race uses (up to 100); the menus show 0.3 of them.
struct tRiderProgress {
    /* 0x00 */ int ScaledPoints; // still to be given to the stats
    /* 0x04 */ int RacePoints; // of the medals; the two together make the rank
    /* 0x08 */ int ShowoffPoints;
    /* 0x0C */ unsigned char ScaledStats[4];
    /* 0x10 */ unsigned char Stats[4];
    /* 0x14 */ tSpecialBoard SpecialBoard; // the board override, 8 for none // descriptive name
    /* 0x18 */ tTrickBook TrickBook;
    /* 0x30 */ tCourseProgress Courses[11];
    /* 0x5C */ int OpenBoards; // a bit for each board // descriptive name
    /* 0x60 */ int OpenOutfits; // a bit for each outfit // descriptive name
    /* 0x64 */ tRivalProgress Rivals[24];
};

// One of the four player slots (0x50 bytes at 0x1508).
struct tPlayerSlot {
    /* 0x00 */ signed char Index; // -1 when unused
    /* 0x04 */ int PadConfig; // the number of the button map file (SSX Tricky's name)
    /* 0x08 */ int LastIndex; // Index in the last race (SSX Tricky's LastId)
    /* 0x0C */ char* Name;
    /* 0x10 */ int NewTricks[2]; // the tricks first done in this race, as tTrickBook::New
    /* 0x18 */ tRiderRecord* Record;
    /* 0x1C */ tRiderProgress* Career;
    /* 0x20 */ tRiderRecord Copy;
    /* 0x38 */ tRiderRecord Saved; // Copy of the last race
};

// An entry of a course's best list (0x18 bytes).
struct tRecordEntry {
    /* 0x00 */ char Name[0xC];
    /* 0x0C */ int SpecialBoard; // the board it was made with, 8 for none; descriptive name
    /* 0x10 */ int Rider; // the rider, in gRiderRecords; descriptive name
    /* 0x14 */ int Value;
};

// A best list (0x80 bytes); two for each course.
struct tRecordTable {
    // Clears the list, for values of which the highest (1) or the lowest (0) is the best.
    void init(int highestIsBest, int areTimes);

    /* 0x00 */ tRecordEntry Entries[5];
    /* 0x78 */ int HighestIsBest; // SSX Tricky's name
    /* 0x7C */ int IsTime; // whether the values are times; descriptive name
};

struct tCourseRecords {
    /* 0x00 */ tRecordTable Race;
    /* 0x80 */ tRecordTable Showoff;
};

// The indices of tRosterEntry::Stats (SSX Tricky's names; the same formulas read the same ones here). Each is 0 to
// 255, and
// the code that uses one turns it into a factor: ability * range / 255 + the least.
enum tRiderAbility {
    kAbility_Acceleration = 0, // the pull to a surface's own speed, and less friction
    kAbility_AirAdjust = 2, // how fast the rider shifts in the air
    kAbility_Braking = 3, // the friction of the brake
    kAbility_Collision = 4, // the mass and the force of a punch
    kAbility_Edging = 5, // how hard an edge digs in
    kAbility_GrabSpeed = 6, // how fast the hand gets to the board
    kAbility_GateStart = 7, // the rocking in the gate and the start from it
    kAbility_Landing = 8, // how steep a landing may be
    kAbility_JumpPop = 9, // how high a jump goes
    kAbility_Prewind = 10, // how fast the prewind goes
    kAbility_Speed = 11, // less friction at high speed
    kAbility_Spin = 12, // how fast spins and flips are
    kAbility_BoostKeep = 13, // how slowly the boost runs out
    kAbility_Trick = 15, // the boost a trick earns; how often a computer rider does one
    kNumAbilities = 16
};

// The four stats that the menus show of them, each the average of some (kStatAverages). Descriptive names, from the
// texts
// beside the bars.
enum tShownStat { kStat_Edging = 0, kStat_Speed = 1, kStat_Stability = 2, kStat_Tricks = 3, kNumStats = 4 };

// One of the six riders of a race as they were set up (0x68 bytes at 0x127C). SSX Tricky's class and names; its later
// members differ. The enums are because retail's stores of these members don't wait for loads of ints
// (setupRacePlayer).
class tRosterEntry {
public:
    /* 0x00 */ int Index; // its place in the roster, -1 when unused
    /* 0x04 */ char Name[0xA];
    /* 0x0E */ unsigned char Stats[kNumAbilities]; // 0 to 255
    /* 0x1E */ unsigned char Unknown1E; // of the rider's record, 0 for all; nothing reads it
    /* 0x1F */ unsigned char Height; // in centimetres; nothing reads it; descriptive name
    /* 0x20 */ unsigned char Weight; // in kilograms: cBoarder::getMass
    /* 0x24 */ int RiderRecord; // the rider's place in gRiderRecords, a tGameRider; descriptive name
    /* 0x28 */ tRiderStance Goofy; // which foot is in front, IsRidingFakie at the start; descriptive name
    /* 0x2C */ tBoardKind BoardKind;
    // Which of its files each of these is loaded from (descriptive names).
    /* 0x30 */ tBoardTexture BoardTextureId;
    /* 0x34 */ tSuitTexture SuitTextureId;
    /* 0x38 */ tBodyModel BodyModelId;
    /* 0x3C */ tHeadTexture HeadTextureId;
    /* 0x40 */ tHeadModel HeadModelId;
    /* 0x44 */ tTrickInputs TrickSet; // the rider's row of kTrickInputs, and which of the eight's finish clips are used
    /* 0x48 */ float Scale; // the rider's model and spheres are drawn and tested with it
    /* 0x4C */ unsigned char Speaker; // the number of the rider's voice for the speech, 0 for none of the eight
    /* 0x50 */ tSpecialBoard SpecialBoard; // descriptive name
    /* 0x54 */ signed char Rider; // the player's slot, -1 for a computer rider (SSX Tricky's Slot)
    /* 0x55 */ signed char Unknown55; // this and the next are always -1; only cBoarder asks for it
    /* 0x56 */ signed char Unknown56; // see above
    /* 0x58 */ tControllerSetup PadConfig; // the number of the button map file the player's pad is set up from
    /* 0x5C */ float StartBoost; // what the boost power bar holds at the start of the race
    /* 0x60 */ tBool WalksWithoutBoard;
    /* 0x64 */ tBool Unknown64; // copied from gUnusedRiderFlag; nothing reads it
};

// Descriptive names: the courses, by their place in gVenueRecords (Tricky's enum, with this game's order: the texts of
// the course screen tell the same). An enum, as retail's stores of one move past stores of ints
// (cSelectNextVenueOverlay).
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
// Tricky's alone. An enum for the same reason as tVenue; each has a mask of venues.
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

// Descriptive names, from the texts of the difficulty screen (0x1DB to 0x1DD).
enum tDifficulty { kDifficulty_SemiPro = 0, kDifficulty_Pro = 1, kDifficulty_SuperPro = 2 };

// The part of the table from 0x1278, gRoster by its own symbol (0x290 bytes: the replay saves it as one
// block): the race being set up. SSX Tricky's tRaceRoster; the second name of a member is the one Tricky's
// offsets give it, which src/ai still uses.
struct tRaceRoster {
    // Descriptive names.
    int getCourse() const { return Track; }
    int getTrack() const { return Track; }
    int getMode() const { return Mode; }

    /* 0x000 */ int NumPlayers;
    /* 0x004 */ tRosterEntry Players[6];
    /* 0x274 */ tVenue Track;
    /* 0x278 */ tGameMode Mode;
    /* 0x27C */ int RandomSeed; // SSX Tricky's name
    /* 0x280 */ int AIRandomSeed; // SSX Tricky's name
    // The heat in the low half, the course's place in the circuit in the high one (SSX Tricky's name)
    /* 0x284 */ int HeatAndCourse;
    /* 0x288 */ int CheckSum; // of all this, with 0 here, in a saved replay
    /* 0x28C */ int Difficulty; // a tDifficulty (SSX Tricky's name)
};

// A rider's statistics of a race (0x74 bytes): cRiderMetrix keeps them from its 0x60 on. Descriptive names,
// from the text that the result screens show beside each; those from 0x1C to 0x40 and 0x64 are SSX Tricky's, from the
// members of cRiderMetrix (ai/ridermetrix.cpp counts them).
struct tRiderResult {
    /* 0x00 */ int SpinDegrees; // shown divided by 180
    /* 0x04 */ int FlipDegrees; // shown divided by 360
    /* 0x08 */ int NumGrabs;
    /* 0x0C */ int NumRails;
    /* 0x10 */ int TricksLanded;
    /* 0x14 */ int Resets;
    /* 0x18 */ int Wipeouts;
    /* 0x1C */ int AwardPoints; // the points of the icons on the course, and how many of each icon
    /* 0x20 */ int Awards500;
    /* 0x24 */ int Awards2000;
    /* 0x28 */ int Awards5000;
    /* 0x2C */ int TimeBonuses1; // of one second
    /* 0x30 */ int TimeBonuses5;
    /* 0x34 */ int TimeBonuses10;
    /* 0x38 */ int Multipliers2; // of twice the points
    /* 0x3C */ int Multipliers3;
    /* 0x40 */ int Multipliers5;
    /* 0x44 */ int Hits; // riders knocked down (evFrag), and times knocked down
    /* 0x48 */ int Falls;
    /* 0x4C */ float AirTime; // times in seconds
    /* 0x50 */ float GrabTime;
    /* 0x54 */ float RailTime;
    /* 0x58 */ float LongestAir;
    /* 0x5C */ float SpeedSum; // divided by SpeedCount: the average speed shown
    /* 0x60 */ float SpeedCount;
    /* 0x64 */ int BestTrickPoints; // what the trick below scored
    /* 0x68 */ char TrickName[8]; // a tTrickNameDef: what gGenTrickName spells
    /* 0x70 */ int Score;
};

// What a race left: the riders' places and times, then their statistics (name from SSX Tricky).
struct tRaceResults : public tHeatResults {
    /* 0x30 */ tRiderResult Records[6];
};

// The entries of gRiderRecords (0x3C bytes each): the riders (SSX Tricky's tRiderRecord and its names).
struct tRiderDef {
    /* 0x00 */ tGameRider Rider;
    /* 0x04 */ const char* Name; // the rider's name
    /* 0x08 */ unsigned char Stats[kNumAbilities]; // up to 100
    /* 0x18 */ unsigned char StatScale[4]; // the most of each shown stat
    /* 0x1C */ unsigned char Unknown1C; // 0 for all
    /* 0x1D */ unsigned char Height; // in centimetres; descriptive name
    /* 0x1E */ unsigned char Weight; // in kilograms
    /* 0x20 */ float Scale;
    /* 0x24 */ tRiderStance Stance;
    /* 0x28 */ tBoardKind BoardKind; // of the riders nobody plays; the eight's comes from the board they ride
    /* 0x2C */ int BoardTextureId; // likewise
    /* 0x30 */ tTrickInputs TrickSet;
    /* 0x34 */ tBloodType BloodType; // O- for the riders nobody plays; descriptive name
    /* 0x38 */ unsigned char Speaker;
};
extern tRiderDef gRiderRecords[];

// Descriptive names: the ranks, by their texts (0x1A4 to 0x1C0), and the points of the circuit's medals that each
// needs.
enum tRank {
    kRank_Master = 0,
    kRank_Superstar = 1,
    kRank_Champ = 2,
    kRank_Veteran = 3,
    kRank_Star = 4,
    kRank_Natural = 5,
    kRank_Contender = 6,
    kRank_Sensei = 7,
    kRank_Rookie = 8,
    kRank_Newbie = 9
};
enum tRankPoints {
    kRankPoints_Master = 180,
    kRankPoints_Superstar = 120,
    kRankPoints_Champ = 90,
    kRankPoints_Veteran = 60,
    kRankPoints_Star = 45,
    kRankPoints_Natural = 35,
    kRankPoints_Contender = 20,
    kRankPoints_Sensei = 10,
    kRankPoints_Rookie = 5,
    kRankPoints_Newbie = 0
};

// The special boards, which the points of a rider's rank open.
struct tBoardDef {
    /* 0x00 */ int Index; // descriptive name
    /* 0x04 */ const char* Name;
    /* 0x08 */ int PointsToOpen; // SSX Tricky's name
    /* 0x0C */ unsigned char Bonuses[4]; // for each stat (SSX Tricky's name)
};
extern tBoardDef kBoardDefs[];

// gBoardInfo: the eleven boards each rider can have (0xDC bytes a rider; SSX Tricky's tBoardInfo).
struct tBoardInfo {
    /* 0x00 */ const char* Name; // the board's name
    /* 0x04 */ int Index; // its index among the rider's boards
    /* 0x08 */ int Kind; // a tBoardKind: which of the three tables of kTrickInputs the board uses
    /* 0x0C */ int PointsToOpen;
    /* 0x10 */ unsigned char Bonuses[4]; // for each stat
};
struct tRiderBoards {
    /* 0x00 */ tBoardInfo Boards[11];
};
extern tRiderBoards gBoardInfo[];

// kOutfits: the four outfits each rider can have (descriptive names).
struct tOutfitDef {
    /* 0x0 */ const char* Name;
    /* 0x4 */ int PointsToOpen;
};
extern tOutfitDef kOutfits[][4];

// One of the four stats, as the rider's screen shows it (SSX Tricky's tRiderStat).
struct tRiderStat {
    /* 0x00 */ int Min;
    /* 0x04 */ int Current;
    /* 0x08 */ int SpecialBoardBonus; // descriptive name
    /* 0x0C */ int BoardBonus;
    /* 0x10 */ int Total;
};

// The courses (SSX Tricky's class; descriptive names).
struct tVenueRecord {
    /* 0x00 */ int Id; // a tVenue: the id cModelNameList finds the model by
    /* 0x04 */ const char* Name;
    /* 0x08 */ const char* CapitalName;
    /* 0x0C */ int ShowoffTime; // the time a showoff starts with, in hundredths
    /* 0x10 */ const char* ShortName;
    /* 0x14 */ const char* ModelFile;
};
extern tVenueRecord gVenueRecords[];

// Some of the options, offsets from the table's 0x4: retail reaches these from that address.
struct tTableOptions {
    /* 0x000 */ char Skipped000[0x738];
    /* 0x738 */ int Widescreen;
    /* 0x73C */ int SplitHorizontal;
    /* 0x740 */ int PadConfigs[4];
    /* 0x750 */ int Unknown750[2]; // cGameData::Unknown0754
    /* 0x758 */ int AutoLoad; // cGameData::AutoLoad: saved settings that have 0 here are not taken
    /* 0x75C */ int HUDDetail; // cGameData::HUDDetail
    /* 0x760 */ float Brightness; // 0.5 for normal
    /* 0x764 */ char Skipped764[0x126C - 0x764];
    /* 0x126C */ int Checksum; // of a saved file, with 0 here
    /* 0x1270 */ int SaveVersion; // cGameData::SaveVersion
};

// The part of the table from 0x714 (descriptive name; 0x5C bytes, to the course records).
struct tTableSettings {
    /* 0x00 */ char Skipped00[0x1C];
    /* 0x1C */ int Rumble[2]; // whether each pad rumbles (SSX Tricky's Unknown1670 and Unknown1674)
    /* 0x24 */ char Skipped24[0x30];
    /* 0x54 */ int MaxBoarders; // cGameData::MaxBoarders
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

class cGameData : public cRosterFiller {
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
    tRecordTable* getRecords(int type, int course);
    const unsigned short* getPlaceText(int rank);
    void setupSlot(int player, int rider);
    void clearSlot(int player);
    void saveRecords();
    void setupRoster();
    void chooseNextScreen();
    int isRiderOpen(int rider);
    int isCourseExcluded(int course);
    int isCourseOpen(int course);
    int isThisCourseOpen(int mode);
    int hasBoard(int player, int board);
    int hasOutfit(int player, int outfit);
    int hasSpecialBoard(int player, int board);
    bool isSingleEvent();
    int getMedal(int course);
    void resetRider(int player);
    tTrickBook* getTrickBook(int player);
    int* getNewTricks(int player);
    int countNew(int player);
    tRiderProgress* getProgress(int player);
    int getRiderId(int player);
    int getPoints(int player);
    int raiseStat(int player, int stat);
    int lowerStat(int player, int stat);
    void getStats(int player, tRiderStat* stat);
    void getStatsWithBoard(int player, int ownBoard, tRiderStat* stat);
    void getStatsWithSpecialBoard(int player, int board, tRiderStat* stat);
    const unsigned short* getRankText(int player);
    int getRank(int player); // a tRank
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
    int func_00155A30(int player); // these two get and set Unknown04 of the rider's record; nothing calls them
    void func_00155A68(int player, unsigned char value);
    int getOutfit(int player);
    void setOutfit(int player, int value);
    int getBoard(int player);
    void setBoard(int player, int value);
    int getBloodType(int player); // a tBloodType; descriptive name
    void setBloodType(int player, int value); // descriptive name
    int getStance(int player); // a tRiderStance; descriptive name
    void setStance(int player, int value); // descriptive name
    int getSpecialBoard(int player);
    void setSpecialBoard(int player, int value);
    void endRace();
    void clearNew(int player);
    void fillStats(tPlayerSlot* slot, tBoardDef* specialBoard, tBoardInfo* board, tRiderStat* stat);
    void setupEvent();
    void resetRecord(tRiderDef* rider, tRiderRecord* record);
    void setupFirstPlayer();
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
    bool isCircuitMode(); // descriptive name
    void setupRacePlayer(tPlayerSlot* slot, tRosterEntry* player);
    void setupRacePlayer(tRiderDef* rider, const char* name, tRosterEntry* player);
    int getBoardTextureId(int rider, int board, int value);
    int getSuitTextureId(int rider, int board, int value);
    int getBodyModelId(int rider, int board, int value);
    int getHeadTextureId(int rider, int board, int value);
    int getHeadModelId(int rider, int board, int value);
    void averageStats(unsigned char* out, const unsigned char* values);

    // Descriptive names; retail forms the address of the table or of the roster first.
    tRaceRoster* getRoster() { return &Roster; }
    tRaceResults* getResults() { return &Results; }
    tTableOptions* getOptions() { return reinterpret_cast<tTableOptions*>(&OpenCourses); }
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
    /* 0x0004 */ int OpenCourses; // a bit for each tVenue (SSX Tricky's name)
    /* 0x0008 */ int OpenRiders; // a bit set
    /* 0x000C */ tRiderRecord Records[8];
    /* 0x00CC */ tRiderProgress Careers[8];
    /* 0x06EC */ char Names[4][10];
    /* 0x0714 */ float MasterVolume;
    /* 0x0718 */ float MusicVolume;
    /* 0x071C */ float SpeechVolume;
    /* 0x0720 */ float Unknown0720; // nothing uses it; SSX Tricky has the amount of speech in this place
    /* 0x0724 */ float SFXVolume;
    /* 0x0728 */ int Unknown0728; // nothing uses it
    /* 0x072C */ int IsMono;
    /* 0x0730 */ int Vibration1;
    /* 0x0734 */ int Vibration2;
    /* 0x0738 */ int IsMetric;
    /* 0x073C */ int Widescreen;
    /* 0x0740 */ int SplitHorizontal;
    /* 0x0744 */ int PadConfigs[4];
    /* 0x0754 */ int Unknown0754; // this and the next are 0 in new settings; nothing reads them
    /* 0x0758 */ int Unknown0758;
    /* 0x075C */ int AutoLoad;
    /* 0x0760 */ int HUDDetail; // a tHUDDetail (ui/overlays.h; SSX Tricky's name)
    /* 0x0764 */ float Brightness;
    /* 0x0768 */ int MaxBoarders;
    /* 0x076C */ int AdvancedReplay;
    /* 0x0770 */ tCourseRecords Courses[11];
    /* 0x1270 */ int Checksum; // of the saved options, taken with this word zero
    /* 0x1274 */ int SaveVersion; // written with them; nothing reads it
    /* 0x1278 */ tRaceRoster Roster;
    /* 0x1508 */ tPlayerSlot Slots[4];
    /* 0x1648 */ cWorldCircuit Circuit;
    /* 0x1664 */ int HasUnsavedChanges; // set when there is something to save; descriptive name
    /* 0x1668 */ int ReplayPad;
    /* 0x166C */ int EventKind; // a tEventKind
    /* 0x1670 */ int NextModule; // a tNextModule
    /* 0x1674 */ tRaceResults Results; // the race's places and times, and each rider's statistics
    /* 0x195C */ char* ReplayBuffer; // the replay's save buffer
    /* 0x1960 */ int PointScale[4]; // the scaled points when the screen was opened (SSX Tricky's names, these six)
    /* 0x1970 */ int AvailablePoints[4];
    /* 0x1980 */ int MaxPoints[4];
    /* 0x1990 */ int CurrentStats[4][4];
    /* 0x19D0 */ int MaxStats[4][4];
    /* 0x1A10 */ int MinStats[4][4];
};

// Descriptive names: the rounds of the circuit. An int: getCircuitRound gives them.
enum tCircuitRound { kRoundTimeTrial = 0, kRoundQuarterFinal = 1, kRoundSemiFinal = 2, kRoundFinal = 3 };
extern "C" int getCircuitRound(cGameData* table); // main/gamedata

// The time of a rider who didn't finish; descriptive name.
enum { kDidNotFinishTime = 50000 };

extern tRaceRoster gRoster; // gGameData.Roster by a symbol of its own
extern cGameData gGameData;
// The fifteen grabs of a rider (kIS_...), by trick set and board kind, in the order of cPlayer::setInput's buttons.
extern int kTrickInputs[][3][15];
// A trick of a book (descriptive name): its name and the page it is on.
struct tTrickBookEntry {
    /* 0x0 */ const char* Name;
    /* 0x4 */ int Kind;
};
extern tTrickBookEntry gTrickBookNames[]; // 50 for each book (fe/fe3dflipbookscreen)
extern int kRiderTrickIndex[]; // per rider: which run of 50 entries of gTrickBookNames is theirs
extern int gCheatUnlockAll; // a flag that unlocks everything
extern int gRidersWalk;
extern int gUnusedRiderFlag;
extern tBool gMaxStats;
extern int gCheatBoard;
extern tBoardDef* gBoardsByThreshold[8]; // the special boards, from the cheapest
extern "C" int isTrickPageComplete(const tTrickBook* set, int id);

#endif /* MAIN_GAMETABLE_H */
