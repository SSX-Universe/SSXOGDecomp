// Descriptive file name (the real one isn't known): the race and heat setup, the object at 0x1648 of the table
// (SSX Tricky's cWorldCircuit).
#include "common.h"
#ifdef SKIP_ASM
#include "main/gametable.h"
#include "bxassert.h"
#include "bx/bxutil.h"
#include "ssort.h"
#include "ui/overlaycolours.h"

// An entry of the two lists of six heats.
struct tHeatDef {
    /* 0x00 */ int Track;
    /* 0x04 */ int Unknown04; // both 0, 5, 10 and so on to 25; nothing reads them
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Thresholds[3]; // for gold, silver and bronze: a score, or a place
};

// Descriptive names. cWorldCircuit::Heat counts from kNumCircuitRiders once the heats are drawn: seven heats, the last
// one the final.
enum { kNumCircuitRiders = 24, kEndOfHeats = kNumCircuitRiders + 7 };

// One of the 24 riders of a circuit's heats, six to a heat, and what the heats are sorted by: a random number at first,
// then the place he finished in. Descriptive names.
struct tHeatKey {
    /* 0x0 */ int Rider; // his place in gRiderRecords, -1 for the player
    /* 0x4 */ int Order;
};

extern cGameData gGameData;
extern tHeatDef kCourseOrder[6];
extern tHeatDef kShowoffCourseOrder[6];
extern tBool gUntrackedOpened;
extern int gNumNews;
extern int gHasUnsavedChanges[] asm("D_0027BBFC"); // gGameData.HasUnsavedChanges, by its own address as retail stores it
extern const int kMedalPoints[4]; // what each medal is worth
extern "C" void updateBoardAwards(cWorldCircuit* self, int amount);
extern "C" void recordRaceRewards(cWorldCircuit* self, int before, int after, int medal);
int getShowoffMedal(int value, int track);
int getRaceMedal(int value);
extern "C" void qsort(void* base, int count, int size, int (*compare)(const void*, const void*));

extern tBoardDef* gBoardsByThreshold[8]; // the special boards, from the cheapest
extern tRiderDef gRiderRecords[];
extern tRaceRoster gRoster;


// A piece of news for the results screens (gNews; descriptive names).
enum tNewsType {
    kNewsShowoffOpen,
    kNewsRaceOpen,
    kNewsCourseOpen,
    kNewsRiderOpen,
    kNewsBoardOpen,
    kNewsOutfitOpen,
    kNewsBoardAffordable,
    kNewsLevel,
    kNewsMedal,
    kNewsAllTricks,
    kNewsCount
};
struct tNews {
    /* 0x0 */ int Player;
    /* 0x4 */ tNewsType Type;
    /* 0x8 */ int Value;
};
extern tNews gNews[];

// Descriptive name; a macro, for retail reads the count again after a value's call.
#define ADD_NEWS(player, type, value)                                                                                  \
    {                                                                                                                  \
        gNews[gNumNews].Player = player;                                                                               \
        gNews[gNumNews].Type = type;                                                                                   \
        gNews[gNumNews].Value = value;                                                                                 \
        gNumNews++;                                                                                                    \
    }

// The two words of unlocked courses and riders at the options' start (descriptive names).
struct tUnlockedBits {
    int Words[2];
};
#define UNLOCKED(circuit) (reinterpret_cast<tUnlockedBits*>((circuit)->Options)->Words)

// The riders that gold medals open, one each, in this order (descriptive names).
struct tUnlockList {
    int Items[8];
};

// The bit sets of what a rider has done (main/gamedata's tTrickBook).
struct tTrickBook;
extern "C" int isTrickPageComplete(const tTrickBook* set, int id);
extern tBoardDef kBoardDefs[];
extern tRiderBoards gBoardInfo[];

extern tHeatKey gHeatResultKeys[][6];
int advanceHeatKeys(cWorldCircuit* self);
int setupRace(cWorldCircuit* self);
void randomizeResults(cWorldCircuit* self);
void onNextShowoff(cWorldCircuit* self);
void setupShowoff(cWorldCircuit* self);
unsigned int getHeatKeyRow(cWorldCircuit* self, unsigned int heat);
int setupEntry(cWorldCircuit* self, int player, int rider);

#endif

INCLUDE_ASM("main/raceprogress", func_00159268__Fi);
#ifdef SKIP_ASM
// Nothing calls it.
int func_00159268(int level)
{
    if (level < 2) return 4;
    if (level <= 3) return 5;
    return 6;
}
#endif

INCLUDE_ASM("main/raceprogress", findRaceOrder__FiPi);
#ifdef SKIP_ASM
// A course's place in the circuit of races; the last one for a course that isn't in it.
tHeatDef* findRaceOrder(int track, int* index)
{
    for (*index = 0; *index < 6; (*index)++) {
        if (kCourseOrder[*index].Track == track) {
            return &kCourseOrder[*index];
        }
    }
    return &kCourseOrder[5];
}
#endif

INCLUDE_ASM("main/raceprogress", findShowoffOrder__FiPi);
#ifdef SKIP_ASM
// The same in the circuit of showoffs.
tHeatDef* findShowoffOrder(int track, int* index)
{
    for (*index = 0; *index < 6; (*index)++) {
        if (kShowoffCourseOrder[*index].Track == track) {
            return &kShowoffCourseOrder[*index];
        }
    }
    return &kShowoffCourseOrder[5];
}
#endif

INCLUDE_ASM("main/raceprogress", getShowoffMedal__Fii);
#ifdef SKIP_ASM
// The medal for a score on a course, 0 for gold to kMedalNone.
int getShowoffMedal(int value, int track)
{
    int index;
    tHeatDef* heat = findShowoffOrder(track, &index);
    for (int i = 0; i < 3; i++) {
        if (value >= heat->Thresholds[i]) {
            return i;
        }
    }
    return 3;
}
#endif

INCLUDE_ASM("main/raceprogress", getRaceMedal__Fi);
#ifdef SKIP_ASM
// The medal for a place, from 0.
int getRaceMedal(int value)
{
    int result = 3;
    if (value <= 2) {
        result = value;
    }
    return result;
}
#endif

INCLUDE_ASM("main/raceprogress", compareHeatKeys__FPC8tHeatKeyT0);
#ifdef SKIP_ASM
// For qsort: the order of the riders in the draw, or of their places.
int compareHeatKeys(const tHeatKey* first, const tHeatKey* second)
{
    return first->Order - second->Order;
}
#endif

INCLUDE_ASM("main/raceprogress", __13cWorldCircuit);
#ifdef SKIP_ASM
cWorldCircuit::cWorldCircuit()
{
}
#endif

INCLUDE_ASM("main/raceprogress", _$_13cWorldCircuit);
#ifdef SKIP_ASM
cWorldCircuit::~cWorldCircuit()
{
}
#endif

INCLUDE_ASM("main/raceprogress", init__13cWorldCircuitP11tPlayerSlot);
#ifdef SKIP_ASM
// Starts a player's circuit.
void cWorldCircuit::init(tPlayerSlot* slot)
{
    Heat = 0;
    cGameData* table = &gGameData;
    Options = table->getOptions();
    Race = &table->Roster;
    Results = table->getResults();
    Slot = slot;
}
#endif

INCLUDE_ASM("main/raceprogress", isLastCourse__13cWorldCircuit);
#ifdef SKIP_ASM
// Whether the circuit has no course after this one.
int cWorldCircuit::isLastCourse()
{
    int index;
    if (Race->Mode == kGameModeCircuitRace) {
        findRaceOrder(Race->Track, &index);
        return index == 5;
    }
    if (Race->Mode == kGameModeCircuitShowoff) {
        findShowoffOrder(Race->Track, &index);
        return index == 5;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/raceprogress", hasOpenedUntracked__13cWorldCircuit);
#ifdef SKIP_ASM
// Whether the last race opened Untracked, the hidden course.
int cWorldCircuit::hasOpenedUntracked()
{
    return gUntrackedOpened;
}
#endif

INCLUDE_ASM("main/raceprogress", setup__13cWorldCircuit);
#ifdef SKIP_ASM
// Sets up the next heat that the player is in. At the start the 24 riders are drawn into four heats; the heats he
// isn't in get a result by chance.
void cWorldCircuit::setup()
{
    const tGameMode& mode = Race->Mode; // held by reference: retail loads the enumerator before the store below
    StartBoost = 0.0f;
    if (mode == kGameModeCircuitRace) {
        if (static_cast<unsigned int>(Heat) < kNumCircuitRiders) {
            tHeatKey* keys = gHeatResultKeys[0];
            keys[0].Rider = -1;
            keys[0].Order = BXrand();
            int rider = 0;
            for (int i = 1; i < kNumCircuitRiders; i++) {
                if (gRiderRecords[rider].Rider == Slot->Record->Rider) {
                    rider++;
                }
                keys[i].Rider = rider;
                keys[i].Order = BXrand();
                rider++;
            }
            qsort(gHeatResultKeys, kNumCircuitRiders, sizeof(tHeatKey),
                          reinterpret_cast<int (*)(const void*, const void*)>(compareHeatKeys));
            Heat = kNumCircuitRiders;
        }
        while (!setupRace(this)) {
            randomizeResults(this);
            advanceHeatKeys(this);
            Heat++;
            ASSERT(static_cast<unsigned int>(Heat) < 0x20);
        }
    } else {
        setupShowoff(this);
    }
}
#endif

INCLUDE_ASM("main/raceprogress", restartHeats__13cWorldCircuit);
#ifdef SKIP_ASM
// The next setup draws the heats anew.
void cWorldCircuit::restartHeats()
{
    Heat = 0;
}
#endif

INCLUDE_ASM("main/raceprogress", endRace__13cWorldCircuit);
#ifdef SKIP_ASM
// Descriptive name: gives the rewards and notes whether there were any.
static inline void giveRewards(cWorldCircuit* circuit, int old, int now, int place)
{
    recordRaceRewards(circuit, old, now, place);
    if (gNumNews) {
        ASSERT(gNumNews < 0x33);
        ASSERT(gNumNews >= 0);
        gHasUnsavedChanges[0] = 1;
    }
}

// The end of a race or heat. After a showoff or the final of a race: the medal for the score or the place, the rank and
// stat points for a better one than before, and what they open; otherwise only the news of the trick books.
void cWorldCircuit::endRace()
{
    gNumNews = 0;
    gUntrackedOpened = kFalse;
    if ((Race->Mode != 4 && Race->Mode != 5) || (Race->Mode == 4 && getCircuitRound(&gGameData) != 3)) {
        giveRewards(this, 0, 0, 3);
    } else {
        int best;
        int place = 3;
        if (Race->Mode == 5) {
            best = Slot->Career->Courses[Race->Track].ShowoffMedal;
            place = getShowoffMedal(reinterpret_cast<int*>(Results)[0x28], Race->Track);
        } else {
            best = Slot->Career->Courses[Race->Track].RaceMedal;
            for (int i = 0; i < Race->NumPlayers; i++) {
                if (Race->Players[Results->Places[i]].Rider >= 0) {
                    place = getRaceMedal(i);
                    break;
                }
            }
        }
        int diff = kMedalPoints[place] - kMedalPoints[best];
        int old = Slot->Career->RacePoints + Slot->Career->ShowoffPoints;
        if (place < best) {
            if (Race->Mode == 5) {
                Slot->Career->ShowoffPoints += diff;
                Slot->Career->Courses[Race->Track].ShowoffMedal = place;
            } else {
                Slot->Career->RacePoints += diff;
                Slot->Career->Courses[Race->Track].RaceMedal = place;
            }
            Slot->Career->ScaledPoints += diff;
            updateBoardAwards(this, diff);
            int left = 0;
            for (int j = 0; j < 4; j++) {
                left += gRiderRecords[Slot->Record->Rider].StatScale[j] - Slot->Career->ScaledStats[j];
            }
            if (left < Slot->Career->ScaledPoints) {
                Slot->Career->ScaledPoints = left;
            } else {
                int all = 1;
                for (int k = 0; k < 6; k++) {
                    if (Slot->Career->Courses[kCourseOrder[k].Track].RaceMedal) {
                        all = 0;
                        break;
                    }
                }
                if (all) {
                    for (int m = 0; m < 6; m++) {
                        if (Slot->Career->Courses[kShowoffCourseOrder[m].Track].ShowoffMedal) {
                            all = 0;
                            break;
                        }
                    }
                    if (all) {
                        Slot->Career->ScaledPoints = left;
                    }
                }
            }
        }
        giveRewards(this, old, Slot->Career->RacePoints + Slot->Career->ShowoffPoints, place);
    }
}
#endif

INCLUDE_ASM("main/raceprogress", nextRace__13cWorldCircuit);
#ifdef SKIP_ASM
// After a race: sets the next heat of the player up and returns kNext_Race, or, when he is out or it was the final,
// kNext_CharCustom.
int cWorldCircuit::nextRace()
{
    if (Race->Mode == kGameModeCircuitRace) {
        advanceHeatKeys(this);
        if (++Heat, static_cast<unsigned int>(Heat) < kEndOfHeats) {
            do {
                if (setupRace(this)) {
                    return kNext_Race;
                }
                randomizeResults(this);
                advanceHeatKeys(this);
            } while (++Heat, static_cast<unsigned int>(Heat) < kEndOfHeats);
        }
    } else {
        onNextShowoff(this);
    }
    Heat = 0;
    return kNext_CharCustom;
}
#endif

INCLUDE_ASM("main/raceprogress", recordRaceRewards);
#ifdef SKIP_ASM
// 98.7%: checked against the assembly; the behaviour is the same; only the order of one news entry (course 9) differs
// Records what the race or heat just won: news entries for the trick goals, the next venue, the outfits, boards and
// ranks that the points reach, and the mode's unlocks.
extern "C" void recordRaceRewards(cWorldCircuit* self, int before, int after, int medal)
{
    ASSERT(after >= before);
    if (medal != 3) {
        ADD_NEWS(self->Slot->Index, kNewsMedal, medal);
    }
    int i;
    int j;
    int n;
    for (i = 0; i < 4; i++) {
        if (gGameData.hasCareer(i)) {
            tRiderProgress* career = gGameData.getProgress(i);
            j = 0;
            if (isTrickPageComplete(&career->TrickBook, 0)) {
                if (!(career->OpenOutfits & 4)) {
                    ADD_NEWS(i, kNewsOutfitOpen, 2);
                }
                j = 1;
            }
            if (isTrickPageComplete(&career->TrickBook, 1)) {
                if (!(career->OpenOutfits & 8)) {
                    ADD_NEWS(i, kNewsOutfitOpen, 3);
                }
                j++;
            }
            if (isTrickPageComplete(&career->TrickBook, 2)) {
                j++;
                if (j == 3 && !career->TrickBook.IsComplete) {
                    ADD_NEWS(i, kNewsAllTricks, gGameData.getRiderId(i));
                }
            }
            int value = gGameData.countNew(i);
            if (value > 0) {
                ADD_NEWS(i, kNewsCount, value);
            }
        }
    }
    for (j = 0; j < 4; j++) {
        if (gGameData.hasCareer(j)) {
            tRiderProgress* career = gGameData.getProgress(j);
            n = 0;
            if (isTrickPageComplete(&career->TrickBook, 0)) {
                if (!(career->OpenOutfits & 4)) {
                    career->OpenOutfits |= 4;
                }
                n = 1;
            }
            if (isTrickPageComplete(&career->TrickBook, 1)) {
                if (!(career->OpenOutfits & 8)) {
                    career->OpenOutfits |= 8;
                }
                n++;
            }
            if (isTrickPageComplete(&career->TrickBook, 2)) {
                n++;
                if (n == 3) {
                    career->TrickBook.IsComplete = 1;
                }
            }
        }
    }
    if (before == after) {
        return;
    }
    int rider = self->Slot->Record->Rider;
    int track = self->Race->Track;
    if (self->Race->Mode == 4) {
        int index;
        findRaceOrder(track, &index);
        if (index < 5) {
            track = kCourseOrder[index + 1].Track;
            if (!((UNLOCKED(self)[0] >> track) & 1)) {
                UNLOCKED(self)[0] |= 1 << track;
                ADD_NEWS(self->Slot->Index, kNewsCourseOpen, track);
            }
            if (!self->Slot->Career->Courses[track].IsRaceOpen) {
                self->Slot->Career->Courses[track].IsRaceOpen = kTrue;
                ADD_NEWS(self->Slot->Index, kNewsRaceOpen, track);
            }
        }
    } else {
        int index;
        findShowoffOrder(track, &index);
        if (index < 5) {
            track = kShowoffCourseOrder[index + 1].Track;
            if (!((UNLOCKED(self)[0] >> track) & 1)) {
                UNLOCKED(self)[0] |= 1 << track;
                ADD_NEWS(self->Slot->Index, kNewsCourseOpen, track);
            }
            if (!self->Slot->Career->Courses[track].IsShowoffOpen) {
                self->Slot->Career->Courses[track].IsShowoffOpen = kTrue;
                ADD_NEWS(self->Slot->Index, kNewsShowoffOpen, track);
            }
        }
    }
    int race = kCourseOrder[5].Track;
    int showoff = kShowoffCourseOrder[5].Track;
    if (!self->Slot->Career->Courses[race].RaceMedal && !self->Slot->Career->Courses[showoff].ShowoffMedal) {
        if (!((UNLOCKED(self)[0] >> 9) & 1)) {
            UNLOCKED(self)[0] |= 0x200;
            ADD_NEWS(self->Slot->Index, kNewsCourseOpen, 9);
            gUntrackedOpened = kTrue;
        }
    }
    if (medal == 0) {
        tUnlockList list = { { 3, 4, 7, 1, 2, 6, 5, 0 } };
        for (int i = 0; i < 8; i++) {
            int item = list.Items[i];
            if (!((UNLOCKED(self)[1] >> item) & 1)) {
                UNLOCKED(self)[1] |= 1 << item;
                ADD_NEWS(self->Slot->Index, kNewsRiderOpen, item);
                break;
            }
        }
    }
    int k;
    for (k = 0; k < 11; k++) {
const tBoardInfo* def = &gBoardInfo[rider].Boards[k];
        if (after >= def->PointsToOpen) {
            tRiderProgress* career = self->Slot->Career;
            if (!((career->OpenBoards >> k) & 1)) {
                career->OpenBoards |= 1 << k;
                ADD_NEWS(self->Slot->Index, kNewsBoardOpen, k);
            }
        }
    }
    for (k = 0; k < 8; k++) {
        const tBoardDef* board = k != 8 ? &kBoardDefs[k] : 0;
        if (before < board->PointsToOpen && after >= board->PointsToOpen) {
            ADD_NEWS(self->Slot->Index, kNewsBoardAffordable, k);
        }
    }
    int level = -1;
    if (after >= 180 && before < 180) {
        level = 0;
    }
    if (after >= 120 && before < 120) {
        level = 1;
    }
    if (after >= 90 && before < 90) {
        level = 2;
    }
    if (after >= 60 && before < 60) {
        level = 3;
    }
    if (after >= 45 && before < 45) {
        level = 4;
    }
    if (after >= 35 && before < 35) {
        level = 5;
    }
    if (after >= 20 && before < 20) {
        level = 6;
    }
    if (after >= 10 && before < 10) {
        level = 7;
    }
    if (after >= 5 && before < 5) {
        level = 8;
    }
    if (after >= 0 && before < 0) {
        level = 9;
    }
    if (level >= 0) {
        ADD_NEWS(self->Slot->Index, kNewsLevel, level);
    }
}



#endif

INCLUDE_ASM("main/raceprogress", setupEntry__FP13cWorldCircuitii);
#ifdef SKIP_ASM
// Fills one player of the race: from the player's slot when there is no rider given.
int setupEntry(cWorldCircuit* self, int player, int rider)
{
    ASSERT(player < 6);
    if (rider < 0) {
        tPlayerSlot* slot = self->Slot;
        slot->PadConfig = self->Options->PadConfigs[slot->Index];
        reinterpret_cast<cGameData*>(self)->setupRacePlayer(slot, &self->Race->Players[player]);
        self->Race->Players[player].StartBoost = self->StartBoost;
        return 1;
    }
    reinterpret_cast<cGameData*>(self)->setupRacePlayer(
        &gRiderRecords[rider], reinterpret_cast<const char*>(&self->Slot->Career->Rivals[rider]),
        &self->Race->Players[player]);
    return 0;
}
#endif

INCLUDE_ASM("main/raceprogress", setupShowoff__FP13cWorldCircuit);
#ifdef SKIP_ASM
// A showoff has only the player.
void setupShowoff(cWorldCircuit* self)
{
    tPlayerSlot* slot = self->Slot;
    tRosterEntry* player = self->Race->Players;
    self->Race->NumPlayers = 1;
    slot->PadConfig = self->Options->PadConfigs[slot->Index];
    reinterpret_cast<cGameData*>(self)->setupRacePlayer(slot, player);
}
#endif

INCLUDE_ASM("main/raceprogress", setupRace__FP13cWorldCircuit);
#ifdef SKIP_ASM
// The key row is read from a flat view of the table: the number of players is the row's length.
int setupRace(cWorldCircuit* self)
{
    int result = 0;
    int players = 6;
    self->Race->NumPlayers = players;
    int first = getHeatKeyRow(self, self->Heat) * players;
    int index;
    findRaceOrder(self->Race->Track, &index);
    int heat = self->Heat - 0x18;
    self->Race->HeatAndCourse = heat + (index << 16);
    for (int i = 0; i < 6; i++) {
        if (setupEntry(self, i, gHeatResultKeys[0][first + i].Rider)) {
            result = 1;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("main/raceprogress", getHeatKeyRow__FP13cWorldCircuitUi);
#ifdef SKIP_ASM
// Which row of six riders a heat has: 0 to 3 for the first four heats, 0 and 1 for the semi-finals, 0 for the final.
unsigned int getHeatKeyRow(cWorldCircuit* self, unsigned int heat)
{
    ASSERT(heat >= kNumCircuitRiders);
    do {
        heat -= kNumCircuitRiders;
    } while (0);
    ASSERT(heat < 4); // retail makes this comparison twice
    unsigned int result = heat;
    if (heat >= 4) {
        result -= 6;
        if (heat <= 5) {
            result = heat - 4;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("main/raceprogress", randomizeResults__FP13cWorldCircuit);
#ifdef SKIP_ASM
// A result by chance for a heat without the player: times of 30000 give or take 4500, sorted.
void randomizeResults(cWorldCircuit* self)
{
    int order[8];
    int i;
    for (i = 0; i < self->Race->NumPlayers; i++) {
        int time = BXrand() % 4500u;
        if (BXrand() & 1) {
            time = -time;
        }
        self->Results->Times[i] = time + 30000;
        order[i] = i;
    }
    SORT_shell(self->Race->NumPlayers, self->Results->Times, order);
    for (i = 0; i < self->Race->NumPlayers; i++) {
        self->Results->Places[i] = order[i];
    }
}
#endif

INCLUDE_ASM("main/raceprogress", onNextShowoff__FP13cWorldCircuit);
#ifdef SKIP_ASM
// Empty: a showoff has one round.
void onNextShowoff(cWorldCircuit* self)
{
}
#endif

INCLUDE_ASM("main/raceprogress", advanceHeatKeys__FP13cWorldCircuit);
#ifdef SKIP_ASM
// Puts the heat's finishing order into its keys and, at the end of a round, sorts them for the next: the first three of
// each heat go on. Returns 0 after the final and when the player came fourth or worse (nothing uses it).
int advanceHeatKeys(cWorldCircuit* self)
{
    ASSERT(self->Race->Mode == kGameModeCircuitRace);
    ASSERT(static_cast<unsigned int>(self->Heat) >= kNumCircuitRiders);
    int heat = self->Heat;
    int result = 1;
    ASSERT(self->Race->NumPlayers == 6);
    int row = getHeatKeyRow(self, heat);
    heat -= kNumCircuitRiders;
    for (int i = 0; i < 6; i++) {
        int place = row * 6 + self->Results->Places[i];
        gHeatResultKeys[0][place].Order = i;
        if (gHeatResultKeys[0][place].Rider < 0) {
            if (i == 0) {
                self->StartBoost = 0.83299613f;
            } else if (i == 1) {
                self->StartBoost = 0.33362994f;
            } else if (i == 2) {
                self->StartBoost = 0.16681497f;
            } else {
                result = 0;
            }
        }
    }
    if (heat == 3) {
        qsort(gHeatResultKeys, 12, sizeof(tHeatKey), reinterpret_cast<int (*)(const void*, const void*)>(compareHeatKeys));
        qsort(&gHeatResultKeys[2][0], 12, sizeof(tHeatKey), reinterpret_cast<int (*)(const void*, const void*)>(compareHeatKeys));
        for (int j = 0; j < 6; j++) {
            tHeatKey key = gHeatResultKeys[1][j];
            gHeatResultKeys[1][j] = gHeatResultKeys[2][j];
            gHeatResultKeys[2][j] = key;
        }
    } else if (heat == 5) {
        qsort(gHeatResultKeys, 12, sizeof(tHeatKey), reinterpret_cast<int (*)(const void*, const void*)>(compareHeatKeys));
    } else if (heat == 6) {
        qsort(gHeatResultKeys, 6, sizeof(tHeatKey), reinterpret_cast<int (*)(const void*, const void*)>(compareHeatKeys));
        result = 0;
    }
    return result;
}
#endif

INCLUDE_ASM("main/raceprogress", updateBoardAwards);
#ifdef SKIP_ASM
// The player's rivals keep up with him: each gets the points he won, and one of the last sixteen may get a special
// board that the points reach.
extern "C" void updateBoardAwards(cWorldCircuit* self, int amount)
{
    for (int i = 0; i < kNumCircuitRiders; i++) {
        tRivalProgress* counts = &self->Slot->Career->Rivals[i];
        unsigned short board = self->Slot->Career->Rivals[i].SpecialBoard;
        counts->PointsWon += amount;
        if (board == kSpecialBoardNone && i >= 8) {
            if (counts->PointsWon >= gBoardsByThreshold[0]->PointsToOpen) {
                int n;
                for (n = 1; n < 8; n++) {
                    if (counts->PointsWon < gBoardsByThreshold[n]->PointsToOpen) {
                        break;
                    }
                }
                if (n == 8 || BXrand() % static_cast<unsigned int>(n) != 0) {
                    counts->SpecialBoard = gBoardsByThreshold[n - 1]->Index;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("main/raceprogress", _GLOBAL_$I$func_00159268__Fi);

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
tHeatDef kCourseOrder[6] = {
    { kVenueSnowdream, 0, 0, { 1, 2, 3 } },
    { kVenueElysiumAlps, 5, 5, { 1, 2, 3 } },
    { kVenueMerquryCity, 10, 10, { 1, 2, 3 } },
    { kVenueMesablanca, 15, 15, { 1, 2, 3 } },
    { kVenueTokyoMegaplex, 20, 20, { 1, 2, 3 } },
    { kVenueAlohaIceJam, 25, 25, { 1, 2, 3 } },
};

tHeatDef kShowoffCourseOrder[6] = {
    { kVenueSnowdream, 0, 0, { 100000, 50000, 10000 } },
    { kVenueElysiumAlps, 5, 5, { 150000, 100000, 50000 } },
    { kVenueMerquryCity, 10, 10, { 90000, 60000, 40000 } },
    { kVenueMesablanca, 15, 15, { 90000, 60000, 30000 } },
    { kVenueTokyoMegaplex, 20, 20, { 120000, 80000, 50000 } },
    { kVenuePipedream, 25, 25, { 150000, 100000, 75000 } },
};

tNews gNews[50] = { 0 };

tHeatKey gHeatResultKeys[4][6] = { 0 };
#endif

#ifdef SKIP_ASM
// The unit's small variables.
tBool gUntrackedOpened = kFalse;
int gNumNews = 0;
#endif

#ifdef SKIP_ASM
const int kMedalPoints[4] = { 15, 10, 5, 0 };
#endif
