#include "common.h"
#ifdef SKIP_ASM
#include "realmem.h"
#include "camera/camregion.h"
#include "ui/overlaycolours.h"
#include "math/matrix3.h"

float func_0015BEC0(float angle, float centre); // how far one angle is from another, less than half a turn
int func_001777D0(int which, t4Vector* position, float* angle);
t3Vector func_00102F80(const t3Vector& v, float scale); // every component times scale

// The rider as the region test reads it (src/ai/boarder.h is still SSX Tricky's layout).
struct tCamRiderView {
    /* 0x0000 */ char Unknown0000[0x34C];
    /* 0x034C */ int Unknown34C; // the motion state
    /* 0x0350 */ char Unknown0350[0x8300 - 0x350];
    /* 0x8300 */ struct tPlace {
        int Unknown00;
        int Unknown04;
        float Unknown08;
        int Unknown0C;
        t3Vector Unknown10;
    } Unknown8300;

    int getState() { return Unknown34C; }
};

// An inline function: with the length written in place, GCC makes a 0 or 1 of the comparison first.
static inline float distance(const t3Vector& a, const t3Vector& b) { return ~(a - b); }
#endif

// SSX Tricky's CamRegion. Descriptive file name (the real one isn't known).
INCLUDE_ASM("_Unknown/tu_00163428", __9CamRegionPCcPPvT2);
#ifdef SKIP_ASM
CamRegion::CamRegion(const char* name, void** file, void** fallback)
{
    Data = static_cast<tCamRegionData*>(func_00160AA0(name, file, fallback, 4));
}
#endif

INCLUDE_ASM("_Unknown/tu_00163428", func_00163468__9CamRegionP10tCamTarget);
#ifdef SKIP_ASM
// Whether the region's target is in the state the region is for.
int CamRegion::func_00163468(tCamTarget* targets)
{
    if (Data->Unknown184) {
        tCamRiderView* boarder = reinterpret_cast<tCamRiderView*>(targets[Data->Unknown154].Boarder);
        if (boarder) {
            tCamRiderView::tPlace* place = &boarder->Unknown8300;
            if (place->Unknown08 > 0.33f &&
                distance(place->Unknown10, targets[Data->Unknown154].Position) >= Data->Unknown188) {
                return 1;
            }
        }
    } else if (Data->Unknown18C) {
        tCamRiderView* boarder = reinterpret_cast<tCamRiderView*>(targets[Data->Unknown154].Boarder);
        if (boarder && (boarder->getState() == 5 || boarder->getState() == 6)) {
            return 1;
        }
    } else {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00163428", func_00163570__9CamRegionP10tCamTarget);
#ifdef SKIP_ASM
// 90.37%: checked against the assembly; the calls, stores and offsets are retail's (member names keep SSX Tricky's
// offsets, 4 more than here) except the rotation, which retail does in line. No stage area and no added turn in this
// game.
// Whether the region's target is inside it, and in the state it is for.
int CamRegion::func_00163570(tCamTarget* targets)
{
    Data->Unknown11C = Data;
    t3Vector position;
    position.Vector.X = Data->Unknown03C;
    position.Vector.Y = Data->Unknown068;
    position.Vector.Z = Data->Unknown094;
    if (Data->Unknown174) {
        t3Vector offset = position - targets[Data->Unknown154].Position;
        float half = Data->Unknown178 * 0.5f;
        float limit = half;
        if (limit < Data->Unknown150) {
            limit = Data->Unknown150;
        }
        if (!(fabsf(offset.Vector.X) <= limit) || !(fabsf(offset.Vector.Y) <= limit) ||
            !(fabsf(offset.Vector.Z) <= limit)) {
            return 0;
        }
        float angle = Data->Unknown17C;
        t3Matrix rotation = t3Matrix::Identity;
        rotation.rotate(t3Vector(0.0f, 0.0f, 1.0f), angle);
        rotation.rotate(t3Vector(0.0f, 1.0f, 0.0f), Data->Unknown180);
        t3Vector axis = rotation * t3Vector(half, 0.0f, 0.0f);
        float amount =
            (offset.Vector.X * axis.Vector.X + offset.Vector.Y * axis.Vector.Y + offset.Vector.Z * axis.Vector.Z) /
            (half * half);
        if (!(fabsf(amount) <= 1.0f)) {
            return 0;
        }
        offset = offset - t3Vector(axis.Vector.X * amount, axis.Vector.Y * amount, axis.Vector.Z * amount);
        if (!(fabsf(offset.Vector.X) <= Data->Unknown150) || !(fabsf(offset.Vector.Y) <= Data->Unknown150) ||
            !(fabsf(offset.Vector.Z) <= Data->Unknown150)) {
            return 0;
        }
        if (~offset < Data->Unknown150) {
            return func_00163468(targets);
        }
    } else {
        t3Vector offset = position - targets[Data->Unknown154].Position;
        if (!(fabsf(offset.Vector.X) <= Data->Unknown150) || !(fabsf(offset.Vector.Y) <= Data->Unknown150) ||
            !(fabsf(offset.Vector.Z) <= Data->Unknown150)) {
            return 0;
        }
        if (~offset < Data->Unknown150) {
            return func_00163468(targets);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00163428", func_00163C68__9CamRegionP10tCamTargetT1i);
#ifdef SKIP_ASM
// By kind: 0 when the target has come into the region, 1 when it has left it and 2 while it is inside. others are the
// targets a frame ago.
int CamRegion::func_00163C68(tCamTarget* targets, tCamTarget* others, int kind)
{
    if (kind == 0) {
        if (func_00163570(targets) && !func_00163570(others)) {
            return 1;
        }
    } else if (kind == 1) {
        if (func_00163570(others) && !func_00163570(targets)) {
            return 1;
        }
    } else if (kind == 2) {
        return func_00163570(targets);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00163428", _GLOBAL_$I$__9CamRegionPCcPPvT2);

INCLUDE_ASM("_Unknown/tu_00163428", _$_9CamRegion);

// No C++: this file's copy of ~cOfflineObject, whose name another address has, so the compiled one can't be paired with it.
INCLUDE_ASM("_Unknown/tu_00163428", func_00163D78);
// compiled as: _$_14cOfflineObject

INCLUDE_ASM("_Unknown/tu_00163428", func_00163DA0);
#ifdef SKIP_ASM
// This file's out-of-line copy of the dot product of two vectors.
extern "C" float func_00163DA0(const float* a, const float* b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}
#endif

INCLUDE_ASM("_Unknown/tu_00163428", func_00163DD0__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_00163DD0(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
