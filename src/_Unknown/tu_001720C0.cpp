// The mode screen and the options screen with its popups ("AudioPopup", "ControllerPopup", "GamePopup",
// "CreditsPopup") and menu items. SSX Tricky's fe3dstates_title and fe3dstates_options by role; different widget
// classes.
#include "common.h"
#ifdef SKIP_ASM
#include "fe/fe3dscreen.h"
#include "render/unknown295e90.h"
#include "render/unknown337fe8.h"
#include "sound/bxaudio.h"
int func_00173108(cFE3DWidget* item);
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001720C0);

INCLUDE_ASM("_Unknown/tu_001720C0", _$_15cFE3DModeScreen);
#ifdef SKIP_ASM
cFE3DModeScreen::~cFE3DModeScreen()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172150);

INCLUDE_ASM("_Unknown/tu_001720C0", func_001721D8);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00170AA0__15cFE3DModeScreen);
#ifdef SKIP_ASM
void cFE3DModeScreen::func_00170AA0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172380);

INCLUDE_ASM("_Unknown/tu_001720C0", _$_17cFE3DOptionScreen);
#ifdef SKIP_ASM
cFE3DOptionScreen::~cFE3DOptionScreen()
{
    delete UnknownB60;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172448);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172550);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172810);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172860);

INCLUDE_ASM("_Unknown/tu_001720C0", func_0016CF38__17cFE3DOptionScreen);
#ifdef SKIP_ASM
void cFE3DOptionScreen::func_0016CF38()
{
    cFE3DScreen::func_0016CF38();
    if (UnknownB60) {
        UnknownB60->func_001748C0();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_0016CF98__17cFE3DOptionScreeni);
#ifdef SKIP_ASM
void cFE3DOptionScreen::func_0016CF98(int arg)
{
    cFE3DScreen::func_0016CF98(arg);
    if (UnknownB60) {
        UnknownB60->func_001748C8(arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_0016DC60__17cFE3DOptionScreen);
#ifdef SKIP_ASM
int cFE3DOptionScreen::func_0016DC60()
{
    if (UnknownB60) {
        return UnknownB60->func_001746B0();
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00170AB8__17cFE3DOptionScreen);
#ifdef SKIP_ASM
int cFE3DOptionScreen::func_00170AB8()
{
    if (UnknownB58 && UnknownB60) {
        return UnknownB60->func_001746B0();
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172DD0);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172E10);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172EF0);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172F30);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173010);

INCLUDE_ASM("_Unknown/tu_001720C0", func_001730E0__11cFE3DWidgeti);
#ifdef SKIP_ASM
// 89%: the loop's first load and branch differ from retail by one nop.
void cFE3DWidget::func_001730E0(int index)
{
    cFE3DWidget* item = this;
    do {
        if (item->Unknown8) {
            item->UnknownC = index == 0;
            index--;
        }
        item = item->Unknown20;
    } while (item);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173108__FP11cFE3DWidget);
#ifdef SKIP_ASM
int func_00173108(cFE3DWidget* item)
{
    if (item) {
        int index = 0;
        do {
            if (item->UnknownC) {
                return index;
            }
            if (item->Unknown8) {
                index++;
            }
            item = item->Unknown20;
        } while (item);
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173140__11cFE3DWidgeti);
#ifdef SKIP_ASM
void cFE3DWidget::func_00173140(int buttons)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173148);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173278);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173140__17cFE3DToggleWidgeti);
#ifdef SKIP_ASM
void cFE3DToggleWidget::func_00173140(int buttons)
{
    if (Unknown2C && (buttons & 0x18000C)) {
        *Unknown2C = !*Unknown2C;
        D_002C56E8->func_001FAFE0();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001734F8);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173700);

INCLUDE_ASM("_Unknown/tu_001720C0", func_001738A0);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173A00);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173B30);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173BD8);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00174100);

INCLUDE_ASM("_Unknown/tu_001720C0", func_001741D8);

INCLUDE_ASM("_Unknown/tu_001720C0", func_001743E0);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173140__15cFE3DListWidgeti);
#ifdef SKIP_ASM
void cFE3DListWidget::func_00173140(int buttons)
{
    cFE3DWidget::func_00173140(buttons);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00174440);

INCLUDE_ASM("_Unknown/tu_001720C0", func_001746B0__10cFE3DPopup);
#ifdef SKIP_ASM
int cFE3DPopup::func_001746B0()
{
    if (UnknownC) {
        return func_00173108(UnknownC);
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001746E0__10cFE3DPopupi);

INCLUDE_ASM("_Unknown/tu_001720C0", func_001748C0__10cFE3DPopup);
#ifdef SKIP_ASM
void cFE3DPopup::func_001748C0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001748C8__10cFE3DPopupi);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00174A20);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00174A60);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00174B40);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00174C20);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00174C60);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00174C68__10cFE3DPopupP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DPopup::func_00174C68(cFE3DWidget* item)
{
    cFE3DWidget** slot = &UnknownC;
    while (*slot) {
        slot = &(*slot)->Unknown20;
    }
    *slot = item;
    Unknown0++;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00174CA8);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00174F78);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00175000);

INCLUDE_ASM("_Unknown/tu_001720C0", func_001748C0__15cFE3DAudioPopup);
#ifdef SKIP_ASM
void cFE3DAudioPopup::func_001748C0()
{
    cFE3DPopup::func_001748C0();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001748C8__15cFE3DAudioPopupi);
#ifdef SKIP_ASM
void cFE3DAudioPopup::func_001748C8(int arg)
{
    cFE3DPopup::func_001748C8(arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00175130);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00175340);

INCLUDE_ASM("_Unknown/tu_001720C0", func_001753C8);

INCLUDE_ASM("_Unknown/tu_001720C0", func_001748C0__14cFE3DSavePopup);
#ifdef SKIP_ASM
void cFE3DSavePopup::func_001748C0()
{
    if (UnknownF4) {
        UnknownF4->func_0016AF90();
    } else {
        cFE3DPopup::func_001748C0();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001748C8__14cFE3DSavePopupi);
#ifdef SKIP_ASM
void cFE3DSavePopup::func_001748C8(int arg)
{
    if (UnknownF4) {
        UnknownF4->func_0016AF98(arg);
    } else {
        cFE3DPopup::func_001748C8(arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001746B0__14cFE3DSavePopup);
#ifdef SKIP_ASM
int cFE3DSavePopup::func_001746B0()
{
    if (UnknownF4) {
        return 3;
    }
    return Unknown1C;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001756F8);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00175998);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00175A78);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00175B30);

INCLUDE_ASM("_Unknown/tu_001720C0", func_001748C0__20cFE3DControllerPopup);
#ifdef SKIP_ASM
void cFE3DControllerPopup::func_001748C0()
{
    cFE3DPopup::func_001748C0();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00175C80);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00176108);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00176540);

INCLUDE_ASM("_Unknown/tu_001720C0", func_001765D8);

INCLUDE_ASM("_Unknown/tu_001720C0", func_001748C0__14cFE3DGamePopup);
#ifdef SKIP_ASM
void cFE3DGamePopup::func_001748C0()
{
    cFE3DPopup::func_001748C0();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001748C8__14cFE3DGamePopupi);
#ifdef SKIP_ASM
void cFE3DGamePopup::func_001748C8(int arg)
{
    Unknown38 = 0;
    cFE3DPopup::func_001748C8(arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00176858);

INCLUDE_ASM("_Unknown/tu_001720C0", func_001769E8);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00176AB8);

INCLUDE_ASM("_Unknown/tu_001720C0", func_001746E0__17cFE3DCreditsPopupi);
#ifdef SKIP_ASM
int cFE3DCreditsPopup::func_001746E0(int buttons)
{
    if (buttons & 0x120) {
        D_002C56E8->func_001FAEA0();
        return 3;
    }
    if (buttons & 0x880) {
        return 0;
    }
    return cFE3DPopup::func_001746E0(buttons);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001748C0__17cFE3DCreditsPopup);
#ifdef SKIP_ASM
void cFE3DCreditsPopup::func_001748C0()
{
    cFE3DPopup::func_001748C0();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001748C8__17cFE3DCreditsPopupi);
#ifdef SKIP_ASM
void cFE3DCreditsPopup::func_001748C8(int arg)
{
    cFE3DPopup::func_001748C8(arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00176BD0);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00170AC8__17cFE3DOptionScreen);
#ifdef SKIP_ASM
// 96%: retail branches with beq on the 0x16F test where we get bne.
int cFE3DOptionScreen::func_00170AC8()
{
    if (UnknownB58 && func_0016F348(reinterpret_cast<tFE3DModule*>(UnknownB50)->Unknown46C) != 0x16F) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00176E38__14cUnknown337FE8RC5tARGB);
#ifdef SKIP_ASM
void cUnknown337FE8::func_00176E38(const tARGB& colour)
{
    func_00177900(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00176E50__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_00176E50(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00176E70__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_00176E70(cUnknown295E90* graphics, int layer)
{
    D_002913B0.func_001C52E8(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00176E80__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_00176E80(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00176E90);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00176FA0__14cUnknown295E90fff);
#ifdef SKIP_ASM
void cUnknown295E90::func_00176FA0(float fov, float zNear, float zFar)
{
    tView& view = Views[View];
    view.Unknown00 = 0;
    view.Unknown14 = zNear;
    view.Unknown18 = zFar;
    view.Unknown1C = fov;
    D_002913B0.func_001C5358(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00176FF8__14cUnknown295E90ffff);
#ifdef SKIP_ASM
void cUnknown295E90::func_00176FF8(float x, float y, float w, float h)
{
    Views[View].X = x;
    Views[View].Y = y;
    Views[View].W = w;
    Views[View].H = h;
    D_002913B0.func_001C5860(x, y, w, h);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177048__10cFE3DPopup);
#ifdef SKIP_ASM
void cFE3DPopup::func_00177048()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177050__10cFE3DPopup);
#ifdef SKIP_ASM
void cFE3DPopup::func_00177050()
{
    Unknown8 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177058__10cFE3DPopup);
#ifdef SKIP_ASM
void cFE3DPopup::func_00177058()
{
    Unknown8 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177068__10cFE3DPopupiiii);
#ifdef SKIP_ASM
void cFE3DPopup::func_00177068(int a, int b, int c, int d)
{
    Unknown30 = a;
    Unknown34 = b;
    Unknown38 = c;
    Unknown3C = d;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177080__10cFE3DPopupi);
#ifdef SKIP_ASM
void cFE3DPopup::func_00177080(int value)
{
    Unknown2C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177088__10cFE3DPopupi);
#ifdef SKIP_ASM
void cFE3DPopup::func_00177088(int value)
{
    Unknown28 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177090__10cFE3DPopupi);
#ifdef SKIP_ASM
void cFE3DPopup::func_00177090(int value)
{
    Unknown24 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177098__10cFE3DPopupi);
#ifdef SKIP_ASM
void cFE3DPopup::func_00177098(int value)
{
    Unknown14 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001770A0__10cFE3DPopup);
#ifdef SKIP_ASM
void cFE3DPopup::func_001770A0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_10cFE3DPopup);
#ifdef SKIP_ASM
cFE3DPopup::~cFE3DPopup()
{
    Unknown10->func_0016CB78();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __10cFE3DPopupP11cFE3DScreeni);
#ifdef SKIP_ASM
cFE3DPopup::cFE3DPopup(class cFE3DScreen* screen, int unknown18)
{
    Unknown8 = 1;
    Unknown10 = screen;
    Unknown18 = unknown18;
    Unknown2C = 0xF;
    Unknown0 = 0;
    Unknown4 = 0;
    UnknownC = 0;
    Unknown14 = 0;
    Unknown1C = 0;
    Unknown20 = 0;
    Unknown24 = 0;
    Unknown28 = 0;
    Unknown38 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177158);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177228);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177280__17cFE3DNumberWidgeti);
#ifdef SKIP_ASM
void cFE3DNumberWidget::func_00177280(int value)
{
    Unknown30 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177288__17cFE3DNumberWidget);
#ifdef SKIP_ASM
int cFE3DNumberWidget::func_00177288()
{
    return *Unknown2C;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177298__17cFE3DNumberWidgeti);
#ifdef SKIP_ASM
void cFE3DNumberWidget::func_00177298(int value)
{
    *Unknown2C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177720__17cFE3DNumberWidget);
#ifdef SKIP_ASM
void cFE3DNumberWidget::func_00177720()
{
    *Unknown2C = Unknown28;
    if (Unknown20) {
        Unknown20->func_00177720();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001772E8);

INCLUDE_ASM("_Unknown/tu_001720C0", _$_17cFE3DNumberWidget);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177390__17cFE3DSliderWidget);
#ifdef SKIP_ASM
float cFE3DSliderWidget::func_00177390()
{
    return *reinterpret_cast<float*>(Unknown2C);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001773A0__17cFE3DSliderWidgetf);
#ifdef SKIP_ASM
void cFE3DSliderWidget::func_001773A0(float value)
{
    Unknown44 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001773A8__17cFE3DSliderWidgeti);
#ifdef SKIP_ASM
void cFE3DSliderWidget::func_001773A8(int value)
{
    Unknown30 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001773B0__17cFE3DSliderWidgetf);
#ifdef SKIP_ASM
void cFE3DSliderWidget::func_001773B0(float value)
{
    Unknown40 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001773B8__17cFE3DSliderWidgetf);
#ifdef SKIP_ASM
void cFE3DSliderWidget::func_001773B8(float value)
{
    Unknown3C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177710__17cFE3DSliderWidget);
#ifdef SKIP_ASM
void cFE3DSliderWidget::func_00177710()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177718__17cFE3DSliderWidget);
#ifdef SKIP_ASM
void cFE3DSliderWidget::func_00177718()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177720__17cFE3DSliderWidget);
#ifdef SKIP_ASM
void cFE3DSliderWidget::func_00177720()
{
    *reinterpret_cast<float*>(Unknown2C) = *reinterpret_cast<float*>(&Unknown28);
    if (Unknown20) {
        Unknown20->func_00177720();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_17cFE3DSliderWidget);
#ifdef SKIP_ASM
cFE3DSliderWidget::~cFE3DSliderWidget()
{
    func_00177710();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177458__15cFE3DTextWidgeti);
#ifdef SKIP_ASM
void cFE3DTextWidget::func_00177458(int value)
{
    Unknown2C = reinterpret_cast<int*>(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177460__15cFE3DTextWidgeti);
#ifdef SKIP_ASM
void cFE3DTextWidget::func_00177460(int value)
{
    Unknown28 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177468__15cFE3DTextWidgeti);
#ifdef SKIP_ASM
void cFE3DTextWidget::func_00177468(int value)
{
    Unknown34 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177470__15cFE3DTextWidgeti);
#ifdef SKIP_ASM
void cFE3DTextWidget::func_00177470(int value)
{
    Unknown30 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177478);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177500);

INCLUDE_ASM("_Unknown/tu_001720C0", _$_15cFE3DTextWidget);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177590__17cFE3DToggleWidget);
#ifdef SKIP_ASM
int cFE3DToggleWidget::func_00177590()
{
    return *Unknown2C;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001775A0__17cFE3DToggleWidgeti);
#ifdef SKIP_ASM
void cFE3DToggleWidget::func_001775A0(int value)
{
    *Unknown2C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177720__17cFE3DToggleWidget);
#ifdef SKIP_ASM
void cFE3DToggleWidget::func_00177720()
{
    *Unknown2C = Unknown28;
    if (Unknown20) {
        Unknown20->func_00177720();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001775F0);

INCLUDE_ASM("_Unknown/tu_001720C0", _$_17cFE3DToggleWidget);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177698__11cFE3DWidgeti);
#ifdef SKIP_ASM
void cFE3DWidget::func_00177698(int value)
{
    Unknown1C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001776A0__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::func_001776A0()
{
    return Unknown14;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001776A8__11cFE3DWidgeti);
#ifdef SKIP_ASM
void cFE3DWidget::func_001776A8(int value)
{
    Unknown14 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001776B0__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::func_001776B0()
{
    return Unknown10;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001776B8__11cFE3DWidgeti);
#ifdef SKIP_ASM
void cFE3DWidget::func_001776B8(int value)
{
    Unknown10 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001776C0__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::func_001776C0()
{
    return UnknownC;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001776C8__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::func_001776C8()
{
    return Unknown8;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001776D0__11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWidget::func_001776D0()
{
    Unknown8 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001776E0__11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWidget::func_001776E0()
{
    Unknown8 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001776E8__11cFE3DWidgeti);
#ifdef SKIP_ASM
void cFE3DWidget::func_001776E8(int value)
{
    Unknown0 = 0;
    Unknown4 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001776F8__11cFE3DWidgetPCc);
#ifdef SKIP_ASM
void cFE3DWidget::func_001776F8(const char* value)
{
    Unknown0 = value;
    Unknown4 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177708__11cFE3DWidgeti);
#ifdef SKIP_ASM
void cFE3DWidget::func_00177708(int value)
{
    Unknown18 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177710__11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWidget::func_00177710()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177718__11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWidget::func_00177718()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177720__11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWidget::func_00177720()
{
    if (Unknown20) {
        Unknown20->func_00177720();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_11cFE3DWidget);
#ifdef SKIP_ASM
cFE3DWidget::~cFE3DWidget()
{
    func_00177710();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001777B0);

INCLUDE_ASM("_Unknown/tu_001720C0", __11cFE3DWidgetPCc);
#ifdef SKIP_ASM
cFE3DWidget::cFE3DWidget(const char* label)
{
    Unknown0 = label;
    Unknown4 = 0;
    Unknown8 = 1;
    UnknownC = 0;
    Unknown10 = 1;
    Unknown14 = 0;
    Unknown18 = 1;
    Unknown1C = 1;
    Unknown20 = 0;
    func_00177718();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177870);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177898);
