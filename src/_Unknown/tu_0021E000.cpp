#include "common.h"
#include "_Unknown/tu_00221A08.h"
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
extern tAIUnknownRoster D_0027B810;

float func_0021ED18(cObjUnknown346488* table, cWorldIntersectType* test, tIntersectInfo* info, tInstanceRecord* inst);
t4Vector func_0021F788(const t4Matrix& m, const t4Vector& v);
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
tMdrMeshData* func_0021A900(tMdrModelFile* file, int index);

class cAnimObjectNode {
public:
    t4Matrix* func_0019E140(int index);
};
cAnimObjectNode& func_00186198(cControllerNode& node);

// A node that gives its own transform: the controller node's last slot but one (its vtable has the slot as
// func_00122C18, which here takes the matrix).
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
    t4Vector position = -m.Rows[3];
    position.Vector.W = 0.0f;
    position = func_0021F788(m, position);
    position.Vector.W = 1.0f;
    m.Rows[3] = position;
}

// An instance's surface type, or -1 (the short at 0xFE).
inline short getSurfaceType(const tInstanceRecord* inst) { return *reinterpret_cast<const short*>(&inst->UnknownF8[6]); }

// Widens a range of the grid's columns and rows by the cells beside the point's.
inline void addToCellRange(float x, float y, int& minX, int& minY, int& maxX, int& maxY)
{
    tWorldHeader* header = D_00299CC8.Header;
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

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021E000__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfoP8tIntHint);
#ifdef SKIP_ASM
// The nearest hit on the terrain and on the instances with a surface type (Tricky's func_0025AFF8).
// 85.5%: registers; retail reads the surface type and the references again
float func_0021E000(cObjUnknown346488* table, cWorldIntersectType* test, tIntersectInfo* info, tIntHint* hint)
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
            for (int i = 0; i < D_00299CC8.getNumNodes(); i++, node++) {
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
                                hint->Unknown0C = j;
                            }
                            if (EA::Math::fAbs(t - ideal) < EA::Math::fAbs(best - ideal) &&
                                !test->func_0021B948(normal, t)) {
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
                        float t2 = func_0021ED18(table, test, reinterpret_cast<tIntersectInfo*>(&hit), inst);
                        if (t2 >= 0.0f && EA::Math::fAbs(t2 - ideal) < EA::Math::fAbs(best - ideal) &&
                            !test->func_0021B948(hit.Inorm, t2)) {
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

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021E828__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfo);
#ifdef SKIP_ASM
// The first hit on an instance without a surface type, or -1 (Tricky's func_0025B878).
// 79.8%: registers and the references' addressing
float func_0021E828(cObjUnknown346488* table, cWorldIntersectType* test, tIntersectInfo* info)
{
    int numNodes = D_00299CC8.getNumNodes();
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
                        float t = func_0021ED18(table, test, info, inst);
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

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021ED18__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfoP15tInstanceRecord);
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
// 61%: retail makes three more lq/sq matrix and vector copies through the stack than ours, and keeps &model->Meshes
float func_0021ED18(cObjUnknown346488* table, cWorldIntersectType* test, tIntersectInfo* info, tInstanceRecord* inst)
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
    t4Matrix inverse;
    t4Vector point;
    t4Vector normal;
    float t;
    if (model->Unknown0C == 0.0f) {
        world = *reinterpret_cast<const tMatrixBy8*>(root);
        inverse = *reinterpret_cast<const t4Matrix*>(&world);
        invertRigid(inverse);
        test->Transform(inverse);
    }
    int frame = 0;
    for (int i = 0; i < model->NumMeshes; i++) {
        tCourseModelMesh* mesh = model->Meshes[i];
        if (model->Unknown0C != 0.0f) {
            if (mesh->Data) {
                cControllerNode* node = inst->m_pActiveNode;
                if (node && ((*reinterpret_cast<int*>(reinterpret_cast<char*>(node) + 0x14) >> 8) & 1)) {
                    if (node->func_00122C80()) {
                        static_cast<cNodeTransform*>(static_cast<void*>(inst->m_pActiveNode))->getTransform(inverse);
                        t4Matrix* anim = func_00186198(*inst->m_pActiveNode).func_0019E140(frame++);
                        setWorld(world, *anim * inverse);
                    } else {
                        t4Matrix* anim = func_00186198(*inst->m_pActiveNode).func_0019E140(frame++);
                        setWorld(world, *anim * *root);
                    }
                } else {
                    t4Matrix* anim = reinterpret_cast<t4Matrix*>(
                        func_0021A900(reinterpret_cast<tMdrModelFile*>(model), frame++));
                    ASSERT((reinterpret_cast<unsigned int>(anim) & 0xF) == 0);
                    setWorld(world, *anim * *root);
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
                t4Vector hitPoint;
                hitPoint = *reinterpret_cast<const t4Matrix*>(&world) * point;
                info->Ipos = hitPoint;
                t4Vector hitNormal;
                hitNormal = *reinterpret_cast<const t4Matrix*>(&world) * normal;
                info->Inorm = hitNormal;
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

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F668__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfo);
#ifdef SKIP_ASM
// Whether anything solid is hit (Tricky's func_0025C690). The hit names its instance by section and index here.
bool func_0021F668(cObjUnknown346488* table, cWorldIntersectType* test, tIntersectInfo* info)
{
    if (func_0021E000(&D_00299CC8, test, info, 0) > 0.0f) {
        return true;
    }
    if (func_0021E828(&D_00299CC8, test, info) > 0.0f) {
        tInstanceRecord* inst = func_002237F8(&D_00299CC8, *reinterpret_cast<const tInstanceId*>(&info->Inst));
        if (inst && (inst->m_iFlags & 0x80)) {
            return true;
        }
    }
    return false;
}
#endif

// The file's tail: its copies of inline functions.
INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F730__17cObjUnknown346488i);
#ifdef SKIP_ASM
bool cObjUnknown346488::func_0021F730(int index)
{
    ASSERT(Header != 0);
    return Groups[index].Group == 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F750__15cAIFwdDiffCache);
#ifdef SKIP_ASM
// The accessors of the two cache classes (Tricky has them in intersect/aifwddiff).
tAIFwdDiff* cAIFwdDiffCache::func_0021F750()
{
    return reinterpret_cast<tAIFwdDiff*>(func_0021DD40());
}
#endif

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F770__15cAIFwdDiffCache);
#ifdef SKIP_ASM
tAIFwdDiff* cAIFwdDiffCache::func_0021F770()
{
    return reinterpret_cast<tAIFwdDiff*>(Data);
}
#endif

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F778__8cBxCache);
#ifdef SKIP_ASM
int cBxCache::func_0021F778()
{
    return NumSlots;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F780__8cBxCache);
#ifdef SKIP_ASM
char* cBxCache::func_0021F780()
{
    return Data;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F788__FRC8t4MatrixRC8t4Vector);
#ifdef SKIP_ASM
// This file's out-of-line copies of two of the vector operators.
t4Vector func_0021F788(const t4Matrix& m, const t4Vector& v)
{
    return m * v;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F7C8__FRC8t4Vectorf);
#ifdef SKIP_ASM
t4Vector func_0021F7C8(const t4Vector& v, float scale)
{
    return v * scale;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F7F8__FPv);
#ifdef SKIP_ASM
// This file's two copies of the inline that frees a block: to the pool it came from, or to REAL.
void func_0021F7F8(void* block)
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

INCLUDE_ASM("_Unknown/tu_0021E000", func_0021F860__FPv);
#ifdef SKIP_ASM
void func_0021F860(void* block)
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
