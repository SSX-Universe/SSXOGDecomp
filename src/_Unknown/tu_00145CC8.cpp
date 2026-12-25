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

extern cBXAudio* gpBXAudio; // the sound system object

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
    Entries[index].func_00146760(kAnimationFiles[index], 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146AF0__14cUnknown146910i);
#ifdef SKIP_ASM
int cUnknown146910::func_00146AF0(int index)
{
    if (Loaded[index] == 0 && (index + Entries)->File == 0) {
        (index + Entries)->func_001468D0(&Archive, kAnimationFiles[index], 0x10);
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
    if (archive->IsOpen != 0) {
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
                gpBXAudio->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[0]);
            }
            if (state->Flags.Set[0].Bit4) {
                gpBXAudio->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[1]);
            }
            if (state->Flags.Set[0].Bit5) {
                gpBXAudio->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[2]);
            }
            if (state->Flags.Set[0].Bit6) {
                gpBXAudio->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[3]);
            }
            if (state->Flags.Set[0].Bit7) {
                gpBXAudio->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[4]);
            }
            if (state->Flags.Set[0].Bit8) {
                gpBXAudio->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[5]);
            }
            if (state->Flags.Set[0].Bit9) {
                gpBXAudio->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[6]);
            }
            if (state->Flags.Set[0].Bit10) {
                gpBXAudio->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[7]);
            }
            if (state->Flags.Set[0].Bit11) {
                gpBXAudio->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[8]);
            }
            if (state->Flags.Set[0].Bit12) {
                gpBXAudio->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[0]->Unknown08->Sounds[9]);
            }
            if (state->Flags.Set[0].Bit13) {
                gpBXAudio->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[i]->Unknown08->Sounds[10]);
            }
            if (state->Flags.Set[0].Bit14) {
                gpBXAudio->func_001FCEC0(reinterpret_cast<cBoarder*>(state->Unknown220), state->Unknown224[i]->Unknown08->Sounds[11]);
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

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// The animation files.
const char* kAnimationFiles[34] = {
    "|data/char/animations/cmanim.adf", "|data/char/animations/bxanim.adf", "|data/char/animations/exanim.adf",
    "|data/char/animations/franim.adf", "|data/char/animations/genflanim.adf",
    "|data/char/animations/gensganim.adf", "|data/char/animations/el2anim.adf",
    "|data/char/animations/elfeanim.adf", "|data/char/animations/elflanim.adf",
    "|data/char/animations/elsganim.adf", "|data/char/animations/hrfeanim.adf",
    "|data/char/animations/hrflanim.adf", "|data/char/animations/hrsganim.adf",
    "|data/char/animations/jgfeanim.adf", "|data/char/animations/jgflanim.adf",
    "|data/char/animations/jgsganim.adf", "|data/char/animations/jpfeanim.adf",
    "|data/char/animations/jpflanim.adf", "|data/char/animations/jpsganim.adf",
    "|data/char/animations/krfeanim.adf", "|data/char/animations/krflanim.adf",
    "|data/char/animations/krsganim.adf", "|data/char/animations/kr2anim.adf",
    "|data/char/animations/mbfeanim.adf", "|data/char/animations/mbflanim.adf",
    "|data/char/animations/mbsganim.adf", "|data/char/animations/mcfeanim.adf",
    "|data/char/animations/mcflanim.adf", "|data/char/animations/mcsganim.adf",
    "|data/char/animations/zfeanim.adf", "|data/char/animations/zflanim.adf", "|data/char/animations/zsganim.adf",
    "|data/char/animations/z2anim.adf", "|data/char/animations/warmupanim.adf",
};

unsigned short D_00279920[513][3] = {
    { 0x2101, 0x1EC3, 0x2102 }, { 0x3C1, 0x3C3, 0x302 }, { 0x481, 0x483, 0x3C2 }, { 0xC01, 0xC03, 0xB42 },
    { 0xCC1, 0xCC3, 0xC02 }, { 0x1381, 0x1383, 0x12C2 }, { 0x1441, 0x1443, 0x1382 }, { 0x1501, 0x1503, 0x1442 },
    { 0x15C1, 0x15C3, 0x1502 }, { 0x541, 0x543, 0x482 }, { 0x601, 0x603, 0x542 }, { 0x6C1, 0x6C3, 0x602 },
    { 0x781, 0x783, 0x6C2 }, { 0x841, 0x843, 0x782 }, { 0x901, 0x903, 0x842 }, { 0x9C1, 0x9C3, 0x902 },
    { 0xA81, 0xA83, 0x9C2 }, { 0xD81, 0xD83, 0xCC2 }, { 0xE41, 0xE43, 0xD82 }, { 0xF01, 0xF03, 0xE42 },
    { 0xFC1, 0xFC3, 0xF02 }, { 0x1081, 0x1083, 0xFC2 }, { 0x1141, 0x1143, 0x1082 }, { 0x1201, 0x1203, 0x1142 },
    { 0x12C1, 0x12C3, 0x1202 }, { 0x301, 0x303, 0x303 }, { 0xB41, 0xB43, 0xA82 }, { 0xC1, 0xC3, 0xC2 },
    { 0x241, 0x243, 0x242 }, { 1, 3, 2 }, { 0x181, 0x183, 0x182 }, { 0x1BC1, 0x1BC3, 0x1BC2 },
    { 0x1D41, 0x1D43, 0x1D42 }, { 0x1C81, 0x1C83, 0x1C82 }, { 0x1E01, 0x1E03, 0x1E02 }, { 0x1B01, 0x1B03, 0x1B02 },
    { 0x1A41, 0x1A43, 0x1A42 }, { 0, 0, 0 }, { 0xC0, 0xC0, 0xC0 }, { 0x180, 0x180, 0x180 },
    { 0xC00, 0xC00, 0xC00 }, { 0x6C0, 0x6C0, 0x6C0 }, { 0x780, 0x780, 0x780 }, { 0x840, 0x840, 0x840 },
    { 0x900, 0x900, 0x900 }, { 0x9C0, 0x9C0, 0x9C0 }, { 0xA80, 0xA80, 0xA80 }, { 0x1140, 0x1140, 0x1140 },
    { 0x1200, 0x1200, 0x1200 }, { 0x12C0, 0x12C0, 0x12C0 }, { 0x1380, 0x1380, 0x1380 }, { 0x1440, 0x1440, 0x1440 },
    { 0x1500, 0x1500, 0x1500 }, { 0x1F81, 0x2043, 0x1F82 }, { 0xB40, 0xB40, 0xB40 }, { 0x1EC1, 0x1F83, 0x1EC2 },
    { 0x2041, 0x2103, 0x2042 }, { 0x2F41, 0x2F43, 0x3242 }, { 0x3001, 0x3003, 0x3302 }, { 0x3181, 0x3243, 0x3542 },
    { 0x3241, 0x3303, 0x3602 }, { 0x36C2, 0x36C2, 0x36C2 }, { 0x3301, 0x33C3, 0x3782 }, { 0x33C1, 0x3483, 0x3842 },
    { 0x3481, 0x3543, 0x3902 }, { 0x39C2, 0x39C2, 0x39C2 }, { 0x5A01, 0x5AC3, 0x5642 }, { 0x5AC1, 0x5B83, 0x5702 },
    { 0x5B81, 0x5C43, 0x57C2 }, { 0x5D01, 0x5DC3, 0x5942 }, { 0x5DC1, 0x5E83, 0x5A02 }, { 0x5F41, 0x6003, 0x5B82 },
    { 0x6001, 0x60C3, 0x5C42 }, { 0x5C41, 0x5D03, 0x5882 }, { 0x5E81, 0x5F43, 0x5AC2 }, { 0x60C1, 0x6183, 0x5D02 },
    { 0x6181, 0x6243, 0x5DC2 }, { 0x6241, 0x6303, 0x5E82 }, { 0x6301, 0x63C3, 0x5F42 }, { 0x63C1, 0x6483, 0x6002 },
    { 0x6481, 0x6543, 0x60C2 }, { 0x6541, 0x6603, 0x6182 }, { 0x66C1, 0x6783, 0x6302 }, { 0x6601, 0x66C3, 0x6242 },
    { 0x5941, 0x5A03, 0x5582 }, { 0x6841, 0x6903, 0x6482 }, { 0x6901, 0x69C3, 0x6542 }, { 0x69C1, 0x6A83, 0x6602 },
    { 0x6A81, 0x6B43, 0x6B43 }, { 0x6782, 0x6782, 0x6782 }, { 0x6C01, 0x6CC3, 0x6902 }, { 0x6CC1, 0x6D83, 0x69C2 },
    { 0x6D81, 0x6E43, 0x6E43 }, { 0x6781, 0x6843, 0x63C2 }, { 0x6B41, 0x6C03, 0x6842 }, { 0x6E41, 0x6F03, 0x6B42 },
    { 0x2A02, 0x2A02, 0x2A02 }, { 0x9F02, 0x9F02, 0x9F02 }, { 0x9E42, 0x9E42, 0x9E42 }, { 0x2AC1, 0x2AC3, 0x2C42 },
    { 0x2B81, 0x2B83, 0x2D02 }, { 0x2C41, 0x2C43, 0x2DC2 }, { 0x3002, 0x3002, 0x3002 }, { 0x2E82, 0x2E82, 0x2E82 },
    { 0x2F42, 0x2F42, 0x2F42 }, { 0x21C1, 0x21C3, 0x21C2 }, { 0x2DC1, 0x2DC3, 0x30C2 }, { 0x2E81, 0x2E83, 0x3182 },
    { 0x7141, 0x7203, 0x6FC2 }, { 0x7201, 0x72C3, 0x6E42 }, { 0x72C1, 0x7383, 0x6F02 }, { 0x6F01, 0x6FC3, 0x6C02 },
    { 0x6FC1, 0x7083, 0x6CC2 }, { 0x7081, 0x7143, 0x6D82 }, { 0x1681, 0x1683, 0x15C2 }, { 0x1741, 0x1743, 0x1682 },
    { 0x1801, 0x1803, 0x1742 }, { 0x18C1, 0x18C3, 0x18C2 }, { 0x1981, 0x1983, 0x1982 }, { 0x2A01, 0x2A03, 0x2B82 },
    { 0x2941, 0x2943, 0x2AC2 }, { 0x2281, 0x2283, 0x2282 }, { 0x2341, 0x2343, 0x2342 }, { 0x2401, 0x2403, 0x2402 },
    { 0x24C1, 0x24C3, 0x24C2 }, { 0x2581, 0x2583, 0x2582 }, { 0x2641, 0x2643, 0x2702 }, { 0xA081, 0xA143, 0x9FC2 },
    { 0xA2C1, 0xA383, 0xA202 }, { 0xA501, 0xA5C3, 0xA442 }, { 0xA741, 0xA803, 0xA682 }, { 0xA141, 0xA203, 0xA082 },
    { 0xA381, 0xA443, 0xA2C2 }, { 0xA5C1, 0xA683, 0xA502 }, { 0xA801, 0xA8C3, 0xA742 }, { 0xA201, 0xA2C3, 0xA142 },
    { 0xA441, 0xA503, 0xA382 }, { 0xA681, 0xA743, 0xA5C2 }, { 0xA8C1, 0xA983, 0xA802 }, { 0x2D01, 0x2D03, 0x2D03 },
    { 0x8041, 0x8103, 0x7D42 }, { 0x8101, 0x81C3, 0x7E02 }, { 0x81C1, 0x8283, 0x7EC2 }, { 0x84C1, 0x8583, 0x8282 },
    { 0x8581, 0x8643, 0x8342 }, { 0x8641, 0x8703, 0x8402 }, { 0x8281, 0x8343, 0x7F82 }, { 0x8341, 0x8403, 0x8042 },
    { 0x8401, 0x84C3, 0x8102 }, { 0x81C2, 0x81C2, 0x81C2 }, { 0x7B01, 0x7BC3, 0x7802 }, { 0x7BC1, 0x7C83, 0x78C2 },
    { 0x7EC1, 0x7F83, 0x7BC2 }, { 0x7F81, 0x8043, 0x7C82 }, { 0x7C81, 0x7D43, 0x7982 }, { 0x7D41, 0x7E03, 0x7A42 },
    { 0x7E01, 0x7EC3, 0x7B02 }, { 0x9CC1, 0x9D83, 0x9A82 }, { 0x9B41, 0x9C03, 0x9902 }, { 0x9A81, 0x9B43, 0x9842 },
    { 0x9C01, 0x9CC3, 0x99C2 }, { 0x9FC1, 0xA083, 0x9D82 }, { 0x9D81, 0x9E43, 0x9B42 }, { 0x9F01, 0x9FC3, 0x9CC2 },
    { 0x9E41, 0x9F03, 0x9C02 }, { 0x9601, 0x96C3, 0x93C2 }, { 0x9481, 0x9543, 0x9242 }, { 0x93C1, 0x9483, 0x9182 },
    { 0x9541, 0x9603, 0x9302 }, { 0x8F41, 0x9003, 0x8D02 }, { 0x8DC1, 0x8E83, 0x8B82 }, { 0x8D01, 0x8DC3, 0x8AC2 },
    { 0x8E81, 0x8F43, 0x8C42 }, { 0x99C1, 0x9A83, 0x9782 }, { 0x9841, 0x9903, 0x9602 }, { 0x9781, 0x9843, 0x9542 },
    { 0x9901, 0x99C3, 0x96C2 }, { 0x96C1, 0x9783, 0x9482 }, { 0x9301, 0x93C3, 0x90C2 }, { 0x9181, 0x9243, 0x8F42 },
    { 0x90C1, 0x9183, 0x8E82 }, { 0x9241, 0x9303, 0x9002 }, { 0x9001, 0x90C3, 0x8DC2 }, { 0x78C1, 0x7983, 0x75C2 },
    { 0x7681, 0x7743, 0x7382 }, { 0x7801, 0x78C3, 0x7502 }, { 0x7741, 0x7803, 0x7442 }, { 0x75C1, 0x7683, 0x72C2 },
    { 0x7381, 0x7443, 0x7082 }, { 0x7501, 0x75C3, 0x7202 }, { 0x7441, 0x7503, 0x7142 }, { 0x7981, 0x7A43, 0x7682 },
    { 0x7A41, 0x7B03, 0x7742 }, { 0x8C41, 0x8D03, 0x8A02 }, { 0x8941, 0x8A03, 0x8702 }, { 0x8B81, 0x8C43, 0x8942 },
    { 0x8881, 0x8943, 0x8642 }, { 0x8AC1, 0x8B83, 0x8882 }, { 0x8A01, 0x8AC3, 0x87C2 }, { 0x87C1, 0x8883, 0x8582 },
    { 0x8701, 0x87C3, 0x84C2 }, { 0x30C1, 0x30C3, 0x33C2 }, { 0xCC0, 0xCC0, 0xCC0 }, { 0xEC0, 0xEC0, 0xEC0 },
    { 0x1080, 0x1080, 0x1080 }, { 0x205, 0x205, 0x205 }, { 0x405, 0x405, 0x405 }, { 0x605, 0x605, 0x605 },
    { 0x805, 0x805, 0x805 }, { 0xA05, 0xA05, 0xA05 }, { 0xC05, 0xC05, 0xC05 }, { 0x1005, 0x1005, 0x1005 },
    { 0xE05, 0xE05, 0xE05 }, { 0x1205, 0x1205, 0x1205 }, { 0x1805, 0x1805, 0x1805 }, { 0x1E05, 0x1E05, 0x1E05 },
    { 0x1405, 0x1405, 0x1405 }, { 0x1605, 0x1605, 0x1605 }, { 0x1A05, 0x1A05, 0x1A05 }, { 0x1C05, 0x1C05, 0x1C05 },
    { 0x2005, 0x2005, 0x2005 }, { 0x2205, 0x2205, 0x2205 }, { 0x2405, 0x2405, 0x2405 }, { 0x2605, 0x2605, 0x2605 },
    { 0x2805, 0x2805, 0x2805 }, { 0x2A05, 0x2A05, 0x2A05 }, { 0x2C05, 0x2C05, 0x2C05 }, { 0x2E05, 0x2E05, 0x2E05 },
    { 0x3005, 0x3005, 0x3005 }, { 0x3205, 0x3205, 0x3205 }, { 0x3405, 0x3405, 0x3405 }, { 0x3605, 0x3605, 0x3605 },
    { 0x3805, 0x3805, 0x3805 }, { 0x3A05, 0x3A05, 0x3A05 }, { 0x3C05, 0x3C05, 0x3C05 }, { 0x3E05, 0x3E05, 0x3E05 },
    { 0x4005, 0x4005, 0x4005 }, { 0x4205, 0x4205, 0x4205 }, { 0x4405, 0x4405, 0x4405 }, { 0x4605, 0x4605, 0x4605 },
    { 0x4805, 0x4805, 0x4805 }, { 0x4A05, 0x4A05, 0x4A05 }, { 0x5005, 0x5005, 0x5005 }, { 0x4C05, 0x4C05, 0x4C05 },
    { 0x4E05, 0x4E05, 0x4E05 }, { 0x5205, 0x5205, 0x5205 }, { 0x5405, 0x5405, 0x5405 }, { 0x5605, 0x5605, 0x5605 },
    { 0x5805, 0x5805, 0x5805 }, { 0x5A05, 0x5A05, 0x5A05 }, { 0x2C04, 0x2C04, 0x2C04 }, { 0x2E04, 0x2E04, 0x2E04 },
    { 0x3604, 0x3604, 0x3604 }, { 0x3804, 0x3804, 0x3804 }, { 0x3004, 0x3004, 0x3004 }, { 0x4604, 0x4604, 0x4604 },
    { 0x3204, 0x3204, 0x3204 }, { 0x4804, 0x4804, 0x4804 }, { 0x3404, 0x3404, 0x3404 }, { 0x4A04, 0x4A04, 0x4A04 },
    { 0x3A04, 0x3A04, 0x3A04 }, { 0x3C04, 0x3C04, 0x3C04 }, { 0x3E04, 0x3E04, 0x3E04 }, { 0x4004, 0x4004, 0x4004 },
    { 0x4404, 0x4404, 0x4404 }, { 0x4204, 0x4204, 0x4204 }, { 0x4C04, 0x4C04, 0x4C04 }, { 0x4E04, 0x4E04, 0x4E04 },
    { 0x1C04, 0x1C04, 0x1C04 }, { 0x1E04, 0x1E04, 0x1E04 }, { 0x2804, 0x2804, 0x2804 }, { 0x2A04, 0x2A04, 0x2A04 },
    { 0x1004, 0x1004, 0x1004 }, { 0x1204, 0x1204, 0x1204 }, { 0x1404, 0x1404, 0x1404 }, { 0x1604, 0x1604, 0x1604 },
    { 0x1804, 0x1804, 0x1804 }, { 0x1A04, 0x1A04, 0x1A04 }, { 0x2004, 0x2004, 0x2004 }, { 0x2204, 0x2204, 0x2204 },
    { 0x2404, 0x2404, 0x2404 }, { 0x2604, 0x2604, 0x2604 }, { 4, 4, 4 }, { 0x204, 0x204, 0x204 },
    { 0x404, 0x404, 0x404 }, { 0x604, 0x604, 0x604 }, { 0x804, 0x804, 0x804 }, { 0xA04, 0xA04, 0xA04 },
    { 0xC04, 0xC04, 0xC04 }, { 0xE04, 0xE04, 0xE04 }, { 0x3541, 0x3603, 0x3603 }, { 0x3601, 0x36C3, 0x36C3 },
    { 0x36C1, 0x3783, 0x3A82 }, { 0x3B42, 0x3B42, 0x3B42 }, { 0x3841, 0x3903, 0x3CC2 }, { 0x3901, 0x39C3, 0x3D82 },
    { 0x39C1, 0x3A83, 0x3E42 }, { 0x3A81, 0x3B43, 0x3F02 }, { 0x3B41, 0x3C03, 0x3FC2 }, { 0x3C01, 0x3CC3, 0x3CC3 },
    { 0x3CC1, 0x3D83, 0x4082 }, { 0x3F01, 0x3FC3, 0x42C2 }, { 0x3D81, 0x3E43, 0x4142 }, { 0x3E41, 0x3F03, 0x4202 },
    { 0x3FC1, 0x4083, 0x4083 }, { 0x4081, 0x4143, 0x4442 }, { 0x4141, 0x4203, 0x4203 }, { 0x4502, 0x4502, 0x4502 },
    { 0x4201, 0x42C3, 0x42C3 }, { 0x42C1, 0x4383, 0x4383 }, { 0x4381, 0x4443, 0x45C2 }, { 0x4441, 0x4503, 0x4503 },
    { 0x4501, 0x45C3, 0x4682 }, { 0x45C1, 0x4683, 0x4683 }, { 0x4681, 0x4743, 0x4742 }, { 0x3781, 0x3843, 0x3C02 },
    { 0x4741, 0x4803, 0x4803 }, { 0x4801, 0x48C3, 0x48C3 }, { 0x48C1, 0x4983, 0x4802 }, { 0x48C2, 0x48C2, 0x48C2 },
    { 0x4A41, 0x4B03, 0x4A42 }, { 0x4B01, 0x4BC3, 0x4B02 }, { 0x4BC1, 0x4C83, 0x4BC2 }, { 0x4C81, 0x4D43, 0x4C82 },
    { 0x4D41, 0x4E03, 0x4D42 }, { 0x4E01, 0x4EC3, 0x4EC3 }, { 0x4EC1, 0x4F83, 0x4E02 }, { 0x5101, 0x51C3, 0x5042 },
    { 0x4F81, 0x5043, 0x4EC2 }, { 0x5041, 0x5103, 0x4F82 }, { 0x51C1, 0x5283, 0x5283 }, { 0x5281, 0x5343, 0x51C2 },
    { 0x5341, 0x5403, 0x5403 }, { 0x5282, 0x5282, 0x5282 }, { 0x5401, 0x54C3, 0x54C3 }, { 0x54C1, 0x5583, 0x5583 },
    { 0x5581, 0x5643, 0x5342 }, { 0x5641, 0x5703, 0x5703 }, { 0x5701, 0x57C3, 0x5402 }, { 0x57C1, 0x5883, 0x5883 },
    { 0x5881, 0x5943, 0x54C2 }, { 0x4981, 0x4A43, 0x4982 }, { 0x386, 0x386, 0x386 }, { 0x206, 0x206, 0x206 },
    { 0x86, 0x86, 0x86 }, { 0x106, 0x106, 0x106 }, { 0x186, 0x186, 0x186 }, { 6, 6, 6 }, { 0x286, 0x286, 0x286 },
    { 0x306, 0x306, 0x306 }, { 0x406, 0x406, 0x406 }, { 0x556, 0x556, 0x556 }, { 0x16, 0x16, 0x16 },
    { 0xD6, 0xD6, 0xD6 }, { 0x196, 0x196, 0x196 }, { 0x256, 0x256, 0x256 }, { 0x316, 0x316, 0x316 },
    { 0x3D6, 0x3D6, 0x3D6 }, { 0x496, 0x496, 0x496 }, { 0x616, 0x616, 0x616 }, { 0x560, 0x560, 0x560 },
    { 0x20, 0x20, 0x20 }, { 0xE0, 0xE0, 0xE0 }, { 0x1A0, 0x1A0, 0x1A0 }, { 0x260, 0x260, 0x260 },
    { 0x320, 0x320, 0x320 }, { 0x3E0, 0x3E0, 0x3E0 }, { 0x4A0, 0x4A0, 0x4A0 }, { 0x620, 0x620, 0x620 },
    { 7, 7, 7 }, { 0x207, 0x207, 0x207 }, { 0x407, 0x407, 0x407 }, { 0x107, 0x107, 0x107 },
    { 0x307, 0x307, 0x307 }, { 0x507, 0x507, 0x507 }, { 8, 8, 8 }, { 0x148, 0x148, 0x148 },
    { 0x288, 0x288, 0x288 }, { 0x3C8, 0x3C8, 0x3C8 }, { 0x508, 0x508, 0x508 }, { 0x648, 0x648, 0x648 },
    { 0x788, 0x788, 0x788 }, { 9, 9, 9 }, { 0x149, 0x149, 0x149 }, { 0x289, 0x289, 0x289 }, { 0xA, 0xA, 0xA },
    { 0xCA, 0xCA, 0xCA }, { 0x18A, 0x18A, 0x18A }, { 0x24A, 0x24A, 0x24A }, { 0x30A, 0x30A, 0x30A },
    { 0x3CA, 0x3CA, 0x3CA }, { 0xB, 0xB, 0xB }, { 0x10B, 0x10B, 0x10B }, { 0x20B, 0x20B, 0x20B },
    { 0x30B, 0x30B, 0x30B }, { 0x40B, 0x40B, 0x40B }, { 0x50B, 0x50B, 0x50B }, { 0x60B, 0x60B, 0x60B },
    { 0xC, 0xC, 0xC }, { 0x10C, 0x10C, 0x10C }, { 0x20C, 0x20C, 0x20C }, { 0x10, 0x10, 0x10 },
    { 0x190, 0x190, 0x190 }, { 0x310, 0x310, 0x310 }, { 0xD0, 0xD0, 0xD0 }, { 0x250, 0x250, 0x250 },
    { 0x3D0, 0x3D0, 0x3D0 }, { 0x11, 0x11, 0x11 }, { 0x111, 0x111, 0x111 }, { 0x211, 0x211, 0x211 },
    { 0x311, 0x311, 0x311 }, { 0x411, 0x411, 0x411 }, { 0x511, 0x511, 0x511 }, { 0x611, 0x611, 0x611 },
    { 0x12, 0x12, 0x12 }, { 0x112, 0x112, 0x112 }, { 0x212, 0x212, 0x212 }, { 0xD, 0xD, 0xD },
    { 0x18D, 0x18D, 0x18D }, { 0x24D, 0x24D, 0x24D }, { 0xCD, 0xCD, 0xCD }, { 0xE, 0xE, 0xE },
    { 0x30E, 0x30E, 0x30E }, { 0x10E, 0x10E, 0x10E }, { 0x20E, 0x20E, 0x20E }, { 0x40E, 0x40E, 0x40E },
    { 0x50E, 0x50E, 0x50E }, { 0x60E, 0x60E, 0x60E }, { 0xF, 0xF, 0xF }, { 0x10F, 0x10F, 0x10F },
    { 0x20F, 0x20F, 0x20F }, { 0x13, 0x13, 0x13 }, { 0x293, 0x293, 0x293 }, { 0x513, 0x513, 0x513 },
    { 0x153, 0x153, 0x153 }, { 0x3D3, 0x3D3, 0x3D3 }, { 0x653, 0x653, 0x653 }, { 0x14, 0x14, 0x14 },
    { 0x154, 0x154, 0x154 }, { 0x2D4, 0x2D4, 0x2D4 }, { 0x454, 0x454, 0x454 }, { 0x5D4, 0x5D4, 0x5D4 },
    { 0x754, 0x754, 0x754 }, { 0x8D4, 0x8D4, 0x8D4 }, { 0x315, 0x315, 0x315 }, { 0x15, 0x15, 0x15 },
    { 0x195, 0x195, 0x195 }, { 0xDA, 0xDA, 0xDA }, { 0x19A, 0x19A, 0x19A }, { 0x25A, 0x25A, 0x25A },
    { 0x1A, 0x1A, 0x1A }, { 0x1B, 0x1B, 0x1B }, { 0x11B, 0x11B, 0x11B }, { 0x21B, 0x21B, 0x21B },
    { 0x31B, 0x31B, 0x31B }, { 0x41B, 0x41B, 0x41B }, { 0x51B, 0x51B, 0x51B }, { 0x61B, 0x61B, 0x61B },
    { 0x1C, 0x1C, 0x1C }, { 0x11C, 0x11C, 0x11C }, { 0x21C, 0x21C, 0x21C }, { 0x17, 0x17, 0x17 },
    { 0x197, 0x197, 0x197 }, { 0x317, 0x317, 0x317 }, { 0xD7, 0xD7, 0xD7 }, { 0x257, 0x257, 0x257 },
    { 0x3D7, 0x3D7, 0x3D7 }, { 0x18, 0x18, 0x18 }, { 0x118, 0x118, 0x118 }, { 0x218, 0x218, 0x218 },
    { 0x318, 0x318, 0x318 }, { 0x518, 0x518, 0x518 }, { 0x418, 0x418, 0x418 }, { 0x618, 0x618, 0x618 },
    { 0x19, 0x19, 0x19 }, { 0x119, 0x119, 0x119 }, { 0x219, 0x219, 0x219 }, { 0x15D, 0x15D, 0x15D },
    { 0x3DD, 0x3DD, 0x3DD }, { 0x51D, 0x51D, 0x51D }, { 0x29D, 0x29D, 0x29D }, { 0x1D, 0x1D, 0x1D },
    { 0x65D, 0x65D, 0x65D }, { 0x1E, 0x1E, 0x1E }, { 0x19E, 0x19E, 0x19E }, { 0x31E, 0x31E, 0x31E },
    { 0x49E, 0x49E, 0x49E }, { 0x61E, 0x61E, 0x61E }, { 0x79E, 0x79E, 0x79E }, { 0x91E, 0x91E, 0x91E },
    { 0x31F, 0x31F, 0x31F }, { 0x1F, 0x1F, 0x1F }, { 0x19F, 0x19F, 0x19F }, { 0x21, 0x21, 0x21 },
    { 0xE1, 0xE1, 0xE1 }, { 0xCE1, 0xCE1, 0xCE1 }, { 0xDA1, 0xDA1, 0xDA1 }, { 0xE61, 0xE61, 0xE61 },
    { 0x561, 0x561, 0x561 }, { 0x621, 0x621, 0x621 }, { 0x6E1, 0x6E1, 0x6E1 }, { 0x7A1, 0x7A1, 0x7A1 },
    { 0x861, 0x861, 0x861 }, { 0x921, 0x921, 0x921 }, { 0x9E1, 0x9E1, 0x9E1 }, { 0xAA1, 0xAA1, 0xAA1 },
    { 0xB61, 0xB61, 0xB61 }, { 0xC21, 0xC21, 0xC21 }, { 0x1A1, 0x1A1, 0x1A1 }, { 0x261, 0x261, 0x261 },
    { 0x321, 0x321, 0x321 }, { 0x3E1, 0x3E1, 0x3E1 }, { 0x4A1, 0x4A1, 0x4A1 },
};
#endif
