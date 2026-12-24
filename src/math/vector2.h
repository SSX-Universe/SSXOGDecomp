// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef MATH_VECTOR2_H
#define MATH_VECTOR2_H

// EA's two-float vector (SSX 3's t2Vector; the PSP names). Only what decompiled code uses is declared.
struct t2Vector {
    t2Vector() {}
    t2Vector(float ix, float iy)
    {
        Vector.X = ix;
        Vector.Y = iy;
    }
    // SSX 3's operators.
    t2Vector operator+(const t2Vector& v) const { return t2Vector(Vector.X + v.Vector.X, Vector.Y + v.Vector.Y); }
    t2Vector operator-(const t2Vector& v) const { return t2Vector(Vector.X - v.Vector.X, Vector.Y - v.Vector.Y); }
    t2Vector operator-() const { return t2Vector(-Vector.X, -Vector.Y); }
    t2Vector operator*(float scale) const { return t2Vector(Vector.X * scale, Vector.Y * scale); }
    // This game copies one float by float (cUVScrollNode's draw functions).
    t2Vector& operator=(const t2Vector& v)
    {
        Vector.X = v.Vector.X;
        Vector.Y = v.Vector.Y;
        return *this;
    }
    // Descriptive: in line in this game's cUVScrollNode::update.
    t2Vector operator/(float scale) const { return t2Vector(Vector.X / scale, Vector.Y / scale); }
    t2Vector& operator+=(const t2Vector& v)
    {
        Vector.X += v.Vector.X;
        Vector.Y += v.Vector.Y;
        return *this;
    }

    float& x() { return Vector.X; }
    float& y() { return Vector.Y; }
    // As t4Vector's in vector.h. In line in cAIUnknown3E8::func_00134830.
    float& operator[](int index) { return Array.M[index]; }

    union {
        /* 0x0 */ struct {
            float X;
            float Y;
        } Vector;
        /* 0x0 */ struct {
            float M[2];
        } Array;
    };
};

#endif /* MATH_VECTOR2_H */
