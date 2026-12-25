#ifndef _RENDER_DMACHAIN_H
#define _RENDER_DMACHAIN_H

// DMA chain fix-ups for loaded models. In SSX Tricky and SSX 3 these are the last functions of render/dmautil; in
// this game they are a file of their own, away from the DMA transfer helpers at 0x216160.
unsigned long* RebaseChainRefs(unsigned long* chain);
unsigned long* fixupModelChain(unsigned long* chain, int addrA, int addrB);

#endif /* _RENDER_DMACHAIN_H */
