#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "bx/bxobjnode.h"
#include "math/vector.h"
#include <string.h>
#include "animation/animblend.h"
extern "C" int abs(int);
// A link in a list that ends in a sentinel held by the list's owner (descriptive names).
struct tUnknown1EAC20 {
    void func_001EABD8(tUnknown1EAC20* node);
    void removeNode(tUnknown1EAC20* node);
    void removeAll();
    void clearBlend();
    void func_001EAAE0();
    void func_001EAAE8();
    void insertBefore(tUnknown1EAC20* node);
    void initList();
    tUnknown1EAC20* getNode(int index);
    int getCount();
    void setPrev(tUnknown1EAC20* node);
    void setNext(tUnknown1EAC20* node);
    tUnknown1EAC20* getPrev();
    tUnknown1EAC20* getNext();
    void unlink();
    void linkBefore(tUnknown1EAC20* node);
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
// The list's items have their table pointer at 0x1D0, after the data (descriptive names).
struct tUnknown1EABD8Data {
    char Unknown00[0x1D0];
    virtual void unknownSlot1();
    virtual void unknownSlot2();
};
struct tUnknown1EA768 {
    void applyBlend();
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
extern "C" void blendAngles(short* item, short* target, int level);
extern void* D_002BBD98[] asm("_vt$14tUnknown1EAAF0");
// Three angles (a full turn is 0x10000).
struct tUnknownAngles {
    short V[3];
};
// Eight values of one angle, handed over as one quadword.
union tUnknownAngleRow {
    short V[8];
    tQuadWord Quad; // as passed in a register
};
// Blends eight sets of angles at once with the EE's parallel instructions.
extern "C" void blendAngles8(tQuadWord* x, tQuadWord* y, tQuadWord* z, tQuadWord targetX, tQuadWord targetY,
                              tQuadWord targetZ, int level);
extern "C" void blendAngleList(tUnknownAngles* angles, tUnknownAngles* targets, int count, float amount);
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

// The size of a number, with the EE's own instruction for it.
inline int quickAbs(int value)
{
    int size;
    asm("pabsw %0,%1" : "=r"(size) : "r"(value));
    asm("pextlw %0,$0,%1" : "=r"(size) : "r"(size));
    return size;
}

INCLUDE_ASM("animation/animblend", blendAngles);
#ifdef SKIP_ASM
// Moves a set of three angles towards another the shorter way, level / 0x8000 of it: the same direction has a second
// set of angles (half a turn on the first and last, the middle one mirrored), and the nearer one is taken.
extern "C" void blendAngles(short* item, short* target, int level)
{
    unsigned short amount = level;
    tUnknownAngles from;
    short turnX;
    short nearX;
    short farX;
    short otherX;
    short quarterX;
    short deltaX = target[0] - item[0];
    if (deltaX > 0) {
        nearX = deltaX - 0x2000;
        quarterX = 0x2000;
        if (nearX > 0) {
            farX = 0x4000 - nearX;
            otherX = 0x4000;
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

    short sum = target[1] + item[1];
    short mirrorY;
    short nearY;
    if (sum > 0) {
        mirrorY = 0x2000 - item[1];
        nearY = target[1] - mirrorY;
    } else {
        mirrorY = -0x2000 - item[1];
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
        mirrorY = 0x6000 - item[1];
    }

    short deltaY = target[1] - item[1];
    short farY = deltaY + 0x4000;
    if (farY < 0) {
        farY = -farY;
    }
    short otherY;
    short size = quickAbs(deltaY);
    if (size < farY) {
        farY = size;
        otherY = 0;
    } else {
        otherY = -0x4000;
    }
    size = deltaY - 0x4000;
    if (size < 0) {
        size = -size;
    }
    if (size < farY) {
        farY = size;
        otherY = 0x4000;
    }

    short deltaZ = target[2] - item[2];
    short farZ = deltaZ + 0x4000;
    if (farZ < 0) {
        farZ = -farZ;
    }
    short otherZ;
    short sizeZ = quickAbs(deltaZ);
    if (sizeZ < farZ) {
        farZ = sizeZ;
        otherZ = 0;
    } else {
        otherZ = -0x4000;
    }
    sizeZ = deltaZ - 0x4000;
    if (sizeZ < 0) {
        sizeZ = -sizeZ;
    }
    if (sizeZ < farZ) {
        farZ = sizeZ;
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

    if (farX + farY + farZ > nearX + nearY + nearZ) {
        from.V[0] = quarterX + item[0];
        from.V[1] = mirrorY;
        from.V[2] = quarterZ + item[2];
    } else {
        from.V[1] = otherY + item[1];
        from.V[2] = otherZ + item[2];
        from.V[0] = otherX + item[0];
    }

    item[0] = from.V[0] + (((target[0] - from.V[0]) * amount) >> 15);
    item[1] = from.V[1] + (((target[1] - from.V[1]) * amount) >> 15);
    item[2] = from.V[2] + (((target[2] - from.V[2]) * amount) >> 15);
}
#endif

INCLUDE_ASM("animation/animblend", blendAngles8);
#ifdef SKIP_ASM
// The EE's parallel instructions, which the compiler has no operators for: one instruction each, except the multiply,
// whose result has to be taken out of HI and LO.
#define PSUBH(d, a, b) asm("psubh %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define PADDH(d, a, b) asm("paddh %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define PCGTH(d, a, b) asm("pcgth %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define PAND(d, a, b) asm("pand %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define POR(d, a, b) asm("por %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define PEXTLW(d, a, b) asm("pextlw %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define PEXTUW(d, a, b) asm("pextuw %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define PPACH(d, a, b) asm("ppach %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define PCPYLD(d, a, b) asm("pcpyld %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define PNEGH(d, a) asm("psubh %0,$0,%1" : "=r"(d) : "r"(a))
#define PCGTZH(d, a) asm("pcgth %0,%1,$0" : "=r"(d) : "r"(a))
#define PNOT(d, a) asm("pnor %0,%1,$0" : "=r"(d) : "r"(a))
#define PABSH(d, a) asm("pabsh %0,%1" : "=r"(d) : "r"(a))
#define PEXCH(d, a) asm("pexch %0,%1" : "=r"(d) : "r"(a))
#define PCPYH(d, a) asm("pcpyh %0,%1" : "=r"(d) : "r"(a))
#define PSRAW15(d, a) asm("psraw %0,%1,15" : "=r"(d) : "r"(a))
#define PMULTH(hi, lo, a, b) \
    asm("pmulth %0,%2,%3\n\tpmfhi %0\n\tpmflo %1" : "=&r"(hi), "=r"(lo) : "r"(a), "r"(b))

// Eight times the same angle, for the instructions above: an eighth of a turn, a quarter and three eighths.
#define EIGHT(n) { n, n, n, n, n, n, n, n }
#define SMALL_QUAD __attribute__((aligned(16), section(".sdata")))
static short kEighthTurns[8] SMALL_QUAD = EIGHT(0x2000);
static short kMinusEighthTurns[8] SMALL_QUAD = EIGHT(-0x2000);
static short kQuarterTurns[8] SMALL_QUAD = EIGHT(0x4000);
static short kMinusQuarterTurns[8] SMALL_QUAD = EIGHT(-0x4000);
static short kThreeEighthTurns[8] SMALL_QUAD = EIGHT(0x6000);

// Only the first of eight set. Nothing in the program refers to it.
short D_002C5420[8] SMALL_QUAD = { -1, 0, 0, 0, 0, 0, 0, 0 };
#define QUAD(row) (*reinterpret_cast<tQuadWord*>(row))

// blendAngles's blend on eight sets of angles at once, the targets coming in three registers. It is not quite that
// function: an absolute value of -0x8000 saturates here, and the sums compared and the differences blended wrap at
// 16 bits.
extern "C" void blendAngles8(tQuadWord* x, tQuadWord* y, tQuadWord* z, tQuadWord targetX, tQuadWord targetY,
                              tQuadWord targetZ, int level)
{
    tQuadWord lowPart, highPart, delta;
    tQuadWord fromX, fromY, fromZ;
    tQuadWord eighth = QUAD(kEighthTurns);
    tQuadWord minusEighth = QUAD(kMinusEighthTurns);
    tQuadWord quarter = QUAD(kQuarterTurns);
    tQuadWord minusQuarter = QUAD(kMinusQuarterTurns);
    tQuadWord threeEighths = QUAD(kThreeEighthTurns);
    tQuadWord temp;
    tQuadWord farX, nearY, quarterX, mirrorY;
    tQuadWord mask, side, part;
    tQuadWord itemX, itemY, itemZ;
    tQuadWord nearX, farY, farZ, nearZ, quarterZ;

    level &= 0xFFFF;

    itemX = *x;
    PSUBH(delta, targetX, itemX);
    PCGTZH(side, delta);
    PNOT(part, side);
    PAND(temp, minusEighth, part);
    PAND(mask, eighth, side);
    POR(quarterX, mask, temp);
    PSUBH(nearX, delta, quarterX);
    PCGTZH(mask, nearX);
    PABSH(nearX, nearX);
    PSUBH(lowPart, quarter, nearX);
    PNOT(temp, mask);
    PAND(highPart, temp, delta);
    PAND(lowPart, mask, lowPart);
    POR(lowPart, lowPart, highPart);
    PAND(lowPart, side, lowPart);
    PNEGH(highPart, delta);
    PADDH(delta, delta, quarter);
    PAND(highPart, mask, highPart);
    PAND(delta, temp, delta);
    POR(highPart, highPart, delta);
    PAND(highPart, part, highPart);
    POR(farX, lowPart, highPart);
    PAND(lowPart, quarter, mask);
    PAND(highPart, minusQuarter, temp);
    PAND(lowPart, lowPart, side);
    PAND(highPart, highPart, part);
    POR(fromX, lowPart, highPart);

    itemY = *y;
    PADDH(delta, targetY, itemY);
    PCGTZH(side, delta);
    PSUBH(temp, minusEighth, itemY);
    PNOT(part, side);
    PSUBH(mask, eighth, itemY);
    PAND(mask, mask, side);
    PAND(temp, temp, part);
    POR(mirrorY, mask, temp);
    PADDH(temp, delta, eighth);
    PSUBH(mask, targetY, mirrorY);
    PAND(mask, mask, side);
    PAND(temp, temp, part);
    POR(nearY, mask, temp);
    PSUBH(mask, delta, threeEighths);
    PABSH(nearY, nearY);
    PABSH(mask, mask);
    PCGTH(side, nearY, mask);
    PNOT(part, side);
    PSUBH(delta, targetY, itemY);
    PSUBH(temp, threeEighths, itemY);
    PAND(nearY, nearY, part);
    PAND(mask, mask, side);
    PAND(mirrorY, mirrorY, part);
    PADDH(farY, delta, quarter);
    PAND(temp, temp, side);
    POR(nearY, nearY, mask);
    PABSH(part, delta);
    PABSH(farY, farY);
    POR(mirrorY, mirrorY, temp);
    PCGTH(mask, farY, part);
    PNOT(temp, mask);
    PSUBH(side, delta, quarter);
    PAND(fromY, minusQuarter, temp);
    PAND(part, part, mask);
    PAND(farY, farY, temp);
    POR(farY, farY, part);
    PABSH(side, side);
    PCGTH(mask, farY, side);
    PNOT(temp, mask);
    PAND(side, side, mask);
    PAND(farY, farY, temp);
    POR(farY, farY, side);
    PAND(part, quarter, mask);
    PAND(fromY, fromY, temp);
    POR(fromY, fromY, part);

    itemZ = *z;
    PSUBH(delta, targetZ, itemZ);
    PADDH(farZ, delta, quarter);
    PABSH(side, delta);
    PABSH(farZ, farZ);
    PCGTH(mask, farZ, side);
    PNOT(temp, mask);
    PAND(side, side, mask);
    PAND(farZ, farZ, temp);
    PAND(fromZ, minusQuarter, temp);
    POR(farZ, farZ, side);
    PSUBH(side, delta, quarter);
    PADDH(nearZ, delta, eighth);
    PABSH(side, side);
    PCGTH(mask, farZ, side);
    PNOT(temp, mask);
    PAND(fromZ, fromZ, temp);
    PAND(part, quarter, mask);
    PAND(side, side, mask);
    PAND(farZ, farZ, temp);
    POR(farZ, farZ, side);
    PSUBH(side, delta, eighth);
    PABSH(nearZ, nearZ);
    PABSH(side, side);
    POR(fromZ, fromZ, part);
    PCGTH(mask, nearZ, side);
    PNOT(temp, mask);
    PAND(side, side, mask);
    PAND(nearZ, nearZ, temp);
    PAND(part, minusEighth, temp);
    POR(nearZ, nearZ, side);
    PAND(side, eighth, mask);
    POR(quarterZ, side, part);

    PADDH(side, farX, farY);
    PADDH(part, nearX, nearY);
    PADDH(side, side, farZ);
    PADDH(part, part, nearZ);
    PCGTH(mask, side, part);
    PNOT(temp, mask);

    PADDH(side, itemX, quarterX);
    PADDH(part, itemX, fromX);
    PAND(part, part, temp);
    PAND(side, side, mask);
    POR(fromX, side, part);
    PADDH(part, itemY, fromY);
    PAND(side, mirrorY, mask);
    PAND(part, part, temp);
    POR(fromY, side, part);
    PADDH(part, itemZ, fromZ);
    PADDH(side, itemZ, quarterZ);
    PAND(part, part, temp);
    PAND(side, side, mask);
    POR(fromZ, side, part);

    PCPYLD(side, level, level);
    PCPYH(side, side);

    PSUBH(part, targetX, fromX);
    PMULTH(lowPart, highPart, part, side);
    PEXTUW(temp, lowPart, highPart);
    PEXTLW(mask, lowPart, highPart);
    PSRAW15(mask, mask);
    PSRAW15(temp, temp);
    PPACH(mask, temp, mask);
    PEXCH(mask, mask);
    PADDH(*x, mask, fromX);

    PSUBH(part, targetY, fromY);
    PMULTH(lowPart, highPart, part, side);
    PEXTUW(temp, lowPart, highPart);
    PEXTLW(mask, lowPart, highPart);
    PSRAW15(temp, temp);
    PSRAW15(mask, mask);
    PPACH(mask, temp, mask);
    PEXCH(mask, mask);
    PADDH(*y, mask, fromY);

    PSUBH(part, targetZ, fromZ);
    PMULTH(lowPart, highPart, part, side);
    PEXTUW(temp, lowPart, highPart);
    PEXTLW(mask, lowPart, highPart);
    PSRAW15(temp, temp);
    PSRAW15(mask, mask);
    PPACH(mask, temp, mask);
    PEXCH(mask, mask);
    PADDH(*z, mask, fromZ);
}
#endif

INCLUDE_ASM("animation/animblend", blendAngleList);
#ifdef SKIP_ASM
// Blends a list of angle sets towards another, eight at a time while enough are left.
extern "C" void blendAngleList(tUnknownAngles* angles, tUnknownAngles* targets, int count, float amount)
{
    int value = static_cast<int>(amount * 32768.0f);
    int most = 0x7FFF;
    int clamped = value < 0 ? 0 : (value > most ? most : value);
    unsigned short level = clamped;
    for (int i = 0; i < count; i += 8) {
        int size = count - i;
        if (size < 2) {
            for (int j = 0; j < size; j++) {
                blendAngles(angles->V, targets->V, level);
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
            blendAngles8(&x.Quad, &y.Quad, &z.Quad, targetX.Quad, targetY.Quad, targetZ.Quad, level);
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

INCLUDE_ASM("animation/animblend", clearBlend__14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::clearBlend()
{
    Unknown23C = 0;
    Unknown218 = 0;
    Unknown21C = 0;
    Unknown220 = 0;
}
#endif

INCLUDE_ASM("animation/animblend", applyBlend__14tUnknown1EA768);
#ifdef SKIP_ASM
void tUnknown1EA768::applyBlend()
{
    int value = static_cast<int>(Level * 32768.0f);
    int most = 0x7FFF;
    int level = value < 0 ? 0 : (value > most ? most : value);
    unsigned short volume = level;
    if (Active) {
        unsigned int mask = Mask;
        for (int i = 0; i < Count; i++) {
            if (mask & 1) {
                blendAngles(Items[i], Targets[i], volume);
            }
            mask >>= 1;
        }
    }
}
#endif

INCLUDE_ASM("animation/animblend", addAnimToPose);
#ifdef SKIP_ASM
// Adds one animation to the pose with its weight; a source with a mode other than -1 is only kept for later.
extern "C" void addAnimToPose(tUnknown1EA840Pose* pose, tUnknown1EA840Source* source)
{
    int mode = source->Mode;
    int size = source->Size;
    float weight = source->Weight;
    if (~mode == 0) {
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
            float share = weight * inverse;
            float oldShare = old * inverse;
            if (source->HasVectors) {
                pose->HasVectors = 1;
                for (int i = 0; i < size; i++) {
                    pose->Vectors[i] = source->Vectors[i] * share + pose->Vectors[i] * oldShare;
                }
            }
            blendAngleList(pose->Angles, source->Angles, size, share);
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

INCLUDE_ASM("animation/animblend", func_001EAAE0__14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::func_001EAAE0()
{
}
#endif

INCLUDE_ASM("animation/animblend", func_001EAAE8__14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::func_001EAAE8()
{
}
#endif

INCLUDE_ASM("animation/animblend", advanceBlend__14tUnknown1EAAF0);
#ifdef SKIP_ASM
void tUnknown1EAAF0::advanceBlend()
{
    ASSERT(FadeSpeed >= -1.0f);
    Weight += FadeSpeed;
    if (Weight >= 1.0f) {
        Weight = 1.0f;
        FadeSpeed = 0.0f;
    } else if (Weight <= 0.0f) {
        FadeSpeed = 0.0f;
        Weight = 0.0f;
        HasExpired = 1;
    }
}
#endif

INCLUDE_ASM("animation/animblend", writeToReplayFrame__14tUnknown1EAAF0P14cBxReplayFrame);
#ifdef SKIP_ASM
void tUnknown1EAAF0::writeToReplayFrame(cBxReplayFrame* data)
{
    StateMarker = 0xDEADBF19;
    StateSize = 0x30;
    data->write(reinterpret_cast<char*>(this), 0x30);
}
#endif

INCLUDE_ASM("animation/animblend", readFromReplayFrame__14tUnknown1EAAF0P14cBxReplayFrame);
#ifdef SKIP_ASM
void tUnknown1EAAF0::readFromReplayFrame(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(this), 0x30);
    ASSERT(StateSize == 0x30);
}
#endif

INCLUDE_ASM("animation/animblend", insertBefore__14tUnknown1EAC20P14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::insertBefore(tUnknown1EAC20* node)
{
    node->Next = this;
    node->Prev = Prev;
    Prev->Next = node;
    Prev = node;
}
#endif

INCLUDE_ASM("animation/animblend", func_001EABD8__14tUnknown1EAC20P14tUnknown1EAC20);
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

INCLUDE_ASM("animation/animblend", initList__14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::initList()
{
    Next = 0;
    Prev = end();
    end()->Next = this;
    end()->Prev = 0;
}
#endif

INCLUDE_ASM("animation/animblend", getNode__14tUnknown1EAC20i);
#ifdef SKIP_ASM
tUnknown1EAC20* tUnknown1EAC20::getNode(int index)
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

INCLUDE_ASM("animation/animblend", getCount__14tUnknown1EAC20);
#ifdef SKIP_ASM
int tUnknown1EAC20::getCount()
{
    int count = 0;
    for (tUnknown1EAC20* node = Prev; node != end(); node = node->Prev) {
        ASSERT(node->Unknown28 != 0);
        count++;
    }
    return count;
}
#endif

INCLUDE_ASM("animation/animblend", removeNode__14tUnknown1EAC20P14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::removeNode(tUnknown1EAC20* node)
{
    node->Next->Prev = node->Prev;
    node->Prev->Next = node->Next;
    node->Prev = 0;
    node->Next = 0;
    reinterpret_cast<tUnknown1EABD8Data*>(node)->unknownSlot1();
}
#endif

INCLUDE_ASM("animation/animblend", removeAll__14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::removeAll()
{
    tUnknown1EAC20* node = Prev;
    while (node != end()) {
        ASSERT(node->Unknown28 != 0);
        tUnknown1EAC20* prev = node->Prev;
        reinterpret_cast<tUnknown1EABD8Data*>(node)->unknownSlot1();
        node = prev;
    }
    initList();
}
#endif

INCLUDE_ASM("animation/animblend", setPrev__14tUnknown1EAC20P14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::setPrev(tUnknown1EAC20* node)
{
    Prev = node;
}
#endif

INCLUDE_ASM("animation/animblend", setNext__14tUnknown1EAC20P14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::setNext(tUnknown1EAC20* node)
{
    Next = node;
}
#endif

INCLUDE_ASM("animation/animblend", getPrev__14tUnknown1EAC20);
#ifdef SKIP_ASM
tUnknown1EAC20* tUnknown1EAC20::getPrev()
{
    return Prev;
}
#endif

INCLUDE_ASM("animation/animblend", getNext__14tUnknown1EAC20);
#ifdef SKIP_ASM
tUnknown1EAC20* tUnknown1EAC20::getNext()
{
    return Next;
}
#endif

INCLUDE_ASM("animation/animblend", unlink__14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::unlink()
{
    Next->Prev = Prev;
    Prev->Next = Next;
    Prev = 0;
    Next = 0;
}
#endif

INCLUDE_ASM("animation/animblend", linkBefore__14tUnknown1EAC20P14tUnknown1EAC20);
#ifdef SKIP_ASM
void tUnknown1EAC20::linkBefore(tUnknown1EAC20* node)
{
    node->Next = this;
    node->Prev = Prev;
    Prev->Next = node;
    Prev = node;
}
#endif

INCLUDE_ASM("animation/animblend", reset__14tUnknown1EAAF0);
#ifdef SKIP_ASM
void tUnknown1EAAF0::reset()
{
    IsLooping = 0;
    FrameRateFactor = 1.0f;
    GraftingMask = 0xFFFFFFFF;
    HasExpired = 0;
    Unknown28 = 0;
    HasExtras = 0;
    FadeSpeed = 0.0f;
    HeadingOffset = 0;
    Previous = 0;
    Next = 0;
    JointCount = 0;
    ASSERT(this);
    Weight = 1.0f;
}
#endif

INCLUDE_ASM("animation/animblend", release__14tUnknown1EAAF0);
#ifdef SKIP_ASM
void tUnknown1EAAF0::release()
{
}
#endif

INCLUDE_ASM("animation/animblend", __14tUnknown1EAAF0);
#ifdef SKIP_ASM
tUnknown1EAAF0::tUnknown1EAAF0()
{
    tUnknown1EAAF0::reset();
}
#endif

#ifdef SKIP_ASM
// This file's copy of the order of joints in animation/riderload (D_002BBD40). Nothing in the program refers to it.
extern const int D_002BBDC0[22] = { 0, 1, 2, 3, 4, 9, 10, 11, 12, 5, 6, 7, 8, 16, 17, 18, 13, 14, 15 };
#endif
