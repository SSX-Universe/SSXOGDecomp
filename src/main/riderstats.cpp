// Descriptive file name (the real one isn't known): the table's defaults and the riders' equipment tables.
#include "common.h"
#ifdef SKIP_ASM
#include "main/gametable.h"
#include "bxassert.h"
#include "realmem.h"
#include "string.h"
#include "math/eamath.h"
#include "stdlib.h"

// What a rider wears: the files its model and textures are loaded from (descriptive names).
struct tRiderEquipment {
    /* 0x0 */ tSuitTexture SuitTexture;
    /* 0x4 */ tHeadTexture HeadTexture;
    /* 0x8 */ tBodyModel BodyModel;
    /* 0xC */ tHeadModel HeadModel;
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
static tBoardTexture gBoardTextures[8][11];
extern int gCheatCharacterA;
extern int gCheatCharacterB;
extern tBool gFillEquipment; // set until the tables are filled
extern tBoardDef* gBoardsByName[8];
int compareByName(tBoardDef** first, tBoardDef** second);
int compareByPoints(tBoardDef** first, tBoardDef** second);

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
// One entry of the tables. Written as a macro here; retail's code is one store for each number.
#define SET_EQUIPMENT(entry, suitTexture, headTexture, bodyModel, headModel)                                               \
    entry.SuitTexture = static_cast<tSuitTexture>(suitTexture);                                                            \
    entry.HeadTexture = static_cast<tHeadTexture>(headTexture);                                                            \
    entry.BodyModel = static_cast<tBodyModel>(bodyModel);                                                                  \
    entry.HeadModel = static_cast<tHeadModel>(headModel)
// A rider with one outfit. Its entry is written four times over, as if once for each outfit with the number of the
// outfit left at 0. The compiler drops the repeats, but it forgets the numbers it knows every 1,000 instructions, and
// where it does so in retail says that the repeats were there.
#define SET_ONLY_OUTFIT(entry, suitTexture, headTexture, bodyModel, headModel)                                             \
    SET_EQUIPMENT(entry, suitTexture, headTexture, bodyModel, headModel);                                                  \
    SET_EQUIPMENT(entry, suitTexture, headTexture, bodyModel, headModel);                                                  \
    SET_EQUIPMENT(entry, suitTexture, headTexture, bodyModel, headModel);                                                  \
    SET_EQUIPMENT(entry, suitTexture, headTexture, bodyModel, headModel)

// Fills the tables of the riders' equipment, once.
cRosterFiller::cRosterFiller()
{
    if (gFillEquipment) {
        gFillEquipment = kFalse;
        SET_EQUIPMENT(gSpecialBoardEquipment[0][0], 0, 0, 10, 8);
        SET_EQUIPMENT(gSpecialBoardEquipment[0][1], 1, 0, 10, 8);
        SET_EQUIPMENT(gSpecialBoardEquipment[0][2], 2, 0, 10, 8);
        SET_EQUIPMENT(gSpecialBoardEquipment[0][3], 3, 0, 10, 8);
        SET_EQUIPMENT(gSpecialBoardEquipment[0][4], 4, 0, 10, 8);
        SET_EQUIPMENT(gSpecialBoardEquipment[0][5], 5, 0, 10, 8);
        SET_EQUIPMENT(gSpecialBoardEquipment[0][6], 6, 0, 10, 8);
        SET_EQUIPMENT(gSpecialBoardEquipment[0][7], 7, 0, 10, 8);
        SET_EQUIPMENT(gSpecialBoardEquipment[1][0], 8, 1, 11, 9);
        SET_EQUIPMENT(gSpecialBoardEquipment[1][1], 9, 1, 11, 9);
        SET_EQUIPMENT(gSpecialBoardEquipment[1][2], 10, 1, 11, 9);
        SET_EQUIPMENT(gSpecialBoardEquipment[1][3], 11, 1, 11, 9);
        SET_EQUIPMENT(gSpecialBoardEquipment[1][4], 12, 1, 11, 9);
        SET_EQUIPMENT(gSpecialBoardEquipment[1][5], 13, 1, 11, 9);
        SET_EQUIPMENT(gSpecialBoardEquipment[1][6], 14, 1, 11, 9);
        SET_EQUIPMENT(gSpecialBoardEquipment[1][7], 15, 1, 11, 9);
        SET_EQUIPMENT(gSpecialBoardEquipment[2][0], 0, 2, 10, 10);
        SET_EQUIPMENT(gSpecialBoardEquipment[2][1], 1, 2, 10, 10);
        SET_EQUIPMENT(gSpecialBoardEquipment[2][2], 2, 2, 10, 10);
        SET_EQUIPMENT(gSpecialBoardEquipment[2][3], 3, 2, 10, 10);
        SET_EQUIPMENT(gSpecialBoardEquipment[2][4], 4, 2, 10, 10);
        SET_EQUIPMENT(gSpecialBoardEquipment[2][5], 5, 2, 10, 10);
        SET_EQUIPMENT(gSpecialBoardEquipment[2][6], 6, 2, 10, 10);
        SET_EQUIPMENT(gSpecialBoardEquipment[2][7], 7, 2, 10, 10);
        SET_EQUIPMENT(gSpecialBoardEquipment[3][0], 0, 3, 8, 11);
        SET_EQUIPMENT(gSpecialBoardEquipment[3][1], 1, 3, 8, 11);
        SET_EQUIPMENT(gSpecialBoardEquipment[3][2], 2, 3, 8, 11);
        SET_EQUIPMENT(gSpecialBoardEquipment[3][3], 3, 3, 8, 11);
        SET_EQUIPMENT(gSpecialBoardEquipment[3][4], 4, 3, 8, 11);
        SET_EQUIPMENT(gSpecialBoardEquipment[3][5], 5, 3, 8, 11);
        SET_EQUIPMENT(gSpecialBoardEquipment[3][6], 6, 3, 8, 11);
        SET_EQUIPMENT(gSpecialBoardEquipment[3][7], 7, 3, 8, 11);
        SET_EQUIPMENT(gSpecialBoardEquipment[4][0], 0, 4, 9, 12);
        SET_EQUIPMENT(gSpecialBoardEquipment[4][1], 1, 4, 9, 12);
        SET_EQUIPMENT(gSpecialBoardEquipment[4][2], 2, 4, 9, 12);
        SET_EQUIPMENT(gSpecialBoardEquipment[4][3], 3, 4, 9, 12);
        SET_EQUIPMENT(gSpecialBoardEquipment[4][4], 4, 4, 9, 12);
        SET_EQUIPMENT(gSpecialBoardEquipment[4][5], 5, 4, 9, 12);
        SET_EQUIPMENT(gSpecialBoardEquipment[4][6], 6, 4, 9, 12);
        SET_EQUIPMENT(gSpecialBoardEquipment[4][7], 7, 4, 9, 12);
        SET_EQUIPMENT(gSpecialBoardEquipment[5][0], 8, 5, 12, 13);
        SET_EQUIPMENT(gSpecialBoardEquipment[5][1], 9, 5, 12, 13);
        SET_EQUIPMENT(gSpecialBoardEquipment[5][2], 10, 5, 12, 13);
        SET_EQUIPMENT(gSpecialBoardEquipment[5][3], 11, 5, 12, 13);
        SET_EQUIPMENT(gSpecialBoardEquipment[5][4], 12, 5, 12, 13);
        SET_EQUIPMENT(gSpecialBoardEquipment[5][5], 13, 5, 12, 13);
        SET_EQUIPMENT(gSpecialBoardEquipment[5][6], 14, 5, 12, 13);
        SET_EQUIPMENT(gSpecialBoardEquipment[5][7], 15, 5, 12, 13);
        SET_EQUIPMENT(gSpecialBoardEquipment[6][0], 0, 6, 9, 14);
        SET_EQUIPMENT(gSpecialBoardEquipment[6][1], 1, 6, 9, 14);
        SET_EQUIPMENT(gSpecialBoardEquipment[6][2], 2, 6, 9, 14);
        SET_EQUIPMENT(gSpecialBoardEquipment[6][3], 3, 6, 9, 14);
        SET_EQUIPMENT(gSpecialBoardEquipment[6][4], 4, 6, 9, 14);
        SET_EQUIPMENT(gSpecialBoardEquipment[6][5], 5, 6, 9, 14);
        SET_EQUIPMENT(gSpecialBoardEquipment[6][6], 6, 6, 9, 14);
        SET_EQUIPMENT(gSpecialBoardEquipment[6][7], 7, 6, 9, 14);
        SET_EQUIPMENT(gSpecialBoardEquipment[7][0], 8, 7, 13, 15);
        SET_EQUIPMENT(gSpecialBoardEquipment[7][1], 9, 7, 13, 15);
        SET_EQUIPMENT(gSpecialBoardEquipment[7][2], 10, 7, 13, 15);
        SET_EQUIPMENT(gSpecialBoardEquipment[7][3], 11, 7, 13, 15);
        SET_EQUIPMENT(gSpecialBoardEquipment[7][4], 12, 7, 13, 15);
        SET_EQUIPMENT(gSpecialBoardEquipment[7][5], 13, 7, 13, 15);
        SET_EQUIPMENT(gSpecialBoardEquipment[7][6], 14, 7, 13, 15);
        SET_EQUIPMENT(gSpecialBoardEquipment[7][7], 15, 7, 13, 15);
        SET_EQUIPMENT(gSpecialBoardEquipment[8][0], 0, 8, 8, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[8][1], 1, 9, 8, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[8][2], 2, 10, 8, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[8][3], 3, 11, 8, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[8][4], 4, 12, 8, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[8][5], 5, 13, 8, 17);
        SET_EQUIPMENT(gSpecialBoardEquipment[8][6], 6, 14, 8, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[8][7], 7, 15, 8, 19);
        SET_EQUIPMENT(gSpecialBoardEquipment[9][0], 0, 8, 8, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[9][1], 1, 9, 8, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[9][2], 2, 10, 8, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[9][3], 3, 11, 8, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[9][4], 4, 12, 8, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[9][5], 5, 13, 8, 17);
        SET_EQUIPMENT(gSpecialBoardEquipment[9][6], 6, 14, 8, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[9][7], 7, 15, 8, 19);
        SET_EQUIPMENT(gSpecialBoardEquipment[10][0], 0, 8, 8, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[10][1], 1, 9, 8, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[10][2], 2, 10, 8, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[10][3], 3, 11, 8, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[10][4], 4, 12, 8, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[10][5], 5, 13, 8, 17);
        SET_EQUIPMENT(gSpecialBoardEquipment[10][6], 6, 14, 8, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[10][7], 7, 15, 8, 19);
        SET_EQUIPMENT(gSpecialBoardEquipment[11][0], 0, 8, 9, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[11][1], 1, 9, 9, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[11][2], 2, 10, 9, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[11][3], 3, 11, 9, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[11][4], 4, 12, 9, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[11][5], 5, 13, 9, 17);
        SET_EQUIPMENT(gSpecialBoardEquipment[11][6], 6, 14, 9, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[11][7], 7, 15, 9, 19);
        SET_EQUIPMENT(gSpecialBoardEquipment[12][0], 0, 8, 9, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[12][1], 1, 9, 9, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[12][2], 2, 10, 9, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[12][3], 3, 11, 9, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[12][4], 4, 12, 9, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[12][5], 5, 13, 9, 17);
        SET_EQUIPMENT(gSpecialBoardEquipment[12][6], 6, 14, 9, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[12][7], 7, 15, 9, 19);
        SET_EQUIPMENT(gSpecialBoardEquipment[13][0], 0, 8, 9, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[13][1], 1, 9, 9, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[13][2], 2, 10, 9, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[13][3], 3, 11, 9, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[13][4], 4, 12, 9, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[13][5], 5, 13, 9, 17);
        SET_EQUIPMENT(gSpecialBoardEquipment[13][6], 6, 14, 9, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[13][7], 7, 15, 9, 19);
        SET_EQUIPMENT(gSpecialBoardEquipment[14][0], 0, 8, 9, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[14][1], 1, 9, 9, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[14][2], 2, 10, 9, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[14][3], 3, 11, 9, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[14][4], 4, 12, 9, 16);
        SET_EQUIPMENT(gSpecialBoardEquipment[14][5], 5, 13, 9, 17);
        SET_EQUIPMENT(gSpecialBoardEquipment[14][6], 6, 14, 9, 18);
        SET_EQUIPMENT(gSpecialBoardEquipment[14][7], 7, 15, 9, 19);
        SET_EQUIPMENT(gSpecialBoardEquipment[15][0], 0, 8, 10, 26);
        SET_EQUIPMENT(gSpecialBoardEquipment[15][1], 1, 9, 10, 24);
        SET_EQUIPMENT(gSpecialBoardEquipment[15][2], 2, 10, 10, 26);
        SET_EQUIPMENT(gSpecialBoardEquipment[15][3], 3, 11, 10, 24);
        SET_EQUIPMENT(gSpecialBoardEquipment[15][4], 4, 12, 10, 24);
        SET_EQUIPMENT(gSpecialBoardEquipment[15][5], 5, 13, 10, 25);
        SET_EQUIPMENT(gSpecialBoardEquipment[15][6], 6, 14, 10, 26);
        SET_EQUIPMENT(gSpecialBoardEquipment[15][7], 7, 15, 10, 27);
        SET_EQUIPMENT(gSpecialBoardEquipment[16][0], 0, 8, 10, 26);
        SET_EQUIPMENT(gSpecialBoardEquipment[16][1], 1, 9, 10, 24);
        SET_EQUIPMENT(gSpecialBoardEquipment[16][2], 2, 10, 10, 26);
        SET_EQUIPMENT(gSpecialBoardEquipment[16][3], 3, 11, 10, 24);
        SET_EQUIPMENT(gSpecialBoardEquipment[16][4], 4, 12, 10, 24);
        SET_EQUIPMENT(gSpecialBoardEquipment[16][5], 5, 13, 10, 25);
        SET_EQUIPMENT(gSpecialBoardEquipment[16][6], 6, 14, 10, 26);
        SET_EQUIPMENT(gSpecialBoardEquipment[16][7], 7, 15, 10, 27);
        SET_EQUIPMENT(gSpecialBoardEquipment[17][0], 0, 8, 10, 26);
        SET_EQUIPMENT(gSpecialBoardEquipment[17][1], 1, 9, 10, 24);
        SET_EQUIPMENT(gSpecialBoardEquipment[17][2], 2, 10, 10, 26);
        SET_EQUIPMENT(gSpecialBoardEquipment[17][3], 3, 11, 10, 24);
        SET_EQUIPMENT(gSpecialBoardEquipment[17][4], 4, 12, 10, 24);
        SET_EQUIPMENT(gSpecialBoardEquipment[17][5], 5, 13, 10, 25);
        SET_EQUIPMENT(gSpecialBoardEquipment[17][6], 6, 14, 10, 26);
        SET_EQUIPMENT(gSpecialBoardEquipment[17][7], 7, 15, 10, 27);
        SET_EQUIPMENT(gSpecialBoardEquipment[18][0], 8, 16, 11, 22);
        SET_EQUIPMENT(gSpecialBoardEquipment[18][1], 9, 17, 11, 20);
        SET_EQUIPMENT(gSpecialBoardEquipment[18][2], 10, 18, 11, 22);
        SET_EQUIPMENT(gSpecialBoardEquipment[18][3], 11, 19, 11, 20);
        SET_EQUIPMENT(gSpecialBoardEquipment[18][4], 12, 20, 11, 20);
        SET_EQUIPMENT(gSpecialBoardEquipment[18][5], 13, 21, 11, 21);
        SET_EQUIPMENT(gSpecialBoardEquipment[18][6], 14, 22, 11, 22);
        SET_EQUIPMENT(gSpecialBoardEquipment[18][7], 15, 23, 11, 23);
        SET_EQUIPMENT(gSpecialBoardEquipment[19][0], 8, 16, 11, 22);
        SET_EQUIPMENT(gSpecialBoardEquipment[19][1], 9, 17, 11, 20);
        SET_EQUIPMENT(gSpecialBoardEquipment[19][2], 10, 18, 11, 22);
        SET_EQUIPMENT(gSpecialBoardEquipment[19][3], 11, 19, 11, 20);
        SET_EQUIPMENT(gSpecialBoardEquipment[19][4], 12, 20, 11, 20);
        SET_EQUIPMENT(gSpecialBoardEquipment[19][5], 13, 21, 11, 21);
        SET_EQUIPMENT(gSpecialBoardEquipment[19][6], 14, 22, 11, 22);
        SET_EQUIPMENT(gSpecialBoardEquipment[19][7], 15, 23, 11, 23);
        SET_EQUIPMENT(gSpecialBoardEquipment[20][0], 8, 16, 12, 22);
        SET_EQUIPMENT(gSpecialBoardEquipment[20][1], 9, 17, 12, 20);
        SET_EQUIPMENT(gSpecialBoardEquipment[20][2], 10, 18, 12, 22);
        SET_EQUIPMENT(gSpecialBoardEquipment[20][3], 11, 19, 12, 20);
        SET_EQUIPMENT(gSpecialBoardEquipment[20][4], 12, 20, 12, 20);
        SET_EQUIPMENT(gSpecialBoardEquipment[20][5], 13, 21, 12, 21);
        SET_EQUIPMENT(gSpecialBoardEquipment[20][6], 14, 22, 12, 22);
        SET_EQUIPMENT(gSpecialBoardEquipment[20][7], 15, 23, 12, 23);
        SET_EQUIPMENT(gSpecialBoardEquipment[21][0], 8, 16, 12, 22);
        SET_EQUIPMENT(gSpecialBoardEquipment[21][1], 9, 17, 12, 20);
        SET_EQUIPMENT(gSpecialBoardEquipment[21][2], 10, 18, 12, 22);
        SET_EQUIPMENT(gSpecialBoardEquipment[21][3], 11, 19, 12, 20);
        SET_EQUIPMENT(gSpecialBoardEquipment[21][4], 12, 20, 12, 20);
        SET_EQUIPMENT(gSpecialBoardEquipment[21][5], 13, 21, 12, 21);
        SET_EQUIPMENT(gSpecialBoardEquipment[21][6], 14, 22, 12, 22);
        SET_EQUIPMENT(gSpecialBoardEquipment[21][7], 15, 23, 12, 23);
        SET_EQUIPMENT(gSpecialBoardEquipment[22][0], 8, 16, 12, 22);
        SET_EQUIPMENT(gSpecialBoardEquipment[22][1], 9, 17, 12, 20);
        SET_EQUIPMENT(gSpecialBoardEquipment[22][2], 10, 18, 12, 22);
        SET_EQUIPMENT(gSpecialBoardEquipment[22][3], 11, 19, 12, 20);
        SET_EQUIPMENT(gSpecialBoardEquipment[22][4], 12, 20, 12, 20);
        SET_EQUIPMENT(gSpecialBoardEquipment[22][5], 13, 21, 12, 21);
        SET_EQUIPMENT(gSpecialBoardEquipment[22][6], 14, 22, 12, 22);
        SET_EQUIPMENT(gSpecialBoardEquipment[22][7], 15, 23, 12, 23);
        SET_EQUIPMENT(gSpecialBoardEquipment[23][0], 8, 16, 13, 22);
        SET_EQUIPMENT(gSpecialBoardEquipment[23][1], 9, 17, 13, 20);
        SET_EQUIPMENT(gSpecialBoardEquipment[23][2], 10, 18, 13, 22);
        SET_EQUIPMENT(gSpecialBoardEquipment[23][3], 11, 19, 13, 20);
        SET_EQUIPMENT(gSpecialBoardEquipment[23][4], 12, 20, 13, 20);
        SET_EQUIPMENT(gSpecialBoardEquipment[23][5], 13, 21, 13, 21);
        SET_EQUIPMENT(gSpecialBoardEquipment[23][6], 14, 22, 13, 22);
        SET_EQUIPMENT(gSpecialBoardEquipment[23][7], 15, 23, 13, 23);
        SET_EQUIPMENT(gOutfitEquipment[0][0], 16, 0, 0, 0);
        SET_EQUIPMENT(gOutfitEquipment[0][1], 17, 0, 0, 0);
        SET_EQUIPMENT(gOutfitEquipment[0][2], 18, 0, 0, 0);
        SET_EQUIPMENT(gOutfitEquipment[0][3], 19, 0, 0, 0);
        SET_EQUIPMENT(gOutfitEquipment[1][0], 20, 1, 1, 1);
        SET_EQUIPMENT(gOutfitEquipment[1][1], 21, 1, 1, 1);
        SET_EQUIPMENT(gOutfitEquipment[1][2], 22, 1, 1, 1);
        SET_EQUIPMENT(gOutfitEquipment[1][3], 23, 1, 1, 1);
        SET_EQUIPMENT(gOutfitEquipment[2][0], 24, 2, 2, 2);
        SET_EQUIPMENT(gOutfitEquipment[2][1], 25, 2, 2, 2);
        SET_EQUIPMENT(gOutfitEquipment[2][2], 26, 2, 2, 2);
        SET_EQUIPMENT(gOutfitEquipment[2][3], 27, 2, 2, 2);
        SET_EQUIPMENT(gOutfitEquipment[3][0], 28, 3, 3, 3);
        SET_EQUIPMENT(gOutfitEquipment[3][1], 29, 3, 3, 3);
        SET_EQUIPMENT(gOutfitEquipment[3][2], 30, 3, 3, 3);
        SET_EQUIPMENT(gOutfitEquipment[3][3], 31, 3, 3, 3);
        SET_EQUIPMENT(gOutfitEquipment[4][0], 32, 4, 4, 4);
        SET_EQUIPMENT(gOutfitEquipment[4][1], 33, 4, 4, 4);
        SET_EQUIPMENT(gOutfitEquipment[4][2], 34, 4, 4, 4);
        SET_EQUIPMENT(gOutfitEquipment[4][3], 35, 4, 4, 4);
        SET_EQUIPMENT(gOutfitEquipment[5][0], 36, 5, 5, 5);
        SET_EQUIPMENT(gOutfitEquipment[5][1], 37, 5, 5, 5);
        SET_EQUIPMENT(gOutfitEquipment[5][2], 38, 5, 5, 5);
        SET_EQUIPMENT(gOutfitEquipment[5][3], 39, 5, 5, 5);
        SET_EQUIPMENT(gOutfitEquipment[6][0], 40, 6, 6, 6);
        SET_EQUIPMENT(gOutfitEquipment[6][1], 41, 6, 6, 6);
        SET_EQUIPMENT(gOutfitEquipment[6][2], 42, 6, 6, 6);
        SET_EQUIPMENT(gOutfitEquipment[6][3], 43, 6, 6, 6);
        SET_EQUIPMENT(gOutfitEquipment[7][0], 44, 7, 7, 7);
        SET_EQUIPMENT(gOutfitEquipment[7][1], 45, 7, 7, 7);
        SET_EQUIPMENT(gOutfitEquipment[7][2], 46, 7, 7, 7);
        SET_EQUIPMENT(gOutfitEquipment[7][3], 47, 7, 7, 7);
        SET_ONLY_OUTFIT(gOutfitEquipment[8][0], 48, 24, 8, 18);
        SET_ONLY_OUTFIT(gOutfitEquipment[9][0], 49, 25, 8, 17);
        SET_ONLY_OUTFIT(gOutfitEquipment[10][0], 50, 26, 8, 17);
        SET_ONLY_OUTFIT(gOutfitEquipment[11][0], 51, 27, 9, 30);
        SET_ONLY_OUTFIT(gOutfitEquipment[12][0], 52, 28, 9, 30);
        SET_ONLY_OUTFIT(gOutfitEquipment[13][0], 53, 29, 9, 18);
        SET_ONLY_OUTFIT(gOutfitEquipment[14][0], 54, 30, 9, 30);
        SET_ONLY_OUTFIT(gOutfitEquipment[15][0], 55, 31, 10, 33);
        SET_ONLY_OUTFIT(gOutfitEquipment[16][0], 56, 32, 10, 26);
        SET_ONLY_OUTFIT(gOutfitEquipment[17][0], 57, 33, 10, 33);
        SET_ONLY_OUTFIT(gOutfitEquipment[18][0], 58, 34, 11, 29);
        SET_ONLY_OUTFIT(gOutfitEquipment[19][0], 59, 35, 11, 22);
        SET_ONLY_OUTFIT(gOutfitEquipment[20][0], 60, 36, 12, 29);
        SET_ONLY_OUTFIT(gOutfitEquipment[21][0], 61, 37, 12, 21);
        SET_ONLY_OUTFIT(gOutfitEquipment[22][0], 62, 38, 12, 28);
        SET_ONLY_OUTFIT(gOutfitEquipment[23][0], 63, 39, 13, 29);
        gBoardTextures[0][0] = static_cast<tBoardTexture>(0);
        gBoardTextures[0][1] = static_cast<tBoardTexture>(1);
        gBoardTextures[0][2] = static_cast<tBoardTexture>(2);
        gBoardTextures[0][3] = static_cast<tBoardTexture>(3);
        gBoardTextures[0][4] = static_cast<tBoardTexture>(4);
        gBoardTextures[0][5] = static_cast<tBoardTexture>(5);
        gBoardTextures[0][6] = static_cast<tBoardTexture>(6);
        gBoardTextures[0][7] = static_cast<tBoardTexture>(7);
        gBoardTextures[0][8] = static_cast<tBoardTexture>(8);
        gBoardTextures[0][9] = static_cast<tBoardTexture>(9);
        gBoardTextures[0][10] = static_cast<tBoardTexture>(10);
        gBoardTextures[1][0] = static_cast<tBoardTexture>(11);
        gBoardTextures[1][1] = static_cast<tBoardTexture>(12);
        gBoardTextures[1][2] = static_cast<tBoardTexture>(13);
        gBoardTextures[1][3] = static_cast<tBoardTexture>(14);
        gBoardTextures[1][4] = static_cast<tBoardTexture>(15);
        gBoardTextures[1][5] = static_cast<tBoardTexture>(16);
        gBoardTextures[1][6] = static_cast<tBoardTexture>(17);
        gBoardTextures[1][7] = static_cast<tBoardTexture>(18);
        gBoardTextures[1][8] = static_cast<tBoardTexture>(19);
        gBoardTextures[1][9] = static_cast<tBoardTexture>(20);
        gBoardTextures[1][10] = static_cast<tBoardTexture>(21);
        gBoardTextures[2][0] = static_cast<tBoardTexture>(22);
        gBoardTextures[2][1] = static_cast<tBoardTexture>(23);
        gBoardTextures[2][2] = static_cast<tBoardTexture>(24);
        gBoardTextures[2][3] = static_cast<tBoardTexture>(25);
        gBoardTextures[2][4] = static_cast<tBoardTexture>(26);
        gBoardTextures[2][5] = static_cast<tBoardTexture>(27);
        gBoardTextures[2][6] = static_cast<tBoardTexture>(28);
        gBoardTextures[2][7] = static_cast<tBoardTexture>(29);
        gBoardTextures[2][8] = static_cast<tBoardTexture>(30);
        gBoardTextures[2][9] = static_cast<tBoardTexture>(31);
        gBoardTextures[2][10] = static_cast<tBoardTexture>(32);
        gBoardTextures[3][0] = static_cast<tBoardTexture>(33);
        gBoardTextures[3][1] = static_cast<tBoardTexture>(34);
        gBoardTextures[3][2] = static_cast<tBoardTexture>(35);
        gBoardTextures[3][3] = static_cast<tBoardTexture>(36);
        gBoardTextures[3][4] = static_cast<tBoardTexture>(37);
        gBoardTextures[3][5] = static_cast<tBoardTexture>(38);
        gBoardTextures[3][6] = static_cast<tBoardTexture>(39);
        gBoardTextures[3][7] = static_cast<tBoardTexture>(40);
        gBoardTextures[3][8] = static_cast<tBoardTexture>(41);
        gBoardTextures[3][9] = static_cast<tBoardTexture>(42);
        gBoardTextures[3][10] = static_cast<tBoardTexture>(43);
        gBoardTextures[4][0] = static_cast<tBoardTexture>(44);
        gBoardTextures[4][1] = static_cast<tBoardTexture>(45);
        gBoardTextures[4][2] = static_cast<tBoardTexture>(46);
        gBoardTextures[4][3] = static_cast<tBoardTexture>(47);
        gBoardTextures[4][4] = static_cast<tBoardTexture>(48);
        gBoardTextures[4][5] = static_cast<tBoardTexture>(49);
        gBoardTextures[4][6] = static_cast<tBoardTexture>(50);
        gBoardTextures[4][7] = static_cast<tBoardTexture>(51);
        gBoardTextures[4][8] = static_cast<tBoardTexture>(52);
        gBoardTextures[4][9] = static_cast<tBoardTexture>(53);
        gBoardTextures[4][10] = static_cast<tBoardTexture>(54);
        gBoardTextures[5][0] = static_cast<tBoardTexture>(55);
        gBoardTextures[5][1] = static_cast<tBoardTexture>(56);
        gBoardTextures[5][2] = static_cast<tBoardTexture>(57);
        gBoardTextures[5][3] = static_cast<tBoardTexture>(58);
        gBoardTextures[5][4] = static_cast<tBoardTexture>(59);
        gBoardTextures[5][5] = static_cast<tBoardTexture>(60);
        gBoardTextures[5][6] = static_cast<tBoardTexture>(61);
        gBoardTextures[5][7] = static_cast<tBoardTexture>(62);
        gBoardTextures[5][8] = static_cast<tBoardTexture>(63);
        gBoardTextures[5][9] = static_cast<tBoardTexture>(64);
        gBoardTextures[5][10] = static_cast<tBoardTexture>(65);
        gBoardTextures[6][0] = static_cast<tBoardTexture>(66);
        gBoardTextures[6][1] = static_cast<tBoardTexture>(67);
        gBoardTextures[6][2] = static_cast<tBoardTexture>(68);
        gBoardTextures[6][3] = static_cast<tBoardTexture>(69);
        gBoardTextures[6][4] = static_cast<tBoardTexture>(70);
        gBoardTextures[6][5] = static_cast<tBoardTexture>(71);
        gBoardTextures[6][6] = static_cast<tBoardTexture>(72);
        gBoardTextures[6][7] = static_cast<tBoardTexture>(73);
        gBoardTextures[6][8] = static_cast<tBoardTexture>(74);
        gBoardTextures[6][9] = static_cast<tBoardTexture>(75);
        gBoardTextures[6][10] = static_cast<tBoardTexture>(76);
        gBoardTextures[7][0] = static_cast<tBoardTexture>(77);
        gBoardTextures[7][1] = static_cast<tBoardTexture>(78);
        gBoardTextures[7][2] = static_cast<tBoardTexture>(79);
        gBoardTextures[7][3] = static_cast<tBoardTexture>(80);
        gBoardTextures[7][4] = static_cast<tBoardTexture>(81);
        gBoardTextures[7][5] = static_cast<tBoardTexture>(82);
        gBoardTextures[7][6] = static_cast<tBoardTexture>(83);
        gBoardTextures[7][7] = static_cast<tBoardTexture>(84);
        gBoardTextures[7][8] = static_cast<tBoardTexture>(85);
        gBoardTextures[7][9] = static_cast<tBoardTexture>(86);
        gBoardTextures[7][10] = static_cast<tBoardTexture>(87);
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
    player->SuitTextureId = static_cast<tSuitTexture>(getSuitTextureId(def->Rider, equip, record->Outfit));
    player->BodyModelId = static_cast<tBodyModel>(getBodyModelId(def->Rider, equip, record->Outfit));
    player->HeadTextureId = static_cast<tHeadTexture>(getHeadTextureId(def->Rider, equip, record->Outfit));
    player->HeadModelId = static_cast<tHeadModel>(getHeadModelId(def->Rider, equip, record->Outfit));
    player->BoardTextureId = static_cast<tBoardTexture>(getBoardTextureId(def->Rider, equip, record->Board));
    if (gCheatCharacterA || gCheatCharacterB) {
        int first = gCheatCharacterA;
        if (first && gCheatCharacterB && slot->Index == 1) {
            first = 0;
        }
        if (first) {
            player->SuitTextureId = static_cast<tSuitTexture>(0x40);
            player->BodyModelId = static_cast<tBodyModel>(0xE);
            player->HeadTextureId = static_cast<tHeadTexture>(0x28);
            player->HeadModelId = static_cast<tHeadModel>(0x22);
            player->BoardTextureId = static_cast<tBoardTexture>(0x71);
        } else {
            player->SuitTextureId = static_cast<tSuitTexture>(0x41);
            player->BodyModelId = static_cast<tBodyModel>(0xF);
            player->HeadTextureId = static_cast<tHeadTexture>(0x29);
            player->HeadModelId = static_cast<tHeadModel>(0x23);
            player->BoardTextureId = static_cast<tBoardTexture>(0x72);
        }
    }
    if (gCheatBoard) {
        player->BoardTextureId = static_cast<tBoardTexture>(0x70);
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
        player->SuitTextureId = equip->SuitTexture;
        player->BodyModelId = equip->BodyModel;
        player->HeadTextureId = equip->HeadTexture;
        player->HeadModelId = equip->HeadModel;
        player->BoardTextureId = static_cast<tBoardTexture>(kSpecialBoardTextures[player->SpecialBoard]);
    } else {
        player->BoardTextureId = static_cast<tBoardTexture>(def->BoardTextureId);
        const tRiderEquipment* equip = &gOutfitEquipment[def->Rider][0];
        player->SuitTextureId = equip->SuitTexture;
        player->BodyModelId = equip->BodyModel;
        player->HeadTextureId = equip->HeadTexture;
        player->HeadModelId = equip->HeadModel;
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
