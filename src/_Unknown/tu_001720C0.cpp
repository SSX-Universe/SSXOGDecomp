// The mode screen and the options screen with its popups ("AudioPopup", "ControllerPopup", "GamePopup",
// "CreditsPopup") and menu items. SSX Tricky's fe3dstates_title and fe3dstates_options by role; different widget
// classes.
#include "common.h"
#ifdef SKIP_ASM
#include "realmem.h"
#include "bxassert.h"
#include "fe/fe3dscreen.h"
#include "render/unknown295e90.h"
#include "render/unknown337fe8.h"
#include "sound/bxaudio.h"
int func_00173108(cFE3DWidget* item);
#include "render/bxps2tex.h" // tARGB
#include "main/gametable.h"
extern tAIUnknownTable D_0027A598;
#include "render/font.h"
struct tFE3DChoice { // descriptive name
    int Unknown0;
    int Id;
};
extern tFE3DChoice D_00281118[2];
extern cBXAudio* D_002C56E8;
extern cUnknown337FE8 D_0028AD30;
extern cUnknown295E90 D_00295E90;
extern int D_002810E8[];
extern int D_00281128[];
extern int D_00281148[];
extern int D_00281170[];
extern int D_002811B0[];
void func_0016C090(cFont* font, int x, int y, const char* text, int align, float scale);
void func_0016C210(cFont* font, int x, int y, const unsigned short* text, int align, float scale);
inline cFE3DWidget::cFE3DWidget(const char* label)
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

INCLUDE_ASM("_Unknown/tu_001720C0", __15cFE3DModeScreenP11tFE3DModule);
#ifdef SKIP_ASM
cFE3DModeScreen::cFE3DModeScreen(tFE3DModule* module)
    : cFE3DScreen(module)
{
    UnknownB50 = module;
    UnknownB38 = 2;
    D_0027A598.func_00154218(1);
    D_0027A598.Unknown166C = 2;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_15cFE3DModeScreen);
#ifdef SKIP_ASM
cFE3DModeScreen::~cFE3DModeScreen()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172150);
#ifdef SKIP_ASM
void cFE3DModeScreen::func_00170A90()
{
    func_00170030(1, 6);
    func_0016E858(0x1A1, 8);
    func_0016E858(0x1A0, 8);
    func_0016ECA0(D_002810E8, 0, -1);
    UnknownB28 = reinterpret_cast<int>(D_00281128);
    UnknownB2C = reinterpret_cast<int>(D_00281148);
    func_0016E990(0x19B, 0xC);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001721D8);
#ifdef SKIP_ASM
int cFE3DModeScreen::func_0016DC60()
{
    cFE3DScreen::func_0016DC60();
    int input = func_001703D0(-1);
    if (input & 0x880) {
        D_002C56E8->func_001FAEA0();
        for (unsigned int i = 0; i < 2; i++) {
            if (func_0016F348(0) == D_00281118[i].Id) {
                func_00170480(UnknownB50->Unknown46C);
                int mode;
                int flag;
                switch (func_0016F348(0)) {
                case 0x19E:
                    mode = 2;
                    flag = 0;
                    break;
                case 0x19F:
                    mode = 4;
                    flag = 1;
                    break;
                default:
                    mode = 1;
                    flag = 0;
                    break;
                }
                D_0027A598.Roster.Mode = mode;
                D_0027A598.Unknown166C = flag;
                D_0027A598.Roster.Unknown28C = 0;
                int screen;
                int value;
                UnknownB50->func_00168348(&screen, &value);
                func_001707A8(screen, -1);
                UnknownB50->Unknown4F4 = 1;
                return 4;
            }
        }
        return 0;
    } else if (input & 0x120) {
        D_002C56E8->func_001FAEA0();
        return 3;
    } else if (input & 0x10) {
        D_002C56E8->func_001FAEA0();
        func_001707A8(7, -1);
        UnknownB50->Unknown4F4 = 1;
        return 4;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00170AA0__15cFE3DModeScreen);
#ifdef SKIP_ASM
void cFE3DModeScreen::func_00170AA0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __17cFE3DOptionScreenP11tFE3DModule);
#ifdef SKIP_ASM
cFE3DOptionScreen::cFE3DOptionScreen(tFE3DModule* module)
    : cFE3DScreen(module)
{
    UnknownB50 = module;
    UnknownB38 = 7;
    UnknownB58 = 0;
    UnknownB60 = 0;
    UnknownB54 = 0;
    UnknownB5C = D_0027A598.func_00152F20();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_17cFE3DOptionScreen);
#ifdef SKIP_ASM
cFE3DOptionScreen::~cFE3DOptionScreen()
{
    delete UnknownB60;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172448);
#ifdef SKIP_ASM
void cFE3DOptionScreen::func_00170A90()
{
    func_00170030(1, 0x1F);
    func_0016ECA0(D_00281170, 0, -1);
    UnknownB28 = 0;
    UnknownB2C = reinterpret_cast<int>(D_002811B0);
    func_0016E858(0x170, 8);
    func_0016E990(0x164, 8);
    func_0016E990(0x165, 8);
    func_0016E990(0x16B, 4);
    func_0016E990(0x16A, 4);
    func_0016E990(0x34C, 4);
    func_0016E990(0x34D, 4);
    func_0016E990(0x361, 7);
    func_0016E990(0x360, 7);
    func_0016E990(0x1AF, 7);
    func_0016E990(0x1AE, 7);
    func_00172550();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172550);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172810__17cFE3DOptionScreen);
#ifdef SKIP_ASM
void cFE3DOptionScreen::func_00172810()
{
    func_0016EEC0(func_0016F348(0), 0);
    func_0016EAE0(0x319);
    func_0016EAE0(0x318);
}
#endif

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

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172DD0__11cFE3DWidgetP5cFontiiPCcif);
#ifdef SKIP_ASM
void cFE3DWidget::func_00172DD0(cFont* font, int x, int y, const char* text, int align, float scale)
{
    tARGB colour(1.0f, 1.0f, 1.0f, 1.0f);
    func_00172E10(font, x, y, colour, text, align, scale);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172E10__11cFE3DWidgetP5cFontiiRC5tARGBPCcif);
#ifdef SKIP_ASM
// 87%: the same calls; the saved registers are given to the arguments in another order (ASSERT(font) took it from 72%).
void cFE3DWidget::func_00172E10(cFont* font, int x, int y, const tARGB& colour, const char* text, int align,
                                float scale)
{
    ASSERT(font);
    D_00295E90.func_0011ED18(0xC);
    D_0028AD30.setColour(colour.A, 0.0f, 0.0f, 0.0f);
    func_0016C090(font, x + 2, y + 2, text, align, scale);
    D_0028AD30.func_00176E38(colour);
    func_0016C090(font, x, y, text, align, scale);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172EF0__11cFE3DWidgetP5cFontiiPCUsif);
#ifdef SKIP_ASM
void cFE3DWidget::func_00172EF0(cFont* font, int x, int y, const unsigned short* text, int align, float scale)
{
    tARGB colour(1.0f, 1.0f, 1.0f, 1.0f);
    func_00172F30(font, x, y, colour, text, align, scale);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172F30__11cFE3DWidgetP5cFontiiRC5tARGBPCUsif);
#ifdef SKIP_ASM
// 87%: the same calls; the saved registers are given to the arguments in another order (ASSERT(font) took it from 72%).
void cFE3DWidget::func_00172F30(cFont* font, int x, int y, const tARGB& colour, const unsigned short* text,
                                int align, float scale)
{
    ASSERT(font);
    D_00295E90.func_0011ED18(0xC);
    D_0028AD30.setColour(colour.A, 0.0f, 0.0f, 0.0f);
    func_0016C210(font, x + 2, y + 2, text, align, scale);
    D_0028AD30.func_00176E38(colour);
    func_0016C210(font, x, y, text, align, scale);
}
#endif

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

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173278__11cFE3DWidgetP5cFontiif);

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

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173278__15cFE3DTextWidgetP5cFontiif);
#ifdef SKIP_ASM
// 87%: the same calls; saved registers are given out in another order.
void cFE3DTextWidget::func_00173278(cFont* font, int x, int y, float scale)
{
    cFont* valueFont = Unknown2C ? reinterpret_cast<cFont*>(Unknown2C) : font;
    cFont* extentFont = Unknown28 ? reinterpret_cast<cFont*>(Unknown28) : font;
    int drop = static_cast<int>(scale * 0.5f * (font->MaxCharHeight - valueFont->MaxCharHeight));
    cFE3DWidget::func_00173278(font, x, y, scale);
    if (Unknown30) {
        func_00172DD0(valueFont, static_cast<int>(x + extentFont->textExtent("<", 0, 1.0f) * scale), y + drop,
                      reinterpret_cast<const char*>(Unknown30), 0, scale);
    }
    if (Unknown34) {
        func_00172EF0(valueFont, static_cast<int>(x + extentFont->textExtent("<", 0, 1.0f) * scale), y + drop,
                      reinterpret_cast<const unsigned short*>(Unknown34), 0, scale);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __17cFE3DSliderWidgetPCcPfiii);
#ifdef SKIP_ASM
// 91%: the same stores; the order of the colour constants' loads and stores differs.
cFE3DSliderWidget::cFE3DSliderWidget(const char* label, float* value, int a, int b, int c)
    : cFE3DWidget(label)
{
    Unknown28 = value ? *reinterpret_cast<int*>(value) : 0;
    Unknown3C = 1.0f;
    Unknown40 = 1.0f;
    Unknown44 = 3.0f;
    Unknown48[0].set(1.0f, 37.0f / 255.0f, 66.0f / 255.0f, 145.0f / 255.0f);
    Unknown48[1].set(1.0f, 90.0f / 255.0f, 118.0f / 255.0f, 206.0f / 255.0f);
    Unknown48[2].set(0.66f, 122.0f / 255.0f, 148.0f / 255.0f, 196.0f / 255.0f);
    Unknown48[3].set(0.66f, 176.0f / 255.0f, 210.0f / 255.0f, 1.0f);
    Unknown2C = reinterpret_cast<int*>(value);
    Unknown34 = a;
    Unknown38 = b;
    Unknown88 = c;
    Unknown30 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173A00);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173B30);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173BD8);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00174100);
#ifdef SKIP_ASM
void cFE3DNumberWidget::func_00173140(int buttons)
{
    if (Unknown2C) {
        if (Unknown1C && (buttons & 0x18000C)) {
            D_002C56E8->func_001FAFE0();
        }
        do {
            if (buttons & 0x100008) {
                if (--*Unknown2C < 0) {
                    *Unknown2C = Unknown30 - 1;
                }
            }
            if (buttons & 0x80004) {
                (*Unknown2C)++;
                if (*Unknown2C >= Unknown30) {
                    *Unknown2C = 0;
                }
            }
        } while (!reinterpret_cast<int*>(Unknown34)[*Unknown2C]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001741D8);

INCLUDE_ASM("_Unknown/tu_001720C0", func_001743E0__10cFE3DPopup);
#ifdef SKIP_ASM
void cFE3DPopup::func_001743E0()
{
    Unknown30 = 0;
    for (int i = 0; Unknown38[i]; i++) {
        if (Unknown38[i] == '\n') {
            Unknown30++;
        }
    }
}
#endif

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

INCLUDE_ASM("_Unknown/tu_001720C0", func_00174C60__Fv);
#ifdef SKIP_ASM
void func_00174C60()
{
}
#endif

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

INCLUDE_ASM("_Unknown/tu_001720C0", _$_15cFE3DAudioPopup);
#ifdef SKIP_ASM
cFE3DAudioPopup::~cFE3DAudioPopup()
{
}
#endif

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

INCLUDE_ASM("_Unknown/tu_001720C0", _$_14cFE3DSavePopup);
#ifdef SKIP_ASM
// 99%: the same code; check_func pairs the vtable and one branch differently.
cFE3DSavePopup::~cFE3DSavePopup()
{
    delete UnknownF4;
    UnknownF4 = 0;
}
#endif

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

INCLUDE_ASM("_Unknown/tu_001720C0", _$_14cFE3DGamePopup);
#ifdef SKIP_ASM
cFE3DGamePopup::~cFE3DGamePopup()
{
}
#endif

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
    Unknown38 = reinterpret_cast<const char*>(c);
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

INCLUDE_ASM("_Unknown/tu_001720C0", _$_15cFE3DListWidget);
#ifdef SKIP_ASM
cFE3DListWidget::~cFE3DListWidget()
{
}
#endif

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

INCLUDE_ASM("_Unknown/tu_001720C0", __17cFE3DNumberWidgetPCcPiiT2);
#ifdef SKIP_ASM
// 98%: the min and table arguments swap saved registers and the last three stores come out rotated.
cFE3DNumberWidget::cFE3DNumberWidget(const char* label, int* value, int min, int* table)
    : cFE3DWidget(label)
{
    Unknown2C = value;
    Unknown28 = *value;
    Unknown30 = min;
    Unknown34 = reinterpret_cast<int>(table);
}
#endif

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

INCLUDE_ASM("_Unknown/tu_001720C0", __15cFE3DTextWidgetPCci);
#ifdef SKIP_ASM
cFE3DTextWidget::cFE3DTextWidget(const char* label, int unknown34)
    : cFE3DWidget(label)
{
    Unknown34 = unknown34;
    Unknown28 = 0;
    Unknown2C = 0;
    Unknown30 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __15cFE3DTextWidgetPCcPCUs);
#ifdef SKIP_ASM
cFE3DTextWidget::cFE3DTextWidget(const char* label, const unsigned short* unknown30)
    : cFE3DWidget(label)
{
    Unknown30 = reinterpret_cast<int>(unknown30);
    Unknown28 = 0;
    Unknown2C = 0;
    Unknown34 = 0;
}
#endif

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

INCLUDE_ASM("_Unknown/tu_001720C0", __17cFE3DToggleWidgetPCcPiii);
#ifdef SKIP_ASM
// 98%: the min and max arguments swap saved registers and the last three stores come out rotated.
cFE3DToggleWidget::cFE3DToggleWidget(const char* label, int* value, int min, int max)
    : cFE3DWidget(label)
{
    Unknown2C = value;
    Unknown28 = *value;
    Unknown30 = min;
    Unknown34 = max;
}
#endif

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

INCLUDE_ASM("_Unknown/tu_001720C0", __11cFE3DWidgeti);
#ifdef SKIP_ASM
cFE3DWidget::cFE3DWidget(int id)
{
    Unknown0 = 0;
    Unknown4 = id;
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

INCLUDE_ASM("_Unknown/tu_001720C0", __11cFE3DWidgetPCc);
#ifdef SKIP_ASM
// The inline constructor above (emitted at the file\'s tail).
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177870);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177898__FPv);
#ifdef SKIP_ASM
void func_00177898(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
