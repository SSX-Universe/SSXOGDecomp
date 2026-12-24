#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "camera/camera.h"
#endif

// SSX Tricky's tCamLook (the half of a camera that says where it looks). Descriptive file name.
INCLUDE_ASM("_Unknown/tu_00163F68", func_00163F68__8tCamLookP8tCamShotP10tCamTargetiPfiif);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// 0%: not ported (retail is 0xB94 bytes, Tricky's 0xDD4).
float D_00335724; // the last direction to the target in the ground plane
float D_00335728;

// Turns the shot to what the camera looks at.
void tCamLook::func_001722E8(tCamShot* shot, tCamTarget* targets, int arg2, float* arg3, int arg4, int arg5, float arg6)
{
    t3Vector target(0.0f, 0.0f, 0.0f);
    t3Vector position = shot->Unknown00;
    target += t3Vector(Unknown44->Unknown08.Vector.X, Unknown44->Unknown08.Vector.Y, Unknown44->Unknown08.Vector.Z);
    if (Unknown44->Unknown00) {
        if (Unknown44->Bone != -2) {
            target += targets[Unknown44->Target].Position;
        } else {
            target += asVector3(targets[Unknown44->Target].Boarder->Unknown2D0);
        }
        if (Unknown44->Unknown30 && targets[Unknown44->Target].Boarder) {
            if (Unknown44->Bone != -1 && Unknown44->Bone != -2) {
                t4Matrix* bones = getMatrices(targets[Unknown44->Target].Boarder->Unknown79C.Unknown3CF8[0]);
                target += asVector3(bones[Unknown44->Bone].getOffset());
                target -= targets[Unknown44->Target].Position;
            } else if (Unknown44->Bone == -1) {
                // The inline asVector3 keeps the row's address in a register here, which retail doesn't.
                t4Matrix* root = getMatrices(targets[Unknown44->Target].Boarder->Unknown79C.Unknown3CF8[1]);
                target += reinterpret_cast<const t3Vector&>(static_cast<const t4Vector&>(root[0].getOffset())) -
                          targets[Unknown44->Target].Position;
            } else {
                target += t3Vector(targets[Unknown44->Target].Boarder->Unknown4A60.getOffset().Vector.X,
                                   targets[Unknown44->Target].Boarder->Unknown4A60.getOffset().Vector.Y,
                                   targets[Unknown44->Target].Boarder->Unknown2D0.Vector.Z -
                                       targets[Unknown44->Target].Boarder->Unknown464->Unknown60 * 195.0f * -0.4f);
                target -= asVector3(targets[Unknown44->Target].Boarder->Unknown2D0);
            }
        }

        float x = target.Vector.X - position.Vector.X;
        float y = target.Vector.Y - position.Vector.Y;
        float distance = EA::Math::fSqrt(x * x + y * y);
        if (distance >= 0.01f) {
            D_00335724 = x;
            D_00335728 = y;
        } else {
            distance = EA::Math::fSqrt(D_00335724 * D_00335724 + D_00335728 * D_00335728);
        }
        shot->Unknown0C = 3.1415927f / 2.0f - EA::Math::fATan2(D_00335724, D_00335728);
        shot->Unknown0C += Unknown44->Unknown14;

        if (targets[Unknown44->Target].Boarder) {
            int motion = targets[Unknown44->Target].Boarder->Unknown424;
            if (motion == 1 && targets[Unknown44->Target].Boarder->Unknown57B0.Unknown08 < 0.033333335f) {
                t3Vector velocity = asVector3(targets[Unknown44->Target].Boarder->Unknown57B0.Unknown20);
                t3Vector normal = asVector3(!targets[Unknown44->Target].Boarder->Unknown57B0.Unknown30);
                if (dot(-velocity, normal) > 1000.0f) {
                    *arg3 = 0.0f;
                }
            } else if (arg5 == 1 && motion == 2 && *arg3 < 0.083333336f) {
                t3Vector velocity = asVector3(targets[Unknown44->Target].Boarder->Unknown57B0.Unknown20);
                t3Vector normal = asVector3(!targets[Unknown44->Target].Boarder->Unknown57B0.Unknown30);
                float amount = dot(-velocity, normal);
                amount = (amount - 1000.0f) / 3000.0f;
                if (amount > 1.0f) {
                    amount = 1.0f;
                }
                float height = 200.0f;
                switch (targets[Unknown44->Target].Boarder->Unknown290) {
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
            int motion = rider->Unknown424;
            if ((Unknown44->Unknown2C || arg4 == 1) && motion != 1 && motion != 3 && motion != 5 && motion != 6) {
                t3Vector up = asVector3(rider->Unknown2A0);
                t3vect direction = !(target - position);
                t3vect tipped = !(up - projectedOnto(up, direction));
                t3Vector level(0.0f, 0.0f, 1.0f);
                level = !(level - projectedOnto(level, direction));
                float cosine = dot(level, tipped);
                if (cosine < -1.0f || cosine > 1.0f) {
                    cosine = 1.0f;
                }
                float angle = EA::Math::fACos(cosine);
                if (dot(direction % level, tipped) < 0.0f) {
                    angle = -angle;
                }
                // Never used, but retail computes it, too.
                float lean = dot(up, asVector3(targets[Unknown44->Target].Boarder->Unknown1A0)) /
                             (~up * ~targets[Unknown44->Target].Boarder->Unknown1A0);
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
        shot->Unknown0C += 3.1415927f;
        shot->Unknown10 = -shot->Unknown10;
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
    shot->Unknown0C += arg6;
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

INCLUDE_ASM("_Unknown/tu_00163F68", _GLOBAL_$I$func_00164B00__8tCamLookffff);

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
