// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef RENDER_UNKNOWN337FE8_H
#define RENDER_UNKNOWN337FE8_H

#include "bxassert.h"
#include "render/bxps2tex.h"
#include "util/menu.h"

struct tVec4F;

// Draws lines and filled rectangles in one colour (unnamed class; SSX 3's c2DRender does this job).
class c2DRender {
public:
    c2DRender(); // white
    void func_00182040(float r, float g, float b); // the colour, with an alpha of 1
    void setColour(const tRGB& colour); // fe/fe3dmodule
    void setColourValues(float a, float r, float g, float b);
    // Descriptive name: sets the colour from its channels. Retail stores a 0.0f channel from a float register
    // (func_001D22C8__12cSaveOverlay); a plain assignment of 0.0f stores $zero.
    // The assertion has the same effect inside loops (renderFront__15cResultsOverlay and others).
    void setColour(float a, float r, float g, float b)
    {
        ASSERT(b <= 1.0f);
        Colour.A = a;
        Colour.R = r;
        Colour.G = g;
        Colour.B = b;
        ASSERT(b <= 1.0f); // compiled out; retail keeps constant colours in registers across it
    }
    // Descriptive name: fades the colour. Retail reads the factor before the alpha it multiplies
    // (func_001AA630__16cBackdropOverlayiffPCUsfPPCUsiiiiiPb).
    void scaleAlpha(float alpha) { Colour.A *= alpha; }
    void setColour(float alpha, tRGB colour) { setColourValues(alpha, colour.R, colour.G, colour.B); }
    void overlaySetColour(const tARGB& colour); // ui/overlayman's copy of the same forwarder
    void replaySetColour(const struct tUnknownColour& colour); // ui/replayoverlay's copy
    void func_001966E8(float a, float r, float g, float b); // a copy of setColourValues
    // Copies of the two above and of setColour that other files hold; nothing calls them.
    void menuSetColourValues(float a, float r, float g, float b); // util/menu's
    void func_001C0328(float a, float r, float g, float b);
    void func_001D5098(float a, float r, float g, float b);
    void menuSetColourRgb(float r, float g, float b); // util/menu's
    void setColour(float r, float g, float b); // this game's address of func_00182040 (from util/menu's copy of its caller)
    void menuSetColourStruct(const tRGB& colour); // util/menu's copy of setColour
    void func_00184528(const tRGB& colour);
    void appSetColour(const tRGB& colour); // bx/appman's copy of setColour
    // The copies of the two functions above that _Unknown/tu_001FF6A0 holds; nothing calls them.
    void func_001FF6C8(tRGB colour, float alpha);
    void func_001FF6D8(float a, float r, float g, float b);
    void func_0014EEE8(const tARGB& colour); // sets the colour
    void setColour(const tARGB& colour); // this game's address of func_0014EEE8
    // ui/textblock's copies of setColour and setColourValues.
    void custScreenSetColour(const tARGB& colour); // _Unknown/tu_00177900's copy of setColour
    void ScreenSetColour(const tRGB& colour); // fe/fe3dscreen's copy of setColour
    void custScreenSetColour(float a, float r, float g, float b); // _Unknown/tu_00177900's copy of setColourValues
    void textBlockSetColour(const tARGB& colour);
    void textBlockSetColourValues(float a, float r, float g, float b);
    // The copies of func_0014EEE8 that seven other files hold; nothing calls them.
    void func_00196690(const tARGB& colour);
    void func_001A6AB8(const tARGB& colour);
    void func_001BDA18(const tARGB& colour);
    void func_001F0560(const tARGB& colour);
    void func_00268CE0(const tARGB& colour);
    void func_001D5028(const tARGB& colour);
    void func_00250000(const tARGB& colour);
    void drawLine(float x1, float y1, float x2, float y2); // a line
    void drawLine(float x1, float y1, float x2, float y2, const tARGB& start, const tARGB& end); // from one colour to another
    void drawRectOutline(float x, float y, float w, float h); // a rectangle's outline
    void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3); // a filled triangle
    void drawRect(float x, float y, float w, float h); // a filled rectangle
    void drawTexturedRect(float x, float y, float w, float h, float top, float left, float right, float bottom); // with the texture
    // The same with a colour for each corner.
    void func_0019B4D8(float x, float y, float w, float h, const tVec4F& topLeft, const tVec4F& topRight,
                       const tVec4F& bottomLeft, const tVec4F& bottomRight, float top, float left, float right, float bottom);
    void func_0019B8C8(float angle, float x, float y, float w, float h); // filled, turned about its middle
    void func_0019BB48(float angle, float x, float y, float w, float h, float top, float left, float right, float bottom);
    // The first two with the texture on its side.
    void drawRotatedTexturedRect(float x, float y, float w, float h, float top, float left, float right, float bottom);
    void func_0019BF90(float x, float y, float w, float h, const tVec4F& topLeft, const tVec4F& topRight,
                       const tVec4F& bottomLeft, const tVec4F& bottomRight, float top, float left, float right, float bottom);
    void drawRect(const tRect& rect) { drawRect(rect.X, rect.Y, rect.W, rect.H); }
    // A rectangle with a colour per corner.
    // This game passes the colours by value (cColorMenuItem::render copies each one); Tricky passes references.
    void drawRect(float x, float y, float w, float h, tARGB a, tARGB b, tARGB c, tARGB d);

    /* 0x00 */ tARGB Colour; // descriptive name
    /* 0x10 */ float Depth; // the depth it draws at; descriptive name
    void setDepth(float depth) { Depth = depth; } // descriptive name
};

extern c2DRender gShapeRenderer;

#endif /* RENDER_UNKNOWN337FE8_H */
