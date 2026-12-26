// The base of the menu screens (fe/fe3dscreen.h: cFE3DScreen, vtable 0x2B0528, 0xB50 bytes; every screen
// constructor calls 0x16C3D0). Role of SSX Tricky's fe/fe3dstate (cFE3DState); only trivial functions pair.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fe3dscreen.h"
#include "bxassert.h"
#include "fe/fe3dscreen.h"
#include "fe/fe3dmodule.h"
#include "object/counternode.h"
#include "render/font.h"
#include "render/graphicsman.h"
#include "bxassert.h"
#include "render/2drender.h"
extern int gEntryIcons[];
extern float gPulseColour[];
float getTweenValue();
#include "main/memcard.h"
#include "main/textids.h"
#include "bx/appman.h"
#include "sound/bxaudio.h"
extern cBXAudio* gpBXAudio;
static inline const t4Matrix& checkAligned(const t4Matrix* m)
{
    ASSERT((reinterpret_cast<int>(m) & 0xF) == 0);
    return *m;
}
extern int gWasCircleShown;
extern int gWasXShown;
extern int gWasSquareShown;
extern int gWasTriangleShown;
int getPairedObject(int id);
void drawTextAligned(cFont* font, float scale, int x, int y, const char* text, int align);
void drawWideTextAligned(cFont* font, float scale, int x, int y, const unsigned short* text, int align);
float tweenFloat(float from, float to);
int findIconObject(int number, int bits);
extern cApplication gApplication;
class cTextTable;
const unsigned short* LOCALE_getstr(cTextTable* table, int id);
int textLength(const unsigned short* text);
void blankForMovie();
void playMovie(const char* name);
void restoreAfterMovie();
float fCos(float angle);
float fSin(float angle);
#include "ui/textblock.h"
#include "input/padcache.h"
#include "math/vector.h"
#include "object/instanceid.h"
#include "render/ps2graphicsman.h"
#include "world/coursedata.h"
extern cPadCache gPadCache;
extern cCourseData gCourseData;
extern int gSelectPrompt[];
extern int gPreviousPrompt[];
extern int gOptionsPrompt[];
struct tInstanceRecord;
tInstanceRecord* findCourseInstance(cCourseData* table, tInstanceId id);
void setLightMats(tLightMats* lights, const t4Vector& ambient, const t4Vector& direction0, const t4Vector& colour0,
                   const t4Vector& direction1, const t4Vector& colour1, const t4Vector& direction2,
                   const t4Vector& colour2);
void copyText(unsigned short* to, const unsigned short* from);
unsigned short* getUnquotedString(int id);
void getTweenTime(float* value, float* period);
void restoreTweenTime(float value, float period);
void shiftTweenTime(float delta, float period);
bool isInTweenWindow(float x, float length, float rate);
// In line, so that the constructor's call goes through the vtable.
static inline void startScreen(cFE3DScreen* screen)
{
    screen->onGainFocus();
}
#endif

INCLUDE_ASM("fe/fe3dscreen", drawTextAligned__FP5cFontfiiPCci);
#ifdef SKIP_ASM
// Draws a text to the left or right of x or about it (tTextAlign).
void drawTextAligned(cFont* font, float scale, int x, int y, const char* text, int align)
{
    switch (align) {
    case kTextAlign_Left:
        font->textf(scale, x, y, text);
        break;
    case kTextAlign_Right:
        font->textf(scale, x - static_cast<int>(font->textExtent(text, 0, 1.0f) * scale), y, text);
        break;
    case kTextAlign_Centre:
        font->textf(scale, x - static_cast<int>(font->textExtent(text, 0, 1.0f) * scale) / 2, y, text);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", drawWideTextAligned__FP5cFontfiiPCUsi);
#ifdef SKIP_ASM
// The same for a wide text.
void drawWideTextAligned(cFont* font, float scale, int x, int y, const unsigned short* text, int align)
{
    switch (align) {
    case kTextAlign_Left:
        font->textf(scale, x, y, text);
        break;
    case kTextAlign_Right:
        font->textf(scale, x - static_cast<int>(font->textExtent(text, 0, 1.0f) * scale), y, text);
        break;
    case kTextAlign_Centre:
        font->textf(scale, x - static_cast<int>(font->textExtent(text, 0, 1.0f) * scale) / 2, y, text);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", findIconObject__Fii);
#ifdef SKIP_ASM
// The object of the number-th entry whose bit is set, -1 for none.
int findIconObject(int number, int bits)
{
    if (bits) {
        int* entry = gEntryIcons;
        do {
            if (bits & 1) {
                if (--number < 0) {
                    return *entry;
                }
            }
            bits >>= 1;
            entry++;
        } while (bits);
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", __11cFE3DScreenP11tFE3DModule);
#ifdef SKIP_ASM
// Descriptive name: cFE3DObject::gainFocus in line.
static inline void focusView(cFE3DModelView* view)
{
    ASSERT(!view->Focused);
    view->Focused = 1;
    view->GainFocusCallback.call(view);
    view->onGainFocus();
}
cFE3DScreen::cFE3DScreen(tFE3DModule* module)
    : cFE3DListBase(gApplication.TimerTick / 60.0f), PulseStart(0.0f), PulseScale(1.0f), IsMessageBoxOpen(0),
        IsHelpHidden(0), IsNoticeShown(0), TweenStart(gApplication.TimerTick / 60.0f)
{
    Module = module;
    RepeatsKeys = 1;
    HelpBeside = 0;
    HelpUnder = 0;
    IsPulseHeld = kFalse;
    EntryLists[0] = 0;
    EntryLists[1] = 0;
    int i;
    for (i = 0; i < 2; i++) {
        focusView(&ModelViews[i]);
        ModelViews[i].DrawEnabled = 1;
    }
    // Read ahead of the loop and tested after it: retail has this dead load here.
    int focused = Focused;
    for (i = 0; i < 3; i++) {
        KeyStates[0][i] = 0;
        KeyStates[1][i] = 0;
        KeyStates[2][i] = 0;
    }
    ASSERT(!focused);
    Focused = 1;
    startScreen(this);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", setKeyRepeat__11cFE3DScreeni);
#ifdef SKIP_ASM
// Sets whether held keys repeat and forgets the keys held; returns the old setting.
int cFE3DScreen::setKeyRepeat(int value)
{
    int previous = RepeatsKeys;
    RepeatsKeys = value;
    for (int i = 0; i < 3; i++) {
        KeyStates[0][i] = 0;
        KeyStates[1][i] = 0;
        KeyStates[2][i] = 0;
    }
    ASSERT(this);
    return previous;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", _$_11cFE3DScreen);
#ifdef SKIP_ASM
// Takes its objects with it.
cFE3DScreen::~cFE3DScreen()
{
    remAllObjects();
}
#endif

INCLUDE_ASM("fe/fe3dscreen", focusScreenCallback);
#ifdef SKIP_ASM
// Gives the screen the focus, and takes the object out of its two model views.
extern "C" void focusScreenCallback(cFE3DObject* object, cFE3DScreen** screen)
{
    ASSERT(!(*screen)->Focused);
    (*screen)->Focused = 1;
    (*screen)->onGainFocus();
    for (int i = 0; i < 2; i++) {
        (*screen)->ModelViews[i].remEntry(object);
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", openMessageBox__11cFE3DScreenP5cFontPCUsT2T2i);
#ifdef SKIP_ASM
// Opens the message box: the message and up to two choices. With `first` X is the first choice and triangle the second,
// otherwise the other way round.
void cFE3DScreen::openMessageBox(cFont* font, const unsigned short* message, const unsigned short* choice0,
                                const unsigned short* choice1, int first)
{
    if (!IsMessageBoxOpen) {
        gWasTriangleShown = isObjectShown(kMenuObject_ButtonTriangle);
        gWasXShown = isObjectShown(kMenuObject_ButtonX);
        gWasSquareShown = isObjectShown(kMenuObject_ButtonSquare);
        gWasCircleShown = isObjectShown(kMenuObject_ButtonCircle);
    }
    hideObject(kMenuObject_ButtonCircle);
    hideObject(kMenuObject_ButtonX);
    hideObject(kMenuObject_ButtonSquare);
    hideObject(kMenuObject_ButtonTriangle);
    hideObject(kMenuObject_MessageTriangle);
    copyText(MessageText, message);
    if (choice0) {
        copyText(MessageText + 0x200, choice0);
    } else {
        MessageText[0x200] = 0;
    }
    if (choice1) {
        copyText(MessageText + 0x240, choice1);
    } else {
        MessageText[0x240] = 0;
    }
    cTextBlock box;
    box.init();
    box.setFont(&Module->LocaleFont);
    box.setRect(-101.0f, -48.0f, 227.0f, 53.0f);
    box.setScale(1.0f, 0.8f);
    box.addText(MessageText);
    box.wrapText();
    if (box.getNumLines() < 4 && box.getWidth() < 0xF0) {
        showObject(kMenuObject_MessageBox);
        hideObject(kMenuObject_WideMessageBox);
        if (first) {
            if (choice0) {
                showObject(kMenuObject_MessageX);
                resetObjectMatrix(-1);
                moveObject(-1, t4Vector(0.0f, 103.0f, 15.0f, 0.0f));
            } else {
                hideObject(kMenuObject_MessageX);
            }
            if (choice1) {
                showObject(kMenuObject_MessageTriangle);
                resetObjectMatrix(-1);
                moveObject(-1, t4Vector(0.0f, 125.0f, 15.0f, 0.0f));
            } else {
                hideObject(kMenuObject_MessageTriangle);
            }
        } else {
            if (choice0) {
                showObject(kMenuObject_MessageTriangle);
                resetObjectMatrix(-1);
                moveObject(-1, t4Vector(0.0f, 103.0f, 15.0f, 0.0f));
            } else {
                hideObject(kMenuObject_MessageTriangle);
            }
            if (choice1) {
                showObject(kMenuObject_MessageX);
                resetObjectMatrix(-1);
                moveObject(-1, t4Vector(0.0f, 125.0f, 15.0f, 0.0f));
            } else {
                hideObject(kMenuObject_MessageX);
            }
        }
    } else {
        hideObject(kMenuObject_MessageBox);
        showObject(kMenuObject_WideMessageBox);
        if (first) {
            if (choice0) {
                showObject(kMenuObject_MessageX);
                resetObjectMatrix(-1);
                moveObject(-1, t4Vector(0.0f, 124.0f, -80.0f, 0.0f));
            } else {
                hideObject(kMenuObject_MessageX);
            }
            if (choice1) {
                showObject(kMenuObject_MessageTriangle);
                resetObjectMatrix(-1);
                moveObject(-1, t4Vector(0.0f, 146.0f, -80.0f, 0.0f));
            } else {
                hideObject(kMenuObject_MessageTriangle);
            }
        } else {
            if (choice0) {
                showObject(kMenuObject_MessageTriangle);
                resetObjectMatrix(-1);
                moveObject(-1, t4Vector(0.0f, 124.0f, -80.0f, 0.0f));
            } else {
                hideObject(kMenuObject_MessageTriangle);
            }
            if (choice1) {
                showObject(kMenuObject_MessageX);
                resetObjectMatrix(-1);
                moveObject(-1, t4Vector(0.0f, 146.0f, -80.0f, 0.0f));
            } else {
                hideObject(kMenuObject_MessageX);
            }
        }
    }
    IsMessageBoxOpen = 1;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", closeMessageBox__11cFE3DScreen);
#ifdef SKIP_ASM
// Puts the message box away and the legend's buttons back as they were.
void cFE3DScreen::closeMessageBox()
{
    if (IsMessageBoxOpen) {
        hideObject(kMenuObject_MessageBox);
        hideObject(kMenuObject_WideMessageBox);
        hideObject(0x168);
        hideObject(kMenuObject_MessageX);
        hideObject(kMenuObject_MessageTriangle);
        if (gWasCircleShown) {
            showObject(kMenuObject_ButtonCircle);
        }
        if (gWasXShown) {
            showObject(kMenuObject_ButtonX);
        }
        if (gWasSquareShown) {
            showObject(kMenuObject_ButtonSquare);
        }
        if (gWasTriangleShown) {
            showObject(kMenuObject_ButtonTriangle);
        }
        IsMessageBoxOpen = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", showNotice__11cFE3DScreenii);
#ifdef SKIP_ASM
// Shows a notice until the next draw hides it again.
void cFE3DScreen::showNotice(int unused, int text)
{
    if (!IsNoticeShown) {
        showObject(kMenuObject_NoticeBox);
        NoticeText = reinterpret_cast<const unsigned short*>(text);
    }
    IsNoticeShown = 1;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", hideNotice__11cFE3DScreen);
#ifdef SKIP_ASM
// Puts the notice away.
void cFE3DScreen::hideNotice()
{
    if (IsNoticeShown) {
        hideObject(kMenuObject_NoticeBox);
    }
    IsNoticeShown = 0;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", showIcons__11cFE3DScreen);
#ifdef SKIP_ASM
// Shows those of the entries' icons that the screen has; hideIcons hides them.
void cFE3DScreen::showIcons()
{
    for (int i = 0; i < 11; i++) {
        int id = gEntryIcons[i];
        if (findObject(id)) {
            showObject(-1);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", hideIcons__11cFE3DScreen);
#ifdef SKIP_ASM
// Hides the pictures of all entries that the screen has.
void cFE3DScreen::hideIcons()
{
    for (int i = 0; i < 11; i++) {
        int id = gEntryIcons[i];
        if (findObject(id)) {
            hideObject(-1);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", hideEntries__11cFE3DScreeni);
#ifdef SKIP_ASM
// Hides a list's entries with their icons.
void cFE3DScreen::hideEntries(int list)
{
    int* entry = EntryLists[list];
    if (entry) {
        while (*entry != -1) {
            hideObject(*entry);
            while (*entry != -1) {
                entry++;
            }
            entry++;
        }
        hideIcons();
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", showEntries__11cFE3DScreeni);
#ifdef SKIP_ASM
// Shows a list's entries with their icons.
void cFE3DScreen::showEntries(int list)
{
    int* entry = EntryLists[list];
    if (entry) {
        while (*entry != -1) {
            showObject(*entry);
            while (*entry != -1) {
                entry++;
            }
            entry++;
        }
        showIcons();
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", addViewObject__11cFE3DScreeniP11cFE3DObject);
#ifdef SKIP_ASM
// Gives an object of its own (a rider, a board) to one of the two model views.
void cFE3DScreen::addViewObject(int index, cFE3DObject* object)
{
    ASSERT(index < 2);
    ModelViews[index].addEntry(object);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", drawModels__11cFE3DScreen);
#ifdef SKIP_ASM
// Draws the two model views.
void cFE3DScreen::drawModels()
{
    for (int i = 0; i < 2; i++) {
        ModelViews[i].draw();
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", draw__11cFE3DScreenP5cFont);
#ifdef SKIP_ASM
// Draws the screen's own things over its models: the message box and the notice.
void cFE3DScreen::draw(cFont* font)
{
    float width = gPS2GraphicsMan.FrameWidth;
    float height = gPS2GraphicsMan.FrameHeight;
    gGraphicsMan.SetViewportWindow(0.0f, 0.0f, width, height);
    gGraphicsMan.setOrtho(-width * 0.5f, -height * 0.5f, width, height, 1.0f, 7500.0f);
    tDrawMatrix* matrix = gGraphicsMan.CurrentView;
    matrix->identity();
    gPS2GraphicsMan.setView(*matrix);
    {
        tRGB white(1.0f, 1.0f, 1.0f);
        gShapeRenderer.setColour(white);
    }
    if (IsMessageBoxOpen) {
        gGraphicsMan.SetDrawLayer(kFELayer_MessageText);
        cTextBlock box;
        box.init();
        box.setFont(&Module->LocaleFont);
        box.setRect(-101.0f, -48.0f, 227.0f, 53.0f);
        box.setScale(1.0f, 0.8f);
        box.Centred = 0;
        box.RightAligned = 0;
        box.setCentred(1);
        box.addText(MessageText);
        box.wrapText();
        if (box.getNumLines() >= 4 || box.getWidth() >= 0xF0) {
            box.setRect(-150.0f, -48.0f, 330.0f, 53.0f);
            box.wrapText();
        }
        box.drawCentred();
        if (MessageText[0x240]) {
            box.init();
            box.setFont(&Module->LocaleFont);
            if (isObjectShown(kMenuObject_WideMessageBox)) {
                box.setRect(60.0f, 32.0f, 63.0f, 1.0f);
            } else {
                box.setRect(0.0f, 17.0f, 63.0f, 1.0f);
            }
            box.setScale(1.0f, 1.0f);
            box.addText(MessageText + 0x200);
            box.RightAligned = 0;
            box.setLineFlags(0, 1);
            box.drawCentred();
            box.init();
            box.setFont(&Module->LocaleFont);
            if (isObjectShown(kMenuObject_WideMessageBox)) {
                box.setRect(60.0f, 49.0f, 63.0f, 1.0f);
            } else {
                box.setRect(0.0f, 34.0f, 63.0f, 1.0f);
            }
            box.setScale(1.0f, 1.0f);
            box.addText(MessageText + 0x240);
            box.RightAligned = 0;
            box.setLineFlags(0, 1);
            box.drawCentred();
        } else {
            box.init();
            box.setFont(&Module->LocaleFont);
            if (isObjectShown(kMenuObject_WideMessageBox)) {
                box.setRect(60.0f, 32.0f, 63.0f, 1.0f);
            } else {
                box.setRect(0.0f, 17.0f, 63.0f, 1.0f);
            }
            box.setScale(1.0f, 1.0f);
            box.addText(MessageText + 0x200);
            box.RightAligned = 0;
            box.setLineFlags(0, 1);
            box.drawCentred();
        }
        gGraphicsMan.SetDrawLayer(kFELayer_MessageShade);
        gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
        gGraphicsMan.BoarderRenderSetTexture(-1, 1);
        gShapeRenderer.setColour(0.3f, 0.0f, 0.0f, 0.0f);
        gShapeRenderer.drawRect(-256.0f, -224.0f, 512.0f, 448.0f);
    }
    // hideNotice clears IsNoticeShown, so the text of a notice is never drawn.
    hideNotice();
    if (IsNoticeShown) {
        gGraphicsMan.SetDrawLayer(kFELayer_Fade);
        cTextBlock notice;
        notice.init();
        notice.setFont(&Module->LocaleFont);
        notice.setRect(-137.0f, -35.0f, 295.0f, 70.0f);
        notice.setScale(1.0f, 1.0f);
        notice.setCentred(1);
        notice.setRightAligned(0);
        notice.addText(NoticeText);
        notice.wrapText();
        notice.drawCentred();
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", drawHelpColumn__11cFE3DScreenPCiiiiiffi);
#ifdef SKIP_ASM
// Descriptive name: whether a help group's id isn't the screen's choice.
static inline int isOtherHelpChoice(const int* id, cFE3DScreen* screen)
{
    return *id != screen->getHelpChoice();
}

// Draws one column of a screen's help text. The list has text ids and, below zero, commands (the text's scale, its
// alignment, and whether the group of items that follows is left out), each group ending in kHelp_End, and another
// after the last.
void cFE3DScreen::drawHelpColumn(const int* list, int x, int y, int width, int height, float scale,
    float heightScale, int dim)
{
    if (!list) {
        return;
    }
    cTextBlock box;
    int i = 0;
    int raised = 0;
    int skip;
    box.init();
    box.setFont(&Module->LocaleFont);
    box.setRect(x, y, width, height);
    box.setScale(scale, heightScale);
    if (dim) {
        tARGB colour;
        tARGB& c = colour;
        c.A = 0.3f;
        c.R = 1.0f;
        c.G = 1.0f;
        c.B = 1.0f;
        box.TextColour = colour;
    }
    while (list[i] != kHelp_End) {
        skip = 0;
        switch (list[i]) {
        case kHelp_Scale:
            i++;
            if (list[i] != kHelp_End) {
                scale = list[i] * (1.0f / 256.0f);
                i++;
                if (list[i] != kHelp_End) {
                    box.setScale(scale, list[i] * (1.0f / 256.0f));
                }
            }
            break;
        case kHelp_IfEntry: {
            int chosen = getCursorId(Module->Player);
            i++;
            skip = chosen != list[i];
            break;
        }
        case kHelp_IfLockedIndented:
            box.ShiftX = 20.0f;
            raised = 1;
        case kHelp_IfLocked: {
            int chosen = getCursorId(Module->Player);
            i++;
            if (chosen != list[i] || !isChoiceLocked()) {
                skip = 1;
            }
            break;
        }
        case kHelp_IfOpenIndented:
            box.ShiftX = 20.0f;
            raised = 1;
        case kHelp_IfOpen: {
            int chosen = getCursorId(Module->Player);
            i++;
            if (chosen != list[i] || isChoiceLocked()) {
                skip = 1;
            }
            break;
        }
        case kHelp_AlignRight:
            box.Centred = 0;
            box.RightAligned = 1;
            break;
        case kHelp_Centre:
            box.RightAligned = 0;
            box.Centred = 1;
            break;
        case kHelp_AlignLeft:
            box.Centred = 0;
            box.RightAligned = 0;
            break;
        case kHelp_IfAnswer: {
            i++;
            skip = isOtherHelpChoice(&list[i], this);
            break;
        }
        default:
            box.addText(getUnquotedString(list[i]));
            break;
        }
        i++;
        if (skip) {
            while (list[i++] != kHelp_End) {
            }
        }
    }
    box.wrapText();
    if (raised) {
        box.drawVCentred();
    } else {
        box.drawCentred();
    }
    box.ShiftX = 0.0f;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", drawHelp__11cFE3DScreen);
#ifdef SKIP_ASM
// Draws the screen's help: its two lists, and under the menus the button legend.
void cFE3DScreen::drawHelp()
{
    gGraphicsMan.SetDrawLayer(kFELayer_Text);
    drawHelpColumn(HelpBeside, -139, -61, 191, 97, 1.0f, 0.75f, 0);
    if (isObjectShown(kMenuObject_HelpPart0)) {
        gGraphicsMan.SetDrawLayer(kFELayer_Help);
        drawHelpColumn(HelpUnder, -211, 170, 344, 40, 0.8f, 0.65f, 0);
    }
    if (ScreenId && ScreenId != kFEScreen_Load) {
        gGraphicsMan.SetDrawLayer(kFELayer_Help);
        if (!IsMessageBoxOpen) if (!IsHelpHidden) {
            if (isChoiceLocked() || isSelectDisabled()) {
                drawHelpColumn(gSelectPrompt, 0, 164, 227, 20, 1.0f, 1.0f, 1);
            } else {
                drawHelpColumn(gSelectPrompt, 0, 164, 227, 20, 1.0f, 1.0f, 0);
            }
            if (isSecondPromptEnabled()) {
                drawHelpColumn(gPreviousPrompt, 0, 181, 227, 20, 1.0f, 1.0f, 0);
            } else {
                drawHelpColumn(gPreviousPrompt, 0, 181, 227, 20, 1.0f, 1.0f, 1);
            }
            if (static_cast<unsigned int>(ScreenId - kFEScreen_Flipbook) < 2 || (IsPulseHeld == 1 && IsPulseHeldHigh == 1)) {
                drawHelpColumn(gOptionsPrompt, 0, 198, 227, 20, 1.0f, 1.0f, 1);
            } else {
                drawHelpColumn(gOptionsPrompt, 0, 198, 227, 20, 1.0f, 1.0f, 0);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", func_0016DC58__11cFE3DScreen);
#ifdef SKIP_ASM
// Empty: nothing overrides it.
void cFE3DScreen::func_0016DC58()
{
}
#endif

INCLUDE_ASM("fe/fe3dscreen", process__11cFE3DScreen);
#ifdef SKIP_ASM
// The screen's update: its models, then the input for the screen or for its model views. Returns a tFEAnswer.
int cFE3DScreen::process()
{
    Module->updateObjects();
    Module->updateCamera();
    for (int i = 0; i < 2; i++) {
        ModelViews[i].update();
    }
    int buttons = getInput(Module->Player);
    if (Focused) {
        return input(buttons);
    }
    for (int j = 0; j < 2; j++) {
        ModelViews[j].input(buttons);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", remAllObjects__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::remAllObjects()
{
    Module->Objects.remAll();
}
#endif

INCLUDE_ASM("fe/fe3dscreen", hasObject__11cFE3DScreeni);
#ifdef SKIP_ASM
// Whether the screen has an object.
int cFE3DScreen::hasObject(int id)
{
    return Module->Objects.find(id) != 0;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", findObject__11cFE3DScreeni);
#ifdef SKIP_ASM
// One of the screen's objects by its number; -1 for the one last looked for.
cFE3DObject* cFE3DScreen::findObject(int id)
{
    if (id == -1) {
        return getCurrentObject();
    }
    cFE3DLink* node = Module->Objects.find(id);
    if (node) {
        return node->Object;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", findObjectNode__11cFE3DScreeni);
#ifdef SKIP_ASM
cFE3DLink* cFE3DScreen::findObjectNode(int id)
{
    return Module->Objects.find(id);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", getCurrentObject__11cFE3DScreen);
#ifdef SKIP_ASM
// The object that was looked for or added last.
cFE3DObject* cFE3DScreen::getCurrentObject()
{
    return Module->Objects.Current->Object;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", getCursorObject__11cFE3DScreeni);
#ifdef SKIP_ASM
cFE3DObject* cFE3DScreen::getCursorObject(int index)
{
    return Module->Objects.Selected[index]->Object;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", activate__11cFE3DScreen);
#ifdef SKIP_ASM
// Starts the screen: its objects are made again and it fades in.
void cFE3DScreen::activate()
{
    cFE3DScreen* screen = Module->CurrentScreen;
    Module->FadeState = kFEFade_In;
    screen->TweenStart = getTweenValue();
    Module->Objects.remAll();
    addScreenEntries();
    navigate(0, 0, 1);
    IdleFrames = 0;
    animate();
}
#endif

INCLUDE_ASM("fe/fe3dscreen", checkIdleTimeout__11cFE3DScreeni);
#ifdef SKIP_ASM
// Plays the film once nobody has touched a pad for so many frames.
void cFE3DScreen::checkIdleTimeout(int frames)
{
    if (IdleFrames >= frames) {
        gpBXAudio->FrontEndPurge();
        blankForMovie();
        playMovie("data/video/ssx_5_7.mpc");
        restoreAfterMovie();
        gpBXAudio->FrontEndLoad();
        IdleFrames = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", getObjectPosition2D__11cFE3DScreeniPiT2);
#ifdef SKIP_ASM
// An object's place on the screen: its matrix's Z is across, Y is up.
void cFE3DScreen::getObjectPosition2D(int id, int* x, int* y)
{
    cFE3DObject* object = findObject(id);
    *x = static_cast<int>(object->Matrix.M[3][2]);
    *y = static_cast<int>(object->Matrix.M[3][1]);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", getObjectPosition__11cFE3DScreeniPiT2T2);
#ifdef SKIP_ASM
// In the menus' terms: x is the world's z, y its y and z its x.
void cFE3DScreen::getObjectPosition(int id, int* x, int* y, int* z)
{
    cFE3DObject* object = findObject(id);
    *x = static_cast<int>(object->Matrix.M[3][2]);
    *y = static_cast<int>(object->Matrix.M[3][1]);
    *z = static_cast<int>(object->Matrix.M[3][0]);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", getObjectTranslation__11cFE3DScreeniR6t4vect);
#ifdef SKIP_ASM
// Where it is in the world.
void cFE3DScreen::getObjectTranslation(int id, t4vect& out)
{
    tDrawMatrix& m = findObject(id)->Matrix;
    out = t4Vector(m.M[3][0], m.M[3][1], m.M[3][2], m.M[3][3]);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", setObjectPosition2D__11cFE3DScreeniii);
#ifdef SKIP_ASM
// x and y as in getObjectPosition.
void cFE3DScreen::setObjectPosition2D(int id, int x, int y)
{
    cFE3DObject* object = findObject(id);
    object->Matrix.M[3][2] = static_cast<float>(x);
    object->Matrix.M[3][1] = static_cast<float>(y);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", setObjectPosition__11cFE3DScreeniiii);
#ifdef SKIP_ASM
void cFE3DScreen::setObjectPosition(int id, int x, int y, int z)
{
    cFE3DObject* object = findObject(id);
    object->Matrix.M[3][2] = static_cast<float>(x);
    object->Matrix.M[3][1] = static_cast<float>(y);
    object->Matrix.M[3][0] = static_cast<float>(z);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", placeObject__11cFE3DScreeniRC6t4vect);
#ifdef SKIP_ASM
// The same as setObjectTranslation.
void cFE3DScreen::placeObject(int id, const t4vect& v)
{
    tDrawMatrix& m = findObject(id)->Matrix;
    m.M[3][0] = v.x();
    m.M[3][1] = v.y();
    m.M[3][2] = v.z();
    m.M[3][3] = v.w();
}
#endif

INCLUDE_ASM("fe/fe3dscreen", resetObjectMatrix__11cFE3DScreeni);
#ifdef SKIP_ASM
// Puts an object back where the world has it.
void cFE3DScreen::resetObjectMatrix(int id)
{
    cFE3DObject* object = findObject(id);
    object->Matrix = *reinterpret_cast<const tDrawMatrix*>(&checkAligned(&object->Instance->m_fmTransform));
}
#endif

INCLUDE_ASM("fe/fe3dscreen", setObjectIdentity__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::setObjectIdentity(int id)
{
    findObject(id)->Matrix.identity();
}
#endif

INCLUDE_ASM("fe/fe3dscreen", translateObject__11cFE3DScreenifff);
#ifdef SKIP_ASM
// Moves an object by an amount, in its own axes.
void cFE3DScreen::translateObject(int id, float a, float b, float c)
{
    cFE3DObject* object = findObject(id);
    t4Matrix m(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    t4Vector position(c, b, a, 1.0f);
    m.Rows[3].Vector.X = position.x();
    m.Rows[3].Vector.Y = position.y();
    m.Rows[3].Vector.Z = position.z();
    m.Rows[3].Vector.W = position.w();
    reinterpret_cast<t4Matrix&>(object->Matrix) *= m;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", setObjectTranslation__11cFE3DScreeniRC6t4vect);
#ifdef SKIP_ASM
void cFE3DScreen::setObjectTranslation(int id, const t4vect& v)
{
    tDrawMatrix& m = findObject(id)->Matrix;
    m.M[3][0] = v.x();
    m.M[3][1] = v.y();
    m.M[3][2] = v.z();
    m.M[3][3] = v.w();
}
#endif

INCLUDE_ASM("fe/fe3dscreen", scaleObject__11cFE3DScreenif);
#ifdef SKIP_ASM
void cFE3DScreen::scaleObject(int id, float scale)
{
    cFE3DObject* object = findObject(id);
    t4Matrix m(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    m.Rows[0].Vector.X = scale;
    m.Rows[1].Vector.Y = scale;
    m.Rows[2].Vector.Z = scale;
    reinterpret_cast<t4Matrix&>(object->Matrix) *= m;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", rotateObject__11cFE3DScreeniRC6t4vectf);
#ifdef SKIP_ASM
// Turns an object about an axis.
void cFE3DScreen::rotateObject(int id, const t4vect& axis, float angle)
{
    cFE3DObject* object = findObject(id);
    t4Matrix& matrix = reinterpret_cast<t4Matrix&>(object->Matrix);
    ASSERT(axis.w() == 0.0f);
    float s;
    float c;
    fSinCos(angle, &s, &c);
    float t = 1.0f - c;
    float x = axis.x();
    float y = axis.y();
    float z = axis.z();
    float tx = t * x;
    float ty = t * y;
    float tz = t * z;
    float sx = s * x;
    float sy = s * y;
    float sz = s * z;
    t4Matrix m(tx * x + c, tx * y + sz, tx * z - sy, 0.0f, ty * x - sz, ty * y + c, ty * z + sx, 0.0f,
               tz * x + sy, tz * y - sx, tz * z + c, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    matrix *= m;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", renderObject__11cFE3DScreeniPC10tLightMats);
#ifdef SKIP_ASM
// Draws one object at once, with these lights.
void cFE3DScreen::renderObject(int id, const tLightMats* lights)
{
    findObject(id)->render(lights);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", renderInstanceAt__11cFE3DScreeniRC8t4Vector);
#ifdef SKIP_ASM
// Draws an instance at a place, unturned and fully lit.
void cFE3DScreen::renderInstanceAt(int id, const t4Vector& position)
{
    tInstanceId ref;
    ref.Section = id >> 8;
    ref.Index = id & 0xFF;
    tInstanceRecord* inst = findCourseInstance(&gCourseData, ref);
    float(*rows)[4] = reinterpret_cast<float(*)[4]>(inst);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            float& element = (&rows[0][0])[i * 4 + j];
            element = i == j ? 1.0f : 0.0f;
        }
    }
    tDrawMatrix matrix;
    matrix.identity();
    matrix.M[3][0] = position.Vector.X;
    matrix.M[3][1] = position.Vector.Y;
    matrix.M[3][2] = position.Vector.Z;
    matrix.M[3][3] = position.Vector.W;
    tLightMats lights;
    setLightMats(&lights, t4Vector(1.0f, 1.0f, 1.0f, 1.0f), t4Vector(1.0f, 0.0f, 0.0f, 1.0f),
                 t4Vector(0.0f, 0.0f, 0.0f, 0.0f), t4Vector(1.0f, 0.0f, 0.0f, 1.0f), t4Vector(0.0f, 0.0f, 0.0f, 0.0f),
                 t4Vector(1.0f, 0.0f, 0.0f, 1.0f), t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
    renderInstance(&gCourseData, reinterpret_cast<tInstanceRecord*>(&inst->Id),
                  reinterpret_cast<const t4Matrix*>(&matrix), &lights);
}

#endif

INCLUDE_ASM("fe/fe3dscreen", rotatePoint__11cFE3DScreenPfT1f);
#ifdef SKIP_ASM
// Turns a point about the origin.
void cFE3DScreen::rotatePoint(float* x, float* y, float angle)
{
    float c = fCos(angle);
    float s = fSin(angle);
    float x0 = *x;
    float y0 = *y;
    *x = x0 * c + y0 * s;
    *y = y0 * c - x0 * s;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", addObject__11cFE3DScreenii);
#ifdef SKIP_ASM
// Adds an object to the screen, drawn in a layer.
void cFE3DScreen::addObject(int id, int layer)
{
    Module->Objects.add(id);
    findObjectNode(id)->Layer = layer;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", addPlayingObject__11cFE3DScreenii);
#ifdef SKIP_ASM
// The same, with its animation played once.
void cFE3DScreen::addPlayingObject(int id, int layer)
{
    addObject(id, layer);
    findObject(id)->PlayFlags = kPlay_Forward;
    findObject(id)->playRange(1.0f, -1.0f, 4.0f);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", addLoopingObject__11cFE3DScreenii);
#ifdef SKIP_ASM
// The same, with its animation played over and over.
void cFE3DScreen::addLoopingObject(int id, int layer)
{
    addObject(id, layer);
    findObject(id)->PlayFlags = kPlay_LoopForward | kPlay_Forward;
    findObject(id)->playRange(1.0f, -1.0f, 4.0f);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", addHiddenObject__11cFE3DScreenii);
#ifdef SKIP_ASM
// The same, but it is not shown yet.
void cFE3DScreen::addHiddenObject(int id, int layer)
{
    addObject(id, layer);
    hideObject(-1);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", addLinkedObject__11cFE3DScreeniiiiiiiiiii);
#ifdef SKIP_ASM
// Adds an entry of a menu, with its neighbours for the cursor.
void cFE3DScreen::addLinkedObject(int id, int left, int right, int up, int down, int e, int f, int g, int h, int i, int j)
{
    addObject(id, kFELayer_Entries);
    cFE3DObject* node = getCurrentObject();
    node->Left = left;
    node->Right = right;
    node->Up = up;
    node->Down = down;
    node->UnknownDC = e;
    node->UnknownE0 = f;
    node->UnknownE4 = g;
    node->UnknownE8 = h;
    node->UnknownD4 = i;
    node->UnknownD8 = j;
    node->HasNeighbours = 1;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", enableObject__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::enableObject(int id)
{
    findObject(id)->Flags &= ~kObject_Disabled;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", disableObject__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::disableObject(int id)
{
    findObject(id)->Flags |= kObject_Disabled;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", showObject__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::showObject(int id)
{
    findObject(id)->Flags |= kObject_Shown;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", hideObject__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::hideObject(int id)
{
    findObject(id)->Flags &= ~kObject_Shown;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", isObjectShown__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::isObjectShown(int id)
{
    if (findObject(id)) {
        return findObject(id)->Flags & kObject_Shown;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", undimObject__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::undimObject(int id)
{
    findObject(id)->Flags &= ~kObject_Dimmed;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", dimObject__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::dimObject(int id)
{
    findObject(id)->Flags |= kObject_Dimmed;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", showObjects__11cFE3DScreenPi);
#ifdef SKIP_ASM
// Shows the objects of a list that ends with -1.
void cFE3DScreen::showObjects(int* ids)
{
    while (*ids != -1) {
        showObject(*ids++);
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", hideObjects__11cFE3DScreenPi);
#ifdef SKIP_ASM
void cFE3DScreen::hideObjects(int* ids)
{
    while (*ids != -1) {
        hideObject(*ids++);
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", setEntries__11cFE3DScreenPiii);
#ifdef SKIP_ASM
// Sets a player's menu: the list has a group for each entry, the entry's object first and then those shown while it is
// chosen. last: the number of the last entry to take, -1 for all.
void cFE3DScreen::setEntries(int* list, int side, int last)
{
    EntryLists[side] = list;
    int i = 0;
    while (last < 0 || last >= i) {
        int id = getEntry(i, side);
        if (id == -1) {
            break;
        }
        if (!hasObject(id)) {
            int previous = getEntry(i - 1, side);
            if (previous == -1) {
                if (last == previous) {
                    previous = getLastEntry(side);
                } else {
                    previous = getEntry(last, side);
                }
            }
            int next = getEntry(i + 1, side);
            if (next == -1) {
                next = getEntry(0, side);
            }
            addLinkedObject(id, previous, next, 0, 0, 0, 0, 0, 0, 0, 0);
        }
        i++;
    }
    while (*list != -1) {
        list++;
        int flags = 8;
        int first = 1;
        while (*list != -1) {
            ASSERT(flags < 0x10);
            if (first) {
                addHiddenObject(*list, 9);
            } else {
                addHiddenObject(*list, kFELayer_Icons);
            }
            first = 0;
            list++;
        }
        list++;
    }
    SaysScreenName = kTrue;
    selectEntry(*EntryLists[side], side);
    highlightEntry(*EntryLists[side], side);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", highlightEntry__11cFE3DScreenii);
#ifdef SKIP_ASM
// Shows what goes with a chosen entry, dimmed if the entry is.
void cFE3DScreen::highlightEntry(int id, int list)
{
    if (EntryLists[list]) {
        int isDimmed = findObject(id)->Flags & kObject_Dimmed;
        for (int* entry = getEntryObjects(id, list); *entry != -1; entry++) {
            showObject(*entry);
            if (isDimmed) {
                dimObject(*entry);
            } else {
                undimObject(*entry);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", getPairedObject__Fi);
#ifdef SKIP_ASM
// What stands in for a locked course or rider, -1 for none.
int getPairedObject(int id)
{
    int result = -1;
    switch (id) {
    case kMenuObject_Course_Snowdream:
        result = kMenuObject_Locked_Snowdream;
        break;
    case kMenuObject_Course_ElysiumAlps:
        result = kMenuObject_Locked_ElysiumAlps;
        break;
    case kMenuObject_Course_Mesablanca:
        result = kMenuObject_Locked_Mesablanca;
        break;
    case kMenuObject_Course_MerquryCity:
        result = kMenuObject_Locked_MerquryCity;
        break;
    case kMenuObject_Course_TokyoMegaplex:
        result = kMenuObject_Locked_TokyoMegaplex;
        break;
    case kMenuObject_Course_Untracked:
        result = kMenuObject_Locked_Untracked;
        break;
    case kMenuObject_Course_Pipedream:
        result = kMenuObject_Locked_Pipedream;
        break;
    case kMenuObject_Course_AlohaIceJam:
        result = kMenuObject_Locked_AlohaIceJam;
        break;
    case kMenuObject_Rider_Jurgen:
        result = kMenuObject_Locked_Jurgen;
        break;
    case kMenuObject_Rider_JP:
        result = kMenuObject_Locked_JP;
        break;
    case kMenuObject_Rider_Zoe:
        result = kMenuObject_Locked_Zoe;
        break;
    case kMenuObject_Rider_Hiro:
        result = kMenuObject_Locked_Hiro;
        break;
    }
    return result;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", unhighlightEntry__11cFE3DScreenii);
#ifdef SKIP_ASM
// Hides what goes with an entry and gives it its own size back.
void cFE3DScreen::unhighlightEntry(int id, int list)
{
    resetObjectMatrix(id);
    int other = getPairedObject(id);
    if (other >= 0) {
        resetObjectMatrix(other);
    }
    int icon = findIconObject(getEntryIndex(id, list), EntryIcons);
    if (icon >= 0) {
        resetObjectMatrix(icon);
    }
    if (EntryLists[list]) {
        for (int* entry = getEntryObjects(id, list); *entry != -1; entry++) {
            hideObject(*entry);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", getLastEntry__11cFE3DScreeni);
#ifdef SKIP_ASM
// The last entry of a list.
int cFE3DScreen::getLastEntry(int list)
{
    int last = -1;
    int* entry = EntryLists[list];
    while (*entry != -1) {
        last = *entry;
        while (*entry != -1) {
            entry++;
        }
        entry++;
    }
    return last;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", getSpeechList__11cFE3DScreen);
#ifdef SKIP_ASM
// Which of the narrator's lists is the screen's, a tFESpeech.
int cFE3DScreen::getSpeechList()
{
    switch (ScreenId) {
    case kFEScreen_Start:
        return kFESpeech_Start;
    case kFEScreen_Mode:
        return kFESpeech_Mode;
    case kFEScreen_Player:
        return kFESpeech_Player;
    case kFEScreen_CharSelect:
        return kFESpeech_CharSelect;
    case kFEScreen_CharCustom:
        return kFESpeech_CharCustom;
    case kFEScreen_TrackSelect:
        return kFESpeech_TrackSelect;
    case kFEScreen_Options:
        return kFESpeech_Options;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", getEntryGroup__11cFE3DScreenii);
#ifdef SKIP_ASM
// Where the group of an entry starts, by its position.
int* cFE3DScreen::getEntryGroup(int index, int list)
{
    int* entry = EntryLists[list];
    for (int i = 0; i < index && *entry != -1; i++) {
        while (*entry != -1) {
            entry++;
        }
        entry++;
    }
    return entry;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", getEntryObjects__11cFE3DScreenii);
#ifdef SKIP_ASM
// The objects that go with an entry.
int* cFE3DScreen::getEntryObjects(int id, int list)
{
    int* entry = EntryLists[list];
    while (*entry != -1) {
        if (*entry == id) {
            return entry + 1;
        }
        while (*entry != -1) {
            entry++;
        }
        entry++;
    }
    return entry;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", getEntry__11cFE3DScreenii);
#ifdef SKIP_ASM
// The entry at a position, -1 past the end.
int cFE3DScreen::getEntry(int index, int list)
{
    if (index >= 0) {
        return *getEntryGroup(index, list);
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", getEntryIndex__11cFE3DScreenii);
#ifdef SKIP_ASM
// The position of an entry.
int cFE3DScreen::getEntryIndex(int id, int list)
{
    int* entry = EntryLists[list];
    if (!entry) {
        entry = EntryLists[0];
    }
    int i;
    for (i = 0; *entry != id && *entry != -1; i++) {
        while (*entry != -1) {
            entry++;
        }
        entry++;
    }
    return i;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", getCursorId__11cFE3DScreeni);
#ifdef SKIP_ASM
// The object a player's cursor is on.
int cFE3DScreen::getCursorId(int index)
{
    return getCursorObject(index)->Id;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", rotateObjectAboutX__11cFE3DScreenif);
#ifdef SKIP_ASM
// Turns an object about the world's X axis.
void cFE3DScreen::rotateObjectAboutX(int id, float angle)
{
    tDrawMatrix* m = &findObject(id)->Matrix;
    t3Vector position(m->M[3][0], m->M[3][1], m->M[3][2]);
    rotateObject(-1, t4Vector(1.0f, 0.0f, 0.0f, 0.0f), angle);
    float c = fCos(angle);
    float s = fSin(angle);
    setObjectTranslation(-1, t4Vector(0.0f, c * position.Vector.Y + s * position.Vector.Z,
                               c * position.Vector.Z - s * position.Vector.Y, 0.0f));
}
#endif

INCLUDE_ASM("fe/fe3dscreen", swingObject__11cFE3DScreeniff);
#ifdef SKIP_ASM
// Swings an object about a point 400 above and 100 beside, as the tween's time goes.
void cFE3DScreen::swingObject(int id, float from, float to)
{
    if (findObject(id)) {
        resetObjectMatrix(-1);
        tDrawMatrix& m = findObject(-1)->Matrix;
        t4Vector v(m.M[3][0], m.M[3][1], m.M[3][2], m.M[3][3]);
        v.Vector.Z -= 100.0f;
        v.Vector.Y -= 400.0f;
        float angle = tweenFloat(from, to);
        rotatePoint(&v.Vector.Y, &v.Vector.Z, angle);
        v.Vector.Z += 100.0f;
        v.Vector.Y += 400.0f;
        setObjectTranslation(-1, v);
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", moveObject__11cFE3DScreeniRC8t4Vector);
#ifdef SKIP_ASM
// Puts an object at an offset from its place in the world.
void cFE3DScreen::moveObject(int id, const t4Vector& delta)
{
    if (findObject(id)) {
        resetObjectMatrix(-1);
        tDrawMatrix& m = findObject(-1)->Matrix;
        t4Vector position(m.M[3][0], m.M[3][1], m.M[3][2], m.M[3][3]);
        setObjectTranslation(-1, position + delta);
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", offsetObject__11cFE3DScreeniRC8t4Vector);
#ifdef SKIP_ASM
// Moves an object on from where it is.
void cFE3DScreen::offsetObject(int id, const t4Vector& delta)
{
    if (findObject(id)) {
        tDrawMatrix& m = findObject(-1)->Matrix;
        t4Vector position(m.M[3][0], m.M[3][1], m.M[3][2], m.M[3][3]);
        setObjectTranslation(-1, position + delta);
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", slideObject__11cFE3DScreeniPCfi);
#ifdef SKIP_ASM
// Slides an object in from an offset, or out to it, as the tween's time goes.
void cFE3DScreen::slideObject(int id, const float* offset, int in)
{
    if (findObject(id)) {
        if (in) {
            float x = tweenFloat(offset[0], 0.0f);
            float y = tweenFloat(offset[1], 0.0f);
            float z = tweenFloat(offset[2], 0.0f);
            moveObject(-1, t4Vector(x, y, z, 0.0f));
        } else {
            float x = tweenFloat(0.0f, offset[0]);
            float y = tweenFloat(0.0f, offset[1]);
            float z = tweenFloat(0.0f, offset[2]);
            moveObject(-1, t4Vector(x, y, z, 0.0f));
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", setObjectAlpha__11cFE3DScreenif);
#ifdef SKIP_ASM
void cFE3DScreen::setObjectAlpha(int id, float value)
{
    cFE3DObject* object = findObject(id);
    if (object) {
        object->Alpha = value;
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", setObjectColour__11cFE3DScreeniRC11tFE3DColour);
#ifdef SKIP_ASM
// Gives an object a colour in place of the light's.
void cFE3DScreen::setObjectColour(int id, const tFE3DColour& colour)
{
    cFE3DObject* object = findObject(id);
    if (object) {
        object->Colour = colour;
        object->HasColour = 1;
        object->Colour.scale(128.0f);
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", clearObjectColour__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::clearObjectColour(int id)
{
    cFE3DObject* object = findObject(id);
    if (object) {
        object->HasColour = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", blend__11tFE3DColourRC11tFE3DColourT1f);
#ifdef SKIP_ASM
// The colour between two: t is -1 for the first and 1 for the second.
tFE3DColour& tFE3DColour::blend(const tFE3DColour& from, const tFE3DColour& to, float t)
{
    float a = (to.A - from.A) * 0.5f * t + (to.A + from.A) * 0.5f;
    float r = (to.R - from.R) * 0.5f * t + (to.R + from.R) * 0.5f;
    float g = (to.G - from.G) * 0.5f * t + (to.G + from.G) * 0.5f;
    float b = (to.B - from.B) * 0.5f * t + (to.B + from.B) * 0.5f;
    A = a;
    R = r;
    G = g;
    B = b;
    return *this;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", animate__11cFE3DScreen);
#ifdef SKIP_ASM
// 97.50%: agrees with retail when run; the registers of the pointers to the two colours differ.
// The screens' animation: the backdrop's two copies, which slide by with the second fading out, and the pulse of the
// item under the cursor.
void cFE3DScreen::animate()
{
    setTweenClock(gApplication.TimerTick / 60.0f);
    float wave;
    for (int i = 0; i < 2; i++) {
        if (isInTweenWindow(0.0f, 4.0f, 0.0f)) {
            float value;
            float period;
            getTweenTime(&value, &period);
            shiftTweenTime(0.0f, 4.0f);
            wave = 1.0f - fSin(tweenFloat(0.0f, 6.2831855f));
            wave *= 0.5f;
            ASSERT(!(wave < 0.0f) && !(wave > 1.0f));
            float offset = -tweenFloat(i * 0.5f * 100.0f, (i + 1) * 0.5f * 100.0f);
            float alpha;
            if (i == 1) {
                alpha = tweenFloat(1.0f, 0.0f);
            } else {
                alpha = 1.0f;
            }
            moveObject((i << 24) | kMenuObject_Backdrop0, t4Vector(offset, 0.0f, 14.0f, 0.0f));
            setObjectAlpha(-1, alpha);
            moveObject((i << 24) | kMenuObject_Backdrop1, t4Vector(offset, 0.0f, 14.0f, 0.0f));
            setObjectAlpha(-1, alpha);
            moveObject((i << 24) | kMenuObject_Backdrop2, t4Vector(offset, 0.0f, 16.0f, 0.0f));
            setObjectAlpha(-1, alpha);
            moveObject((i << 24) | kMenuObject_Backdrop3, t4Vector(offset, 0.0f, 16.0f, 0.0f));
            setObjectAlpha(-1, alpha);
            restoreTweenTime(value, period);
        }
    }
    if (isInTweenWindow(PulseStart, 5.0f, 0.0f)) {
        float value;
        float period;
        getTweenTime(&value, &period);
        shiftTweenTime(PulseStart, 5.0f);
        tFE3DColour& cursorColour = *reinterpret_cast<tFE3DColour*>(gPulseColour);
        wave = fSin(tweenFloat(0.0f, 6.2831855f) * 4.0f);
        tFE3DColour colour;
        tFE3DColour from;
        tFE3DColour to;
        from.set(1.0f, 1.0f, 0.8f, 0.0f);
        to.set(1.0f, 1.0f, 0.8f, 0.7529412f);
        colour.blend(from, to, wave);
        cursorColour = colour;
        int id = getCursorId(Module->Player);
        if (IsPulseHeld) {
            if (IsPulseHeldHigh) {
                wave = 1.0f;
            } else {
                wave = -1.0f;
            }
        } else {
            wave = fSin(tweenFloat(0.0f, 6.2831855f) * 4.0f);
        }
        wave = (wave + 1.0f) / 11.0f + 1.01f;
        resetObjectMatrix(id);
        scaleObject(-1, wave);
        int other = getPairedObject(id);
        if (other >= 0) {
            if (findObject(other)) {
                resetObjectMatrix(other);
                scaleObject(-1, wave);
            }
        }
        int number = findIconObject(getEntryIndex(id, Module->Player), EntryIcons);
        resetObjectMatrix(number);
        scaleObject(-1, wave);
        int* linked = getEntryObjects(id, Module->Player);
        if (*linked >= 0) {
            resetObjectMatrix(*linked);
            scaleObject(-1, wave);
        }
        PulseScale = wave;
        restoreTweenTime(value, period);
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", func_0016FD88__11cFE3DScreen);
#ifdef SKIP_ASM
// Empty; nothing calls it.
void cFE3DScreen::func_0016FD88()
{
}
#endif

INCLUDE_ASM("fe/fe3dscreen", changeCursor__11cFE3DScreenii);
#ifdef SKIP_ASM
// Moves a cursor to another entry.
void cFE3DScreen::changeCursor(int id, int list)
{
    unhighlightEntry(getCursorId(list), list);
    setCursorObject(id, list);
    highlightEntry(getCursorId(list), list);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", selectEntry__11cFE3DScreenii);
#ifdef SKIP_ASM
// Puts a cursor on an entry; the first time, the narrator says the screen's name.
void cFE3DScreen::selectEntry(int id, int list)
{
    setCursorObject(id, list);
    highlightEntry(getCursorId(list), list);
    if (SaysScreenName && ScreenId != kFEScreen_TrackSelect) {
        SaysScreenName = kFalse;
        gpBXAudio->SayFrontEndLine(getSpeechList(), 0);
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", setCursorObject__11cFE3DScreenii);
#ifdef SKIP_ASM
// Moves a player's cursor, and starts the pulse of the entry again.
void cFE3DScreen::setCursorObject(int id, int list)
{
    Module->Objects.setCursor(id, list);
    PulseStart = gApplication.TimerTick / 60.0f - StartTime;
    PulseScale = 1.0f;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", getIconObject__11cFE3DScreenii);
#ifdef SKIP_ASM
// The icon of the number-th entry.
int cFE3DScreen::getIconObject(int number, int bits)
{
    int index = -1;
    while (number) {
        index++;
        number -= bits & 1;
        bits >>= 1;
    }
    return gEntryIcons[index];
}
#endif

INCLUDE_ASM("fe/fe3dscreen", addCommonObjects__11cFE3DScreeni);
#ifdef SKIP_ASM
// Adds what every screen has: the notice, the moving backdrop and the legend's buttons.
void cFE3DScreen::addCommonObjects(int type)
{
    addHiddenObject(kMenuObject_NoticeBox, kFELayer_MessageText);
    for (int i = 0; i < 2; i++) {
        addObject((i << 24) | kMenuObject_Backdrop0, i);
        addObject((i << 24) | kMenuObject_Backdrop1, i);
        addObject((i << 24) | kMenuObject_Backdrop2, i);
        addObject((i << 24) | kMenuObject_Backdrop3, i);
    }
    addObject(kMenuObject_ButtonTriangle, kFELayer_Help);
    addObject(kMenuObject_ButtonSquare, kFELayer_Help);
    addObject(kMenuObject_ButtonX, kFELayer_Help);
    addHiddenObject(kMenuObject_ButtonCircle, kFELayer_Help);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", addScreenObjects__11cFE3DScreenii);
#ifdef SKIP_ASM
// Adds the common objects, the help's backdrop, the menu's with its icons, and the message box.
void cFE3DScreen::addScreenObjects(int hasMenu, int icons)
{
    EntryIcons = icons;
    addCommonObjects(hasMenu);
    addObject(kMenuObject_HelpPart0, kFELayer_HelpPanel);
    addObject(kMenuObject_HelpPart1, kFELayer_HelpPanel);
    if (hasMenu == 1) {
        addObject(kMenuObject_MenuPart0, kFELayer_Scene);
        addObject(kMenuObject_MenuPart1, kFELayer_Scene);
        if (icons) {
            int* entry = gEntryIcons;
            do {
                if (icons & 1) {
                    addObject(*entry, kFELayer_Icons);
                }
                icons >>= 1;
                entry++;
            } while (icons);
        }
    }
    addHiddenObject(kMenuObject_MessageBox, kFELayer_MessageBox);
    addHiddenObject(kMenuObject_WideMessageBox, kFELayer_MessageBox);
    addHiddenObject(0x168, kFELayer_MessageText);
    addHiddenObject(kMenuObject_MessageX, kFELayer_MessageText);
    addHiddenObject(kMenuObject_MessageTriangle, kFELayer_MessageText);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", countBits__11cFE3DScreeni);
#ifdef SKIP_ASM
// How many bits are set.
int cFE3DScreen::countBits(int bits)
{
    int count = 0;
    while (bits) {
        count += bits & 1;
        bits >>= 1;
    }
    return count;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", filterButtons__11cFE3DScreenii);
#ifdef SKIP_ASM
// Leaves out the directions when two or more are held, and the same for the other buttons.
#define MENU_BUTTONS (PAD_SQUARE | PAD_TRIANGLE | PAD_CIRCLE | PAD_START | PAD_SELECT | PAD_X)

int cFE3DScreen::filterButtons(int buttons, int held)
{
    if (countBits(held & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT)) >= 2) {
        buttons &= ~static_cast<unsigned int>(PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT);
    }
    if (countBits(held & MENU_BUTTONS) >= 2) {
        buttons &= ~static_cast<unsigned int>(MENU_BUTTONS);
    }
    return buttons;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", readInput__11cFE3DScreeni);
#ifdef SKIP_ASM
// Reads the pads for one player, or for all with -1: what was pressed, with a repeat while a direction is held.
void cFE3DScreen::readInput(int player)
{
    int pressed = 0;
    int held = 0;
    cPadDevice* pad;
    if (gPadCache.GetPad(0)->Connected && (!Module->HasSecondPlayer || gPadCache.GetPad(1)->Connected)) {
        if (player == -1) {
            for (int i = 0; i < gPadCache.NumPads; i++) {
                pad = gPadCache.GetPad(i);
                pressed |= pad->Buttons & ~pad->LastButtons;
                held |= pad->Buttons;
            }
        } else {
            pad = gPadCache.GetPad(player);
            pressed = pad->Buttons & ~pad->LastButtons;
            held = pad->Buttons;
        }
        if (RepeatsKeys) {
            int slot = player + 1;
            if (held == KeyStates[0][slot]) {
                if (gApplication.TimerTick - KeyStates[1][slot] >= 8) {
                    KeyStates[1][slot] = gApplication.TimerTick;
                    pressed |= held;
                }
            } else {
                KeyStates[0][slot] = held & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT);
                KeyStates[1][slot] = gApplication.TimerTick + 0x17;
            }
        }
        pressed = filterButtons(pressed, held);
    }
    KeyStates[2][player + 1] = pressed;
    int any = KeyStates[2][0] & (PAD_SQUARE | PAD_TRIANGLE | PAD_SELECT);
    KeyStates[2][1] |= any;
    KeyStates[2][2] |= any;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", getInput__11cFE3DScreeni);
#ifdef SKIP_ASM
// What a player pressed; -1 for either.
int cFE3DScreen::getInput(int index)
{
    return KeyStates[2][index + 1];
}
#endif

INCLUDE_ASM("fe/fe3dscreen", inputMenu__11cFE3DScreeni);
#ifdef SKIP_ASM
// Moves the cursor by a player's input (-1 for either) and counts the idle frames; returns the buttons.
int cFE3DScreen::inputMenu(int player)
{
    int buttons = getInput(player);
    if (buttons) {
        IdleFrames = 0;
    }
    IdleFrames++;
    if (!ScreenId) {
        checkIdleTimeout(30 * 60);
    }
    if (!Module->Objects.IsEmpty) {
        if (player == -1) {
            navigate(buttons, 0, 0);
        } else {
            navigate(buttons, player, 0);
        }
    }
    return buttons;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", sayEntry__11cFE3DScreeni);
#ifdef SKIP_ASM
// Says the line of the entry under a player's cursor; -1 for the module's player.
void cFE3DScreen::sayEntry(int player)
{
    reinterpret_cast<cSpeechSys*>(gpBXAudio)->ClearAndPurge(0);
    if (player == -1) {
        int value = getEntryIndex(getCursorId(Module->Player), 0) + 1;
        gpBXAudio->SayFrontEndLine(getSpeechList(), value);
    } else {
        int list = getSpeechList();
        int value = getEntryIndex(getCursorId(player), player);
        gpBXAudio->SayFrontEndLine(list, value + 1);
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", navigate__11cFE3DScreeniii);
#ifdef SKIP_ASM
// Moves a player's cursor by the buttons to the next entry that isn't disabled; with skip, on past the dimmed ones
// too.
void cFE3DScreen::navigate(int buttons, int player, int skip)
{
    int current = getCursorId(player);
    int first = current;
    int steps = 0;
    int next = 0;
    for (;;) {
        if (buttons == PAD_DPAD_LEFT || buttons == PAD_LJOY_LEFT) {
            next = getCursorObject(player)->Left;
        } else if (buttons == PAD_DPAD_RIGHT || buttons == PAD_LJOY_RIGHT) {
            next = getCursorObject(player)->Right;
        } else if (buttons == PAD_DPAD_UP || buttons == PAD_LJOY_UP) {
            next = getCursorObject(player)->Up;
        } else if (buttons == PAD_DPAD_DOWN || buttons == PAD_LJOY_DOWN) {
            next = getCursorObject(player)->Down;
        }
        if (next) {
            if (next == current) {
                break;
            }
            if (!steps) {
                gpBXAudio->PlayCharacterMove();
            }
            current = next;
            unhighlightEntry(getCursorId(player), player);
            selectEntry(next, player);
            highlightEntry(getCursorId(player), player);
            if (next == first && steps > 0) {
                return;
            }
        }
        if (!(buttons & (PAD_LEFT | PAD_RIGHT))) {
            if ((getCursorObject(player)->Flags & kObject_Dimmed) || (getCursorObject(player)->Flags & kObject_Disabled)) {
                buttons = PAD_DPAD_RIGHT;
            }
        }
        steps++;
        if (!(getCursorObject(player)->Flags & kObject_Disabled)) {
            if (!skip) {
                return;
            }
            if (!(getCursorObject(player)->Flags & kObject_Dimmed)) {
                return;
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", changeScreen__11cFE3DScreenii);
#ifdef SKIP_ASM
// Chooses the next screen; -1 is the player whose screen this is.
void cFE3DScreen::changeScreen(int screen, int value)
{
    if (screen == kFEScreen_Options) {
        value = 0;
    }
    if (value < 0) {
        value = Module->Player;
    }
    Module->setNextScreen(screen, value);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", getUnquotedText__11cFE3DScreeni);
#ifdef SKIP_ASM
// A text without its quotation marks.
unsigned short* cFE3DScreen::getUnquotedText(int id)
{
    unsigned short* text = const_cast<unsigned short*>(
        LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), id));
    if (*text == '"') {
        text++;
    }
    int length = textLength(text);
    if (length && text[length - 1] == '"') {
        text[length - 1] = 0;
    }
    return text;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", resetPulseColour__Fv);
#ifdef SKIP_ASM
// Back to the light yellow that the entry under the cursor pulses in.
void resetPulseColour()
{
    gPulseColour[0] = 1.0f;
    gPulseColour[1] = 1.0f;
    gPulseColour[2] = 0.8f;
    gPulseColour[3] = 0.0f;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", ScreenSetColour__9c2DRenderRC4tRGB);
#ifdef SKIP_ASM
void c2DRender::ScreenSetColour(const tRGB& colour)
{
    setColour(colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", screenSetTexture__FP12cGraphicsManii);
#ifdef SKIP_ASM
void screenSetTexture(cGraphicsMan* graphics, int textureId, int context)
{
    if (textureId < 0) {
        gPS2GraphicsMan.SetTexture(-1, context);
    } else {
        gPS2GraphicsMan.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("fe/fe3dscreen", screenSetDrawLayer__FP12cGraphicsMani);
#ifdef SKIP_ASM
void screenSetDrawLayer(cGraphicsMan* graphics, int layer)
{
    gPS2GraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", screenSetBlendMode__FP12cGraphicsMani);
#ifdef SKIP_ASM
void screenSetBlendMode(cGraphicsMan* graphics, int value)
{
    gPS2GraphicsMan.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", ScreenSetViewportWindow__12cGraphicsManffff);
#ifdef SKIP_ASM
void cGraphicsMan::ScreenSetViewportWindow(float x, float y, float w, float h)
{
    ViewportStack[mViewportStackIdx].X = x;
    ViewportStack[mViewportStackIdx].Y = y;
    ViewportStack[mViewportStackIdx].W = w;
    ViewportStack[mViewportStackIdx].H = h;
    gPS2GraphicsMan.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", resetIdleFrames__11cFE3DScreen);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "fe3dscreen.h".
#endif

INCLUDE_ASM("fe/fe3dscreen", addIdleFrames__11cFE3DScreeni);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "fe3dscreen.h".
#endif

INCLUDE_ASM("fe/fe3dscreen", setHelpLists__11cFE3DScreenPCiT1);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "fe3dscreen.h".
#endif

INCLUDE_ASM("fe/fe3dscreen", releasePulse__11cFE3DScreen);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "fe3dscreen.h".
#endif

INCLUDE_ASM("fe/fe3dscreen", holdPulseLow__11cFE3DScreen);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "fe3dscreen.h".
#endif

INCLUDE_ASM("fe/fe3dscreen", holdPulseHigh__11cFE3DScreen);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "fe3dscreen.h".
#endif

INCLUDE_ASM("fe/fe3dscreen", restartTween__11cFE3DScreen);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "fe3dscreen.h".
#endif

INCLUDE_ASM("fe/fe3dscreen", input__11cFE3DScreeni);
#ifdef SKIP_ASM
// Hands the buttons to onInput while the screen has the focus.
int cFE3DScreen::input(int arg)
{
    if (Focused) {
        return onInput(arg);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", onInput__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::onInput(int arg)
{
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", onLoseFocus__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::onLoseFocus()
{
}
#endif

INCLUDE_ASM("fe/fe3dscreen", onGainFocus__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::onGainFocus()
{
}
#endif

INCLUDE_ASM("fe/fe3dscreen", loseFocus__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::loseFocus()
{
    ASSERT(Focused);
    Focused = 0;
    onLoseFocus();
}
#endif

INCLUDE_ASM("fe/fe3dscreen", gainFocus__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::gainFocus()
{
    ASSERT(!Focused);
    Focused = 1;
    onGainFocus();
}
#endif

INCLUDE_ASM("fe/fe3dscreen", hasFocus__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::hasFocus()
{
    return Focused;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", clearFocus__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::clearFocus()
{
    Focused = 0;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", addScreenEntries__11cFE3DScreen);
#ifdef SKIP_ASM
// A screen adds its own objects here; without one of its own, the menu and the first eight pictures.
void cFE3DScreen::addScreenEntries()
{
    addScreenObjects(1, 0xFF);
}
#endif

INCLUDE_ASM("fe/fe3dscreen", deactivate__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::deactivate()
{
}
#endif

INCLUDE_ASM("fe/fe3dscreen", getPulseScale__11cFE3DScreen);
#ifdef SKIP_ASM
// How large the entry under the cursor is drawn now.
float cFE3DScreen::getPulseScale()
{
    return PulseScale;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", isChoiceLocked__11cFE3DScreen);
#ifdef SKIP_ASM
// Whether the entry can't be chosen yet; each screen answers for itself.
int cFE3DScreen::isChoiceLocked()
{
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", getHelpChoice__11cFE3DScreen);
#ifdef SKIP_ASM
// The number that the help lists' kHelp_IfAnswer groups are compared with: those with another one aren't shown.
int cFE3DScreen::getHelpChoice()
{
    return -1;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", setHelpHidden__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::setHelpHidden(int value)
{
    IsHelpHidden = value;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", isSecondPromptEnabled__11cFE3DScreen);
#ifdef SKIP_ASM
// Whether the legend shows the way back as possible.
int cFE3DScreen::isSecondPromptEnabled()
{
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", isSelectDisabled__11cFE3DScreen);
#ifdef SKIP_ASM
// Whether the legend shows X as not possible.
int cFE3DScreen::isSelectDisabled()
{
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dscreen", _$_13cFE3DListBase);
#ifdef SKIP_ASM
cFE3DListBase::~cFE3DListBase()
{
}
#endif

INCLUDE_ASM("fe/fe3dscreen", screenFreeBlock);
#ifdef SKIP_ASM
// Frees a block to the pool it came from.
extern "C" void screenFreeBlock(void* block)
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
int gEntryIcons[11] = { 260, 429, 428, 427, 426, 425, 424, 423, 423, 423, 423 };

int gSelectPrompt[4] = { kHelp_AlignRight, kFEPrompt_Select, kHelp_End, kHelp_End };

int gPreviousPrompt[4] = { kHelp_AlignRight, kFEPrompt_Previous, kHelp_End, kHelp_End };

int gOptionsPrompt[4] = { kHelp_AlignRight, kFEPrompt_Options, kHelp_End, kHelp_End };

float gPulseColour[4] = { 0 };
#endif

#ifdef SKIP_ASM
// The unit's uninitialised data.
int gWasCircleShown;
int gWasXShown;
int gWasSquareShown;
int gWasTriangleShown;
#endif
