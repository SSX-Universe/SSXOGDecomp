// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef INTERSECT_WORLDINTTYPES_H
#define INTERSECT_WORLDINTTYPES_H

#include "common.h"
#include "bxassert.h"
#include "math/matrix.h"
#include "math/vector.h"

#pragma interface

struct bxSphereTree;
struct tAIFwdDiff;
struct tPatchRecord;

enum tIntPrecision {
    kIntPrecision_Low = 0,
    kIntPrecision_Med = 1,
    kIntPrecision_High = 2,
};

// A remembered patch for the next intersection test (SSX 3 name; this game's layout, from
// cWorldIntersectType::IsPatchInt). Size 0x18.
struct tIntHint {
    void Clear()
    {
        mPatch = 0;
        mU = 0;
        mV = 0;
        Unknown08 = 0xFFFF;
        Unknown0A = 0xFFFF;
        PatchIndex = 0xFFFF;
        mFirstTri = false;
        mPrecision = kIntPrecision_Low;
    }

    /* 0x00 */ const tPatchRecord* mPatch;
    /* 0x04 */ unsigned short mU;
    /* 0x06 */ unsigned short mV;
    /* 0x08 */ unsigned short Unknown08;
    /* 0x0A */ unsigned short Unknown0A;
    /* 0x0C */ unsigned short PatchIndex; // descriptive name
    /* 0x10 */ bool mFirstTri;
    /* 0x14 */ tIntPrecision mPrecision;
};

// A polygon collision mesh (SSX 3 name; this game's layout, from cWorldIntersectType::IsMeshInt: int face
// indices, no bound boxes).
struct tPolyModelMesh {
    /* 0x00 */ int NumFaces;
    /* 0x04 */ int NumVertices;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int (*Face)[3]; // three vertex indices per face
    /* 0x10 */ t4Vector* Vertex;
    /* 0x14 */ t4Vector* Normal;
};

// The base of a world object's intersection shape (names from the SSX 3 decomp's PSP build). Size 0x50: the vtable
// pointer sits at 0x40 and the derived classes' members start at 0x50. Only what decompiled code uses is named.
class cWorldIntersectType {
public:
    // The vtable slots follow retail's order (slot 0 first, the type-info entry not counted).
    virtual void Transform(const t4Matrix& matrix) = 0;
    virtual void UnTransform() = 0;
    // The hit parameter this test prefers when several hits are found; negative for any hit.
    virtual float GetIdealParam() const = 0;
    virtual bool IsIgnored(const t4Vector& normal, float t);
    virtual bool IsTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                          t4Vector& point, t4Vector& hitNormal, float& param) const = 0;
    virtual bool Is2SidedTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                                t4Vector& point, t4Vector& hitNormal, float& param) const = 0;
    // Intersects a sphere tree (SSX 3 name; Tricky's takes the hit point, normal and distance as three outputs).
    virtual bool IsSphTreeInt(bxSphereTree* tree, t4Vector* point, t4Vector* hitNormal, float* param) const = 0;
    // Intersects the box bMin-bMax (SSX 3 name; Tricky's has the same three outputs as IsSphTreeInt).
    virtual bool IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, t4Vector* point, t4Vector* hitNormal,
                          float* param) const = 0;
    // Refines a hit on a patch from its (u, v) (SSX 3 name; Tricky's takes u and v by value).
    virtual void IntersectSubPatch(const tPatchRecord* patch, float u, float v, t4Vector& point, t4Vector& normal,
                                   float& t) const;

    // Intersects the test with a patch's cached triangles, trying the hint's cell first (SSX 3 name). Not virtual
    // in this game, and it looks the patch's forward differences up itself.
    bool IsPatchInt(const tPatchRecord* patch, t4Vector& point, t4Vector& normal, float& t, tIntHint* hint);

    // True when the shape's box overlaps the box bMin-bMax. In this game the test is on a shape that has not been
    // transformed (the assertion leaves a load of IsTransformed), and the members are read directly.
    bool IsInBox(const t3Vector& bMin, const t3Vector& bMax) const
    {
        ASSERT(!IsTransformed);
        bool inside = false;
        if (boxMax.Vector.X > bMin.Vector.X && boxMin.Vector.X < bMax.Vector.X && boxMax.Vector.Y > bMin.Vector.Y &&
            boxMin.Vector.Y < bMax.Vector.Y && boxMax.Vector.Z > bMin.Vector.Z && boxMin.Vector.Z < bMax.Vector.Z) {
            inside = true;
        }
        return inside;
    }
    bool IsInBox(const t4Vector& bMin, const t4Vector& bMax) const
    {
        ASSERT(!IsTransformed);
        bool inside = false;
        if (boxMax.Vector.X > bMin.Vector.X && boxMin.Vector.X < bMax.Vector.X && boxMax.Vector.Y > bMin.Vector.Y &&
            boxMin.Vector.Y < bMax.Vector.Y && boxMax.Vector.Z > bMin.Vector.Z && boxMin.Vector.Z < bMax.Vector.Z) {
            inside = true;
        }
        return inside;
    }
    // The same test as IsInBox, instruction for instruction (nothing in the split asm refers to it).
    bool func_0025D700(const t4Vector& bMin, const t4Vector& bMax) const;
    const t4Vector* func_0025D5B8() const;
    // Tests the faces of a mesh (SSX 3 name) and keeps the hit closest to the ideal parameter.
    bool IsMeshInt(const tPolyModelMesh* mesh, bool is2Sided, t4Vector* point, t4Vector* hitNormal, float* param);

    /* 0x00 */ tIntPrecision Precision;
    /* 0x04 */ int IsTransformed;
    /* 0x10 */ t4Vector boxMax;
    /* 0x20 */ t4Vector boxMin;
    /* 0x30 */ t4Vector boxCenter;
    // vtable pointer at 0x40
};

#endif /* INTERSECT_WORLDINTTYPES_H */
