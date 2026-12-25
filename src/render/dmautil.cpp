#include "common.h"
#include "render/dmautil.h"
#include "eeregs.h"

INCLUDE_ASM("render/dmautil", func_00216160__Fv);
#ifdef SKIP_ASM
void func_00216160()
{
    while (*D2_CHCR & 0x100) {
    }
    *GIF_MODE = 0;
}
#endif

INCLUDE_ASM("render/dmautil", sendGifDma__FPvii);
#ifdef SKIP_ASM
void sendGifDma(void* data, int qwc, int flags)
{
    unsigned int madr = reinterpret_cast<unsigned int>(data);
    if (flags & 4) {
        while (*D2_CHCR & 0x100) {
        }
    }
    *GIF_MODE = 0;
    if (madr > 0x6FFFFFFF) {
        *D2_MADR = (madr & 0x3FF0) | 0x80000000;
    } else {
        *D2_MADR = madr;
    }
    *D2_QWC = qwc;
    *D2_CHCR = 0x101;
    if (flags & 2) {
        while (*D2_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", sendVif0Dma__FUiii);
#ifdef SKIP_ASM
void sendVif0Dma(unsigned int madr, int qwc, int flags)
{
    if (flags & 4) {
        while (*D0_CHCR & 0x100) {
        }
    }
    if (madr > 0x6FFFFFFF) {
        *D0_MADR = (madr & 0x3FF0) | 0x80000000;
    } else {
        *D0_MADR = madr;
    }
    *D0_QWC = qwc;
    *D0_CHCR = 0x100;
    if (flags & 2) {
        while (*D0_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", dmaSendVif1Normal__FUiii);
#ifdef SKIP_ASM
void dmaSendVif1Normal(unsigned int madr, int qwc, int flags)
{
    if (flags & 4) {
        while (*D1_CHCR & 0x100) {
        }
    }
    if (madr > 0x6FFFFFFF) {
        *D1_MADR = (madr & 0x3FF0) | 0x80000000;
    } else {
        *D1_MADR = madr;
    }
    *D1_QWC = qwc;
    *D1_CHCR = 0x101;
    if (flags & 2) {
        while (*D1_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", dmaRecvVif1Normal__FUiii);
#ifdef SKIP_ASM
void dmaRecvVif1Normal(unsigned int madr, int qwc, int flags)
{
    if (flags & 4) {
        while (*D1_CHCR & 0x100) {
        }
    }
    if (madr > 0x6FFFFFFF) {
        *D1_MADR = (madr & 0x3FF0) | 0x80000000;
    } else {
        *D1_MADR = madr;
    }
    *D1_QWC = qwc;
    *D1_CHCR = 0x100;
    if (flags & 2) {
        while (*D1_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", dmaToScratchpad__FPvT0ii);
#ifdef SKIP_ASM
void dmaToScratchpad(void* madr, void* sadr, int qwc, int flags)
{
    if (flags & 4) {
        while (*D9_CHCR & 0x100) {
        }
    }
    *D9_MADR = reinterpret_cast<unsigned int>(madr);
    *D9_SADR = reinterpret_cast<unsigned int>(sadr);
    *D9_QWC = qwc;
    *D9_CHCR = 0x100;
    if (flags & 2) {
        while (*D9_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", dmaFromScratchpad__FPvT0ii);
#ifdef SKIP_ASM
void dmaFromScratchpad(void* sadr, void* madr, int qwc, int flags)
{
    if (flags & 4) {
        while (*D8_CHCR & 0x100) {
        }
    }
    *D8_MADR = reinterpret_cast<unsigned int>(madr);
    *D8_SADR = reinterpret_cast<unsigned int>(sadr);
    *D8_QWC = qwc;
    *D8_CHCR = 0x100;
    if (flags & 2) {
        while (*D8_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", sendVif1Chain__FPvi);
#ifdef SKIP_ASM
void sendVif1Chain(void* data, int flags)
{
    if (flags & 4) {
        while (*D1_CHCR & 0x100) {
        }
    }
    if (reinterpret_cast<unsigned int>(data) > 0x6FFFFFFF) {
        *D1_TADR = (reinterpret_cast<unsigned int>(data) & 0x3FF0) | 0x80000000;
    } else {
        *D1_TADR = reinterpret_cast<unsigned int>(data);
    }
    *D1_QWC = 0;
    if (flags & 1) {
        *D1_CHCR = 0x145;
    } else {
        *D1_CHCR = 0x105;
    }
    if (flags & 2) {
        while (*D1_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", func_002166B0__FPvi);
#ifdef SKIP_ASM
void func_002166B0(void* data, int flags)
{
    if (flags & 4) {
        while (*D2_CHCR & 0x100) {
        }
    }
    *GIF_MODE = 0;
    if (reinterpret_cast<unsigned int>(data) > 0x6FFFFFFF) {
        *D2_TADR = (reinterpret_cast<unsigned int>(data) & 0x3FF0) | 0x80000000;
    } else {
        *D2_TADR = reinterpret_cast<unsigned int>(data);
    }
    if (flags & 1) {
        *D2_CHCR = 0x144;
    } else {
        *D2_CHCR = 0x104;
    }
    if (flags & 2) {
        while (*D2_CHCR & 0x100) {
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
