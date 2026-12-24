// Descriptive file name (the real one isn't known): the table's defaults and the riders' equipment tables.
#include "common.h"
#ifdef SKIP_ASM
#include "main/gametable.h"
#include "bxassert.h"
#include "realmem.h"

extern tAIUnknownTable D_0027A598;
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
extern tUnknownAverage D_0027E808[4];
extern tUnknownEquip D_002C6788[][8];
extern tUnknownEquip D_002C7388[][4];
extern int D_002C7988[][11];
#endif

INCLUDE_ASM("_Unknown/tu_00157290", func_00157290__FPP13tUnknownNamedT0);
#ifdef SKIP_ASM
int func_00157290(tUnknownNamed** first, tUnknownNamed** second)
{
    return libc__strcmp((*first)->Name, (*second)->Name);
}
#endif

INCLUDE_ASM("_Unknown/tu_00157290", func_001572B8__FPP13tUnknownNamedT0);
#ifdef SKIP_ASM
int func_001572B8(tUnknownNamed** first, tUnknownNamed** second)
{
    return (*first)->Unknown8 - (*second)->Unknown8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157290", __14cUnknown1572D0);

INCLUDE_ASM("_Unknown/tu_00157290", _$_14cUnknown1572D0);
#ifdef SKIP_ASM
cUnknown1572D0::~cUnknown1572D0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00157290", func_001587F0__Fv);
#ifdef SKIP_ASM
bool func_001587F0()
{
    return D_0027A598.Roster.Mode == 4 || D_0027A598.Roster.Mode == 5;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157290", func_00158808__15tAIUnknownTableP10tRiderSlotP11tRacePlayer);

INCLUDE_ASM("_Unknown/tu_00157290", func_00158C78__15tAIUnknownTableP9tRiderDefPCcP11tRacePlayer);

INCLUDE_ASM("_Unknown/tu_00157290", func_00159028__15tAIUnknownTableiii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00159028(int rider, int board, int value)
{
    if (board != 8) {
        return D_0027E7E8[board];
    }
    ASSERT(rider < 8);
    ASSERT(value < 11);
    return D_002C7988[rider][value];
}
#endif

INCLUDE_ASM("_Unknown/tu_00157290", func_00159078__15tAIUnknownTableiii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00159078(int rider, int board, int value)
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

INCLUDE_ASM("_Unknown/tu_00157290", func_001590B8__15tAIUnknownTableiii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_001590B8(int rider, int board, int value)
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

INCLUDE_ASM("_Unknown/tu_00157290", func_001590F8__15tAIUnknownTableiii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_001590F8(int rider, int board, int value)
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

INCLUDE_ASM("_Unknown/tu_00157290", func_00159138__15tAIUnknownTableiii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00159138(int rider, int board, int value)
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

INCLUDE_ASM("_Unknown/tu_00157290", func_00159178__15tAIUnknownTablePUcPCi);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00159178(unsigned char* out, const int* values)
{
    for (int i = 0; i < 4; i++) {
        int sum = 0;
        int count = D_0027E808[i].Count;
        for (int j = 0; j < count; j++) {
            sum += reinterpret_cast<const unsigned char*>(values)[D_0027E808[i].Offsets[j]];
        }
        out[i] = sum / count;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157290", func_00159200__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_00159200(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
