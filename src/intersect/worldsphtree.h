// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef INTERSECT_WORLDSPHTREE_H
#define INTERSECT_WORLDSPHTREE_H

#include "intersect/tree.h"
#include "intersect/worldinttypes.h"

// A sphere tree used as a world object's intersection shape (SSX 3 name; Tricky keeps a copy of the tree inline at
// 0x60, SSX 3 a pointer). Only what decompiled code uses is declared.
class cWorldSphTree : public cWorldIntersectType {
public:
    cWorldSphTree(bxSphereTree* tree, bool); // the second parameter is not used
    virtual void Transform(const t4Matrix& matrix);
    virtual void UnTransform();
    virtual float GetIdealParam() const;
    // Not virtual here: this file's copy of cWorldIntersectType's slot 4, which returns false (0x2245C8).
    bool func_002245C8(const t4Vector& normal, float t);
    virtual bool IsTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                          t4Vector& point, t4Vector& hitNormal, float& param) const;
    virtual bool Is2SidedTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                                t4Vector& point, t4Vector& hitNormal, float& param) const;
    virtual bool IsSphTreeInt(bxSphereTree* tree, t4Vector* point, t4Vector* hitNormal, float* param) const;
    virtual bool IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, t4Vector* point, t4Vector* hitNormal,
                          float* param) const;
    // Not virtual here: this file's copy of slot 9 (the base's IntersectSubPatch), an empty function (0x2245C0).
    void func_002245C0();
    // The last slot: cWorldIntersectType has no virtual destructor.
    virtual ~cWorldSphTree();

    /* 0x50 */ bxSphereTree* st;
    /* 0x54 */ bxSphereTree* origSt;
    /* 0x60 */ bxSphereTree localTree;
};

#endif /* INTERSECT_WORLDSPHTREE_H */
