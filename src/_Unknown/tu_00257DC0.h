// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef UNKNOWN_TU_00257DC0_H
#define UNKNOWN_TU_00257DC0_H

#include "common.h"
#include "math/vector.h"

// Tricky's versions of SSX 3's intersect/intersect.cpp: intersection tests against the whole course.

struct tInstanceRecord;
class cCourseData;
class cWorldIntersectType;
struct bxSphereTree;
struct tBoarderRenderVector;
struct tInstanceRecord;
struct tIntHint;

// A collision, or the reason for a fall. SSX 3's name; the member names too.
struct tCollideInfo {
    /* 0x00 */ t4Vector Pos;
    /* 0x10 */ t4Vector Direct; // the way it was moving
    /* 0x20 */ t4Vector Reflect; // the normal of what was hit; between two riders, the direction to the other one
    /* 0x30 */ float Vel; // the speed: all of it or the part along the normal, which can be negative
};

// What a test hit. SSX Tricky's names (ANIMATED is descriptive there).
enum eHitType {
    kHITTYPE_TERRAIN = 0, // the terrain, or an instance with a surface type
    kHITTYPE_MODEL = 1, // an instance without a surface type
    kHITTYPE_ANIMATED = 2, // an animated mesh
    kHITTYPE_NONE = 3
};

// What an intersection hit (SSX 3 name; Tricky's is smaller). Size 0x40.
struct tIntersectInfo {
    /* 0x00 */ eHitType HitType;
    /* 0x10 */ t4Vector Ipos;
    /* 0x20 */ t4Vector Inorm;
    /* 0x30 */ bxSphereTree* SphTree;
    /* 0x34 */ int Stype; // the surface type
    /* 0x38 */ tInstanceRecord* Inst;
};

// The height, surface type and normal of the terrain at a point, which is looked for over the groups' whole height.
int func_00259030(cCourseData* table, const t4Vector& position, float* height, int* surface, t4Vector* normal);
// The nearest point on a rail of the inodes within 300 of a point: its position, direction and surface type. The third
// argument isn't read.
bool func_00259330(cCourseData* table, const t4Vector& position, const t4Vector& direction, tIntersectInfo* info);
// The nearest hit on the terrain and on the instances with a surface type, or -1. hint is filled with the terrain
// patch that was hit.
float terrainIntersect(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info, tIntHint* hint);
// The first hit on an instance without a surface type, or -1.
float staticObjectIntersect(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info);
// The nearest hit on one instance, or -1.
float func_0025BF48(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info, tInstanceRecord* inst);
// Whether anything solid is hit.
bool func_0025C690(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info);
// Keeps the three brightest lights: values, colours and directions are in rising order of brightness.
void func_0025A028(float* values, tBoarderRenderVector* colours, t4Vector* directions, const t4Vector* direction,
                   const tBoarderRenderVector* colour);
// Puts a light's brightness in place of the lowest of four if it is higher: the index of it, or -1.
int func_0025AF70(float* values, const tBoarderRenderVector* colour);

#endif /* UNKNOWN_TU_00257DC0_H */
