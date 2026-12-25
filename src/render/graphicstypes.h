// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
// Descriptive file name: small types of the graphics manager that other headers need too.
#ifndef RENDER_GRAPHICSTYPES_H
#define RENDER_GRAPHICSTYPES_H

// SSX Tricky's names; only the values this game's code was seen to share.
enum eGMBlendMode {
    GM_BLEND_OPAQUE = 0,
    GM_BLEND_ALPHA = 3,
    GM_BLEND_ADD = 5,
};

// The display format the TV is set to (SSX 3 name, size 0x14).
struct tTVDisplayFormat {
    /* 0x00 */ int mDisplayFormat;
    /* 0x04 */ float mfTVYOffset;
    /* 0x08 */ float mfTVYScale;
    /* 0x0C */ float mfXAspectAdjust;
    /* 0x10 */ float mfYAspectAdjust;
};

// A colour with float components, 0 to 1.
struct tRGB {
    tRGB() {}
    tRGB(float r, float g, float b)
    {
        R = r;
        G = g;
        B = b;
    }
    // Retail copies by-value arguments channel by channel, and block-copies the last class argument a second time;
    // without this constructor there is only the block copy.
    tRGB(const tRGB& c)
    {
        R = c.R;
        G = c.G;
        B = c.B;
    }
    float& operator[](int channel) { return (&R)[channel]; }
    /* 0x00 */ float R;
    /* 0x04 */ float G;
    /* 0x08 */ float B;
};

#endif /* RENDER_GRAPHICSTYPES_H */
