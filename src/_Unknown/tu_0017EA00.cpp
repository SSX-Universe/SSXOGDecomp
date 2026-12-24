// The load screen ("Loading...") and the flipbook screen (trick book, "%2d OF 50 TRICKS COMPLETED"). SSX
// Tricky's cFE3DStateTrickBook by role.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "render/unknown295e90.h"
#include "fe/fe3dscreen.h"
#include "main/gametable.h"
extern tAIUnknownTable D_0027A598;
#include "bxassert.h"
#include "realmem.h"
#include "main/loadmodules.h"
#include "render/unknown337fe8.h"
extern cUnknown295E90 D_00295E90;
extern cUnknown337FE8 D_0028AD30;
extern int D_00284118[];
extern int D_00284DF0[];
extern int D_00284E18[];
extern int D_00285048[];
SHAPE* func_0023C128(void* file, int index);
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

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00170A90__15cFE3DLoadScreen);
#ifdef SKIP_ASM
// 88%: retail sets $a1 to 0 before the first call, as for an argument.
void cFE3DLoadScreen::func_00170A90()
{
    func_0016FF58();
    for (int i = 0; i < 2; i++) {
        func_0016EB08((i << 24) | 0x1B0);
        func_0016EB08((i << 24) | 0x364);
        func_0016EB08((i << 24) | 0x1B1);
        func_0016EB08((i << 24) | 0x365);
    }
    func_0016EB08(0x35A);
    func_0016EB08(0x35B);
    func_0016EB08(0x358);
    func_0016EB08(0x359);
    func_0016ECA0(D_00284118, 0, -1);
    func_0016EB08(0x16C);
}
#endif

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

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0016CF98__15cFE3DLoadScreeni);
#ifdef SKIP_ASM
void cFE3DLoadScreen::func_0016CF98(int arg)
{
    cFE3DScreen::func_0016CF98(arg);
    if (UnknownB3C->Unknown4EC == 2) {
        D_00295E90.func_0011ECD8(-1, 1);
        D_00295E90.func_0011ED48(3);
        D_0028AD30.setColour(1.0f, 0.0f, 0.0f, 0.0f);
        D_0028AD30.func_0019F6D8(-400.0f, -300.0f, 800.0f, 600.0f);
    }
}
#endif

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

INCLUDE_ASM("_Unknown/tu_0017EA00", __23cFE3DCharFlipbookScreenP11tFE3DModulei);
#ifdef SKIP_ASM
// 70%: the same steps; register use in the loop differs.
cFE3DCharFlipbookScreen::cFE3DCharFlipbookScreen(tFE3DModule* module, int player)
    : cFE3DRiderScreen(module)
{
    UnknownB38 = 6;
    UnknownBA0 = D_00284E18[D_0027A598.func_00154C60(player)];
    ASSERT(UnknownBA0 < 8);
    UnknownBA4 = 0;
    UnknownBAC = 0;
    UnknownBB0 = 0;
    UnknownC80 = reinterpret_cast<tFE3DTrickBits*>(D_0027A598.func_00154A38(player));
    UnknownBB4 = 0;
    UnknownC88 = 0;
    UnknownC8C = 0;
    for (int i = 0; i < 50; i++) {
        int trick = UnknownBAC + i;
        if (UnknownC80->isDone(trick) || UnknownC80->isNew(trick)) {
            UnknownBB4++;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", _$_23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
// 96%: retail has a lone li $v1,1 before the release call (an assertion we have not reproduced).
cFE3DCharFlipbookScreen::~cFE3DCharFlipbookScreen()
{
    if (UnknownC94) {
        ASYNCFILE_cancel(UnknownC90);
        void* data = 0;
        int size = 0;
        ASSERT(ASYNCFILE_release(UnknownC90, &data, &size));
    } else {
        REAL__MEM_free(UnknownC84);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EE28);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EF40__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
// 87%: the same steps; register use in the loop differs.
void cFE3DCharFlipbookScreen::func_0017EF40()
{
    if (!UnknownC94) {
        for (int i = 0; i < 10; i++) {
            D_00295E90.func_001BE3C0(func_0023C128(UnknownC84, UnknownBAC + i), D_00285048[i]);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EFC8__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
// 64%: the same steps; register use in the loop differs.
void cFE3DCharFlipbookScreen::func_0017EFC8()
{
    for (int i = 0; i < 50; i++) {
        if (!UnknownC80->isDone(i) && !UnknownC80->isNew(i)) {
            unsigned int* shape = reinterpret_cast<unsigned int*>(func_0023C128(UnknownC84, i));
            unsigned char* palette = 0;
            if (*shape & 0xFFFFFF00) {
                palette = reinterpret_cast<unsigned char*>(shape) + (static_cast<int>(*shape) >> 8);
            }
            int parts = 3;
            unsigned char* colour = palette + 0x10;
            for (int j = 0; j < *reinterpret_cast<short*>(palette + 4); j++) {
                int grey = (colour[0] + colour[1] + colour[2]) / parts;
                colour[2] = grey;
                colour[0] = grey;
                colour[1] = grey;
                colour += 4;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017F0F0__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
// 60%: the same steps; register use in the loop differs.
void cFE3DCharFlipbookScreen::func_0017F0F0()
{
    for (int i = 0; i < 10; i++) {
        int trick = UnknownBAC + i;
        if (UnknownC80->UnknownC[trick >= 31] & (1 << (trick >= 31 ? trick - 30 : trick))) {
            func_0016EAE0(D_00284DF0[i]);
        } else {
            func_0016EB08(D_00284DF0[i]);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017F1A8);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017F748__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
void cFE3DCharFlipbookScreen::func_0017F748()
{
    switch (UnknownBAC) {
    case 0:
    case 5:
    case 10:
        func_0016EAE0(0x11F);
        func_0016EAE0(0x31C);
        break;
    case 15:
        func_0016EAE0(0x11F);
        func_0016EAE0(0x31B);
        break;
    case 20:
    case 25:
    case 30:
        func_0016EAE0(0x11E);
        func_0016EAE0(0x31B);
        break;
    case 35:
        func_0016EAE0(0x11E);
        func_0016EAE0(0x31D);
        break;
    case 40:
        func_0016EAE0(0x120);
        func_0016EAE0(0x31D);
        break;
    }
}
#endif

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

INCLUDE_ASM("_Unknown/tu_0017EA00", _GLOBAL_$I$__15cFE3DLoadScreenP11tFE3DModule);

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

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00180C38__14cUnknown295E90);
#ifdef SKIP_ASM
// 30%: the same calls; the view is reloaded differently between them.
void cUnknown295E90::func_00180C38()
{
    View--;
    func_001319B0(Views[View].X, Views[View].Y, Views[View].W, Views[View].H);
    if (Views[View].Unknown00 == 0) {
        func_00131958(Views[View].Unknown1C, Views[View].Unknown14, Views[View].Unknown18);
    } else {
        setOrtho(Views[View].Unknown20, Views[View].Unknown24, Views[View].Unknown28, Views[View].Unknown2C,
                 Views[View].Unknown14, Views[View].Unknown18);
    }
}
#endif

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
