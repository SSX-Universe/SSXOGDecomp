// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef RENDER_UNKNOWN337FE8_H
#define RENDER_UNKNOWN337FE8_H

#include "render/bxps2tex.h"
#include "util/menu.h"

struct tVec4F;

// Draws lines and filled rectangles in one colour (unnamed class; SSX 3's c2DRender does this job).
class cUnknown337FE8 {
public:
    cUnknown337FE8(); // white
    void func_00182040(float r, float g, float b); // the colour, with an alpha of 1
    void func_00168720(const tRGB& colour) { func_00182040(colour.R, colour.G, colour.B); }
    void func_00177900(float a, float r, float g, float b);
    // Descriptive name: sets the colour from its channels. Retail stores a 0.0f channel from a float register
    // (func_001D22C8__12cSaveOverlay); a plain assignment of 0.0f stores $zero.
    void setColour(float a, float r, float g, float b)
    {
        Colour.A = a;
        Colour.R = r;
        Colour.G = g;
        Colour.B = b;
    }
    // Descriptive name: fades the colour. Retail reads the factor before the alpha it multiplies
    // (func_001AA630__16cBackdropOverlayiffPCUsfPPCUsiiiiiPb).
    void scaleAlpha(float alpha) { Colour.A *= alpha; }
    void func_00193040(tRGB colour, float alpha) { func_00177900(alpha, colour.R, colour.G, colour.B); }
    void func_001B5EC8(const tARGB& colour); // ui/overlayman's copy of the same forwarder
    void func_001E6018(const struct tUnknownColour& colour); // ui/replayoverlay's copy
    void func_001966E8(float a, float r, float g, float b); // a copy of func_00177900
    // Copies of the two above and of func_00168720 that other files hold; nothing calls them.
    void func_00193398(float a, float r, float g, float b); // util/menu's
    void func_001C0328(float a, float r, float g, float b);
    void func_001D5098(float a, float r, float g, float b);
    void func_001933D8(float r, float g, float b); // util/menu's
    void func_00168A48(float r, float g, float b); // this game's address of func_00182040 (from util/menu's copy of its caller)
    void func_00193050(const tRGB& colour); // util/menu's copy of func_00168720
    void func_00184528(const tRGB& colour);
    void func_00185D48(const tRGB& colour); // bx/appman's copy of func_00168720
    // The copies of the two functions above that _Unknown/tu_001FF6A0 holds; nothing calls them.
    void func_001FF6C8(tRGB colour, float alpha);
    void func_001FF6D8(float a, float r, float g, float b);
    void func_0014EEE8(const tARGB& colour); // sets the colour
    void func_00176E38(const tARGB& colour); // this game's address of func_0014EEE8
    // _Unknown/tu_0019AA08's copies of func_00176E38 and func_00177900.
    void func_0017E860(const tARGB& colour); // _Unknown/tu_00177900's copy of func_00176E38
    void func_00170860(const tRGB& colour); // _Unknown/tu_0016C090's copy of func_00168720
    void func_0017E9C0(float a, float r, float g, float b); // _Unknown/tu_00177900's copy of func_00177900
    void func_0019B4B8(const tARGB& colour);
    void func_0019B5A0(float a, float r, float g, float b);
    // The copies of func_0014EEE8 that seven other files hold; nothing calls them.
    void func_00196690(const tARGB& colour);
    void func_001A6AB8(const tARGB& colour);
    void func_001BDA18(const tARGB& colour);
    void func_001F0560(const tARGB& colour);
    void func_00268CE0(const tARGB& colour);
    void func_001D5028(const tARGB& colour);
    void func_00250000(const tARGB& colour);
    void func_0019FE18(float x1, float y1, float x2, float y2); // a line
    void func_0019FF30(float x1, float y1, float x2, float y2, const tARGB& start, const tARGB& end); // from one colour to another
    void func_001A0070(float x, float y, float w, float h); // a rectangle's outline
    void func_001A0230(float x1, float y1, float x2, float y2, float x3, float y3); // a filled triangle
    void func_0019F6D8(float x, float y, float w, float h); // a filled rectangle
    void func_0019FB08(float x, float y, float w, float h, float top, float left, float right, float bottom); // with the texture
    // The same with a colour for each corner.
    void func_0019B4D8(float x, float y, float w, float h, const tVec4F& topLeft, const tVec4F& topRight,
                       const tVec4F& bottomLeft, const tVec4F& bottomRight, float top, float left, float right, float bottom);
    void func_0019B8C8(float angle, float x, float y, float w, float h); // filled, turned about its middle
    void func_0019BB48(float angle, float x, float y, float w, float h, float top, float left, float right, float bottom);
    // The first two with the texture on its side.
    void func_0019FC90(float x, float y, float w, float h, float top, float left, float right, float bottom);
    void func_0019BF90(float x, float y, float w, float h, const tVec4F& topLeft, const tVec4F& topRight,
                       const tVec4F& bottomLeft, const tVec4F& bottomRight, float top, float left, float right, float bottom);
    void func_00193018(const tRect& rect) { func_0019F6D8(rect.X, rect.Y, rect.W, rect.H); }
    // A rectangle with a colour per corner.
    // This game passes the colours by value (cColorMenuItem::render copies each one); Tricky passes references.
    void func_0019F868(float x, float y, float w, float h, tARGB a, tARGB b, tARGB c, tARGB d);

    /* 0x00 */ tARGB Colour; // descriptive name
    /* 0x10 */ float Unknown10; // the depth it draws at
};

extern cUnknown337FE8 D_0028AD30;

#endif /* RENDER_UNKNOWN337FE8_H */
