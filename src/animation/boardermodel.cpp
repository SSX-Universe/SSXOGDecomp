#include "common.h"
#include "render/bxshadow.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "render/graphicsman.h"
#include "render/bxps2tex.h"
#include "string.h"
#include "animation/boardermodel.h"
#include "math/eamath.h"
#include "animation/mdfmembank.h"

// The methods that the list of a part's sequences and its nodes share (ai/sequencelist.h).
struct tSequenceNode {
    void insertBefore(tSequenceNode* node);
    void initList();
};
inline void* operator new(unsigned int, void* place) { return place; }
extern "C" {
extern char Vu1SetupBones[]; // VU1 programs, by their addresses in micro memory
extern char Vu1SetupShadowBones[];
extern char Vu1DrawRigidShadow[];
extern char Vu1DrawSkinnedShadow[];
}
static inline unsigned long programCall(const char* program)
{
    return static_cast<unsigned long>((reinterpret_cast<unsigned int>(program) >> 3) | 0x14000000) << 32;
}
extern "C" int libc__strncasecmp(const char* a, const char* b, int length);
// A matrix of the list for the VU0 operators (descriptive name).
static inline t4Matrix& matrixAt(tDrawMatrix* matrices, int index)
{
    return reinterpret_cast<t4Matrix&>(matrices[index]);
}
static inline float getX(const t3Vector& v) { return v.Vector.X; }
// Descriptive name: the vector without its w.
static inline const t3Vector& asT3(const t4Vector& v) { return reinterpret_cast<const t3Vector&>(v); }

// A pose's angles in radians (descriptive name).
static inline t3Vector anglesOf(const tJointAngles* pose)
{
    return t3Vector(pose->X * (6.2831855f / 16384.0f), pose->Y * (6.2831855f / 16384.0f),
                    pose->Z * (6.2831855f / 16384.0f));
}

// Descriptive name: poses a bone: its parent's matrix, then its own position and angles.
static inline void poseBone(tDrawMatrix& matrix, const tDrawMatrix& parent, const t3Vector& position,
                            const t3Vector& angles)
{
    matrix = parent;
    t4Matrix local;
    setFrameMatrix(local, position, angles);
    reinterpret_cast<t4Matrix&>(matrix) *= local;
}

static inline void poseBone(tDrawMatrix& matrix, const tDrawMatrix& parent, const t3Vector& position,
                            const tJointAngles& pose)
{
    t3Vector angles = anglesOf(&pose);
    matrix = parent;
    t4Matrix local;
    setFrameMatrix(local, position, angles);
    reinterpret_cast<t4Matrix&>(matrix) *= local;
}

extern "C" {
void poseChildBones(cBoarderModelPart* item, int parent, const tDrawMatrix* parentMatrix);
void poseRiderBones(cBoarderModelPart*, const t4Matrix*, const t4Vector*, const t4Vector*);
void solveTwoBoneIK(cBoarderModelPart* item, int upper, int lower, int end, const t4Vector* target,
                   tDrawMatrix* matrices);
void* FILE_loadpack(const char*, int);
}
#include "realmem.h"

// The constructors the rider's model builds with (ai/boarder has them in line too).
inline cSkelSequence::cSkelSequence()
{
    cSkelSequence::reset();
}
inline tPartSequences::tPartSequences()
{
    reinterpret_cast<tSequenceNode*>(this)->initList();
}
inline tBlendedPose::tBlendedPose()
{
    Scale.set(1.0f, 1.0f, 1.0f);
    HasExtras = 0;
    Sequences = 0;
}
#endif

INCLUDE_ASM("animation/boardermodel", addTextureNames__17cBoarderModelPartP16cBoarderTextures);
#ifdef SKIP_ASM
// Adds the names of the part's textures to the rider's list.
void cBoarderModelPart::addTextureNames(cBoarderTextures* textures)
{
    for (int i = 0; i < Header->NumTextureNames; i++) {
        textures->addName(TextureNames[i].Name);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", resolveTextures__17cBoarderModelPartP16cBoarderTextures);
#ifdef SKIP_ASM
// Puts the textures' ids in the materials in place of the numbers of their names.
void cBoarderModelPart::resolveTextures(cBoarderTextures* textures)
{
    tMdfMaterial* materials = Materials;
    for (int i = 0; i < Header->NumMaterials; i++) {
        tMdfMaterial& material = materials[i];
        material.TextureId = textures->findTextureId(TextureNames[material.TextureId].Name);
        if (material.TextureId2 >= 0) {
            material.TextureId2 = textures->findTextureId(TextureNames[material.TextureId2].Name);
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", poseChildBones);
#ifdef SKIP_ASM
// Poses the bones below one, each from its parent's matrix.
extern "C" void poseChildBones(cBoarderModelPart* item, int parent, const tDrawMatrix* parentMatrix)
{
    for (int i = 0; i < item->Header->NumBones; i++) {
        if (item->Bones[i].Parent == parent) {
            item->Matrices[i] = *parentMatrix;
            t4Matrix local;
            setFrameMatrix(local, item->Bones[i].Position, anglesOf(&item->Pose->Joints[i]));
            reinterpret_cast<t4Matrix&>(item->Matrices[i]) *= local;
            poseChildBones(item, i, &item->Matrices[i]);
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", transformHotSpot__17cBoarderModelPartiPC8t4Matrix);
#ifdef SKIP_ASM
// The vector is filled through a float pointer: only so is each component stored as it is read.
t4Vector cBoarderModelPart::transformHotSpot(int index, const t4Matrix* matrices)
{
    ASSERT(index < Header->NumHotSpots);
    t4Vector spot;
    float* out = spot.elements();
    out[0] = HotSpots[index].x;
    out[1] = HotSpots[index].y;
    out[2] = HotSpots[index].z;
    out[3] = 1.0f;
    return matrices[HotSpots[index].Bone] * spot;
}
#endif

INCLUDE_ASM("animation/boardermodel", poseRiderBones);
#ifdef SKIP_ASM
// Poses the body: the hips, back, head and arms from their parents, and the two legs so that the feet reach two
// points.
extern "C" void poseRiderBones(cBoarderModelPart* item, const t4Matrix* matrix, const t4Vector* first,
                               const t4Vector* second)
{
    ASSERT(item->Bones[0].Parent == -1);
    poseBone(item->Matrices[0], reinterpret_cast<const tDrawMatrix&>(*matrix), item->Bones[0].Position,
             item->Pose->Joints[0]);
    for (int i = 1; i < 13; i++) {
        int parent = item->Bones[i].Parent;
        ASSERT(parent < i && parent >= 0);
        poseBone(item->Matrices[i], item->Matrices[parent], item->Bones[i].Position,
                 item->Pose->Joints[i]);
    }
    solveTwoBoneIK(item, 0x10, 0x11, 0x12, first, item->Matrices);
    solveTwoBoneIK(item, 0xD, 0xE, 0xF, second, item->Matrices);
}
#endif

INCLUDE_ASM("animation/boardermodel", solveTwoBoneIK);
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
extern "C" void solveTwoBoneIK(cBoarderModelPart* item, int first, int middle, int last, const t4Vector* target,
                               tDrawMatrix* matrices)
{
    poseBone(matrices[first], matrices[item->Bones[first].Parent], item->Bones[first].Position,
             item->Pose->Joints[first]);
    ASSERT(item->Bones[middle].Parent == first);
    ASSERT(item->Bones[last].Parent == middle);
    poseBone(matrices[first], matrices[item->Bones[first].Parent], item->Bones[first].Position,
             item->Pose->Joints[first]);
    t4Vector origin = getMatrixPosition(reinterpret_cast<t4Matrix*>(matrices)[first]);
    t4Vector direction = *target - origin;
    float distance = ~direction;
    const tModelBone* bones = item->Bones;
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
    poseBone(matrices[last], matrices[middle], item->Bones[last].Position, item->Pose->Joints[last]);
}
#endif

INCLUDE_ASM("animation/boardermodel", poseBones__17cBoarderModelPartP10tCharModel);
#ifdef SKIP_ASM
// Poses the part's bones; each parent's matrix comes from the part of the model that has the parent.
void cBoarderModelPart::poseBones(tCharModel* model)
{
    for (int i = 0; i < Header->NumBones; i++) {
        ASSERT(Bones[i].Part < 17);
        const cBoarderModelPart* parent = &model->Parts[model->PartIndices[Bones[i].Part]];
        Matrices[i] = parent->Matrices[Bones[i].Parent];
        if (!IsBlended) {
            t4Matrix local;
            setFrameMatrix(local, Bones[i].Position, anglesOf(&Pose->Joints[i]));
            reinterpret_cast<t4Matrix&>(Matrices[i]) *= local;
        } else {
            t4Matrix local;
            setFrameMatrix(local, Pose->Extras[i], anglesOf(&Pose->Joints[i]));
            reinterpret_cast<t4Matrix&>(Matrices[i]) *= local;
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", draw__17cBoarderModelPartP10tCharModel);
#ifdef SKIP_ASM
// Draws the part, unless it needs other parts' matrices (see drawBlendedModel).
void cBoarderModelPart::draw(tCharModel* model)
{
    if (!IsBlended) {
        buildPackets(model);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", drawUntextured__17cBoarderModelPartP10tCharModel);
#ifdef SKIP_ASM
// Draws the materials made for the shadow with the two programs that use no texture. The compiled-out assertions
// settle the
// code: without those in the loop GCC steps the material's offset instead of multiplying.
void cBoarderModelPart::drawUntextured(tCharModel* model)
{
    ASSERT(gPS2GraphicsMan.State.Shader == 9);
    unsigned int first = reinterpret_cast<unsigned int>(Vu1DrawRigidShadow) >> 3;
    unsigned int second = reinterpret_cast<unsigned int>(Vu1DrawSkinnedShadow) >> 3;
    unsigned long*& packet = gPS2GraphicsMan.VifPtr;
    cPS2DrawStateMan* list = gPS2GraphicsMan.mDrawStateMan;
    gPS2GraphicsMan.SetTexture(-1, 1);
    for (int i = 0; i < Header->NumMaterials; i++) {
        tMdfMaterial* material = reinterpret_cast<tMdfMaterial*>(i * sizeof(tMdfMaterial) +
                                                                 reinterpret_cast<int>(Materials));
        ASSERT(material);
        ASSERT(material);
        ASSERT(material);
        if (material->Flags & kMaterial_Shadow) {
            if (material->Flags & kMaterial_Rigid) {
                unsigned long* tail = reinterpret_cast<unsigned long*>(material->RigidEnd);
                tail[0] = 0;
                tail[1] = static_cast<unsigned long>(first | 0x14000000) << 32;
                unsigned long* start = packet;
                start[0] = static_cast<unsigned long>(static_cast<unsigned int>(material->RigidPackets)) << 32 |
                           0x50000000;
                start[1] = 0;
                packet = start + 4;
                list->AddDMA(start, start + 2, 1);
            }
            material = reinterpret_cast<tMdfMaterial*>(i * sizeof(tMdfMaterial) + reinterpret_cast<int>(Materials));
            if (material->Flags & kMaterial_Skinned) {
                unsigned long* tail = reinterpret_cast<unsigned long*>(material->SkinnedEnd);
                tail[0] = 0;
                tail[1] = static_cast<unsigned long>(second | 0x14000000) << 32;
                unsigned long* start = packet;
                start[0] = static_cast<unsigned long>(static_cast<unsigned int>(material->SkinnedPackets)) << 32 |
                           0x50000000;
                start[1] = 0;
                packet = start + 4;
                list->AddDMA(start, start + 2, 1);
            }
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", drawBlendedModel__17cBoarderModelPartP10tCharModelP13cBoarderModel);
#ifdef SKIP_ASM
// Sends the part's matrices, and after them those that it takes of other parts, to VU1 and draws the part.
void cBoarderModelPart::drawBlendedModel(tCharModel* model, cBoarderModel* rider)
{
    cBoarderModelPart* item = this;
    if (item->IsBlended != 0) {
        t4Matrix matrices[25];
        MEM_fill(matrices, 0, sizeof(matrices));
        MEM_copy(matrices, item->Matrices, item->Header->NumBones << 6);
        t4Matrix* blended = &matrices[item->Header->NumBones];
        for (int i = 0; i < item->Header->NumBlendedMatrices; i++) {
            rider->copyMatrix(blended++, item->Header->BlendedMatrices[i][0], item->Header->BlendedMatrices[i][1]);
        }
        rider->sendMatrices(reinterpret_cast<char*>(matrices));
        item->buildPackets(model);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", _$_10tCharModel);
#ifdef SKIP_ASM
// The parts' memory belongs to the pool.
tCharModel::~tCharModel()
{
    Parts = 0;
}
#endif

INCLUDE_ASM("animation/boardermodel", setMeshPose__10tCharModeliPC12tBlendedPose);
#ifdef SKIP_ASM
// Gives a part its pose.
void tCharModel::setMeshPose(int index, const tBlendedPose* pose)
{
    if (index < NumParts) {
        Parts[index].setPose(pose);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", setMatrixBuffers__10tCharModelPc);
#ifdef SKIP_ASM
// Gives each part its piece of the data.
void tCharModel::setMatrixBuffers(char* data)
{
    for (int i = 0; i < NumParts; i++) {
        Parts[i].Matrices = reinterpret_cast<tDrawMatrix*>(data);
        data += (Parts[i].Header->NumBones + Parts[i].Header->NumBlendedMatrices) << 6;
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", allocParts__10tCharModeli);
#ifdef SKIP_ASM
// Descriptive name: a pool, checked on its way into a call.
static inline int checkedPool(int pool)
{
    ASSERT(pool);
    return pool;
}

// Makes count parts in the pool.
void tCharModel::allocParts(int count)
{
    ASSERT(!NumParts);
    ASSERT(!Parts);
    Parts = reinterpret_cast<cBoarderModelPart*>(allocate(
        static_cast<unsigned int>(count * sizeof(cBoarderModelPart) * 8) >> 3));
    for (int i = 0; i < count; i++) {
        new (&Parts[i]) cBoarderModelPart(0);
        Parts[i].setPool(checkedPool(Pool));
    }
    NumParts = count;
}
#endif

INCLUDE_ASM("animation/boardermodel", findPart__10tCharModeli);
#ifdef SKIP_ASM
// The part with an id, 0 if the model has none; from the parts' headers.
cBoarderModelPart* tCharModel::findPart(int id)
{
    for (int i = 0; i < NumParts; i++) {
        if (Parts[i].Header->PartId == id) {
            return &Parts[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("animation/boardermodel", drawMesh__10tCharModeli);
#ifdef SKIP_ASM
// Draws a part.
void tCharModel::drawMesh(int index)
{
    if (index < NumParts) {
        Parts[index].draw(this);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", drawMeshes__10tCharModel);
#ifdef SKIP_ASM
// Draws all parts.
void tCharModel::drawMeshes()
{
    for (int i = 0; i < NumParts; i++) {
        Parts[i].draw(this);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", drawMeshUntextured__10tCharModeli);
#ifdef SKIP_ASM
// Draws a part of the shadow's model.
void tCharModel::drawMeshUntextured(int index)
{
    if (index < NumParts) {
        Parts[index].drawUntextured(this);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", drawBlended__10tCharModelP13cBoarderModel);
#ifdef SKIP_ASM
// Draws the parts that need other parts' matrices.
void tCharModel::drawBlended(cBoarderModel* rider)
{
    for (int i = 0; i < NumParts; i++) {
        Parts[i].drawBlendedModel(this, rider);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", scaleMeshes__10tCharModelPCf);
#ifdef SKIP_ASM
// Scales all parts.
void tCharModel::scaleMeshes(const float* scale)
{
    for (int i = 0; i < NumParts; i++) {
        Parts[i].scaleModel(scale);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", addTextureNames__10tCharModelP16cBoarderTextures);
#ifdef SKIP_ASM
// Adds the names of all parts' textures to the rider's list.
void tCharModel::addTextureNames(cBoarderTextures* textures)
{
    for (int i = 0; i < NumParts; i++) {
        Parts[i].addTextureNames(textures);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", resolveTextures__10tCharModelP16cBoarderTextures);
#ifdef SKIP_ASM
// Finds the texture ids of all parts.
void tCharModel::resolveTextures(cBoarderTextures* textures)
{
    for (int i = 0; i < NumParts; i++) {
        Parts[i].resolveTextures(textures);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", poseAttachedMesh__10tCharModeliPC8t4Matrix);
#ifdef SKIP_ASM
// Poses a part whose bones all hang on one matrix.
void tCharModel::poseAttachedMesh(int index, const t4Matrix* matrix)
{
    poseChildBones(&Parts[index], -1, reinterpret_cast<const tDrawMatrix*>(matrix));
}
#endif

INCLUDE_ASM("animation/boardermodel", transformHotSpot__10tCharModeliiPC8t4Matrix);
#ifdef SKIP_ASM
// The position of a hot spot of a part.
t4Vector tCharModel::transformHotSpot(int index, int hotSpot, const t4Matrix* matrices)
{
    return Parts[index].transformHotSpot(hotSpot, matrices);
}
#endif

INCLUDE_ASM("animation/boardermodel", poseRider__10tCharModelPC8t4MatrixPC8t4VectorT2);
#ifdef SKIP_ASM
// Poses the body with the feet at two points; the body is the first part.
void tCharModel::poseRider(const t4Matrix* matrix, const t4Vector* first, const t4Vector* second)
{
    poseRiderBones(Parts, matrix, first, second);
}
#endif

INCLUDE_ASM("animation/boardermodel", poseMesh__10tCharModeli);
#ifdef SKIP_ASM
// Poses a part from the parts that it hangs on.
void tCharModel::poseMesh(int index)
{
    if (index < NumParts) {
        Parts[index].poseBones(this);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", _$_13cBoarderModel);
#ifdef SKIP_ASM
// Empties the pool.
cBoarderModel::~cBoarderModel()
{
    reset();
}
#endif

INCLUDE_ASM("animation/boardermodel", reset__13cBoarderModel);
#ifdef SKIP_ASM
// Empties it and resets its pool.
void cBoarderModel::reset()
{
    int pool = Pool;
    NumModels = 0;
    NumParts = 0;
    InUse = 0;
    Models = 0;
    ASSERT(pool >= 0);
    resetMdfPool(pool);
}
#endif

INCLUDE_ASM("animation/boardermodel", addSequence__13cBoarderModeliP13cSkelSequence);
#ifdef SKIP_ASM
// Puts a sequence in a part's list. Nothing calls it.
void cBoarderModel::addSequence(int part, cSkelSequence* sequence)
{
    reinterpret_cast<tSequenceNode*>(&Sequences[part])->insertBefore(reinterpret_cast<tSequenceNode*>(sequence));
}
#endif

INCLUDE_ASM("animation/boardermodel", initSequences__13cBoarderModeli);
#ifdef SKIP_ASM
// Empties a part's list. Nothing calls it.
void cBoarderModel::initSequences(int part)
{
    reinterpret_cast<tSequenceNode*>(&Sequences[part])->initList();
}
#endif

INCLUDE_ASM("animation/boardermodel", linkPoses__13cBoarderModel);
#ifdef SKIP_ASM
// Gives the first five parts of every version their poses.
void cBoarderModel::linkPoses()
{
    for (int j = 0; j < 5; j++) {
        for (int i = 0; i < NumModels; i++) {
            Models[i].setMeshPose(j, &Poses[j]);
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", resetPoses__13cBoarderModel);
#ifdef SKIP_ASM
// Starts a new blend of every part.
void cBoarderModel::resetPoses()
{
    for (int i = 0; i < 17; i++) {
        Poses[i].clearBlend();
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", applyPoseBlends__13cBoarderModel);
#ifdef SKIP_ASM
// Ends the blend of every part.
void cBoarderModel::applyPoseBlends()
{
    for (int i = 0; i < 17; i++) {
        Poses[i].applyBlend();
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", allocModels__13cBoarderModeli);
#ifdef SKIP_ASM
// Makes count models in the pool.
void cBoarderModel::allocModels(int count)
{
    ASSERT(NumModels || !Models);
    NumModels = count;
    Models = reinterpret_cast<tCharModel*>(allocate(
        static_cast<unsigned int>(count * sizeof(tCharModel) * 8) >> 3));
    for (int i = 0; i < count; i++) {
        new (&Models[i]) tCharModel(0);
        Models[i].setPool(checkedPool(Pool));
        Models[i].PartIndices = PartMeshes;
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", getModel__13cBoarderModeli);
#ifdef SKIP_ASM
// One of the versions, the most detailed first.
tCharModel* cBoarderModel::getModel(int index)
{
    ASSERT(index < NumModels);
    return &Models[index];
}
#endif

INCLUDE_ASM("animation/boardermodel", setMatrixData__13cBoarderModelPc);
#ifdef SKIP_ASM
// Sets where the bones' matrices are, and shares them out in every version.
void cBoarderModel::setMatrixData(char* data)
{
    MatrixData = data;
    for (int i = 0; i < NumModels; i++) {
        Models[i].setMatrixBuffers(data);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", copyMatrix__13cBoarderModelPvii);
#ifdef SKIP_ASM
// Copies one of the bones' matrices, for a part that needs those of others.
void cBoarderModel::copyMatrix(void* dest, int unused, int index)
{
    MEM_copy(dest, MatrixData + index * 0x40, 0x40);
}
#endif

INCLUDE_ASM("animation/boardermodel", drawPart__13cBoarderModelii);
#ifdef SKIP_ASM
// Draws a part of a version, if the version has it.
void cBoarderModel::drawPart(int index, int slot)
{
    if (index < NumModels) {
        ASSERT(slot < 17);
        int value = PartMeshes[slot];
        if (value >= 0) {
            Models[index].drawMesh(value);
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", drawPartUntextured__13cBoarderModeli);
#ifdef SKIP_ASM
// Draws a part of the last version, the shadow's, if the version has it.
void cBoarderModel::drawPartUntextured(int slot)
{
    int index = NumModels - 1;
    ASSERT(index >= 0);
    ASSERT(slot < 17);
    int value = PartMeshes[slot];
    if (value >= 0) {
        Models[index].drawMeshUntextured(value);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", sendMatrices__13cBoarderModelPc);
#ifdef SKIP_ASM
// Sends the lights and the bones' matrices to VU1 (what the program does with them: src/render/vu/character.vu).
#define NET (reinterpret_cast<const unsigned long*>(reinterpret_cast<char*>(&gPS2GraphicsMan) + 0x13D0))
void cBoarderModel::sendMatrices(char* data)
{
    int done;
    unsigned long* start = gPS2GraphicsMan.VifPtr;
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
    gPS2GraphicsMan.VifPtr = start + 18;
    unsigned long*& vif = gPS2GraphicsMan.VifPtr;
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
    *end = programCall(Vu1SetupBones);
    gPS2GraphicsMan.SetVu1Program(8, reinterpret_cast<int>(start));
    done = 1;
}
#undef NET
#endif

INCLUDE_ASM("animation/boardermodel", sendShadowMatrices__13cBoarderModelPCcPv);
#ifdef SKIP_ASM
// The same for the shadow: the projection of the player's shadow and the bones' matrices.
void cBoarderModel::sendShadowMatrices(const char* data, void* object)
{
    unsigned long* first = gPS2GraphicsMan.VifPtr;
    static_cast<cPlayerShadow*>(object)->writeProjectionPacket(gPS2GraphicsMan.VifPtr);
    unsigned long* start = gPS2GraphicsMan.VifPtr;
    *start++ = 0x60000066;
    gPS2GraphicsMan.VifPtr = start + 3;
    start[1] = 0x1100000000000000;
    start[2] = 0x6C64000E00000000;
    start[0] = 0;
    unsigned long*& vif = gPS2GraphicsMan.VifPtr;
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
    *end = programCall(Vu1SetupShadowBones);
    gPS2GraphicsMan.SetVu1Program(9, reinterpret_cast<int>(first));
}
#endif

INCLUDE_ASM("animation/boardermodel", drawLevel__13cBoarderModeli);
#ifdef SKIP_ASM
// Draws a version of the model, or the last one when there are not so many.
void cBoarderModel::drawLevel(int index)
{
    sendMatrices(MatrixData);
    if (index >= NumModels) {
        index = NumModels - 1;
        ASSERT(index >= 0);
    }
    Models[index].drawMeshes();
}
#endif

INCLUDE_ASM("animation/boardermodel", drawColouredRider__FP13cBoarderModelP13cPlayerShadowPC5tARGBT2);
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
        unsigned long* packet = gPS2GraphicsMan.VifPtr;                                                                \
        gPS2GraphicsMan.VifPtr = packet + 10;                                                                          \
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

// Draws the shadow's version of the rider's model: the board in one colour, the rest in another.
void drawColouredRider(cBoarderModel* model, cPlayerShadow* shadow, const tARGB* boardColour, const tARGB* colour)
{
    model->sendShadowMatrices(model->MatrixData, shadow);
    ASSERT(model->NumModels >= 2);
    void* list = gPS2GraphicsMan.mDrawStateMan;
    SEND_COLOUR(boardColour, 0);
    model->drawPartUntextured(1);
    SEND_COLOUR(colour, 0x1000000000000000);
    model->drawPartUntextured(0);
    model->drawPartUntextured(2);
    model->drawPartUntextured(3);
    model->drawPartUntextured(4);
}
#endif

INCLUDE_ASM("animation/boardermodel", drawParts__13cBoarderModeli);
#ifdef SKIP_ASM
// Draws the board, or everything else, of the most detailed version: a menu lights the two apart.
void cBoarderModel::drawParts(int flag)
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

INCLUDE_ASM("animation/boardermodel", drawBlended__13cBoarderModel);
#ifdef SKIP_ASM
// Draws the parts of the most detailed version that need other parts' matrices.
void cBoarderModel::drawBlended()
{
    Models->drawBlended(this);
}
#endif

INCLUDE_ASM("animation/boardermodel", setScale__13cBoarderModelPCf);
#ifdef SKIP_ASM
// Scales the models and the poses, which take a negative scale as a positive one (see cBoarderModelPart::scaleModel).
void cBoarderModel::setScale(const float* scale)
{
    float* mine = &Scale.Vector.X;
    mine[0] = scale[0];
    mine[1] = scale[1];
    mine[2] = scale[2];
    t3vect v;
    v.Vector.X = scale[0];
    v.Vector.Y = scale[1];
    v.Vector.Z = scale[2];
    if (mine[0] < 0.0f) {
        v.Vector.X = -scale[0];
        v.Vector.Y = -scale[1];
        v.Vector.Z = -scale[2];
    }
    int count = NumParts;
    for (int i = 0; i < count; i++) {
        float* vector = &Poses[i].Scale.Vector.X;
        vector[0] = v.Vector.X;
        vector[1] = v.Vector.Y;
        vector[2] = v.Vector.Z;
    }
    for (int j = 0; j < NumModels; j++) {
        Models[j].scaleMeshes(scale);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", addTextureNames__13cBoarderModelP16cBoarderTextures);
#ifdef SKIP_ASM
// Adds the names of all versions' textures to the rider's list.
void cBoarderModel::addTextureNames(cBoarderTextures* textures)
{
    for (int i = 0; i < NumModels; i++) {
        Models[i].addTextureNames(textures);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", resolveTextures__13cBoarderModelP16cBoarderTextures);
#ifdef SKIP_ASM
// Finds the texture ids of all versions.
void cBoarderModel::resolveTextures(cBoarderTextures* textures)
{
    for (int i = 0; i < NumModels; i++) {
        Models[i].resolveTextures(textures);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", transformHotSpot__13cBoarderModeliiPC8t4Matrix);
#ifdef SKIP_ASM
// The position of a hot spot of a part of the most detailed version.
t4Vector cBoarderModel::transformHotSpot(int item, int index, const t4Matrix* matrices)
{
    return Models->transformHotSpot(item, index, matrices);
}
#endif

INCLUDE_ASM("animation/boardermodel", poseBoard__13cBoarderModelPC8t4Matrix);
#ifdef SKIP_ASM
// Poses the board: its bones hang on the board's matrix.
void cBoarderModel::poseBoard(const t4Matrix* matrix)
{
    Models->poseAttachedMesh(1, matrix);
}
#endif

INCLUDE_ASM("animation/boardermodel", poseBody__13cBoarderModelPC8t4Matrix);
#ifdef SKIP_ASM
// Poses the body: its bones hang on the rider's matrix.
void cBoarderModel::poseBody(const t4Matrix* matrix)
{
    Models->poseAttachedMesh(0, matrix);
}
#endif

INCLUDE_ASM("animation/boardermodel", poseRider__13cBoarderModelPC8t4MatrixPC8t4VectorT2);
#ifdef SKIP_ASM
// Poses the body with the feet at two points.
void cBoarderModel::poseRider(const t4Matrix* matrix, const t4Vector* first, const t4Vector* second)
{
    Models->poseRider(matrix, first, second);
}
#endif

INCLUDE_ASM("animation/boardermodel", poseMeshes__13cBoarderModeli);
#ifdef SKIP_ASM
// Poses the parts from this one on, which hang on others.
void cBoarderModel::poseMeshes(int i)
{
    for (; i < Models->NumParts; i++) {
        ASSERT(i < Models->NumParts);
        Models->poseMesh(i);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", loadFile__11cMdfArchivePCc);
#ifdef SKIP_ASM
// Loads a model file. Nothing calls it.
void cMdfArchive::loadFile(const char* name)
{
    File = FILE_loadpack(name, 0);
    linkArchive(static_cast<char*>(File));
}
#endif

INCLUDE_ASM("animation/boardermodel", linkArchive__11cMdfArchivePc);
#ifdef SKIP_ASM
// Finds the headers and the data in a loaded file.
void cMdfArchive::linkArchive(char* data)
{
    ASSERT(*reinterpret_cast<int*>(data) == 3);
    tMdfArchive* header = reinterpret_cast<tMdfArchive*>(data);
    Header = reinterpret_cast<tMdfArchive*>(data);
    ASSERT(header);
    ModelHeaders = reinterpret_cast<tMdfModelHeader*>(reinterpret_cast<char*>(header) + header->mHeaderOffset);
    Data = reinterpret_cast<char*>(header) + header->mBodyOffset;
}
#endif

INCLUDE_ASM("animation/boardermodel", loadModel__11cMdfArchivePCciP17cBoarderModelPart);
#ifdef SKIP_ASM
// Loads the model with this name and part from the file.
void cMdfArchive::loadModel(const char* name, int part, cBoarderModelPart* model)
{
    for (int i = 0; i < Header->mNumModels; i++) {
        if (ModelHeaders[i].PartId == part && libc__strncasecmp(ModelHeaders[i].Name, name, 0xF) == 0) {
            model->initModel(&ModelHeaders[i], Data + ModelHeaders[i].DataOffset);
            return;
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", getMatrixData__13cBoarderModel);
#ifdef SKIP_ASM
// Accessor; nothing calls it.
char* cBoarderModel::getMatrixData()
{
    return MatrixData;
}
#endif

INCLUDE_ASM("animation/boardermodel", getNumModels__13cBoarderModel);
#ifdef SKIP_ASM
// Accessor; nothing calls it.
int cBoarderModel::getNumModels()
{
    return NumModels;
}
#endif

INCLUDE_ASM("animation/boardermodel", setNumParts__13cBoarderModeli);
#ifdef SKIP_ASM
// Accessor; nothing calls it.
void cBoarderModel::setNumParts(int value)
{
    NumParts = value;
}
#endif

INCLUDE_ASM("animation/boardermodel", getNumParts__13cBoarderModel);
#ifdef SKIP_ASM
// Accessor; nothing calls it.
int cBoarderModel::getNumParts()
{
    return NumParts;
}
#endif

INCLUDE_ASM("animation/boardermodel", getNumMeshes__13cBoarderModel);
#ifdef SKIP_ASM
// How many parts the most detailed version has. Nothing calls it.
int cBoarderModel::getNumMeshes()
{
    return Models->NumParts;
}
#endif

INCLUDE_ASM("animation/boardermodel", getPartMesh__13cBoarderModeli);
#ifdef SKIP_ASM
// Where a part is among those of a version, -1 for none. Nothing calls it.
int cBoarderModel::getPartMesh(int index)
{
    ASSERT(index < 17);
    return PartMeshes[index];
}
#endif

INCLUDE_ASM("animation/boardermodel", getMeshPart__13cBoarderModeli);
#ifdef SKIP_ASM
// The id of the part at a place. Nothing calls it.
int cBoarderModel::getMeshPart(int index)
{
    ASSERT(index < NumParts);
    return MeshParts[index];
}
#endif

INCLUDE_ASM("animation/boardermodel", mapMeshToPart__13cBoarderModelii);
#ifdef SKIP_ASM
// Notes which part is where. The out-of-line copy of an inline.
void cBoarderModel::mapMeshToPart(int a, int b)
{
    ASSERT(a < 17);
    ASSERT(b < 17);
    MeshParts[a] = b;
    PartMeshes[b] = a;
}
#endif

INCLUDE_ASM("animation/boardermodel", clearInUse__13cBoarderModel);
#ifdef SKIP_ASM
// Accessor; nothing calls it.
void cBoarderModel::clearInUse()
{
    InUse = 0;
}
#endif

INCLUDE_ASM("animation/boardermodel", setInUse__13cBoarderModel);
#ifdef SKIP_ASM
// Accessor; nothing calls it.
void cBoarderModel::setInUse()
{
    ASSERT(InUse == 0);
    InUse = 1;
}
#endif

INCLUDE_ASM("animation/boardermodel", isInUse__13cBoarderModel);
#ifdef SKIP_ASM
// Accessor; nothing calls it.
int cBoarderModel::isInUse()
{
    return InUse;
}
#endif

INCLUDE_ASM("animation/boardermodel", getPose__13cBoarderModeli);
#ifdef SKIP_ASM
// A part's pose. Nothing calls it.
tBlendedPose* cBoarderModel::getPose(int index)
{
    return &Poses[index];
}
#endif

INCLUDE_ASM("animation/boardermodel", setPool__13cBoarderModeli);
#ifdef SKIP_ASM
// Keeps the pool and tells every version.
void cBoarderModel::setPool(int pool)
{
    Pool = pool;
    for (int i = 0; i < NumModels; i++) {
        Models[i].setPool(pool);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", __13cBoarderModel);
#ifdef SKIP_ASM
// The out-of-line copy of the constructor that ai/boarder's rider has in line.
cBoarderModel::cBoarderModel()
{
    InUse = 0;
    Models = 0;
    NumModels = 0;
    for (int i = 0; i < 17; i++) {
        Poses[i].setSequences(&Sequences[i]);
    }
    MEM_fill(MeshParts, 0xFFFFFFFF, sizeof(MeshParts));
    MEM_fill(PartMeshes, 0xFFFFFFFF, sizeof(PartMeshes));
}
#endif

INCLUDE_ASM("animation/boardermodel", getPart__10tCharModeli);
#ifdef SKIP_ASM
// The part with an id. Nothing calls it.
cBoarderModelPart* tCharModel::getPart(int id)
{
    ASSERT(id < 17);
    return &Parts[PartIndices[id]];
}
#endif

INCLUDE_ASM("animation/boardermodel", getNumParts__10tCharModel);
#ifdef SKIP_ASM
// Accessor; nothing calls it.
int tCharModel::getNumParts()
{
    return NumParts;
}
#endif

INCLUDE_ASM("animation/boardermodel", getPartAt__10tCharModeli);
#ifdef SKIP_ASM
// The part at a place. Nothing calls it.
cBoarderModelPart* tCharModel::getPartAt(int index)
{
    ASSERT(index < NumParts);
    return &Parts[index];
}
#endif

INCLUDE_ASM("animation/boardermodel", setPool__10tCharModeli);
#ifdef SKIP_ASM
// Keeps the pool and tells each part.
void tCharModel::setPool(int pool)
{
    Pool = pool;
    for (int i = 0; i < NumParts; i++) {
        Parts[i].setPool(pool);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", setPartIndices__10tCharModelPi);
#ifdef SKIP_ASM
// Accessor; nothing calls it.
void tCharModel::setPartIndices(int* indices)
{
    PartIndices = indices;
}
#endif

INCLUDE_ASM("animation/boardermodel", __10tCharModel);
#ifdef SKIP_ASM
// The out-of-line copy of the constructor.
tCharModel::tCharModel()
{
    NumParts = 0;
    Parts = 0;
}
#endif

INCLUDE_ASM("animation/boardermodel", getNumMatrices__17cBoarderModelPart);
#ifdef SKIP_ASM
// How many matrices the part draws with: its bones' and those of other parts. Nothing calls it.
int cBoarderModelPart::getNumMatrices()
{
    return Header->NumBones + Header->NumBlendedMatrices;
}
#endif

INCLUDE_ASM("animation/boardermodel", getNumBones__17cBoarderModelPart);
#ifdef SKIP_ASM
// Accessor; nothing calls it.
int cBoarderModelPart::getNumBones()
{
    return Header->NumBones;
}
#endif

INCLUDE_ASM("animation/boardermodel", func_001EF690__10tCharModelPi);
#ifdef SKIP_ASM
// The same as setPartIndices. Nothing calls it.
void tCharModel::func_001EF690(int* indices)
{
    PartIndices = indices;
}
#endif

INCLUDE_ASM("animation/boardermodel", func_001EF698__10tCharModel);
#ifdef SKIP_ASM
// Sets the word at 0xC to 1. Nothing calls it: perhaps it belongs to another class (a part's flag for blending is at
// the same offset).
void tCharModel::func_001EF698()
{
    Parts = reinterpret_cast<cBoarderModelPart*>(1);
}
#endif

INCLUDE_ASM("animation/boardermodel", func_001EF6A8__10tCharModel);
#ifdef SKIP_ASM
// The word at 0xC. Nothing calls it, see above.
int tCharModel::func_001EF6A8()
{
    return reinterpret_cast<int>(Parts);
}
#endif

INCLUDE_ASM("animation/boardermodel", setPose__17cBoarderModelPartPC12tBlendedPose);
#ifdef SKIP_ASM
// Sets the pose that poseBones takes.
void cBoarderModelPart::setPose(const tBlendedPose* pose)
{
    Pose = pose;
}
#endif

INCLUDE_ASM("animation/boardermodel", getPartCount__10tCharModel);
#ifdef SKIP_ASM
// The same as getNumParts. Nothing calls it.
int tCharModel::getPartCount()
{
    return NumParts;
}
#endif

INCLUDE_ASM("animation/boardermodel", _$_17cBoarderModelPart);
#ifdef SKIP_ASM
// Frees the model's data.
cBoarderModelPart::~cBoarderModelPart()
{
    delete[] Buffer;
}
#endif

INCLUDE_ASM("animation/boardermodel", __17cBoarderModelPart);
#ifdef SKIP_ASM
// The out-of-line copy of the constructor.
cBoarderModelPart::cBoarderModelPart()
{
    Pose = 0;
    IsBlended = 0;
    Buffer = 0;
}
#endif

INCLUDE_ASM("animation/boardermodel", setPool__12cMdfPoolUseri);
#ifdef SKIP_ASM
// Sets the pool that the object takes its memory from.
void cMdfPoolUser::setPool(int pool)
{
    Pool = pool;
}
#endif

INCLUDE_ASM("animation/boardermodel", _$_12cMdfPoolUser);
#ifdef SKIP_ASM
// Nothing to do.
cMdfPoolUser::~cMdfPoolUser()
{
}
#endif

INCLUDE_ASM("animation/boardermodel", riderModelFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void riderModelFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", riderModelFreeArray__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete[]).
void riderModelFreeArray(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
