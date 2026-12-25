#include "common.h"
#include "realmem.h"
#include "sound/soundsys.h"

// The sound library's options in this game's version of the library: 0x50 bytes (Tricky's SNDSYSOPTS is 0x108).
// Only the members the constructor touches are known. (The real name isn't known.)
struct tSndSysOpts { // descriptive name
    /* 0x00 */ unsigned short Unknown00;
    /* 0x02 */ unsigned short Unknown02;
    /* 0x04 */ char Unknown04[0x1A];
    /* 0x1E */ short Unknown1E;
    /* 0x20 */ char Unknown20;
    /* 0x21 */ char Unknown21;
    /* 0x22 */ char Unknown22[0xA];
    /* 0x2C */ char Unknown2C;
    /* 0x2D */ char Unknown2D[0x1B];
    /* 0x48 */ int (*Unknown48)();
    /* 0x4C */ int Unknown4C;
};

// The sound library (unnamed here; by their use Tricky's SNDSYS_vectortoreal, SNDSYS_getopts, SNDSYS_setopts,
// SNDSYSI_init and SNDSYS_restore).
extern "C" {
void SNDSYS_vectortoreal();
void SNDSYS_getopts(tSndSysOpts* opts);
void SNDSYS_setopts(tSndSysOpts* opts);
void SNDSYSI_init(void* heap, int size, int flags);
void SNDSYS_restore();
}

INCLUDE_ASM("sound/soundsys", func_00208620__Fv);
#ifdef SKIP_ASM
// A callback the constructor gives the sound library.
int func_00208620()
{
    return 0;
}
#endif

INCLUDE_ASM("sound/soundsys", __9cSoundSysii);
#ifdef SKIP_ASM
// Starts the sound library on the object's own heap.
cSoundSys::cSoundSys(int MaxBanks, int numStreams)
{
    SoundSys = this;
    SNDSYS_vectortoreal();
    tSndSysOpts opts;
    SNDSYS_getopts(&opts);
    opts.Unknown48 = func_00208620;
    opts.Unknown1E = opts.Unknown02;
    opts.Unknown21 = 16;
    opts.Unknown2C = 0;
    SNDSYS_setopts(&opts);
    SNDSYSI_init(this, sizeof(mHeap), 6);
}
#endif

INCLUDE_ASM("sound/soundsys", _$_9cSoundSys);
#ifdef SKIP_ASM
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
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
