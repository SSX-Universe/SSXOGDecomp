#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
#include "camera/camera.h"
#include "sound/asyncsys.h"

// The camera director of a name (SSX Tricky's camera/camdirector.h; only what this file uses).
struct tCamDirectorData;
class CamDirector : public cOfflineObject {
public:
    CamDirector(const char* name, void** file, void** fallback);

    /* 0x4 */ tCamDirectorData* Data;
};
#endif

// SSX Tricky's CamDirector. Descriptive file name (the real one isn't known).
INCLUDE_ASM("camera/camdirector", __11CamDirectorPCcPPvT2);
#ifdef SKIP_ASM
CamDirector::CamDirector(const char* name, void** file, void** fallback)
{
    Data = static_cast<tCamDirectorData*>(find(name, file, fallback, 2));
}
#endif

INCLUDE_ASM("camera/camdirector", _GLOBAL_$I$__11CamDirectorPCcPPvT2);

INCLUDE_ASM("camera/camdirector", _$_11CamDirector);

// No C++: this file's copy of ~cOfflineObject, whose name another address has, so the compiled one can't be paired with it.
INCLUDE_ASM("camera/camdirector", func_00160CB0);
// compiled as: _$_14cOfflineObject

INCLUDE_ASM("camera/camdirector", camDirectorFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void camDirectorFreeBlock(void* block)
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
