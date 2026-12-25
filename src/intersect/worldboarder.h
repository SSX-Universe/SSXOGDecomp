// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef INTERSECT_WORLDBOARDER_H
#define INTERSECT_WORLDBOARDER_H

#include "intersect/worldinttypes.h"

// One of a boarder's collision spheres. Size 0x20.
struct tBoarderSphere {
    tBoarderSphere() {}

    /* 0x00 */ t4Vector Center;
    /* 0x10 */ float Radius;
    /* 0x14 */ int Unknown14[3];
};

// The collision spheres of a boarder (SSX 3's cRiderSphereTree under Tricky's rename; the class has no RTTI, so the
// name is a guess). Size 0x270.
class cBoarderSphereTree {
public:
    cBoarderSphereTree();
    cBoarderSphereTree(const cBoarderSphereTree& other);
    ~cBoarderSphereTree();
    void setSphMask(unsigned int mask) { sphMask = mask; }
    cBoarderSphereTree& operator=(const cBoarderSphereTree& other);
    void init(float size);
    void setBones(t4Matrix* bones);
    void Update();
    void ApplyOffset(const t4Vector& offset);
    void ApplyTransform(const t4Matrix& matrix);
    void GetBoundBox(tBoundBox& box) const; // around every sphere
    void GetMaskBoundBox(t4Vector& min, t4Vector& max) const; // around the active spheres
    bool IsRiderCollision(const cBoarderSphereTree& other, t4Vector& direction, t4Vector& position);
    // Tests against the active spheres; they fill in the overlap and the contact position (SSX 3 names).
    bool IsTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n, t4Vector& overlap,
                        t4Vector& ipos);
    bool IsTriFrontCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n, t4Vector& overlap,
                       t4Vector& ipos);
    bool Is2SidedTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n,
                              t4Vector& overlap, t4Vector& ipos);
    bool IsBoxCollision(const t3Vector& bMin, const t3Vector& bMax, t4Vector& overlap, t4Vector& ipos);
    void Draw() const;

    /* 0x00 */ const t4Matrix* Bones;
    /* 0x10 */ t4Vector boundCen;
    /* 0x20 */ float boundRad;
    /* 0x24 */ unsigned int sphMask; // a bit for each active sphere
    /* 0x28 */ int Count;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ tBoarderSphere Spheres[18];
};

// A boarder's collision spheres as a world intersection shape (RTTI name; SSX 3's cWorldRider in
// intersect/worldrider.cpp, which Tricky's functions follow). Size 0x320 or more. The vtable pointer is at 0x40, the
// members start at 0x50.
class cWorldBoarder : public cWorldIntersectType {
public:
    cWorldBoarder(cBoarderSphereTree* tree, bool isLow); // SSX 3's cWorldRider constructor
    virtual void Transform(const t4Matrix& matrix);
    virtual void UnTransform();
    virtual float GetIdealParam() const;
    virtual bool IsIgnored(const t4Vector& normal, float t);
    virtual bool IsTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                          t4Vector& point, t4Vector& hitNormal, float& param) const;
    virtual bool Is2SidedTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                                t4Vector& point, t4Vector& hitNormal, float& param) const;
    virtual bool IsSphTreeInt(bxSphereTree* tree, t4Vector* point, t4Vector* hitNormal, float* param) const;
    virtual bool IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, t4Vector* point, t4Vector* hitNormal,
                          float* param) const;
    // Slot 9 of the vtables, an empty function (0x21BDA0): the copy of the base's IntersectSubPatch, not a new
    // virtual function.
    void func_0021BDA0();
    // The last slot: cWorldIntersectType has no virtual destructor.
    virtual ~cWorldBoarder();
    void setFrontOnly(int value);
    void setIgnoredNormal(const t4Vector& vector);
    void setUnknown2E0(const t4Vector& vector)
    {
        HasIgnoredNormal = 1;
        IgnoredNormal = vector;
    }
    void setUnknown2F0(int value) { FrontOnly = value; }

    /* 0x50 */ cBoarderSphereTree* st;
    /* 0x54 */ cBoarderSphereTree* origSt;
    /* 0x58 */ char Unknown58[8];
    /* 0x60 */ cBoarderSphereTree localTree;
    /* 0x2D0 */ int HasIgnoredNormal; // descriptive name
    /* 0x2D4 */ char Unknown2D4[0xC];
    /* 0x2E0 */ t4Vector IgnoredNormal; // descriptive name
    /* 0x2F0 */ int FrontOnly;
};

#endif /* INTERSECT_WORLDBOARDER_H */
