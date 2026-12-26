#include "ai/boarderstate.h"
#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "realmem.h"
#include "camera/camregion.h"
#include "ui/overlaycolours.h"
#include "math/matrix3.h"
#include "sound/asyncsys.h"

float angleFromCentre(float angle, float centre); // how far one angle is from another, less than half a turn
int func_001777D0(int which, t4Vector* position, float* angle);
t3Vector func_00102F80(const t3Vector& v, float scale); // every component times scale


// An inline function: with the length written in place, GCC makes a 0 or 1 of the comparison first.
static inline float distance(const t3Vector& a, const t3Vector& b) { return ~(a - b); }
#endif

// SSX Tricky's CamRegion. Descriptive file name (the real one isn't known).
INCLUDE_ASM("camera/camregion", __9CamRegionPCcPPvT2);
#ifdef SKIP_ASM
CamRegion::CamRegion(const char* name, void** file, void** fallback)
{
    Data = static_cast<tCamRegionData*>(find(name, file, fallback, 4));
}
#endif

INCLUDE_ASM("camera/camregion", isInState__9CamRegionP10tCamTarget);
#ifdef SKIP_ASM
// Whether the region's target is in the state the region is for.
int CamRegion::isInState(tCamTarget* targets)
{
    if (Data->IsForJump) {
        cBoarder* boarder = targets[Data->Target].Boarder;
        if (boarder) {
            cAirPredictor* landing = &boarder->AirPredictor;
            if (landing->AirTimeLeft > 0.33f &&
                distance(reinterpret_cast<const t3Vector&>(landing->GuessLandPosition),
                         targets[Data->Target].Position) >= Data->LandDistance) {
                return 1;
            }
        }
    } else if (Data->IsForWipeout) {
        cBoarder* boarder = targets[Data->Target].Boarder;
        if (boarder && (boarder->getMotion() == MS_Wipeout || boarder->getMotion() == MS_WipeoutRecover)) {
            return 1;
        }
    } else {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/camregion", isTargetInside__9CamRegionP10tCamTarget);
#ifdef SKIP_ASM
// Whether the region's target is inside it, and in the state it is for.
int CamRegion::isTargetInside(tCamTarget* targets)
{
    Data->Values = reinterpret_cast<tCamDataValues*>(Data);
    t3Vector position;
    position.Vector.X = Data->X;
    position.Vector.Y = Data->Y;
    position.Vector.Z = Data->Z;
    if (Data->IsCylinder) {
        t3Vector offset = position - targets[Data->Target].Position;
        float half = Data->Length * 0.5f;
        float limit = half;
        if (limit < Data->Radius) {
            limit = Data->Radius;
        }
        if (!(EA::Math::fAbs(offset.Vector.X) <= limit) || !(EA::Math::fAbs(offset.Vector.Y) <= limit) ||
            !(EA::Math::fAbs(offset.Vector.Z) <= limit)) {
            return 0;
        }
                t3Matrix rotation;
        rotation.setIdentity();
        rotation.rotate(t3Vector(0.0f, 0.0f, 1.0f), Data->Yaw);
        rotation.rotate(t3Vector(0.0f, 1.0f, 0.0f), Data->Pitch);
        t3Vector axis = rotation * t3Vector(half, 0.0f, 0.0f);
        float amount =
            (offset.Vector.X * axis.Vector.X + offset.Vector.Y * axis.Vector.Y + offset.Vector.Z * axis.Vector.Z) /
            (half * half);
        if (!(EA::Math::fAbs(amount) <= 1.0f)) {
            return 0;
        }
        offset = offset - t3Vector(amount * axis.Vector.X, amount * axis.Vector.Y, amount * axis.Vector.Z);
        if (!(EA::Math::fAbs(offset.Vector.X) <= Data->Radius) || !(EA::Math::fAbs(offset.Vector.Y) <= Data->Radius) ||
            !(EA::Math::fAbs(offset.Vector.Z) <= Data->Radius)) {
            return 0;
        }
        if (~offset < Data->Radius) {
            return isInState(targets);
        }
    } else {
        t3Vector offset = position - targets[Data->Target].Position;
        if (!(EA::Math::fAbs(offset.Vector.X) <= Data->Radius) || !(EA::Math::fAbs(offset.Vector.Y) <= Data->Radius) ||
            !(EA::Math::fAbs(offset.Vector.Z) <= Data->Radius)) {
            return 0;
        }
        if (~offset < Data->Radius) {
            return isInState(targets);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/camregion", check__9CamRegionP10tCamTargetT1i);
#ifdef SKIP_ASM
// By kind: 0 when the target has come into the region, 1 when it has left it and 2 while it is inside. others are the
// targets a frame ago.
int CamRegion::check(tCamTarget* targets, tCamTarget* others, int kind)
{
    if (kind == 0) {
        if (isTargetInside(targets) && !isTargetInside(others)) {
            return 1;
        }
    } else if (kind == 1) {
        if (isTargetInside(others) && !isTargetInside(targets)) {
            return 1;
        }
    } else if (kind == 2) {
        return isTargetInside(targets);
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/camregion", _GLOBAL_$I$__9CamRegionPCcPPvT2);

INCLUDE_ASM("camera/camregion", _$_9CamRegion);

// No C++: this file's copy of ~cOfflineObject, whose name another address has, so the compiled one can't be paired with it.
INCLUDE_ASM("camera/camregion", func_00163D78);
// compiled as: _$_14cOfflineObject

INCLUDE_ASM("camera/camregion", camRegionDot);
#ifdef SKIP_ASM
// This file's out-of-line copy of the dot product of two vectors.
extern "C" float camRegionDot(const float* a, const float* b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}
#endif

INCLUDE_ASM("camera/camregion", camRegionFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void camRegionFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
