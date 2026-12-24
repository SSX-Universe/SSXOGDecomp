// The memory card screen: a 26-slot vtable (0x2B0358) over cMCOverlayManager, allocated as "FEMCOverlay". SSX
// Tricky's fe/fe3dstatemcoverlay (cFEStateMCOverlay) by role and slot order.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "render/unknown295e90.h"
#include "sound/bxaudio.h"
#include "main/memcard.h"
#include "fe/fe3dscreen.h"
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AD28);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AE80);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AED0);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AEF0__FPCi);
#ifdef SKIP_ASM
int func_0016AEF0(const int* object)
{
    return object[0x184 / 4];
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AEF8);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AF18);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AF90__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::func_0016AF90()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AF98__14cFE3DMCOverlayi);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AFD8);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016B110);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016B2D8);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016B3D8);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016B6D0);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016B800);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016B9A0);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BAB0);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BBB8);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BC88__Fv);
#ifdef SKIP_ASM
void func_0016BC88()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BC90);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BCC0);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BCC8);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BCE8);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BD88);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BE70);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BF18);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BF38);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BF60__Fv);
#ifdef SKIP_ASM
int func_0016BF60()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BF68);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BF80);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BFA8__Fv);
#ifdef SKIP_ASM
void func_0016BFA8()
{
    D_002C56E8->func_001FAEA0();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BFB0__Fv);
#ifdef SKIP_ASM
void func_0016BFB0()
{
    D_002C56E8->func_001FAEA0();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BFB8__Fv);
#ifdef SKIP_ASM
void func_0016BFB8()
{
    D_002C56E8->func_001FAFE0();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BFC0__Fv);
#ifdef SKIP_ASM
void func_0016BFC0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", _GLOBAL_$I$func_0016AEF0__FPCi);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C020__Fv);
#ifdef SKIP_ASM
void func_0016C020()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C028__FP17cMCOverlayManager);
#ifdef SKIP_ASM
void func_0016C028(cMCOverlayManager* manager)
{
    manager->cMCOverlayManager::func_001D9078();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C030__FP17cMCOverlayManager);
#ifdef SKIP_ASM
void func_0016C030(cMCOverlayManager* manager)
{
    manager->cMCOverlayManager::func_001D9230();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C038__FPCi);
#ifdef SKIP_ASM
int func_0016C038(const int* object)
{
    return object[0x180 / 4];
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C040);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C050__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_0016C050(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C070__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_0016C070(cUnknown295E90* graphics, int layer)
{
    D_002913B0.func_001C52E8(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C080__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_0016C080(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif
