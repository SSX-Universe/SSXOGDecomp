// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef UNKNOWN_TU_00257DC0_H
#define UNKNOWN_TU_00257DC0_H

#include "common.h"
#include "math/vector.h"

// Tricky's versions of SSX 3's intersect/intersect.cpp: intersection tests against the whole course.

class cAIUnknownRefItem;
class cCourseData;
class cWorldIntersectType;
struct bxSphereTree;
struct tBoarderRenderVector;
struct tInstanceRecord;
struct tIntHint;

// Kinds of what was hit (unnamed): of the terrain or an instance with a surface type (0), an instance without one (1),
// an animated mesh (2), nothing (3).
enum tUnknown2E0 { tUnknown2E0_0, tUnknown2E0_1, tUnknown2E0_2, tUnknown2E0_3 };

// What an intersection hit (SSX 3 name; Tricky's is smaller). Size 0x40.
struct tIntersectInfo {
    /* 0x00 */ tUnknown2E0 HitType;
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

#endif /* UNKNOWN_TU_00257DC0_H */
