#include "common.h"
#ifdef SKIP_ASM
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


INCLUDE_ASM("_Unknown/tu_00160530", func_00160598);

INCLUDE_ASM("_Unknown/tu_00160530", func_001605F0);

INCLUDE_ASM("_Unknown/tu_00160530", func_001605F8);

INCLUDE_ASM("_Unknown/tu_00160530", func_00160620);
