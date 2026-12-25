// After the SSX Tricky decomp's render/dmautil.h (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24). The
// functions were checked against this game's assembly. The three chain functions that end Tricky's file are not in
// this game's file: two of them are a unit of their own at 0x218FC0.
#ifndef RENDER_DMAUTIL_H
#define RENDER_DMAUTIL_H

// SSX Tricky's names; only the values this game's code was seen to share.
enum eDmaFlags {
    DMA_SEND_TAGS = 1,
    DMA_WAIT_END = 2,
    DMA_WAIT_IDLE = 4,
};

// DMA transfer helpers (SSX 3's render/dmautil; the names are that decomp's descriptive ones). The flags: 1 enables
// tag transfer (chains only), 2 waits for the transfer to end, 4 waits for the channel to be idle first. An address
// above 0x6FFFFFFF (the scratchpad) is converted to its DMA form.
void waitGifDma();                                              // waits for the GIF channel and resets GIF_MODE
void sendGifDma(void* data, int qwc, int flags);                   // GIF (channel 2)
void sendVif0Dma(unsigned int madr, int qwc, int flags);           // VIF0 (channel 0)
void dmaSendVif1Normal(unsigned int madr, int qwc, int flags);     // VIF1 (channel 1)
void dmaRecvVif1Normal(unsigned int madr, int qwc, int flags);     // VIF1 to memory
void dmaToScratchpad(void* madr, void* sadr, int qwc, int flags);  // channel 9
void dmaFromScratchpad(void* sadr, void* madr, int qwc, int flags); // channel 8
void sendVif1Chain(void* data, int flags);                         // VIF1 chain
void sendGifChain(void* data, int flags);                         // GIF chain (SSX 3's sendGifChain)
void setDmaEnable(int enable);                                     // the DMA controller's enable bit

#endif /* RENDER_DMAUTIL_H */
