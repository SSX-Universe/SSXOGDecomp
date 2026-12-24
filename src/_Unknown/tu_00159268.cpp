// Descriptive file name (the real one isn't known): the race and heat setup, the object at 0x1648 of the table
// (SSX Tricky's tAIUnknown320C).
#include "common.h"
#ifdef SKIP_ASM
#include "main/gametable.h"
#include "bxassert.h"
#include "bx/bxutil.h"
#include "ssort.h"

// The part of the table from 0x1278 (D_0027B810): the race being set up.
struct tRace {
    /* 0x000 */ int NumPlayers;
    /* 0x004 */ tRacePlayer Players[6];
    /* 0x274 */ int Track;
    /* 0x278 */ int Mode;
    /* 0x27C */ int Unknown27C;
    /* 0x280 */ int Unknown280;
    /* 0x284 */ int Unknown284;
};

// The members of tAIUnknown320C, as it uses them (main/gametable.h declares it as a block).
struct tRaceSetup {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int* Options; // the table's 0x4
    /* 0x08 */ tRace* Race;
    /* 0x0C */ int* Results; // the table's 0x1674
    /* 0x10 */ tRiderSlot* Slot;
    /* 0x14 */ int Heat;
    /* 0x18 */ float Unknown18;
};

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

extern tAIUnknownTable D_0027A598;
extern tHeatDef D_0027E888[6];
extern tHeatDef D_0027E918[6];
extern int D_002C4690;
extern tRace D_0027B810;

int func_00154078(tAIUnknownTable* table) asm("func_00154078");

extern tUnknownKey D_0027EC00[][6];
void func_0015A6B0(tAIUnknown320C* self);
int func_0015A498(tAIUnknown320C* self);
void func_0015A5A0(tAIUnknown320C* self);
void func_0015A6A8(tAIUnknown320C* self);
unsigned int func_0015A570(tAIUnknown320C* self, unsigned int heat);
int func_0015A390(tAIUnknown320C* self, int player, int rider);

#define SETUP reinterpret_cast<tRaceSetup*>(this)
#endif

INCLUDE_ASM("_Unknown/tu_00159268", func_00159268__Fi);
#ifdef SKIP_ASM
// 46.1%: retail copies the argument to $a1 and keeps a second constant live; ours does not
int func_00159268(int level)
{
    int result = 4;
    if (level >= 2) {
        result = level > 3 ? 6 : 5;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00159268", func_00159298__FiPi);
#ifdef SKIP_ASM
tHeatDef* func_00159298(int track, int* index)
{
    for (*index = 0; *index < 6; (*index)++) {
        if (D_0027E888[*index].Track == track) {
            return &D_0027E888[*index];
        }
    }
    return &D_0027E888[5];
}
#endif

INCLUDE_ASM("_Unknown/tu_00159268", func_001592E0__FiPi);
#ifdef SKIP_ASM
tHeatDef* func_001592E0(int track, int* index)
{
    for (*index = 0; *index < 6; (*index)++) {
        if (D_0027E918[*index].Track == track) {
            return &D_0027E918[*index];
        }
    }
    return &D_0027E918[5];
}
#endif

INCLUDE_ASM("_Unknown/tu_00159268", func_00159328__Fii);
#ifdef SKIP_ASM
int func_00159328(int value, int track)
{
    int index;
    tHeatDef* heat = func_001592E0(track, &index);
    for (int i = 0; i < 3; i++) {
        if (value >= heat->Thresholds[i]) {
            return i;
        }
    }
    return 3;
}
#endif

INCLUDE_ASM("_Unknown/tu_00159268", func_00159388__Fi);
#ifdef SKIP_ASM
int func_00159388(int value)
{
    int result = 3;
    if (value <= 2) {
        result = value;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00159268", func_001593A0__FPC11tUnknownKeyT0);
#ifdef SKIP_ASM
int func_001593A0(const tUnknownKey* first, const tUnknownKey* second)
{
    return first->Unknown4 - second->Unknown4;
}
#endif

INCLUDE_ASM("_Unknown/tu_00159268", __14tAIUnknown320C);
#ifdef SKIP_ASM
tAIUnknown320C::tAIUnknown320C()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00159268", _$_14tAIUnknown320C);
#ifdef SKIP_ASM
tAIUnknown320C::~tAIUnknown320C()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00159268", func_001593E0__14tAIUnknown320CP10tRiderSlot);
#ifdef SKIP_ASM
// 89.8%: retail adds the offsets to the table's address; ours folds the first into the address
void tAIUnknown320C::func_001593E0(tRiderSlot* slot)
{
    SETUP->Slot = slot;
    SETUP->Heat = 0;
    tAIUnknownTable* table = &D_0027A598;
    SETUP->Options = &table->Unknown0004;
    SETUP->Race = reinterpret_cast<tRace*>(&table->NumPlayers);
    SETUP->Results = table->Unknown1674;
}
#endif

INCLUDE_ASM("_Unknown/tu_00159268", func_00159410__14tAIUnknown320C);
#ifdef SKIP_ASM
int tAIUnknown320C::func_00159410()
{
    int index;
    if (SETUP->Race->Mode == 4) {
        func_00159298(SETUP->Race->Track, &index);
        return index == 5;
    }
    if (SETUP->Race->Mode == 5) {
        func_001592E0(SETUP->Race->Track, &index);
        return index == 5;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00159268", func_00159470__14tAIUnknown320C);
#ifdef SKIP_ASM
int tAIUnknown320C::func_00159470()
{
    return D_002C4690;
}
#endif

INCLUDE_ASM("_Unknown/tu_00159268", func_00159478__14tAIUnknown320C);

INCLUDE_ASM("_Unknown/tu_00159268", func_001595E0__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::func_001595E0()
{
    SETUP->Heat = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00159268", func_001595E8__14tAIUnknown320C);

INCLUDE_ASM("_Unknown/tu_00159268", func_00159938__14tAIUnknown320C);
#ifdef SKIP_ASM
// 95.8%: the heat counter is kept in another register
int tAIUnknown320C::func_00159938()
{
    if (SETUP->Race->Mode == 4) {
        func_0015A6B0(this);
        if (++SETUP->Heat, static_cast<unsigned int>(SETUP->Heat) < 0x1F) {
            do {
                if (func_0015A498(this)) {
                    return 4;
                }
                func_0015A5A0(this);
                func_0015A6B0(this);
            } while (++SETUP->Heat, static_cast<unsigned int>(SETUP->Heat) < 0x1F);
        }
    } else {
        func_0015A6A8(this);
    }
    SETUP->Heat = 0;
    return 8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00159268", func_001599D8);

INCLUDE_ASM("_Unknown/tu_00159268", func_0015A390__FP14tAIUnknown320Cii);

INCLUDE_ASM("_Unknown/tu_00159268", func_0015A460__FP14tAIUnknown320C);
#ifdef SKIP_ASM
// 96.8%: two registers are swapped
void func_0015A460(tAIUnknown320C* self)
{
    reinterpret_cast<tRaceSetup*>(self)->Race->NumPlayers = 1;
    tRacePlayer* player = reinterpret_cast<tRaceSetup*>(self)->Race->Players;
    tRiderSlot* slot = reinterpret_cast<tRaceSetup*>(self)->Slot;
    slot->Unknown04 = reinterpret_cast<tRaceSetup*>(self)->Options[0x740 / 4 + slot->Index];
    reinterpret_cast<tAIUnknownTable*>(self)->func_00158808(slot, player);
}
#endif

INCLUDE_ASM("_Unknown/tu_00159268", func_0015A498__FP14tAIUnknown320C);
#ifdef SKIP_ASM
// 64.2%: the key row's address and the call for the heat are ordered differently
int func_0015A498(tAIUnknown320C* self)
{
    tRaceSetup* setup = reinterpret_cast<tRaceSetup*>(self);
    int result = 0;
    setup->Race->NumPlayers = 6;
    tUnknownKey* keys = D_0027EC00[func_0015A570(self, setup->Heat)];
    int index;
    func_00159298(setup->Race->Track, &index);
    setup->Race->Unknown284 = setup->Heat - 0x18 + (index << 16);
    for (int i = 0; i < 6; i++) {
        if (func_0015A390(self, i, keys[i].Unknown0)) {
            result = 1;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00159268", func_0015A570__FP14tAIUnknown320CUi);
#ifdef SKIP_ASM
// 71.1%: the last choice is laid out with another branch
unsigned int func_0015A570(tAIUnknown320C* self, unsigned int heat)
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

INCLUDE_ASM("_Unknown/tu_00159268", func_0015A5A0__FP14tAIUnknown320C);
#ifdef SKIP_ASM
// 99.7%: ours has a smaller or larger local array, and one operand order differs
void func_0015A5A0(tAIUnknown320C* self)
{
    tRaceSetup* setup = reinterpret_cast<tRaceSetup*>(self);
    int order[8];
    int i;
    for (i = 0; i < setup->Race->NumPlayers; i++) {
        int time = BXrand() % 4500u;
        if (BXrand() & 1) {
            time = -time;
        }
        setup->Results[6 + i] = time + 30000;
        order[i] = i;
    }
    SORT_shell(setup->Race->NumPlayers, &setup->Results[6], order);
    for (i = 0; i < setup->Race->NumPlayers; i++) {
        setup->Results[i] = order[i];
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00159268", func_0015A6A8__FP14tAIUnknown320C);
#ifdef SKIP_ASM
void func_0015A6A8(tAIUnknown320C* self)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00159268", func_0015A6B0__FP14tAIUnknown320C);

INCLUDE_ASM("_Unknown/tu_00159268", func_0015A890);

INCLUDE_ASM("_Unknown/tu_00159268", func_0015A9F0);
