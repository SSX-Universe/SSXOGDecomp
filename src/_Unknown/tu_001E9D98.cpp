#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "bx/bxobjnode.h"
// A link in a list that ends in a sentinel held by the list's owner (descriptive names).
struct tUnknown1EAC20 {
    void func_001EABD8(tUnknown1EAC20* node);
    void func_001EACB0(tUnknown1EAC20* node);
    void func_001EACF8();
    tUnknown1EAC20* func_001EAE20();
    void func_001EA750();
    void func_001EAAE0();
    void func_001EAAE8();
    void func_001EAB58(cBxReplayFrame* data);
    void func_001EAB80(cBxReplayFrame* data);
    void func_001EABB8(tUnknown1EAC20* node);
    void func_001EAC20();
    tUnknown1EAC20* func_001EAC38(int index);
    int func_001EAC78();
    void func_001EAD68(tUnknown1EAC20* node);
    void func_001EAD70(tUnknown1EAC20* node);
    tUnknown1EAC20* func_001EAD78();
    tUnknown1EAC20* func_001EAD80();
    void func_001EAD88();
    void func_001EADB0(tUnknown1EAC20* node);
    void func_001EAE18();
    char Unknown00[0x28];
    int Unknown28;
    int Unknown2C;
    tUnknown1EAC20* Next; // 0x30
    tUnknown1EAC20* Prev; // 0x34
    char Unknown38[0x19C];
    char Sentinel[0x38]; // 0x1D4
    char Unknown20C[0xC];
    int Unknown218;
    int Unknown21C;
    int Unknown220;
    char Unknown224[0x18];
    int Unknown23C;
    tUnknown1EAC20* end() { return reinterpret_cast<tUnknown1EAC20*>(Sentinel); }
};
// A saved state of 0x30 bytes (descriptive names).
struct tUnknown1EAB58 {
    void func_001EAB58(cBxReplayFrame* data);
    void func_001EAB80(cBxReplayFrame* data);
    int StateSize;
    int StateMarker;
    char Unknown08[0x28];
};
// The list's items have their table pointer at 0x1D0, after the data (descriptive names).
struct tUnknown1EABD8Data {
    char Unknown00[0x1D0];
    virtual void unknownSlot1();
    virtual void unknownSlot2();
};
// One item's state (descriptive names).
struct tUnknown1EAAF0 {
    void func_001EAAF0();
    void func_001EADD0();
    int Unknown00;
    int Unknown04;
    float Value;
    float Rate;
    float Unknown10;
    int Unknown14;
    int Unknown18;
    char Unknown1C;
    int Unknown20;
    int Unknown24;
    int Unknown28;
    int Unknown2C;
    int Unknown30;
    int Unknown34;
};
struct tUnknown1EA768 {
    void func_001EA768();
    char Unknown000[0x8];
    short Items[(0x194 - 0x8) / 6][3];
    short Targets[22][3]; // the second array
    char Unknown218[4];
    int Active;
    unsigned int Mask;
    int Unknown224;
    int Count;
    float Level;
};
struct tUnknown1EAE20Element {
    tUnknown1EAE20Element() {}
    char Unknown00[0x14];
};
extern "C" void func_001E9D98(short* item, short* target, int level);
extern void* D_002BBD98[];
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001E9D98);

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EA128);

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EA570);

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EA750__14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::func_001EA750()
{
    Unknown23C = 0;
    Unknown218 = 0;
    Unknown21C = 0;
    Unknown220 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EA768__14tUnknown1EA768);
#ifdef SKIP_ASM
// 68%: retail saves registers with sq/lq (this compiler uses sd), and orders the loop's steps otherwise
void tUnknown1EA768::func_001EA768()
{
    int value = static_cast<int>(Level * 32768.0f);
    int level = value < 0 ? 0 : (value > 0x7FFF ? 0x7FFF : value);
    unsigned short volume = level;
    if (Active) {
        unsigned int mask = Mask;
        for (int i = 0; i < Count; i++, mask >>= 1) {
            if (mask & 1) {
                func_001E9D98(Items[i], Targets[i], volume);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EA840);

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EAAE0__14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::func_001EAAE0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EAAE8__14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::func_001EAAE8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EAAF0__14tUnknown1EAAF0);
#ifdef SKIP_ASM
// 99.9%: one pair of stores is the other way round
void tUnknown1EAAF0::func_001EAAF0()
{
    ASSERT(Rate >= -1.0f);
    Value += Rate;
    if (Value >= 1.0f) {
        Value = 1.0f;
        Rate = 0.0f;
    } else if (Value <= 0.0f) {
        Value = 0.0f;
        Unknown24 = 1;
        Rate = 0.0f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EAB58__14tUnknown1EAB58P14cBxReplayFrame);
#ifdef SKIP_ASM
void tUnknown1EAB58::func_001EAB58(cBxReplayFrame* data)
{
    StateMarker = 0xDEADBF19;
    StateSize = 0x30;
    data->write(reinterpret_cast<char*>(this), 0x30);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EAB80__14tUnknown1EAB58P14cBxReplayFrame);
#ifdef SKIP_ASM
// 91%: retail saves s0 with sq/lq, ours with sd/ld (as in every function of this file that saves registers)
void tUnknown1EAB58::func_001EAB80(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(this), 0x30);
    ASSERT(StateSize == 0x30);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EABB8__14tUnknown1EAC20P14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::func_001EABB8(tUnknown1EAC20* node)
{
    node->Next = this;
    node->Prev = Prev;
    Prev->Next = node;
    Prev = node;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EABD8__14tUnknown1EAC20P14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::func_001EABD8(tUnknown1EAC20* node)
{
    node->Next->Prev = node->Prev;
    node->Prev->Next = node->Next;
    node->Prev = 0;
    node->Next = 0;
    reinterpret_cast<tUnknown1EABD8Data*>(node)->unknownSlot2();
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EAC20__14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::func_001EAC20()
{
    Next = 0;
    Prev = end();
    end()->Next = this;
    end()->Prev = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EAC38__14tUnknown1EAC20i);
#ifdef SKIP_ASM
tUnknown1EAC20* tUnknown1EAC20::func_001EAC38(int index)
{
    int i = 0;
    for (tUnknown1EAC20* node = Prev; node != end(); node = node->Prev) {
        ASSERT(node->Unknown28 != 0);
        if (i == index) {
            return node;
        }
        i++;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EAC78__14tUnknown1EAC20);
#ifdef SKIP_ASM
int tUnknown1EAC20::func_001EAC78()
{
    int count = 0;
    for (tUnknown1EAC20* node = Prev; node != end(); node = node->Prev) {
        ASSERT(node->Unknown28 != 0);
        count++;
    }
    return count;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EACB0__14tUnknown1EAC20P14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::func_001EACB0(tUnknown1EAC20* node)
{
    node->Next->Prev = node->Prev;
    node->Prev->Next = node->Next;
    node->Prev = 0;
    node->Next = 0;
    reinterpret_cast<tUnknown1EABD8Data*>(node)->unknownSlot1();
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EACF8__14tUnknown1EAC20);
#ifdef SKIP_ASM
// 82%: retail saves registers with sq/lq; this compiler uses sd
void tUnknown1EAC20::func_001EACF8()
{
    tUnknown1EAC20* node = Prev;
    while (node != end()) {
        ASSERT(node->Unknown28 != 0);
        tUnknown1EAC20* prev = node->Prev;
        reinterpret_cast<tUnknown1EABD8Data*>(node)->unknownSlot1();
        node = prev;
    }
    func_001EAC20();
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EAD68__14tUnknown1EAC20P14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::func_001EAD68(tUnknown1EAC20* node)
{
    Prev = node;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EAD70__14tUnknown1EAC20P14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::func_001EAD70(tUnknown1EAC20* node)
{
    Next = node;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EAD78__14tUnknown1EAC20);
#ifdef SKIP_ASM
tUnknown1EAC20* tUnknown1EAC20::func_001EAD78()
{
    return Prev;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EAD80__14tUnknown1EAC20);
#ifdef SKIP_ASM
tUnknown1EAC20* tUnknown1EAC20::func_001EAD80()
{
    return Next;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EAD88__14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::func_001EAD88()
{
    Next->Prev = Prev;
    Prev->Next = Next;
    Prev = 0;
    Next = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EADB0__14tUnknown1EAC20P14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::func_001EADB0(tUnknown1EAC20* node)
{
    node->Next = this;
    node->Prev = Prev;
    Prev->Next = node;
    Prev = node;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EADD0__14tUnknown1EAAF0);
#ifdef SKIP_ASM
// 63%: retail builds 0xFFFFFFFF with lui/ori and stores 0x8 last, in the delay slot
void tUnknown1EAAF0::func_001EADD0()
{
    Unknown20 = 0;
    Unknown18 = -1;
    Unknown10 = 1.0f;
    Unknown24 = 0;
    Unknown28 = 0;
    Unknown2C = 0;
    Rate = 0.0f;
    Unknown14 = 0;
    Unknown30 = 0;
    Unknown34 = 0;
    Unknown1C = 0;
    Value = 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EAE18__14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::func_001EAE18()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EAE20__14tUnknown1EAC20);
#ifdef SKIP_ASM
// 84%: retail saves s0 with sq/lq and keeps the -1 of an empty countdown loop in a register
tUnknown1EAC20* tUnknown1EAC20::func_001EAE20()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x1D0) = D_002BBD98;
    for (int i = 0x15; i >= 0; i--) {
    }
    reinterpret_cast<tUnknown1EAAF0*>(this)->func_001EADD0();
    return this;
}
#endif
