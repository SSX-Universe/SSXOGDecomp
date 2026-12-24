// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef SOUND_SOUNDSYS_H
#define SOUND_SOUNDSYS_H

#include "common.h"

// The speaker mode the sound system runs in (SSX 3's PSP enum).
enum eSOUNDDEF_MODE {
    keSOUNDDEF_MODE_MONO = 0,
    keSOUNDDEF_MODE_STEREO = 1,
    keSOUNDDEF_MODE_DOLBYSURROUND = 2,
    keSOUNDDEF_MODE_Num = 3,
};

// The result of cSoundSys::SetMode (SSX 3's PSP enum).
enum eSOUNDMANAGER_SETMODE {
    keSOUNDMANAGER_SETMODE_FAIL = 0,
    keSOUNDMANAGER_SETMODE_RESTART = 1,
    keSOUNDMANAGER_SETMODE_SUCCESS = 2,
};

// The platform's sound memory manager (cPS2SoundManager on the PS2). Virtual order follows the retail calls
// (SetMode +0x10, Shutdown +0x18, AllocSoundMem +0x20, DeallocSoundMem +0x28, SetSoundMemLoadLimits +0x30,
// RestoreSoundMemLoadLimits +0x38) and the SSX 3 decomp; the slots no decompiled code calls are placeholders.
// They are pure: retail has the class's type name in every file that includes this header, and no function of the class
// but Construct.
class cSoundManager {
public:
    virtual void Init(eSOUNDDEF_MODE mode) = 0;
    virtual eSOUNDMANAGER_SETMODE SetMode(eSOUNDDEF_MODE mode) = 0;
    virtual void Shutdown() = 0;
    virtual int AllocSoundMem(int size) = 0;
    virtual void DeallocSoundMem(int memHandle) = 0;
    virtual void SetSoundMemLoadLimits(int soundMemHandle) = 0;
    virtual void RestoreSoundMemLoadLimits() = 0;
    static cSoundManager* Construct(); // makes the platform's manager
};

// The base of every sound system class. In this game it holds 0x32000 bytes of data and the vtable pointer
// sits after them, at 0x32000 (checked in sound/monitor; Tricky has one pointer and the vtable pointer at 0x4).
// The vtable has three slots here, the destructor and two that are pure in cMonitor's vtable (0x002BCF68):
// Tricky's SetMode has no slot. There is no cSoundManager in this game: the constructor starts the sound
// library itself, on the 0x32000 bytes the object begins with.
class cSoundSys {
public:
    // Every constructor of the chain takes the same two arguments and hands them down unchanged: cBXAudio is
    // made with (7, 4) and no third argument, so there is no Tricky-style audio mode here.
    cSoundSys(int MaxBanks, int numStreams);
    virtual ~cSoundSys();
    // The assertion handler: sound/musicsys calls it with the test's result, its text
    // ("FILE_size(filename) <= MAXMPFSIZE"), the source file and the line. (Unnamed.)
    virtual void Unknown_2(int passed, const char* test, const char* file, int line) = 0;
    virtual unsigned int SndRand() = 0;

    /* 0x00000 */ char mHeap[0x32000]; // the sound library's heap (descriptive name)
    /* 0x32000 */ // vtable pointer
};

// The one cSoundSys (set by its constructor).
extern cSoundSys* D_002C5778;

#endif /* SOUND_SOUNDSYS_H */
