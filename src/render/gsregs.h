#ifndef RENDER_GSREGS_H
#define RENDER_GSREGS_H

// The GS's registers and formats by the names of Sony's libgraph.h. Only what the code uses is here.

// Register numbers. Most registers exist twice, one for each drawing context.
#define SCE_GS_PRIM 0x00
#define SCE_GS_TEX0_1 0x06
#define SCE_GS_TEX0_2 0x07
#define SCE_GS_CLAMP_1 0x08
#define SCE_GS_CLAMP_2 0x09
#define SCE_GS_TEX1_1 0x14
#define SCE_GS_TEX1_2 0x15
#define SCE_GS_XYOFFSET_1 0x18
#define SCE_GS_XYOFFSET_2 0x19
#define SCE_GS_PRMODECONT 0x1A
#define SCE_GS_SCANMSK 0x22
#define SCE_GS_MIPTBP1_1 0x34
#define SCE_GS_MIPTBP1_2 0x35
#define SCE_GS_TEXA 0x3B
#define SCE_GS_TEXFLUSH 0x3F
#define SCE_GS_SCISSOR_1 0x40
#define SCE_GS_SCISSOR_2 0x41
#define SCE_GS_ALPHA_1 0x42
#define SCE_GS_ALPHA_2 0x43
#define SCE_GS_DIMX 0x44
#define SCE_GS_DTHE 0x45
#define SCE_GS_COLCLAMP 0x46
#define SCE_GS_TEST_1 0x47
#define SCE_GS_TEST_2 0x48
#define SCE_GS_PABE 0x49
#define SCE_GS_FBA_1 0x4A
#define SCE_GS_FBA_2 0x4B
#define SCE_GS_FRAME_1 0x4C
#define SCE_GS_FRAME_2 0x4D
#define SCE_GS_ZBUF_1 0x4E
#define SCE_GS_ZBUF_2 0x4F
#define SCE_GS_BITBLTBUF 0x50
#define SCE_GS_TRXPOS 0x51
#define SCE_GS_TRXREG 0x52
#define SCE_GS_TRXDIR 0x53

// Pixel formats: 32 bit, 24 bit, 16 bit, 8 bit with a palette, and 8 bit in the high bytes of a 32 bit buffer.
#define SCE_GS_PSMCT32 0x00
#define SCE_GS_PSMCT24 0x01
#define SCE_GS_PSMCT16 0x02
#define SCE_GS_PSMT8 0x13
#define SCE_GS_PSMT8H 0x1B
#define SCE_GS_PSMT4 0x14
#define SCE_GS_PSMCT16S 0x0A

// And of the Z buffer.
#define SCE_GS_PSMZ32 0x30
#define SCE_GS_PSMZ24 0x31
#define SCE_GS_PSMZ16 0x32
#define SCE_GS_PSMZ16S 0x3A

// How the alpha test compares a pixel's alpha with the reference, and the depth test its depth with the buffer's.
#define SCE_GS_ALPHA_ALWAYS 1
#define SCE_GS_ALPHA_LESS 2
#define SCE_GS_ALPHA_GREATER 6
#define SCE_GS_DEPTH_ALWAYS 1
#define SCE_GS_DEPTH_GEQUAL 2
#define SCE_GS_DEPTH_GREATER 3
#define GIF_ADDRESS_DATA 0xE // each value is followed by the number of the register that it is for
#define GIF_ST_RGBAQ_XYZF 0x412 // three registers for each vertex

#endif /* RENDER_GSREGS_H */
