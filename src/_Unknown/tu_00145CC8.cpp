// Descriptive file name (the real one isn't known): the animation playback classes and the anim bank loading.
#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00145CC8.h"
#include "bxassert.h"
#include "memfill.h"
#include "realmem.h"
#include "ui/overlaycolours.h"

cUnknown146910 D_002795B8;
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00145CC8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146290__12cUnknownPool);
#ifdef SKIP_ASM
void cUnknownPool::func_00146290()
{
    ASSERT(Items == 0);
    init();
    Items = new ("MemPool", 0) void*[150];
    Top = Items + 149;
    for (int i = 0; i < 150; i++) {
        Items[i] = getItem(i);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146348__12cUnknownPool);
#ifdef SKIP_ASM
void cUnknownPool::func_00146348()
{
    purge();
    if (Items != 0) {
        delete[] Items;
        Items = 0;
    }
    Top = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146398__12cUnknownPool);
#ifdef SKIP_ASM
// 99.5%: differs from retail; not analysed
void* cUnknownPool::func_00146398()
{
    ASSERT(Items <= Top);
    void* item = *Top;
    reset(item);
    Top--;
    return item;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001463F8__12cUnknownPoolPv);
#ifdef SKIP_ASM
void cUnknownPool::func_001463F8(void* item)
{
    if (item != 0) {
        *++Top = item;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146418__12cUnknownPool);
#ifdef SKIP_ASM
void* cUnknownPool::func_00146418()
{
    return func_00146398();
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146438__12cUnknownPoolPv);
#ifdef SKIP_ASM
void cUnknownPool::func_00146438(void* item)
{
    func_001463F8(item);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", init__14cUnknown149238);
#ifdef SKIP_ASM
void cUnknown149238::init()
{
    ASSERT(Objects == 0);
    Objects = new ("SkAnmPool", 0) cUnknown147658[150];
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", purge__14cUnknown149238);
#ifdef SKIP_ASM
void cUnknown149238::purge()
{
    if (Objects != 0) {
        delete[] Objects;
        Objects = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", getItem__14cUnknown149238i);
#ifdef SKIP_ASM
void* cUnknown149238::getItem(int index)
{
    ASSERT(index < 150);
    return &Objects[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", reset__14cUnknown149238Pv);
#ifdef SKIP_ASM
void cUnknown149238::reset(void* item)
{
    MEM_fill(item, 0, sizeof(cUnknown147658));
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146538__12cUnknownPool);
#ifdef SKIP_ASM
void* cUnknownPool::func_00146538()
{
    return func_00146398();
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146558__12cUnknownPoolPv);
#ifdef SKIP_ASM
void cUnknownPool::func_00146558(void* item)
{
    func_001463F8(item);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146560);

INCLUDE_ASM("_Unknown/tu_00145CC8", purge__14cUnknown149218);
#ifdef SKIP_ASM
void cUnknown149218::purge()
{
    if (Objects != 0) {
        delete[] Objects;
        Objects = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", getItem__14cUnknown149218i);
#ifdef SKIP_ASM
void* cUnknown149218::getItem(int index)
{
    ASSERT(index < 150);
    return Objects + index * 0x240;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", reset__14cUnknown149218Pv);
#ifdef SKIP_ASM
void cUnknown149218::reset(void* item)
{
    static_cast<cUnknownClipObject*>(item)->func_01();
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001466F8__17tUnknownAnimEntryi);
#ifdef SKIP_ASM
char* tUnknownAnimEntry::func_001466F8(int index)
{
    return Data + *reinterpret_cast<int*>(reinterpret_cast<char*>(&Clips[index]) + 0x30);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146718__17tUnknownAnimEntryiP14cUnknown147658);
#ifdef SKIP_ASM
// 93.2%: the clip pointer and the data pointer are computed in other registers
void tUnknownAnimEntry::func_00146718(int index, cUnknown147658* state)
{
    tUnknownClipInfo* clip = &Clips[index];
    ASSERT((clip->Unknown0C >> 15 & 0xF) < 10);
    char* data = 0;
    if (clip->Unknown08 != 0) {
        data = Data + clip->Unknown04;
    }
    state->UnknownBC = data;
    state->Unknown08 = clip;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146760__17tUnknownAnimEntryPCci);
#ifdef SKIP_ASM
void tUnknownAnimEntry::func_00146760(const char* name, int flags)
{
    if (File == 0) {
        func_001467B0(static_cast<tUnknownAnimFile*>(func_00237128(name, flags)));
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001467B0__17tUnknownAnimEntryP16tUnknownAnimFile);
#ifdef SKIP_ASM
void tUnknownAnimEntry::func_001467B0(tUnknownAnimFile* file)
{
    ASSERT(File == 0);
    File = file;
    ASSERT(File->Type == 9);
    Clips = reinterpret_cast<tUnknownClipInfo*>(reinterpret_cast<char*>(file) + file->ClipOffset);
    Data = reinterpret_cast<char*>(file) + file->DataOffset;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001467E0__17tUnknownAnimEntry);
#ifdef SKIP_ASM
void tUnknownAnimEntry::func_001467E0()
{
    if (File != 0) {
        REAL__MEM_free(File);
    }
    File = 0;
    Clips = 0;
    Data = 0;
    Handle = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146828__17tUnknownAnimEntryP13cAsyncBigFile);
#ifdef SKIP_ASM
// 99.2%: differs from retail; not analysed
int tUnknownAnimEntry::func_00146828(cAsyncBigFile* archive)
{
    if (File != 0) {
        return 1;
    }
    if (archive->isDone(Handle)) {
        func_001467B0(reinterpret_cast<tUnknownAnimFile*>(archive->func_00219AC0(Handle, 0, "AsyncAnimData")));
        archive->release(Handle);
        Handle = -1;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001468D0__17tUnknownAnimEntryP13cAsyncBigFilePCci);
#ifdef SKIP_ASM
// 93.4%: the handle assertion and the call's arguments are set up in another order
void tUnknownAnimEntry::func_001468D0(cAsyncBigFile* archive, const char* name, int priority)
{
    ASSERT(Handle == -1);
    Handle = archive->func_002196A0(name, priority, 0, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", __14cUnknown146910);
#ifdef SKIP_ASM
// 65.5%: the constructor's loop over the banks and the two pool constructors are laid out differently
cUnknown146910::cUnknown146910()
{
    State = 0;
    MEM_fill(Loaded, 0, sizeof(Loaded));
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001469B8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146AC8__14cUnknown146910i);
#ifdef SKIP_ASM
int cUnknown146910::func_00146AC8(int index)
{
    Entries[index].func_00146760(D_00279898[index], 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146AF0__14cUnknown146910i);
#ifdef SKIP_ASM
// 99.6%: the operands of one address addition are the other way round
int cUnknown146910::func_00146AF0(int index)
{
    if (Loaded[index] == 0 && Entries[index].File == 0) {
        Entries[index].func_001468D0(&Archive, D_00279898[index], 0x10);
        Loaded[index] = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146B60__14cUnknown146910i);
#ifdef SKIP_ASM
// 91.7%: one address is set up one instruction later
void cUnknown146910::func_00146B60(int unused)
{
    for (int i = 0; i < 34; i++) {
        Entries[i].func_001467E0();
        Loaded[i] = 0;
    }
    State = 0;
    if (Archive.Unknown00 != 0) {
        Archive.func_002193F8();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146BF0__14cUnknown146910);
#ifdef SKIP_ASM
void cUnknown146910::func_00146BF0()
{
    PoolA.func_00146290();
    PoolB.func_00146290();
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146C20__14cUnknown146910);
#ifdef SKIP_ASM
void cUnknown146910::func_00146C20()
{
    PoolA.func_00146348();
    PoolB.func_00146348();
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146C50__14cUnknown146910);
#ifdef SKIP_ASM
int cUnknown146910::func_00146C50()
{
    int done = 1;
    if (State & 0x40) {
        for (int i = 0; i < 34; i++) {
            if (Loaded[i] != 0) {
                if (Entries[i].func_00146828(&Archive)) {
                    Loaded[i] = 0;
                } else {
                    done = 0;
                }
            }
        }
        if (done) {
            Archive.func_002193F8();
            State &= ~0x40;
        }
    }
    return done;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146D08__14cUnknown146910);
#ifdef SKIP_ASM
void cUnknown146910::func_00146D08()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146D10__14cUnknown146910);
#ifdef SKIP_ASM
// 81.5%: retail keeps the state constant in $s1 from the start; frame stores are in another order
int cUnknown146910::func_00146D10()
{
    if (State != 2) {
        D_002795B8.func_00146B60(0);
        State = 2;
        Archive.func_002193F0("data/char/anm.big", 0x10);
        State |= 0x40;
        func_00146AF0(7);
        func_00146AF0(10);
        func_00146AF0(13);
        func_00146AF0(16);
        func_00146AF0(19);
        func_00146AF0(23);
        func_00146AF0(26);
        return func_00146AF0(29);
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146DF0__14cUnknown146910);
#ifdef SKIP_ASM
// 81.1%: as func_00146D10
int cUnknown146910::func_00146DF0()
{
    if (State != 3) {
        func_00146B60(0);
        State = 3;
        Archive.func_002193F0("data/char/anm.big", 0x10);
        State |= 0x40;
        func_00146AF0(0);
        func_00146AF0(4);
        func_00146AF0(6);
        func_00146AF0(22);
        func_00146AF0(32);
        func_00146AF0(1);
        func_00146AF0(2);
        return func_00146AF0(3);
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146EC8__14cUnknown146910);
#ifdef SKIP_ASM
// 80.7%: as func_00146D10
int cUnknown146910::func_00146EC8()
{
    if (State != 4) {
        func_00146B60(0);
        State = 4;
        Archive.func_002193F0("data/char/anm.big", 0x10);
        State |= 0x40;
        func_00146AF0(0);
        func_00146AF0(4);
        func_00146AF0(6);
        func_00146AF0(22);
        func_00146AF0(32);
        func_00146AF0(1);
        func_00146AF0(2);
        func_00146AF0(3);
        return func_00146AF0(33);
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146FB0__14cUnknown146910);
#ifdef SKIP_ASM
// 83.6%: as func_00146D10
int cUnknown146910::func_00146FB0()
{
    if (State != 4) {
        func_00146B60(0);
        State = 4;
        Archive.func_002193F0("data/char/anm.big", 0x10);
        func_00146AC8(0);
        func_00146AC8(4);
        func_00146AC8(6);
        func_00146AC8(22);
        func_00146AC8(32);
        func_00146AC8(1);
        func_00146AC8(2);
        func_00146AC8(3);
        return func_00146AC8(33);
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147088__14cUnknown146910);
#ifdef SKIP_ASM
void cUnknown146910::func_00147088()
{
    if (State == 3) {
        return;
    }
    func_00146B60(0);
    State = 3;
    func_00146AC8(0);
    func_00146AC8(4);
    func_00146AC8(6);
    func_00146AC8(22);
    func_00146AC8(32);
    func_00146AC8(1);
    func_00146AC8(2);
    func_00146AC8(3);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147138__FPvi);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147438__FPv);
#ifdef SKIP_ASM
void func_00147438(void* self)
{
    func_00147138(self, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147440);

INCLUDE_ASM("_Unknown/tu_00145CC8", __14cUnknown147658);
#ifdef SKIP_ASM
cUnknown147658::cUnknown147658()
{
    UnknownBC = 0;
    Unknown08 = 0;
    Unknown04 = 0;
    Unknown00 = 0;
    MEM_fill(Unknown0C, 0, sizeof(Unknown0C));
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147658__14cUnknown147658ii);
#ifdef SKIP_ASM
void cUnknown147658::func_00147658(int index, int value)
{
    ASSERT(index < 8);
    Unknown0C[index] = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147670);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147828);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001478C8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001479A0__14cUnknown149138i);
#ifdef SKIP_ASM
void cUnknown149138::func_001479A0(int frames)
{
    float speed = Unknown10;
    float rate;
    if (speed < 0.0f) {
        rate = -speed;
        Unknown208 = 0;
    } else {
        func_00147CC8();
        rate = speed;
    }
    Unknown0C = rate * -30.0f / static_cast<float>(frames * 60);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147A28);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147B18);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147BF8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147CC8__14cUnknown149138);
#ifdef SKIP_ASM
void cUnknown149138::func_00147CC8()
{
    Unknown208 = static_cast<int>(Unknown224[0]->Unknown08->Count) - 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147CE8__FP14cUnknown149138);
#ifdef SKIP_ASM
// 90.9%: floating-point register use differs
float func_00147CE8(cUnknown149138* state)
{
    float length = static_cast<float>(static_cast<int>(state->Unknown224[0]->Unknown08->Count) - 1);
    if (length == 0.0f) {
        length = 1.0f;
    }
    if (state->Unknown10 < 0.0f) {
        return (length - state->Unknown1E8[0]) / length;
    }
    return state->Unknown1E8[0] / length;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147D58);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147E10);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147F08);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001480E0);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148120);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001485B0);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148668__14cUnknown148998i);
#ifdef SKIP_ASM
void cUnknown148998::func_00148668(int frames)
{
    for (cUnknown149138* state = Head; state != end(); state = state->Next) {
        ASSERT(state->Unknown28 != 0);
        state->func_001479A0(frames);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001486C8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148760__14cUnknown148998f);
#ifdef SKIP_ASM
void cUnknown148998::func_00148760(float amount)
{
    for (cUnknown149138* state = Head; state != end(); state = state->Next) {
        ASSERT(state->Unknown28 != 0);
        state->Unknown14 += amount;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148798__14cUnknown148998i);
#ifdef SKIP_ASM
void cUnknown148998::func_00148798(int value)
{
    for (cUnknown149138* state = Head; state != end(); state = state->Next) {
        ASSERT(state->Unknown28 != 0);
        state->Unknown20C = value;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001487C8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148848);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148918);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148998__14cUnknown148998i);
#ifdef SKIP_ASM
cUnknown149138* cUnknown148998::func_00148998(int id)
{
    for (cUnknown149138* state = Head; state != end(); state = state->Next) {
        ASSERT(state->Unknown28 != 0);
        if (state->Unknown1DC == id) {
            return state;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001489D8__14cUnknown148998i);
#ifdef SKIP_ASM
cUnknown149138* cUnknown148998::func_001489D8(int id)
{
    for (cUnknown149138* state = Head; state != end(); state = state->Next) {
        ASSERT(state->Unknown28 != 0);
        if (state->Unknown1DC == id) {
            return state;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148A18);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148A38__14cUnknown148998);
#ifdef SKIP_ASM
void cUnknown148998::func_00148A38()
{
    for (cUnknown149138* state = Head; state != end(); state = state->Next) {
        ASSERT(state->Unknown28 != 0);
        state->Unknown208 = 1000;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148A70__14cUnknown148998i);
#ifdef SKIP_ASM
void cUnknown148998::func_00148A70(int value)
{
    for (cUnknown149138* state = Head; state != end(); state = state->Next) {
        ASSERT(state->Unknown28 != 0);
        if (state->Unknown1E0 == value) {
            state->Unknown208 = 1000;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148AA8__14cUnknown148998);
#ifdef SKIP_ASM
void cUnknown148998::func_00148AA8()
{
    for (cUnknown149138* state = Head; state != end(); state = state->Next) {
        ASSERT(state->Unknown28 != 0);
        state->Unknown210 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", _$_14cUnknown146910);
#ifdef SKIP_ASM
cUnknown146910::~cUnknown146910()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", _GLOBAL_$D$D_002795B8);

INCLUDE_ASM("_Unknown/tu_00145CC8", _GLOBAL_$I$D_002795B8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148BD8__14cUnknown148BD8ii);
#ifdef SKIP_ASM
void cUnknown148BD8::func_00148BD8(int first, int second)
{
    Unknown3A8 = first;
    Unknown3AC = second;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148BE8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148CA8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148CF8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148D30__14cUnknown149138P15cUnknownHandler);
#ifdef SKIP_ASM
void cUnknown149138::func_00148D30(cUnknownHandler* handler)
{
    Unknown23C = handler;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148D38__14cUnknown149138P15cUnknownHandler);
#ifdef SKIP_ASM
void cUnknown149138::func_00148D38(cUnknownHandler* handler)
{
    Unknown238 = handler;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148D40__14cUnknown149138);
#ifdef SKIP_ASM
bool cUnknown149138::func_00148D40()
{
    return Unknown1E8[0] >= static_cast<float>(static_cast<int>(Unknown224[0]->Unknown08->Count) - 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148D88__14cUnknown149138);
#ifdef SKIP_ASM
bool cUnknown149138::func_00148D88()
{
    return Unknown1E8[0] == 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148DB0__14cUnknown149138i);
#ifdef SKIP_ASM
void cUnknown149138::func_00148DB0(int value)
{
    Unknown208 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148DB8__14cUnknown149138);
#ifdef SKIP_ASM
void cUnknown149138::func_00148DB8()
{
    Unknown208 = 1000;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148DC8__14cUnknown149138);
#ifdef SKIP_ASM
bool cUnknown149138::func_00148DC8()
{
    return Unknown208 < 1000;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148DD8__14cUnknown149138i);
#ifdef SKIP_ASM
void cUnknown149138::func_00148DD8(int value)
{
    Unknown204 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148DE0__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148DE0()
{
    return Unknown204;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148DE8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148DE8()
{
    return Unknown20C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148DF0__14cUnknown149138i);
#ifdef SKIP_ASM
void cUnknown149138::func_00148DF0(int value)
{
    Unknown20C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148DF8__14cUnknown149138);
#ifdef SKIP_ASM
void cUnknown149138::func_00148DF8()
{
    Unknown210 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E00__14cUnknown149138);
#ifdef SKIP_ASM
void cUnknown149138::func_00148E00()
{
    Unknown210 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E10__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E10()
{
    return Unknown210;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E18__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E18()
{
    return Unknown214 >> 14 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E28__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E28()
{
    return Unknown218 >> 14 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E38__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E38()
{
    return Unknown214 >> 13 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E48__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E48()
{
    return Unknown218 >> 13 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E58__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E58()
{
    return Unknown214 >> 12 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E68__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E68()
{
    return Unknown218 >> 12 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E78__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E78()
{
    return Unknown214 >> 11 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E88__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E88()
{
    return Unknown218 >> 11 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E98__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E98()
{
    return Unknown214 >> 10 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148EA8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148EA8()
{
    return Unknown218 >> 10 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148EB8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148EB8()
{
    return Unknown214 >> 9 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148EC8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148EC8()
{
    return Unknown218 >> 9 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148ED8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148ED8()
{
    return Unknown214 >> 8 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148EE8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148EE8()
{
    return Unknown218 >> 8 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148EF8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148EF8()
{
    return (Unknown214 & 0x80) != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F08__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F08()
{
    return (Unknown218 & 0x80) != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F18__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F18()
{
    return Unknown214 >> 6 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F28__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F28()
{
    return Unknown218 >> 6 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F38__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F38()
{
    return Unknown214 >> 5 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F48__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F48()
{
    return Unknown218 >> 5 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F58__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F58()
{
    return Unknown214 >> 4 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F68__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F68()
{
    return Unknown218 >> 4 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F78__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F78()
{
    return Unknown214 >> 3 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F88__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F88()
{
    return Unknown218 >> 3 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F98__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F98()
{
    return Unknown214 >> 2 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148FA8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148FA8()
{
    return Unknown218 >> 2 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148FB8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148FB8()
{
    return Unknown214 >> 1 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148FC8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148FC8()
{
    return Unknown218 >> 1 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148FD8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148FD8()
{
    return Unknown214 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148FE8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148FE8()
{
    return Unknown218 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148FF8__14cUnknown149138i);
#ifdef SKIP_ASM
void cUnknown149138::func_00148FF8(int value)
{
    Unknown200 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149000__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00149000()
{
    return Unknown200;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149008__14cUnknown149138if);
#ifdef SKIP_ASM
void cUnknown149138::func_00149008(int index, float value)
{
    Unknown1F4[index] = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149018__14cUnknown149138i);
#ifdef SKIP_ASM
float cUnknown149138::func_00149018(int index)
{
    return Unknown1F4[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149028__14cUnknown149138if);
#ifdef SKIP_ASM
// 90.8%: the branch to the store is laid out with one more instruction before it
void cUnknown149138::func_00149028(int index, float value)
{
    float* slot = &Unknown1E8[index];
    if (value < 0.0f) {
        *slot = 0.0f;
    } else {
        *slot = value;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149058__14cUnknown149138i);
#ifdef SKIP_ASM
float cUnknown149138::func_00149058(int index)
{
    return Unknown1E8[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149068__14cUnknown149138i);
#ifdef SKIP_ASM
void cUnknown149138::func_00149068(int value)
{
    Unknown1E0 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149070__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00149070()
{
    return Unknown1E0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149078__14cUnknown149138i);
#ifdef SKIP_ASM
void cUnknown149138::func_00149078(int value)
{
    Unknown1DC = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149080__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00149080()
{
    return Unknown1DC;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149088__14cUnknown149138i);
#ifdef SKIP_ASM
void cUnknown149138::func_00149088(int value)
{
    Unknown1E4 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149090__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00149090()
{
    return Unknown1E4;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149098__14cUnknown149138iP12cUnknownClip);
#ifdef SKIP_ASM
void cUnknown149138::func_00149098(int index, cUnknownClip* clip)
{
    ASSERT(index < 3);
    Unknown224[index] = clip;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001490B0__14cUnknown149138i);
#ifdef SKIP_ASM
cUnknownClip* cUnknown149138::func_001490B0(int index)
{
    return Unknown224[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001490C0__14cUnknown149138i);
#ifdef SKIP_ASM
cUnknownClip* cUnknown149138::func_001490C0(int index)
{
    return Unknown224[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001490D0);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149128__14cUnknown149138);
#ifdef SKIP_ASM
cUnknownRider* cUnknown149138::func_00149128()
{
    return Unknown220;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149130__14cUnknown149138P13cUnknownRider);
#ifdef SKIP_ASM
void cUnknown149138::func_00149130(cUnknownRider* rider)
{
    Unknown220 = rider;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149138);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001491B8__14cUnknown146910Pv);
#ifdef SKIP_ASM
void cUnknown146910::func_001491B8(void* item)
{
    PoolB.func_00146558(item);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001491C0__14cUnknown146910Pv);
#ifdef SKIP_ASM
void cUnknown146910::func_001491C0(void* item)
{
    PoolA.func_00146438(item);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", _$_17tUnknownAnimEntry);
#ifdef SKIP_ASM
tUnknownAnimEntry::~tUnknownAnimEntry()
{
    func_001467E0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", __14cUnknown149218);
#ifdef SKIP_ASM
cUnknown149218::cUnknown149218()
{
    Top = 0;
    Objects = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", __14cUnknown149238);
#ifdef SKIP_ASM
cUnknown149238::cUnknown149238()
{
    Top = 0;
    Objects = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149258);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149320__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_00149320(void* block)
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

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149388__FPv);
#ifdef SKIP_ASM
// The same code as operator delete[], once more.
void func_00149388(void* block)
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
