// Descriptive file name (the real one isn't known).
#include "common.h"
#include "intersect/worldboarder.h"
#include "intersect/tree.h"
#include "realmem.h"

INCLUDE_ASM("intersect/worldboarder", __13cWorldBoarderP18cBoarderSphereTreeb);
#ifdef SKIP_ASM
// The test's box is the tree's bounds (SSX 3's body).
cWorldBoarder::cWorldBoarder(cBoarderSphereTree* tree, bool isLow)
{
    st = origSt = tree;
    IsTransformed = 0;
    Precision = isLow ? kIntPrecision_Low : kIntPrecision_Med;
    tree->GetMaskBoundBox(boxMin, boxMax);
    boxCenter = 0.5f * (boxMin + boxMax);
    HasIgnoredNormal = 0;
    FrontOnly = 0;
}
#endif

INCLUDE_ASM("intersect/worldboarder", IsIgnored__13cWorldBoarderRC8t4Vectorf);
#ifdef SKIP_ASM
// Whether a hit is to be left out: one whose normal is within about 37 degrees of the ignored one.
bool cWorldBoarder::IsIgnored(const t4Vector& normal, float t)
{
    return HasIgnoredNormal != 0 && normal * IgnoredNormal > 0.8f;
}
#endif

INCLUDE_ASM("intersect/worldboarder", Transform__13cWorldBoarderRC8t4Matrix);
#ifdef SKIP_ASM
// Moves the test into another space, an instance's own: the spheres are copied and the copy is moved.
void cWorldBoarder::Transform(const t4Matrix& matrix)
{
    localTree = *st;
    st = &localTree;
    localTree.ApplyTransform(matrix);
    IsTransformed = 1;
}
#endif

INCLUDE_ASM("intersect/worldboarder", UnTransform__13cWorldBoarder);
#ifdef SKIP_ASM
// Goes back to the space of the course.
void cWorldBoarder::UnTransform()
{
    st = origSt;
    IsTransformed = 0;
}
#endif

INCLUDE_ASM("intersect/worldboarder", IsTriInt__C13cWorldBoarderRC8t4VectorT1T1T1R8t4VectorT5Rf);
#ifdef SKIP_ASM
// Tests the spheres against a triangle's front. param is how deep they are in it and hitNormal the way out.
bool cWorldBoarder::IsTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2,
                             const t4Vector& normal, t4Vector& point, t4Vector& hitNormal, float& param) const
{
    t4Vector offset;
    bool hit;
    if (FrontOnly) {
        hit = st->IsTriFrontCollision(p0, p1, p2, normal, offset, point);
    } else {
        hit = st->IsTriCollision(p0, p1, p2, normal, offset, point);
    }
    if (hit) {
        param = ~offset;
        hitNormal = offset / param;
    }
    return hit;
}
#endif

INCLUDE_ASM("intersect/worldboarder", Is2SidedTriInt__C13cWorldBoarderRC8t4VectorT1T1T1R8t4VectorT5Rf);
#ifdef SKIP_ASM
// The same from either side.
bool cWorldBoarder::Is2SidedTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2,
                                   const t4Vector& normal, t4Vector& point, t4Vector& hitNormal, float& param) const
{
    t4Vector offset;
    bool hit = st->Is2SidedTriCollision(p0, p1, p2, normal, offset, point);
    if (hit) {
        param = ~offset;
        hitNormal = offset / param;
    }
    return hit;
}
#endif

INCLUDE_ASM("intersect/worldboarder", IsSphTreeInt__C13cWorldBoarderP12bxSphereTreeP8t4VectorT2Pf);
#ifdef SKIP_ASM
// Tests the spheres against a tree of spheres.
bool cWorldBoarder::IsSphTreeInt(bxSphereTree* tree, t4Vector* point, t4Vector* hitNormal, float* param) const
{
    t4Vector offset;
    bool hit = tree->IsRiderTreeCollision(st, offset, *point);
    if (hit) {
        *param = ~offset;
        *hitNormal = offset / *param;
    }
    return hit;
}
#endif

INCLUDE_ASM("intersect/worldboarder", IsBoxInt__C13cWorldBoarderRC8t3VectorT1P8t4VectorT3Pf);
#ifdef SKIP_ASM
// Tests the spheres against a box.
bool cWorldBoarder::IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, t4Vector* point, t4Vector* hitNormal,
                             float* param) const
{
    t4Vector offset;
    bool hit = st->IsBoxCollision(bMin, bMax, offset, *point);
    if (hit) {
        *param = ~offset;
        *hitNormal = offset / *param;
    }
    return hit;
}
#endif

INCLUDE_ASM("intersect/worldboarder", GetIdealParam__C13cWorldBoarder);
#ifdef SKIP_ASM
// The depth of the hit to look for: the size of the bounding sphere, so that the deepest hit is the closest to it. A
// test of low precision takes the first hit.
float cWorldBoarder::GetIdealParam() const
{
    return Precision != 0 ? st->boundRad * 2.0f : -1.0f;
}
#endif

INCLUDE_ASM("intersect/worldboarder", setFrontOnly__13cWorldBoarderi);
#ifdef SKIP_ASM
// Whether IsTriInt leaves out the triangles that have the centre of the bounding sphere behind them.
void cWorldBoarder::setFrontOnly(int value)
{
    FrontOnly = value;
}
#endif

INCLUDE_ASM("intersect/worldboarder", setIgnoredNormal__13cWorldBoarderRC8t4Vector);
#ifdef SKIP_ASM
// Leaves out the hits whose normal is close to this one (IsIgnored).
void cWorldBoarder::setIgnoredNormal(const t4Vector& vector)
{
    HasIgnoredNormal = 1;
    IgnoredNormal = vector;
}
#endif

INCLUDE_ASM("intersect/worldboarder", _$_13cWorldBoarder);
#ifdef SKIP_ASM
cWorldBoarder::~cWorldBoarder()
{
}
#endif

// cWorldIntersectType's slot 9, empty (Tricky's class has none here): the first copy of the base's inline function,
// which the vtables of cWorldBoarder, cWorldSphere and cWorldSphTree have.
INCLUDE_ASM("intersect/worldboarder", IntersectSubPatch__C19cWorldIntersectTypePC12tPatchRecordffR8t4VectorT4Rf);
#ifdef SKIP_ASM
void cWorldIntersectType::IntersectSubPatch(const tPatchRecord* patch, float u, float v, t4Vector& point,
                                            t4Vector& normal, float& t) const
{
}
#endif

INCLUDE_ASM("intersect/worldboarder", worldBoarderFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void worldBoarderFreeBlock(void* block)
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
