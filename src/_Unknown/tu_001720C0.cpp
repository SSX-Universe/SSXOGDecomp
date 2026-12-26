// The mode screen and the options screen with its popups ("AudioPopup", "ControllerPopup", "GamePopup",
// "CreditsPopup") and menu items. SSX Tricky's fe3dstates_title and fe3dstates_options by role; different widget
// classes.
#include "common.h"
#ifdef SKIP_ASM
#include "realmem.h"
#include "bxassert.h"
#include "fe/fe3dscreen.h"
#include "fe/fe3dmodule.h"
#include "render/unknown295e90.h"
#include "render/unknown337fe8.h"
#include "sound/bxaudio.h"
int getSelectedIndex(cFE3DWidget* item);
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
void drawTextAligned(cFont* font, float scale, int x, int y, const char* text, int align);
void drawWideTextAligned(cFont* font, float scale, int x, int y, const unsigned short* text, int align);
#include "input/padcache.h"
#include "render/ps2graphicsman.h"
#include "util/bxps2memcard.h"
#include "stdio.h"
#include "string.h"
extern cPadCache gPadCache;
extern const int D_002B0BA0[][18];
class cUnknownTextTable;
const unsigned short* LOCALE_getstr(cUnknownTextTable* table, int id);
#define TEXT(id) LOCALE_getstr(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), id)
bool isInTweenWindow(float x, float length, float rate);
void getTweenTime(float* value, float* period);
void restoreTweenTime(float value, float period);
void shiftTweenTime(float delta, float period);
float tweenFloat(float from, float to);
extern "C" {
void drawColourRect(void* self, int x, int y, int w, int h, const tARGB& colour);
void drawShadowedText(void* widget, int x, int y, const tARGB& colour, const char* text, int align, float scale);
void drawShadowedWideText(void* widget, int x, int y, const tARGB& colour, const unsigned short* text, int align,
                   float scale);
void drawWhiteShadowedWideText(void* widget, int x, int y, const unsigned short* text, int align, float scale);
}
inline cFE3DNumberWidget::cFE3DNumberWidget(const char* label, int* value, int count, const char* const* names)
    : cFE3DWidget(label)
{
    Unknown28 = *value;
    Unknown2C = value;
    Unknown30 = count;
    Names = names;
}
inline cFE3DToggleWidget::cFE3DToggleWidget(const char* label, int* value, const char* onLabel, const char* offLabel)
    : cFE3DWidget(label)
{
    Unknown28 = *value;
    Unknown2C = value;
    OnLabel = onLabel;
    OffLabel = offLabel;
}
inline cFE3DListWidget::cFE3DListWidget(const char* label, const char* text, float a, float b)
    : cFE3DWidget(label)
{
    cFE3DListBase* list = this;
    list->Unknown0 = D_002852F8.Unknown6DC / 60.0f;
    Unknown38 = text;
    Unknown30 = 0;
    Unknown3C = a;
    Unknown40 = b;
    countLines();
}
// The popup and item setters, in line (retail has copies of them further down).
static inline void setSounds(cFE3DWidget* item, int value)
{
    item->Unknown1C = static_cast<tBool>(value);
}
static inline void setFixed(cFE3DWidget* item, int value)
{
    item->Unknown10 = static_cast<tBool>(value);
}
static inline void setStays(cFE3DWidget* item, int value)
{
    item->Unknown18 = static_cast<tBool>(value);
}
static inline void setFont(cFE3DPopup* popup, cFont* font)
{
    popup->Font = font;
}
static inline void setTitleY(cFE3DPopup* popup, int y)
{
    popup->Unknown28 = y;
}
static inline void setBox(cFE3DPopup* popup, int x, int y, int w, int h)
{
    popup->Unknown30 = x;
    popup->Unknown34 = y;
    popup->BoxWidth = w;
    popup->Unknown3C = h;
}
extern const char* D_002C4990[2];
extern char D_002C4930[]; // an empty string
extern const char* kSoundPresetNames[];
extern const char* D_002813F0[];
extern char gCreditsText[];
extern int D_0027BC00[];
int isMemoryCardOverlayLoaded(const int* object);
extern "C" int checkCheatCodes(int* out);
void toggleCheat(int arg);
float getTweenValue();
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

INCLUDE_ASM("_Unknown/tu_001720C0", addScreenEntries__15cFE3DModeScreen);
#ifdef SKIP_ASM
void cFE3DModeScreen::addScreenEntries()
{
    addScreenObjects(1, 6);
    addObject(0x1A1, 8);
    addObject(0x1A0, 8);
    setEntries(D_002810E8, 0, -1);
    setHelpLists(D_00281128, D_00281148);
    addHiddenObject(0x19B, 0xC);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", process__15cFE3DModeScreen);
#ifdef SKIP_ASM
int cFE3DModeScreen::process()
{
    cFE3DScreen::process();
    int input = inputMenu(-1);
    if (input & 0x880) {
        gpBXAudio->PlayFrontEndSelect();
        for (unsigned int i = 0; i < 2; i++) {
            if (getCursorId(0) == D_00281118[i].Id) {
                sayEntry(UnknownB50->Unknown46C);
                int mode;
                int flag;
                switch (getCursorId(0)) {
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
                tFE3DModule* module = UnknownB50;
                gGameData.Roster.Mode = static_cast<tGameMode>(mode);
                gGameData.Unknown166C = flag;
                gGameData.Roster.Unknown28C = 0;
                int screen;
                int value;
                module->getNextScreen(&screen, &value);
                changeScreen(screen, -1);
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
        changeScreen(7, -1);
        UnknownB50->Unknown4F4 = 1;
        return 4;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", deactivate__15cFE3DModeScreen);
#ifdef SKIP_ASM
void cFE3DModeScreen::deactivate()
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
    UnknownB58 = kFalse;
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

INCLUDE_ASM("_Unknown/tu_001720C0", addScreenEntries__17cFE3DOptionScreen);
#ifdef SKIP_ASM
void cFE3DOptionScreen::addScreenEntries()
{
    addScreenObjects(1, 0x1F);
    setEntries(D_00281170, 0, -1);
    setHelpLists(0, D_002811B0);
    addObject(0x170, 8);
    addHiddenObject(0x164, 8);
    addHiddenObject(0x165, 8);
    addHiddenObject(0x16B, 4);
    addHiddenObject(0x16A, 4);
    addHiddenObject(0x34C, 4);
    addHiddenObject(0x34D, 4);
    addHiddenObject(0x361, 7);
    addHiddenObject(0x360, 7);
    addHiddenObject(0x1AF, 7);
    addHiddenObject(0x1AE, 7);
    openOptionPopup();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", openOptionPopup__17cFE3DOptionScreen);
#ifdef SKIP_ASM
void cFE3DOptionScreen::openOptionPopup()
{
    switch (getCursorId(0)) {
    case 0x16C: {
        cFE3DAudioPopup* popup = new ("AudioPopup", 0x10) cFE3DAudioPopup(this, "Audio Options");
        UnknownB60 = popup;
        setFont(popup, &UnknownB50->Unknown434);
        setBox(popup, -0x96, -0x5A, 0x12C, 0xC8);
        setTitleY(popup, -0x46);
        break;
    }
    case 0x16D: {
        cFE3DControllerPopup* popup = new ("ControllerPopup", 0x10) cFE3DControllerPopup(this, D_002C4930);
        UnknownB60 = popup;
        setFont(popup, &UnknownB50->Unknown400);
        setBox(popup, -0x96, -0x5A, 0x12C, 0xC8);
        setTitleY(popup, -0x46);
        break;
    }
    case 0x16E: {
        cFE3DGamePopup* popup = new ("GamePopup", 0x10) cFE3DGamePopup(this, D_002C4930);
        UnknownB60 = popup;
        setFont(popup, &UnknownB50->Unknown434);
        setBox(popup, -0x96, -0x5A, 0x12C, 0xC8);
        setTitleY(popup, -0x46);
        break;
    }
    case 0x100: {
        cFE3DSavePopup* popup = new ("GamePopup", 0x10) cFE3DSavePopup(UnknownB50, this, D_002C4930, &UnknownB54);
        UnknownB60 = popup;
        setFont(popup, &UnknownB50->Unknown434);
        setBox(popup, -0x96, -0x5A, 0x12C, 0xC8);
        popup->Unknown24 = -0x42;
        setTitleY(popup, -0x36);
        break;
    }
    case 0x16F: {
        cFE3DCreditsPopup* popup = new ("CreditsPopup", 0x10) cFE3DCreditsPopup(this, D_002C4930, -160.0f, 160.0f);
        UnknownB60 = popup;
        setFont(popup, &UnknownB50->Unknown434);
        setBox(popup, -0x140, -0xA0, 0x140, 0x140);
        popup->Unknown24 = -0x23;
        break;
    }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", showMenuCursor__17cFE3DOptionScreen);
#ifdef SKIP_ASM
void cFE3DOptionScreen::showMenuCursor()
{
    highlightEntry(getCursorId(0), 0);
    showObject(0x319);
    showObject(0x318);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", process__17cFE3DOptionScreen);
#ifdef SKIP_ASM
int cFE3DOptionScreen::process()
{
    cFE3DScreen::process();
    int arg;
    if (checkCheatCodes(&arg)) {
        toggleCheat(arg);
        return 0;
    }
    if (UnknownB58) {
        int buttons = getInput(-1);
        if (UnknownB60) {
            switch (UnknownB60->input(buttons)) {
            case 4:
                delete UnknownB60;
                UnknownB60 = 0;
                if (UnknownB54) {
                    releasePulse();
                    showEntries(0);
                    UnknownB50->requestExit();
                    changeScreen(0, -1);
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
                UnknownB58 = kFalse;
                showMenuCursor();
                releasePulse();
                showEntries(0);
                switch (getCursorId(UnknownB50->Unknown46C)) {
                case 0x100:
                case 0x16C:
                case 0x16E:
                    goto open;
                case 0x16D:
                    UnknownB50->Unknown4EC = 3;
                    UnknownB50->UnknownScreen488->restartTween();
                open:
                    openOptionPopup();
                    break;
                }
            }
        }
        return 0;
    }
    int buttons = inputMenu(-1);
    if (buttons & 0x18000C) {
        if (UnknownB60) {
            delete UnknownB60;
            UnknownB60 = 0;
        }
        switch (getCursorId(UnknownB50->Unknown46C)) {
        case 0x100:
        case 0x16C:
        case 0x16D:
        case 0x16E:
            openOptionPopup();
            break;
        default:
            break;
        }
    }
    if (buttons & 0x880) {
        gpBXAudio->PlayFrontEndSelect();
        tFE3DModule* module = UnknownB50;
        UnknownB58 = kTrue;
        switch (getCursorId(module->Unknown46C)) {
        case 0x100:
        case 0x16C:
        case 0x16E:
            holdPulseHigh();
            break;
        case 0x16D: {
            UnknownB60->open();
            UnknownB50->Unknown4EC = 3;
            UnknownB50->UnknownScreen488->restartTween();
            break;
        }
        case 0x16F:
            openOptionPopup();
            UnknownB60->open();
            break;
        default:
            holdPulseHigh();
            hideEntries(0);
            openOptionPopup();
            unhighlightEntry(getCursorId(0), 0);
            break;
        }
        sayEntry(UnknownB50->Unknown46C);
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

INCLUDE_ASM("_Unknown/tu_001720C0", update__17cFE3DOptionScreen);
#ifdef SKIP_ASM
void cFE3DOptionScreen::update()
{
    cFE3DScreen::update();
    if (UnknownB60) {
        UnknownB60->update();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", draw__17cFE3DOptionScreenP5cFont);
#ifdef SKIP_ASM
void cFE3DOptionScreen::draw(cFont* font)
{
    cFE3DScreen::draw(font);
    if (UnknownB60) {
        UnknownB60->draw(font);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", getPopupChoice__17cFE3DOptionScreen);
#ifdef SKIP_ASM
int cFE3DOptionScreen::getPopupChoice()
{
    if (UnknownB60) {
        return UnknownB60->getSelectedItem();
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", getHelpChoice__17cFE3DOptionScreen);
#ifdef SKIP_ASM
int cFE3DOptionScreen::getHelpChoice()
{
    if (UnknownB58 && UnknownB60) {
        return UnknownB60->getSelectedItem();
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", drawText__11cFE3DWidgetP5cFontfiiPCci);
#ifdef SKIP_ASM
void cFE3DWidget::drawText(cFont* font, float scale, int x, int y, const char* text, int align)
{
    tARGB colour(1.0f, 1.0f, 1.0f, 1.0f);
    drawText(font, scale, x, y, colour, text, align);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", drawText__11cFE3DWidgetP5cFontfiiRC5tARGBPCci);
#ifdef SKIP_ASM
void cFE3DWidget::drawText(cFont* font, float scale, int x, int y, const tARGB& colour, const char* text, int align)
{
    ASSERT(font);
    D_00295E90.SetDrawLayer(0xC);
    gShapeRenderer.setColour(colour.A, 0.0f, 0.0f, 0.0f);
    drawTextAligned(font, scale, x + 2, y + 2, text, align);
    gShapeRenderer.setColour(colour);
    drawTextAligned(font, scale, x, y, text, align);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", drawWideText__11cFE3DWidgetP5cFontfiiPCUsi);
#ifdef SKIP_ASM
void cFE3DWidget::drawWideText(cFont* font, float scale, int x, int y, const unsigned short* text, int align)
{
    tARGB colour(1.0f, 1.0f, 1.0f, 1.0f);
    drawWideText(font, scale, x, y, colour, text, align);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", drawWideText__11cFE3DWidgetP5cFontfiiRC5tARGBPCUsi);
#ifdef SKIP_ASM
void cFE3DWidget::drawWideText(cFont* font, float scale, int x, int y, const tARGB& colour,
    const unsigned short* text, int align)
{
    ASSERT(font);
    D_00295E90.SetDrawLayer(0xC);
    gShapeRenderer.setColour(colour.A, 0.0f, 0.0f, 0.0f);
    drawWideTextAligned(font, scale, x + 2, y + 2, text, align);
    gShapeRenderer.setColour(colour);
    drawWideTextAligned(font, scale, x, y, text, align);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", drawColourRect);
#ifdef SKIP_ASM
// Fills a rectangle in the colour given.
extern "C" void drawColourRect(void* self, int x, int y, int w, int h, const tARGB& colour)
{
    D_00295E90.SetDrawLayer(0xC);
    D_00295E90.SetBlendMode(3);
    D_00295E90.BoarderRenderSetTexture(-1, 1);
    gShapeRenderer.setColour(colour);
    gShapeRenderer.drawRect(x, y, w, h);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", selectItem__11cFE3DWidgeti);
#ifdef SKIP_ASM
void cFE3DWidget::selectItem(int index)
{
    cFE3DWidget* item = this;
// A goto and not a do loop: GCC aligns the top of a loop statement with a nop retail does not have.
next:
    if (item->Unknown8) {
        item->UnknownC = static_cast<tBool>(static_cast<int>(index == 0));
        index--;
    }
    item = item->Unknown20;
    if (item) {
        goto next;
    }
    ASSERT(index >= 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", getSelectedIndex__FP11cFE3DWidget);
#ifdef SKIP_ASM
int getSelectedIndex(cFE3DWidget* item)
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

INCLUDE_ASM("_Unknown/tu_001720C0", input__11cFE3DWidgeti);
#ifdef SKIP_ASM
void cFE3DWidget::input(int buttons)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", drawSelectionBar__11cFE3DWidgetiiii);
#ifdef SKIP_ASM
void cFE3DWidget::drawSelectionBar(int x, int y, int width, int height)
{
    for (int i = 0; i <= height; i++) {
        gShapeRenderer.setColour(i / static_cast<float>(height) * 0.35f + 0.35f, 40.0f / 255.0f, 75.0f / 255.0f,
                             200.0f / 255.0f);
        gShapeRenderer.drawRect(x, y + i, width, 1.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", draw__11cFE3DWidgetP5cFontiif);
#ifdef SKIP_ASM
void cFE3DWidget::draw(cFont* font, int x, int y, float scale)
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
        drawText(font, scale, x - 5, y, colour, Unknown0, Unknown18);
    } else {
        drawWideText(font, scale, x - 5, y, colour, WideLabel, Unknown18);
    }
    if (UnknownC && Font) {
        D_00295E90.SetDrawLayer(0xB);
        D_00295E90.BoarderRenderSetTexture(-1, 1);
        D_00295E90.SetBlendMode(3);
        drawSelectionBar(x - 100, y - 1, 200, 19);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", input__17cFE3DToggleWidgeti);
#ifdef SKIP_ASM
void cFE3DToggleWidget::input(int buttons)
{
    if (Unknown2C && (buttons & 0x18000C)) {
        *Unknown2C = !*Unknown2C;
        gpBXAudio->PlayValueChange();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", draw__17cFE3DToggleWidgetP5cFontiif);
#ifdef SKIP_ASM
void cFE3DToggleWidget::draw(cFont* font, int x, int y, float scale)
{
    cFE3DWidget::draw(font, x, y, scale);
    if (Unknown2C) {
        char left[] = "<";
        char right[] = ">";
        int leftWidth = static_cast<int>(font->textExtent(left, 0, 1.0f) * 0.8f);
        int width;
        if (*Unknown2C) {
            width = static_cast<int>(font->textExtent(OnLabel, 0, 1.0f) * 0.8f);
        } else {
            width = static_cast<int>(font->textExtent(OffLabel, 0, 1.0f) * 0.8f);
        }
        int textX = x + leftWidth;
        if (*Unknown2C) {
            drawText(font, scale, textX, y, OnLabel, 0);
        } else {
            drawText(font, scale, textX, y, OffLabel, 0);
        }
        textX += width;
        if (UnknownC) {
            drawText(font, scale, x, y + 1, tARGB(1.0f, 0.75f, 0.75f, 1.0f), left, 0);
            drawText(font, scale, textX, y + 1, tARGB(1.0f, 0.75f, 0.75f, 1.0f), right, 0);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", draw__15cFE3DTextWidgetP5cFontiif);
#ifdef SKIP_ASM
void cFE3DTextWidget::draw(cFont* font, int x, int y, float scale)
{
    cFont* valueFont = ValueFont ? ValueFont : font;
    cFont* extentFont = ExtentFont ? ExtentFont : font;
    int drop = static_cast<int>(scale * 0.5f * (font->MaxCharHeight - valueFont->MaxCharHeight));
    cFE3DWidget::draw(font, x, y, scale);
    if (Text) {
        drawText(valueFont, scale, static_cast<int>(x + extentFont->textExtent("<", 0, 1.0f) * scale), y + drop,
            Text, 0);
    }
    if (WideText) {
        drawWideText(valueFont, scale, static_cast<int>(x + extentFont->textExtent("<", 0, 1.0f) * scale), y + drop,
            WideText, 0);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __17cFE3DSliderWidgetPCcPfiii);
#ifdef SKIP_ASM
cFE3DSliderWidget::cFE3DSliderWidget(const char* label, float* value, int a, int b, int c)
    : cFE3DWidget(label)
{
    if (value) {
        InitialValue = *value;
    } else {
        InitialValue = 0.0f;
    }
    Unknown3C = 1.0f;
    Unknown40 = 1.0f;
    Unknown44 = 3.0f;
    Unknown48[0].set(1.0f, 37.0f / 255.0f, 66.0f / 255.0f, 145.0f / 255.0f);
    Unknown48[1].set(1.0f, 90.0f / 255.0f, 118.0f / 255.0f, 206.0f / 255.0f);
    Unknown48[2].set(0.66f, 122.0f / 255.0f, 148.0f / 255.0f, 196.0f / 255.0f);
    Value = value;
    Unknown34 = a;
    Unknown38 = b;
    Unknown48[3].set(0.66f, 176.0f / 255.0f, 210.0f / 255.0f, 1.0f);
    Unknown88 = c;
    Base = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", input__17cFE3DSliderWidgeti);
#ifdef SKIP_ASM
void cFE3DSliderWidget::input(int buttons)
{
    if (Value) {
        float* value = Value;
        if (buttons & 0x100008) {
            if (*value == 0.0f) {
                gpBXAudio->PlayValueLimit();
            } else if (Unknown1C) {
                gpBXAudio->PlayValueChange();
            }
            *Value -= 1.0f / 11.0f;
            if (*Value <= 0.0f) {
                *Value = 0.0f;
            }
        }
        if (buttons & 0x80004) {
            if (*Value == 1.0f) {
                gpBXAudio->PlayValueLimit();
            } else if (Unknown1C) {
                gpBXAudio->PlayValueChange();
            }
            *Value += 1.0f / 11.0f;
            if (*Value >= 1.0f) {
                *Value = 1.0f;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setColours__17cFE3DSliderWidgetPC11tFE3DColourT1T1T1);
#ifdef SKIP_ASM
void cFE3DSliderWidget::setColours(const tFE3DColour* a, const tFE3DColour* b, const tFE3DColour* c,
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

INCLUDE_ASM("_Unknown/tu_001720C0", draw__17cFE3DSliderWidgetP5cFontiif);
#ifdef SKIP_ASM
// Draws the slider: its arrows, the value as text where asked for, and the bar with its ends, steps and two fills.
void cFE3DSliderWidget::draw(cFont* font, int x, int y, float scale)
{
    float tall = 11.0f;
    float height = Unknown44 * 30.0f;
    float width = height * Unknown40 / Unknown3C;
    cFE3DWidget::draw(font, x, y, scale);
    char left[2] = "<";
    char right[2] = ">";
    int leftWidth = static_cast<int>(font->textExtent(left, 0, 1.0f) * 0.8f);
    int rightWidth = static_cast<int>(font->textExtent(right, 0, 1.0f) * 0.8f);
    if (UnknownC) {
        int span = static_cast<int>(width) + leftWidth;
        int start = x + 0xC;
        int after = start + span;
        drawText(font, scale, x, y + 1, tARGB(1.0f, 0.75f, 0.75f, 1.0f), left, 0);
        drawText(font, scale, after, y + 1, tARGB(1.0f, 0.75f, 0.75f, 1.0f), right, 0);
    }
    if (Unknown88) {
        int span = static_cast<int>(height) + leftWidth;
        int start = x + 0x12;
        int after = start + span + rightWidth;
        float value = 0.0f;
        if (Base) {
            value = *Base;
        }
        int shown;
        if (Value) {
            shown = static_cast<int>(value + *Value);
        } else {
            shown = static_cast<int>(value + 0.0f);
        }
        char text[0x10];
        sprintf(text, "%d/%d", shown, static_cast<int>(Unknown40));
        drawText(font, scale, after, y + 1, tARGB(1.0f, 0.75f, 0.75f, 1.0f), text, 0);
    }
    x += 6 + leftWidth;
    drawColourRect(this, x, y + 1, static_cast<int>(width + 1.0f), static_cast<int>(tall), reinterpret_cast<const tARGB*>(Unknown48)[0]);
    int i;
    for (i = 1; i < 4; i++) {
        int before = x - i;
        float f = i;
        int top = static_cast<int>(static_cast<float>(y + 1) + f);
        int high = static_cast<int>(tall - f * 2.0f);
        drawColourRect(this, before, top, 1, high, reinterpret_cast<const tARGB*>(Unknown48)[0]);
        drawColourRect(this, before, top, 1, high, reinterpret_cast<const tARGB*>(Unknown48)[2]);
        drawColourRect(this, static_cast<int>(static_cast<float>(x + i) + width), top, 1, high, reinterpret_cast<const tARGB*>(Unknown48)[0]);
    }
    float filled = 0.0f;
    int steps = static_cast<int>(width / Unknown44);
    for (i = 0; i < steps; i += 2) {
        drawColourRect(this, static_cast<int>(static_cast<float>(x) + i * Unknown44), y + 1, 1, static_cast<int>(tall), reinterpret_cast<const tARGB*>(Unknown48)[1]);
    }
    if (Base) {
        filled = height * *Base / Unknown3C - 1.0f;
        if (filled < 0.0f) {
            filled = 0.0f;
        }
        drawColourRect(this, x + 1, y + 1, static_cast<int>(filled), static_cast<int>(tall), reinterpret_cast<const tARGB*>(Unknown48)[2]);
    }
    if (Value) {
        float set = height * *Value / Unknown3C;
        if (set < 0.0f) {
            set = 0.0f;
        }
        drawColourRect(this, static_cast<int>(static_cast<float>(x + 1) + filled), y + 1, static_cast<int>(set), static_cast<int>(tall),
                       reinterpret_cast<const tARGB*>(Unknown48)[3]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", input__17cFE3DNumberWidgeti);
#ifdef SKIP_ASM
// Steps the number to the one before or after it that its table allows.
void cFE3DNumberWidget::input(int buttons)
{
    if (Unknown2C) {
        if (Unknown1C && (buttons & 0x18000C)) {
            gpBXAudio->PlayValueChange();
        }
        const char* const* allowed = Names;
        do {
            if ((buttons & 0x100008) && --*Unknown2C < 0) {
                *Unknown2C = Unknown30 - 1;
            }
            if ((buttons & 0x80004) && ++*Unknown2C >= Unknown30) {
                *Unknown2C = 0;
            }
        } while (!allowed[*Unknown2C]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", draw__17cFE3DNumberWidgetP5cFontiif);
#ifdef SKIP_ASM
void cFE3DNumberWidget::draw(cFont* font, int x, int y, float scale)
{
    cFE3DWidget::draw(font, x, y, scale);
    if (Unknown2C) {
        char left[] = "<";
        char right[] = ">";
        int leftWidth = static_cast<int>(font->textExtent(left, 0, 1.0f) * scale);
        int width = static_cast<int>(
            font->textExtent(Names[*Unknown2C], 0, 1.0f) * scale);
        int textX = x + leftWidth;
        drawText(font, scale, textX, y, Names[*Unknown2C], 0);
        textX += width;
        if (UnknownC && Names[*Unknown2C][0]) {
            drawText(font, scale, x, y + 1, tARGB(1.0f, 0.75f, 0.75f, 1.0f), left, 0);
            drawText(font, scale, textX, y + 1, tARGB(1.0f, 0.75f, 0.75f, 1.0f), right, 0);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", countLines__15cFE3DListWidget);
#ifdef SKIP_ASM
void cFE3DListWidget::countLines()
{
    Unknown30 = 0;
    for (int i = 0; Unknown38[i]; i++) {
        if (Unknown38[i] == '\n') {
            Unknown30++;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", input__15cFE3DListWidgeti);
#ifdef SKIP_ASM
void cFE3DListWidget::input(int buttons)
{
    cFE3DWidget::input(buttons);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", draw__15cFE3DListWidgetP5cFontiif);
#ifdef SKIP_ASM
// Draws the list's text scrolling upwards, faded at its top and bottom; a '~' highlights its line.
void cFE3DListWidget::draw(cFont* font, int x, int y, float scale)
{
    reinterpret_cast<cFE3DScreen*>(static_cast<cFE3DListBase*>(this))->setTweenClock(D_002852F8.Unknown6DC / 60.0f);
    if (isInTweenWindow(0.0f, Unknown30 / 3.0f, 0.0f)) {
        float value;
        float period;
        getTweenTime(&value, &period);
        shiftTweenTime(0.0f, Unknown30 / 3.0f);
        int i = 0;
        float red = 1.0f;
        float green = 1.0f;
        float blue = 1.0f;
        char line[0x400];
        int length = 0;
        do {
            if (Unknown38[i] == 0 || Unknown38[i] == '\n') {
                line[length] = 0;
                float top = y + tweenFloat(Unknown40, static_cast<float>(-(Unknown30 * 15)) + Unknown3C);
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
                    drawText(font, scale, x, static_cast<int>(top), colour, line, 0);
                }
                red = 1.0f;
                green = 1.0f;
                blue = red;
                y += 15;
                length = 0;
            } else if (Unknown38[i] == '~') {
                red = 0.25f;
                green = 1.0f;
                blue = 0.25f;
            } else {
                line[length++] = Unknown38[i];
            }
        } while (Unknown38[i++]);
        restoreTweenTime(value, period);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", getSelectedItem__10cFE3DPopup);
#ifdef SKIP_ASM
int cFE3DPopup::getSelectedItem()
{
    if (UnknownC) {
        return getSelectedIndex(UnknownC);
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", input__10cFE3DPopupi);
#ifdef SKIP_ASM
int cFE3DPopup::input(int buttons)
{
    if (Unknown0 >= 2 && (buttons & 0x60003)) {
        gpBXAudio->PlayListMove();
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
                UnknownC->restore();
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
        UnknownC->selectItem(Unknown1C);
        if (Unknown8) {
            cFE3DWidget* item = UnknownC;
            for (int i = 0; i < Unknown1C; i++) {
                item = item->Unknown20;
            }
            item->input(buttons);
            if (buttons & 0x9A0) {
                gpBXAudio->PlayFrontEndSelect();
                if ((buttons & 0x120) && UnknownC) {
                    UnknownC->restore();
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

INCLUDE_ASM("_Unknown/tu_001720C0", update__10cFE3DPopup);
#ifdef SKIP_ASM
void cFE3DPopup::update()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", draw__10cFE3DPopupP5cFont);
#ifdef SKIP_ASM
void cFE3DPopup::draw(cFont* font)
{
    ASSERT(D_00295E90.mViewportStackIdx < 3);
    cUnknown295E90::tView* view = &D_00295E90.ViewportStack[D_00295E90.mViewportStackIdx];
    view[1] = view[0];
    D_00295E90.mViewportStackIdx++;
    if (Unknown4) {
        for (cFE3DWidget* item = UnknownC; item; item = item->Unknown20) {
            item->purge();
        }
    } else {
        int y = 0;
        for (cFE3DWidget* item = UnknownC; item; item = item->Unknown20) {
            item->draw(font, Unknown24, Unknown28 + y, 0.8f);
            y += Unknown2C;
        }
    }
    PopViewport(&D_00295E90);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", drawWhiteShadowedText);
#ifdef SKIP_ASM
// drawShadowedText with white.
extern "C" void drawShadowedText(void* widget, int x, int y, const tARGB& colour, const char* text, int align, float scale);
extern "C" void drawWhiteShadowedText(void* self, int x, int y, const char* text, int align, float scale)
{
    float colour[4];
    colour[0] = 1.0f;
    colour[1] = 1.0f;
    colour[2] = 1.0f;
    colour[3] = 1.0f;
    drawShadowedText(self, x, y, *reinterpret_cast<const tARGB*>(colour), text, align, scale);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", drawShadowedText);
#ifdef SKIP_ASM
// Draws the text with a black shadow two pixels down and to the right.
extern "C" void drawShadowedText(void* widget, int x, int y, const tARGB& colour, const char* text, int align,
                              float scale)
{
    D_00295E90.SetDrawLayer(0xC);
    gShapeRenderer.setColour(colour.A, 0.0f, 0.0f, 0.0f);
    cFont* font = static_cast<cFE3DWidget*>(widget)->Font;
    drawTextAligned(font, scale, x + 2, y + 2, text, align);
    gShapeRenderer.setColour(colour);
    drawTextAligned(static_cast<cFE3DWidget*>(widget)->Font, scale, x, y, text, align);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", drawShadowedWideText);
#ifdef SKIP_ASM
// Draws the text with a black shadow two pixels down and to the right.
extern "C" void drawShadowedWideText(void* widget, int x, int y, const tARGB& colour, const unsigned short* text, int align,
                              float scale)
{
    D_00295E90.SetDrawLayer(0xC);
    gShapeRenderer.setColour(colour.A, 0.0f, 0.0f, 0.0f);
    cFont* font = static_cast<cFE3DWidget*>(widget)->Font;
    drawWideTextAligned(font, scale, x + 2, y + 2, text, align);
    gShapeRenderer.setColour(colour);
    drawWideTextAligned(static_cast<cFE3DWidget*>(widget)->Font, scale, x, y, text, align);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", drawWhiteShadowedWideText);
#ifdef SKIP_ASM
// drawShadowedWideText with white.
extern "C" void drawShadowedWideText(void* widget, int x, int y, const tARGB& colour, const unsigned short* text, int align, float scale);
extern "C" void drawWhiteShadowedWideText(void* self, int x, int y, const unsigned short* text, int align, float scale)
{
    float colour[4];
    colour[0] = 1.0f;
    colour[1] = 1.0f;
    colour[2] = 1.0f;
    colour[3] = 1.0f;
    drawShadowedWideText(self, x, y, *reinterpret_cast<const tARGB*>(colour), text, align, scale);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00174C60__Fv);
#ifdef SKIP_ASM
void func_00174C60()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", addItem__10cFE3DPopupP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DPopup::addItem(cFE3DWidget* item)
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
cFE3DAudioPopup::cFE3DAudioPopup(cFE3DScreen* screen, const char* title)
    : cFE3DPopup(screen, title),
      Unknown44("Speaker", gGameData.getUnknown072C(), "Mono", "Stereo"),
      Unknown7C("Master", &gpBXAudio->Unknown8B6D8, 0, 0, 0),
      Unknown108("Speech", &gpBXAudio->Unknown8B6E0, 0, 0, 0),
      Unknown194("Sound Effects", &gpBXAudio->Unknown8B6E4, 0, 0, 0),
      Unknown220("Music", &gpBXAudio->Unknown8B6DC, 0, 0, 0),
      Unknown2AC("Preset", gpBXAudio->getPresetAddress(), 6, kSoundPresetNames)
{
    setSounds(&Unknown2AC, 0);
    setSounds(&Unknown7C, 0);
    setSounds(&Unknown108, 0);
    setSounds(&Unknown194, 0);
    setSounds(&Unknown220, 0);
    addItem(&Unknown2AC);
    addItem(&Unknown7C);
    addItem(&Unknown108);
    addItem(&Unknown194);
    addItem(&Unknown220);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_15cFE3DAudioPopup);
#ifdef SKIP_ASM
cFE3DAudioPopup::~cFE3DAudioPopup()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", input__15cFE3DAudioPopupi);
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
// The sound popup's input: says the new setting's level and applies it.
int cFE3DAudioPopup::input(int buttons)
{
    int item = Unknown1C;
    float volume = gpBXAudio->GetCurrSetVolume(item);
    int result = cFE3DPopup::input(buttons);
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

INCLUDE_ASM("_Unknown/tu_001720C0", update__15cFE3DAudioPopup);
#ifdef SKIP_ASM
void cFE3DAudioPopup::update()
{
    cFE3DPopup::update();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", draw__15cFE3DAudioPopupP5cFont);
#ifdef SKIP_ASM
void cFE3DAudioPopup::draw(cFont* font)
{
    cFE3DPopup::draw(font);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __14cFE3DSavePopupP11tFE3DModuleP11cFE3DScreenPCcPi);
#ifdef SKIP_ASM
cFE3DSavePopup::cFE3DSavePopup(tFE3DModule* module, cFE3DScreen* screen, const char* title, int* loaded)
    : cFE3DPopup(screen, title),
      Unknown4C("Save Game/Options", D_002C4930),
      Unknown84("Load Game/Options", D_002C4930),
      UnknownBC("Load Replay", D_002C4930)
{
    UnknownF4 = 0;
    setFixed(&Unknown4C, 1);
    setStays(&Unknown4C, 0);
    setFixed(&Unknown84, 1);
    setStays(&Unknown84, 0);
    setFixed(&UnknownBC, 1);
    setStays(&UnknownBC, 0);
    addItem(&Unknown4C);
    addItem(&Unknown84);
    addItem(&UnknownBC);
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

INCLUDE_ASM("_Unknown/tu_001720C0", input__14cFE3DSavePopupi);
#ifdef SKIP_ASM
int cFE3DSavePopup::input(int buttons)
{
    if (UnknownF4) {
        UnknownF4->process();
        switch (Unknown1C) {
        case 2:
            if (isMemoryCardOverlayLoaded(reinterpret_cast<const int*>(UnknownF4))) {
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
            Unknown10->resetObjectMatrix(0x35A);
            Unknown10->hideObject(0x35A);
            Unknown10->resetObjectMatrix(0x359);
            Unknown10->resetObjectMatrix(0x358);
            Unknown10->resetObjectMatrix(0x35B);
            Unknown10->showObject(0x35B);
            Unknown10->Unknown14 = 0;
            if (Unknown48 && *Unknown48) {
                return 4;
            }
        }
    } else {
    int result = cFE3DPopup::input(buttons);
    if (buttons & 0x880) {
        switch (Unknown1C) {
        case 0:
            UnknownF4 = new ("FEMCOverlay", 0x10) cFE3DMCOverlay(Unknown44, Unknown10, 1, 1);
            break;
        case 1:
            UnknownF4 = new ("FEMCOverlay", 0x10) cFE3DMCOverlay(Unknown44, Unknown10, 1, 0);
            break;
        case 2:
            if (Unknown10->getInput(1) & 0x880) {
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
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", update__14cFE3DSavePopup);
#ifdef SKIP_ASM
void cFE3DSavePopup::update()
{
    if (UnknownF4) {
        UnknownF4->updateScreen();
    } else {
        cFE3DPopup::update();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", draw__14cFE3DSavePopupP5cFont);
#ifdef SKIP_ASM
void cFE3DSavePopup::draw(cFont* font)
{
    if (UnknownF4) {
        UnknownF4->draw(font);
    } else {
        cFE3DPopup::draw(font);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", getSelectedItem__14cFE3DSavePopup);
#ifdef SKIP_ASM
int cFE3DSavePopup::getSelectedItem()
{
    if (UnknownF4) {
        return 3;
    }
    return Unknown1C;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __20cFE3DControllerPopupP11cFE3DScreenPCc);
#ifdef SKIP_ASM
cFE3DControllerPopup::cFE3DControllerPopup(cFE3DScreen* screen, const char* title)
    : cFE3DPopup(screen, title),
      Unknown44("Vibration 1P", gGameData.getUnknown0730(), "ON", "OFF"),
      Unknown7C("Vibration 2P", gGameData.getUnknown0734(), "ON", "OFF"),
      UnknownB4("Controller 1P", gGameData.getUnknown0744(0), 2, D_002C4990),
      UnknownEC("Controller 2P", gGameData.getUnknown0744(1), 2, D_002C4990)
{
    addItem(&Unknown44);
    addItem(&Unknown7C);
    addItem(&UnknownB4);
    addItem(&UnknownEC);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_20cFE3DControllerPopup);
#ifdef SKIP_ASM
// The items are destroyed after the screen has its own entries back.
cFE3DControllerPopup::~cFE3DControllerPopup()
{
    Unknown10->hideObject(0x16B);
    Unknown10->hideObject(0x16A);
    Unknown10->hideObject(0x34C);
    Unknown10->hideObject(0x34D);
    Unknown10->showEntries(0);
    Unknown10->showObject(0x319);
    Unknown10->showObject(0x318);
    Unknown10->showObject(0x170);
    Unknown10->hideObject(0x164);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", open__20cFE3DControllerPopup);
#ifdef SKIP_ASM
// Puts the screen's entries away and takes the popup's place.
void cFE3DControllerPopup::open()
{
    Unknown24 = -0x8A;
    Unknown28 = -0xC0;
    Unknown10->showObject(0x16B);
    Unknown10->showObject(0x16A);
    Unknown10->showObject(0x34C);
    Unknown10->showObject(0x34D);
    Unknown10->hideEntries(0);
    Unknown10->hideObject(0x319);
    Unknown10->hideObject(0x318);
    Unknown10->unhighlightEntry(Unknown10->getCursorId(0), 0);
    Unknown10->hideObject(0x170);
    Unknown10->showObject(0x164);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", input__20cFE3DControllerPopupi);
#ifdef SKIP_ASM
int cFE3DControllerPopup::input(int buttons)
{
    // Retail holds the first option's address in a register across the calls.
    __typeof__(Unknown44)* option = &Unknown44;
    int first = *option->Unknown2C;
    int second = *Unknown7C.Unknown2C;
    int result = cFE3DPopup::input(buttons);
    gPadCache.GetPad(0)->setMotorsOn(1);
    gPadCache.GetPad(1)->setMotorsOn(1);
    if (!first && *option->Unknown2C) {
        gPadCache.GetPad(0)->setSmallMotor(1, 10);
    }
    if (!second && *Unknown7C.Unknown2C) {
        gPadCache.GetPad(1)->setSmallMotor(1, 10);
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", update__20cFE3DControllerPopup);
#ifdef SKIP_ASM
void cFE3DControllerPopup::update()
{
    cFE3DPopup::update();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", draw__20cFE3DControllerPopupP5cFont);
#ifdef SKIP_ASM
// Draws the controller layout of the selected player: the pad's title and what each button does.
void cFE3DControllerPopup::draw(cFont* font)
{
    BoxWidth = 0;
    cFE3DPopup::draw(font);
    int selected = getSelectedIndex(UnknownC);
    if (selected < 0) {
        return;
    }
    const int* texts = D_002B0BA0[gGameData.Unknown0744[UnknownB4.UnknownC || Unknown44.UnknownC ? 0 : 1]];
    if (selected & 1) {
        tARGB colour;
        colour.A = 1.0f;
        colour.R = 0.8f;
        colour.G = 0.8f;
        colour.B = 1.0f;
        drawShadowedText(this, 10, -207, colour, "Controller 2P", 2, 1.25f);
    } else {
        tARGB colour;
        colour.A = 1.0f;
        colour.R = 0.8f;
        colour.G = 0.8f;
        colour.B = 1.0f;
        drawShadowedText(this, 10, -207, colour, "Controller 1P", 2, 1.25f);
    }
    tARGB colour;
    colour.A = 1.0f;
    colour.R = 0.8f;
    colour.G = 0.8f;
    colour.B = 1.0f;
    drawShadowedWideText(this, 10, -186, colour, TEXT(texts[0]), 2, 1.0f);
    drawWhiteShadowedWideText(this, -120, -50, TEXT(texts[1]), 1, 0.8f);
    drawWhiteShadowedWideText(this, -120, 13, TEXT(texts[2]), 1, 0.8f);
    drawWhiteShadowedWideText(this, 11, -123, TEXT(texts[3]), 1, 0.8f);
    drawWhiteShadowedWideText(this, 28, -153, TEXT(texts[4]), 2, 0.8f);
    drawWhiteShadowedWideText(this, 122, -98, TEXT(texts[5]), 0, 0.8f);
    drawWhiteShadowedWideText(this, 122, -29, TEXT(texts[6]), 0, 0.8f);
    drawWhiteShadowedWideText(this, 122, -12, TEXT(texts[7]), 0, 0.8f);
    drawWhiteShadowedWideText(this, 122, 43, TEXT(texts[8]), 0, 0.8f);
    drawWhiteShadowedWideText(this, -60, -94, TEXT(texts[9]), 2, 0.8f);
    drawWhiteShadowedWideText(this, 113, -71, TEXT(texts[9]), 0, 0.8f);
    drawWhiteShadowedWideText(this, -87, 118, TEXT(texts[10]), 1, 0.8f);
    drawWhiteShadowedWideText(this, -139, 80, TEXT(texts[11]), 1, 0.8f);
    drawWhiteShadowedWideText(this, 90, 118, TEXT(texts[12]), 0, 0.8f);
    if (texts[13] != 0x4AC) {
        drawWhiteShadowedWideText(this, -120, -36, TEXT(texts[13]), 1, 0.8f);
    }
    if (texts[14] != 0x4AC) {
        drawWhiteShadowedWideText(this, -120, 27, TEXT(texts[14]), 1, 0.8f);
    }
    if (texts[15] != 0x4AC) {
        drawWhiteShadowedWideText(this, -87, 132, TEXT(texts[15]), 1, 0.8f);
    }
    if (texts[16] != 0x4AC) {
        drawWhiteShadowedWideText(this, -139, 94, TEXT(texts[16]), 1, 0.8f);
    }
    if (texts[17] != 0x4AC) {
        drawWhiteShadowedWideText(this, 122, -112, TEXT(texts[17]), 0, 0.8f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __14cFE3DGamePopupP11cFE3DScreenPCc);
#ifdef SKIP_ASM
cFE3DGamePopup::cFE3DGamePopup(cFE3DScreen* screen, const char* title)
    : cFE3DPopup(screen, title),
      Unknown44("Speed Units", gGameData.getUnknown0738(), "KM/H", "MPH"),
      Unknown7C("Widescreen", gGameData.getUnknown073C(), "ON", "OFF"),
      UnknownB4("Split Screen", gGameData.getUnknown0740(), "HORIZONTAL",
                "VERTICAL"),
      UnknownEC("Auto Load Options", gGameData.getUnknown075C(), "ON",
                "OFF"),
      Unknown124("Replay Mode", gGameData.getUnknown076C(), "ADVANCED",
                 "NORMAL"),
      Unknown15C("Max Boarders", gGameData.getUnknown0768(), 7, D_002813F0),
      Unknown194("Brightness", gGameData.getUnknown0764(), 0, 0, 0)
{
    addItem(&Unknown44);
    addItem(&Unknown7C);
    addItem(&UnknownEC);
    addItem(&Unknown124);
    addItem(&Unknown15C);
    addItem(&Unknown194);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_14cFE3DGamePopup);
#ifdef SKIP_ASM
cFE3DGamePopup::~cFE3DGamePopup()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", input__14cFE3DGamePopupi);
#ifdef SKIP_ASM
// The game options popup's input: applies the brightness slider. The screen's colour is read before and put back.
int cFE3DGamePopup::input(int buttons)
{
    int result = cFE3DPopup::input(buttons);
    tRGB colour = D_002913B0.GetRGBScale();
    D_002913B0.SetFilterBrightness(*Unknown194.Value + 0.5f);
    D_002913B0.SetRGBScale(colour);
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", update__14cFE3DGamePopup);
#ifdef SKIP_ASM
void cFE3DGamePopup::update()
{
    cFE3DPopup::update();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", draw__14cFE3DGamePopupP5cFont);
#ifdef SKIP_ASM
void cFE3DGamePopup::draw(cFont* font)
{
    BoxWidth = 0;
    cFE3DPopup::draw(font);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __17cFE3DCreditsPopupP11cFE3DScreenPCcff);
#ifdef SKIP_ASM
cFE3DCreditsPopup::cFE3DCreditsPopup(cFE3DScreen* screen, const char* title, float a, float b)
    : cFE3DPopup(screen, title), Unknown44("Credits", gCreditsText, a, b)
{
    addItem(&Unknown44);
    Unknown10->hideObject(0x170);
    Unknown10->showObject(0x165);
    Unknown10->hideObject(0x319);
    Unknown10->hideObject(0x318);
    Unknown10->hideObject(0x362);
    Unknown10->hideObject(0x363);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_17cFE3DCreditsPopup);
#ifdef SKIP_ASM
cFE3DCreditsPopup::~cFE3DCreditsPopup()
{
    Unknown10->hideObject(0x361);
    Unknown10->hideObject(0x360);
    Unknown10->hideObject(0x1AF);
    Unknown10->hideObject(0x1AE);
    Unknown10->showObject(0x362);
    Unknown10->showObject(0x363);
    Unknown10->showObject(0x170);
    Unknown10->hideObject(0x165);
    Unknown10->UnknownB3C->Unknown4EC = 3;
    Unknown10->UnknownB3C->UnknownScreen488->restartTween();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", open__17cFE3DCreditsPopup);
#ifdef SKIP_ASM
// Puts the screen's entries away for the credits.
void cFE3DCreditsPopup::open()
{
    Unknown10->showObject(0x361);
    Unknown10->showObject(0x360);
    Unknown10->showObject(0x1AF);
    Unknown10->showObject(0x1AE);
    Unknown10->hideObject(0x362);
    Unknown10->hideObject(0x363);
    Unknown10->hideObject(0x170);
    Unknown10->showObject(0x165);
    Unknown10->hideEntries(0);
    Unknown10->unhighlightEntry(Unknown10->getCursorId(0), 0);
    Unknown10->UnknownB3C->Unknown4EC = 3;
    Unknown10->UnknownB3C->UnknownScreen488->restartTween();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", input__17cFE3DCreditsPopupi);
#ifdef SKIP_ASM
int cFE3DCreditsPopup::input(int buttons)
{
    if (buttons & 0x120) {
        gpBXAudio->PlayFrontEndSelect();
        return 3;
    }
    if (buttons & 0x880) {
        return 0;
    }
    return cFE3DPopup::input(buttons);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", update__17cFE3DCreditsPopup);
#ifdef SKIP_ASM
void cFE3DCreditsPopup::update()
{
    cFE3DPopup::update();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", draw__17cFE3DCreditsPopupP5cFont);
#ifdef SKIP_ASM
void cFE3DCreditsPopup::draw(cFont* font)
{
    cFE3DPopup::draw(font);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", autoLoadOptions);
#ifdef SKIP_ASM
// Loads the options from the memory card at start-up, without asking.
extern "C" void autoLoadOptions()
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
            card.SetDevice(0);
            state++;
            card.setFileType(0);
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

INCLUDE_ASM("_Unknown/tu_001720C0", isSelectDisabled__17cFE3DOptionScreen);
#ifdef SKIP_ASM

int cFE3DOptionScreen::isSelectDisabled()
{
    if (UnknownB58 && getCursorId(UnknownB50->Unknown46C) == 0x16F) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setColour__9c2DRenderRC5tARGB);
#ifdef SKIP_ASM
void c2DRender::setColour(const tARGB& colour)
{
    setColourValues(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", modeScreenSetTexture__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void modeScreenSetTexture(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", modeScreenSetDrawLayer__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void modeScreenSetDrawLayer(cUnknown295E90* graphics, int layer)
{
    D_002913B0.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", modeScreenSetBlendMode__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void modeScreenSetBlendMode(cUnknown295E90* graphics, int value)
{
    D_002913B0.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", modeScreenPopViewport);
#ifdef SKIP_ASM
// Goes back to the view before (a copy of tu_0012F290's PopViewport).
extern "C" void modeScreenPopViewport(cUnknown295E90* graphics)
{
    ASSERT(graphics);
    ASSERT(graphics->mViewportStackIdx > 0);
    graphics->mViewportStackIdx--;
    cUnknown295E90::tView& view = graphics->ViewportStack[graphics->mViewportStackIdx];
    graphics->SetViewportWindow(view.X, view.Y, view.W, view.H);
    if (view.IsOrthographic == 0) {
        func_00131958(graphics, view.Fov, view.ZNear, view.ZFar);
    } else {
        float left = view.Left;
        float top = view.Top;
        float right = view.Right;
        float bottom = view.Bottom;
        float zNear = view.ZNear;
        float zFar = view.ZFar;
        cUnknown295E90::tView& current = graphics->ViewportStack[graphics->mViewportStackIdx];
        current.IsOrthographic = 1;
        current.Left = left;
        current.Top = top;
        current.Right = right;
        current.Bottom = bottom;
        current.ZNear = zNear;
        current.ZFar = zFar;
        D_002913B0.SetViewportOrthographic(current.X, current.Y, current.W, current.H, current.ZNear, current.ZFar,
                                 current.Left, current.Top, current.Right, current.Bottom);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", ModeScreenSetViewportPerspective__14cUnknown295E90fff);
#ifdef SKIP_ASM
void cUnknown295E90::ModeScreenSetViewportPerspective(float fov, float zNear, float zFar)
{
    tView& view = ViewportStack[mViewportStackIdx];
    view.IsOrthographic = 0;
    view.ZNear = zNear;
    view.ZFar = zFar;
    view.Fov = fov;
    D_002913B0.SetViewportPerspective(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", ModeScreenSetViewportWindow__14cUnknown295E90ffff);
#ifdef SKIP_ASM
void cUnknown295E90::ModeScreenSetViewportWindow(float x, float y, float w, float h)
{
    ViewportStack[mViewportStackIdx].X = x;
    ViewportStack[mViewportStackIdx].Y = y;
    ViewportStack[mViewportStackIdx].W = w;
    ViewportStack[mViewportStackIdx].H = h;
    D_002913B0.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", deactivate__17cFE3DOptionScreen);
#ifdef SKIP_ASM
void cFE3DOptionScreen::deactivate()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177050__10cFE3DPopup);
#ifdef SKIP_ASM
void cFE3DPopup::func_00177050()
{
    Unknown8 = kFalse;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177058__10cFE3DPopup);
#ifdef SKIP_ASM
void cFE3DPopup::func_00177058()
{
    Unknown8 = kTrue;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setBox__10cFE3DPopupiiii);
#ifdef SKIP_ASM
void cFE3DPopup::setBox(int a, int b, int c, int d)
{
    Unknown30 = a;
    Unknown34 = b;
    BoxWidth = c;
    Unknown3C = d;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setItemSpacing__10cFE3DPopupi);
#ifdef SKIP_ASM
void cFE3DPopup::setItemSpacing(int value)
{
    Unknown2C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setItemY__10cFE3DPopupi);
#ifdef SKIP_ASM
void cFE3DPopup::setItemY(int value)
{
    Unknown28 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setItemX__10cFE3DPopupi);
#ifdef SKIP_ASM
void cFE3DPopup::setItemX(int value)
{
    Unknown24 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setFont__10cFE3DPopupP5cFont);
#ifdef SKIP_ASM
void cFE3DPopup::setFont(cFont* font)
{
    Font = font;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", open__10cFE3DPopup);
#ifdef SKIP_ASM
void cFE3DPopup::open()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_10cFE3DPopup);
#ifdef SKIP_ASM
cFE3DPopup::~cFE3DPopup()
{
    Unknown10->closeMessageBox();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __10cFE3DPopupP11cFE3DScreenPCc);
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

INCLUDE_ASM("_Unknown/tu_001720C0", setCount__17cFE3DNumberWidgeti);
#ifdef SKIP_ASM
void cFE3DNumberWidget::setCount(int value)
{
    Unknown30 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", getValue__17cFE3DNumberWidget);
#ifdef SKIP_ASM
int cFE3DNumberWidget::getValue()
{
    return *Unknown2C;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setValue__17cFE3DNumberWidgeti);
#ifdef SKIP_ASM
void cFE3DNumberWidget::setValue(int value)
{
    *Unknown2C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", restore__17cFE3DNumberWidget);
#ifdef SKIP_ASM
void cFE3DNumberWidget::restore()
{
    *Unknown2C = Unknown28;
    if (Unknown20) {
        Unknown20->restore();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __17cFE3DNumberWidgetPCcPiiPCPCc);
#ifdef SKIP_ASM
// The inline constructor above.
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_17cFE3DNumberWidget);

INCLUDE_ASM("_Unknown/tu_001720C0", getValue__17cFE3DSliderWidget);
#ifdef SKIP_ASM
float cFE3DSliderWidget::getValue()
{
    return *Value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setSegmentWidth__17cFE3DSliderWidgetf);
#ifdef SKIP_ASM
void cFE3DSliderWidget::setSegmentWidth(float value)
{
    Unknown44 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setBase__17cFE3DSliderWidgetPf);
#ifdef SKIP_ASM
void cFE3DSliderWidget::setBase(float* base)
{
    Base = base;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setMaximum__17cFE3DSliderWidgetf);
#ifdef SKIP_ASM
void cFE3DSliderWidget::setMaximum(float value)
{
    Unknown40 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setFullScale__17cFE3DSliderWidgetf);
#ifdef SKIP_ASM
void cFE3DSliderWidget::setFullScale(float value)
{
    Unknown3C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", purge__17cFE3DSliderWidget);
#ifdef SKIP_ASM
void cFE3DSliderWidget::purge()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", init__17cFE3DSliderWidget);
#ifdef SKIP_ASM
void cFE3DSliderWidget::init()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", restore__17cFE3DSliderWidget);
#ifdef SKIP_ASM
void cFE3DSliderWidget::restore()
{
    *Value = InitialValue;
    if (Unknown20) {
        Unknown20->restore();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_17cFE3DSliderWidget);
#ifdef SKIP_ASM
cFE3DSliderWidget::~cFE3DSliderWidget()
{
    purge();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setValueFont__15cFE3DTextWidgetP5cFont);
#ifdef SKIP_ASM
void cFE3DTextWidget::setValueFont(cFont* font)
{
    ValueFont = font;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setExtentFont__15cFE3DTextWidgetP5cFont);
#ifdef SKIP_ASM
void cFE3DTextWidget::setExtentFont(cFont* font)
{
    ExtentFont = font;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setWideText__15cFE3DTextWidgetPCUs);
#ifdef SKIP_ASM
void cFE3DTextWidget::setWideText(const unsigned short* text)
{
    WideText = text;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setText__15cFE3DTextWidgetPCc);
#ifdef SKIP_ASM
void cFE3DTextWidget::setText(const char* text)
{
    Text = text;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __15cFE3DTextWidgetPCcPCUs);
#ifdef SKIP_ASM
cFE3DTextWidget::cFE3DTextWidget(const char* label, const unsigned short* wideText)
    : cFE3DWidget(label)
{
    WideText = wideText;
    ExtentFont = 0;
    ValueFont = 0;
    Text = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __15cFE3DTextWidgetPCcT1);
#ifdef SKIP_ASM
// The inline constructor above.
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_15cFE3DTextWidget);

INCLUDE_ASM("_Unknown/tu_001720C0", getValue__17cFE3DToggleWidget);
#ifdef SKIP_ASM
int cFE3DToggleWidget::getValue()
{
    return *Unknown2C;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setValue__17cFE3DToggleWidgeti);
#ifdef SKIP_ASM
void cFE3DToggleWidget::setValue(int value)
{
    *Unknown2C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", restore__17cFE3DToggleWidget);
#ifdef SKIP_ASM
void cFE3DToggleWidget::restore()
{
    *Unknown2C = Unknown28;
    if (Unknown20) {
        Unknown20->restore();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __17cFE3DToggleWidgetPCcPiT1T1);
#ifdef SKIP_ASM
// The inline constructor above.
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_17cFE3DToggleWidget);

INCLUDE_ASM("_Unknown/tu_001720C0", func_00177698__11cFE3DWidgeti);
#ifdef SKIP_ASM
void cFE3DWidget::func_00177698(int value)
{
    Unknown1C = static_cast<tBool>(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", getFont__11cFE3DWidget);
#ifdef SKIP_ASM
cFont* cFE3DWidget::getFont()
{
    return Font;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setFont__11cFE3DWidgetP5cFont);
#ifdef SKIP_ASM
void cFE3DWidget::setFont(cFont* font)
{
    Font = font;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", getHighlightStyle__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::getHighlightStyle()
{
    return Unknown10;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setHighlightStyle__11cFE3DWidgeti);
#ifdef SKIP_ASM
void cFE3DWidget::setHighlightStyle(int value)
{
    Unknown10 = static_cast<tBool>(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", isSelected__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::isSelected()
{
    return UnknownC;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", isSelectable__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::isSelectable()
{
    return Unknown8;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", enableSelect__11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWidget::enableSelect()
{
    Unknown8 = kTrue;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", disableSelect__11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWidget::disableSelect()
{
    Unknown8 = kFalse;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setLabelId__11cFE3DWidgetPCUs);
#ifdef SKIP_ASM
void cFE3DWidget::setLabelId(const unsigned short* label)
{
    Unknown0 = 0;
    WideLabel = label;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setLabel__11cFE3DWidgetPCc);
#ifdef SKIP_ASM
void cFE3DWidget::setLabel(const char* value)
{
    Unknown0 = value;
    WideLabel = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", setAlign__11cFE3DWidgeti);
#ifdef SKIP_ASM
void cFE3DWidget::setAlign(int value)
{
    Unknown18 = static_cast<tBool>(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", purge__11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWidget::purge()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", init__11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWidget::init()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", restore__11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWidget::restore()
{
    if (Unknown20) {
        Unknown20->restore();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", _$_11cFE3DWidget);
#ifdef SKIP_ASM
cFE3DWidget::~cFE3DWidget()
{
    purge();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __11cFE3DWidgetPCUs);
#ifdef SKIP_ASM
cFE3DWidget::cFE3DWidget(const unsigned short* label)
{
    Unknown0 = 0;
    WideLabel = label;
    Unknown8 = kTrue;
    UnknownC = kFalse;
    Unknown10 = kTrue;
    *reinterpret_cast<int*>(&Font) = 0;
    Unknown18 = kTrue;
    Unknown1C = kTrue;
    Unknown20 = 0;
    init();
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", __11cFE3DWidgetPCc);
#ifdef SKIP_ASM
// The inline constructor above (emitted at the file\'s tail).
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", destroyListBase);
#ifdef SKIP_ASM
// This unit's copy of cFE3DListBase's destructor, under another name as there is already one.
extern char cFE3DListBaseVtable[] asm("_vt$13cFE3DListBase");
extern "C" void destroyListBase(cFE3DListBase* list, int flags)
{
    *reinterpret_cast<char**>(reinterpret_cast<char*>(list) + 4) = cFE3DListBaseVtable;
    if (flags & 1) {
        ::operator delete(list);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001720C0", modeScreenFreeBlock__FPv);
#ifdef SKIP_ASM
void modeScreenFreeBlock(void* block)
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
const char* kSoundPresetNames[6] = {
    "Tasty Mix", "No Speech", "No Music",
    "SFX Only", "Music Only", "No Sound",
};

// The choices of the most boarders in a race.
const char* D_002813F0[7] = {
    0, 0, "2", "3", "4",
    "5", "6",
};

// The text of the credits. A line that starts with ~ is a heading.
char gCreditsText[] =
    "~Lead Programmer\n"
    "Jon Spencer\n"
    "~Lead Visual Artist\n"
    "Ian Lloyd\n"
    "~Lead Sound Artist\n"
    "Frank Faugno\n\n"
    "~Producer\n"
    "Larry LaPierre\n"
    "~Development Director\n"
    "Scott Henshaw\n"
    "~Sr. Development Director\n"
    "Brian Deppiesse\n"
    "~VP Product Development\n"
    "Pauline Moller\n\n"
    "~Executive Producer\n"
    "Steven Rechtschaffner\n\n"
    "~Software Engineers\n"
    "Bob Silliker\n"
    "Mike Rayner\n"
    "Darryll Hobson\n"
    "James Thomas\n"
    "Dan Brady\n"
    "Craig Hall\n"
    "Basil Chan\n"
    "Paul Martin\n\n"
    "~Visual Artists\n"
    "Geoff Coates\n"
    "Ernie Patzel\n"
    "Sinisa Karolic\n"
    "Terry Sanderson\n"
    "Kim Liptrap\n"
    "Steve Hinan\n"
    "Yanick Lebel\n"
    "Klaus Monies\n"
    "Edwin Gomes\n"
    "Cody Ritchie\n"
    "Rob Tchir\n"
    "Sang Kyon\n"
    "Bernadette LaCarte\n\n"
    "~Sound Artist\n"
    "John Morgan\n\n"
    "~Producers\n"
    "Adam MacKay-Smith\n"
    "Derek Tam\n\n"
    "~Consulting Software Engineer\n"
    "Erik Kiss\n\n"
    "~Contributing Software Engineers\n"
    "Stan Tung\n"
    "John Harvey\n"
    "Chris Khoo\n"
    "Iain Macanulty\n\n"
    "~Contributing Visual Artists\n"
    "Mike Swanson\n"
    "Tom Raycove\n\n"
    "~Contributing Sound Artist\n"
    "Kenneth Newby\n\n"
    "~Contributing Producers\n"
    "Don Mattrick\n"
    "Jonathan Dowdeswell\n"
    "Kazuya Makita\n\n"
    "~Quality Assurance Lead\n"
    "Martin McQueen\n"
    "~Quality Assurace Project Manager\n"
    "Andy Brathwaite\n"
    "~Quality Assurance Senior Testers\n"
    "Trevor Allen\n"
    "Jeremy Ferguson\n"
    "~Quality Assurance Testers\n"
    "Malcolm Andrieshyn\n"
    "Sean Desharnais\n"
    "Michael Gascoigne\n"
    "Kyle Koenig\n"
    "Ryan Moscovitch\n"
    "Scott Murray\n"
    "Jared Schmale\n"
    "Martin Wasiel\n"
    "Tony Wong\n"
    "Chris Van Yperen\n"
    "Brandon Gill\n"
    "Rieko Ishizaki\n"
    "Shamus Frigon\n"
    "Mike Love\n"
    "Yuki Taniguchi\n\n"
    "~EAC Mastering\n"
    "Peter Petkov\n"
    "Cary Chao\n"
    "Shamus Frigon\n\n"
    "~EAC Catlab\n"
    "Colin Cox\n"
    "D'arcy Gog\n"
    "Zech Prinz\n"
    "Mark Henderson\n"
    "Brian Oberquell\n\n"
    "~EAC Sr. QA Test Developers\n"
    "Bob Purewal\n"
    "Jason Feser\n\n"
    "~Project Manager QA Support\n"
    "Michael Rhodes\n\n"
    "~Marketing/PR\n"
    "Brian Coleman\n"
    "Bob Aniello\n"
    "Charlie Scibetta\n"
    "Gaylene Nagel\n"
    "Ottis Perrick\n"
    "Jeane Wong\n"
    "Anne Marie Stein\n"
    "Ben Brinkman\n\n"
    "~EASquare\n"
    "Chris Thompson\n"
    "Jason Link\n"
    "Yoichiro Furusawa\n"
    "Leland Madren\n"
    "Seichi Mitani\n"
    "Ryutaro Hayase\n"
    "Teppei Kuwamura\n"
    "Yukinori Kanda\n\n"
    "~EASquare QA\n"
    "Noriyuki Ohsawa\n"
    "Yasutaka Hashimoto\n"
    "Takayuki Minami\n"
    "Yojiro Hamaguchi\n"
    "Ryoichiro Amaike\n"
    "Keisuke Kawamura\n"
    "Takanori Hayashi\n\n"
    "~Voice Talent\n"
    "Rahzel\n"
    "Mix Master Mike\n"
    "\"Mean\" Gene Okerlund\n"
    "Chris Duggan\n"
    "Jody Vance\n"
    "Andreas Kahre\n"
    "Francois Lafleur\n"
    "Ryan Wall\n"
    "Arnauld Gouttin\n"
    "Adam MacKay-Smith\n"
    "Shinichi Yamada\n"
    "Yuiko Nagashima\n"
    "Plar Alvarez\n"
    "Bernadette LaCarte\n"
    "Nick Malaperiman\n"
    "Kelly Benson\n\n"
    "~Voice - Special Thanks\n"
    "Yukinori Kanda\n"
    "Mike McAllistair\n"
    "Chris Duggan\n"
    "Greg Stump\n"
    "Kendall Cross\n"
    "Zoe Quinn\n"
    "Milly\n"
    "Lori Wilson\n"
    "Serena Whitters\n"
    "MC Tim Fuller\n\n"
    "~Music Licensing\n"
    "~\"Slayboarder - Theme Song from SSX\"\n"
    "Performed by Mix Master Mike\n"
    " and Rahzel\n"
    "Written by Mix Master Mike\n"
    " and Rozell M. Brown\n"
    "Produced by Mix Master Mike\n"
    " and Rozell M. Brown\n"
    "Programmed and Produced by\n"
    " John Morgan\n"
    "Produced by\n"
    " Adam Mackay-Smith\n"
    "Additional Bass Riffs by Saki Kaskas\n"
    "(C) 1999 Zektar Musik (ASCAP)\n"
    " and MCA Music Publishing\n"
    "(P) 2000 Recording courtesy of\n"
    " MCA Records and Asphodel Records\n\n"
    "~\"Suprize Packidge (Remix)\"\n"
    "Performed by Mix Master Mike\n"
    "Remixed by the Automator\n"
    "Written by Mix Master Mike\n"
    "(C) 1998 Mangled Media (BMI)\n"
    "(P) 1999 Recording courtesy of\n"
    " Asphodel Records\n\n"
    "~\"Shake What Yo' Mama Gave Ya\"\n"
    "Performed by Skank\n"
    "Written by A. Rizzo and E. Ireland\n"
    "(C) 1999  Copyright Control\n"
    " and 7even Music Promotions\n"
    "(P) 1999 Recording courtesy of\n"
    " 7even Music Promotions\n\n"
    "~\"Finished Symphony\"\n"
    "Performed by Hybrid\n"
    "Written by Mike Truman\n"
    "Orchestral parts arranged and scored\n"
    " by S. Puttman\n"
    "All Orchestral parts performed by\n"
    " the Russian Federal Orchestra\n"
    "(C) 1999 Sherlock Holmes Music\n"
    "(P) 1999 Recording courtesy of\n"
    " Distinct'ive Records\n\n"
    "~\"Song for Dot\"\n"
    "Performed by Space Raiders\n"
    "Written by Bradford/Jenkins/Domino\n"
    "Produced by Space Raiders\n"
    "Contains excerpts from\n"
    " \"There Goes My Heart Again\" as\n"
    "  performed by Fats Domino, under\n"
    "   license from Capitol Records, a\n"
    "    division of Capitol Records, Inc.\n"
    "(C) 1999 Skint Music Publishing\n"
    " Company/Sony/ATV Music/ EMI Music\n"
    "  Publishing UK/ Fats Domino\n"
    "   Publishing Company\n"
    "(P) 1999 Recording courtesy of\n"
    " Skint Records\n\n"
    "~\"Drop Top Caddy\"\n"
    "Performed by Aphrodite and\n"
    " Mickey Finn\n"
    "Written by Gavin King and\n"
    " Mickey Finn\n"
    "Copyright Control. Gavin King\n"
    " and Mickey Finn\n"
    "Recording courtesy of Urban Takeover\n\n"
    "~\"Dreamers of the Dreams\n"
    "~ (Chesty Cough Mix)\"\n"
    "Performed by Politika\n"
    "Written by Stuart Crichton\n"
    " and Craig Dimech\n"
    "(C) 1998 Reverb Music\n"
    " and Copyright Control\n"
    "(P) 1998 Recording courtesy of\n"
    " Reverb Records\n\n"
    "~\"If You Pass Me On The Dancefloor,\n"
    "~ It's Just Because I Am Breaking In\n"
    "~  My New Acid Trainers\"\n"
    "Performed by LHB\n"
    "Written by Lee Wilson-Wolfe,\n"
    " Giles Barton\n"
    "(C) Irving Music (BMI) administers on\n"
    " behalf of\n"
    "  Rondor Music (London) Ltd. (PRS)\n"
    "Not for broadcast transmission.\n"
    " All Rights Reserved.\n"
    "(P) 1999 Recording courtesy of\n"
    " Bolshi Records\n"
    "From the album Massive Voodoo\n"
    " Payout\n\n"
    "~\"Peaktime\"\n"
    "Performed by Rasmus\n"
    "Written by Rasmus Gardell\n"
    "Additional Remixing by John Morgan\n"
    "(C) 1998 Big Life Music\n"
    "(P) 1999 Recording courtesy of\n"
    " Bolshi Records\n"
    "From the album \"Mass Hysteria\"\n\n"
    "~\"Superwoman\"\n"
    "Performed by Rasmus\n"
    "Written by Rasmus Gardell\n"
    "Additional Remixing by John Morgan\n"
    "(C) 1998 Big Life Music\n"
    "(P) 1999 Recording courtesy of\n"
    " Bolshi Records\n"
    "From the album \"Mass Hysteria\"\n\n"
    "~\"Punk Shock\"\n"
    "Performed by Rasmus\n"
    "Written by Rasmus Gardell\n"
    "(C) 1998 Big Life Music\n"
    "(P) 1999 Recording courtesy of\n"
    " Bolshi Records\n"
    "From the album \"Mass Hysteria\"\n\n"
    "~\"Vengeance of the 4/4 Beat\"\n"
    "Performed by Rasmus\n"
    "Written by Rasmus Gardell\n"
    "Additional Remixing by John Morgan\n"
    "(C) 1998 Big Life Music\n"
    "(P) 1999 Recording courtesy of\n"
    " Bolshi Records\n"
    "From the album \"Mass Hysteria\"\n\n"
    "~\"Chartertrip\"\n"
    "Performed by Rasmus\n"
    "Written by Rasmus Gardell\n"
    "Additional Remixing by John Morgan\n"
    "(C) 1998 Big Life Music\n"
    "(P) 1999 Recording courtesy of\n"
    " Bolshi Records\n"
    "From the album \"Mass Hysteria\"\n\n"
    "~Original Music Compositions\n"
    "By:  John Morgan, Faugno Broz,\n"
    " Saki Kaskas, Ken Marshall, Adam\n"
    "  MacKay-Smith, Yukinori Kanda,\n"
    "   Francois Lafleur, Rom DiPrisco,\n"
    "    DJ Precise (Ryan Wall),\n"
    "     MC Neutrixx. \n"
    "(C) 2000 Electronic Arts Music\n"
    " Publishing Inc. (ASCAP)\n"
    "(P) 2000 Electronic Arts Inc.\n\n"
    "~\"Gin and Sin\"\n"
    "Music and Production by John Morgan\n"
    "Scratching by DJ Precise\n"
    "Bass and Guitar by Saki Kaskas\n"
    "Dope Beat Vocals by\n"
    " Adam MacKay-Smith\n"
    "Mixed by Ken ' Hiwatt' Marshall\n\n"
    "~\"Downtime\"\n"
    "Music and Production by John Morgan\n"
    "Mixed by Ken 'Hiwatt' Marshall\n\n"
    "~\"Top Bomb\"\n"
    "Music and Production by John Morgan\n"
    "Additional scratching by DJ Precise\n"
    "Mixed by Ken 'Hiwatt' Marshall\n\n"
    "~\"Speed Freak\"\n"
    "~ (Snow Dream Intro Song)\n"
    "Music and Production by John Morgan\n\n"
    "~\"Megaplex\" (Tokyo Megaplex Intro Song)\n"
    "Music and Production by John Morgan\n\n"
    "~\"Destroy the Competition\"\n"
    "~ (Aloha Ice Jam Intro Song)\n"
    "Music and Production by John Morgan\n"
    "Vocal Samples by MC Neutrixx\n\n"
    "~\"Oddball\" (Mesa Blanca Intro Song)\n"
    "Music and Production By John Morgan\n\n"
    "~\"Renegade\"\n"
    "~ (Merqury City Meltdown Intro Song)\n"
    "Music and Production by John Morgan\n\n"
    "~\"Elysium\" (Elysium Alps Intro Song)\n"
    "Music and Production by John Morgan\n\n"
    "~\"Pipedream\" (Pipedream Intro Song)\n"
    "Music by Faugno Broz\n"
    "Production by Francois \"KoiHz\"\n"
    " Lafleur, Frank Faugno\n"
    "Addition sound by Rom Di Prisco\n"
    "Mixed by Ken 'Hiwatt' Marshall\n\n"
    "~\"Prism\" (Warmup Song)\n"
    "Music and Production by\n"
    " Yukinori Kanda\n\n"
    "~Music Supervision\n"
    "Adam Mackay-Smith\n\n"
    "~Music - Special Thanks\n"
    "Beverly Koeckeritz\n"
    "Sarah@Bolshi Records\n"
    "Alex and Elliot of Skeewiff/Shaft\n"
    "Hamish McLean\n"
    "Anna, Bukem and Conrad@\n"
    " Good Looking Records\n"
    "Paper Pete@ Paper Records\n"
    "Wicked Lester\n"
    "Dianne Lafitte@Green Lous Management\n"
    "Czech\n"
    "Dave@Skint\n"
    "Janet Billig\n"
    "Gavin King\n"
    "James@React/Dope on Plastic\n"
    "John &Freestylers\n"
    "Karen@ReverbXL\n"
    "Kingsley Marshall\n"
    "Audrey Meehan\n"
    "Trevor Horn and Jill and Sarm records\n"
    "Wendy, Shirley, Richard and DJ Rap\n"
    "Troy Shelton\n"
    "DJ Js-One\n"
    "Matt@Pussyfoot\n"
    "Steve Pross of\n"
    " Fantastic Plastic Machine\n"
    "Richard Smith@Sony Music UK\n"
    "Thom Storr@ Logic Records\n"
    "Scott and Stuart@ Quest Management\n"
    "Ava MacDowall@Distinctive records\n"
    "Chris and Monk of Rabbit in the Moon\n"
    "MC Neutrixx\n"
    "The Green Guy\n\n"
    "~Special Thanks\n"
    "Omar Al-Khafaji\n"
    "George Ashcroft\n"
    "Erik Benedicktson\n"
    "Sven Boecker\n"
    "Jason Bone\n"
    "Ed Capuano\n"
    "Felix Cheung\n"
    "Terry Chui\n"
    "Carolyn Cudmore\n"
    "Matthew Derksen\n"
    "Edwin Dolinski\n"
    "Stacey Farrell\n"
    "Anne Fouron\n"
    "Stephen Gagnon-Cady\n"
    "Vanessa Gonwick\n"
    "Crispin Hands\n"
    "Wendell Harlow\n"
    "Shaun Hayes-Holgate\n"
    "Lisha Houng-Lee\n"
    "Sean Lalla\n"
    "Jason Leigh\n"
    "Adam Letts\n"
    "Bruce MacKinnon\n"
    "Stu MacKay-Smith\n"
    "Ace MacKay-Smith\n"
    "Doug Masters\n"
    "Ken Marshall\n"
    "Brett Marshall\n"
    "Elaine McMurtrie\n"
    "Andrew Murphy\n"
    "Adam Myhill\n"
    "Hiro Nakashima\n"
    "Sam Nelson\n"
    "Sheri Newstead\n"
    "Coral Payne\n"
    "Brian Robinson\n"
    "Karen Squibb\n"
    "Andy Teal\n"
    "Allan Traves\n"
    "Jadranka Travica\n"
    "Michael Villa\n"
    "Brian Ward\n"
    "Dwayne Wudrich\n"
    "Kanda Yukinori\n"
    "EAC Digital Production Services\n"
    " Salvatore Melluso\n"
    " Alan Harrison\n"
    " Ali Kojori\n"
    "EAC Tools & Libraries\n"
    " Iain Macanulty\n"
    " Frank Barchard\n"
    " James Fairweather\n"
    " Daniel Kennett\n"
    " Maurice Ko\n"
    " Pattrick Ratto\n"
    " Dave Mercier\n"
    "Euphoria Emporium\n"
    "Localization team\n"
    "Paul Rossi-BXI\n"
    "Rich Winkler-Dirt Wurx, Inc.,\n"
    "Steffen Franz aka Stand Out Selector\n"
    "Stu Osborne @ Whistler/Blackcomb\n"
    "Toad Hall Studios\n\n"
    "and all the Spouses, Girlfriends,\n"
    " Boyfriends and Others for\n"
    "  understanding what it takes to make\n"
    "   a beautiful game.\n\n"
    "This game is dedicated to all of the\n"
    " people who have ever started a\n"
    "  sentence with the words \"what if\".\n\n"
    "SSX is a CHAOS Production\n";
#endif

#ifdef SKIP_ASM
// The unit's small variables.
const char* D_002C4990[2] = {"(Default)", "(Pro)"};
// Text numbers.
extern const int D_002B0BA0[2][18] = {
    { 226, 241, 242, 243, 244, 245, 247, 248, 249, 252, 250, 268, 251, 227, 228, 228, 227, 232 },
    { 240, 227, 228, 229, 230, 231, 233, 234, 235, 238, 236, 267, 237, 1196, 1196, 1196, 1196, 246 },
};
#endif
