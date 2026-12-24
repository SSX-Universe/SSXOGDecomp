#include "common.h"
#include "_Unknown/tu_001C7E90.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "bxassert.h"
#include "realmem.h"
// A word of one-bit flags (descriptive names); nine are used.
struct tPartFlags {
    int F0 : 1;
    int F1 : 1;
    int F2 : 1;
    int F3 : 1;
    int F4 : 1;
    int F5 : 1;
    int F6 : 1;
    int F7 : 1;
    int F8 : 1;
    void func_001E93B8();
    void func_001E93D8();
    void func_001E93F0();
    void func_001E9428();
    void func_001E9448();
    void func_001E9480();
};
struct tUnknown1E9478 {
    void func_001E9478();
    void func_001E94C8();
    void func_001E9528(int a, int b);
    int Unknown00;
    int Unknown04;
    int Unknown08;
    int Unknown0C;
};
// What the two managers at 0x8 and 0xC of the class below do; known only by their places in the table at 0x10.
struct tUnknown1E9538Mgr {
    virtual void unknownSlot1();
    virtual void unknownSlot2();
    virtual void unknownSlot3();
    virtual void unknownSlot4();
    virtual void unknownSlot5();
    virtual void unknownSlot6(int id);
    virtual int unknownSlot7(int id);
    virtual int unknownSlot8(int id, int arg);
    char Unknown00[0x10];
};
// One of the eight slots (size 0x60; descriptive names).
struct tUnknown1E9538Slot {
    int State;
    char* Data; // the rider
    char Unknown08[0x8];
    int Ids[3];
    int Handles[3];
    int MoreIds[7];
    int MoreHandles[7];
};
struct tUnknown1E8970Entry { // an entry of the table at D_00296BB0
    int Unknown00;
    int Unknown04;
    int Unknown08;
    int Unknown0C;
};
extern tUnknown1E8970Entry D_00296BB0[];
struct tUnknown1E8970Item { // 0x34 bytes
    char Unknown00[0xC];
    int Unknown0C;
    char Unknown10[0x24];
};
struct tUnknown1E8970Data {
    char Unknown00[0x8];
    int Max;
    tUnknown1E8970Item* Items;
};
// The members of the class in tu_001EC068 that this file writes.
struct tUnknown1EE3E8Table {
    char Unknown0000[0x6580];
    int Unknown6580;
    int Unknown6584;
    int Unknown6588[17];
    int Unknown65CC[17];
    void setSlot(int index, int id)
    {
        ASSERT(index < 17);
        ASSERT(id < 17);
        Unknown6588[index] = id;
        Unknown65CC[id] = index;
    }
};
struct tUnknown1EB0E0 { // the texture loader of tu_001EB0E0
    void func_001EB0E0();
};
struct tUnknown1EBC68; // tu_001EB0E0
struct tUnknown1EF140 { // tu_001EC068
    void func_001EF168(const char* name, int id, tUnknown1EBC68* model);
};
struct tUnknown1E8970 {
    void func_001E8970(char* rider, int flag);
    void func_001E89C8(int type, tUnknown1E8970Data* data, void* file, tUnknown1EE3E8Table* table, int* count);
    void func_001E8A90(tUnknown1E9538Slot* slot);
    tUnknown1E8970* func_001E94D0();
    void func_001E9538(int index);
    int func_001E95F8(int index);
    void func_001E9AE8(int index);
    tPartFlags Flags;
    void* VTable; // D_002BBD20
    tUnknown1E9538Mgr* Mgr;
    tUnknown1E9538Mgr* MoreMgr;
    tUnknown1E9538Slot Slots[8];
};
// Its base's table is D_002B0258 (func_001689B8 is that class's destructor).
struct tUnknown1E9CB0 {
    int Unknown00;
    virtual ~tUnknown1E9CB0();
};
// A buffer freed with REAL.
struct tUnknown1E9CD8 {
    ~tUnknown1E9CD8();
    void* Data;
};
extern "C" {
void func_001689B8(void*, int);
}
// ai/boarder's rider: only what is called here (ai/boarder.h has the class).
class cBoarder {
public:
    void func_00104FA8();
};
extern void* D_002BBD20[];
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E8970__14tUnknown1E8970Pci);
#ifdef SKIP_ASM
void tUnknown1E8970::func_001E8970(char* rider, int flag)
{
    reinterpret_cast<tUnknown1EB0E0*>(rider + 0x6CFC)->func_001EB0E0();
    if (flag) {
        (*reinterpret_cast<cPlayerShadow**>(*reinterpret_cast<char**>(rider + 0x8584) + 0x8))->LockShadowTexture();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E89C8__14tUnknown1E8970iP18tUnknown1E8970DataPvP19tUnknown1EE3E8TablePi);
#ifdef SKIP_ASM
void tUnknown1E8970::func_001E89C8(int type, tUnknown1E8970Data* data, void* file, tUnknown1EE3E8Table* table,
                                  int* count)
{
    if (type != 0x34 && file) {
        tUnknown1E8970Entry* entry = &D_00296BB0[type];
        ASSERT(*count < data->Max);
        tUnknown1E8970Item* item = &data->Items[*count];
        static_cast<tUnknown1EF140*>(file)->func_001EF168(reinterpret_cast<const char*>(entry->Unknown04), entry->Unknown00,
                                                  reinterpret_cast<tUnknown1EBC68*>(item));
        if (entry->Unknown08) {
            item->Unknown0C = 1;
        }
        table->setSlot(*count, entry->Unknown00);
        (*count)++;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E8A90__14tUnknown1E8970P18tUnknown1E9538Slot);

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9070);

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E93B8__10tPartFlags);
#ifdef SKIP_ASM
void tPartFlags::func_001E93B8()
{
    F0 = 1;
    F1 = 0;
    F2 = 1;
    F3 = 1;
    F4 = 1;
    F5 = 1;
    F6 = 1;
    F7 = 1;
    F8 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E93D8__10tPartFlags);
#ifdef SKIP_ASM
void tPartFlags::func_001E93D8()
{
    F0 = 1;
    F1 = 1;
    F2 = 1;
    F3 = 1;
    F4 = 1;
    F5 = 1;
    F6 = 1;
    F7 = 1;
    F8 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E93F0__10tPartFlags);
#ifdef SKIP_ASM
void tPartFlags::func_001E93F0()
{
    F0 = 0;
    F1 = 1;
    F2 = 1;
    F3 = 1;
    F4 = 1;
    F5 = 0;
    F6 = 0;
    F7 = 0;
    F8 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9428__10tPartFlags);
#ifdef SKIP_ASM
void tPartFlags::func_001E9428()
{
    F0 = 0;
    F1 = 1;
    F2 = 1;
    F3 = 1;
    F4 = 1;
    F5 = 1;
    F6 = 1;
    F7 = 1;
    F8 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9448__10tPartFlags);
#ifdef SKIP_ASM
void tPartFlags::func_001E9448()
{
    F0 = 1;
    F1 = 1;
    F2 = 1;
    F3 = 1;
    F4 = 1;
    F5 = 0;
    F6 = 0;
    F7 = 0;
    F8 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9478__14tUnknown1E9478);
#ifdef SKIP_ASM
void tUnknown1E9478::func_001E9478()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9480__10tPartFlags);
#ifdef SKIP_ASM
void tPartFlags::func_001E9480()
{
    F0 = 1;
    F1 = 0;
    F2 = 0;
    F3 = 0;
    F4 = 0;
    F5 = 0;
    F6 = 1;
    F7 = 0;
    F8 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E94C8__14tUnknown1E9478);
#ifdef SKIP_ASM
void tUnknown1E9478::func_001E94C8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E94D0__14tUnknown1E8970);
#ifdef SKIP_ASM
tUnknown1E8970* tUnknown1E8970::func_001E94D0()
{
    VTable = D_002BBD20;
    for (int i = 7; i >= 0; i--) {
        Slots[i].State = 0;
    }
    return this;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9510__FP14tUnknown1E8970i);
#ifdef SKIP_ASM
void func_001E9510(tUnknown1E8970* object, int flags)
{
    object->VTable = D_002BBD20;
    func_001689B8(object, flags);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9528__14tUnknown1E9478ii);
#ifdef SKIP_ASM
void tUnknown1E9478::func_001E9528(int a, int b)
{
    Unknown08 = a;
    Unknown0C = b;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9538__14tUnknown1E8970i);
#ifdef SKIP_ASM
void tUnknown1E8970::func_001E9538(int index)
{
    ASSERT(static_cast<unsigned int>(index) < 8);
    tUnknown1E9538Slot* slot = &Slots[index];
    for (int i = 0; i < 3; i++) {
        if (slot->Ids[i] >= 0) {
            Mgr->unknownSlot6(slot->Ids[i]);
        }
    }
    for (int j = 0; j < 7; j++) {
        if (slot->MoreIds[j] >= 0) {
            MoreMgr->unknownSlot6(slot->MoreIds[j]);
        }
    }
    slot->State = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E95F8__14tUnknown1E8970i);
#ifdef SKIP_ASM
// 96%: retail stores the new state from v0, ours from v1, with the returned 1 loaded first
// Returns 1 once nothing the slot plays is still loading (descriptive reading).
int tUnknown1E8970::func_001E95F8(int index)
{
    ASSERT(static_cast<unsigned int>(index) < 8);
    ASSERT(Slots[index].State);
    tUnknown1E9538Slot* slot = &Slots[index];
    if (slot->State != 1) {
        return 1;
    }
    int done = 1;
    for (int i = 0; i < 3; i++) {
        if (slot->Ids[i] >= 0) {
            done = Mgr->unknownSlot7(slot->Ids[i]);
            if (!done) {
                break;
            }
        }
    }
    if (done) {
        for (int j = 0; j < 7; j++) {
            if (slot->MoreIds[j] >= 0) {
                done = MoreMgr->unknownSlot7(slot->MoreIds[j]);
                if (!done) {
                    break;
                }
            }
        }
    }
    if (!done) {
        return 0;
    }
    slot->State = 2;
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9718);

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9AE8__14tUnknown1E8970i);
#ifdef SKIP_ASM
// 98%: retail loads an unused 2 before the slot's address is made and uses other registers there
void tUnknown1E8970::func_001E9AE8(int index)
{
    ASSERT(static_cast<unsigned int>(index) < 8);
    ASSERT(Slots[index].State);
    tUnknown1E9538Slot* slot = &Slots[index];
    char* rider = slot->Data;
    for (int i = 0; i < 3; i++) {
        if (slot->Ids[i] >= 0) {
            Mgr->unknownSlot7(slot->Ids[i]);
            slot->Handles[i] = Mgr->unknownSlot8(slot->Ids[i], 0x10);
        } else {
            slot->Handles[i] = 0;
        }
    }
    tUnknown1EE3E8Table* table = reinterpret_cast<tUnknown1EE3E8Table*>(rider + 0x6CC);
    for (int j = 0; j < 7; j++) {
        if (slot->MoreIds[j] >= 0) {
            MoreMgr->unknownSlot7(slot->MoreIds[j]);
            slot->MoreHandles[j] = MoreMgr->unknownSlot8(slot->MoreIds[j], 0x10);
        } else {
            slot->MoreHandles[j] = 0;
        }
    }
    if ((*reinterpret_cast<unsigned int*>(&Flags) >> 2) & 1) {
        if (table->Unknown6580) {
            reinterpret_cast<cBoarder*>(rider)->func_00104FA8();
        }
    }
    func_001E8A90(slot);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", _GLOBAL_$I$func_001E8970__14tUnknown1E8970Pci);

INCLUDE_ASM("_Unknown/tu_001E8970", _$_14tUnknown1E9CB0);
#ifdef SKIP_ASM
tUnknown1E9CB0::~tUnknown1E9CB0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", _$_14tUnknown1E9CD8);
#ifdef SKIP_ASM
tUnknown1E9CD8::~tUnknown1E9CD8()
{
    if (Data) {
        REAL__MEM_free(Data);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9D30__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001E9D30(void* block)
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
