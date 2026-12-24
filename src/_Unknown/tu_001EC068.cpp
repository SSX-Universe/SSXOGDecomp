#include "common.h"
#include "_Unknown/tu_001C7E90.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "render/unknown295e90.h"
#include "render/bxps2tex.h"
#include "string.h"

// Placeholder classes: only the members these functions use. Descriptive names throughout.
// The base of the classes here: its vtable pointer follows one word (D_002BBEC8 is its vtable).
struct tUnknown1EF740 {
    tUnknown1EF740() { Unknown00 = 0; }
    virtual ~tUnknown1EF740();
    int Unknown00;
};
struct tUnknown1EF560Owner;
struct tUnknown1EE3E8;
struct tUnknown1EBC68;
// An item of tUnknown1EF560Owner. Its virtual functions are known only by their place in the table.
// The data an item points to (descriptive names).
struct tUnknown1EDF00Data {
    char Unknown00[0x2A];
    short Unknown2A;
    signed char Id;
    char Unknown2D[2];
    signed char NumNormals;
    int Unknown30;
};
struct tUnknown1EC448Normal { // a normal and the bone it follows
    float x;
    float y;
    float z;
    int Bone;
};
struct tUnknown1EC448 {
    t4Vector func_001EC448(int index, const t4Matrix* matrices);
    char Unknown00[0x18];
    tUnknown1EDF00Data* Header;
    char Unknown1C[0xC];
    tUnknown1EC448Normal* Normals;
};
struct tUnknown1EF560Base {
    int Unknown00;
    virtual void unknownSlot1();
    virtual void unknownSlot2(int pool);
    virtual void unknownSlot3(int arg);
    virtual void unknownSlot4(int arg);
    virtual void unknownSlot5(int arg);
    virtual void unknownSlot6(tUnknown1EF560Owner* owner);
    virtual void unknownSlot7(tUnknown1EF560Owner* owner);
    virtual void unknownSlot8(tUnknown1EF560Owner* owner, int arg);
    virtual void unknownSlot9(tUnknown1EF560Owner* owner);
};
struct tUnknown1EF560 : tUnknown1EF560Base {
    tUnknown1EF560() { Unknown00 = 0; Unknown08 = 0; Unknown0C = 0; Unknown14 = 0; }
    int Unknown08;
    int Unknown0C;
    char* Unknown10;
    int Unknown14;
    tUnknown1EDF00Data* Data; // 0x18
    char Unknown1C[0x18];
};
struct tUnknown1EF560Owner : tUnknown1EF740 {
    tUnknown1EF560Owner();
    virtual ~tUnknown1EF560Owner();
    virtual void unknownSlot2(int arg);
    virtual void unknownSlot3(int arg);
    virtual void unknownSlot4(int arg);
    virtual void unknownSlot5(int index, char* list);
    void func_001EDB88(int arg);
    void func_001EF5B8(int pool);
    void func_001EDEF0(int count);
    t4Vector func_001EE350(int item, int index, const t4Matrix* matrices);
    void func_001EDE60(int index, int arg);
    tUnknown1EF560* func_001EDFC0(int id);
    void func_001EE008(int index);
    void func_001EE128(int arg);
    void func_001EE1B8(const float* scale);
    void func_001EE228(int arg);
    void func_001EE2B0(int arg);
    void func_001EDEB0(char* data);
    void func_001EE058();
    void func_001EE0D8(int index);
    void func_001EE398(int index);
    void func_001EE338(int index, int arg);
    void func_001EE390(int arg);
    tUnknown1EF560* func_001EF560(int index);
    int func_001EF590();
    tUnknown1EF560* func_001EF598(int index);
    void func_001EF640(int* value);
    void func_001EF690(int* value);
    void func_001EF698();
    int func_001EF6A8();
    void func_001EF6B0(int value);
    int func_001EF6B8();
    void func_001EF738(int value);
    int Count;                // 0x8
    tUnknown1EF560* Items;    // 0xC
    int* Unknown10;
};
struct tUnknown1EF668 {
    int func_001EF668();
    int func_001EF680();
    char Unknown00[0x18];
    tUnknown1EDF00Data* Unknown18;
};
struct tUnknown1EE3E8Vector {
    float x, y, z;
};
struct tUnknown1EE3E8 : tUnknown1EF740 {
    virtual ~tUnknown1EE3E8();
    void func_001EE430();
    void func_001EE5C8(int count);
    t4Vector func_001EF058(int item, int index, const t4Matrix* matrices);
    void func_001EEE40(const float* scale);
    void func_001EED60(int flag);
    tUnknown1EF560Owner* func_001EE6A0(int index);
    void func_001EE738(void* dest, int unused, int index);
    void func_001EE750(int index, int slot);
    void func_001EE798(int slot);
    void func_001EEE30();
    void func_001EE480();
    void func_001EE960(const char* data, void* object);
    void func_001EE6C0(char* data);
    void func_001EE7D8(char* data);
    void func_001EEAB0(int index);
    void func_001EF0B0(int arg);
    void func_001EF2F8(int pool);
    void func_001EEF48(int arg);
    void func_001EEFD0(int arg);
    void func_001EF088(int arg);
    void func_001EF098(int arg);
    void func_001EF0A8(int arg);
    char* func_001EF238();
    int func_001EF240();
    void func_001EF248(int value);
    int func_001EF250();
    int func_001EF258();
    int func_001EF268(int index);
    int func_001EF280(int index);
    void func_001EF298(int a, int b);
    void func_001EF2C0();
    void func_001EF2C8();
    int func_001EF2D8();
    char* func_001EF2E0(int index);
    void func_001EE548();
    void func_001EE588();
    char Unknown0008[0x3E28];
    char Unknown3E30[17][0x250]; // 0x3E30
    int Unknown6580;
    tUnknown1EF560Owner* Unknown6584;
    int Unknown6588[17];
    int Unknown65CC[17];
    int Unknown6610;
    int Unknown6614;
    char* Unknown6618;
};
struct tUnknown1EE430 {
    void func_001EE450(int index, void* node);
    void func_001EE468(int index);
    char Unknown00[0x8];
    char Unknown08[1][0x3A8];
};
// Another class with the same base (D_002BBE78 is its vtable).
struct tUnknown1EF6C0 : tUnknown1EF740 {
    tUnknown1EF6C0();
    virtual ~tUnknown1EF6C0();
    int Unknown08;
    int Unknown0C;
    int Unknown10;
    char* Unknown14;
};
// An item's header and the entries the class below walks (descriptive names).
struct tUnknown1EC068Header {
    char Unknown00[0x28];
    short Unknown28;
    char Unknown2A[4];
    signed char Unknown2E;
};
struct tUnknown1EC068Entry {
    int Unknown00;
    int Unknown04;
    int Unknown08;
    char Unknown0C[0x10];
};
struct tUnknown1EC068Record {
    char Unknown00[0x10];
};
struct tUnknown1EC068 {
    void func_001EC068(void* arg);
    void func_001EC0D8(void* arg);
    char Unknown00[0x18];
    tUnknown1EC068Header* Header; // 0x18
    char Unknown1C[4];
    tUnknown1EC068Record* Records; // 0x20
    char Unknown24[8];
    tUnknown1EC068Entry* Entries; // 0x2C
};
// An entry of a model file (size 0x40): the header tu_001EB0E0 reads, with its name, its kind and where its data is.
struct tUnknown1EF168Entry {
    char Name[0x10];
    int Offset;
    char Unknown14[0x18];
    signed char Id;
    char Unknown2D[0x13];
};
struct tUnknown1EF168Header {
    int Version;
    short NumEntries;
};
inline void* operator new(unsigned int, void* place) { return place; }
struct tUnknown1EF140Header {
    int Version;
    short Unknown04;
    short First;
    int Second;
};
struct tUnknown1EF140 {
    void func_001EF108(const char* name);
    void func_001EF168(const char* name, int id, tUnknown1EBC68* model);
    void func_001EF140(char* data);
    int Unknown00;
    tUnknown1EF168Header* Unknown04;
    tUnknown1EF168Entry* Unknown08;
    char* Unknown0C;
};
struct tUnknown1EAC20 {
    void func_001EABB8(tUnknown1EAC20* node);
    void func_001EA750();
    void func_001EAC20();
};
struct tUnknown1EB0E0 { // the texture loader of tu_001EB0E0
    int func_001EB468(const char* tag);
    int func_001EB548(const char* tag);
};
struct tUnknown1EA768 { // tu_001E9D98
    void func_001EA768();
};
struct tUnknown1EBC68Header;
struct tUnknown1EBC48 {
    char* func_001EBC48(int size);
};
struct tUnknown1EDBA8Entry;
struct tUnknown1EDBA8Header {
    char Unknown00[0x28];
    short NumEntries;
};
struct tUnknown1EBC68 { // tu_001EB0E0: what an owner's items are
    void func_001EBD88(int arg);
    void func_001EDBA8();
    char Unknown00[0x18];
    tUnknown1EDBA8Header* Header;
    char Unknown1C[0x10];
    tUnknown1EDBA8Entry* Entries;
    void func_001EBC68(const tUnknown1EBC68Header* header, const void* data);
    void func_001EBF28(const float* scale);
};
void func_001EAE80(int pool);
extern "C" {
extern char D_00001878[]; // VU1 programs, by their addresses in micro memory
extern char D_000018B8[];
extern char D_00001A70[];
extern char D_00001C70[];
}
static inline unsigned long programCall(const char* program)
{
    return static_cast<unsigned long>((reinterpret_cast<unsigned int>(program) >> 3) | 0x14000000) << 32;
}
// An entry of a model (the same record as tu_001EB0E0's tUnknown1EBB68).
struct tUnknown1EDBA8Entry {
    int Flags;
    int Texture;
    int Unknown08;
    int Unknown0C;
    unsigned long* Unknown10;
    int Unknown14;
    unsigned long* Unknown18;
};
extern "C" int func_0025BE30(const char* a, const char* b, int length);
extern "C" {
void func_001EC180(tUnknown1EF560* item, int arg);
void func_001EC4D8(tUnknown1EF560*, int);
int func_00237128(const char*, int);
}
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EC068__14tUnknown1EC068Pv);
#ifdef SKIP_ASM
void tUnknown1EC068::func_001EC068(void* arg)
{
    for (int i = 0; i < Header->Unknown2E; i++) {
        static_cast<tUnknown1EB0E0*>(arg)->func_001EB468(Records[i].Unknown00);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EC0D8__14tUnknown1EC068Pv);
#ifdef SKIP_ASM
void tUnknown1EC068::func_001EC0D8(void* arg)
{
    tUnknown1EC068Entry* entries = Entries;
    for (int i = 0; i < Header->Unknown28; i++) {
        tUnknown1EC068Entry& entry = entries[i];
        entry.Unknown04 = static_cast<tUnknown1EB0E0*>(arg)->func_001EB548(Records[entry.Unknown04].Unknown00);
        if (entry.Unknown08 >= 0) {
            entry.Unknown08 = static_cast<tUnknown1EB0E0*>(arg)->func_001EB548(Records[entry.Unknown08].Unknown00);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EC180);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EC448__14tUnknown1EC448iPC8t4Matrix);
#ifdef SKIP_ASM
// 72%: retail reads the bone and makes the matrix's address between the first two coordinates
t4Vector tUnknown1EC448::func_001EC448(int index, const t4Matrix* matrices)
{
    ASSERT(index < Header->NumNormals);
    const tUnknown1EC448Normal* normal = &Normals[index];
    return matrices[normal->Bone] * t4Vector(normal->x, normal->y, normal->z, 1.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EC4D8);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EC9F8);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001ED7E8);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDB88__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EDB88(int arg)
{
    if (!Items) {
        reinterpret_cast<tUnknown1EBC68*>(this)->func_001EBD88(arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDBA8__14tUnknown1EBC68);
#ifdef SKIP_ASM
// 46%: the same packets; retail holds the two packet words and the draw state's members in saved registers
void tUnknown1EBC68::func_001EDBA8()
{
    unsigned long second = programCall(D_00001A70);
    unsigned long first = programCall(D_00001C70);
    void* list = D_002913B0.Unknown08;
    D_002913B0.func_001C5048(-1, 1);
    for (int i = 0; i < Header->NumEntries; i++) {
        tUnknown1EDBA8Entry* entry = &Entries[i];
        if (entry->Flags & 0x10) {
            if (entry->Flags & 1) {
                unsigned long* tail = entry->Unknown10;
                tail[1] = first;
                tail[0] = 0;
                unsigned long* start = D_002913B0.VifPtr;
                D_002913B0.VifPtr = start + 4;
                start[1] = 0;
                start[0] = static_cast<unsigned long>(static_cast<unsigned int>(entry->Unknown0C)) << 32 | 0x50000000;
                static_cast<cPS2DrawStateMan*>(list)->func_001D39E8(start, start + 2, 1);
            }
            entry = &Entries[i];
            if (entry->Flags & 2) {
                unsigned long* tail = entry->Unknown18;
                tail[1] = second;
                tail[0] = 0;
                unsigned long* start = D_002913B0.VifPtr;
                D_002913B0.VifPtr = start + 4;
                start[1] = 0;
                start[0] = static_cast<unsigned long>(static_cast<unsigned int>(entry->Unknown14)) << 32 | 0x50000000;
                static_cast<cPS2DrawStateMan*>(list)->func_001D39E8(start, start + 2, 1);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDD38);

INCLUDE_ASM("_Unknown/tu_001EC068", _$_19tUnknown1EF560Owner);
#ifdef SKIP_ASM
tUnknown1EF560Owner::~tUnknown1EF560Owner()
{
    Items = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDE60__19tUnknown1EF560Ownerii);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EDE60(int index, int arg)
{
    if (index < Count) {
        Items[index].unknownSlot5(arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDEB0__19tUnknown1EF560OwnerPc);
#ifdef SKIP_ASM
// Gives each item its part of the data.
void tUnknown1EF560Owner::func_001EDEB0(char* data)
{
    for (int i = 0; i < Count; i++) {
        Items[i].Unknown10 = data;
        data += (Items[i].Data->Unknown2A + Items[i].Data->Unknown30) << 6;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDEF0__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
// 84%: the same steps; the virtual call's operands are made in another order
// Makes count items in the pool.
void tUnknown1EF560Owner::func_001EDEF0(int count)
{
    ASSERT(!Count);
    ASSERT(!Items);
    Items = reinterpret_cast<tUnknown1EF560*>(reinterpret_cast<tUnknown1EBC48*>(this)->func_001EBC48(
        static_cast<unsigned int>(count * sizeof(tUnknown1EF560) * 8) >> 3));
    for (int i = 0; i < count; i++) {
        new (&Items[i]) tUnknown1EF560;
        Items[i].unknownSlot2(Unknown00);
    }
    Count = count;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDFC0__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
tUnknown1EF560* tUnknown1EF560Owner::func_001EDFC0(int id)
{
    for (int i = 0; i < Count; i++) {
        if (Items[i].Data->Id == id) {
            return &Items[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE008__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE008(int index)
{
    if (index < Count) {
        Items[index].unknownSlot6(this);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE058__19tUnknown1EF560Owner);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE058()
{
    for (int i = 0; i < Count; i++) {
        Items[i].unknownSlot6(this);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE0D8__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE0D8(int index)
{
    if (index < Count) {
        Items[index].unknownSlot7(this);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE128__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE128(int arg)
{
    for (int i = 0; i < Count; i++) {
        Items[i].unknownSlot8(this, arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE1B8__19tUnknown1EF560OwnerPCf);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE1B8(const float* scale)
{
    for (int i = 0; i < Count; i++) {
        reinterpret_cast<tUnknown1EBC68*>(&Items[i])->func_001EBF28(scale);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE228__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE228(int arg)
{
    for (int i = 0; i < Count; i++) {
        Items[i].unknownSlot3(arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE2B0__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE2B0(int arg)
{
    for (int i = 0; i < Count; i++) {
        Items[i].unknownSlot4(arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE338__19tUnknown1EF560Ownerii);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE338(int index, int arg)
{
    func_001EC180(&Items[index], -1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE350__19tUnknown1EF560OwneriiPC8t4Matrix);
#ifdef SKIP_ASM
t4Vector tUnknown1EF560Owner::func_001EE350(int item, int index, const t4Matrix* matrices)
{
    return reinterpret_cast<tUnknown1EC448*>(&Items[item])->func_001EC448(index, matrices);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE390__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE390(int arg)
{
    func_001EC4D8(Items, arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE398__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE398(int index)
{
    if (index < Count) {
        Items[index].unknownSlot9(this);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", _$_14tUnknown1EE3E8);
#ifdef SKIP_ASM
tUnknown1EE3E8::~tUnknown1EE3E8()
{
    func_001EE430();
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE430__14tUnknown1EE3E8);
#ifdef SKIP_ASM
// 52%: retail keeps the object in a0 and loads the pool into v0 first, ours the other way round
// Empties it and resets its pool (Unknown00 is the pool's number).
void tUnknown1EE3E8::func_001EE430()
{
    int pool = Unknown00;
    Unknown6584 = 0;
    Unknown6610 = 0;
    Unknown6614 = 0;
    Unknown6580 = 0;
    func_001EAE80(pool);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE450__14tUnknown1EE430iPv);
#ifdef SKIP_ASM
void tUnknown1EE430::func_001EE450(int index, void* node)
{
    reinterpret_cast<tUnknown1EAC20*>(Unknown08[index])->func_001EABB8(reinterpret_cast<tUnknown1EAC20*>(node));
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE468__14tUnknown1EE430i);
#ifdef SKIP_ASM
void tUnknown1EE430::func_001EE468(int index)
{
    reinterpret_cast<tUnknown1EAC20*>(Unknown08[index])->func_001EAC20();
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE480__14tUnknown1EE3E8);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EE480()
{
    for (int j = 0; j < 5; j++) {
        for (int i = 0; i < Unknown6610; i++) {
            Unknown6584[i].unknownSlot5(j, Unknown3E30[j]);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE548__14tUnknown1EE3E8);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EE548()
{
    for (int i = 0; i < 17; i++) {
        reinterpret_cast<tUnknown1EAC20*>(Unknown3E30[i])->func_001EA750();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE588__14tUnknown1EE3E8);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EE588()
{
    for (int i = 0; i < 17; i++) {
        reinterpret_cast<tUnknown1EA768*>(Unknown3E30[i])->func_001EA768();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE5C8__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
// 64%: retail has the owner's constructor in line, here it is the out-of-line copy
// Makes count owners in the pool.
void tUnknown1EE3E8::func_001EE5C8(int count)
{
    ASSERT(Unknown6610 || !Unknown6584);
    Unknown6610 = count;
    Unknown6584 = reinterpret_cast<tUnknown1EF560Owner*>(reinterpret_cast<tUnknown1EBC48*>(this)->func_001EBC48(
        static_cast<unsigned int>(count * sizeof(tUnknown1EF560Owner) * 8) >> 3));
    for (int i = 0; i < count; i++) {
        new (&Unknown6584[i]) tUnknown1EF560Owner;
        Unknown6584[i].unknownSlot2(Unknown00);
        Unknown6584[i].Unknown10 = Unknown65CC;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE6A0__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
tUnknown1EF560Owner* tUnknown1EE3E8::func_001EE6A0(int index)
{
    ASSERT(index < Unknown6610);
    return &Unknown6584[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE6C0__14tUnknown1EE3E8Pc);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EE6C0(char* data)
{
    Unknown6618 = data;
    for (int i = 0; i < Unknown6610; i++) {
        Unknown6584[i].func_001EDEB0(data);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE738__14tUnknown1EE3E8Pvii);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EE738(void* dest, int unused, int index)
{
    MEM_copy(dest, Unknown6618 + index * 0x40, 0x40);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE750__14tUnknown1EE3E8ii);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EE750(int index, int slot)
{
    if (index < Unknown6610) {
        ASSERT(slot < 17);
        int value = Unknown65CC[slot];
        if (value >= 0) {
            Unknown6584[index].func_001EE008(value);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE798__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
// Empties the slot the current owner keeps for it.
void tUnknown1EE3E8::func_001EE798(int slot)
{
    int index = Unknown6610 - 1;
    ASSERT(index >= 0);
    ASSERT(slot < 17);
    int value = Unknown65CC[slot];
    if (value >= 0) {
        Unknown6584[index].func_001EE0D8(value);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE7D8__14tUnknown1EE3E8Pc);
#ifdef SKIP_ASM
// 65%: the same packet; retail keeps the VifPtr address in a register through the loop
// Sends the particles' matrices to VU1.
void tUnknown1EE3E8::func_001EE7D8(char* data)
{
    unsigned long* start = D_002913B0.VifPtr;
    start[0] = 0x6000006D;
    start[2] = 0x1100000000000000;
    start[3] = 0x6C6B000700000000;
    start[1] = 0;
    const unsigned long* net = reinterpret_cast<const unsigned long*>(reinterpret_cast<char*>(&D_002913B0) + 0x13D0);
    start[4] = net[0];
    start[5] = net[1];
    start[6] = net[2];
    start[7] = net[3];
    start[8] = net[4];
    start[9] = net[5];
    start[10] = net[8];
    start[11] = net[9];
    start[12] = net[10];
    start[13] = net[11];
    start[14] = net[12];
    start[15] = net[13];
    start[16] = net[14];
    start[17] = net[15];
    D_002913B0.VifPtr = start + 18;
    const unsigned long* src = reinterpret_cast<const unsigned long*>(data);
    for (int i = 0; i < 25; i++) {
        unsigned long* out = D_002913B0.VifPtr;
        out[0] = src[0];
        out[1] = src[1];
        out[2] = src[2];
        out[3] = src[3];
        out[4] = src[4];
        out[5] = src[5];
        out[6] = src[6];
        out[7] = src[7];
        src += 8;
        D_002913B0.VifPtr = out + 8;
    }
    unsigned long* end = D_002913B0.VifPtr;
    D_002913B0.VifPtr = end + 2;
    end[1] = programCall(D_00001878);
    end[0] = 0;
    D_002913B0.func_001CB238(8, reinterpret_cast<int>(start));
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE960__14tUnknown1EE3E8PCcPv);
#ifdef SKIP_ASM
// 65%: as func_001EE7D8
void tUnknown1EE3E8::func_001EE960(const char* data, void* object)
{
    unsigned long* first = D_002913B0.VifPtr;
    static_cast<cPlayerShadow*>(object)->func_001C1A88(D_002913B0.VifPtr);
    unsigned long* start = D_002913B0.VifPtr;
    start[0] = 0x60000066;
    start[2] = 0x1100000000000000;
    start[3] = 0x6C64000E00000000;
    start[1] = 0;
    D_002913B0.VifPtr = start + 4;
    const unsigned long* src = reinterpret_cast<const unsigned long*>(data);
    for (int i = 0; i < 25; i++) {
        unsigned long* out = D_002913B0.VifPtr;
        out[0] = src[0];
        out[1] = src[1];
        out[2] = src[2];
        out[3] = src[3];
        out[4] = src[4];
        out[5] = src[5];
        out[6] = src[6];
        out[7] = src[7];
        src += 8;
        D_002913B0.VifPtr = out + 8;
    }
    unsigned long* end = D_002913B0.VifPtr;
    D_002913B0.VifPtr = end + 2;
    end[1] = programCall(D_000018B8);
    end[0] = 0;
    D_002913B0.func_001CB238(9, reinterpret_cast<int>(first));
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EEAB0__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EEAB0(int index)
{
    func_001EE7D8(Unknown6618);
    if (index >= Unknown6610) {
        index = Unknown6610 - 1;
        ASSERT(index >= 0);
    }
    Unknown6584[index].func_001EE058();
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EEB08);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EED60__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EED60(int flag)
{
    func_001EE7D8(Unknown6618);
    if (flag) {
        func_001EE750(0, 1);
    } else {
        func_001EE750(0, 0);
        func_001EE750(0, 2);
        func_001EE750(0, 3);
        func_001EE750(0, 7);
        func_001EE750(0, 0xB);
        func_001EE750(0, 0xC);
        func_001EE750(0, 0xF);
        func_001EE750(0, 0x10);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EEE30__14tUnknown1EE3E8);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EEE30()
{
    Unknown6584->func_001EE128(reinterpret_cast<int>(this));
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EEE40__14tUnknown1EE3E8PCf);
#ifdef SKIP_ASM
// Scales the models; the particles' vectors point the other way for a mirrored scale.
void tUnknown1EE3E8::func_001EEE40(const float* scale)
{
    float* mine = reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x661C);
    mine[0] = scale[0];
    mine[1] = scale[1];
    mine[2] = scale[2];
    tUnknown1EE3E8Vector v;
    v.x = scale[0];
    v.y = scale[1];
    v.z = scale[2];
    if (mine[0] < 0.0f) {
        v.x = -scale[0];
        v.y = -scale[1];
        v.z = -scale[2];
    }
    int count = Unknown6614;
    for (int i = 0; i < count; i++) {
        float* vector = reinterpret_cast<float*>(Unknown3E30[i] + 0x240);
        vector[0] = v.x;
        vector[1] = v.y;
        vector[2] = v.z;
    }
    for (int j = 0; j < Unknown6610; j++) {
        Unknown6584[j].func_001EE1B8(scale);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EEF48__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EEF48(int arg)
{
    for (int i = 0; i < Unknown6610; i++) {
        Unknown6584[i].unknownSlot3(arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EEFD0__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EEFD0(int arg)
{
    for (int i = 0; i < Unknown6610; i++) {
        Unknown6584[i].unknownSlot4(arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF058__14tUnknown1EE3E8iiPC8t4Matrix);
#ifdef SKIP_ASM
t4Vector tUnknown1EE3E8::func_001EF058(int item, int index, const t4Matrix* matrices)
{
    return Unknown6584->func_001EE350(item, index, matrices);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF088__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EF088(int arg)
{
    Unknown6584->func_001EE338(1, arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF098__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EF098(int arg)
{
    Unknown6584->func_001EE338(0, arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF0A8__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EF0A8(int arg)
{
    Unknown6584->func_001EE390(arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF0B0__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EF0B0(int i)
{
    for (; i < Unknown6584->Count; i++) {
        ASSERT(i < Unknown6584->Count);
        Unknown6584->func_001EE398(i);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF108__14tUnknown1EF140PCc);
#ifdef SKIP_ASM
void tUnknown1EF140::func_001EF108(const char* name)
{
    Unknown00 = func_00237128(name, 0);
    func_001EF140(reinterpret_cast<char*>(Unknown00));
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF140__14tUnknown1EF140Pc);
#ifdef SKIP_ASM
// ASSERT(*reinterpret_cast<int*>(data) == 3); ASSERT(header); reinterpret_cast<char*>(header) + header->First
void tUnknown1EF140::func_001EF140(char* data)
{
    ASSERT(*reinterpret_cast<int*>(data) == 3);
    tUnknown1EF140Header* header = reinterpret_cast<tUnknown1EF140Header*>(data);
    Unknown04 = reinterpret_cast<tUnknown1EF168Header*>(data);
    ASSERT(header);
    Unknown08 = reinterpret_cast<tUnknown1EF168Entry*>(reinterpret_cast<char*>(header) + header->First);
    Unknown0C = reinterpret_cast<char*>(header) + header->Second;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF168__14tUnknown1EF140PCciP14tUnknown1EBC68);
#ifdef SKIP_ASM
// 90%: the same steps; the loop is rotated otherwise
// Loads the model with this name and kind from the file.
void tUnknown1EF140::func_001EF168(const char* name, int id, tUnknown1EBC68* model)
{
    for (int i = 0; i < Unknown04->NumEntries; i++) {
        tUnknown1EF168Entry* entry = &Unknown08[i];
        if (entry->Id == id && func_0025BE30(entry->Name, name, 0xF) == 0) {
            model->func_001EBC68(reinterpret_cast<const tUnknown1EBC68Header*>(entry), Unknown0C + entry->Offset);
            return;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF238__14tUnknown1EE3E8);
#ifdef SKIP_ASM
char* tUnknown1EE3E8::func_001EF238()
{
    return Unknown6618;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF240__14tUnknown1EE3E8);
#ifdef SKIP_ASM
int tUnknown1EE3E8::func_001EF240()
{
    return Unknown6610;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF248__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EF248(int value)
{
    Unknown6614 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF250__14tUnknown1EE3E8);
#ifdef SKIP_ASM
int tUnknown1EE3E8::func_001EF250()
{
    return Unknown6614;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF258__14tUnknown1EE3E8);
#ifdef SKIP_ASM
int tUnknown1EE3E8::func_001EF258()
{
    return Unknown6584->Count;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF268__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
int tUnknown1EE3E8::func_001EF268(int index)
{
    ASSERT(index < 17);
    return Unknown65CC[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF280__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
int tUnknown1EE3E8::func_001EF280(int index)
{
    ASSERT(index < Unknown6614);
    return Unknown6588[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF298__14tUnknown1EE3E8ii);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EF298(int a, int b)
{
    ASSERT(a < 17);
    ASSERT(b < 17);
    Unknown6588[a] = b;
    Unknown65CC[b] = a;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF2C0__14tUnknown1EE3E8);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EF2C0()
{
    Unknown6580 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF2C8__14tUnknown1EE3E8);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EF2C8()
{
    ASSERT(Unknown6580 == 0);
    Unknown6580 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF2D8__14tUnknown1EE3E8);
#ifdef SKIP_ASM
int tUnknown1EE3E8::func_001EF2D8()
{
    return Unknown6580;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF2E0__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
char* tUnknown1EE3E8::func_001EF2E0(int index)
{
    return Unknown3E30[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF2F8__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EF2F8(int pool)
{
    Unknown00 = pool;
    for (int i = 0; i < Unknown6610; i++) {
        Unknown6584[i].unknownSlot2(pool);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF380);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF560__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
tUnknown1EF560* tUnknown1EF560Owner::func_001EF560(int index)
{
    ASSERT(index < 17);
    return &Items[Unknown10[index]];
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF590__19tUnknown1EF560Owner);
#ifdef SKIP_ASM
int tUnknown1EF560Owner::func_001EF590()
{
    return Count;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF598__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
tUnknown1EF560* tUnknown1EF560Owner::func_001EF598(int index)
{
    ASSERT(index < Count);
    return &Items[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF5B8__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
// Keeps the pool and tells each item.
void tUnknown1EF560Owner::func_001EF5B8(int pool)
{
    Unknown00 = pool;
    for (int i = 0; i < Count; i++) {
        Items[i].unknownSlot2(pool);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF640__19tUnknown1EF560OwnerPi);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EF640(int* value)
{
    Unknown10 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", __19tUnknown1EF560Owner);
#ifdef SKIP_ASM
tUnknown1EF560Owner::tUnknown1EF560Owner()
{
    Count = 0;
    Items = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF668__14tUnknown1EF668);
#ifdef SKIP_ASM
int tUnknown1EF668::func_001EF668()
{
    return Unknown18->Unknown2A + Unknown18->Unknown30;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF680__14tUnknown1EF668);
#ifdef SKIP_ASM
int tUnknown1EF668::func_001EF680()
{
    return Unknown18->Unknown2A;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF690__19tUnknown1EF560OwnerPi);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EF690(int* value)
{
    Unknown10 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF698__19tUnknown1EF560Owner);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EF698()
{
    Items = reinterpret_cast<tUnknown1EF560*>(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF6A8__19tUnknown1EF560Owner);
#ifdef SKIP_ASM
int tUnknown1EF560Owner::func_001EF6A8()
{
    return reinterpret_cast<int>(Items);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF6B0__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EF6B0(int value)
{
    Count = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF6B8__19tUnknown1EF560Owner);
#ifdef SKIP_ASM
int tUnknown1EF560Owner::func_001EF6B8()
{
    return Count;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", _$_14tUnknown1EF6C0);
#ifdef SKIP_ASM
tUnknown1EF6C0::~tUnknown1EF6C0()
{
    delete[] Unknown14;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", __14tUnknown1EF6C0);
#ifdef SKIP_ASM
tUnknown1EF6C0::tUnknown1EF6C0()
{
    Unknown08 = 0;
    Unknown0C = 0;
    Unknown14 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF738__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EF738(int value)
{
    Unknown00 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", _$_14tUnknown1EF740);
#ifdef SKIP_ASM
tUnknown1EF740::~tUnknown1EF740()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF768__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001EF768(void* block)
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

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF7D0__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete[]).
void func_001EF7D0(void* block)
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
