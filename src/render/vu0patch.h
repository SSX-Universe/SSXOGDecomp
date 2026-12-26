// Started from the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829). This game's matching functions check
// the members that they use; the others may still be Tricky's.
#ifndef RENDER_VU0PATCH_H
#define RENDER_VU0PATCH_H

#include "math/matrix.h"
#include "math/vector.h"

// The object that cAIFwdDiffCache runs the VU0 patch tesselation through (unnamed class; the SSX 3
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
extern cPatchTessellator gPatchTessellator;

#endif /* RENDER_VU0PATCH_H */
