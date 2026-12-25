#include "common.h"
#include "bxassert.h"
#include "math/eamath.h"
#include "math/matrix3.h"
#include "math/quat.h"

// SSX Tricky's _Unknown/tu_00250428: tPose and tquat's out-of-line functions and EA::Math's trigonometry. This game's
// file has no static initialiser (Tricky's builds the identity matrices here).

float func_00218240(float x);

#ifdef SKIP_ASM
// The coefficients of the arc sine's polynomial, for fASin and fATan (SSX 3 has the same values). They are in small
// data (0x2C58B8, $gp - 0x3738): retail reads them relative to $gp, which -G8 does for an object of this size only
// when it is placed there.
float D_002C58B8[4] __attribute__((section(".sdata"))) = { 0.167702273f, 0.0676585063f, 0.0520050302f, 0.0549847297f };
#endif

INCLUDE_ASM("_Unknown/tu_00217948", func_00217948__C5tPose);
#ifdef SKIP_ASM
// The rotation as a matrix, moved to the position. It uses g++'s named return value (`return m` in the header): retail
// fills the returned matrix in place. A local returned by value is copied, and the sixteen-element constructor orders
// the code differently (33.7%).
t4Matrix tPose::func_00217948() const return m
{
    float x2 = Q.X + Q.X;
    float y2 = Q.Y + Q.Y;
    float z2 = Q.Z + Q.Z;
    float xx = Q.X * x2;
    float xy = Q.X * y2;
    float xz = Q.X * z2;
    float yy = Q.Y * y2;
    float yz = Q.Y * z2;
    float zz = Q.Z * z2;
    float wx = Q.W * x2;
    float wy = Q.W * y2;
    float wz = Q.W * z2;
    m.Rows[0].Vector.X = 1.0f - yy - zz;
    m.Rows[1].Vector.X = xy - wz;
    m.Rows[2].Vector.X = xz + wy;
    m.Rows[3].Vector.X = P.Vector.X;
    m.Rows[0].Vector.Y = xy + wz;
    m.Rows[1].Vector.Y = 1.0f - xx - zz;
    m.Rows[2].Vector.Y = yz - wx;
    m.Rows[3].Vector.Y = P.Vector.Y;
    m.Rows[0].Vector.Z = xz - wy;
    m.Rows[1].Vector.Z = yz + wx;
    m.Rows[2].Vector.Z = 1.0f - xx - yy;
    m.Rows[3].Vector.Z = P.Vector.Z;
    m.Rows[0].Vector.W = 0.0f;
    m.Rows[1].Vector.W = 0.0f;
    m.Rows[2].Vector.W = 0.0f;
    m.Rows[3].Vector.W = 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00217948", __5tPoseRC8t4Matrix);
#ifdef SKIP_ASM
// The rotation as a quaternion: from the trace when positive, otherwise from the largest diagonal term (SSX 3's
// matrixToQuat, which stands in a function of its own there).
tPose::tPose(const t4Matrix& m)
{
    P.Vector.X = m.Rows[3].Vector.X;
    P.Vector.Y = m.Rows[3].Vector.Y;
    P.Vector.Z = m.Rows[3].Vector.Z;
    P.Vector.W = m.Rows[3].Vector.W;
    float tr = m.Rows[0].Array.M[0] + m.Rows[1].Array.M[1] + m.Rows[2].Array.M[2];
    if (0.0f < tr) {
        float scale = EA::Math::fSqrt(tr + 1.0f);
        Q.W = scale * 0.5f;
        scale = 0.5f / scale;
        Q.X = (m.Rows[1].Array.M[2] - m.Rows[2].Array.M[1]) * scale;
        Q.Y = (m.Rows[2].Array.M[0] - m.Rows[0].Array.M[2]) * scale;
        Q.Z = (m.Rows[0].Array.M[1] - m.Rows[1].Array.M[0]) * scale;
    } else {
        float quat[4];
        int i = 0;
        if (m.Rows[0].Array.M[0] < m.Rows[1].Array.M[1]) {
            i = 1;
        }
        if (m.Rows[i].Array.M[i] < m.Rows[2].Array.M[2]) {
            i = 2;
        }
        int j = (i + 1) % 3;
        int k = (j + 1) % 3;
        float scale = EA::Math::fSqrt(m.Rows[i].Array.M[i] - m.Rows[j].Array.M[j] - m.Rows[k].Array.M[k] + 1.0f);
        quat[i] = scale * 0.5f;
        if (scale != 0.0f) {
            scale = 0.5f / scale;
        }
        quat[3] = (m.Rows[j].Array.M[k] - m.Rows[k].Array.M[j]) * scale;
        quat[j] = (m.Rows[i].Array.M[j] + m.Rows[j].Array.M[i]) * scale;
        quat[k] = (m.Rows[i].Array.M[k] + m.Rows[k].Array.M[i]) * scale;
        Q.X = quat[0];
        Q.Y = quat[1];
        Q.Z = quat[2];
        Q.W = quat[3];
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00217948", rotateto__5tquatRC8t4VectorT1);
#ifdef SKIP_ASM
// Turns it by the shortest rotation that takes the direction from to the direction to.
void tquat::rotateto(const t4Vector& from, const t4Vector& to)
{
    t4Vector axis = from % to;
    float len = ~axis;
    if (len != 0.0f) {
        float limit = 0.99999f;
        axis /= len;
        if (limit < len) {
            len = limit;
        }
        float angle;
        if (from * to < 0.0f) {
            angle = EA::Math::kPi - EA::Math::fASin(len);
        } else {
            angle = EA::Math::fASin(len);
        }
        rotate(axis, angle);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00217948", prerotateto__5tquatRC8t4VectorT1);
#ifdef SKIP_ASM
// The same turn applied on the left.
void tquat::prerotateto(const t4Vector& from, const t4Vector& to)
{
    t4Vector axis = from % to;
    float len = ~axis;
    if (len != 0.0f) {
        float limit = 0.99999f;
        axis /= len;
        if (limit < len) {
            len = limit;
        }
        float angle;
        if (from * to < 0.0f) {
            angle = EA::Math::kPi - EA::Math::fASin(len);
        } else {
            angle = EA::Math::fASin(len);
        }
        prerotate(axis, angle);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00217948", func_00217F58__FRC5tquatT0f);
#ifdef SKIP_ASM
// Spherical interpolation from one quaternion (t = 0) to another (t = 1) along the shorter arc; nearly parallel ones
// fall back to a linear blend. SSX 3's tquat::slerp.
tquat func_00217F58(const tquat& from, const tquat& to, float t)
{
    ASSERT(t >= 0.0f && t <= 1.0f);
    float dot = from.X * to.X + from.Y * to.Y + from.Z * to.Z
        + from.W * to.W;
    tquat target;
    if (dot < 0.0f) {
        target.X = -to.X;
        target.Y = -to.Y;
        target.Z = -to.Z;
        target.W = -to.W;
        dot = -dot;
    } else {
        target.X = to.X;
        target.Y = to.Y;
        target.Z = to.Z;
        target.W = to.W;
    }
    float scaleFrom;
    float scaleTo;
    if (1.0f - dot > 0.001f) {
        float angle = EA::Math::kPi / 2.0f - EA::Math::fASin(dot);
        float sine = func_00218240(angle);
        scaleFrom = func_00218240((1.0f - t) * angle) / sine;
        scaleTo = func_00218240(t * angle) / sine;
    } else {
        scaleFrom = 1.0f - t;
        scaleTo = t;
    }
    tquat result;
    result.X = scaleFrom * from.X + scaleTo * target.X;
    result.Y = scaleFrom * from.Y + scaleTo * target.Y;
    result.Z = scaleFrom * from.Z + scaleTo * target.Z;
    result.W = scaleFrom * from.W + scaleTo * target.W;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00217948", func_00218128__FfPfT1);
#ifdef SKIP_ASM
// The sine and cosine of an angle (SSX 3's EA::Math::fSinCos, which takes references): the quarter-turn reduction of
// func_00218240, then the sine polynomial once. The cosine is sqrt(1 - sine^2), and the quadrant picks which is which
// and their signs.
void func_00218128(float angle, float* sine, float* cosine)
{
    float turns = angle * (2.0f / EA::Math::kPi);
    if (angle < 0.0f) {
        turns -= 0.5f;
    } else {
        turns += 0.5f;
    }
    int quadrant;
    asm("cvt.w.s %0, %0\n\t"
        "mfc1 %1, %0\n\t"
        "cvt.s.w %0, %0"
        : "+f"(turns), "=r"(quadrant));
    angle -= turns * (EA::Math::kPi / 2.0f);
    float x2 = angle * angle;
    float s = x2 * (1.0f / 362880.0f);
    s = (s + -1.0f / 5040.0f) * x2;
    s = (s + 1.0f / 120.0f) * x2;
    s = (s + -1.0f / 6.0f) * x2;
    s = (s + 1.0f) * angle;
    float c = EA::Math::fSqrt(1.0f - s * s);
    switch (quadrant & 3) {
    case 0:
        *sine = s;
        *cosine = c;
        break;
    case 1:
        *sine = c;
        *cosine = -s;
        break;
    case 2:
        *sine = -s;
        *cosine = -c;
        break;
    case 3:
        *sine = -c;
        *cosine = s;
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00217948", func_00218240__Ff);
#ifdef SKIP_ASM
// The sine (SSX 3's EA::Math::fSin). Reduces to the nearest quarter turn, then uses a Taylor polynomial: the cosine's
// for odd quadrants, the sine's for even ones.
float func_00218240(float x)
{
    float turns = x * (2.0f / EA::Math::kPi);
    if (x < 0.0f) {
        turns -= 0.5f;
    } else {
        turns += 0.5f;
    }
    // Truncates in the FPU, keeping both the integer and its float (inline asm in SSX 3 too: the three instructions
    // stand together and reuse the register).
    int quadrant;
    asm("cvt.w.s %0, %0\n\t"
        "mfc1 %1, %0\n\t"
        "cvt.s.w %0, %0"
        : "+f"(turns), "=r"(quadrant));
    x -= turns * (EA::Math::kPi / 2.0f);
    float x2 = x * x;
    float result;
    if (quadrant & 1) {
        result = x2 * (1.0f / 40320.0f);
        result = (result + -1.0f / 720.0f) * x2;
        result = (result + 1.0f / 24.0f) * x2;
        result = (result + -0.5f) * x2;
        result += 1.0f;
    } else {
        result = x2 * (1.0f / 362880.0f);
        result = (result + -1.0f / 5040.0f) * x2;
        result = (result + 1.0f / 120.0f) * x2;
        result = (result + -1.0f / 6.0f) * x2;
        result = result * x + x;
    }
    if (quadrant & 2) {
        result = -result;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00217948", func_00218328__Ff);
#ifdef SKIP_ASM
// The cosine (SSX 3's EA::Math::fCos): func_00218240's reduction, one quadrant on.
float func_00218328(float x)
{
    float turns = x * (2.0f / EA::Math::kPi);
    if (x < 0.0f) {
        turns -= 0.5f;
    } else {
        turns += 0.5f;
    }
    int quadrant;
    asm("cvt.w.s %0, %0\n\t"
        "mfc1 %1, %0\n\t"
        "cvt.s.w %0, %0"
        : "+f"(turns), "=r"(quadrant));
    x -= turns * (EA::Math::kPi / 2.0f);
    float x2 = x * x;
    float result;
    if (quadrant & 1) {
        result = x2 * (1.0f / 362880.0f);
        result = (result + -1.0f / 5040.0f) * x2;
        result = (result + 1.0f / 120.0f) * x2;
        result = (result + -1.0f / 6.0f) * x2;
        result = result * x + x;
    } else {
        result = x2 * (1.0f / 40320.0f);
        result = (result + -1.0f / 720.0f) * x2;
        result = (result + 1.0f / 24.0f) * x2;
        result = (result + -0.5f) * x2;
        result += 1.0f;
    }
    if ((quadrant + 1) & 2) {
        result = -result;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00217948", fASin__Q22EA4Mathf);
#ifdef SKIP_ASM
// SSX 3's name and body: beyond 1/sqrt(2) in magnitude it works from sqrt(1 - x*x) and measures from a quarter turn.
float EA::Math::fASin(float x)
{
    if (x < -0.70710677f) {
        float c0 = D_002C58B8[0];
        float c1 = D_002C58B8[1];
        float c2 = D_002C58B8[2];
        float c3 = D_002C58B8[3];
        float t = 1.0f - x * x;
        x = fSqrt(t);
        return x * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f) + -kPi / 2.0f;
    }
    if (x > 0.70710677f) {
        float c0 = D_002C58B8[0];
        float c1 = D_002C58B8[1];
        float c2 = D_002C58B8[2];
        float c3 = D_002C58B8[3];
        float t = 1.0f - x * x;
        x = fSqrt(t);
        return kPi / 2.0f - x * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f);
    }
    float c0 = D_002C58B8[0];
    float c1 = D_002C58B8[1];
    float c2 = D_002C58B8[2];
    float c3 = D_002C58B8[3];
    float t = x * x;
    return t * (c0 + t * (c1 + t * (c2 + t * c3))) * x + x;
}
#endif

INCLUDE_ASM("_Unknown/tu_00217948", fATan__Q22EA4Mathf);
#ifdef SKIP_ASM
// SSX 3's name and body: the arc sine of x / sqrt(1 + x*x). Beyond 1 in magnitude it works from the complement,
// 1 / sqrt(1 + x*x), and measures from a quarter turn.
float EA::Math::fATan(float x)
{
    if (x < -1.0f) {
        float c0 = D_002C58B8[0];
        float c1 = D_002C58B8[1];
        float c2 = D_002C58B8[2];
        float c3 = D_002C58B8[3];
        float t = 1.0f / (x * x + 1.0f);
        x = fSqrt(t);
        return x * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f) + -kPi / 2.0f;
    }
    if (x > 1.0f) {
        float c0 = D_002C58B8[0];
        float c1 = D_002C58B8[1];
        float c2 = D_002C58B8[2];
        float c3 = D_002C58B8[3];
        float t = 1.0f / (x * x + 1.0f);
        x = fSqrt(t);
        return kPi / 2.0f - x * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f);
    }
    float c0 = D_002C58B8[0];
    float c1 = D_002C58B8[1];
    float c2 = D_002C58B8[2];
    float c3 = D_002C58B8[3];
    float x2 = x * x;
    float t = x2 / (x2 + 1.0f);
    float root = fSqrt(t);
    float result = root * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f);
    if (x < 0.0f) {
        result = -result;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00217948", func_00218640__FRC5tquatT0);
#ifdef SKIP_ASM
// The product a * b, the same code as func_0012F0F8 (this file's copy of the inline; calls go to that one).
tquat func_00218640(const tquat& a, const tquat& b)
{
    tquat result(a.W * b.W - a.X * b.X - a.Y * b.Y - a.Z * b.Z,
                 a.W * b.X + a.X * b.W + a.Y * b.Z - a.Z * b.Y,
                 a.W * b.Y + a.Y * b.W + a.Z * b.X - a.X * b.Z,
                 a.W * b.Z + a.Z * b.W + a.X * b.Y - a.Y * b.X);
    return result;
}
#endif
