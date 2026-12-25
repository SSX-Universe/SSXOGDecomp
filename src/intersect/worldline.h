// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), checked against this
// game's intersect/worldline: the layout is the same. tPatchRecord is in intersect/aifwddiff.h here.
#ifndef INTERSECT_WORLDLINE_H
#define INTERSECT_WORLDLINE_H

#include "intersect/aifwddiff.h"
#include "intersect/worldinttypes.h"

// A line segment test (SSX 3 name and layout). Size 0xA0. The vtable pointer is at 0x40, the members start at 0x50.
class cWorldLine : public cWorldIntersectType {
public:
    cWorldLine(const t4Vector& start, const t4Vector& end, float ideal, tIntPrecision precision);
    virtual void Transform(const t4Matrix& matrix);
    virtual void UnTransform();
    virtual float GetIdealParam() const; // an inline function in this game: its code is among the file's tail copies
    // This file's copy of cWorldIntersectType's slot 4, which returns false (0x2219D0, the first copy in the
    // executable: the vtables of cWorldSphere and cWorldSphTree have it too).
    virtual bool func_002219D0(const t4Vector& normal, float t);
    virtual bool IsTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                          t4Vector& point, t4Vector& hitNormal, float& param) const;
    virtual bool Is2SidedTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                                t4Vector& point, t4Vector& hitNormal, float& param) const;
    virtual bool IsSphTreeInt(bxSphereTree* tree, t4Vector* point, t4Vector* hitNormal, float* param) const;
    virtual bool IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, t4Vector* point, t4Vector* hitNormal,
                          float* param) const;
    virtual void IntersectSubPatch(const tPatchRecord* patch, float u, float v, t4Vector& point, t4Vector& normal,
                                   float& t) const;

    /* 0x50 */ t4Vector p0;
    /* 0x60 */ t4Vector dp;
    /* 0x70 */ t4Vector origP0;
    /* 0x80 */ t4Vector origDp;
    /* 0x90 */ float idealParam;
};

#endif /* INTERSECT_WORLDLINE_H */
