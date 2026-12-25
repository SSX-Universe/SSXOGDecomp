#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "render/unknown295e90.h"
#endif

INCLUDE_ASM("_Unknown/tu_001BD2D0", func_001BD2D0);
#ifdef SKIP_ASM
extern "C" void func_001BD2D0() {}
#endif

INCLUDE_ASM("_Unknown/tu_001BD2D0", func_001BD2D8);
#ifdef SKIP_ASM
extern "C" void func_001BD2D8() {}
#endif

INCLUDE_ASM("_Unknown/tu_001BD2D0", func_001BD2E0);
#ifdef SKIP_ASM
extern "C" void func_001BD2E0() {}
#endif

INCLUDE_ASM("_Unknown/tu_001BD2D0", func_001BD2E8);
#ifdef SKIP_ASM
extern "C" void func_001BD2E8() {}
#endif

INCLUDE_ASM("_Unknown/tu_001BD2D0", func_001BD2F0);
#ifdef SKIP_ASM
extern "C" void func_001BD2F0() {}
#endif

INCLUDE_ASM("_Unknown/tu_001BD2D0", func_001BD2F8);
#ifdef SKIP_ASM
// Starts a frame on the first view (descriptive account).
extern "C" void func_001BD2F8(cUnknown295E90* graphics)
{
    graphics->Unknown3D0 = 0;
    graphics->Unknown3D4 = graphics->Unknown0D0;
    graphics->View = 0;
    D_002913B0.func_001C2850();
}
#endif

INCLUDE_ASM("_Unknown/tu_001BD2D0", func_001BD318);
#ifdef SKIP_ASM
extern "C" void func_001BD318(cUnknown295E90* graphics)
{
    D_002913B0.func_001C2EE8();
}
#endif

INCLUDE_ASM("_Unknown/tu_001BD2D0", func_001BD328__FP14cUnknown295E90PC8t4Vectorfff);
#ifdef SKIP_ASM
// 55.8%: written from the assembly; registers and layout differ.
// Makes the current matrix the view from a position: turned back by pitch, yaw and roll, then moved there.
void func_001BD328(cUnknown295E90* graphics, const t4Vector* position, float pitch, float yaw, float roll)
{
    t4Matrix* m = reinterpret_cast<t4Matrix*>(graphics->Unknown3D4);
    graphics->Unknown3D4->identity();
    m->rotate(t4Vector(1.0f, 0.0f, 0.0f, 0.0f), -pitch);
    m->rotate(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), -yaw);
    m->rotate(t4Vector(0.0f, 1.0f, 0.0f, 0.0f), -roll);
    t4Vector offset = -*position;
    offset.w() = -offset.w();
    ASSERT(offset.w() == 1.0f);
    m->Rows[3] = *reinterpret_cast<t4Matrix*>(graphics->Unknown3D4) * offset;
}
#endif
