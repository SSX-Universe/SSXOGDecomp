// The base of the menu screens (fe/fe3dscreen.h: cFE3DScreen, vtable 0x2B0528, 0xB50 bytes; every screen
// constructor calls 0x16C3D0). Role of SSX Tricky's fe/fe3dstate (cFE3DState); only trivial functions pair.
#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "fe/fe3dscreen.h"
#include "render/unknown295e90.h"
extern "C" void MEM_fill(void* dest, int value, int size);
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016C090);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016C210);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016C390);

INCLUDE_ASM("_Unknown/tu_0016C090", __11cFE3DScreenP11tFE3DModule);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016C598__11cFE3DScreeni);

INCLUDE_ASM("_Unknown/tu_0016C090", _$_11cFE3DScreen);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016C668);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016C6F0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CB78__11cFE3DScreen);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CC30);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CC80);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CCC0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CD30);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CDA0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CE58);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CF10);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CF38__11cFE3DScreen);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CF98__11cFE3DScreeni);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016D5D0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016D9A8);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DC58__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DC58()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DC60);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DD50__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DD50()
{
    UnknownB3C->Unknown4C8.func_00169BE8();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DD60);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DD88);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DDD0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DDF0__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016DDF0()
{
    return *UnknownB3C->Unknown4C8.Current;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DE00__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016DE00(int index)
{
    return *UnknownB3C->Unknown4C8.Unknown14[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DE18);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DEA0__11cFE3DScreeni);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DF00);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DF48);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DFA8);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DFF8);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E048);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E0B8);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E100);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E168);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E1D0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E2F8);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E340);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E420);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E5B0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E5E0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E7E0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E858);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E8B0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E920);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E990);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E9C0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EA88);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EAB8);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EAE0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EB08);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EB38);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EB88);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EBB8);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EBE0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EC40);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016ECA0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EEC0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EF88);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F018);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F0F8);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F160);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F1C8);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F230);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F2A8);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F2D8);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F348);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F368);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F448);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F538);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F5D8);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F668);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F770);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F7A0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F830);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F858);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F8F8);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FD88__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016FD88()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FD90);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FE18);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FEB8);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FF18);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FF58);

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170030__11cFE3DScreenii);

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170138);

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170168);

INCLUDE_ASM("_Unknown/tu_0016C090", func_001701F0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_001703B8__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_001703B8(int index)
{
    return Unknown538[index + 1];
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_001703D0__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_001703D0(int player)
{
    int buttons = func_001703B8(player);
    if (buttons) {
        UnknownB24 = 0;
    }
    UnknownB24++;
    if (!UnknownB38) {
        func_0016DEA0(0x708);
    }
    if (!UnknownB3C->Unknown4C8.Unknown8) {
        if (player == -1) {
            func_00170590(buttons, 0, 0);
        } else {
            func_00170590(buttons, player, 0);
        }
    }
    return buttons;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170480);

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170590__11cFE3DScreeniii);

INCLUDE_ASM("_Unknown/tu_0016C090", func_001707A8);

INCLUDE_ASM("_Unknown/tu_0016C090", func_001707C8);

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170838);

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170860);

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170870);

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170890__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_00170890(cUnknown295E90* graphics, int layer)
{
    D_002913B0.func_001C52E8(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_001708A0__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001708A0(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_001708B0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170900__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170900()
{
    UnknownB24 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170908__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170908(int frames)
{
    UnknownB24 += frames;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170918__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170918(int a, int b)
{
    UnknownB28 = a;
    UnknownB2C = b;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170928);

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170970__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170970()
{
    UnknownB30 = 1;
    UnknownB34 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170980__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170980()
{
    UnknownB30 = 1;
    UnknownB34 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170990);

INCLUDE_ASM("_Unknown/tu_0016C090", func_001709B8__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_001709B8(int arg)
{
    if (UnknownB10) {
        return func_001709F8(arg);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_001709F8__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_001709F8(int arg)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170A00__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170A00()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170A08__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170A08()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170A10);

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170A48);

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170A80__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::func_00170A80()
{
    return UnknownB10;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170A88__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170A88()
{
    UnknownB10 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170A90__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170A90()
{
    func_00170030(1, 0xFF);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170AA0__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170AA0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170AA8__11cFE3DScreen);
#ifdef SKIP_ASM
float cFE3DScreen::func_00170AA8()
{
    return UnknownC;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170AB0__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::func_00170AB0()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170AB8__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::func_00170AB8()
{
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170AC0__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170AC0(int value)
{
    Unknown14 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170AC8__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::func_00170AC8()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170AD0__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::func_00170AD0()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", _$_13cFE3DListBase);
#ifdef SKIP_ASM
cFE3DListBase::~cFE3DListBase()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170B00);
