#include "common.h"
#include "_Unknown/tu_001C7E90.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "bxassert.h"
#include "realmem.h"
#include "_Unknown/tu_001EC068.h"
#include "ai/asyncbigfile.h"
#include "bx/bxutil.h"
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
    void func_001EF140(char* data);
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
    tUnknown1E9CD8() { Data = 0; }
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
    void func_00109D20(char* data);
};
struct tUnknown1EF560Owner { // a model of tu_001EDD50's (one for each level of detail)
    void func_001EDEF0(int count);
};
struct tUnknown1EB258 { // the texture loader again (tu_001EB0E0)
    void func_001EB2A0(void* texture);
    void func_001EB3B8(void* texture);
};
extern "C" void func_00105698(char* rider);
// What the rider keeps at 0x394: only what is read here.
struct tUnknownRiderLooks {
    char Unknown00[0x28];
    int Unknown28;
    int Unknown2C;
    int Unknown30;
    int Unknown34;
    int Unknown38;
    int Unknown3C;
    int Unknown40;
    int Unknown44;
    float Unknown48;
};
// The parts of each level of detail for each body, and for each head.
extern int D_00296EF0[][5][3];
extern "C" void* func_00237128(const char* name, int flags);
// The files of each part: the rider's own, then the ones kept for both players.
extern const char* D_00297850[][2];
extern const char* D_002978D0[][2];
extern const char* D_002979F0[][2];
extern const char* D_00297C00[][4];
extern const char* D_00297EA0[];
extern const char* D_002C5418;
extern int D_002972B0[][5][2];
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
#ifdef SKIP_ASM
// 77.1%: registers and the frame's layout (retail keeps one more slot), and it loads the loop bounds in another order.
// Makes the rider's models from what the slot has loaded: the parts of each level of detail and their textures.
void tUnknown1E8970::func_001E8A90(tUnknown1E9538Slot* slot)
{
    char* rider = slot->Data;
    unsigned int kind = *reinterpret_cast<unsigned int*>(&slot->Unknown08[4]);
    tUnknownRiderLooks* looks = *reinterpret_cast<tUnknownRiderLooks**>(rider + 0x394);
    tUnknown1EB258* loader = reinterpret_cast<tUnknown1EB258*>(rider + 0x6CFC);
    int low = kind & 1;
    int shadow = (kind >> 1) & 1;
    func_00105698(rider);
    if (((*reinterpret_cast<unsigned int*>(&Flags) >> 3) & 1)) {
        tUnknown1EF140* bodyFile = 0;
        tUnknown1E9CD8 body;
        tUnknown1EF140* headFile = 0;
        tUnknown1E9CD8 board;
        tUnknown1EF140* boardFile = 0;
        tUnknown1E9CD8 head;
        if (slot->Handles[1]) {
            headFile = reinterpret_cast<tUnknown1EF140*>(&head);
            headFile->func_001EF140(reinterpret_cast<char*>(slot->Handles[1]));
        }
        if (slot->Handles[0]) {
            reinterpret_cast<tUnknown1EF140*>(&body)->func_001EF140(reinterpret_cast<char*>(slot->Handles[0]));
            bodyFile = reinterpret_cast<tUnknown1EF140*>(&body);
        }
        if (slot->Handles[2]) {
            boardFile = reinterpret_cast<tUnknown1EF140*>(&board);
            boardFile->func_001EF140(reinterpret_cast<char*>(slot->Handles[2]));
        }
        int boardPart = looks->Unknown28 ? looks->Unknown2C + 0x17 : looks->Unknown2C + 0x14;
        int parts = 1;
        int textures = 1;
        int first;
        int levels;
        if (low) {
            levels = 1;
            first = 0;
        } else {
            first = 1;
            levels = 3;
        }
        if (shadow) {
            levels++;
        }
        for (int i = 0; i < 2; i++) {
            int part = D_002972B0[looks->Unknown40][first][i];
            if (part != 0x34) {
                parts++;
                if (D_00296BB0[part].Unknown0C) {
                    textures++;
                }
            }
        }
        for (int j = 0; j < 3; j++) {
            int part = D_00296EF0[looks->Unknown38][first][j];
            if (part != 0x34) {
                parts++;
                if (D_00296BB0[part].Unknown0C) {
                    textures++;
                }
            }
        }
        tUnknown1EE3E8* table = reinterpret_cast<tUnknown1EE3E8*>(rider + 0x6CC);
        table->func_001EE5C8(levels);
        for (int k = 0; k < levels; k++) {
            int count = 0;
            tUnknown1EF560Owner* model = table->func_001EE6A0(k);
            model->func_001EDEF0(parts);
            tUnknown1E8970Data* data = reinterpret_cast<tUnknown1E8970Data*>(model);
            tUnknown1EE3E8Table* slots = reinterpret_cast<tUnknown1EE3E8Table*>(table);
            func_001E89C8(D_00296EF0[looks->Unknown38][first][0], data, bodyFile, slots, &count);
            func_001E89C8(boardPart, data, boardFile, slots, &count);
            func_001E89C8(D_002972B0[looks->Unknown40][first][0], data, headFile, slots, &count);
            func_001E89C8(D_00296EF0[looks->Unknown38][first][1], data, bodyFile, slots, &count);
            func_001E89C8(D_002972B0[looks->Unknown40][first][1], data, headFile, slots, &count);
            func_001E89C8(D_00296EF0[looks->Unknown38][first][2], data, bodyFile, slots, &count);
            first++;
            if (low) {
                first = 4;
            }
            if (first == 4) {
                boardPart = looks->Unknown28 ? looks->Unknown2C + 0x1D : looks->Unknown2C + 0x1A;
            }
        }
        *reinterpret_cast<int*>(rider + 0x6CE0) = textures;
    }
    if (((*reinterpret_cast<unsigned int*>(&Flags) >> 6) & 1) || ((*reinterpret_cast<unsigned int*>(&Flags) >> 3) & 1)) {
        tUnknown1EE3E8* table = reinterpret_cast<tUnknown1EE3E8*>(rider + 0x6CC);
        table->func_001EEF48(reinterpret_cast<int>(loader));
        if (!*reinterpret_cast<int*>(&slot->Unknown08[0])) {
            for (int i = 0; i < 7; i++) {
                if (slot->MoreHandles[i]) {
                    loader->func_001EB2A0(reinterpret_cast<void*>(slot->MoreHandles[i]));
                }
            }
            if (shadow) {
                (*reinterpret_cast<cPlayerShadow**>(*reinterpret_cast<char**>(rider + 0x8584) + 0x8))
                    ->LockShadowTexture();
            }
        } else {
            for (int i = 0; i < 7; i++) {
                if (slot->MoreHandles[i]) {
                    loader->func_001EB3B8(reinterpret_cast<void*>(slot->MoreHandles[i]));
                }
            }
        }
        if (((*reinterpret_cast<unsigned int*>(&Flags) >> 3) & 1)) {
            table->func_001EEFD0(reinterpret_cast<int>(loader));
        }
    }
    tUnknown1EE3E8* table = reinterpret_cast<tUnknown1EE3E8*>(rider + 0x6CC);
    table->func_001EE480();
    reinterpret_cast<cBoarder*>(rider)->func_00109D20(rider + 0x7630);
    if (((*reinterpret_cast<unsigned int*>(&Flags) >> 3) & 1)) {
        if (((*reinterpret_cast<unsigned int*>(&Flags) >> 8) & 1)) {
            float size = looks->Unknown48;
            if (looks->Unknown2C == 2) {
                size = -size;
            }
            float scale[3];
            scale[0] = scale[1] = scale[2] = size;
            table->func_001EEE40(scale);
        }
    }
    ASSERT(table->Unknown6580);
    table->Unknown6580 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9070);
#ifdef SKIP_ASM
// A slot of its own for loading at once: what it loads is freed with it.
struct tUnknownLoadSlot : tUnknown1E9538Slot {
    void clear()
    {
        for (int i = 0; i < 3; i++) {
            Handles[i] = 0;
        }
        for (int j = 0; j < 7; j++) {
            MoreHandles[j] = 0;
        }
    }
    void release()
    {
        for (int i = 0; i < 3; i++) {
            if (Handles[i]) {
                REAL__MEM_free(reinterpret_cast<void*>(Handles[i]));
            }
        }
        for (int j = 0; j < 7; j++) {
            if (MoreHandles[j]) {
                REAL__MEM_free(reinterpret_cast<void*>(MoreHandles[j]));
            }
        }
    }
};
// 81.0%: retail stores the slot's fields through a register holding its address, and registers differ.
// Loads the files of a rider's parts, makes the models from them and frees them again.
extern "C" void func_001E9070(tUnknown1E8970* object, cBoarder* boarder, int kind, tPartFlags flags)
{
    MEM_copy(&object->Flags, &flags, sizeof(flags));
    tUnknownLoadSlot slot;
    char* rider = reinterpret_cast<char*>(boarder);
    tUnknownRiderLooks* looks = *reinterpret_cast<tUnknownRiderLooks**>(rider + 0x394);
    slot.clear();
    if (((*reinterpret_cast<unsigned int*>(&flags) >> 2) & 1)) {
        slot.Handles[2] = reinterpret_cast<int>(func_00237128(D_002C5418, 0x10));
    }
    if (((*reinterpret_cast<unsigned int*>(&flags) >> 0) & 1)) {
        if (((*reinterpret_cast<unsigned int*>(&flags) >> 3) & 1)) {
            slot.Handles[0] = reinterpret_cast<int>(func_00237128(D_00297850[looks->Unknown38][0], 0x10));
        }
        if (((*reinterpret_cast<unsigned int*>(&flags) >> 4) & 1)) {
            slot.Handles[1] = reinterpret_cast<int>(func_00237128(D_002978D0[looks->Unknown40][0], 0x10));
        }
    } else {
        if (((*reinterpret_cast<unsigned int*>(&flags) >> 3) & 1)) {
            slot.Handles[0] = reinterpret_cast<int>(func_00237128(D_00297850[looks->Unknown38][1], 0x10));
        }
        if (((*reinterpret_cast<unsigned int*>(&flags) >> 4) & 1)) {
            slot.Handles[1] = reinterpret_cast<int>(func_00237128(D_002978D0[looks->Unknown40][1], 0x10));
        }
    }
    if (((*reinterpret_cast<unsigned int*>(&flags) >> 7) & 1)) {
        slot.MoreHandles[0] = reinterpret_cast<int>(func_00237128(D_00297C00[looks->Unknown3C][2], 0x10));
        slot.MoreHandles[1] = reinterpret_cast<int>(func_00237128(D_00297C00[looks->Unknown3C][3], 0x10));
        slot.MoreHandles[5] = reinterpret_cast<int>(func_00237128(D_00297C00[looks->Unknown3C][0], 0x10));
        slot.MoreHandles[6] = reinterpret_cast<int>(func_00237128(D_00297C00[looks->Unknown3C][1], 0x10));
    }
    if (((*reinterpret_cast<unsigned int*>(&flags) >> 6) & 1)) {
        slot.MoreHandles[2] = reinterpret_cast<int>(func_00237128(D_002979F0[looks->Unknown34][0], 0x10));
        slot.MoreHandles[3] = reinterpret_cast<int>(func_00237128(D_002979F0[looks->Unknown34][1], 0x10));
    }
    if (((*reinterpret_cast<unsigned int*>(&flags) >> 5) & 1)) {
        slot.MoreHandles[4] = reinterpret_cast<int>(func_00237128(D_00297EA0[looks->Unknown30], 0x10));
    }
    slot.Data = rider;
    slot.State = 2;
    *reinterpret_cast<int*>(&slot.Unknown08[0]) = kind;
    *reinterpret_cast<tPartFlags*>(&slot.Unknown08[4]) = flags;
    object->func_001E8A90(&slot);
    slot.release();
}
#endif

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
#ifdef SKIP_ASM
// 88.0%: registers and the order the loop's constants are set up.
// Takes a free slot and queues the files of a rider's parts; returns the slot, or -1 when there is none.
extern "C" int func_001E9718(tUnknown1E8970* object, cBoarder* boarder, int kind, tPartFlags flags)
{
    MEM_copy(&object->Flags, &flags, sizeof(flags));
    char* rider = reinterpret_cast<char*>(boarder);
    tUnknownRiderLooks* looks = *reinterpret_cast<tUnknownRiderLooks**>(rider + 0x394);
    for (int i = 0; i < 8; i++) {
        tUnknown1E9538Slot* slot = &object->Slots[i];
        if (!slot->State) {
            slot->State = 1;
            *reinterpret_cast<tPartFlags*>(&slot->Unknown08[4]) = flags;
            slot->Data = rider;
            *reinterpret_cast<int*>(&slot->Unknown08[0]) = kind;
            ASSERT(*reinterpret_cast<void**>(object->Mgr));
            ASSERT(*reinterpret_cast<void**>(object->MoreMgr));
            for (int j = 0; j < 3; j++) {
                slot->Ids[j] = -1;
            }
            for (int k = 0; k < 7; k++) {
                slot->MoreIds[k] = -1;
            }
            if (((*reinterpret_cast<unsigned int*>(&flags) >> 2) & 1)) {
                slot->Ids[2] = reinterpret_cast<cAsyncBigFile*>(object->Mgr)->func_002196A0(D_002C5418, 0x10, 0, 0);
            }
            if (((*reinterpret_cast<unsigned int*>(&flags) >> 0) & 1)) {
                if (((*reinterpret_cast<unsigned int*>(&flags) >> 3) & 1)) {
                    slot->Ids[0] = reinterpret_cast<cAsyncBigFile*>(object->Mgr)->func_002196A0(D_00297850[looks->Unknown38][0], 0x10, 0, 0);
                }
                if (((*reinterpret_cast<unsigned int*>(&flags) >> 4) & 1)) {
                    slot->Ids[1] = reinterpret_cast<cAsyncBigFile*>(object->Mgr)->func_002196A0(D_002978D0[looks->Unknown40][0], 0x10, 0, 0);
                }
            } else {
                if (((*reinterpret_cast<unsigned int*>(&flags) >> 3) & 1)) {
                    slot->Ids[0] = reinterpret_cast<cAsyncBigFile*>(object->Mgr)->func_002196A0(D_00297850[looks->Unknown38][1], 0x10, 0, 0);
                }
                if (((*reinterpret_cast<unsigned int*>(&flags) >> 4) & 1)) {
                    slot->Ids[1] = reinterpret_cast<cAsyncBigFile*>(object->Mgr)->func_002196A0(D_002978D0[looks->Unknown40][1], 0x10, 0, 0);
                }
            }
            if (((*reinterpret_cast<unsigned int*>(&flags) >> 7) & 1)) {
                slot->MoreIds[0] = reinterpret_cast<cAsyncBigFile*>(object->MoreMgr)->func_002196A0(D_00297C00[looks->Unknown3C][2], 0x10, 0, 0);
                slot->MoreIds[1] = reinterpret_cast<cAsyncBigFile*>(object->MoreMgr)->func_002196A0(D_00297C00[looks->Unknown3C][3], 0x10, 0, 0);
                slot->MoreIds[5] = reinterpret_cast<cAsyncBigFile*>(object->MoreMgr)->func_002196A0(D_00297C00[looks->Unknown3C][0], 0x10, 0, 0);
                slot->MoreIds[6] = reinterpret_cast<cAsyncBigFile*>(object->MoreMgr)->func_002196A0(D_00297C00[looks->Unknown3C][1], 0x10, 0, 0);
            }
            if (((*reinterpret_cast<unsigned int*>(&flags) >> 6) & 1)) {
                slot->MoreIds[2] = reinterpret_cast<cAsyncBigFile*>(object->MoreMgr)->func_002196A0(D_002979F0[looks->Unknown34][0], 0x10, 0, 0);
                slot->MoreIds[3] = reinterpret_cast<cAsyncBigFile*>(object->MoreMgr)->func_002196A0(D_002979F0[looks->Unknown34][1], 0x10, 0, 0);
            }
            if (((*reinterpret_cast<unsigned int*>(&flags) >> 5) & 1)) {
                slot->MoreIds[4] = reinterpret_cast<cAsyncBigFile*>(object->MoreMgr)->func_002196A0(D_00297EA0[looks->Unknown30], 0x10, 0, 0);
            }
            return i;
        }
    }
    return -1;
}
#endif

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
