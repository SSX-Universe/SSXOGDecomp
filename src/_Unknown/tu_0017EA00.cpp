// The load screen ("Loading...") and the flipbook screen (trick book, "%2d OF 50 TRICKS COMPLETED"). SSX
// Tricky's cFE3DStateTrickBook by role.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "render/unknown295e90.h"
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EA00);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EA50);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EA90);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EB60);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EBA0);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EBA8);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EC58__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_0017EC58(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EC78__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_0017EC78(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EC88);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EDA8);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EE28);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EF40);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EFC8);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017F0F0);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017F1A8);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017F748);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017F848);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017FF10);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00180168__Fv);
#ifdef SKIP_ASM
void func_00180168()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00180170__Fv);
#ifdef SKIP_ASM
void func_00180170()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00180178);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_001808C8);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00180BA0__Fv);
#ifdef SKIP_ASM
int func_00180BA0()
{
    return -0x1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00180BA8__Fv);
#ifdef SKIP_ASM
int func_00180BA8()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", _GLOBAL_$I$func_0017EC58__FP14cUnknown295E90ii);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00180C08__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_00180C08(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00180C28__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_00180C28(cUnknown295E90* graphics, int layer)
{
    D_002913B0.func_001C52E8(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00180C38);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00180D48);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00180DA0);
