#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "bx/bxobjnode.h"
#include "math/vector.h"
#include <string.h>
extern "C" int abs(int);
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
// Three angles (a full turn is 0x10000).
struct tUnknownAngles {
    short V[3];
};
// Eight values of one angle, handed over as one quadword.
struct tUnknownAngleRow {
    short V[8];
} __attribute__((aligned(16)));
// Blends eight sets of angles at once with the EE's parallel instructions (hand-written; not decompiled).
extern "C" void func_001EA128(tUnknownAngleRow* x, tUnknownAngleRow* y, tUnknownAngleRow* z, tQuadWord targetX,
                              tQuadWord targetY, tQuadWord targetZ, int level);
extern "C" void func_001EA570(tUnknownAngles* angles, tUnknownAngles* targets, int count, float amount);
// The pose being blended (descriptive names).
struct tUnknown1EA840Pose {
    char Unknown000[0x8];
    tUnknownAngles Angles[22];
    t3Vector Vectors[22];
    tUnknownAngles Latest[22]; // 0x194
    int Count;
    int LatestCount;
    int LatestMode;
    float Weight;
    int LatestSize;
    float LatestWeight;
    t3Vector Position;
    int HasVectors;
    t3Vector Scale;
};
// What one animation gives to it.
struct tUnknown1EA840Source {
    char Unknown00[0x8];
    float Weight;
    char Unknown0C[0xC];
    int Mode;
    signed char Size;
    char Unknown1D[0xF];
    int HasVectors;
    char Unknown30[0x8];
    tUnknownAngles Angles[22];
    t3Vector Vectors[22];
    t3Vector Position; // 0x1C4
};
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001E9D98);
#ifdef SKIP_ASM
// 89.79%: checked against the assembly; the behaviour is the same; registers and the order of some additions differ,
// and retail forms one 0x4000 that ours has folded.
// Moves a set of three angles towards another the shorter way, level / 0x8000 of it: the same direction has a second
// set of angles (half a turn on the first and last, the middle one mirrored), and the nearer one is taken.
extern "C" void func_001E9D98(short* item, short* target, int level)
{
    unsigned short amount = level;
    tUnknownAngles from;
    short turnX;
    short nearX;
    short farX;
    short otherX;
    short quarterX;
    short deltaX = static_cast<unsigned short>(target[0]) - static_cast<unsigned short>(item[0]);
    if (deltaX > 0) {
        nearX = deltaX - 0x2000;
        quarterX = 0x2000;
        if (nearX > 0) {
            otherX = 0x4000;
            farX = 0x4000 - nearX;
        } else {
            farX = deltaX;
            otherX = 0;
            nearX = -nearX;
        }
    } else {
        nearX = deltaX + 0x2000;
        quarterX = -0x2000;
        if (nearX > 0) {
            otherX = 0;
            farX = -deltaX;
        } else {
            nearX = -nearX;
            farX = deltaX + 0x4000;
            otherX = -0x4000;
        }
    }

    int targetY = static_cast<unsigned short>(target[1]);
    int itemY = static_cast<unsigned short>(item[1]);
    short sum = targetY + itemY;
    short mirrorY;
    short nearY;
    if (sum > 0) {
        mirrorY = 0x2000 - itemY;
        nearY = targetY - mirrorY;
    } else {
        mirrorY = -0x2000 - itemY;
        nearY = sum + 0x2000;
    }
    if (nearY < 0) {
        nearY = -nearY;
    }
    short wrapped = sum - 0x6000;
    if (wrapped < 0) {
        wrapped = -wrapped;
    }
    if (wrapped < nearY) {
        nearY = wrapped;
        mirrorY = 0x6000 - itemY;
    }

    short deltaY = targetY - itemY;
    short farY = deltaY + 0x4000;
    if (farY < 0) {
        farY = -farY;
    }
    short otherY;
    short size = abs(deltaY);
    if (size < farY) {
        farY = size;
        otherY = 0;
    } else {
        otherY = -0x4000;
    }
    short back = deltaY - 0x4000;
    if (back < 0) {
        back = -back;
    }
    if (back < farY) {
        farY = back;
        otherY = 0x4000;
    }

    unsigned short itemZ = item[2];
    short deltaZ = static_cast<unsigned short>(target[2]) - itemZ;
    short farZ = deltaZ + 0x4000;
    if (farZ < 0) {
        farZ = -farZ;
    }
    short otherZ;
    short sizeZ = abs(deltaZ);
    if (sizeZ < farZ) {
        farZ = sizeZ;
        otherZ = 0;
    } else {
        otherZ = -0x4000;
    }
    short backZ = deltaZ - 0x4000;
    if (backZ < 0) {
        backZ = -backZ;
    }
    if (backZ < farZ) {
        farZ = backZ;
        otherZ = 0x4000;
    }

    short nearZ = deltaZ + 0x2000;
    if (nearZ < 0) {
        nearZ = -nearZ;
    }
    short quarterZ = deltaZ - 0x2000;
    if (quarterZ < 0) {
        quarterZ = -quarterZ;
    }
    if (quarterZ < nearZ) {
        nearZ = quarterZ;
        quarterZ = 0x2000;
    } else {
        quarterZ = -0x2000;
    }

    if (nearX + nearY + nearZ < farX + farY + farZ) {
        from.V[0] = quarterX + item[0];
        from.V[1] = mirrorY;
        from.V[2] = quarterZ + itemZ;
    } else {
        from.V[1] = otherY + itemY;
        from.V[2] = otherZ + itemZ;
        from.V[0] = otherX + item[0];
    }

    item[0] = from.V[0] + (((target[0] - from.V[0]) * amount) >> 15);
    item[1] = from.V[1] + (((target[1] - from.V[1]) * amount) >> 15);
    item[2] = from.V[2] + (((target[2] - from.V[2]) * amount) >> 15);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EA128);
#ifdef SKIP_ASM
// 0.0%: checked against the assembly; hand-written EE parallel code (psubh, pcgth, pand, pabsh, pmulth) that C++
// can't express. This is what it does, lane by lane.
// func_001E9D98's blend on eight sets of angles at once, the targets coming in three registers. It is not quite that
// function: an absolute value of -0x8000 saturates here, and the sums compared and the differences blended wrap at
// 16 bits.
static inline short saturatedAbs(short value)
{
    return value == -0x8000 ? 0x7FFF : (value < 0 ? -value : value);
}
extern "C" void func_001EA128(tUnknownAngleRow* x, tUnknownAngleRow* y, tUnknownAngleRow* z, tQuadWord targetX,
                              tQuadWord targetY, tQuadWord targetZ, int level)
{
    const short* toX = reinterpret_cast<const short*>(&targetX);
    const short* toY = reinterpret_cast<const short*>(&targetY);
    const short* toZ = reinterpret_cast<const short*>(&targetZ);
    short amount = level;
    for (int i = 0; i < 8; i++) {
        short itemX = x->V[i];
        short itemY = y->V[i];
        short itemZ = z->V[i];

        short deltaX = toX[i] - itemX;
        short quarterX = deltaX > 0 ? 0x2000 : -0x2000;
        short nearX = deltaX - quarterX;
        short farX;
        short otherX;
        if (deltaX > 0) {
            farX = nearX > 0 ? 0x4000 - nearX : deltaX;
            otherX = nearX > 0 ? 0x4000 : 0;
        } else {
            farX = nearX > 0 ? -deltaX : deltaX + 0x4000;
            otherX = nearX > 0 ? 0 : -0x4000;
        }
        nearX = saturatedAbs(nearX);

        short sum = toY[i] + itemY;
        short mirrorY = (sum > 0 ? 0x2000 : -0x2000) - itemY;
        short nearY = saturatedAbs(sum > 0 ? toY[i] - mirrorY : sum + 0x2000);
        short wrapped = saturatedAbs(sum - 0x6000);
        if (wrapped < nearY) {
            nearY = wrapped;
            mirrorY = 0x6000 - itemY;
        }

        short deltaY = toY[i] - itemY;
        short farY = saturatedAbs(deltaY + 0x4000);
        short size = saturatedAbs(deltaY);
        short otherY = -0x4000;
        if (size < farY) {
            farY = size;
            otherY = 0;
        }
        short back = saturatedAbs(deltaY - 0x4000);
        if (back < farY) {
            farY = back;
            otherY = 0x4000;
        }

        short deltaZ = toZ[i] - itemZ;
        short farZ = saturatedAbs(deltaZ + 0x4000);
        short sizeZ = saturatedAbs(deltaZ);
        short otherZ = -0x4000;
        if (sizeZ < farZ) {
            farZ = sizeZ;
            otherZ = 0;
        }
        short backZ = saturatedAbs(deltaZ - 0x4000);
        if (backZ < farZ) {
            farZ = backZ;
            otherZ = 0x4000;
        }
        short nearZ = saturatedAbs(deltaZ + 0x2000);
        short quarterZ = -0x2000;
        short past = saturatedAbs(deltaZ - 0x2000);
        if (past < nearZ) {
            nearZ = past;
            quarterZ = 0x2000;
        }

        short fromX;
        short fromY;
        short fromZ;
        if (static_cast<short>(nearX + nearY + nearZ) < static_cast<short>(farX + farY + farZ)) {
            fromX = itemX + quarterX;
            fromY = mirrorY;
            fromZ = itemZ + quarterZ;
        } else {
            fromX = itemX + otherX;
            fromY = itemY + otherY;
            fromZ = itemZ + otherZ;
        }

        x->V[i] = fromX + ((static_cast<short>(toX[i] - fromX) * amount) >> 15);
        y->V[i] = fromY + ((static_cast<short>(toY[i] - fromY) * amount) >> 15);
        z->V[i] = fromZ + ((static_cast<short>(toZ[i] - fromZ) * amount) >> 15);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001E9D98", func_001EA570);
#ifdef SKIP_ASM
// 81.00%: checked against the assembly; the behaviour is the same; registers and the frame's layout differ.
// Blends a list of angle sets towards another, eight at a time while enough are left.
extern "C" void func_001EA570(tUnknownAngles* angles, tUnknownAngles* targets, int count, float amount)
{
    int value = static_cast<int>(amount * 32768.0f);
    unsigned short level = value < 0 ? 0 : (value > 0x7FFF ? 0x7FFF : value);
    for (int i = 0; i < count; i += 8) {
        int size = count - i;
        if (size < 2) {
            for (; size > 0; size--) {
                func_001E9D98(angles->V, targets->V, level);
                angles++;
                targets++;
            }
        } else {
            if (size > 8) {
                size = 8;
            }
            tUnknownAngleRow x;
            tUnknownAngleRow y;
            tUnknownAngleRow z;
            tUnknownAngleRow targetX;
            tUnknownAngleRow targetY;
            tUnknownAngleRow targetZ;
            for (int j = 0; j < size; j++) {
                x.V[j] = angles[j].V[0];
                y.V[j] = angles[j].V[1];
                z.V[j] = angles[j].V[2];
                targetX.V[j] = targets[j].V[0];
                targetY.V[j] = targets[j].V[1];
                targetZ.V[j] = targets[j].V[2];
            }
            func_001EA128(&x, &y, &z, *reinterpret_cast<tQuadWord*>(&targetX), *reinterpret_cast<tQuadWord*>(&targetY),
                          *reinterpret_cast<tQuadWord*>(&targetZ), level);
            for (int k = 0; k < size; k++) {
                angles->V[0] = x.V[k];
                angles->V[1] = y.V[k];
                angles->V[2] = z.V[k];
                angles++;
                targets++;
            }
        }
    }
}
#endif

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
// 67.67%: checked against the assembly; the behaviour is the same; retail saves registers with sq/lq (this compiler
// uses sd) and orders the loop's steps otherwise.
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
#ifdef SKIP_ASM
// 95.48%: checked against the assembly; the behaviour is the same; registers differ, and ours loads a -1 retail does
// not.
// Adds one animation to the pose with its weight; a source with a mode other than -1 is only kept for later.
extern "C" void func_001EA840(tUnknown1EA840Pose* pose, tUnknown1EA840Source* source)
{
    int mode = source->Mode;
    int size = source->Size;
    float weight = source->Weight;
    if (mode == -1) {
        if (pose->Count == 0) {
            pose->Weight = weight;
            pose->Position = source->Position;
            if (source->HasVectors) {
                for (int i = 0; i < size; i++) {
                    pose->Vectors[i].Vector.X = source->Vectors[i].Vector.X * pose->Scale.Vector.X;
                    pose->Vectors[i].Vector.Y = source->Vectors[i].Vector.Y * pose->Scale.Vector.Y;
                    pose->Vectors[i].Vector.Z = source->Vectors[i].Vector.Z * pose->Scale.Vector.Z;
                }
                pose->HasVectors = 1;
            }
            MEM_copy(pose->Angles, source->Angles, size * sizeof(tUnknownAngles));
        } else {
            float old = pose->Weight;
            float total = weight + old;
            float inverse = 1.0f / total;
            pose->Weight = total;
            float oldShare = old * inverse;
            float share = weight * inverse;
            if (source->HasVectors) {
                pose->HasVectors = 1;
                for (int i = 0; i < size; i++) {
                    pose->Vectors[i] = source->Vectors[i] * share + pose->Vectors[i] * oldShare;
                }
            }
            func_001EA570(pose->Angles, source->Angles, size, share);
            pose->Position = source->Position * share + pose->Position * oldShare;
        }
        pose->Count++;
    } else {
        pose->LatestMode = mode;
        pose->LatestWeight = weight;
        pose->LatestSize = size;
        MEM_copy(pose->Latest, source->Angles, size * sizeof(tUnknownAngles));
        pose->LatestCount++;
    }
}
#endif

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
// 99.92%: checked against the assembly; the behaviour is the same; one pair of stores is the other way round.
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
// 91.43%: checked against the assembly; the behaviour is the same; retail saves s0 with sq/lq, ours with sd/ld.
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
// 81.93%: checked against the assembly; the behaviour is the same; retail saves registers with sq/lq, this compiler
// uses sd.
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
// 80.00%: checked against the assembly; the behaviour is the same; retail stores 0x8 last, in the delay slot.
void tUnknown1EAAF0::func_001EADD0()
{
    Unknown20 = 0;
    *reinterpret_cast<unsigned int*>(&Unknown18) = 0xFFFFFFFF;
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
// 83.33%: checked against the assembly; the behaviour is the same; retail saves s0 with sq/lq and keeps the -1 of an
// empty countdown loop in a register.
tUnknown1EAC20* tUnknown1EAC20::func_001EAE20()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x1D0) = D_002BBD98;
    for (int i = 0x15; i >= 0; i--) {
    }
    reinterpret_cast<tUnknown1EAAF0*>(this)->func_001EADD0();
    return this;
}
#endif
