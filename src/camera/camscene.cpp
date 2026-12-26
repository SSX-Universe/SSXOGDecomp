#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
#include "camera/camera.h"
#include "sound/asyncsys.h"
#endif

// SSX Tricky's CamScene. Descriptive file name (the real one isn't known).
INCLUDE_ASM("camera/camscene", __8CamScenePCcPPvT2);
#ifdef SKIP_ASM
CamScene::CamScene(const char* name, void** file, void** fallback)
{
    Data = static_cast<tCamSceneData*>(find(name, file, fallback, kCamRecord_Scene));
}
#endif

INCLUDE_ASM("camera/camscene", _GLOBAL_$I$__8CamScenePCcPPvT2);

// No C++: this file's copy of ~CamScene, whose name another address has, so the compiled one can't be paired with it.
INCLUDE_ASM("camera/camscene", func_00163ED0);
// compiled as: _$_8CamScene

// No C++: this file's copy of ~cOfflineObject, whose name another address has, so the compiled one can't be paired with it.
INCLUDE_ASM("camera/camscene", func_00163ED8);
// compiled as: _$_14cOfflineObject

INCLUDE_ASM("camera/camscene", camSceneFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void camSceneFreeBlock(void* block)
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
