// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef MATH_VECTOR_H
#define MATH_VECTOR_H

// EA's small vector types, declared as far as decompiled code needs them. The layout and the Vector.X/Y/Z
// member names follow the SSX 3 decomp's vector.h (PSP names): the components sit in a base without a
// constructor (t3vect, t4vect) and the vector class derives from it.

#include "math/eamath.h"

// The components of a t3Vector. Size 0xC.
struct t3vect {
    union {
        /* 0x0 */ struct {
            float X;
            float Y;
            float Z;
        } Vector;
        /* 0x0 */ struct {
            float M[3];
        } Array;
    };

    float operator*(const t3vect& v) const; // the dot product, a real call in retail (0x00137140)
    t3vect operator/(float scale) const;    // also a real call (0x00137108)
    inline float operator~() const;         // the length (t3vect::operator~ in the PSP build)
};

struct t4Vector;
struct t4Matrix;

struct t3Vector : t3vect {
    t3Vector() {}
    // This game (SSX 2000) copies one member by member where it returns one by value (cRigidBody::setL in line in
    // cRollerNode::update), so the copy constructor is the programmer's, as the assignment is.
    t3Vector(const t3Vector& v)
    {
        float* o = &Vector.X;
        o[0] = v.Vector.X;
        o[1] = v.Vector.Y;
        o[2] = v.Vector.Z;
    }
    // The three vector constructors below write through a float pointer, as t4Vector(x, y, z, w) does: only so do
    // the functions that need it match (the stores don't hold back retail's loads of ints and pointers).
    t3Vector(float ix, float iy, float iz)
    {
        float* o = &Vector.X;
        o[0] = ix;
        o[1] = iy;
        o[2] = iz;
    }
    // The copy goes through plain floats, not the Vector members: retail schedules these loads and stores as
    // independent of the int members copied around them (bxSphereTree::operator=), which GCC only does for
    // accesses that are not structure members.
    t3Vector& operator=(const t3Vector& v)
    {
        float* d = reinterpret_cast<float*>(this);
        const float* s = reinterpret_cast<const float*>(&v);
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        return *this;
    }
    t3Vector& operator=(const t3vect& v) // in the PSP build too
    {
        Vector.X = v.Vector.X;
        Vector.Y = v.Vector.Y;
        Vector.Z = v.Vector.Z;
        return *this;
    }
    // Takes x, y and z from a four-component vector (as in SSX 3).
    inline t3Vector& operator=(const t4Vector& v);
    // Dot product (defined out of line in render/lightman).
    float operator*(const t3Vector& v) const;
    // Every component divided by scale, as multiplied by its reciprocal (defined out of line in render/lightman).
    t3Vector operator/(float scale) const;
    // The operators below are SSX 3's.
    t3Vector operator+(const t3Vector& v) const
    {
        return t3Vector(Vector.X + v.Vector.X, Vector.Y + v.Vector.Y, Vector.Z + v.Vector.Z);
    }
    t3Vector operator-(const t3Vector& v) const
    {
        return t3Vector(Vector.X - v.Vector.X, Vector.Y - v.Vector.Y, Vector.Z - v.Vector.Z);
    }
    t3Vector operator-() const { return t3Vector(-Vector.X, -Vector.Y, -Vector.Z); }
    t3Vector operator*(float scale) const { return t3Vector(Vector.X * scale, Vector.Y * scale, Vector.Z * scale); }
    t3Vector& operator*=(float scale)
    {
        Vector.X *= scale;
        Vector.Y *= scale;
        Vector.Z *= scale;
        return *this;
    }
    t3Vector& operator+=(const t3Vector& v)
    {
        Vector.X += v.Vector.X;
        Vector.Y += v.Vector.Y;
        Vector.Z += v.Vector.Z;
        return *this;
    }
    t3Vector& operator-=(const t3Vector& v)
    {
        Vector.X -= v.Vector.X;
        Vector.Y -= v.Vector.Y;
        Vector.Z -= v.Vector.Z;
        return *this;
    }
    // The cross product (t3vect::operator% in the PSP build).
    t3Vector operator%(const t3Vector& v) const
    {
        return t3Vector(Vector.Y * v.Vector.Z - Vector.Z * v.Vector.Y, Vector.Z * v.Vector.X - Vector.X * v.Vector.Z,
                        Vector.X * v.Vector.Y - Vector.Y * v.Vector.X);
    }
};

inline float t3vect::operator~() const { return EA::Math::fSqrt(*this * *this); }

// A 128-bit EE quadword (lq/sq).
typedef int tQuadWord __attribute__((mode(TI)));

// The components of a t4Vector. Size 0x10, 16-byte aligned (the PS2 build copies it with lq/sq).
struct __attribute__((aligned(16))) t4vect {
    union {
        /* 0x0 */ struct {
            float X;
            float Y;
            float Z;
            float W;
        } Vector;
        /* 0x0 */ struct {
            float M[4];
        } Array;
        /* 0x0 */ tQuadWord Quad;
    };

    // A store through this float reference can't alias a pointer, so GCC keeps the vector's address in a register
    // across it, as retail does in cPS2GraphicsMan::SetView(float, float, float, const t4Vector&).
    float& operator[](int index) { return Array.M[index]; }

    // The components, with the same effect (named x(), y(), z() and w() in the PSP build).
    float& x() { return Vector.X; }
    float& y() { return Vector.Y; }
    float& z() { return Vector.Z; }
    float& w() { return Vector.W; }
    const float& x() const { return Vector.X; }
    const float& y() const { return Vector.Y; }
    const float& z() const { return Vector.Z; }
    const float& w() const { return Vector.W; }

    // The 16 bytes of another vector, by one lq and one sq (descriptive name). In this game (SSX 2000) the pair is
    // opaque to the compiler, as inline asm is: retail stores a vector and loads it back from the same place for the
    // next copy (cPath::intersectPath), never has the sq in a branch's delay slot (cPath::getPathPos), and gives the
    // pair a register of its own next to the VU0 operators' scratch register. With `Quad = v.Quad`, which is what
    // Tricky's source has here, none of the three comes out.
    // The source is an offsettable operand ("o"), like the operators': retail never reads a global vector with
    // lq %lo(symbol), it builds the address in a register first (cFE3DBoardObject, cFE3DCharCustScreen::onInput).
    void copyQuad(const t4vect& v)
    {
        int scratch;
        asm("lq %1, %2\n"
            "sq %1, %0"
            : "=m"(*this), "=&r"(scratch)
            : "o"(v));
    }

    // Retail copies a vector with one lq and one sq.
    t4vect& operator=(const t4vect& v)
    {
        copyQuad(v);
        return *this;
    }
};

struct __attribute__((aligned(16))) t4Vector : t4vect {
    t4Vector(); // defined after tPose
    // Retail also copies one with a single lq/sq when it returns one by value.
    t4Vector(const t4Vector& v)
    {
        copyQuad(v);
    }
    // A row of a t4Matrix as a vector.
    t4Vector(const t4vect& v)
    {
        copyQuad(v);
    }
    t4Vector(const t3Vector& v, float w_)
    {
        float* o = &Vector.X;
        o[0] = v.Vector.X;
        o[1] = v.Vector.Y;
        o[2] = v.Vector.Z;
        o[3] = w_;
    }
    // Written through a float pointer, not the members: four functions match only so (the stores of a vector made
    // this way don't hold back retail's loads of ints and pointers, as stores through the union's members would).
    t4Vector(float x_, float y_, float z_, float w_)
    {
        float* v = &Vector.X;
        v[0] = x_;
        v[1] = y_;
        v[2] = z_;
        v[3] = w_;
    }
};

// A quaternion, real part first (PSP name). Its product, setter and prerotateto are real functions in retail; the
// product and the setter have more copies (0x1230F0 and 0x1231C0 in ai/boarder, 0x149F08), as inline functions get.
// The functions that make a quaternion or use a t4Matrix are in math/quat.h.
struct tquat {
    tquat();
    tquat(float w, float x, float y, float z)
    {
        W = w;
        X = x;
        Y = y;
        Z = z;
    }
    tquat& func_0010C120(float w, float x, float y, float z); // sets the four, out of line
    tquat& set(float w, float x, float y, float z); // the same (ai/boarder)
    tquat& setComponents(float w, float x, float y, float z); // the same (ai/boarderground)
    tquat& func_00141760(float w, float x, float y, float z); // the same (ai/motion/railslidemotion)
    tquat& operator=(const tquat& q)
    {
        X = q.X;
        Y = q.Y;
        Z = q.Z;
        W = q.W;
        return *this;
    }
    // Its rate of change under an angular velocity (PSP name).
    inline tquat deriv(const t4Vector& angVel) const;
    inline tquat operator*(float scale) const;
    // PSP name.
    tquat& operator+=(const tquat& q)
    {
        W += q.W;
        X += q.X;
        Y += q.Y;
        Z += q.Z;
        return *this;
    }
    inline tquat& operator*=(const tquat& q); // in line in cSpinControl::loseFocus
    // Scales it to unit length, or makes it no rotation when it is all zero (PSP name).
    inline void normalize();
    inline void rotate(const t4Vector& axis, float angle); // turns it by an angle about a unit axis (PSP name)
    // Turns it by the turn from one vector to the other (PSP name).
    void prerotateto(const t4Vector& from, const t4Vector& to);
    void rotateto(const t4Vector& from, const t4Vector& to); // 0x00250728 (PSP name)
    inline void prerotate(const t4Vector& axis, float angle); // PSP name
    inline t3Vector xform(const t3Vector& v) const; // a vector rotated by it (PSP name)
    inline t4Vector xform(const t4Vector& v) const; // the same with w = 0 (SSX 3's)
    inline t4Vector invxform(const t4Vector& v) const; // PSP name; the inverse rotation
    inline tquat invert() const; // PSP name
    inline void getAngleAxis(float& angle, t4Vector& axis) const; // PSP name
    // The rotation as a matrix, moved to offset (SSX 3's tquat::matrix and tPose::matrix).
    inline void matrix(t4Matrix& m, const t4Vector& offset) const;
    inline void matrix(t4Matrix& m) const;

    // Descriptive name: the three imaginary parts as a vector. The members are plain floats, not a t3Vector: stores
    // through that one's union keep later loads below them, and retail has them above (cSpinControl::loseFocus).
    const t3Vector& imaginary() const { return reinterpret_cast<const t3Vector&>(X); }

    /* 0x0 */ float W;
    /* 0x4 */ float X;
    /* 0x8 */ float Y;
    /* 0xC */ float Z;
};

// A position and a rotation (SSX 3 name).
struct tPose {
    tPose() {}
    tPose(const t4Matrix& m); // 0x002504F0
    tPose(const t4Vector& p, const tquat& q) : Q(q) { P = p; }
    t4Matrix toMatrix() const; // as a matrix

    /* 0x00 */ t4Vector P;
    /* 0x10 */ tquat Q;
};

// The empty constructors come after tPose on purpose. GCC keeps an inline function's code as it is where it's defined,
// so tPose() has real calls to these two, while everything below has them in line. Retail shows that order in two places:
// cRigidBody's constructor (0x1537D0) calls both for Pose but has those of its other vectors in line, and func_0010DAD8
// calls both for its tPose.
inline t4Vector::t4Vector() {}
inline tquat::tquat() {}

// The x, y and z of a vector, in place (descriptive name). Retail reads them one by one through a kept address; our
// compiler does that when an inline function returns the reference, but not with a cast in place.
inline const t3Vector& asVector3(const t4Vector& v) { return reinterpret_cast<const t3Vector&>(v); }

inline t3Vector& t3Vector::operator=(const t4Vector& v)
{
    float* o = &Vector.X;
    o[0] = v.Vector.X;
    o[1] = v.Vector.Y;
    o[2] = v.Vector.Z;
    return *this;
}

inline t4Vector operator*(const t4Vector& a, float scale);
// Every component times scale. In Tricky this is defined here, before the operator it uses, so that GCC keeps a real
// call to that one (Tricky has an out-of-line copy of operator*(const t4Vector&, float) in 34 units). This game
// (SSX 2000) has no such copies and the product in line both ways (path/basepath), so here it is defined after
// operator*(const t4Vector&, float), below.

// The vector reversed. Defined before the operator it uses, so GCC keeps a real call to that one: about fifteen units
// of this game do have an out-of-line copy of operator*(const t4Vector&, float) (the first at 0x1110C0), called with
// -1.0f (cBoarderSphereTree::Is2SidedTriCollision).
inline t4Vector operator-(const t4Vector& a) { return a * -1.0f; }

// EA's VU0 vector operators, inline asm in the original (the bodies are SSX 3's). Retail writes the result of the
// compound forms straight back to the left operand and the result of the others to a temporary. SSX 3's have a
// "memory" clobber; in Tricky GCC moves loads and stores across +, -, *, / and +=, -=, *= (cFE3DWidget's slot 8,
// func_00236530, cPS2GraphicsMan::DrawSprite, func_00257988, cMeshAnimNode::update), so those have none.
inline t4Vector operator+(const t4Vector& a, const t4Vector& b)
{
    t4Vector result;
    asm("lqc2 $vf3, %1\n"
        "lqc2 $vf4, %2\n"
        "vadd.xyzw $vf5, $vf3, $vf4\n"
        "sqc2 $vf5, %0"
        : "=m"(result)
        : "o"(a), "o"(b));
    return result;
}

inline t4Vector operator-(const t4Vector& a, const t4Vector& b)
{
    t4Vector result;
    asm("lqc2 $vf3, %1\n"
        "lqc2 $vf4, %2\n"
        "vsub.xyzw $vf5, $vf3, $vf4\n"
        "sqc2 $vf5, %0"
        : "=m"(result)
        : "o"(a), "o"(b));
    return result;
}

inline t4Vector& operator+=(t4Vector& a, const t4Vector& b)
{
    asm("lqc2 $vf3, %1\n"
        "lqc2 $vf4, %2\n"
        "vadd.xyzw $vf5, $vf3, $vf4\n"
        "sqc2 $vf5, %0"
        : "=m"(a)
        : "o"(a), "o"(b));
    return a;
}

inline t4Vector& operator-=(t4Vector& a, const t4Vector& b)
{
    asm("lqc2 $vf3, %1\n"
        "lqc2 $vf4, %2\n"
        "vsub.xyzw $vf5, $vf3, $vf4\n"
        "sqc2 $vf5, %0"
        : "=m"(a)
        : "o"(a), "o"(b));
    return a;
}

inline t4Vector& operator*=(t4Vector& a, float scale)
{
    int bits;
    asm("mfc1 %1, %3\n"
        "lqc2 $vf4, %2\n"
        "qmtc2.ni %1, $vf3\n"
        "vmulx.xyzw $vf5, $vf4, $vf3x\n"
        "sqc2 $vf5, %0"
        : "=m"(a), "=&r"(bits)
        : "o"(a), "f"(scale));
    return a;
}

inline t4Vector operator*(const t4Vector& a, float scale)
{
    t4Vector result;
    int bits;
    asm("mfc1 %1, %3\n"
        "lqc2 $vf4, %2\n"
        "qmtc2.ni %1, $vf3\n"
        "vmulx.xyzw $vf5, $vf4, $vf3x\n"
        "sqc2 $vf5, %0"
        : "=m"(result), "=&r"(bits)
        : "o"(a), "f"(scale));
    return result;
}

inline t4Vector operator*(float scale, const t4Vector& a) { return a * scale; }

inline t4Vector operator/(const t4Vector& a, float divisor)
{
    t4Vector result;
    int bits;
    asm("mfc1 %1, %3\n"
        "qmtc2.ni %1, $vf3\n"
        "vdiv Q, $vf0w, $vf3x\n"
        "lqc2 $vf4, %2\n"
        "vwaitq\n"
        "vmulq.xyzw $vf4, $vf4, Q\n"
        "sqc2 $vf4, %0"
        : "=m"(result), "=&r"(bits)
        : "o"(a), "f"(divisor));
    return result;
}

// Unlike operator/, this puts the quotient in vf5.
inline t4Vector& operator/=(t4Vector& a, float divisor)
{
    int bits;
    asm("mfc1 %1, %3\n"
        "qmtc2.ni %1, $vf3\n"
        "vdiv Q, $vf0w, $vf3x\n"
        "lqc2 $vf4, %2\n"
        "vwaitq\n"
        "vmulq.xyzw $vf5, $vf4, Q\n"
        "sqc2 $vf5, %0"
        : "=m"(a), "=&r"(bits)
        : "o"(a), "f"(divisor)
        : "memory");
    return a;
}

// The dot product of all four components (t4vect::operator* in the PSP build).
inline float operator*(const t4Vector& a, const t4Vector& b)
{
    float result;
    int bits;
    asm("lqc2 $vf3, %2\n"
        "lqc2 $vf5, %3\n"
        "vaddw.x $vf6, $vf0, $vf0w\n"
        "vmul.xyzw $vf4, $vf3, $vf5\n"
        "vadday.x ACC, $vf4, $vf4y\n"
        "vmaddaz.x ACC, $vf6, $vf4z\n"
        "vmaddw.x $vf4, $vf6, $vf4w\n"
        "qmfc2.ni %1, $vf4\n"
        "mtc1 %1, %0"
        : "=f"(result), "=r"(bits)
        : "o"(a), "o"(b));
    return result;
}

// The cross product of x, y and z, with w set to 0 (SSX 3's; t4vect::operator% in the PSP build). All 69 of Tricky's copies
// have these six instructions.
inline t4Vector operator%(const t4Vector& a, const t4Vector& b)
{
    t4Vector result;
    asm("lqc2 $vf4, %1\n"
        "lqc2 $vf5, %2\n"
        "vopmula.xyz ACC, $vf4, $vf5\n"
        "vopmsub.xyz $vf6, $vf5, $vf4\n"
        "vsub.w $vf6, $vf6, $vf6\n"
        "sqc2 $vf6, %0"
        : "=m"(result)
        : "o"(a), "o"(b));
    return result;
}

// The length, not a bitwise complement (t4vect::operator~ in the PSP build). The nop after cfc2 is in all of Tricky's
// copies; SSX 3's have none.
inline float operator~(const t4Vector& a)
{
    float result;
    int bits;
    asm("lqc2 $vf3, %2\n"
        "vaddw.x $vf6, $vf0, $vf0w\n"
        "vmul.xyzw $vf4, $vf3, $vf3\n"
        "vadday.x ACC, $vf4, $vf4y\n"
        "vmaddaz.x ACC, $vf6, $vf4z\n"
        "vmaddw.x $vf4, $vf6, $vf4w\n"
        "vsqrt Q, $vf4x\n"
        "vwaitq\n"
        "cfc2.ni %1, $vi22\n"
        "nop\n"
        "mtc1 %1, %0"
        : "=f"(result), "=r"(bits)
        : "m"(a));
    return result;
}

// The vector scaled to unit length (t4vect::operator! in the PSP build).
inline t4Vector operator!(const t4Vector& a)
{
    t4Vector result;
    asm("lqc2 $vf3, %1\n"
        "vaddw.x $vf6, $vf0, $vf0w\n"
        "vmul.xyzw $vf4, $vf3, $vf3\n"
        "vadday.x ACC, $vf4, $vf4y\n"
        "vmaddaz.x ACC, $vf6, $vf4z\n"
        "vmaddw.x $vf4, $vf6, $vf4w\n"
        "vrsqrt Q, $vf0w, $vf4x\n"
        "vwaitq\n"
        "vmulq.xyzw $vf5, $vf3, Q\n"
        "sqc2 $vf5, %0"
        : "=m"(result)
        : "o"(a));
    return result;
}

// A box from its lowest to its highest corner (SSX 3's, in its vector.h too). Size 0x20.
struct tBoundBox {
    // Grows the box to take in the point.
    // This game's form (tParticleEmitter::calcBoundBox): the box's member is read first, and the members are used
    // directly, not through x(), which changes what the compiler reloads after each test.
    void add(const t4Vector& point)
    {
        if (MinPoint.Vector.X > point.Vector.X) {
            MinPoint.Vector.X = point.Vector.X;
        }
        if (MinPoint.Vector.Y > point.Vector.Y) {
            MinPoint.Vector.Y = point.Vector.Y;
        }
        if (MinPoint.Vector.Z > point.Vector.Z) {
            MinPoint.Vector.Z = point.Vector.Z;
        }
        if (MaxPoint.Vector.X < point.Vector.X) {
            MaxPoint.Vector.X = point.Vector.X;
        }
        if (MaxPoint.Vector.Y < point.Vector.Y) {
            MaxPoint.Vector.Y = point.Vector.Y;
        }
        if (MaxPoint.Vector.Z < point.Vector.Z) {
            MaxPoint.Vector.Z = point.Vector.Z;
        }
    }

    /* 0x00 */ t4Vector MinPoint;
    /* 0x10 */ t4Vector MaxPoint;
};

#endif /* MATH_VECTOR_H */
