#include "common.h"
#include "world/coursedata.h"
#include "_Unknown/tu_00257DC0.h"
#include "intersect/worldinttypes.h"
#include "math/matrix.h"
#include "math/eamath.h"
#include "main/gametable.h"
#include "bxassert.h"
#include "object/counternode.h"
#include "realmem.h"

// The second part of the world intersection file that starts at 0x21BE10 (_Unknown/tu_0021BE10; SSX Tricky's
// _Unknown/tu_00257DC0). cBxCache and cAIFwdDiffCache (intersect/aifwddiff, 0x21DB38-0x21E000) sit in the middle of
// it and have no tail of their own: their inline accessors are in the tail here, so the three units are probably
// one file in this game.

#ifdef SKIP_ASM
extern tRaceRoster D_0027B810;

float instanceIntersect(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info, tInstanceRecord* inst);
t4Vector intersectTransformVector(const t4Matrix& m, const t4Vector& v);
#include "intersect/bxtree.h"

// A hit as these tests copy it: this game names the instance by section and index (tIntersectInfo::Inst).
struct tCourseHit {
    /* 0x00 */ tUnknown2E0 HitType;
    /* 0x10 */ t4Vector Ipos;
    /* 0x20 */ t4Vector Inorm;
    /* 0x30 */ bxSphereTree* SphTree;
    /* 0x34 */ int Stype;
    /* 0x38 */ tInstanceId Inst;
};

// The end of a patch record (from 0x190).
struct tPatchBounds {
    /* 0x00 */ t4Vector Min;
    /* 0x10 */ t4Vector Max;
    /* 0x20 */ char Unknown20[8];
    /* 0x28 */ int SurfaceType;
};

// The course's model (this game's cMdrModel file) as the instance test reads it.
struct tCourseModelMesh {
    /* 0x00 */ t3Vector Min;
    /* 0x0C */ t3Vector Max;
    /* 0x18 */ char Unknown18[4];
    /* 0x1C */ int Data; // nonzero when the mesh has a matrix of its own
    /* 0x20 */ int Flags;
};
struct tCourseModel {
    /* 0x00 */ int NumMeshes;
    /* 0x04 */ char Unknown04[8];
    /* 0x0C */ float Unknown0C; // zero for a model that does not move
    /* 0x10 */ char Unknown10[0x14];
    /* 0x24 */ tCourseModelMesh* Meshes[1];
};
struct tMdrModelFile;
struct tMdrMeshData;
tMdrMeshData* getMeshData(tMdrModelFile* file, int index);

class cAnimObjectNode {
public:
    t4Matrix* getFrameMatrix(int index);
};
cAnimObjectNode& asAnimObject(cControllerNode& node);

// A node that gives its own transform: the controller node's last slot but one (its vtable has the slot as
// getBounds, which here takes the matrix).
class cNodeTransform {
public:
    char Unknown00[0x8]; // the node's members; its table pointer is at 0x8
    virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6();
    virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12();
    virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22();
    virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void getTransform(t4Matrix& transform);
};

// Turns a matrix of a rotation and a translation into its inverse (descriptive name).
inline void invertRigid(t4Matrix& m)
{
    float swapped = m.Rows[0].Vector.Y;
    m.Rows[0].Vector.Y = m.Rows[1].Vector.X;
    m.Rows[1].Vector.X = swapped;
    swapped = m.Rows[0].Vector.Z;
    m.Rows[0].Vector.Z = m.Rows[2].Vector.X;
    m.Rows[2].Vector.X = swapped;
    swapped = m.Rows[1].Vector.Z;
    m.Rows[1].Vector.Z = m.Rows[2].Vector.Y;
    m.Rows[2].Vector.Y = swapped;
    t4Vector position = -getMatrixPosition(m);
    position.Vector.W = 0.0f;
    position = intersectTransformVector(m, position);
    position.Vector.W = 1.0f;
    m.Rows[3].Vector.X = position.Vector.X;
    m.Rows[3].Vector.Y = position.Vector.Y;
    m.Rows[3].Vector.Z = position.Vector.Z;
    m.Rows[3].Vector.W = position.Vector.W;
}

// An instance's surface type, or -1 (the short at 0xFE).
inline short getSurfaceType(const tInstanceRecord* inst) { return *reinterpret_cast<const short*>(&inst->UnknownF8[6]); }

// Widens a range of the grid's columns and rows by the cells beside the point's.
inline void addToCellRange(float x, float y, int& minX, int& minY, int& maxX, int& maxY)
{
    tWorldHeader* header = gCourseData.Header;
    int column = EA::Math::floatToInt((x - header->OriginX + header->GroupSize) / header->GroupSize) - 1;
    int row = EA::Math::floatToInt((y - header->OriginY + header->GroupSize) / header->GroupSize) - 1;
    minX = minX <? column - 1;
    maxX = maxX >? column + 1;
    minY = minY <? row - 1;
    maxY = maxY >? row + 1;
    minX = minX >? 0;
    minY = minY >? 0;
    maxX = maxX <? header->GroupsWide - 1;
    maxY = maxY <? header->GroupsHigh - 1;
}
#endif

INCLUDE_ASM("intersect/intersect", terrainIntersect__FP11cCourseDataP19cWorldIntersectTypeP14tIntersectInfoP8tIntHint);
#ifdef SKIP_ASM
// The nearest hit on the terrain and on the instances with a surface type (Tricky's func_0025AFF8).
// 85.5%: registers; retail reads the surface type and the references again
float terrainIntersect(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info, tIntHint* hint)
{
    float best = 1.0e20f;
    float ideal = test->GetIdealParam();
    tCourseHit hit;
    int minX = 0x7FFFFFFF;
    int minY = 0x7FFFFFFF;
    int maxX = 0;
    int maxY = 0;
    t4Vector point(test->boxCenter.Vector.X, test->boxCenter.Vector.Y, test->boxCenter.Vector.Z, 1.0f);
    t4Vector normal;
    float t;
    addToCellRange(point.Vector.X, point.Vector.Y, minX, minY, maxX, maxY);
    for (int x = minX; x <= maxX; x++) {
        for (int y = minY; y <= maxY; y++) {
            tPS2TGroup* group = table->findGroup(y * table->Header->GroupsWide + x);
            if (!group || !test->IsInBox(group->Header->BBoxMin, group->Header->BBoxMax)) {
                continue;
            }
            tPS2INode* node = group->Nodes;
            for (int i = 0; i < gCourseData.getNumNodes(); i++, node++) {
                int numModels = D_0027B810.Mode == 3 || D_0027B810.Mode == 5 ? node->NumModelsAndGems : node->NumModels;
                if ((!node->NumPatches && !numModels) || !test->IsInBox(node->BBoxMin, node->BBoxMax)) {
                    continue;
                }
                tGroupRef* refs = &group->Refs[node->FirstPatch];
                for (int j = 0; j < node->NumPatches; j++) {
                    const tPatchRecord* patch = &group->Patches[refs[j].Index];
                    const tPatchBounds* bounds = reinterpret_cast<const tPatchBounds*>(&patch->Unknown150[0x40]);
                    if (bounds->SurfaceType != 0x11 && test->IsInBox(bounds->Min, bounds->Max)) {
                        if (test->IsPatchInt(patch, point, normal, t, hint)) {
                            ASSERT(t >= 0.0f);
                            if (hint) {
                                int index = y * table->Header->GroupsWide + x;
                                ASSERT(index >= 0 && index < table->NumGroups);
                                hint->Unknown08 = index;
                                hint->Unknown0A = i;
                                hint->PatchIndex = j;
                            }
                            if (EA::Math::fAbs(t - ideal) < EA::Math::fAbs(best - ideal) &&
                                !test->IsIgnored(normal, t)) {
                                info->Ipos = point;
                                info->Inorm = normal;
                                reinterpret_cast<tCourseHit*>(info)->Inst.Section = 0xFFFF;
                                info->Stype = bounds->SurfaceType;
                                reinterpret_cast<tCourseHit*>(info)->Inst.Index = 0xFFFF;
                                info->SphTree = 0;
                                info->HitType = tUnknown2E0_0;
                                if (ideal < 0.0f) {
                                    return t;
                                }
                                best = t;
                            }
                        }
                    }
                }
                for (int j = 0; j < numModels; j++) {
                    tInstanceRecord* inst = &group->Instances[group->Refs[node->FirstModel + j].Index];
                    if (getSurfaceType(inst) != -1 && (inst->m_iFlags & 0x20) &&
                        test->IsInBox(inst->m_fvMin, inst->m_fvMax)) {
                        float t2 = instanceIntersect(table, test, reinterpret_cast<tIntersectInfo*>(&hit), inst);
                        if (t2 >= 0.0f && EA::Math::fAbs(t2 - ideal) < EA::Math::fAbs(best - ideal) &&
                            !test->IsIgnored(hit.Inorm, t2)) {
                            *reinterpret_cast<tCourseHit*>(info) = hit;
                            if (ideal < 0.0f) {
                                return t2;
                            }
                            best = t2;
                        }
                    }
                }
            }
        }
    }
    return best == 1.0e20f ? -1.0f : best;
}
#endif

INCLUDE_ASM("intersect/intersect", staticObjectIntersect__FP11cCourseDataP19cWorldIntersectTypeP14tIntersectInfo);
#ifdef SKIP_ASM
// The first hit on an instance without a surface type, or -1 (Tricky's func_0025B878).
// 79.8%: registers and the references' addressing
float staticObjectIntersect(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info)
{
    int numNodes = gCourseData.getNumNodes();
    int minX = 0x7FFFFFFF;
    int minY = 0x7FFFFFFF;
    int maxX = 0;
    int maxY = 0;
    addToCellRange(test->boxCenter.Vector.X, test->boxCenter.Vector.Y, minX, minY, maxX, maxY);
    for (int x = minX; x <= maxX; x++) {
        for (int y = minY; y <= maxY; y++) {
            tPS2TGroup* group = table->findGroup(y * table->Header->GroupsWide + x);
            if (!group || !test->IsInBox(group->Header->BBoxMin, group->Header->BBoxMax)) {
                continue;
            }
            for (int i = 0; i < numNodes; i++) {
                tPS2INode* node = &group->Nodes[i];
                if (node->isEmpty() || !test->IsInBox(node->BBoxMin, node->BBoxMax)) {
                    continue;
                }
                int numModels = D_0027B810.Mode == 3 || D_0027B810.Mode == 5 ? node->NumModelsAndGems : node->NumModels;
                for (int j = 0; j < numModels; j++) {
                    tInstanceRecord* inst = &group->Instances[group->Refs[node->FirstModel + j].Index];
                    if ((inst->m_iFlags & 0x20) && getSurfaceType(inst) == -1 &&
                        test->IsInBox(inst->m_fvMin, inst->m_fvMax)) {
                        float t = instanceIntersect(table, test, info, inst);
                        if (t >= 0.0f) {
                            return t;
                        }
                    }
                }
            }
        }
    }
    return -1.0f;
}
#endif

INCLUDE_ASM("intersect/intersect", instanceIntersect__FP11cCourseDataP19cWorldIntersectTypeP14tIntersectInfoP15tInstanceRecord);
#ifdef SKIP_ASM
// A matrix copied in eights (ld/sd), as the world matrix of the test below is (descriptive name).
struct __attribute__((aligned(8))) tMatrixBy8 {
    float M[4][4];
};

// Stores a product in the world matrix (descriptive name).
static inline void setWorld(tMatrixBy8& world, const t4Matrix& product)
{
    t4Matrix copy = product;
    world = *reinterpret_cast<const tMatrixBy8*>(&copy);
}

// The nearest hit on one instance's model, mesh by mesh (Tricky's func_0025BF48). The model is this game's.
// 88.50%: which stack slots the matrix products share, and with them the registers
float instanceIntersect(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info, tInstanceRecord* inst)
{
    int method = *reinterpret_cast<const short*>(&inst->m_iMaterialBlock);
    if (method != 3 && method != 1 && method != 2) {
        return -1.0f;
    }
    ASSERT((reinterpret_cast<unsigned int>(inst) & 0xF) == 0);
    tCourseModel* model = *reinterpret_cast<tCourseModel**>(table->Unknown018 + inst->UnknownCC * 8);
    const t4Matrix* root = &inst->m_fmTransform;
    float ideal = test->GetIdealParam();
    float best = 1.0e20f;
    tMatrixBy8 world;
    float t;
    if (model->Unknown0C == 0.0f) {
        t4Matrix inverse;
        world = *reinterpret_cast<const tMatrixBy8*>(root);
        inverse = *reinterpret_cast<const t4Matrix*>(&world);
        invertRigid(inverse);
        test->Transform(inverse);
    }
    tCourseModelMesh** meshes = &model->Meshes[0];
    int frame = 0;
    for (int i = 0; i < model->NumMeshes; i++) {
        tCourseModelMesh* mesh = meshes[i];
        if (model->Unknown0C != 0.0f) {
            t4Matrix inverse;
            if (mesh->Data) {
                cControllerNode* node = inst->m_pActiveNode;
                if (node && ((*reinterpret_cast<int*>(reinterpret_cast<char*>(node) + 0x14) >> 8) & 1)) {
                    if (node->hasBounds()) {
                        static_cast<cNodeTransform*>(static_cast<void*>(inst->m_pActiveNode))->getTransform(inverse);
                        t4Matrix* anim = asAnimObject(*inst->m_pActiveNode).getFrameMatrix(frame++);
                        world = reinterpret_cast<const tMatrixBy8&>(static_cast<const t4Matrix&>(inverse * *anim));
                    } else {
                        t4Matrix* anim = asAnimObject(*inst->m_pActiveNode).getFrameMatrix(frame++);
                        world = reinterpret_cast<const tMatrixBy8&>(static_cast<const t4Matrix&>(*root * *anim));
                    }
                } else {
                    t4Matrix* anim = reinterpret_cast<t4Matrix*>(
                        getMeshData(reinterpret_cast<tMdrModelFile*>(model), frame++));
                    ASSERT((reinterpret_cast<unsigned int>(anim) & 0xF) == 0);
                    world = reinterpret_cast<const tMatrixBy8&>(static_cast<const t4Matrix&>(*root * *anim));
                }
            } else {
                world = *reinterpret_cast<const tMatrixBy8*>(root);
            }
            inverse = *reinterpret_cast<const t4Matrix*>(&world);
            invertRigid(inverse);
            if (i != 0) {
                test->UnTransform();
            }
            test->Transform(inverse);
        }
        t4Vector point;
        t4Vector normal;
        bxSphereTree* tree = 0;
        bool hit;
        if (method == 2) {
            hit = test->IsBoxInt(mesh->Min, mesh->Max, &point, &normal, &t);
        } else if (method == 3) {
            tree = &table->SphereTrees[inst->UnknownF4].Trees[i];
            hit = test->IsSphTreeInt(tree, &point, &normal, &t);
        } else {
            const tPolyModelMesh* polyMesh =
                &table->PolyModelMeshes[*reinterpret_cast<const short*>(reinterpret_cast<const char*>(inst) + 0xF2)]
                     .Meshes[i];
            hit = test->IsMeshInt(polyMesh, mesh->Flags & 1, &point, &normal, &t);
        }
        if (hit) {
            ASSERT(t >= 0.0f);
            if (EA::Math::fAbs(t - ideal) < EA::Math::fAbs(best - ideal)) {
                info->Ipos = *reinterpret_cast<const t4Matrix*>(&world) * point;
                info->Inorm = *reinterpret_cast<const t4Matrix*>(&world) * normal;
                if (getSurfaceType(inst) != -1) {
                    if (model->Unknown0C == 0.0f) {
                        info->HitType = tUnknown2E0_0;
                    } else {
                        info->HitType = tUnknown2E0_2;
                    }
                    info->Stype = getSurfaceType(inst);
                } else {
                    info->HitType = tUnknown2E0_1;
                    info->Stype = -1;
                }
                reinterpret_cast<tCourseHit*>(info)->Inst = inst->UnknownC0;
                info->SphTree = tree;
                if (ideal < 0.0f) {
                    test->UnTransform();
                    return t;
                }
                best = t;
            }
        }
    }
    test->UnTransform();
    return best == 1.0e20f ? -1.0f : best;
}
#endif

INCLUDE_ASM("intersect/intersect", testSolidHit__FP11cCourseDataP19cWorldIntersectTypeP14tIntersectInfo);
#ifdef SKIP_ASM
// Whether anything solid is hit (Tricky's func_0025C690). The hit names its instance by section and index here.
bool testSolidHit(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info)
{
    if (terrainIntersect(&gCourseData, test, info, 0) > 0.0f) {
        return true;
    }
    if (staticObjectIntersect(&gCourseData, test, info) > 0.0f) {
        tInstanceRecord* inst = findCourseInstance(&gCourseData, *reinterpret_cast<const tInstanceId*>(&info->Inst));
        if (inst && (inst->m_iFlags & 0x80)) {
            return true;
        }
    }
    return false;
}
#endif

// The file's tail: its copies of inline functions.
INCLUDE_ASM("intersect/intersect", isSectionEmpty__11cCourseDatai);
#ifdef SKIP_ASM
bool cCourseData::isSectionEmpty(int index)
{
    ASSERT(Header != 0);
    return Groups[index].Group == 0;
}
#endif

INCLUDE_ASM("intersect/intersect", takeDiff__15cAIFwdDiffCache);
#ifdef SKIP_ASM
// The accessors of the two cache classes (Tricky has them in intersect/aifwddiff).
tAIFwdDiff* cAIFwdDiffCache::takeDiff()
{
    return reinterpret_cast<tAIFwdDiff*>(takeSlot());
}
#endif

INCLUDE_ASM("intersect/intersect", getDiffs__15cAIFwdDiffCache);
#ifdef SKIP_ASM
tAIFwdDiff* cAIFwdDiffCache::getDiffs()
{
    return reinterpret_cast<tAIFwdDiff*>(Data);
}
#endif

INCLUDE_ASM("intersect/intersect", getNumSlots__8cBxCache);
#ifdef SKIP_ASM
int cBxCache::getNumSlots()
{
    return NumSlots;
}
#endif

INCLUDE_ASM("intersect/intersect", getData__8cBxCache);
#ifdef SKIP_ASM
char* cBxCache::getData()
{
    return Data;
}
#endif

INCLUDE_ASM("intersect/intersect", intersectTransformVector__FRC8t4MatrixRC8t4Vector);
#ifdef SKIP_ASM
// This file's out-of-line copies of two of the vector operators.
t4Vector intersectTransformVector(const t4Matrix& m, const t4Vector& v)
{
    return m * v;
}
#endif

INCLUDE_ASM("intersect/intersect", intersectScaleVector__FRC8t4Vectorf);
#ifdef SKIP_ASM
t4Vector intersectScaleVector(const t4Vector& v, float scale)
{
    return v * scale;
}
#endif

INCLUDE_ASM("intersect/intersect", intersectFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's two copies of the inline that frees a block: to the pool it came from, or to REAL.
void intersectFreeBlock(void* block)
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

INCLUDE_ASM("intersect/intersect", intersectFreeArray__FPv);
#ifdef SKIP_ASM
void intersectFreeArray(void* block)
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
