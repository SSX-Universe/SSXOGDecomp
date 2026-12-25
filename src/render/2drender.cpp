#include "common.h"
#include "render/unknown337fe8.h"
#include "render/unknown295e90.h"

// The 2D renderer (unnamed class; SSX Tricky's _Unknown/tu_0019B0D0). This game has eight of Tricky's twelve drawing
// functions: none takes an angle or tVec4F colours.

// Descriptive name: a vertex's colour, from channels of 0 to 1, and its position. The statement order of the
// drawing functions below only comes out with the position built before the colours are stored.
static inline void setVertex(tBxVertex& vert, const t4Vector& pos, float r, float g, float b, float a)
{
    vert.R = static_cast<int>(r * 128.0f);
    vert.G = static_cast<int>(g * 128.0f);
    vert.B = static_cast<int>(b * 128.0f);
    vert.A = static_cast<int>(a * 128.0f);
    vert.Position = pos;
}

// The vertex macro SSX Tricky's decomp uses: retail's order comes out of it (drawRectOutline).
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
// 96.0%: checked against the assembly; the behaviour is the same; the second vertex only: retail stores its blue
// first and its w last.
void c2DRender::drawRect(float x, float y, float w, float h)
{
    tBxVertex verts[4];
    float x2 = x + w;
    float y2 = y + h;
    float r = Colour.R;
    float g = Colour.G;
    float b = Colour.B;
    float a = Colour.A;
    float z = Depth;
    verts[0].U = 0.0f;
    verts[0].V = 0.0f;
    verts[0].Q = 1.0f;
    setVertex(verts[0], t4Vector(x, y, z, 1.0f), r, g, b, a);
    verts[1].U = 1.0f;
    verts[1].V = 0.0f;
    verts[1].Q = 1.0f;
    setVertex(verts[1], t4Vector(x2, y, z, 1.0f), r, g, b, a);
    verts[2].U = 0.0f;
    verts[2].V = 1.0f;
    verts[2].Q = 1.0f;
    setVertex(verts[2], t4Vector(x, y2, z, 1.0f), r, g, b, a);
    verts[3].U = 1.0f;
    verts[3].V = 1.0f;
    verts[3].Q = 1.0f;
    setVertex(verts[3], t4Vector(x2, y2, z, 1.0f), r, g, b, a);
    D_00295E90.DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRect__9c2DRenderffffG5tARGBT5T5T5);
#ifdef SKIP_ASM
// 93.1%: differing rows checked against the assembly; the conversions of each vertex's colour are in another order.
// Written with setVertex() as the others are it is further off.
void c2DRender::drawRect(float x, float y, float w, float h, tARGB topLeft, tARGB topRight, tARGB bottomLeft,
                                   tARGB bottomRight)
{
    tBxVertex verts[4];
    float x2 = x + w;
    float y2 = y + h;
    SET_VERTEX(verts[0], 0.0f, 0.0f, topLeft, x, y);
    SET_VERTEX(verts[1], 1.0f, 0.0f, topRight, x2, y);
    SET_VERTEX(verts[2], 0.0f, 1.0f, bottomLeft, x, y2);
    SET_VERTEX(verts[3], 1.0f, 1.0f, bottomRight, x2, y2);
    D_00295E90.DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawTexturedRect__9c2DRenderffffffff);
#ifdef SKIP_ASM
// 96.6%: differing rows checked against the assembly; the second vertex only, as in drawRect.
void c2DRender::drawTexturedRect(float x, float y, float w, float h, float top, float left, float right, float bottom)
{
    tBxVertex verts[4];
    float x2 = x + w;
    float y2 = y + h;
    float r = Colour.R;
    float g = Colour.G;
    float b = Colour.B;
    float a = Colour.A;
    float z = Depth;
    verts[0].U = left;
    verts[0].V = top;
    verts[0].Q = 1.0f;
    setVertex(verts[0], t4Vector(x, y, z, 1.0f), r, g, b, a);
    verts[1].V = top;
    verts[1].Q = 1.0f;
    setVertex(verts[1], t4Vector(x2, y, z, 1.0f), r, g, b, a);
    verts[2].U = left;
    verts[2].V = bottom;
    verts[2].Q = 1.0f;
    verts[1].U = right;
    setVertex(verts[2], t4Vector(x, y2, z, 1.0f), r, g, b, a);
    verts[3].U = right;
    verts[3].V = bottom;
    verts[3].Q = 1.0f;
    setVertex(verts[3], t4Vector(x2, y2, z, 1.0f), r, g, b, a);
    D_00295E90.DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRotatedTexturedRect__9c2DRenderffffffff);
#ifdef SKIP_ASM
// 96.6%: checked against the assembly; the behaviour is the same; the second vertex only, as in drawRect.
void c2DRender::drawRotatedTexturedRect(float x, float y, float w, float h, float top, float left, float right, float bottom)
{
    tBxVertex verts[4];
    // The quad is turned a quarter turn: h runs along the screen's x and w along its y.
    float x2 = x + h;
    float y2 = y + w;
    float r = Colour.R;
    float g = Colour.G;
    float b = Colour.B;
    float a = Colour.A;
    float z = Depth;
    verts[0].U = left;
    verts[0].V = top;
    verts[0].Q = 1.0f;
    setVertex(verts[0], t4Vector(x, y, z, 1.0f), r, g, b, a);
    verts[1].V = bottom;
    verts[1].Q = 1.0f;
    setVertex(verts[1], t4Vector(x2, y, z, 1.0f), r, g, b, a);
    verts[2].U = right;
    verts[2].V = top;
    verts[2].Q = 1.0f;
    verts[1].U = left;
    setVertex(verts[2], t4Vector(x, y2, z, 1.0f), r, g, b, a);
    verts[3].U = right;
    verts[3].V = bottom;
    verts[3].Q = 1.0f;
    setVertex(verts[3], t4Vector(x2, y2, z, 1.0f), r, g, b, a);
    D_00295E90.DrawMenuStrip(4, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawLine__9c2DRenderffff);
#ifdef SKIP_ASM
void c2DRender::drawLine(float x1, float y1, float x2, float y2)
{
    tBxVertex verts[2];
    float r = Colour.R;
    float g = Colour.G;
    float b = Colour.B;
    float a = Colour.A;
    float z = Depth;
    verts[0].U = 0.0f;
    verts[0].V = 0.0f;
    verts[0].Q = 1.0f;
    setVertex(verts[0], t4Vector(x1, y1, z, 1.0f), r, g, b, a);
    verts[1].U = 1.0f;
    verts[1].V = 1.0f;
    verts[1].Q = 1.0f;
    setVertex(verts[1], t4Vector(x2, y2, z, 1.0f), r, g, b, a);
    D_00295E90.RenderLineStrip(2, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawLine__9c2DRenderffffRC5tARGBT5);
#ifdef SKIP_ASM
// 99.5%: differing rows checked against the assembly; the two alphas are in each other's registers. With
// setVertex() it is further off.
void c2DRender::drawLine(float x1, float y1, float x2, float y2, const tARGB& start, const tARGB& end)
{
    tBxVertex verts[2];
    float z = Depth;
    float r0 = start.R;
    float g0 = start.G;
    float b0 = start.B;
    float a0 = start.A;
    float r1 = end.R;
    float g1 = end.G;
    float b1 = end.B;
    float a1 = end.A;
    verts[0].U = 0.0f;
    verts[0].V = 0.0f;
    verts[0].Q = 1.0f;
    verts[0].R = static_cast<int>(r0 * 128.0f);
    verts[0].G = static_cast<int>(g0 * 128.0f);
    verts[0].B = static_cast<int>(b0 * 128.0f);
    verts[0].A = static_cast<int>(a0 * 128.0f);
    verts[0].Position = t4Vector(x1, y1, z, 1.0f);
    verts[1].U = 1.0f;
    verts[1].V = 1.0f;
    verts[1].Q = 1.0f;
    verts[1].R = static_cast<int>(r1 * 128.0f);
    verts[1].G = static_cast<int>(g1 * 128.0f);
    verts[1].B = static_cast<int>(b1 * 128.0f);
    verts[1].A = static_cast<int>(a1 * 128.0f);
    verts[1].Position = t4Vector(x2, y2, z, 1.0f);
    D_00295E90.RenderLineStrip(2, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawRectOutline__9c2DRenderffff);
#ifdef SKIP_ASM
void c2DRender::drawRectOutline(float x, float y, float w, float h)
{
    tBxVertex verts[5];
    float x2 = x + w;
    float y2 = y + h;
    SET_VERTEX(verts[0], 0.0f, 0.0f, Colour, x, y);
    SET_VERTEX(verts[1], 1.0f, 0.0f, Colour, x2, y);
    SET_VERTEX(verts[2], 1.0f, 1.0f, Colour, x2, y2);
    SET_VERTEX(verts[3], 0.0f, 1.0f, Colour, x, y2);
    SET_VERTEX(verts[4], 0.0f, 0.0f, Colour, x, y);
    D_00295E90.RenderLineStrip(5, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", drawTriangle__9c2DRenderffffff);
#ifdef SKIP_ASM
// 96.5%: differing rows checked against the assembly; the second vertex only, as in drawRect.
void c2DRender::drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3)
{
    tBxVertex verts[3];
    float r = Colour.R;
    float g = Colour.G;
    float b = Colour.B;
    float a = Colour.A;
    float z = Depth;
    verts[0].U = 0.0f;
    verts[0].V = 0.0f;
    verts[0].Q = 1.0f;
    setVertex(verts[0], t4Vector(x1, y1, z, 1.0f), r, g, b, a);
    verts[1].U = 1.0f;
    verts[1].Q = 1.0f;
    verts[1].V = 0.0f;
    setVertex(verts[1], t4Vector(x2, y2, z, 1.0f), r, g, b, a);
    verts[2].U = 1.0f;
    verts[2].V = 1.0f;
    verts[2].Q = 1.0f;
    setVertex(verts[2], t4Vector(x3, y3, z, 1.0f), r, g, b, a);
    D_00295E90.DrawMenuStrip(3, verts, 0);
}
#endif

INCLUDE_ASM("render/2drender", _GLOBAL_$I$__9c2DRender);
#ifdef SKIP_ASM
c2DRender gShapeRenderer;
#endif

// This file's copies of two of the graphics manager's inline functions.
INCLUDE_ASM("render/2drender", RenderLineStrip__14cUnknown295E90iPC9tBxVertexi);
#ifdef SKIP_ASM
void cUnknown295E90::RenderLineStrip(int numVertices, const tBxVertex* vertices, int unknown)
{
    D_002913B0.RenderLineStrip(numVertices, vertices, unknown);
}
#endif

// Nothing in this file calls it, and its arguments are not known.
INCLUDE_ASM("render/2drender", render2dDrawMenuStrip__14cUnknown295E90iPC9tBxVertex);
#ifdef SKIP_ASM
void cUnknown295E90::render2dDrawMenuStrip(int count, const tBxVertex* vertices)
{
    D_002913B0.DrawMenuStrip(count, vertices);
}
#endif
