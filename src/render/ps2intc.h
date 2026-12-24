// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied for
// _Unknown/tu_001CF490. The function and data placeholders have this game's addresses; the layout was checked
// against this game's assembly.
#ifndef RENDER_PS2INTC_H
#define RENDER_PS2INTC_H

// The EE interrupt and DMA handler table (SSX 3's cPS2IntC; the instance there is gPS2IntC, here the retail
// symbol D_00296620). Only what decompiled code uses is declared.
class cPS2IntC {
public:
    void func_001CF490(); // SSX 3's addHandlers
    void func_001CF4D8(); // SSX 3's removeHandlers
    void func_001CF508(); // SSX 3's init
    void func_001CF540(); // SSX 3's purge
    void func_001CF5A8(); // empty on the PS2 (SSX 3's func_00361F90)
    void func_001CF578(); // SSX 3's resetCounters

    /* 0x00 */ int IntcHandlerId; // descriptive name: the VIF1 handler's, -1 when there is none
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    // Three pairs of counters; the VIF1 handler counts in the first (SSX 3's comment).
    /* 0x0C */ struct {
        int Unknown0;
        int Unknown4;
    } Unknown0C[3];
};

int func_001CF850(int cause); // the VIF1 interrupt handler (SSX 3's vif1IntcHandler)
// Save and restore the 32 FPU registers around it (SSX 3's saveRegisters and restoreRegisters).
void func_001CF5B0(unsigned long* registers);
void func_001CF740(const unsigned long* registers);

extern cPS2IntC D_00296620;

#endif /* RENDER_PS2INTC_H */
