#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "string.h"

// Placeholder classes: only the members these functions use. Descriptive names throughout.
struct tUnknown1EE008; // 0x14 bytes
struct tUnknown1EF560 { // 0x34 bytes each in tUnknown1EF560Owner
    char Unknown00[0x34];
};
struct tUnknown1EF668Data {
    char Unknown00[0x2A];
    short Unknown2A;
    char Unknown2C[4];
    int Unknown30;
};
struct tUnknown1EE008 {
    char Unknown00[0x8];
    int Unknown08;
    char Unknown0C[0x8];
};
struct tUnknown1EF560Owner {
    void func_001EDB88();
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
    int Unknown00;
    int Unknown04;
    int Count;                // 0x8
    tUnknown1EF560* Items;    // 0xC
    int* Unknown10;
};
struct tUnknown1EF668 {
    int func_001EF668();
    int func_001EF680();
    char Unknown00[0x18];
    tUnknown1EF668Data* Unknown18;
};
struct tUnknown1EE3E8 {
    tUnknown1EE008* func_001EE6A0(int index);
    void func_001EE738(void* dest, int unused, int index);
    void func_001EE750(int index, int slot);
    void func_001EE798(int slot);
    void func_001EEE30();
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
    char Unknown0000[0x3E30];
    char Unknown3E30[17][0x250]; // 0x3E30
    int Unknown6580;
    tUnknown1EE008* Unknown6584;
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
struct tUnknown1EF140Header {
    int Version;
    short Unknown04;
    short First;
    int Second;
};
struct tUnknown1EF140 {
    void func_001EF108(const char* name);
    void func_001EF140(char* data);
    int Unknown00;
    char* Unknown04;
    char* Unknown08;
    char* Unknown0C;
};
struct tUnknown1EAC20 {
    void func_001EABB8(tUnknown1EAC20* node);
    void func_001EA750();
    void func_001EAC20();
};
extern "C" {
void func_001EC180(tUnknown1EF560* item, int arg);
void func_001EBD88(tUnknown1EF560Owner*);
void func_001EC4D8(tUnknown1EF560*, int);
void func_001EE008(tUnknown1EE008*, int);
void func_001EE0D8(tUnknown1EE008*, int);
void func_001EE128(tUnknown1EE008*, tUnknown1EE3E8*);
void func_001EA768(void*);
int func_00237128(const char*, int);
}
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EC068);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EC0D8);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EC180);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EC448);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EC4D8);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EC9F8);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001ED7E8);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDB88__19tUnknown1EF560Owner);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EDB88()
{
    if (!Items) {
        func_001EBD88(this);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDBA8);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDD38);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDE48);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDE60);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDEB0);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDEF0);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDFC0);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE008);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE058);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE0D8);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE128);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE1B8);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE228);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE2B0);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE338__19tUnknown1EF560Ownerii);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE338(int index, int arg)
{
    func_001EC180(&Items[index], -1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE350);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE390__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE390(int arg)
{
    func_001EC4D8(Items, arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE398);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE3E8);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE430);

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

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE480);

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
        func_001EA768(Unknown3E30[i]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE5C8);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE6A0__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
tUnknown1EE008* tUnknown1EE3E8::func_001EE6A0(int index)
{
    ASSERT(index < Unknown6610);
    return &Unknown6584[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE6C0);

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
            func_001EE008(&Unknown6584[index], value);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE798__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
// 69%: retail loads the count before the assertion's test, ours after
void tUnknown1EE3E8::func_001EE798(int slot)
{
    int count = Unknown6610;
    ASSERT(slot < 17);
    int value = Unknown65CC[slot];
    if (value >= 0) {
        func_001EE0D8(&Unknown6584[count - 1], value);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE7D8);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE960);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EEAB0);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EEB08);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EED60);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EEE30__14tUnknown1EE3E8);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EEE30()
{
    func_001EE128(Unknown6584, this);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EEE40);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EEF48);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EEFD0);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF058);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF088__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EF088(int arg)
{
    reinterpret_cast<tUnknown1EF560Owner*>(Unknown6584)->func_001EE338(1, arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF098__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EF098(int arg)
{
    reinterpret_cast<tUnknown1EF560Owner*>(Unknown6584)->func_001EE338(0, arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF0A8__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EF0A8(int arg)
{
    reinterpret_cast<tUnknown1EF560Owner*>(Unknown6584)->func_001EE390(arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF0B0);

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
// 79%: retail loads the short offset first and stores 0x8 then 0xC, ours the int offset first
void tUnknown1EF140::func_001EF140(char* data)
{
    ASSERT(*reinterpret_cast<int*>(data) == 3);
    Unknown04 = data;
    tUnknown1EF140Header* header = reinterpret_cast<tUnknown1EF140Header*>(data);
    Unknown08 = data + header->First;
    Unknown0C = data + header->Second;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF168);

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
    return Unknown6584->Unknown08;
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

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF2F8);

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

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF5B8);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF640__19tUnknown1EF560OwnerPi);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EF640(int* value)
{
    Unknown10 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF648);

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

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF6C0);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF710);

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF738__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EF738(int value)
{
    Unknown00 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF740);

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
