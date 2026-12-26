#include "common.h"
#include "intersect/worldline.h"
#include "math/eamath.h"
#include "math/matrix3.h"
#include "bxassert.h"

bool gIsPointInsideTri(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& point, float tolerance);

INCLUDE_ASM("intersect/worldline", __10cWorldLineRC8t4VectorT1f13tIntPrecision);
#ifdef SKIP_ASM
// The box is the segment's bounds (SSX 3's body).
cWorldLine::cWorldLine(const t4Vector& start, const t4Vector& end, float ideal, tIntPrecision precision)
{
    Precision = precision;
    p0 = origP0 = start;
    dp = origDp = end - start;
    idealParam = ideal;
    IsTransformed = 0;
    boxMax.Vector.X = end.Vector.X < start.Vector.X ? start.Vector.X : end.Vector.X;
    boxMax.Vector.Y = end.Vector.Y < start.Vector.Y ? start.Vector.Y : end.Vector.Y;
    boxMax.Vector.Z = end.Vector.Z < start.Vector.Z ? start.Vector.Z : end.Vector.Z;
    boxMax.Vector.W = 1.0f;
    boxMin.Vector.X = start.Vector.X < end.Vector.X ? start.Vector.X : end.Vector.X;
    boxMin.Vector.Y = start.Vector.Y < end.Vector.Y ? start.Vector.Y : end.Vector.Y;
    boxMin.Vector.Z = start.Vector.Z < end.Vector.Z ? start.Vector.Z : end.Vector.Z;
    boxMin.Vector.W = 1.0f;
    boxCenter = (boxMin + boxMax) / 2.0f;
}
#endif

INCLUDE_ASM("intersect/worldline", Transform__10cWorldLineRC8t4Matrix);
#ifdef SKIP_ASM
// Moves the test into another space, an instance's own.
void cWorldLine::Transform(const t4Matrix& matrix)
{
    p0 = matrix * origP0;
    dp = matrix * origDp;
    IsTransformed = 1;
}
#endif

INCLUDE_ASM("intersect/worldline", UnTransform__10cWorldLine);
#ifdef SKIP_ASM
// Goes back to the space of the course.
void cWorldLine::UnTransform()
{
    p0 = origP0;
    dp = origDp;
    IsTransformed = 0;
}
#endif

INCLUDE_ASM("intersect/worldline", IsTriInt__C10cWorldLineRC8t4VectorT1T1T1R8t4VectorT5Rf);
#ifdef SKIP_ASM
// Where the segment goes through a triangle, from either side. param is how far along the segment, 0 to 1.
bool cWorldLine::IsTriInt(const t4Vector& v0, const t4Vector& v1, const t4Vector& v2,
                          const t4Vector& normal, t4Vector& point, t4Vector& hitNormal, float& param) const
{
    float approach = dp * normal;
    if (EA::Math::fAbs(approach) < 1.0e-10f) {
        return false;
    }
    param = ((v0 - p0) * normal) / approach;
    if (param < 0.0f || param > 1.0f) {
        return false;
    }
    point = p0 + dp * param;
    hitNormal = normal;
    return gIsPointInsideTri(v0, v1, v2, point, 0.0001f);
}
#endif

INCLUDE_ASM("intersect/worldline", Is2SidedTriInt__C10cWorldLineRC8t4VectorT1T1T1R8t4VectorT5Rf);
#ifdef SKIP_ASM
// The same, with the normal turned to point the way the segment goes.
bool cWorldLine::Is2SidedTriInt(const t4Vector& v0, const t4Vector& v1, const t4Vector& v2,
                                const t4Vector& normal, t4Vector& point, t4Vector& hitNormal, float& param) const
{
    if (dp * normal < 0.0f) {
        return IsTriInt(v0, v1, v2, -normal, point, hitNormal, param);
    }
    return IsTriInt(v0, v1, v2, normal, point, hitNormal, param);
}
#endif

INCLUDE_ASM("intersect/worldline", IsSphTreeInt__C10cWorldLineP12bxSphereTreeP8t4VectorT2Pf);
#ifdef SKIP_ASM
// A line never hits a tree of spheres.
bool cWorldLine::IsSphTreeInt(bxSphereTree* tree, t4Vector* point, t4Vector* hitNormal, float* param) const
{
    return false;
}
#endif

INCLUDE_ASM("intersect/worldline", IsBoxInt__C10cWorldLineRC8t3VectorT1P8t4VectorT3Pf);
#ifdef SKIP_ASM
// 98%: retail sets the guard of the static table one instruction later (after the first normal is built); the rest
// is the same. Tried: the table const and not const.
// Slab test of the segment against the box, on one axis after another (SSX 3 names).
bool cWorldLine::IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, t4Vector* point, t4Vector* hitNormal,
                          float* param) const
{
    const float* pMin = &bMin.Vector.X;
    const float* pMax = &bMax.Vector.X;
    const float* pdp = &dp.Vector.X;
    const float* pp0 = &p0.Vector.X;
    int nmin = -1;
    int nmax = -1;
    float tmin = -1.0f;
    float tmax = 2.0f;
    for (int i = 0; i < 3; i++, pMin++, pMax++, pdp++, pp0++) {
        if (EA::Math::fAbs(*pdp) > 1.0e-10f) {
            float t0 = (*pMin - *pp0) / *pdp;
            float t1 = (*pMax - *pp0) / *pdp;
            int m = i * 2;
            if (t1 < t0) {
                float t = t0;
                m++;
                t0 = t1;
                t1 = t;
            }
            if (t0 > tmin) {
                tmin = t0;
                nmin = m;
            }
            if (t1 < tmax) {
                tmax = t1;
                nmax = m ^ 1;
            }
            if (tmin > tmax) {
                return false;
            }
            if (tmax < 0.0f) {
                return false;
            }
            if (tmin > 1.0f) {
                return false;
            }
        }
    }
    // Built on the first call here (Tricky's table is constant data).
    static const t4Vector norms[6] = {
        t4Vector(-1.0f, 0.0f, 0.0f, 0.0f), t4Vector(1.0f, 0.0f, 0.0f, 0.0f), t4Vector(0.0f, -1.0f, 0.0f, 0.0f),
        t4Vector(0.0f, 1.0f, 0.0f, 0.0f),  t4Vector(0.0f, 0.0f, -1.0f, 0.0f), t4Vector(0.0f, 0.0f, 1.0f, 0.0f),
    };
    if (tmin >= 0.0f &&
        (tmax > 1.0f || EA::Math::fAbs(tmax - idealParam) < EA::Math::fAbs(tmin - idealParam))) {
        *hitNormal = norms[nmin];
        *point = p0 + tmin * dp;
        *param = tmin;
        return true;
    }
    if (tmax < 1.0f) {
        *hitNormal = norms[nmax];
        *point = p0 + tmax * dp;
        *param = tmax;
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("intersect/worldline", IntersectSubPatch__C10cWorldLinePC12tPatchRecordffR8t4VectorT4Rf);
#ifdef SKIP_ASM
// Component k of the four rows (SSX 3's helper).
static inline t4Vector SubPatchColumn(const t4Matrix& rows, int k)
{
    return t4Vector(rows.Rows[0].elements()[k], rows.Rows[1].elements()[k], rows.Rows[2].elements()[k], rows.Rows[3].elements()[k]);
}

// Refines (u, v) by four Newton steps on the patch towards the line. Each step solves [dP/du dP/dv -dp] * delta =
// p0 - P(u, v); if u or v leaves [0, 1] it returns without a hit, else it writes P(u, v) and the surface normal.
// The line parameter isn't kept (SSX 3's body; Tricky's takes u and v by value).
void cWorldLine::IntersectSubPatch(const tPatchRecord* patch, float u, float v, t4Vector& point, t4Vector& normal,
                                   float& t) const
{
    const t4Matrix& mat0 = patch->m_fBm0;
    ASSERT((reinterpret_cast<int>(&mat0) & 0xF) == 0);
    const t4Matrix& mat1 = patch->m_fBm1;
    ASSERT((reinterpret_cast<int>(&mat1) & 0xF) == 0);
    const t4Matrix& mat2 = patch->m_fBm2;
    ASSERT((reinterpret_cast<int>(&mat2) & 0xF) == 0);
    const t4Matrix& mat3 = patch->m_fBm3;
    ASSERT((reinterpret_cast<int>(&mat3) & 0xF) == 0);
    t4Vector surface;
    t4Matrix rows;
    t4Vector vPowers;
    vPowers.Vector.W = 1.0f;
    vPowers.Vector.Z = v;
    vPowers.Vector.Y = v * v;
    vPowers.Vector.X = v * v * v;
    t4Vector uPowers;
    uPowers.Vector.W = 1.0f;
    uPowers.Vector.Z = u;
    uPowers.Vector.Y = u * u;
    uPowers.Vector.X = u * u * u;
    rows.Rows[0] = mat0 * uPowers;
    rows.Rows[1] = mat1 * uPowers;
    rows.Rows[2] = mat2 * uPowers;
    rows.Rows[3] = mat3 * uPowers;
    surface.Vector.X = SubPatchColumn(rows, 0) * vPowers;
    surface.Vector.Y = SubPatchColumn(rows, 1) * vPowers;
    surface.Vector.Z = SubPatchColumn(rows, 2) * vPowers;
    surface.Vector.W = 1.0f;
    t4Vector vSlope;
    vSlope.Vector.W = 0.0f;
    vSlope.Vector.Z = 1.0f;
    vSlope.Vector.Y = 2.0f * v;
    vSlope.Vector.X = 3.0f * v * v;
    t4Vector uSlope;
    uSlope.Vector.W = 0.0f;
    uSlope.Vector.Z = 1.0f;
    uSlope.Vector.Y = 2.0f * u;
    uSlope.Vector.X = 3.0f * u * u;
    float dvx = vSlope * SubPatchColumn(rows, 0);
    float dvy = vSlope * SubPatchColumn(rows, 1);
    float dvz = vSlope * SubPatchColumn(rows, 2);
    rows.Rows[0] = mat0 * uSlope;
    rows.Rows[1] = mat1 * uSlope;
    rows.Rows[2] = mat2 * uSlope;
    rows.Rows[3] = mat3 * uSlope;
    float dux = vPowers * SubPatchColumn(rows, 0);
    float duy = vPowers * SubPatchColumn(rows, 1);
    float duz = vPowers * SubPatchColumn(rows, 2);
    for (int i = 0; i < 4; i++) {
        t3Vector offset = asVector3(p0 - surface);
        t3Matrix jacobian(dux, dvx, -dp.Vector.X, duy, dvy, -dp.Vector.Y, duz, dvz,
                          -dp.Vector.Z);
        t3Vector delta = jacobian.invert() * offset;
        u += delta.Vector.X;
        v += delta.Vector.Y;
        if (u < 0.0f || 1.0f < u || v < 0.0f || 1.0f < v) {
            return;
        }
        vPowers.Vector.W = 1.0f;
        vPowers.Vector.Z = v;
        vPowers.Vector.Y = v * v;
        vPowers.Vector.X = v * v * v;
        uPowers.Vector.W = 1.0f;
        uPowers.Vector.Z = u;
        uPowers.Vector.Y = u * u;
        uPowers.Vector.X = u * u * u;
        rows.Rows[0] = mat0 * uPowers;
        rows.Rows[1] = mat1 * uPowers;
        rows.Rows[2] = mat2 * uPowers;
        rows.Rows[3] = mat3 * uPowers;
        surface.Vector.X = SubPatchColumn(rows, 0) * vPowers;
        surface.Vector.Y = SubPatchColumn(rows, 1) * vPowers;
        surface.Vector.Z = SubPatchColumn(rows, 2) * vPowers;
        surface.Vector.W = 1.0f;
        vSlope.Vector.W = 0.0f;
        vSlope.Vector.Z = 1.0f;
        vSlope.Vector.Y = 2.0f * v;
        vSlope.Vector.X = 3.0f * v * v;
        uSlope.Vector.W = 0.0f;
        uSlope.Vector.Z = 1.0f;
        uSlope.Vector.Y = 2.0f * u;
        uSlope.Vector.X = 3.0f * u * u;
        dvx = vSlope * SubPatchColumn(rows, 0);
        dvy = vSlope * SubPatchColumn(rows, 1);
        dvz = vSlope * SubPatchColumn(rows, 2);
        rows.Rows[0] = mat0 * uSlope;
        rows.Rows[1] = mat1 * uSlope;
        rows.Rows[2] = mat2 * uSlope;
        rows.Rows[3] = mat3 * uSlope;
        dux = vPowers * SubPatchColumn(rows, 0);
        duy = vPowers * SubPatchColumn(rows, 1);
        duz = vPowers * SubPatchColumn(rows, 2);
    }
    t4Vector du(dux, duy, duz, 0.0f);
    t4Vector dv(dvx, dvy, dvz, 0.0f);
    t4Vector hitNormal = !(dv % du);
    point = surface;
    normal = hitNormal;
}
#endif

// The file's tail: its copies of three inline functions.
INCLUDE_ASM("intersect/worldline", GetIdealParam__C10cWorldLine);
#ifdef SKIP_ASM
// The place on the segment that the hit should be closest to: 0 for the start, 1 for the end; negative for any hit.
float cWorldLine::GetIdealParam() const
{
    return idealParam;
}
#endif

INCLUDE_ASM("intersect/worldline", IsIgnored__19cWorldIntersectTypeRC8t4Vectorf);
#ifdef SKIP_ASM
// cWorldIntersectType's slot 4. The first copy in the executable is in
// this file; cWorldLine, cWorldSphere and cWorldSphTree have it in their vtables.
bool cWorldIntersectType::IsIgnored(const t4Vector& normal, float t)
{
    return false;
}
#endif

INCLUDE_ASM("intersect/worldline", worldLineScaleVector__FRC8t4Vectorf);
#ifdef SKIP_ASM
// This file's out-of-line copy of operator*(const t4Vector&, float) (math/vector.h), as a function of its own (as
// intersect/tree has it); the calls go to the first copy in the executable (0x1110C0).
t4Vector worldLineScaleVector(const t4Vector& a, float scale)
{
    return a * scale;
}
#endif
