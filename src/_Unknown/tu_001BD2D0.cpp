#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "render/graphicsman.h"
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

INCLUDE_ASM("_Unknown/tu_001BD2D0", initGraphics);
#ifdef SKIP_ASM
// Starts a frame on the first view (descriptive account).
extern "C" void initGraphics(cGraphicsMan* graphics)
{
    graphics->mViewStackIdx = 0;
    graphics->CurrentView = graphics->ViewStack;
    graphics->mViewportStackIdx = 0;
    gPS2GraphicsMan.Init();
}
#endif

INCLUDE_ASM("_Unknown/tu_001BD2D0", purgeGraphics);
#ifdef SKIP_ASM
extern "C" void purgeGraphics(cGraphicsMan* graphics)
{
    gPS2GraphicsMan.Purge();
}
#endif

INCLUDE_ASM("_Unknown/tu_001BD2D0", setViewFromAngles__FP12cGraphicsManRC8t4Vectorfff);
#ifdef SKIP_ASM
// Makes the current matrix the view from a position: turned back by pitch, yaw and roll, then moved there. It starts
// not from the identity but from the matrix that exchanges y and z (the world's z is up, the view's y).
void setViewFromAngles(cGraphicsMan* graphics, const t4Vector& position, float pitch, float yaw, float roll)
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
    t4Vector offset = -position;
    offset.w() = -offset.w();
    VIEW_MATRIX->translate(offset);
#undef VIEW_MATRIX
}
#endif
