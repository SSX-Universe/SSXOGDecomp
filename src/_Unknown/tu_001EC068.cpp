#include "common.h"
#include "render/bxshadow.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "render/unknown295e90.h"
#include "render/bxps2tex.h"
#include "string.h"
#include "_Unknown/tu_001EC068.h"
#include "math/eamath.h"

// Placeholder classes: only the members these functions use. Descriptive names throughout.
struct tUnknown1EF560Owner;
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
struct tUnknown1EDF00Data;
// An item of tUnknown1EF560Owner (D_002BBE78 is its vtable).
struct tUnknown1EF6C0 : tUnknown1EF740 {
    tUnknown1EF6C0();
    // The constructor again, in line, for func_001EDEF0: retail has it both in line there and out of line.
    tUnknown1EF6C0(int) { Unknown08 = 0; Unknown0C = 0; Unknown14 = 0; }
    virtual ~tUnknown1EF6C0();
    virtual void func_001EE228(int arg);
    virtual void func_001EE2B0(int arg);
    virtual void func_001EF6B0(int value);
    virtual void func_001EDB88(tUnknown1EF560Owner* owner);
    virtual void func_001EDBA8(tUnknown1EF560Owner* owner);
    virtual void func_001EDD38(tUnknown1EF560Owner* owner, int arg);
    virtual void func_001ED7E8(tUnknown1EF560Owner* owner);
    int Unknown08;
    int Unknown0C;
    char* Unknown10;
    char* Unknown14;
    tUnknown1EDF00Data* Data; // 0x18
    char Unknown1C[0x18];
};
struct tUnknown1EF560Owner : tUnknown1EF740 {
    tUnknown1EF560Owner();
    virtual ~tUnknown1EF560Owner();
    virtual void func_001EF738(int pool);
    virtual void func_001EE228(int arg);
    virtual void func_001EE2B0(int arg);
    virtual void func_001EDE60(int index, int arg);
    void func_001EDEF0(int count);
    t4Vector func_001EE350(int item, int index, const t4Matrix* matrices);
    tUnknown1EF6C0* func_001EDFC0(int id);
    void func_001EE008(int index);
    void func_001EE128(int arg);
    void func_001EE1B8(const float* scale);
    void func_001EDEB0(char* data);
    void func_001EE058();
    void func_001EE0D8(int index);
    void func_001EE398(int index);
    void func_001EE338(int index, int arg);
    void func_001EE390(const t4Matrix* matrix, const t4Vector* first, const t4Vector* second);
    tUnknown1EF6C0* func_001EF560(int index);
    int func_001EF590();
    tUnknown1EF6C0* func_001EF598(int index);
    void func_001EF640(int* value);
    void func_001EF690(int* value);
    void func_001EF698();
    int func_001EF6A8();
    int func_001EF6B8();
    int Count;                // 0x8
    tUnknown1EF6C0* Items;    // 0xC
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
struct tUnknown1EE430 {
    void func_001EE450(int index, void* node);
    void func_001EE468(int index);
    char Unknown00[0x8];
    char Unknown08[1][0x3A8];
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
// The skeleton an item points to: its bones (at 0x24), their matrices (at 0x10) and the pose it is in (at 0x8).
struct tUnknownBone {
    char Unknown00[0x10];
    short Model;  // which of the owner's items the parent bone is in
    short Parent; // -1 for the first
    float Position[3];
};
struct tUnknownPoseAngles { // in units of a 16384th of a turn
    short X, Y, Z;
};
inline tUnknownBone* bonesOf(const tUnknown1EF6C0* item)
{
    return *reinterpret_cast<tUnknownBone* const*>(reinterpret_cast<const char*>(item) + 0x24);
}
inline tDrawMatrix* matricesOf(const tUnknown1EF6C0* item)
{
    return reinterpret_cast<tDrawMatrix*>(item->Unknown10);
}
// The angles follow an 8-byte header, six bytes a bone.
inline const tUnknownPoseAngles& poseAngles(const tUnknown1EF6C0* item, int bone)
{
    return reinterpret_cast<const tUnknownPoseAngles*>(reinterpret_cast<const char*>(item->Unknown08) + 8)[bone];
}
// And for a skeleton with its own positions, twelve bytes a bone at 0x8C.
inline const float* posePosition(const tUnknown1EF6C0* item, int bone)
{
    return reinterpret_cast<const float*>(reinterpret_cast<const char*>(item->Unknown08) + 0x8C + bone * 0xC);
}

inline void getAngles(tUnknown1EE3E8Vector& angles, const tUnknownPoseAngles& pose)
{
    angles.x = pose.X * (6.2831855f / 16384.0f);
    angles.y = pose.Y * (6.2831855f / 16384.0f);
    angles.z = pose.Z * (6.2831855f / 16384.0f);
}

// A bone's matrix from its three angles (x, then y, then z) and its place.
inline void setBoneMatrix(t4Matrix& m, const tUnknown1EE3E8Vector& angles, const float* position)
{
    float sx;
    float cx;
    float sy;
    float cy;
    float sz;
    float cz;
    fSinCos(angles.x, &sx, &cx);
    fSinCos(angles.y, &sy, &cy);
    fSinCos(angles.z, &sz, &cz);
    m.Rows[0].Vector.X = cy * cz;
    m.Rows[0].Vector.Y = -cy * sz;
    m.Rows[0].Vector.Z = sy;
    m.Rows[0].Vector.W = 0.0f;
    m.Rows[1].Vector.X = sx * sy * cz + cx * sz;
    m.Rows[1].Vector.Y = cx * cz - sx * sy * sz;
    m.Rows[1].Vector.Z = -sx * cy;
    m.Rows[1].Vector.W = 0.0f;
    m.Rows[2].Vector.X = sx * sz - cx * sy * cz;
    m.Rows[2].Vector.Y = cx * sy * sz + sx * cz;
    m.Rows[2].Vector.Z = cx * cy;
    m.Rows[2].Vector.W = 0.0f;
    m.Rows[3].Vector.X = position[0];
    m.Rows[3].Vector.Y = position[1];
    m.Rows[3].Vector.Z = position[2];
    m.Rows[3].Vector.W = 1.0f;
}

// A bone's matrix: its parent's with its own in front.
inline void poseBone(tDrawMatrix* matrix, const tDrawMatrix* parent, const tUnknownPoseAngles& pose,
                     const float* position)
{
    tUnknown1EE3E8Vector angles;
    getAngles(angles, pose);
    *matrix = *parent;
    t4Matrix local;
    setBoneMatrix(local, angles, position);
    *reinterpret_cast<t4Matrix*>(matrix) *= local;
}

extern "C" {
void func_001EC180(tUnknown1EF6C0* item, int parent, const tDrawMatrix* parentMatrix);
void func_001EC4D8(tUnknown1EF6C0*, const t4Matrix*, const t4Vector*, const t4Vector*);
void func_001EC9F8(tUnknown1EF6C0* item, int upper, int lower, int end, const t4Vector* target,
                   tDrawMatrix* matrices);
int FILE_loadpack(const char*, int);
}
#include "realmem.h"

// The constructors the rider's model builds with (ai/boarder has them in line too).
inline tUnknown1EAAF0::tUnknown1EAAF0()
{
    tUnknown1EAAF0::func_001EADD0();
}
inline tRiderModelSkeleton::tRiderModelSkeleton()
{
    reinterpret_cast<tUnknown1EAC20*>(this)->func_001EAC20();
}
inline tRiderModelPose::tRiderModelPose()
{
    Unknown240.set(1.0f, 1.0f, 1.0f);
    Unknown23C = 0;
    Unknown24C = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE228__14tUnknown1EF6C0i);
#ifdef SKIP_ASM
void tUnknown1EF6C0::func_001EE228(int arg)
{
    tUnknown1EC068* self = reinterpret_cast<tUnknown1EC068*>(this);
    for (int i = 0; i < self->Header->Unknown2E; i++) {
        reinterpret_cast<tUnknown1EB0E0*>(arg)->func_001EB468(self->Records[i].Unknown00);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE2B0__14tUnknown1EF6C0i);
#ifdef SKIP_ASM
void tUnknown1EF6C0::func_001EE2B0(int arg)
{
    tUnknown1EC068* self = reinterpret_cast<tUnknown1EC068*>(this);
    tUnknown1EC068Entry* entries = self->Entries;
    for (int i = 0; i < self->Header->Unknown28; i++) {
        tUnknown1EC068Entry& entry = entries[i];
        entry.Unknown04 = reinterpret_cast<tUnknown1EB0E0*>(arg)->func_001EB548(self->Records[entry.Unknown04].Unknown00);
        if (entry.Unknown08 >= 0) {
            entry.Unknown08 = reinterpret_cast<tUnknown1EB0E0*>(arg)->func_001EB548(self->Records[entry.Unknown08].Unknown00);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EC180);
#ifdef SKIP_ASM
// 55.0%: checked against the assembly; registers and stack layout
// Poses the bones below one, each from its parent's matrix.
extern "C" void func_001EC180(tUnknown1EF6C0* item, int parent, const tDrawMatrix* parentMatrix)
{
    for (int i = 0; i < item->Data->Unknown2A; i++) {
        if (bonesOf(item)[i].Parent == parent) {
            poseBone(&matricesOf(item)[i], parentMatrix, poseAngles(item, i), bonesOf(item)[i].Position);
            func_001EC180(item, i, &matricesOf(item)[i]);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EC448__14tUnknown1EC448iPC8t4Matrix);
#ifdef SKIP_ASM
// 72.0%: checked against the assembly; registers
t4Vector tUnknown1EC448::func_001EC448(int index, const t4Matrix* matrices)
{
    ASSERT(index < Header->NumNormals);
    const tUnknown1EC448Normal* normal = &Normals[index];
    return matrices[normal->Bone] * t4Vector(normal->x, normal->y, normal->z, 1.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EC4D8);
#ifdef SKIP_ASM
// 79.2%: checked against the assembly; registers and stack layout
// Poses the first thirteen bones, then puts the two legs (bones 16 to 18 and 13 to 15) on their targets.
extern "C" void func_001EC4D8(tUnknown1EF6C0* item, const t4Matrix* matrix, const t4Vector* first,
                              const t4Vector* second)
{
    tUnknownBone* bones = bonesOf(item);
    ASSERT(bones[0].Parent == -1);
    poseBone(&matricesOf(item)[0], reinterpret_cast<const tDrawMatrix*>(matrix), poseAngles(item, 0),
             bones[0].Position);
    for (int i = 1; i < 13; i++) {
        tUnknownBone* bone = &bonesOf(item)[i];
        ASSERT(bone->Parent < i);
        poseBone(&matricesOf(item)[i], &matricesOf(item)[bone->Parent], poseAngles(item, i), bone->Position);
    }
    func_001EC9F8(item, 0x10, 0x11, 0x12, first, matricesOf(item));
    func_001EC9F8(item, 0xD, 0xE, 0xF, second, matricesOf(item));
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EC9F8);
#ifdef SKIP_ASM
// 71.9%: checked against the assembly; registers and stack layout; t4Matrix::preRotate copies the fourth row as a quadword, retail by floats
// Two-bone inverse kinematics: bends the chain upper-lower-end so that the end reaches for the target.
extern "C" void func_001EC9F8(tUnknown1EF6C0* item, int upper, int lower, int end, const t4Vector* target,
                              tDrawMatrix* matrices)
{
    tUnknownBone* bones = bonesOf(item);
    poseBone(&matrices[upper], &matrices[bones[upper].Parent], poseAngles(item, upper), bones[upper].Position);
    bones = bonesOf(item);
    ASSERT(bones[lower].Parent == upper);
    ASSERT(bones[end].Parent == lower);
    poseBone(&matrices[upper], &matrices[bones[upper].Parent], poseAngles(item, upper), bones[upper].Position);

    t4Matrix* upperMatrix = reinterpret_cast<t4Matrix*>(&matrices[upper]);
    t4Vector origin;
    origin.Vector.X = upperMatrix->Rows[3].Vector.X;
    origin.Vector.Y = upperMatrix->Rows[3].Vector.Y;
    origin.Vector.Z = upperMatrix->Rows[3].Vector.Z;
    origin.Vector.W = upperMatrix->Rows[3].Vector.W;
    t4Vector direction = *target - origin;
    float distance = ~direction;
    direction /= distance;

    // The triangle's angles, with the distance as the base of length 1.
    float a = bones[lower].Position[0] / distance;
    float b = bones[end].Position[0] / distance;
    float bend;
    if (a + b <= 1.0f) {
        bend = 0.0f;
    } else {
        float aa = a * a;
        float bb = b * b;
        float difference = aa - bb;
        float height = EA::Math::fSqrt((aa + bb) + (aa + bb) - difference * difference - 1.0f) * 0.5f;
        float sine = height / a;
        if (sine < -0.99999f) {
            sine = -0.99999f;
        } else if (0.99999f < sine) {
            sine = 0.99999f;
        }
        float otherSine = height / b;
        if (otherSine < -0.99999f) {
            otherSine = -0.99999f;
        } else if (0.99999f < otherSine) {
            otherSine = 0.99999f;
        }
        bend = EA::Math::fASin(sine) + EA::Math::fASin(otherSine);
    }
    if (bend < 0.2f) {
        bend = 0.2f;
    }

    float sine;
    float cosine;
    fSinCos(bend, &sine, &cosine);
    // Where the end is with the lower bone bent that far, and the turn of the upper bone that brings it in line.
    t4Vector reach(bones[lower].Position[0] + cosine * bones[end].Position[0], sine * bones[end].Position[0], 0.0f,
                   1.0f);
    t4Vector reached = *upperMatrix * reach;
    t4Vector toReached = reached - origin;
    t4Vector normal = !toReached;
    t4Vector axis = direction % normal;
    float length = ~axis;
    if (0.001f < length) {
        axis /= length;
        if (0.99999f < length) {
            length = 0.99999f;
        }
        float angle = EA::Math::fASin(length);
        t4Vector turnAxis(axis.Vector.X, axis.Vector.Y, axis.Vector.Z, 0.0f);
        ASSERT(turnAxis.Vector.W == 0.0f);
        upperMatrix->preRotate(turnAxis, angle);
    }

    // The lower bone: bent about its z axis, without the pose's angles.
    tUnknown1EE3E8Vector angles;
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = -bend;
    matrices[lower] = matrices[upper];
    t4Matrix local;
    setBoneMatrix(local, angles, bonesOf(item)[lower].Position);
    *reinterpret_cast<t4Matrix*>(&matrices[lower]) *= local;

    poseBone(&matrices[end], &matrices[lower], poseAngles(item, end), bonesOf(item)[end].Position);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001ED7E8__14tUnknown1EF6C0P19tUnknown1EF560Owner);
#ifdef SKIP_ASM
// 70.9%: checked against the assembly; register use and stack layout
// Poses all of an item's bones; each parent's matrix comes from the owner's item that has the parent.
void tUnknown1EF6C0::func_001ED7E8(tUnknown1EF560Owner* owner)
{
    tUnknown1EF6C0* item = this;
    for (int i = 0; i < item->Data->Unknown2A; i++) {
        tUnknownBone* bone = &bonesOf(item)[i];
        ASSERT(bone->Model < 17);
        const tUnknown1EF6C0* other = &owner->Items[owner->Unknown10[bone->Model]];
        matricesOf(item)[i] = matricesOf(other)[bone->Parent];
        tUnknown1EE3E8Vector angles;
        t4Matrix local;
        if (item->Unknown0C == 0) {
            getAngles(angles, poseAngles(item, i));
            setBoneMatrix(local, angles, bonesOf(item)[i].Position);
        } else {
            getAngles(angles, poseAngles(item, i));
            setBoneMatrix(local, angles, posePosition(item, i));
        }
        *reinterpret_cast<t4Matrix*>(&matricesOf(item)[i]) *= local;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDB88__14tUnknown1EF6C0P19tUnknown1EF560Owner);
#ifdef SKIP_ASM
void tUnknown1EF6C0::func_001EDB88(tUnknown1EF560Owner* owner)
{
    if (!Unknown0C) {
        reinterpret_cast<tUnknown1EBC68*>(this)->func_001EBD88(reinterpret_cast<int>(owner));
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDBA8__14tUnknown1EF6C0P19tUnknown1EF560Owner);
#ifdef SKIP_ASM
// 45.8%: checked against the assembly; retail holds the two packet words and the draw state's members in saved registers
void tUnknown1EF6C0::func_001EDBA8(tUnknown1EF560Owner* owner)
{
    tUnknown1EBC68* self = reinterpret_cast<tUnknown1EBC68*>(this);
    unsigned long first = programCall(D_00001A70);
    unsigned long second = programCall(D_00001C70);
    void* list = D_002913B0.Unknown08;
    D_002913B0.func_001C5048(-1, 1);
    for (int i = 0; i < self->Header->NumEntries; i++) {
        tUnknown1EDBA8Entry* entry = &self->Entries[i];
        if (entry->Flags & 0x10) {
            if (entry->Flags & 1) {
                unsigned long* tail = entry->Unknown10;
                tail[1] = first;
                tail[0] = 0;
                unsigned long* start = D_002913B0.VifPtr;
                D_002913B0.VifPtr = start + 4;
                start[1] = 0;
                start[0] = static_cast<unsigned long>(static_cast<unsigned int>(entry->Unknown0C)) << 32 | 0x50000000;
                static_cast<cPS2DrawStateMan*>(list)->AddDMA(start, start + 2, 1);
            }
            entry = &self->Entries[i];
            if (entry->Flags & 2) {
                unsigned long* tail = entry->Unknown18;
                tail[1] = second;
                tail[0] = 0;
                unsigned long* start = D_002913B0.VifPtr;
                D_002913B0.VifPtr = start + 4;
                start[1] = 0;
                start[0] = static_cast<unsigned long>(static_cast<unsigned int>(entry->Unknown14)) << 32 | 0x50000000;
                static_cast<cPS2DrawStateMan*>(list)->AddDMA(start, start + 2, 1);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDD38__14tUnknown1EF6C0P19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
// 83.0%: checked against the assembly; the pair's address is formed another way
// Sends an item's matrices, with the blended ones after them, to the rider's model, and draws the item.
void tUnknown1EF6C0::func_001EDD38(tUnknown1EF560Owner* owner, int arg)
{
    tUnknown1EF6C0* item = this;
    tUnknown1EE3E8* model = reinterpret_cast<tUnknown1EE3E8*>(arg);
    if (item->Unknown0C != 0) {
        t4Matrix matrices[25];
        MEM_fill(matrices, 0, sizeof(matrices));
        MEM_copy(matrices, item->Unknown10, item->Data->Unknown2A << 6);
        t4Matrix* blended = &matrices[item->Data->Unknown2A];
        for (int i = 0; i < item->Data->Unknown30; i++) {
            const short* pair = reinterpret_cast<const short*>(reinterpret_cast<const char*>(item->Data) + 0x34) + i * 2;
            model->func_001EE738(blended++, pair[0], pair[1]);
        }
        model->func_001EE7D8(reinterpret_cast<char*>(matrices));
        reinterpret_cast<tUnknown1EBC68*>(item)->func_001EBD88(reinterpret_cast<int>(owner));
    }
}
#endif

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
        Items[index].func_001EF6B0(arg);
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
// 83.9%: checked against the assembly; the virtual call's operands are made in another order
// Makes count items in the pool.
void tUnknown1EF560Owner::func_001EDEF0(int count)
{
    ASSERT(!Count);
    ASSERT(!Items);
    Items = reinterpret_cast<tUnknown1EF6C0*>(reinterpret_cast<tUnknown1EBC48*>(this)->func_001EBC48(
        static_cast<unsigned int>(count * sizeof(tUnknown1EF6C0) * 8) >> 3));
    for (int i = 0; i < count; i++) {
        new (&Items[i]) tUnknown1EF6C0(0);
        Items[i].func_001EF738(Unknown00);
    }
    Count = count;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EDFC0__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
tUnknown1EF6C0* tUnknown1EF560Owner::func_001EDFC0(int id)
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
        Items[index].func_001EDB88(this);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE058__19tUnknown1EF560Owner);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE058()
{
    for (int i = 0; i < Count; i++) {
        Items[i].func_001EDB88(this);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE0D8__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE0D8(int index)
{
    if (index < Count) {
        Items[index].func_001EDBA8(this);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE128__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE128(int arg)
{
    for (int i = 0; i < Count; i++) {
        Items[i].func_001EDD38(this, arg);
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
        Items[i].func_001EE228(arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE2B0__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE2B0(int arg)
{
    for (int i = 0; i < Count; i++) {
        Items[i].func_001EE2B0(arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE338__19tUnknown1EF560Ownerii);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE338(int index, int arg)
{
    func_001EC180(&Items[index], -1, reinterpret_cast<const tDrawMatrix*>(arg));
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE350__19tUnknown1EF560OwneriiPC8t4Matrix);
#ifdef SKIP_ASM
t4Vector tUnknown1EF560Owner::func_001EE350(int item, int index, const t4Matrix* matrices)
{
    return reinterpret_cast<tUnknown1EC448*>(&Items[item])->func_001EC448(index, matrices);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE390__19tUnknown1EF560OwnerPC8t4MatrixPC8t4VectorT2);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE390(const t4Matrix* matrix, const t4Vector* first, const t4Vector* second)
{
    func_001EC4D8(Items, matrix, first, second);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE398__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::func_001EE398(int index)
{
    if (index < Count) {
        Items[index].func_001ED7E8(this);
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
// 51.5%: checked against the assembly; retail keeps the object in a0 and loads the pool into v0 first, ours the other way round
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
            Unknown6584[i].func_001EDE60(j, reinterpret_cast<int>(&Unknown3E30[j]));
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE548__14tUnknown1EE3E8);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EE548()
{
    for (int i = 0; i < 17; i++) {
        reinterpret_cast<tUnknown1EAC20*>(&Unknown3E30[i])->func_001EA750();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE588__14tUnknown1EE3E8);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EE588()
{
    for (int i = 0; i < 17; i++) {
        reinterpret_cast<tUnknown1EA768*>(&Unknown3E30[i])->func_001EA768();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE5C8__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
// 63.9%: checked against the assembly; retail has the owner's constructor in line, here it is the out-of-line copy
// Makes count owners in the pool.
void tUnknown1EE3E8::func_001EE5C8(int count)
{
    ASSERT(Unknown6610 || !Unknown6584);
    Unknown6610 = count;
    Unknown6584 = reinterpret_cast<tUnknown1EF560Owner*>(reinterpret_cast<tUnknown1EBC48*>(this)->func_001EBC48(
        static_cast<unsigned int>(count * sizeof(tUnknown1EF560Owner) * 8) >> 3));
    for (int i = 0; i < count; i++) {
        new (&Unknown6584[i]) tUnknown1EF560Owner;
        Unknown6584[i].func_001EF738(Unknown00);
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
// 65.0%: checked against the assembly; retail keeps the VifPtr address in a register through the loop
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
// 65.1%: checked against the assembly; as func_001EE7D8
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

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EEB08__FP14tUnknown1EE3E8P13cPlayerShadowPC5tARGBT2);
#ifdef SKIP_ASM
// A colour (0 to 1 a channel) as the GS's RGBAQ with Q 1.
inline unsigned long packRGBAQ(const tARGB* colour)
{
    const float* c = reinterpret_cast<const float*>(colour); // A, R, G, B
    float q = 1.0f;
    return static_cast<unsigned long>(*reinterpret_cast<unsigned int*>(&q)) << 32 |
           static_cast<unsigned long>(static_cast<int>(c[0] * 128.0f)) << 24 |
           static_cast<unsigned long>(static_cast<int>(c[3] * 128.0f)) << 16 |
           static_cast<unsigned long>(static_cast<int>(c[2] * 128.0f)) << 8 | static_cast<int>(c[1] * 128.0f);
}

// A packet of one register write (RGBAQ) for the GS.
inline void sendColour(void* list, const tARGB* colour, unsigned long second)
{
    unsigned long rgbaq = packRGBAQ(colour);
    unsigned long* packet = D_002913B0.VifPtr;
    D_002913B0.VifPtr = packet + 10;
    packet[6] = rgbaq;
    packet[3] = 0x5000000200000000;
    packet[4] = 0x1000000000008001;
    packet[5] = 0xE;
    packet[7] = 1;
    packet[0] = 0x10000003;
    packet[1] = 0;
    packet[2] = second;
    static_cast<cPS2DrawStateMan*>(list)->AddDMA(packet, packet + 8, 1);
}

// 83.0%: checked against the assembly; register use in the two packets
// Draws the parts of the rider's model, the second in a colour of its own.
void func_001EEB08(tUnknown1EE3E8* model, cPlayerShadow* shadow, const tARGB* colour, const tARGB* colour2)
{
    model->func_001EE960(model->Unknown6618, shadow);
    ASSERT(model->Unknown6610 >= 2);
    void* list = D_002913B0.Unknown08;
    sendColour(list, colour, 0);
    model->func_001EE798(1);
    sendColour(list, colour2, 0x1000000000000000);
    model->func_001EE798(0);
    model->func_001EE798(2);
    model->func_001EE798(3);
    model->func_001EE798(4);
}
#endif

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
        float* vector = reinterpret_cast<float*>(reinterpret_cast<char*>(&Unknown3E30[i]) + 0x240);
        vector[0] = v.x;
        vector[1] = v.y;
        vector[2] = v.z;
    }
    for (int j = 0; j < Unknown6610; j++) {
        Unknown6584[j].func_001EE1B8(scale);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE228__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EE228(int arg)
{
    for (int i = 0; i < Unknown6610; i++) {
        Unknown6584[i].func_001EE228(arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EE2B0__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EE2B0(int arg)
{
    for (int i = 0; i < Unknown6610; i++) {
        Unknown6584[i].func_001EE2B0(arg);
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

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF0A8__14tUnknown1EE3E8PC8t4MatrixPC8t4VectorT2);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EF0A8(const t4Matrix* matrix, const t4Vector* first, const t4Vector* second)
{
    Unknown6584->func_001EE390(matrix, first, second);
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
    Unknown00 = FILE_loadpack(name, 0);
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
// 90.3%: checked against the assembly; the loop is rotated otherwise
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
    return reinterpret_cast<char*>(&Unknown3E30[index]);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF738__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::func_001EF738(int pool)
{
    Unknown00 = pool;
    for (int i = 0; i < Unknown6610; i++) {
        Unknown6584[i].func_001EF738(pool);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", __14tUnknown1EE3E8);
#ifdef SKIP_ASM
// 98.7%: one address is formed another way
// The out-of-line copy of the constructor that ai/boarder's rider has in line.
tUnknown1EE3E8::tUnknown1EE3E8()
{
    Unknown6580 = 0;
    Unknown6584 = 0;
    Unknown6610 = 0;
    for (int i = 0; i < 17; i++) {
        tRiderModelPose& pose = Unknown3E30[i];
        pose.Unknown24C = &Unknown0008[i];
        ASSERT(i < 17);
    }
    MEM_fill(Unknown6588, 0xFFFFFFFF, sizeof(Unknown6588));
    MEM_fill(Unknown65CC, 0xFFFFFFFF, sizeof(Unknown65CC));
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF560__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
tUnknown1EF6C0* tUnknown1EF560Owner::func_001EF560(int index)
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
tUnknown1EF6C0* tUnknown1EF560Owner::func_001EF598(int index)
{
    ASSERT(index < Count);
    return &Items[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF738__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
// Keeps the pool and tells each item.
void tUnknown1EF560Owner::func_001EF738(int pool)
{
    Unknown00 = pool;
    for (int i = 0; i < Count; i++) {
        Items[i].func_001EF738(pool);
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
    Items = reinterpret_cast<tUnknown1EF6C0*>(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF6A8__19tUnknown1EF560Owner);
#ifdef SKIP_ASM
int tUnknown1EF560Owner::func_001EF6A8()
{
    return reinterpret_cast<int>(Items);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF6B0__14tUnknown1EF6C0i);
#ifdef SKIP_ASM
void tUnknown1EF6C0::func_001EF6B0(int value)
{
    Unknown08 = value;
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

INCLUDE_ASM("_Unknown/tu_001EC068", func_001EF738__14tUnknown1EF740i);
#ifdef SKIP_ASM
void tUnknown1EF740::func_001EF738(int value)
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
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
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
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
