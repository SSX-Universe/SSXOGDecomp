#include "common.h"
#ifdef SKIP_ASM
#include "camera/camera.h"

// The camera director of a name (SSX Tricky's camera/camdirector.h; only what this file uses).
struct tCamDirectorData;
class CamDirector : public cOfflineObject {
public:
    CamDirector(const char* name, void** file, void** fallback);

    /* 0x4 */ tCamDirectorData* Data;
};
#endif

// SSX Tricky's CamDirector. Descriptive file name (the real one isn't known).
INCLUDE_ASM("_Unknown/tu_00160C10", __11CamDirectorPCcPPvT2);
#ifdef SKIP_ASM
CamDirector::CamDirector(const char* name, void** file, void** fallback)
{
    Data = static_cast<tCamDirectorData*>(func_00160AA0(name, file, fallback, 2));
}
#endif

INCLUDE_ASM("_Unknown/tu_00160C10", func_00160C50);

INCLUDE_ASM("_Unknown/tu_00160C10", func_00160CA8);

INCLUDE_ASM("_Unknown/tu_00160C10", func_00160CB0);

INCLUDE_ASM("_Unknown/tu_00160C10", func_00160CD8);
