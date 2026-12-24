#include "common.h"
#ifdef SKIP_ASM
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

INCLUDE_ASM("_Unknown/tu_00163E38", func_00163E78);

INCLUDE_ASM("_Unknown/tu_00163E38", func_00163ED0);

INCLUDE_ASM("_Unknown/tu_00163E38", func_00163ED8);

INCLUDE_ASM("_Unknown/tu_00163E38", func_00163F00);
