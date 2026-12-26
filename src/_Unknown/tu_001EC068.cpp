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
    short Pairs[1][2]; // Unknown30 of them
};
struct tUnknown1EC448Normal { // a normal and the bone it follows
    float x;
    float y;
    float z;
    int Bone;
};
struct tUnknown1EC448 {
    t4Vector getNormal(int index, const t4Matrix* matrices);
    char Unknown00[0x18];
    tUnknown1EDF00Data* Header;
    char Unknown1C[0xC];
    tUnknown1EC448Normal* Normals;
};
struct tUnknown1EDF00Data;
// A bone of an item's skeleton.
struct tUnknownBone {
    char Unknown00[0x10];
    short Model;  // which of the owner's items the parent bone is in
    short Parent; // -1 for the first
    t3Vector Position;
};
struct tUnknownPoseAngles { // in units of a 16384th of a turn
    short X, Y, Z;
};
// What an item's Pose points to: the angles follow an 8-byte header, and a skeleton with its own positions has them after
// those (descriptive names).
struct tUnknownPose {
    char Unknown00[8];
    tUnknownPoseAngles Angles[22];
    t3Vector Positions[22];
};
// An item of tUnknown1EF560Owner (D_002BBE78 is its vtable).
struct tUnknown1EF6C0 : tUnknown1EF740 {
    tUnknown1EF6C0();
    // The constructor again, in line, for createItems: retail has it both in line there and out of line.
    tUnknown1EF6C0(int) { Pose = 0; Unknown0C = 0; Unknown14 = 0; }
    virtual ~tUnknown1EF6C0();
    virtual void addTextureTags(int arg);
    virtual void resolveTextures(int arg);
    virtual void setCount(int value);
    virtual void draw(tUnknown1EF560Owner* owner);
    virtual void drawUntextured(tUnknown1EF560Owner* owner);
    virtual void drawBlendedModel(tUnknown1EF560Owner* owner, int arg);
    virtual void poseBones(tUnknown1EF560Owner* owner);
    const tUnknownPose* Pose; // the pose it is in (descriptive names, like the two below)
    int Unknown0C;
    tDrawMatrix* Matrices; // a bone each
    char* Unknown14;
    tUnknown1EDF00Data* Data; // 0x18
    char Unknown1C[8];
    tUnknownBone* Bones; // 0x24
    char Unknown28[0xC];
};
struct tUnknown1EF560Owner : tUnknown1EF740 {
    tUnknown1EF560Owner();
    // The constructor again, in line, for createOwners, as for the items.
    tUnknown1EF560Owner(int) { Count = 0; Items = 0; }
    virtual ~tUnknown1EF560Owner();
    virtual void setPool(int pool);
    virtual void addTextureTags(int arg);
    virtual void resolveTextures(int arg);
    virtual void setMeshPose(int index, int arg);
    void createItems(int count);
    t4Vector getNormal(int item, int index, const t4Matrix* matrices);
    tUnknown1EF6C0* findItem(int id);
    void drawMesh(int index);
    void drawBlended(int arg);
    void scaleMeshes(const float* scale);
    void setMatrixBuffers(char* data);
    void drawMeshes();
    void drawMeshUntextured(int index);
    void poseMesh(int index);
    void poseAttachedMesh(int index, const t4Matrix* matrix);
    void poseRider(const t4Matrix* matrix, const t4Vector* first, const t4Vector* second);
    tUnknown1EF6C0* getMappedItem(int index);
    int getCount();
    tUnknown1EF6C0* getItem(int index);
    void setBoneMap(int* value);
    void func_001EF690(int* value);
    void func_001EF698();
    int func_001EF6A8();
    int getNumItems();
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
    void insertEntry(int index, void* node);
    void initList(int index);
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
    void loadFile(const char* name);
    void loadModel(const char* name, int id, tUnknown1EBC68* model);
    void setFileData(char* data);
    int Unknown00;
    tUnknown1EF168Header* Unknown04;
    tUnknown1EF168Entry* Unknown08;
    char* Unknown0C;
};
struct tUnknown1EAC20 {
    void insertBefore(tUnknown1EAC20* node);
    void clearBlend();
    void initList();
};
struct tUnknown1EB0E0 { // the texture loader of tu_001EB0E0
    int addTag(const char* tag);
    int findTexture(const char* tag);
};
struct tUnknown1EA768 { // animation/animblend
    void applyBlend();
};
struct tUnknown1EBC68Header;
struct tUnknown1EBC48 {
    char* allocate(int size);
};
struct tUnknown1EDBA8Entry;
struct tUnknown1EDBA8Header {
    char Unknown00[0x28];
    short NumEntries;
};
struct tUnknown1EBC68 { // tu_001EB0E0: what an owner's items are
    void buildPackets(int arg);
    char Unknown00[0x18];
    tUnknown1EDBA8Header* Header;
    char Unknown1C[0x10];
    tUnknown1EDBA8Entry* Entries;
    void initModel(const tUnknown1EBC68Header* header, const void* data);
    void scaleModel(const float* scale);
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
// A matrix of the list for the VU0 operators (descriptive name).
static inline t4Matrix& matrixAt(tDrawMatrix* matrices, int index)
{
    return reinterpret_cast<t4Matrix&>(matrices[index]);
}
static inline float getX(const t3Vector& v) { return v.Vector.X; }
// Descriptive name: the vector without its w.
static inline const t3Vector& asT3(const t4Vector& v) { return reinterpret_cast<const t3Vector&>(v); }

// A pose's angles in radians (descriptive name).
static inline t3Vector anglesOf(const tUnknownPoseAngles* pose)
{
    return t3Vector(pose->X * (6.2831855f / 16384.0f), pose->Y * (6.2831855f / 16384.0f),
                    pose->Z * (6.2831855f / 16384.0f));
}

// The matrix of a position and three angles (radians), as in SSX Tricky.
static inline void setBoneMatrix(t4Matrix& matrix, const t3Vector& position, const t3Vector& angles)
{
    float sinX;
    float cosX;
    float sinY;
    float cosY;
    float sinZ;
    float cosZ;
    fSinCos(angles.Vector.X, &sinX, &cosX);
    fSinCos(angles.Vector.Y, &sinY, &cosY);
    fSinCos(angles.Vector.Z, &sinZ, &cosZ);
    float sinXsinY = sinX * sinY;
    float cosXsinZ = cosX * sinZ;
    matrix.Rows[0].Vector.X = cosY * cosZ;
    matrix.Rows[0].Vector.Y = -cosY * sinZ;
    matrix.Rows[0].Vector.Z = sinY;
    matrix.Rows[0].Vector.W = 0.0f;
    matrix.Rows[1].Vector.X = sinXsinY * cosZ + cosXsinZ;
    matrix.Rows[1].Vector.Y = cosX * cosZ - sinXsinY * sinZ;
    matrix.Rows[1].Vector.Z = -sinX * cosY;
    matrix.Rows[1].Vector.W = 0.0f;
    matrix.Rows[2].Vector.X = sinX * sinZ - cosX * sinY * cosZ;
    matrix.Rows[2].Vector.Y = cosXsinZ * sinY + sinX * cosZ;
    matrix.Rows[2].Vector.Z = cosX * cosY;
    matrix.Rows[2].Vector.W = 0.0f;
    matrix.Rows[3].Vector.X = position.Vector.X;
    matrix.Rows[3].Vector.Y = position.Vector.Y;
    matrix.Rows[3].Vector.Z = position.Vector.Z;
    matrix.Rows[3].Vector.W = 1.0f;
}

// Descriptive name: poses a bone: its parent's matrix, then its own position and angles.
static inline void poseBone(tDrawMatrix& matrix, const tDrawMatrix& parent, const t3Vector& position,
                            const t3Vector& angles)
{
    matrix = parent;
    t4Matrix local;
    setBoneMatrix(local, position, angles);
    reinterpret_cast<t4Matrix&>(matrix) *= local;
}

static inline void poseBone(tDrawMatrix& matrix, const tDrawMatrix& parent, const t3Vector& position,
                            const tUnknownPoseAngles& pose)
{
    t3Vector angles = anglesOf(&pose);
    matrix = parent;
    t4Matrix local;
    setBoneMatrix(local, position, angles);
    reinterpret_cast<t4Matrix&>(matrix) *= local;
}

extern "C" {
void poseChildBones(tUnknown1EF6C0* item, int parent, const tDrawMatrix* parentMatrix);
void poseRiderBones(tUnknown1EF6C0*, const t4Matrix*, const t4Vector*, const t4Vector*);
void solveTwoBoneIK(tUnknown1EF6C0* item, int upper, int lower, int end, const t4Vector* target,
                   tDrawMatrix* matrices);
int FILE_loadpack(const char*, int);
}
#include "realmem.h"

// The constructors the rider's model builds with (ai/boarder has them in line too).
inline tUnknown1EAAF0::tUnknown1EAAF0()
{
    tUnknown1EAAF0::reset();
}
inline tRiderModelSkeleton::tRiderModelSkeleton()
{
    reinterpret_cast<tUnknown1EAC20*>(this)->initList();
}
inline tRiderModelPose::tRiderModelPose()
{
    Unknown240.set(1.0f, 1.0f, 1.0f);
    Unknown23C = 0;
    Unknown24C = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", addTextureTags__14tUnknown1EF6C0i);
#ifdef SKIP_ASM
void tUnknown1EF6C0::addTextureTags(int arg)
{
    tUnknown1EC068* self = reinterpret_cast<tUnknown1EC068*>(this);
    for (int i = 0; i < self->Header->Unknown2E; i++) {
        reinterpret_cast<tUnknown1EB0E0*>(arg)->addTag(self->Records[i].Unknown00);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", resolveTextures__14tUnknown1EF6C0i);
#ifdef SKIP_ASM
void tUnknown1EF6C0::resolveTextures(int arg)
{
    tUnknown1EC068* self = reinterpret_cast<tUnknown1EC068*>(this);
    tUnknown1EC068Entry* entries = self->Entries;
    for (int i = 0; i < self->Header->Unknown28; i++) {
        tUnknown1EC068Entry& entry = entries[i];
        entry.Unknown04 = reinterpret_cast<tUnknown1EB0E0*>(arg)->findTexture(self->Records[entry.Unknown04].Unknown00);
        if (entry.Unknown08 >= 0) {
            entry.Unknown08 = reinterpret_cast<tUnknown1EB0E0*>(arg)->findTexture(self->Records[entry.Unknown08].Unknown00);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", poseChildBones);
#ifdef SKIP_ASM
// Poses the bones below one, each from its parent's matrix.
extern "C" void poseChildBones(tUnknown1EF6C0* item, int parent, const tDrawMatrix* parentMatrix)
{
    for (int i = 0; i < item->Data->Unknown2A; i++) {
        if (item->Bones[i].Parent == parent) {
            item->Matrices[i] = *parentMatrix;
            t4Matrix local;
            setBoneMatrix(local, item->Bones[i].Position, anglesOf(&item->Pose->Angles[i]));
            reinterpret_cast<t4Matrix&>(item->Matrices[i]) *= local;
            poseChildBones(item, i, &item->Matrices[i]);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", getNormal__14tUnknown1EC448iPC8t4Matrix);
#ifdef SKIP_ASM
// 77.4%: checked against the assembly; registers
t4Vector tUnknown1EC448::getNormal(int index, const t4Matrix* matrices)
{
    ASSERT(index < Header->NumNormals);
    return matrices[Normals[index].Bone] * t4Vector(Normals[index].x, Normals[index].y, Normals[index].z, 1.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", poseRiderBones);
#ifdef SKIP_ASM
extern "C" void poseRiderBones(tUnknown1EF6C0* item, const t4Matrix* matrix, const t4Vector* first,
                               const t4Vector* second)
{
    ASSERT(item->Bones[0].Parent == -1);
    poseBone(item->Matrices[0], reinterpret_cast<const tDrawMatrix&>(*matrix), item->Bones[0].Position,
             item->Pose->Angles[0]);
    for (int i = 1; i < 13; i++) {
        int parent = item->Bones[i].Parent;
        ASSERT(parent < i && parent >= 0);
        poseBone(item->Matrices[i], item->Matrices[parent], item->Bones[i].Position,
                 item->Pose->Angles[i]);
    }
    solveTwoBoneIK(item, 0x10, 0x11, 0x12, first, item->Matrices);
    solveTwoBoneIK(item, 0xD, 0xE, 0xF, second, item->Matrices);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", solveTwoBoneIK);
#ifdef SKIP_ASM
// Descriptive name.
static inline float clamp(float value, float min, float max)
{
    return value < min ? min : value > max ? max : value;
}

// Descriptive name: the angle at which two bones, their lengths given as parts of the distance, meet over that
// distance.
static inline float getBend(float first, float second)
{
    if (first + second <= 1.0f) {
        return 0.0f;
    }
    float firstSquared = first * first;
    float secondSquared = second * second;
    float difference = firstSquared - secondSquared;
    float sum = firstSquared + secondSquared;
    // How far the joint between them is from the straight line.
    float height = EA::Math::fSqrt(sum + sum - difference * difference - 1.0f) * 0.5f;
    float firstSine = height / first;
    float secondSine = height / second;
    firstSine = clamp(firstSine, -0.99999f, 0.99999f);
    secondSine = clamp(secondSine, -0.99999f, 0.99999f);
    return EA::Math::fASin(firstSine) + EA::Math::fASin(secondSine);
}

// Bends a limb of two bones so that its end, last, reaches the target: the second bone turns about z, then the first
// one so that the end lies in the target's direction.
extern "C" void solveTwoBoneIK(tUnknown1EF6C0* item, int first, int middle, int last, const t4Vector* target,
                               tDrawMatrix* matrices)
{
    poseBone(matrices[first], matrices[item->Bones[first].Parent], item->Bones[first].Position,
             item->Pose->Angles[first]);
    ASSERT(item->Bones[middle].Parent == first);
    ASSERT(item->Bones[last].Parent == middle);
    poseBone(matrices[first], matrices[item->Bones[first].Parent], item->Bones[first].Position,
             item->Pose->Angles[first]);
    t4Vector origin = getMatrixPosition(reinterpret_cast<t4Matrix*>(matrices)[first]);
    t4Vector direction = *target - origin;
    float distance = ~direction;
    const tUnknownBone* bones = item->Bones;
    direction /= distance;
    float bend = getBend(bones[middle].Position.Vector.X / distance, bones[last].Position.Vector.X / distance);
    if (bend < 0.2f) { // the limb is never quite straight
        bend = 0.2f;
    }
    float sine;
    float cosine;
    fSinCos(bend, &sine, &cosine);
    // Where the end is with the second bone turned, relative to the first joint, then in the model.
    t4Vector reach(item->Bones[middle].Position.Vector.X + cosine * item->Bones[last].Position.Vector.X,
                   sine * item->Bones[last].Position.Vector.X, 0.0f, 1.0f);
    t4Vector end = reinterpret_cast<t4Matrix*>(matrices)[first] * reach;
    // Turns the first bone from where the end is now towards the target.
    t4Vector current = !(end - origin);
    t4Vector axis = direction % current;
    float length = ~axis;
    if (length > 0.001f) {
        axis /= length;
        length = EA::Math::fASin(length < 0.99999f ? length : 0.99999f);
        reinterpret_cast<t4Matrix*>(matrices)[first].preRotate(t4Vector(asT3(axis), 0.0f), length);
    }
    poseBone(matrices[middle], matrices[first], item->Bones[middle].Position, t3Vector(0.0f, 0.0f, -bend));
    poseBone(matrices[last], matrices[middle], item->Bones[last].Position, item->Pose->Angles[last]);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", poseBones__14tUnknown1EF6C0P19tUnknown1EF560Owner);
#ifdef SKIP_ASM
// Poses all of an item's bones; each parent's matrix comes from the owner's item that has the parent.
void tUnknown1EF6C0::poseBones(tUnknown1EF560Owner* owner)
{
    for (int i = 0; i < Data->Unknown2A; i++) {
        ASSERT(Bones[i].Model < 17);
        const tUnknown1EF6C0* item = &owner->Items[owner->Unknown10[Bones[i].Model]];
        Matrices[i] = item->Matrices[Bones[i].Parent];
        if (!Unknown0C) {
            t4Matrix local;
            setBoneMatrix(local, Bones[i].Position, anglesOf(&Pose->Angles[i]));
            reinterpret_cast<t4Matrix&>(Matrices[i]) *= local;
        } else {
            t4Matrix local;
            setBoneMatrix(local, Pose->Positions[i], anglesOf(&Pose->Angles[i]));
            reinterpret_cast<t4Matrix&>(Matrices[i]) *= local;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", draw__14tUnknown1EF6C0P19tUnknown1EF560Owner);
#ifdef SKIP_ASM
void tUnknown1EF6C0::draw(tUnknown1EF560Owner* owner)
{
    if (!Unknown0C) {
        reinterpret_cast<tUnknown1EBC68*>(this)->buildPackets(reinterpret_cast<int>(owner));
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", drawUntextured__14tUnknown1EF6C0P19tUnknown1EF560Owner);
#ifdef SKIP_ASM
// Draws the entries flagged 0x10 with the two programs that use no texture. The compiled-out assertions settle the
// code: without those in the loop GCC steps the entry's offset instead of multiplying.
void tUnknown1EF6C0::drawUntextured(tUnknown1EF560Owner* owner)
{
    tUnknown1EBC68* self = reinterpret_cast<tUnknown1EBC68*>(this);
    ASSERT(D_002913B0.State.Shader == 9);
    unsigned int first = reinterpret_cast<unsigned int>(D_00001A70) >> 3;
    unsigned int second = reinterpret_cast<unsigned int>(D_00001C70) >> 3;
    unsigned long*& packet = D_002913B0.VifPtr;
    cPS2DrawStateMan* list = D_002913B0.mDrawStateMan;
    D_002913B0.SetTexture(-1, 1);
    for (int i = 0; i < self->Header->NumEntries; i++) {
        tUnknown1EDBA8Entry* entry = reinterpret_cast<tUnknown1EDBA8Entry*>(i * sizeof(tUnknown1EDBA8Entry) + reinterpret_cast<int>(self->Entries));
        ASSERT(entry);
        ASSERT(entry);
        ASSERT(entry);
        if (entry->Flags & 0x10) {
            if (entry->Flags & 1) {
                unsigned long* tail = entry->Unknown10;
                tail[0] = 0;
                tail[1] = static_cast<unsigned long>(first | 0x14000000) << 32;
                unsigned long* start = packet;
                start[0] = static_cast<unsigned long>(static_cast<unsigned int>(entry->Unknown0C)) << 32 | 0x50000000;
                start[1] = 0;
                packet = start + 4;
                list->AddDMA(start, start + 2, 1);
            }
            entry = reinterpret_cast<tUnknown1EDBA8Entry*>(i * sizeof(tUnknown1EDBA8Entry) + reinterpret_cast<int>(self->Entries));
            if (entry->Flags & 2) {
                unsigned long* tail = entry->Unknown18;
                tail[0] = 0;
                tail[1] = static_cast<unsigned long>(second | 0x14000000) << 32;
                unsigned long* start = packet;
                start[0] = static_cast<unsigned long>(static_cast<unsigned int>(entry->Unknown14)) << 32 | 0x50000000;
                start[1] = 0;
                packet = start + 4;
                list->AddDMA(start, start + 2, 1);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", drawBlendedModel__14tUnknown1EF6C0P19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
// Sends an item's matrices, with the blended ones after them, to the rider's model, and draws the item.
void tUnknown1EF6C0::drawBlendedModel(tUnknown1EF560Owner* owner, int arg)
{
    tUnknown1EF6C0* item = this;
    tUnknown1EE3E8* model = reinterpret_cast<tUnknown1EE3E8*>(arg);
    if (item->Unknown0C != 0) {
        t4Matrix matrices[25];
        MEM_fill(matrices, 0, sizeof(matrices));
        MEM_copy(matrices, item->Matrices, item->Data->Unknown2A << 6);
        t4Matrix* blended = &matrices[item->Data->Unknown2A];
        for (int i = 0; i < item->Data->Unknown30; i++) {
            model->copyMatrix(blended++, item->Data->Pairs[i][0], item->Data->Pairs[i][1]);
        }
        model->sendMatrices(reinterpret_cast<char*>(matrices));
        reinterpret_cast<tUnknown1EBC68*>(item)->buildPackets(reinterpret_cast<int>(owner));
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

INCLUDE_ASM("_Unknown/tu_001EC068", setMeshPose__19tUnknown1EF560Ownerii);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::setMeshPose(int index, int arg)
{
    if (index < Count) {
        Items[index].setCount(arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", setMatrixBuffers__19tUnknown1EF560OwnerPc);
#ifdef SKIP_ASM
// Gives each item its part of the data.
void tUnknown1EF560Owner::setMatrixBuffers(char* data)
{
    for (int i = 0; i < Count; i++) {
        Items[i].Matrices = reinterpret_cast<tDrawMatrix*>(data);
        data += (Items[i].Data->Unknown2A + Items[i].Data->Unknown30) << 6;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", createItems__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
// 91.0%: checked against the assembly; the virtual call's operands are made in another order
// Makes count items in the pool.
void tUnknown1EF560Owner::createItems(int count)
{
    ASSERT(!Count);
    ASSERT(!Items);
    Items = reinterpret_cast<tUnknown1EF6C0*>(reinterpret_cast<tUnknown1EBC48*>(this)->allocate(
        static_cast<unsigned int>(count * sizeof(tUnknown1EF6C0) * 8) >> 3));
    for (int i = 0; i < count; i++) {
        new (&Items[i]) tUnknown1EF6C0(0);
        ASSERT(this);
        Items[i].setPool(Unknown00);
    }
    Count = count;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", findItem__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
tUnknown1EF6C0* tUnknown1EF560Owner::findItem(int id)
{
    for (int i = 0; i < Count; i++) {
        if (Items[i].Data->Id == id) {
            return &Items[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", drawMesh__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::drawMesh(int index)
{
    if (index < Count) {
        Items[index].draw(this);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", drawMeshes__19tUnknown1EF560Owner);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::drawMeshes()
{
    for (int i = 0; i < Count; i++) {
        Items[i].draw(this);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", drawMeshUntextured__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::drawMeshUntextured(int index)
{
    if (index < Count) {
        Items[index].drawUntextured(this);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", drawBlended__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::drawBlended(int arg)
{
    for (int i = 0; i < Count; i++) {
        Items[i].drawBlendedModel(this, arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", scaleMeshes__19tUnknown1EF560OwnerPCf);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::scaleMeshes(const float* scale)
{
    for (int i = 0; i < Count; i++) {
        reinterpret_cast<tUnknown1EBC68*>(&Items[i])->scaleModel(scale);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", addTextureTags__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::addTextureTags(int arg)
{
    for (int i = 0; i < Count; i++) {
        Items[i].addTextureTags(arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", resolveTextures__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::resolveTextures(int arg)
{
    for (int i = 0; i < Count; i++) {
        Items[i].resolveTextures(arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", poseAttachedMesh__19tUnknown1EF560OwneriPC8t4Matrix);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::poseAttachedMesh(int index, const t4Matrix* matrix)
{
    poseChildBones(&Items[index], -1, reinterpret_cast<const tDrawMatrix*>(matrix));
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", getNormal__19tUnknown1EF560OwneriiPC8t4Matrix);
#ifdef SKIP_ASM
t4Vector tUnknown1EF560Owner::getNormal(int item, int index, const t4Matrix* matrices)
{
    return reinterpret_cast<tUnknown1EC448*>(&Items[item])->getNormal(index, matrices);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", poseRider__19tUnknown1EF560OwnerPC8t4MatrixPC8t4VectorT2);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::poseRider(const t4Matrix* matrix, const t4Vector* first, const t4Vector* second)
{
    poseRiderBones(Items, matrix, first, second);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", poseMesh__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::poseMesh(int index)
{
    if (index < Count) {
        Items[index].poseBones(this);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", _$_14tUnknown1EE3E8);
#ifdef SKIP_ASM
tUnknown1EE3E8::~tUnknown1EE3E8()
{
    reset();
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", reset__14tUnknown1EE3E8);
#ifdef SKIP_ASM
// 51.5%: checked against the assembly; retail keeps the object in a0 and loads the pool into v0 first, ours the other way round
// Empties it and resets its pool (Unknown00 is the pool's number).
void tUnknown1EE3E8::reset()
{
    int pool = Unknown00;
    Owners = 0;
    NumOwners = 0;
    Unknown6614 = 0;
    InUse = 0;
    func_001EAE80(pool);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", insertEntry__14tUnknown1EE430iPv);
#ifdef SKIP_ASM
void tUnknown1EE430::insertEntry(int index, void* node)
{
    reinterpret_cast<tUnknown1EAC20*>(Unknown08[index])->insertBefore(reinterpret_cast<tUnknown1EAC20*>(node));
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", initList__14tUnknown1EE430i);
#ifdef SKIP_ASM
void tUnknown1EE430::initList(int index)
{
    reinterpret_cast<tUnknown1EAC20*>(Unknown08[index])->initList();
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", linkPoses__14tUnknown1EE3E8);
#ifdef SKIP_ASM
void tUnknown1EE3E8::linkPoses()
{
    for (int j = 0; j < 5; j++) {
        for (int i = 0; i < NumOwners; i++) {
            Owners[i].setMeshPose(j, reinterpret_cast<int>(&Unknown3E30[j]));
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", resetPoses__14tUnknown1EE3E8);
#ifdef SKIP_ASM
void tUnknown1EE3E8::resetPoses()
{
    for (int i = 0; i < 17; i++) {
        reinterpret_cast<tUnknown1EAC20*>(&Unknown3E30[i])->clearBlend();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", applyPoseBlends__14tUnknown1EE3E8);
#ifdef SKIP_ASM
void tUnknown1EE3E8::applyPoseBlends()
{
    for (int i = 0; i < 17; i++) {
        reinterpret_cast<tUnknown1EA768*>(&Unknown3E30[i])->applyBlend();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", createOwners__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
// 91.4%: the virtual call's operands are made in another order
// Makes count owners in the pool.
void tUnknown1EE3E8::createOwners(int count)
{
    ASSERT(NumOwners || !Owners);
    NumOwners = count;
    Owners = reinterpret_cast<tUnknown1EF560Owner*>(reinterpret_cast<tUnknown1EBC48*>(this)->allocate(
        static_cast<unsigned int>(count * sizeof(tUnknown1EF560Owner) * 8) >> 3));
    for (int i = 0; i < count; i++) {
        new (&Owners[i]) tUnknown1EF560Owner(0);
        Owners[i].setPool(Unknown00);
        Owners[i].Unknown10 = Unknown65CC;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", getOwner__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
tUnknown1EF560Owner* tUnknown1EE3E8::getOwner(int index)
{
    ASSERT(index < NumOwners);
    return &Owners[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", setMatrixData__14tUnknown1EE3E8Pc);
#ifdef SKIP_ASM
void tUnknown1EE3E8::setMatrixData(char* data)
{
    MatrixData = data;
    for (int i = 0; i < NumOwners; i++) {
        Owners[i].setMatrixBuffers(data);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", copyMatrix__14tUnknown1EE3E8Pvii);
#ifdef SKIP_ASM
void tUnknown1EE3E8::copyMatrix(void* dest, int unused, int index)
{
    MEM_copy(dest, MatrixData + index * 0x40, 0x40);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", drawPart__14tUnknown1EE3E8ii);
#ifdef SKIP_ASM
void tUnknown1EE3E8::drawPart(int index, int slot)
{
    if (index < NumOwners) {
        ASSERT(slot < 17);
        int value = Unknown65CC[slot];
        if (value >= 0) {
            Owners[index].drawMesh(value);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", drawPartUntextured__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
// Empties the slot the current owner keeps for it.
void tUnknown1EE3E8::drawPartUntextured(int slot)
{
    int index = NumOwners - 1;
    ASSERT(index >= 0);
    ASSERT(slot < 17);
    int value = Unknown65CC[slot];
    if (value >= 0) {
        Owners[index].drawMeshUntextured(value);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", sendMatrices__14tUnknown1EE3E8Pc);
#ifdef SKIP_ASM
// Sends the particles' matrices to VU1.
#define NET (reinterpret_cast<const unsigned long*>(reinterpret_cast<char*>(&D_002913B0) + 0x13D0))
void tUnknown1EE3E8::sendMatrices(char* data)
{
    int done;
    unsigned long* start = D_002913B0.VifPtr;
    start[0] = 0x6000006D;
    start[2] = 0x1100000000000000;
    start[3] = 0x6C6B000700000000;
    start[1] = 0;
    start[4] = NET[0];
    start[5] = NET[1];
    start[6] = NET[2];
    start[7] = NET[3];
    start[8] = NET[4];
    start[9] = NET[5];
    start[10] = NET[8];
    start[11] = NET[9];
    start[12] = NET[10];
    start[13] = NET[11];
    start[14] = NET[12];
    start[15] = NET[13];
    start[16] = NET[14];
    start[17] = NET[15];
    D_002913B0.VifPtr = start + 18;
    unsigned long*& vif = D_002913B0.VifPtr;
    for (int i = 0; i < 25; i++) {
        const unsigned long* in = reinterpret_cast<const unsigned long*>(data) + i * 8;
        unsigned long* out = vif;
        *out++ = *in++;
        vif = out + 7;
        out[0] = *in++;
        out[1] = *in++;
        out[2] = *in++;
        out[3] = *in++;
        out[4] = *in++;
        out[5] = *in++;
        out[6] = *in;
    }
    unsigned long* end = vif;
    *end++ = 0;
    vif = end + 1;
    *end = programCall(D_00001878);
    D_002913B0.SetVu1Program(8, reinterpret_cast<int>(start));
    done = 1;
}
#undef NET
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", sendShadowMatrices__14tUnknown1EE3E8PCcPv);
#ifdef SKIP_ASM
void tUnknown1EE3E8::sendShadowMatrices(const char* data, void* object)
{
    unsigned long* first = D_002913B0.VifPtr;
    static_cast<cPlayerShadow*>(object)->writeProjectionPacket(D_002913B0.VifPtr);
    unsigned long* start = D_002913B0.VifPtr;
    *start++ = 0x60000066;
    D_002913B0.VifPtr = start + 3;
    start[1] = 0x1100000000000000;
    start[2] = 0x6C64000E00000000;
    start[0] = 0;
    unsigned long*& vif = D_002913B0.VifPtr;
    for (int i = 0; i < 25; i++) {
        const unsigned long* in = reinterpret_cast<const unsigned long*>(data) + i * 8;
        unsigned long* out = vif;
        *out++ = *in++;
        vif = out + 7;
        out[0] = *in++;
        out[1] = *in++;
        out[2] = *in++;
        out[3] = *in++;
        out[4] = *in++;
        out[5] = *in++;
        out[6] = *in;
    }
    unsigned long* end = vif;
    *end++ = 0;
    vif = end + 1;
    *end = programCall(D_000018B8);
    D_002913B0.SetVu1Program(9, reinterpret_cast<int>(first));
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", drawLevel__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::drawLevel(int index)
{
    sendMatrices(MatrixData);
    if (index >= NumOwners) {
        index = NumOwners - 1;
        ASSERT(index >= 0);
    }
    Owners[index].drawMeshes();
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", drawColouredRider__FP14tUnknown1EE3E8P13cPlayerShadowPC5tARGBT2);
#ifdef SKIP_ASM
// The bits of a float (SSX Tricky's floatBits), and a packet that writes one colour (0 to 1 a channel, stored A, R, G,
// B) as the GS's RGBAQ with Q 1. A macro: as an inline function it was too big for GCC to inline.
static inline unsigned int floatBits(float value)
{
    union {
        float Float;
        unsigned int Int;
    } bits;
    bits.Float = value;
    return bits.Int;
}
#define SEND_COLOUR(colour, second)                                                                                    \
    {                                                                                                                  \
        const float* c = reinterpret_cast<const float*>(colour);                                                       \
        int blue = static_cast<int>(c[3] * 128.0f);                                                                    \
        int green = static_cast<int>(c[2] * 128.0f);                                                                   \
        int red = static_cast<int>(c[1] * 128.0f);                                                                     \
        int alpha = static_cast<int>(c[0] * 128.0f);                                                                   \
        unsigned long rgbaq = red | static_cast<unsigned long>(green) << 8 | static_cast<unsigned long>(blue) << 16 |  \
                              static_cast<unsigned long>(alpha) << 24 |                                                \
                              static_cast<unsigned long>(floatBits(1.0f)) << 32;                                       \
        unsigned long* packet = D_002913B0.VifPtr;                                                                     \
        D_002913B0.VifPtr = packet + 10;                                                                               \
        packet[0] = 0x10000003;                                                                                        \
        packet[1] = 0;                                                                                                 \
        packet[2] = second;                                                                                            \
        packet[3] = 0x5000000200000000;                                                                                \
        packet[4] = 0x1000000000008001;                                                                                \
        packet[5] = 0xE;                                                                                               \
        packet[6] = rgbaq;                                                                                             \
        packet[7] = 1;                                                                                                 \
        static_cast<cPS2DrawStateMan*>(list)->AddDMA(packet, packet + 8, 1);                                           \
    }

// Draws the parts of the rider's model, the second in a colour of its own.
void drawColouredRider(tUnknown1EE3E8* model, cPlayerShadow* shadow, const tARGB* colour, const tARGB* colour2)
{
    model->sendShadowMatrices(model->MatrixData, shadow);
    ASSERT(model->NumOwners >= 2);
    void* list = D_002913B0.mDrawStateMan;
    SEND_COLOUR(colour, 0);
    model->drawPartUntextured(1);
    SEND_COLOUR(colour2, 0x1000000000000000);
    model->drawPartUntextured(0);
    model->drawPartUntextured(2);
    model->drawPartUntextured(3);
    model->drawPartUntextured(4);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", drawParts__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::drawParts(int flag)
{
    sendMatrices(MatrixData);
    if (flag) {
        drawPart(0, 1);
    } else {
        drawPart(0, 0);
        drawPart(0, 2);
        drawPart(0, 3);
        drawPart(0, 7);
        drawPart(0, 0xB);
        drawPart(0, 0xC);
        drawPart(0, 0xF);
        drawPart(0, 0x10);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", drawBlended__14tUnknown1EE3E8);
#ifdef SKIP_ASM
void tUnknown1EE3E8::drawBlended()
{
    Owners->drawBlended(reinterpret_cast<int>(this));
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", setScale__14tUnknown1EE3E8PCf);
#ifdef SKIP_ASM
// Scales the models; the particles' vectors point the other way for a mirrored scale.
void tUnknown1EE3E8::setScale(const float* scale)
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
    for (int j = 0; j < NumOwners; j++) {
        Owners[j].scaleMeshes(scale);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", addTextureTags__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::addTextureTags(int arg)
{
    for (int i = 0; i < NumOwners; i++) {
        Owners[i].addTextureTags(arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", resolveTextures__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::resolveTextures(int arg)
{
    for (int i = 0; i < NumOwners; i++) {
        Owners[i].resolveTextures(arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", getNormal__14tUnknown1EE3E8iiPC8t4Matrix);
#ifdef SKIP_ASM
t4Vector tUnknown1EE3E8::getNormal(int item, int index, const t4Matrix* matrices)
{
    return Owners->getNormal(item, index, matrices);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", poseBoard__14tUnknown1EE3E8PC8t4Matrix);
#ifdef SKIP_ASM
void tUnknown1EE3E8::poseBoard(const t4Matrix* matrix)
{
    Owners->poseAttachedMesh(1, matrix);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", poseBody__14tUnknown1EE3E8PC8t4Matrix);
#ifdef SKIP_ASM
void tUnknown1EE3E8::poseBody(const t4Matrix* matrix)
{
    Owners->poseAttachedMesh(0, matrix);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", poseRider__14tUnknown1EE3E8PC8t4MatrixPC8t4VectorT2);
#ifdef SKIP_ASM
void tUnknown1EE3E8::poseRider(const t4Matrix* matrix, const t4Vector* first, const t4Vector* second)
{
    Owners->poseRider(matrix, first, second);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", poseMeshes__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::poseMeshes(int i)
{
    for (; i < Owners->Count; i++) {
        ASSERT(i < Owners->Count);
        Owners->poseMesh(i);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", loadFile__14tUnknown1EF140PCc);
#ifdef SKIP_ASM
void tUnknown1EF140::loadFile(const char* name)
{
    Unknown00 = FILE_loadpack(name, 0);
    setFileData(reinterpret_cast<char*>(Unknown00));
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", setFileData__14tUnknown1EF140Pc);
#ifdef SKIP_ASM
// ASSERT(*reinterpret_cast<int*>(data) == 3); ASSERT(header); reinterpret_cast<char*>(header) + header->First
void tUnknown1EF140::setFileData(char* data)
{
    ASSERT(*reinterpret_cast<int*>(data) == 3);
    tUnknown1EF140Header* header = reinterpret_cast<tUnknown1EF140Header*>(data);
    Unknown04 = reinterpret_cast<tUnknown1EF168Header*>(data);
    ASSERT(header);
    Unknown08 = reinterpret_cast<tUnknown1EF168Entry*>(reinterpret_cast<char*>(header) + header->First);
    Unknown0C = reinterpret_cast<char*>(header) + header->Second;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", loadModel__14tUnknown1EF140PCciP14tUnknown1EBC68);
#ifdef SKIP_ASM
// Loads the model with this name and kind from the file.
void tUnknown1EF140::loadModel(const char* name, int id, tUnknown1EBC68* model)
{
    for (int i = 0; i < Unknown04->NumEntries; i++) {
        if (Unknown08[i].Id == id && func_0025BE30(Unknown08[i].Name, name, 0xF) == 0) {
            model->initModel(reinterpret_cast<const tUnknown1EBC68Header*>(&Unknown08[i]), Unknown0C + Unknown08[i].Offset);
            return;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", getMatrixData__14tUnknown1EE3E8);
#ifdef SKIP_ASM
char* tUnknown1EE3E8::getMatrixData()
{
    return MatrixData;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", getNumOwners__14tUnknown1EE3E8);
#ifdef SKIP_ASM
int tUnknown1EE3E8::getNumOwners()
{
    return NumOwners;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", setNumParts__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::setNumParts(int value)
{
    Unknown6614 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", getNumParts__14tUnknown1EE3E8);
#ifdef SKIP_ASM
int tUnknown1EE3E8::getNumParts()
{
    return Unknown6614;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", getNumMeshes__14tUnknown1EE3E8);
#ifdef SKIP_ASM
int tUnknown1EE3E8::getNumMeshes()
{
    return Owners->Count;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", getPartMesh__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
int tUnknown1EE3E8::getPartMesh(int index)
{
    ASSERT(index < 17);
    return Unknown65CC[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", getMeshPart__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
int tUnknown1EE3E8::getMeshPart(int index)
{
    ASSERT(index < Unknown6614);
    return Unknown6588[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", mapMeshToPart__14tUnknown1EE3E8ii);
#ifdef SKIP_ASM
void tUnknown1EE3E8::mapMeshToPart(int a, int b)
{
    ASSERT(a < 17);
    ASSERT(b < 17);
    Unknown6588[a] = b;
    Unknown65CC[b] = a;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", clearInUse__14tUnknown1EE3E8);
#ifdef SKIP_ASM
void tUnknown1EE3E8::clearInUse()
{
    InUse = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", setInUse__14tUnknown1EE3E8);
#ifdef SKIP_ASM
void tUnknown1EE3E8::setInUse()
{
    ASSERT(InUse == 0);
    InUse = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", isInUse__14tUnknown1EE3E8);
#ifdef SKIP_ASM
int tUnknown1EE3E8::isInUse()
{
    return InUse;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", getPose__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
char* tUnknown1EE3E8::getPose(int index)
{
    return reinterpret_cast<char*>(&Unknown3E30[index]);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", setPool__14tUnknown1EE3E8i);
#ifdef SKIP_ASM
void tUnknown1EE3E8::setPool(int pool)
{
    Unknown00 = pool;
    for (int i = 0; i < NumOwners; i++) {
        Owners[i].setPool(pool);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", __14tUnknown1EE3E8);
#ifdef SKIP_ASM
// The out-of-line copy of the constructor that ai/boarder's rider has in line.
tUnknown1EE3E8::tUnknown1EE3E8()
{
    InUse = 0;
    Owners = 0;
    NumOwners = 0;
    for (int i = 0; i < 17; i++) {
        Unknown3E30[i].setSkeleton(&Unknown0008[i]);
    }
    MEM_fill(Unknown6588, 0xFFFFFFFF, sizeof(Unknown6588));
    MEM_fill(Unknown65CC, 0xFFFFFFFF, sizeof(Unknown65CC));
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", getMappedItem__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
tUnknown1EF6C0* tUnknown1EF560Owner::getMappedItem(int index)
{
    ASSERT(index < 17);
    return &Items[Unknown10[index]];
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", getCount__19tUnknown1EF560Owner);
#ifdef SKIP_ASM
int tUnknown1EF560Owner::getCount()
{
    return Count;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", getItem__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
tUnknown1EF6C0* tUnknown1EF560Owner::getItem(int index)
{
    ASSERT(index < Count);
    return &Items[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", setPool__19tUnknown1EF560Owneri);
#ifdef SKIP_ASM
// Keeps the pool and tells each item.
void tUnknown1EF560Owner::setPool(int pool)
{
    Unknown00 = pool;
    for (int i = 0; i < Count; i++) {
        Items[i].setPool(pool);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", setBoneMap__19tUnknown1EF560OwnerPi);
#ifdef SKIP_ASM
void tUnknown1EF560Owner::setBoneMap(int* value)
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

INCLUDE_ASM("_Unknown/tu_001EC068", setCount__14tUnknown1EF6C0i);
#ifdef SKIP_ASM
void tUnknown1EF6C0::setCount(int value)
{
    Pose = reinterpret_cast<const tUnknownPose*>(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", getNumItems__19tUnknown1EF560Owner);
#ifdef SKIP_ASM
int tUnknown1EF560Owner::getNumItems()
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
    Pose = 0;
    Unknown0C = 0;
    Unknown14 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EC068", setPool__14tUnknown1EF740i);
#ifdef SKIP_ASM
void tUnknown1EF740::setPool(int value)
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

INCLUDE_ASM("_Unknown/tu_001EC068", riderModelFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void riderModelFreeBlock(void* block)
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

INCLUDE_ASM("_Unknown/tu_001EC068", riderModelFreeArray__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete[]).
void riderModelFreeArray(void* block)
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
