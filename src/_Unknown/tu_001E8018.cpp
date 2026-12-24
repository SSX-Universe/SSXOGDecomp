#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "render/unknown295e90.h"
extern "C" {
void func_001C5310(cUnknown2913B0*);
void func_001C51E8(cUnknown2913B0*, int value, int one);
void func_001CA890(cUnknown2913B0*);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8018", func_001E8018);

INCLUDE_ASM("_Unknown/tu_001E8018", func_001E8420__FP17cObjUnknown346488P15tInstanceRecordPC8t4MatrixP10tLightMats);

INCLUDE_ASM("_Unknown/tu_001E8018", func_001E84F8);

INCLUDE_ASM("_Unknown/tu_001E8018", _GLOBAL_$I$func_001E8960__FP14cUnknown295E90iif);

INCLUDE_ASM("_Unknown/tu_001E8018", func_001E8960__FP14cUnknown295E90iif);
#ifdef SKIP_ASM
void func_001E8960(cUnknown295E90*, int value, int value2, float f)
{
    D_002913B0.func_001C5238(value, value2, f, 1);
}
#endif
