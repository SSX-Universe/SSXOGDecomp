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
    graphics->mViewStackIdx = 0;
    graphics->CurrentView = graphics->ViewStack;
    graphics->mViewportStackIdx = 0;
    D_002913B0.Init();
}
#endif

INCLUDE_ASM("_Unknown/tu_001BD2D0", func_001BD318);
#ifdef SKIP_ASM
extern "C" void func_001BD318(cUnknown295E90* graphics)
{
    D_002913B0.Purge();
}
#endif

INCLUDE_ASM("_Unknown/tu_001BD2D0", func_001BD328__FP14cUnknown295E90PC8t4Vectorfff);
#ifdef SKIP_ASM
static inline void multiplyInto(t4vect& result, const t4Matrix& m, const t4Vector& v)
{
    ASSERT(v.w() == 1.0f);
    asm("lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x10(%1)\n"
        "lqc2 $vf6, 0x20(%1)\n"
        "lqc2 $vf7, 0x30(%1)\n"
        "lqc2 $vf8, 0x0(%2)\n"
        "vmulax.xyzw ACC, $vf4, $vf8x\n"
        "vmadday.xyzw ACC, $vf5, $vf8y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
        "vmaddw.xyzw $vf12, $vf7, $vf8w\n"
        "sqc2 $vf12, %0"
        : "=m"(result)
        : "r"(&m), "r"(&v));
}
// 98.7%: checked against the assembly; the behaviour is the same; at the end retail keeps the position vector's address
// in a register of its own.
// Makes the current matrix the view from a position: turned back by pitch, yaw and roll, then moved there. It starts
// not from the identity but from the matrix that exchanges y and z (the world's z is up, the view's y).
void func_001BD328(cUnknown295E90* graphics, const t4Vector* position, float pitch, float yaw, float roll)
{
#define VIEW_MATRIX reinterpret_cast<t4Matrix*>(graphics->CurrentView)
    tDrawMatrix* view = graphics->CurrentView;
    view->M[0][0] = 1.0f;
    view->M[1][0] = 0.0f;
    view->M[2][0] = 0.0f;
    view->M[3][0] = 0.0f;
    view->M[0][1] = 0.0f;
    view->M[3][1] = 0.0f;
    view->M[0][2] = 0.0f;
    view->M[3][2] = 0.0f;
    view->M[0][3] = 0.0f;
    view->M[1][3] = 0.0f;
    view->M[2][3] = 0.0f;
    view->M[3][3] = 1.0f;
    view->M[1][1] = 0.0f;
    view->M[2][1] = 1.0f;
    view->M[1][2] = 1.0f;
    view->M[2][2] = 0.0f;
    VIEW_MATRIX->rotate(t4Vector(1.0f, 0.0f, 0.0f, 0.0f), -pitch);
    VIEW_MATRIX->rotate(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), -yaw);
    VIEW_MATRIX->rotate(t4Vector(0.0f, 1.0f, 0.0f, 0.0f), -roll);
    t4Vector offset = -*position;
    offset.w() = -offset.w();
    multiplyInto(VIEW_MATRIX->Rows[3], *VIEW_MATRIX, offset);
#undef VIEW_MATRIX
}
#endif
