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
extern int gUntrackedOpened;
extern int gNumNews;
extern int D_0027BBFC[];
extern int D_002AF8C0[4]; // what each medal is worth
extern "C" void func_0015A890(cWorldCircuit* self, int amount);
extern "C" void func_001599D8(cWorldCircuit* self, int before, int after, int medal);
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
struct tNews {
    /* 0x0 */ int Player;
    /* 0x4 */ int Type;
    /* 0x8 */ int Value;
};
extern tNews gNews[];

static inline void addNews(int player, int type, int value)
{
    int index = gNumNews++;
    gNews[index].Player = player;
    gNews[index].Type = type;
    gNews[index].Value = value;
}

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
// 89.75%: checked against the assembly; the behaviour is the same; retail adds the offsets to the table's address;
// ours folds the first into the address
void cWorldCircuit::init(tRiderSlot* slot)
{
    Slot = slot;
    Heat = 0;
    cGameData* table = &gGameData;
    Options = table->getOptions();
    Race = &table->Roster;
    Results = reinterpret_cast<tHeatResults*>(table->Unknown1674);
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
// 97.61%: checked against the assembly; the behaviour is the same; the constant 4 of the mode test is loaded later
// than retail loads it
void cWorldCircuit::setup()
{
    Unknown18 = 0.0f;
    if (Race->Mode == 4) {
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
// 85.2%: checked against the assembly; the behaviour is the same; registers; 12 bytes shorter (ours shares more of
// the career accesses)
// The end of a race or heat: the medal for the place, the money for a better medal and the unlocks.
void cWorldCircuit::endRace()
{
    gNumNews = 0;
    gUntrackedOpened = 0;
    int old;
    int now;
    int place;
    int mode = Race->Mode;
    if ((mode == 4 || mode == 5) && (mode != 4 || func_00154078(&gGameData) == 3)) {
        place = 3;
        int best;
        if (Race->Mode == 5) {
            int track = Race->Track;
            best = Slot->Career->Unknown30[track].A;
            place = getShowoffMedal(reinterpret_cast<int*>(Results)[0x28], track);
        } else {
            best = Slot->Career->Unknown30[Race->Track].B;
            for (int i = 0; i < Race->NumPlayers; i++) {
                if (Race->Players[Results->Places[i]].Rider >= 0) {
                    place = getRaceMedal(i);
                    break;
                }
            }
        }
        int before = D_002AF8C0[best];
        int after = D_002AF8C0[place];
        old = Slot->Career->Unknown04 + Slot->Career->Unknown08;
        int diff = after - before;
        if (place < best) {
            if (Race->Mode == 5) {
                Slot->Career->Unknown08 += diff;
                Slot->Career->Unknown30[Race->Track].A = place;
            } else {
                Slot->Career->Unknown04 += diff;
                Slot->Career->Unknown30[Race->Track].B = place;
            }
            Slot->Career->Unknown00 += diff;
            func_0015A890(this, diff);
            const unsigned char* top =
                reinterpret_cast<const unsigned char*>(&gRiderRecords[Slot->Record->Rider]) + 0x18;
            int left = 0;
            for (int j = 0; j < 4; j++) {
                left += top[j] - Slot->Career->Unknown0C[j];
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
        now = Slot->Career->Unknown04 + Slot->Career->Unknown08;
    } else {
        old = 0;
        now = 0;
        place = 3;
    }
    func_001599D8(this, old, now, place);
    if (gNumNews) {
        ASSERT(gNumNews < 0x33);
        D_0027BBFC[0] = 1;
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

INCLUDE_ASM("main/raceprogress", func_001599D8);
#ifdef SKIP_ASM
// 75.01%: checked against the assembly; the behaviour is the same; registers, the news entries' addressing and the
// venue's outfit byte
// Records what the race or heat just won: news entries for the trick goals, the next venue, the outfits, boards and
// levels that the money reaches, and the mode's unlocks.
extern "C" void func_001599D8(cWorldCircuit* self, int before, int after, int medal)
{
    ASSERT(after >= before);
    if (medal != 3) {
        addNews(self->Slot->Index, 8, medal);
    }
    int player;
    for (player = 0; player < 4; player++) {
        if (gGameData.func_00152EE8(player)) {
            tRiderCareer* career = gGameData.getProgress(player);
            tRiderDoneSet* done = reinterpret_cast<tRiderDoneSet*>(&career->Unknown18);
            int count = 0;
            if (func_00154B78(done, 0)) {
                if (!(career->OpenOutfits & 4)) {
                    addNews(player, 5, 2);
                }
                count = 1;
            }
            if (func_00154B78(done, 1)) {
                if (!(career->OpenOutfits & 8)) {
                    addNews(player, 5, 3);
                }
                count++;
            }
            if (func_00154B78(done, 2)) {
                count++;
                if (count == 3 && !career->Unknown2C) {
                    addNews(player, 9, gGameData.getRiderId(player));
                }
            }
            int value = gGameData.countNew(player);
            if (value > 0) {
                addNews(player, 10, value);
            }
        }
    }
    for (player = 0; player < 4; player++) {
        if (gGameData.func_00152EE8(player)) {
            tRiderCareer* career = gGameData.getProgress(player);
            tRiderDoneSet* done = reinterpret_cast<tRiderDoneSet*>(&career->Unknown18);
            int count = 0;
            if (func_00154B78(done, 0)) {
                if (!(career->OpenOutfits & 4)) {
                    career->OpenOutfits |= 4;
                }
                count = 1;
            }
            if (func_00154B78(done, 1)) {
                if (!(career->OpenOutfits & 8)) {
                    career->OpenOutfits |= 8;
                }
                count++;
            }
            if (func_00154B78(done, 2)) {
                count++;
                if (count == 3) {
                    career->Unknown2C = 1;
                }
            }
        }
    }
    if (before == after) {
        return;
    }
    int rider = self->Slot->Record->Rider;
    int mode = self->Race->Mode;
    int track = self->Race->Track;
    if (mode == 4) {
        int index;
        findRaceOrder(track, &index);
        if (index < 5) {
            int next = kCourseOrder[index + 1].Track;
            int* unlocked = reinterpret_cast<int*>(self->Options);
            if (!((unlocked[0] >> next) & 1)) {
                unlocked[0] |= 1 << next;
                addNews(self->Slot->Index, 2, next);
            }
            tRiderCareer* career = self->Slot->Career;
            if (!career->Unknown30[next].C) {
                career->Unknown30[next].C = 1;
                addNews(self->Slot->Index, 1, next);
            }
        }
    } else {
        int index;
        findShowoffOrder(track, &index);
        if (index < 5) {
            int next = kShowoffCourseOrder[index + 1].Track;
            int* unlocked = reinterpret_cast<int*>(self->Options);
            if (!((unlocked[0] >> next) & 1)) {
                unlocked[0] |= 1 << next;
                addNews(self->Slot->Index, 2, next);
            }
            tRiderCareer* career = self->Slot->Career;
            if (!career->Unknown30[next].D) {
                career->Unknown30[next].D = 1;
                addNews(self->Slot->Index, 0, next);
            }
        }
    }
    tRiderSlot* slot = self->Slot;
    if (!slot->Career->Unknown30[kCourseOrder[5].Track].B &&
        !slot->Career->Unknown30[kShowoffCourseOrder[5].Track].A) {
        int* unlocked = reinterpret_cast<int*>(self->Options);
        if (!((unlocked[0] >> 9) & 1)) {
            unlocked[0] |= 0x200;
            addNews(slot->Index, 2, 9);
            gUntrackedOpened = 1;
        }
    }
    if (medal == 0) {
        tUnlockList list = D_002AF8A0;
        int* unlocked = reinterpret_cast<int*>(self->Options);
        for (int i = 0; i < 8; i++) {
            int item = list.Items[i];
            if (!((unlocked[1] >> item) & 1)) {
                unlocked[1] |= 1 << item;
                addNews(slot->Index, 3, item);
                break;
            }
        }
    }
    int k;
    for (k = 0; k < 11; k++) {
        if (after >= gBoardInfo[rider].Courses[k].Unknown00[3]) {
            tRiderCareer* career = slot->Career;
            if (!((career->OpenBoards >> k) & 1)) {
                career->OpenBoards |= 1 << k;
                addNews(slot->Index, 4, k);
            }
        }
    }
    for (k = 0; k < 8; k++) {
        const tBoardDef* board = k != 8 ? &kBoardDefs[k] : 0;
        if (before < board->Unknown08 && after >= board->Unknown08) {
            addNews(slot->Index, 6, k);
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
        addNews(slot->Index, 7, level);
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
        reinterpret_cast<cGameData*>(self)->func_00158808(slot, &self->Race->Players[player]);
        self->Race->Players[player].Unknown5C = self->Unknown18;
        return 1;
    }
    reinterpret_cast<cGameData*>(self)->func_00158C78(
        &gRiderRecords[rider], reinterpret_cast<const char*>(&self->Slot->Career->Unknown64[rider]),
        &self->Race->Players[player]);
    return 0;
}
#endif

INCLUDE_ASM("main/raceprogress", setupShowoff__FP13cWorldCircuit);
#ifdef SKIP_ASM
// 77.86%: checked against the assembly; the behaviour is the same; the loads of the race, the slot and the options are
// ordered differently
void setupShowoff(cWorldCircuit* self)
{
    tRiderSlot* slot = self->Slot;
    tRacePlayer* player = self->Race->Players;
    self->Race->NumPlayers = 1;
    slot->Unknown04 = self->Options->Unknown740[slot->Index];
    reinterpret_cast<cGameData*>(self)->func_00158808(slot, player);
}
#endif

INCLUDE_ASM("main/raceprogress", setupRace__FP13cWorldCircuit);
#ifdef SKIP_ASM
// 64.22%: checked against the assembly; the behaviour is the same; the key row's address and the call for the heat are
// ordered differently
int setupRace(cWorldCircuit* self)
{
    int result = 0;
    self->Race->NumPlayers = 6;
    tUnknownKey* keys = gHeatResultKeys[getHeatKeyRow(self, self->Heat)];
    int index;
    findRaceOrder(self->Race->Track, &index);
    self->Race->Unknown284 = self->Heat - 0x18 + (index << 16);
    for (int i = 0; i < 6; i++) {
        if (setupEntry(self, i, keys[i].Unknown0)) {
            result = 1;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("main/raceprogress", getHeatKeyRow__FP13cWorldCircuitUi);
#ifdef SKIP_ASM
// 71.08%: checked against the assembly; the behaviour is the same; the last choice is laid out with another branch
unsigned int getHeatKeyRow(cWorldCircuit* self, unsigned int heat)
{
    ASSERT(heat >= 0x18);
    heat -= 0x18;
    unsigned int result = heat;
    if (heat >= 4) {
        result = heat > 5 ? heat - 6 : heat - 4;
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
// 78.25%: checked against the assembly; the behaviour is the same; register use in the loop over the places and the
// swap
// Puts the heat's finishing order into its keys and sorts them for the next one; returns 0 after the last heat.
int advanceHeatKeys(cWorldCircuit* self)
{
    ASSERT(self->Race->Mode == 4);
    int heat = self->Heat;
    ASSERT(static_cast<unsigned int>(heat) >= 0x18);
    ASSERT(self->Race->NumPlayers == 6);
    int result = 1;
    int row = getHeatKeyRow(self, heat);
    heat -= 0x18;
    for (int i = 0; i < 6; i++) {
        gHeatResultKeys[row][self->Results->Places[i]].Unknown4 = i;
        if (gHeatResultKeys[row][self->Results->Places[i]].Unknown0 < 0) {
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
    int (*compare)(const void*, const void*) = reinterpret_cast<int (*)(const void*, const void*)>(compareHeatKeys);
    if (heat == 3) {
        func_0025A770(gHeatResultKeys, 12, sizeof(tUnknownKey), compare);
        func_0025A770(&gHeatResultKeys[2][0], 12, sizeof(tUnknownKey), compare);
        for (int j = 0; j < 6; j++) {
            tUnknownKey key = gHeatResultKeys[1][j];
            gHeatResultKeys[1][j] = gHeatResultKeys[2][j];
            gHeatResultKeys[2][j] = key;
        }
    } else if (heat == 5) {
        func_0025A770(gHeatResultKeys, 12, sizeof(tUnknownKey), compare);
    } else if (heat == 6) {
        func_0025A770(gHeatResultKeys, 6, sizeof(tUnknownKey), compare);
        result = 0;
    }
    return result;
}
#endif

INCLUDE_ASM("main/raceprogress", func_0015A890);
#ifdef SKIP_ASM
// 93.17%: checked against the assembly; the behaviour is the same; the loads of the outfit steps in the search
extern "C" void func_0015A890(cWorldCircuit* self, int amount)
{
    for (int i = 0; i < 0x18; i++) {
        tRiderShorts* counts = &self->Slot->Career->Unknown64[i];
        unsigned short outfit = self->Slot->Career->Unknown64[i].A;
        counts->B += amount;
        if (outfit == 8 && i >= 8) {
            if (counts->B >= gBoardsByThreshold[0]->Threshold) {
                int n = 1;
                if (counts->B >= gBoardsByThreshold[1]->Threshold) {
                    for (n = 2; n < 8; n++) {
                        if (counts->B < gBoardsByThreshold[n]->Threshold) {
                            break;
                        }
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
int gUntrackedOpened = 0;
int gNumNews = 0;
#endif
