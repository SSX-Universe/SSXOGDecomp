#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "camera/camera.h"
#include "math/eamath.h"
#include "math/matrix.h"

extern float D_002C4858; // the last direction to the target in the ground plane
extern float D_002C485C;

// The rider as the camera reads him (this game's offsets).
static inline char* riderData(cBoarder* boarder, int offset)
{
    return reinterpret_cast<char*>(boarder) + offset;
}
static inline float dot(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
// The vector at length 1, or unchanged when its length is 0.
static inline t3Vector normalized(const t3Vector& v)
{
    float length = EA::Math::fSqrt(v.t3vect::operator*(v));
    if (length == 0.0f) {
        return v;
    }
    t3Vector result;
    result = v.t3vect::operator/(length);
    return result;
}
#endif

// SSX Tricky's tCamLook (the half of a camera that says where it looks). Descriptive file name.
INCLUDE_ASM("_Unknown/tu_00163F68", func_00163F68__8tCamLookP8tCamShotP10tCamTargetiPfii);
#ifdef SKIP_ASM
// 76.25%: checked against the assembly; the behaviour is the same; registers, the stack layout and the order of some
// arithmetic differ.
// Turns the shot to what the camera looks at.
void tCamLook::func_00163F68(tCamShot* shot, tCamTarget* targets, int arg2, float* arg3, int arg4, int arg5)
{
    t3Vector position = shot->Unknown00;
    t3Vector target(0.0f, 0.0f, 0.0f);
    target += t3Vector(Unknown44->Unknown08.Vector.X, Unknown44->Unknown08.Vector.Y, Unknown44->Unknown08.Vector.Z);
    if (Unknown44->Unknown00) {
        target += targets[Unknown44->Target].Position;
        if (Unknown44->Unknown30) {
            cBoarder* boarder = targets[Unknown44->Target].Boarder;
            if (boarder) {
                if (Unknown44->Bone == -1) {
                    t4Vector root = *reinterpret_cast<t4Vector*>(riderData(boarder, 0x75E0));
                    target += t3Vector(root.x(), root.y(), root.z()) - targets[Unknown44->Target].Position;
                } else {
                    t4Vector bone =
                        reinterpret_cast<t4Matrix*>(riderData(boarder, 0x7630))[Unknown44->Bone].Rows[3];
                    target += t3Vector(bone.x(), bone.y(), bone.z());
                    target -= targets[Unknown44->Target].Position;
                }
            }
        }

        float x = target.Vector.X - position.Vector.X;
        float y = target.Vector.Y - position.Vector.Y;
        float distance = EA::Math::fSqrt(x * x + y * y);
        if (distance >= 0.01f) {
            D_002C4858 = x;
            D_002C485C = y;
        } else {
            distance = EA::Math::fSqrt(D_002C4858 * D_002C4858 + D_002C485C * D_002C485C);
        }
        shot->Unknown0C = 3.1415927f / 2.0f - EA::Math::fATan2(D_002C4858, D_002C485C);
        shot->Unknown0C += Unknown44->Unknown14;

        cBoarder* boarder = targets[Unknown44->Target].Boarder;
        if (boarder) {
            int motion = *reinterpret_cast<int*>(riderData(boarder, 0x34C));
            if (motion == 1 && *reinterpret_cast<float*>(riderData(boarder, 0x8308)) < 1.0f / 30.0f) {
                t3Vector velocity = *reinterpret_cast<t3Vector*>(riderData(boarder, 0x8320));
                t4Vector normal = !*reinterpret_cast<t4Vector*>(riderData(boarder, 0x8330));
                if (-velocity.Vector.X * normal.x() + -velocity.Vector.Y * normal.y() +
                        -velocity.Vector.Z * normal.z() >
                    1000.0f) {
                    *arg3 = 0.0f;
                }
            } else if (arg5 == 1 && motion == 2 && *arg3 < 1.0f / 12.0f) {
                t3Vector velocity = *reinterpret_cast<t3Vector*>(riderData(boarder, 0x8320));
                t4Vector normal = !*reinterpret_cast<t4Vector*>(riderData(boarder, 0x8330));
                float amount = -velocity.Vector.X * normal.x() + -velocity.Vector.Y * normal.y() +
                               -velocity.Vector.Z * normal.z();
                amount = (amount - 1000.0f) / 3000.0f;
                if (amount > 1.0f) {
                    amount = 1.0f;
                }
                float height = 200.0f;
                switch (*reinterpret_cast<int*>(riderData(boarder, 0x210))) {
                case 3:
                    height = 166.0f;
                    break;
                case 4:
                    height = 125.0f;
                    break;
                case 12:
                case 13:
                case 14:
                    height = 250.0f;
                    break;
                }
                target.Vector.Z -= height * amount;
            }
        }

        shot->Unknown10 = EA::Math::fATan2(target.Vector.Z - position.Vector.Z, distance);
        shot->Unknown10 += Unknown44->Unknown18;
        shot->Unknown14 = 0.0f;

        cBoarder* rider = targets[Unknown44->Target].Boarder;
        if (rider) {
            int motion = *reinterpret_cast<int*>(riderData(rider, 0x34C));
            if ((Unknown44->Unknown2C == 1 || arg4 == 1) && motion != 1 && motion != 3 && motion != 5 &&
                motion != 6) {
                t3Vector up = *reinterpret_cast<t3Vector*>(riderData(rider, 0x220));
                t3Vector direction = normalized(target - position);
                t3Vector tipped = normalized(up - direction * dot(up, direction));
                t3Vector level(0.0f, 0.0f, 1.0f);
                level = normalized(level - direction * dot(level, direction));
                float cosine = dot(level, tipped);
                if (cosine < -1.0f || cosine > 1.0f) {
                    cosine = 1.0f;
                }
                float angle = EA::Math::fACos(cosine);
                if (dot(direction % level, tipped) < 0.0f) {
                    angle = -angle;
                }
                // Never used, but retail computes it, too.
                const t4Vector& spin = *reinterpret_cast<t4Vector*>(riderData(targets[Unknown44->Target].Boarder, 0x130));
                float lean = dot(up, *reinterpret_cast<const t3Vector*>(&spin)) / (~up * ~spin);
                if (lean > 1.0f) {
                    lean = 1.0f;
                }
                if (lean < -1.0f) {
                    lean = -1.0f;
                }
                float divisor = arg4 ? 1.0f : Unknown44->Unknown28;
                shot->Unknown14 = angle / divisor;
            }
        }
        shot->Unknown14 += Unknown44->Unknown1C;
    } else {
        shot->Unknown0C = Unknown44->Unknown14;
        shot->Unknown10 = Unknown44->Unknown18;
        shot->Unknown14 = Unknown44->Unknown1C;
    }

    if (Unknown44->Unknown40) {
        shot->Unknown10 = -shot->Unknown10;
        shot->Unknown0C += 3.1415927f;
    }
    if (Unknown44->Unknown00 && Unknown44->Unknown38) {
        float value = Unknown44->Unknown3C / (~(target - position) * Unknown44->Unknown20);
        if (value < 0.25f) {
            value = 0.25f;
        } else if (value > 2.0f) {
            value = 2.0f;
        }
        shot->Unknown18 = value;
    } else {
        shot->Unknown18 = Unknown44->Unknown20;
    }
    shot->Unknown48 = Unknown44->Unknown24;
    if (shot->Unknown48 < 1.0f) {
        shot->Unknown48 = 1.0f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00163F68", func_00164B00__8tCamLookffff);
#ifdef SKIP_ASM
void tCamLook::func_00164B00(float x, float y, float z, float value)
{
    Unknown44->Unknown14 = x;
    Unknown44->Unknown18 = y;
    Unknown44->Unknown1C = z;
    Unknown44->Unknown20 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00163F68", _GLOBAL_$I$func_00163F68__8tCamLookP8tCamShotP10tCamTargetiPfii);

INCLUDE_ASM("_Unknown/tu_00163F68", func_00164B70__FRC8t3Vectorf);
#ifdef SKIP_ASM
// This file's copy of t3Vector's division.
t3Vector func_00164B70(const t3Vector& v, float scale)
{
    return t3Vector(v.Vector.X / scale, v.Vector.Y / scale, v.Vector.Z / scale);
}
#endif

INCLUDE_ASM("_Unknown/tu_00163F68", func_00164BA0__FRC8t3VectorT0);
#ifdef SKIP_ASM
// This file's copy of the dot product.
float func_00164BA0(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
#endif
