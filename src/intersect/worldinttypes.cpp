#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "worldinttypes.h"
#endif
#include "world/coursedata.h"
#include "intersect/worldinttypes.h"
#include "intersect/aifwddiff.h"
#include "math/eamath.h"
#include "bxassert.h"

// cWorldIntersectType's two functions that are not inline. The class's inline virtual functions have a copy in each
// file that defines a shape (intersect/worldboarder, worldline, worldsphere, worldsphtree), none here.

INCLUDE_ASM("intersect/worldinttypes", IsPatchInt__19cWorldIntersectTypePC12tPatchRecordR8t4VectorT2RfP8tIntHint);
#ifdef SKIP_ASM
// Descriptive names (the bodies are inlined several times in each other).
inline float minOf(float a, float b) { return a < b ? a : b; }
inline float maxOf(float a, float b) { return a > b ? a : b; }

// Sets a cell's bounding box from its four corners on first use, 1.0e10 meaning not built (gGenPatchMinMax in the PSP
// build of SSX 3, which does it in VU0 code).
inline void gGenPatchMinMax(tAIFwdInfo* cell, const t4Vector* v00, const t4Vector* v10, const t4Vector* v01,
                            const t4Vector* v11)
{
    if (cell->mMin.Vector.X == 1.0e10f) {
        // One pair of locals for all six: the first corners keep the same registers throughout.
        float a;
        float b;
        a = v00->Vector.X;
        b = v10->Vector.X;
        cell->mMin.Vector.X = minOf(minOf(a, b), minOf(v01->Vector.X, v11->Vector.X));
        a = v00->Vector.Y;
        b = v10->Vector.Y;
        cell->mMin.Vector.Y = minOf(minOf(a, b), minOf(v01->Vector.Y, v11->Vector.Y));
        a = v00->Vector.Z;
        b = v10->Vector.Z;
        cell->mMin.Vector.Z = minOf(minOf(a, b), minOf(v01->Vector.Z, v11->Vector.Z));
        a = v00->Vector.X;
        b = v10->Vector.X;
        cell->mMax.Vector.X = maxOf(maxOf(a, b), maxOf(v01->Vector.X, v11->Vector.X));
        a = v00->Vector.Y;
        b = v10->Vector.Y;
        cell->mMax.Vector.Y = maxOf(maxOf(a, b), maxOf(v01->Vector.Y, v11->Vector.Y));
        a = v00->Vector.Z;
        b = v10->Vector.Z;
        cell->mMax.Vector.Z = maxOf(maxOf(a, b), maxOf(v01->Vector.Z, v11->Vector.Z));
    }
}

// Builds the unit normal of the triangle a, b, c on first use, 1.0e10 meaning not built (gGenPatchNormal in the PSP
// build of SSX 3).
// They take the cell, one for each of its two triangles: retail forms the normal's address only for the call that
// follows, which a reference parameter would do once for both.
inline void gGenPatchNormal0(tAIFwdInfo* cell, const t4Vector& a, const t4Vector& b, const t4Vector& c)
{
    if (cell->mNorm0.Vector.X == 1.0e10f) {
        t4Vector edge0 = a - b;
        t4Vector edge1 = b - c;
        cell->mNorm0 = !(edge0 % edge1);
    }
}

inline void gGenPatchNormal1(tAIFwdInfo* cell, const t4Vector& a, const t4Vector& b, const t4Vector& c)
{
    if (cell->mNorm1.Vector.X == 1.0e10f) {
        t4Vector edge0 = a - b;
        t4Vector edge1 = b - c;
        cell->mNorm1 = !(edge0 % edge1);
    }
}

// Intersects the test with a patch's cached triangles, trying the hint's cell first. Unlike Tricky's, it looks the
// patch's forward differences up itself.
bool cWorldIntersectType::IsPatchInt(const tPatchRecord* patch, t4Vector& point, t4Vector& normal, float& t,
                                     tIntHint* hint)
{
    int rowStep;
    int step;
    int cells;
    int rowSkip;
    float uvScale;
    float uvOffset;
    tAIFwdInfo* cell;
    tAIFwdDiff* diff;

    gCourseData.GetFwdDiff(patch, &diff);
    if (Precision == kIntPrecision_Low) {
        step = 3;
        rowStep = 3;
        rowSkip = 21;
        cells = 3;
        uvScale = 1.0f / 3.0f;
        uvOffset = 1.0f / 6.0f;
        cell = &diff->mLowInfo[0][0];
    } else {
        step = 1;
        rowStep = 1;
        rowSkip = 1;
        cells = 9;
        uvScale = 1.0f / 9.0f;
        uvOffset = 1.0f / 18.0f;
        cell = &diff->mInfo[0][0];
    }
    if (hint && hint->mPatch == patch && hint->mPrecision == Precision) {
        tAIFwdInfo* cachedCell;
        if (hint->mPrecision == kIntPrecision_Low) {
            cachedCell = &diff->mLowInfo[hint->mU][hint->mV];
        } else {
            cachedCell = &diff->mInfo[hint->mU][hint->mV];
        }
        const t4Vector* v00 = &diff->mVertex[hint->mU * rowStep][hint->mV * step];
        const t4Vector* v10 = v00 + step * 10;
        const t4Vector* v01 = v00 + step;
        const t4Vector* v11 = v10 + step;
        gGenPatchMinMax(cachedCell, v00, v10, v01, v11);
        if (hint->mFirstTri) {
            gGenPatchNormal0(cachedCell, *v11, *v10, *v01);
            if (IsTriInt(*v11, *v10, *v01, cachedCell->mNorm0, point, normal, t)) {
                if (Precision == kIntPrecision_High) {
                    IntersectSubPatch(patch, hint->mU * uvScale + uvOffset, hint->mV * uvScale + uvOffset, point, normal, t);
                }
                return true;
            }
        } else {
            gGenPatchNormal1(cachedCell, *v01, *v10, *v00);
            if (IsTriInt(*v01, *v10, *v00, cachedCell->mNorm1, point, normal, t)) {
                if (Precision == kIntPrecision_High) {
                    IntersectSubPatch(patch, hint->mU * uvScale + uvOffset, hint->mV * uvScale + uvOffset, point, normal, t);
                }
                return true;
            }
        }
        hint->Clear();
    }
    const t4Vector* v00 = &diff->mVertex[0][0];
    for (int i = 0; i < cells; i++) {
        const t4Vector* v10 = v00 + step * 10;
        const t4Vector* v01 = v00 + step;
        const t4Vector* v11 = v10 + step;
        for (int j = 0; j < cells; j++) {
            gGenPatchMinMax(cell, v00, v10, v01, v11);
            if (IsInBox(cell->mMin, cell->mMax)) {
                gGenPatchNormal0(cell, *v11, *v10, *v01);
                if (IsTriInt(*v11, *v10, *v01, cell->mNorm0, point, normal, t)) {
                    if (Precision == kIntPrecision_High) {
                        IntersectSubPatch(patch, i * uvScale + uvOffset, j * uvScale + uvOffset, point, normal, t);
                    }
                    if (hint) {
                        hint->mPatch = patch;
                        hint->mU = i;
                        hint->mV = j;
                        hint->mFirstTri = true;
                        hint->mPrecision = Precision;
                    }
                    return true;
                }
                gGenPatchNormal1(cell, *v01, *v10, *v00);
                if (IsTriInt(*v01, *v10, *v00, cell->mNorm1, point, normal, t)) {
                    if (Precision == kIntPrecision_High) {
                        IntersectSubPatch(patch, i * uvScale + uvOffset, j * uvScale + uvOffset, point, normal, t);
                    }
                    if (hint) {
                        hint->mPatch = patch;
                        hint->mU = i;
                        hint->mV = j;
                        hint->mFirstTri = false;
                        hint->mPrecision = Precision;
                    }
                    return true;
                }
            }
            v00 += step;
            v10 += step;
            v01 += step;
            v11 += step;
            cell++;
        }
        v00 += rowSkip;
    }
    return false;
}
#endif

INCLUDE_ASM("intersect/worldinttypes", IsMeshInt__19cWorldIntersectTypePC14tPolyModelMeshbP8t4VectorT3Pf);
#ifdef SKIP_ASM
// Tests every face of a mesh for the hit whose param is closest to the ideal one; when that is negative, the first
// hit ends the search. Retail compares each hit with the one before it, not with the best so far, so with three or
// more hits it can keep the wrong one.
bool cWorldIntersectType::IsMeshInt(const tPolyModelMesh* mesh, bool is2Sided, t4Vector* point, t4Vector* hitNormal,
                                    float* param)
{
    t4Vector hitPoint;
    t4Vector hitDir;
    float t;
    float ideal = GetIdealParam();
    float best = 1.0e30f;
    for (int i = 0; i < mesh->NumFaces; i++) {
        const t4Vector& normal = mesh->Normal[i];
        const t4Vector& v0 = mesh->Vertex[mesh->Face[i][0]];
        const t4Vector& v1 = mesh->Vertex[mesh->Face[i][1]];
        const t4Vector& v2 = mesh->Vertex[mesh->Face[i][2]];
        bool hit;
        if (is2Sided) {
            hit = Is2SidedTriInt(v0, v1, v2, normal, hitPoint, hitDir, t);
        } else {
            hit = IsTriInt(v0, v1, v2, normal, hitPoint, hitDir, t);
        }
        if (hit) {
            ASSERT(t >= 0.0f);
            if (EA::Math::fAbs(t - ideal) < EA::Math::fAbs(best - ideal)) {
                *point = hitPoint;
                *hitNormal = hitDir;
                *param = t;
                if (ideal < 0.0f) {
                    return true;
                }
            }
            best = t;
        }
    }
    return best != 1.0e30f;
}
#endif

INCLUDE_ASM("intersect/worldinttypes", GetFwdDiff__11cCourseDataPC12tPatchRecordPP10tAIFwdDiff);
#ifdef SKIP_ASM
// This file's copy of an inline function of the course data's class (a wrapper that ends in a call is not inlined).
void cCourseData::GetFwdDiff(const tPatchRecord* patch, tAIFwdDiff** diff)
{
    FwdDiffCache.GetFwdDiff(patch, diff);
}
#endif
