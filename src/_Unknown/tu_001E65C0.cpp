#include "common.h"
#ifdef SKIP_ASM
#include "render/unknown295e90.h"
extern "C" {
void func_001C5310(cUnknown2913B0*);
void func_001C51E8(cUnknown2913B0*, int value, int one);
void func_001CA890(cUnknown2913B0*);
void func_001C6BF8(cUnknown2913B0*);
}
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

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E6620);

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E6AF8__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
// This file's copy of the inline that passes SetTexture on.
void func_001E6AF8(cUnknown295E90*, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E6B18__FP14cUnknown295E90);
#ifdef SKIP_ASM
void func_001E6B18(cUnknown295E90*)
{
    func_001C5310(&D_002913B0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E6B28__FP14cUnknown295E90iif);
#ifdef SKIP_ASM
void func_001E6B28(cUnknown295E90*, int value, int value2, float f)
{
    D_002913B0.func_001C5238(value, value2, f, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E6B38__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001E6B38(cUnknown295E90*, int value)
{
    func_001C51E8(&D_002913B0, value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E6B48__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001E6B48(cUnknown295E90*, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E65C0", func_001E6B58__FP14cUnknown295E90);
#ifdef SKIP_ASM
void func_001E6B58(cUnknown295E90*)
{
    func_001C6BF8(&D_002913B0);
}
#endif
