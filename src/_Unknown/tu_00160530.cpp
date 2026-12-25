#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
#include "camera/camera.h"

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
INCLUDE_ASM("_Unknown/tu_00160530", __9CamCameraPCcPPvT2);
#ifdef SKIP_ASM
CamCamera::CamCamera(const char* name, void** file, void** fallback)
{
    Data = static_cast<tCamDataPair*>(func_00160AA0(name, file, fallback, 0));
}
#endif

INCLUDE_ASM("_Unknown/tu_00160530", func_00160570__9CamCamera);
#ifdef SKIP_ASM
tCamData* CamCamera::func_00160570()
{
    tCamDataView* data = reinterpret_cast<tCamDataView*>(Data);
    data->Values = data;
    return reinterpret_cast<tCamData*>(data);
}
#endif

INCLUDE_ASM("_Unknown/tu_00160530", func_00160580__9CamCamera);
#ifdef SKIP_ASM
tCamLook* CamCamera::func_00160580()
{
    tCamLookView* look = reinterpret_cast<tCamLookView*>(reinterpret_cast<tCamDataView*>(Data)->Look);
    look->Values = look;
    return reinterpret_cast<tCamLook*>(look);
}
#endif


INCLUDE_ASM("_Unknown/tu_00160530", _GLOBAL_$I$__9CamCameraPCcPPvT2);

// No C++: this file's copy of ~CamCamera, whose name another address has, so the compiled one can't be paired with it.
INCLUDE_ASM("_Unknown/tu_00160530", func_001605F0);
// compiled as: _$_9CamCamera

// No C++: this file's copy of ~cOfflineObject, whose name another address has, so the compiled one can't be paired with it.
INCLUDE_ASM("_Unknown/tu_00160530", func_001605F8);
// compiled as: _$_14cOfflineObject

INCLUDE_ASM("_Unknown/tu_00160530", func_00160620__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_00160620(void* block)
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
