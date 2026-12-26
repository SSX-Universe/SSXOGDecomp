// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef INTERSECT_INTERSECT_H
#define INTERSECT_INTERSECT_H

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

// The nearest hit on the terrain and on the instances with a surface type, or -1. hint is filled with the terrain
// patch that was hit.
float terrainIntersect(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info, tIntHint* hint);
// The first hit on an instance without a surface type, or -1.
float staticObjectIntersect(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info);

bool testSolidHit(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info);
float instanceIntersect(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info, tInstanceRecord* inst);

#endif /* INTERSECT_INTERSECT_H */
