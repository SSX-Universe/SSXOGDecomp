#include "common.h"
#ifdef SKIP_ASM
#include "render/unknown295e90.h"
extern "C" {
void func_001C5310(cUnknown2913B0*);
void func_001C51E8(cUnknown2913B0*, int value, int one);
void func_001CA890(cUnknown2913B0*);
}
#include "realmem.h"

// Placeholder classes: only the members these functions use. Descriptive names.
struct tUnknown1E64B0 {
    void func_001E64B0();
    void func_001E64C0();
    void func_001E6458();
    void func_001E6460();
    void func_001E6468();
    void func_001E6478();
    int func_001E64A0();
    void func_001E64A8();
    int func_001E64D0();
    int func_001E64D8();
    int func_001E64E0();
    int func_001E64E8();
    void func_001E6280(int value);
    tUnknown1E64B0* func_001E6288();
    void func_001E6518();
    int Unknown00;
    int Unknown04;
    char Unknown08[0xC];
    int Unknown14;
    char Unknown18[0x170];
    int Unknown188;
    char Unknown18C[0x29C];
    int Unknown428;
    int Unknown42C;
};
struct tUnknown1E2570 {
    void func_001E2570();
    void func_001E3C60(int value);
    char Unknown000[0xF0];
    float UnknownF0;
    float UnknownF4;
    float UnknownF8;
    char Unknown0FC[0x30C];
    float Unknown408;
    int Unknown40C;
    int Unknown410;
    int Unknown414;
    int Unknown418;
};
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E14C0);

INCLUDE_ASM("ui/replayoverlay", func_001E15A8);

INCLUDE_ASM("ui/replayoverlay", func_001E15C0);

INCLUDE_ASM("ui/replayoverlay", func_001E2420);

INCLUDE_ASM("ui/replayoverlay", func_001E2570__14tUnknown1E2570);
#ifdef SKIP_ASM
void tUnknown1E2570::func_001E2570()
{
    if (Unknown418 == 2) {
        UnknownF0 = UnknownF8;
    } else if (Unknown418 == 1) {
        UnknownF0 = UnknownF4;
    } else {
        UnknownF0 = 480.0f;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E25B0);

INCLUDE_ASM("ui/replayoverlay", func_001E2660);

INCLUDE_ASM("ui/replayoverlay", func_001E2688);

INCLUDE_ASM("ui/replayoverlay", func_001E2D58);

INCLUDE_ASM("ui/replayoverlay", func_001E3360);

INCLUDE_ASM("ui/replayoverlay", func_001E3C60__14tUnknown1E2570i);
#ifdef SKIP_ASM
void tUnknown1E2570::func_001E3C60(int value)
{
    Unknown408 = 1.0f;
    Unknown410 = value;
    Unknown40C = 60;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E3C80);

INCLUDE_ASM("ui/replayoverlay", func_001E4340);

INCLUDE_ASM("ui/replayoverlay", func_001E44F8);

INCLUDE_ASM("ui/replayoverlay", func_001E4508);

INCLUDE_ASM("ui/replayoverlay", func_001E4B18);

INCLUDE_ASM("ui/replayoverlay", func_001E52A8);

INCLUDE_ASM("ui/replayoverlay", func_001E53E0);

INCLUDE_ASM("ui/replayoverlay", func_001E5480);

INCLUDE_ASM("ui/replayoverlay", func_001E5588);

INCLUDE_ASM("ui/replayoverlay", func_001E5608);

INCLUDE_ASM("ui/replayoverlay", func_001E5998);

INCLUDE_ASM("ui/replayoverlay", func_001E5A40);

INCLUDE_ASM("ui/replayoverlay", func_001E5AD8);

INCLUDE_ASM("ui/replayoverlay", func_001E5CB8);

INCLUDE_ASM("ui/replayoverlay", func_001E5D98);

INCLUDE_ASM("ui/replayoverlay", func_001E5E30);

INCLUDE_ASM("ui/replayoverlay", func_001E5E98);

INCLUDE_ASM("ui/replayoverlay", func_001E5F10);

INCLUDE_ASM("ui/replayoverlay", func_001E5F20);

INCLUDE_ASM("ui/replayoverlay", func_001E5F30);

INCLUDE_ASM("ui/replayoverlay", func_001E6018);

INCLUDE_ASM("ui/replayoverlay", func_001E6030__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
// This file's copy of the inline that passes SetTexture on.
void func_001E6030(cUnknown295E90*, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6050__FP14cUnknown295E90iif);
#ifdef SKIP_ASM
void func_001E6050(cUnknown295E90*, int value, int value2, float f)
{
    D_002913B0.func_001C5238(value, value2, f, 1);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6060__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001E6060(cUnknown295E90*, int value)
{
    D_002913B0.func_001C52E8(value);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6070__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001E6070(cUnknown295E90*, int value)
{
    func_001C51E8(&D_002913B0, value, 1);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6080__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001E6080(cUnknown295E90*, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6090);

INCLUDE_ASM("ui/replayoverlay", func_001E61A0);

INCLUDE_ASM("ui/replayoverlay", func_001E61F8);

INCLUDE_ASM("ui/replayoverlay", func_001E6248);

INCLUDE_ASM("ui/replayoverlay", func_001E6268);

INCLUDE_ASM("ui/replayoverlay", func_001E6270);

INCLUDE_ASM("ui/replayoverlay", func_001E6278);

INCLUDE_ASM("ui/replayoverlay", func_001E6280__14tUnknown1E64B0i);
#ifdef SKIP_ASM
void tUnknown1E64B0::func_001E6280(int value)
{
    Unknown188 = value;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6288__14tUnknown1E64B0);
#ifdef SKIP_ASM
tUnknown1E64B0* tUnknown1E64B0::func_001E6288()
{
    return this;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6290);

INCLUDE_ASM("ui/replayoverlay", func_001E6458__14tUnknown1E64B0);
#ifdef SKIP_ASM
void tUnknown1E64B0::func_001E6458()
{
    Unknown428 = 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6460__14tUnknown1E64B0);
#ifdef SKIP_ASM
void tUnknown1E64B0::func_001E6460()
{
    Unknown42C = 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6468__14tUnknown1E64B0);
#ifdef SKIP_ASM
void tUnknown1E64B0::func_001E6468()
{
    Unknown428 = 1;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6478__14tUnknown1E64B0);
#ifdef SKIP_ASM
void tUnknown1E64B0::func_001E6478()
{
    Unknown42C = 1;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6488);

INCLUDE_ASM("ui/replayoverlay", func_001E64A0__14tUnknown1E64B0);
#ifdef SKIP_ASM
int tUnknown1E64B0::func_001E64A0()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E64A8__14tUnknown1E64B0);
#ifdef SKIP_ASM
void tUnknown1E64B0::func_001E64A8()
{
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E64B0__14tUnknown1E64B0);
#ifdef SKIP_ASM
void tUnknown1E64B0::func_001E64B0()
{
    Unknown00 = Unknown14;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E64C0__14tUnknown1E64B0);
#ifdef SKIP_ASM
void tUnknown1E64B0::func_001E64C0()
{
    Unknown14 = Unknown00;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E64D0__14tUnknown1E64B0);
#ifdef SKIP_ASM
int tUnknown1E64B0::func_001E64D0()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E64D8__14tUnknown1E64B0);
#ifdef SKIP_ASM
int tUnknown1E64B0::func_001E64D8()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E64E0__14tUnknown1E64B0);
#ifdef SKIP_ASM
int tUnknown1E64B0::func_001E64E0()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E64E8__14tUnknown1E64B0);
#ifdef SKIP_ASM
int tUnknown1E64B0::func_001E64E8()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E64F0);

INCLUDE_ASM("ui/replayoverlay", func_001E6518__14tUnknown1E64B0);
#ifdef SKIP_ASM
void tUnknown1E64B0::func_001E6518()
{
    Unknown00 = 0;
    Unknown04 = 0;
    MEM_fill(Unknown08, 0, 0x40);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6538);

INCLUDE_ASM("ui/replayoverlay", func_001E6548);

INCLUDE_ASM("ui/replayoverlay", func_001E6558__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001E6558(void* block)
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
