#include "common.h"
#ifdef SKIP_ASM
#include "render/unknown295e90.h"
extern "C" {
void func_001C5310(cUnknown2913B0*);
void func_001C51E8(cUnknown2913B0*, int value, int one);
void func_001CA890(cUnknown2913B0*);
void func_001E0468(cUnknown2913B0*);
}
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E0468);

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E0598);

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E06C8__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
// This file's copy of the inline that passes SetTexture on.
void func_001E06C8(cUnknown295E90*, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E06E8__FP14cUnknown295E90);
#ifdef SKIP_ASM
void func_001E06E8(cUnknown295E90*)
{
    func_001C5310(&D_002913B0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E06F8__FP14cUnknown295E90iif);
#ifdef SKIP_ASM
void func_001E06F8(cUnknown295E90*, int value, int value2, float f)
{
    D_002913B0.func_001C5238(value, value2, f, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E0708__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001E0708(cUnknown295E90*, int value)
{
    func_001C51E8(&D_002913B0, value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E0718__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001E0718(cUnknown295E90*, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E0728__FP14cUnknown295E90);
#ifdef SKIP_ASM
void func_001E0728(cUnknown295E90*)
{
    func_001E0468(&D_002913B0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E0738__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001E0738(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
