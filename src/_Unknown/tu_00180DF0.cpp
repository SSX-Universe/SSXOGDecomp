// The player screen ("FE3DPlayerScreen", vtable D_002B2E08). Its own file: the load screen's tail inlines end
// just before it, and the vtable's inline empty virtual (0x1810A8) ends it.
#include "common.h"
#ifdef SKIP_ASM
#include "fe/fe3dscreen.h"
#include "input/padcache.h"
#include "main/gametable.h"
extern cGameData gGameData;
#include "sound/bxaudio.h"
extern cBXAudio* gpBXAudio;
extern int D_002C4CF8;
extern cPadCache gPadCache;
extern int D_00285090[];
extern int D_002850C0[];
extern int D_002850E0[];
#endif

INCLUDE_ASM("_Unknown/tu_00180DF0", __17cFE3DPlayerScreenP11tFE3DModule);
#ifdef SKIP_ASM
cFE3DPlayerScreen::cFE3DPlayerScreen(tFE3DModule* module)
    : cFE3DScreen(module)
{
    UnknownB50 = module;
    UnknownB38 = 9;
    gGameData.clearSlot(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00180DF0", _$_17cFE3DPlayerScreen);
#ifdef SKIP_ASM
cFE3DPlayerScreen::~cFE3DPlayerScreen()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00180DF0", func_00170A90__17cFE3DPlayerScreen);
#ifdef SKIP_ASM
void cFE3DPlayerScreen::func_00170A90()
{
    func_00170030(1, D_002C4CF8);
    func_0016E858(0x12B, 8);
    func_0016ECA0(D_00285090, 0, -1);
    UnknownB28 = reinterpret_cast<int>(D_002850C0);
    UnknownB2C = reinterpret_cast<int>(D_002850E0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00180DF0", func_0016DC60__17cFE3DPlayerScreen);
#ifdef SKIP_ASM
int cFE3DPlayerScreen::func_0016DC60()
{
    int buttons = cFE3DScreen::func_0016DC60();
    int input = func_001703D0(-1);
    int character = func_0016FF18(func_0016F2D8(0x12E, UnknownB50->Unknown46C) + 1, D_002C4CF8);
    if (!gPadCache.GetPad(1)->Connected) {
        func_0016EBB8(0x12E);
        func_0016EAB8(0x12E);
        func_0016EB08(character);
        func_0016EB08(0x12E);
    } else {
        func_0016EB88(0x12E);
        func_0016EA88(0x12E);
        func_0016EAE0(character);
        func_0016EAE0(0x12E);
    }
    if (input & 0x880) {
        gpBXAudio->PlayFrontEndSelect();
        func_00170480(UnknownB50->Unknown46C);
        if (func_0016F348(0) == 0x12E) {
            UnknownB50->Unknown470 = 1;
            gGameData.setupSlot(1, 3);
        }
        int screen;
        int value;
        UnknownB50->func_00168348(&screen, &value);
        func_001707A8(screen, -1);
        return 4;
    } else if (input & 0x120) {
        gpBXAudio->PlayFrontEndSelect();
        return 3;
    } else if (input & 0x10) {
        gpBXAudio->PlayFrontEndSelect();
        func_001707A8(7, -1);
        UnknownB50->Unknown4F4 = 1;
        return 4;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00180DF0", func_00170AA0__17cFE3DPlayerScreen);
#ifdef SKIP_ASM
// emitted in line by the header (cFE3DPlayerScreen::func_00170AA0)
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
int D_00285090[11] = { 303, 803, 771, 770, -1, 302, 802, 769, 768, -1, -1 };

int D_002850C0[7] = { -3, 303, -999, -3, 302, -999, -999 };

int D_002850E0[9] = { -3, 303, 486, -999, -3, 302, 487, -999, -999 };
#endif
