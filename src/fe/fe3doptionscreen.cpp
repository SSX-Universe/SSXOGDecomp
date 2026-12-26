// The mode screen and the options screen with its popups ("AudioPopup", "ControllerPopup", "GamePopup",
// "CreditsPopup") and menu items. SSX Tricky's fe3dstates_title and fe3dstates_options by role; different widget
// classes.
#include "common.h"
#ifdef SKIP_ASM
#include "realmem.h"
#include "bxassert.h"
#include "fe/fe3dscreen.h"
#include "fe/fe3dmodule.h"
#include "render/graphicsman.h"
#include "render/2drender.h"
#include "sound/bxaudio.h"
// The number of the selected item in a chain, -1 for none.
int getSelectedIndex(cFE3DWidget* item);
#include "render/bxps2tex.h" // tARGB
#include "main/gametable.h"
#include "main/textids.h"
#include "bx/appman.h"
#include "fe/fe3dcharselscreen.h"
#include "fe/fe3dmcoverlay.h"
#include "input/padcache.h"
#include "main/lessonman.h"
#include "ustr.h"
#include "render/font.h"
struct tFE3DChoice { // descriptive name
    int Mode; // a tGameMode
    int Id;   // a tMenuObject
};
extern tFE3DChoice gModeChoices[2];
extern int gModeScreenEntries[];
extern int gModeScreenHelpBeside[];
extern int gModeScreenHelpUnder[];
extern int gOptionScreenEntries[];
extern int gOptionScreenHelp[];
#include "input/padcache.h"
#include "render/ps2graphicsman.h"
#include "util/bxps2memcard.h"
#include "stdio.h"
#include "string.h"
extern const int kControllerTexts[][18];
// Descriptive name: where a layout has no text (there is no text of that number).
enum { kNoControllerText = 0x4AC };
class cTextTable;
#define TEXT(id) LOCALE_getstr(gApplication.TextTable, id)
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
    InitialValue = *value;
    Value = value;
    Count = count;
    Names = names;
}
inline cFE3DToggleWidget::cFE3DToggleWidget(const char* label, int* value, const char* onLabel, const char* offLabel)
    : cFE3DWidget(label)
{
    InitialValue = *value;
    Value = value;
    OnLabel = onLabel;
    OffLabel = offLabel;
}
inline cFE3DListWidget::cFE3DListWidget(const char* label, const char* text, float a, float b)
    : cFE3DWidget(label)
{
    cFE3DListBase* list = this;
    list->StartTime = gApplication.TimerTick / 60.0f;
    Text = text;
    NumLines = 0;
    Top = a;
    Bottom = b;
    countLines();
}
// The popup and item setters, in line (retail has copies of them further down).
static inline void setSounds(cFE3DWidget* item, int value)
{
    item->PlaysSounds = static_cast<tBool>(value);
}
static inline void setHighlightStyle(cFE3DWidget* item, int value)
{
    item->HighlightStyle = static_cast<tBool>(value);
}
static inline void setAlign(cFE3DWidget* item, int value)
{
    item->Align = static_cast<tBool>(value);
}
static inline void setFont(cFE3DPopup* popup, cFont* font)
{
    popup->Font = font;
}
static inline void setItemY(cFE3DPopup* popup, int y)
{
    popup->ItemY = y;
}
static inline void setBox(cFE3DPopup* popup, int x, int y, int w, int h)
{
    popup->BoxX = x;
    popup->BoxY = y;
    popup->BoxWidth = w;
    popup->BoxHeight = h;
}
extern const char* kControllerLayoutNames[2];
extern const char* kSoundPresetNames[];
extern const char* kMaxBoarderNames[];
extern char gCreditsText[];
#endif

INCLUDE_ASM("fe/fe3doptionscreen", __15cFE3DModeScreenP11tFE3DModule);
#ifdef SKIP_ASM
cFE3DModeScreen::cFE3DModeScreen(tFE3DModule* module)
    : cFE3DScreen(module)
{
    OwnModule = module;
    ScreenId = kFEScreen_Mode;
    gGameData.clearSlot(1);
    gGameData.EventKind = kEventKind_None;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", _$_15cFE3DModeScreen);
#ifdef SKIP_ASM
cFE3DModeScreen::~cFE3DModeScreen()
{
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", addScreenEntries__15cFE3DModeScreen);
#ifdef SKIP_ASM
// Puts the two kinds of event in the scene, with their help.
void cFE3DModeScreen::addScreenEntries()
{
    addScreenObjects(1, 6);
    addObject(0x1A1, 8);
    addObject(0x1A0, 8);
    setEntries(gModeScreenEntries, 0, -1);
    setHelpLists(gModeScreenHelpBeside, gModeScreenHelpUnder);
    addHiddenObject(0x19B, 0xC);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", process__15cFE3DModeScreen);
#ifdef SKIP_ASM
// Takes the kind of event chosen and goes on; square opens the options.
int cFE3DModeScreen::process()
{
    cFE3DScreen::process();
    int input = inputMenu(-1);
    if (input & (PAD_X | PAD_START)) {
        gpBXAudio->PlayFrontEndSelect();
        for (unsigned int i = 0; i < 2; i++) {
            if (getCursorId(0) == gModeChoices[i].Id) {
                sayEntry(OwnModule->Player);
                int mode;
                int flag;
                switch (getCursorId(0)) {
                case kMenuObject_SingleEvent:
                    mode = kGameModePracticeRace;
                    flag = 0;
                    break;
                case kMenuObject_WorldCircuit:
                    mode = kGameModeCircuitRace;
                    flag = 1;
                    break;
                default:
                    mode = kGameModePracticeFreeride;
                    flag = 0;
                    break;
                }
                tFE3DModule* module = OwnModule;
                gGameData.Roster.Mode = static_cast<tGameMode>(mode);
                gGameData.EventKind = flag;
                gGameData.Roster.Difficulty = 0;
                int screen;
                int value;
                module->getNextScreen(&screen, &value);
                changeScreen(screen, -1);
                OwnModule->FadesToWhite = 1;
                return kFEAnswer_Forward;
            }
        }
        return kFEAnswer_None;
    } else if (input & (PAD_TRIANGLE | PAD_SELECT)) {
        gpBXAudio->PlayFrontEndSelect();
        return kFEAnswer_Back;
    } else if (input & PAD_SQUARE) {
        gpBXAudio->PlayFrontEndSelect();
        changeScreen(kFEScreen_Options, -1);
        OwnModule->FadesToWhite = 1;
        return kFEAnswer_Forward;
    }
    return kFEAnswer_None;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", deactivate__15cFE3DModeScreen);
#ifdef SKIP_ASM
void cFE3DModeScreen::deactivate()
{
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", __17cFE3DOptionScreenP11tFE3DModule);
#ifdef SKIP_ASM
// Without a popup. The sound options are taken over from the audio system first, and whether there is something to
// save is kept.
cFE3DOptionScreen::cFE3DOptionScreen(tFE3DModule* module)
    : cFE3DScreen(module)
{
    OwnModule = module;
    ScreenId = kFEScreen_Options;
    InPopup = kFalse;
    Popup = 0;
    ReplayLoaded = 0;
    HadUnsavedChanges = gGameData.takeSoundOptions();
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", _$_17cFE3DOptionScreen);
#ifdef SKIP_ASM
cFE3DOptionScreen::~cFE3DOptionScreen()
{
    delete Popup;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", addScreenEntries__17cFE3DOptionScreen);
#ifdef SKIP_ASM
// Puts the options in the scene, with the pages of the popups hidden, and shows the first one's popup.
void cFE3DOptionScreen::addScreenEntries()
{
    addScreenObjects(1, 0x1F);
    setEntries(gOptionScreenEntries, 0, -1);
    setHelpLists(0, gOptionScreenHelp);
    addObject(kMenuObject_OptionsPage, 8);
    addHiddenObject(kMenuObject_ControllerPage, 8);
    addHiddenObject(kMenuObject_CreditsPage, 8);
    addHiddenObject(kMenuObject_ControllerPart0, 4);
    addHiddenObject(kMenuObject_ControllerPart1, 4);
    addHiddenObject(kMenuObject_ControllerPart2, 4);
    addHiddenObject(kMenuObject_ControllerPart3, 4);
    addHiddenObject(kMenuObject_CreditsPart0, 7);
    addHiddenObject(kMenuObject_CreditsPart1, 7);
    addHiddenObject(kMenuObject_CreditsPart2, 7);
    addHiddenObject(kMenuObject_CreditsPart3, 7);
    openOptionPopup();
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", openOptionPopup__17cFE3DOptionScreen);
#ifdef SKIP_ASM
// Makes the popup of the option under the cursor. Each is shown beside the menu before it is entered.
void cFE3DOptionScreen::openOptionPopup()
{
    switch (getCursorId(0)) {
    case kMenuObject_Option_Audio: {
        cFE3DAudioPopup* popup = new ("AudioPopup", 0x10) cFE3DAudioPopup(this, "Audio Options");
        Popup = popup;
        setFont(popup, &OwnModule->MenuFont);
        setBox(popup, -0x96, -0x5A, 0x12C, 0xC8);
        setItemY(popup, -0x46);
        break;
    }
    case kMenuObject_Option_Controller: {
        cFE3DControllerPopup* popup = new ("ControllerPopup", 0x10) cFE3DControllerPopup(this, "");
        Popup = popup;
        setFont(popup, &OwnModule->LocaleFont);
        setBox(popup, -0x96, -0x5A, 0x12C, 0xC8);
        setItemY(popup, -0x46);
        break;
    }
    case kMenuObject_Option_Game: {
        cFE3DGamePopup* popup = new ("GamePopup", 0x10) cFE3DGamePopup(this, "");
        Popup = popup;
        setFont(popup, &OwnModule->MenuFont);
        setBox(popup, -0x96, -0x5A, 0x12C, 0xC8);
        setItemY(popup, -0x46);
        break;
    }
    case kMenuObject_Option_MemoryCard: {
        cFE3DSavePopup* popup = new ("GamePopup", 0x10) cFE3DSavePopup(OwnModule, this, "", &ReplayLoaded);
        Popup = popup;
        setFont(popup, &OwnModule->MenuFont);
        setBox(popup, -0x96, -0x5A, 0x12C, 0xC8);
        popup->ItemX = -0x42;
        setItemY(popup, -0x36);
        break;
    }
    case kMenuObject_Option_Credits: {
        cFE3DCreditsPopup* popup = new ("CreditsPopup", 0x10) cFE3DCreditsPopup(this, "", -160.0f, 160.0f);
        Popup = popup;
        setFont(popup, &OwnModule->MenuFont);
        setBox(popup, -0x140, -0xA0, 0x140, 0x140);
        popup->ItemX = -0x23;
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", showMenuCursor__17cFE3DOptionScreen);
#ifdef SKIP_ASM
// Brings the menu back after a popup.
void cFE3DOptionScreen::showMenuCursor()
{
    highlightEntry(getCursorId(0), 0);
    showObject(kMenuObject_MenuPart0);
    showObject(kMenuObject_MenuPart1);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", process__17cFE3DOptionScreen);
#ifdef SKIP_ASM
// The popup has the input while it is entered; otherwise left and right change the option, whose popup is made anew,
// and X enters it.
int cFE3DOptionScreen::process()
{
    cFE3DScreen::process();
    int arg;
    if (checkCheatCodes(&arg)) {
        toggleCheat(arg);
        return kFEAnswer_None;
    }
    if (InPopup) {
        int buttons = getInput(-1);
        if (Popup) {
            switch (Popup->input(buttons)) {
            case kFEAnswer_Forward:
                delete Popup;
                Popup = 0;
                if (ReplayLoaded) {
                    releasePulse();
                    showEntries(0);
                    OwnModule->requestExit();
                    changeScreen(kFEScreen_Start, -1);
                    OwnModule->FadesToWhite = 1;
                    return kFEAnswer_Forward;
                }
                break;
            case kFEAnswer_Back:
                delete Popup;
                Popup = 0;
                break;
            case 2:
                break;
            }
            if (!Popup) {
                InPopup = kFalse;
                showMenuCursor();
                releasePulse();
                showEntries(0);
                switch (getCursorId(OwnModule->Player)) {
                case kMenuObject_Option_MemoryCard:
                case kMenuObject_Option_Audio:
                case kMenuObject_Option_Game:
                    goto open;
                case kMenuObject_Option_Controller:
                    OwnModule->FadeState = kFEFade_Restart;
                    OwnModule->CurrentScreen->restartTween();
                open:
                    openOptionPopup();
                    break;
                }
            }
        }
        return kFEAnswer_None;
    }
    int buttons = inputMenu(-1);
    if (buttons & (PAD_RIGHT | PAD_LEFT)) {
        if (Popup) {
            delete Popup;
            Popup = 0;
        }
        switch (getCursorId(OwnModule->Player)) {
        case kMenuObject_Option_MemoryCard:
        case kMenuObject_Option_Audio:
        case kMenuObject_Option_Controller:
        case kMenuObject_Option_Game:
            openOptionPopup();
            break;
        default:
            break;
        }
    }
    if (buttons & (PAD_X | PAD_START)) {
        gpBXAudio->PlayFrontEndSelect();
        tFE3DModule* module = OwnModule;
        InPopup = kTrue;
        switch (getCursorId(module->Player)) {
        case kMenuObject_Option_MemoryCard:
        case kMenuObject_Option_Audio:
        case kMenuObject_Option_Game:
            holdPulseHigh();
            break;
        case kMenuObject_Option_Controller: {
            Popup->open();
            OwnModule->FadeState = kFEFade_Restart;
            OwnModule->CurrentScreen->restartTween();
            break;
        }
        case kMenuObject_Option_Credits:
            openOptionPopup();
            Popup->open();
            break;
        default:
            holdPulseHigh();
            hideEntries(0);
            openOptionPopup();
            unhighlightEntry(getCursorId(0), 0);
            break;
        }
        sayEntry(OwnModule->Player);
        return kFEAnswer_None;
    }
    if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
        gpBXAudio->PlayFrontEndSelect();
        if (gGameData.takeSoundOptions() && !HadUnsavedChanges) {
            gGameData.applyOptions();
        }
        return kFEAnswer_Back;
    }
    return kFEAnswer_None;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", drawModels__17cFE3DOptionScreen);
#ifdef SKIP_ASM
void cFE3DOptionScreen::drawModels()
{
    cFE3DScreen::drawModels();
    if (Popup) {
        Popup->update();
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", draw__17cFE3DOptionScreenP5cFont);
#ifdef SKIP_ASM
void cFE3DOptionScreen::draw(cFont* font)
{
    cFE3DScreen::draw(font);
    if (Popup) {
        Popup->draw(font);
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", getPopupChoice__17cFE3DOptionScreen);
#ifdef SKIP_ASM
int cFE3DOptionScreen::getPopupChoice()
{
    if (Popup) {
        return Popup->getSelectedItem();
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", getHelpChoice__17cFE3DOptionScreen);
#ifdef SKIP_ASM
// The help list's kHelp_IfAnswer: the item of the popup that is chosen, once in it.
int cFE3DOptionScreen::getHelpChoice()
{
    if (InPopup && Popup) {
        return Popup->getSelectedItem();
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", drawText__11cFE3DWidgetP5cFontfiiPCci);
#ifdef SKIP_ASM
void cFE3DWidget::drawText(cFont* font, float scale, int x, int y, const char* text, int align)
{
    tARGB colour(1.0f, 1.0f, 1.0f, 1.0f);
    drawText(font, scale, x, y, colour, text, align);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", drawText__11cFE3DWidgetP5cFontfiiRC5tARGBPCci);
#ifdef SKIP_ASM
// Draws the text with a black shadow two pixels down and to the right.
void cFE3DWidget::drawText(cFont* font, float scale, int x, int y, const tARGB& colour, const char* text, int align)
{
    ASSERT(font);
    gGraphicsMan.SetDrawLayer(kFELayer_Text);
    gShapeRenderer.setColour(colour.A, 0.0f, 0.0f, 0.0f);
    drawTextAligned(font, scale, x + 2, y + 2, text, align);
    gShapeRenderer.setColour(colour);
    drawTextAligned(font, scale, x, y, text, align);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", drawWideText__11cFE3DWidgetP5cFontfiiPCUsi);
#ifdef SKIP_ASM
// The same in white.
void cFE3DWidget::drawWideText(cFont* font, float scale, int x, int y, const unsigned short* text, int align)
{
    tARGB colour(1.0f, 1.0f, 1.0f, 1.0f);
    drawWideText(font, scale, x, y, colour, text, align);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", drawWideText__11cFE3DWidgetP5cFontfiiRC5tARGBPCUsi);
#ifdef SKIP_ASM
// The same with 16-bit text.
void cFE3DWidget::drawWideText(cFont* font, float scale, int x, int y, const tARGB& colour,
    const unsigned short* text, int align)
{
    ASSERT(font);
    gGraphicsMan.SetDrawLayer(kFELayer_Text);
    gShapeRenderer.setColour(colour.A, 0.0f, 0.0f, 0.0f);
    drawWideTextAligned(font, scale, x + 2, y + 2, text, align);
    gShapeRenderer.setColour(colour);
    drawWideTextAligned(font, scale, x, y, text, align);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", drawColourRect);
#ifdef SKIP_ASM
// Fills a rectangle in the colour given.
extern "C" void drawColourRect(void* self, int x, int y, int w, int h, const tARGB& colour)
{
    gGraphicsMan.SetDrawLayer(kFELayer_Text);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gGraphicsMan.BoarderRenderSetTexture(-1, 1);
    gShapeRenderer.setColour(colour);
    gShapeRenderer.drawRect(x, y, w, h);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", selectItem__11cFE3DWidgeti);
#ifdef SKIP_ASM
// Selects one item of the chain that starts here, counting those that can be selected.
void cFE3DWidget::selectItem(int index)
{
    cFE3DWidget* item = this;
// A goto and not a do loop: GCC aligns the top of a loop statement with a nop retail does not have.
next:
    if (item->Selectable) {
        item->Selected = static_cast<tBool>(static_cast<int>(index == 0));
        index--;
    }
    item = item->Next;
    if (item) {
        goto next;
    }
    ASSERT(index >= 0);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", getSelectedIndex__FP11cFE3DWidget);
#ifdef SKIP_ASM
// The place of the selected item among those that can be selected, or -1.
int getSelectedIndex(cFE3DWidget* item)
{
    if (item) {
        int index = 0;
        do {
            if (item->Selected) {
                return index;
            }
            if (item->Selectable) {
                index++;
            }
            item = item->Next;
        } while (item);
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", input__11cFE3DWidgeti);
#ifdef SKIP_ASM
void cFE3DWidget::input(int buttons)
{
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", drawSelectionBar__11cFE3DWidgetiiii);
#ifdef SKIP_ASM
// A blue bar that gets more solid downwards.
void cFE3DWidget::drawSelectionBar(int x, int y, int width, int height)
{
    for (int i = 0; i <= height; i++) {
        gShapeRenderer.setColour(i / static_cast<float>(height) * 0.35f + 0.35f, 40.0f / 255.0f, 75.0f / 255.0f,
                             200.0f / 255.0f);
        gShapeRenderer.drawRect(x, y + i, width, 1.0f);
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", draw__11cFE3DWidgetP5cFontiif);
#ifdef SKIP_ASM
// The label, in the colour of its style when it is selected.
void cFE3DWidget::draw(cFont* font, int x, int y, float scale)
{
    tARGB colour;
    if (Selected) {
        switch (HighlightStyle) {
        case kHighlight_None:
            colour = tARGB(1.0f, 0.8f, 0.8f, 1.0f);
            break;
        case kHighlight_Pulse:
            colour = *reinterpret_cast<const tARGB*>(gPulseColour);
            break;
        case kHighlight_Yellow:
            colour = tARGB(1.0f, 1.0f, 0.8f, 0.0f);
            break;
        }
    } else {
        colour = tARGB(1.0f, 0.8f, 0.8f, 1.0f);
    }
    gGraphicsMan.SetDrawLayer(kFELayer_Text);
    if (Label) {
        drawText(font, scale, x - 5, y, colour, Label, Align);
    } else {
        drawWideText(font, scale, x - 5, y, colour, WideLabel, Align);
    }
    if (Selected && Font) {
        gGraphicsMan.SetDrawLayer(kFELayer_Entries);
        gGraphicsMan.BoarderRenderSetTexture(-1, 1);
        gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
        drawSelectionBar(x - 100, y - 1, 200, 19);
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", input__17cFE3DToggleWidgeti);
#ifdef SKIP_ASM
void cFE3DToggleWidget::input(int buttons)
{
    if (Value && (buttons & (PAD_RIGHT | PAD_LEFT))) {
        *Value = !*Value;
        gpBXAudio->PlayValueChange();
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", draw__17cFE3DToggleWidgetP5cFontiif);
#ifdef SKIP_ASM
// The label and the value, between arrows when it is selected.
void cFE3DToggleWidget::draw(cFont* font, int x, int y, float scale)
{
    cFE3DWidget::draw(font, x, y, scale);
    if (Value) {
        char left[] = "<";
        char right[] = ">";
        int leftWidth = static_cast<int>(font->textExtent(left, 0, 1.0f) * 0.8f);
        int width;
        if (*Value) {
            width = static_cast<int>(font->textExtent(OnLabel, 0, 1.0f) * 0.8f);
        } else {
            width = static_cast<int>(font->textExtent(OffLabel, 0, 1.0f) * 0.8f);
        }
        int textX = x + leftWidth;
        if (*Value) {
            drawText(font, scale, textX, y, OnLabel, kTextAlign_Left);
        } else {
            drawText(font, scale, textX, y, OffLabel, kTextAlign_Left);
        }
        textX += width;
        if (Selected) {
            drawText(font, scale, x, y + 1, tARGB(1.0f, 0.75f, 0.75f, 1.0f), left, kTextAlign_Left);
            drawText(font, scale, textX, y + 1, tARGB(1.0f, 0.75f, 0.75f, 1.0f), right, kTextAlign_Left);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", draw__15cFE3DTextWidgetP5cFontiif);
#ifdef SKIP_ASM
// The label and the text after it.
void cFE3DTextWidget::draw(cFont* font, int x, int y, float scale)
{
    cFont* valueFont = ValueFont ? ValueFont : font;
    cFont* extentFont = ExtentFont ? ExtentFont : font;
    int drop = static_cast<int>(scale * 0.5f * (font->MaxCharHeight - valueFont->MaxCharHeight));
    cFE3DWidget::draw(font, x, y, scale);
    if (Text) {
        drawText(valueFont, scale, static_cast<int>(x + extentFont->textExtent("<", 0, 1.0f) * scale), y + drop,
            Text, kTextAlign_Left);
    }
    if (WideText) {
        drawWideText(valueFont, scale, static_cast<int>(x + extentFont->textExtent("<", 0, 1.0f) * scale), y + drop,
            WideText, kTextAlign_Left);
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", __17cFE3DSliderWidgetPCcPfiii);
#ifdef SKIP_ASM
// A bar for a number from 0 to 1. a and b are 0 at every call.
cFE3DSliderWidget::cFE3DSliderWidget(const char* label, float* value, int a, int b, int c)
    : cFE3DWidget(label)
{
    if (value) {
        InitialValue = *value;
    } else {
        InitialValue = 0.0f;
    }
    FullScale = 1.0f;
    Maximum = 1.0f;
    SegmentWidth = 3.0f;
    Colours[0].set(1.0f, 37.0f / 255.0f, 66.0f / 255.0f, 145.0f / 255.0f);
    Colours[1].set(1.0f, 90.0f / 255.0f, 118.0f / 255.0f, 206.0f / 255.0f);
    Colours[2].set(0.66f, 122.0f / 255.0f, 148.0f / 255.0f, 196.0f / 255.0f);
    Value = value;
    Unknown34 = a;
    Unknown38 = b;
    Colours[3].set(0.66f, 176.0f / 255.0f, 210.0f / 255.0f, 1.0f);
    ShowsValue = c;
    Base = 0;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", input__17cFE3DSliderWidgeti);
#ifdef SKIP_ASM
// A step is an eleventh of the range.
void cFE3DSliderWidget::input(int buttons)
{
    if (Value) {
        float* value = Value;
        if (buttons & PAD_LEFT) {
            if (*value == 0.0f) {
                gpBXAudio->PlayValueLimit();
            } else if (PlaysSounds) {
                gpBXAudio->PlayValueChange();
            }
            *Value -= 1.0f / 11.0f;
            if (*Value <= 0.0f) {
                *Value = 0.0f;
            }
        }
        if (buttons & PAD_RIGHT) {
            if (*Value == 1.0f) {
                gpBXAudio->PlayValueLimit();
            } else if (PlaysSounds) {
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

INCLUDE_ASM("fe/fe3doptionscreen", setColours__17cFE3DSliderWidgetPC11tFE3DColourT1T1T1);
#ifdef SKIP_ASM
// The colours of the bar; those not given stay as they are.
void cFE3DSliderWidget::setColours(const tFE3DColour* a, const tFE3DColour* b, const tFE3DColour* c,
                                      const tFE3DColour* d)
{
    if (a) {
        Colours[0] = *a;
    }
    if (b) {
        Colours[1] = *b;
    }
    if (c) {
        Colours[2] = *c;
    }
    if (d) {
        Colours[3] = *d;
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", draw__17cFE3DSliderWidgetP5cFontiif);
#ifdef SKIP_ASM
// Draws the slider: its arrows, the value as text where asked for, and the bar with its ends, steps and two fills.
void cFE3DSliderWidget::draw(cFont* font, int x, int y, float scale)
{
    float tall = 11.0f;
    float height = SegmentWidth * 30.0f;
    float width = height * Maximum / FullScale;
    cFE3DWidget::draw(font, x, y, scale);
    char left[2] = "<";
    char right[2] = ">";
    int leftWidth = static_cast<int>(font->textExtent(left, 0, 1.0f) * 0.8f);
    int rightWidth = static_cast<int>(font->textExtent(right, 0, 1.0f) * 0.8f);
    if (Selected) {
        int span = static_cast<int>(width) + leftWidth;
        int start = x + 0xC;
        int after = start + span;
        drawText(font, scale, x, y + 1, tARGB(1.0f, 0.75f, 0.75f, 1.0f), left, kTextAlign_Left);
        drawText(font, scale, after, y + 1, tARGB(1.0f, 0.75f, 0.75f, 1.0f), right, kTextAlign_Left);
    }
    if (ShowsValue) {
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
        sprintf(text, "%d/%d", shown, static_cast<int>(Maximum));
        drawText(font, scale, after, y + 1, tARGB(1.0f, 0.75f, 0.75f, 1.0f), text, kTextAlign_Left);
    }
    x += 6 + leftWidth;
    drawColourRect(this, x, y + 1, static_cast<int>(width + 1.0f), static_cast<int>(tall),
                   reinterpret_cast<const tARGB*>(Colours)[0]);
    int i;
    for (i = 1; i < 4; i++) {
        int before = x - i;
        float f = i;
        int top = static_cast<int>(static_cast<float>(y + 1) + f);
        int high = static_cast<int>(tall - f * 2.0f);
        drawColourRect(this, before, top, 1, high, reinterpret_cast<const tARGB*>(Colours)[0]);
        drawColourRect(this, before, top, 1, high, reinterpret_cast<const tARGB*>(Colours)[2]);
        drawColourRect(this, static_cast<int>(static_cast<float>(x + i) + width), top, 1, high,
                       reinterpret_cast<const tARGB*>(Colours)[0]);
    }
    float filled = 0.0f;
    int steps = static_cast<int>(width / SegmentWidth);
    for (i = 0; i < steps; i += 2) {
        drawColourRect(this, static_cast<int>(static_cast<float>(x) + i * SegmentWidth), y + 1, 1,
                       static_cast<int>(tall), reinterpret_cast<const tARGB*>(Colours)[1]);
    }
    if (Base) {
        filled = height * *Base / FullScale - 1.0f;
        if (filled < 0.0f) {
            filled = 0.0f;
        }
        drawColourRect(this, x + 1, y + 1, static_cast<int>(filled), static_cast<int>(tall),
                       reinterpret_cast<const tARGB*>(Colours)[2]);
    }
    if (Value) {
        float set = height * *Value / FullScale;
        if (set < 0.0f) {
            set = 0.0f;
        }
        drawColourRect(this, static_cast<int>(static_cast<float>(x + 1) + filled), y + 1, static_cast<int>(set), static_cast<int>(tall),
                       reinterpret_cast<const tARGB*>(Colours)[3]);
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", input__17cFE3DNumberWidgeti);
#ifdef SKIP_ASM
// Steps the number to the one before or after it that its table allows.
void cFE3DNumberWidget::input(int buttons)
{
    if (Value) {
        if (PlaysSounds && (buttons & (PAD_RIGHT | PAD_LEFT))) {
            gpBXAudio->PlayValueChange();
        }
        const char* const* allowed = Names;
        do {
            if ((buttons & PAD_LEFT) && --*Value < 0) {
                *Value = Count - 1;
            }
            if ((buttons & PAD_RIGHT) && ++*Value >= Count) {
                *Value = 0;
            }
        } while (!allowed[*Value]);
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", draw__17cFE3DNumberWidgetP5cFontiif);
#ifdef SKIP_ASM
// The label and the value's name, between arrows when it is selected.
void cFE3DNumberWidget::draw(cFont* font, int x, int y, float scale)
{
    cFE3DWidget::draw(font, x, y, scale);
    if (Value) {
        char left[] = "<";
        char right[] = ">";
        int leftWidth = static_cast<int>(font->textExtent(left, 0, 1.0f) * scale);
        int width = static_cast<int>(
            font->textExtent(Names[*Value], 0, 1.0f) * scale);
        int textX = x + leftWidth;
        drawText(font, scale, textX, y, Names[*Value], kTextAlign_Left);
        textX += width;
        if (Selected && Names[*Value][0]) {
            drawText(font, scale, x, y + 1, tARGB(1.0f, 0.75f, 0.75f, 1.0f), left, kTextAlign_Left);
            drawText(font, scale, textX, y + 1, tARGB(1.0f, 0.75f, 0.75f, 1.0f), right, kTextAlign_Left);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", countLines__15cFE3DListWidget);
#ifdef SKIP_ASM
// Counts the line breaks of the text.
void cFE3DListWidget::countLines()
{
    NumLines = 0;
    for (int i = 0; Text[i]; i++) {
        if (Text[i] == '\n') {
            NumLines++;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", input__15cFE3DListWidgeti);
#ifdef SKIP_ASM
void cFE3DListWidget::input(int buttons)
{
    cFE3DWidget::input(buttons);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", draw__15cFE3DListWidgetP5cFontiif);
#ifdef SKIP_ASM
// Draws the list's text scrolling upwards, faded at its top and bottom; a '~' highlights its line.
void cFE3DListWidget::draw(cFont* font, int x, int y, float scale)
{
    reinterpret_cast<cFE3DScreen*>(static_cast<cFE3DListBase*>(this))->setTweenClock(gApplication.TimerTick / 60.0f);
    if (isInTweenWindow(0.0f, NumLines / 3.0f, 0.0f)) {
        float value;
        float period;
        getTweenTime(&value, &period);
        shiftTweenTime(0.0f, NumLines / 3.0f);
        int i = 0;
        float red = 1.0f;
        float green = 1.0f;
        float blue = 1.0f;
        char line[0x400];
        int length = 0;
        do {
            if (Text[i] == 0 || Text[i] == '\n') {
                line[length] = 0;
                float top = y + tweenFloat(Bottom, static_cast<float>(-(NumLines * 15)) + Top);
                float alpha = 1.0f;
                if (Bottom * 0.5f < top) {
                    alpha = 1.0f - (top - Bottom * 0.5f) / (Bottom - Bottom * 0.5f);
                }
                if (top < Top * 0.5f) {
                    alpha = 1.0f - (top - Top * 0.5f) / (Top - Top * 0.5f);
                }
                tARGB colour;
                colour.A = alpha;
                colour.R = red;
                colour.G = green;
                colour.B = blue;
                if (Top < top && top < Bottom) {
                    drawText(font, scale, x, static_cast<int>(top), colour, line, kTextAlign_Left);
                }
                red = 1.0f;
                green = 1.0f;
                blue = red;
                y += 15;
                length = 0;
            } else if (Text[i] == '~') {
                red = 0.25f;
                green = 1.0f;
                blue = 0.25f;
            } else {
                line[length++] = Text[i];
            }
        } while (Text[i++]);
        restoreTweenTime(value, period);
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", getSelectedItem__10cFE3DPopup);
#ifdef SKIP_ASM
int cFE3DPopup::getSelectedItem()
{
    if (FirstItem) {
        return getSelectedIndex(FirstItem);
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", input__10cFE3DPopupi);
#ifdef SKIP_ASM
// Up and down choose the item, which gets the input; a button that confirms or cancels closes the popup, and
// cancelling gives the items their old values.
int cFE3DPopup::input(int buttons)
{
    if (NumItems >= 2 && (buttons & (PAD_UP | PAD_DOWN))) {
        gpBXAudio->PlayListMove();
    }
    if (buttons & PAD_UP) {
        if (--Selected < 0) {
            Selected = NumItems - 1;
        }
    } else if (buttons & PAD_DOWN) {
        if (++Selected >= NumItems) {
            Selected = 0;
        }
    }
    if (HasTwoAnswers) {
        if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
            gpBXAudio->PlayFrontEndSelect();
            if (FirstItem) {
                FirstItem->restore();
            }
            return kFEAnswer_Back;
        }
        if (buttons & (PAD_X | PAD_START)) {
            gpBXAudio->PlayFrontEndSelect();
            return kFEAnswer_Forward;
        }
        return kFEAnswer_None;
    }
    if (FirstItem) {
        FirstItem->selectItem(Selected);
        if (ItemsTakeInput) {
            cFE3DWidget* item = FirstItem;
            for (int i = 0; i < Selected; i++) {
                item = item->Next;
            }
            item->input(buttons);
            if (buttons & (PAD_X | PAD_START | PAD_TRIANGLE | PAD_SELECT)) {
                gpBXAudio->PlayFrontEndSelect();
                if ((buttons & (PAD_TRIANGLE | PAD_SELECT)) && FirstItem) {
                    FirstItem->restore();
                }
                return kFEAnswer_Back;
            }
        }
        return kFEAnswer_None;
    }
    if (buttons & (PAD_X | PAD_START | PAD_TRIANGLE | PAD_SELECT)) {
        gpBXAudio->PlayFrontEndSelect();
        return kFEAnswer_Back;
    }
    return kFEAnswer_None;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", update__10cFE3DPopup);
#ifdef SKIP_ASM
void cFE3DPopup::update()
{
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", draw__10cFE3DPopupP5cFont);
#ifdef SKIP_ASM
// Draws the items one under the other, or takes them away (purge, which does nothing for them) when HasTwoAnswers is set.
void cFE3DPopup::draw(cFont* font)
{
    ASSERT(gGraphicsMan.mViewportStackIdx < 3);
    cGraphicsMan::tView* view = &gGraphicsMan.ViewportStack[gGraphicsMan.mViewportStackIdx];
    view[1] = view[0];
    gGraphicsMan.mViewportStackIdx++;
    if (HasTwoAnswers) {
        for (cFE3DWidget* item = FirstItem; item; item = item->Next) {
            item->purge();
        }
    } else {
        int y = 0;
        for (cFE3DWidget* item = FirstItem; item; item = item->Next) {
            item->draw(font, ItemX, ItemY + y, 0.8f);
            y += ItemSpacing;
        }
    }
    PopViewport(&gGraphicsMan);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", drawWhiteShadowedText);
#ifdef SKIP_ASM
// drawShadowedText with white.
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

INCLUDE_ASM("fe/fe3doptionscreen", drawShadowedText);
#ifdef SKIP_ASM
// Draws the text with a black shadow two pixels down and to the right.
extern "C" void drawShadowedText(void* widget, int x, int y, const tARGB& colour, const char* text, int align,
                              float scale)
{
    gGraphicsMan.SetDrawLayer(kFELayer_Text);
    gShapeRenderer.setColour(colour.A, 0.0f, 0.0f, 0.0f);
    cFont* font = static_cast<cFE3DWidget*>(widget)->Font;
    drawTextAligned(font, scale, x + 2, y + 2, text, align);
    gShapeRenderer.setColour(colour);
    drawTextAligned(static_cast<cFE3DWidget*>(widget)->Font, scale, x, y, text, align);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", drawShadowedWideText);
#ifdef SKIP_ASM
// Draws the text with a black shadow two pixels down and to the right.
extern "C" void drawShadowedWideText(void* widget, int x, int y, const tARGB& colour, const unsigned short* text, int align,
                              float scale)
{
    gGraphicsMan.SetDrawLayer(kFELayer_Text);
    gShapeRenderer.setColour(colour.A, 0.0f, 0.0f, 0.0f);
    cFont* font = static_cast<cFE3DWidget*>(widget)->Font;
    drawWideTextAligned(font, scale, x + 2, y + 2, text, align);
    gShapeRenderer.setColour(colour);
    drawWideTextAligned(static_cast<cFE3DWidget*>(widget)->Font, scale, x, y, text, align);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", drawWhiteShadowedWideText);
#ifdef SKIP_ASM
// drawShadowedWideText with white.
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

INCLUDE_ASM("fe/fe3doptionscreen", func_00174C60__Fv);
#ifdef SKIP_ASM
void func_00174C60()
{
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", addItem__10cFE3DPopupP11cFE3DWidget);
#ifdef SKIP_ASM
// Adds an item at the end.
void cFE3DPopup::addItem(cFE3DWidget* item)
{
    cFE3DWidget** slot = &FirstItem;
    while (*slot) {
        slot = &(*slot)->Next;
    }
    *slot = item;
    NumItems++;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", __15cFE3DAudioPopupP11cFE3DScreenPCc);
#ifdef SKIP_ASM
// The sound options. The items change the audio system's own numbers.
cFE3DAudioPopup::cFE3DAudioPopup(cFE3DScreen* screen, const char* title)
    : cFE3DPopup(screen, title),
      Speaker("Speaker", gGameData.getIsMono(), "Mono", "Stereo"),
      Master("Master", &gpBXAudio->MasterVolume, 0, 0, 0),
      Speech("Speech", &gpBXAudio->SpeechVolume, 0, 0, 0),
      SoundEffects("Sound Effects", &gpBXAudio->SFXVolume, 0, 0, 0),
      Music("Music", &gpBXAudio->MusicVolume, 0, 0, 0),
      Preset("Preset", gpBXAudio->getPresetAddress(), 6, kSoundPresetNames)
{
    setSounds(&Preset, 0);
    setSounds(&Master, 0);
    setSounds(&Speech, 0);
    setSounds(&SoundEffects, 0);
    setSounds(&Music, 0);
    addItem(&Preset);
    addItem(&Master);
    addItem(&Speech);
    addItem(&SoundEffects);
    addItem(&Music);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", _$_15cFE3DAudioPopup);
#ifdef SKIP_ASM
cFE3DAudioPopup::~cFE3DAudioPopup()
{
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", input__15cFE3DAudioPopupi);
#ifdef SKIP_ASM
// Descriptive name: an inline of the original, by the order retail works the address out in.
static inline float& masterVolume(cBXAudio* audio) { return audio->MasterVolume; }

// The sound popup's input: plays a sample at the new volume and applies it.
int cFE3DAudioPopup::input(int buttons)
{
    int item = Selected;
    float volume = gpBXAudio->GetCurrSetVolume(item);
    int result = cFE3DPopup::input(buttons);
    if (buttons & (PAD_RIGHT | PAD_LEFT)) {
        if (Selected == item) {
            if (Selected == 0 || volume != gpBXAudio->GetCurrSetVolume(Selected + 1)) {
                gpBXAudio->PlayVolumeSample(Selected + 1);
            }
        }
        if (Selected == 0) {
            gpBXAudio->SetPreset(gpBXAudio->mPreset);
        } else if (Selected == 1) {
            gpBXAudio->SetMasterVolume(masterVolume(gpBXAudio));
        }
    }
    if (result) {
        gpBXAudio->SetMasterVolume(masterVolume(gpBXAudio));
    }
    return result;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", update__15cFE3DAudioPopup);
#ifdef SKIP_ASM
void cFE3DAudioPopup::update()
{
    cFE3DPopup::update();
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", draw__15cFE3DAudioPopupP5cFont);
#ifdef SKIP_ASM
void cFE3DAudioPopup::draw(cFont* font)
{
    cFE3DPopup::draw(font);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", __14cFE3DSavePopupP11tFE3DModuleP11cFE3DScreenPCcPi);
#ifdef SKIP_ASM
// Three items without values: they are choices of what to do with the memory card.
cFE3DSavePopup::cFE3DSavePopup(tFE3DModule* module, cFE3DScreen* screen, const char* title, int* loaded)
    : cFE3DPopup(screen, title),
      SaveGame("Save Game/Options", ""),
      LoadGame("Load Game/Options", ""),
      LoadReplay("Load Replay", "")
{
    MemoryCard = 0;
    setHighlightStyle(&SaveGame, 1);
    setAlign(&SaveGame, 0);
    setHighlightStyle(&LoadGame, 1);
    setAlign(&LoadGame, 0);
    setHighlightStyle(&LoadReplay, 1);
    setAlign(&LoadReplay, 0);
    addItem(&SaveGame);
    addItem(&LoadGame);
    addItem(&LoadReplay);
    ReplayLoaded = loaded;
    if (loaded) {
        *loaded = 0;
    }
    Module = module;
}

#endif

INCLUDE_ASM("fe/fe3doptionscreen", _$_14cFE3DSavePopup);
#ifdef SKIP_ASM

cFE3DSavePopup::~cFE3DSavePopup()
{
    if (MemoryCard) {
        delete MemoryCard;
        MemoryCard = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", input__14cFE3DSavePopupi);
#ifdef SKIP_ASM
// Runs the memory card screen while there is one; otherwise X opens it for the item chosen. Loading a replay from
// the second pad gives that pad the replay's controls.
int cFE3DSavePopup::input(int buttons)
{
    if (MemoryCard) {
        MemoryCard->process();
        switch (Selected) {
        case 2:
            if (isMemoryCardOverlayLoaded(reinterpret_cast<const int*>(MemoryCard))) {
                MemoryCard->cleanUp();
                delete MemoryCard;
                MemoryCard = 0;
                if (ReplayLoaded) {
                    *ReplayLoaded = 1;
                }
                break;
            }
        case 0:
            if (MemoryCard->IsClosed) {
                MemoryCard->cleanUp();
                delete MemoryCard;
                MemoryCard = 0;
            }
            break;
        case 1:
            if (MemoryCard->IsClosed) {
                MemoryCard->cleanUp();
                delete MemoryCard;
                MemoryCard = 0;
            }
            break;
        }
        if (!MemoryCard) {
            Screen->resetObjectMatrix(kMenuObject_ButtonCircle);
            Screen->hideObject(kMenuObject_ButtonCircle);
            Screen->resetObjectMatrix(kMenuObject_ButtonX);
            Screen->resetObjectMatrix(kMenuObject_ButtonTriangle);
            Screen->resetObjectMatrix(kMenuObject_ButtonSquare);
            Screen->showObject(kMenuObject_ButtonSquare);
            Screen->IsHelpHidden = 0;
            if (ReplayLoaded && *ReplayLoaded) {
                return kFEAnswer_Forward;
            }
        }
    } else {
    int result = cFE3DPopup::input(buttons);
    if (buttons & (PAD_X | PAD_START)) {
        switch (Selected) {
        case 0:
            MemoryCard = new ("FEMCOverlay", 0x10) cFE3DMCOverlay(Module, Screen, 1, 1);
            break;
        case 1:
            MemoryCard = new ("FEMCOverlay", 0x10) cFE3DMCOverlay(Module, Screen, 1, 0);
            break;
        case 2:
            if (Screen->getInput(1) & (PAD_X | PAD_START)) {
                gGameData.ReplayPad = 1;
            } else {
                gGameData.ReplayPad = 0;
            }
            MemoryCard = new ("FEMCOverlay", 0x10) cFE3DMCOverlay(Module, Screen, 0, 0);
            break;
        }
        Screen->IsHelpHidden = 1;
        return kFEAnswer_None;
    }
    return result;
    }
    return kFEAnswer_None;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", update__14cFE3DSavePopup);
#ifdef SKIP_ASM
void cFE3DSavePopup::update()
{
    if (MemoryCard) {
        MemoryCard->updateScreen();
    } else {
        cFE3DPopup::update();
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", draw__14cFE3DSavePopupP5cFont);
#ifdef SKIP_ASM
void cFE3DSavePopup::draw(cFont* font)
{
    if (MemoryCard) {
        MemoryCard->draw(font);
    } else {
        cFE3DPopup::draw(font);
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", getSelectedItem__14cFE3DSavePopup);
#ifdef SKIP_ASM
int cFE3DSavePopup::getSelectedItem()
{
    if (MemoryCard) {
        return 3;
    }
    return Selected;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", __20cFE3DControllerPopupP11cFE3DScreenPCc);
#ifdef SKIP_ASM
cFE3DControllerPopup::cFE3DControllerPopup(cFE3DScreen* screen, const char* title)
    : cFE3DPopup(screen, title),
      Vibration1("Vibration 1P", gGameData.getVibration1(), "ON", "OFF"),
      Vibration2("Vibration 2P", gGameData.getVibration2(), "ON", "OFF"),
      Controller1("Controller 1P", gGameData.getPadConfig(0), 2, kControllerLayoutNames),
      Controller2("Controller 2P", gGameData.getPadConfig(1), 2, kControllerLayoutNames)
{
    addItem(&Vibration1);
    addItem(&Vibration2);
    addItem(&Controller1);
    addItem(&Controller2);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", _$_20cFE3DControllerPopup);
#ifdef SKIP_ASM
// The items are destroyed after the screen has its own entries back.
cFE3DControllerPopup::~cFE3DControllerPopup()
{
    Screen->hideObject(kMenuObject_ControllerPart0);
    Screen->hideObject(kMenuObject_ControllerPart1);
    Screen->hideObject(kMenuObject_ControllerPart2);
    Screen->hideObject(kMenuObject_ControllerPart3);
    Screen->showEntries(0);
    Screen->showObject(kMenuObject_MenuPart0);
    Screen->showObject(kMenuObject_MenuPart1);
    Screen->showObject(kMenuObject_OptionsPage);
    Screen->hideObject(kMenuObject_ControllerPage);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", open__20cFE3DControllerPopup);
#ifdef SKIP_ASM
// Puts the screen's entries away and takes the popup's place.
void cFE3DControllerPopup::open()
{
    ItemX = -0x8A;
    ItemY = -0xC0;
    Screen->showObject(kMenuObject_ControllerPart0);
    Screen->showObject(kMenuObject_ControllerPart1);
    Screen->showObject(kMenuObject_ControllerPart2);
    Screen->showObject(kMenuObject_ControllerPart3);
    Screen->hideEntries(0);
    Screen->hideObject(kMenuObject_MenuPart0);
    Screen->hideObject(kMenuObject_MenuPart1);
    Screen->unhighlightEntry(Screen->getCursorId(0), 0);
    Screen->hideObject(kMenuObject_OptionsPage);
    Screen->showObject(kMenuObject_ControllerPage);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", input__20cFE3DControllerPopupi);
#ifdef SKIP_ASM
// Shakes a pad for a moment when its vibration is switched on.
int cFE3DControllerPopup::input(int buttons)
{
    // Retail holds the first option's address in a register across the calls.
    __typeof__(Vibration1)* option = &Vibration1;
    int first = *option->Value;
    int second = *Vibration2.Value;
    int result = cFE3DPopup::input(buttons);
    gPadCache.GetPad(0)->setMotorsOn(1);
    gPadCache.GetPad(1)->setMotorsOn(1);
    if (!first && *option->Value) {
        gPadCache.GetPad(0)->setSmallMotor(1, 10);
    }
    if (!second && *Vibration2.Value) {
        gPadCache.GetPad(1)->setSmallMotor(1, 10);
    }
    return result;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", update__20cFE3DControllerPopup);
#ifdef SKIP_ASM
void cFE3DControllerPopup::update()
{
    cFE3DPopup::update();
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", draw__20cFE3DControllerPopupP5cFont);
#ifdef SKIP_ASM
// Draws the controller layout of the selected player: the pad's title and what each button does.
void cFE3DControllerPopup::draw(cFont* font)
{
    BoxWidth = 0;
    cFE3DPopup::draw(font);
    int selected = getSelectedIndex(FirstItem);
    if (selected < 0) {
        return;
    }
    const int* texts = kControllerTexts[gGameData.PadConfigs[Controller1.Selected || Vibration1.Selected ? 0 : 1]];
    if (selected & 1) {
        tARGB colour;
        colour.A = 1.0f;
        colour.R = 0.8f;
        colour.G = 0.8f;
        colour.B = 1.0f;
        drawShadowedText(this, 10, -207, colour, "Controller 2P", kTextAlign_Centre, 1.25f);
    } else {
        tARGB colour;
        colour.A = 1.0f;
        colour.R = 0.8f;
        colour.G = 0.8f;
        colour.B = 1.0f;
        drawShadowedText(this, 10, -207, colour, "Controller 1P", kTextAlign_Centre, 1.25f);
    }
    tARGB colour;
    colour.A = 1.0f;
    colour.R = 0.8f;
    colour.G = 0.8f;
    colour.B = 1.0f;
    drawShadowedWideText(this, 10, -186, colour, TEXT(texts[0]), kTextAlign_Centre, 1.0f);
    drawWhiteShadowedWideText(this, -120, -50, TEXT(texts[1]), kTextAlign_Right, 0.8f);
    drawWhiteShadowedWideText(this, -120, 13, TEXT(texts[2]), kTextAlign_Right, 0.8f);
    drawWhiteShadowedWideText(this, 11, -123, TEXT(texts[3]), kTextAlign_Right, 0.8f);
    drawWhiteShadowedWideText(this, 28, -153, TEXT(texts[4]), kTextAlign_Centre, 0.8f);
    drawWhiteShadowedWideText(this, 122, -98, TEXT(texts[5]), kTextAlign_Left, 0.8f);
    drawWhiteShadowedWideText(this, 122, -29, TEXT(texts[6]), kTextAlign_Left, 0.8f);
    drawWhiteShadowedWideText(this, 122, -12, TEXT(texts[7]), kTextAlign_Left, 0.8f);
    drawWhiteShadowedWideText(this, 122, 43, TEXT(texts[8]), kTextAlign_Left, 0.8f);
    drawWhiteShadowedWideText(this, -60, -94, TEXT(texts[9]), kTextAlign_Centre, 0.8f);
    drawWhiteShadowedWideText(this, 113, -71, TEXT(texts[9]), kTextAlign_Left, 0.8f);
    drawWhiteShadowedWideText(this, -87, 118, TEXT(texts[10]), kTextAlign_Right, 0.8f);
    drawWhiteShadowedWideText(this, -139, 80, TEXT(texts[11]), kTextAlign_Right, 0.8f);
    drawWhiteShadowedWideText(this, 90, 118, TEXT(texts[12]), kTextAlign_Left, 0.8f);
    if (texts[13] != kNoControllerText) {
        drawWhiteShadowedWideText(this, -120, -36, TEXT(texts[13]), kTextAlign_Right, 0.8f);
    }
    if (texts[14] != kNoControllerText) {
        drawWhiteShadowedWideText(this, -120, 27, TEXT(texts[14]), kTextAlign_Right, 0.8f);
    }
    if (texts[15] != kNoControllerText) {
        drawWhiteShadowedWideText(this, -87, 132, TEXT(texts[15]), kTextAlign_Right, 0.8f);
    }
    if (texts[16] != kNoControllerText) {
        drawWhiteShadowedWideText(this, -139, 94, TEXT(texts[16]), kTextAlign_Right, 0.8f);
    }
    if (texts[17] != kNoControllerText) {
        drawWhiteShadowedWideText(this, 122, -112, TEXT(texts[17]), kTextAlign_Left, 0.8f);
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", __14cFE3DGamePopupP11cFE3DScreenPCc);
#ifdef SKIP_ASM
// The game's options. The split screen's item is made but not added, so the menu doesn't show it.
cFE3DGamePopup::cFE3DGamePopup(cFE3DScreen* screen, const char* title)
    : cFE3DPopup(screen, title),
      SpeedUnits("Speed Units", gGameData.getIsMetric(), "KM/H", "MPH"),
      Widescreen("Widescreen", gGameData.getWidescreen(), "ON", "OFF"),
      SplitScreen("Split Screen", gGameData.getSplitHorizontal(), "HORIZONTAL",
                "VERTICAL"),
      AutoLoad("Auto Load Options", gGameData.getAutoLoad(), "ON",
                "OFF"),
      ReplayMode("Replay Mode", gGameData.getAdvancedReplay(), "ADVANCED",
                 "NORMAL"),
      MaxBoarders("Max Boarders", gGameData.getMaxBoarders(), 7, kMaxBoarderNames),
      Brightness("Brightness", gGameData.getBrightness(), 0, 0, 0)
{
    addItem(&SpeedUnits);
    addItem(&Widescreen);
    addItem(&AutoLoad);
    addItem(&ReplayMode);
    addItem(&MaxBoarders);
    addItem(&Brightness);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", _$_14cFE3DGamePopup);
#ifdef SKIP_ASM
cFE3DGamePopup::~cFE3DGamePopup()
{
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", input__14cFE3DGamePopupi);
#ifdef SKIP_ASM
// The game options popup's input: applies the brightness slider. The screen's colour is read before and put back.
int cFE3DGamePopup::input(int buttons)
{
    int result = cFE3DPopup::input(buttons);
    tRGB colour = gPS2GraphicsMan.GetRGBScale();
    gPS2GraphicsMan.SetFilterBrightness(*Brightness.Value + 0.5f);
    gPS2GraphicsMan.SetRGBScale(colour);
    return result;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", update__14cFE3DGamePopup);
#ifdef SKIP_ASM
void cFE3DGamePopup::update()
{
    cFE3DPopup::update();
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", draw__14cFE3DGamePopupP5cFont);
#ifdef SKIP_ASM
void cFE3DGamePopup::draw(cFont* font)
{
    BoxWidth = 0;
    cFE3DPopup::draw(font);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", __17cFE3DCreditsPopupP11cFE3DScreenPCcff);
#ifdef SKIP_ASM
// Swaps the page of the options for that of the credits and takes the menu and the help away.
cFE3DCreditsPopup::cFE3DCreditsPopup(cFE3DScreen* screen, const char* title, float a, float b)
    : cFE3DPopup(screen, title), Credits("Credits", gCreditsText, a, b)
{
    addItem(&Credits);
    Screen->hideObject(kMenuObject_OptionsPage);
    Screen->showObject(kMenuObject_CreditsPage);
    Screen->hideObject(kMenuObject_MenuPart0);
    Screen->hideObject(kMenuObject_MenuPart1);
    Screen->hideObject(kMenuObject_HelpPart0);
    Screen->hideObject(kMenuObject_HelpPart1);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", _$_17cFE3DCreditsPopup);
#ifdef SKIP_ASM
// Puts the page of the options back and brings the screen in anew.
cFE3DCreditsPopup::~cFE3DCreditsPopup()
{
    Screen->hideObject(kMenuObject_CreditsPart0);
    Screen->hideObject(kMenuObject_CreditsPart1);
    Screen->hideObject(kMenuObject_CreditsPart2);
    Screen->hideObject(kMenuObject_CreditsPart3);
    Screen->showObject(kMenuObject_HelpPart0);
    Screen->showObject(kMenuObject_HelpPart1);
    Screen->showObject(kMenuObject_OptionsPage);
    Screen->hideObject(kMenuObject_CreditsPage);
    Screen->Module->FadeState = kFEFade_Restart;
    Screen->Module->CurrentScreen->restartTween();
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", open__17cFE3DCreditsPopup);
#ifdef SKIP_ASM
// Puts the screen's entries away for the credits.
void cFE3DCreditsPopup::open()
{
    Screen->showObject(kMenuObject_CreditsPart0);
    Screen->showObject(kMenuObject_CreditsPart1);
    Screen->showObject(kMenuObject_CreditsPart2);
    Screen->showObject(kMenuObject_CreditsPart3);
    Screen->hideObject(kMenuObject_HelpPart0);
    Screen->hideObject(kMenuObject_HelpPart1);
    Screen->hideObject(kMenuObject_OptionsPage);
    Screen->showObject(kMenuObject_CreditsPage);
    Screen->hideEntries(0);
    Screen->unhighlightEntry(Screen->getCursorId(0), 0);
    Screen->Module->FadeState = kFEFade_Restart;
    Screen->Module->CurrentScreen->restartTween();
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", input__17cFE3DCreditsPopupi);
#ifdef SKIP_ASM
// Back closes the credits; X and START do nothing.
int cFE3DCreditsPopup::input(int buttons)
{
    if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
        gpBXAudio->PlayFrontEndSelect();
        return kFEAnswer_Back;
    }
    if (buttons & (PAD_X | PAD_START)) {
        return kFEAnswer_None;
    }
    return cFE3DPopup::input(buttons);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", update__17cFE3DCreditsPopup);
#ifdef SKIP_ASM
void cFE3DCreditsPopup::update()
{
    cFE3DPopup::update();
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", draw__17cFE3DCreditsPopupP5cFont);
#ifdef SKIP_ASM
void cFE3DCreditsPopup::draw(cFont* font)
{
    cFE3DPopup::draw(font);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", autoLoadReplay);
#ifdef SKIP_ASM
// Reads the first replay on the memory card, without asking, and sets the race up from its header. Nothing calls it.
extern "C" void autoLoadReplay()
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
                int available = card.IsAvailable(card.getDevice());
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
                    card.RequestSlotInfo(0);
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
                MEM_fill(gGameData.ReplayBuffer, 0x1010101, 0x177000);
                state++;
                card.ReadData(gGameData.ReplayBuffer, size);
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

INCLUDE_ASM("fe/fe3doptionscreen", isSelectDisabled__17cFE3DOptionScreen);
#ifdef SKIP_ASM

int cFE3DOptionScreen::isSelectDisabled()
{
    if (InPopup && getCursorId(OwnModule->Player) == kMenuObject_Option_Credits) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setColour__9c2DRenderRC5tARGB);
#ifdef SKIP_ASM
void c2DRender::setColour(const tARGB& colour)
{
    setColourValues(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", modeScreenSetTexture__FP12cGraphicsManii);
#ifdef SKIP_ASM
void modeScreenSetTexture(cGraphicsMan* graphics, int textureId, int context)
{
    if (textureId < 0) {
        gPS2GraphicsMan.SetTexture(-1, context);
    } else {
        gPS2GraphicsMan.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", modeScreenSetDrawLayer__FP12cGraphicsMani);
#ifdef SKIP_ASM
void modeScreenSetDrawLayer(cGraphicsMan* graphics, int layer)
{
    gPS2GraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", modeScreenSetBlendMode__FP12cGraphicsMani);
#ifdef SKIP_ASM
void modeScreenSetBlendMode(cGraphicsMan* graphics, int value)
{
    gPS2GraphicsMan.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", modeScreenPopViewport);
#ifdef SKIP_ASM
// Goes back to the view before (a copy of tu_0012F290's PopViewport).
extern "C" void modeScreenPopViewport(cGraphicsMan* graphics)
{
    ASSERT(graphics);
    ASSERT(graphics->mViewportStackIdx > 0);
    graphics->mViewportStackIdx--;
    cGraphicsMan::tView& view = graphics->ViewportStack[graphics->mViewportStackIdx];
    graphics->SetViewportWindow(view.X, view.Y, view.W, view.H);
    if (view.IsOrthographic == 0) {
        lessonManSetViewportPerspective(graphics, view.Fov, view.ZNear, view.ZFar);
    } else {
        float left = view.Left;
        float top = view.Top;
        float orthoWidth = view.OrthoWidth;
        float orthoHeight = view.OrthoHeight;
        float zNear = view.ZNear;
        float zFar = view.ZFar;
        cGraphicsMan::tView& current = graphics->ViewportStack[graphics->mViewportStackIdx];
        current.IsOrthographic = 1;
        current.Left = left;
        current.Top = top;
        current.OrthoWidth = orthoWidth;
        current.OrthoHeight = orthoHeight;
        current.ZNear = zNear;
        current.ZFar = zFar;
        gPS2GraphicsMan.SetViewportOrthographic(current.X, current.Y, current.W, current.H, current.ZNear, current.ZFar,
                                 current.Left, current.Top, current.OrthoWidth, current.OrthoHeight);
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", ModeScreenSetViewportPerspective__12cGraphicsManfff);
#ifdef SKIP_ASM
// Sets a perspective view in the viewport on top of the stack: this file's copy of the inline.
void cGraphicsMan::ModeScreenSetViewportPerspective(float fov, float zNear, float zFar)
{
    tView& view = ViewportStack[mViewportStackIdx];
    view.IsOrthographic = 0;
    view.ZNear = zNear;
    view.ZFar = zFar;
    view.Fov = fov;
    gPS2GraphicsMan.SetViewportPerspective(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", ModeScreenSetViewportWindow__12cGraphicsManffff);
#ifdef SKIP_ASM
void cGraphicsMan::ModeScreenSetViewportWindow(float x, float y, float w, float h)
{
    ViewportStack[mViewportStackIdx].X = x;
    ViewportStack[mViewportStackIdx].Y = y;
    ViewportStack[mViewportStackIdx].W = w;
    ViewportStack[mViewportStackIdx].H = h;
    gPS2GraphicsMan.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", deactivate__17cFE3DOptionScreen);
#ifdef SKIP_ASM
void cFE3DOptionScreen::deactivate()
{
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", disableItemInput__10cFE3DPopup);
#ifdef SKIP_ASM
void cFE3DPopup::disableItemInput()
{
    ItemsTakeInput = kFalse;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", enableItemInput__10cFE3DPopup);
#ifdef SKIP_ASM
void cFE3DPopup::enableItemInput()
{
    ItemsTakeInput = kTrue;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setBox__10cFE3DPopupiiii);
#ifdef SKIP_ASM
void cFE3DPopup::setBox(int a, int b, int c, int d)
{
    BoxX = a;
    BoxY = b;
    BoxWidth = c;
    BoxHeight = d;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setItemSpacing__10cFE3DPopupi);
#ifdef SKIP_ASM
void cFE3DPopup::setItemSpacing(int value)
{
    ItemSpacing = value;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setItemY__10cFE3DPopupi);
#ifdef SKIP_ASM
void cFE3DPopup::setItemY(int value)
{
    ItemY = value;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setItemX__10cFE3DPopupi);
#ifdef SKIP_ASM
void cFE3DPopup::setItemX(int value)
{
    ItemX = value;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setFont__10cFE3DPopupP5cFont);
#ifdef SKIP_ASM
void cFE3DPopup::setFont(cFont* font)
{
    Font = font;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", open__10cFE3DPopup);
#ifdef SKIP_ASM
void cFE3DPopup::open()
{
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", _$_10cFE3DPopup);
#ifdef SKIP_ASM
cFE3DPopup::~cFE3DPopup()
{
    Screen->closeMessageBox();
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", __10cFE3DPopupP11cFE3DScreenPCc);
#ifdef SKIP_ASM
// The inline constructor above.
#endif

INCLUDE_ASM("fe/fe3doptionscreen", __15cFE3DListWidgetPCcT1ff);

INCLUDE_ASM("fe/fe3doptionscreen", _$_15cFE3DListWidget);
#ifdef SKIP_ASM
cFE3DListWidget::~cFE3DListWidget()
{
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setCount__17cFE3DNumberWidgeti);
#ifdef SKIP_ASM
void cFE3DNumberWidget::setCount(int value)
{
    Count = value;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", getValue__17cFE3DNumberWidget);
#ifdef SKIP_ASM
int cFE3DNumberWidget::getValue()
{
    return *Value;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setValue__17cFE3DNumberWidgeti);
#ifdef SKIP_ASM
void cFE3DNumberWidget::setValue(int value)
{
    *Value = value;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", restore__17cFE3DNumberWidget);
#ifdef SKIP_ASM
void cFE3DNumberWidget::restore()
{
    *Value = InitialValue;
    if (Next) {
        Next->restore();
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", __17cFE3DNumberWidgetPCcPiiPCPCc);
#ifdef SKIP_ASM
// The inline constructor above.
#endif

INCLUDE_ASM("fe/fe3doptionscreen", _$_17cFE3DNumberWidget);

INCLUDE_ASM("fe/fe3doptionscreen", getValue__17cFE3DSliderWidget);
#ifdef SKIP_ASM
float cFE3DSliderWidget::getValue()
{
    return *Value;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setSegmentWidth__17cFE3DSliderWidgetf);
#ifdef SKIP_ASM
void cFE3DSliderWidget::setSegmentWidth(float value)
{
    SegmentWidth = value;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setBase__17cFE3DSliderWidgetPf);
#ifdef SKIP_ASM
void cFE3DSliderWidget::setBase(float* base)
{
    Base = base;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setMaximum__17cFE3DSliderWidgetf);
#ifdef SKIP_ASM
void cFE3DSliderWidget::setMaximum(float value)
{
    Maximum = value;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setFullScale__17cFE3DSliderWidgetf);
#ifdef SKIP_ASM
void cFE3DSliderWidget::setFullScale(float value)
{
    FullScale = value;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", purge__17cFE3DSliderWidget);
#ifdef SKIP_ASM
void cFE3DSliderWidget::purge()
{
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", init__17cFE3DSliderWidget);
#ifdef SKIP_ASM
void cFE3DSliderWidget::init()
{
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", restore__17cFE3DSliderWidget);
#ifdef SKIP_ASM
void cFE3DSliderWidget::restore()
{
    *Value = InitialValue;
    if (Next) {
        Next->restore();
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", _$_17cFE3DSliderWidget);
#ifdef SKIP_ASM
cFE3DSliderWidget::~cFE3DSliderWidget()
{
    purge();
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setValueFont__15cFE3DTextWidgetP5cFont);
#ifdef SKIP_ASM
void cFE3DTextWidget::setValueFont(cFont* font)
{
    ValueFont = font;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setExtentFont__15cFE3DTextWidgetP5cFont);
#ifdef SKIP_ASM
void cFE3DTextWidget::setExtentFont(cFont* font)
{
    ExtentFont = font;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setWideText__15cFE3DTextWidgetPCUs);
#ifdef SKIP_ASM
void cFE3DTextWidget::setWideText(const unsigned short* text)
{
    WideText = text;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setText__15cFE3DTextWidgetPCc);
#ifdef SKIP_ASM
void cFE3DTextWidget::setText(const char* text)
{
    Text = text;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", __15cFE3DTextWidgetPCcPCUs);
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

INCLUDE_ASM("fe/fe3doptionscreen", __15cFE3DTextWidgetPCcT1);
#ifdef SKIP_ASM
// The inline constructor above.
#endif

INCLUDE_ASM("fe/fe3doptionscreen", _$_15cFE3DTextWidget);

INCLUDE_ASM("fe/fe3doptionscreen", getValue__17cFE3DToggleWidget);
#ifdef SKIP_ASM
int cFE3DToggleWidget::getValue()
{
    return *Value;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setValue__17cFE3DToggleWidgeti);
#ifdef SKIP_ASM
void cFE3DToggleWidget::setValue(int value)
{
    *Value = value;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", restore__17cFE3DToggleWidget);
#ifdef SKIP_ASM
void cFE3DToggleWidget::restore()
{
    *Value = InitialValue;
    if (Next) {
        Next->restore();
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", __17cFE3DToggleWidgetPCcPiT1T1);
#ifdef SKIP_ASM
// The inline constructor above.
#endif

INCLUDE_ASM("fe/fe3doptionscreen", _$_17cFE3DToggleWidget);

INCLUDE_ASM("fe/fe3doptionscreen", setSounds__11cFE3DWidgeti);
#ifdef SKIP_ASM
void cFE3DWidget::setSounds(int value)
{
    PlaysSounds = static_cast<tBool>(value);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", getFont__11cFE3DWidget);
#ifdef SKIP_ASM
cFont* cFE3DWidget::getFont()
{
    return Font;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setFont__11cFE3DWidgetP5cFont);
#ifdef SKIP_ASM
void cFE3DWidget::setFont(cFont* font)
{
    Font = font;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", getHighlightStyle__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::getHighlightStyle()
{
    return HighlightStyle;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setHighlightStyle__11cFE3DWidgeti);
#ifdef SKIP_ASM
void cFE3DWidget::setHighlightStyle(int value)
{
    HighlightStyle = static_cast<tBool>(value);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", isSelected__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::isSelected()
{
    return Selected;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", isSelectable__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::isSelectable()
{
    return Selectable;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", enableSelect__11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWidget::enableSelect()
{
    Selectable = kTrue;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", disableSelect__11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWidget::disableSelect()
{
    Selectable = kFalse;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setLabelId__11cFE3DWidgetPCUs);
#ifdef SKIP_ASM
void cFE3DWidget::setLabelId(const unsigned short* label)
{
    Label = 0;
    WideLabel = label;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setLabel__11cFE3DWidgetPCc);
#ifdef SKIP_ASM
void cFE3DWidget::setLabel(const char* value)
{
    Label = value;
    WideLabel = 0;
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", setAlign__11cFE3DWidgeti);
#ifdef SKIP_ASM
void cFE3DWidget::setAlign(int value)
{
    Align = static_cast<tBool>(value);
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", purge__11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWidget::purge()
{
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", init__11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWidget::init()
{
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", restore__11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWidget::restore()
{
    if (Next) {
        Next->restore();
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", _$_11cFE3DWidget);
#ifdef SKIP_ASM
cFE3DWidget::~cFE3DWidget()
{
    purge();
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", __11cFE3DWidgetPCUs);
#ifdef SKIP_ASM
// An item with a 16-bit label, which can be selected.
cFE3DWidget::cFE3DWidget(const unsigned short* label)
{
    Label = 0;
    WideLabel = label;
    Selectable = kTrue;
    Selected = kFalse;
    HighlightStyle = kTrue;
    *reinterpret_cast<int*>(&Font) = 0;
    Align = kTrue;
    PlaysSounds = kTrue;
    Next = 0;
    init();
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", __11cFE3DWidgetPCc);
#ifdef SKIP_ASM
// The inline constructor above (emitted at the file\'s tail).
#endif

INCLUDE_ASM("fe/fe3doptionscreen", destroyListBase);
#ifdef SKIP_ASM
// This unit's copy of cFE3DListBase's destructor, under another name as there is already one.
// The vtable has to be named by its address, as the compiler's own name for it can't be declared.
extern char cFE3DListBaseVtable[] asm("_vt$13cFE3DListBase");
extern "C" void destroyListBase(cFE3DListBase* list, int flags)
{
    *reinterpret_cast<char**>(reinterpret_cast<char*>(list) + 4) = cFE3DListBaseVtable;
    if (flags & 1) {
        ::operator delete(list);
    }
}
#endif

INCLUDE_ASM("fe/fe3doptionscreen", modeScreenFreeBlock__FPv);
#ifdef SKIP_ASM
// Gives a block back to the pool it came from, or to the heap.
void modeScreenFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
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
int gModeScreenEntries[11] = {
    kMenuObject_SingleEvent, 834, 779, 778, kMenuObject_None,
    kMenuObject_WorldCircuit, 833, 777, 776, kMenuObject_None,
    kMenuObject_None,
};

tFE3DChoice gModeChoices[2] = {
    { kGameModePracticeRace, kMenuObject_SingleEvent },
    { kGameModeCircuitRace, kMenuObject_WorldCircuit },
};

int gModeScreenHelpBeside[7] = {
    kHelp_IfEntry, kMenuObject_SingleEvent, kHelp_End,
    kHelp_IfEntry, kMenuObject_WorldCircuit, kHelp_End,
    kHelp_End,
};

int gModeScreenHelpUnder[9] = {
    kHelp_IfEntry, kMenuObject_SingleEvent, kFEHelp_SingleEvent, kHelp_End,
    kHelp_IfEntry, kMenuObject_WorldCircuit, kFEHelp_WorldCircuit, kHelp_End,
    kHelp_End,
};

// The option screen's objects.
int gOptionScreenEntries[16] = {
    kMenuObject_Option_Audio, 826, kMenuObject_None,
    kMenuObject_Option_Controller, 846, kMenuObject_None,
    kMenuObject_Option_Game, 828, kMenuObject_None,
    kMenuObject_Option_MemoryCard, 775, kMenuObject_None,
    kMenuObject_Option_Credits, 830, kMenuObject_None,
    kMenuObject_None,
};

int gOptionScreenHelp[138] = {
    kHelp_Scale, 224, 192, kHelp_IfEntry, kMenuObject_Option_Audio, kHelp_IfAnswer, 0, kFEHelp_SoundPreset, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_Audio, kHelp_IfAnswer, 1, kFEHelp_SoundMaster, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_Audio, kHelp_IfAnswer, 2, kFEHelp_SoundSpeech, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_Audio, kHelp_IfAnswer, 3, kFEHelp_SoundSFX, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_Audio, kHelp_IfAnswer, 4, kFEHelp_SoundMusic, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_Audio, kFEHelp_OptionSound, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_Controller, kHelp_IfAnswer, 0, kFEHelp_Vibration, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_Controller, kHelp_IfAnswer, 1, kFEHelp_Vibration, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_Controller, kHelp_IfAnswer, 2, kFEHelp_OptionController, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_Controller, kHelp_IfAnswer, 3, kFEHelp_OptionController, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_Controller, kFEHelp_OptionController, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_Game, kHelp_IfAnswer, 0, kFEHelp_Speed, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_Game, kHelp_IfAnswer, 1, kFEHelp_WideScreen, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_Game, kHelp_IfAnswer, 2, kFEHelp_AutoLoad, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_Game, kHelp_IfAnswer, 3, kFEHelp_ReplayMode, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_Game, kHelp_IfAnswer, 4, kFEHelp_MaxBoarders, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_Game, kHelp_IfAnswer, 5, kFEHelp_Brightness, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_Game, kFEHelp_OptionGame, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_MemoryCard, kHelp_IfAnswer, 0, kFEHelp_SaveOptions, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_MemoryCard, kHelp_IfAnswer, 1, kFEHelp_LoadOptions, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_MemoryCard, kHelp_IfAnswer, 2, kFEHelp_LoadReplay, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_MemoryCard, kHelp_IfAnswer, 3, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_MemoryCard, kFEHelp_OptionMemoryCard, kHelp_End,
    kHelp_IfEntry, kMenuObject_Option_Credits, kFEHelp_OptionCredits, kHelp_End,
    kHelp_End,
    0,
};

// The names of the sound presets.
const char* kSoundPresetNames[6] = {
    "Tasty Mix", "No Speech", "No Music",
    "SFX Only", "Music Only", "No Sound",
};

// The choices of the most boarders in a race.
const char* kMaxBoarderNames[7] = {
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
const char* kControllerLayoutNames[2] = {"(Default)", "(Pro)"};
// What each button does in the two layouts, as tTextIds in the order that cFE3DControllerPopup::draw takes them.
extern const int kControllerTexts[2][18] = {
    {
        kControl_Default, kControl_Crouch, kControl_LateSpin, kControl_Reset, kControl_Start, kControl_Boost,
        kControl_Camera, kControl_ReverseCamera, kControl_Jump, kControl_GrabBoard, kControl_Turn,
        kControl_StickCrouch, kControl_Shove, kControl_PrewindFlips, kControl_PrewindSpins, kControl_PrewindSpins,
        kControl_PrewindFlips, kControl_Tweak,
    },
    {
        kControl_Pro, kControl_PrewindFlips, kControl_PrewindSpins, kControl_ProReset, kControl_ProStart,
        kControl_ProBoost, kControl_ProCamera, kControl_ProReverseCamera, kControl_ProJump, kControl_ProGrabBoard,
        kControl_ProTurn, kControl_ProStickCrouch, kControl_ProShove, kNoControllerText, kNoControllerText,
        kNoControllerText, kNoControllerText, kControl_ProTweak,
    },
};
#endif
