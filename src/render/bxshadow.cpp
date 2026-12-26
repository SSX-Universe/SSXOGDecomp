#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "render/ps2bezierman.h"
#include "render/unknown295e90.h"
#include "render/bxshadow.h"

// The bones and the corners of the board that the shadow has to cover.
extern const int D_002B6EA0[6];
extern const int kShadowBoardCorners[4];

#define FLOAT_MAX 3.40282347e+38f

// The settings object; only its first word, the rider count, is read here.
struct tShadowSettings {
    int Unknown000;
    char Unknown004[0x278];
};
extern tShadowSettings D_0027B810;

// The operators below are SSX 3's (t3vect's in the PSP build); retail has them in line here.
static inline t3Vector operator-(const t3Vector& v) { return t3Vector(-v.Vector.X, -v.Vector.Y, -v.Vector.Z); }

static inline bool operator==(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X == b.Vector.X && a.Vector.Y == b.Vector.Y && a.Vector.Z == b.Vector.Z;
}

// The unit vector, or the vector itself when its length is 0.
static inline t3vect operator!(const t3vect& v)
{
    float length = ~v;
    if (length != 0.0f) {
        return v / length;
    }
    return v;
}

// Descriptive name: the dot product, which retail has in line here on a temporary. In place, the one function that uses
// it drops from a match to 98.2%.
static inline float dot(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
#endif

INCLUDE_ASM("render/bxshadow", CalculateShadowProjection__13cPlayerShadowRC8t3VectorT1T1PC8t4MatrixPC8t4Vector);
#ifdef SKIP_ASM
// Projects the shadow along lightDir onto a plane through pos: builds the light's view (mProjMat), fits it to the bones
// and the board with a margin of 20 units, and builds the clip, UV and texel projections from it.
void cPlayerShadow::CalculateShadowProjection(const t3Vector& pos, const t3Vector& up, const t3Vector& lightDir,
                                              const t4Matrix* skelMatrices, const t4Vector* boardCorners)
{
    mObjUp = !up;
    mProjNorm = !lightDir;
    // The plane is moved along the normal by a distance that is always 0 (as in the PSP build of SSX 3).
    mProjPos = pos - mProjNorm * 0.0f;
    mProjD = dot(-mProjNorm, mProjPos);
    if (mObjUp == mProjNorm || mObjUp == -mProjNorm) {
        mObjUp.Vector.X += 0.01f;
    } else {
        mProjRight = !(mObjUp % mProjNorm);
        mProjUp = !(mProjNorm % mProjRight);
    }

    mProjMat.Rows[0].x() = mProjRight.Vector.X;
    mProjMat.Rows[0].y() = mProjRight.Vector.Y;
    mProjMat.Rows[0].z() = mProjRight.Vector.Z;
    mProjMat.Rows[0].w() = 0.0f;
    mProjMat.Rows[1].x() = mProjUp.Vector.X;
    mProjMat.Rows[1].y() = mProjUp.Vector.Y;
    mProjMat.Rows[1].z() = mProjUp.Vector.Z;
    mProjMat.Rows[1].w() = 0.0f;
    mProjMat.Rows[2].x() = mProjNorm.Vector.X;
    mProjMat.Rows[2].y() = mProjNorm.Vector.Y;
    mProjMat.Rows[2].z() = mProjNorm.Vector.Z;
    mProjMat.Rows[2].w() = 0.0f;
    mProjMat.Rows[3].x() = 0.0f;
    mProjMat.Rows[3].y() = 0.0f;
    mProjMat.Rows[3].z() = 0.0f;
    mProjMat.Rows[3].w() = 1.0f;
    t4Vector trans;
    trans = transform(mProjMat, t4Vector(mProjPos, 1.0f));
    mProjMat.Rows[0].w() = -trans.x();
    mProjMat.Rows[1].w() = -trans.y();
    mProjMat.Rows[2].w() = -trans.z();

    float minX = FLOAT_MAX;
    float minY = FLOAT_MAX;
    float minZ = FLOAT_MAX;
    float maxX = -FLOAT_MAX;
    float maxY = -FLOAT_MAX;
    float maxZ = -FLOAT_MAX;
    t4Vector p;
    int i;
    for (i = 0; i < 6; i++) {
        p = transform(mProjMat, getMatrixPosition(skelMatrices[D_002B6EA0[i]]));
        if (p.x() < minX) {
            minX = p.x();
        }
        if (maxX < p.x()) {
            maxX = p.x();
        }
        if (p.y() < minY) {
            minY = p.y();
        }
        if (maxY < p.y()) {
            maxY = p.y();
        }
        if (p.z() < minZ) {
            minZ = p.z();
        }
        if (maxZ < p.z()) {
            maxZ = p.z();
        }
    }
    for (i = 0; i < 4; i++) {
        p = transform(mProjMat, boardCorners[kShadowBoardCorners[i]]);
        if (p.x() < minX) {
            minX = p.x();
        }
        if (maxX < p.x()) {
            maxX = p.x();
        }
        if (p.y() < minY) {
            minY = p.y();
        }
        if (maxY < p.y()) {
            maxY = p.y();
        }
        if (p.z() < minZ) {
            minZ = p.z();
        }
        if (maxZ < p.z()) {
            maxZ = p.z();
        }
    }
    mDXL = minX - 20.0f;
    mDXR = maxX + 20.0f;
    mDYD = minY - 20.0f;
    mDYU = maxY + 20.0f;

    t4Matrix m;
    m.Rows[0].Vector.X = 2.0f / (mDXR - mDXL);
    m.Rows[0].Vector.Y = 0.0f;
    m.Rows[0].Vector.Z = 0.0f;
    m.Rows[0].Vector.W = -(mDXR + mDXL) / (mDXR - mDXL);
    m.Rows[1].Vector.X = 0.0f;
    m.Rows[1].Vector.Y = 2.0f / (mDYU - mDYD);
    m.Rows[1].Vector.Z = 0.0f;
    m.Rows[1].Vector.W = -(mDYU + mDYD) / (mDYU - mDYD);
    m.Rows[2].Vector.X = 0.0f;
    m.Rows[2].Vector.Y = 0.0f;
    m.Rows[2].Vector.Z = 2.0f / 3100.0f;
    m.Rows[2].Vector.W = -2900.0f / 3100.0f;
    m.Rows[3].Vector.X = 0.0f;
    m.Rows[3].Vector.Y = 0.0f;
    m.Rows[3].Vector.Z = 0.0f;
    m.Rows[3].Vector.W = 1.0f;
    reinterpret_cast<tDrawMatrix&>(mCProjMat) = reinterpret_cast<const tDrawMatrix&>(static_cast<const t4Matrix&>(mProjMat * m));

    m.Rows[0].Vector.X = 1.0f / (mDXR - mDXL);
    m.Rows[0].Vector.Y = 0.0f;
    m.Rows[0].Vector.Z = 0.0f;
    m.Rows[0].Vector.W = -mDXL / (mDXR - mDXL);
    m.Rows[1].Vector.X = 0.0f;
    m.Rows[1].Vector.Y = -1.0f / (mDYU - mDYD);
    m.Rows[1].Vector.Z = 0.0f;
    m.Rows[1].Vector.W = mDYD / (mDYU - mDYD) + 1.0f;
    m.Rows[2].Vector.X = 0.0f;
    m.Rows[2].Vector.Y = 0.0f;
    m.Rows[2].Vector.Z = 0.0f;
    m.Rows[2].Vector.W = 1.0f;
    m.Rows[3].Vector.X = 0.0f;
    m.Rows[3].Vector.Y = 0.0f;
    m.Rows[3].Vector.Z = 0.0f;
    m.Rows[3].Vector.W = 1.0f;
    reinterpret_cast<tDrawMatrix&>(mUVProjMat) = reinterpret_cast<const tDrawMatrix&>(static_cast<const t4Matrix&>(mProjMat * m));

    m.Rows[0].Vector.X = 2.0f / (mDXR - mDXL);
    m.Rows[0].Vector.Y = 0.0f;
    m.Rows[0].Vector.Z = 0.0f;
    m.Rows[0].Vector.W = -(mDXR + mDXL) / (mDXR - mDXL);
    m.Rows[1].Vector.X = 0.0f;
    m.Rows[1].Vector.Y = -2.0f / (mDYU - mDYD);
    m.Rows[1].Vector.Z = 0.0f;
    m.Rows[1].Vector.W = (mDYU + mDYD) / (mDYU - mDYD);
    m.Rows[2].Vector.X = 0.0f;
    m.Rows[2].Vector.Y = 0.0f;
    m.Rows[2].Vector.Z = 0.0f;
    m.Rows[2].Vector.W = 1.0f;
    m.Rows[3].Vector.X = 0.0f;
    m.Rows[3].Vector.Y = 0.0f;
    m.Rows[3].Vector.Z = 0.0f;
    m.Rows[3].Vector.W = 1.0f;
    reinterpret_cast<tDrawMatrix&>(mTUVProjMat) = reinterpret_cast<const tDrawMatrix&>(static_cast<const t4Matrix&>(mProjMat * m));

    mTUVScale.x() = mShadowTexWidth * 0.5f;
    mTUVScale.y() = mShadowTexHeight * 0.5f;
    mTUVScale.z() = 0.0f;
    mTUVScale.w() = 0.0f;
    mTUVTrans.x() = 2048.0f;
    mTUVTrans.y() = 2048.0f;
    mTUVTrans.z() = 0.0f;
    mTUVTrans.w() = 0.0f;

    mCProjMat.transpose();
    mUVProjMat.transpose();
    mTUVProjMat.transpose();
}
#endif

INCLUDE_ASM("render/bxshadow", AddShadow__13cPlayerShadow);
#ifdef SKIP_ASM
void cPlayerShadow::AddShadow()
{
    cPS2BezierMan* patches = reinterpret_cast<cPS2BezierMan*>(D_002852F8.Unknown6D8);
    t4Vector position(mProjPos, 1.0f);
    patches->QueueProjectiveTexture(&position, reinterpret_cast<const tDrawMatrix*>(&mCProjMat),
                        reinterpret_cast<const tDrawMatrix*>(&mUVProjMat), mLockTexture, 1.0f);
}
#endif

INCLUDE_ASM("render/bxshadow", __13cPlayerShadow);
#ifdef SKIP_ASM
cPlayerShadow::cPlayerShadow()
{
    mLockTexture = -1;
    if (D_0027B810.Unknown000 == 1) {
        mShadowTexWidth = 0x100;
        mShadowTexHeight = 0x100;
    } else {
        mShadowTexWidth = 0x80;
        mShadowTexHeight = 0x80;
    }
}
#endif

INCLUDE_ASM("render/bxshadow", LockShadowTexture__13cPlayerShadow);
#ifdef SKIP_ASM
void cPlayerShadow::LockShadowTexture()
{
    if (mLockTexture < 0) {
        mLockTexture = D_00295E90.AddLockedFrameTexture(mShadowTexWidth, mShadowTexHeight, 1);
    }
}
#endif

INCLUDE_ASM("render/bxshadow", writeProjectionPacket__13cPlayerShadowRPUl);
#ifdef SKIP_ASM
// Appends the texture projection to a DMA packet: a source tag and an unpack of six quadwords.
void cPlayerShadow::writeProjectionPacket(unsigned long*& packet)
{
    unsigned long* p = packet;
    *p++ = 0x10000007;
    p[1] = 0x1000000000000000;
    p[2] = 0x6C06000000000000;
    p[0] = 0;
    packet = p + 15;
    p[3] = reinterpret_cast<const unsigned long*>(&mTUVProjMat)[0];
    p[4] = reinterpret_cast<const unsigned long*>(&mTUVProjMat)[1];
    p[5] = reinterpret_cast<const unsigned long*>(&mTUVProjMat)[2];
    p[6] = reinterpret_cast<const unsigned long*>(&mTUVProjMat)[3];
    p[7] = reinterpret_cast<const unsigned long*>(&mTUVProjMat)[4];
    p[8] = reinterpret_cast<const unsigned long*>(&mTUVProjMat)[5];
    p[9] = reinterpret_cast<const unsigned long*>(&mTUVProjMat)[6];
    p[10] = reinterpret_cast<const unsigned long*>(&mTUVProjMat)[7];
    p[11] = reinterpret_cast<const unsigned long*>(&mTUVProjMat)[8];
    p[12] = reinterpret_cast<const unsigned long*>(&mTUVProjMat)[9];
    p[13] = reinterpret_cast<const unsigned long*>(&mTUVProjMat)[10];
    p[14] = reinterpret_cast<const unsigned long*>(&mTUVProjMat)[11];
}
#endif

INCLUDE_ASM("render/bxshadow", _GLOBAL_$I$CalculateShadowProjection__13cPlayerShadowRC8t3VectorT1T1PC8t4MatrixPC8t4Vector);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("render/bxshadow", shadowDivideVector__FRC8t3Vectorf);
#ifdef SKIP_ASM
// This file's copy of t3Vector's division by a float.
t3Vector shadowDivideVector(const t3Vector& v, float divisor)
{
    return t3Vector(v.Vector.X / divisor, v.Vector.Y / divisor, v.Vector.Z / divisor);
}
#endif


INCLUDE_ASM("render/bxshadow", shadowDotProduct__FRC8t3VectorT0);
#ifdef SKIP_ASM
// This file's copy of t3Vector's dot product.
float shadowDotProduct(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
const int kShadowBoardCorners[4] = { 0, 1, 2, 3 };

const int D_002B6EA0[6] = { 4, 8, 12, 15, 18, 0 };
#endif
