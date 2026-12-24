#include "common.h"
#include "intersect/worldsphere.h"
#include "intersect/tree.h"

bool gIsPointInsideTri(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& point, float tolerance);
bool gIsBoxSphereInt(const t3Vector& bMin, const t3Vector& bMax, const t4Vector& cen, float rad, t4Vector& ipos,
                     t4Vector& inorm, float& param);

// An empty variadic function that nothing calls (a debug print); the file's first function, as it follows the
// previous file's tail inlines. Variadic prologues cannot be matched yet (docs/notes/tricky_differences.md, 50).
INCLUDE_ASM("intersect/worldsphere", func_00223C10);

INCLUDE_ASM("intersect/worldsphere", __12cWorldSphereRC8t4Vectorf);
#ifdef SKIP_ASM
// The box is the sphere's bounds (SSX 3's body).
cWorldSphere::cWorldSphere(const t4Vector& center, float radius)
{
    Precision = kIntPrecision_Low;
    cen = origCen = center;
    rad = radius;
    IsTransformed = 0;
    boxMax.Vector.X = center.Vector.X + radius;
    boxMax.Vector.Y = center.Vector.Y + radius;
    boxMax.Vector.Z = center.Vector.Z + radius;
    boxMax.Vector.W = 1.0f;
    boxMin.Vector.X = center.Vector.X - radius;
    boxMin.Vector.Y = center.Vector.Y - radius;
    boxMin.Vector.Z = center.Vector.Z - radius;
    boxMin.Vector.W = 1.0f;
    boxCenter = center;
}
#endif

INCLUDE_ASM("intersect/worldsphere", Transform__12cWorldSphereRC8t4Matrix);
#ifdef SKIP_ASM
void cWorldSphere::Transform(const t4Matrix& matrix)
{
    cen = matrix * origCen;
    IsTransformed = 1;
}
#endif

INCLUDE_ASM("intersect/worldsphere", UnTransform__12cWorldSphere);
#ifdef SKIP_ASM
void cWorldSphere::UnTransform()
{
    cen = origCen;
    IsTransformed = 0;
}
#endif

INCLUDE_ASM("intersect/worldsphere", IsTriInt__C12cWorldSphereRC8t4VectorT1T1T1R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldSphere::IsTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2,
                            const t4Vector& normal, t4Vector& point, t4Vector& hitNormal, float& param) const
{
    // 96%: retail loads rad before the dot product (after the copy of cen - p0), this loads it after. Tried: the
    // operands swapped, a local for cen - p0 (grows the frame), a local for rad.
    float dist = normal * (cen - p0);
    if (__builtin_fabsf(dist) < rad) {
        point = cen - normal * dist;
        if (gIsPointInsideTri(p0, p1, p2, point, 0.0001f)) {
            hitNormal = normal;
            param = rad - dist;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("intersect/worldsphere", Is2SidedTriInt__C12cWorldSphereRC8t4VectorT1T1T1R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldSphere::Is2SidedTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2,
                                  const t4Vector& normal, t4Vector& point, t4Vector& hitNormal, float& param) const
{
    t4Vector side = normal;
    float dist = side * (cen - p0);
    if (__builtin_fabsf(dist) > rad) {
        return false;
    }
    if (dist < 0.0f) {
        dist = -dist;
        side = -side;
    }
    point = cen - side * dist;
    if (gIsPointInsideTri(p0, p1, p2, point, 0.0001f)) {
        hitNormal = side;
        param = rad - dist;
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("intersect/worldsphere", IsSphTreeInt__C12cWorldSphereP12bxSphereTreeP8t4VectorT2Pf);
#ifdef SKIP_ASM
bool cWorldSphere::IsSphTreeInt(bxSphereTree* tree, t4Vector* point, t4Vector* hitNormal, float* param) const
{
    t4Vector offset;
    bool hit = tree->IsSphereCollision(cen, rad, offset, *point);
    if (hit) {
        *param = ~offset;
        *hitNormal = offset / *param;
    }
    return hit;
}
#endif

INCLUDE_ASM("intersect/worldsphere", IsBoxInt__C12cWorldSphereRC8t3VectorT1P8t4VectorT3Pf);
#ifdef SKIP_ASM
bool cWorldSphere::IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, t4Vector* point, t4Vector* hitNormal,
                            float* param) const
{
    return gIsBoxSphereInt(bMin, bMax, cen, rad, *point, *hitNormal, *param);
}
#endif

INCLUDE_ASM("intersect/worldsphere", GetIdealParam__C12cWorldSphere);
#ifdef SKIP_ASM
float cWorldSphere::GetIdealParam() const
{
    if (Precision != 0) {
        return rad + rad;
    }
    return -1.0f;
}
#endif

// This file's copies of two inline virtual functions of cWorldIntersectType, as functions of their own (as
// intersect/worldboarder has the first): the empty slot 9 and slot 4, which returns false.
INCLUDE_ASM("intersect/worldsphere", func_002240F0__12cWorldSphere);
#ifdef SKIP_ASM
void cWorldSphere::func_002240F0()
{
}
#endif

INCLUDE_ASM("intersect/worldsphere", func_002240F8__12cWorldSphereRC8t4Vectorf);
#ifdef SKIP_ASM
bool cWorldSphere::func_002240F8(const t4Vector& normal, float t)
{
    return false;
}
#endif

INCLUDE_ASM("intersect/worldsphere", func_00224100__FRC8t4Vectorf);
#ifdef SKIP_ASM
// This file's out-of-line copy of operator*(const t4Vector&, float) (math/vector.h), as a function of its own (as
// intersect/tree has it); the calls go to the first copy in the executable (0x1110C0).
t4Vector func_00224100(const t4Vector& a, float scale)
{
    return a * scale;
}
#endif
