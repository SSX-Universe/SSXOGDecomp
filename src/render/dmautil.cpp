#include "common.h"
#include "render/dmautil.h"
#include "eeregs.h"

INCLUDE_ASM("render/dmautil", waitGifDma__Fv);
#ifdef SKIP_ASM
void waitGifDma()
{
    while (*D2_CHCR & DMA_BUSY) {
    }
    *GIF_MODE = 0;
}
#endif

INCLUDE_ASM("render/dmautil", sendGifDma__FPvii);
#ifdef SKIP_ASM
void sendGifDma(void* data, int qwc, int flags)
{
    unsigned int madr = reinterpret_cast<unsigned int>(data);
    if (flags & DMA_WAIT_IDLE) {
        while (*D2_CHCR & DMA_BUSY) {
        }
    }
    *GIF_MODE = 0;
    if (madr > 0x6FFFFFFF) {
        *D2_MADR = (madr & 0x3FF0) | 0x80000000;
    } else {
        *D2_MADR = madr;
    }
    *D2_QWC = qwc;
    *D2_CHCR = DMA_BUSY | CHCR_FROM_MEMORY;
    if (flags & DMA_WAIT_END) {
        while (*D2_CHCR & DMA_BUSY) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", sendVif0Dma__FUiii);
#ifdef SKIP_ASM
void sendVif0Dma(unsigned int madr, int qwc, int flags)
{
    if (flags & DMA_WAIT_IDLE) {
        while (*D0_CHCR & DMA_BUSY) {
        }
    }
    if (madr > 0x6FFFFFFF) {
        *D0_MADR = (madr & 0x3FF0) | 0x80000000;
    } else {
        *D0_MADR = madr;
    }
    *D0_QWC = qwc;
    *D0_CHCR = DMA_BUSY;
    if (flags & DMA_WAIT_END) {
        while (*D0_CHCR & DMA_BUSY) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", dmaSendVif1Normal__FUiii);
#ifdef SKIP_ASM
void dmaSendVif1Normal(unsigned int madr, int qwc, int flags)
{
    if (flags & DMA_WAIT_IDLE) {
        while (*D1_CHCR & DMA_BUSY) {
        }
    }
    if (madr > 0x6FFFFFFF) {
        *D1_MADR = (madr & 0x3FF0) | 0x80000000;
    } else {
        *D1_MADR = madr;
    }
    *D1_QWC = qwc;
    *D1_CHCR = DMA_BUSY | CHCR_FROM_MEMORY;
    if (flags & DMA_WAIT_END) {
        while (*D1_CHCR & DMA_BUSY) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", dmaRecvVif1Normal__FUiii);
#ifdef SKIP_ASM
void dmaRecvVif1Normal(unsigned int madr, int qwc, int flags)
{
    if (flags & DMA_WAIT_IDLE) {
        while (*D1_CHCR & DMA_BUSY) {
        }
    }
    if (madr > 0x6FFFFFFF) {
        *D1_MADR = (madr & 0x3FF0) | 0x80000000;
    } else {
        *D1_MADR = madr;
    }
    *D1_QWC = qwc;
    *D1_CHCR = DMA_BUSY;
    if (flags & DMA_WAIT_END) {
        while (*D1_CHCR & DMA_BUSY) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", dmaToScratchpad__FPvT0ii);
#ifdef SKIP_ASM
void dmaToScratchpad(void* madr, void* sadr, int qwc, int flags)
{
    if (flags & DMA_WAIT_IDLE) {
        while (*D9_CHCR & DMA_BUSY) {
        }
    }
    *D9_MADR = reinterpret_cast<unsigned int>(madr);
    *D9_SADR = reinterpret_cast<unsigned int>(sadr);
    *D9_QWC = qwc;
    *D9_CHCR = DMA_BUSY;
    if (flags & DMA_WAIT_END) {
        while (*D9_CHCR & DMA_BUSY) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", dmaFromScratchpad__FPvT0ii);
#ifdef SKIP_ASM
void dmaFromScratchpad(void* sadr, void* madr, int qwc, int flags)
{
    if (flags & DMA_WAIT_IDLE) {
        while (*D8_CHCR & DMA_BUSY) {
        }
    }
    *D8_MADR = reinterpret_cast<unsigned int>(madr);
    *D8_SADR = reinterpret_cast<unsigned int>(sadr);
    *D8_QWC = qwc;
    *D8_CHCR = DMA_BUSY;
    if (flags & DMA_WAIT_END) {
        while (*D8_CHCR & DMA_BUSY) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", sendVif1Chain__FPvi);
#ifdef SKIP_ASM
void sendVif1Chain(void* data, int flags)
{
    if (flags & DMA_WAIT_IDLE) {
        while (*D1_CHCR & DMA_BUSY) {
        }
    }
    if (reinterpret_cast<unsigned int>(data) > 0x6FFFFFFF) {
        *D1_TADR = (reinterpret_cast<unsigned int>(data) & 0x3FF0) | 0x80000000;
    } else {
        *D1_TADR = reinterpret_cast<unsigned int>(data);
    }
    *D1_QWC = 0;
    if (flags & DMA_SEND_TAGS) {
        *D1_CHCR = DMA_BUSY | CHCR_SEND_TAGS | CHCR_CHAIN | CHCR_FROM_MEMORY;
    } else {
        *D1_CHCR = DMA_BUSY | CHCR_CHAIN | CHCR_FROM_MEMORY;
    }
    if (flags & DMA_WAIT_END) {
        while (*D1_CHCR & DMA_BUSY) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", sendGifChain__FPvi);
#ifdef SKIP_ASM
void sendGifChain(void* data, int flags)
{
    if (flags & DMA_WAIT_IDLE) {
        while (*D2_CHCR & DMA_BUSY) {
        }
    }
    *GIF_MODE = 0;
    if (reinterpret_cast<unsigned int>(data) > 0x6FFFFFFF) {
        *D2_TADR = (reinterpret_cast<unsigned int>(data) & 0x3FF0) | 0x80000000;
    } else {
        *D2_TADR = reinterpret_cast<unsigned int>(data);
    }
    if (flags & DMA_SEND_TAGS) {
        *D2_CHCR = DMA_BUSY | CHCR_SEND_TAGS | CHCR_CHAIN;
    } else {
        *D2_CHCR = DMA_BUSY | CHCR_CHAIN;
    }
    if (flags & DMA_WAIT_END) {
        while (*D2_CHCR & DMA_BUSY) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", setDmaEnable__Fi);
#ifdef SKIP_ASM
void setDmaEnable(int enable)
{
    if (enable) {
        *D_CTRL |= 1;
        *D_PCR;
        *D_PCR = 1;
    } else {
        *D_CTRL &= ~1u;
    }
}
#endif
