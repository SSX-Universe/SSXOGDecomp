#include "common.h"
#include "realmem.h"
#include "sound/soundsys.h"

#include "snd.h"
#include "sndsysopts.h"

INCLUDE_ASM("sound/soundsys", func_00208620__Fv);
#ifdef SKIP_ASM
// A callback the constructor gives the sound library.
int func_00208620()
{
    return 0;
}
#endif

INCLUDE_ASM("sound/soundsys", __9cSoundSys);
#ifdef SKIP_ASM
// Starts the sound library on the object's own heap.
cSoundSys::cSoundSys()
{
    SoundSys = this;
    SNDSYS_vectortoreal();
    SNDSYSOPTS opts;
    SNDSYS_getopts(&opts);
    opts.vec.Unknown00 = func_00208620;
    opts.set.outputrate = opts.cap.outputratemax;
    opts.set.voicesmaincpu = 16;
    opts.set.loadiopmodules = 0;
    SNDSYS_setopts(&opts);
    SNDSYSI_init(this, sizeof(mHeap), 6);
}
#endif

INCLUDE_ASM("sound/soundsys", _$_9cSoundSys);
#ifdef SKIP_ASM
// Shuts the sound library down.
cSoundSys::~cSoundSys()
{
    SNDSYS_restore();
}
#endif

INCLUDE_ASM("sound/soundsys", soundSysFreeBlock__FPv);
#ifdef SKIP_ASM
// The same code as operator delete (the block goes back to the pool it lies in). Nothing in this file calls it:
// the destructor calls __builtin_delete.
void soundSysFreeBlock(void* block)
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
