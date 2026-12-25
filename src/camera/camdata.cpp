// tCamData methods (the camera shot data; not a menu). Evidence: the names on its functions.
#include "common.h"

#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "_Unknown/tu_00257DC0.h"
#include "camera/camera.h"
#include "intersect/worldline.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "math/matrix3.h"
#include "object/objunknown346488.h"
struct tUnknown162448Data {
    char Unknown0[0x38];
    float Unknown38;
    char Unknown3C[0x28];
    float Unknown64;
    char Unknown68[0x28];
    float Unknown90;
};
struct cUnknown162448 {
    char Unknown0[0x118];
    tUnknown162448Data* Unknown118;
    void func_00162448(float a, float b, float c);
};

extern int D_002C47F0; // counts the calls of func_00161ED8
float angleFromCentre(float angle, float centre); // how far one angle is from another, less than half a turn
bool func_0021F668(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info);
extern "C" int pushOffGround(t3Vector* position, t3Vector target, float size);
extern "C" int func_00161ED8(t3Vector* position, t3Vector target, float distance);

// The parts of the rider that the camera reads (descriptive names; this game's layout).
static inline float boarderSize(const cBoarder* boarder)
{
    return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(boarder) + 0xA8);
}
static inline int boarderReversed(const cBoarder* boarder)
{
    const char* state = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(boarder) + 0x394);
    return *reinterpret_cast<const int*>(state + 0x28);
}
static inline const t4Vector& boarderRoot(const cBoarder* boarder)
{
    return *reinterpret_cast<const t4Vector*>(reinterpret_cast<const char*>(boarder) + 0x75E0);
}
static inline const t4Matrix& boarderBone(const cBoarder* boarder, int bone)
{
    return reinterpret_cast<const t4Matrix*>(reinterpret_cast<const char*>(boarder) + 0x7630)[bone];
}

// Component i of a vector.
static inline float getComponent(const t3Vector& v, int i)
{
    return (&v.Vector.X)[i];
}
static inline t3Vector xyz(const t4Vector& v)
{
    return t3Vector(v.x(), v.y(), v.z());
}
#endif

INCLUDE_ASM("camera/camdata", func_00160D98__8tCamDataP8tCamShotP10tCamTargeti);
#ifdef SKIP_ASM
// 76.8%: checked against the assembly; the behaviour is the same; registers and the order of the matrix and vector
// arithmetic differ.
// Places the shot's camera: behind the target it follows, or where the file says. snap: at once, not smoothly. Whether
// the course was in the way.
int tCamData::func_00160D98(tCamShot* shot, tCamTarget* targets, int snap)
{
    shot->HasTargetDirection = CAMSHOTVALUE_0;
    t3Vector offset(0.0f, 0.0f, 0.0f);
    if (Values->StaysBehind) {
        int follows = 0;
        float distance = Values->Distance;
        if (Values->FollowsTarget == 1 && targets[Values->Target].Boarder) {
            distance += Values->BoostDistance * boarderSize(targets[Values->Target].Boarder);
        }
        offset += t3Vector(0.0f, -distance, 0.0f);
        t3Matrix rotation(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        float pitch = Values->Pitch;
        if (Values->TipsWithTarget == 1 && Values->FollowsTarget == 1 && targets[Values->Target].Boarder) {
            shot->HasTargetDirection = CAMSHOTVALUE_1;
            shot->TargetDirection = targets[Values->Target].Direction;
            float x = getComponent(targets[Values->Target].Direction, 0);
            float y = getComponent(targets[Values->Target].Direction, 1);
            float z = getComponent(targets[Values->Target].Direction, 2);
            float length = EA::Math::fSqrt(x * x + y * y);
            if (length > 0.1f) {
                float slope = 3.1415927f / 2.0f - EA::Math::fATan2(length, z);
                slope /= z < 0.0f ? Values->DownhillDivisor : Values->UphillDivisor;
                pitch += slope;
                if (Values->LimitsPitch) {
                    if (pitch < Values->MinPitch) {
                        pitch = Values->MinPitch;
                    } else if (pitch > Values->MaxPitch) {
                        pitch = Values->MaxPitch;
                    }
                }
                follows = 1;
            }
        }
        if (Values->TipsWithBone == 1 && Values->FollowsTarget == 1 && targets[Values->Target].Boarder &&
            Values->Bone != -1) {
            t4Vector direction(0.0f, 100.0f, 0.0f, 0.0f);
            direction = boarderBone(targets[Values->Target].Boarder, Values->Bone) * direction;
            pitch += EA::Math::fATan2(direction.z(),
                                      EA::Math::fSqrt(direction.x() * direction.x() + direction.y() * direction.y()));
            follows = 1;
        }
        if (follows && !snap && Values->IsSmooth == 1 && Values->SmoothFrames != 0.0f) {
            pitch = shot->PlacePitch + (pitch - shot->PlacePitch) / Values->SmoothFrames;
        }
        shot->PlacePitch = pitch;
        rotation.rotate(t3Vector(1.0f, 0.0f, 0.0f), -pitch);
        offset = rotation * offset;

        follows = 0;
        rotation = t3Matrix(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        float yaw = Values->Yaw;
        if (Values->MirrorsForGoofy == 1 && boarderReversed(targets[Values->Target].Boarder)) {
            yaw = angleFromCentre(3.1415927f, yaw) + 3.1415927f;
        }
        if (Values->TurnsWithTarget == 1 && Values->FollowsTarget == 1 && targets[Values->Target].Boarder) {
            const tCamTarget& target = targets[Values->Target];
            yaw += -EA::Math::fATan2(target.Direction.Vector.X, target.Direction.Vector.Y);
            if (yaw < 0.0f) {
                yaw += 6.2831855f;
            }
            follows = 1;
        }
        if (Values->TurnsWithBone == 1 && Values->FollowsTarget == 1 && targets[Values->Target].Boarder &&
            Values->Bone != -1) {
            t4Vector direction(0.0f, 100.0f, 0.0f, 0.0f);
            direction = boarderBone(targets[Values->Target].Boarder, Values->Bone) * direction;
            yaw -= EA::Math::fATan2(direction.x(), direction.y());
            follows = 1;
        }
        if (follows && !snap && Values->IsSmooth == 1 && Values->SmoothFrames != 0.0f) {
            yaw = shot->PlaceYaw + angleFromCentre(yaw, shot->PlaceYaw) / Values->SmoothFrames;
        }
        shot->PlaceYaw = yaw;
        rotation.rotate(t3Vector(0.0f, 0.0f, 1.0f), -yaw);
        offset = rotation * offset;
    }
    offset += t3Vector(Values->X, Values->Y, Values->Z);

    t3Vector centre(0.0f, 0.0f, 0.0f);
    if (Values->FollowsTarget) {
        centre = targets[Values->Target].Position;
        offset += centre;
        if (Values->FollowsBone && targets[Values->Target].Boarder) {
            cBoarder* boarder = targets[Values->Target].Boarder;
            if (Values->Bone == -1) {
                offset += xyz(boarderRoot(boarder)) - targets[Values->Target].Position;
            } else {
                offset += xyz(boarderBone(boarder, Values->Bone).Rows[3]);
                offset -= targets[Values->Target].Position;
            }
        }
    }
    if (Values->HasPositionSmoothing) {
        shot->HasPositionSmoothing = CAMSHOTVALUE_1;
        shot->PositionSmoothing = Values->PositionSmoothing;
    } else {
        shot->HasPositionSmoothing = CAMSHOTVALUE_0;
    }
    if (Values->Unknown020) {
        shot->Unknown40 = CAMSHOTVALUE_1;
        shot->Unknown44 = Values->Unknown024;
    } else {
        shot->Unknown40 = CAMSHOTVALUE_0;
    }
    int moved = 0;
    if (Values->StaysBehind) {
        moved = func_00161ED8(&offset, centre, Values->Distance);
    }
    shot->Position = offset;
    return moved;
}
#endif

INCLUDE_ASM("camera/camdata", pushOffGround);
#ifdef SKIP_ASM
// 96.58%: checked against the assembly; the behaviour is the same; the stack layout differs.
// Puts a camera on the ground or wall that is within size of it, size off the surface: above and below as seen towards
// the target, then to the sides. Whether there is one.
extern "C" int pushOffGround(t3Vector* position, t3Vector target, float size)
{
    t4Vector from(*position, 1.0f);
    tIntersectInfo info;
    t4Vector front = !(t4Vector(target, 1.0f) - from);
    t4Vector up(0.0f, 0.0f, 1.0f, 0.0f);
    up = !(up - (up * front) * front);
    up *= size;
    cWorldLine line(from + up, from - up, 0.5f, kIntPrecision_Med);
    if (terrainIntersect(&gCourseData, &line, &info, 0) > 0.0f) {
        *position = xyz(info.Ipos + info.Inorm * size);
        return 1;
    }
    up = up % front;
    line = cWorldLine(from + up, from - up, 0.5f, kIntPrecision_Med);
    if (terrainIntersect(&gCourseData, &line, &info, 0) > 0.0f) {
        *position = xyz(info.Ipos + info.Inorm * size);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/camdata", func_00161ED8);
#ifdef SKIP_ASM
// 92.1%: checked against the assembly; the behaviour is the same; registers and the stack layout differ; agrees with retail when run (300 trials, 95% covered).
// Keeps a camera out of the course on its way from the target, distance away. Whether something was in the way.
extern "C" int func_00161ED8(t3Vector* position, t3Vector target, float distance)
{
    int moved = 0;
    t4Vector from(*position, 1.0f);
    t3Vector& centre = target;
    tIntersectInfo info;
    D_002C47F0++;
    if (centre.Vector.X != 0.0f || centre.Vector.Y != 0.0f || centre.Vector.Z != 0.0f) {
        cWorldLine line(t4Vector(centre, 1.0f), t4Vector(centre, 1.0f) + t4Vector(0.0f, 0.0f, 150.0f, 0.0f), 0.0f,
                        kIntPrecision_High);
        if (terrainIntersect(&gCourseData, &line, &info, 0) > 0.0f && info.Inorm.z() > 0.0f) {
            centre = xyz(info.Ipos + 20.0f * info.Inorm);
        }
        line = cWorldLine(t4Vector(centre, 1.0f), from, 0.0f, kIntPrecision_High);
        if (func_0021F668(&gCourseData, &line, &info)) {
            t4Vector pastHit = from - info.Ipos;
            *position -= xyz((pastHit * info.Inorm) * info.Inorm);
            from = t4Vector(*position, 1.0f);
            line = cWorldLine(t4Vector(centre, 1.0f), from, 0.0f, kIntPrecision_High);
            if (func_0021F668(&gCourseData, &line, &info)) {
                *position = xyz(info.Ipos);
                from = t4Vector(*position, 1.0f);
            }
            if (distance > 500.0f) {
                *position += xyz(info.Inorm * 60.0f);
            } else {
                *position += xyz(info.Inorm * 40.0f);
            }
            moved = 1;
            from = t4Vector(*position, 1.0f);
        }
        if (!moved) {
            if (distance > 500.0f) {
                pushOffGround(position, centre, 60.0f);
            } else {
                pushOffGround(position, centre, 40.0f);
            }
        }
    }
    return moved;
}
#endif

INCLUDE_ASM("camera/camdata", func_00162448__14cUnknown162448fff);
#ifdef SKIP_ASM
void cUnknown162448::func_00162448(float a, float b, float c)
{
    Unknown118->Unknown38 = a;
    Unknown118->Unknown64 = b;
    Unknown118->Unknown90 = c;
}
#endif

INCLUDE_ASM("camera/camdata", _GLOBAL_$I$func_00160D98__8tCamDataP8tCamShotP10tCamTargeti);

#ifdef SKIP_ASM
// The unit's small variables.
int D_002C47F0 = 0;
#endif
