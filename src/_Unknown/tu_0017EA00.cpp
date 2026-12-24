// The load screen ("Loading...") and the flipbook screen (trick book, "%2d OF 50 TRICKS COMPLETED"). SSX
// Tricky's cFE3DStateTrickBook by role.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "render/unknown295e90.h"
#include "fe/fe3dscreen.h"
#include "main/gametable.h"
extern tAIUnknownTable D_0027A598;
#include "sound/bxaudio.h"
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", __15cFE3DLoadScreenP11tFE3DModule);
#ifdef SKIP_ASM
cFE3DLoadScreen::cFE3DLoadScreen(tFE3DModule* module)
    : cFE3DScreen(module)
{
    UnknownB38 = 8;
    UnknownB3C = module;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", _$_15cFE3DLoadScreen);
#ifdef SKIP_ASM
cFE3DLoadScreen::~cFE3DLoadScreen()
{
    if (D_0027A598.Unknown073C) {
        D_002913B0.Unknown13C4 = 1;
    } else {
        D_002913B0.Unknown13C4 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EA90);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0016DC60__15cFE3DLoadScreen);
#ifdef SKIP_ASM
int cFE3DLoadScreen::func_0016DC60()
{
    if (D_002C56E8->func_001F87D8()) {
        UnknownB3C->func_00168290();
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0016CF38__15cFE3DLoadScreen);
#ifdef SKIP_ASM
void cFE3DLoadScreen::func_0016CF38()
{
    cFE3DScreen::func_0016CF38();
}
#endif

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

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00180D48__14cUnknown295E90fff);
#ifdef SKIP_ASM
void cUnknown295E90::func_00180D48(float fov, float zNear, float zFar)
{
    tView& view = Views[View];
    view.Unknown00 = 0;
    view.Unknown14 = zNear;
    view.Unknown18 = zFar;
    view.Unknown1C = fov;
    D_002913B0.func_001C5358(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00180DA0__14cUnknown295E90ffff);
#ifdef SKIP_ASM
void cUnknown295E90::func_00180DA0(float x, float y, float w, float h)
{
    Views[View].X = x;
    Views[View].Y = y;
    Views[View].W = w;
    Views[View].H = h;
    D_002913B0.func_001C5860(x, y, w, h);
}
#endif
