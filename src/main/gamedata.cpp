// Descriptive file name (SSX Tricky's). This game's table is gGameData; its code is Tricky's tu_00161720,
// main/gamedata and tu_00166840 in one file. The layout is this game's (main/gametable.h).
#include "common.h"
#ifdef SKIP_ASM
#include "main/gametable.h"
#include "ssort.h"
#include "memfill.h"
#include "sound/bxaudio.h"

struct tTip {
    /* 0x0 */ const unsigned short* Text;
    /* 0x4 */ int Mask;
    /* 0x8 */ int Order; // the sort key, then whether the tip has been shown
};

struct tAudioVolumes {
    /* 0x00000 */ char Unknown00000[0x8B6D8];
    /* 0x8B6D8 */ float Volume[4];
};

struct tUnknown27DDC0 {
    /* 0x0 */ int Unknown00;
    /* 0x4 */ int Unknown04;
};

extern tTip gTips[70];
extern tUnknown27DDC0 D_0027DDC0[][4];
extern cBXAudio* gpBXAudio;
extern "C" int sprintf(char* out, const char* format, ...);
tCourseEntry* addEntry(struct tCoursePart* part, int value, const struct tCourseEntry* source);
extern int D_002C4680;
extern "C" int MEM_checksum(const void* data, int size);
int libc__strlen(const char* text);
extern "C" char* libc__strcpy_newlib_(char* to, const char* from);
int compareTips(const struct tUnknown27BFE8* first, const struct tUnknown27BFE8* second);
extern "C" void func_0025A770(void* base, int count, int size, int (*compare)(const void*, const void*));
#include "bx/appman.h"
#include "main/game.h"
#include "replay/replay.h"
#include "bx/bxutil.h"
#include "realmem.h"
#include "string.h"
#include "bxassert.h"
#include "ui/overlaycolours.h"

class cUnknownTextTable;
const unsigned short* LOCALE_getstr(cUnknownTextTable* table, int id); // the text of a string id

extern tRiderDef gRiderRecords[];
extern tBoardDef kBoardDefs[];
extern tRiderCourseDefs gBoardInfo[];
extern int gCheatUnlockAll; // a flag that unlocks everything
extern int D_002C4670;

cGameData gGameData;

static inline const unsigned short* getText(int id)
{
    return LOCALE_getstr(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), id);
}

static inline const unsigned short* getTextOf(cApplication* app, int id)
{
    return LOCALE_getstr(static_cast<cUnknownTextTable*>(app->TextTable), id);
}

#endif

INCLUDE_ASM("main/gamedata", compareTips__FPC14tUnknown27BFE8T0);
#ifdef SKIP_ASM
// The order of two of the records at gTips, as a sort wants it.
struct tUnknown27BFE8 {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Unknown4;
    /* 0x8 */ int Unknown8;
};

int compareTips(const tUnknown27BFE8* first, const tUnknown27BFE8* second)
{
    return first->Unknown8 - second->Unknown8;
}
#endif

INCLUDE_ASM("main/gamedata", __9cGameData);
#ifdef SKIP_ASM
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
void cGameData::init()
{
    resetOptions();
    initStatPoints();
    Unknown1670 = 1;
    Unknown166C = 2;
    Unknown1668 = 0;
}
#endif

INCLUDE_ASM("main/gamedata", shuffleTips__9cGameData);
#ifdef SKIP_ASM
// 98.70%: differing rows checked against the assembly; the behaviour is the same; retail keeps one more saved register (frame 0x90,
// ours 0x80), so the constants sit in other registers
void cGameData::shuffleTips()
{
    gTips[0].Text = getTextOf(&D_002852F8, 0x1EB);
    gTips[0].Mask = 0x71;
    gTips[0].Order = BXrand();
    gTips[1].Text = getTextOf(&D_002852F8, 0x1FB);
    gTips[1].Mask = 0x71;
    gTips[1].Order = BXrand();
    gTips[2].Text = getTextOf(&D_002852F8, 0x202);
    gTips[2].Mask = 0x71;
    gTips[2].Order = BXrand();
    gTips[3].Text = getTextOf(&D_002852F8, 0x1F6);
    gTips[3].Mask = 0x71;
    gTips[3].Order = BXrand();
    gTips[4].Text = getTextOf(&D_002852F8, 0x1FF);
    gTips[4].Mask = 0x71;
    gTips[4].Order = BXrand();
    gTips[5].Text = getTextOf(&D_002852F8, 0x206);
    gTips[5].Mask = 0x71;
    gTips[5].Order = BXrand();
    gTips[6].Text = getTextOf(&D_002852F8, 0x207);
    gTips[6].Mask = 0x71;
    gTips[6].Order = BXrand();
    gTips[7].Text = getTextOf(&D_002852F8, 0x208);
    gTips[7].Mask = 0x71;
    gTips[7].Order = BXrand();
    gTips[8].Text = getTextOf(&D_002852F8, 0x209);
    gTips[8].Mask = 0x71;
    gTips[8].Order = BXrand();
    gTips[9].Text = getTextOf(&D_002852F8, 0x20A);
    gTips[9].Mask = 0x71;
    gTips[9].Order = BXrand();
    gTips[10].Text = getTextOf(&D_002852F8, 0x20B);
    gTips[10].Mask = 0x71;
    gTips[10].Order = BXrand();
    gTips[11].Text = getTextOf(&D_002852F8, 0x20C);
    gTips[11].Mask = 0x71;
    gTips[11].Order = BXrand();
    gTips[12].Text = getTextOf(&D_002852F8, 0x20D);
    gTips[12].Mask = 0x71;
    gTips[12].Order = BXrand();
    gTips[13].Text = getTextOf(&D_002852F8, 0x20E);
    gTips[13].Mask = 0x71;
    gTips[13].Order = BXrand();
    gTips[14].Text = getTextOf(&D_002852F8, 0x20F);
    gTips[14].Mask = 0x71;
    gTips[14].Order = BXrand();
    gTips[15].Text = getTextOf(&D_002852F8, 0x210);
    gTips[15].Mask = 0x71;
    gTips[15].Order = BXrand();
    gTips[16].Text = getTextOf(&D_002852F8, 0x211);
    gTips[16].Mask = 0x71;
    gTips[16].Order = BXrand();
    gTips[17].Text = getTextOf(&D_002852F8, 0x212);
    gTips[17].Mask = 0x71;
    gTips[17].Order = BXrand();
    gTips[18].Text = getTextOf(&D_002852F8, 0x213);
    gTips[18].Mask = 0x71;
    gTips[18].Order = BXrand();
    gTips[19].Text = getTextOf(&D_002852F8, 0x214);
    gTips[19].Mask = 0x71;
    gTips[19].Order = BXrand();
    gTips[20].Text = getTextOf(&D_002852F8, 0x215);
    gTips[20].Mask = 0x71;
    gTips[20].Order = BXrand();
    gTips[21].Text = getTextOf(&D_002852F8, 0x216);
    gTips[21].Mask = 0x71;
    gTips[21].Order = BXrand();
    gTips[22].Text = getTextOf(&D_002852F8, 0x205);
    gTips[22].Mask = 0x71;
    gTips[22].Order = BXrand();
    gTips[23].Text = getTextOf(&D_002852F8, 0x1FD);
    gTips[23].Mask = 0x71;
    gTips[23].Order = BXrand();
    gTips[24].Text = getTextOf(&D_002852F8, 0x1FC);
    gTips[24].Mask = 0x71;
    gTips[24].Order = BXrand();
    gTips[25].Text = getTextOf(&D_002852F8, 0x1FA);
    gTips[25].Mask = 0x71;
    gTips[25].Order = BXrand();
    gTips[26].Text = getTextOf(&D_002852F8, 0x1F8);
    gTips[26].Mask = 0x71;
    gTips[26].Order = BXrand();
    gTips[27].Text = getTextOf(&D_002852F8, 0x217);
    gTips[27].Mask = 0x21;
    gTips[27].Order = BXrand();
    gTips[28].Text = getTextOf(&D_002852F8, 0x1E8);
    gTips[28].Mask = 0x21;
    gTips[28].Order = BXrand();
    gTips[29].Text = getTextOf(&D_002852F8, 0x21F);
    gTips[29].Mask = 0x72;
    gTips[29].Order = BXrand();
    gTips[30].Text = getTextOf(&D_002852F8, 0x1F5);
    gTips[30].Mask = 0x72;
    gTips[30].Order = BXrand();
    gTips[31].Text = getTextOf(&D_002852F8, 0x1F7);
    gTips[31].Mask = 0x72;
    gTips[31].Order = BXrand();
    gTips[32].Text = getTextOf(&D_002852F8, 0x218);
    gTips[32].Mask = 0x72;
    gTips[32].Order = BXrand();
    gTips[33].Text = getTextOf(&D_002852F8, 0x21A);
    gTips[33].Mask = 0x72;
    gTips[33].Order = BXrand();
    gTips[34].Text = getTextOf(&D_002852F8, 0x21B);
    gTips[34].Mask = 0x72;
    gTips[34].Order = BXrand();
    gTips[35].Text = getTextOf(&D_002852F8, 0x21C);
    gTips[35].Mask = 0x72;
    gTips[35].Order = BXrand();
    gTips[36].Text = getTextOf(&D_002852F8, 0x21D);
    gTips[36].Mask = 0x72;
    gTips[36].Order = BXrand();
    gTips[37].Text = getTextOf(&D_002852F8, 0x21E);
    gTips[37].Mask = 0x72;
    gTips[37].Order = BXrand();
    gTips[38].Text = getTextOf(&D_002852F8, 0x220);
    gTips[38].Mask = 0x22;
    gTips[38].Order = BXrand();
    gTips[39].Text = getTextOf(&D_002852F8, 0x200);
    gTips[39].Mask = 0x22;
    gTips[39].Order = BXrand();
    gTips[40].Text = getTextOf(&D_002852F8, 0x203);
    gTips[40].Mask = 0x22;
    gTips[40].Order = BXrand();
    gTips[41].Text = getTextOf(&D_002852F8, 0x1F9);
    gTips[41].Mask = 0x74;
    gTips[41].Order = BXrand();
    gTips[42].Text = getTextOf(&D_002852F8, 0x1FE);
    gTips[42].Mask = 0x74;
    gTips[42].Order = BXrand();
    gTips[43].Text = getTextOf(&D_002852F8, 0x201);
    gTips[43].Mask = 0x74;
    gTips[43].Order = BXrand();
    gTips[44].Text = getTextOf(&D_002852F8, 0x204);
    gTips[44].Mask = 0x74;
    gTips[44].Order = BXrand();
    gTips[45].Text = getTextOf(&D_002852F8, 0x221);
    gTips[45].Mask = 0x74;
    gTips[45].Order = BXrand();
    gTips[46].Text = getTextOf(&D_002852F8, 0x222);
    gTips[46].Mask = 0x74;
    gTips[46].Order = BXrand();
    gTips[47].Text = getTextOf(&D_002852F8, 0x223);
    gTips[47].Mask = 0x74;
    gTips[47].Order = BXrand();
    gTips[48].Text = getTextOf(&D_002852F8, 0x224);
    gTips[48].Mask = 0x74;
    gTips[48].Order = BXrand();
    gTips[49].Text = getTextOf(&D_002852F8, 0x225);
    gTips[49].Mask = 0x74;
    gTips[49].Order = BXrand();
    gTips[50].Text = getTextOf(&D_002852F8, 0x226);
    gTips[50].Mask = 0x74;
    gTips[50].Order = BXrand();
    gTips[51].Text = getTextOf(&D_002852F8, 0x227);
    gTips[51].Mask = 0x74;
    gTips[51].Order = BXrand();
    gTips[52].Text = getTextOf(&D_002852F8, 0x228);
    gTips[52].Mask = 0x74;
    gTips[52].Order = BXrand();
    gTips[53].Text = getTextOf(&D_002852F8, 0x229);
    gTips[53].Mask = 0x74;
    gTips[53].Order = BXrand();
    gTips[54].Text = getTextOf(&D_002852F8, 0x22A);
    gTips[54].Mask = 0x74;
    gTips[54].Order = BXrand();
    gTips[55].Text = getTextOf(&D_002852F8, 0x22B);
    gTips[55].Mask = 0x74;
    gTips[55].Order = BXrand();
    gTips[56].Text = getTextOf(&D_002852F8, 0x22C);
    gTips[56].Mask = 0x74;
    gTips[56].Order = BXrand();
    gTips[57].Text = getTextOf(&D_002852F8, 0x22D);
    gTips[57].Mask = 0x74;
    gTips[57].Order = BXrand();
    gTips[58].Text = getTextOf(&D_002852F8, 0x22E);
    gTips[58].Mask = 0x74;
    gTips[58].Order = BXrand();
    gTips[59].Text = getTextOf(&D_002852F8, 0x22F);
    gTips[59].Mask = 0x74;
    gTips[59].Order = BXrand();
    gTips[60].Text = getTextOf(&D_002852F8, 0x1EC);
    gTips[60].Mask = 0x74;
    gTips[60].Order = BXrand();
    gTips[61].Text = getTextOf(&D_002852F8, 0x1ED);
    gTips[61].Mask = 0x74;
    gTips[61].Order = BXrand();
    gTips[62].Text = getTextOf(&D_002852F8, 0x1EE);
    gTips[62].Mask = 0x74;
    gTips[62].Order = BXrand();
    gTips[63].Text = getTextOf(&D_002852F8, 0x1EF);
    gTips[63].Mask = 0x74;
    gTips[63].Order = BXrand();
    gTips[64].Text = getTextOf(&D_002852F8, 0x1F0);
    gTips[64].Mask = 0x74;
    gTips[64].Order = BXrand();
    gTips[65].Text = getTextOf(&D_002852F8, 0x1F1);
    gTips[65].Mask = 0x74;
    gTips[65].Order = BXrand();
    gTips[66].Text = getTextOf(&D_002852F8, 0x1F2);
    gTips[66].Mask = 0x74;
    gTips[66].Order = BXrand();
    gTips[67].Text = getTextOf(&D_002852F8, 0x219);
    gTips[67].Mask = 0x74;
    gTips[67].Order = BXrand();
    gTips[68].Text = getTextOf(&D_002852F8, 0x1F3);
    gTips[68].Mask = 0x14;
    gTips[68].Order = BXrand();
    gTips[69].Text = getTextOf(&D_002852F8, 0x1F4);
    gTips[69].Mask = 0x44;
    gTips[69].Order = BXrand();
    func_0025A770(gTips, 70, sizeof(tTip),
                  reinterpret_cast<int (*)(const void*, const void*)>(compareTips));
    for (int i = 69; i >= 0; i--) {
        gTips[i].Order = 0;
    }
}
#endif

INCLUDE_ASM("main/gamedata", getNextTip__9cGameData);
#ifdef SKIP_ASM
// 68.80%: checked against the assembly; the behaviour is the same; the search loop multiplies out its index where ours
// steps a pointer, and is laid out differently
static inline int rankLevel(int rank)
{
    if (rank < 6) {
        return rank < 3 ? 4 : 2;
    }
    return 1;
}

const unsigned short* cGameData::getNextTip()
{
    int group;
    if (Roster.Mode == 2 || Roster.Mode == 4) {
        group = 0x10;
    } else if (Roster.Mode == 3 || Roster.Mode == 5) {
        group = 0x20;
    } else {
        group = 0x40;
    }
    int level = 0;
    for (int i = 0; i < 4; i++) {
        if (Slots[i].Index >= 0) {
            int rank = getRank(Slots[i].Index);
            level = rankLevel(rank);
            break;
        }
    }
    for (;;) {
        for (int i = 0; i != 70; i++) {
            if (gTips[i].Order == 0 && (gTips[i].Mask & level) && (gTips[i].Mask & group)) {
                gTips[i].Order = 1;
                return gTips[i].Text;
            }
        }
        for (int j = 69; j >= 0; j--) {
            gTips[j].Order = 0;
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", clearAllNew__9cGameData);
#ifdef SKIP_ASM
// 98.30%: checked against the assembly; the behaviour is the same; register choice in the first loop only
void cGameData::clearAllNew()
{
    Circuit.restartHeats();
    Unknown1670 = 2;
    if (Roster.Mode == 4 || Roster.Mode == 5) {
        int i = 0;
        do {
            if (Slots[i].Index >= 0 && Slots[i].Career->Unknown00 > 0) {
                Unknown1670 = 8;
                initStatPoints();
                break;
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
int cGameData::isLastCourse()
{
    return Circuit.isLastCourse();
}
#endif

INCLUDE_ASM("main/gamedata", hasOpenedUntracked__9cGameData);
#ifdef SKIP_ASM
int cGameData::hasOpenedUntracked()
{
    return Circuit.hasOpenedUntracked();
}
#endif

INCLUDE_ASM("main/gamedata", hasCareer__9cGameDatai);
#ifdef SKIP_ASM
bool cGameData::hasCareer(int player)
{
    return Slots[findSlot(player)].Career != 0;
}
#endif

INCLUDE_ASM("main/gamedata", takeSoundOptions__9cGameData);
#ifdef SKIP_ASM
int cGameData::takeSoundOptions()
{
    tAudioVolumes* audio = reinterpret_cast<tAudioVolumes*>(gpBXAudio);
    if (audio->Volume[0] != Unknown0714) {
        Unknown0714 = audio->Volume[0];
        HasUnsavedChanges = 1;
    }
    if (audio->Volume[1] != Unknown0718) {
        Unknown0718 = audio->Volume[1];
        HasUnsavedChanges = 1;
    }
    if (audio->Volume[2] != Unknown071C) {
        Unknown071C = audio->Volume[2];
        HasUnsavedChanges = 1;
    }
    if (audio->Volume[3] != Unknown0724) {
        Unknown0724 = audio->Volume[3];
        HasUnsavedChanges = 1;
    }
    return HasUnsavedChanges;
}
#endif

INCLUDE_ASM("main/gamedata", applyOptions__9cGameData);
#ifdef SKIP_ASM
void cGameData::applyOptions()
{
    gpBXAudio->SetMasterVolume(Unknown0714);
    gpBXAudio->SetMusicVolume(Unknown0718);
    gpBXAudio->SetSpeechVolume(Unknown071C);
    gpBXAudio->SetSpeechAmount(Unknown0724);
    HasUnsavedChanges = 0;
    initStatPoints();
}
#endif

INCLUDE_ASM("main/gamedata", resetOptions__9cGameData);
#ifdef SKIP_ASM
// 99.24%: differing rows checked against the assembly; the behaviour is the same; the pointers of the slot loop are set up in another
// order, and one nop (its strings and tables are the same bytes as retail)
void cGameData::resetOptions()
{
    MEM_fill(&Unknown0004, 0, 0x1274);
    Unknown072C = 0;
    Unknown0730 = 1;
    Unknown0734 = 1;
    Unknown0738 = 1;
    Unknown073C = 0;
    Unknown0740 = 0;
    Unknown0754 = 0;
    Unknown0758 = 0;
    Unknown075C = 1;
    Unknown0760 = 0;
    Unknown0764 = 0.5f;
    Unknown0768 = 6;
    Unknown076C = 0;
    for (int i = 0; i < 4; i++) {
        Unknown0744[i] = 0;
        sprintf(Names[i], "PLAYER%d", i + 1);
    }
    for (int j = 0; j < 4; j++) {
        Slots[j].Index = -1;
        Slots[j].Unknown08 = -1;
        Slots[j].Name = 0;
        Slots[j].Record = 0;
        Slots[j].Career = 0;
        Slots[j].Unknown04 = 0;
    }
    for (int k = 0; k < 8; k++) {
        resetProgress(k);
    }
    for (int c = 0; c < 11; c++) {
        Courses[c].A.resetPart(0, 1);
        Courses[c].B.resetPart(1, 0);
    }
    Courses[0].A.Entries[0].Value = 12000;
    Courses[0].B.Entries[0].Value = 100000;
    strcpy(Courses[0].A.Entries[0].Name, "KAHN");
    strcpy(Courses[0].B.Entries[0].Name, "KAHN");
    Courses[0].A.Entries[1].Value = 13000;
    Courses[0].B.Entries[1].Value = 70000;
    strcpy(Courses[0].A.Entries[1].Name, "JUANCHO");
    strcpy(Courses[0].B.Entries[1].Name, "JUANCHO");
    Courses[0].A.Entries[2].Value = 15000;
    Courses[0].B.Entries[2].Value = 50000;
    strcpy(Courses[0].A.Entries[2].Name, "TRIANIM");
    strcpy(Courses[0].B.Entries[2].Name, "TRIANIM");
    Courses[0].A.Entries[3].Value = 19000;
    Courses[0].B.Entries[3].Value = 30000;
    strcpy(Courses[0].A.Entries[3].Name, "I Z M");
    strcpy(Courses[0].B.Entries[3].Name, "I Z M");
    Courses[0].A.Entries[4].Value = 21000;
    Courses[0].B.Entries[4].Value = 10000;
    strcpy(Courses[0].A.Entries[4].Name, "POUTINE");
    strcpy(Courses[0].B.Entries[4].Name, "POUTINE");
    Courses[1].A.Entries[0].Value = 20000;
    Courses[1].B.Entries[0].Value = 120000;
    strcpy(Courses[1].A.Entries[0].Name, "HAMMER");
    strcpy(Courses[1].B.Entries[0].Name, "HAMMER");
    Courses[1].A.Entries[1].Value = 21500;
    Courses[1].B.Entries[1].Value = 80000;
    strcpy(Courses[1].A.Entries[1].Name, "JUNGLEMAN");
    strcpy(Courses[1].B.Entries[1].Name, "JUNGLEMAN");
    Courses[1].A.Entries[2].Value = 23000;
    Courses[1].B.Entries[2].Value = 60000;
    strcpy(Courses[1].A.Entries[2].Name, "ASH");
    strcpy(Courses[1].B.Entries[2].Name, "ASH");
    Courses[1].A.Entries[3].Value = 25000;
    Courses[1].B.Entries[3].Value = 30000;
    strcpy(Courses[1].A.Entries[3].Name, "YAKIMO");
    strcpy(Courses[1].B.Entries[3].Name, "YAKIMO");
    Courses[1].A.Entries[4].Value = 27000;
    Courses[1].B.Entries[4].Value = 15000;
    strcpy(Courses[1].A.Entries[4].Name, "T-REV");
    strcpy(Courses[1].B.Entries[4].Name, "T-REV");
    Courses[2].A.Entries[0].Value = 18000;
    Courses[2].B.Entries[0].Value = 200000;
    strcpy(Courses[2].A.Entries[0].Name, "MAXNAMLEN");
    strcpy(Courses[2].B.Entries[0].Name, "MAXNAMLEN");
    Courses[2].A.Entries[1].Value = 19000;
    Courses[2].B.Entries[1].Value = 190000;
    strcpy(Courses[2].A.Entries[1].Name, "MAXNAMLEN");
    strcpy(Courses[2].B.Entries[1].Name, "MAXNAMLEN");
    Courses[2].A.Entries[2].Value = 20000;
    Courses[2].B.Entries[2].Value = 180000;
    strcpy(Courses[2].A.Entries[2].Name, "MAXNAMLEN");
    strcpy(Courses[2].B.Entries[2].Name, "MAXNAMLEN");
    Courses[2].A.Entries[3].Value = 21000;
    Courses[2].B.Entries[3].Value = 170000;
    strcpy(Courses[2].A.Entries[3].Name, "MAXNAMLEN");
    strcpy(Courses[2].B.Entries[3].Name, "MAXNAMLEN");
    Courses[2].A.Entries[4].Value = 22000;
    Courses[2].B.Entries[4].Value = 160000;
    strcpy(Courses[2].A.Entries[4].Name, "MAXNAMLEN");
    strcpy(Courses[2].B.Entries[4].Name, "MAXNAMLEN");
    Courses[3].A.Entries[0].Value = 7500;
    Courses[3].B.Entries[0].Value = 200000;
    strcpy(Courses[3].A.Entries[0].Name, "PIPEDRAGN");
    strcpy(Courses[3].B.Entries[0].Name, "PIPEDRAGN");
    Courses[3].A.Entries[1].Value = 9000;
    Courses[3].B.Entries[1].Value = 166000;
    strcpy(Courses[3].A.Entries[1].Name, "SPINATACK");
    strcpy(Courses[3].B.Entries[1].Name, "SPINATACK");
    Courses[3].A.Entries[2].Value = 10000;
    Courses[3].B.Entries[2].Value = 111000;
    strcpy(Courses[3].A.Entries[2].Name, "TAZ");
    strcpy(Courses[3].B.Entries[2].Name, "TAZ");
    Courses[3].A.Entries[3].Value = 11000;
    Courses[3].B.Entries[3].Value = 99000;
    strcpy(Courses[3].A.Entries[3].Name, "J J F");
    strcpy(Courses[3].B.Entries[3].Name, "J J F");
    Courses[3].A.Entries[4].Value = 12000;
    Courses[3].B.Entries[4].Value = 55000;
    strcpy(Courses[3].A.Entries[4].Name, "MIXMASTER");
    strcpy(Courses[3].B.Entries[4].Name, "MIXMASTER");
    Courses[4].A.Entries[0].Value = 20000;
    Courses[4].B.Entries[0].Value = 200000;
    strcpy(Courses[4].A.Entries[0].Name, "COWBOY");
    strcpy(Courses[4].B.Entries[0].Name, "COWBOY");
    Courses[4].A.Entries[1].Value = 21500;
    Courses[4].B.Entries[1].Value = 150000;
    strcpy(Courses[4].A.Entries[1].Name, "AGENT 84");
    strcpy(Courses[4].B.Entries[1].Name, "AGENT 84");
    Courses[4].A.Entries[2].Value = 23000;
    Courses[4].B.Entries[2].Value = 130000;
    strcpy(Courses[4].A.Entries[2].Name, "THE WORM");
    strcpy(Courses[4].B.Entries[2].Name, "THE WORM");
    Courses[4].A.Entries[3].Value = 25500;
    Courses[4].B.Entries[3].Value = 90000;
    strcpy(Courses[4].A.Entries[3].Name, "ACIDBURN");
    strcpy(Courses[4].B.Entries[3].Name, "ACIDBURN");
    Courses[4].A.Entries[4].Value = 27500;
    Courses[4].B.Entries[4].Value = 60000;
    strcpy(Courses[4].A.Entries[4].Name, "LOVE");
    strcpy(Courses[4].B.Entries[4].Name, "LOVE");
    Courses[5].A.Entries[0].Value = 26000;
    Courses[5].B.Entries[0].Value = 100000;
    strcpy(Courses[5].A.Entries[0].Name, "CAPTAIN");
    strcpy(Courses[5].B.Entries[0].Name, "CAPTAIN");
    Courses[5].A.Entries[1].Value = 28000;
    Courses[5].B.Entries[1].Value = 75000;
    strcpy(Courses[5].A.Entries[1].Name, "TAZ");
    strcpy(Courses[5].B.Entries[1].Name, "TAZ");
    Courses[5].A.Entries[2].Value = 30000;
    Courses[5].B.Entries[2].Value = 50000;
    strcpy(Courses[5].A.Entries[2].Name, "PRETTYBOY");
    strcpy(Courses[5].B.Entries[2].Name, "PRETTYBOY");
    Courses[5].A.Entries[3].Value = 33000;
    Courses[5].B.Entries[3].Value = 30000;
    strcpy(Courses[5].A.Entries[3].Name, "JUANCHO");
    strcpy(Courses[5].B.Entries[3].Name, "JUANCHO");
    Courses[5].A.Entries[4].Value = 36000;
    Courses[5].B.Entries[4].Value = 10000;
    strcpy(Courses[5].A.Entries[4].Name, "AIONIC");
    strcpy(Courses[5].B.Entries[4].Name, "AIONIC");
    Courses[6].A.Entries[0].Value = 12000;
    Courses[6].B.Entries[0].Value = 200000;
    strcpy(Courses[6].A.Entries[0].Name, "SCARFACE");
    strcpy(Courses[6].B.Entries[0].Name, "SCARFACE");
    Courses[6].A.Entries[1].Value = 16000;
    Courses[6].B.Entries[1].Value = 160000;
    strcpy(Courses[6].A.Entries[1].Name, "RACERX");
    strcpy(Courses[6].B.Entries[1].Name, "RACERX");
    Courses[6].A.Entries[2].Value = 20000;
    Courses[6].B.Entries[2].Value = 120000;
    strcpy(Courses[6].A.Entries[2].Name, "J MONTOYA");
    strcpy(Courses[6].B.Entries[2].Name, "J MONTOYA");
    Courses[6].A.Entries[3].Value = 25000;
    Courses[6].B.Entries[3].Value = 80000;
    strcpy(Courses[6].A.Entries[3].Name, "SLINKY");
    strcpy(Courses[6].B.Entries[3].Name, "SLINKY");
    Courses[6].A.Entries[4].Value = 28000;
    Courses[6].B.Entries[4].Value = 40000;
    strcpy(Courses[6].A.Entries[4].Name, "SPUD");
    strcpy(Courses[6].B.Entries[4].Name, "SPUD");
    Courses[7].A.Entries[0].Value = 18000;
    Courses[7].B.Entries[0].Value = 200000;
    strcpy(Courses[7].A.Entries[0].Name, "MAXNAMLEN");
    strcpy(Courses[7].B.Entries[0].Name, "MAXNAMLEN");
    Courses[7].A.Entries[1].Value = 19000;
    Courses[7].B.Entries[1].Value = 190000;
    strcpy(Courses[7].A.Entries[1].Name, "MAXNAMLEN");
    strcpy(Courses[7].B.Entries[1].Name, "MAXNAMLEN");
    Courses[7].A.Entries[2].Value = 20000;
    Courses[7].B.Entries[2].Value = 180000;
    strcpy(Courses[7].A.Entries[2].Name, "MAXNAMLEN");
    strcpy(Courses[7].B.Entries[2].Name, "MAXNAMLEN");
    Courses[7].A.Entries[3].Value = 21000;
    Courses[7].B.Entries[3].Value = 170000;
    strcpy(Courses[7].A.Entries[3].Name, "MAXNAMLEN");
    strcpy(Courses[7].B.Entries[3].Name, "MAXNAMLEN");
    Courses[7].A.Entries[4].Value = 22000;
    Courses[7].B.Entries[4].Value = 160000;
    strcpy(Courses[7].A.Entries[4].Name, "MAXNAMLEN");
    strcpy(Courses[7].B.Entries[4].Name, "MAXNAMLEN");
    Courses[8].A.Entries[0].Value = 18000;
    Courses[8].B.Entries[0].Value = 200000;
    strcpy(Courses[8].A.Entries[0].Name, "QUANTUM");
    strcpy(Courses[8].B.Entries[0].Name, "QUANTUM");
    Courses[8].A.Entries[1].Value = 20000;
    Courses[8].B.Entries[1].Value = 150000;
    strcpy(Courses[8].A.Entries[1].Name, "NIMBUS");
    strcpy(Courses[8].B.Entries[1].Name, "NIMBUS");
    Courses[8].A.Entries[2].Value = 22000;
    Courses[8].B.Entries[2].Value = 120000;
    strcpy(Courses[8].A.Entries[2].Name, "WHATEVER");
    strcpy(Courses[8].B.Entries[2].Name, "WHATEVER");
    Courses[8].A.Entries[3].Value = 24000;
    Courses[8].B.Entries[3].Value = 75000;
    strcpy(Courses[8].A.Entries[3].Name, "EASE2");
    strcpy(Courses[8].B.Entries[3].Name, "EASE2");
    Courses[8].A.Entries[4].Value = 30000;
    Courses[8].B.Entries[4].Value = 50000;
    strcpy(Courses[8].A.Entries[4].Name, "WHARLGOUL");
    strcpy(Courses[8].B.Entries[4].Name, "WHARLGOUL");
    Courses[9].A.Entries[0].Value = 30000;
    Courses[9].B.Entries[0].Value = 200000;
    strcpy(Courses[9].A.Entries[0].Name, "PRETTYBOY");
    strcpy(Courses[9].B.Entries[0].Name, "PRETTYBOY");
    Courses[9].A.Entries[1].Value = 39000;
    Courses[9].B.Entries[1].Value = 160000;
    strcpy(Courses[9].A.Entries[1].Name, "JESTER");
    strcpy(Courses[9].B.Entries[1].Name, "JESTER");
    Courses[9].A.Entries[2].Value = 43000;
    Courses[9].B.Entries[2].Value = 140000;
    strcpy(Courses[9].A.Entries[2].Name, "SILVERSRF");
    strcpy(Courses[9].B.Entries[2].Name, "SILVERSRF");
    Courses[9].A.Entries[3].Value = 44000;
    Courses[9].B.Entries[3].Value = 120000;
    strcpy(Courses[9].A.Entries[3].Name, "SICKBOY");
    strcpy(Courses[9].B.Entries[3].Name, "SICKBOY");
    Courses[9].A.Entries[4].Value = 45500;
    Courses[9].B.Entries[4].Value = 100000;
    strcpy(Courses[9].A.Entries[4].Name, "NEOPOLITN");
    strcpy(Courses[9].B.Entries[4].Name, "NEOPOLITN");
    Unknown0004 = 0x421;
    Unknown0008 = 0x9A;
    Unknown195C = 0;
    Unknown1670 = 2;
    takeSoundOptions();
    applyOptions();
    Roster.Unknown28C = 0;
    shuffleTips();
    resetTrickBooks();
}
#endif

INCLUDE_ASM("main/gamedata", getRecords__9cGameDataii);
#ifdef SKIP_ASM
tCoursePart* cGameData::getRecords(int type, int course)
{
    if (type == 0) {
        return &Courses[course].A;
    }
    if (type == 1) {
        return &Courses[course].B;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", getPlaceText__9cGameDatai);
#ifdef SKIP_ASM
const unsigned short* cGameData::getPlaceText(int place)
{
    if (place == 0) {
        return getText(0x1A4);
    }
    if (place == 1) {
        return getText(0x1A5);
    }
    if (place == 2) {
        return getText(0x1A6);
    }
    if (place == 3) {
        return getText(0x1A8);
    }
    if (place == 4) {
        return getText(0x1A9);
    }
    if (place == 5) {
        return getText(0x1AA);
    }
    if (place == 6) {
        return getText(0x1AB);
    }
    if (place == 7) {
        return getText(0x1AC);
    }
    if (place == 8) {
        return getText(0x1AD);
    }
    if (place == 9) {
        return getText(0x1C0);
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", func_00154078);
#ifdef SKIP_ASM
// 81.08%: checked against the assembly; the behaviour is the same; retail builds the result in $v0 and keeps the count
// in $a1
// Descriptive name: 1, 2 or 3 for a heat number up to 3, 4 or 5, or beyond.
static inline int rank(int value, int low, int high)
{
    int result = 1;
    if (value >= low) {
        result = value > high ? 3 : 2;
    }
    return result;
}

// 81.1%: register choice only; retail builds the result in $v0 and keeps the count in $a1
extern "C" int func_00154078(cGameData* table)
{
    return rank(static_cast<unsigned short>(table->Roster.Unknown284), 4, 5);
}
#endif

INCLUDE_ASM("main/gamedata", setupSlot__9cGameDataii);
#ifdef SKIP_ASM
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
    Slots[index].Unknown04 = Unknown0744[player];
    Slots[index].Unknown10[0] = 0;
    Slots[index].Unknown10[1] = 0;
    Circuit.init(&Slots[index]);
    initStatPoints();
}
#endif

INCLUDE_ASM("main/gamedata", clearSlot__9cGameDatai);
#ifdef SKIP_ASM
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
void cGameData::setupRoster()
{
    if (Roster.Track == 10) {
        Roster.Mode = kGameMode6;
    }
    setupEvent();
    int i;
    for (i = 0; i < Roster.NumPlayers; i++) {
        Roster.Players[i].Unknown00 = i;
    }
    for (; i < 6; i++) {
        Roster.Players[i].Unknown00 = -1;
    }
    saveRecords();
    for (i = 0; i < 4; i++) {
        Slots[i].Unknown08 = Slots[i].Index;
        Slots[i].Saved = Slots[i].Copy;
    }
    Roster.Unknown280 = BXrand();
    Roster.Unknown27C = BXrand();
}
#endif

INCLUDE_ASM("main/gamedata", chooseNextScreen__9cGameData);
#ifdef SKIP_ASM
void cGameData::chooseNextScreen()
{
    if (Roster.Mode == 4 || Roster.Mode == 5) {
        Unknown1670 = Circuit.nextRace();
    } else {
        if (Roster.Mode == 6) {
            Roster.Mode = kGameMode4;
        }
        Unknown1670 = 2;
    }
    initStatPoints();
}
#endif

INCLUDE_ASM("main/gamedata", isRiderOpen__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::isRiderOpen(int bit)
{
    if (gCheatUnlockAll) {
        return 1;
    }
    return (Unknown0008 >> bit) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", isCourseExcluded__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::isCourseExcluded(int bit)
{
    int bits[9] = { 0x400, 0x400, 0x608, 0x640, 0x608, 0x640, 0x37B, 0x400, 0 };
    return (bits[Roster.Mode] >> bit) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", isCourseOpen__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::isCourseOpen(int course)
{
    int bits[9] = { -0x401, -0x401, -0x609, -0x641, -0x609, -0x641, -0x37C, -0x401, -1 };
    if (gCheatUnlockAll) {
        return (bits[Roster.Mode] >> course) & 1;
    }
    if (Roster.Mode >= 4 && Roster.Mode <= 6) {
        if (course == 10) {
            return 1;
        }
        if (Slots[0].Index < 0) {
            return 0;
        }
        if (Roster.Mode == 4) {
            return Slots[0].Career->Unknown30[course].C;
        }
        return Slots[0].Career->Unknown30[course].D;
    }
    return (Unknown0004 & (1 << course) & bits[Roster.Mode]) != 0;
}
#endif

INCLUDE_ASM("main/gamedata", isThisCourseOpen__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::isThisCourseOpen(int mode)
{
    if (gCheatUnlockAll) {
        return 1;
    }
    if (mode == 4 || mode == 5) {
        if (Slots[0].Index < 0) {
            return 0;
        }
        if (mode == 4) {
            return Slots[0].Career->Unknown30[Roster.Track].C;
        }
        return Slots[0].Career->Unknown30[Roster.Track].D;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/gamedata", hasBoard__9cGameDataii);
#ifdef SKIP_ASM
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
int cGameData::hasSpecialBoard(int player, int board)
{
    if (gCheatUnlockAll) {
        return 1;
    }
    int index = findSlot(player);
    ASSERT(Slots[index].Index == player);
    ASSERT(board < 8);
    tRiderCareer* career = Slots[index].Career;
    return career->Unknown04 + career->Unknown08 >= kBoardDefs[board].Unknown08;
}
#endif

INCLUDE_ASM("main/gamedata", isSingleEvent__9cGameData);
#ifdef SKIP_ASM
bool cGameData::isSingleEvent()
{
    return Roster.Mode != 6 && Roster.Mode != 4 && Roster.Mode != 5;
}
#endif

INCLUDE_ASM("main/gamedata", getMedal__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getMedal(int course)
{
    if (Slots[0].Index < 0) {
    none:
        return 3;
    }
    if (Roster.Mode == 4) {
        return Slots[0].Career->Unknown30[course].B;
    }
    if (Roster.Mode == 5) {
        return Slots[0].Career->Unknown30[course].A;
    }
    goto none;
}
#endif

INCLUDE_ASM("main/gamedata", resetRider__9cGameDatai);
#ifdef SKIP_ASM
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
int* cGameData::getTrickBook(int player)
{
    tRiderCareer* career = Slots[findSlot(player)].Career;
    ASSERT(career != 0);
    return &career->Unknown18;
}
#endif

INCLUDE_ASM("main/gamedata", getNewTricks__9cGameDatai);
#ifdef SKIP_ASM
int* cGameData::getNewTricks(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Career != 0);
    return Slots[index].Unknown10;
}
#endif

INCLUDE_ASM("main/gamedata", countNew__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::countNew(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    int count = 0;
    for (int i = 0; i < 2; i++) {
        unsigned int bits = Slots[index].Unknown10[i];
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
tRiderCareer* cGameData::getProgress(int player)
{
    tRiderCareer* career = Slots[findSlot(player)].Career;
    ASSERT(career != 0);
    return career;
}
#endif

INCLUDE_ASM("main/gamedata", func_00154B78);
#ifdef SKIP_ASM
// 89.31%: checked against the assembly; the behaviour is the same; registers only, and retail keeps its two multiplies
// by 50 in another arrangement
// The two bit sets of what a rider has done, 30 bits to a word (descriptive names).
struct tRiderDoneSet {
    /* 0x00 */ int Rider;
    /* 0x04 */ int Unknown04[2];
    /* 0x0C */ int Unknown0C[2];
};

extern int kRiderTrickIndex[]; // per rider: which run of 50 entries of D_00284128 is theirs
struct tUnknown284128 {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Unknown4;
};
extern tUnknown284128 D_00284128[];

static inline bool isClear(const int* set, int bit)
{
    int word = bit > 30;
    if (word) {
        bit -= 30;
    }
    return !((set[word] >> bit) & 1);
}

extern "C" int func_00154B78(const tRiderDoneSet* set, int id)
{
    int group = kRiderTrickIndex[set->Rider];
    for (int i = group * 50; i < group * 50 + 50; i++) {
        if (D_00284128[i].Unknown4 == id) {
            int bit = i % 50;
            if (isClear(set->Unknown0C, bit) && isClear(set->Unknown04, bit)) {
                return 0;
            }
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("main/gamedata", getRiderId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getRiderId(int player)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    return record->Rider;
}
#endif

INCLUDE_ASM("main/gamedata", getPoints__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getPoints(int player)
{
    return Unknown1970[findSlot(player)];
}
#endif

INCLUDE_ASM("main/gamedata", raiseStat__9cGameDataii);
#ifdef SKIP_ASM
// 89.7%: checked against the assembly; the behaviour is the same; registers, and the order of the loads around the
// two divisions
int cGameData::raiseStat(int player, int stat)
{
    int index = findSlot(player);
    tRiderCareer* career = Slots[index].Career;
    if (Unknown1970[index] > 0 && Unknown1990[index][stat] < Unknown19D0[index][stat]) {
        Unknown1970[index]--;
        Unknown1990[index][stat]++;
        career->Unknown10[stat]++;
        Slots[index].Career->Unknown00 =
            static_cast<int>(static_cast<float>(Unknown1970[index]) / static_cast<float>(Unknown1980[index]) *
                             static_cast<float>(Unknown1960[index]));
        Slots[index].Career->Unknown0C[stat] = static_cast<int>(static_cast<float>(Unknown1990[index][stat]) /
                                                   static_cast<float>(Unknown19D0[index][stat]) *
                                                   gRiderRecords[Slots[index].Record->Rider].Unknown18[stat]);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", lowerStat__9cGameDataii);
#ifdef SKIP_ASM
// 86.4%: checked against the assembly; the behaviour is the same; registers, and the order of the loads around the
// two divisions
int cGameData::lowerStat(int player, int stat)
{
    int index = findSlot(player);
    tRiderCareer* career = Slots[index].Career;
    if (Unknown1A10[index][stat] < Unknown1990[index][stat]) {
        Unknown1970[index]++;
        Unknown1990[index][stat]--;
        career->Unknown10[stat]--;
        Slots[index].Career->Unknown00 =
            static_cast<int>(static_cast<float>(Unknown1970[index]) / static_cast<float>(Unknown1980[index]) *
                             static_cast<float>(Unknown1960[index]));
        Slots[index].Career->Unknown0C[stat] = static_cast<int>(static_cast<float>(Unknown1990[index][stat]) /
                                                   static_cast<float>(Unknown19D0[index][stat]) *
                                                   gRiderRecords[Slots[index].Record->Rider].Unknown18[stat]);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", getStats__9cGameDataiP14tAIUnknownStat);
#ifdef SKIP_ASM
void cGameData::getStats(int player, tAIUnknownStat* stat)
{
    int index = findSlot(player);
    tRiderRecord* record = Slots[index].Record;
    ASSERT(record != 0);
    int board = Slots[index].Career->SpecialBoard;
    tBoardDef* def = board != 8 ? &kBoardDefs[board] : 0;
    tRiderCourseDef* course = &gBoardInfo[record->Rider].Courses[record->Board];
    fillStats(&Slots[index], def, course, stat);
}
#endif

INCLUDE_ASM("main/gamedata", getStatsWithBoard__9cGameDataiiP14tAIUnknownStat);
#ifdef SKIP_ASM
void cGameData::getStatsWithBoard(int player, int course, tAIUnknownStat* stat)
{
    int index = findSlot(player);
    tRiderRecord* record = Slots[index].Record;
    ASSERT(record != 0);
    int board = Slots[index].Career->SpecialBoard;
    tBoardDef* def = board != 8 ? &kBoardDefs[board] : 0;
    __typeof__(&gBoardInfo[record->Rider].Courses[course]) courseInfo = &gBoardInfo[record->Rider].Courses[course];
    fillStats(&Slots[index], def, courseInfo, stat);
}
#endif

INCLUDE_ASM("main/gamedata", getStatsWithSpecialBoard__9cGameDataiiP14tAIUnknownStat);
#ifdef SKIP_ASM
void cGameData::getStatsWithSpecialBoard(int player, int board, tAIUnknownStat* stat)
{
    int index = findSlot(player);
    tRiderRecord* record = Slots[index].Record;
    ASSERT(record != 0);
    tRiderCourseDef* course = &gBoardInfo[record->Rider].Courses[record->Board];
    tBoardDef* def = board != 8 ? &kBoardDefs[board] : 0;
    fillStats(&Slots[index], def, course, stat);
}
#endif

INCLUDE_ASM("main/gamedata", getRankText__9cGameDatai);
#ifdef SKIP_ASM
const unsigned short* cGameData::getRankText(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    int points = Slots[index].Career->Unknown04 + Slots[index].Career->Unknown08;
    if (points >= 180) {
        return getText(0x1A4);
    }
    if (points >= 120) {
        return getText(0x1A5);
    }
    if (points >= 90) {
        return getText(0x1A6);
    }
    if (points >= 60) {
        return getText(0x1A8);
    }
    if (points >= 45) {
        return getText(0x1A9);
    }
    if (points >= 35) {
        return getText(0x1AA);
    }
    if (points >= 20) {
        return getText(0x1AB);
    }
    if (points >= 10) {
        return getText(0x1AC);
    }
    if (points >= 5) {
        return getText(0x1AD);
    }
    if (points >= 0) {
        return getText(0x1C0);
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", getRank__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getRank(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    int points = Slots[index].Career->Unknown04 + Slots[index].Career->Unknown08;
    if (points >= 180) {
        return 0;
    }
    if (points >= 120) {
        return 1;
    }
    if (points >= 90) {
        return 2;
    }
    if (points >= 60) {
        return 3;
    }
    if (points >= 45) {
        return 4;
    }
    if (points >= 35) {
        return 5;
    }
    if (points >= 20) {
        return 6;
    }
    if (points >= 10) {
        return 7;
    }
    if (points >= 5) {
        return 8;
    }
    if (points >= 0) {
        return 9;
    }
    ASSERT(0);
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", getPlayerName__9cGameDatai);
#ifdef SKIP_ASM
char* cGameData::getPlayerName(int player)
{
    return Slots[findSlot(player)].Name;
}
#endif

INCLUDE_ASM("main/gamedata", setPlayerName__9cGameDataiPCc);
#ifdef SKIP_ASM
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
int cGameData::getSlotBoardTextureId(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getBoardTextureId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, Slots[index].Record->Board);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotBoardTextureId__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotBoardTextureId(int player, int value)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getBoardTextureId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, value);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotBoardTextureIdWithSpecialBoard__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotBoardTextureIdWithSpecialBoard(int player, int board)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getBoardTextureId(Slots[index].Record->Rider, board, Slots[index].Record->Board);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotSuitTextureId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getSlotSuitTextureId(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getSuitTextureId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, Slots[index].Record->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotSuitTextureId__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotSuitTextureId(int player, int value)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getSuitTextureId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, value);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotSuitTextureIdWithSpecialBoard__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotSuitTextureIdWithSpecialBoard(int player, int board)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getSuitTextureId(Slots[index].Record->Rider, board, Slots[index].Record->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotBodyModelId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getSlotBodyModelId(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getBodyModelId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, Slots[index].Record->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotBodyModelId__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotBodyModelId(int player, int value)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getBodyModelId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, value);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotBodyModelIdWithSpecialBoard__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotBodyModelIdWithSpecialBoard(int player, int board)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getBodyModelId(Slots[index].Record->Rider, board, Slots[index].Record->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadTextureId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getSlotHeadTextureId(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getHeadTextureId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, Slots[index].Record->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadTextureId__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotHeadTextureId(int player, int value)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getHeadTextureId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, value);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadTextureIdWithSpecialBoard__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotHeadTextureIdWithSpecialBoard(int player, int board)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getHeadTextureId(Slots[index].Record->Rider, board, Slots[index].Record->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadModelId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getSlotHeadModelId(int player)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getHeadModelId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, Slots[index].Record->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadModelId__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotHeadModelId(int player, int value)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getHeadModelId(Slots[index].Record->Rider, Slots[index].Career->SpecialBoard, value);
}
#endif

INCLUDE_ASM("main/gamedata", getSlotHeadModelIdWithSpecialBoard__9cGameDataii);
#ifdef SKIP_ASM
int cGameData::getSlotHeadModelIdWithSpecialBoard(int player, int board)
{
    int index = findSlot(player);
    ASSERT(Slots[index].Record != 0);
    return getHeadModelId(Slots[index].Record->Rider, board, Slots[index].Record->Outfit);
}
#endif

INCLUDE_ASM("main/gamedata", func_00155A30__9cGameDatai);
#ifdef SKIP_ASM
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
int cGameData::getOutfit(int player)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    return record->Outfit;
}
#endif

INCLUDE_ASM("main/gamedata", setOutfit__9cGameDataii);
#ifdef SKIP_ASM
void cGameData::setOutfit(int player, int value)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    record->Outfit = value;
}
#endif

INCLUDE_ASM("main/gamedata", getBoard__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getBoard(int player)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    return record->Board;
}
#endif

INCLUDE_ASM("main/gamedata", setBoard__9cGameDataii);
#ifdef SKIP_ASM
void cGameData::setBoard(int player, int value)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    record->Board = value;
}
#endif

INCLUDE_ASM("main/gamedata", func_00155BB0__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::func_00155BB0(int player)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    return record->Unknown0C;
}
#endif

INCLUDE_ASM("main/gamedata", func_00155BE8__9cGameDataii);
#ifdef SKIP_ASM
void cGameData::func_00155BE8(int player, int value)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    record->Unknown0C = static_cast<tRiderVoice>(value);
}
#endif

INCLUDE_ASM("main/gamedata", func_00155C30__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::func_00155C30(int player)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    return record->Unknown08;
}
#endif

INCLUDE_ASM("main/gamedata", func_00155C68__9cGameDataii);
#ifdef SKIP_ASM
void cGameData::func_00155C68(int player, int value)
{
    tRiderRecord* record = Slots[findSlot(player)].Record;
    ASSERT(record != 0);
    record->Unknown08 = static_cast<tRiderStance>(value);
}
#endif

INCLUDE_ASM("main/gamedata", getSpecialBoard__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getSpecialBoard(int player)
{
    tRiderCareer* career = Slots[findSlot(player)].Career;
    ASSERT(career != 0);
    return career->SpecialBoard;
}
#endif

INCLUDE_ASM("main/gamedata", setSpecialBoard__9cGameDataii);
#ifdef SKIP_ASM
void cGameData::setSpecialBoard(int player, int value)
{
    tRiderCareer* career = Slots[findSlot(player)].Career;
    ASSERT(career != 0);
    career->SpecialBoard = value;
}
#endif

INCLUDE_ASM("main/gamedata", endRace__9cGameData);
#ifdef SKIP_ASM
// 88.9%: checked against the assembly; the behaviour is the same; registers and the frame; 8 bytes longer
// The new best-list entries of the race just run, noted for the overlay.
struct tNewRecord {
    /* 0x0 */ int Index; // the rider, -1 when unused
    /* 0x4 */ int Unknown4; // set for the lists of the second kind
    /* 0x8 */ tCoursePart* Records;
    /* 0xC */ tCourseEntry* New;
};
extern tNewRecord gNewRecords[5];

// 82.9%: registers and the frame; 8 bytes longer
void cGameData::endRace()
{
    if (getMode() == 3 || getMode() == 5) {
        for (int i = 0; i < Roster.NumPlayers; i++) {
            if (Roster.Players[i].Rider >= 0) {
                if (*reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->getRider(i)) + 0x348) <= 0) {
                    clearNew(Roster.Players[i].Rider);
                }
            }
        }
    }
    Circuit.endRace();
    for (int slot = 0; slot < 4; slot++) {
        for (int j = 0; j < 2; j++) {
            if (Slots[slot].Unknown10[j]) {
                HasUnsavedChanges = 1;
            }
            Slots[slot].Unknown10[j] = 0;
        }
    }
    int track = Roster.Track;
    int mode = Roster.Mode;
    for (int k = 0; k < 5; k++) {
        gNewRecords[k].Index = -1;
    }
    tCourseRecords* records = &Courses[track];
    int count = 0;
    switch (mode) {
    case 3:
    case 5:
        for (int i = 0; i < Roster.NumPlayers; i++) {
            int place = Heat.Places[i];
            tRacePlayer* player = &Roster.Players[place];
            if (player->Rider >= 0) {
                int index = findSlot(player->Rider);
                tCoursePart* part = &records->B;
                tCourseEntry entry;
                libc__strcpy_newlib_(entry.Name, getPlayerName(player->Rider));
                entry.Unknown0C = player->Unknown50;
                entry.Unknown10 = Slots[index].Record->Rider;
                tCourseEntry* added = addEntry(part, Results[place].Score, &entry);
                if (added) {
                    gNewRecords[count].Index = player->Rider;
                    gNewRecords[count].New = added;
                    gNewRecords[count].Records = part;
                    gNewRecords[count].Unknown4 = 1;
                    count++;
                }
            }
        }
        break;
    case 2:
    case 4:
        for (int i = 0; i < Roster.NumPlayers; i++) {
            int place = Heat.Places[i];
            tRacePlayer* player = &Roster.Players[place];
            if (player->Rider >= 0) {
                int index = findSlot(player->Rider);
                tCourseEntry entry;
                libc__strcpy_newlib_(entry.Name, getPlayerName(player->Rider));
                entry.Unknown0C = player->Unknown50;
                entry.Unknown10 = Slots[index].Record->Rider;
                tCourseEntry* added = addEntry(&records->A, Heat.Times[place], &entry);
                if (added) {
                    gNewRecords[count].Index = player->Rider;
                    gNewRecords[count].New = added;
                    gNewRecords[count].Unknown4 = 0;
                    gNewRecords[count].Records = &records->A;
                    count++;
                }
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
void cGameData::clearNew(int player)
{
    int index = findSlot(player);
    if (Slots[index].Index >= 0) {
        for (int i = 0; i < 2; i++) {
            Slots[index].Career->Unknown24[i] &= ~Slots[index].Unknown10[i];
            Slots[index].Unknown10[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", fillStats__9cGameDataP10tRiderSlotP9tBoardDefP15tRiderCourseDefP14tAIUnknownStat);
#ifdef SKIP_ASM
void cGameData::fillStats(tRiderSlot* slot, tBoardDef* board, tRiderCourseDef* course,
                                    tAIUnknownStat* stat)
{
    int index = findSlot(slot->Index);
    for (int i = 0; i < 4; i++) {
        int fromCourse = static_cast<int>(course->Unknown10[i] * 0.0600000024f);
        int fromBoard = 0;
        if (board != 0) {
            fromBoard = static_cast<int>(board->Unknown0C[i] * 0.0400000028f);
        }
        stat[i].Unknown00 = Unknown1A10[index][i];
        stat[i].Unknown04 = slot->Career->Unknown10[i];
        stat[i].Unknown08 = fromBoard;
        stat[i].Unknown0C = fromCourse;
        stat[i].Unknown10 = Unknown19D0[index][i] + fromCourse + fromBoard;
        if (D_002C4670) {
            stat[i].Unknown04 = Unknown19D0[index][i];
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", setupEvent__9cGameData);
#ifdef SKIP_ASM
void cGameData::setupEvent()
{
    MEM_fill(&Heat, 0, 0x2E8);
    switch (Roster.Mode) {
    case 4:
    case 5:
        Circuit.setup();
        break;
    case 2:
        setupRace();
        break;
    case 6:
        setupLesson();
        break;
    case 7:
        setupRandomRoster();
        break;
    case 8:
        setupComputers();
        break;
    case 0:
        Roster.NumPlayers = 6;
        setupRace();
        break;
    case 3:
        setupVersus();
        break;
    case 1:
    default:
        setupVersus();
        break;
    }
}
#endif

INCLUDE_ASM("main/gamedata", resetRecord__9cGameDataP9tRiderDefP12tRiderRecord);
#ifdef SKIP_ASM
// 91.3%: checked against the assembly; the behaviour is the same; the zero stores are placed differently (all 720
// statement orders tried)
void cGameData::resetRecord(tRiderDef* rider, tRiderRecord* record)
{
    record->Rider = rider->Unknown00;
    record->Unknown04 = rider->Unknown1C;
    record->Outfit = 0;
    record->Board = 0;
    record->Unknown0C = rider->Unknown34;
    record->Unknown08 = rider->Unknown24;
}
#endif

INCLUDE_ASM("main/gamedata", func_00156388__9cGameData);
#ifdef SKIP_ASM
void cGameData::func_00156388()
{
    for (int i = 0; i < 4; i++) {
        if (Slots[i].Index >= 0) {
            Slots[i].Unknown04 = Unknown0744[Slots[i].Index];
            setupRacePlayer(&Slots[i], Roster.Players);
            Roster.NumPlayers = 1;
            break;
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", setupLesson__9cGameData);
#ifdef SKIP_ASM
void cGameData::setupLesson()
{
    for (int i = 0; i < 4; i++) {
        if (Slots[i].Index >= 0) {
            Slots[i].Unknown04 = Unknown0744[Slots[i].Index];
            setupRacePlayer(&Slots[i], Roster.Players);
            break;
        }
    }
    switch (D_002852F8.Language) {
    case 1:
    default:
        setupRacePlayer(&gRiderRecords[1], 0, &Roster.Players[1]);
        break;
    case 3:
        setupRacePlayer(&gRiderRecords[6], 0, &Roster.Players[1]);
        break;
    case 2:
        setupRacePlayer(&gRiderRecords[2], 0, &Roster.Players[1]);
        break;
    case 0:
        setupRacePlayer(&gRiderRecords[3], 0, &Roster.Players[1]);
        break;
    }
    Roster.NumPlayers = 1;
}
#endif

INCLUDE_ASM("main/gamedata", setupRandomRoster__9cGameData);
#ifdef SKIP_ASM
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
void cGameData::setupComputers()
{
    int order[24];
    int keys[24];

    Roster.NumPlayers = Unknown0768;
    ASSERT(Unknown0768 >= 1 && Unknown0768 <= 6);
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
// 99.37%: checked against the assembly; the behaviour is the same; two saved registers (the rider counts and the loop
// counter) are given out the other way round
// As setupVersus, then fills the rest of the race with riders nobody plays.
void cGameData::setupRace()
{
    ASSERT(Roster.NumPlayers);
    int i = 0;
    tRiderCareer* career = 0;
    int used = 0;
    int count = 0;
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
            Slots[i].Unknown04 = Unknown0744[Slots[i].Index];
            setupRacePlayer(&Slots[i], &Roster.Players[count]);
            count++;
            Slots[i].Record->Outfit = saved;
            if (count > Roster.NumPlayers - 1) {
                return;
            }
        }
    }
    for (int k = 0; k < 24; k++) {
        if ((used & (1 << gRiderRecords[k].Unknown00)) == 0) {
            if (career) {
                setupRacePlayer(&gRiderRecords[k], reinterpret_cast<const char*>(&career->Unknown64[k]),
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
            Slots[i].Unknown04 = Unknown0744[Slots[i].Index];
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
int cGameData::getLastRider(int player)
{
    ASSERT(player >= 0);
    int index = findSlot(player);
    if (Slots[index].Unknown08 == player) {
        ASSERT(player >= 0);
        ASSERT(static_cast<unsigned int>(Slots[index].Saved.Rider) < 8);
        return Slots[index].Saved.Rider;
    }
    return -1;
}
#endif

INCLUDE_ASM("main/gamedata", findSlot__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::findSlot(int player)
{
    ASSERT(static_cast<unsigned int>(player) < 4);
    return player;
}
#endif

INCLUDE_ASM("main/gamedata", resetProgress__9cGameDatai);
#ifdef SKIP_ASM
// 78.27%: checked against the assembly; the behaviour is the same; the loops' induction variables are set up
// differently
void cGameData::resetProgress(int rider)
{
    resetRecord(&gRiderRecords[rider], &Records[rider]);
    tRiderCareer* career = &Careers[rider];
    int i;
    for (i = 0; i < 11; i++) {
        career->Unknown30[i].C = 0;
        career->Unknown30[i].D = 0;
        career->Unknown30[i].B = 3;
        career->Unknown30[i].A = 3;
    }
    career->Unknown30[0].D = 1;
    career->SpecialBoard = 8;
    career->Unknown30[0].C = 1;
    career->Unknown04 = 0;
    career->Unknown08 = 0;
    career->Unknown00 = 0;
    career->OpenBoards = 0;
    career->OpenOutfits = 0;
    for (i = 0; i < 11; i++) {
        if (gBoardInfo[rider].Courses[i].Unknown00[3] == 0) {
            career->OpenBoards |= 1 << i;
        }
    }
    for (i = 0; i < 4; i++) {
        if (D_0027DDC0[rider][i].Unknown04 == 0) {
            career->OpenOutfits |= 1 << i;
        }
    }
    averageStats(career->Unknown0C, &gRiderRecords[rider].Unknown08);
    for (i = 0; i < 4; i++) {
        career->Unknown10[i] = static_cast<int>(career->Unknown0C[i] * 0.3f + 0.5f);
    }
    for (i = 0; i < 24; i++) {
        career->Unknown64[i].B = 0;
        career->Unknown64[i].A = 8;
    }
    HasUnsavedChanges = 1;
}
#endif

INCLUDE_ASM("main/gamedata", allocReplayFile__9cGameData);
#ifdef SKIP_ASM
void cGameData::allocReplayFile()
{
    ASSERT(Unknown195C == 0);
    Unknown195C = static_cast<char*>(REAL__MEM_alloc("Replay load", 0x177000, 0x10));
}
#endif

INCLUDE_ASM("main/gamedata", freeReplayFile__9cGameData);
#ifdef SKIP_ASM
void cGameData::freeReplayFile()
{
    REAL__MEM_free(Unknown195C);
    Unknown195C = 0;
}
#endif

INCLUDE_ASM("main/gamedata", loadReplayRoster__9cGameData);
#ifdef SKIP_ASM
// 31.80%: checked against the assembly; the behaviour is the same; retail keeps a frame and calls MEM_copy with jal
// where ours is a tail jump. It matched while the call went through an alias returning void*, but MEM_copy is void
// elsewhere (three wrappers jump to it with j, and declaring it void* loses fifteen matches), so what kept the frame is
// still unknown (no ASSERT form tried does).
void cGameData::loadReplayRoster()
{
    MEM_copy(&Roster, Unknown195C, 0x290);
}
#endif

INCLUDE_ASM("main/gamedata", loadReplayFile__9cGameData);
#ifdef SKIP_ASM
void cGameData::loadReplayFile()
{
    if (Unknown195C != 0) {
        char* data = Unknown195C + 0x290;
        D_002852F8.getGame()->Replay->load(&data);
        freeReplayFile();
    }
}
#endif

INCLUDE_ASM("main/gamedata", resetPart__11tCoursePartii);
#ifdef SKIP_ASM
void tCoursePart::resetPart(int lowest, int unknown)
{
    Unknown78 = lowest;
    Unknown7C = unknown;
    for (int i = 0; i < 5; i++) {
        Entries[i].Name[0] = 0;
        Entries[i].Value = 0;
        Entries[i].Unknown0C = 8;
        Entries[i].Unknown10 = BXrand() & 7;
    }
}
#endif

INCLUDE_ASM("main/gamedata", addEntry__FP11tCoursePartiPC12tCourseEntry);
#ifdef SKIP_ASM
tCourseEntry* addEntry(tCoursePart* part, int value, const tCourseEntry* source)
{
    for (int i = 0; i < 5; i++) {
        tCourseEntry* entry = &part->Entries[i];
        if (part->Unknown78) {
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
// 64.02%: checked against the assembly; the behaviour is the same; the loop's per-slot pointers and the print flag are
// kept in other registers
void cGameData::initStatPoints()
{
    for (int i = 0; i < 4; i++) {
        if (Slots[i].Index >= 0) {
            tRiderCareer* career = Slots[i].Career;
            Unknown1960[i] = career->Unknown00;
            Unknown1970[i] = Unknown1980[i] = static_cast<int>(career->Unknown00 * 0.3f + 0.5f);
            if (D_002C4670) {
                Unknown1970[i] = 0;
                Unknown1980[i] = 0;
            }
            tRiderDef* def = &gRiderRecords[Slots[i].Record->Rider];
            int left = 0;
            for (int j = 0; j < 4; j++) {
                Unknown1A10[i][j] = career->Unknown10[j];
                Unknown1990[i][j] = career->Unknown10[j];
                Unknown19D0[i][j] = static_cast<int>(def->Unknown18[j] * 0.3f + 0.5f);
                if (D_002C4670) {
                    Unknown1990[i][j] = Unknown19D0[i][j];
                    Unknown1A10[i][j] = Unknown19D0[i][j];
                }
                left += Unknown19D0[i][j] - Unknown1990[i][j];
            }
            if (left < Unknown1980[i]) {
                Unknown1980[i] = left;
                Unknown1970[i] = left;
            }
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", resetTrickBooks__9cGameData);
#ifdef SKIP_ASM
void cGameData::resetTrickBooks()
{
    for (int i = 0; i < 8; i++) {
        Careers[i].Unknown18 = i;
        Careers[i].Unknown1C = 0;
        Careers[i].Unknown20 = 0;
        Careers[i].Unknown24[0] = 0;
        Careers[i].Unknown24[1] = 0;
    }
}
#endif

INCLUDE_ASM("main/gamedata", _GLOBAL_$D$gGameData);

INCLUDE_ASM("main/gamedata", _GLOBAL_$I$gGameData);

#ifdef SKIP_ASM
// A course, as gVenueRecords lists them (descriptive names).
struct tVenueRecord {
    /* 0x00 */ int Id;
    /* 0x04 */ const char* Name;
    /* 0x08 */ const char* ShortName;
    /* 0x0C */ int TimeLimit; // in hundredths
    /* 0x10 */ const char* ModelName;
    /* 0x14 */ const char* FileName;
};
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
tTip gTips[70] = { 0 };

tNewRecord gNewRecords[5] = { 0 };

// The riders.
tRiderDef gRiderRecords[24] = {
    { kRiderHiro, "Hiro", 676354096, 1075325464, 707278868, 405815323, { 0x5A, 0x63, 0x40, 0x3C }, 0, { -93, 80, 0 }, 0x3F4CCCCD, kStanceRegular, 2, 0, 0, static_cast<tRiderVoice>(0), 5 },
    { kRiderKaori, "Kaori", 341717016, 1210851358, 543049768, 607268910, { 0x49, 0x4C, 0x3F, 0x63 }, 0, { -106, 60, 0 }, 0x3F333333, kStanceRegular, 1, 11, 1, static_cast<tRiderVoice>(1), 2 },
    { kRiderJurgen, "Jurgen", 793782292, 1075189038, 607135772, 425680409, { 0x48, 0x52, 0x63, 0x32 }, 0, { -61, 95, 0 }, 0x3F800000, kStanceRegular, 0, 22, 2, static_cast<tRiderVoice>(2), 8 },
    { kRiderMac, "Mac", 542652444, 674176032, 441998896, 792209449, { 0x44, 0x46, 0x55, 0x63 }, 0, { -91, 65, 0 }, 0x3F570A3D, kStanceRegular, 1, 33, 3, static_cast<tRiderVoice>(3), 7 },
    { kRiderMoby, "Moby", 608722732, 1025254442, 441462806, 424952348, { 0x41, 0x4E, 0x4A, 0x5D }, 0, { -84, 75, 0 }, 0x3F5EB852, kStanceGoofy, 0, 44, 4, static_cast<tRiderVoice>(4), 1 },
    { kRiderZoe, "Zoe", 473712672, 1378101288, 608059940, 676476972, { 0x54, 0x54, 0x4E, 0x50 }, 0, { -88, 65, 0 }, 0x3F59999A, kStanceRegular, 0, 55, 5, static_cast<tRiderVoice>(5), 4 },
    { kRiderJP, "JP", 339228452, 1479021596, 641224754, 742936618, { 0x4D, 0x48, 0x4B, 0x5E }, 0, { -79, 85, 0 }, 0x3F666666, kStanceGoofy, 1, 66, 6, static_cast<tRiderVoice>(6), 3 },
    { kRiderElise, "Elise", 741359656, 806890524, 674775084, 457201700, { 0x63, 0x5B, 0x40, 0x4B }, 0, { -76, 70, 0 }, 0x3F70A3D7, kStanceGoofy, 0, 77, 7, static_cast<tRiderVoice>(7), 6 },
    { kRiderLuther, "Luther", 505287700, 169743380, 673057310, 503974430, { 0x41, 0x41, 0x41, 0x41 }, 0, { -96, 50, 0 }, 0x3F400000, kStanceGoofy, 0, 96, 1, static_cast<tRiderVoice>(7), 0 },
    { kRiderAnton, "Anton", 336862750, 505290270, 503979550, 504634890, { 0x41, 0x3C, 0x41, 0x41 }, 0, { -106, 55, 0 }, 0x3F4CCCCD, kStanceRegular, 0, 97, 7, static_cast<tRiderVoice>(7), 0 },
    { kRiderClaude, "Claude", 505290260, 169743380, 673062430, 503979550, { 0x41, 0x37, 0x41, 0x41 }, 0, { -116, 40, 0 }, 0x3F733333, kStanceRegular, 2, 98, 7, static_cast<tRiderVoice>(7), 0 },
    { kRiderMoses, "Moses", 505290270, 336862750, 505290270, 503979550, { 0x3C, 0x37, 0x41, 0x41 }, 0, { -79, 80, 0 }, 0x3F400000, kStanceGoofy, 1, 99, 5, static_cast<tRiderVoice>(7), 0 },
    { kRiderGuy, "Guy", 503979550, 337518090, 840176660, 168435230, { 0x3C, 0x37, 0x3C, 0x41 }, 0, { -81, 60, 0 }, 0x3F4CCCCD, kStanceRegular, 2, 100, 4, static_cast<tRiderVoice>(7), 0 },
    { kRiderSpike, "Spike", 337518110, 337518100, 840179210, 169090590, { 0x32, 0x37, 0x41, 0x41 }, 0, { -101, 85, 0 }, 0x3F733333, kStanceRegular, 0, 101, 6, static_cast<tRiderVoice>(7), 0 },
    { kRiderMike, "Mike", 169745960, 168435230, 1008601630, 503979530, { 0x37, 0x3C, 0x41, 0x41 }, 0, { -61, 105, 0 }, 0x3F800000, kStanceGoofy, 0, 102, 2, static_cast<tRiderVoice>(7), 0 },
    { kRiderRon, "Ron", 505290270, 505290270, 505290270, 503979550, { 0x37, 0x41, 0x3C, 0x32 }, 0, { -76, 103, 0 }, 0x3F400000, kStanceRegular, 2, 103, 5, static_cast<tRiderVoice>(7), 0 },
    { kRiderTroy, "Troy", 336860180, 336860180, 672404500, 336860180, { 0x3C, 0x41, 0x37, 0x32 }, 0, { -81, 83, 0 }, 0x3F4CCCCD, kStanceGoofy, 0, 104, 7, static_cast<tRiderVoice>(7), 0 },
    { kRiderWilly, "Willy", 336860180, 336860180, 840176660, 336860180, { 0x3C, 0x3C, 0x37, 0x37 }, 0, { -61, 105, 0 }, 0x3F666666, kStanceGoofy, 1, 105, 2, static_cast<tRiderVoice>(7), 0 },
    { kRiderPolly, "Polly", 336204820, 169088020, 336204820, 336204820, { 0x37, 0x37, 0x37, 0x37 }, 0, { -56, 88, 0 }, 0x3F400000, kStanceRegular, 2, 106, 1, static_cast<tRiderVoice>(7), 0 },
    { kRiderMacy, "Macy", 336860190, 336204810, 504629780, 336204820, { 0x32, 0x3C, 0x3C, 0x37 }, 0, { -81, 99, 0 }, 0x3F666666, kStanceRegular, 0, 107, 0, static_cast<tRiderVoice>(7), 0 },
    { kRiderMolly, "Molly", 336204830, 336204810, 336202260, 336204810, { 0x37, 0x41, 0x32, 0x32 }, 0, { -76, 88, 0 }, 0x3F400000, kStanceGoofy, 0, 108, 1, static_cast<tRiderVoice>(7), 0 },
    { kRiderChase, "Chase", 169085460, 168432650, 336857610, 336202260, { 0x32, 0x37, 0x32, 0x37 }, 0, { -81, 73, 0 }, 0x3F4CCCCD, kStanceRegular, 1, 109, 5, static_cast<tRiderVoice>(7), 0 },
    { kRiderSaskia, "Saskia", 168430110, 169085450, 336202260, 168432650, { 0x37, 0x32, 0x32, 0x32 }, 0, { -96, 55, 0 }, 0x3F666666, kStanceRegular, 2, 110, 5, static_cast<tRiderVoice>(7), 0 },
    { kRiderRuby, "Ruby", 168430120, 168430090, 503974410, 168430090, { 0x32, 0x32, 0x32, 0x32 }, 0, { -106, 55, 0 }, 0x3F4CCCCD, kStanceGoofy, 1, 111, 7, static_cast<tRiderVoice>(7), 0 },
};

// The boards each rider can have.
tRiderCourseDefs gBoardInfo[24] = {
    { { { { reinterpret_cast<int>("Absolute Zero (Alpine)"), 0, 2, 0 }, { 0x28, 0x29, 0x1A, 0x19 } }, { { reinterpret_cast<int>("Titanium TX (Alpine)"), 1, 2, 0 }, { 0x28, 0x29, 0x1A, 0x19 } }, { { reinterpret_cast<int>("Graphiter (Alpine)"), 2, 2, 5 }, { 0x37, 0x39, 0x25, 0x23 } }, { { reinterpret_cast<int>("Shogun Slinger (Alpine)"), 3, 2, 10 }, { 0x49, 0x4A, 0x30, 0x2D } }, { { reinterpret_cast<int>("Magnate Split (Freestyle)"), 4, 1, 20 }, { 0x26, 0x31, 0x3B, 0x58 } }, { { reinterpret_cast<int>("SSX Chromium (Alpine)"), 5, 2, 35 }, { 0x58, 0x5A, 0x3A, 0x38 } }, { { reinterpret_cast<int>("Corporate (Freestyle)"), 6, 1, 45 }, { 0x3B, 0x3E, 0x4E, 0x5D } }, { { reinterpret_cast<int>("Hiranimo C-Type (Alpine)"), 7, 2, 60 }, { 0x63, 0x63, 0x50, 0x4C } }, { { reinterpret_cast<int>("Metal Opus (Alpine)"), 8, 2, 90 }, { 0x63, 0x63, 0x50, 0x4C } }, { { reinterpret_cast<int>("Technician AK (Alpine)"), 9, 2, 120 }, { 0x63, 0x63, 0x50, 0x4C } }, { { reinterpret_cast<int>("Sunflakez (Alpine)"), 10, 2, 180 }, { 0x63, 0x63, 0x63, 0x63 } } } },
    { { { { reinterpret_cast<int>("Neo-Vixen (Freestyle)"), 0, 1, 0 }, { 0x1B, 0x1C, 0x23, 0x2A } }, { { reinterpret_cast<int>("Lady Love Bug (Freestyle)"), 1, 1, 0 }, { 0x1B, 0x1C, 0x23, 0x2A } }, { { reinterpret_cast<int>("Skyhopper (Freestyle)"), 2, 1, 5 }, { 0x26, 0x27, 0x31, 0x3A } }, { { reinterpret_cast<int>("Moo Moo 22 (Freestyle)"), 3, 1, 10 }, { 0x31, 0x33, 0x40, 0x4C } }, { { reinterpret_cast<int>("Alpha (BX)"), 4, 0, 20 }, { 0x43, 0x4A, 0x3C, 0x2B } }, { { reinterpret_cast<int>("Princes Pie (Freestyle)"), 5, 1, 35 }, { 0x3B, 0x3E, 0x4E, 0x5D } }, { { reinterpret_cast<int>("Corporate (BX)"), 6, 0, 45 }, { 0x4B, 0x45, 0x50, 0x44 } }, { { reinterpret_cast<int>("Kaori-animai (Freestyle)"), 7, 1, 60 }, { 0x51, 0x55, 0x63, 0x63 } }, { { reinterpret_cast<int>("Banana Peeler (Freestyle)"), 8, 1, 90 }, { 0x51, 0x55, 0x63, 0x63 } }, { { reinterpret_cast<int>("Sumo Trick Stick (Freestyle)"), 9, 1, 120 }, { 0x51, 0x55, 0x63, 0x63 } }, { { reinterpret_cast<int>("Perpa Traitor (Freestyle)"), 10, 1, 180 }, { 0x63, 0x63, 0x63, 0x63 } } } },
    { { { { reinterpret_cast<int>("RedBase (BX)"), 0, 0, 0 }, { 0x22, 0x1F, 0x24, 0x1F } }, { { reinterpret_cast<int>("German Scissor (BX)"), 1, 0, 0 }, { 0x22, 0x1F, 0x24, 0x1F } }, { { reinterpret_cast<int>("Otis (BX)"), 2, 0, 5 }, { 0x2F, 0x2C, 0x32, 0x2B } }, { { reinterpret_cast<int>("Metaplate (BX)"), 3, 0, 10 }, { 0x3E, 0x39, 0x41, 0x38 } }, { { reinterpret_cast<int>("Alpenshusser (Alpine)"), 4, 2, 20 }, { 0x4B, 0x4D, 0x25, 0x2D } }, { { reinterpret_cast<int>("Chaotic Crippler (BX)"), 5, 0, 35 }, { 0x4B, 0x45, 0x50, 0x44 } }, { { reinterpret_cast<int>("Corporate (Alpine)"), 6, 2, 45 }, { 0x58, 0x5A, 0x3A, 0x38 } }, { { reinterpret_cast<int>("Jurganim (BX)"), 7, 0, 60 }, { 0x63, 0x5F, 0x63, 0x5D } }, { { reinterpret_cast<int>("Aionic (BX)"), 8, 0, 90 }, { 0x63, 0x5F, 0x63, 0x5D } }, { { reinterpret_cast<int>("The Boot (BX)"), 9, 0, 120 }, { 0x63, 0x5F, 0x63, 0x5D } }, { { reinterpret_cast<int>("HairSuit (BX)"), 10, 0, 180 }, { 0x63, 0x63, 0x63, 0x63 } } } },
    { { { { reinterpret_cast<int>("Weiner (Freestyle)"), 0, 1, 0 }, { 0x1B, 0x1C, 0x23, 0x2A } }, { { reinterpret_cast<int>("Devilstick (Freestyle)"), 1, 1, 0 }, { 0x1B, 0x1C, 0x23, 0x2A } }, { { reinterpret_cast<int>("Razorwire (Freestyle)"), 2, 1, 5 }, { 0x26, 0x27, 0x31, 0x3A } }, { { reinterpret_cast<int>("Boo Boo (Freestyle)"), 3, 1, 10 }, { 0x31, 0x33, 0x40, 0x4C } }, { { reinterpret_cast<int>("Spirit (Alpine)"), 4, 2, 20 }, { 0x37, 0x4D, 0x43, 0x23 } }, { { reinterpret_cast<int>("Benjamin (Freestyle)"), 5, 1, 35 }, { 0x3B, 0x3E, 0x4E, 0x5D } }, { { reinterpret_cast<int>("Buzzsaw (BX)"), 6, 0, 45 }, { 0x4B, 0x45, 0x50, 0x44 } }, { { reinterpret_cast<int>("AnimMac (Freestyle)"), 7, 1, 60 }, { 0x51, 0x55, 0x63, 0x63 } }, { { reinterpret_cast<int>("VeloCity (Freestyle)"), 8, 1, 90 }, { 0x51, 0x55, 0x63, 0x63 } }, { { reinterpret_cast<int>("WildWest (Freestyle)"), 9, 1, 120 }, { 0x51, 0x55, 0x63, 0x63 } }, { { reinterpret_cast<int>("Interrupting Pirate (Freestyle)"), 10, 1, 180 }, { 0x63, 0x63, 0x63, 0x63 } } } },
    { { { { reinterpret_cast<int>("Plasmatic (BX)"), 0, 0, 0 }, { 0x22, 0x1F, 0x24, 0x1F } }, { { reinterpret_cast<int>("Patriot (BX)"), 1, 0, 0 }, { 0x22, 0x1F, 0x24, 0x1F } }, { { reinterpret_cast<int>("Cutting (BX)"), 2, 0, 5 }, { 0x2F, 0x2C, 0x32, 0x2B } }, { { reinterpret_cast<int>("Entomology (BX)"), 3, 0, 10 }, { 0x3E, 0x39, 0x41, 0x38 } }, { { reinterpret_cast<int>("Essence (Freestyle)"), 4, 1, 20 }, { 0x4E, 0x31, 0x45, 0x58 } }, { { reinterpret_cast<int>("Greenblade (BX)"), 5, 0, 35 }, { 0x4B, 0x45, 0x50, 0x44 } }, { { reinterpret_cast<int>("Kinoptic (Alpine)"), 6, 2, 45 }, { 0x58, 0x32, 0x3A, 0x56 } }, { { reinterpret_cast<int>("AnimMoby (BX)"), 7, 0, 60 }, { 0x63, 0x5F, 0x63, 0x5D } }, { { reinterpret_cast<int>("Datum (BX)"), 8, 0, 90 }, { 0x63, 0x5F, 0x63, 0x5D } }, { { reinterpret_cast<int>("Sloppy Bite (BX)"), 9, 0, 120 }, { 0x63, 0x5F, 0x63, 0x5D } }, { { reinterpret_cast<int>("BlooGoo (BX)"), 10, 0, 180 }, { 0x63, 0x63, 0x63, 0x63 } } } },
    { { { { reinterpret_cast<int>("Seratonin Screwball (BX)"), 0, 0, 0 }, { 0x22, 0x1F, 0x24, 0x1F } }, { { reinterpret_cast<int>("Anarchy (BX)"), 1, 0, 0 }, { 0x22, 0x1F, 0x24, 0x1F } }, { { reinterpret_cast<int>("Bad Girl (BX)"), 2, 0, 5 }, { 0x2F, 0x2C, 0x32, 0x2B } }, { { reinterpret_cast<int>("Lethium Surprise (BX)"), 3, 0, 10 }, { 0x3E, 0x39, 0x41, 0x38 } }, { { reinterpret_cast<int>("Plastic You (Freestyle)"), 4, 1, 20 }, { 0x30, 0x45, 0x4F, 0x58 } }, { { reinterpret_cast<int>("Alien Blues (BX)"), 5, 0, 35 }, { 0x4B, 0x45, 0x50, 0x44 } }, { { reinterpret_cast<int>("Chaos (Freestyle)"), 6, 1, 45 }, { 0x3B, 0x3E, 0x4E, 0x5D } }, { { reinterpret_cast<int>("Zoanim (BX)"), 7, 0, 60 }, { 0x63, 0x5F, 0x63, 0x5D } }, { { reinterpret_cast<int>("Atomic Crush (BX)"), 8, 0, 90 }, { 0x63, 0x5F, 0x63, 0x5D } }, { { reinterpret_cast<int>("Bomb Dropper (BX)"), 9, 0, 120 }, { 0x63, 0x5F, 0x63, 0x5D } }, { { reinterpret_cast<int>("Righteous Path (BX)"), 10, 0, 180 }, { 0x63, 0x63, 0x63, 0x63 } } } },
    { { { { reinterpret_cast<int>("ShowStopper (Freestyle)"), 0, 1, 0 }, { 0x1B, 0x1C, 0x23, 0x2A } }, { { reinterpret_cast<int>("JetSetter (Freestyle)"), 1, 1, 0 }, { 0x1B, 0x26, 0x23, 0x2A } }, { { reinterpret_cast<int>("Magnate Split (Freestyle)"), 2, 1, 5 }, { 0x26, 0x27, 0x31, 0x3A } }, { { reinterpret_cast<int>("Eurotech (Freestyle)"), 3, 1, 10 }, { 0x31, 0x33, 0x40, 0x4C } }, { { reinterpret_cast<int>("Suave (BX)"), 4, 0, 20 }, { 0x4D, 0x2C, 0x32, 0x49 } }, { { reinterpret_cast<int>("Resonance (Freestyle)"), 5, 1, 35 }, { 0x3B, 0x3E, 0x4E, 0x5D } }, { { reinterpret_cast<int>("Chaos Crippler (BX)"), 6, 0, 45 }, { 0x4B, 0x45, 0x50, 0x44 } }, { { reinterpret_cast<int>("JP Ego-anim (Freestyle)"), 7, 1, 60 }, { 0x51, 0x55, 0x63, 0x63 } }, { { reinterpret_cast<int>("Hucker Special (Freestyle)"), 8, 1, 90 }, { 0x51, 0x55, 0x63, 0x63 } }, { { reinterpret_cast<int>("Big Poppa (Freestyle)"), 9, 1, 120 }, { 0x51, 0x55, 0x63, 0x63 } }, { { reinterpret_cast<int>("Crazy Ates (Freestyle)"), 10, 1, 180 }, { 0x63, 0x63, 0x63, 0x63 } } } },
    { { { { reinterpret_cast<int>("Kamoniwana (BX)"), 0, 0, 0 }, { 0x28, 0x29, 0x1A, 0x19 } }, { { reinterpret_cast<int>("Angel (BX)"), 1, 0, 0 }, { 0x28, 0x29, 0x1A, 0x19 } }, { { reinterpret_cast<int>("SmoothMaker (BX)"), 2, 0, 5 }, { 0x37, 0x39, 0x25, 0x23 } }, { { reinterpret_cast<int>("Butterfly High (BX)"), 3, 0, 10 }, { 0x49, 0x4A, 0x30, 0x2D } }, { { reinterpret_cast<int>("True Colours (Alpine)"), 4, 2, 20 }, { 0x2F, 0x5E, 0x32, 0x21 } }, { { reinterpret_cast<int>("Buttercup (BX)"), 5, 0, 35 }, { 0x58, 0x5A, 0x3A, 0x38 } }, { { reinterpret_cast<int>("Baby Doll (Freestyle)"), 6, 1, 45 }, { 0x3B, 0x3E, 0x4E, 0x5D } }, { { reinterpret_cast<int>("Eliseanime (BX)"), 7, 0, 60 }, { 0x63, 0x63, 0x50, 0x4C } }, { { reinterpret_cast<int>("First Date (BX)"), 8, 0, 90 }, { 0x63, 0x63, 0x50, 0x4C } }, { { reinterpret_cast<int>("Last Date (BX)"), 9, 0, 120 }, { 0x63, 0x63, 0x50, 0x4C } }, { { reinterpret_cast<int>("Snobubbles (BX)"), 10, 0, 180 }, { 0x63, 0x63, 0x63, 0x63 } } } },
    { { { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } } },
    { { { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } } },
    { { { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } } },
    { { { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } } },
    { { { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } } },
    { { { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } } },
    { { { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } } },
    { { { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } } },
    { { { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } } },
    { { { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } } },
    { { { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } } },
    { { { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } } },
    { { { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } } },
    { { { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } } },
    { { { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } } },
    { { { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } } } },
};

tBoardDef kBoardDefs[8] = {
    { 0, reinterpret_cast<int>("Rammstein"), 5, { 0, 0, 0x63, 0 } },
    { 1, reinterpret_cast<int>("Volt"), 20, { 0, 0x27, 0, 0 } },
    { 2, reinterpret_cast<int>("Vite 2"), 35, { 0, 0, 0, 0x27 } },
    { 3, reinterpret_cast<int>("Jacked"), 50, { 0, 0, 0, 0x63 } },
    { 4, reinterpret_cast<int>("Kikomota"), 65, { 0x27, 0, 0, 0 } },
    { 5, reinterpret_cast<int>("Omatic"), 80, { 0, 0, 0x27, 0 } },
    { 6, reinterpret_cast<int>("Peel"), 95, { 0x63, 0, 0, 0 } },
    { 7, reinterpret_cast<int>("Merqury Wax"), 100, { 0, 0x63, 0, 0 } },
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

// The button rows of the tricks, by board kind and control layout.
int kTrickInputs[8][3][15] = {
    { { 7, 11, 12, 22, 13, 25, 14, 9, 5, 8, 21, 0, 2, 16, 4 }, { 7, 11, 12, 22, 13, 25, 14, 9, 5, 8, 2, 0, 6, 16, 4 }, { 11, 7, 22, 12, 25, 13, 14, 8, 5, 9, 4, 18, 2, 16, 3 } },
    { { 7, 11, 12, 22, 13, 25, 17, 15, 5, 0, 24, 10, 8, 16, 4 }, { 11, 7, 22, 12, 25, 13, 14, 5, 21, 10, 0, 8, 2, 16, 4 }, { 11, 7, 22, 12, 25, 13, 14, 8, 5, 9, 4, 18, 2, 6, 21 } },
    { { 11, 7, 22, 12, 25, 13, 14, 5, 21, 9, 2, 8, 19, 16, 4 }, { 7, 11, 12, 22, 13, 25, 20, 21, 6, 9, 16, 1, 2, 8, 19 }, { 11, 7, 22, 12, 25, 13, 14, 8, 5, 9, 4, 18, 2, 16, 3 } },
    { { 7, 11, 12, 22, 13, 25, 0, 21, 15, 16, 2, 9, 14, 8, 4 }, { 11, 7, 22, 12, 25, 13, 24, 5, 21, 23, 20, 19, 9, 2, 4 }, { 11, 7, 22, 12, 25, 13, 14, 8, 5, 9, 4, 18, 2, 16, 3 } },
    { { 11, 7, 22, 12, 25, 13, 1, 5, 21, 23, 0, 16, 2, 8, 4 }, { 7, 11, 12, 22, 13, 25, 23, 15, 5, 8, 2, 10, 19, 9, 4 }, { 11, 7, 22, 12, 25, 13, 14, 8, 5, 9, 4, 18, 2, 16, 3 } },
    { { 11, 7, 22, 12, 25, 13, 15, 5, 21, 10, 2, 19, 8, 24, 4 }, { 7, 11, 12, 22, 13, 25, 17, 0, 5, 24, 6, 10, 2, 23, 4 }, { 11, 7, 22, 12, 25, 13, 14, 8, 5, 9, 4, 18, 2, 6, 21 } },
    { { 7, 11, 12, 22, 13, 25, 20, 14, 15, 8, 1, 9, 2, 16, 19 }, { 11, 7, 22, 12, 25, 13, 15, 5, 21, 9, 2, 16, 6, 8, 4 }, { 11, 7, 22, 12, 25, 13, 14, 8, 5, 9, 4, 18, 2, 16, 3 } },
    { { 7, 11, 12, 22, 13, 25, 16, 21, 6, 8, 2, 0, 9, 15, 4 }, { 7, 11, 12, 22, 13, 25, 16, 21, 6, 8, 2, 0, 9, 15, 4 }, { 11, 7, 22, 12, 25, 13, 14, 8, 5, 9, 4, 18, 2, 6, 21 } },
};

tUnknown27DDC0 D_0027DDC0[24][4] = {
    { { reinterpret_cast<int>("Vapour"), 0 }, { reinterpret_cast<int>("Archtype"), 0 }, { reinterpret_cast<int>("Stealth"), 50 }, { reinterpret_cast<int>("Nemesis"), 120 } },
    { { reinterpret_cast<int>("Blush"), 0 }, { reinterpret_cast<int>("Tango"), 0 }, { reinterpret_cast<int>("Day-Z"), 50 }, { reinterpret_cast<int>("BumbleBee"), 120 } },
    { { reinterpret_cast<int>("November"), 0 }, { reinterpret_cast<int>("Fallout"), 0 }, { reinterpret_cast<int>("Tracker"), 50 }, { reinterpret_cast<int>("Autumn"), 120 } },
    { { reinterpret_cast<int>("Sunday Best"), 0 }, { reinterpret_cast<int>("Camorade"), 0 }, { reinterpret_cast<int>("Macjacket"), 50 }, { reinterpret_cast<int>("G.I.Mojo"), 120 } },
    { { reinterpret_cast<int>("Emperor"), 0 }, { reinterpret_cast<int>("Entomolo"), 0 }, { reinterpret_cast<int>("Anarchist"), 50 }, { reinterpret_cast<int>("EagleEye"), 120 } },
    { { reinterpret_cast<int>("Vivid"), 0 }, { reinterpret_cast<int>("Livid"), 0 }, { reinterpret_cast<int>("Viper"), 50 }, { reinterpret_cast<int>("Olio"), 120 } },
    { { reinterpret_cast<int>("Atlantic"), 0 }, { reinterpret_cast<int>("FlyBoy"), 0 }, { reinterpret_cast<int>("Bandit"), 50 }, { reinterpret_cast<int>("Revolution"), 120 } },
    { { reinterpret_cast<int>("Venus"), 0 }, { reinterpret_cast<int>("Aphrodite"), 0 }, { reinterpret_cast<int>("DoubleTake"), 50 }, { reinterpret_cast<int>("2nd Skin"), 120 } },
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
int D_002C4660 = 1;
int gCheatUnlockAll = 0;
int D_002C4668 = 0;
int D_002C466C = 0;
int D_002C4670 = 0;
int D_002C4674 = 0;
int D_002C4678 = 0;
int D_002C467C = 0;
int D_002C4680 = 0;
#endif
