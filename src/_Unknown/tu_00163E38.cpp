#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
#include "camera/camera.h"
#endif

// SSX Tricky's CamScene. Descriptive file name (the real one isn't known).
INCLUDE_ASM("_Unknown/tu_00163E38", __8CamScenePCcPPvT2);
#ifdef SKIP_ASM
CamScene::CamScene(const char* name, void** file, void** fallback)
{
    Data = static_cast<tCamSceneData*>(func_00160AA0(name, file, fallback, 5));
}
#endif

INCLUDE_ASM("_Unknown/tu_00163E38", _GLOBAL_$I$__8CamScenePCcPPvT2);

// No C++: this file's copy of ~CamScene, whose name another address has, so the compiled one can't be paired with it.
INCLUDE_ASM("_Unknown/tu_00163E38", func_00163ED0);
// compiled as: _$_8CamScene

// No C++: this file's copy of ~cOfflineObject, whose name another address has, so the compiled one can't be paired with it.
INCLUDE_ASM("_Unknown/tu_00163E38", func_00163ED8);
// compiled as: _$_14cOfflineObject

INCLUDE_ASM("_Unknown/tu_00163E38", func_00163F00__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_00163F00(void* block)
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
