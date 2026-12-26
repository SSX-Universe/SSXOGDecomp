#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
#include "camera/camera.h"
#include "sound/asyncsys.h"

#endif

// SSX Tricky's CamCamera (the camera of a name). Descriptive file name (the real one isn't known).
INCLUDE_ASM("camera/camcamera", __9CamCameraPCcPPvT2);
#ifdef SKIP_ASM
CamCamera::CamCamera(const char* name, void** file, void** fallback)
{
    Data = static_cast<tCamDataPair*>(find(name, file, fallback, kCamRecord_Camera));
}
#endif

INCLUDE_ASM("camera/camcamera", getPosition__9CamCamera);
#ifdef SKIP_ASM
// The half that says where the camera is.
tCamData* CamCamera::getPosition()
{
    tCamDataPair* data = Data;
    data->Values = &data->OwnValues;
    return data;
}
#endif

INCLUDE_ASM("camera/camcamera", getLook__9CamCamera);
#ifdef SKIP_ASM
// The half that says where the camera looks.
tCamLook* CamCamera::getLook()
{
    tCamLook* look = &Data->Look;
    look->Values = &look->OwnValues;
    return look;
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
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
