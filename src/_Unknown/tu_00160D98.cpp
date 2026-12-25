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
float func_0015BEC0(float angle, float centre); // how far one angle is from another, less than half a turn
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

INCLUDE_ASM("_Unknown/tu_00160D98", func_00160D98__8tCamDataP8tCamShotP10tCamTargeti);
#ifdef SKIP_ASM
// 73.2%: from SSX Tricky's func_0016E900, changed to this game's assembly (no stage areas and no shaking here).
// Places the shot's camera: behind the target it follows, or where the file says. snap: at once, not smoothly. Whether
// the course was in the way.
int tCamData::func_00160D98(tCamShot* shot, tCamTarget* targets, int snap)
{
    shot->Unknown30 = CAMSHOTVALUE_0;
    t3Vector offset(0.0f, 0.0f, 0.0f);
    if (Unknown11C->Unknown0C8) {
        int follows = 0;
        float distance = Unknown11C->Unknown0CC;
        if (Unknown11C->Unknown000 == 1 && targets[Unknown11C->Unknown004].Boarder) {
            distance += Unknown11C->Unknown0D0 * boarderSize(targets[Unknown11C->Unknown004].Boarder);
        }
        offset += t3Vector(0.0f, -distance, 0.0f);
        t3Matrix rotation = t3Matrix::Identity;
        float pitch = Unknown11C->Unknown100;
        if (Unknown11C->Unknown0F8 == 1 && Unknown11C->Unknown000 == 1 && targets[Unknown11C->Unknown004].Boarder) {
            shot->Unknown30 = CAMSHOTVALUE_1;
            shot->Unknown24 = targets[Unknown11C->Unknown004].Direction;
            float x = getComponent(targets[Unknown11C->Unknown004].Direction, 0);
            float y = getComponent(targets[Unknown11C->Unknown004].Direction, 1);
            float z = getComponent(targets[Unknown11C->Unknown004].Direction, 2);
            float length = EA::Math::fSqrt(x * x + y * y);
            if (length > 0.1f) {
                float slope = 3.1415927f / 2.0f - EA::Math::fATan2(length, z);
                slope /= z < 0.0f ? Unknown11C->Unknown114 : Unknown11C->Unknown118;
                pitch += slope;
                if (Unknown11C->Unknown108) {
                    if (pitch < Unknown11C->Unknown10C) {
                        pitch = Unknown11C->Unknown10C;
                    } else if (pitch > Unknown11C->Unknown110) {
                        pitch = Unknown11C->Unknown110;
                    }
                }
                follows = 1;
            }
        }
        if (Unknown11C->Unknown0FC == 1 && Unknown11C->Unknown000 == 1 && targets[Unknown11C->Unknown004].Boarder &&
            Unknown11C->Unknown02C != -1) {
            t4Vector direction(0.0f, 100.0f, 0.0f, 0.0f);
            direction = boarderBone(targets[Unknown11C->Unknown004].Boarder, Unknown11C->Unknown02C) * direction;
            pitch += EA::Math::fATan2(direction.z(),
                                      EA::Math::fSqrt(direction.x() * direction.x() + direction.y() * direction.y()));
            follows = 1;
        }
        if (follows && !snap && Unknown11C->Unknown010 == 1 && Unknown11C->Unknown014 != 0.0f) {
            pitch = shot->Unknown50 + (pitch - shot->Unknown50) / Unknown11C->Unknown014;
        }
        shot->Unknown50 = pitch;
        rotation.rotate(t3Vector(1.0f, 0.0f, 0.0f), -pitch);
        offset = rotation * offset;

        follows = 0;
        rotation = t3Matrix::Identity;
        float yaw = Unknown11C->Unknown0DC;
        if (Unknown11C->Unknown0E0 == 1 && boarderReversed(targets[Unknown11C->Unknown004].Boarder)) {
            yaw = func_0015BEC0(3.1415927f, yaw) + 3.1415927f;
        }
        if (Unknown11C->Unknown0D4 == 1 && Unknown11C->Unknown000 == 1 && targets[Unknown11C->Unknown004].Boarder) {
            const tCamTarget& target = targets[Unknown11C->Unknown004];
            yaw += -EA::Math::fATan2(target.Direction.Vector.X, target.Direction.Vector.Y);
            if (yaw < 0.0f) {
                yaw += 6.2831855f;
            }
            follows = 1;
        }
        if (Unknown11C->Unknown0D8 == 1 && Unknown11C->Unknown000 == 1 && targets[Unknown11C->Unknown004].Boarder &&
            Unknown11C->Unknown02C != -1) {
            t4Vector direction(0.0f, 100.0f, 0.0f, 0.0f);
            direction = boarderBone(targets[Unknown11C->Unknown004].Boarder, Unknown11C->Unknown02C) * direction;
            yaw -= EA::Math::fATan2(direction.x(), direction.y());
            follows = 1;
        }
        if (follows && !snap && Unknown11C->Unknown010 == 1 && Unknown11C->Unknown014 != 0.0f) {
            yaw = shot->Unknown4C + func_0015BEC0(yaw, shot->Unknown4C) / Unknown11C->Unknown014;
        }
        shot->Unknown4C = yaw;
        rotation.rotate(t3Vector(0.0f, 0.0f, 1.0f), -yaw);
        offset = rotation * offset;
    }
    // The position's x, y and z are at 0x38, 0x64 and 0x90 here (camera.h's names for them are 4 higher).
    const char* values = reinterpret_cast<const char*>(Unknown11C);
    offset += t3Vector(*reinterpret_cast<const float*>(values + 0x38), *reinterpret_cast<const float*>(values + 0x64),
                       *reinterpret_cast<const float*>(values + 0x90));

    t3Vector centre(0.0f, 0.0f, 0.0f);
    if (Unknown11C->Unknown000) {
        centre += targets[Unknown11C->Unknown004].Position;
        offset += centre;
        if (Unknown11C->Unknown028 && targets[Unknown11C->Unknown004].Boarder) {
            cBoarder* boarder = targets[Unknown11C->Unknown004].Boarder;
            if (Unknown11C->Unknown02C == -1) {
                offset += xyz(boarderRoot(boarder)) - targets[Unknown11C->Unknown004].Position;
            } else {
                offset += xyz(boarderBone(boarder, Unknown11C->Unknown02C).Rows[3]);
                offset -= targets[Unknown11C->Unknown004].Position;
            }
        }
    }
    if (Unknown11C->Unknown018) {
        shot->Unknown38 = CAMSHOTVALUE_1;
        shot->Unknown3C = Unknown11C->Unknown01C;
    } else {
        shot->Unknown38 = CAMSHOTVALUE_0;
    }
    if (Unknown11C->Unknown020) {
        shot->Unknown40 = CAMSHOTVALUE_1;
        shot->Unknown44 = Unknown11C->Unknown024;
    } else {
        shot->Unknown40 = CAMSHOTVALUE_0;
    }
    int moved = 0;
    if (Unknown11C->Unknown0C8) {
        moved = func_00161ED8(&offset, centre, Unknown11C->Unknown0CC);
    }
    shot->Unknown00 = offset;
    return moved;
}
#endif

INCLUDE_ASM("_Unknown/tu_00160D98", pushOffGround);
#ifdef SKIP_ASM
// 96.6%: from SSX Tricky's func_0016FB08.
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

INCLUDE_ASM("_Unknown/tu_00160D98", func_00161ED8);
#ifdef SKIP_ASM
// 83.9%: from SSX Tricky's func_0016FE60; the search's size is 60 here where Tricky has 100.
// Keeps a camera out of the course on its way from the target, distance away. Whether something was in the way.
extern "C" int func_00161ED8(t3Vector* position, t3Vector target, float distance)
{
    int moved = 0;
    t4Vector from(*position, 1.0f);
    t3Vector centre = target;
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

INCLUDE_ASM("_Unknown/tu_00160D98", func_00162448__14cUnknown162448fff);
#ifdef SKIP_ASM
void cUnknown162448::func_00162448(float a, float b, float c)
{
    Unknown118->Unknown38 = a;
    Unknown118->Unknown64 = b;
    Unknown118->Unknown90 = c;
}
#endif

INCLUDE_ASM("_Unknown/tu_00160D98", _GLOBAL_$I$func_00160D98__8tCamDataP8tCamShotP10tCamTargeti);
