// The movie player ("mpegbuff", "streambuff") and the character select screen (cFE3DCharSelScreen, "CharSel",
// "3DCharObj", vtable 0x2B08B0). SSX Tricky's fe3dstates_character by role.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "render/unknown295e90.h"
#include "bxassert.h"
#include "fe/fe3dscreen.h"
extern "C" void* func_0023D388(void* movie);
extern "C" void func_0023D4A8(void* movie, void* frame);
extern int D_002C7F88[12];
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170B68__11tFE3DColourfff);
#ifdef SKIP_ASM
void tFE3DColour::func_00170B68(float r, float g, float b)
{
    ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
    A = 1.0f;
    R = r;
    G = g;
    B = b;
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170BB8);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170C30);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170CA0);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170D28__FPv);
#ifdef SKIP_ASM
void func_00170D28(void* movie)
{
    void* frame = func_0023D388(movie);
    if (frame) {
        do {
            func_0023D4A8(movie, frame);
            frame = func_0023D388(movie);
        } while (frame);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170D70);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170E30);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170F50);

INCLUDE_ASM("_Unknown/tu_00170B68", func_001712C0__FP14cUnknown2913B0i);
#ifdef SKIP_ASM
void func_001712C0(cUnknown2913B0* state, int value)
{
    state->func_001C3BF0(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_001712C8__Fv);
#ifdef SKIP_ASM
void func_001712C8()
{
    for (int i = 11; i >= 0; i--) {
        D_002C7F88[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171300);

INCLUDE_ASM("_Unknown/tu_00170B68", func_001714A0);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171540);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171608);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171688);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171770);

INCLUDE_ASM("_Unknown/tu_00170B68", func_001717E8);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171AF8);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171DC0);

INCLUDE_ASM("_Unknown/tu_00170B68", func_0016CF98__18cFE3DCharSelScreeni);
#ifdef SKIP_ASM
void cFE3DCharSelScreen::func_0016CF98(int arg)
{
    func_0017C140(arg);
    UnknownB3C->func_001686C0(arg);
    UnknownBA4->func_001748C8(arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170AB0__18cFE3DCharSelScreen);
#ifdef SKIP_ASM
int cFE3DCharSelScreen::func_00170AB0()
{
    int flags = reinterpret_cast<cFE3DObject*>(func_0016DE00(UnknownB3C->Unknown46C))->Unknown98 & 8;
    return flags != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171F08);

INCLUDE_ASM("_Unknown/tu_00170B68", _GLOBAL_$I$func_001712C0__FP14cUnknown2913B0i);

INCLUDE_ASM("_Unknown/tu_00170B68", func_001720B0__FPCi);
#ifdef SKIP_ASM
bool func_001720B0(const int* object)
{
    return object[0xBA0 / 4] == 0;
}
#endif
