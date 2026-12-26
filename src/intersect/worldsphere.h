// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), checked against this
// game's intersect/worldsphere: the layout is the same.
#ifndef INTERSECT_WORLDSPHERE_H
#define INTERSECT_WORLDSPHERE_H

#include "intersect/worldinttypes.h"

// A sphere test (SSX 3 name and layout). Size 0x80. The vtable pointer is at 0x40, the members start at 0x50.
class cWorldSphere : public cWorldIntersectType {
public:
    cWorldSphere(const t4Vector& center, float radius);
    virtual void Transform(const t4Matrix& matrix);
    virtual void UnTransform();
    virtual float GetIdealParam() const;
    // Not virtual here: this file's copy of cWorldIntersectType's slot 4, which returns false (0x2240F8; the vtable has the first
    // copy, 0x2219D0 in intersect/worldline).
    bool copyOfIsIgnored(const t4Vector& normal, float t);
    virtual bool IsTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                          t4Vector& point, t4Vector& hitNormal, float& param) const;
    virtual bool Is2SidedTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                                t4Vector& point, t4Vector& hitNormal, float& param) const;
    virtual bool IsSphTreeInt(bxSphereTree* tree, t4Vector* point, t4Vector* hitNormal, float* param) const;
    virtual bool IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, t4Vector* point, t4Vector* hitNormal,
                          float* param) const;
    // Not virtual here: this file's copy of slot 9 (the base's IntersectSubPatch), an empty function (0x2240F0; the vtable has the first copy, 0x21BDA0 in
    // intersect/worldboarder).
    void copyOfIntersectSubPatch();

    /* 0x50 */ t4Vector cen;
    /* 0x60 */ float rad;
    /* 0x70 */ t4Vector origCen;
};

#endif /* INTERSECT_WORLDSPHERE_H */
