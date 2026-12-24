// This game's layout of the course data object (the global at 0x299CC8, 0xAE8 bytes), written from the assembly of
// _Unknown/tu_00221A08 and of the world intersection files. It has the include guard of
// object/objunknown346488.h, which still has SSX Tricky's layout of the class: a file includes one of the two, this
// one first. The class and its members keep Tricky's placeholder names where the code is the same.
#ifndef OBJECT_OBJUNKNOWN346488_H
#define OBJECT_OBJUNKNOWN346488_H

#include "common.h"
#include "intersect/aifwddiff.h"
#include "math/vector.h"

struct tPS2TGroup;

// A list of up to 0xA2 terrain groups (unnamed). A null entry ends it. Size 0x28C.
class cUnknown25EC60 {
public:
    cUnknown25EC60();
    ~cUnknown25EC60();
    void func_00221A30(); // empties it
    tPS2TGroup* func_00221A60(unsigned int index);
    void func_00221A78(tPS2TGroup* group); // adds one

    /* 0x000 */ tPS2TGroup* Groups[0xA2];
    /* 0x288 */ unsigned int Count;
};

// The course data the world nodes read (unnamed). Size 0xAE8.
class cObjUnknown346488 {
public:
    cObjUnknown346488();
    ~cObjUnknown346488();

    // Looks the patch up in FwdDiffCache (an inline wrapper: intersect/worldinttypes has the copy).
    void func_00220608(const tPatchRecord* patch, tAIFwdDiff** diff);

    /* 0x000 */ int Unknown000;
    /* 0x004 */ int Unknown004;
    /* 0x008 */ int Unknown008;
    /* 0x00C */ int Unknown00C;
    /* 0x010 */ int Unknown010;
    /* 0x014 */ int Unknown014;
    /* 0x018 */ int Unknown018;
    /* 0x01C */ int Unknown01C;
    /* 0x020 */ int Unknown020;
    /* 0x024 */ int Unknown024;
    /* 0x028 */ int Unknown028;
    /* 0x02C */ int Unknown02C;
    /* 0x030 */ int Unknown030;
    /* 0x034 */ int Unknown034;
    /* 0x038 */ int Unknown038;
    /* 0x03C */ cAIFwdDiffCache FwdDiffCache; // descriptive name
    /* 0x050 */ cUnknown25EC60 Unknown050;    // the groups in view
    /* 0x2DC */ int Unknown2DC[512];          // -1 when it is built
    /* 0xADC */ int UnknownADC;
    /* 0xAE0 */ int UnknownAE0;
    /* 0xAE4 */ int UnknownAE4;
};
extern cObjUnknown346488 D_00299CC8;

#endif /* OBJECT_OBJUNKNOWN346488_H */
