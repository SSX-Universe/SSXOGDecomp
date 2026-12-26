// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef UNKNOWN_TU_00256188_H
#define UNKNOWN_TU_00256188_H

#include "math/matrix.h"
#include "math/vector.h"

// The object at D_00346480 that cAIFwdDiffCache runs the VU0 patch tesselation through (unnamed class; the SSX 3
// decomp's tVu0Patch). The last three methods are EA's hand-written VU0 code.
class cPatchTessellator {
public:
    cPatchTessellator() : Channel(0) {}
    ~cPatchTessellator();
    void uploadVu0BootProgram(); // uploads the VU0 microprogram chain gVu0Program
    void uploadVu0GameProgram(); // uploads the VU0 microprogram chain gVu0PatchSteps
    // Loads a patch's four matrices into vf1-vf16 and starts the microprogram at VU0 address 0.
    void LoadBasis(const t4Matrix* basis);
    // Copies the 10 x 10 points out of VU0's data memory.
    void copyFromVu0(t4Vector* dest);
    // Reads vi1, which waits for the running microprogram to finish.
    int GetVi1();

    /* 0x0 */ void* Channel; // descriptive name: the registers of DMA channel 0 (VIF0)
};
extern cPatchTessellator D_00346480;
extern cPatchTessellator gPatchTessellator; // this game's (SSX 2000) object, in small data

#endif /* UNKNOWN_TU_00256188_H */
