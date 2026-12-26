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

// What a rider wears: the files its model and textures are loaded from (descriptive names).
struct tRiderEquipment {
    /* 0x0 */ int SuitTexture;
    /* 0x4 */ int HeadTexture;
    /* 0x8 */ int BodyModel;
    /* 0xC */ int HeadModel;
};

// The abilities (tRiderAbility) that one of the four shown stats is the average of (descriptive names).
struct tStatAbilities {
    /* 0x0 */ int Count;
    /* 0x4 */ int Abilities[3];
};

extern int kSpecialBoardTextures[];
extern tStatAbilities kStatAverages[4];
// The equipment of each rider with each special board, with each outfit, and the texture of each board.
static tRiderEquipment gSpecialBoardEquipment[24][8];
static tRiderEquipment gOutfitEquipment[24][4];
static int gBoardTextures[8][11];
extern int gRidersWalk;
extern int gUnusedRiderFlag;
extern tBool gMaxStats;
extern int gCheatBoard;
extern int gCheatCharacterA;
extern int gCheatCharacterB;
extern int gFillEquipment; // set until the tables are filled
extern tBoardDef* gBoardsByName[8];
extern tBoardDef* gBoardsByThreshold[8];
extern "C" void qsort(void* base, int count, int size, int (*compare)(const void*, const void*));
int compareByName(tBoardDef** first, tBoardDef** second);
int compareByPoints(tBoardDef** first, tBoardDef** second);
extern "C" char* libc__strcpy_newlib_(char* to, const char* from);

#endif

INCLUDE_ASM("main/riderstats", compareByName__FPP9tBoardDefT0);
#ifdef SKIP_ASM
// Two special boards by name, for qsort.
int compareByName(tBoardDef** first, tBoardDef** second)
{
    return libc__strcmp((*first)->Name, (*second)->Name);
}
#endif

INCLUDE_ASM("main/riderstats", compareByPoints__FPP9tBoardDefT0);
#ifdef SKIP_ASM
// Two special boards by the points they need, for qsort.
int compareByPoints(tBoardDef** first, tBoardDef** second)
{
    return (*first)->PointsToOpen - (*second)->PointsToOpen;
}
#endif

INCLUDE_ASM("main/riderstats", __13cRosterFiller);
#ifdef SKIP_ASM
// The values are this function's own; retail stores them one by one.
// 79.8%: registers; where retail runs out it reloads a number from where it stored it
cRosterFiller::cRosterFiller()
{
    if (gFillEquipment) {
        gSpecialBoardEquipment[0][0].SuitTexture = 0;
        gSpecialBoardEquipment[0][0].HeadTexture = 0;
        gSpecialBoardEquipment[0][0].BodyModel = 10;
        gSpecialBoardEquipment[0][0].HeadModel = 8;
        gSpecialBoardEquipment[0][1].SuitTexture = 1;
        gSpecialBoardEquipment[0][1].HeadTexture = 0;
        gSpecialBoardEquipment[0][1].BodyModel = 10;
        gSpecialBoardEquipment[0][1].HeadModel = 8;
        gSpecialBoardEquipment[0][2].SuitTexture = 2;
        gSpecialBoardEquipment[0][2].HeadTexture = 0;
        gSpecialBoardEquipment[0][2].BodyModel = 10;
        gSpecialBoardEquipment[0][2].HeadModel = 8;
        gSpecialBoardEquipment[0][3].SuitTexture = 3;
        gSpecialBoardEquipment[0][3].HeadTexture = 0;
        gSpecialBoardEquipment[0][3].BodyModel = 10;
        gSpecialBoardEquipment[0][3].HeadModel = 8;
        gSpecialBoardEquipment[0][4].SuitTexture = 4;
        gSpecialBoardEquipment[0][4].HeadTexture = 0;
        gSpecialBoardEquipment[0][4].BodyModel = 10;
        gSpecialBoardEquipment[0][4].HeadModel = 8;
        gSpecialBoardEquipment[0][5].SuitTexture = 5;
        gSpecialBoardEquipment[0][5].HeadTexture = 0;
        gSpecialBoardEquipment[0][5].BodyModel = 10;
        gSpecialBoardEquipment[0][5].HeadModel = 8;
        gSpecialBoardEquipment[0][6].SuitTexture = 6;
        gSpecialBoardEquipment[0][6].HeadTexture = 0;
        gSpecialBoardEquipment[0][6].BodyModel = 10;
        gSpecialBoardEquipment[0][6].HeadModel = 8;
        gSpecialBoardEquipment[0][7].SuitTexture = 7;
        gSpecialBoardEquipment[0][7].HeadTexture = 0;
        gSpecialBoardEquipment[0][7].BodyModel = 10;
        gSpecialBoardEquipment[0][7].HeadModel = 8;
        gSpecialBoardEquipment[1][0].SuitTexture = 8;
        gSpecialBoardEquipment[1][0].HeadTexture = 1;
        gSpecialBoardEquipment[1][0].BodyModel = 11;
        gSpecialBoardEquipment[1][0].HeadModel = 9;
        gSpecialBoardEquipment[1][1].SuitTexture = 9;
        gSpecialBoardEquipment[1][1].HeadTexture = 1;
        gSpecialBoardEquipment[1][1].BodyModel = 11;
        gSpecialBoardEquipment[1][1].HeadModel = 9;
        gSpecialBoardEquipment[1][2].SuitTexture = 10;
        gSpecialBoardEquipment[1][2].HeadTexture = 1;
        gSpecialBoardEquipment[1][2].BodyModel = 11;
        gSpecialBoardEquipment[1][2].HeadModel = 9;
        gSpecialBoardEquipment[1][3].SuitTexture = 11;
        gSpecialBoardEquipment[1][3].HeadTexture = 1;
        gSpecialBoardEquipment[1][3].BodyModel = 11;
        gSpecialBoardEquipment[1][3].HeadModel = 9;
        gSpecialBoardEquipment[1][4].SuitTexture = 12;
        gSpecialBoardEquipment[1][4].HeadTexture = 1;
        gSpecialBoardEquipment[1][4].BodyModel = 11;
        gSpecialBoardEquipment[1][4].HeadModel = 9;
        gSpecialBoardEquipment[1][5].SuitTexture = 13;
        gSpecialBoardEquipment[1][5].HeadTexture = 1;
        gSpecialBoardEquipment[1][5].BodyModel = 11;
        gSpecialBoardEquipment[1][5].HeadModel = 9;
        gSpecialBoardEquipment[1][6].SuitTexture = 14;
        gSpecialBoardEquipment[1][6].HeadTexture = 1;
        gSpecialBoardEquipment[1][6].BodyModel = 11;
        gSpecialBoardEquipment[1][6].HeadModel = 9;
        gSpecialBoardEquipment[1][7].SuitTexture = 15;
        gSpecialBoardEquipment[1][7].HeadTexture = 1;
        gSpecialBoardEquipment[1][7].BodyModel = 11;
        gSpecialBoardEquipment[1][7].HeadModel = 9;
        gSpecialBoardEquipment[2][0].SuitTexture = 0;
        gSpecialBoardEquipment[2][0].HeadTexture = 2;
        gSpecialBoardEquipment[2][0].BodyModel = 10;
        gSpecialBoardEquipment[2][0].HeadModel = 10;
        gSpecialBoardEquipment[2][1].SuitTexture = 1;
        gSpecialBoardEquipment[2][1].HeadTexture = 2;
        gSpecialBoardEquipment[2][1].BodyModel = 10;
        gSpecialBoardEquipment[2][1].HeadModel = 10;
        gSpecialBoardEquipment[2][2].SuitTexture = 2;
        gSpecialBoardEquipment[2][2].HeadTexture = 2;
        gSpecialBoardEquipment[2][2].BodyModel = 10;
        gSpecialBoardEquipment[2][2].HeadModel = 10;
        gSpecialBoardEquipment[2][3].SuitTexture = 3;
        gSpecialBoardEquipment[2][3].HeadTexture = 2;
        gSpecialBoardEquipment[2][3].BodyModel = 10;
        gSpecialBoardEquipment[2][3].HeadModel = 10;
        gSpecialBoardEquipment[2][4].SuitTexture = 4;
        gSpecialBoardEquipment[2][4].HeadTexture = 2;
        gSpecialBoardEquipment[2][4].BodyModel = 10;
        gSpecialBoardEquipment[2][4].HeadModel = 10;
        gSpecialBoardEquipment[2][5].SuitTexture = 5;
        gSpecialBoardEquipment[2][5].HeadTexture = 2;
        gSpecialBoardEquipment[2][5].BodyModel = 10;
        gSpecialBoardEquipment[2][5].HeadModel = 10;
        gSpecialBoardEquipment[2][6].SuitTexture = 6;
        gSpecialBoardEquipment[2][6].HeadTexture = 2;
        gSpecialBoardEquipment[2][6].BodyModel = 10;
        gSpecialBoardEquipment[2][6].HeadModel = 10;
        gSpecialBoardEquipment[2][7].SuitTexture = 7;
        gSpecialBoardEquipment[2][7].HeadTexture = 2;
        gSpecialBoardEquipment[2][7].BodyModel = 10;
        gSpecialBoardEquipment[2][7].HeadModel = 10;
        gSpecialBoardEquipment[3][0].SuitTexture = 0;
        gSpecialBoardEquipment[3][0].HeadTexture = 3;
        gSpecialBoardEquipment[3][0].BodyModel = 8;
        gSpecialBoardEquipment[3][0].HeadModel = 11;
        gSpecialBoardEquipment[3][1].SuitTexture = 1;
        gSpecialBoardEquipment[3][1].HeadTexture = 3;
        gSpecialBoardEquipment[3][1].BodyModel = 8;
        gSpecialBoardEquipment[3][1].HeadModel = 11;
        gSpecialBoardEquipment[3][2].SuitTexture = 2;
        gSpecialBoardEquipment[3][2].HeadTexture = 3;
        gSpecialBoardEquipment[3][2].BodyModel = 8;
        gSpecialBoardEquipment[3][2].HeadModel = 11;
        gSpecialBoardEquipment[3][3].SuitTexture = 3;
        gSpecialBoardEquipment[3][3].HeadTexture = 3;
        gSpecialBoardEquipment[3][3].BodyModel = 8;
        gSpecialBoardEquipment[3][3].HeadModel = 11;
        gSpecialBoardEquipment[3][4].SuitTexture = 4;
        gSpecialBoardEquipment[3][4].HeadTexture = 3;
        gSpecialBoardEquipment[3][4].BodyModel = 8;
        gSpecialBoardEquipment[3][4].HeadModel = 11;
        gSpecialBoardEquipment[3][5].SuitTexture = 5;
        gSpecialBoardEquipment[3][5].HeadTexture = 3;
        gSpecialBoardEquipment[3][5].BodyModel = 8;
        gSpecialBoardEquipment[3][5].HeadModel = 11;
        gSpecialBoardEquipment[3][6].SuitTexture = 6;
        gSpecialBoardEquipment[3][6].HeadTexture = 3;
        gSpecialBoardEquipment[3][6].BodyModel = 8;
        gSpecialBoardEquipment[3][6].HeadModel = 11;
        gSpecialBoardEquipment[3][7].SuitTexture = 7;
        gSpecialBoardEquipment[3][7].HeadTexture = 3;
        gSpecialBoardEquipment[3][7].BodyModel = 8;
        gSpecialBoardEquipment[3][7].HeadModel = 11;
        gSpecialBoardEquipment[4][0].SuitTexture = 0;
        gSpecialBoardEquipment[4][0].HeadTexture = 4;
        gSpecialBoardEquipment[4][0].BodyModel = 9;
        gSpecialBoardEquipment[4][0].HeadModel = 12;
        gSpecialBoardEquipment[4][1].SuitTexture = 1;
        gSpecialBoardEquipment[4][1].HeadTexture = 4;
        gSpecialBoardEquipment[4][1].BodyModel = 9;
        gSpecialBoardEquipment[4][1].HeadModel = 12;
        gSpecialBoardEquipment[4][2].SuitTexture = 2;
        gSpecialBoardEquipment[4][2].HeadTexture = 4;
        gSpecialBoardEquipment[4][2].BodyModel = 9;
        gSpecialBoardEquipment[4][2].HeadModel = 12;
        gSpecialBoardEquipment[4][3].SuitTexture = 3;
        gSpecialBoardEquipment[4][3].HeadTexture = 4;
        gSpecialBoardEquipment[4][3].BodyModel = 9;
        gSpecialBoardEquipment[4][3].HeadModel = 12;
        gSpecialBoardEquipment[4][4].SuitTexture = 4;
        gSpecialBoardEquipment[4][4].HeadTexture = 4;
        gSpecialBoardEquipment[4][4].BodyModel = 9;
        gSpecialBoardEquipment[4][4].HeadModel = 12;
        gSpecialBoardEquipment[4][5].SuitTexture = 5;
        gSpecialBoardEquipment[4][5].HeadTexture = 4;
        gSpecialBoardEquipment[4][5].BodyModel = 9;
        gSpecialBoardEquipment[4][5].HeadModel = 12;
        gSpecialBoardEquipment[4][6].SuitTexture = 6;
        gSpecialBoardEquipment[4][6].HeadTexture = 4;
        gSpecialBoardEquipment[4][6].BodyModel = 9;
        gSpecialBoardEquipment[4][6].HeadModel = 12;
        gSpecialBoardEquipment[4][7].SuitTexture = 7;
        gSpecialBoardEquipment[4][7].HeadTexture = 4;
        gSpecialBoardEquipment[4][7].BodyModel = 9;
        gSpecialBoardEquipment[4][7].HeadModel = 12;
        gSpecialBoardEquipment[5][0].SuitTexture = 8;
        gSpecialBoardEquipment[5][0].HeadTexture = 5;
        gSpecialBoardEquipment[5][0].BodyModel = 12;
        gSpecialBoardEquipment[5][0].HeadModel = 13;
        gSpecialBoardEquipment[5][1].SuitTexture = 9;
        gSpecialBoardEquipment[5][1].HeadTexture = 5;
        gSpecialBoardEquipment[5][1].BodyModel = 12;
        gSpecialBoardEquipment[5][1].HeadModel = 13;
        gSpecialBoardEquipment[5][2].SuitTexture = 10;
        gSpecialBoardEquipment[5][2].HeadTexture = 5;
        gSpecialBoardEquipment[5][2].BodyModel = 12;
        gSpecialBoardEquipment[5][2].HeadModel = 13;
        gSpecialBoardEquipment[5][3].SuitTexture = 11;
        gSpecialBoardEquipment[5][3].HeadTexture = 5;
        gSpecialBoardEquipment[5][3].BodyModel = 12;
        gSpecialBoardEquipment[5][3].HeadModel = 13;
        gSpecialBoardEquipment[5][4].SuitTexture = 12;
        gSpecialBoardEquipment[5][4].HeadTexture = 5;
        gSpecialBoardEquipment[5][4].BodyModel = 12;
        gSpecialBoardEquipment[5][4].HeadModel = 13;
        gSpecialBoardEquipment[5][5].SuitTexture = 13;
        gSpecialBoardEquipment[5][5].HeadTexture = 5;
        gSpecialBoardEquipment[5][5].BodyModel = 12;
        gSpecialBoardEquipment[5][5].HeadModel = 13;
        gSpecialBoardEquipment[5][6].SuitTexture = 14;
        gSpecialBoardEquipment[5][6].HeadTexture = 5;
        gSpecialBoardEquipment[5][6].BodyModel = 12;
        gSpecialBoardEquipment[5][6].HeadModel = 13;
        gSpecialBoardEquipment[5][7].SuitTexture = 15;
        gSpecialBoardEquipment[5][7].HeadTexture = 5;
        gSpecialBoardEquipment[5][7].BodyModel = 12;
        gSpecialBoardEquipment[5][7].HeadModel = 13;
        gSpecialBoardEquipment[6][0].SuitTexture = 0;
        gSpecialBoardEquipment[6][0].HeadTexture = 6;
        gSpecialBoardEquipment[6][0].BodyModel = 9;
        gSpecialBoardEquipment[6][0].HeadModel = 14;
        gSpecialBoardEquipment[6][1].SuitTexture = 1;
        gSpecialBoardEquipment[6][1].HeadTexture = 6;
        gSpecialBoardEquipment[6][1].BodyModel = 9;
        gSpecialBoardEquipment[6][1].HeadModel = 14;
        gSpecialBoardEquipment[6][2].SuitTexture = 2;
        gSpecialBoardEquipment[6][2].HeadTexture = 6;
        gSpecialBoardEquipment[6][2].BodyModel = 9;
        gSpecialBoardEquipment[6][2].HeadModel = 14;
        gSpecialBoardEquipment[6][3].SuitTexture = 3;
        gSpecialBoardEquipment[6][3].HeadTexture = 6;
        gSpecialBoardEquipment[6][3].BodyModel = 9;
        gSpecialBoardEquipment[6][3].HeadModel = 14;
        gSpecialBoardEquipment[6][4].SuitTexture = 4;
        gSpecialBoardEquipment[6][4].HeadTexture = 6;
        gSpecialBoardEquipment[6][4].BodyModel = 9;
        gSpecialBoardEquipment[6][4].HeadModel = 14;
        gSpecialBoardEquipment[6][5].SuitTexture = 5;
        gSpecialBoardEquipment[6][5].HeadTexture = 6;
        gSpecialBoardEquipment[6][5].BodyModel = 9;
        gSpecialBoardEquipment[6][5].HeadModel = 14;
        gSpecialBoardEquipment[6][6].SuitTexture = 6;
        gSpecialBoardEquipment[6][6].HeadTexture = 6;
        gSpecialBoardEquipment[6][6].BodyModel = 9;
        gSpecialBoardEquipment[6][6].HeadModel = 14;
        gSpecialBoardEquipment[6][7].SuitTexture = 7;
        gSpecialBoardEquipment[6][7].HeadTexture = 6;
        gSpecialBoardEquipment[6][7].BodyModel = 9;
        gSpecialBoardEquipment[6][7].HeadModel = 14;
        gSpecialBoardEquipment[7][0].SuitTexture = 8;
        gSpecialBoardEquipment[7][0].HeadTexture = 7;
        gSpecialBoardEquipment[7][0].BodyModel = 13;
        gSpecialBoardEquipment[7][0].HeadModel = 15;
        gSpecialBoardEquipment[7][1].SuitTexture = 9;
        gSpecialBoardEquipment[7][1].HeadTexture = 7;
        gSpecialBoardEquipment[7][1].BodyModel = 13;
        gSpecialBoardEquipment[7][1].HeadModel = 15;
        gSpecialBoardEquipment[7][2].SuitTexture = 10;
        gSpecialBoardEquipment[7][2].HeadTexture = 7;
        gSpecialBoardEquipment[7][2].BodyModel = 13;
        gSpecialBoardEquipment[7][2].HeadModel = 15;
        gSpecialBoardEquipment[7][3].SuitTexture = 11;
        gSpecialBoardEquipment[7][3].HeadTexture = 7;
        gSpecialBoardEquipment[7][3].BodyModel = 13;
        gSpecialBoardEquipment[7][3].HeadModel = 15;
        gSpecialBoardEquipment[7][4].SuitTexture = 12;
        gSpecialBoardEquipment[7][4].HeadTexture = 7;
        gSpecialBoardEquipment[7][4].BodyModel = 13;
        gSpecialBoardEquipment[7][4].HeadModel = 15;
        gSpecialBoardEquipment[7][5].SuitTexture = 13;
        gSpecialBoardEquipment[7][5].HeadTexture = 7;
        gSpecialBoardEquipment[7][5].BodyModel = 13;
        gSpecialBoardEquipment[7][5].HeadModel = 15;
        gSpecialBoardEquipment[7][6].SuitTexture = 14;
        gSpecialBoardEquipment[7][6].HeadTexture = 7;
        gSpecialBoardEquipment[7][6].BodyModel = 13;
        gSpecialBoardEquipment[7][6].HeadModel = 15;
        gSpecialBoardEquipment[7][7].SuitTexture = 15;
        gSpecialBoardEquipment[7][7].HeadTexture = 7;
        gSpecialBoardEquipment[7][7].BodyModel = 13;
        gSpecialBoardEquipment[7][7].HeadModel = 15;
        gSpecialBoardEquipment[8][0].SuitTexture = 0;
        gSpecialBoardEquipment[8][0].HeadTexture = 8;
        gSpecialBoardEquipment[8][0].BodyModel = 8;
        gSpecialBoardEquipment[8][0].HeadModel = 18;
        gSpecialBoardEquipment[8][1].SuitTexture = 1;
        gSpecialBoardEquipment[8][1].HeadTexture = 9;
        gSpecialBoardEquipment[8][1].BodyModel = 8;
        gSpecialBoardEquipment[8][1].HeadModel = 16;
        gSpecialBoardEquipment[8][2].SuitTexture = 2;
        gSpecialBoardEquipment[8][2].HeadTexture = 10;
        gSpecialBoardEquipment[8][2].BodyModel = 8;
        gSpecialBoardEquipment[8][2].HeadModel = 18;
        gSpecialBoardEquipment[8][3].SuitTexture = 3;
        gSpecialBoardEquipment[8][3].HeadTexture = 11;
        gSpecialBoardEquipment[8][3].BodyModel = 8;
        gSpecialBoardEquipment[8][3].HeadModel = 16;
        gSpecialBoardEquipment[8][4].SuitTexture = 4;
        gSpecialBoardEquipment[8][4].HeadTexture = 12;
        gSpecialBoardEquipment[8][4].BodyModel = 8;
        gSpecialBoardEquipment[8][4].HeadModel = 16;
        gSpecialBoardEquipment[8][5].SuitTexture = 5;
        gSpecialBoardEquipment[8][5].HeadTexture = 13;
        gSpecialBoardEquipment[8][5].BodyModel = 8;
        gSpecialBoardEquipment[8][5].HeadModel = 17;
        gSpecialBoardEquipment[8][6].SuitTexture = 6;
        gSpecialBoardEquipment[8][6].HeadTexture = 14;
        gSpecialBoardEquipment[8][6].BodyModel = 8;
        gSpecialBoardEquipment[8][6].HeadModel = 18;
        gSpecialBoardEquipment[8][7].SuitTexture = 7;
        gSpecialBoardEquipment[8][7].HeadTexture = 15;
        gSpecialBoardEquipment[8][7].BodyModel = 8;
        gSpecialBoardEquipment[8][7].HeadModel = 19;
        gSpecialBoardEquipment[9][0].SuitTexture = 0;
        gSpecialBoardEquipment[9][0].HeadTexture = 8;
        gSpecialBoardEquipment[9][0].BodyModel = 8;
        gSpecialBoardEquipment[9][0].HeadModel = 18;
        gSpecialBoardEquipment[9][1].SuitTexture = 1;
        gSpecialBoardEquipment[9][1].HeadTexture = 9;
        gSpecialBoardEquipment[9][1].BodyModel = 8;
        gSpecialBoardEquipment[9][1].HeadModel = 16;
        gSpecialBoardEquipment[9][2].SuitTexture = 2;
        gSpecialBoardEquipment[9][2].HeadTexture = 10;
        gSpecialBoardEquipment[9][2].BodyModel = 8;
        gSpecialBoardEquipment[9][2].HeadModel = 18;
        gSpecialBoardEquipment[9][3].SuitTexture = 3;
        gSpecialBoardEquipment[9][3].HeadTexture = 11;
        gSpecialBoardEquipment[9][3].BodyModel = 8;
        gSpecialBoardEquipment[9][3].HeadModel = 16;
        gSpecialBoardEquipment[9][4].SuitTexture = 4;
        gSpecialBoardEquipment[9][4].HeadTexture = 12;
        gSpecialBoardEquipment[9][4].BodyModel = 8;
        gSpecialBoardEquipment[9][4].HeadModel = 16;
        gSpecialBoardEquipment[9][5].SuitTexture = 5;
        gSpecialBoardEquipment[9][5].HeadTexture = 13;
        gSpecialBoardEquipment[9][5].BodyModel = 8;
        gSpecialBoardEquipment[9][5].HeadModel = 17;
        gSpecialBoardEquipment[9][6].SuitTexture = 6;
        gSpecialBoardEquipment[9][6].HeadTexture = 14;
        gSpecialBoardEquipment[9][6].BodyModel = 8;
        gSpecialBoardEquipment[9][6].HeadModel = 18;
        gSpecialBoardEquipment[9][7].SuitTexture = 7;
        gSpecialBoardEquipment[9][7].HeadTexture = 15;
        gSpecialBoardEquipment[9][7].BodyModel = 8;
        gSpecialBoardEquipment[9][7].HeadModel = 19;
        gSpecialBoardEquipment[10][0].SuitTexture = 0;
        gSpecialBoardEquipment[10][0].HeadTexture = 8;
        gSpecialBoardEquipment[10][0].BodyModel = 8;
        gSpecialBoardEquipment[10][0].HeadModel = 18;
        gSpecialBoardEquipment[10][1].SuitTexture = 1;
        gSpecialBoardEquipment[10][1].HeadTexture = 9;
        gSpecialBoardEquipment[10][1].BodyModel = 8;
        gSpecialBoardEquipment[10][1].HeadModel = 16;
        gSpecialBoardEquipment[10][2].SuitTexture = 2;
        gSpecialBoardEquipment[10][2].HeadTexture = 10;
        gSpecialBoardEquipment[10][2].BodyModel = 8;
        gSpecialBoardEquipment[10][2].HeadModel = 18;
        gSpecialBoardEquipment[10][3].SuitTexture = 3;
        gSpecialBoardEquipment[10][3].HeadTexture = 11;
        gSpecialBoardEquipment[10][3].BodyModel = 8;
        gSpecialBoardEquipment[10][3].HeadModel = 16;
        gSpecialBoardEquipment[10][4].SuitTexture = 4;
        gSpecialBoardEquipment[10][4].HeadTexture = 12;
        gSpecialBoardEquipment[10][4].BodyModel = 8;
        gSpecialBoardEquipment[10][4].HeadModel = 16;
        gSpecialBoardEquipment[10][5].SuitTexture = 5;
        gSpecialBoardEquipment[10][5].HeadTexture = 13;
        gSpecialBoardEquipment[10][5].BodyModel = 8;
        gSpecialBoardEquipment[10][5].HeadModel = 17;
        gSpecialBoardEquipment[10][6].SuitTexture = 6;
        gSpecialBoardEquipment[10][6].HeadTexture = 14;
        gSpecialBoardEquipment[10][6].BodyModel = 8;
        gSpecialBoardEquipment[10][6].HeadModel = 18;
        gSpecialBoardEquipment[10][7].SuitTexture = 7;
        gSpecialBoardEquipment[10][7].HeadTexture = 15;
        gSpecialBoardEquipment[10][7].BodyModel = 8;
        gSpecialBoardEquipment[10][7].HeadModel = 19;
        gSpecialBoardEquipment[11][0].SuitTexture = 0;
        gSpecialBoardEquipment[11][0].HeadTexture = 8;
        gSpecialBoardEquipment[11][0].BodyModel = 9;
        gSpecialBoardEquipment[11][0].HeadModel = 18;
        gSpecialBoardEquipment[11][1].SuitTexture = 1;
        gSpecialBoardEquipment[11][1].HeadTexture = 9;
        gSpecialBoardEquipment[11][1].BodyModel = 9;
        gSpecialBoardEquipment[11][1].HeadModel = 16;
        gSpecialBoardEquipment[11][2].SuitTexture = 2;
        gSpecialBoardEquipment[11][2].HeadTexture = 10;
        gSpecialBoardEquipment[11][2].BodyModel = 9;
        gSpecialBoardEquipment[11][2].HeadModel = 18;
        gSpecialBoardEquipment[11][3].SuitTexture = 3;
        gSpecialBoardEquipment[11][3].HeadTexture = 11;
        gSpecialBoardEquipment[11][3].BodyModel = 9;
        gSpecialBoardEquipment[11][3].HeadModel = 16;
        gSpecialBoardEquipment[11][4].SuitTexture = 4;
        gSpecialBoardEquipment[11][4].HeadTexture = 12;
        gSpecialBoardEquipment[11][4].BodyModel = 9;
        gSpecialBoardEquipment[11][4].HeadModel = 16;
        gSpecialBoardEquipment[11][5].SuitTexture = 5;
        gSpecialBoardEquipment[11][5].HeadTexture = 13;
        gSpecialBoardEquipment[11][5].BodyModel = 9;
        gSpecialBoardEquipment[11][5].HeadModel = 17;
        gSpecialBoardEquipment[11][6].SuitTexture = 6;
        gSpecialBoardEquipment[11][6].HeadTexture = 14;
        gSpecialBoardEquipment[11][6].BodyModel = 9;
        gSpecialBoardEquipment[11][6].HeadModel = 18;
        gSpecialBoardEquipment[11][7].SuitTexture = 7;
        gSpecialBoardEquipment[11][7].HeadTexture = 15;
        gSpecialBoardEquipment[11][7].BodyModel = 9;
        gSpecialBoardEquipment[11][7].HeadModel = 19;
        gSpecialBoardEquipment[12][0].SuitTexture = 0;
        gSpecialBoardEquipment[12][0].HeadTexture = 8;
        gSpecialBoardEquipment[12][0].BodyModel = 9;
        gSpecialBoardEquipment[12][0].HeadModel = 18;
        gSpecialBoardEquipment[12][1].SuitTexture = 1;
        gSpecialBoardEquipment[12][1].HeadTexture = 9;
        gSpecialBoardEquipment[12][1].BodyModel = 9;
        gSpecialBoardEquipment[12][1].HeadModel = 16;
        gSpecialBoardEquipment[12][2].SuitTexture = 2;
        gSpecialBoardEquipment[12][2].HeadTexture = 10;
        gSpecialBoardEquipment[12][2].BodyModel = 9;
        gSpecialBoardEquipment[12][2].HeadModel = 18;
        gSpecialBoardEquipment[12][3].SuitTexture = 3;
        gSpecialBoardEquipment[12][3].HeadTexture = 11;
        gSpecialBoardEquipment[12][3].BodyModel = 9;
        gSpecialBoardEquipment[12][3].HeadModel = 16;
        gSpecialBoardEquipment[12][4].SuitTexture = 4;
        gSpecialBoardEquipment[12][4].HeadTexture = 12;
        gSpecialBoardEquipment[12][4].BodyModel = 9;
        gSpecialBoardEquipment[12][4].HeadModel = 16;
        gSpecialBoardEquipment[12][5].SuitTexture = 5;
        gSpecialBoardEquipment[12][5].HeadTexture = 13;
        gSpecialBoardEquipment[12][5].BodyModel = 9;
        gSpecialBoardEquipment[12][5].HeadModel = 17;
        gSpecialBoardEquipment[12][6].SuitTexture = 6;
        gSpecialBoardEquipment[12][6].HeadTexture = 14;
        gSpecialBoardEquipment[12][6].BodyModel = 9;
        gSpecialBoardEquipment[12][6].HeadModel = 18;
        gSpecialBoardEquipment[12][7].SuitTexture = 7;
        gSpecialBoardEquipment[12][7].HeadTexture = 15;
        gSpecialBoardEquipment[12][7].BodyModel = 9;
        gSpecialBoardEquipment[12][7].HeadModel = 19;
        gSpecialBoardEquipment[13][0].SuitTexture = 0;
        gSpecialBoardEquipment[13][0].HeadTexture = 8;
        gSpecialBoardEquipment[13][0].BodyModel = 9;
        gSpecialBoardEquipment[13][0].HeadModel = 18;
        gSpecialBoardEquipment[13][1].SuitTexture = 1;
        gSpecialBoardEquipment[13][1].HeadTexture = 9;
        gSpecialBoardEquipment[13][1].BodyModel = 9;
        gSpecialBoardEquipment[13][1].HeadModel = 16;
        gSpecialBoardEquipment[13][2].SuitTexture = 2;
        gSpecialBoardEquipment[13][2].HeadTexture = 10;
        gSpecialBoardEquipment[13][2].BodyModel = 9;
        gSpecialBoardEquipment[13][2].HeadModel = 18;
        gSpecialBoardEquipment[13][3].SuitTexture = 3;
        gSpecialBoardEquipment[13][3].HeadTexture = 11;
        gSpecialBoardEquipment[13][3].BodyModel = 9;
        gSpecialBoardEquipment[13][3].HeadModel = 16;
        gSpecialBoardEquipment[13][4].SuitTexture = 4;
        gSpecialBoardEquipment[13][4].HeadTexture = 12;
        gSpecialBoardEquipment[13][4].BodyModel = 9;
        gSpecialBoardEquipment[13][4].HeadModel = 16;
        gSpecialBoardEquipment[13][5].SuitTexture = 5;
        gSpecialBoardEquipment[13][5].HeadTexture = 13;
        gSpecialBoardEquipment[13][5].BodyModel = 9;
        gSpecialBoardEquipment[13][5].HeadModel = 17;
        gSpecialBoardEquipment[13][6].SuitTexture = 6;
        gSpecialBoardEquipment[13][6].HeadTexture = 14;
        gSpecialBoardEquipment[13][6].BodyModel = 9;
        gSpecialBoardEquipment[13][6].HeadModel = 18;
        gSpecialBoardEquipment[13][7].SuitTexture = 7;
        gSpecialBoardEquipment[13][7].HeadTexture = 15;
        gSpecialBoardEquipment[13][7].BodyModel = 9;
        gSpecialBoardEquipment[13][7].HeadModel = 19;
        gSpecialBoardEquipment[14][0].SuitTexture = 0;
        gSpecialBoardEquipment[14][0].HeadTexture = 8;
        gSpecialBoardEquipment[14][0].BodyModel = 9;
        gSpecialBoardEquipment[14][0].HeadModel = 18;
        gSpecialBoardEquipment[14][1].SuitTexture = 1;
        gSpecialBoardEquipment[14][1].HeadTexture = 9;
        gSpecialBoardEquipment[14][1].BodyModel = 9;
        gSpecialBoardEquipment[14][1].HeadModel = 16;
        gSpecialBoardEquipment[14][2].SuitTexture = 2;
        gSpecialBoardEquipment[14][2].HeadTexture = 10;
        gSpecialBoardEquipment[14][2].BodyModel = 9;
        gSpecialBoardEquipment[14][2].HeadModel = 18;
        gSpecialBoardEquipment[14][3].SuitTexture = 3;
        gSpecialBoardEquipment[14][3].HeadTexture = 11;
        gSpecialBoardEquipment[14][3].BodyModel = 9;
        gSpecialBoardEquipment[14][3].HeadModel = 16;
        gSpecialBoardEquipment[14][4].SuitTexture = 4;
        gSpecialBoardEquipment[14][4].HeadTexture = 12;
        gSpecialBoardEquipment[14][4].BodyModel = 9;
        gSpecialBoardEquipment[14][4].HeadModel = 16;
        gSpecialBoardEquipment[14][5].SuitTexture = 5;
        gSpecialBoardEquipment[14][5].HeadTexture = 13;
        gSpecialBoardEquipment[14][5].BodyModel = 9;
        gSpecialBoardEquipment[14][5].HeadModel = 17;
        gSpecialBoardEquipment[14][6].SuitTexture = 6;
        gSpecialBoardEquipment[14][6].HeadTexture = 14;
        gSpecialBoardEquipment[14][6].BodyModel = 9;
        gSpecialBoardEquipment[14][6].HeadModel = 18;
        gSpecialBoardEquipment[14][7].SuitTexture = 7;
        gSpecialBoardEquipment[14][7].HeadTexture = 15;
        gSpecialBoardEquipment[14][7].BodyModel = 9;
        gSpecialBoardEquipment[14][7].HeadModel = 19;
        gSpecialBoardEquipment[15][0].SuitTexture = 0;
        gSpecialBoardEquipment[15][0].HeadTexture = 8;
        gSpecialBoardEquipment[15][0].BodyModel = 10;
        gSpecialBoardEquipment[15][0].HeadModel = 26;
        gSpecialBoardEquipment[15][1].SuitTexture = 1;
        gSpecialBoardEquipment[15][1].HeadTexture = 9;
        gSpecialBoardEquipment[15][1].BodyModel = 10;
        gSpecialBoardEquipment[15][1].HeadModel = 24;
        gSpecialBoardEquipment[15][2].SuitTexture = 2;
        gSpecialBoardEquipment[15][2].HeadTexture = 10;
        gSpecialBoardEquipment[15][2].BodyModel = 10;
        gSpecialBoardEquipment[15][2].HeadModel = 26;
        gSpecialBoardEquipment[15][3].SuitTexture = 3;
        gSpecialBoardEquipment[15][3].HeadTexture = 11;
        gSpecialBoardEquipment[15][3].BodyModel = 10;
        gSpecialBoardEquipment[15][3].HeadModel = 24;
        gSpecialBoardEquipment[15][4].SuitTexture = 4;
        gSpecialBoardEquipment[15][4].HeadTexture = 12;
        gSpecialBoardEquipment[15][4].BodyModel = 10;
        gSpecialBoardEquipment[15][4].HeadModel = 24;
        gSpecialBoardEquipment[15][5].SuitTexture = 5;
        gSpecialBoardEquipment[15][5].HeadTexture = 13;
        gSpecialBoardEquipment[15][5].BodyModel = 10;
        gSpecialBoardEquipment[15][5].HeadModel = 25;
        gSpecialBoardEquipment[15][6].SuitTexture = 6;
        gSpecialBoardEquipment[15][6].HeadTexture = 14;
        gSpecialBoardEquipment[15][6].BodyModel = 10;
        gSpecialBoardEquipment[15][6].HeadModel = 26;
        gSpecialBoardEquipment[15][7].SuitTexture = 7;
        gSpecialBoardEquipment[15][7].HeadTexture = 15;
        gSpecialBoardEquipment[15][7].BodyModel = 10;
        gSpecialBoardEquipment[15][7].HeadModel = 27;
        gSpecialBoardEquipment[16][0].SuitTexture = 0;
        gSpecialBoardEquipment[16][0].HeadTexture = 8;
        gSpecialBoardEquipment[16][0].BodyModel = 10;
        gSpecialBoardEquipment[16][0].HeadModel = 26;
        gSpecialBoardEquipment[16][1].SuitTexture = 1;
        gSpecialBoardEquipment[16][1].HeadTexture = 9;
        gSpecialBoardEquipment[16][1].BodyModel = 10;
        gSpecialBoardEquipment[16][1].HeadModel = 24;
        gSpecialBoardEquipment[16][2].SuitTexture = 2;
        gSpecialBoardEquipment[16][2].HeadTexture = 10;
        gSpecialBoardEquipment[16][2].BodyModel = 10;
        gSpecialBoardEquipment[16][2].HeadModel = 26;
        gSpecialBoardEquipment[16][3].SuitTexture = 3;
        gSpecialBoardEquipment[16][3].HeadTexture = 11;
        gSpecialBoardEquipment[16][3].BodyModel = 10;
        gSpecialBoardEquipment[16][3].HeadModel = 24;
        gSpecialBoardEquipment[16][4].SuitTexture = 4;
        gSpecialBoardEquipment[16][4].HeadTexture = 12;
        gSpecialBoardEquipment[16][4].BodyModel = 10;
        gSpecialBoardEquipment[16][4].HeadModel = 24;
        gSpecialBoardEquipment[16][5].SuitTexture = 5;
        gSpecialBoardEquipment[16][5].HeadTexture = 13;
        gSpecialBoardEquipment[16][5].BodyModel = 10;
        gSpecialBoardEquipment[16][5].HeadModel = 25;
        gSpecialBoardEquipment[16][6].SuitTexture = 6;
        gSpecialBoardEquipment[16][6].HeadTexture = 14;
        gSpecialBoardEquipment[16][6].BodyModel = 10;
        gSpecialBoardEquipment[16][6].HeadModel = 26;
        gSpecialBoardEquipment[16][7].SuitTexture = 7;
        gSpecialBoardEquipment[16][7].HeadTexture = 15;
        gSpecialBoardEquipment[16][7].BodyModel = 10;
        gSpecialBoardEquipment[16][7].HeadModel = 27;
        gSpecialBoardEquipment[17][0].SuitTexture = 0;
        gSpecialBoardEquipment[17][0].HeadTexture = 8;
        gSpecialBoardEquipment[17][0].BodyModel = 10;
        gSpecialBoardEquipment[17][0].HeadModel = 26;
        gSpecialBoardEquipment[17][1].SuitTexture = 1;
        gSpecialBoardEquipment[17][1].HeadTexture = 9;
        gSpecialBoardEquipment[17][1].BodyModel = 10;
        gSpecialBoardEquipment[17][1].HeadModel = 24;
        gSpecialBoardEquipment[17][2].SuitTexture = 2;
        gSpecialBoardEquipment[17][2].HeadTexture = 10;
        gSpecialBoardEquipment[17][2].BodyModel = 10;
        gSpecialBoardEquipment[17][2].HeadModel = 26;
        gSpecialBoardEquipment[17][3].SuitTexture = 3;
        gSpecialBoardEquipment[17][3].HeadTexture = 11;
        gSpecialBoardEquipment[17][3].BodyModel = 10;
        gSpecialBoardEquipment[17][3].HeadModel = 24;
        gSpecialBoardEquipment[17][4].SuitTexture = 4;
        gSpecialBoardEquipment[17][4].HeadTexture = 12;
        gSpecialBoardEquipment[17][4].BodyModel = 10;
        gSpecialBoardEquipment[17][4].HeadModel = 24;
        gSpecialBoardEquipment[17][5].SuitTexture = 5;
        gSpecialBoardEquipment[17][5].HeadTexture = 13;
        gSpecialBoardEquipment[17][5].BodyModel = 10;
        gSpecialBoardEquipment[17][5].HeadModel = 25;
        gSpecialBoardEquipment[17][6].SuitTexture = 6;
        gSpecialBoardEquipment[17][6].HeadTexture = 14;
        gSpecialBoardEquipment[17][6].BodyModel = 10;
        gSpecialBoardEquipment[17][6].HeadModel = 26;
        gSpecialBoardEquipment[17][7].SuitTexture = 7;
        gSpecialBoardEquipment[17][7].HeadTexture = 15;
        gSpecialBoardEquipment[17][7].BodyModel = 10;
        gSpecialBoardEquipment[17][7].HeadModel = 27;
        gSpecialBoardEquipment[18][0].SuitTexture = 8;
        gSpecialBoardEquipment[18][0].HeadTexture = 16;
        gSpecialBoardEquipment[18][0].BodyModel = 11;
        gSpecialBoardEquipment[18][0].HeadModel = 22;
        gSpecialBoardEquipment[18][1].SuitTexture = 9;
        gSpecialBoardEquipment[18][1].HeadTexture = 17;
        gSpecialBoardEquipment[18][1].BodyModel = 11;
        gSpecialBoardEquipment[18][1].HeadModel = 20;
        gSpecialBoardEquipment[18][2].SuitTexture = 10;
        gSpecialBoardEquipment[18][2].HeadTexture = 18;
        gSpecialBoardEquipment[18][2].BodyModel = 11;
        gSpecialBoardEquipment[18][2].HeadModel = 22;
        gSpecialBoardEquipment[18][3].SuitTexture = 11;
        gSpecialBoardEquipment[18][3].HeadTexture = 19;
        gSpecialBoardEquipment[18][3].BodyModel = 11;
        gSpecialBoardEquipment[18][3].HeadModel = 20;
        gSpecialBoardEquipment[18][4].SuitTexture = 12;
        gSpecialBoardEquipment[18][4].HeadTexture = 20;
        gSpecialBoardEquipment[18][4].BodyModel = 11;
        gSpecialBoardEquipment[18][4].HeadModel = 20;
        gSpecialBoardEquipment[18][5].SuitTexture = 13;
        gSpecialBoardEquipment[18][5].HeadTexture = 21;
        gSpecialBoardEquipment[18][5].BodyModel = 11;
        gSpecialBoardEquipment[18][5].HeadModel = 21;
        gSpecialBoardEquipment[18][6].SuitTexture = 14;
        gSpecialBoardEquipment[18][6].HeadTexture = 22;
        gSpecialBoardEquipment[18][6].BodyModel = 11;
        gSpecialBoardEquipment[18][6].HeadModel = 22;
        gSpecialBoardEquipment[18][7].SuitTexture = 15;
        gSpecialBoardEquipment[18][7].HeadTexture = 23;
        gSpecialBoardEquipment[18][7].BodyModel = 11;
        gSpecialBoardEquipment[18][7].HeadModel = 23;
        gSpecialBoardEquipment[19][0].SuitTexture = 8;
        gSpecialBoardEquipment[19][0].HeadTexture = 16;
        gSpecialBoardEquipment[19][0].BodyModel = 11;
        gSpecialBoardEquipment[19][0].HeadModel = 22;
        gSpecialBoardEquipment[19][1].SuitTexture = 9;
        gSpecialBoardEquipment[19][1].HeadTexture = 17;
        gSpecialBoardEquipment[19][1].BodyModel = 11;
        gSpecialBoardEquipment[19][1].HeadModel = 20;
        gSpecialBoardEquipment[19][2].SuitTexture = 10;
        gSpecialBoardEquipment[19][2].HeadTexture = 18;
        gSpecialBoardEquipment[19][2].BodyModel = 11;
        gSpecialBoardEquipment[19][2].HeadModel = 22;
        gSpecialBoardEquipment[19][3].SuitTexture = 11;
        gSpecialBoardEquipment[19][3].HeadTexture = 19;
        gSpecialBoardEquipment[19][3].BodyModel = 11;
        gSpecialBoardEquipment[19][3].HeadModel = 20;
        gSpecialBoardEquipment[19][4].SuitTexture = 12;
        gSpecialBoardEquipment[19][4].HeadTexture = 20;
        gSpecialBoardEquipment[19][4].BodyModel = 11;
        gSpecialBoardEquipment[19][4].HeadModel = 20;
        gSpecialBoardEquipment[19][5].SuitTexture = 13;
        gSpecialBoardEquipment[19][5].HeadTexture = 21;
        gSpecialBoardEquipment[19][5].BodyModel = 11;
        gSpecialBoardEquipment[19][5].HeadModel = 21;
        gSpecialBoardEquipment[19][6].SuitTexture = 14;
        gSpecialBoardEquipment[19][6].HeadTexture = 22;
        gSpecialBoardEquipment[19][6].BodyModel = 11;
        gSpecialBoardEquipment[19][6].HeadModel = 22;
        gSpecialBoardEquipment[19][7].SuitTexture = 15;
        gSpecialBoardEquipment[19][7].HeadTexture = 23;
        gSpecialBoardEquipment[19][7].BodyModel = 11;
        gSpecialBoardEquipment[19][7].HeadModel = 23;
        gSpecialBoardEquipment[20][0].SuitTexture = 8;
        gSpecialBoardEquipment[20][0].HeadTexture = 16;
        gSpecialBoardEquipment[20][0].BodyModel = 12;
        gSpecialBoardEquipment[20][0].HeadModel = 22;
        gSpecialBoardEquipment[20][1].SuitTexture = 9;
        gSpecialBoardEquipment[20][1].HeadTexture = 17;
        gSpecialBoardEquipment[20][1].BodyModel = 12;
        gSpecialBoardEquipment[20][1].HeadModel = 20;
        gSpecialBoardEquipment[20][2].SuitTexture = 10;
        gSpecialBoardEquipment[20][2].HeadTexture = 18;
        gSpecialBoardEquipment[20][2].BodyModel = 12;
        gSpecialBoardEquipment[20][2].HeadModel = 22;
        gSpecialBoardEquipment[20][3].SuitTexture = 11;
        gSpecialBoardEquipment[20][3].HeadTexture = 19;
        gSpecialBoardEquipment[20][3].BodyModel = 12;
        gSpecialBoardEquipment[20][3].HeadModel = 20;
        gSpecialBoardEquipment[20][4].SuitTexture = 12;
        gSpecialBoardEquipment[20][4].HeadTexture = 20;
        gSpecialBoardEquipment[20][4].BodyModel = 12;
        gSpecialBoardEquipment[20][4].HeadModel = 20;
        gSpecialBoardEquipment[20][5].SuitTexture = 13;
        gSpecialBoardEquipment[20][5].HeadTexture = 21;
        gSpecialBoardEquipment[20][5].BodyModel = 12;
        gSpecialBoardEquipment[20][5].HeadModel = 21;
        gSpecialBoardEquipment[20][6].SuitTexture = 14;
        gSpecialBoardEquipment[20][6].HeadTexture = 22;
        gSpecialBoardEquipment[20][6].BodyModel = 12;
        gSpecialBoardEquipment[20][6].HeadModel = 22;
        gSpecialBoardEquipment[20][7].SuitTexture = 15;
        gSpecialBoardEquipment[20][7].HeadTexture = 23;
        gSpecialBoardEquipment[20][7].BodyModel = 12;
        gSpecialBoardEquipment[20][7].HeadModel = 23;
        gSpecialBoardEquipment[21][0].SuitTexture = 8;
        gSpecialBoardEquipment[21][0].HeadTexture = 16;
        gSpecialBoardEquipment[21][0].BodyModel = 12;
        gSpecialBoardEquipment[21][0].HeadModel = 22;
        gSpecialBoardEquipment[21][1].SuitTexture = 9;
        gSpecialBoardEquipment[21][1].HeadTexture = 17;
        gSpecialBoardEquipment[21][1].BodyModel = 12;
        gSpecialBoardEquipment[21][1].HeadModel = 20;
        gSpecialBoardEquipment[21][2].SuitTexture = 10;
        gSpecialBoardEquipment[21][2].HeadTexture = 18;
        gSpecialBoardEquipment[21][2].BodyModel = 12;
        gSpecialBoardEquipment[21][2].HeadModel = 22;
        gSpecialBoardEquipment[21][3].SuitTexture = 11;
        gSpecialBoardEquipment[21][3].HeadTexture = 19;
        gSpecialBoardEquipment[21][3].BodyModel = 12;
        gSpecialBoardEquipment[21][3].HeadModel = 20;
        gSpecialBoardEquipment[21][4].SuitTexture = 12;
        gSpecialBoardEquipment[21][4].HeadTexture = 20;
        gSpecialBoardEquipment[21][4].BodyModel = 12;
        gSpecialBoardEquipment[21][4].HeadModel = 20;
        gSpecialBoardEquipment[21][5].SuitTexture = 13;
        gSpecialBoardEquipment[21][5].HeadTexture = 21;
        gSpecialBoardEquipment[21][5].BodyModel = 12;
        gSpecialBoardEquipment[21][5].HeadModel = 21;
        gSpecialBoardEquipment[21][6].SuitTexture = 14;
        gSpecialBoardEquipment[21][6].HeadTexture = 22;
        gSpecialBoardEquipment[21][6].BodyModel = 12;
        gSpecialBoardEquipment[21][6].HeadModel = 22;
        gSpecialBoardEquipment[21][7].SuitTexture = 15;
        gSpecialBoardEquipment[21][7].HeadTexture = 23;
        gSpecialBoardEquipment[21][7].BodyModel = 12;
        gSpecialBoardEquipment[21][7].HeadModel = 23;
        gSpecialBoardEquipment[22][0].SuitTexture = 8;
        gSpecialBoardEquipment[22][0].HeadTexture = 16;
        gSpecialBoardEquipment[22][0].BodyModel = 12;
        gSpecialBoardEquipment[22][0].HeadModel = 22;
        gSpecialBoardEquipment[22][1].SuitTexture = 9;
        gSpecialBoardEquipment[22][1].HeadTexture = 17;
        gSpecialBoardEquipment[22][1].BodyModel = 12;
        gSpecialBoardEquipment[22][1].HeadModel = 20;
        gSpecialBoardEquipment[22][2].SuitTexture = 10;
        gSpecialBoardEquipment[22][2].HeadTexture = 18;
        gSpecialBoardEquipment[22][2].BodyModel = 12;
        gSpecialBoardEquipment[22][2].HeadModel = 22;
        gSpecialBoardEquipment[22][3].SuitTexture = 11;
        gSpecialBoardEquipment[22][3].HeadTexture = 19;
        gSpecialBoardEquipment[22][3].BodyModel = 12;
        gSpecialBoardEquipment[22][3].HeadModel = 20;
        gSpecialBoardEquipment[22][4].SuitTexture = 12;
        gSpecialBoardEquipment[22][4].HeadTexture = 20;
        gSpecialBoardEquipment[22][4].BodyModel = 12;
        gSpecialBoardEquipment[22][4].HeadModel = 20;
        gSpecialBoardEquipment[22][5].SuitTexture = 13;
        gSpecialBoardEquipment[22][5].HeadTexture = 21;
        gSpecialBoardEquipment[22][5].BodyModel = 12;
        gSpecialBoardEquipment[22][5].HeadModel = 21;
        gSpecialBoardEquipment[22][6].SuitTexture = 14;
        gSpecialBoardEquipment[22][6].HeadTexture = 22;
        gSpecialBoardEquipment[22][6].BodyModel = 12;
        gSpecialBoardEquipment[22][6].HeadModel = 22;
        gSpecialBoardEquipment[22][7].SuitTexture = 15;
        gSpecialBoardEquipment[22][7].HeadTexture = 23;
        gSpecialBoardEquipment[22][7].BodyModel = 12;
        gSpecialBoardEquipment[22][7].HeadModel = 23;
        gSpecialBoardEquipment[23][0].SuitTexture = 8;
        gSpecialBoardEquipment[23][0].HeadTexture = 16;
        gSpecialBoardEquipment[23][0].BodyModel = 13;
        gSpecialBoardEquipment[23][0].HeadModel = 22;
        gSpecialBoardEquipment[23][1].SuitTexture = 9;
        gSpecialBoardEquipment[23][1].HeadTexture = 17;
        gSpecialBoardEquipment[23][1].BodyModel = 13;
        gSpecialBoardEquipment[23][1].HeadModel = 20;
        gSpecialBoardEquipment[23][2].SuitTexture = 10;
        gSpecialBoardEquipment[23][2].HeadTexture = 18;
        gSpecialBoardEquipment[23][2].BodyModel = 13;
        gSpecialBoardEquipment[23][2].HeadModel = 22;
        gSpecialBoardEquipment[23][3].SuitTexture = 11;
        gSpecialBoardEquipment[23][3].HeadTexture = 19;
        gSpecialBoardEquipment[23][3].BodyModel = 13;
        gSpecialBoardEquipment[23][3].HeadModel = 20;
        gSpecialBoardEquipment[23][4].SuitTexture = 12;
        gSpecialBoardEquipment[23][4].HeadTexture = 20;
        gSpecialBoardEquipment[23][4].BodyModel = 13;
        gSpecialBoardEquipment[23][4].HeadModel = 20;
        gSpecialBoardEquipment[23][5].SuitTexture = 13;
        gSpecialBoardEquipment[23][5].HeadTexture = 21;
        gSpecialBoardEquipment[23][5].BodyModel = 13;
        gSpecialBoardEquipment[23][5].HeadModel = 21;
        gSpecialBoardEquipment[23][6].SuitTexture = 14;
        gSpecialBoardEquipment[23][6].HeadTexture = 22;
        gSpecialBoardEquipment[23][6].BodyModel = 13;
        gSpecialBoardEquipment[23][6].HeadModel = 22;
        gSpecialBoardEquipment[23][7].SuitTexture = 15;
        gSpecialBoardEquipment[23][7].HeadTexture = 23;
        gSpecialBoardEquipment[23][7].BodyModel = 13;
        gSpecialBoardEquipment[23][7].HeadModel = 23;
        gOutfitEquipment[0][0].SuitTexture = 16;
        gOutfitEquipment[0][0].HeadTexture = 0;
        gOutfitEquipment[0][0].BodyModel = 0;
        gOutfitEquipment[0][0].HeadModel = 0;
        gOutfitEquipment[0][1].SuitTexture = 17;
        gOutfitEquipment[0][1].HeadTexture = 0;
        gOutfitEquipment[0][1].BodyModel = 0;
        gOutfitEquipment[0][1].HeadModel = 0;
        gOutfitEquipment[0][2].SuitTexture = 18;
        gOutfitEquipment[0][2].HeadTexture = 0;
        gOutfitEquipment[0][2].BodyModel = 0;
        gOutfitEquipment[0][2].HeadModel = 0;
        gOutfitEquipment[0][3].SuitTexture = 19;
        gOutfitEquipment[0][3].HeadTexture = 0;
        gOutfitEquipment[0][3].BodyModel = 0;
        gOutfitEquipment[0][3].HeadModel = 0;
        gOutfitEquipment[1][0].SuitTexture = 20;
        gOutfitEquipment[1][0].HeadTexture = 1;
        gOutfitEquipment[1][0].BodyModel = 1;
        gOutfitEquipment[1][0].HeadModel = 1;
        gOutfitEquipment[1][1].SuitTexture = 21;
        gOutfitEquipment[1][1].HeadTexture = 1;
        gOutfitEquipment[1][1].BodyModel = 1;
        gOutfitEquipment[1][1].HeadModel = 1;
        gOutfitEquipment[1][2].SuitTexture = 22;
        gOutfitEquipment[1][2].HeadTexture = 1;
        gOutfitEquipment[1][2].BodyModel = 1;
        gOutfitEquipment[1][2].HeadModel = 1;
        gOutfitEquipment[1][3].SuitTexture = 23;
        gOutfitEquipment[1][3].HeadTexture = 1;
        gOutfitEquipment[1][3].BodyModel = 1;
        gOutfitEquipment[1][3].HeadModel = 1;
        gOutfitEquipment[2][0].SuitTexture = 24;
        gOutfitEquipment[2][0].HeadTexture = 2;
        gOutfitEquipment[2][0].BodyModel = 2;
        gOutfitEquipment[2][0].HeadModel = 2;
        gOutfitEquipment[2][1].SuitTexture = 25;
        gOutfitEquipment[2][1].HeadTexture = 2;
        gOutfitEquipment[2][1].BodyModel = 2;
        gOutfitEquipment[2][1].HeadModel = 2;
        gOutfitEquipment[2][2].SuitTexture = 26;
        gOutfitEquipment[2][2].HeadTexture = 2;
        gOutfitEquipment[2][2].BodyModel = 2;
        gOutfitEquipment[2][2].HeadModel = 2;
        gOutfitEquipment[2][3].SuitTexture = 27;
        gOutfitEquipment[2][3].HeadTexture = 2;
        gOutfitEquipment[2][3].BodyModel = 2;
        gOutfitEquipment[2][3].HeadModel = 2;
        gOutfitEquipment[3][0].SuitTexture = 28;
        gOutfitEquipment[3][0].HeadTexture = 3;
        gOutfitEquipment[3][0].BodyModel = 3;
        gOutfitEquipment[3][0].HeadModel = 3;
        gOutfitEquipment[3][1].SuitTexture = 29;
        gOutfitEquipment[3][1].HeadTexture = 3;
        gOutfitEquipment[3][1].BodyModel = 3;
        gOutfitEquipment[3][1].HeadModel = 3;
        gOutfitEquipment[3][2].SuitTexture = 30;
        gOutfitEquipment[3][2].HeadTexture = 3;
        gOutfitEquipment[3][2].BodyModel = 3;
        gOutfitEquipment[3][2].HeadModel = 3;
        gOutfitEquipment[3][3].SuitTexture = 31;
        gOutfitEquipment[3][3].HeadTexture = 3;
        gOutfitEquipment[3][3].BodyModel = 3;
        gOutfitEquipment[3][3].HeadModel = 3;
        gOutfitEquipment[4][0].SuitTexture = 32;
        gOutfitEquipment[4][0].HeadTexture = 4;
        gOutfitEquipment[4][0].BodyModel = 4;
        gOutfitEquipment[4][0].HeadModel = 4;
        gOutfitEquipment[4][1].SuitTexture = 33;
        gOutfitEquipment[4][1].HeadTexture = 4;
        gOutfitEquipment[4][1].BodyModel = 4;
        gOutfitEquipment[4][1].HeadModel = 4;
        gOutfitEquipment[4][2].SuitTexture = 34;
        gOutfitEquipment[4][2].HeadTexture = 4;
        gOutfitEquipment[4][2].BodyModel = 4;
        gOutfitEquipment[4][2].HeadModel = 4;
        gOutfitEquipment[4][3].SuitTexture = 35;
        gOutfitEquipment[4][3].HeadTexture = 4;
        gOutfitEquipment[4][3].BodyModel = 4;
        gOutfitEquipment[4][3].HeadModel = 4;
        gOutfitEquipment[5][0].SuitTexture = 36;
        gOutfitEquipment[5][0].HeadTexture = 5;
        gOutfitEquipment[5][0].BodyModel = 5;
        gOutfitEquipment[5][0].HeadModel = 5;
        gOutfitEquipment[5][1].SuitTexture = 37;
        gOutfitEquipment[5][1].HeadTexture = 5;
        gOutfitEquipment[5][1].BodyModel = 5;
        gOutfitEquipment[5][1].HeadModel = 5;
        gOutfitEquipment[5][2].SuitTexture = 38;
        gOutfitEquipment[5][2].HeadTexture = 5;
        gOutfitEquipment[5][2].BodyModel = 5;
        gOutfitEquipment[5][2].HeadModel = 5;
        gOutfitEquipment[5][3].SuitTexture = 39;
        gOutfitEquipment[5][3].HeadTexture = 5;
        gOutfitEquipment[5][3].BodyModel = 5;
        gOutfitEquipment[5][3].HeadModel = 5;
        gOutfitEquipment[6][0].SuitTexture = 40;
        gOutfitEquipment[6][0].HeadTexture = 6;
        gOutfitEquipment[6][0].BodyModel = 6;
        gOutfitEquipment[6][0].HeadModel = 6;
        gOutfitEquipment[6][1].SuitTexture = 41;
        gOutfitEquipment[6][1].HeadTexture = 6;
        gOutfitEquipment[6][1].BodyModel = 6;
        gOutfitEquipment[6][1].HeadModel = 6;
        gOutfitEquipment[6][2].SuitTexture = 42;
        gOutfitEquipment[6][2].HeadTexture = 6;
        gOutfitEquipment[6][2].BodyModel = 6;
        gOutfitEquipment[6][2].HeadModel = 6;
        gOutfitEquipment[6][3].SuitTexture = 43;
        gOutfitEquipment[6][3].HeadTexture = 6;
        gOutfitEquipment[6][3].BodyModel = 6;
        gOutfitEquipment[6][3].HeadModel = 6;
        gOutfitEquipment[7][0].SuitTexture = 44;
        gOutfitEquipment[7][0].HeadTexture = 7;
        gOutfitEquipment[7][0].BodyModel = 7;
        gOutfitEquipment[7][0].HeadModel = 7;
        gOutfitEquipment[7][1].SuitTexture = 45;
        gOutfitEquipment[7][1].HeadTexture = 7;
        gOutfitEquipment[7][1].BodyModel = 7;
        gOutfitEquipment[7][1].HeadModel = 7;
        gOutfitEquipment[7][2].SuitTexture = 46;
        gOutfitEquipment[7][2].HeadTexture = 7;
        gOutfitEquipment[7][2].BodyModel = 7;
        gOutfitEquipment[7][2].HeadModel = 7;
        gOutfitEquipment[7][3].SuitTexture = 47;
        gOutfitEquipment[7][3].HeadTexture = 7;
        gOutfitEquipment[7][3].BodyModel = 7;
        gOutfitEquipment[7][3].HeadModel = 7;
        gOutfitEquipment[8][0].SuitTexture = 48;
        gOutfitEquipment[8][0].HeadTexture = 24;
        gOutfitEquipment[8][0].BodyModel = 8;
        gOutfitEquipment[8][0].HeadModel = 18;
        gOutfitEquipment[9][0].SuitTexture = 49;
        gOutfitEquipment[9][0].HeadTexture = 25;
        gOutfitEquipment[9][0].BodyModel = 8;
        gOutfitEquipment[9][0].HeadModel = 17;
        gOutfitEquipment[10][0].SuitTexture = 50;
        gOutfitEquipment[10][0].HeadTexture = 26;
        gOutfitEquipment[10][0].BodyModel = 8;
        gOutfitEquipment[10][0].HeadModel = 17;
        gOutfitEquipment[11][0].SuitTexture = 51;
        gOutfitEquipment[11][0].HeadTexture = 27;
        gOutfitEquipment[11][0].BodyModel = 9;
        gOutfitEquipment[11][0].HeadModel = 30;
        gOutfitEquipment[12][0].SuitTexture = 52;
        gOutfitEquipment[12][0].HeadTexture = 28;
        gOutfitEquipment[12][0].BodyModel = 9;
        gOutfitEquipment[12][0].HeadModel = 30;
        gOutfitEquipment[13][0].SuitTexture = 53;
        gOutfitEquipment[13][0].HeadTexture = 29;
        gOutfitEquipment[13][0].BodyModel = 9;
        gOutfitEquipment[13][0].HeadModel = 18;
        gOutfitEquipment[14][0].SuitTexture = 54;
        gOutfitEquipment[14][0].HeadTexture = 30;
        gOutfitEquipment[14][0].BodyModel = 9;
        gOutfitEquipment[14][0].HeadModel = 30;
        gOutfitEquipment[15][0].SuitTexture = 55;
        gOutfitEquipment[15][0].HeadTexture = 31;
        gOutfitEquipment[15][0].BodyModel = 10;
        gOutfitEquipment[15][0].HeadModel = 33;
        gOutfitEquipment[16][0].SuitTexture = 56;
        gOutfitEquipment[16][0].HeadTexture = 32;
        gOutfitEquipment[16][0].BodyModel = 10;
        gOutfitEquipment[16][0].HeadModel = 26;
        gOutfitEquipment[17][0].SuitTexture = 57;
        gOutfitEquipment[17][0].HeadTexture = 33;
        gOutfitEquipment[17][0].BodyModel = 10;
        gOutfitEquipment[17][0].HeadModel = 33;
        gOutfitEquipment[18][0].SuitTexture = 58;
        gOutfitEquipment[18][0].HeadTexture = 34;
        gOutfitEquipment[18][0].BodyModel = 11;
        gOutfitEquipment[18][0].HeadModel = 29;
        gOutfitEquipment[19][0].SuitTexture = 59;
        gOutfitEquipment[19][0].HeadTexture = 35;
        gOutfitEquipment[19][0].BodyModel = 11;
        gOutfitEquipment[19][0].HeadModel = 22;
        gOutfitEquipment[20][0].SuitTexture = 60;
        gOutfitEquipment[20][0].HeadTexture = 36;
        gOutfitEquipment[20][0].BodyModel = 12;
        gOutfitEquipment[20][0].HeadModel = 29;
        gOutfitEquipment[21][0].SuitTexture = 61;
        gOutfitEquipment[21][0].HeadTexture = 37;
        gOutfitEquipment[21][0].BodyModel = 12;
        gOutfitEquipment[21][0].HeadModel = 21;
        gOutfitEquipment[22][0].SuitTexture = 62;
        gOutfitEquipment[22][0].HeadTexture = 38;
        gOutfitEquipment[22][0].BodyModel = 12;
        gOutfitEquipment[22][0].HeadModel = 28;
        gOutfitEquipment[23][0].SuitTexture = 63;
        gOutfitEquipment[23][0].HeadTexture = 39;
        gOutfitEquipment[23][0].BodyModel = 13;
        gOutfitEquipment[23][0].HeadModel = 29;
        gBoardTextures[0][0] = 0;
        gBoardTextures[0][1] = 1;
        gBoardTextures[0][2] = 2;
        gBoardTextures[0][3] = 3;
        gBoardTextures[0][4] = 4;
        gBoardTextures[0][5] = 5;
        gBoardTextures[0][6] = 6;
        gBoardTextures[0][7] = 7;
        gBoardTextures[0][8] = 8;
        gBoardTextures[0][9] = 9;
        gBoardTextures[0][10] = 10;
        gBoardTextures[1][0] = 11;
        gBoardTextures[1][1] = 12;
        gBoardTextures[1][2] = 13;
        gBoardTextures[1][3] = 14;
        gBoardTextures[1][4] = 15;
        gBoardTextures[1][5] = 16;
        gBoardTextures[1][6] = 17;
        gBoardTextures[1][7] = 18;
        gBoardTextures[1][8] = 19;
        gBoardTextures[1][9] = 20;
        gBoardTextures[1][10] = 21;
        gBoardTextures[2][0] = 22;
        gBoardTextures[2][1] = 23;
        gBoardTextures[2][2] = 24;
        gBoardTextures[2][3] = 25;
        gBoardTextures[2][4] = 26;
        gBoardTextures[2][5] = 27;
        gBoardTextures[2][6] = 28;
        gBoardTextures[2][7] = 29;
        gBoardTextures[2][8] = 30;
        gBoardTextures[2][9] = 31;
        gBoardTextures[2][10] = 32;
        gBoardTextures[3][0] = 33;
        gBoardTextures[3][1] = 34;
        gBoardTextures[3][2] = 35;
        gBoardTextures[3][3] = 36;
        gBoardTextures[3][4] = 37;
        gBoardTextures[3][5] = 38;
        gBoardTextures[3][6] = 39;
        gBoardTextures[3][7] = 40;
        gBoardTextures[3][8] = 41;
        gBoardTextures[3][9] = 42;
        gBoardTextures[3][10] = 43;
        gBoardTextures[4][0] = 44;
        gBoardTextures[4][1] = 45;
        gBoardTextures[4][2] = 46;
        gBoardTextures[4][3] = 47;
        gBoardTextures[4][4] = 48;
        gBoardTextures[4][5] = 49;
        gBoardTextures[4][6] = 50;
        gBoardTextures[4][7] = 51;
        gBoardTextures[4][8] = 52;
        gBoardTextures[4][9] = 53;
        gBoardTextures[4][10] = 54;
        gBoardTextures[5][0] = 55;
        gBoardTextures[5][1] = 56;
        gBoardTextures[5][2] = 57;
        gBoardTextures[5][3] = 58;
        gBoardTextures[5][4] = 59;
        gBoardTextures[5][5] = 60;
        gBoardTextures[5][6] = 61;
        gBoardTextures[5][7] = 62;
        gBoardTextures[5][8] = 63;
        gBoardTextures[5][9] = 64;
        gBoardTextures[5][10] = 65;
        gBoardTextures[6][0] = 66;
        gBoardTextures[6][1] = 67;
        gBoardTextures[6][2] = 68;
        gBoardTextures[6][3] = 69;
        gBoardTextures[6][4] = 70;
        gBoardTextures[6][5] = 71;
        gBoardTextures[6][6] = 72;
        gBoardTextures[6][7] = 73;
        gBoardTextures[6][8] = 74;
        gBoardTextures[6][9] = 75;
        gBoardTextures[6][10] = 76;
        gBoardTextures[7][0] = 77;
        gBoardTextures[7][1] = 78;
        gBoardTextures[7][2] = 79;
        gBoardTextures[7][3] = 80;
        gBoardTextures[7][4] = 81;
        gBoardTextures[7][5] = 82;
        gBoardTextures[7][6] = 83;
        gBoardTextures[7][7] = 84;
        gBoardTextures[7][8] = 85;
        gBoardTextures[7][9] = 86;
        gBoardTextures[7][10] = 87;
        gFillEquipment = 0;
        for (int i = 0; i < 8; i++) {
            gBoardsByName[i] = &kBoardDefs[i];
            gBoardsByThreshold[i] = &kBoardDefs[i];
        }
        qsort(gBoardsByName, 8, 4, reinterpret_cast<int (*)(const void*, const void*)>(compareByName));
        qsort(gBoardsByThreshold, 8, 4, reinterpret_cast<int (*)(const void*, const void*)>(compareByPoints));
    }
}
#endif

INCLUDE_ASM("main/riderstats", _$_13cRosterFiller);
#ifdef SKIP_ASM
cRosterFiller::~cRosterFiller()
{
}
#endif

INCLUDE_ASM("main/riderstats", isCircuitMode__9cGameData);
#ifdef SKIP_ASM
// Whether the race is one of the circuit. The special boards' equipment is worn only there.
bool cGameData::isCircuitMode()
{
    return gGameData.Roster.Mode == kGameModeCircuitRace || gGameData.Roster.Mode == kGameModeCircuitShowoff;
}
#endif

INCLUDE_ASM("main/riderstats", setupRacePlayer__9cGameDataP11tPlayerSlotP12tRosterEntry);
#ifdef SKIP_ASM
// Fills a roster entry for a player: the set-up of their rider, and the abilities with the points given to the stats
// and the boards' bonuses.
void cGameData::setupRacePlayer(tPlayerSlot* slot, tRosterEntry* player)
{
    ASSERT(slot);
    tRiderRecord* record = slot->Record;
    tRiderProgress* career = slot->Career;
    const tRiderDef* def = &gRiderRecords[record->Rider];
    int boardIndex = record->Board;
    ASSERT(boardIndex < 11);
    const tBoardInfo* boardInfo = &gBoardInfo[record->Rider].Boards[boardIndex];
    const tBoardDef* board = career->SpecialBoard != kSpecialBoardNone ? &kBoardDefs[career->SpecialBoard] : 0;
    libc__strcpy_newlib_(player->Name, slot->Name);
    player->RiderRecord = def->Rider;
    player->Height = def->Height;
    player->Weight = def->Weight;
    player->Scale = def->Scale;
    player->TrickSet = def->TrickSet;
    player->Speaker = def->Speaker;
    player->Unknown1E = record->Unknown04;
    player->Goofy = record->Stance;
    player->SpecialBoard = career->SpecialBoard;
    player->Rider = slot->Index;
    player->PadConfig = static_cast<tControllerSetup>(slot->PadConfig);
    player->BoardKind = static_cast<tBoardKind>(boardInfo->Kind);
    player->Unknown55 = -1;
    player->Unknown56 = -1;
    player->StartBoost = 0.0f;
    player->WalksWithoutBoard = static_cast<tBool>(gRidersWalk);
    player->Unknown64 = static_cast<tBool>(gUnusedRiderFlag);
    int equip = kSpecialBoardNone;
    if (isCircuitMode()) {
        equip = career->SpecialBoard;
    }
    player->SuitTextureId = static_cast<tRiderTexture>(getSuitTextureId(def->Rider, equip, record->Outfit));
    player->BodyModelId = static_cast<tRiderModel>(getBodyModelId(def->Rider, equip, record->Outfit));
    player->HeadTextureId = static_cast<tRiderTexture>(getHeadTextureId(def->Rider, equip, record->Outfit));
    player->HeadModelId = static_cast<tRiderModel>(getHeadModelId(def->Rider, equip, record->Outfit));
    player->BoardTextureId = static_cast<tRiderTexture>(getBoardTextureId(def->Rider, equip, record->Board));
    if (gCheatCharacterA || gCheatCharacterB) {
        int first = gCheatCharacterA;
        if (first && gCheatCharacterB && slot->Index == 1) {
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
    if (gCheatBoard) {
        player->BoardTextureId = static_cast<tRiderTexture>(0x70);
    }
    MEM_copy(player->Stats, def->Stats, 0x10);
    unsigned char averages[4];
    averageStats(averages, def->Stats);
    for (int i = 0; i < 4; i++) {
        float bonus = boardInfo->Bonuses[i] * 0.15f;
        if (board) {
            bonus += board->Bonuses[i] * 0.1f;
        }
        float extra;
        if (averages[i] == 100) {
            extra = 0.0f;
        } else {
            extra = static_cast<float>(career->ScaledStats[i] - averages[i]) / static_cast<float>(100 - averages[i]);
        }
        for (int j = 0; j < kStatAverages[i].Count; j++) {
            int k = kStatAverages[i].Abilities[j];
            float stat = def->Stats[k];
            int value;
            if (gMaxStats) {
                value = def->StatScale[i];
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

INCLUDE_ASM("main/riderstats", setupRacePlayer__9cGameDataP9tRiderDefPCcP12tRosterEntry);
#ifdef SKIP_ASM
// Fills a roster entry for a rider nobody plays. The second argument is the rider's tRivalProgress in the career of
// the player's, 0 outside the circuit.
void cGameData::setupRacePlayer(tRiderDef* def, const char* name, tRosterEntry* player)
{
    ASSERT(def);
    libc__strcpy_newlib_(player->Name, def->Name);
    player->RiderRecord = def->Rider;
    player->Unknown1E = def->Unknown1C;
    player->Height = def->Height;
    player->Weight = def->Weight;
    player->Goofy = def->Stance;
    player->BoardKind = def->BoardKind;
    player->TrickSet = def->TrickSet;
    player->Scale = def->Scale;
    player->Speaker = def->Speaker;
    if (name) {
        player->SpecialBoard = static_cast<tSpecialBoard>(*reinterpret_cast<const unsigned short*>(name));
    } else {
        player->SpecialBoard = kSpecialBoardNone;
    }
    player->StartBoost = 0.0f;
    player->WalksWithoutBoard = kFalse;
    player->Unknown64 = kFalse;
    player->Rider = -1;
    player->Unknown55 = -1;
    player->Unknown56 = -1;
    player->PadConfig = kControllerSetupNone;
    if (isCircuitMode() && player->SpecialBoard != kSpecialBoardNone) {
        const tRiderEquipment* equip = &gSpecialBoardEquipment[def->Rider][player->SpecialBoard];
        player->SuitTextureId = static_cast<tRiderTexture>(equip->SuitTexture);
        player->BodyModelId = static_cast<tRiderModel>(equip->BodyModel);
        player->HeadTextureId = static_cast<tRiderTexture>(equip->HeadTexture);
        player->HeadModelId = static_cast<tRiderModel>(equip->HeadModel);
        player->BoardTextureId = static_cast<tRiderTexture>(kSpecialBoardTextures[player->SpecialBoard]);
    } else {
        player->BoardTextureId = static_cast<tRiderTexture>(def->BoardTextureId);
        const tRiderEquipment* equip = &gOutfitEquipment[def->Rider][0];
        player->SuitTextureId = static_cast<tRiderTexture>(equip->SuitTexture);
        player->BodyModelId = static_cast<tRiderModel>(equip->BodyModel);
        player->HeadTextureId = static_cast<tRiderTexture>(equip->HeadTexture);
        player->HeadModelId = static_cast<tRiderModel>(equip->HeadModel);
    }
    MEM_copy(player->Stats, def->Stats, 0x10);
    if (name) {
        const tBoardDef* board = player->SpecialBoard != kSpecialBoardNone ? &kBoardDefs[player->SpecialBoard] : 0;
        unsigned char averages[4];
        averageStats(averages, def->Stats);
        for (int i = 0; i < 4; i++) {
            float bonus = 0.0f;
            if (board) {
                bonus += board->Bonuses[i] * 0.1f;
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
                int k = kStatAverages[i].Abilities[j];
                float stat = def->Stats[k];
                int value;
                if (gMaxStats) {
                    value = def->StatScale[i];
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
// The texture of a board: the special board's if there is one.
int cGameData::getBoardTextureId(int rider, int board, int value)
{
    if (board != kSpecialBoardNone) {
        return kSpecialBoardTextures[board];
    }
    ASSERT(rider < 8);
    ASSERT(value < 11);
    return gBoardTextures[rider][value];
}
#endif

INCLUDE_ASM("main/riderstats", getSuitTextureId__9cGameDataiii);
#ifdef SKIP_ASM
// The suit's texture for an outfit, or for a special board if there is one; the three functions after this give the
// rest.
int cGameData::getSuitTextureId(int rider, int board, int value)
{
    const tRiderEquipment* equip;
    if (board != kSpecialBoardNone) {
        equip = &gSpecialBoardEquipment[rider][board];
    } else {
        ASSERT(value < 4);
        equip = &gOutfitEquipment[rider][value];
    }
    return equip->SuitTexture;
}
#endif

INCLUDE_ASM("main/riderstats", getBodyModelId__9cGameDataiii);
#ifdef SKIP_ASM
// The body's model for a rider: a special board has its own suit, otherwise the outfit decides.
int cGameData::getBodyModelId(int rider, int board, int outfit)
{
    const tRiderEquipment* equip;
    if (board != kSpecialBoardNone) {
        equip = &gSpecialBoardEquipment[rider][board];
    } else {
        ASSERT(outfit < 4);
        equip = &gOutfitEquipment[rider][outfit];
    }
    return equip->BodyModel;
}
#endif

INCLUDE_ASM("main/riderstats", getHeadTextureId__9cGameDataiii);
#ifdef SKIP_ASM
// The head's texture, chosen the same way.
int cGameData::getHeadTextureId(int rider, int board, int outfit)
{
    const tRiderEquipment* equip;
    if (board != kSpecialBoardNone) {
        equip = &gSpecialBoardEquipment[rider][board];
    } else {
        ASSERT(outfit < 4);
        equip = &gOutfitEquipment[rider][outfit];
    }
    return equip->HeadTexture;
}
#endif

INCLUDE_ASM("main/riderstats", getHeadModelId__9cGameDataiii);
#ifdef SKIP_ASM
// The head's model, chosen the same way.
int cGameData::getHeadModelId(int rider, int board, int outfit)
{
    const tRiderEquipment* equip;
    if (board != kSpecialBoardNone) {
        equip = &gSpecialBoardEquipment[rider][board];
    } else {
        ASSERT(outfit < 4);
        equip = &gOutfitEquipment[rider][outfit];
    }
    return equip->HeadModel;
}
#endif

INCLUDE_ASM("main/riderstats", averageStats__9cGameDataPUcPCUc);
#ifdef SKIP_ASM
// The four shown stats, from the sixteen abilities.
void cGameData::averageStats(unsigned char* out, const unsigned char* values)
{
    for (int i = 0; i < 4; i++) {
        int sum = 0;
        int count = kStatAverages[i].Count;
        for (int j = 0; j < count; j++) {
            sum += values[kStatAverages[i].Abilities[j]];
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
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
tStatAbilities kStatAverages[4] = {
    { 2, { kAbility_Braking, kAbility_Edging, kNumAbilities } }, // kStat_Edging
    { 2, { kAbility_Acceleration, kAbility_Speed, kNumAbilities } }, // kStat_Speed
    { 2, { kAbility_Collision, kAbility_Landing, kNumAbilities } }, // kStat_Stability
    { 3, { kAbility_GrabSpeed, kAbility_Spin, kAbility_Trick } }, // kStat_Tricks
};

tBoardDef* gBoardsByThreshold[8] = { 0 };

tBoardDef* gBoardsByName[8] = { 0 };

int kSpecialBoardTextures[8] = { 88, 89, 90, 91, 92, 93, 94, 95 };
#endif
