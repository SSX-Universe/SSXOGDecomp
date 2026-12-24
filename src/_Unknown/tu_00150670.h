// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// ai/boarderrender compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef UNKNOWN_TU_00150670_H
#define UNKNOWN_TU_00150670_H

#include "math/vector.h"

class cPadDevice;

// The pad rumble of a player (unnamed; SSX 3 keeps its two levels in cPlayer itself).
class cUnknown150A70 {
public:
    cUnknown150A70(cPadDevice* pad);
    void func_00150A80(const t4Vector& velocity, const t4Vector& normal); // a hit
    void func_00150BE8(float amount);
    void func_00150D18(); // passes the level to the pad and lets it fade

    /* 0x0 */ cPadDevice* Pad;
    /* 0x4 */ float Unknown4; // the rumble's level
};

#endif /* UNKNOWN_TU_00150670_H */
