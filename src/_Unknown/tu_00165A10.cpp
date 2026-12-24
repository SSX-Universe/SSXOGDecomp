// The front-end module: loads the front end's fonts and data and makes the screens by name ("FE3DStartScreen"
// ... "FE3DLoadScreen"). Evidence: strings, the screen factory 0x167648. Role of SSX Tricky's fe/fe3dscene
// (cFE3D); no code match.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
#include "render/unknown295e90.h"
#include "sound/bxaudio.h"
#include "bxassert.h"
#include "fe/fe3dscreen.h"
#include "main/gametable.h"
#include "math/eamath.h"
#include "render/unknown337fe8.h"
extern tAIUnknownTable D_0027A598;
void func_00165A20(float value, float period);
extern float D_002C5B80;
extern float D_002C5B84;
extern int D_002C48AC;
extern "C" float fmodf(float x, float y);
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165A10__11cFE3DScreenf);
#ifdef SKIP_ASM
void cFE3DScreen::func_00165A10(float now)
{
    func_00165A20(now - Unknown0, 1209600.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165A20__Fff);
#ifdef SKIP_ASM
void func_00165A20(float value, float period)
{
    D_002C5B80 = value;
    D_002C5B84 = period;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165A30);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165A98__FPfT0);
#ifdef SKIP_ASM
void func_00165A98(float* value, float* period)
{
    *value = D_002C5B80;
    *period = D_002C5B84;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165AB0__Fff);
#ifdef SKIP_ASM
void func_00165AB0(float value, float period)
{
    D_002C5B80 = value;
    D_002C5B84 = period;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165AC0__Fff);
#ifdef SKIP_ASM
void func_00165AC0(float delta, float period)
{
    D_002C5B80 -= delta;
    float value = fmodf(D_002C5B80, period);
    D_002C5B84 = period;
    D_002C5B80 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165B00__Fv);
#ifdef SKIP_ASM
float func_00165B00()
{
    return D_002C5B80;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165B08__Fff);
#ifdef SKIP_ASM
float func_00165B08(float from, float to)
{
    return (to - from) * D_002C5B80 / D_002C5B84 + from;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165B28__Fii);
#ifdef SKIP_ASM
// 98%: retail converts into $f1 (we get $f2) and adds the two in the other order.
int func_00165B28(int from, int to)
{
    return from + EA::Math::floatToInt((to - from) * D_002C5B80 / D_002C5B84);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", __14cUnknown165B58);

INCLUDE_ASM("_Unknown/tu_00165A10", _$_14cUnknown165B58);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165F18__14cUnknown165B58);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00166208);

INCLUDE_ASM("_Unknown/tu_00165A10", func_001662B8);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00166368);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00166448);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00166510);

INCLUDE_ASM("_Unknown/tu_00165A10", func_001665D0);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167648__11tFE3DModulei);

INCLUDE_ASM("_Unknown/tu_00165A10", func_001678E0);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167990__Fv);
#ifdef SKIP_ASM
void func_00167990()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167998);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167B88);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167BE0);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167EF8);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167F88__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_00167F88()
{
    if (!Unknown498.Unknown8) {
        Unknown498.func_00169EF8();
        Unknown498.func_00169F70();
        Unknown498.func_00169C98();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167FD8__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_00167FD8()
{
    if (!Unknown4C8.Unknown8) {
        Unknown4C8.func_00169EF8();
        Unknown4C8.func_00169F70();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168020__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_00168020()
{
    D_002C56E8->func_001FAED8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168028__Fv);
#ifdef SKIP_ASM
void func_00168028()
{
    D_002C56E8->func_001FAF10();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168030__Fv);
#ifdef SKIP_ASM
void func_00168030()
{
    D_002C56E8->func_001FD340();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168038__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_00168038()
{
    D_002C56E8->Update(1.0f / 60.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168070);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168120__Fv);
#ifdef SKIP_ASM
void func_00168120()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168128);

INCLUDE_ASM("_Unknown/tu_00165A10", func_001681A8__Fv);
#ifdef SKIP_ASM
void func_001681A8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001681B0);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168268__11tFE3DModulei);
#ifdef SKIP_ASM
int tFE3DModule::func_00168268(int player)
{
    ASSERT(player < 2);
    return D_0027A598.func_00154C60(player);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168290__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_00168290()
{
    Unknown0 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001682A0);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168320__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_00168320()
{
    func_00168600();
    func_00168020();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168348);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168430__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_00168430()
{
    UnknownScreen488 = UnknownScreen48C;
    UnknownScreen48C = 0;
    ASSERT(Unknown494 < 2);
    Unknown46C = Unknown494;
    UnknownScreen488->func_0016DE18();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168470__11tFE3DModuleii);
#ifdef SKIP_ASM
void tFE3DModule::func_00168470(int screen, int unknown494)
{
    UnknownScreen48C = func_00167648(screen);
    Unknown494 = unknown494;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001684A8__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_001684A8()
{
    D_0027A598.func_00154218(0);
    D_0027A598.func_00154218(1);
    D_0027A598.func_001540A8(0, 1);
    D_002C48AC = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001684F8);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168598);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168600__11tFE3DModule);

INCLUDE_ASM("_Unknown/tu_00165A10", func_001686C0__11tFE3DModulei);
#ifdef SKIP_ASM
void tFE3DModule::func_001686C0(int arg)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", _GLOBAL_$I$func_00167990__Fv);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168720__14cUnknown337FE8RC4tRGB);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168730__14cUnknown295E90);
#ifdef SKIP_ASM
void func_00168730(cUnknown295E90* graphics)
{
    D_002913B0.func_001C4F10();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168740__14cUnknown295E90);
#ifdef SKIP_ASM
void func_00168740(cUnknown295E90* graphics)
{
    D_002913B0.func_001C4EF0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168750__14cUnknown295E90i);
#ifdef SKIP_ASM
void func_00168750(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C4EE8(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168760__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_00168760(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168780__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_00168780(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5198(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168790__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_00168790(cUnknown295E90* graphics, int value, int value2)
{
    D_002913B0.func_001C5310(value, value2);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001687A0__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001687A0(cUnknown295E90* graphics, int layer)
{
    D_002913B0.func_001C52E8(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001687B0__FP14cUnknown295E90iif);
#ifdef SKIP_ASM
void func_001687B0(cUnknown295E90* graphics, int value, int value2, float f)
{
    D_002913B0.func_001C5238(value, value2, f, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001687C0__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001687C0(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C51E8(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001687D0__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001687D0(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001687E0__FP14cUnknown295E90);
#ifdef SKIP_ASM
void func_001687E0(cUnknown295E90* graphics)
{
    D_002913B0.func_001C5918();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001687F0);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168900__14cUnknown295E90fff);
#ifdef SKIP_ASM
void cUnknown295E90::func_00168900(float fov, float zNear, float zFar)
{
    tView& view = Views[View];
    view.Unknown00 = 0;
    view.Unknown14 = zNear;
    view.Unknown18 = zFar;
    view.Unknown1C = fov;
    D_002913B0.func_001C5358(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168958__14cUnknown295E90ffff);
#ifdef SKIP_ASM
void cUnknown295E90::func_00168958(float x, float y, float w, float h)
{
    Views[View].X = x;
    Views[View].Y = y;
    Views[View].W = w;
    Views[View].H = h;
    D_002913B0.func_001C5860(x, y, w, h);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001689A8__14cUnknown295E90);
#ifdef SKIP_ASM
void func_001689A8(cUnknown295E90* graphics)
{
    D_002913B0.func_001C4CA0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001689B8);

INCLUDE_ASM("_Unknown/tu_00165A10", func_001689E0__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001689E0(void* block)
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
