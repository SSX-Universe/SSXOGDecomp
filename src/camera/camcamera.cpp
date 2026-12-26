#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
#include "camera/camera.h"
#include "sound/asyncsys.h"

// The two halves of a camera's record as this game lays them out (descriptive names): each half keeps a pointer
// to its own start.
struct tCamDataView {
    /* 0x000 */ char Unknown000[0x118];
    /* 0x118 */ tCamDataView* Values;
    /* 0x11C */ char Look[0x44];
};
struct tCamLookView {
    /* 0x00 */ char Unknown00[0x44];
    /* 0x44 */ tCamLookView* Values;
};
#endif

// SSX Tricky's CamCamera (the camera of a name). Descriptive file name (the real one isn't known).
INCLUDE_ASM("camera/camcamera", __9CamCameraPCcPPvT2);
#ifdef SKIP_ASM
CamCamera::CamCamera(const char* name, void** file, void** fallback)
{
    Data = static_cast<tCamDataPair*>(find(name, file, fallback, 0));
}
#endif

INCLUDE_ASM("camera/camcamera", getPosition__9CamCamera);
#ifdef SKIP_ASM
tCamData* CamCamera::getPosition()
{
    tCamDataView* data = reinterpret_cast<tCamDataView*>(Data);
    data->Values = data;
    return reinterpret_cast<tCamData*>(data);
}
#endif

INCLUDE_ASM("camera/camcamera", getLook__9CamCamera);
#ifdef SKIP_ASM
tCamLook* CamCamera::getLook()
{
    tCamLookView* look = reinterpret_cast<tCamLookView*>(reinterpret_cast<tCamDataView*>(Data)->Look);
    look->Values = look;
    return reinterpret_cast<tCamLook*>(look);
}
#endif


INCLUDE_ASM("camera/camcamera", _GLOBAL_$I$__9CamCameraPCcPPvT2);

// No C++: this file's copy of ~CamCamera, whose name another address has, so the compiled one can't be paired with it.
INCLUDE_ASM("camera/camcamera", func_001605F0);
// compiled as: _$_9CamCamera

// No C++: this file's copy of ~cOfflineObject, whose name another address has, so the compiled one can't be paired with it.
INCLUDE_ASM("camera/camcamera", func_001605F8);
// compiled as: _$_14cOfflineObject

INCLUDE_ASM("camera/camcamera", camCameraFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void camCameraFreeBlock(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
