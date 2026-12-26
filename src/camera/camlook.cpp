#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "camera/camera.h"
#include "ai/boarderanim.h"
#include "ai/ai.h"
#include "ai/boarder.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "sound/asyncsys.h"

extern float gLastTargetDirX; // the last direction to the target in the ground plane
extern float gLastTargetDirY;

// The rider as the camera reads him (this game's offsets).
static inline char* riderData(cBoarder* boarder, int offset)
{
    return reinterpret_cast<char*>(boarder) + offset;
}
static inline float dot(const t3vect& a, const t3vect& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
static inline t3Vector operator*(float scale, const t3vect& v)
{
    return t3Vector(scale * v.Vector.X, scale * v.Vector.Y, scale * v.Vector.Z);
}
static inline t3Vector operator-(const t3vect& a, const t3vect& b)
{
    return t3Vector(a.Vector.X - b.Vector.X, a.Vector.Y - b.Vector.Y, a.Vector.Z - b.Vector.Z);
}
static inline t3Vector operator-(const t3vect& v) { return t3Vector(-v.Vector.X, -v.Vector.Y, -v.Vector.Z); }
// The unit vector, or the vector itself when its length is 0 (SSX Tricky's operator!).
static inline t3vect operator!(const t3vect& v)
{
    float length = ~v;
    if (length != 0.0f) {
        return v / length;
    }
    return v;
}
// The first three components as they lie: retail reads them through the address of the vector.
static inline const t3Vector& toThree(const t4Vector& v)
{
    return reinterpret_cast<const t3Vector&>(v);
}
// The matrix's last row, which retail reads through a pointer to floats.
static inline t4Vector getPosition(const t4Matrix& matrix)
{
    const float* f = reinterpret_cast<const float*>(&matrix);
    return t4Vector(f[12], f[13], f[14], f[15]);
}
// Descriptive names: retail keeps the predictor's address for these.
static inline const t4Vector& getLandVelocity(const cAirPredictor& p) { return p.GuessLandVelocity; }
static inline const t4Vector& getLandNormal(const cAirPredictor& p) { return p.GuessLandNormal; }
#endif

// SSX Tricky's tCamLook (the half of a camera that says where it looks). Descriptive file name.
INCLUDE_ASM("camera/camlook", aimShot__8tCamLookP8tCamShotP10tCamTargetiPfii);
#ifdef SKIP_ASM
static inline t3Vector projectedOnto(const t3vect& v, const t3vect& onto)
{
    return (v.Vector.X * onto.Vector.X + v.Vector.Y * onto.Vector.Y + v.Vector.Z * onto.Vector.Z) *
           static_cast<const t3Vector&>(onto);
}
// Turns the shot to what the camera looks at.
void tCamLook::aimShot(tCamShot* shot, tCamTarget* targets, int restart, float* sinceLanding, int leansFully,
                       int isChase)
{
    t3Vector target(0.0f, 0.0f, 0.0f);
    t3Vector position = shot->Position;
    ASSERT(Values);
    target += t3Vector(Values->Offset.Vector.X, Values->Offset.Vector.Y, Values->Offset.Vector.Z);
    if (Values->LooksAtTarget) {
        target += targets[Values->Target].Position;
        if (Values->LooksAtBone && targets[Values->Target].Boarder) {
            if (Values->Bone != -1) {
                t4Vector bone = getPosition(targets[Values->Target].Boarder->DefaultBones[Values->Bone]);
                target += toThree(bone);
                target -= targets[Values->Target].Position;
            } else {
                target += toThree(getPosition(targets[Values->Target].Boarder->BoardMatrix)) - targets[Values->Target].Position;
            }
        }

        float x = target.Vector.X - position.Vector.X;
        float y = target.Vector.Y - position.Vector.Y;
        float distance = EA::Math::fSqrt(x * x + y * y);
        if (distance >= 0.01f) {
            gLastTargetDirX = x;
            gLastTargetDirY = y;
        } else {
            distance = EA::Math::fSqrt(gLastTargetDirX * gLastTargetDirX + gLastTargetDirY * gLastTargetDirY);
        }
        shot->Yaw = 3.1415927f / 2.0f - EA::Math::fATan2(gLastTargetDirX, gLastTargetDirY);
        shot->Yaw += Values->Yaw;

        if (targets[Values->Target].Boarder) {
            int motion = targets[Values->Target].Boarder->MotionState;
            if (motion == MS_Air && targets[Values->Target].Boarder->AirPredictor.getAirTimeLeft() < 1.0f / 30.0f) {
                t3Vector velocity(toThree(getLandVelocity(targets[Values->Target].Boarder->AirPredictor)));
                t3Vector normal(toThree(!getLandNormal(targets[Values->Target].Boarder->AirPredictor)));
                if (dot(-velocity, normal) > 1000.0f) {
                    *sinceLanding = 0.0f;
                }
            } else if (isChase == 1 && motion == MS_Ground && *sinceLanding < 1.0f / 12.0f) {
                t3Vector velocity(toThree(getLandVelocity(targets[Values->Target].Boarder->AirPredictor)));
                t3Vector normal(toThree(!getLandNormal(targets[Values->Target].Boarder->AirPredictor)));
                float amount = dot(-velocity, normal);
                amount = (amount - 1000.0f) / 3000.0f;
                if (amount > 1.0f) {
                    amount = 1.0f;
                }
                float height = 200.0f;
                switch (targets[Values->Target].Boarder->SurfaceType) {
                case eST_Snow_Powder:
                    height = 166.0f;
                    break;
                case eST_Snow_DeepPowder:
                    height = 125.0f;
                    break;
                case eST_Wood_Surface:
                case eST_Metal_Surface:
                case eST_Glass_Surface:
                    height = 250.0f;
                    break;
                }
                target.Vector.Z -= height * amount;
            }
        }

        shot->Pitch = EA::Math::fATan2(target.Vector.Z - position.Vector.Z, distance);
        shot->Pitch += Values->Pitch;
        shot->Roll = 0.0f;

        cBoarder* rider = targets[Values->Target].Boarder;
        if (rider) {
            int motion = rider->MotionState;
            if ((Values->LeansWithRider == 1 || leansFully == 1) && motion != MS_Air && motion != MS_Railslide && motion != MS_Wipeout &&
                motion != MS_WipeoutRecover) {
                t3Vector up = toThree(rider->GroundNormal);
                t3vect direction = !(target - position);
                t3vect tipped = !(up - projectedOnto(up, direction));
                t3Vector level(0.0f, 0.0f, 1.0f);
                level = !(level - projectedOnto(level, direction));
                float cosine = dot(level, tipped);
                if (cosine < -1.0f || cosine > 1.0f) {
                    cosine = 1.0f;
                }
                float angle = EA::Math::fACos(cosine);
                if (dot(static_cast<t3Vector&>(direction) % static_cast<t3Vector&>(level), tipped) < 0.0f) {
                    angle = -angle;
                }
                // Never used, but retail computes it, too.
                float lean = dot(up, toThree(targets[Values->Target].Boarder->Up)) / (~up * ~targets[Values->Target].Boarder->Up);
                if (lean > 1.0f) {
                    lean = 1.0f;
                }
                if (lean < -1.0f) {
                    lean = -1.0f;
                }
                float divisor = leansFully ? 1.0f : Values->LeanDivisor;
                shot->Roll = angle / divisor;
            }
        }
        shot->Roll += Values->Roll;
    } else {
        shot->Yaw = Values->Yaw;
        shot->Pitch = Values->Pitch;
        shot->Roll = Values->Roll;
    }

    if (Values->LooksBack) {
        shot->Yaw += 3.1415927f;
        shot->Pitch = -shot->Pitch;
    }
    if (Values->LooksAtTarget && Values->ZoomsWithDistance) {
        float value = Values->ZoomDistance / (~(target - position) * Values->FieldOfView);
        if (value < 0.25f) {
            value = 0.25f;
        } else if (value > 2.0f) {
            value = 2.0f;
        }
        shot->FieldOfView = value;
    } else {
        shot->FieldOfView = Values->FieldOfView;
    }
    shot->TurnFrames = Values->TurnFrames;
    if (shot->TurnFrames < 1.0f) {
        shot->TurnFrames = 1.0f;
    }
}
#endif

INCLUDE_ASM("camera/camlook", setAngles__8tCamLookffff);
#ifdef SKIP_ASM
// Sets the angles that are added to the direction of the target, and the field of view.
void tCamLook::setAngles(float yaw, float pitch, float roll, float fieldOfView)
{
    Values->Yaw = yaw;
    Values->Pitch = pitch;
    Values->Roll = roll;
    Values->FieldOfView = fieldOfView;
}
#endif

INCLUDE_ASM("camera/camlook", _GLOBAL_$I$aimShot__8tCamLookP8tCamShotP10tCamTargetiPfii);

INCLUDE_ASM("camera/camlook", camLookDivideVector__FRC8t3Vectorf);
#ifdef SKIP_ASM
// This file's copy of t3Vector's division.
t3Vector camLookDivideVector(const t3Vector& v, float scale)
{
    return t3Vector(v.Vector.X / scale, v.Vector.Y / scale, v.Vector.Z / scale);
}
#endif

INCLUDE_ASM("camera/camlook", camLookDotProduct__FRC8t3VectorT0);
#ifdef SKIP_ASM
// This file's copy of the dot product.
float camLookDotProduct(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
float gLastTargetDirX = 0;
float gLastTargetDirY = 0;
#endif
