// Descriptive file name (the real one isn't known): the animation playback classes and the anim bank loading.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "tu_00145CC8.h"
#include "_Unknown/tu_00145CC8.h"
#include "bxassert.h"
#include "memfill.h"
#include "realmem.h"
#include "ui/overlaycolours.h"

cUnknown146910 D_002795B8;

#include "bx/bxobjnode.h"
#include "main/gametable.h"
#include "math/eamath.h"
#include "math/vector.h"
#include "sound/bxaudio.h"

extern cBXAudio* D_002C56E8; // the sound system object

extern "C" void func_00145CC8(tUnknownClipFlags* flags, cUnknownClip* clip, float from, float to);

extern cGameData gGameData;

class cBxReplayFrame;

// A playing state seen through its vtable (at 0x1D0; descriptive names), and the list it is linked into.
class cUnknownStateNode {
public:
    /* 0x000 */ char Unknown000[0x30];
    /* 0x030 */ cUnknownStateNode* Unknown30;
    /* 0x034 */ cUnknownStateNode* Unknown34;
    /* 0x038 */ char Unknown038[0x198];
    virtual void unknownSlot1();
    virtual void init();
    virtual void save(cBxReplayFrame* frame);
    virtual void load(cBxReplayFrame* frame);
};

class cUnknownStatePreparer {
public:
    char Unknown000[0x3D4];
    virtual void func_00(cUnknown149138* state);
};

// The list of a player's states as its virtual (vtable at 0x3B0) makes new ones.
class cUnknownStateList {
public:
    /* 0x000 */ char Unknown000[0x30];
    /* 0x030 */ cUnknownStateNode* Unknown30;
    /* 0x034 */ cUnknownStateNode* Unknown34;
    /* 0x038 */ char Unknown038[0x370];
    /* 0x3A8 */ int Unknown3A8;
    /* 0x3AC */ cUnknownStatePreparer* Unknown3AC;
    virtual cUnknownStateNode* newState();
};

class tUnknownStateHandler {
public:
    virtual void update(cUnknown149138* state);
};
class tUnknownStateEnd {
public:
    virtual int next(cUnknown149138* state, cUnknown148998* list, int clip);
};

class tUnknown1EAC20 {
public:
    int func_001EAC78();
    void func_001EACB0(tUnknown1EAC20* other);
    void func_001EABB8(tUnknown1EAC20* other);
    void func_001EAC20();
};

// A clip's state and the states it blends from: the clip's header word holds their count.
struct tUnknownClipNode {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ unsigned int Unknown0C0 : 15;
    /* 0x0D */ unsigned int Children : 4;
};
class cUnknownClipNode {
public:
    /* 0x00 */ char Unknown00[8];
    /* 0x08 */ tUnknownClipNode* Clip;
    /* 0x0C */ cUnknownClipNode* Child[1];
};

extern "C" cUnknown149138* func_0014BFE0(void* self);
extern "C" void func_00147A28(cUnknown149138* state, int frames);
extern "C" void func_00147828(cUnknownClipNode* self);
extern "C" int func_00147B18(cUnknown149138* state);
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00145CC8);
#ifdef SKIP_ASM
// Marks the events of the clip's header (frame numbers at 0x10) that fall in the step just taken.
#define CLIP_EVENT(n)                                                                                              \
    if (static_cast<float>(clip->Unknown08->Unknown10[n]) < high) {                                                \
        flags->Set[1].Bit##n = 1;                                                                                  \
        if (low <= static_cast<float>(clip->Unknown08->Unknown10[n])) {                                            \
            flags->Set[0].Bit##n = 1;                                                                              \
        }                                                                                                          \
    }
extern "C" void func_00145CC8(tUnknownClipFlags* flags, cUnknownClip* clip, float from, float to)
{
    float low;
    float high;
    if (from < to) {
        low = from;
        high = to;
    } else {
        low = to;
        high = from;
    }
    CLIP_EVENT(0);
    CLIP_EVENT(1);
    CLIP_EVENT(2);
    CLIP_EVENT(3);
    CLIP_EVENT(4);
    CLIP_EVENT(5);
    CLIP_EVENT(6);
    CLIP_EVENT(7);
    CLIP_EVENT(8);
    CLIP_EVENT(9);
    CLIP_EVENT(10);
    CLIP_EVENT(11);
    CLIP_EVENT(12);
    CLIP_EVENT(13);
    CLIP_EVENT(14);
}
#endif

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
// 99.50%: differing rows checked against the assembly; the behaviour is the same; the two loads of the assert are in the other order
void* cUnknownPool::func_00146398()
{
    ASSERT(Top >= Items);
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

#ifdef SKIP_ASM
// The base class's function the node constructors call (_Unknown/tu_001E9D98).
class tUnknown1EAAF0 {
public:
    void func_001EADD0();
};
class cUnknownStateNode;
struct tUnknownClipFlags;
struct tUnknownStatePool {
    char Unknown00[0xC];
    char* Nodes;
};
extern const char D_002AC1E8[];
extern int D_002BBD98[], D_002AC230[];
extern char D_002AC220[];
extern "C" void func_001490D0(cUnknownStateNode* self);
extern "C" void func_00149258(tUnknownClipFlags* flags);
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146560);
#ifdef SKIP_ASM
// Makes the pool's 150 state nodes, each built by hand (the class of a node isn't one the compiler sees here).
extern "C" void func_00146560(tUnknownStatePool* self)
{
    ASSERT(!self->Nodes);
    char* block = new (D_002AC1E8, 0) char[0x96 * 0x240];
    char* node = block;
    for (int n = 0x95; n != -1; n--, node += 0x240) {
        *reinterpret_cast<int**>(node + 0x1D0) = D_002BBD98;
        for (int i = 0x15; i != -1; i--) {
        }
        reinterpret_cast<tUnknown1EAAF0*>(node)->func_001EADD0();
        func_00149258(reinterpret_cast<tUnknownClipFlags*>(node + 0x214));
        *reinterpret_cast<int**>(node + 0x1D0) = D_002AC230;
        func_001490D0(reinterpret_cast<cUnknownStateNode*>(node));
    }
    self->Nodes = block;
}
#endif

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
// 93.61%: differing rows checked against the assembly; the behaviour is the same; the data pointer is in another register
void tUnknownAnimEntry::func_00146718(int index, cUnknown147658* state)
{
    tUnknownClipInfo* clip = &Clips[index];
    ASSERT((clip->Unknown0C >> 15 & 0xF) < 10);
    char* data = 0;
    if (clip->Unknown08 != 0) {
        data = Data + clip->Unknown04;
    }
    state->Unknown08 = clip;
    state->UnknownBC = data;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146760__17tUnknownAnimEntryPCci);
#ifdef SKIP_ASM
void tUnknownAnimEntry::func_00146760(const char* name, int flags)
{
    if (File == 0) {
        func_001467B0(static_cast<tUnknownAnimFile*>(FILE_loadpack(name, flags)));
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
int tUnknownAnimEntry::func_00146828(cAsyncBigFile* archive)
{
    if (File != 0) {
        return 1;
    }
    ASSERT(Handle >= 0);
    if (archive->isDone(Handle)) {
        func_001467B0(reinterpret_cast<tUnknownAnimFile*>(archive->takeFile(Handle, 0, "AsyncAnimData")));
        archive->release(Handle);
        Handle = -1;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001468D0__17tUnknownAnimEntryP13cAsyncBigFilePCci);
#ifdef SKIP_ASM
void tUnknownAnimEntry::func_001468D0(cAsyncBigFile* archive, const char* name, int priority)
{
    ASSERT(Handle < 0);
    Handle = archive->func_002196A0(name, priority, 0, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", __14cUnknown146910);
#ifdef SKIP_ASM
// 94.17%: differing rows checked against the assembly; the behaviour is the same; the first pool's address is in another register,
// and the order of the pool and state stores differs
cUnknown146910::cUnknown146910()
{
    State = 0;
    MEM_fill(Loaded, 0, sizeof(Loaded));
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001469B8__14cUnknown146910ii);
#ifdef SKIP_ASM
// 94.71%: differing rows checked against the assembly; the behaviour is the same; register allocation
cUnknown147658* cUnknown146910::func_001469B8(int bank, int clip)
{
    ASSERT(static_cast<unsigned int>(bank) < 34);
    ASSERT(clip >= 0 && clip < (Entries + bank)->File->ClipCount);
    cUnknown147658* state = static_cast<cUnknown147658*>(PoolA.func_00146418());
    (bank + Entries)->func_00146718(clip, state);
    state->Unknown00 = clip;
    state->Unknown04 = bank;
    int children = state->Unknown08->Unknown0C >> 15 & 0xF;
    for (int i = 0, next = clip + 1; i < children; i++, next++) {
        cUnknown147658* child = static_cast<cUnknown147658*>(PoolA.func_00146418());
        (bank + Entries)->func_00146718(next, child);
        child->Unknown00 = next;
        child->Unknown04 = bank;
        state->func_00147658(i, reinterpret_cast<int>(child));
    }
    return state;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146AC8__14cUnknown146910i);
#ifdef SKIP_ASM
int cUnknown146910::func_00146AC8(int index)
{
    Entries[index].func_00146760(D_00279898[index], 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146AF0__14cUnknown146910i);
#ifdef SKIP_ASM
int cUnknown146910::func_00146AF0(int index)
{
    if (Loaded[index] == 0 && (index + Entries)->File == 0) {
        (index + Entries)->func_001468D0(&Archive, D_00279898[index], 0x10);
        Loaded[index] = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146B60__14cUnknown146910i);
#ifdef SKIP_ASM
void cUnknown146910::func_00146B60(int unused)
{
    for (int i = 0; i < 34; i++) {
        Entries[i].func_001467E0();
        Loaded[i] = 0;
    }
    State = 0;
    cAsyncBigFile* archive = &Archive;
    if (archive->Unknown00 != 0) {
        archive->close();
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
            Archive.close();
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
// 88.36%: differing rows checked against the assembly; the behaviour is the same; retail loads the state before the constant, and the
// early return and the epilogue are laid out differently
int cUnknown146910::func_00146D10()
{
    if (State == 2) {
        return 1;
    }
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
    func_00146AF0(29);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146DF0__14cUnknown146910);
#ifdef SKIP_ASM
// 87.93%: differing rows checked against the assembly; the behaviour is the same; retail loads the state before the constant, and the
// early return and the epilogue are laid out differently
int cUnknown146910::func_00146DF0()
{
    if (State == 3) {
        return 1;
    }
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
    func_00146AF0(3);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146EC8__14cUnknown146910);
#ifdef SKIP_ASM
// 87.03%: differing rows checked against the assembly; the behaviour is the same; retail loads the state before the constant, and the
// early return and the epilogue are laid out differently
int cUnknown146910::func_00146EC8()
{
    if (State == 4) {
        return 1;
    }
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
    func_00146AF0(33);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146FB0__14cUnknown146910);
#ifdef SKIP_ASM
// 83.59%: differing rows checked against the assembly; the behaviour is the same; the order of the prologue, and retail jumps to the
// last call instead of calling it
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
#ifdef SKIP_ASM
// 72.30%: differing rows checked against the assembly; the behaviour is the same; the same size; the character mask, the character
// constants and the roster pointer are in other registers
void func_00147138(void* self, int full)
{
    cUnknown146910* anims = static_cast<cUnknown146910*>(self);
    if (anims->State == 5) {
        return;
    }
    anims->func_00146B60(0);
    anims->State = 5;
    anims->Archive.func_002193F0("data/char/anm.big", 0x10);
    if (!full) {
        anims->State |= 0x40;
        anims->func_00146AF0(0);
    } else {
        anims->func_00146AC8(0);
    }
    if (full) {
        anims->func_00146AC8(5);
    } else {
        anims->func_00146AF0(5);
    }
    int mask = 0;
    tRaceRoster* roster = gGameData.getRoster();
    for (int i = 0; i < roster->NumPlayers; i++) {
        tRacePlayer* player = &roster->Players[i];
        if (player->Rider < 0) {
            continue;
        }
        int character = *reinterpret_cast<int*>(&player->Name[0x20]);
        if ((mask >> character & 1) != 0) {
            continue;
        }
        mask |= 1 << character;
        if (full) {
            if (character == 0) {
                anims->func_00146AC8(12);
            } else if (character == 1) {
                anims->func_00146AC8(21);
            } else if (character == 2) {
                anims->func_00146AC8(15);
            } else if (character == 3) {
                anims->func_00146AC8(28);
            } else if (character == 4) {
                anims->func_00146AC8(25);
            } else if (character == 5) {
                anims->func_00146AC8(31);
            } else if (character == 6) {
                anims->func_00146AC8(18);
            } else if (character == 7) {
                anims->func_00146AC8(9);
            }
        } else {
            if (character == 0) {
                anims->func_00146AF0(12);
            } else if (character == 1) {
                anims->func_00146AF0(21);
            } else if (character == 2) {
                anims->func_00146AF0(15);
            } else if (character == 3) {
                anims->func_00146AF0(28);
            } else if (character == 4) {
                anims->func_00146AF0(25);
            } else if (character == 5) {
                anims->func_00146AF0(31);
            } else if (character == 6) {
                anims->func_00146AF0(18);
            } else if (character == 7) {
                anims->func_00146AF0(9);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147438__FPv);
#ifdef SKIP_ASM
void func_00147438(void* self)
{
    func_00147138(self, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147440);
#ifdef SKIP_ASM
// 90.24%: differing rows checked against the assembly; the behaviour is the same; the state constant and the roster are in other
// registers
extern "C" void func_00147440(cUnknown146910* anims)
{
    if (anims->State == 6) {
        return;
    }
    anims->func_00146B60(0);
    anims->State = 6;
    anims->Archive.func_002193F0("data/char/anm.big", 0x10);
    anims->State |= 0x40;
    int mask = 0;
    tRaceRoster* roster = gGameData.getRoster();
    for (int i = 0; i < roster->NumPlayers; i++) {
        if (roster->Players[i].Rider < 0) {
            continue;
        }
        int character = gGameData.func_00154C60(i);
        if ((mask >> character & 1) != 0) {
            continue;
        }
        mask |= 1 << character;
        if (character == 0) {
            anims->func_00146AF0(11);
        } else if (character == 1) {
            anims->func_00146AF0(20);
        } else if (character == 2) {
            anims->func_00146AF0(14);
        } else if (character == 3) {
            anims->func_00146AF0(27);
        } else if (character == 4) {
            anims->func_00146AF0(24);
        } else if (character == 5) {
            anims->func_00146AF0(30);
        } else if (character == 6) {
            anims->func_00146AF0(17);
        } else if (character == 7) {
            anims->func_00146AF0(8);
        }
    }
}
#endif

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
#ifdef SKIP_ASM
// 57.24%: differing rows checked against the assembly; the behaviour is the same; the vector arithmetic goes through memory in
// another order
extern "C" void func_00147670(cUnknown147658* state, float time, char** frameOut, char** rootOut, char** extraOut)
{
    tUnknownClipInfo* info = state->Unknown08;
    int frame = static_cast<int>(time);
    char* data = state->UnknownBC;
    *frameOut = data + info->Unknown08 * frame;
    char* root = *frameOut + 0xC;
    if ((info->Unknown0C & 0x20) != 0) {
        *extraOut = root;
        root += (state->Unknown08->Unknown0C >> 19 & 0x1F) * 12;
    } else {
        *extraOut = 0;
    }
    *rootOut = root;
    if (time != static_cast<float>(frame) && (info->Unknown0C & 0x20) == 0) {
        int count = info->Unknown0C >> 19 & 0x1F;
        char* next = data + info->Unknown08 * (frame + 1);
        float t = time - static_cast<float>(frame);
        MEM_copy(state->Unknown2C, next, count * 6);
        func_001EA570(state->Unknown2C, next + 0xC, state->Unknown08->Unknown0C >> 19 & 0x1F, t);
        t3Vector* from = reinterpret_cast<t3Vector*>(*frameOut);
        t3Vector position = *from + (*reinterpret_cast<t3Vector*>(next) - *from) * t;
        t3Vector* out = reinterpret_cast<t3Vector*>(state->UnknownB0);
        *rootOut = state->Unknown2C;
        *frameOut = state->UnknownB0;
        *out = position;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147828);
#ifdef SKIP_ASM
// Frees a clip state and, first, the states its clip blends from.
extern "C" void func_00147828(cUnknownClipNode* self)
{
    if (self->Clip) {
        for (unsigned int i = 0; i < self->Clip->Children; i++) {
            if (self->Child[i]) {
                func_00147828(self->Child[i]);
            }
        }
    }
    D_002795B8.func_001491C0(self);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001478C8);
#ifdef SKIP_ASM
// 79.13%: differing rows checked against the assembly; the behaviour is the same; register allocation and one saved register more in
// retail
extern "C" void func_001478C8(cUnknown149138* state, int layer, int clip)
{
    unsigned short* code = &D_00279920[clip][*reinterpret_cast<int*>(
        reinterpret_cast<char*>(state->Unknown220) + 0x344)];
    if (*code != state->Unknown230[layer]) {
        state->Unknown230[layer] = *code;
        if (state->Unknown224[layer] != 0) {
            func_00147828(reinterpret_cast<cUnknownClipNode*>(state->Unknown224[layer]));
        }
        state->Unknown224[layer] =
            reinterpret_cast<cUnknownClip*>(D_002795B8.func_001469B8(*code & 0x3F, *code >> 6));
        if (layer == 0) {
            state->Unknown208 = state->Unknown224[0]->Unknown08->Count;
        }
    }
}
#endif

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
#ifdef SKIP_ASM
// 86.67%: differing rows checked against the assembly; the behaviour is the same; the clip count goes through another conversion and
// the float registers differ
extern "C" void func_00147A28(cUnknown149138* state, int frames)
{
    if (state->Unknown200 == 0) {
        tUnknownClipHeader* clip = state->Unknown224[0]->Unknown08;
        if (clip->Unknown10[0] != 0 && clip->Unknown10[2] != 0) {
            for (int i = 0; i < state->Unknown1E4; i++) {
                int left = EA::Math::floatToInt(
                    static_cast<float>(static_cast<int>(state->Unknown224[i]->Unknown08->Count) - 1)
                    - state->Unknown1E8[i]);
                frames = frames < left ? frames : left;
            }
        }
    }
    float speed = state->Unknown10 < 0.0f ? -state->Unknown10 : state->Unknown10;
    state->Unknown0C = (1.0f - state->Unknown08) * (speed * 30.0f / static_cast<float>(frames * 60));
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147B18);
#ifdef SKIP_ASM
// 61.41%: differing rows checked against the assembly; the behaviour is the same; retail works the frames left out twice and keeps
// the loop in other registers
extern "C" int func_00147B18(cUnknown149138* state)
{
    if (state->Unknown200 != 0) {
        return 3;
    }
    int limit = 1000;
    int left = 1000;
    for (int i = 0; i < state->Unknown1E4; i++) {
        tUnknownClipHeader* clip = state->Unknown224[i]->Unknown08;
        int frame = EA::Math::floatToInt(state->Unknown1E8[i]);
        left = left < static_cast<int>(clip->Count) - frame ? left : static_cast<int>(clip->Count) - frame;
        if (clip->Unknown10[0] == 0) {
            if (clip->Unknown10[2] == 0) {
                return 3;
            }
        }
        if (frame >= clip->Unknown10[0] && frame <= clip->Unknown10[2]) {
            return -1;
        }
    }
    if (limit != 1000) {
        return limit;
    }
    return left < 4 ? left : 3;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147BF8);
#ifdef SKIP_ASM
// 62.48%: differing rows checked against the assembly; the behaviour is the same; retail works the frames left out twice and keeps
// the loop in other registers
extern "C" int func_00147BF8(cUnknown149138* state)
{
    if (state->Unknown200 != 0) {
        return 3;
    }
    int limit = 1000;
    int left = 1000;
    for (int i = 0; i < state->Unknown1E4; i++) {
        tUnknownClipHeader* clip = state->Unknown224[i]->Unknown08;
        int frame = EA::Math::floatToInt(state->Unknown1E8[i]);
        left = left < static_cast<int>(clip->Count) - frame ? left : static_cast<int>(clip->Count) - frame;
        if (clip->Unknown10[0] == 0) {
            if (clip->Unknown10[2] == 0) {
                continue;
            }
        }
        if (frame <= clip->Unknown10[2]) {
            return -1;
        }
    }
    if (limit != 1000) {
        return limit;
    }
    return left < 4 ? left : 3;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147CC8__14cUnknown149138);
#ifdef SKIP_ASM
void cUnknown149138::func_00147CC8()
{
    Unknown208 = static_cast<int>(Unknown224[0]->Unknown08->Count) - 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147CE8__FP14cUnknown149138);
#ifdef SKIP_ASM
float func_00147CE8(cUnknown149138* state)
{
    float frame = state->Unknown1E8[0];
    float length = static_cast<float>(static_cast<int>(state->Unknown224[0]->Unknown08->Count) - 1);
    if (length == 0.0f) {
        length = 1.0f;
    }
    if (state->Unknown10 < 0.0f) {
        return (length - frame) / length;
    }
    return frame / length;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147D58);
#ifdef SKIP_ASM
extern "C" void func_00147D58(cUnknown149138* state, cBxReplayFrame* frame)
{
    reinterpret_cast<tUnknown1EAB58*>(state)->func_001EAB58(frame);
    tUnknownClipStateRecord* record = reinterpret_cast<tUnknownClipStateRecord*>(&state->Unknown1D4);
    record->Size = sizeof(tUnknownClipStateRecord);
    record->Marker = 0xDEADBEF7;
    frame->write(reinterpret_cast<const char*>(record), sizeof(tUnknownClipStateRecord));
    for (int i = 0; i < state->Unknown1E4; i++) {
        frame->write(reinterpret_cast<const char*>(state->Unknown224[i]), 4);
        frame->write(reinterpret_cast<const char*>(state->Unknown224[i]) + 4, 4);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147E10);
#ifdef SKIP_ASM
extern "C" void func_00147E10(cUnknown149138* state, cBxReplayFrame* frame)
{
    for (int i = 0; i < state->Unknown1E4; i++) {
        func_00147828(reinterpret_cast<cUnknownClipNode*>(state->Unknown224[i]));
    }
    reinterpret_cast<tUnknown1EAB58*>(state)->func_001EAB80(frame);
    tUnknownClipStateRecord* record = reinterpret_cast<tUnknownClipStateRecord*>(&state->Unknown1D4);
    frame->read(reinterpret_cast<char*>(record), sizeof(tUnknownClipStateRecord));
    ASSERT(record->Size == sizeof(tUnknownClipStateRecord));
    for (int j = 0; j < state->Unknown1E4; j++) {
        int clip;
        int bank;
        frame->read(reinterpret_cast<char*>(&clip), sizeof(clip));
        frame->read(reinterpret_cast<char*>(&bank), sizeof(bank));
        state->Unknown224[j] = reinterpret_cast<cUnknownClip*>(D_002795B8.func_001469B8(bank, clip));
    }
}
#endif

#ifdef SKIP_ASM
// Written out in place (an inline member reloads each word).
#define CLEAR_CLIP_EVENTS(flags) \
    (flags).Set[0].Bit14 = 0; \
    (flags).Set[1].Bit14 = 0; \
    (flags).Set[0].Bit13 = 0; \
    (flags).Set[1].Bit13 = 0; \
    (flags).Set[0].Bit12 = 0; \
    (flags).Set[1].Bit12 = 0; \
    (flags).Set[0].Bit11 = 0; \
    (flags).Set[1].Bit11 = 0; \
    (flags).Set[0].Bit10 = 0; \
    (flags).Set[1].Bit10 = 0; \
    (flags).Set[0].Bit9 = 0; \
    (flags).Set[1].Bit9 = 0; \
    (flags).Set[0].Bit8 = 0; \
    (flags).Set[1].Bit8 = 0; \
    (flags).Set[0].Bit7 = 0; \
    (flags).Set[1].Bit7 = 0; \
    (flags).Set[0].Bit6 = 0; \
    (flags).Set[1].Bit6 = 0; \
    (flags).Set[0].Bit5 = 0; \
    (flags).Set[1].Bit5 = 0; \
    (flags).Set[0].Bit4 = 0; \
    (flags).Set[1].Bit4 = 0; \
    (flags).Set[0].Bit3 = 0; \
    (flags).Set[1].Bit3 = 0; \
    (flags).Set[0].Bit2 = 0; \
    (flags).Set[1].Bit2 = 0; \
    (flags).Set[0].Bit1 = 0; \
    (flags).Set[1].Bit1 = 0; \
    (flags).Set[0].Bit0 = 0; \
    (flags).Set[1].Bit0 = 0;
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147F08);
#ifdef SKIP_ASM
// 63.79%: differing rows checked against the assembly; the behaviour is the same; the two first loops are not unrolled as retail's
// are, so the registers differ throughout
extern "C" void func_00147F08(cUnknown149138* state)
{
    state->Unknown0C = 0.0f;
    state->Unknown14 = 0.0f;
    state->Unknown1C = 0;
    state->Unknown08 = 1.0f;
    state->Unknown10 = 1.0f;
    for (int i = 0; i < 3; i++) {
        state->Unknown1E8[i] = state->Unknown0C;
        state->Unknown1F4[i] = state->Unknown10;
    }
    CLEAR_CLIP_EVENTS(state->Flags);
    state->Unknown18 = -1;
    state->Unknown20 = 0;
    state->Unknown208 = 1000;
    state->Unknown1DC = 0x1A6;
    state->Unknown24 = 0;
    state->Unknown28 = 0;
    state->Unknown2C = 0;
    state->Unknown30 = 0;
    state->Next = 0;
    state->Unknown200 = 0;
    state->Unknown204 = 0;
    state->Unknown1E4 = 0;
    state->Unknown20C = 0;
    state->Unknown210 = 0;
    state->Unknown238 = 0;
    state->Unknown23C = 0;
    for (int j = 2; j >= 0; j--) {
        cUnknownClip*& clip = state->Unknown224[2 - j];
        if (clip != 0) {
            ASSERT((reinterpret_cast<cUnknownClipNode*>(clip)->Clip->Children) < 10);
            func_00147828(reinterpret_cast<cUnknownClipNode*>(clip));
            clip = 0;
        }
    }
    MEM_fill(state->Unknown230, -1, 6);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001480E0);
#ifdef SKIP_ASM
extern "C" void func_001480E0(cUnknownStateNode* state)
{
    state->init();
    D_002795B8.func_001491B8(state);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148120);
#ifdef SKIP_ASM
// 96.06%: differing rows checked against the assembly; the behaviour is the same; retail keeps 30.0f in a saved register over the
// loop
extern "C" void func_00148120(cUnknown149138* state, float weight)
{
    if (state->Unknown20 != 0) {
        bool done = static_cast<float>(static_cast<int>(state->Unknown224[0]->Unknown08->Count) - 1)
                    <= state->Unknown1E8[0];
        if (done) {
            for (int i = 0; i < state->Unknown1E4; i++) {
                state->Unknown1E8[i] = 0.0f;
            }
            return;
        }
    }
    CLEAR_CLIP_EVENTS(state->Flags);
    for (int i = 0; i < state->Unknown1E4; i++) {
        float step = weight * state->Unknown10 * 30.0f / 60.0f;
        float next = state->Unknown1E8[i] + step;
        if (i == 0) {
            func_00145CC8(&state->Flags, state->Unknown224[0], state->Unknown1E8[0], next);
            if (state->Flags.Set[0].Bit3) {
                D_002C56E8->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[0]);
            }
            if (state->Flags.Set[0].Bit4) {
                D_002C56E8->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[1]);
            }
            if (state->Flags.Set[0].Bit5) {
                D_002C56E8->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[2]);
            }
            if (state->Flags.Set[0].Bit6) {
                D_002C56E8->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[3]);
            }
            if (state->Flags.Set[0].Bit7) {
                D_002C56E8->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[4]);
            }
            if (state->Flags.Set[0].Bit8) {
                D_002C56E8->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[5]);
            }
            if (state->Flags.Set[0].Bit9) {
                D_002C56E8->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[6]);
            }
            if (state->Flags.Set[0].Bit10) {
                D_002C56E8->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[7]);
            }
            if (state->Flags.Set[0].Bit11) {
                D_002C56E8->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[8]);
            }
            if (state->Flags.Set[0].Bit12) {
                D_002C56E8->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[9]);
            }
            if (state->Flags.Set[0].Bit13) {
                D_002C56E8->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[i]->Unknown08->Sounds[10]);
            }
            if (state->Flags.Set[0].Bit14) {
                D_002C56E8->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[i]->Unknown08->Sounds[11]);
            }
        }
        float old = state->Unknown1E8[i];
        state->Unknown1E8[i] = next;
        if (step > 0.0f) {
            if (static_cast<float>(state->Unknown208) < next) {
                state->Unknown1E8[i] = static_cast<float>(state->Unknown208);
            }
            int end = static_cast<int>(state->Unknown224[i]->Unknown08->Count) - 1;
            if (static_cast<float>(end) < state->Unknown1E8[i]) {
                if (end <= old) {
                    if (state->Unknown20 == 0) {
                        state->Unknown24 = 1;
                    }
                }
                state->Unknown1E8[i] = end;
            }
        } else {
            if (next < static_cast<float>(state->Unknown208)) {
                state->Unknown1E8[i] = static_cast<float>(state->Unknown208);
            }
            if (state->Unknown1E8[i] < 0.0f) {
                if (state->Unknown20 == 0) {
                    state->Unknown24 = 1;
                }
                state->Unknown1E8[i] = 0.0f;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001485B0);
#ifdef SKIP_ASM
extern "C" int func_001485B0(cUnknown148998* self)
{
    int frames = 1000;
    for (cUnknown149138* state = self->Head; state != self->end(); state = state->Next) {
        ASSERT(state->Unknown28);
        if (state->Unknown200 == 0 && state->Unknown1E0 != 6) {
            frames = func_00147B18(state) <= frames ? func_00147B18(state) : frames;
        }
        if (frames < 0) {
            return -1;
        }
    }
    return frames != 1000 ? frames : 3;
}
#endif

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
#ifdef SKIP_ASM
extern "C" int func_001486C8(cUnknown148998* self)
{
    int clip = 0x1A6;
    for (cUnknown149138* state = self->Head; state != self->end();) {
        cUnknown149138* current = state;
        ASSERT(current->Unknown28);
        if (current->Unknown1E0 == 6) {
            state = state->Next;
            reinterpret_cast<tUnknown1EAC20*>(self)->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(current));
        } else {
            clip = current->Unknown1DC;
            state = state->Next;
        }
    }
    return clip;
}
#endif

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
#ifdef SKIP_ASM
extern "C" void func_001487C8(cUnknown148998* self, cBxReplayFrame* frame)
{
    int count = reinterpret_cast<tUnknown1EAC20*>(self)->func_001EAC78();
    frame->write(reinterpret_cast<const char*>(&count), sizeof(count));
    cUnknownStateNode* end = reinterpret_cast<cUnknownStateNode*>(self);
    for (cUnknownStateNode* state = *reinterpret_cast<cUnknownStateNode**>(reinterpret_cast<char*>(self) + 0x204);
         state != end; state = state->Unknown30) {
        state->save(frame);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148848);
#ifdef SKIP_ASM
extern "C" void func_00148848(cUnknownStateList* self, cBxReplayFrame* frame)
{
    int count;
    frame->read(reinterpret_cast<char*>(&count), sizeof(count));
    for (int i = 0; i < count; i++) {
        cUnknownStateNode* state = self->newState();
        state->load(frame);
        self->Unknown3AC->func_00(reinterpret_cast<cUnknown149138*>(state));
        state->Unknown30 = reinterpret_cast<cUnknownStateNode*>(self);
        state->Unknown34 = self->Unknown34;
        self->Unknown34->Unknown30 = state;
        self->Unknown34 = state;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148918);
#ifdef SKIP_ASM
extern "C" void func_00148918(cUnknown148998* self, cUnknown149138* state, int frames)
{
    tUnknown1EAC20* list = reinterpret_cast<tUnknown1EAC20*>(self);
    if (list->func_001EAC78() > 0 && frames > 0) {
        self->func_00148668(frames);
        func_00147A28(state, frames);
    } else {
        *reinterpret_cast<float*>(reinterpret_cast<char*>(state) + 0x8) = 1.0f;
    }
    list->func_001EABB8(reinterpret_cast<tUnknown1EAC20*>(state));
}
#endif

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
#ifdef SKIP_ASM
extern "C" cUnknown149138* func_00148A18(cUnknownStateList* self)
{
    return func_0014BFE0(self->Unknown3AC);
}
#endif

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
#ifdef SKIP_ASM
// The clip mixer's constructor: its two lists and the reset.
extern "C" void* func_00148BE8(char* self)
{
    *reinterpret_cast<int**>(self + 0x1D0) = D_002BBD98;
    for (int i = 0x15; i != -1; i--) {
    }
    reinterpret_cast<tUnknown1EAAF0*>(self)->func_001EADD0();
    char* second = self + 0x1D4;
    *reinterpret_cast<int**>(second + 0x1D0) = D_002BBD98;
    for (int j = 0x15; j != -1; j--) {
    }
    reinterpret_cast<tUnknown1EAAF0*>(second)->func_001EADD0();
    reinterpret_cast<tUnknown1EAC20*>(self)->func_001EAC20();
    int* state = reinterpret_cast<int*>(self);
    state[0x3A8 / 4] = 0;
    state[0x3AC / 4] = 0;
    state[0x3B0 / 4] = reinterpret_cast<int>(D_002AC220);
    return self;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148CA8);
#ifdef SKIP_ASM
extern "C" int func_00148CA8(cUnknown149138* self, cUnknown148998* list, int clip)
{
    tUnknownStateEnd* handler = reinterpret_cast<tUnknownStateEnd*>(self->Unknown23C);
    if (handler) {
        return handler->next(self, list, clip);
    }
    return 0x1A6;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148CF8);
#ifdef SKIP_ASM
extern "C" void func_00148CF8(cUnknown149138* self)
{
    tUnknownStateHandler* handler = reinterpret_cast<tUnknownStateHandler*>(self->Unknown238);
    if (handler) {
        handler->update(self);
    }
}
#endif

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
    return words()[0] >> 14 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E28__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E28()
{
    return words()[1] >> 14 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E38__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E38()
{
    return words()[0] >> 13 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E48__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E48()
{
    return words()[1] >> 13 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E58__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E58()
{
    return words()[0] >> 12 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E68__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E68()
{
    return words()[1] >> 12 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E78__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E78()
{
    return words()[0] >> 11 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E88__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E88()
{
    return words()[1] >> 11 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E98__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E98()
{
    return words()[0] >> 10 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148EA8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148EA8()
{
    return words()[1] >> 10 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148EB8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148EB8()
{
    return words()[0] >> 9 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148EC8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148EC8()
{
    return words()[1] >> 9 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148ED8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148ED8()
{
    return words()[0] >> 8 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148EE8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148EE8()
{
    return words()[1] >> 8 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148EF8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148EF8()
{
    return (words()[0] & 0x80) != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F08__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F08()
{
    return (words()[1] & 0x80) != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F18__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F18()
{
    return words()[0] >> 6 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F28__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F28()
{
    return words()[1] >> 6 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F38__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F38()
{
    return words()[0] >> 5 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F48__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F48()
{
    return words()[1] >> 5 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F58__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F58()
{
    return words()[0] >> 4 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F68__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F68()
{
    return words()[1] >> 4 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F78__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F78()
{
    return words()[0] >> 3 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F88__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F88()
{
    return words()[1] >> 3 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F98__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F98()
{
    return words()[0] >> 2 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148FA8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148FA8()
{
    return words()[1] >> 2 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148FB8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148FB8()
{
    return words()[0] >> 1 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148FC8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148FC8()
{
    return words()[1] >> 1 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148FD8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148FD8()
{
    return words()[0] & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148FE8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148FE8()
{
    return words()[1] & 1;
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
void cUnknown149138::func_00149028(int index, float value)
{
    Unknown1E8[index] = value < 0.0f ? 0.0f : value;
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
#ifdef SKIP_ASM
extern "C" void func_001490D0(cUnknownStateNode* self)
{
    MEM_fill(reinterpret_cast<char*>(self) + 0x224, 0, 0xC);
    MEM_fill(reinterpret_cast<char*>(self) + 0x230, 0xFFFFFFFF, 6);
    self->init();
}
#endif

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
#ifdef SKIP_ASM
// A state node's constructor.
extern "C" void* func_00149138(char* self)
{
    *reinterpret_cast<int**>(self + 0x1D0) = D_002BBD98;
    for (int i = 0x15; i != -1; i--) {
    }
    reinterpret_cast<tUnknown1EAAF0*>(self)->func_001EADD0();
    func_00149258(reinterpret_cast<tUnknownClipFlags*>(self + 0x214));
    *reinterpret_cast<int**>(self + 0x1D0) = D_002AC230;
    func_001490D0(reinterpret_cast<cUnknownStateNode*>(self));
    return self;
}
#endif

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

INCLUDE_ASM("_Unknown/tu_00145CC8", __14cUnknown149238);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149258);
#ifdef SKIP_ASM
extern "C" void func_00149258(tUnknownClipFlags* flags)
{
    flags->clear();
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149320__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_00149320(void* block)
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

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149388__FPv);
#ifdef SKIP_ASM
// The same code as operator delete[], once more.
void func_00149388(void* block)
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
