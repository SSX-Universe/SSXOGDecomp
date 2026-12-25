// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// render/dmautil compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef EEREGS_H
#define EEREGS_H

// EE and GS hardware registers (names from Sony's eeregs.h). Only what decompiled code uses is here.
#define EE_REG(addr) reinterpret_cast<volatile unsigned int*>(addr)
#define GS_REG(addr) reinterpret_cast<volatile unsigned long*>(addr)
#define D0_CHCR EE_REG(0x10008000)
#define D0_MADR EE_REG(0x10008010)
#define D0_QWC EE_REG(0x10008020)
#define D1_CHCR EE_REG(0x10009000)
#define D1_MADR EE_REG(0x10009010)
#define D1_QWC EE_REG(0x10009020)
#define D1_TADR EE_REG(0x10009030)
#define D2_CHCR EE_REG(0x1000A000)
#define D2_MADR EE_REG(0x1000A010)
#define D2_QWC EE_REG(0x1000A020)
#define D2_TADR EE_REG(0x1000A030)
#define D8_CHCR EE_REG(0x1000D000)
#define D8_MADR EE_REG(0x1000D010)
#define D8_QWC EE_REG(0x1000D020)
#define D8_SADR EE_REG(0x1000D080)
#define D9_CHCR EE_REG(0x1000D400)
#define D9_MADR EE_REG(0x1000D410)
#define D9_QWC EE_REG(0x1000D420)
#define D9_SADR EE_REG(0x1000D480)
#define GIF_MODE EE_REG(0x10003010)
#define VIF1_STAT EE_REG(0x10003C00)
#define D_CTRL EE_REG(0x1000E000)
#define D_PCR EE_REG(0x1000E020)
#define GS_CSR GS_REG(0x12001000)
#define GS_BUSDIR GS_REG(0x12001040)
#define T1_COUNT EE_REG(0x10000800)
#define T1_MODE EE_REG(0x10000810)
#define T1_COMP EE_REG(0x10000820)
#define GIF_CTRL EE_REG(0x10003000)
#define VIF1_FBRST EE_REG(0x10003C10)
#define VIF1_ERR EE_REG(0x10003C20)
#define D0_TADR EE_REG(0x10008030)
#define D_STAT EE_REG(0x1000E010)
#define GS_PMODE GS_REG(0x12000000)
#define GS_SMODE2 GS_REG(0x12000020)
#define GS_DISPFB1 GS_REG(0x12000070)
#define GS_DISPLAY1 GS_REG(0x12000080)
#define GS_BGCOLOR GS_REG(0x120000E0)

// The scratchpad, as 64-bit words.
#define SPR_REG(addr) reinterpret_cast<unsigned long*>(addr)

#endif /* EEREGS_H */
