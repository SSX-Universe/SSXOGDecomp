// Descriptive file name (the real one isn't known): the table's defaults and the riders' equipment tables.
#include "common.h"
#ifdef SKIP_ASM
#include "main/gametable.h"
#include "bxassert.h"
#include "realmem.h"
#include "string.h"
#include "math/eamath.h"

extern cGameData gGameData;
extern "C" int libc__strcmp(const char* first, const char* second);

struct tUnknownNamed {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ const char* Name;
    /* 0x8 */ int Unknown8;
};

// The 16-byte entries of the equipment tables.
struct tUnknownEquip {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Unknown4;
    /* 0x8 */ int Unknown8;
    /* 0xC */ int UnknownC;
};

struct tUnknownAverage {
    /* 0x0 */ int Count;
    /* 0x4 */ int Offsets[3];
};

extern int D_0027E7E8[];
extern tUnknownAverage kStatAverages[4];
static tUnknownEquip D_002C6788[24][8];
static tUnknownEquip D_002C7388[24][4];
static int D_002C7988[8][11];
extern tRiderDef gRiderRecords[];
extern tBoardDef kBoardDefs[];
extern tRiderCourseDefs gBoardInfo[];
extern int D_002C4668;
extern int D_002C466C;
extern int D_002C4670;
extern int D_002C4674;
extern int D_002C4678;
extern int D_002C467C;
extern int D_002C4660; // set until the tables are filled
extern tUnknownNamed* gBoardsByName[8];
extern tUnknownNamed* gBoardsByThreshold[8];
extern "C" void func_0025A770(void* base, int count, int size, int (*compare)(const void*, const void*));
int compareByName(tUnknownNamed** first, tUnknownNamed** second);
int func_001572B8(tUnknownNamed** first, tUnknownNamed** second);
extern "C" char* libc__strcpy_newlib_(char* to, const char* from);

// The riders' definitions (tRiderDef) as these two read them.
struct tRiderDefView {
    /* 0x00 */ tGameRider Rider;
    /* 0x04 */ const char* Name;
    /* 0x08 */ unsigned char Stats[0x10];
    /* 0x18 */ unsigned char Best[4];
    /* 0x1C */ unsigned char Unknown1C;
    /* 0x1D */ unsigned char Unknown1D;
    /* 0x1E */ unsigned char Unknown1E;
    /* 0x20 */ float Unknown20;
    /* 0x24 */ tRiderStance Unknown24;
    /* 0x28 */ tBoardKind Unknown28;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ tTrickInputs Unknown30;
    /* 0x34 */ int Unknown34;
    /* 0x38 */ unsigned char Unknown38;
    /* 0x39 */ unsigned char Pad39[3];
};

// A race player (tRacePlayer) as these two fill it.
struct tRacePlayerView {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ char Name[0xA];
    /* 0x0E */ unsigned char Stats[0x10];
    /* 0x1E */ unsigned char Unknown1E;
    /* 0x1F */ unsigned char Unknown1F;
    /* 0x20 */ unsigned char Unknown20;
    /* 0x24 */ int Rider;
    /* 0x28 */ tRiderStance Unknown28;
    /* 0x2C */ tBoardKind Unknown2C;
    /* 0x30 */ tRiderTexture BoardTextureId;
    /* 0x34 */ tRiderTexture SuitTextureId;
    /* 0x38 */ tRiderModel BodyModelId;
    /* 0x3C */ tRiderTexture HeadTextureId;
    /* 0x40 */ tRiderModel HeadModelId;
    /* 0x44 */ tTrickInputs Unknown44;
    /* 0x48 */ float Unknown48;
    /* 0x4C */ unsigned char Unknown4C;
    /* 0x50 */ tSpecialBoard Board;
    /* 0x54 */ signed char Index;
    /* 0x55 */ signed char Unknown55;
    /* 0x56 */ signed char Unknown56;
    /* 0x58 */ tControllerSetup Unknown58;
    /* 0x5C */ float Unknown5C;
    /* 0x60 */ tBool Unknown60;
    /* 0x64 */ tBool Unknown64;
};
#endif

INCLUDE_ASM("main/riderstats", compareByName__FPP13tUnknownNamedT0);
#ifdef SKIP_ASM
int compareByName(tUnknownNamed** first, tUnknownNamed** second)
{
    return libc__strcmp((*first)->Name, (*second)->Name);
}
#endif

INCLUDE_ASM("main/riderstats", func_001572B8__FPP13tUnknownNamedT0);
#ifdef SKIP_ASM
int func_001572B8(tUnknownNamed** first, tUnknownNamed** second)
{
    return (*first)->Unknown8 - (*second)->Unknown8;
}
#endif

INCLUDE_ASM("main/riderstats", __14cUnknown1572D0);
#ifdef SKIP_ASM
// The values are this function's own; retail stores them one by one.
// 79.8%: registers; where retail runs out it reloads a number from where it stored it
cUnknown1572D0::cUnknown1572D0()
{
    if (D_002C4660) {
        D_002C6788[0][0].Unknown0 = 0;
        D_002C6788[0][0].Unknown4 = 0;
        D_002C6788[0][0].Unknown8 = 10;
        D_002C6788[0][0].UnknownC = 8;
        D_002C6788[0][1].Unknown0 = 1;
        D_002C6788[0][1].Unknown4 = 0;
        D_002C6788[0][1].Unknown8 = 10;
        D_002C6788[0][1].UnknownC = 8;
        D_002C6788[0][2].Unknown0 = 2;
        D_002C6788[0][2].Unknown4 = 0;
        D_002C6788[0][2].Unknown8 = 10;
        D_002C6788[0][2].UnknownC = 8;
        D_002C6788[0][3].Unknown0 = 3;
        D_002C6788[0][3].Unknown4 = 0;
        D_002C6788[0][3].Unknown8 = 10;
        D_002C6788[0][3].UnknownC = 8;
        D_002C6788[0][4].Unknown0 = 4;
        D_002C6788[0][4].Unknown4 = 0;
        D_002C6788[0][4].Unknown8 = 10;
        D_002C6788[0][4].UnknownC = 8;
        D_002C6788[0][5].Unknown0 = 5;
        D_002C6788[0][5].Unknown4 = 0;
        D_002C6788[0][5].Unknown8 = 10;
        D_002C6788[0][5].UnknownC = 8;
        D_002C6788[0][6].Unknown0 = 6;
        D_002C6788[0][6].Unknown4 = 0;
        D_002C6788[0][6].Unknown8 = 10;
        D_002C6788[0][6].UnknownC = 8;
        D_002C6788[0][7].Unknown0 = 7;
        D_002C6788[0][7].Unknown4 = 0;
        D_002C6788[0][7].Unknown8 = 10;
        D_002C6788[0][7].UnknownC = 8;
        D_002C6788[1][0].Unknown0 = 8;
        D_002C6788[1][0].Unknown4 = 1;
        D_002C6788[1][0].Unknown8 = 11;
        D_002C6788[1][0].UnknownC = 9;
        D_002C6788[1][1].Unknown0 = 9;
        D_002C6788[1][1].Unknown4 = 1;
        D_002C6788[1][1].Unknown8 = 11;
        D_002C6788[1][1].UnknownC = 9;
        D_002C6788[1][2].Unknown0 = 10;
        D_002C6788[1][2].Unknown4 = 1;
        D_002C6788[1][2].Unknown8 = 11;
        D_002C6788[1][2].UnknownC = 9;
        D_002C6788[1][3].Unknown0 = 11;
        D_002C6788[1][3].Unknown4 = 1;
        D_002C6788[1][3].Unknown8 = 11;
        D_002C6788[1][3].UnknownC = 9;
        D_002C6788[1][4].Unknown0 = 12;
        D_002C6788[1][4].Unknown4 = 1;
        D_002C6788[1][4].Unknown8 = 11;
        D_002C6788[1][4].UnknownC = 9;
        D_002C6788[1][5].Unknown0 = 13;
        D_002C6788[1][5].Unknown4 = 1;
        D_002C6788[1][5].Unknown8 = 11;
        D_002C6788[1][5].UnknownC = 9;
        D_002C6788[1][6].Unknown0 = 14;
        D_002C6788[1][6].Unknown4 = 1;
        D_002C6788[1][6].Unknown8 = 11;
        D_002C6788[1][6].UnknownC = 9;
        D_002C6788[1][7].Unknown0 = 15;
        D_002C6788[1][7].Unknown4 = 1;
        D_002C6788[1][7].Unknown8 = 11;
        D_002C6788[1][7].UnknownC = 9;
        D_002C6788[2][0].Unknown0 = 0;
        D_002C6788[2][0].Unknown4 = 2;
        D_002C6788[2][0].Unknown8 = 10;
        D_002C6788[2][0].UnknownC = 10;
        D_002C6788[2][1].Unknown0 = 1;
        D_002C6788[2][1].Unknown4 = 2;
        D_002C6788[2][1].Unknown8 = 10;
        D_002C6788[2][1].UnknownC = 10;
        D_002C6788[2][2].Unknown0 = 2;
        D_002C6788[2][2].Unknown4 = 2;
        D_002C6788[2][2].Unknown8 = 10;
        D_002C6788[2][2].UnknownC = 10;
        D_002C6788[2][3].Unknown0 = 3;
        D_002C6788[2][3].Unknown4 = 2;
        D_002C6788[2][3].Unknown8 = 10;
        D_002C6788[2][3].UnknownC = 10;
        D_002C6788[2][4].Unknown0 = 4;
        D_002C6788[2][4].Unknown4 = 2;
        D_002C6788[2][4].Unknown8 = 10;
        D_002C6788[2][4].UnknownC = 10;
        D_002C6788[2][5].Unknown0 = 5;
        D_002C6788[2][5].Unknown4 = 2;
        D_002C6788[2][5].Unknown8 = 10;
        D_002C6788[2][5].UnknownC = 10;
        D_002C6788[2][6].Unknown0 = 6;
        D_002C6788[2][6].Unknown4 = 2;
        D_002C6788[2][6].Unknown8 = 10;
        D_002C6788[2][6].UnknownC = 10;
        D_002C6788[2][7].Unknown0 = 7;
        D_002C6788[2][7].Unknown4 = 2;
        D_002C6788[2][7].Unknown8 = 10;
        D_002C6788[2][7].UnknownC = 10;
        D_002C6788[3][0].Unknown0 = 0;
        D_002C6788[3][0].Unknown4 = 3;
        D_002C6788[3][0].Unknown8 = 8;
        D_002C6788[3][0].UnknownC = 11;
        D_002C6788[3][1].Unknown0 = 1;
        D_002C6788[3][1].Unknown4 = 3;
        D_002C6788[3][1].Unknown8 = 8;
        D_002C6788[3][1].UnknownC = 11;
        D_002C6788[3][2].Unknown0 = 2;
        D_002C6788[3][2].Unknown4 = 3;
        D_002C6788[3][2].Unknown8 = 8;
        D_002C6788[3][2].UnknownC = 11;
        D_002C6788[3][3].Unknown0 = 3;
        D_002C6788[3][3].Unknown4 = 3;
        D_002C6788[3][3].Unknown8 = 8;
        D_002C6788[3][3].UnknownC = 11;
        D_002C6788[3][4].Unknown0 = 4;
        D_002C6788[3][4].Unknown4 = 3;
        D_002C6788[3][4].Unknown8 = 8;
        D_002C6788[3][4].UnknownC = 11;
        D_002C6788[3][5].Unknown0 = 5;
        D_002C6788[3][5].Unknown4 = 3;
        D_002C6788[3][5].Unknown8 = 8;
        D_002C6788[3][5].UnknownC = 11;
        D_002C6788[3][6].Unknown0 = 6;
        D_002C6788[3][6].Unknown4 = 3;
        D_002C6788[3][6].Unknown8 = 8;
        D_002C6788[3][6].UnknownC = 11;
        D_002C6788[3][7].Unknown0 = 7;
        D_002C6788[3][7].Unknown4 = 3;
        D_002C6788[3][7].Unknown8 = 8;
        D_002C6788[3][7].UnknownC = 11;
        D_002C6788[4][0].Unknown0 = 0;
        D_002C6788[4][0].Unknown4 = 4;
        D_002C6788[4][0].Unknown8 = 9;
        D_002C6788[4][0].UnknownC = 12;
        D_002C6788[4][1].Unknown0 = 1;
        D_002C6788[4][1].Unknown4 = 4;
        D_002C6788[4][1].Unknown8 = 9;
        D_002C6788[4][1].UnknownC = 12;
        D_002C6788[4][2].Unknown0 = 2;
        D_002C6788[4][2].Unknown4 = 4;
        D_002C6788[4][2].Unknown8 = 9;
        D_002C6788[4][2].UnknownC = 12;
        D_002C6788[4][3].Unknown0 = 3;
        D_002C6788[4][3].Unknown4 = 4;
        D_002C6788[4][3].Unknown8 = 9;
        D_002C6788[4][3].UnknownC = 12;
        D_002C6788[4][4].Unknown0 = 4;
        D_002C6788[4][4].Unknown4 = 4;
        D_002C6788[4][4].Unknown8 = 9;
        D_002C6788[4][4].UnknownC = 12;
        D_002C6788[4][5].Unknown0 = 5;
        D_002C6788[4][5].Unknown4 = 4;
        D_002C6788[4][5].Unknown8 = 9;
        D_002C6788[4][5].UnknownC = 12;
        D_002C6788[4][6].Unknown0 = 6;
        D_002C6788[4][6].Unknown4 = 4;
        D_002C6788[4][6].Unknown8 = 9;
        D_002C6788[4][6].UnknownC = 12;
        D_002C6788[4][7].Unknown0 = 7;
        D_002C6788[4][7].Unknown4 = 4;
        D_002C6788[4][7].Unknown8 = 9;
        D_002C6788[4][7].UnknownC = 12;
        D_002C6788[5][0].Unknown0 = 8;
        D_002C6788[5][0].Unknown4 = 5;
        D_002C6788[5][0].Unknown8 = 12;
        D_002C6788[5][0].UnknownC = 13;
        D_002C6788[5][1].Unknown0 = 9;
        D_002C6788[5][1].Unknown4 = 5;
        D_002C6788[5][1].Unknown8 = 12;
        D_002C6788[5][1].UnknownC = 13;
        D_002C6788[5][2].Unknown0 = 10;
        D_002C6788[5][2].Unknown4 = 5;
        D_002C6788[5][2].Unknown8 = 12;
        D_002C6788[5][2].UnknownC = 13;
        D_002C6788[5][3].Unknown0 = 11;
        D_002C6788[5][3].Unknown4 = 5;
        D_002C6788[5][3].Unknown8 = 12;
        D_002C6788[5][3].UnknownC = 13;
        D_002C6788[5][4].Unknown0 = 12;
        D_002C6788[5][4].Unknown4 = 5;
        D_002C6788[5][4].Unknown8 = 12;
        D_002C6788[5][4].UnknownC = 13;
        D_002C6788[5][5].Unknown0 = 13;
        D_002C6788[5][5].Unknown4 = 5;
        D_002C6788[5][5].Unknown8 = 12;
        D_002C6788[5][5].UnknownC = 13;
        D_002C6788[5][6].Unknown0 = 14;
        D_002C6788[5][6].Unknown4 = 5;
        D_002C6788[5][6].Unknown8 = 12;
        D_002C6788[5][6].UnknownC = 13;
        D_002C6788[5][7].Unknown0 = 15;
        D_002C6788[5][7].Unknown4 = 5;
        D_002C6788[5][7].Unknown8 = 12;
        D_002C6788[5][7].UnknownC = 13;
        D_002C6788[6][0].Unknown0 = 0;
        D_002C6788[6][0].Unknown4 = 6;
        D_002C6788[6][0].Unknown8 = 9;
        D_002C6788[6][0].UnknownC = 14;
        D_002C6788[6][1].Unknown0 = 1;
        D_002C6788[6][1].Unknown4 = 6;
        D_002C6788[6][1].Unknown8 = 9;
        D_002C6788[6][1].UnknownC = 14;
        D_002C6788[6][2].Unknown0 = 2;
        D_002C6788[6][2].Unknown4 = 6;
        D_002C6788[6][2].Unknown8 = 9;
        D_002C6788[6][2].UnknownC = 14;
        D_002C6788[6][3].Unknown0 = 3;
        D_002C6788[6][3].Unknown4 = 6;
        D_002C6788[6][3].Unknown8 = 9;
        D_002C6788[6][3].UnknownC = 14;
        D_002C6788[6][4].Unknown0 = 4;
        D_002C6788[6][4].Unknown4 = 6;
        D_002C6788[6][4].Unknown8 = 9;
        D_002C6788[6][4].UnknownC = 14;
        D_002C6788[6][5].Unknown0 = 5;
        D_002C6788[6][5].Unknown4 = 6;
        D_002C6788[6][5].Unknown8 = 9;
        D_002C6788[6][5].UnknownC = 14;
        D_002C6788[6][6].Unknown0 = 6;
        D_002C6788[6][6].Unknown4 = 6;
        D_002C6788[6][6].Unknown8 = 9;
        D_002C6788[6][6].UnknownC = 14;
        D_002C6788[6][7].Unknown0 = 7;
        D_002C6788[6][7].Unknown4 = 6;
        D_002C6788[6][7].Unknown8 = 9;
        D_002C6788[6][7].UnknownC = 14;
        D_002C6788[7][0].Unknown0 = 8;
        D_002C6788[7][0].Unknown4 = 7;
        D_002C6788[7][0].Unknown8 = 13;
        D_002C6788[7][0].UnknownC = 15;
        D_002C6788[7][1].Unknown0 = 9;
        D_002C6788[7][1].Unknown4 = 7;
        D_002C6788[7][1].Unknown8 = 13;
        D_002C6788[7][1].UnknownC = 15;
        D_002C6788[7][2].Unknown0 = 10;
        D_002C6788[7][2].Unknown4 = 7;
        D_002C6788[7][2].Unknown8 = 13;
        D_002C6788[7][2].UnknownC = 15;
        D_002C6788[7][3].Unknown0 = 11;
        D_002C6788[7][3].Unknown4 = 7;
        D_002C6788[7][3].Unknown8 = 13;
        D_002C6788[7][3].UnknownC = 15;
        D_002C6788[7][4].Unknown0 = 12;
        D_002C6788[7][4].Unknown4 = 7;
        D_002C6788[7][4].Unknown8 = 13;
        D_002C6788[7][4].UnknownC = 15;
        D_002C6788[7][5].Unknown0 = 13;
        D_002C6788[7][5].Unknown4 = 7;
        D_002C6788[7][5].Unknown8 = 13;
        D_002C6788[7][5].UnknownC = 15;
        D_002C6788[7][6].Unknown0 = 14;
        D_002C6788[7][6].Unknown4 = 7;
        D_002C6788[7][6].Unknown8 = 13;
        D_002C6788[7][6].UnknownC = 15;
        D_002C6788[7][7].Unknown0 = 15;
        D_002C6788[7][7].Unknown4 = 7;
        D_002C6788[7][7].Unknown8 = 13;
        D_002C6788[7][7].UnknownC = 15;
        D_002C6788[8][0].Unknown0 = 0;
        D_002C6788[8][0].Unknown4 = 8;
        D_002C6788[8][0].Unknown8 = 8;
        D_002C6788[8][0].UnknownC = 18;
        D_002C6788[8][1].Unknown0 = 1;
        D_002C6788[8][1].Unknown4 = 9;
        D_002C6788[8][1].Unknown8 = 8;
        D_002C6788[8][1].UnknownC = 16;
        D_002C6788[8][2].Unknown0 = 2;
        D_002C6788[8][2].Unknown4 = 10;
        D_002C6788[8][2].Unknown8 = 8;
        D_002C6788[8][2].UnknownC = 18;
        D_002C6788[8][3].Unknown0 = 3;
        D_002C6788[8][3].Unknown4 = 11;
        D_002C6788[8][3].Unknown8 = 8;
        D_002C6788[8][3].UnknownC = 16;
        D_002C6788[8][4].Unknown0 = 4;
        D_002C6788[8][4].Unknown4 = 12;
        D_002C6788[8][4].Unknown8 = 8;
        D_002C6788[8][4].UnknownC = 16;
        D_002C6788[8][5].Unknown0 = 5;
        D_002C6788[8][5].Unknown4 = 13;
        D_002C6788[8][5].Unknown8 = 8;
        D_002C6788[8][5].UnknownC = 17;
        D_002C6788[8][6].Unknown0 = 6;
        D_002C6788[8][6].Unknown4 = 14;
        D_002C6788[8][6].Unknown8 = 8;
        D_002C6788[8][6].UnknownC = 18;
        D_002C6788[8][7].Unknown0 = 7;
        D_002C6788[8][7].Unknown4 = 15;
        D_002C6788[8][7].Unknown8 = 8;
        D_002C6788[8][7].UnknownC = 19;
        D_002C6788[9][0].Unknown0 = 0;
        D_002C6788[9][0].Unknown4 = 8;
        D_002C6788[9][0].Unknown8 = 8;
        D_002C6788[9][0].UnknownC = 18;
        D_002C6788[9][1].Unknown0 = 1;
        D_002C6788[9][1].Unknown4 = 9;
        D_002C6788[9][1].Unknown8 = 8;
        D_002C6788[9][1].UnknownC = 16;
        D_002C6788[9][2].Unknown0 = 2;
        D_002C6788[9][2].Unknown4 = 10;
        D_002C6788[9][2].Unknown8 = 8;
        D_002C6788[9][2].UnknownC = 18;
        D_002C6788[9][3].Unknown0 = 3;
        D_002C6788[9][3].Unknown4 = 11;
        D_002C6788[9][3].Unknown8 = 8;
        D_002C6788[9][3].UnknownC = 16;
        D_002C6788[9][4].Unknown0 = 4;
        D_002C6788[9][4].Unknown4 = 12;
        D_002C6788[9][4].Unknown8 = 8;
        D_002C6788[9][4].UnknownC = 16;
        D_002C6788[9][5].Unknown0 = 5;
        D_002C6788[9][5].Unknown4 = 13;
        D_002C6788[9][5].Unknown8 = 8;
        D_002C6788[9][5].UnknownC = 17;
        D_002C6788[9][6].Unknown0 = 6;
        D_002C6788[9][6].Unknown4 = 14;
        D_002C6788[9][6].Unknown8 = 8;
        D_002C6788[9][6].UnknownC = 18;
        D_002C6788[9][7].Unknown0 = 7;
        D_002C6788[9][7].Unknown4 = 15;
        D_002C6788[9][7].Unknown8 = 8;
        D_002C6788[9][7].UnknownC = 19;
        D_002C6788[10][0].Unknown0 = 0;
        D_002C6788[10][0].Unknown4 = 8;
        D_002C6788[10][0].Unknown8 = 8;
        D_002C6788[10][0].UnknownC = 18;
        D_002C6788[10][1].Unknown0 = 1;
        D_002C6788[10][1].Unknown4 = 9;
        D_002C6788[10][1].Unknown8 = 8;
        D_002C6788[10][1].UnknownC = 16;
        D_002C6788[10][2].Unknown0 = 2;
        D_002C6788[10][2].Unknown4 = 10;
        D_002C6788[10][2].Unknown8 = 8;
        D_002C6788[10][2].UnknownC = 18;
        D_002C6788[10][3].Unknown0 = 3;
        D_002C6788[10][3].Unknown4 = 11;
        D_002C6788[10][3].Unknown8 = 8;
        D_002C6788[10][3].UnknownC = 16;
        D_002C6788[10][4].Unknown0 = 4;
        D_002C6788[10][4].Unknown4 = 12;
        D_002C6788[10][4].Unknown8 = 8;
        D_002C6788[10][4].UnknownC = 16;
        D_002C6788[10][5].Unknown0 = 5;
        D_002C6788[10][5].Unknown4 = 13;
        D_002C6788[10][5].Unknown8 = 8;
        D_002C6788[10][5].UnknownC = 17;
        D_002C6788[10][6].Unknown0 = 6;
        D_002C6788[10][6].Unknown4 = 14;
        D_002C6788[10][6].Unknown8 = 8;
        D_002C6788[10][6].UnknownC = 18;
        D_002C6788[10][7].Unknown0 = 7;
        D_002C6788[10][7].Unknown4 = 15;
        D_002C6788[10][7].Unknown8 = 8;
        D_002C6788[10][7].UnknownC = 19;
        D_002C6788[11][0].Unknown0 = 0;
        D_002C6788[11][0].Unknown4 = 8;
        D_002C6788[11][0].Unknown8 = 9;
        D_002C6788[11][0].UnknownC = 18;
        D_002C6788[11][1].Unknown0 = 1;
        D_002C6788[11][1].Unknown4 = 9;
        D_002C6788[11][1].Unknown8 = 9;
        D_002C6788[11][1].UnknownC = 16;
        D_002C6788[11][2].Unknown0 = 2;
        D_002C6788[11][2].Unknown4 = 10;
        D_002C6788[11][2].Unknown8 = 9;
        D_002C6788[11][2].UnknownC = 18;
        D_002C6788[11][3].Unknown0 = 3;
        D_002C6788[11][3].Unknown4 = 11;
        D_002C6788[11][3].Unknown8 = 9;
        D_002C6788[11][3].UnknownC = 16;
        D_002C6788[11][4].Unknown0 = 4;
        D_002C6788[11][4].Unknown4 = 12;
        D_002C6788[11][4].Unknown8 = 9;
        D_002C6788[11][4].UnknownC = 16;
        D_002C6788[11][5].Unknown0 = 5;
        D_002C6788[11][5].Unknown4 = 13;
        D_002C6788[11][5].Unknown8 = 9;
        D_002C6788[11][5].UnknownC = 17;
        D_002C6788[11][6].Unknown0 = 6;
        D_002C6788[11][6].Unknown4 = 14;
        D_002C6788[11][6].Unknown8 = 9;
        D_002C6788[11][6].UnknownC = 18;
        D_002C6788[11][7].Unknown0 = 7;
        D_002C6788[11][7].Unknown4 = 15;
        D_002C6788[11][7].Unknown8 = 9;
        D_002C6788[11][7].UnknownC = 19;
        D_002C6788[12][0].Unknown0 = 0;
        D_002C6788[12][0].Unknown4 = 8;
        D_002C6788[12][0].Unknown8 = 9;
        D_002C6788[12][0].UnknownC = 18;
        D_002C6788[12][1].Unknown0 = 1;
        D_002C6788[12][1].Unknown4 = 9;
        D_002C6788[12][1].Unknown8 = 9;
        D_002C6788[12][1].UnknownC = 16;
        D_002C6788[12][2].Unknown0 = 2;
        D_002C6788[12][2].Unknown4 = 10;
        D_002C6788[12][2].Unknown8 = 9;
        D_002C6788[12][2].UnknownC = 18;
        D_002C6788[12][3].Unknown0 = 3;
        D_002C6788[12][3].Unknown4 = 11;
        D_002C6788[12][3].Unknown8 = 9;
        D_002C6788[12][3].UnknownC = 16;
        D_002C6788[12][4].Unknown0 = 4;
        D_002C6788[12][4].Unknown4 = 12;
        D_002C6788[12][4].Unknown8 = 9;
        D_002C6788[12][4].UnknownC = 16;
        D_002C6788[12][5].Unknown0 = 5;
        D_002C6788[12][5].Unknown4 = 13;
        D_002C6788[12][5].Unknown8 = 9;
        D_002C6788[12][5].UnknownC = 17;
        D_002C6788[12][6].Unknown0 = 6;
        D_002C6788[12][6].Unknown4 = 14;
        D_002C6788[12][6].Unknown8 = 9;
        D_002C6788[12][6].UnknownC = 18;
        D_002C6788[12][7].Unknown0 = 7;
        D_002C6788[12][7].Unknown4 = 15;
        D_002C6788[12][7].Unknown8 = 9;
        D_002C6788[12][7].UnknownC = 19;
        D_002C6788[13][0].Unknown0 = 0;
        D_002C6788[13][0].Unknown4 = 8;
        D_002C6788[13][0].Unknown8 = 9;
        D_002C6788[13][0].UnknownC = 18;
        D_002C6788[13][1].Unknown0 = 1;
        D_002C6788[13][1].Unknown4 = 9;
        D_002C6788[13][1].Unknown8 = 9;
        D_002C6788[13][1].UnknownC = 16;
        D_002C6788[13][2].Unknown0 = 2;
        D_002C6788[13][2].Unknown4 = 10;
        D_002C6788[13][2].Unknown8 = 9;
        D_002C6788[13][2].UnknownC = 18;
        D_002C6788[13][3].Unknown0 = 3;
        D_002C6788[13][3].Unknown4 = 11;
        D_002C6788[13][3].Unknown8 = 9;
        D_002C6788[13][3].UnknownC = 16;
        D_002C6788[13][4].Unknown0 = 4;
        D_002C6788[13][4].Unknown4 = 12;
        D_002C6788[13][4].Unknown8 = 9;
        D_002C6788[13][4].UnknownC = 16;
        D_002C6788[13][5].Unknown0 = 5;
        D_002C6788[13][5].Unknown4 = 13;
        D_002C6788[13][5].Unknown8 = 9;
        D_002C6788[13][5].UnknownC = 17;
        D_002C6788[13][6].Unknown0 = 6;
        D_002C6788[13][6].Unknown4 = 14;
        D_002C6788[13][6].Unknown8 = 9;
        D_002C6788[13][6].UnknownC = 18;
        D_002C6788[13][7].Unknown0 = 7;
        D_002C6788[13][7].Unknown4 = 15;
        D_002C6788[13][7].Unknown8 = 9;
        D_002C6788[13][7].UnknownC = 19;
        D_002C6788[14][0].Unknown0 = 0;
        D_002C6788[14][0].Unknown4 = 8;
        D_002C6788[14][0].Unknown8 = 9;
        D_002C6788[14][0].UnknownC = 18;
        D_002C6788[14][1].Unknown0 = 1;
        D_002C6788[14][1].Unknown4 = 9;
        D_002C6788[14][1].Unknown8 = 9;
        D_002C6788[14][1].UnknownC = 16;
        D_002C6788[14][2].Unknown0 = 2;
        D_002C6788[14][2].Unknown4 = 10;
        D_002C6788[14][2].Unknown8 = 9;
        D_002C6788[14][2].UnknownC = 18;
        D_002C6788[14][3].Unknown0 = 3;
        D_002C6788[14][3].Unknown4 = 11;
        D_002C6788[14][3].Unknown8 = 9;
        D_002C6788[14][3].UnknownC = 16;
        D_002C6788[14][4].Unknown0 = 4;
        D_002C6788[14][4].Unknown4 = 12;
        D_002C6788[14][4].Unknown8 = 9;
        D_002C6788[14][4].UnknownC = 16;
        D_002C6788[14][5].Unknown0 = 5;
        D_002C6788[14][5].Unknown4 = 13;
        D_002C6788[14][5].Unknown8 = 9;
        D_002C6788[14][5].UnknownC = 17;
        D_002C6788[14][6].Unknown0 = 6;
        D_002C6788[14][6].Unknown4 = 14;
        D_002C6788[14][6].Unknown8 = 9;
        D_002C6788[14][6].UnknownC = 18;
        D_002C6788[14][7].Unknown0 = 7;
        D_002C6788[14][7].Unknown4 = 15;
        D_002C6788[14][7].Unknown8 = 9;
        D_002C6788[14][7].UnknownC = 19;
        D_002C6788[15][0].Unknown0 = 0;
        D_002C6788[15][0].Unknown4 = 8;
        D_002C6788[15][0].Unknown8 = 10;
        D_002C6788[15][0].UnknownC = 26;
        D_002C6788[15][1].Unknown0 = 1;
        D_002C6788[15][1].Unknown4 = 9;
        D_002C6788[15][1].Unknown8 = 10;
        D_002C6788[15][1].UnknownC = 24;
        D_002C6788[15][2].Unknown0 = 2;
        D_002C6788[15][2].Unknown4 = 10;
        D_002C6788[15][2].Unknown8 = 10;
        D_002C6788[15][2].UnknownC = 26;
        D_002C6788[15][3].Unknown0 = 3;
        D_002C6788[15][3].Unknown4 = 11;
        D_002C6788[15][3].Unknown8 = 10;
        D_002C6788[15][3].UnknownC = 24;
        D_002C6788[15][4].Unknown0 = 4;
        D_002C6788[15][4].Unknown4 = 12;
        D_002C6788[15][4].Unknown8 = 10;
        D_002C6788[15][4].UnknownC = 24;
        D_002C6788[15][5].Unknown0 = 5;
        D_002C6788[15][5].Unknown4 = 13;
        D_002C6788[15][5].Unknown8 = 10;
        D_002C6788[15][5].UnknownC = 25;
        D_002C6788[15][6].Unknown0 = 6;
        D_002C6788[15][6].Unknown4 = 14;
        D_002C6788[15][6].Unknown8 = 10;
        D_002C6788[15][6].UnknownC = 26;
        D_002C6788[15][7].Unknown0 = 7;
        D_002C6788[15][7].Unknown4 = 15;
        D_002C6788[15][7].Unknown8 = 10;
        D_002C6788[15][7].UnknownC = 27;
        D_002C6788[16][0].Unknown0 = 0;
        D_002C6788[16][0].Unknown4 = 8;
        D_002C6788[16][0].Unknown8 = 10;
        D_002C6788[16][0].UnknownC = 26;
        D_002C6788[16][1].Unknown0 = 1;
        D_002C6788[16][1].Unknown4 = 9;
        D_002C6788[16][1].Unknown8 = 10;
        D_002C6788[16][1].UnknownC = 24;
        D_002C6788[16][2].Unknown0 = 2;
        D_002C6788[16][2].Unknown4 = 10;
        D_002C6788[16][2].Unknown8 = 10;
        D_002C6788[16][2].UnknownC = 26;
        D_002C6788[16][3].Unknown0 = 3;
        D_002C6788[16][3].Unknown4 = 11;
        D_002C6788[16][3].Unknown8 = 10;
        D_002C6788[16][3].UnknownC = 24;
        D_002C6788[16][4].Unknown0 = 4;
        D_002C6788[16][4].Unknown4 = 12;
        D_002C6788[16][4].Unknown8 = 10;
        D_002C6788[16][4].UnknownC = 24;
        D_002C6788[16][5].Unknown0 = 5;
        D_002C6788[16][5].Unknown4 = 13;
        D_002C6788[16][5].Unknown8 = 10;
        D_002C6788[16][5].UnknownC = 25;
        D_002C6788[16][6].Unknown0 = 6;
        D_002C6788[16][6].Unknown4 = 14;
        D_002C6788[16][6].Unknown8 = 10;
        D_002C6788[16][6].UnknownC = 26;
        D_002C6788[16][7].Unknown0 = 7;
        D_002C6788[16][7].Unknown4 = 15;
        D_002C6788[16][7].Unknown8 = 10;
        D_002C6788[16][7].UnknownC = 27;
        D_002C6788[17][0].Unknown0 = 0;
        D_002C6788[17][0].Unknown4 = 8;
        D_002C6788[17][0].Unknown8 = 10;
        D_002C6788[17][0].UnknownC = 26;
        D_002C6788[17][1].Unknown0 = 1;
        D_002C6788[17][1].Unknown4 = 9;
        D_002C6788[17][1].Unknown8 = 10;
        D_002C6788[17][1].UnknownC = 24;
        D_002C6788[17][2].Unknown0 = 2;
        D_002C6788[17][2].Unknown4 = 10;
        D_002C6788[17][2].Unknown8 = 10;
        D_002C6788[17][2].UnknownC = 26;
        D_002C6788[17][3].Unknown0 = 3;
        D_002C6788[17][3].Unknown4 = 11;
        D_002C6788[17][3].Unknown8 = 10;
        D_002C6788[17][3].UnknownC = 24;
        D_002C6788[17][4].Unknown0 = 4;
        D_002C6788[17][4].Unknown4 = 12;
        D_002C6788[17][4].Unknown8 = 10;
        D_002C6788[17][4].UnknownC = 24;
        D_002C6788[17][5].Unknown0 = 5;
        D_002C6788[17][5].Unknown4 = 13;
        D_002C6788[17][5].Unknown8 = 10;
        D_002C6788[17][5].UnknownC = 25;
        D_002C6788[17][6].Unknown0 = 6;
        D_002C6788[17][6].Unknown4 = 14;
        D_002C6788[17][6].Unknown8 = 10;
        D_002C6788[17][6].UnknownC = 26;
        D_002C6788[17][7].Unknown0 = 7;
        D_002C6788[17][7].Unknown4 = 15;
        D_002C6788[17][7].Unknown8 = 10;
        D_002C6788[17][7].UnknownC = 27;
        D_002C6788[18][0].Unknown0 = 8;
        D_002C6788[18][0].Unknown4 = 16;
        D_002C6788[18][0].Unknown8 = 11;
        D_002C6788[18][0].UnknownC = 22;
        D_002C6788[18][1].Unknown0 = 9;
        D_002C6788[18][1].Unknown4 = 17;
        D_002C6788[18][1].Unknown8 = 11;
        D_002C6788[18][1].UnknownC = 20;
        D_002C6788[18][2].Unknown0 = 10;
        D_002C6788[18][2].Unknown4 = 18;
        D_002C6788[18][2].Unknown8 = 11;
        D_002C6788[18][2].UnknownC = 22;
        D_002C6788[18][3].Unknown0 = 11;
        D_002C6788[18][3].Unknown4 = 19;
        D_002C6788[18][3].Unknown8 = 11;
        D_002C6788[18][3].UnknownC = 20;
        D_002C6788[18][4].Unknown0 = 12;
        D_002C6788[18][4].Unknown4 = 20;
        D_002C6788[18][4].Unknown8 = 11;
        D_002C6788[18][4].UnknownC = 20;
        D_002C6788[18][5].Unknown0 = 13;
        D_002C6788[18][5].Unknown4 = 21;
        D_002C6788[18][5].Unknown8 = 11;
        D_002C6788[18][5].UnknownC = 21;
        D_002C6788[18][6].Unknown0 = 14;
        D_002C6788[18][6].Unknown4 = 22;
        D_002C6788[18][6].Unknown8 = 11;
        D_002C6788[18][6].UnknownC = 22;
        D_002C6788[18][7].Unknown0 = 15;
        D_002C6788[18][7].Unknown4 = 23;
        D_002C6788[18][7].Unknown8 = 11;
        D_002C6788[18][7].UnknownC = 23;
        D_002C6788[19][0].Unknown0 = 8;
        D_002C6788[19][0].Unknown4 = 16;
        D_002C6788[19][0].Unknown8 = 11;
        D_002C6788[19][0].UnknownC = 22;
        D_002C6788[19][1].Unknown0 = 9;
        D_002C6788[19][1].Unknown4 = 17;
        D_002C6788[19][1].Unknown8 = 11;
        D_002C6788[19][1].UnknownC = 20;
        D_002C6788[19][2].Unknown0 = 10;
        D_002C6788[19][2].Unknown4 = 18;
        D_002C6788[19][2].Unknown8 = 11;
        D_002C6788[19][2].UnknownC = 22;
        D_002C6788[19][3].Unknown0 = 11;
        D_002C6788[19][3].Unknown4 = 19;
        D_002C6788[19][3].Unknown8 = 11;
        D_002C6788[19][3].UnknownC = 20;
        D_002C6788[19][4].Unknown0 = 12;
        D_002C6788[19][4].Unknown4 = 20;
        D_002C6788[19][4].Unknown8 = 11;
        D_002C6788[19][4].UnknownC = 20;
        D_002C6788[19][5].Unknown0 = 13;
        D_002C6788[19][5].Unknown4 = 21;
        D_002C6788[19][5].Unknown8 = 11;
        D_002C6788[19][5].UnknownC = 21;
        D_002C6788[19][6].Unknown0 = 14;
        D_002C6788[19][6].Unknown4 = 22;
        D_002C6788[19][6].Unknown8 = 11;
        D_002C6788[19][6].UnknownC = 22;
        D_002C6788[19][7].Unknown0 = 15;
        D_002C6788[19][7].Unknown4 = 23;
        D_002C6788[19][7].Unknown8 = 11;
        D_002C6788[19][7].UnknownC = 23;
        D_002C6788[20][0].Unknown0 = 8;
        D_002C6788[20][0].Unknown4 = 16;
        D_002C6788[20][0].Unknown8 = 12;
        D_002C6788[20][0].UnknownC = 22;
        D_002C6788[20][1].Unknown0 = 9;
        D_002C6788[20][1].Unknown4 = 17;
        D_002C6788[20][1].Unknown8 = 12;
        D_002C6788[20][1].UnknownC = 20;
        D_002C6788[20][2].Unknown0 = 10;
        D_002C6788[20][2].Unknown4 = 18;
        D_002C6788[20][2].Unknown8 = 12;
        D_002C6788[20][2].UnknownC = 22;
        D_002C6788[20][3].Unknown0 = 11;
        D_002C6788[20][3].Unknown4 = 19;
        D_002C6788[20][3].Unknown8 = 12;
        D_002C6788[20][3].UnknownC = 20;
        D_002C6788[20][4].Unknown0 = 12;
        D_002C6788[20][4].Unknown4 = 20;
        D_002C6788[20][4].Unknown8 = 12;
        D_002C6788[20][4].UnknownC = 20;
        D_002C6788[20][5].Unknown0 = 13;
        D_002C6788[20][5].Unknown4 = 21;
        D_002C6788[20][5].Unknown8 = 12;
        D_002C6788[20][5].UnknownC = 21;
        D_002C6788[20][6].Unknown0 = 14;
        D_002C6788[20][6].Unknown4 = 22;
        D_002C6788[20][6].Unknown8 = 12;
        D_002C6788[20][6].UnknownC = 22;
        D_002C6788[20][7].Unknown0 = 15;
        D_002C6788[20][7].Unknown4 = 23;
        D_002C6788[20][7].Unknown8 = 12;
        D_002C6788[20][7].UnknownC = 23;
        D_002C6788[21][0].Unknown0 = 8;
        D_002C6788[21][0].Unknown4 = 16;
        D_002C6788[21][0].Unknown8 = 12;
        D_002C6788[21][0].UnknownC = 22;
        D_002C6788[21][1].Unknown0 = 9;
        D_002C6788[21][1].Unknown4 = 17;
        D_002C6788[21][1].Unknown8 = 12;
        D_002C6788[21][1].UnknownC = 20;
        D_002C6788[21][2].Unknown0 = 10;
        D_002C6788[21][2].Unknown4 = 18;
        D_002C6788[21][2].Unknown8 = 12;
        D_002C6788[21][2].UnknownC = 22;
        D_002C6788[21][3].Unknown0 = 11;
        D_002C6788[21][3].Unknown4 = 19;
        D_002C6788[21][3].Unknown8 = 12;
        D_002C6788[21][3].UnknownC = 20;
        D_002C6788[21][4].Unknown0 = 12;
        D_002C6788[21][4].Unknown4 = 20;
        D_002C6788[21][4].Unknown8 = 12;
        D_002C6788[21][4].UnknownC = 20;
        D_002C6788[21][5].Unknown0 = 13;
        D_002C6788[21][5].Unknown4 = 21;
        D_002C6788[21][5].Unknown8 = 12;
        D_002C6788[21][5].UnknownC = 21;
        D_002C6788[21][6].Unknown0 = 14;
        D_002C6788[21][6].Unknown4 = 22;
        D_002C6788[21][6].Unknown8 = 12;
        D_002C6788[21][6].UnknownC = 22;
        D_002C6788[21][7].Unknown0 = 15;
        D_002C6788[21][7].Unknown4 = 23;
        D_002C6788[21][7].Unknown8 = 12;
        D_002C6788[21][7].UnknownC = 23;
        D_002C6788[22][0].Unknown0 = 8;
        D_002C6788[22][0].Unknown4 = 16;
        D_002C6788[22][0].Unknown8 = 12;
        D_002C6788[22][0].UnknownC = 22;
        D_002C6788[22][1].Unknown0 = 9;
        D_002C6788[22][1].Unknown4 = 17;
        D_002C6788[22][1].Unknown8 = 12;
        D_002C6788[22][1].UnknownC = 20;
        D_002C6788[22][2].Unknown0 = 10;
        D_002C6788[22][2].Unknown4 = 18;
        D_002C6788[22][2].Unknown8 = 12;
        D_002C6788[22][2].UnknownC = 22;
        D_002C6788[22][3].Unknown0 = 11;
        D_002C6788[22][3].Unknown4 = 19;
        D_002C6788[22][3].Unknown8 = 12;
        D_002C6788[22][3].UnknownC = 20;
        D_002C6788[22][4].Unknown0 = 12;
        D_002C6788[22][4].Unknown4 = 20;
        D_002C6788[22][4].Unknown8 = 12;
        D_002C6788[22][4].UnknownC = 20;
        D_002C6788[22][5].Unknown0 = 13;
        D_002C6788[22][5].Unknown4 = 21;
        D_002C6788[22][5].Unknown8 = 12;
        D_002C6788[22][5].UnknownC = 21;
        D_002C6788[22][6].Unknown0 = 14;
        D_002C6788[22][6].Unknown4 = 22;
        D_002C6788[22][6].Unknown8 = 12;
        D_002C6788[22][6].UnknownC = 22;
        D_002C6788[22][7].Unknown0 = 15;
        D_002C6788[22][7].Unknown4 = 23;
        D_002C6788[22][7].Unknown8 = 12;
        D_002C6788[22][7].UnknownC = 23;
        D_002C6788[23][0].Unknown0 = 8;
        D_002C6788[23][0].Unknown4 = 16;
        D_002C6788[23][0].Unknown8 = 13;
        D_002C6788[23][0].UnknownC = 22;
        D_002C6788[23][1].Unknown0 = 9;
        D_002C6788[23][1].Unknown4 = 17;
        D_002C6788[23][1].Unknown8 = 13;
        D_002C6788[23][1].UnknownC = 20;
        D_002C6788[23][2].Unknown0 = 10;
        D_002C6788[23][2].Unknown4 = 18;
        D_002C6788[23][2].Unknown8 = 13;
        D_002C6788[23][2].UnknownC = 22;
        D_002C6788[23][3].Unknown0 = 11;
        D_002C6788[23][3].Unknown4 = 19;
        D_002C6788[23][3].Unknown8 = 13;
        D_002C6788[23][3].UnknownC = 20;
        D_002C6788[23][4].Unknown0 = 12;
        D_002C6788[23][4].Unknown4 = 20;
        D_002C6788[23][4].Unknown8 = 13;
        D_002C6788[23][4].UnknownC = 20;
        D_002C6788[23][5].Unknown0 = 13;
        D_002C6788[23][5].Unknown4 = 21;
        D_002C6788[23][5].Unknown8 = 13;
        D_002C6788[23][5].UnknownC = 21;
        D_002C6788[23][6].Unknown0 = 14;
        D_002C6788[23][6].Unknown4 = 22;
        D_002C6788[23][6].Unknown8 = 13;
        D_002C6788[23][6].UnknownC = 22;
        D_002C6788[23][7].Unknown0 = 15;
        D_002C6788[23][7].Unknown4 = 23;
        D_002C6788[23][7].Unknown8 = 13;
        D_002C6788[23][7].UnknownC = 23;
        D_002C7388[0][0].Unknown0 = 16;
        D_002C7388[0][0].Unknown4 = 0;
        D_002C7388[0][0].Unknown8 = 0;
        D_002C7388[0][0].UnknownC = 0;
        D_002C7388[0][1].Unknown0 = 17;
        D_002C7388[0][1].Unknown4 = 0;
        D_002C7388[0][1].Unknown8 = 0;
        D_002C7388[0][1].UnknownC = 0;
        D_002C7388[0][2].Unknown0 = 18;
        D_002C7388[0][2].Unknown4 = 0;
        D_002C7388[0][2].Unknown8 = 0;
        D_002C7388[0][2].UnknownC = 0;
        D_002C7388[0][3].Unknown0 = 19;
        D_002C7388[0][3].Unknown4 = 0;
        D_002C7388[0][3].Unknown8 = 0;
        D_002C7388[0][3].UnknownC = 0;
        D_002C7388[1][0].Unknown0 = 20;
        D_002C7388[1][0].Unknown4 = 1;
        D_002C7388[1][0].Unknown8 = 1;
        D_002C7388[1][0].UnknownC = 1;
        D_002C7388[1][1].Unknown0 = 21;
        D_002C7388[1][1].Unknown4 = 1;
        D_002C7388[1][1].Unknown8 = 1;
        D_002C7388[1][1].UnknownC = 1;
        D_002C7388[1][2].Unknown0 = 22;
        D_002C7388[1][2].Unknown4 = 1;
        D_002C7388[1][2].Unknown8 = 1;
        D_002C7388[1][2].UnknownC = 1;
        D_002C7388[1][3].Unknown0 = 23;
        D_002C7388[1][3].Unknown4 = 1;
        D_002C7388[1][3].Unknown8 = 1;
        D_002C7388[1][3].UnknownC = 1;
        D_002C7388[2][0].Unknown0 = 24;
        D_002C7388[2][0].Unknown4 = 2;
        D_002C7388[2][0].Unknown8 = 2;
        D_002C7388[2][0].UnknownC = 2;
        D_002C7388[2][1].Unknown0 = 25;
        D_002C7388[2][1].Unknown4 = 2;
        D_002C7388[2][1].Unknown8 = 2;
        D_002C7388[2][1].UnknownC = 2;
        D_002C7388[2][2].Unknown0 = 26;
        D_002C7388[2][2].Unknown4 = 2;
        D_002C7388[2][2].Unknown8 = 2;
        D_002C7388[2][2].UnknownC = 2;
        D_002C7388[2][3].Unknown0 = 27;
        D_002C7388[2][3].Unknown4 = 2;
        D_002C7388[2][3].Unknown8 = 2;
        D_002C7388[2][3].UnknownC = 2;
        D_002C7388[3][0].Unknown0 = 28;
        D_002C7388[3][0].Unknown4 = 3;
        D_002C7388[3][0].Unknown8 = 3;
        D_002C7388[3][0].UnknownC = 3;
        D_002C7388[3][1].Unknown0 = 29;
        D_002C7388[3][1].Unknown4 = 3;
        D_002C7388[3][1].Unknown8 = 3;
        D_002C7388[3][1].UnknownC = 3;
        D_002C7388[3][2].Unknown0 = 30;
        D_002C7388[3][2].Unknown4 = 3;
        D_002C7388[3][2].Unknown8 = 3;
        D_002C7388[3][2].UnknownC = 3;
        D_002C7388[3][3].Unknown0 = 31;
        D_002C7388[3][3].Unknown4 = 3;
        D_002C7388[3][3].Unknown8 = 3;
        D_002C7388[3][3].UnknownC = 3;
        D_002C7388[4][0].Unknown0 = 32;
        D_002C7388[4][0].Unknown4 = 4;
        D_002C7388[4][0].Unknown8 = 4;
        D_002C7388[4][0].UnknownC = 4;
        D_002C7388[4][1].Unknown0 = 33;
        D_002C7388[4][1].Unknown4 = 4;
        D_002C7388[4][1].Unknown8 = 4;
        D_002C7388[4][1].UnknownC = 4;
        D_002C7388[4][2].Unknown0 = 34;
        D_002C7388[4][2].Unknown4 = 4;
        D_002C7388[4][2].Unknown8 = 4;
        D_002C7388[4][2].UnknownC = 4;
        D_002C7388[4][3].Unknown0 = 35;
        D_002C7388[4][3].Unknown4 = 4;
        D_002C7388[4][3].Unknown8 = 4;
        D_002C7388[4][3].UnknownC = 4;
        D_002C7388[5][0].Unknown0 = 36;
        D_002C7388[5][0].Unknown4 = 5;
        D_002C7388[5][0].Unknown8 = 5;
        D_002C7388[5][0].UnknownC = 5;
        D_002C7388[5][1].Unknown0 = 37;
        D_002C7388[5][1].Unknown4 = 5;
        D_002C7388[5][1].Unknown8 = 5;
        D_002C7388[5][1].UnknownC = 5;
        D_002C7388[5][2].Unknown0 = 38;
        D_002C7388[5][2].Unknown4 = 5;
        D_002C7388[5][2].Unknown8 = 5;
        D_002C7388[5][2].UnknownC = 5;
        D_002C7388[5][3].Unknown0 = 39;
        D_002C7388[5][3].Unknown4 = 5;
        D_002C7388[5][3].Unknown8 = 5;
        D_002C7388[5][3].UnknownC = 5;
        D_002C7388[6][0].Unknown0 = 40;
        D_002C7388[6][0].Unknown4 = 6;
        D_002C7388[6][0].Unknown8 = 6;
        D_002C7388[6][0].UnknownC = 6;
        D_002C7388[6][1].Unknown0 = 41;
        D_002C7388[6][1].Unknown4 = 6;
        D_002C7388[6][1].Unknown8 = 6;
        D_002C7388[6][1].UnknownC = 6;
        D_002C7388[6][2].Unknown0 = 42;
        D_002C7388[6][2].Unknown4 = 6;
        D_002C7388[6][2].Unknown8 = 6;
        D_002C7388[6][2].UnknownC = 6;
        D_002C7388[6][3].Unknown0 = 43;
        D_002C7388[6][3].Unknown4 = 6;
        D_002C7388[6][3].Unknown8 = 6;
        D_002C7388[6][3].UnknownC = 6;
        D_002C7388[7][0].Unknown0 = 44;
        D_002C7388[7][0].Unknown4 = 7;
        D_002C7388[7][0].Unknown8 = 7;
        D_002C7388[7][0].UnknownC = 7;
        D_002C7388[7][1].Unknown0 = 45;
        D_002C7388[7][1].Unknown4 = 7;
        D_002C7388[7][1].Unknown8 = 7;
        D_002C7388[7][1].UnknownC = 7;
        D_002C7388[7][2].Unknown0 = 46;
        D_002C7388[7][2].Unknown4 = 7;
        D_002C7388[7][2].Unknown8 = 7;
        D_002C7388[7][2].UnknownC = 7;
        D_002C7388[7][3].Unknown0 = 47;
        D_002C7388[7][3].Unknown4 = 7;
        D_002C7388[7][3].Unknown8 = 7;
        D_002C7388[7][3].UnknownC = 7;
        D_002C7388[8][0].Unknown0 = 48;
        D_002C7388[8][0].Unknown4 = 24;
        D_002C7388[8][0].Unknown8 = 8;
        D_002C7388[8][0].UnknownC = 18;
        D_002C7388[9][0].Unknown0 = 49;
        D_002C7388[9][0].Unknown4 = 25;
        D_002C7388[9][0].Unknown8 = 8;
        D_002C7388[9][0].UnknownC = 17;
        D_002C7388[10][0].Unknown0 = 50;
        D_002C7388[10][0].Unknown4 = 26;
        D_002C7388[10][0].Unknown8 = 8;
        D_002C7388[10][0].UnknownC = 17;
        D_002C7388[11][0].Unknown0 = 51;
        D_002C7388[11][0].Unknown4 = 27;
        D_002C7388[11][0].Unknown8 = 9;
        D_002C7388[11][0].UnknownC = 30;
        D_002C7388[12][0].Unknown0 = 52;
        D_002C7388[12][0].Unknown4 = 28;
        D_002C7388[12][0].Unknown8 = 9;
        D_002C7388[12][0].UnknownC = 30;
        D_002C7388[13][0].Unknown0 = 53;
        D_002C7388[13][0].Unknown4 = 29;
        D_002C7388[13][0].Unknown8 = 9;
        D_002C7388[13][0].UnknownC = 18;
        D_002C7388[14][0].Unknown0 = 54;
        D_002C7388[14][0].Unknown4 = 30;
        D_002C7388[14][0].Unknown8 = 9;
        D_002C7388[14][0].UnknownC = 30;
        D_002C7388[15][0].Unknown0 = 55;
        D_002C7388[15][0].Unknown4 = 31;
        D_002C7388[15][0].Unknown8 = 10;
        D_002C7388[15][0].UnknownC = 33;
        D_002C7388[16][0].Unknown0 = 56;
        D_002C7388[16][0].Unknown4 = 32;
        D_002C7388[16][0].Unknown8 = 10;
        D_002C7388[16][0].UnknownC = 26;
        D_002C7388[17][0].Unknown0 = 57;
        D_002C7388[17][0].Unknown4 = 33;
        D_002C7388[17][0].Unknown8 = 10;
        D_002C7388[17][0].UnknownC = 33;
        D_002C7388[18][0].Unknown0 = 58;
        D_002C7388[18][0].Unknown4 = 34;
        D_002C7388[18][0].Unknown8 = 11;
        D_002C7388[18][0].UnknownC = 29;
        D_002C7388[19][0].Unknown0 = 59;
        D_002C7388[19][0].Unknown4 = 35;
        D_002C7388[19][0].Unknown8 = 11;
        D_002C7388[19][0].UnknownC = 22;
        D_002C7388[20][0].Unknown0 = 60;
        D_002C7388[20][0].Unknown4 = 36;
        D_002C7388[20][0].Unknown8 = 12;
        D_002C7388[20][0].UnknownC = 29;
        D_002C7388[21][0].Unknown0 = 61;
        D_002C7388[21][0].Unknown4 = 37;
        D_002C7388[21][0].Unknown8 = 12;
        D_002C7388[21][0].UnknownC = 21;
        D_002C7388[22][0].Unknown0 = 62;
        D_002C7388[22][0].Unknown4 = 38;
        D_002C7388[22][0].Unknown8 = 12;
        D_002C7388[22][0].UnknownC = 28;
        D_002C7388[23][0].Unknown0 = 63;
        D_002C7388[23][0].Unknown4 = 39;
        D_002C7388[23][0].Unknown8 = 13;
        D_002C7388[23][0].UnknownC = 29;
        D_002C7988[0][0] = 0;
        D_002C7988[0][1] = 1;
        D_002C7988[0][2] = 2;
        D_002C7988[0][3] = 3;
        D_002C7988[0][4] = 4;
        D_002C7988[0][5] = 5;
        D_002C7988[0][6] = 6;
        D_002C7988[0][7] = 7;
        D_002C7988[0][8] = 8;
        D_002C7988[0][9] = 9;
        D_002C7988[0][10] = 10;
        D_002C7988[1][0] = 11;
        D_002C7988[1][1] = 12;
        D_002C7988[1][2] = 13;
        D_002C7988[1][3] = 14;
        D_002C7988[1][4] = 15;
        D_002C7988[1][5] = 16;
        D_002C7988[1][6] = 17;
        D_002C7988[1][7] = 18;
        D_002C7988[1][8] = 19;
        D_002C7988[1][9] = 20;
        D_002C7988[1][10] = 21;
        D_002C7988[2][0] = 22;
        D_002C7988[2][1] = 23;
        D_002C7988[2][2] = 24;
        D_002C7988[2][3] = 25;
        D_002C7988[2][4] = 26;
        D_002C7988[2][5] = 27;
        D_002C7988[2][6] = 28;
        D_002C7988[2][7] = 29;
        D_002C7988[2][8] = 30;
        D_002C7988[2][9] = 31;
        D_002C7988[2][10] = 32;
        D_002C7988[3][0] = 33;
        D_002C7988[3][1] = 34;
        D_002C7988[3][2] = 35;
        D_002C7988[3][3] = 36;
        D_002C7988[3][4] = 37;
        D_002C7988[3][5] = 38;
        D_002C7988[3][6] = 39;
        D_002C7988[3][7] = 40;
        D_002C7988[3][8] = 41;
        D_002C7988[3][9] = 42;
        D_002C7988[3][10] = 43;
        D_002C7988[4][0] = 44;
        D_002C7988[4][1] = 45;
        D_002C7988[4][2] = 46;
        D_002C7988[4][3] = 47;
        D_002C7988[4][4] = 48;
        D_002C7988[4][5] = 49;
        D_002C7988[4][6] = 50;
        D_002C7988[4][7] = 51;
        D_002C7988[4][8] = 52;
        D_002C7988[4][9] = 53;
        D_002C7988[4][10] = 54;
        D_002C7988[5][0] = 55;
        D_002C7988[5][1] = 56;
        D_002C7988[5][2] = 57;
        D_002C7988[5][3] = 58;
        D_002C7988[5][4] = 59;
        D_002C7988[5][5] = 60;
        D_002C7988[5][6] = 61;
        D_002C7988[5][7] = 62;
        D_002C7988[5][8] = 63;
        D_002C7988[5][9] = 64;
        D_002C7988[5][10] = 65;
        D_002C7988[6][0] = 66;
        D_002C7988[6][1] = 67;
        D_002C7988[6][2] = 68;
        D_002C7988[6][3] = 69;
        D_002C7988[6][4] = 70;
        D_002C7988[6][5] = 71;
        D_002C7988[6][6] = 72;
        D_002C7988[6][7] = 73;
        D_002C7988[6][8] = 74;
        D_002C7988[6][9] = 75;
        D_002C7988[6][10] = 76;
        D_002C7988[7][0] = 77;
        D_002C7988[7][1] = 78;
        D_002C7988[7][2] = 79;
        D_002C7988[7][3] = 80;
        D_002C7988[7][4] = 81;
        D_002C7988[7][5] = 82;
        D_002C7988[7][6] = 83;
        D_002C7988[7][7] = 84;
        D_002C7988[7][8] = 85;
        D_002C7988[7][9] = 86;
        D_002C7988[7][10] = 87;
        D_002C4660 = 0;
        for (int i = 0; i < 8; i++) {
            gBoardsByName[i] = reinterpret_cast<tUnknownNamed*>(&kBoardDefs[i]);
            gBoardsByThreshold[i] = reinterpret_cast<tUnknownNamed*>(&kBoardDefs[i]);
        }
        func_0025A770(gBoardsByName, 8, 4, reinterpret_cast<int (*)(const void*, const void*)>(compareByName));
        func_0025A770(gBoardsByThreshold, 8, 4, reinterpret_cast<int (*)(const void*, const void*)>(func_001572B8));
    }
}
#endif

INCLUDE_ASM("main/riderstats", _$_14cUnknown1572D0);
#ifdef SKIP_ASM
cUnknown1572D0::~cUnknown1572D0()
{
}
#endif

INCLUDE_ASM("main/riderstats", isShowoffMode__9cGameData);
#ifdef SKIP_ASM
bool cGameData::isShowoffMode()
{
    return gGameData.Roster.Mode == 4 || gGameData.Roster.Mode == 5;
}
#endif

INCLUDE_ASM("main/riderstats", setupRacePlayer__9cGameDataP10tRiderSlotP11tRacePlayer);
#ifdef SKIP_ASM
void cGameData::setupRacePlayer(tRiderSlot* slot, tRacePlayer* entry)
{
    ASSERT(slot);
    tRacePlayerView* player = reinterpret_cast<tRacePlayerView*>(entry);
    tRiderRecord* record = slot->Record;
    tRiderCareer* career = slot->Career;
    const tRiderDefView* def = &reinterpret_cast<const tRiderDefView*>(gRiderRecords)[record->Rider];
    int course = record->Board;
    ASSERT(course < 11);
    const tRiderCourseDef* courseDef = &gBoardInfo[record->Rider].Courses[course];
    const tBoardDef* board = career->SpecialBoard != 8 ? &kBoardDefs[career->SpecialBoard] : 0;
    libc__strcpy_newlib_(player->Name, slot->Name);
    player->Rider = def->Rider;
    player->Unknown1F = def->Unknown1D;
    player->Unknown20 = def->Unknown1E;
    player->Unknown48 = def->Unknown20;
    player->Unknown44 = def->Unknown30;
    player->Unknown4C = def->Unknown38;
    player->Unknown1E = record->Unknown04;
    player->Unknown28 = record->Unknown08;
    player->Board = career->SpecialBoard;
    player->Index = slot->Index;
    player->Unknown58 = static_cast<tControllerSetup>(slot->Unknown04);
    player->Unknown2C = static_cast<tBoardKind>(courseDef->Unknown00[2]);
    player->Unknown55 = -1;
    player->Unknown56 = -1;
    player->Unknown5C = 0.0f;
    player->Unknown60 = static_cast<tBool>(D_002C4668);
    player->Unknown64 = static_cast<tBool>(D_002C466C);
    int equip = 8;
    if (isShowoffMode()) {
        equip = career->SpecialBoard;
    }
    player->SuitTextureId = static_cast<tRiderTexture>(getSuitTextureId(def->Rider, equip, record->Outfit));
    player->BodyModelId = static_cast<tRiderModel>(getBodyModelId(def->Rider, equip, record->Outfit));
    player->HeadTextureId = static_cast<tRiderTexture>(getHeadTextureId(def->Rider, equip, record->Outfit));
    player->HeadModelId = static_cast<tRiderModel>(getHeadModelId(def->Rider, equip, record->Outfit));
    player->BoardTextureId = static_cast<tRiderTexture>(getBoardTextureId(def->Rider, equip, record->Board));
    if (D_002C4678 || D_002C467C) {
        int first = D_002C4678;
        if (first && D_002C467C && slot->Index == 1) {
            first = 0;
        }
        if (first) {
            player->SuitTextureId = static_cast<tRiderTexture>(0x40);
            player->BodyModelId = static_cast<tRiderModel>(0xE);
            player->HeadTextureId = static_cast<tRiderTexture>(0x28);
            player->HeadModelId = static_cast<tRiderModel>(0x22);
            player->BoardTextureId = static_cast<tRiderTexture>(0x71);
        } else {
            player->SuitTextureId = static_cast<tRiderTexture>(0x41);
            player->BodyModelId = static_cast<tRiderModel>(0xF);
            player->HeadTextureId = static_cast<tRiderTexture>(0x29);
            player->HeadModelId = static_cast<tRiderModel>(0x23);
            player->BoardTextureId = static_cast<tRiderTexture>(0x72);
        }
    }
    if (D_002C4674) {
        player->BoardTextureId = static_cast<tRiderTexture>(0x70);
    }
    MEM_copy(player->Stats, def->Stats, 0x10);
    unsigned char averages[4];
    averageStats(averages, reinterpret_cast<const int*>(def->Stats));
    for (int i = 0; i < 4; i++) {
        float bonus = courseDef->Unknown10[i] * 0.15f;
        if (board) {
            bonus += board->Unknown0C[i] * 0.1f;
        }
        float extra;
        if (averages[i] == 100) {
            extra = 0.0f;
        } else {
            extra = static_cast<float>(career->Unknown0C[i] - averages[i]) / static_cast<float>(100 - averages[i]);
        }
        for (int j = 0; j < kStatAverages[i].Count; j++) {
            int k = kStatAverages[i].Offsets[j];
            float stat = def->Stats[k];
            int value;
            if (D_002C4670) {
                value = def->Best[i];
            } else {
                value = EA::Math::floatToInt(bonus + (stat + extra * (100.0f - stat)) * 0.75f);
            }
            player->Stats[k] = value;
    ASSERT(j >= 0);
        }
    }
    for (int s = 0; s < 0x10; s++) {
        ASSERT(player->Stats[s] <= 100);
        player->Stats[s] = EA::Math::floatToInt(static_cast<float>(player->Stats[s])) * 255 / 100;
    }
}
#endif

INCLUDE_ASM("main/riderstats", setupRacePlayer__9cGameDataP9tRiderDefPCcP11tRacePlayer);
#ifdef SKIP_ASM
void cGameData::setupRacePlayer(tRiderDef* riderDef, const char* name, tRacePlayer* entry)
{
    ASSERT(riderDef);
    tRacePlayerView* player = reinterpret_cast<tRacePlayerView*>(entry);
    const tRiderDefView* def = reinterpret_cast<const tRiderDefView*>(riderDef);
    libc__strcpy_newlib_(player->Name, def->Name);
    player->Rider = def->Rider;
    player->Unknown1E = def->Unknown1C;
    player->Unknown1F = def->Unknown1D;
    player->Unknown20 = def->Unknown1E;
    player->Unknown28 = def->Unknown24;
    player->Unknown2C = def->Unknown28;
    player->Unknown44 = def->Unknown30;
    player->Unknown48 = def->Unknown20;
    player->Unknown4C = def->Unknown38;
    if (name) {
        player->Board = static_cast<tSpecialBoard>(*reinterpret_cast<const unsigned short*>(name));
    } else {
        player->Board = kSpecialBoardNone;
    }
    player->Unknown5C = 0.0f;
    player->Unknown60 = kFalse;
    player->Unknown64 = kFalse;
    player->Index = -1;
    player->Unknown55 = -1;
    player->Unknown56 = -1;
    player->Unknown58 = kControllerSetupNone;
    if (isShowoffMode() && player->Board != 8) {
        const tUnknownEquip* equip = &D_002C6788[def->Rider][player->Board];
        player->SuitTextureId = static_cast<tRiderTexture>(equip->Unknown0);
        player->BodyModelId = static_cast<tRiderModel>(equip->Unknown8);
        player->HeadTextureId = static_cast<tRiderTexture>(equip->Unknown4);
        player->HeadModelId = static_cast<tRiderModel>(equip->UnknownC);
        player->BoardTextureId = static_cast<tRiderTexture>(D_0027E7E8[player->Board]);
    } else {
        player->BoardTextureId = static_cast<tRiderTexture>(def->Unknown2C);
        const tUnknownEquip* equip = &D_002C7388[def->Rider][0];
        player->SuitTextureId = static_cast<tRiderTexture>(equip->Unknown0);
        player->BodyModelId = static_cast<tRiderModel>(equip->Unknown8);
        player->HeadTextureId = static_cast<tRiderTexture>(equip->Unknown4);
        player->HeadModelId = static_cast<tRiderModel>(equip->UnknownC);
    }
    MEM_copy(player->Stats, def->Stats, 0x10);
    if (name) {
        const tBoardDef* board = player->Board != 8 ? &kBoardDefs[player->Board] : 0;
        unsigned char averages[4];
        averageStats(averages, reinterpret_cast<const int*>(def->Stats));
        for (int i = 0; i < 4; i++) {
            float bonus = 0.0f;
            if (board) {
                bonus += board->Unknown0C[i] * 0.1f;
            }
            float extra;
            if (averages[i] == 100) {
                extra = 0.0f;
            } else {
                extra = reinterpret_cast<const short*>(name)[1] * 0.25f / static_cast<float>(100 - averages[i]);
            }
            if (1.0f < extra) {
                extra = 1.0f;
            }
            for (int j = 0; j < kStatAverages[i].Count; j++) {
                int k = kStatAverages[i].Offsets[j];
                float stat = def->Stats[k];
                int value;
                if (D_002C4670) {
                    value = def->Best[i];
                } else {
                    value = EA::Math::floatToInt(bonus + (stat + extra * (100.0f - stat)) * 0.9f);
                }
                player->Stats[k] = value;
                ASSERT(j >= 0);
            }
        }
    }
    for (int s = 0; s < 0x10; s++) {
        ASSERT(player->Stats[s] <= 100);
        player->Stats[s] = EA::Math::floatToInt(static_cast<float>(player->Stats[s])) * 255 / 100;
    }
}
#endif

INCLUDE_ASM("main/riderstats", getBoardTextureId__9cGameDataiii);
#ifdef SKIP_ASM
int cGameData::getBoardTextureId(int rider, int board, int value)
{
    if (board != 8) {
        return D_0027E7E8[board];
    }
    ASSERT(rider < 8);
    ASSERT(value < 11);
    return D_002C7988[rider][value];
}
#endif

INCLUDE_ASM("main/riderstats", getSuitTextureId__9cGameDataiii);
#ifdef SKIP_ASM
int cGameData::getSuitTextureId(int rider, int board, int value)
{
    const tUnknownEquip* equip;
    if (board != 8) {
        equip = &D_002C6788[rider][board];
    } else {
        ASSERT(value < 4);
        equip = &D_002C7388[rider][value];
    }
    return equip->Unknown0;
}
#endif

INCLUDE_ASM("main/riderstats", getBodyModelId__9cGameDataiii);
#ifdef SKIP_ASM
int cGameData::getBodyModelId(int rider, int board, int value)
{
    const tUnknownEquip* equip;
    if (board != 8) {
        equip = &D_002C6788[rider][board];
    } else {
        ASSERT(value < 4);
        equip = &D_002C7388[rider][value];
    }
    return equip->Unknown8;
}
#endif

INCLUDE_ASM("main/riderstats", getHeadTextureId__9cGameDataiii);
#ifdef SKIP_ASM
int cGameData::getHeadTextureId(int rider, int board, int value)
{
    const tUnknownEquip* equip;
    if (board != 8) {
        equip = &D_002C6788[rider][board];
    } else {
        ASSERT(value < 4);
        equip = &D_002C7388[rider][value];
    }
    return equip->Unknown4;
}
#endif

INCLUDE_ASM("main/riderstats", getHeadModelId__9cGameDataiii);
#ifdef SKIP_ASM
int cGameData::getHeadModelId(int rider, int board, int value)
{
    const tUnknownEquip* equip;
    if (board != 8) {
        equip = &D_002C6788[rider][board];
    } else {
        ASSERT(value < 4);
        equip = &D_002C7388[rider][value];
    }
    return equip->UnknownC;
}
#endif

INCLUDE_ASM("main/riderstats", averageStats__9cGameDataPUcPCi);
#ifdef SKIP_ASM
void cGameData::averageStats(unsigned char* out, const int* values)
{
    for (int i = 0; i < 4; i++) {
        int sum = 0;
        int count = kStatAverages[i].Count;
        for (int j = 0; j < count; j++) {
            sum += reinterpret_cast<const unsigned char*>(values)[kStatAverages[i].Offsets[j]];
        }
        out[i] = sum / count;
    }
}
#endif

INCLUDE_ASM("main/riderstats", riderStatsFreeBlock__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void riderStatsFreeBlock(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
tUnknownAverage kStatAverages[4] = {
    { 2, { 3, 5, 16 } }, { 2, { 0, 11, 16 } }, { 2, { 4, 8, 16 } }, { 3, { 6, 12, 15 } },
};

tUnknownNamed* gBoardsByThreshold[8] = { 0 };

tUnknownNamed* gBoardsByName[8] = { 0 };

int D_0027E7E8[8] = { 88, 89, 90, 91, 92, 93, 94, 95 };
#endif
