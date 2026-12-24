#ifndef _UNKNOWN_TU_00218FC0_H
#define _UNKNOWN_TU_00218FC0_H

// DMA chain fix-ups for loaded models. In SSX Tricky and SSX 3 these are the last functions of render/dmautil; in
// this game they are a file of their own, away from the DMA transfer helpers at 0x216160.
unsigned long* RebaseChainRefs(unsigned long* chain);
unsigned long* func_00219068(unsigned long* chain, int addrA, int addrB);

#endif /* _UNKNOWN_TU_00218FC0_H */
