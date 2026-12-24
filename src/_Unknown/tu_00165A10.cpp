// The front-end module: loads the front end's fonts and data and makes the screens by name ("FE3DStartScreen"
// ... "FE3DLoadScreen"). Evidence: strings, the screen factory 0x167648. Role of SSX Tricky's fe/fe3dscene
// (cFE3D); no code match.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
#include "render/unknown295e90.h"
#include "sound/bxaudio.h"
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165A10);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165A20);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165A30);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165A98);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165AB0);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165AC0);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165B00);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165B08);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165B28);

INCLUDE_ASM("_Unknown/tu_00165A10", __14cUnknown165B58);

INCLUDE_ASM("_Unknown/tu_00165A10", _$_14cUnknown165B58);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165F18__14cUnknown165B58);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00166208);

INCLUDE_ASM("_Unknown/tu_00165A10", func_001662B8);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00166368);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00166448);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00166510);

INCLUDE_ASM("_Unknown/tu_00165A10", func_001665D0);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167648);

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

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167F88);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167FD8);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168020__Fv);
#ifdef SKIP_ASM
void func_00168020()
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

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168038);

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

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168268);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168290);

INCLUDE_ASM("_Unknown/tu_00165A10", func_001682A0);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168320);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168348);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168430);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168470);

INCLUDE_ASM("_Unknown/tu_00165A10", func_001684A8);

INCLUDE_ASM("_Unknown/tu_00165A10", func_001684F8);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168598);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168600);

INCLUDE_ASM("_Unknown/tu_00165A10", func_001686C0__Fv);
#ifdef SKIP_ASM
void func_001686C0()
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

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168900);

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168958);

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
