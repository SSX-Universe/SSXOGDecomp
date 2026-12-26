#include "common.h"
#include "render/2drender.h"
#include "render/graphicsman.h"

// The 2D renderer (unnamed class; SSX Tricky's _Unknown/tu_0019B0D0). This game has eight of Tricky's twelve drawing
// functions: none takes an angle or tVec4F colours.

// Fills a vertex with its place in the texture, its colour (0 to 1, in the vertex 0 to 128) and its place on the screen
// (descriptive name, as in SSX Tricky's c2DRender).
#define SET_VERTEX(vertex, u, v, colour, x, y) \
    (vertex).U = (u); \
    (vertex).V = (v); \
    (vertex).Q = 1.0f; \
    (vertex).R = static_cast<int>((colour).R * 128.0f); \
    (vertex).G = static_cast<int>((colour).G * 128.0f); \
    (vertex).B = static_cast<int>((colour).B * 128.0f); \
    (vertex).A = static_cast<int>((colour).A * 128.0f); \
    (vertex).Position = t4Vector((x), (y), Depth, 1.0f)

INCLUDE_ASM("render/2drender", __9c2DRender);
#ifdef SKIP_ASM
c2DRender::c2DRender()
{
    Colour.A = 1.0f;
    Colour.R = 1.0f;
    Colour.G = 1.0f;
    Colour.B = 1.0f;
    Depth = 0.01f;
}
#endif

INCLUDE_ASM("render/2drender", drawRect__9c2DRenderffff);
#ifdef SKIP_ASM
void c2DRender::drawRect(float x, float y, float w, float h)
{
    tBxVertex verts[4];
    SET_VERTEX(verts[0], 0.0f, 0.0f, Colour, x, y);
    SET_VERTEX(verts[1], 1.0f, 0.0f, Colour, x + w, y);
    SET_VERTEX(verts[2], 0.0f, 1.0f, Colour, x, y + h);
    SET_VERTEX(verts[3], 1.0f, 1.0f, Colour, x + w, y + h);
    gGraphicsMan.DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRect__9c2DRenderffffG5tARGBT5T5T5);
#ifdef SKIP_ASM
void c2DRender::drawRect(float x, float y, float w, float h, tARGB topLeft, tARGB topRight, tARGB bottomLeft,
                         tARGB bottomRight)
{
    tBxVertex verts[4];
    SET_VERTEX(verts[0], 0.0f, 0.0f, topLeft, x, y);
    SET_VERTEX(verts[1], 1.0f, 0.0f, topRight, x + w, y);
    SET_VERTEX(verts[2], 0.0f, 1.0f, bottomLeft, x, y + h);
    SET_VERTEX(verts[3], 1.0f, 1.0f, bottomRight, x + w, y + h);
    gGraphicsMan.DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawTexturedRect__9c2DRenderffffffff);
#ifdef SKIP_ASM
void c2DRender::drawTexturedRect(float x, float y, float w, float h, float top, float left, float right, float bottom)
{
    tBxVertex verts[4];
    SET_VERTEX(verts[0], left, top, Colour, x, y);
    SET_VERTEX(verts[1], right, top, Colour, x + w, y);
    SET_VERTEX(verts[2], left, bottom, Colour, x, y + h);
    SET_VERTEX(verts[3], right, bottom, Colour, x + w, y + h);
    gGraphicsMan.DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRotatedTexturedRect__9c2DRenderffffffff);
#ifdef SKIP_ASM
// The quad is turned a quarter turn: h runs along the screen's x and w along its y.
void c2DRender::drawRotatedTexturedRect(float x, float y, float w, float h, float top, float left, float right, float bottom)
{
    tBxVertex verts[4];
    SET_VERTEX(verts[0], left, top, Colour, x, y);
    SET_VERTEX(verts[1], left, bottom, Colour, x + h, y);
    SET_VERTEX(verts[2], right, top, Colour, x, y + w);
    SET_VERTEX(verts[3], right, bottom, Colour, x + h, y + w);
    gGraphicsMan.DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawLine__9c2DRenderffff);
#ifdef SKIP_ASM
void c2DRender::drawLine(float x1, float y1, float x2, float y2)
{
    tBxVertex verts[2];
    SET_VERTEX(verts[0], 0.0f, 0.0f, Colour, x1, y1);
    SET_VERTEX(verts[1], 1.0f, 1.0f, Colour, x2, y2);
    gGraphicsMan.RenderLineStrip(2, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawLine__9c2DRenderffffRC5tARGBT5);
#ifdef SKIP_ASM
void c2DRender::drawLine(float x1, float y1, float x2, float y2, const tARGB& start, const tARGB& end)
{
    tBxVertex verts[2];
    SET_VERTEX(verts[0], 0.0f, 0.0f, start, x1, y1);
    SET_VERTEX(verts[1], 1.0f, 1.0f, end, x2, y2);
    gGraphicsMan.RenderLineStrip(2, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRectOutline__9c2DRenderffff);
#ifdef SKIP_ASM
void c2DRender::drawRectOutline(float x, float y, float w, float h)
{
    tBxVertex verts[5];
    SET_VERTEX(verts[0], 0.0f, 0.0f, Colour, x, y);
    SET_VERTEX(verts[1], 1.0f, 0.0f, Colour, x + w, y);
    SET_VERTEX(verts[2], 1.0f, 1.0f, Colour, x + w, y + h);
    SET_VERTEX(verts[3], 0.0f, 1.0f, Colour, x, y + h);
    SET_VERTEX(verts[4], 0.0f, 0.0f, Colour, x, y);
    gGraphicsMan.RenderLineStrip(5, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawTriangle__9c2DRenderffffff);
#ifdef SKIP_ASM
void c2DRender::drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3)
{
    tBxVertex verts[3];
    SET_VERTEX(verts[0], 0.0f, 0.0f, Colour, x1, y1);
    SET_VERTEX(verts[1], 1.0f, 0.0f, Colour, x2, y2);
    SET_VERTEX(verts[2], 1.0f, 1.0f, Colour, x3, y3);
    gGraphicsMan.DrawMenuStrip(3, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", _GLOBAL_$I$__9c2DRender);
#ifdef SKIP_ASM
c2DRender gShapeRenderer;
#endif

// This file's copies of two of the graphics manager's inline functions.
INCLUDE_ASM("render/2drender", RenderLineStrip__12cGraphicsManiPC9tBxVertexi);
#ifdef SKIP_ASM
void cGraphicsMan::RenderLineStrip(int numVertices, const tBxVertex* vertices, int unknown)
{
    gPS2GraphicsMan.RenderLineStrip(numVertices, vertices, unknown);
}
#endif

// Nothing in this file calls it, and its arguments are not known.
INCLUDE_ASM("render/2drender", render2dDrawMenuStrip__12cGraphicsManiPC9tBxVertex);
#ifdef SKIP_ASM
void cGraphicsMan::render2dDrawMenuStrip(int count, const tBxVertex* vertices)
{
    gPS2GraphicsMan.DrawMenuStrip(count, vertices);
}
#endif
