#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h" // tBoarderRenderRecord
#include "render/graphicsman.h"
extern float kTrailFade[]; // the trail's alpha along its length, eight steps
#include "bxassert.h"
// Four floats: a level, then three that are at most one (descriptive name).
struct tUnknown1E65C0 {
    void func_001E65C0(float a, float b, float c, float d);
    void func_001E6600();
    void func_001E6608();
    void func_001E6610();
    void func_001E6618();
    float Unknown00;
    float Unknown04;
    float Unknown08;
    float Unknown0C;
};
#endif

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E65C0__14tUnknown1E65C0ffff);
#ifdef SKIP_ASM
void tUnknown1E65C0::func_001E65C0(float a, float b, float c, float d)
{
    ASSERT(b <= 1.0f && c <= 1.0f && d <= 1.0f);
    Unknown00 = a;
    Unknown04 = b;
    Unknown08 = c;
    Unknown0C = d;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E6600__14tUnknown1E65C0);
#ifdef SKIP_ASM
void tUnknown1E65C0::func_001E6600()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E6608__14tUnknown1E65C0);
#ifdef SKIP_ASM
void tUnknown1E65C0::func_001E6608()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E6610__14tUnknown1E65C0);
#ifdef SKIP_ASM
void tUnknown1E65C0::func_001E6610()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E6618__14tUnknown1E65C0);
#ifdef SKIP_ASM
void tUnknown1E65C0::func_001E6618()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E6620__FP20tBoarderRenderRecordP20tBoarderRenderMatrix);
#ifdef SKIP_ASM
// Descriptive name: a vertex's colour from one with alpha first.
static inline void setVertexColour(tBxVertex& vertex, const tBoarderRenderVector& colour)
{
    vertex.R = static_cast<int>(colour.Values[1] * 128.0f);
    vertex.G = static_cast<int>(colour.Values[2] * 128.0f);
    vertex.B = static_cast<int>(colour.Values[3] * 128.0f);
    vertex.A = static_cast<int>(colour.Values[0] * 128.0f);
}
// Draws a rider's trail: two ribbons, each from the newest matrix back through the ring, fading along the way. One
// side of a ribbon has the record's alpha, the other the table's.
void func_001E6620(tBoarderRenderRecord* record, tBoarderRenderMatrix* newest)
{
    tBoarderRenderVector fade = record->Colour; // alpha first
    tBxVertex vertices[16];
    int count;
    tBxVertex* second = &vertices[1];
    tBxVertex* first = &vertices[0];

    gGraphicsMan.BoarderRenderSetTexture(-1, 1);
    gGraphicsMan.SetPixelTest(0, 0, 0.08f);
    gGraphicsMan.SetDepthMask(1);
    gGraphicsMan.SetBlendMode(3);
    gGraphicsMan.SetAlphaSort(2, 0);

    // the first ribbon
    {
        const float* alpha = &kTrailFade[7 - record->Count];
        fade.Values[0] = *alpha;
        int index = record->NextSlot - 1;
        setVertexColour(*first, fade);
        vertices[0].Position = reinterpret_cast<const t4Vector*>(newest)[0];
        setVertexColour(*second, record->Colour);
        vertices[1].Position = reinterpret_cast<const t4Vector*>(newest)[1];
        count = 2;
        for (int i = 0; i < record->Count; i++) {
            if (index < 0) {
                index = 6;
            }
            fade.Values[0] = alpha[i];
            tBxVertex& outer = vertices[count++];
            setVertexColour(outer, fade);
            outer.Position = reinterpret_cast<const t4Vector*>(&record->Matrices[index])[0];
            tBxVertex& inner = vertices[count++];
            setVertexColour(inner, record->Colour);
            inner.Position = reinterpret_cast<const t4Vector*>(&record->Matrices[index])[1];
            index--;
        }
        gGraphicsMan.boarderrenderRenderStrip(count, vertices, 0);
    }
    // the second
    {
        const float* alpha = &kTrailFade[7 - record->Count];
        fade.Values[0] = *alpha;
        int index = record->NextSlot - 1;
        setVertexColour(*first, fade);
        vertices[0].Position = reinterpret_cast<const t4Vector*>(newest)[2];
        setVertexColour(*second, record->Colour);
        vertices[1].Position = reinterpret_cast<const t4Vector*>(newest)[3];
        count = 2;
        for (int i = 0; i < record->Count; i++) {
            if (index < 0) {
                index = 6;
            }
            fade.Values[0] = alpha[i];
            tBxVertex& outer = vertices[count++];
            setVertexColour(outer, fade);
            outer.Position = reinterpret_cast<const t4Vector*>(&record->Matrices[index])[2];
            tBxVertex& inner = vertices[count++];
            setVertexColour(inner, record->Colour);
            inner.Position = reinterpret_cast<const t4Vector*>(&record->Matrices[index])[3];
            index--;
        }
        gGraphicsMan.boarderrenderRenderStrip(count, vertices, 0);
    }

    gGraphicsMan.SetPixelTest(0, 2, 0.08f);
    gGraphicsMan.SetDepthMask(0);
    gGraphicsMan.SetAlphaSort(0, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E6AF8__FP12cGraphicsManii);
#ifdef SKIP_ASM
// This file's copy of the inline that passes SetTexture on.
void func_001E6AF8(cGraphicsMan*, int textureId, int context)
{
    if (textureId < 0) {
        gPS2GraphicsMan.SetTexture(-1, context);
    } else {
        gPS2GraphicsMan.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E6B18__FP12cGraphicsManii);
#ifdef SKIP_ASM
void func_001E6B18(cGraphicsMan*, int value, int value2)
{
    gPS2GraphicsMan.SetAlphaSort(value, value2);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E6B28__FP12cGraphicsManiif);
#ifdef SKIP_ASM
void func_001E6B28(cGraphicsMan*, int value, int value2, float f)
{
    gPS2GraphicsMan.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E6B38__FP12cGraphicsMani);
#ifdef SKIP_ASM
void func_001E6B38(cGraphicsMan*, int value)
{
    gPS2GraphicsMan.SetDepthMask(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E6B48__FP12cGraphicsMani);
#ifdef SKIP_ASM
void func_001E6B48(cGraphicsMan*, int value)
{
    gPS2GraphicsMan.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E6B58__FP12cGraphicsManiPC9tBxVertex);
#ifdef SKIP_ASM
void func_001E6B58(cGraphicsMan*, int count, const tBxVertex* vertices)
{
    gPS2GraphicsMan.RenderPointStrip(count, vertices);
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// The trail's alpha along its length, eight steps.
float kTrailFade[8] = { 0.65f, 0.45499998f, 0.31849998f, 0.22294998f, 0.15606499f, 0.10924549f, 0.07647184f, 0.0f };
#endif
