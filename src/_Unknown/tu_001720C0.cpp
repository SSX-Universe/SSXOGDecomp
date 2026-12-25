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
#include "bx/appman.h"
extern cGameData gGameData;
#include "render/font.h"
struct tFE3DChoice { // descriptive name
    int Unknown0;
    int Id;
};
extern tFE3DChoice D_00281118[2];
extern cBXAudio* gpBXAudio;
extern c2DRender gShapeRenderer;
extern cUnknown295E90 D_00295E90;
extern int D_002810E8[];
extern int D_00281128[];
extern int D_00281148[];
extern int D_00281170[];
extern int D_002811B0[];
void func_0016C090(cFont* font, int x, int y, const char* text, int align, float scale);
void func_0016C210(cFont* font, int x, int y, const unsigned short* text, int align, float scale);
#include "input/padcache.h"
#include "render/ps2graphicsman.h"
#include "util/bxps2memcard.h"
#include "stdio.h"
#include "string.h"
extern cPadCache gPadCache;
extern int D_002B0BA0[][18];
class cUnknownTextTable;
const unsigned short* func_00234E80(cUnknownTextTable* table, int id);
#define TEXT(id) func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), id)
bool func_00165A30(float x, float length, float rate);
void func_00165A98(float* value, float* period);
void func_00165AB0(float value, float period);
void func_00165AC0(float delta, float period);
float func_00165B08(float from, float to);
extern "C" {
void func_00173010(void* self, int x, int y, int w, int h, const tARGB& colour);
void func_00174A60(void* widget, int x, int y, const tARGB& colour, const char* text, int align, float scale);
void func_00174B40(void* widget, int x, int y, const tARGB& colour, const unsigned short* text, int align,
                   float scale);
void func_00174C20(void* widget, int x, int y, const unsigned short* text, int align, float scale);
}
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
inline cFE3DTextWidget::cFE3DTextWidget(const char* label, const unsigned short* unknown30)
    : cFE3DWidget(label)
{
    Unknown30 = reinterpret_cast<int>(unknown30);
    Unknown28 = 0;
    Unknown2C = 0;
    Unknown34 = 0;
}
inline cFE3DNumberWidget::cFE3DNumberWidget(const char* label, int* value, int min, int* table)
    : cFE3DWidget(label)
{
    Unknown28 = *value;
    Unknown2C = value;
    Unknown30 = min;
    Unknown34 = reinterpret_cast<int>(table);
}
inline cFE3DToggleWidget::cFE3DToggleWidget(const char* label, int* value, int min, int max)
    : cFE3DWidget(label)
{
    Unknown28 = *value;
    Unknown2C = value;
    Unknown30 = min;
    Unknown34 = max;
}
inline cFE3DPopup::cFE3DPopup(class cFE3DScreen* screen, int unknown18)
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
inline cFE3DListWidget::cFE3DListWidget(const char* label, const char* text, float a, float b)
    : cFE3DWidget(label)
{
    cFE3DListBase::Unknown0 = D_002852F8.Unknown6DC / 60.0f;
    Unknown38 = text;
    Unknown30 = 0;
    Unknown3C = a;
    Unknown40 = b;
    func_001743E0();
}
// The popup and item setters, in line (retail has copies of them further down).
static inline void setSounds(cFE3DWidget* item, int value)
{
    item->Unknown1C = value;
}
static inline void setFixed(cFE3DWidget* item, int value)
{
    item->Unknown10 = value;
}
static inline void setStays(cFE3DWidget* item, int value)
{
    item->Unknown18 = value;
}
static inline void setFont(cFE3DPopup* popup, int font)
{
    popup->Unknown14 = font;
}
static inline void setTitleY(cFE3DPopup* popup, int y)
{
    popup->Unknown28 = y;
}
static inline void setBox(cFE3DPopup* popup, int x, int y, int w, int h)
{
    popup->Unknown30 = x;
    popup->Unknown34 = y;
    popup->Unknown38 = reinterpret_cast<const char*>(w);
    popup->Unknown3C = h;
}
extern const char* D_002C4990[2];
extern unsigned short D_002C4930[];
extern int kSoundPresetNames[];
extern int D_002813F0[];
extern char D_00281410[];
extern int D_0027BC00[];
int func_0016AEF0(const int* object);
extern "C" int func_00171300(int* out);
void func_001714A0(int arg);
float func_00165B00();
extern "C" void PopViewport(cUnknown295E90* manager); // goes back to the view before
extern float D_00280F28[];
extern "C" void func_00131958(cUnknown295E90* graphics, float fov, float zNear, float zFar);
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __15cFE3DModeScreenP11tFE3DModule);
#ifdef SKIP_ASM
cFE3DModeScreen::cFE3DModeScreen(tFE3DModule* module)
    : cFE3DScreen(module)
{
    UnknownB50 = module;
    UnknownB38 = 2;
    gGameData.clearSlot(1);
    gGameData.Unknown166C = 2;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_15cFE3DModeScreen);
#ifdef SKIP_ASM
cFE3DModeScreen::~cFE3DModeScreen()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00170A90__15cFE3DModeScreen);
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

INCLUDE_ASM("_Unknown/tu_001720C0", func_0016DC60__15cFE3DModeScreen);
#ifdef SKIP_ASM
// 97.30%: checked against the assembly; the behaviour is the same; registers and the order of two stores
int cFE3DModeScreen::func_0016DC60()
{
    cFE3DScreen::func_0016DC60();
    int input = func_001703D0(-1);
    if (input & 0x880) {
        gpBXAudio->PlayFrontEndSelect();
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
                gGameData.Roster.Mode = mode;
                gGameData.Unknown166C = flag;
                gGameData.Roster.Unknown28C = 0;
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
    UnknownB5C = gGameData.takeSoundOptions();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_17cFE3DOptionScreen);
#ifdef SKIP_ASM
cFE3DOptionScreen::~cFE3DOptionScreen()
{
    delete UnknownB60;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00170A90__17cFE3DOptionScreen);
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

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172550__17cFE3DOptionScreen);
#ifdef SKIP_ASM
// 93.07%: checked against the assembly; the behaviour is the same; where the cases' shared tail is merged and the
// order of the box stores
void cFE3DOptionScreen::func_00172550()
{
    cFE3DPopup* popup;
    switch (func_0016F348(0)) {
    case 0x16C:
        popup = new ("AudioPopup", 0x10) cFE3DAudioPopup(this, "Audio Options");
        setFont(popup, reinterpret_cast<int>(reinterpret_cast<char*>(UnknownB50) + 0x434));
        setTitleY(popup, -0x46);
        setBox(popup, -0x96, -0x5A, 0x12C, 0xC8);
        UnknownB60 = popup;
        break;
    case 0x16D:
        popup = new ("ControllerPopup", 0x10) cFE3DControllerPopup(this, D_002C4930);
        setFont(popup, reinterpret_cast<int>(reinterpret_cast<char*>(UnknownB50) + 0x400));
        setTitleY(popup, -0x46);
        setBox(popup, -0x96, -0x5A, 0x12C, 0xC8);
        UnknownB60 = popup;
        break;
    case 0x16E:
        popup = new ("GamePopup", 0x10) cFE3DGamePopup(this, D_002C4930);
        setFont(popup, reinterpret_cast<int>(reinterpret_cast<char*>(UnknownB50) + 0x434));
        setTitleY(popup, -0x46);
        setBox(popup, -0x96, -0x5A, 0x12C, 0xC8);
        UnknownB60 = popup;
        break;
    case 0x100:
        popup = new ("GamePopup", 0x10) cFE3DSavePopup(UnknownB50, this, D_002C4930, &UnknownB54);
        popup->Unknown14 = reinterpret_cast<int>(reinterpret_cast<char*>(UnknownB50) + 0x434);
        popup->Unknown24 = -0x42;
        popup->Unknown28 = -0x36;
        popup->Unknown30 = -0x96;
        popup->Unknown34 = -0x5A;
        popup->Unknown38 = reinterpret_cast<const char*>(0x12C);
        popup->Unknown3C = 0xC8;
        UnknownB60 = popup;
        break;
    case 0x16F:
        popup = new ("CreditsPopup", 0x10) cFE3DCreditsPopup(this, D_002C4930, -160.0f, 160.0f);
        popup->Unknown14 = reinterpret_cast<int>(reinterpret_cast<char*>(UnknownB50) + 0x434);
        popup->Unknown24 = -0x23;
        popup->Unknown30 = -0x140;
        popup->Unknown34 = -0xA0;
        popup->Unknown3C = 0x140;
        UnknownB60 = popup;
        popup->Unknown38 = reinterpret_cast<const char*>(0x140);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172810__17cFE3DOptionScreen);
#ifdef SKIP_ASM
void cFE3DOptionScreen::func_00172810()
{
    func_0016EEC0(func_0016F348(0), 0);
    func_0016EAE0(0x319);
    func_0016EAE0(0x318);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_0016DC60__17cFE3DOptionScreen);
#ifdef SKIP_ASM
// 98.65%: checked against the assembly; the behaviour is the same; the order of some stores and one branch's sense
int cFE3DOptionScreen::func_0016DC60()
{
    cFE3DScreen::func_0016DC60();
    int arg;
    if (func_00171300(&arg)) {
        func_001714A0(arg);
        return 0;
    }
    if (UnknownB58) {
        int buttons = func_001703B8(-1);
        if (UnknownB60) {
            switch (UnknownB60->func_001746E0(buttons)) {
            case 4:
                delete UnknownB60;
                UnknownB60 = 0;
                if (UnknownB54) {
                    if (UnknownB30) {
                        Unknown8 = D_002852F8.Unknown6DC / 60.0f - Unknown0 - 0.25f;
                        UnknownB30 = 0;
                    }
                    func_0016CE58(0);
                    UnknownB50->func_00168290();
                    func_001707A8(0, -1);
                    UnknownB50->Unknown4F4 = 1;
                    return 4;
                }
                break;
            case 3:
                delete UnknownB60;
                UnknownB60 = 0;
                break;
            case 2:
                break;
            }
            if (!UnknownB60) {
                UnknownB58 = 0;
                func_00172810();
                if (UnknownB30) {
                    Unknown8 = D_002852F8.Unknown6DC / 60.0f - Unknown0 - 0.25f;
                    UnknownB30 = 0;
                }
                func_0016CE58(0);
                switch (func_0016F348(UnknownB50->Unknown46C)) {
                case 0x16D: {
                    cFE3DScreen* screen = UnknownB50->UnknownScreen488;
                    UnknownB50->Unknown4EC = 3;
                    screen->UnknownB48 = func_00165B00();
                }
                case 0x100:
                case 0x16C:
                case 0x16E:
                    func_00172550();
                    break;
                }
            }
        }
        return 0;
    }
    int buttons = func_001703D0(-1);
    if (buttons & 0x18000C) {
        if (UnknownB60) {
            delete UnknownB60;
            UnknownB60 = 0;
        }
        switch (func_0016F348(UnknownB50->Unknown46C)) {
        case 0x100:
        case 0x16C:
        case 0x16D:
        case 0x16E:
            func_00172550();
            break;
        }
    }
    if (buttons & 0x880) {
        gpBXAudio->PlayFrontEndSelect();
        UnknownB58 = 1;
        switch (func_0016F348(UnknownB50->Unknown46C)) {
        case 0x100:
        case 0x16C:
        case 0x16E:
            UnknownB34 = 1;
            UnknownB30 = 1;
            break;
        case 0x16D: {
            UnknownB60->func_001770A0();
            cFE3DScreen* screen = UnknownB50->UnknownScreen488;
            UnknownB50->Unknown4EC = 3;
            screen->UnknownB48 = func_00165B00();
            break;
        }
        case 0x16F:
            func_00172550();
            UnknownB60->func_001770A0();
            break;
        default:
            UnknownB34 = 1;
            UnknownB30 = 1;
            func_0016CDA0(0);
            func_00172550();
            func_0016F018(func_0016F348(0), 0);
            break;
        }
        func_00170480(UnknownB50->Unknown46C);
        return 0;
    }
    if (buttons & 0x120) {
        gpBXAudio->PlayFrontEndSelect();
        if (gGameData.takeSoundOptions() && !UnknownB5C) {
            gGameData.applyOptions();
        }
        return 3;
    }
    return 0;
}
#endif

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

INCLUDE_ASM("_Unknown/tu_001720C0", func_00172D48__17cFE3DOptionScreen);
#ifdef SKIP_ASM
int cFE3DOptionScreen::func_00172D48()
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
// 87.85%: checked against the assembly; the behaviour is the same; the order the colour is stored and the arguments
// set up
void cFE3DWidget::func_00172E10(cFont* font, int x, int y, const tARGB& colour, const char* text, int align,
                                float scale)
{
    ASSERT(font);
    D_00295E90.SetDrawLayer(0xC);
    gShapeRenderer.setColour(colour.A, 0.0f, 0.0f, 0.0f);
    func_0016C090(font, x + 2, y + 2, text, align, scale);
    gShapeRenderer.setColour(colour);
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
// 87.85%: checked against the assembly; the behaviour is the same; the order the colour is stored and the arguments
// set up
void cFE3DWidget::func_00172F30(cFont* font, int x, int y, const tARGB& colour, const unsigned short* text,
                                int align, float scale)
{
    ASSERT(font);
    D_00295E90.SetDrawLayer(0xC);
    gShapeRenderer.setColour(colour.A, 0.0f, 0.0f, 0.0f);
    func_0016C210(font, x + 2, y + 2, text, align, scale);
    gShapeRenderer.setColour(colour);
    func_0016C210(font, x, y, text, align, scale);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173010);
#ifdef SKIP_ASM
// Fills a rectangle in the colour given.
extern "C" void func_00173010(void* self, int x, int y, int w, int h, const tARGB& colour)
{
    D_00295E90.SetDrawLayer(0xC);
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ECD8(-1, 1);
    gShapeRenderer.setColour(colour);
    gShapeRenderer.drawRect(x, y, w, h);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001730E0__11cFE3DWidgeti);
#ifdef SKIP_ASM
// 89.00%: checked against the assembly; the behaviour is the same; one nop: retail loads the first flag before the
// loop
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

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173148__11cFE3DWidgetiiii);
#ifdef SKIP_ASM
// 87.96%: checked against the assembly; the behaviour is the same; registers, and which constants stay in saved
// registers
void cFE3DWidget::func_00173148(int x, int y, int width, int height)
{
    for (int i = 0; i <= height; i++) {
        gShapeRenderer.setColour(i / static_cast<float>(height) * 0.35f + 0.35f, 40.0f / 255.0f, 75.0f / 255.0f,
                             200.0f / 255.0f);
        gShapeRenderer.drawRect(x, y + i, width, 1.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173278__11cFE3DWidgetP5cFontiif);
#ifdef SKIP_ASM
void cFE3DWidget::func_00173278(cFont* font, int x, int y, float scale)
{
    tARGB colour;
    if (UnknownC) {
        switch (Unknown10) {
        case 0:
            colour = tARGB(1.0f, 0.8f, 0.8f, 1.0f);
            break;
        case 1:
            colour = *reinterpret_cast<const tARGB*>(D_00280F28);
            break;
        case 2:
            colour = tARGB(1.0f, 1.0f, 0.8f, 0.0f);
            break;
        }
    } else {
        colour = tARGB(1.0f, 0.8f, 0.8f, 1.0f);
    }
    D_00295E90.SetDrawLayer(0xC);
    if (Unknown0) {
        func_00172E10(font, x - 5, y, colour, Unknown0, Unknown18, scale);
    } else {
        func_00172F30(font, x - 5, y, colour, reinterpret_cast<const unsigned short*>(Unknown4), Unknown18, scale);
    }
    if (UnknownC && Unknown14) {
        D_00295E90.SetDrawLayer(0xB);
        D_00295E90.func_0011ECD8(-1, 1);
        D_00295E90.func_0011ED48(3);
        func_00173148(x - 100, y - 1, 200, 19);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173140__17cFE3DToggleWidgeti);
#ifdef SKIP_ASM
void cFE3DToggleWidget::func_00173140(int buttons)
{
    if (Unknown2C && (buttons & 0x18000C)) {
        *Unknown2C = !*Unknown2C;
        gpBXAudio->func_001FAFE0();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173278__17cFE3DToggleWidgetP5cFontiif);
#ifdef SKIP_ASM
// 74.12%: checked against the assembly; the behaviour is the same; retail keeps 1.0 and 0.8 in saved registers, and
// the registers that follow from that
void cFE3DToggleWidget::func_00173278(cFont* font, int x, int y, float scale)
{
    cFE3DWidget::func_00173278(font, x, y, scale);
    if (Unknown2C) {
        char left[] = "<";
        char right[] = ">";
        float one = 1.0f;
        int leftWidth = static_cast<int>(font->textExtent(left, 0, one) * 0.8f);
        const char* shown = reinterpret_cast<const char*>(*Unknown2C ? Unknown30 : Unknown34);
        int width = static_cast<int>(font->textExtent(shown, 0, one) * 0.8f);
        int textX = x + leftWidth;
        if (*Unknown2C) {
            func_00172DD0(font, textX, y, reinterpret_cast<const char*>(Unknown30), 0, scale);
        } else {
            func_00172DD0(font, textX, y, reinterpret_cast<const char*>(Unknown34), 0, scale);
        }
        if (UnknownC) {
            func_00172E10(font, x, y + 1, tARGB(1.0f, 0.75f, 0.75f, 1.0f), left, 0, scale);
            func_00172E10(font, textX + width, y + 1, tARGB(1.0f, 0.75f, 0.75f, 1.0f), right, 0, scale);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173278__15cFE3DTextWidgetP5cFontiif);
#ifdef SKIP_ASM
// 87.84%: checked against the assembly; the behaviour is the same; saved registers are given out in another order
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
// 98.59%: checked against the assembly; the behaviour is the same; the registers of the last three arguments
cFE3DSliderWidget::cFE3DSliderWidget(const char* label, float* value, int a, int b, int c)
    : cFE3DWidget(label)
{
    if (value) {
        *reinterpret_cast<float*>(&Unknown28) = *value;
    } else {
        Unknown28 = 0;
    }
    Unknown3C = 1.0f;
    Unknown40 = 1.0f;
    Unknown44 = 3.0f;
    Unknown48[0].set(1.0f, 37.0f / 255.0f, 66.0f / 255.0f, 145.0f / 255.0f);
    Unknown48[1].set(1.0f, 90.0f / 255.0f, 118.0f / 255.0f, 206.0f / 255.0f);
    Unknown48[2].set(0.66f, 122.0f / 255.0f, 148.0f / 255.0f, 196.0f / 255.0f);
    Unknown48[3].set(0.66f, 176.0f / 255.0f, 210.0f / 255.0f, 1.0f);
    Unknown2C = reinterpret_cast<int*>(value);
    Unknown34 = a;
    Unknown88 = c;
    Unknown38 = b;
    Unknown30 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173140__17cFE3DSliderWidgeti);
#ifdef SKIP_ASM
void cFE3DSliderWidget::func_00173140(int buttons)
{
    if (Unknown2C) {
        float* value = reinterpret_cast<float*>(Unknown2C);
        if (buttons & 0x100008) {
            if (*value == 0.0f) {
                gpBXAudio->func_001FAFA8();
            } else if (Unknown1C) {
                gpBXAudio->func_001FAFE0();
            }
            *reinterpret_cast<float*>(Unknown2C) -= 1.0f / 11.0f;
            if (*reinterpret_cast<float*>(Unknown2C) <= 0.0f) {
                *reinterpret_cast<float*>(Unknown2C) = 0.0f;
            }
        }
        if (buttons & 0x80004) {
            if (*reinterpret_cast<float*>(Unknown2C) == 1.0f) {
                gpBXAudio->func_001FAFA8();
            } else if (Unknown1C) {
                gpBXAudio->func_001FAFE0();
            }
            *reinterpret_cast<float*>(Unknown2C) += 1.0f / 11.0f;
            if (*reinterpret_cast<float*>(Unknown2C) >= 1.0f) {
                *reinterpret_cast<float*>(Unknown2C) = 1.0f;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173B30__17cFE3DSliderWidgetPC11tFE3DColourT1T1T1);
#ifdef SKIP_ASM
void cFE3DSliderWidget::func_00173B30(const tFE3DColour* a, const tFE3DColour* b, const tFE3DColour* c,
                                      const tFE3DColour* d)
{
    if (a) {
        Unknown48[0] = *a;
    }
    if (b) {
        Unknown48[1] = *b;
    }
    if (c) {
        Unknown48[2] = *c;
    }
    if (d) {
        Unknown48[3] = *d;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173278__17cFE3DSliderWidgetP5cFontiif);
#ifdef SKIP_ASM
// 74.71%: checked against the assembly; the behaviour is the same; where the colours and texts are on the stack,
// the registers, and how the bar's rows are indexed
// Draws the slider: its arrows, the value as text where asked for, and the bar with its ends, steps and two fills.
void cFE3DSliderWidget::func_00173278(cFont* font, int x, int y, float scale)
{
    float height = Unknown44 * 30.0f;
    float width = height * Unknown40 / Unknown3C;
    cFE3DWidget::func_00173278(font, x, y, scale);
    char left[2] = "<";
    char right[2] = ">";
    int leftWidth = static_cast<int>(font->textExtent(left, 0, 1.0f) * 0.8f);
    int rightWidth = static_cast<int>(font->textExtent(right, 0, 1.0f) * 0.8f);
    if (UnknownC) {
        tARGB colour;
        colour.A = 1.0f;
        colour.R = 0.75f;
        colour.G = 0.75f;
        colour.B = 1.0f;
        func_00172E10(font, x, y + 1, colour, left, 0, scale);
        int after = x + 0xC + static_cast<int>(width) + leftWidth;
        colour.A = 1.0f;
        colour.R = 0.75f;
        colour.G = 0.75f;
        colour.B = 1.0f;
        func_00172E10(font, after, y + 1, colour, right, 0, scale);
    }
    if (Unknown88) {
        int after = x + 0x12 + (static_cast<int>(height) + leftWidth) + rightWidth;
        float value = 0.0f;
        if (Unknown30) {
            value = *reinterpret_cast<float*>(Unknown30);
        }
        int shown;
        if (Unknown2C) {
            shown = static_cast<int>(value + *reinterpret_cast<float*>(Unknown2C));
        } else {
            shown = static_cast<int>(value + 0.0f);
        }
        char text[0x10];
        sprintf(text, "%d/%d", shown, static_cast<int>(Unknown40));
        tARGB colour;
        colour.A = 1.0f;
        colour.R = 0.75f;
        colour.G = 0.75f;
        colour.B = 1.0f;
        func_00172E10(font, after, y + 1, colour, text, 0, scale);
    }
    x += 6 + leftWidth;
    const tARGB* colours = reinterpret_cast<const tARGB*>(Unknown48);
    func_00173010(this, x, y + 1, static_cast<int>(width + 1.0f), 11, colours[0]);
    for (int i = 1; i < 4; i++) {
        int before = x - i;
        int top = static_cast<int>(static_cast<float>(y + 1) + i);
        int tall = static_cast<int>(11.0f - 2 * i);
        func_00173010(this, before, top, 1, tall, colours[0]);
        func_00173010(this, before, top, 1, tall, colours[2]);
        func_00173010(this, static_cast<int>(static_cast<float>(x + i) + width), top, 1, tall, colours[0]);
    }
    int steps = static_cast<int>(width / Unknown44);
    for (int j = 0; j < steps; j += 2) {
        func_00173010(this, static_cast<int>(static_cast<float>(x) + j * Unknown44), y + 1, 1, 11, colours[1]);
    }
    float filled = 0.0f;
    if (Unknown30) {
        filled = height * *reinterpret_cast<float*>(Unknown30) / Unknown3C - 1.0f;
        if (filled < 0.0f) {
            filled = 0.0f;
        }
        func_00173010(this, x + 1, y + 1, static_cast<int>(filled), 11, colours[2]);
    }
    if (Unknown2C) {
        float set = height * *reinterpret_cast<float*>(Unknown2C) / Unknown3C;
        if (set < 0.0f) {
            set = 0.0f;
        }
        func_00173010(this, static_cast<int>(static_cast<float>(x + 1) + filled), y + 1, static_cast<int>(set), 11,
                      colours[3]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00174100);
#ifdef SKIP_ASM
// 89.12%: checked against the assembly; the behaviour is the same; the masks are loaded and the pointer copied in
// another order
// Steps the number to the one before or after it that its table allows.
extern "C" void func_00174100(cFE3DNumberWidget* widget, int buttons)
{
    if (widget->Unknown2C) {
        if (widget->Unknown1C && (buttons & 0x18000C)) {
            gpBXAudio->func_001FAFE0();
        }
        int* value = widget->Unknown2C;
        const int* allowed = reinterpret_cast<const int*>(widget->Unknown34);
        do {
            if ((buttons & 0x100008) && --*value < 0) {
                *value = widget->Unknown30 - 1;
            }
            if ((buttons & 0x80004) && ++*value >= widget->Unknown30) {
                *value = 0;
            }
        } while (!allowed[*value]);
    }
}
#endif
#ifdef SKIP_ASM
void cFE3DNumberWidget::func_00173140(int buttons)
{
    if (Unknown2C) {
        if (Unknown1C && (buttons & 0x18000C)) {
            gpBXAudio->func_001FAFE0();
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

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173278__17cFE3DNumberWidgetP5cFontiif);
#ifdef SKIP_ASM
// 95.38%: checked against the assembly; the behaviour is the same; registers and argument order
void cFE3DNumberWidget::func_00173278(cFont* font, int x, int y, float scale)
{
    cFE3DWidget::func_00173278(font, x, y, scale);
    if (Unknown2C) {
        char left[] = "<";
        char right[] = ">";
        int leftWidth = static_cast<int>(font->textExtent(left, 0, 1.0f) * scale);
        int width = static_cast<int>(
            font->textExtent(reinterpret_cast<const char**>(Unknown34)[*Unknown2C], 0, 1.0f) * scale);
        int textX = x + leftWidth;
        func_00172DD0(font, textX, y, reinterpret_cast<const char**>(Unknown34)[*Unknown2C], 0, scale);
        textX += width;
        if (UnknownC && reinterpret_cast<const char**>(Unknown34)[*Unknown2C][0]) {
            func_00172E10(font, x, y + 1, tARGB(1.0f, 0.75f, 0.75f, 1.0f), left, 0, scale);
            func_00172E10(font, textX, y + 1, tARGB(1.0f, 0.75f, 0.75f, 1.0f), right, 0, scale);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001743E0__15cFE3DListWidget);
#ifdef SKIP_ASM
void cFE3DListWidget::func_001743E0()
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

INCLUDE_ASM("_Unknown/tu_001720C0", func_00173278__15cFE3DListWidgetP5cFontiif);
#ifdef SKIP_ASM
// 86.17%: checked against the assembly; the behaviour is the same; registers, the frame and how the line's time is
// multiplied
// Draws the list's text scrolling upwards, faded at its top and bottom; a '~' highlights its line.
void cFE3DListWidget::func_00173278(cFont* font, int x, int y, float scale)
{
    reinterpret_cast<cFE3DScreen*>(static_cast<cFE3DListBase*>(this))->func_00165A10(D_002852F8.Unknown6DC / 60.0f);
    if (func_00165A30(0.0f, Unknown30 / 3.0f, 0.0f)) {
        float value;
        float period;
        func_00165A98(&value, &period);
        func_00165AC0(0.0f, Unknown30 / 3.0f);
        float red = 1.0f;
        float green = 1.0f;
        float blue = 1.0f;
        char line[0x400];
        int length = 0;
        int i = 0;
        do {
            if (Unknown38[i] == 0 || Unknown38[i] == '\n') {
                line[length] = 0;
                float top = y + func_00165B08(Unknown40, static_cast<float>(Unknown30 * -15) + Unknown3C);
                float alpha = 1.0f;
                if (Unknown40 * 0.5f < top) {
                    alpha = 1.0f - (top - Unknown40 * 0.5f) / (Unknown40 - Unknown40 * 0.5f);
                }
                if (top < Unknown3C * 0.5f) {
                    alpha = 1.0f - (top - Unknown3C * 0.5f) / (Unknown3C - Unknown3C * 0.5f);
                }
                tARGB colour;
                colour.A = alpha;
                colour.R = red;
                colour.G = green;
                colour.B = blue;
                if (Unknown3C < top && top < Unknown40) {
                    func_00172E10(font, x, static_cast<int>(top), colour, line, 0, scale);
                }
                red = 1.0f;
                green = 1.0f;
                blue = red;
                y += 15;
                length = 0;
            } else if (Unknown38[i] == '~') {
                red = 0.25f;
                green = 1.0f;
                blue = red;
            } else {
                line[length++] = Unknown38[i];
            }
        } while (Unknown38[i++]);
        func_00165AB0(value, period);
    }
}
#endif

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
#ifdef SKIP_ASM
int cFE3DPopup::func_001746E0(int buttons)
{
    if (Unknown0 >= 2 && (buttons & 0x60003)) {
        gpBXAudio->func_001FB018();
    }
    if (buttons & 0x20001) {
        if (--Unknown1C < 0) {
            Unknown1C = Unknown0 - 1;
        }
    } else if (buttons & 0x40002) {
        if (++Unknown1C >= Unknown0) {
            Unknown1C = 0;
        }
    }
    if (Unknown4) {
        if (buttons & 0x120) {
            gpBXAudio->PlayFrontEndSelect();
            if (UnknownC) {
                UnknownC->func_00177720();
            }
            return 3;
        }
        if (buttons & 0x880) {
            gpBXAudio->PlayFrontEndSelect();
            return 4;
        }
        return 0;
    }
    if (UnknownC) {
        UnknownC->func_001730E0(Unknown1C);
        if (Unknown8) {
            cFE3DWidget* item = UnknownC;
            for (int i = 0; i < Unknown1C; i++) {
                item = item->Unknown20;
            }
            item->func_00173140(buttons);
            if (buttons & 0x9A0) {
                gpBXAudio->PlayFrontEndSelect();
                if ((buttons & 0x120) && UnknownC) {
                    UnknownC->func_00177720();
                }
                return 3;
            }
        }
        return 0;
    }
    if (buttons & 0x9A0) {
        gpBXAudio->PlayFrontEndSelect();
        return 3;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001748C0__10cFE3DPopup);
#ifdef SKIP_ASM
void cFE3DPopup::func_001748C0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001748C8__10cFE3DPopupi);
#ifdef SKIP_ASM
// 91.77%: checked against the assembly; the behaviour is the same; registers in the view push
void cFE3DPopup::func_001748C8(int arg)
{
    ASSERT(D_00295E90.View < 3);
    cUnknown295E90::tView* view = &D_00295E90.Views[D_00295E90.View];
    view[1] = view[0];
    D_00295E90.View++;
    if (Unknown4) {
        for (cFE3DWidget* item = UnknownC; item; item = item->Unknown20) {
            item->func_00177710();
        }
    } else {
        int y = 0;
        for (cFE3DWidget* item = UnknownC; item; item = item->Unknown20) {
            item->func_00173278(reinterpret_cast<cFont*>(arg), Unknown24, Unknown28 + y, 0.8f);
            y += Unknown2C;
        }
    }
    PopViewport(&D_00295E90);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00174A20);
#ifdef SKIP_ASM
// func_00174A60 with white.
extern "C" void func_00174A60(void* widget, int x, int y, const tARGB& colour, const char* text, int align, float scale);
extern "C" void func_00174A20(void* self, int x, int y, const char* text, int align, float scale)
{
    float colour[4];
    colour[0] = 1.0f;
    colour[1] = 1.0f;
    colour[2] = 1.0f;
    colour[3] = 1.0f;
    func_00174A60(self, x, y, *reinterpret_cast<const tARGB*>(colour), text, align, scale);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00174A60);
#ifdef SKIP_ASM
// 89.51%: checked against the assembly; the behaviour is the same; x and y are kept in each other's registers
// Draws the text with a black shadow two pixels down and to the right.
extern "C" void func_00174A60(void* widget, int x, int y, const tARGB& colour, const char* text, int align,
                              float scale)
{
    D_00295E90.SetDrawLayer(0xC);
    gShapeRenderer.setColour(colour.A, 0.0f, 0.0f, 0.0f);
    cFont* font = *reinterpret_cast<cFont**>(reinterpret_cast<char*>(widget) + 0x14);
    func_0016C090(font, x + 2, y + 2, text, align, scale);
    gShapeRenderer.setColour(colour);
    func_0016C090(*reinterpret_cast<cFont**>(reinterpret_cast<char*>(widget) + 0x14), x, y, text, align, scale);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00174B40);
#ifdef SKIP_ASM
// 89.51%: checked against the assembly; the behaviour is the same; x and y are kept in each other's registers
// Draws the text with a black shadow two pixels down and to the right.
extern "C" void func_00174B40(void* widget, int x, int y, const tARGB& colour, const unsigned short* text, int align,
                              float scale)
{
    D_00295E90.SetDrawLayer(0xC);
    gShapeRenderer.setColour(colour.A, 0.0f, 0.0f, 0.0f);
    cFont* font = *reinterpret_cast<cFont**>(reinterpret_cast<char*>(widget) + 0x14);
    func_0016C210(font, x + 2, y + 2, text, align, scale);
    gShapeRenderer.setColour(colour);
    func_0016C210(*reinterpret_cast<cFont**>(reinterpret_cast<char*>(widget) + 0x14), x, y, text, align, scale);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00174C20);
#ifdef SKIP_ASM
// func_00174B40 with white.
extern "C" void func_00174B40(void* widget, int x, int y, const tARGB& colour, const unsigned short* text, int align, float scale);
extern "C" void func_00174C20(void* self, int x, int y, const unsigned short* text, int align, float scale)
{
    float colour[4];
    colour[0] = 1.0f;
    colour[1] = 1.0f;
    colour[2] = 1.0f;
    colour[3] = 1.0f;
    func_00174B40(self, x, y, *reinterpret_cast<const tARGB*>(colour), text, align, scale);
}
#endif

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

INCLUDE_ASM("_Unknown/tu_001720C0", __15cFE3DAudioPopupP11cFE3DScreenPCc);
#ifdef SKIP_ASM
// 89.47%: checked against the assembly; the behaviour is the same; the order of the items' stores and the registers
cFE3DAudioPopup::cFE3DAudioPopup(cFE3DScreen* screen, const char* title)
    : cFE3DPopup(screen, reinterpret_cast<int>(title)),
      Unknown44("Speaker", &gGameData.Unknown072C, reinterpret_cast<int>("Mono"), reinterpret_cast<int>("Stereo")),
      Unknown7C("Master", &gpBXAudio->Unknown8B6D8, 0, 0, 0),
      Unknown108("Speech", &gpBXAudio->Unknown8B6E0, 0, 0, 0),
      Unknown194("Sound Effects", &gpBXAudio->Unknown8B6E4, 0, 0, 0),
      Unknown220("Music", &gpBXAudio->Unknown8B6DC, 0, 0, 0),
      Unknown2AC("Preset", &gpBXAudio->mPreset, 6, kSoundPresetNames)
{
    setSounds(&Unknown2AC, 0);
    setSounds(&Unknown7C, 0);
    setSounds(&Unknown108, 0);
    setSounds(&Unknown194, 0);
    setSounds(&Unknown220, 0);
    func_00174C68(&Unknown2AC);
    func_00174C68(&Unknown7C);
    func_00174C68(&Unknown108);
    func_00174C68(&Unknown194);
    func_00174C68(&Unknown220);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_15cFE3DAudioPopup);
#ifdef SKIP_ASM
cFE3DAudioPopup::~cFE3DAudioPopup()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001746E0__15cFE3DAudioPopupi);
#ifdef SKIP_ASM
// The sound object, as far as this popup reads it (a descriptive name).
struct tAudioLevels {
    char Unknown00000[0x8B6D8];
    float Volume;
};
static inline float& levelsVolume(void* audio)
{
    return reinterpret_cast<tAudioLevels*>(audio)->Volume;
}
#endif

#ifdef SKIP_ASM
// 99%: one compare has its operands in the other order.
// The sound popup's input: says the new setting's level and applies it.
int cFE3DAudioPopup::func_001746E0(int buttons)
{
    int item = Unknown1C;
    float volume = gpBXAudio->GetCurrSetVolume(item);
    int result = cFE3DPopup::func_001746E0(buttons);
    if (buttons & 0x18000C) {
        if (Unknown1C == item) {
            if (Unknown1C == 0 || volume != gpBXAudio->GetCurrSetVolume(Unknown1C + 1)) {
                gpBXAudio->PlayVolumeSample(Unknown1C + 1);
            }
        }
        if (Unknown1C == 0) {
            gpBXAudio->SetPreset(*reinterpret_cast<int*>(reinterpret_cast<char*>(gpBXAudio) + 0x8B6D4));
        } else if (Unknown1C == 1) {
            gpBXAudio->SetMasterVolume(levelsVolume(gpBXAudio));
        }
    }
    if (result) {
        gpBXAudio->SetMasterVolume(levelsVolume(gpBXAudio));
    }
    return result;
}
#endif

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

INCLUDE_ASM("_Unknown/tu_001720C0", __14cFE3DSavePopupP11tFE3DModuleP11cFE3DScreenPCUsPi);
#ifdef SKIP_ASM
// 91.70%: checked against the assembly; the behaviour is the same; the order of the items' stores and the registers
cFE3DSavePopup::cFE3DSavePopup(tFE3DModule* module, cFE3DScreen* screen, const unsigned short* title, int* loaded)
    : cFE3DPopup(screen, reinterpret_cast<int>(title)),
      Unknown4C("Save Game/Options", D_002C4930),
      Unknown84("Load Game/Options", D_002C4930),
      UnknownBC("Load Replay", D_002C4930)
{
    setFixed(&Unknown4C, 1);
    setStays(&Unknown4C, 0);
    setFixed(&Unknown84, 1);
    setStays(&Unknown84, 0);
    setFixed(&UnknownBC, 1);
    setStays(&UnknownBC, 0);
    UnknownF4 = 0;
    func_00174C68(&Unknown4C);
    func_00174C68(&Unknown84);
    func_00174C68(&UnknownBC);
    Unknown48 = loaded;
    if (loaded) {
        *loaded = 0;
    }
    Unknown44 = module;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_14cFE3DSavePopup);
#ifdef SKIP_ASM

cFE3DSavePopup::~cFE3DSavePopup()
{
    if (UnknownF4) {
        delete UnknownF4;
        UnknownF4 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001746E0__14cFE3DSavePopupi);
#ifdef SKIP_ASM
// 97.11%: checked against the assembly; the behaviour is the same; one branch's sense before the return of 4
int cFE3DSavePopup::func_001746E0(int buttons)
{
    if (UnknownF4) {
        UnknownF4->func_0016AF18();
        switch (Unknown1C) {
        case 2:
            if (func_0016AEF0(reinterpret_cast<const int*>(UnknownF4))) {
                UnknownF4->cleanUp();
                delete UnknownF4;
                UnknownF4 = 0;
                if (Unknown48) {
                    *Unknown48 = 1;
                }
                break;
            }
        case 0:
            if (UnknownF4->Unknown180) {
                UnknownF4->cleanUp();
                delete UnknownF4;
                UnknownF4 = 0;
            }
            break;
        case 1:
            if (UnknownF4->Unknown180) {
                UnknownF4->cleanUp();
                delete UnknownF4;
                UnknownF4 = 0;
            }
            break;
        }
        if (!UnknownF4) {
            Unknown10->func_0016E100(0x35A);
            Unknown10->func_0016EB08(0x35A);
            Unknown10->func_0016E100(0x359);
            Unknown10->func_0016E100(0x358);
            Unknown10->func_0016E100(0x35B);
            Unknown10->func_0016EAE0(0x35B);
            Unknown10->Unknown14 = 0;
            if (Unknown48 && *Unknown48) {
                return 4;
            }
        }
        return 0;
    }
    int result = cFE3DPopup::func_001746E0(buttons);
    if (buttons & 0x880) {
        switch (Unknown1C) {
        case 0:
            UnknownF4 = new ("FEMCOverlay", 0x10) cFE3DMCOverlay(Unknown44, Unknown10, 1, 1);
            break;
        case 1:
            UnknownF4 = new ("FEMCOverlay", 0x10) cFE3DMCOverlay(Unknown44, Unknown10, 1, 0);
            break;
        case 2:
            if (Unknown10->func_001703B8(1) & 0x880) {
                D_0027BC00[0] = 1;
            } else {
                D_0027BC00[0] = 0;
            }
            UnknownF4 = new ("FEMCOverlay", 0x10) cFE3DMCOverlay(Unknown44, Unknown10, 0, 0);
            break;
        }
        Unknown10->Unknown14 = 1;
        return 0;
    }
    return result;
}
#endif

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

INCLUDE_ASM("_Unknown/tu_001720C0", __20cFE3DControllerPopupP11cFE3DScreenPCUs);
#ifdef SKIP_ASM
// 71.52%: checked against the assembly; the behaviour is the same; retail reaches the settings through a base
// register
cFE3DControllerPopup::cFE3DControllerPopup(cFE3DScreen* screen, const unsigned short* title)
    : cFE3DPopup(screen, reinterpret_cast<int>(title)),
      Unknown44("Vibration 1P", &gGameData.Unknown0730, reinterpret_cast<int>("ON"), reinterpret_cast<int>("OFF")),
      Unknown7C("Vibration 2P", &gGameData.Unknown0734, reinterpret_cast<int>("ON"), reinterpret_cast<int>("OFF")),
      UnknownB4("Controller 1P", &gGameData.Unknown0744[0], 2, reinterpret_cast<int*>(D_002C4990)),
      UnknownEC("Controller 2P", &gGameData.Unknown0744[1], 2, reinterpret_cast<int*>(D_002C4990))
{
    func_00174C68(&Unknown44);
    func_00174C68(&Unknown7C);
    func_00174C68(&UnknownB4);
    func_00174C68(&UnknownEC);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_20cFE3DControllerPopup);
#ifdef SKIP_ASM
// The items are destroyed after the screen has its own entries back.
cFE3DControllerPopup::~cFE3DControllerPopup()
{
    Unknown10->func_0016EB08(0x16B);
    Unknown10->func_0016EB08(0x16A);
    Unknown10->func_0016EB08(0x34C);
    Unknown10->func_0016EB08(0x34D);
    Unknown10->func_0016CE58(0);
    Unknown10->func_0016EAE0(0x319);
    Unknown10->func_0016EAE0(0x318);
    Unknown10->func_0016EAE0(0x170);
    Unknown10->func_0016EB08(0x164);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00175A78);
#ifdef SKIP_ASM
// Puts the screen's entries away and takes the popup's place.
extern "C" void func_00175A78(cFE3DControllerPopup* popup)
{
    popup->Unknown24 = -0x8A;
    popup->Unknown28 = -0xC0;
    popup->Unknown10->func_0016EAE0(0x16B);
    popup->Unknown10->func_0016EAE0(0x16A);
    popup->Unknown10->func_0016EAE0(0x34C);
    popup->Unknown10->func_0016EAE0(0x34D);
    popup->Unknown10->func_0016CDA0(0);
    popup->Unknown10->func_0016EB08(0x319);
    popup->Unknown10->func_0016EB08(0x318);
    popup->Unknown10->func_0016F018(popup->Unknown10->func_0016F348(0), 0);
    popup->Unknown10->func_0016EB08(0x170);
    popup->Unknown10->func_0016EAE0(0x164);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001746E0__20cFE3DControllerPopupi);
#ifdef SKIP_ASM
// 90.29%: checked against the assembly; the behaviour is the same; retail reaches the two options from another base
// The controller popup's input: a short rumble when a player's vibration is switched on.
int cFE3DControllerPopup::func_001746E0(int buttons)
{
    int first = *Unknown44.Unknown2C;
    int second = *Unknown7C.Unknown2C;
    int result = cFE3DPopup::func_001746E0(buttons);
    gPadCache.GetPad(0)->setMotorsOn(1);
    gPadCache.GetPad(1)->setMotorsOn(1);
    if (!first && *Unknown44.Unknown2C) {
        gPadCache.GetPad(0)->func_0017AA58(1, 10);
    }
    if (!second && *Unknown7C.Unknown2C) {
        gPadCache.GetPad(1)->func_0017AA58(1, 10);
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001748C0__20cFE3DControllerPopup);
#ifdef SKIP_ASM
void cFE3DControllerPopup::func_001748C0()
{
    cFE3DPopup::func_001748C0();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001748C8__20cFE3DControllerPopupi);
#ifdef SKIP_ASM
// 95.20%: checked against the assembly; the behaviour is the same; registers and how the player's number is
// computed
// Draws the controller layout of the selected player: the pad's title and what each button does.
void cFE3DControllerPopup::func_001748C8(int arg)
{
    cFE3DPopup::func_001748C8(arg);
    Unknown38 = 0;
    int selected = func_00173108(UnknownC);
    if (selected < 0) {
        return;
    }
    int player = 0;
    if (!UnknownB4.UnknownC) {
        player = Unknown44.UnknownC ? 0 : 1;
    }
    const int* texts = D_002B0BA0[gGameData.Unknown0744[player]];
    if (selected & 1) {
        tARGB colour;
        colour.A = 1.0f;
        colour.R = 0.8f;
        colour.G = 0.8f;
        colour.B = 1.0f;
        func_00174A60(this, 10, -207, colour, "Controller 2P", 2, 1.25f);
    } else {
        tARGB colour;
        colour.A = 1.0f;
        colour.R = 0.8f;
        colour.G = 0.8f;
        colour.B = 1.0f;
        func_00174A60(this, 10, -207, colour, "Controller 1P", 2, 1.25f);
    }
    tARGB colour;
    colour.A = 1.0f;
    colour.R = 0.8f;
    colour.G = 0.8f;
    colour.B = 1.0f;
    func_00174B40(this, 10, -186, colour, TEXT(texts[0]), 2, 1.0f);
    func_00174C20(this, -120, -50, TEXT(texts[1]), 1, 0.8f);
    func_00174C20(this, -120, 13, TEXT(texts[2]), 1, 0.8f);
    func_00174C20(this, 11, -123, TEXT(texts[3]), 1, 0.8f);
    func_00174C20(this, 28, -153, TEXT(texts[4]), 2, 0.8f);
    func_00174C20(this, 122, -98, TEXT(texts[5]), 0, 0.8f);
    func_00174C20(this, 122, -29, TEXT(texts[6]), 0, 0.8f);
    func_00174C20(this, 122, -12, TEXT(texts[7]), 0, 0.8f);
    func_00174C20(this, 122, 43, TEXT(texts[8]), 0, 0.8f);
    func_00174C20(this, -60, -94, TEXT(texts[9]), 2, 0.8f);
    func_00174C20(this, 113, -71, TEXT(texts[9]), 0, 0.8f);
    func_00174C20(this, -87, 118, TEXT(texts[10]), 1, 0.8f);
    func_00174C20(this, -139, 80, TEXT(texts[11]), 1, 0.8f);
    func_00174C20(this, 90, 118, TEXT(texts[12]), 0, 0.8f);
    if (texts[13] != 0x4AC) {
        func_00174C20(this, -120, -36, TEXT(texts[13]), 1, 0.8f);
    }
    if (texts[14] != 0x4AC) {
        func_00174C20(this, -120, 27, TEXT(texts[14]), 1, 0.8f);
    }
    if (texts[15] != 0x4AC) {
        func_00174C20(this, -87, 132, TEXT(texts[15]), 1, 0.8f);
    }
    if (texts[16] != 0x4AC) {
        func_00174C20(this, -139, 94, TEXT(texts[16]), 1, 0.8f);
    }
    if (texts[17] != 0x4AC) {
        func_00174C20(this, 122, -112, TEXT(texts[17]), 0, 0.8f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __14cFE3DGamePopupP11cFE3DScreenPCUs);
#ifdef SKIP_ASM
// 67.95%: checked against the assembly; the behaviour is the same; retail reaches the settings through a base
// register
cFE3DGamePopup::cFE3DGamePopup(cFE3DScreen* screen, const unsigned short* title)
    : cFE3DPopup(screen, reinterpret_cast<int>(title)),
      Unknown44("Speed Units", &gGameData.Unknown0738, reinterpret_cast<int>("KM/H"), reinterpret_cast<int>("MPH")),
      Unknown7C("Widescreen", &gGameData.Unknown073C, reinterpret_cast<int>("ON"), reinterpret_cast<int>("OFF")),
      UnknownB4("Split Screen", &gGameData.Unknown0740, reinterpret_cast<int>("HORIZONTAL"),
                reinterpret_cast<int>("VERTICAL")),
      UnknownEC("Auto Load Options", &gGameData.Unknown075C, reinterpret_cast<int>("ON"),
                reinterpret_cast<int>("OFF")),
      Unknown124("Replay Mode", &gGameData.Unknown076C, reinterpret_cast<int>("ADVANCED"),
                 reinterpret_cast<int>("NORMAL")),
      Unknown15C("Max Boarders", &gGameData.Unknown0768, 7, D_002813F0),
      Unknown194("Brightness", &gGameData.Unknown0764, 0, 0, 0)
{
    func_00174C68(&Unknown44);
    func_00174C68(&Unknown7C);
    func_00174C68(&UnknownEC);
    func_00174C68(&Unknown124);
    func_00174C68(&Unknown15C);
    func_00174C68(&Unknown194);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_14cFE3DGamePopup);
#ifdef SKIP_ASM
cFE3DGamePopup::~cFE3DGamePopup()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001746E0__14cFE3DGamePopupi);
#ifdef SKIP_ASM
// 66.85%: checked against the assembly; the behaviour is the same; the gains are reached through other registers
// and the clamps are laid out another way
// The game options popup's input: applies the brightness slider as the screen's colour gain.
int cFE3DGamePopup::func_001746E0(int buttons)
{
    int result = cFE3DPopup::func_001746E0(buttons);
    unsigned int* gain = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&D_002913B0) + 0x22C);
    tRGB colour;
    colour.R = gain[0] * (1.0f / 128.0f);
    colour.G = gain[1] * (1.0f / 128.0f);
    colour.B = gain[2] * (1.0f / 128.0f);
    float brightness = *reinterpret_cast<float*>(Unknown194.Unknown2C) + 0.5f;
    if (brightness < 0.0f) {
        brightness = 0.0f;
    } else if (brightness > 2.0f) {
        brightness = 2.0f;
    }
    *reinterpret_cast<float*>(reinterpret_cast<char*>(&D_002913B0) + 0x23C) = brightness;
    float red = colour.R < 0.0f ? 0.0f : (colour.R > 1.0f ? 1.0f : colour.R);
    gain[0] = static_cast<unsigned int>(red * 128.0f);
    float green = colour.G < 0.0f ? 0.0f : (colour.G > 1.0f ? 1.0f : colour.G);
    gain[1] = static_cast<unsigned int>(green * 128.0f);
    float blue = colour.B < 0.0f ? 0.0f : (colour.B > 1.0f ? 1.0f : colour.B);
    gain[2] = static_cast<unsigned int>(blue * 128.0f);
    return result;
}
#endif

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

INCLUDE_ASM("_Unknown/tu_001720C0", __17cFE3DCreditsPopupP11cFE3DScreenPCUsff);
#ifdef SKIP_ASM
// 88.28%: checked against the assembly; the behaviour is the same; the time is stored through the popup, not the
// item, and the stores' order
cFE3DCreditsPopup::cFE3DCreditsPopup(cFE3DScreen* screen, const unsigned short* title, float a, float b)
    : cFE3DPopup(screen, reinterpret_cast<int>(title)), Unknown44("Credits", D_00281410, a, b)
{
    func_00174C68(&Unknown44);
    Unknown10->func_0016EB08(0x170);
    Unknown10->func_0016EAE0(0x165);
    Unknown10->func_0016EB08(0x319);
    Unknown10->func_0016EB08(0x318);
    Unknown10->func_0016EB08(0x362);
    Unknown10->func_0016EB08(0x363);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_17cFE3DCreditsPopup);
#ifdef SKIP_ASM
cFE3DCreditsPopup::~cFE3DCreditsPopup()
{
    Unknown10->func_0016EB08(0x361);
    Unknown10->func_0016EB08(0x360);
    Unknown10->func_0016EB08(0x1AF);
    Unknown10->func_0016EB08(0x1AE);
    Unknown10->func_0016EAE0(0x362);
    Unknown10->func_0016EAE0(0x363);
    Unknown10->func_0016EAE0(0x170);
    Unknown10->func_0016EB08(0x165);
    cFE3DScreen* screen = Unknown10->UnknownB3C->UnknownScreen488;
    Unknown10->UnknownB3C->Unknown4EC = 3;
    screen->UnknownB48 = func_00165B00();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00176AB8);
#ifdef SKIP_ASM
// Puts the screen's entries away for the credits.
extern "C" void func_00176AB8(cFE3DCreditsPopup* popup)
{
    popup->Unknown10->func_0016EAE0(0x361);
    popup->Unknown10->func_0016EAE0(0x360);
    popup->Unknown10->func_0016EAE0(0x1AF);
    popup->Unknown10->func_0016EAE0(0x1AE);
    popup->Unknown10->func_0016EB08(0x362);
    popup->Unknown10->func_0016EB08(0x363);
    popup->Unknown10->func_0016EB08(0x170);
    popup->Unknown10->func_0016EAE0(0x165);
    popup->Unknown10->func_0016CDA0(0);
    popup->Unknown10->func_0016F018(popup->Unknown10->func_0016F348(0), 0);
    cFE3DScreen* screen = popup->Unknown10->UnknownB3C->UnknownScreen488;
    popup->Unknown10->UnknownB3C->Unknown4EC = 3;
    screen->UnknownB48 = func_00165B00();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_001746E0__17cFE3DCreditsPopupi);
#ifdef SKIP_ASM
int cFE3DCreditsPopup::func_001746E0(int buttons)
{
    if (buttons & 0x120) {
        gpBXAudio->PlayFrontEndSelect();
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
#ifdef SKIP_ASM
// Loads the options from the memory card at start-up, without asking.
extern "C" void func_00176BD0()
{
    cPS2MemCard card;
    int state = 0;
    int size = 0;
    char name[0x20];
    MEM_fill(name, 0, sizeof(name));
    gGameData.allocReplayFile();
    for (;;) {
        card.Update();
        switch (state) {
        case 0:
            card.func_00210F40(0);
            state++;
            card.func_00210ED8(0);
            break;
        case 1:
            card.CheckDevice();
            state++;
            break;
        case 2:
            if (!card.IsBusy()) {
                int available = card.IsAvailable(*reinterpret_cast<int*>(reinterpret_cast<char*>(&card) + 0xC));
                state++;
                if (!available) {
                    state = 1;
                }
            }
            break;
        case 3:
            card.GetDir();
            state++;
            break;
        case 4:
            if (!card.IsBusy()) {
                if (card.GetNumFiles() > 0) {
                    card.RequestDeleteSlot(0);
                    state++;
                } else {
                    state = 1;
                }
            }
            break;
        case 5:
            if (!card.IsBusy()) {
                size = card.GetDataSize();
                state++;
                card.GetFileSlotName(0, name);
                card.StartFileSlotRead(0);
            }
            break;
        case 6:
            if (card.IsReadWaiting() == 1) {
                MEM_fill(gGameData.Unknown195C, 0x1010101, 0x177000);
                state++;
                card.ReadData(gGameData.Unknown195C, size);
            }
            break;
        case 7:
            if (card.IsReadWaiting() == 1) {
                card.SetReadClose();
                state++;
            }
            break;
        case 8:
            if (!card.IsBusy()) {
                card.CleanUp();
                gGameData.loadReplayRoster();
                return;
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00170AC8__17cFE3DOptionScreen);
#ifdef SKIP_ASM

int cFE3DOptionScreen::func_00170AC8()
{
    if (UnknownB58 && func_0016F348(reinterpret_cast<tFE3DModule*>(UnknownB50)->Unknown46C) == 0x16F) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setColour__9c2DRenderRC5tARGB);
#ifdef SKIP_ASM
void c2DRender::setColour(const tARGB& colour)
{
    func_00177900(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00176E50__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_00176E50(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00176E70__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_00176E70(cUnknown295E90* graphics, int layer)
{
    D_002913B0.SetDrawLayer(layer);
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
#ifdef SKIP_ASM
// 92.88%: checked against the assembly; the behaviour is the same; the order of the prologue
// Goes back to the view before (a copy of tu_0012F290's PopViewport).
extern "C" void func_00176E90(cUnknown295E90* graphics)
{
    graphics->View--;
    cUnknown295E90::tView& view = graphics->Views[graphics->View];
    graphics->SetViewportWindow(view.X, view.Y, view.W, view.H);
    if (view.Unknown00 == 0) {
        func_00131958(graphics, view.Unknown1C, view.Unknown14, view.Unknown18);
    } else {
        float left = view.Unknown20;
        float top = view.Unknown24;
        float right = view.Unknown28;
        float bottom = view.Unknown2C;
        float zNear = view.Unknown14;
        float zFar = view.Unknown18;
        cUnknown295E90::tView& current = graphics->Views[graphics->View];
        current.Unknown00 = 1;
        current.Unknown20 = left;
        current.Unknown24 = top;
        current.Unknown28 = right;
        current.Unknown2C = bottom;
        current.Unknown14 = zNear;
        current.Unknown18 = zFar;
        D_002913B0.SetViewportOrthographic(current.X, current.Y, current.W, current.H, current.Unknown14, current.Unknown18,
                                 current.Unknown20, current.Unknown24, current.Unknown28, current.Unknown2C);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00176FA0__14cUnknown295E90fff);
#ifdef SKIP_ASM
void cUnknown295E90::func_00176FA0(float fov, float zNear, float zFar)
{
    tView& view = Views[View];
    view.Unknown00 = 0;
    view.Unknown14 = zNear;
    view.Unknown18 = zFar;
    view.Unknown1C = fov;
    D_002913B0.SetViewportPerspective(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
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
    D_002913B0.SetViewportWindow(x, y, w, h);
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
// The inline constructor above.
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __15cFE3DListWidgetPCcT1ff);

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
// The inline constructor above.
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
// The inline constructor above.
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
// The inline constructor above.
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
#ifdef SKIP_ASM
// This unit's copy of cFE3DListBase's destructor, under another name as there is already one.
extern char cFE3DListBaseVtable[] asm("_vt$13cFE3DListBase");
extern "C" void func_00177870(cFE3DListBase* list, int flags)
{
    *reinterpret_cast<char**>(reinterpret_cast<char*>(list) + 4) = cFE3DListBaseVtable;
    if (flags & 1) {
        ::operator delete(list);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177898__FPv);
#ifdef SKIP_ASM
void func_00177898(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// The mode screen's objects, ending with -1.
int D_002810E8[11] = { 414, 834, 779, 778, -1, 415, 833, 777, 776, -1, -1 };

tFE3DChoice D_00281118[2] = { { 2, 414 }, { 4, 415 } };

int D_00281128[7] = { -3, 414, -999, -3, 415, -999, -999 };

int D_00281148[9] = { -3, 414, 282, -999, -3, 415, 283, -999, -999 };

// The option screen's objects.
int D_00281170[16] = { 364, 826, -1, 365, 846, -1, 366, 828, -1, 256, 775, -1, 367, 830, -1, -1 };

int D_002811B0[138] = {
    -2, 224, 192, -3, 364, -11, 0, 381, -999, -3, 364, -11, 1, 382, -999, -3, 364, -11, 2, 383, -999, -3, 364, -11,
    3, 384, -999, -3, 364, -11, 4, 385, -999, -3, 364, 372, -999, -3, 365, -11, 0, 386, -999, -3, 365, -11, 1, 386,
    -999, -3, 365, -11, 2, 373, -999, -3, 365, -11, 3, 373, -999, -3, 365, 373, -999, -3, 366, -11, 0, 387, -999,
    -3, 366, -11, 1, 388, -999, -3, 366, -11, 2, 391, -999, -3, 366, -11, 3, 390, -999, -3, 366, -11, 4, 392, -999,
    -3, 366, -11, 5, 393, -999, -3, 366, 374, -999, -3, 256, -11, 0, 375, -999, -3, 256, -11, 1, 376, -999, -3,
    256, -11, 2, 377, -999, -3, 256, -11, 3, -999, -3, 256, 394, -999, -3, 367, 378, -999, -999, 0,
};

// The names of the sound presets.
int kSoundPresetNames[6] = {
    reinterpret_cast<int>("Tasty Mix"), reinterpret_cast<int>("No Speech"), reinterpret_cast<int>("No Music"),
    reinterpret_cast<int>("SFX Only"), reinterpret_cast<int>("Music Only"), reinterpret_cast<int>("No Sound"),
};

// The choices of the most boarders in a race.
int D_002813F0[7] = {
    0, 0, reinterpret_cast<int>("2"), reinterpret_cast<int>("3"), reinterpret_cast<int>("4"),
    reinterpret_cast<int>("5"), reinterpret_cast<int>("6"),
};
#endif

#ifdef SKIP_ASM
// The unit's small variables.
const char* D_002C4990[2] = {"(Default)", "(Pro)"};
#endif
