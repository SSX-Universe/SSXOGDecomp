#include "common.h"
#include "render/bxshadow.h"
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
struct tUnknown1E8970Entry { // an entry of the table at kRiderModelParts
    int Unknown00;
    int Unknown04;
    int Unknown08;
    int Unknown0C;
};
extern tUnknown1E8970Entry kRiderModelParts[];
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
    void addFixedTextures();
};
struct tUnknown1EBC68; // tu_001EB0E0
struct tUnknown1EF140 { // tu_001EC068
    void setFileData(char* data);
    void loadModel(const char* name, int id, tUnknown1EBC68* model);
};
struct tUnknown1E8970 {
    void initRiderTextures(char* rider, int flag);
    void loadPartModel(int type, tUnknown1E8970Data* data, void* file, tUnknown1EE3E8Table* table, int* count);
    void createRiderModels(tUnknown1E9538Slot* slot);
    tUnknown1E8970* init();
    void freeSlot(int index);
    int isSlotLoaded(int index);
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
    void dropModel();
    void func_00109D20(char* data);
};
struct tUnknown1EF560Owner { // a model of tu_001EDD50's (one for each level of detail)
    void createItems(int count);
};
struct tUnknown1EB258 { // the texture loader again (tu_001EB0E0)
    void loadShapes(void* texture);
    void func_001EB3B8(void* texture);
};
extern "C" void initAnimation(char* rider);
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
extern int kRiderPartLods[][5][3];
extern "C" void* FILE_loadpack(const char* name, int flags);
// The files of each part: the rider's own, then the ones kept for both players.
extern const char* D_00297850[][2];
extern const char* D_002978D0[][2];
extern const char* D_002979F0[][2];
extern const char* D_00297C00[][4];
extern const char* D_00297EA0[];
extern const char* kBoardModelFile;
extern int D_002972B0[][5][2];
extern void* D_002BBD20[];
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", initRiderTextures__14tUnknown1E8970Pci);
#ifdef SKIP_ASM
void tUnknown1E8970::initRiderTextures(char* rider, int flag)
{
    reinterpret_cast<tUnknown1EB0E0*>(rider + 0x6CFC)->addFixedTextures();
    if (flag) {
        (*reinterpret_cast<cPlayerShadow**>(*reinterpret_cast<char**>(rider + 0x8584) + 0x8))->LockShadowTexture();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", loadPartModel__14tUnknown1E8970iP18tUnknown1E8970DataPvP19tUnknown1EE3E8TablePi);
#ifdef SKIP_ASM
void tUnknown1E8970::loadPartModel(int type, tUnknown1E8970Data* data, void* file, tUnknown1EE3E8Table* table,
                                  int* count)
{
    if (type != 0x34 && file) {
        tUnknown1E8970Entry* entry = &kRiderModelParts[type];
        ASSERT(*count < data->Max);
        tUnknown1E8970Item* item = &data->Items[*count];
        static_cast<tUnknown1EF140*>(file)->loadModel(reinterpret_cast<const char*>(entry->Unknown04), entry->Unknown00,
                                                  reinterpret_cast<tUnknown1EBC68*>(item));
        if (entry->Unknown08) {
            item->Unknown0C = 1;
        }
        table->setSlot(*count, entry->Unknown00);
        (*count)++;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", createRiderModels__14tUnknown1E8970P18tUnknown1E9538Slot);
#ifdef SKIP_ASM
// 78.7%: registers and the frame's layout (retail keeps one more slot), and it loads the loop bounds in another order; agrees with retail when run (100 trials, 98% covered)
// Makes the rider's models from what the slot has loaded: the parts of each level of detail and their textures.
void tUnknown1E8970::createRiderModels(tUnknown1E9538Slot* slot)
{
    char* rider = slot->Data;
    unsigned int kind = *reinterpret_cast<unsigned int*>(&slot->Unknown08[4]);
    tUnknownRiderLooks* looks = *reinterpret_cast<tUnknownRiderLooks**>(rider + 0x394);
    tUnknown1EB258* loader = reinterpret_cast<tUnknown1EB258*>(rider + 0x6CFC);
    int low = kind & 1;
    int shadow = (kind >> 1) & 1;
    initAnimation(rider);
    if (((*reinterpret_cast<unsigned int*>(&Flags) >> 3) & 1)) {
        tUnknown1EF140* bodyFile = 0;
        tUnknown1E9CD8 body;
        tUnknown1EF140* headFile = 0;
        tUnknown1E9CD8 board;
        tUnknown1EF140* boardFile = 0;
        tUnknown1E9CD8 head;
        if (slot->Handles[1]) {
            headFile = reinterpret_cast<tUnknown1EF140*>(&head);
            headFile->setFileData(reinterpret_cast<char*>(slot->Handles[1]));
        }
        if (slot->Handles[0]) {
            reinterpret_cast<tUnknown1EF140*>(&body)->setFileData(reinterpret_cast<char*>(slot->Handles[0]));
            bodyFile = reinterpret_cast<tUnknown1EF140*>(&body);
        }
        if (slot->Handles[2]) {
            boardFile = reinterpret_cast<tUnknown1EF140*>(&board);
            boardFile->setFileData(reinterpret_cast<char*>(slot->Handles[2]));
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
                if (kRiderModelParts[part].Unknown0C) {
                    textures++;
                }
            }
        }
        for (int j = 0; j < 3; j++) {
            int part = kRiderPartLods[looks->Unknown38][first][j];
            if (part != 0x34) {
                parts++;
                if (kRiderModelParts[part].Unknown0C) {
                    textures++;
                }
            }
        }
        tUnknown1EE3E8* table = reinterpret_cast<tUnknown1EE3E8*>(rider + 0x6CC);
        table->createOwners(levels);
        for (int k = 0; k < levels; k++) {
            int count = 0;
            tUnknown1EF560Owner* model = table->getOwner(k);
            model->createItems(parts);
            tUnknown1E8970Data* data = reinterpret_cast<tUnknown1E8970Data*>(model);
            tUnknown1EE3E8Table* slots = reinterpret_cast<tUnknown1EE3E8Table*>(table);
            loadPartModel(kRiderPartLods[looks->Unknown38][first][0], data, bodyFile, slots, &count);
            loadPartModel(boardPart, data, boardFile, slots, &count);
            loadPartModel(D_002972B0[looks->Unknown40][first][0], data, headFile, slots, &count);
            loadPartModel(kRiderPartLods[looks->Unknown38][first][1], data, bodyFile, slots, &count);
            loadPartModel(D_002972B0[looks->Unknown40][first][1], data, headFile, slots, &count);
            loadPartModel(kRiderPartLods[looks->Unknown38][first][2], data, bodyFile, slots, &count);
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
        table->tUnknown1EE3E8::addTextureTags(reinterpret_cast<int>(loader));
        if (!*reinterpret_cast<int*>(&slot->Unknown08[0])) {
            for (int i = 0; i < 7; i++) {
                if (slot->MoreHandles[i]) {
                    loader->loadShapes(reinterpret_cast<void*>(slot->MoreHandles[i]));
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
            table->tUnknown1EE3E8::resolveTextures(reinterpret_cast<int>(loader));
        }
    }
    tUnknown1EE3E8* table = reinterpret_cast<tUnknown1EE3E8*>(rider + 0x6CC);
    table->tUnknown1EE3E8::func_001EE480();
    reinterpret_cast<cBoarder*>(rider)->func_00109D20(rider + 0x7630);
    if (((*reinterpret_cast<unsigned int*>(&Flags) >> 3) & 1)) {
        float size = looks->Unknown48;
        if (((*reinterpret_cast<unsigned int*>(&Flags) >> 8) & 1) && looks->Unknown2C == 2) {
            size = -size;
        }
        float scale[3];
        scale[0] = scale[1] = scale[2] = size;
        table->setScale(scale);
    }
    ASSERT(table->InUse);
    table->InUse = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", loadRiderNow);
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
extern "C" void loadRiderNow(tUnknown1E8970* object, cBoarder* boarder, int kind, tPartFlags flags)
{
    MEM_copy(&object->Flags, &flags, sizeof(flags));
    tUnknownLoadSlot slot;
    char* rider = reinterpret_cast<char*>(boarder);
    tUnknownRiderLooks* looks = *reinterpret_cast<tUnknownRiderLooks**>(rider + 0x394);
    slot.clear();
    if (((*reinterpret_cast<unsigned int*>(&flags) >> 2) & 1)) {
        slot.Handles[2] = reinterpret_cast<int>(FILE_loadpack(kBoardModelFile, 0x10));
    }
    if (((*reinterpret_cast<unsigned int*>(&flags) >> 0) & 1)) {
        if (((*reinterpret_cast<unsigned int*>(&flags) >> 3) & 1)) {
            slot.Handles[0] = reinterpret_cast<int>(FILE_loadpack(D_00297850[looks->Unknown38][0], 0x10));
        }
        if (((*reinterpret_cast<unsigned int*>(&flags) >> 4) & 1)) {
            slot.Handles[1] = reinterpret_cast<int>(FILE_loadpack(D_002978D0[looks->Unknown40][0], 0x10));
        }
    } else {
        if (((*reinterpret_cast<unsigned int*>(&flags) >> 3) & 1)) {
            slot.Handles[0] = reinterpret_cast<int>(FILE_loadpack(D_00297850[looks->Unknown38][1], 0x10));
        }
        if (((*reinterpret_cast<unsigned int*>(&flags) >> 4) & 1)) {
            slot.Handles[1] = reinterpret_cast<int>(FILE_loadpack(D_002978D0[looks->Unknown40][1], 0x10));
        }
    }
    if (((*reinterpret_cast<unsigned int*>(&flags) >> 7) & 1)) {
        slot.MoreHandles[0] = reinterpret_cast<int>(FILE_loadpack(D_00297C00[looks->Unknown3C][2], 0x10));
        slot.MoreHandles[1] = reinterpret_cast<int>(FILE_loadpack(D_00297C00[looks->Unknown3C][3], 0x10));
        slot.MoreHandles[5] = reinterpret_cast<int>(FILE_loadpack(D_00297C00[looks->Unknown3C][0], 0x10));
        slot.MoreHandles[6] = reinterpret_cast<int>(FILE_loadpack(D_00297C00[looks->Unknown3C][1], 0x10));
    }
    if (((*reinterpret_cast<unsigned int*>(&flags) >> 6) & 1)) {
        slot.MoreHandles[2] = reinterpret_cast<int>(FILE_loadpack(D_002979F0[looks->Unknown34][0], 0x10));
        slot.MoreHandles[3] = reinterpret_cast<int>(FILE_loadpack(D_002979F0[looks->Unknown34][1], 0x10));
    }
    if (((*reinterpret_cast<unsigned int*>(&flags) >> 5) & 1)) {
        slot.MoreHandles[4] = reinterpret_cast<int>(FILE_loadpack(D_00297EA0[looks->Unknown30], 0x10));
    }
    slot.Data = rider;
    slot.State = 2;
    *reinterpret_cast<int*>(&slot.Unknown08[0]) = kind;
    *reinterpret_cast<tPartFlags*>(&slot.Unknown08[4]) = flags;
    object->createRiderModels(&slot);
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

INCLUDE_ASM("_Unknown/tu_001E8970", init__14tUnknown1E8970);
#ifdef SKIP_ASM
tUnknown1E8970* tUnknown1E8970::init()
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

INCLUDE_ASM("_Unknown/tu_001E8970", freeSlot__14tUnknown1E8970i);
#ifdef SKIP_ASM
void tUnknown1E8970::freeSlot(int index)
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

INCLUDE_ASM("_Unknown/tu_001E8970", isSlotLoaded__14tUnknown1E8970i);
#ifdef SKIP_ASM
// 96%: retail stores the new state from v0, ours from v1, with the returned 1 loaded first
// Returns 1 once nothing the slot plays is still loading (descriptive reading).
int tUnknown1E8970::isSlotLoaded(int index)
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

INCLUDE_ASM("_Unknown/tu_001E8970", queueRiderLoad);
#ifdef SKIP_ASM
// 88.0%: registers and the order the loop's constants are set up.
// Takes a free slot and queues the files of a rider's parts; returns the slot, or -1 when there is none.
extern "C" int queueRiderLoad(tUnknown1E8970* object, cBoarder* boarder, int kind, tPartFlags flags)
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
                slot->Ids[2] = reinterpret_cast<cAsyncBigFile*>(object->Mgr)->requestFile(kBoardModelFile, 0x10, 0, 0);
            }
            if (((*reinterpret_cast<unsigned int*>(&flags) >> 0) & 1)) {
                if (((*reinterpret_cast<unsigned int*>(&flags) >> 3) & 1)) {
                    slot->Ids[0] = reinterpret_cast<cAsyncBigFile*>(object->Mgr)->requestFile(D_00297850[looks->Unknown38][0], 0x10, 0, 0);
                }
                if (((*reinterpret_cast<unsigned int*>(&flags) >> 4) & 1)) {
                    slot->Ids[1] = reinterpret_cast<cAsyncBigFile*>(object->Mgr)->requestFile(D_002978D0[looks->Unknown40][0], 0x10, 0, 0);
                }
            } else {
                if (((*reinterpret_cast<unsigned int*>(&flags) >> 3) & 1)) {
                    slot->Ids[0] = reinterpret_cast<cAsyncBigFile*>(object->Mgr)->requestFile(D_00297850[looks->Unknown38][1], 0x10, 0, 0);
                }
                if (((*reinterpret_cast<unsigned int*>(&flags) >> 4) & 1)) {
                    slot->Ids[1] = reinterpret_cast<cAsyncBigFile*>(object->Mgr)->requestFile(D_002978D0[looks->Unknown40][1], 0x10, 0, 0);
                }
            }
            if (((*reinterpret_cast<unsigned int*>(&flags) >> 7) & 1)) {
                slot->MoreIds[0] = reinterpret_cast<cAsyncBigFile*>(object->MoreMgr)->requestFile(D_00297C00[looks->Unknown3C][2], 0x10, 0, 0);
                slot->MoreIds[1] = reinterpret_cast<cAsyncBigFile*>(object->MoreMgr)->requestFile(D_00297C00[looks->Unknown3C][3], 0x10, 0, 0);
                slot->MoreIds[5] = reinterpret_cast<cAsyncBigFile*>(object->MoreMgr)->requestFile(D_00297C00[looks->Unknown3C][0], 0x10, 0, 0);
                slot->MoreIds[6] = reinterpret_cast<cAsyncBigFile*>(object->MoreMgr)->requestFile(D_00297C00[looks->Unknown3C][1], 0x10, 0, 0);
            }
            if (((*reinterpret_cast<unsigned int*>(&flags) >> 6) & 1)) {
                slot->MoreIds[2] = reinterpret_cast<cAsyncBigFile*>(object->MoreMgr)->requestFile(D_002979F0[looks->Unknown34][0], 0x10, 0, 0);
                slot->MoreIds[3] = reinterpret_cast<cAsyncBigFile*>(object->MoreMgr)->requestFile(D_002979F0[looks->Unknown34][1], 0x10, 0, 0);
            }
            if (((*reinterpret_cast<unsigned int*>(&flags) >> 5) & 1)) {
                slot->MoreIds[4] = reinterpret_cast<cAsyncBigFile*>(object->MoreMgr)->requestFile(D_00297EA0[looks->Unknown30], 0x10, 0, 0);
            }
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9AE8__14tUnknown1E8970i);
#ifdef SKIP_ASM
void tUnknown1E8970::func_001E9AE8(int index)
{
    ASSERT(static_cast<unsigned int>(index) < 8);
    ASSERT(Slots[index].State == 2);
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
            reinterpret_cast<cBoarder*>(rider)->dropModel();
        }
    }
    createRiderModels(slot);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", _GLOBAL_$I$initRiderTextures__14tUnknown1E8970Pci);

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
tUnknown1E8970Entry kRiderModelParts[52] = {
    { 0, reinterpret_cast<int>("BodyBasic5000"), 0, 1 }, { 0, reinterpret_cast<int>("BodyBasic2500"), 0, 1 },
    { 0, reinterpret_cast<int>("BodyBasic1200"), 0, 1 }, { 0, reinterpret_cast<int>("BodyBasic750"), 0, 1 },
    { 0, reinterpret_cast<int>("BodyShdw750"), 0, 1 }, { 12, reinterpret_cast<int>("KaoriPack5000"), 0, 1 },
    { 12, reinterpret_cast<int>("KaoriPack2500"), 0, 1 }, { 12, reinterpret_cast<int>("KaoriPack1200"), 0, 1 },
    { 12, reinterpret_cast<int>("KaoriPack750"), 0, 1 }, { 12, reinterpret_cast<int>("KaoriPackShdw750"), 0, 1 },
    { 16, reinterpret_cast<int>("ZoeSweater5000"), 0, 1 }, { 16, reinterpret_cast<int>("ZoeSweater2500"), 0, 1 },
    { 16, reinterpret_cast<int>("ZoeSweater1200"), 0, 1 }, { 16, reinterpret_cast<int>("ZoeSweater750"), 0, 1 },
    { 16, reinterpret_cast<int>("ZoeSweaterShdw750"), 0, 1 }, { 3, reinterpret_cast<int>("GloveBasic5000"), 0, 0 },
    { 3, reinterpret_cast<int>("GloveBasic2500"), 0, 0 }, { 3, reinterpret_cast<int>("GloveBasic1200"), 0, 0 },
    { 3, reinterpret_cast<int>("GloveBasic750"), 0, 0 }, { 3, reinterpret_cast<int>("GloveShdw750"), 0, 0 },
    { 1, reinterpret_cast<int>("Bx"), 0, 1 }, { 1, reinterpret_cast<int>("Fr"), 0, 1 },
    { 1, reinterpret_cast<int>("Al"), 0, 1 }, { 1, reinterpret_cast<int>("BxGoofy"), 0, 1 },
    { 1, reinterpret_cast<int>("FrGoofy"), 0, 1 }, { 1, reinterpret_cast<int>("AlGoofy"), 0, 1 },
    { 1, reinterpret_cast<int>("ShdwBx"), 0, 1 }, { 1, reinterpret_cast<int>("ShdwFr"), 0, 1 },
    { 1, reinterpret_cast<int>("ShdwAl"), 0, 1 }, { 1, reinterpret_cast<int>("ShdwBx"), 0, 1 },
    { 1, reinterpret_cast<int>("ShdwFr"), 0, 1 }, { 1, reinterpret_cast<int>("ShdwAlGoofy"), 0, 1 },
    { 11, reinterpret_cast<int>("KaoriHair5000"), 0, 1 }, { 11, reinterpret_cast<int>("KaoriHair2500"), 0, 1 },
    { 11, reinterpret_cast<int>("KaoriHair1200"), 0, 1 }, { 11, reinterpret_cast<int>("KaoriHair750"), 0, 1 },
    { 11, reinterpret_cast<int>("KaoriHairShdw750"), 0, 1 }, { 7, reinterpret_cast<int>("Elise2nd5000"), 0, 1 },
    { 7, reinterpret_cast<int>("Elise2nd2500"), 0, 1 }, { 7, reinterpret_cast<int>("Elise2nd1200"), 0, 1 },
    { 7, reinterpret_cast<int>("Elise2nd750"), 0, 1 }, { 7, reinterpret_cast<int>("Elise2ndShdw750"), 0, 1 },
    { 15, reinterpret_cast<int>("ZoeHair5000"), 0, 1 }, { 15, reinterpret_cast<int>("ZoeHair2500"), 0, 1 },
    { 15, reinterpret_cast<int>("ZoeHair1200"), 0, 1 }, { 15, reinterpret_cast<int>("ZoeHair750"), 0, 1 },
    { 15, reinterpret_cast<int>("ZoeHairShdw750"), 0, 1 }, { 2, reinterpret_cast<int>("HeadBasic5000"), 1, 1 },
    { 2, reinterpret_cast<int>("HeadBasic2500"), 0, 0 }, { 2, reinterpret_cast<int>("HeadBasic1200"), 0, 0 },
    { 2, reinterpret_cast<int>("HeadBasic750"), 0, 0 }, { 2, reinterpret_cast<int>("HeadShdw750"), 0, 0 },
};

int kRiderPartLods[16][5][3] = {
    { { 0, 52, 15 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 0, 5, 15 }, { 1, 6, 16 }, { 2, 7, 17 }, { 3, 8, 18 }, { 4, 9, 19 } },
    { { 0, 52, 15 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 0, 52, 15 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 0, 52, 15 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 0, 10, 15 }, { 1, 11, 16 }, { 2, 12, 17 }, { 3, 13, 18 }, { 4, 14, 19 } },
    { { 0, 52, 15 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 0, 52, 15 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 1, 52, 16 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 1, 52, 16 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 1, 52, 16 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 1, 52, 16 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 1, 52, 16 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 1, 52, 16 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 1, 52, 16 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 1, 52, 16 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
};

// The model files of each entry.
const char* D_00297850[16][2] = {
    { "|data/char/models/hiro_body_hi.mpf", "|data/char/models/hiro_body_lo.mpf" },
    { "|data/char/models/kaori_body_hi.mpf", "|data/char/models/kaori_body_lo.mpf" },
    { "|data/char/models/jurgen_body_hi.mpf", "|data/char/models/jurgen_body_lo.mpf" },
    { "|data/char/models/mac_body_hi.mpf", "|data/char/models/mac_body_lo.mpf" },
    { "|data/char/models/moby_body_hi.mpf", "|data/char/models/moby_body_lo.mpf" },
    { "|data/char/models/zoe_body_hi.mpf", "|data/char/models/zoe_body_lo.mpf" },
    { "|data/char/models/jp_body_hi.mpf", "|data/char/models/jp_body_lo.mpf" },
    { "|data/char/models/elise_body_hi.mpf", "|data/char/models/elise_body_lo.mpf" },
    { "|data/char/models/m_small_body_lo.mpf", "|data/char/models/m_small_body_lo.mpf" },
    { "|data/char/models/m_med_body_lo.mpf", "|data/char/models/m_med_body_lo.mpf" },
    { "|data/char/models/m_large_body_lo.mpf", "|data/char/models/m_large_body_lo.mpf" },
    { "|data/char/models/f_small_body_lo.mpf", "|data/char/models/f_small_body_lo.mpf" },
    { "|data/char/models/f_med_body_lo.mpf", "|data/char/models/f_med_body_lo.mpf" },
    { "|data/char/models/f_large_body_lo.mpf", "|data/char/models/f_large_body_lo.mpf" },
    { "|data/char/models/mike_body_lo.mpf", "|data/char/models/mike_body_lo.mpf" },
    { "|data/char/models/razel_body_lo.mpf", "|data/char/models/razel_body_lo.mpf" },
};

const char* D_002978D0[36][2] = {
    { "|data/char/models/hiro_head_hi.mpf", "|data/char/models/hiro_head_lo.mpf" },
    { "|data/char/models/kaori_head_hi.mpf", "|data/char/models/kaori_head_lo.mpf" },
    { "|data/char/models/jurgen_head_hi.mpf", "|data/char/models/jurgen_head_lo.mpf" },
    { "|data/char/models/mac_head_hi.mpf", "|data/char/models/mac_head_lo.mpf" },
    { "|data/char/models/moby_head_hi.mpf", "|data/char/models/moby_head_lo.mpf" },
    { "|data/char/models/zoe_head_hi.mpf", "|data/char/models/zoe_head_lo.mpf" },
    { "|data/char/models/jp_head_hi.mpf", "|data/char/models/jp_head_lo.mpf" },
    { "|data/char/models/elise_head_hi.mpf", "|data/char/models/elise_head_lo.mpf" },
    { "|data/char/models/hiro_team_head_hi.mpf", "|data/char/models/hiro_team_head_lo.mpf" },
    { "|data/char/models/kaori_team_head_hi.mpf", "|data/char/models/kaori_team_head_lo.mpf" },
    { "|data/char/models/jurgen_team_head_hi.mpf", "|data/char/models/jurgen_team_head_lo.mpf" },
    { "|data/char/models/mac_team_head_hi.mpf", "|data/char/models/mac_team_head_lo.mpf" },
    { "|data/char/models/moby_team_head_hi.mpf", "|data/char/models/moby_team_head_lo.mpf" },
    { "|data/char/models/zoe_team_head_hi.mpf", "|data/char/models/zoe_team_head_lo.mpf" },
    { "|data/char/models/jp_team_head_hi.mpf", "|data/char/models/jp_team_head_lo.mpf" },
    { "|data/char/models/elise_team_head_hi.mpf", "|data/char/models/elise_team_head_lo.mpf" },
    { "|data/char/models/m_ffs_lo.mpf", "|data/char/models/m_ffs_lo.mpf" },
    { "|data/char/models/m_knk_lo.mpf", "|data/char/models/m_knk_lo.mpf" },
    { "|data/char/models/m_mot_lo.mpf", "|data/char/models/m_mot_lo.mpf" },
    { "|data/char/models/m_spd_lo.mpf", "|data/char/models/m_spd_lo.mpf" },
    { "|data/char/models/f_ffs_lo.mpf", "|data/char/models/f_ffs_lo.mpf" },
    { "|data/char/models/f_knk_lo.mpf", "|data/char/models/f_knk_lo.mpf" },
    { "|data/char/models/f_mot_lo.mpf", "|data/char/models/f_mot_lo.mpf" },
    { "|data/char/models/f_spd_lo.mpf", "|data/char/models/f_spd_lo.mpf" },
    { "|data/char/models/m_large_ffs_lo.mpf", "|data/char/models/m_large_ffs_lo.mpf" },
    { "|data/char/models/m_large_knk_lo.mpf", "|data/char/models/m_large_knk_lo.mpf" },
    { "|data/char/models/m_large_mot_lo.mpf", "|data/char/models/m_large_mot_lo.mpf" },
    { "|data/char/models/m_large_spd_lo.mpf", "|data/char/models/m_large_spd_lo.mpf" },
    { "|data/char/models/f_ballcap_lo.mpf", "|data/char/models/f_ballcap_lo.mpf" },
    { "|data/char/models/f_toque_lo.mpf", "|data/char/models/f_toque_lo.mpf" },
    { "|data/char/models/m_ballcap_lo.mpf", "|data/char/models/m_ballcap_lo.mpf" },
    { "|data/char/models/m_toque_lo.mpf", "|data/char/models/m_toque_lo.mpf" },
    { "|data/char/models/m_large_ballcap_lo.mpf", "|data/char/models/m_large_ballcap_lo.mpf" },
    { "|data/char/models/m_large_toque_lo.mpf", "|data/char/models/m_large_toque_lo.mpf" },
    { "|data/char/models/mike_head_lo.mpf", "|data/char/models/mike_head_lo.mpf" },
    { "|data/char/models/razel_head_lo.mpf", "|data/char/models/razel_head_lo.mpf" },
};

const char* D_002979F0[66][2] = {
    { "|data/char/textures/m_rammstein_suit.ssh", "|data/char/textures/rammstein_boot.ssh" },
    { "|data/char/textures/m_volt_suit.ssh", "|data/char/textures/volt_boot.ssh" },
    { "|data/char/textures/m_vite_suit.ssh", "|data/char/textures/vite_boot.ssh" },
    { "|data/char/textures/m_jacked_suit.ssh", "|data/char/textures/jacked_boot.ssh" },
    { "|data/char/textures/m_kikomota_suit.ssh", "|data/char/textures/kikomota_boot.ssh" },
    { "|data/char/textures/m_omatic_suit.ssh", "|data/char/textures/omatic_boot.ssh" },
    { "|data/char/textures/m_peel_suit.ssh", "|data/char/textures/peel_boot.ssh" },
    { "|data/char/textures/m_merqury_suit.ssh", "|data/char/textures/merqury_boot.ssh" },
    { "|data/char/textures/f_rammstein_suit.ssh", "|data/char/textures/rammstein_boot.ssh" },
    { "|data/char/textures/f_volt_suit.ssh", "|data/char/textures/volt_boot.ssh" },
    { "|data/char/textures/f_vite_suit.ssh", "|data/char/textures/vite_boot.ssh" },
    { "|data/char/textures/f_jacked_suit.ssh", "|data/char/textures/jacked_boot.ssh" },
    { "|data/char/textures/f_kikomota_suit.ssh", "|data/char/textures/kikomota_boot.ssh" },
    { "|data/char/textures/f_omatic_suit.ssh", "|data/char/textures/omatic_boot.ssh" },
    { "|data/char/textures/f_peel_suit.ssh", "|data/char/textures/peel_boot.ssh" },
    { "|data/char/textures/f_merqury_suit.ssh", "|data/char/textures/merqury_boot.ssh" },
    { "|data/char/textures/hiro1_suit.ssh", "|data/char/textures/hiro1_boot.ssh" },
    { "|data/char/textures/hiro2_suit.ssh", "|data/char/textures/hiro2_boot.ssh" },
    { "|data/char/textures/hiro3_suit.ssh", "|data/char/textures/hiro3_boot.ssh" },
    { "|data/char/textures/hiro4_suit.ssh", "|data/char/textures/hiro4_boot.ssh" },
    { "|data/char/textures/kaori1_suit.ssh", "|data/char/textures/kaori1_boot.ssh" },
    { "|data/char/textures/kaori2_suit.ssh", "|data/char/textures/kaori2_boot.ssh" },
    { "|data/char/textures/kaori3_suit.ssh", "|data/char/textures/kaori3_boot.ssh" },
    { "|data/char/textures/kaori4_suit.ssh", "|data/char/textures/kaori4_boot.ssh" },
    { "|data/char/textures/jurgen1_suit.ssh", "|data/char/textures/jurgen1_boot.ssh" },
    { "|data/char/textures/jurgen2_suit.ssh", "|data/char/textures/jurgen2_boot.ssh" },
    { "|data/char/textures/jurgen3_suit.ssh", "|data/char/textures/jurgen3_boot.ssh" },
    { "|data/char/textures/jurgen4_suit.ssh", "|data/char/textures/jurgen4_boot.ssh" },
    { "|data/char/textures/mac1_suit.ssh", "|data/char/textures/mac1_boot.ssh" },
    { "|data/char/textures/mac2_suit.ssh", "|data/char/textures/mac2_boot.ssh" },
    { "|data/char/textures/mac3_suit.ssh", "|data/char/textures/mac3_boot.ssh" },
    { "|data/char/textures/mac4_suit.ssh", "|data/char/textures/mac4_boot.ssh" },
    { "|data/char/textures/moby1_suit.ssh", "|data/char/textures/moby1_boot.ssh" },
    { "|data/char/textures/moby2_suit.ssh", "|data/char/textures/moby2_boot.ssh" },
    { "|data/char/textures/moby3_suit.ssh", "|data/char/textures/moby3_boot.ssh" },
    { "|data/char/textures/moby4_suit.ssh", "|data/char/textures/moby4_boot.ssh" },
    { "|data/char/textures/zoe1_suit.ssh", "|data/char/textures/zoe1_boot.ssh" },
    { "|data/char/textures/zoe2_suit.ssh", "|data/char/textures/zoe2_boot.ssh" },
    { "|data/char/textures/zoe3_suit.ssh", "|data/char/textures/zoe3_boot.ssh" },
    { "|data/char/textures/zoe4_suit.ssh", "|data/char/textures/zoe4_boot.ssh" },
    { "|data/char/textures/jp1_suit.ssh", "|data/char/textures/jp1_boot.ssh" },
    { "|data/char/textures/jp2_suit.ssh", "|data/char/textures/jp2_boot.ssh" },
    { "|data/char/textures/jp3_suit.ssh", "|data/char/textures/jp3_boot.ssh" },
    { "|data/char/textures/jp4_suit.ssh", "|data/char/textures/jp4_boot.ssh" },
    { "|data/char/textures/elise1_suit.ssh", "|data/char/textures/elise1_boot.ssh" },
    { "|data/char/textures/elise2_suit.ssh", "|data/char/textures/elise2_boot.ssh" },
    { "|data/char/textures/elise3_suit.ssh", "|data/char/textures/elise3_boot.ssh" },
    { "|data/char/textures/elise4_suit.ssh", "|data/char/textures/elise4_boot.ssh" },
    { "|data/char/textures/m_npc1_suit.ssh", "|data/char/textures/m_npc1_boot.ssh" },
    { "|data/char/textures/m_npc2_suit.ssh", "|data/char/textures/m_npc2_boot.ssh" },
    { "|data/char/textures/m_npc3_suit.ssh", "|data/char/textures/m_npc3_boot.ssh" },
    { "|data/char/textures/m_npc4_suit.ssh", "|data/char/textures/m_npc4_boot.ssh" },
    { "|data/char/textures/m_npc5_suit.ssh", "|data/char/textures/m_npc5_boot.ssh" },
    { "|data/char/textures/m_npc6_suit.ssh", "|data/char/textures/m_npc6_boot.ssh" },
    { "|data/char/textures/m_npc7_suit.ssh", "|data/char/textures/m_npc7_boot.ssh" },
    { "|data/char/textures/m_npc8_suit.ssh", "|data/char/textures/m_npc8_boot.ssh" },
    { "|data/char/textures/m_npc9_suit.ssh", "|data/char/textures/m_npc9_boot.ssh" },
    { "|data/char/textures/m_npc10_suit.ssh", "|data/char/textures/m_npc10_boot.ssh" },
    { "|data/char/textures/f_npc1_suit.ssh", "|data/char/textures/f_npc1_boot.ssh" },
    { "|data/char/textures/f_npc2_suit.ssh", "|data/char/textures/f_npc2_boot.ssh" },
    { "|data/char/textures/f_npc3_suit.ssh", "|data/char/textures/f_npc3_boot.ssh" },
    { "|data/char/textures/f_npc4_suit.ssh", "|data/char/textures/f_npc4_boot.ssh" },
    { "|data/char/textures/f_npc5_suit.ssh", "|data/char/textures/f_npc5_boot.ssh" },
    { "|data/char/textures/f_npc6_suit.ssh", "|data/char/textures/f_npc6_boot.ssh" },
    { "|data/char/textures/mike1_suit.ssh", "|data/char/textures/mike1_boot.ssh" },
    { "|data/char/textures/mike1_suit.ssh", "|data/char/textures/mike1_boot.ssh" },
};

const char* D_00297C00[42][4] = {
    { "|data/char/textures/hiro_face.ssh", "|data/char/textures/hiro_hair.ssh", "|data/char/textures/hiro_head.ssh", "|data/char/textures/hiro_helm.ssh" },
    { "|data/char/textures/kaori_face.ssh", "|data/char/textures/kaori_hair.ssh", "|data/char/textures/kaori_head.ssh", "|data/char/textures/kaori_helm.ssh" },
    { "|data/char/textures/jurgen_face.ssh", "|data/char/textures/jurgen_hair.ssh", "|data/char/textures/jurgen_head.ssh", "|data/char/textures/jurgen_helm.ssh" },
    { "|data/char/textures/mac_face.ssh", "|data/char/textures/mac_hair.ssh", "|data/char/textures/mac_head.ssh", "|data/char/textures/mac_helm.ssh" },
    { "|data/char/textures/moby_face.ssh", "|data/char/textures/moby_hair.ssh", "|data/char/textures/moby_head.ssh", "|data/char/textures/moby_helm.ssh" },
    { "|data/char/textures/zoe_face.ssh", "|data/char/textures/zoe_hair.ssh", "|data/char/textures/zoe_head.ssh", "|data/char/textures/zoe_helm.ssh" },
    { "|data/char/textures/jp_face.ssh", "|data/char/textures/jp_hair.ssh", "|data/char/textures/jp_head.ssh", "|data/char/textures/jp_helm.ssh" },
    { "|data/char/textures/elise_face.ssh", "|data/char/textures/elise_hair.ssh", "|data/char/textures/elise_head.ssh", "|data/char/textures/elise_helm.ssh" },
    { "|data/char/textures/m_mot1_head.ssh", "|data/char/textures/rammstein_helm.ssh", "|data/char/textures/m_mot1_head.ssh", "|data/char/textures/rammstein_helm.ssh" },
    { "|data/char/textures/ffs_head.ssh", "|data/char/textures/volt_helm.ssh", "|data/char/textures/ffs_head.ssh", "|data/char/textures/volt_helm.ssh" },
    { "|data/char/textures/m_mot2_head.ssh", "|data/char/textures/vite_helm.ssh", "|data/char/textures/m_mot2_head.ssh", "|data/char/textures/vite_helm.ssh" },
    { "|data/char/textures/ffs_head.ssh", "|data/char/textures/jacked_helm.ssh", "|data/char/textures/ffs_head.ssh", "|data/char/textures/jacked_helm.ssh" },
    { "|data/char/textures/ffs_head.ssh", "|data/char/textures/kikomota_helm.ssh", "|data/char/textures/ffs_head.ssh", "|data/char/textures/kikomota_helm.ssh" },
    { "|data/char/textures/m_knk_head.ssh", "|data/char/textures/omatic_helm.ssh", "|data/char/textures/m_knk_head.ssh", "|data/char/textures/omatic_helm.ssh" },
    { "|data/char/textures/m_mot3_head.ssh", "|data/char/textures/peel_helm.ssh", "|data/char/textures/m_mot3_head.ssh", "|data/char/textures/peel_helm.ssh" },
    { "|data/char/textures/m_spd_head.ssh", "|data/char/textures/merqury_helm.ssh", "|data/char/textures/m_spd_head.ssh", "|data/char/textures/merqury_helm.ssh" },
    { "|data/char/textures/f_mot_head.ssh", "|data/char/textures/rammstein_helm.ssh", "|data/char/textures/f_mot_head.ssh", "|data/char/textures/rammstein_helm.ssh" },
    { "|data/char/textures/ffs_head.ssh", "|data/char/textures/volt_helm.ssh", "|data/char/textures/ffs_head.ssh", "|data/char/textures/volt_helm.ssh" },
    { "|data/char/textures/f_mot_head.ssh", "|data/char/textures/vite_helm.ssh", "|data/char/textures/f_mot_head.ssh", "|data/char/textures/vite_helm.ssh" },
    { "|data/char/textures/ffs_head.ssh", "|data/char/textures/jacked_helm.ssh", "|data/char/textures/ffs_head.ssh", "|data/char/textures/jacked_helm.ssh" },
    { "|data/char/textures/ffs_head.ssh", "|data/char/textures/kikomota_helm.ssh", "|data/char/textures/ffs_head.ssh", "|data/char/textures/kikomota_helm.ssh" },
    { "|data/char/textures/f_knk_head.ssh", "|data/char/textures/omatic_helm.ssh", "|data/char/textures/f_knk_head.ssh", "|data/char/textures/omatic_helm.ssh" },
    { "|data/char/textures/f_mot_head.ssh", "|data/char/textures/peel_helm.ssh", "|data/char/textures/f_mot_head.ssh", "|data/char/textures/peel_helm.ssh" },
    { "|data/char/textures/f_spd_head.ssh", "|data/char/textures/merqury_helm.ssh", "|data/char/textures/f_spd_head.ssh", "|data/char/textures/merqury_helm.ssh" },
    { "|data/char/textures/m_mot1_head.ssh", "|data/char/textures/m_npc1_helm.ssh", "|data/char/textures/m_mot1_head.ssh", "|data/char/textures/m_npc1_helm.ssh" },
    { "|data/char/textures/m_knk_head.ssh", "|data/char/textures/m_npc2_helm.ssh", "|data/char/textures/m_knk_head.ssh", "|data/char/textures/m_npc2_helm.ssh" },
    { "|data/char/textures/m_knk_head.ssh", "|data/char/textures/m_npc3_helm.ssh", "|data/char/textures/m_knk_head.ssh", "|data/char/textures/m_npc3_helm.ssh" },
    { "|data/char/textures/m_ballcap_head.ssh", "|data/char/textures/m_npc4_helm.ssh", "|data/char/textures/m_ballcap_head.ssh", "|data/char/textures/m_npc4_helm.ssh" },
    { "|data/char/textures/m_ballcap_head.ssh", "|data/char/textures/m_npc5_helm.ssh", "|data/char/textures/m_ballcap_head.ssh", "|data/char/textures/m_npc5_helm.ssh" },
    { "|data/char/textures/m_mot1_head.ssh", "|data/char/textures/m_npc6_helm.ssh", "|data/char/textures/m_mot1_head.ssh", "|data/char/textures/m_npc6_helm.ssh" },
    { "|data/char/textures/m_ballcap_head.ssh", "|data/char/textures/m_npc7_helm.ssh", "|data/char/textures/m_ballcap_head.ssh", "|data/char/textures/m_npc7_helm.ssh" },
    { "|data/char/textures/m_toque_head.ssh", "|data/char/textures/m_npc8_helm.ssh", "|data/char/textures/m_toque_head.ssh", "|data/char/textures/m_npc8_helm.ssh" },
    { "|data/char/textures/m_mot1_head.ssh", "|data/char/textures/m_npc9_helm.ssh", "|data/char/textures/m_mot1_head.ssh", "|data/char/textures/m_npc9_helm.ssh" },
    { "|data/char/textures/m_toque_head.ssh", "|data/char/textures/m_npc10_helm.ssh", "|data/char/textures/m_toque_head.ssh", "|data/char/textures/m_npc10_helm.ssh" },
    { "|data/char/textures/f_toque_head.ssh", "|data/char/textures/f_npc1_helm.ssh", "|data/char/textures/f_toque_head.ssh", "|data/char/textures/f_npc1_helm.ssh" },
    { "|data/char/textures/f_mot_head.ssh", "|data/char/textures/f_npc2_helm.ssh", "|data/char/textures/f_mot_head.ssh", "|data/char/textures/f_npc2_helm.ssh" },
    { "|data/char/textures/f_toque_head.ssh", "|data/char/textures/f_npc3_helm.ssh", "|data/char/textures/f_toque_head.ssh", "|data/char/textures/f_npc3_helm.ssh" },
    { "|data/char/textures/f_knk_head.ssh", "|data/char/textures/f_npc4_helm.ssh", "|data/char/textures/f_knk_head.ssh", "|data/char/textures/f_npc4_helm.ssh" },
    { "|data/char/textures/f_ballcap_head.ssh", "|data/char/textures/f_npc5_helm.ssh", "|data/char/textures/f_ballcap_head.ssh", "|data/char/textures/f_npc5_helm.ssh" },
    { "|data/char/textures/f_toque_head.ssh", "|data/char/textures/f_npc6_helm.ssh", "|data/char/textures/f_toque_head.ssh", "|data/char/textures/f_npc6_helm.ssh" },
    { "|data/char/textures/mike_head.ssh", "|data/char/textures/mike_helm.ssh", "|data/char/textures/mike_head.ssh", "|data/char/textures/mike_helm.ssh" },
    { "|data/char/textures/mike_head.ssh", "|data/char/textures/mike_helm.ssh", "|data/char/textures/mike_head.ssh", "|data/char/textures/mike_helm.ssh" },
};

// The boards' texture files.
const char* D_00297EA0[116] = {
    "|data/char/textures/hiro1_bord.ssh", "|data/char/textures/hiro2_bord.ssh",
    "|data/char/textures/hiro3_bord.ssh", "|data/char/textures/hiro4_bord.ssh",
    "|data/char/textures/hiro5_bord.ssh", "|data/char/textures/hiro6_bord.ssh",
    "|data/char/textures/hiro7_bord.ssh", "|data/char/textures/hiro8_bord.ssh",
    "|data/char/textures/hiro9_bord.ssh", "|data/char/textures/hiro10_bord.ssh",
    "|data/char/textures/hiro11_bord.ssh", "|data/char/textures/kaori1_bord.ssh",
    "|data/char/textures/kaori2_bord.ssh", "|data/char/textures/kaori3_bord.ssh",
    "|data/char/textures/kaori4_bord.ssh", "|data/char/textures/kaori5_bord.ssh",
    "|data/char/textures/kaori6_bord.ssh", "|data/char/textures/kaori7_bord.ssh",
    "|data/char/textures/kaori8_bord.ssh", "|data/char/textures/kaori9_bord.ssh",
    "|data/char/textures/kaori10_bord.ssh", "|data/char/textures/kaori11_bord.ssh",
    "|data/char/textures/jurgen1_bord.ssh", "|data/char/textures/jurgen2_bord.ssh",
    "|data/char/textures/jurgen3_bord.ssh", "|data/char/textures/jurgen4_bord.ssh",
    "|data/char/textures/jurgen5_bord.ssh", "|data/char/textures/jurgen6_bord.ssh",
    "|data/char/textures/jurgen7_bord.ssh", "|data/char/textures/jurgen8_bord.ssh",
    "|data/char/textures/jurgen9_bord.ssh", "|data/char/textures/jurgen10_bord.ssh",
    "|data/char/textures/jurgen11_bord.ssh", "|data/char/textures/mac1_bord.ssh",
    "|data/char/textures/mac2_bord.ssh", "|data/char/textures/mac3_bord.ssh", "|data/char/textures/mac4_bord.ssh",
    "|data/char/textures/mac5_bord.ssh", "|data/char/textures/mac6_bord.ssh", "|data/char/textures/mac7_bord.ssh",
    "|data/char/textures/mac8_bord.ssh", "|data/char/textures/mac9_bord.ssh", "|data/char/textures/mac10_bord.ssh",
    "|data/char/textures/mac11_bord.ssh", "|data/char/textures/moby1_bord.ssh",
    "|data/char/textures/moby2_bord.ssh", "|data/char/textures/moby3_bord.ssh",
    "|data/char/textures/moby4_bord.ssh", "|data/char/textures/moby5_bord.ssh",
    "|data/char/textures/moby6_bord.ssh", "|data/char/textures/moby7_bord.ssh",
    "|data/char/textures/moby8_bord.ssh", "|data/char/textures/moby9_bord.ssh",
    "|data/char/textures/moby10_bord.ssh", "|data/char/textures/moby11_bord.ssh",
    "|data/char/textures/zoe1_bord.ssh", "|data/char/textures/zoe2_bord.ssh", "|data/char/textures/zoe3_bord.ssh",
    "|data/char/textures/zoe4_bord.ssh", "|data/char/textures/zoe5_bord.ssh", "|data/char/textures/zoe6_bord.ssh",
    "|data/char/textures/zoe7_bord.ssh", "|data/char/textures/zoe8_bord.ssh", "|data/char/textures/zoe9_bord.ssh",
    "|data/char/textures/zoe10_bord.ssh", "|data/char/textures/zoe11_bord.ssh", "|data/char/textures/jp1_bord.ssh",
    "|data/char/textures/jp2_bord.ssh", "|data/char/textures/jp3_bord.ssh", "|data/char/textures/jp4_bord.ssh",
    "|data/char/textures/jp5_bord.ssh", "|data/char/textures/jp6_bord.ssh", "|data/char/textures/jp7_bord.ssh",
    "|data/char/textures/jp8_bord.ssh", "|data/char/textures/jp9_bord.ssh", "|data/char/textures/jp10_bord.ssh",
    "|data/char/textures/jp11_bord.ssh", "|data/char/textures/elise1_bord.ssh",
    "|data/char/textures/elise2_bord.ssh", "|data/char/textures/elise3_bord.ssh",
    "|data/char/textures/elise4_bord.ssh", "|data/char/textures/elise5_bord.ssh",
    "|data/char/textures/elise6_bord.ssh", "|data/char/textures/elise7_bord.ssh",
    "|data/char/textures/elise8_bord.ssh", "|data/char/textures/elise9_bord.ssh",
    "|data/char/textures/elise10_bord.ssh", "|data/char/textures/elise11_bord.ssh",
    "|data/char/textures/rammstein_bord.ssh", "|data/char/textures/volt_bord.ssh",
    "|data/char/textures/vite_bord.ssh", "|data/char/textures/jacked_bord.ssh",
    "|data/char/textures/kikomota_bord.ssh", "|data/char/textures/omatic_bord.ssh",
    "|data/char/textures/peel_bord.ssh", "|data/char/textures/merqury_bord.ssh",
    "|data/char/textures/m_npc1_bord.ssh", "|data/char/textures/m_npc2_bord.ssh",
    "|data/char/textures/m_npc3_bord.ssh", "|data/char/textures/m_npc4_bord.ssh",
    "|data/char/textures/m_npc5_bord.ssh", "|data/char/textures/m_npc6_bord.ssh",
    "|data/char/textures/m_npc7_bord.ssh", "|data/char/textures/m_npc8_bord.ssh",
    "|data/char/textures/m_npc9_bord.ssh", "|data/char/textures/m_npc10_bord.ssh",
    "|data/char/textures/f_npc1_bord.ssh", "|data/char/textures/f_npc2_bord.ssh",
    "|data/char/textures/f_npc3_bord.ssh", "|data/char/textures/f_npc4_bord.ssh",
    "|data/char/textures/f_npc5_bord.ssh", "|data/char/textures/f_npc6_bord.ssh",
    "|data/char/textures/m_npc9_bord.ssh", "|data/char/textures/m_npc1_bord.ssh",
    "|data/char/textures/m_npc1_bord.ssh", 0,
};
#endif

#ifdef SKIP_ASM
// The unit's small variables.
const char* kBoardModelFile = "|data/char/models/board.mpf";
#endif
