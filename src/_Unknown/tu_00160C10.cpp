#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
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

INCLUDE_ASM("_Unknown/tu_00160C10", _GLOBAL_$I$__11CamDirectorPCcPPvT2);

INCLUDE_ASM("_Unknown/tu_00160C10", _$_11CamDirector);

// No C++: this file's copy of ~cOfflineObject, whose name another address has, so the compiled one can't be paired with it.
INCLUDE_ASM("_Unknown/tu_00160C10", func_00160CB0);
// compiled as: _$_14cOfflineObject

INCLUDE_ASM("_Unknown/tu_00160C10", func_00160CD8__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_00160CD8(void* block)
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
