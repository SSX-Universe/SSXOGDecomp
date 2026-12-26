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
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Thresholds[3];
};

struct tUnknownKey {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Unknown4;
};

extern cGameData gGameData;
extern tHeatDef kCourseOrder[6];
extern tHeatDef kShowoffCourseOrder[6];
extern tBool gUntrackedOpened;
extern int gNumNews;
extern int D_0027BBFC[];
extern int D_002AF8C0[4]; // what each medal is worth
extern "C" void updateBoardAwards(cWorldCircuit* self, int amount);
extern "C" void recordRaceRewards(cWorldCircuit* self, int before, int after, int medal);
int getShowoffMedal(int value, int track);
int getRaceMedal(int value);
extern "C" void func_0025A770(void* base, int count, int size, int (*compare)(const void*, const void*));

// Descriptive name: the outfit a heat count earns.
struct tOutfitStep {
    /* 0x0 */ unsigned short Outfit;
    /* 0x4 */ int Unknown04;
    /* 0x8 */ int Threshold;
};
extern tOutfitStep* gBoardsByThreshold[8];
extern tRiderDef gRiderRecords[];
extern tRaceRoster D_0027B810;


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

// The items a gold medal unlocks, in order (descriptive names).
struct tUnlockList {
    int Items[8];
};
extern tUnlockList D_002AF8A0;

// The bit sets of what a rider has done (main/gamedata's tRiderDoneSet).
struct tRiderDoneSet;
extern "C" int func_00154B78(const tRiderDoneSet* set, int id);
extern tBoardDef kBoardDefs[];
extern tRiderCourseDefs gBoardInfo[];

extern tUnknownKey gHeatResultKeys[][6];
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
// 72.75%: checked against the assembly; the behaviour is the same; retail keeps the argument in $a1 and builds the
// result with other registers
static inline int heatGroup(int level, int low, int high)
{
    int result = 4;
    if (level >= low) {
        result = level > high ? 6 : 5;
    }
    return result;
}

int func_00159268(int level)
{
    return heatGroup(level, 2, 3);
}
#endif

INCLUDE_ASM("main/raceprogress", findRaceOrder__FiPi);
#ifdef SKIP_ASM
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
int getRaceMedal(int value)
{
    int result = 3;
    if (value <= 2) {
        result = value;
    }
    return result;
}
#endif

INCLUDE_ASM("main/raceprogress", compareHeatKeys__FPC11tUnknownKeyT0);
#ifdef SKIP_ASM
int compareHeatKeys(const tUnknownKey* first, const tUnknownKey* second)
{
    return first->Unknown4 - second->Unknown4;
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

INCLUDE_ASM("main/raceprogress", init__13cWorldCircuitP10tRiderSlot);
#ifdef SKIP_ASM
void cWorldCircuit::init(tRiderSlot* slot)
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
int cWorldCircuit::isLastCourse()
{
    int index;
    if (Race->Mode == 4) {
        findRaceOrder(Race->Track, &index);
        return index == 5;
    }
    if (Race->Mode == 5) {
        findShowoffOrder(Race->Track, &index);
        return index == 5;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/raceprogress", hasOpenedUntracked__13cWorldCircuit);
#ifdef SKIP_ASM
int cWorldCircuit::hasOpenedUntracked()
{
    return gUntrackedOpened;
}
#endif

INCLUDE_ASM("main/raceprogress", setup__13cWorldCircuit);
#ifdef SKIP_ASM
void cWorldCircuit::setup()
{
    const tGameMode& mode = Race->Mode; // held by reference: retail loads the 4 before the store below
    Unknown18 = 0.0f;
    if (mode == 4) {
        if (static_cast<unsigned int>(Heat) < 0x18) {
            tUnknownKey* keys = gHeatResultKeys[0];
            keys[0].Unknown0 = -1;
            keys[0].Unknown4 = BXrand();
            int rider = 0;
            for (int i = 1; i < 0x18; i++) {
                if (gRiderRecords[rider].Unknown00 == Slot->Record->Rider) {
                    rider++;
                }
                keys[i].Unknown0 = rider;
                keys[i].Unknown4 = BXrand();
                rider++;
            }
            func_0025A770(gHeatResultKeys, 0x18, sizeof(tUnknownKey),
                          reinterpret_cast<int (*)(const void*, const void*)>(compareHeatKeys));
            Heat = 0x18;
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
        D_0027BBFC[0] = 1;
    }
}

// The end of a race or heat: the medal for the place, the money for a better medal and the unlocks.
void cWorldCircuit::endRace()
{
    gNumNews = 0;
    gUntrackedOpened = kFalse;
    if ((Race->Mode != 4 && Race->Mode != 5) || (Race->Mode == 4 && func_00154078(&gGameData) != 3)) {
        giveRewards(this, 0, 0, 3);
    } else {
        int best;
        int place = 3;
        if (Race->Mode == 5) {
            best = Slot->Career->Unknown30[Race->Track].A;
            place = getShowoffMedal(reinterpret_cast<int*>(Results)[0x28], Race->Track);
        } else {
            best = Slot->Career->Unknown30[Race->Track].B;
            for (int i = 0; i < Race->NumPlayers; i++) {
                if (Race->Players[Results->Places[i]].Rider >= 0) {
                    place = getRaceMedal(i);
                    break;
                }
            }
        }
        int diff = D_002AF8C0[place] - D_002AF8C0[best];
        int old = Slot->Career->Unknown04 + Slot->Career->Unknown08;
        if (place < best) {
            if (Race->Mode == 5) {
                Slot->Career->Unknown08 += diff;
                Slot->Career->Unknown30[Race->Track].A = place;
            } else {
                Slot->Career->Unknown04 += diff;
                Slot->Career->Unknown30[Race->Track].B = place;
            }
            Slot->Career->Unknown00 += diff;
            updateBoardAwards(this, diff);
            int left = 0;
            for (int j = 0; j < 4; j++) {
                left += gRiderRecords[Slot->Record->Rider].Unknown18[j] - Slot->Career->Unknown0C[j];
            }
            if (left < Slot->Career->Unknown00) {
                Slot->Career->Unknown00 = left;
            } else {
                int all = 1;
                for (int k = 0; k < 6; k++) {
                    if (Slot->Career->Unknown30[kCourseOrder[k].Track].B) {
                        all = 0;
                        break;
                    }
                }
                if (all) {
                    for (int m = 0; m < 6; m++) {
                        if (Slot->Career->Unknown30[kShowoffCourseOrder[m].Track].A) {
                            all = 0;
                            break;
                        }
                    }
                    if (all) {
                        Slot->Career->Unknown00 = left;
                    }
                }
            }
        }
        giveRewards(this, old, Slot->Career->Unknown04 + Slot->Career->Unknown08, place);
    }
}
#endif

INCLUDE_ASM("main/raceprogress", nextRace__13cWorldCircuit);
#ifdef SKIP_ASM
int cWorldCircuit::nextRace()
{
    if (Race->Mode == 4) {
        advanceHeatKeys(this);
        if (++Heat, static_cast<unsigned int>(Heat) < 0x1F) {
            do {
                if (setupRace(this)) {
                    return 4;
                }
                randomizeResults(this);
                advanceHeatKeys(this);
            } while (++Heat, static_cast<unsigned int>(Heat) < 0x1F);
        }
    } else {
        onNextShowoff(this);
    }
    Heat = 0;
    return 8;
}
#endif

INCLUDE_ASM("main/raceprogress", recordRaceRewards);
#ifdef SKIP_ASM
// 98.7%: checked against the assembly; the behaviour is the same; only the order of one news entry (course 9) differs
// Records what the race or heat just won: news entries for the trick goals, the next venue, the outfits, boards and
// levels that the money reaches, and the mode's unlocks.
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
            tRiderCareer* career = gGameData.getProgress(i);
            j = 0;
            if (func_00154B78(reinterpret_cast<tRiderDoneSet*>(&career->Unknown18), 0)) {
                if (!(career->OpenOutfits & 4)) {
                    ADD_NEWS(i, kNewsOutfitOpen, 2);
                }
                j = 1;
            }
            if (func_00154B78(reinterpret_cast<tRiderDoneSet*>(&career->Unknown18), 1)) {
                if (!(career->OpenOutfits & 8)) {
                    ADD_NEWS(i, kNewsOutfitOpen, 3);
                }
                j++;
            }
            if (func_00154B78(reinterpret_cast<tRiderDoneSet*>(&career->Unknown18), 2)) {
                j++;
                if (j == 3 && !career->Unknown2C) {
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
            tRiderCareer* career = gGameData.getProgress(j);
            n = 0;
            if (func_00154B78(reinterpret_cast<tRiderDoneSet*>(&career->Unknown18), 0)) {
                if (!(career->OpenOutfits & 4)) {
                    career->OpenOutfits |= 4;
                }
                n = 1;
            }
            if (func_00154B78(reinterpret_cast<tRiderDoneSet*>(&career->Unknown18), 1)) {
                if (!(career->OpenOutfits & 8)) {
                    career->OpenOutfits |= 8;
                }
                n++;
            }
            if (func_00154B78(reinterpret_cast<tRiderDoneSet*>(&career->Unknown18), 2)) {
                n++;
                if (n == 3) {
                    career->Unknown2C = 1;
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
            if (!self->Slot->Career->Unknown30[track].C) {
                self->Slot->Career->Unknown30[track].C = kTrue;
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
            if (!self->Slot->Career->Unknown30[track].D) {
                self->Slot->Career->Unknown30[track].D = kTrue;
                ADD_NEWS(self->Slot->Index, kNewsShowoffOpen, track);
            }
        }
    }
    int race = kCourseOrder[5].Track;
    int showoff = kShowoffCourseOrder[5].Track;
    if (!self->Slot->Career->Unknown30[race].B && !self->Slot->Career->Unknown30[showoff].A) {
        if (!((UNLOCKED(self)[0] >> 9) & 1)) {
            UNLOCKED(self)[0] |= 0x200;
            ADD_NEWS(self->Slot->Index, kNewsCourseOpen, 9);
            gUntrackedOpened = kTrue;
        }
    }
    if (medal == 0) {
        tUnlockList list = D_002AF8A0;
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
const tRiderCourseDef* def = &gBoardInfo[rider].Courses[k];
        if (after >= def->Unknown00[3]) {
            tRiderCareer* career = self->Slot->Career;
            if (!((career->OpenBoards >> k) & 1)) {
                career->OpenBoards |= 1 << k;
                ADD_NEWS(self->Slot->Index, kNewsBoardOpen, k);
            }
        }
    }
    for (k = 0; k < 8; k++) {
        const tBoardDef* board = k != 8 ? &kBoardDefs[k] : 0;
        if (before < board->Unknown08 && after >= board->Unknown08) {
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
        tRiderSlot* slot = self->Slot;
        slot->Unknown04 = self->Options->Unknown740[slot->Index];
        reinterpret_cast<cGameData*>(self)->setupRacePlayer(slot, &self->Race->Players[player]);
        self->Race->Players[player].Unknown5C = self->Unknown18;
        return 1;
    }
    reinterpret_cast<cGameData*>(self)->setupRacePlayer(
        &gRiderRecords[rider], reinterpret_cast<const char*>(&self->Slot->Career->Unknown64[rider]),
        &self->Race->Players[player]);
    return 0;
}
#endif

INCLUDE_ASM("main/raceprogress", setupShowoff__FP13cWorldCircuit);
#ifdef SKIP_ASM
void setupShowoff(cWorldCircuit* self)
{
    tRiderSlot* slot = self->Slot;
    tRacePlayer* player = self->Race->Players;
    self->Race->NumPlayers = 1;
    slot->Unknown04 = self->Options->Unknown740[slot->Index];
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
    self->Race->Unknown284 = heat + (index << 16);
    for (int i = 0; i < 6; i++) {
        if (setupEntry(self, i, gHeatResultKeys[0][first + i].Unknown0)) {
            result = 1;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("main/raceprogress", getHeatKeyRow__FP13cWorldCircuitUi);
#ifdef SKIP_ASM
// 98.3%: the subtracted heat and its copy are in each other's registers
unsigned int getHeatKeyRow(cWorldCircuit* self, unsigned int heat)
{
    ASSERT(heat >= 0x18);
    heat -= 0x18;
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
void onNextShowoff(cWorldCircuit* self)
{
}
#endif

INCLUDE_ASM("main/raceprogress", advanceHeatKeys__FP13cWorldCircuit);
#ifdef SKIP_ASM
// Puts the heat's finishing order into its keys and sorts them for the next one; returns 0 after the last heat.
int advanceHeatKeys(cWorldCircuit* self)
{
    ASSERT(self->Race->Mode == 4);
    ASSERT(static_cast<unsigned int>(self->Heat) >= 0x18);
    int heat = self->Heat;
    int result = 1;
    ASSERT(self->Race->NumPlayers == 6);
    int row = getHeatKeyRow(self, heat);
    heat -= 0x18;
    for (int i = 0; i < 6; i++) {
        int place = row * 6 + self->Results->Places[i];
        gHeatResultKeys[0][place].Unknown4 = i;
        if (gHeatResultKeys[0][place].Unknown0 < 0) {
            if (i == 0) {
                self->Unknown18 = 0.83299613f;
            } else if (i == 1) {
                self->Unknown18 = 0.33362994f;
            } else if (i == 2) {
                self->Unknown18 = 0.16681497f;
            } else {
                result = 0;
            }
        }
    }
    if (heat == 3) {
        func_0025A770(gHeatResultKeys, 12, sizeof(tUnknownKey), reinterpret_cast<int (*)(const void*, const void*)>(compareHeatKeys));
        func_0025A770(&gHeatResultKeys[2][0], 12, sizeof(tUnknownKey), reinterpret_cast<int (*)(const void*, const void*)>(compareHeatKeys));
        for (int j = 0; j < 6; j++) {
            tUnknownKey key = gHeatResultKeys[1][j];
            gHeatResultKeys[1][j] = gHeatResultKeys[2][j];
            gHeatResultKeys[2][j] = key;
        }
    } else if (heat == 5) {
        func_0025A770(gHeatResultKeys, 12, sizeof(tUnknownKey), reinterpret_cast<int (*)(const void*, const void*)>(compareHeatKeys));
    } else if (heat == 6) {
        func_0025A770(gHeatResultKeys, 6, sizeof(tUnknownKey), reinterpret_cast<int (*)(const void*, const void*)>(compareHeatKeys));
        result = 0;
    }
    return result;
}
#endif

INCLUDE_ASM("main/raceprogress", updateBoardAwards);
#ifdef SKIP_ASM
extern "C" void updateBoardAwards(cWorldCircuit* self, int amount)
{
    for (int i = 0; i < 0x18; i++) {
        tRiderShorts* counts = &self->Slot->Career->Unknown64[i];
        unsigned short outfit = self->Slot->Career->Unknown64[i].A;
        counts->B += amount;
        if (outfit == 8 && i >= 8) {
            if (counts->B >= gBoardsByThreshold[0]->Threshold) {
                int n;
                for (n = 1; n < 8; n++) {
                    if (counts->B < gBoardsByThreshold[n]->Threshold) {
                        break;
                    }
                }
                if (n == 8 || BXrand() % static_cast<unsigned int>(n) != 0) {
                    counts->A = gBoardsByThreshold[n - 1]->Outfit;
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
    { 0, 0, 0, { 1, 2, 3 } }, { 5, 5, 5, { 1, 2, 3 } }, { 8, 10, 10, { 1, 2, 3 } }, { 1, 15, 15, { 1, 2, 3 } },
    { 4, 20, 20, { 1, 2, 3 } }, { 6, 25, 25, { 1, 2, 3 } },
};

tHeatDef kShowoffCourseOrder[6] = {
    { 0, 0, 0, { 100000, 50000, 10000 } }, { 5, 5, 5, { 150000, 100000, 50000 } },
    { 8, 10, 10, { 90000, 60000, 40000 } }, { 1, 15, 15, { 90000, 60000, 30000 } },
    { 4, 20, 20, { 120000, 80000, 50000 } }, { 3, 25, 25, { 150000, 100000, 75000 } },
};

tNews gNews[50] = { 0 };

tUnknownKey gHeatResultKeys[4][6] = { 0 };
#endif

#ifdef SKIP_ASM
// The unit's small variables.
tBool gUntrackedOpened = kFalse;
int gNumNews = 0;
#endif
