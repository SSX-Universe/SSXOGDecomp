// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef RENDER_MDFBLENDEDMATRIX_H
#define RENDER_MDFBLENDEDMATRIX_H

// One bone weight of a blended matrix (SSX 3's names and layout, from the PSP build).
struct tMdfBlendedMatrixComponent {
    /* 0x0 */ short m_iWeight; // in hundredths
    /* 0x2 */ unsigned char m_iMatrixId;
    /* 0x3 */ unsigned char m_iPartId;
};

// A matrix blended from several bone matrices (SSX 3's names and layout, from the PSP build). Size 0xC.
struct tMdfBlendedMatrix {
    /* 0x0 */ int m_iNumMatrices;
    /* 0x4 */ tMdfBlendedMatrixComponent* m_matrixList;
    /* 0x8 */ int m_iMatrixId;
};

#endif /* RENDER_MDFBLENDEDMATRIX_H */
