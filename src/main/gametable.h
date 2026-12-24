#ifndef MAIN_GAMETABLE_H
#define MAIN_GAMETABLE_H

// The game-data table D_0027A598, this game's layout (SSX Tricky's tAIUnknownTable, its D_0032B390): the one
// declaration of the class, included by every unit that reads it (src/main/gamedata.h includes it too). Each file
// declares `extern tAIUnknownTable D_0027A598;` itself. Only what decompiled code uses is declared.

// The base of the table (its constructor and destructor are in _Unknown/tu_00157290; which members are the
// base's isn't known beyond the first).
class cUnknown1572D0 {
public:
    cUnknown1572D0();
    ~cUnknown1572D0();

    /* 0x0000 */ int Unknown0000;
};

// The sub-object at 0x1648 (SSX Tricky's tAIUnknown320C; defined in _Unknown/tu_00159268).
// Six places, then six times (hundredths, as drawn for the riders nobody plays).
struct tHeatResults {
    /* 0x00 */ int Places[6];
    /* 0x18 */ int Times[6];
};

class tAIUnknown320C : public cUnknown1572D0 {
public:
    tAIUnknown320C();
    ~tAIUnknown320C();
    void func_001593E0(struct tRiderSlot* slot);
    int func_00159410();
    int func_00159470();
    void func_00159478();
    void func_001595E0();
    void func_001595E8();
    int func_00159938();

    /* 0x04 */ struct tTableOptions* Options; // the table's 0x4
    /* 0x08 */ struct tAIUnknownRoster* Race;
    /* 0x0C */ struct tHeatResults* Results; // the table's 0x1674
    /* 0x10 */ struct tRiderSlot* Slot;
    /* 0x14 */ int Heat;
    /* 0x18 */ float Unknown18;
};

// A rider's record (0x18 bytes): eight of them in the options, and two copies in each player slot.
struct tRiderRecord {
    /* 0x00 */ int Rider;
    /* 0x04 */ unsigned char Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
};

// Four bytes a rider has for each course.
struct tRiderCourseBytes {
    /* 0x0 */ unsigned char A;
    /* 0x1 */ unsigned char B;
    /* 0x2 */ unsigned char C;
    /* 0x3 */ unsigned char D;
};

struct tRiderShorts {
    /* 0x0 */ short A;
    /* 0x2 */ short B;
};

// What the game keeps for each of the eight riders (0xC4 bytes at 0xCC).
struct tRiderCareer {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ unsigned char Unknown0C[4];
    /* 0x10 */ unsigned char Unknown10[4];
    /* 0x14 */ int Unknown14; // the board
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ int Unknown24[2]; // bit sets
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ tRiderCourseBytes Unknown30[11];
    /* 0x5C */ int Unknown5C; // a bit set
    /* 0x60 */ int Unknown60; // a bit set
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
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Value;
};

// A best list (0x80 bytes); two for each course.
struct tCoursePart {
    void func_00156E90(int lowest, int unknown);

    /* 0x00 */ tCourseEntry Entries[5];
    /* 0x78 */ int Unknown78; // whether the lower value is the better one
    /* 0x7C */ int Unknown7C;
};

struct tCourseRecords {
    /* 0x00 */ tCoursePart A;
    /* 0x80 */ tCoursePart B;
};

// One of the six players of a race (0x68 bytes at 0x127C).
struct tRacePlayer {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ char Name[0x4C];
    /* 0x50 */ int Unknown50;
    /* 0x54 */ signed char Rider;
    /* 0x55 */ char Unknown55[7];
    /* 0x5C */ float Unknown5C;
    /* 0x60 */ char Unknown60[8];
};

// The part of the table from 0x1278, D_0027B810 by its own symbol (0x290 bytes: the replay saves it as one
// block): the race being set up. SSX Tricky's tAIUnknownRoster; the second name of a member is the one Tricky's
// offsets give it, which src/ai still uses.
struct tAIUnknownRoster {
    // Descriptive names.
    int getCourse() const { return Track; }
    int getTrack() const { return Track; }
    int getMode() const { return Mode; }

    union {
        /* 0x000 */ int NumPlayers;
        /* 0x000 */ int Count;
    };
    /* 0x004 */ tRacePlayer Players[6];
    union {
        /* 0x274 */ int Track;
        /* 0x274 */ int Unknown31C;
    };
    union {
        /* 0x278 */ int Mode;
        /* 0x278 */ int Unknown320;
    };
    /* 0x27C */ int Unknown27C;
    /* 0x280 */ int Unknown280;
    union {
        /* 0x284 */ int Unknown284; // the heat in the low half
        /* 0x284 */ int Unknown330;
        /* 0x284 */ unsigned short Unknown284Low;
    };
    /* 0x288 */ char Unknown288[4];
    union {
        /* 0x28C */ int Unknown28C;
        /* 0x28C */ int Unknown338;
    };
};

// The entries of D_0027C380 (0x3C bytes each): the riders.
struct tRiderDef {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ unsigned char Unknown18[4];
    /* 0x1C */ unsigned char Unknown1C;
    /* 0x1D */ char Unknown1D[3];
    /* 0x20 */ int Unknown20;
    /* 0x24 */ int Unknown24;
    /* 0x28 */ int Unknown28;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int Unknown34;
    /* 0x38 */ int Unknown38;
};

// The entries of D_0027E0C0 (0x10 bytes each).
struct tBoardDef {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ unsigned char Unknown0C[4];
};

// D_0027C920: what each rider has for each course (0xDC bytes a rider).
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

class tAIUnknownTable : public cUnknown1572D0 {
public:
    tAIUnknownTable();
    ~tAIUnknownTable();
    void func_00152400();
    void func_00152440();
    const unsigned short* func_00152CA8();
    void func_00152DF8();
    int func_00152EA8();
    int func_00152EC8();
    bool func_00152EE8(int player);
    int func_00152F20();
    void func_00152FC8();
    void func_00153020();
    tCoursePart* func_00153F58(int type, int course);
    const unsigned short* func_00153F90(int place);
    void func_001540A8(int player, int rider);
    void func_00154218(int player);
    void func_00154260();
    void func_001543F0();
    void func_00154518();
    int func_00154578(int bit);
    int func_00154598(int bit);
    int func_00154610(int course);
    int func_00154718(int course);
    int func_00154788(int player, int bit);
    int func_00154808(int player, int bit);
    int func_00154888(int player, int board);
    bool func_00154920();
    int func_00154948(int course);
    void func_00154998(int player);
    int* func_00154A38(int player);
    int* func_00154A70(int player);
    int func_00154AB0(int player);
    tRiderCareer* func_00154B40(int player);
    int func_00154C60(int player);
    int func_00154C98(int player);
    int func_00154CC8(int player, int stat);
    int func_00154E18(int player, int stat);
    void func_00154F60(int player, tAIUnknownStat* stat);
    void func_00155010(int player, int course, tAIUnknownStat* stat);
    void func_001550C8(int player, int board, tAIUnknownStat* stat);
    const unsigned short* func_00155178(int player);
    int func_00155290(int player);
    char* func_00155370(int player);
    char* func_001553A8(int player, const char* name);
    int func_00155508(int player);
    int func_00155558(int player, int value);
    int func_001555B8(int player, int board);
    int func_00155610(int player);
    int func_00155660(int player, int value);
    int func_001556C0(int player, int board);
    int func_00155718(int player);
    int func_00155768(int player, int value);
    int func_001557C8(int player, int board);
    int func_00155820(int player);
    int func_00155870(int player, int value);
    int func_001558D0(int player, int board);
    int func_00155928(int player);
    int func_00155978(int player, int value);
    int func_001559D8(int player, int board);
    int func_00155A30(int player);
    void func_00155A68(int player, unsigned char value);
    int func_00155AB0(int player);
    void func_00155AE8(int player, int value);
    int func_00155B30(int player);
    void func_00155B68(int player, int value);
    int func_00155BB0(int player);
    void func_00155BE8(int player, int value);
    int func_00155C30(int player);
    void func_00155C68(int player, int value);
    int func_00155CB0(int player);
    void func_00155CE8(int player, int value);
    void func_00155D30();
    void func_001560D8(int player);
    void func_00156150(tRiderSlot* slot, tBoardDef* board, tRiderCourseDef* course, tAIUnknownStat* stat);
    void func_00156268();
    void func_00156358(tRiderDef* rider, tRiderRecord* record);
    void func_00156388();
    void func_00156408();
    void func_00156528();
    void func_00156618();
    void func_00156718();
    void func_00156990();
    int func_00156B18(int player);
    int func_00156B78(int player);
    void func_00156B88(int rider);
    void func_00156DA8();
    void func_00156DE8();
    void* func_00156E18();
    void func_00156E40();
    void func_00156FE0();
    void func_001571E8();

    // defined in _Unknown/tu_00157290
    void func_00158808(tRiderSlot* slot, tRacePlayer* player);
    void func_00158C78(tRiderDef* rider, const char* name, tRacePlayer* player);
    int func_00159028(int rider, int board, int value);
    int func_00159078(int rider, int board, int value);
    int func_001590B8(int rider, int board, int value);
    int func_001590F8(int rider, int board, int value);
    int func_00159138(int rider, int board, int value);
    void func_00159178(unsigned char* out, const int* values);

    // Descriptive names; retail forms the address of the table or of the roster first.
    tAIUnknownRoster* getRoster() { return &Roster; }
    tTableOptions* getOptions() { return reinterpret_cast<tTableOptions*>(&Unknown0004); }
    int getTrack() const { return Roster.Track; }
    int getMode() const { return Roster.Mode; }

    // 0x0004-0x1278: the options (0x1274 bytes, cleared as one block)
    /* 0x0004 */ int Unknown0004;
    /* 0x0008 */ int Unknown0008; // a bit set
    /* 0x000C */ tRiderRecord Records[8];
    /* 0x00CC */ tRiderCareer Careers[8];
    /* 0x06EC */ char Names[4][10];
    /* 0x0714 */ float Unknown0714;
    /* 0x0718 */ float Unknown0718;
    /* 0x071C */ float Unknown071C;
    /* 0x0720 */ float Unknown0720;
    /* 0x0724 */ float Unknown0724;
    /* 0x0728 */ int Unknown0728;
    /* 0x072C */ int Unknown072C;
    /* 0x0730 */ int Unknown0730;
    /* 0x0734 */ int Unknown0734;
    /* 0x0738 */ int Unknown0738;
    /* 0x073C */ int Unknown073C;
    /* 0x0740 */ int Unknown0740;
    /* 0x0744 */ int Unknown0744[4];
    /* 0x0754 */ int Unknown0754;
    /* 0x0758 */ int Unknown0758;
    /* 0x075C */ int Unknown075C;
    /* 0x0760 */ int Unknown0760;
    /* 0x0764 */ float Unknown0764;
    /* 0x0768 */ int Unknown0768;
    /* 0x076C */ int Unknown076C;
    /* 0x0770 */ tCourseRecords Courses[11];
    /* 0x1270 */ char Unknown1270[8];
    /* 0x1278 */ tAIUnknownRoster Roster;
    /* 0x1508 */ tRiderSlot Slots[4];
    /* 0x1648 */ tAIUnknown320C Unknown1648;
    /* 0x1664 */ int Unknown1664; // set when there is something to save
    /* 0x1668 */ int Unknown1668;
    /* 0x166C */ int Unknown166C;
    /* 0x1670 */ int Unknown1670;
    /* 0x1674 */ int Unknown1674[6];
    /* 0x168C */ int Unknown168C[34];
    /* 0x1714 */ int Unknown1714[146];
    /* 0x195C */ char* Unknown195C; // the replay's save buffer
    /* 0x1960 */ int Unknown1960[4];
    /* 0x1970 */ int Unknown1970[4];
    /* 0x1980 */ int Unknown1980[4];
    /* 0x1990 */ int Unknown1990[4][4];
    /* 0x19D0 */ int Unknown19D0[4][4];
    /* 0x1A10 */ int Unknown1A10[4][4];
};

extern "C" int func_00154078(tAIUnknownTable* table); // main/gamedata

#endif /* MAIN_GAMETABLE_H */
