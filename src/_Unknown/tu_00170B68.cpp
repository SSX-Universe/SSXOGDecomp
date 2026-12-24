// The movie player ("mpegbuff", "streambuff") and the character select screen (cFE3DCharSelScreen, "CharSel",
// "3DCharObj", vtable 0x2B08B0). SSX Tricky's fe3dstates_character by role.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "render/unknown295e90.h"
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170B68);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170BB8);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170C30);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170CA0);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170D28);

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

INCLUDE_ASM("_Unknown/tu_00170B68", func_001712C8);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171300);

INCLUDE_ASM("_Unknown/tu_00170B68", func_001714A0);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171540);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171608);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171688);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171770);

INCLUDE_ASM("_Unknown/tu_00170B68", func_001717E8);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171AF8);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171DC0);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171E80);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171ED8);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171F08);

INCLUDE_ASM("_Unknown/tu_00170B68", _GLOBAL_$I$func_001712C0__FP14cUnknown2913B0i);

INCLUDE_ASM("_Unknown/tu_00170B68", func_001720B0__FPCi);
#ifdef SKIP_ASM
bool func_001720B0(const int* object)
{
    return object[0xBA0 / 4] == 0;
}
#endif
