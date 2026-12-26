// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied for
// render/bxps2intc. The function and data placeholders have this game's addresses; the layout was checked
// against this game's assembly.
#ifndef RENDER_PS2INTC_H
#define RENDER_PS2INTC_H

// The EE interrupt and DMA handler table (SSX 3's cPS2IntC, and gPS2IntC its instance there too). Only what
// decompiled code uses is declared.
class cPS2IntC {
public:
    void addHandlers(); // SSX 3's addHandlers
    void removeHandlers(); // SSX 3's removeHandlers
    void init(); // SSX 3's init
    void purge(); // SSX 3's purge
    void onFrameDrawn(); // empty on the PS2 (SSX 3's func_00361F90)
    void resetCounters(); // SSX 3's resetCounters

    /* 0x00 */ int IntcHandlerId; // descriptive name: the VIF1 handler's, -1 when there is none
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    // Three pairs of counters; the VIF1 handler counts in the first (SSX 3's comment).
    /* 0x0C */ struct {
        int Count; // of interrupts; descriptive names
        int Unknown4;
    } Counters[3];
};

int vif1IntcHandler(int cause); // the VIF1 interrupt handler (SSX 3's vif1IntcHandler)
// Save and restore the 32 FPU registers around it (SSX 3's saveRegisters and restoreRegisters).
void saveRegisters(unsigned long* registers);
void restoreRegisters(const unsigned long* registers);

extern cPS2IntC gPS2IntC;

#endif /* RENDER_PS2INTC_H */
