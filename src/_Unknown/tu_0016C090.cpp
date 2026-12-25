// The base of the menu screens (fe/fe3dscreen.h: cFE3DScreen, vtable 0x2B0528, 0xB50 bytes; every screen
// constructor calls 0x16C3D0). Role of SSX Tricky's fe/fe3dstate (cFE3DState); only trivial functions pair.
#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "fe/fe3dscreen.h"
#include "render/font.h"
#include "render/unknown295e90.h"
#include "bxassert.h"
#include "render/unknown337fe8.h"
extern int D_00280EC8[];
extern float D_00280F28[];
float getTweenValue();
#include "main/memcard.h"
#include "bx/appman.h"
#include "sound/bxaudio.h"
extern cBXAudio* gpBXAudio;
static inline const t4Matrix& checkAligned(const t4Matrix* m)
{
    ASSERT((reinterpret_cast<int>(m) & 0xF) == 0);
    return *m;
}
extern char D_002B0468[];
extern int D_002C5B88;
extern int D_002C5B8C;
extern int D_002C5B90;
extern int D_002C5B94;
int func_0016EF88(int id);
void drawTextAligned(cFont* font, int x, int y, const char* text, int align, float scale);
void drawWideTextAligned(cFont* font, int x, int y, const unsigned short* text, int align, float scale);
float tweenFloat(float from, float to);
int func_0016C390(int number, int bits);
extern cApplication D_002852F8;
class cUnknownTextTable;
const unsigned short* func_00234E80(cUnknownTextTable* table, int id);
int textLength(const unsigned short* text);
void blankForMovie();
void playMovie(const char* name);
void restoreAfterMovie();
float fCos(float angle);
float fSin(float angle);
#include "_Unknown/tu_0019AA08.h"
#include "input/padcache.h"
#include "math/vector.h"
#include "object/instanceid.h"
#include "render/ps2graphicsman.h"
#include "object/objunknown346488.h"
extern cPadCache gPadCache;
extern cCourseData gCourseData;
extern int D_00280EF8[];
extern int D_00280F08[];
extern int D_00280F18[];
struct tInstanceRecord;
tInstanceRecord* findCourseInstance(cCourseData* table, tInstanceId id);
void setLightMats(tLightMats* lights, const t4Vector* ambient, const t4Vector* direction0, const t4Vector* colour0,
                   const t4Vector* direction1, const t4Vector* colour1, const t4Vector* direction2,
                   const t4Vector* colour2);
void func_0019A7F8(unsigned short* to, const unsigned short* from);
unsigned short* func_0019A998(int id);
void getTweenTime(float* value, float* period);
void restoreTweenTime(float value, float period);
void shiftTweenTime(float delta, float period);
bool isInTweenWindow(float x, float length, float rate);
// In line, so that the constructor's call goes through the vtable.
static inline void startScreen(cFE3DScreen* screen)
{
    screen->func_00170A08();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", drawTextAligned__FP5cFontiiPCcif);
#ifdef SKIP_ASM
void drawTextAligned(cFont* font, int x, int y, const char* text, int align, float scale)
{
    switch (align) {
    case 0:
        font->textf(scale, x, y, text);
        break;
    case 1:
        font->textf(scale, x - static_cast<int>(font->textExtent(text, 0, 1.0f) * scale), y, text);
        break;
    case 2:
        font->textf(scale, x - static_cast<int>(font->textExtent(text, 0, 1.0f) * scale) / 2, y, text);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", drawWideTextAligned__FP5cFontiiPCUsif);
#ifdef SKIP_ASM
void drawWideTextAligned(cFont* font, int x, int y, const unsigned short* text, int align, float scale)
{
    switch (align) {
    case 0:
        font->textf(scale, x, y, text);
        break;
    case 1:
        font->textf(scale, x - static_cast<int>(font->textExtent(text, 0, 1.0f) * scale), y, text);
        break;
    case 2:
        font->textf(scale, x - static_cast<int>(font->textExtent(text, 0, 1.0f) * scale) / 2, y, text);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016C390__Fii);
#ifdef SKIP_ASM
int func_0016C390(int number, int bits)
{
    if (bits) {
        int* entry = D_00280EC8;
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

INCLUDE_ASM("_Unknown/tu_0016C090", __11cFE3DScreenP11tFE3DModule);
#ifdef SKIP_ASM
// 60.10%: checked against the assembly; the behaviour is the same; retail counts the two views up where ours counts
// down, reads the mark before writing it, and the registers
cFE3DScreen::cFE3DScreen(tFE3DModule* module)
{
    Unknown8 = 0.0f;
    UnknownC = 1.0f;
    Unknown10 = 0;
    Unknown14 = 0;
    Unknown518 = 0;
    Unknown0 = D_002852F8.Unknown6DC / 60.0f;
    UnknownB3C = module;
    Unknown544 = 1;
    UnknownB28 = 0;
    UnknownB2C = 0;
    UnknownB30 = 0;
    UnknownB14[0] = 0;
    UnknownB14[1] = 0;
    UnknownB48 = D_002852F8.Unknown6DC / 60.0f;
    for (int i = 0; i < 2; i++) {
        cFE3DModelView* view = &Unknown550[i];
        view->Unknown18 = 1;
        view->UnknownCallback0.call(view);
        view->onGainFocus();
        view->Unknown44 = 1;
    }
    for (int j = 0; j < 3; j++) {
        Unknown520[0][j] = 0;
        Unknown520[1][j] = 0;
        Unknown520[2][j] = 0;
    }
    UnknownB10 = 1;
    startScreen(this);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016C598__11cFE3DScreeni);
#ifdef SKIP_ASM
// 50.85%: checked against the assembly; the behaviour is the same; retail walks one pointer for the three arrays
int cFE3DScreen::func_0016C598(int value)
{
    int previous = Unknown544;
    ASSERT(previous != value);
    Unknown544 = value;
    for (int i = 0; i < 3; i++) {
        Unknown520[0][i] = 0;
        Unknown520[1][i] = 0;
        Unknown520[2][i] = 0;
    }
    return previous;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", _$_11cFE3DScreen);
#ifdef SKIP_ASM
cFE3DScreen::~cFE3DScreen()
{
    func_0016DD50();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016C668);
#ifdef SKIP_ASM
// 74.82%: checked against the assembly; the behaviour is the same; retail reads the mark before writing it and
// loads the pointer once less
// Marks the screen, lets it react and tells its two model views.
extern "C" void func_0016C668(int value, cFE3DScreen** screen)
{
    (*screen)->UnknownB10 = 1;
    (*screen)->func_00170A08();
    for (int i = 0; i < 2; i++) {
        reinterpret_cast<cFE3DModelView*>(reinterpret_cast<char*>(*screen) + 0x550)[i].remEntry(value);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", openMessageBox__11cFE3DScreenP5cFontPCUsT2T2i);
#ifdef SKIP_ASM
// 97.96%: checked against the assembly; the behaviour is the same; the text buffer is addressed from the screen
// where ours takes its start, the frame and the registers
// Opens the message box: the message and up to two choices, `first` choosing which of the two places is the first.
void cFE3DScreen::openMessageBox(cFont* font, const unsigned short* message, const unsigned short* choice0,
                                const unsigned short* choice1, int first)
{
    if (!Unknown10) {
        D_002C5B94 = isObjectShown(0x358);
        D_002C5B8C = isObjectShown(0x359);
        D_002C5B90 = isObjectShown(0x35B);
        D_002C5B88 = isObjectShown(0x35A);
    }
    hideObject(0x35A);
    hideObject(0x359);
    hideObject(0x35B);
    hideObject(0x358);
    hideObject(0x161);
    unsigned short* text = reinterpret_cast<unsigned short*>(Unknown18);
    func_0019A7F8(text, message);
    if (choice0) {
        func_0019A7F8(text + 0x200, choice0);
    } else {
        text[0x200] = 0;
    }
    if (choice1) {
        func_0019A7F8(text + 0x240, choice1);
    } else {
        text[0x240] = 0;
    }
    cUnknown19AA08 box;
    box.func_0019AE30();
    box.func_0019AF18(reinterpret_cast<cFont*>(&UnknownB3C->Unknown400));
    box.func_0019AF40(-101.0f, -48.0f, 227.0f, 53.0f);
    box.func_0019B0B8(1.0f, 0.8f);
    box.func_0019AF58(text);
    box.func_0019B0E0();
    if (box.func_0019B358() < 4 && box.func_0019B388() < 0xF0) {
        showObject(0x348);
        hideObject(0x324);
        if (first) {
            if (choice0) {
                showObject(0x169);
                resetObjectMatrix(-1);
                moveObject(-1, t4Vector(0.0f, 103.0f, 15.0f, 0.0f));
            } else {
                hideObject(0x169);
            }
            if (choice1) {
                showObject(0x161);
                resetObjectMatrix(-1);
                moveObject(-1, t4Vector(0.0f, 125.0f, 15.0f, 0.0f));
            } else {
                hideObject(0x161);
            }
        } else {
            if (choice0) {
                showObject(0x161);
                resetObjectMatrix(-1);
                moveObject(-1, t4Vector(0.0f, 103.0f, 15.0f, 0.0f));
            } else {
                hideObject(0x161);
            }
            if (choice1) {
                showObject(0x169);
                resetObjectMatrix(-1);
                moveObject(-1, t4Vector(0.0f, 125.0f, 15.0f, 0.0f));
            } else {
                hideObject(0x169);
            }
        }
    } else {
        hideObject(0x348);
        showObject(0x324);
        if (first) {
            if (choice0) {
                showObject(0x169);
                resetObjectMatrix(-1);
                moveObject(-1, t4Vector(0.0f, 124.0f, -80.0f, 0.0f));
            } else {
                hideObject(0x169);
            }
            if (choice1) {
                showObject(0x161);
                resetObjectMatrix(-1);
                moveObject(-1, t4Vector(0.0f, 146.0f, -80.0f, 0.0f));
            } else {
                hideObject(0x161);
            }
        } else {
            if (choice0) {
                showObject(0x161);
                resetObjectMatrix(-1);
                moveObject(-1, t4Vector(0.0f, 124.0f, -80.0f, 0.0f));
            } else {
                hideObject(0x161);
            }
            if (choice1) {
                showObject(0x169);
                resetObjectMatrix(-1);
                moveObject(-1, t4Vector(0.0f, 146.0f, -80.0f, 0.0f));
            } else {
                hideObject(0x169);
            }
        }
    }
    Unknown10 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", closeMessageBox__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::closeMessageBox()
{
    if (Unknown10) {
        hideObject(0x348);
        hideObject(0x324);
        hideObject(0x168);
        hideObject(0x169);
        hideObject(0x161);
        if (D_002C5B88) {
            showObject(0x35A);
        }
        if (D_002C5B8C) {
            showObject(0x359);
        }
        if (D_002C5B90) {
            showObject(0x35B);
        }
        if (D_002C5B94) {
            showObject(0x358);
        }
        Unknown10 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", showNotice__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::showNotice(int a, int value)
{
    if (!Unknown518) {
        showObject(0x2000348);
        Unknown51C = value;
    }
    Unknown518 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", hideNotice__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::hideNotice()
{
    if (Unknown518) {
        hideObject(0x2000348);
    }
    Unknown518 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CCC0__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016CCC0()
{
    for (int i = 0; i < 11; i++) {
        int id = D_00280EC8[i];
        if (findObject(id)) {
            showObject(-1);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CD30__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016CD30()
{
    for (int i = 0; i < 11; i++) {
        int id = D_00280EC8[i];
        if (findObject(id)) {
            hideObject(-1);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", hideEntries__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::hideEntries(int list)
{
    int* entry = UnknownB14[list];
    if (entry) {
        while (*entry != -1) {
            hideObject(*entry);
            while (*entry != -1) {
                entry++;
            }
            entry++;
        }
        func_0016CD30();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", showEntries__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::showEntries(int list)
{
    int* entry = UnknownB14[list];
    if (entry) {
        while (*entry != -1) {
            showObject(*entry);
            while (*entry != -1) {
                entry++;
            }
            entry++;
        }
        func_0016CCC0();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", addViewObject__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::addViewObject(int index, int value)
{
    ASSERT(index < 2);
    Unknown550[index].addEntry(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CF38__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016CF38()
{
    for (int i = 0; i < 2; i++) {
        Unknown550[i].func_00168BD8();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CF98__11cFE3DScreeni);
#ifdef SKIP_ASM
// 91.51%: checked against the assembly; the behaviour is the same; registers, the frame, and the order of the box
// flags' stores
// Draws the screen's own things over its models: the message box and the notice.
void cFE3DScreen::func_0016CF98(int arg)
{
    float width = D_002913B0.Unknown240;
    float height = D_002913B0.Unknown244;
    D_00295E90.SetViewportWindow(0.0f, 0.0f, width, height);
    D_00295E90.setOrtho(-width * 0.5f, -height * 0.5f, width, height, 1.0f, 7500.0f);
    tDrawMatrix* matrix = D_00295E90.Unknown3D4;
    matrix->identity();
    D_002913B0.setView(*matrix);
    {
        tRGB white;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        gShapeRenderer.setColour(white);
    }
    if (Unknown10) {
        unsigned short* text = reinterpret_cast<unsigned short*>(Unknown18);
        D_00295E90.SetDrawLayer(0x12);
        cUnknown19AA08 box;
        box.func_0019AE30();
        box.func_0019AF18(reinterpret_cast<cFont*>(&UnknownB3C->Unknown400));
        box.func_0019AF40(-101.0f, -48.0f, 227.0f, 53.0f);
        box.func_0019B0B8(1.0f, 0.8f);
        box.Unknown1420 = 0;
        box.Unknown1424 = 0;
        box.func_0019AF58(text);
        box.Unknown1420 = 1;
        box.func_0019B0E0();
        if (box.func_0019B358() >= 4 || box.func_0019B388() >= 0xF0) {
            box.func_0019AF40(-150.0f, -48.0f, 330.0f, 53.0f);
            box.func_0019B0E0();
        }
        box.func_0019AC28();
        if (text[0x240]) {
            box.func_0019AE30();
            box.func_0019AF18(reinterpret_cast<cFont*>(&UnknownB3C->Unknown400));
            if (isObjectShown(0x324)) {
                box.func_0019AF40(60.0f, 32.0f, 63.0f, 1.0f);
            } else {
                box.func_0019AF40(0.0f, 17.0f, 63.0f, 1.0f);
            }
            box.func_0019B0B8(1.0f, 1.0f);
            box.func_0019AF58(text + 0x200);
            box.Unknown1424 = 1;
            box.Unknown1420 = 0;
            box.func_0019AC28();
            box.func_0019AE30();
            box.func_0019AF18(reinterpret_cast<cFont*>(&UnknownB3C->Unknown400));
            if (isObjectShown(0x324)) {
                box.func_0019AF40(60.0f, 49.0f, 63.0f, 1.0f);
            } else {
                box.func_0019AF40(0.0f, 34.0f, 63.0f, 1.0f);
            }
            box.func_0019B0B8(1.0f, 1.0f);
            box.func_0019AF58(text + 0x240);
            box.Unknown1424 = 1;
            box.Unknown1420 = 0;
            box.func_0019AC28();
        } else {
            box.func_0019AE30();
            box.func_0019AF18(reinterpret_cast<cFont*>(&UnknownB3C->Unknown400));
            if (isObjectShown(0x324)) {
                box.func_0019AF40(60.0f, 32.0f, 63.0f, 1.0f);
            } else {
                box.func_0019AF40(0.0f, 17.0f, 63.0f, 1.0f);
            }
            box.func_0019B0B8(1.0f, 1.0f);
            box.func_0019AF58(text + 0x200);
            box.Unknown1424 = 1;
            box.Unknown1420 = 0;
            box.func_0019AC28();
        }
        D_00295E90.SetDrawLayer(0x10);
        D_00295E90.func_0011ED48(3);
        D_00295E90.func_0011ECD8(-1, 1);
        gShapeRenderer.Colour.A = 0.3f;
        gShapeRenderer.Colour.R = 0.0f;
        gShapeRenderer.Colour.G = 0.0f;
        gShapeRenderer.Colour.B = 0.0f;
        gShapeRenderer.drawRect(-256.0f, -224.0f, 512.0f, 448.0f);
    }
    hideNotice();
    if (Unknown518) {
        D_00295E90.SetDrawLayer(0x13);
        cUnknown19AA08 notice;
        notice.func_0019AE30();
        notice.func_0019AF18(reinterpret_cast<cFont*>(&UnknownB3C->Unknown400));
        notice.func_0019AF40(-137.0f, -35.0f, 295.0f, 70.0f);
        notice.func_0019B0B8(1.0f, 1.0f);
        notice.Unknown1420 = 1;
        notice.Unknown1424 = 0;
        notice.func_0019AF58(reinterpret_cast<const unsigned short*>(Unknown51C));
        notice.func_0019B0E0();
        notice.func_0019AC28();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", drawHelpColumn__11cFE3DScreenPCiiiiiiff);
#ifdef SKIP_ASM
// 93.89%: checked against the assembly; the behaviour is the same; registers, and how the dimmed colour is stored
// Draws one column of a screen's help text. The list has text ids and, below zero, commands (the text's scale, its
// alignment, and whether the group of items that follows is left out), each group ending in -999, and another -999
// after the last.
void cFE3DScreen::drawHelpColumn(const int* list, int x, int y, int width, int height, int dim, float scale,
                                float lineHeight)
{
    if (!list) {
        return;
    }
    cUnknown19AA08 box;
    int i = 0;
    int raised = 0;
    box.func_0019AE30();
    box.func_0019AF18(reinterpret_cast<cFont*>(&UnknownB3C->Unknown400));
    box.func_0019AF40(x, y, width, height);
    box.func_0019B0B8(scale, lineHeight);
    if (dim) {
        tARGB colour;
        colour.A = 0.3f;
        colour.R = 1.0f;
        colour.G = 1.0f;
        colour.B = 1.0f;
        box.Unknown1430 = colour;
    }
    while (list[i] != -999) {
        int skip = 0;
        switch (list[i]) {
        case -2:
            i++;
            if (list[i] != -999) {
                float size = list[i] * (1.0f / 256.0f);
                i++;
                if (list[i] != -999) {
                    box.func_0019B0B8(size, list[i] * (1.0f / 256.0f));
                }
            }
            break;
        case -3: {
            int chosen = getCursorId(UnknownB3C->Unknown46C);
            i++;
            skip = chosen != list[i];
            break;
        }
        case -5:
            box.Unknown1448 = 20.0f;
            raised = 1;
        case -4: {
            int chosen = getCursorId(UnknownB3C->Unknown46C);
            i++;
            if (chosen != list[i] || !func_00170AB0()) {
                skip = 1;
            }
            break;
        }
        case -7:
            box.Unknown1448 = 20.0f;
            raised = 1;
        case -6: {
            int chosen = getCursorId(UnknownB3C->Unknown46C);
            i++;
            if (chosen != list[i] || func_00170AB0()) {
                skip = 1;
            }
            break;
        }
        case -8:
            box.Unknown1420 = 0;
            box.Unknown1424 = 1;
            break;
        case -9:
            box.Unknown1424 = 0;
            box.Unknown1420 = 1;
            break;
        case -10:
            box.Unknown1420 = 0;
            box.Unknown1424 = 0;
            break;
        case -11: {
            i++;
            int current = func_00170AB8();
            skip = list[i] != current;
            break;
        }
        default:
            box.func_0019AF58(func_0019A998(list[i]));
            break;
        }
        i++;
        if (skip) {
            while (list[i++] != -999) {
            }
        }
    }
    box.func_0019B0E0();
    if (raised) {
        box.func_0019AD50();
    } else {
        box.func_0019AC28();
    }
    box.Unknown1448 = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", drawHelp__11cFE3DScreen);
#ifdef SKIP_ASM
// 86.51%: checked against the assembly; the behaviour is the same; retail loads two words where ours loads a
// doubleword, and the order the arguments are set up
// Draws the screen's help: its two lists, and under the menus the button legend.
void cFE3DScreen::drawHelp()
{
    D_00295E90.SetDrawLayer(0xC);
    drawHelpColumn(reinterpret_cast<const int*>(UnknownB28), -139, -61, 191, 97, 0, 1.0f, 0.75f);
    if (isObjectShown(0x362)) {
        D_00295E90.SetDrawLayer(0xF);
        drawHelpColumn(reinterpret_cast<const int*>(UnknownB2C), -211, 170, 344, 40, 0, 0.8f, 0.65f);
    }
    if (UnknownB38 && UnknownB38 != 8) {
        D_00295E90.SetDrawLayer(0xF);
        if (!Unknown10 && !Unknown14) {
            if (func_00170AB0() || func_00170AD0()) {
                drawHelpColumn(D_00280EF8, 0, 164, 227, 20, 1, 1.0f, 1.0f);
            } else {
                drawHelpColumn(D_00280EF8, 0, 164, 227, 20, 0, 1.0f, 1.0f);
            }
            if (func_00170AC8()) {
                drawHelpColumn(D_00280F08, 0, 181, 227, 20, 0, 1.0f, 1.0f);
            } else {
                drawHelpColumn(D_00280F08, 0, 181, 227, 20, 1, 1.0f, 1.0f);
            }
            if (static_cast<unsigned int>(UnknownB38 - 6) < 2 || (UnknownB30 == 1 && UnknownB34 == 1)) {
                drawHelpColumn(D_00280F18, 0, 198, 227, 20, 1, 1.0f, 1.0f);
            } else {
                drawHelpColumn(D_00280F18, 0, 198, 227, 20, 0, 1.0f, 1.0f);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DC58__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DC58()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DC60__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016DC60()
{
    UnknownB3C->func_00167FD8();
    UnknownB3C->func_00167F88();
    for (int i = 0; i < 2; i++) {
        Unknown550[i].func_0016AC58();
    }
    int input = getInput(UnknownB3C->Unknown46C);
    if (UnknownB10) {
        return func_001709B8(input);
    }
    for (int j = 0; j < 2; j++) {
        Unknown550[j].input(input);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DD50__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DD50()
{
    UnknownB3C->Unknown4C8.remAll();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", hasObject__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::hasObject(int id)
{
    return UnknownB3C->Unknown4C8.find(id) != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", findObject__11cFE3DScreeni);
#ifdef SKIP_ASM
cFE3DObject* cFE3DScreen::findObject(int id)
{
    if (id == -1) {
        return reinterpret_cast<cFE3DObject*>(getCurrentObject());
    }
    int* node = reinterpret_cast<int*>(UnknownB3C->Unknown4C8.find(id));
    if (node) {
        return reinterpret_cast<cFE3DObject*>(*node);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", findObjectNode__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::findObjectNode(int id)
{
    return UnknownB3C->Unknown4C8.find(id);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", getCurrentObject__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::getCurrentObject()
{
    return *UnknownB3C->Unknown4C8.Current;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", getCursorObject__11cFE3DScreeni);
#ifdef SKIP_ASM
cFE3DObject* cFE3DScreen::getCursorObject(int index)
{
    return *reinterpret_cast<cFE3DObject**>(UnknownB3C->Unknown4C8.Unknown14[index]);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DE18__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DE18()
{
    cFE3DScreen* screen = UnknownB3C->UnknownScreen488;
    UnknownB3C->Unknown4EC = 0;
    screen->UnknownB48 = getTweenValue();
    UnknownB3C->Unknown4C8.remAll();
    func_00170A90();
    navigate(0, 0, 1);
    UnknownB24 = 0;
    func_0016F8F8();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", checkIdleTimeout__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::checkIdleTimeout(int frames)
{
    if (UnknownB24 >= frames) {
        gpBXAudio->FrontEndPurge();
        blankForMovie();
        playMovie(D_002B0468);
        restoreAfterMovie();
        gpBXAudio->FrontEndLoad();
        UnknownB24 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", getObjectPosition2D__11cFE3DScreeniPiT2);
#ifdef SKIP_ASM
void cFE3DScreen::getObjectPosition2D(int id, int* x, int* y)
{
    cFE3DObject* object = findObject(id);
    *x = static_cast<int>(object->Unknown50.M[3][2]);
    *y = static_cast<int>(object->Unknown50.M[3][1]);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", getObjectPosition__11cFE3DScreeniPiT2T2);
#ifdef SKIP_ASM
void cFE3DScreen::getObjectPosition(int id, int* x, int* y, int* z)
{
    cFE3DObject* object = findObject(id);
    *x = static_cast<int>(object->Unknown50.M[3][2]);
    *y = static_cast<int>(object->Unknown50.M[3][1]);
    *z = static_cast<int>(object->Unknown50.M[3][0]);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", getObjectTranslation__11cFE3DScreeniR6t4vect);
#ifdef SKIP_ASM
void cFE3DScreen::getObjectTranslation(int id, t4vect& out)
{
    tDrawMatrix& m = findObject(id)->Unknown50;
    out = t4Vector(m.M[3][0], m.M[3][1], m.M[3][2], m.M[3][3]);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", setObjectPosition2D__11cFE3DScreeniii);
#ifdef SKIP_ASM
void cFE3DScreen::setObjectPosition2D(int id, int x, int y)
{
    cFE3DObject* object = findObject(id);
    object->Unknown50.M[3][2] = static_cast<float>(x);
    object->Unknown50.M[3][1] = static_cast<float>(y);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", setObjectPosition__11cFE3DScreeniiii);
#ifdef SKIP_ASM
void cFE3DScreen::setObjectPosition(int id, int x, int y, int z)
{
    cFE3DObject* object = findObject(id);
    object->Unknown50.M[3][2] = static_cast<float>(x);
    object->Unknown50.M[3][1] = static_cast<float>(y);
    object->Unknown50.M[3][0] = static_cast<float>(z);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E0B8__11cFE3DScreeniRC6t4vect);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E0B8(int id, const t4vect& v)
{
    tDrawMatrix& m = findObject(id)->Unknown50;
    m.M[3][0] = v.x();
    m.M[3][1] = v.y();
    m.M[3][2] = v.z();
    m.M[3][3] = v.w();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", resetObjectMatrix__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::resetObjectMatrix(int id)
{
    cFE3DObject* object = findObject(id);
    object->Unknown50 = *reinterpret_cast<const tDrawMatrix*>(&checkAligned(object->Unknown4C));
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", setObjectIdentity__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::setObjectIdentity(int id)
{
    findObject(id)->Unknown50.identity();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", translateObject__11cFE3DScreenifff);
#ifdef SKIP_ASM
// 80.60%: checked against the assembly; the behaviour is the same; where the matrix and the translation vector are
// on the stack, and the order of their stores
void cFE3DScreen::translateObject(int id, float a, float b, float c)
{
    cFE3DObject* object = findObject(id);
    t4Vector position(c, b, a, 1.0f);
    t4Matrix m(1.0f, 0.0f, 0.0f, position.x(), 0.0f, 1.0f, 0.0f, position.y(), 0.0f, 0.0f, 1.0f, position.z(), 0.0f,
               0.0f, 0.0f, position.w());
    reinterpret_cast<t4Matrix&>(object->Unknown50) *= m;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", setObjectTranslation__11cFE3DScreeniRC6t4vect);
#ifdef SKIP_ASM
void cFE3DScreen::setObjectTranslation(int id, const t4vect& v)
{
    tDrawMatrix& m = findObject(id)->Unknown50;
    m.M[3][0] = v.x();
    m.M[3][1] = v.y();
    m.M[3][2] = v.z();
    m.M[3][3] = v.w();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", scaleObject__11cFE3DScreenif);
#ifdef SKIP_ASM
// 92.85%: checked against the assembly; the behaviour is the same; retail stores the diagonal's first two elements
// after the zeros
void cFE3DScreen::scaleObject(int id, float scale)
{
    cFE3DObject* object = findObject(id);
    t4Matrix m(scale, 0.0f, 0.0f, 0.0f, 0.0f, scale, 0.0f, 0.0f, 0.0f, 0.0f, scale, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    reinterpret_cast<t4Matrix&>(object->Unknown50) *= m;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", rotateObject__11cFE3DScreenifRC6t4vect);
#ifdef SKIP_ASM
// 96.30%: checked against the assembly; the behaviour is the same; float registers and the order of the element
// stores
void cFE3DScreen::rotateObject(int id, float angle, const t4vect& axis)
{
    cFE3DObject* object = findObject(id);
    ASSERT(axis.w() == 0.0f);
    float s;
    float c;
    fSinCos(angle, &s, &c);
    float t = 1.0f - c;
    float x = axis.x();
    float y = axis.y();
    float z = axis.z();
    t4Matrix m(t * x * x + c, t * x * y + s * z, t * x * z - s * y, 0.0f, t * y * x - s * z, t * y * y + c,
               t * y * z + s * x, 0.0f, t * z * x + s * y, t * z * y - s * x, t * z * z + c, 0.0f, 0.0f, 0.0f, 0.0f,
               1.0f);
    reinterpret_cast<t4Matrix&>(object->Unknown50) *= m;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", renderObject__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::renderObject(int id, int value)
{
    findObject(id)->func_001695F0(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", renderInstanceAt__11cFE3DScreeniRC8t4Vector);
#ifdef SKIP_ASM
// 95.68%: checked against the assembly; the behaviour is the same; registers and the rows' loop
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
            if (i == j) {
                rows[i][j] = 1.0f;
            } else {
                rows[i][j] = 0.0f;
            }
        }
    }
    tDrawMatrix matrix;
    matrix.identity();
    matrix.M[3][0] = position.Vector.X;
    matrix.M[3][1] = position.Vector.Y;
    matrix.M[3][2] = position.Vector.Z;
    matrix.M[3][3] = position.Vector.W;
    tLightMats lights;
    t4Vector ambient(1.0f, 1.0f, 1.0f, 1.0f);
    t4Vector direction0(1.0f, 0.0f, 0.0f, 1.0f);
    t4Vector colour0(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector direction1(1.0f, 0.0f, 0.0f, 1.0f);
    t4Vector colour1(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector direction2(1.0f, 0.0f, 0.0f, 1.0f);
    t4Vector colour2(0.0f, 0.0f, 0.0f, 0.0f);
    setLightMats(&lights, &ambient, &direction0, &colour0, &direction1, &colour1, &direction2, &colour2);
    func_001E8420(&gCourseData, reinterpret_cast<tInstanceRecord*>(reinterpret_cast<char*>(inst) + 0xC0),
                  reinterpret_cast<const t4Matrix*>(&matrix), &lights);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", rotatePoint__11cFE3DScreenPfT1f);
#ifdef SKIP_ASM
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

INCLUDE_ASM("_Unknown/tu_0016C090", addObject__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::addObject(int id, int value)
{
    UnknownB3C->Unknown4C8.add(id);
    reinterpret_cast<int*>(findObjectNode(id))[3] = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", addPlayingObject__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::addPlayingObject(int id, int value)
{
    addObject(id, value);
    findObject(id)->Unknown140 = 4;
    findObject(id)->playRange(1.0f, -1.0f, 4.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", addLoopingObject__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::addLoopingObject(int id, int value)
{
    addObject(id, value);
    findObject(id)->Unknown140 = 0x14;
    findObject(id)->playRange(1.0f, -1.0f, 4.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", addHiddenObject__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::addHiddenObject(int id, int value)
{
    addObject(id, value);
    hideObject(-1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E9C0__11cFE3DScreeniiiiiiiiiii);
#ifdef SKIP_ASM
// 90.50%: checked against the assembly; the behaviour is the same; registers and order
void cFE3DScreen::func_0016E9C0(int id, int a, int b, int c, int d, int e, int f, int g, int h, int i, int j)
{
    addObject(id, 0xB);
    tFE3DNode* node = reinterpret_cast<tFE3DNode*>(getCurrentObject());
    node->UnknownC4 = a;
    node->UnknownC8 = b;
    node->UnknownCC = c;
    node->UnknownD0 = d;
    node->UnknownDC = e;
    node->UnknownE0 = f;
    node->UnknownBC = 1;
    node->UnknownD4 = i;
    node->UnknownD8 = j;
    node->UnknownE4 = g;
    node->UnknownE8 = h;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EA88__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016EA88(int id)
{
    findObject(id)->Unknown98 &= ~0x10;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EAB8__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016EAB8(int id)
{
    findObject(id)->Unknown98 |= 0x10;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", showObject__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::showObject(int id)
{
    findObject(id)->Unknown98 |= 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", hideObject__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::hideObject(int id)
{
    findObject(id)->Unknown98 &= ~1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", isObjectShown__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::isObjectShown(int id)
{
    if (findObject(id)) {
        return findObject(id)->Unknown98 & 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", undimObject__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::undimObject(int id)
{
    findObject(id)->Unknown98 &= ~8;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", dimObject__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::dimObject(int id)
{
    findObject(id)->Unknown98 |= 8;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", showObjects__11cFE3DScreenPi);
#ifdef SKIP_ASM
void cFE3DScreen::showObjects(int* ids)
{
    while (*ids != -1) {
        showObject(*ids++);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", hideObjects__11cFE3DScreenPi);
#ifdef SKIP_ASM
void cFE3DScreen::hideObjects(int* ids)
{
    while (*ids != -1) {
        hideObject(*ids++);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", setEntries__11cFE3DScreenPiii);
#ifdef SKIP_ASM
// 88.10%: checked against the assembly; the behaviour is the same; registers; retail keeps an unused range check of
// the second mode
void cFE3DScreen::setEntries(int* list, int side, int count)
{
    UnknownB14[side] = list;
    int i = 0;
    while (count < 0 || count >= i) {
        int id = getEntry(i, side);
        if (id == -1) {
            break;
        }
        if (!hasObject(id)) {
            int previous = getEntry(i - 1, side);
            if (previous == -1) {
                if (count == previous) {
                    previous = getLastEntry(side);
                } else {
                    previous = getEntry(count, side);
                }
            }
            int next = getEntry(i + 1, side);
            if (next == -1) {
                next = getEntry(0, side);
            }
            func_0016E9C0(id, previous, next, 0, 0, 0, 0, 0, 0, 0, 0);
        }
        i++;
    }
    int* p = list;
    while (*p != -1) {
        p++;
        int first = 1;
        while (*p != -1) {
            if (first) {
                addHiddenObject(*p, 9);
            } else {
                addHiddenObject(*p, 0xA);
            }
            first = 0;
            p++;
        }
        p++;
    }
    UnknownB1C = 1;
    func_0016FE18(*UnknownB14[side], side);
    highlightEntry(*UnknownB14[side], side);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", highlightEntry__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::highlightEntry(int value, int list)
{
    if (UnknownB14[list]) {
        int flag = findObject(value)->Unknown98 & 8;
        for (int* entry = getEntryObjects(value, list); *entry != -1; entry++) {
            showObject(*entry);
            if (flag) {
                dimObject(*entry);
            } else {
                undimObject(*entry);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EF88__Fi);
#ifdef SKIP_ASM
int func_0016EF88(int id)
{
    int result = -1;
    switch (id) {
    case 0x195:
        result = 0x194;
        break;
    case 0x193:
        result = 0x192;
        break;
    case 0x190:
        result = 0x18F;
        break;
    case 0x18D:
        result = 0x188;
        break;
    case 0x191:
        result = 0x186;
        break;
    case 0x18B:
        result = 0x18A;
        break;
    case 0x18C:
        result = 0x189;
        break;
    case 0x18E:
        result = 0x187;
        break;
    case 0x179:
        result = 0x178;
        break;
    case 0x17B:
        result = 0x176;
        break;
    case 0x17D:
        result = 0x177;
        break;
    case 0x17C:
        result = 0x131;
        break;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", unhighlightEntry__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::unhighlightEntry(int value, int list)
{
    resetObjectMatrix(value);
    int other = func_0016EF88(value);
    if (other >= 0) {
        resetObjectMatrix(other);
    }
    int icon = func_0016C390(func_0016F2D8(value, list), UnknownB20);
    if (icon >= 0) {
        resetObjectMatrix(icon);
    }
    if (UnknownB14[list]) {
        for (int* entry = getEntryObjects(value, list); *entry != -1; entry++) {
            hideObject(*entry);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", getLastEntry__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::getLastEntry(int list)
{
    int last = -1;
    int* entry = UnknownB14[list];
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

INCLUDE_ASM("_Unknown/tu_0016C090", getSpeechList__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::getSpeechList()
{
    switch (UnknownB38) {
    case 0:
        return 1;
    case 2:
        return 2;
    case 9:
        return 8;
    case 4:
        return 0x10;
    case 5:
        return 0x40;
    case 3:
        return 0x400;
    case 7:
        return 4;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", getEntryGroup__11cFE3DScreenii);
#ifdef SKIP_ASM
int* cFE3DScreen::getEntryGroup(int index, int list)
{
    int* entry = UnknownB14[list];
    for (int i = 0; i < index && *entry != -1; i++) {
        while (*entry != -1) {
            entry++;
        }
        entry++;
    }
    return entry;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", getEntryObjects__11cFE3DScreenii);
#ifdef SKIP_ASM
int* cFE3DScreen::getEntryObjects(int id, int list)
{
    int* entry = UnknownB14[list];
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

INCLUDE_ASM("_Unknown/tu_0016C090", getEntry__11cFE3DScreenii);
#ifdef SKIP_ASM
int cFE3DScreen::getEntry(int index, int list)
{
    if (index >= 0) {
        return *getEntryGroup(index, list);
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F2D8__11cFE3DScreenii);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016F2D8(int value, int list)
{
    int* entry = UnknownB14[list];
    if (!entry) {
        entry = UnknownB14[0];
    }
    int i;
    for (i = 0; *entry != value && *entry != -1; i++) {
        while (*entry != -1) {
            entry++;
        }
        entry++;
    }
    return i;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", getCursorId__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::getCursorId(int index)
{
    return getCursorObject(index)->Unknown48;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F368__11cFE3DScreenif);
#ifdef SKIP_ASM
// 79.80%: checked against the assembly; the behaviour is the same; registers and which address the vector is
// reached through
void cFE3DScreen::func_0016F368(int id, float angle)
{
    float* row = findObject(id)->Unknown50.M[3];
    t3Vector position(row[0], row[1], row[2]);
    rotateObject(-1, angle, t4Vector(1.0f, 0.0f, 0.0f, 0.0f));
    float c = fCos(angle);
    float s = fSin(angle);
    setObjectTranslation(-1, t4Vector(0.0f, c * position.Vector.Y + s * position.Vector.Z,
                               c * position.Vector.Z - s * position.Vector.Y, 0.0f));
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F448__11cFE3DScreeniff);
#ifdef SKIP_ASM
// 76.78%: checked against the assembly; the behaviour is the same; registers and order
void cFE3DScreen::func_0016F448(int id, float from, float to)
{
    if (findObject(id)) {
        resetObjectMatrix(-1);
        tDrawMatrix& m = findObject(-1)->Unknown50;
        t4Vector v(m.M[3][0], m.M[3][1] - 400.0f, m.M[3][2] - 100.0f, m.M[3][3]);
        rotatePoint(&v.Vector.Y, &v.Vector.Z, tweenFloat(from, to));
        v.Vector.Z += 100.0f;
        v.Vector.Y += 400.0f;
        setObjectTranslation(-1, v);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", moveObject__11cFE3DScreeniRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DScreen::moveObject(int id, const t4Vector& delta)
{
    if (findObject(id)) {
        resetObjectMatrix(-1);
        tDrawMatrix& m = findObject(-1)->Unknown50;
        t4Vector position(m.M[3][0], m.M[3][1], m.M[3][2], m.M[3][3]);
        setObjectTranslation(-1, position + delta);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F5D8__11cFE3DScreeniRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016F5D8(int id, const t4Vector& delta)
{
    if (findObject(id)) {
        tDrawMatrix& m = findObject(-1)->Unknown50;
        t4Vector position(m.M[3][0], m.M[3][1], m.M[3][2], m.M[3][3]);
        setObjectTranslation(-1, position + delta);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", slideObject__11cFE3DScreeniPCfi);
#ifdef SKIP_ASM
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

INCLUDE_ASM("_Unknown/tu_0016C090", setObjectAlpha__11cFE3DScreenif);
#ifdef SKIP_ASM
void cFE3DScreen::setObjectAlpha(int id, float value)
{
    cFE3DObject* object = findObject(id);
    if (object) {
        object->Unknown9C = value;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", setObjectColour__11cFE3DScreeniRC11tFE3DColour);
#ifdef SKIP_ASM
void cFE3DScreen::setObjectColour(int id, const tFE3DColour& colour)
{
    cFE3DObject* object = findObject(id);
    if (object) {
        object->UnknownA0 = colour;
        object->UnknownB0 = 1;
        object->UnknownA0.scale(128.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", clearObjectColour__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::clearObjectColour(int id)
{
    cFE3DObject* object = findObject(id);
    if (object) {
        object->UnknownB0 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", blend__11tFE3DColourRC11tFE3DColourT1f);
#ifdef SKIP_ASM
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

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F8F8__11cFE3DScreen);
#ifdef SKIP_ASM
// 95.06%: checked against the assembly; the behaviour is the same; register choice and two stores of the vector
// The screens' animation: the two arrows that slide out and fade, and the pulse of the item under the cursor.
void cFE3DScreen::func_0016F8F8()
{
    setTweenClock(D_002852F8.Unknown6DC / 60.0f);
    for (int i = 0; i < 2; i++) {
        if (isInTweenWindow(0.0f, 4.0f, 0.0f)) {
            float value;
            float period;
            getTweenTime(&value, &period);
            shiftTweenTime(0.0f, 4.0f);
            float part = (1.0f - fSin(tweenFloat(0.0f, 6.2831855f))) * 0.5f;
            ASSERT(part >= 0.0f && part <= 1.0f);
            float offset = -tweenFloat(i * 0.5f * 100.0f, (i + 1) * 0.5f * 100.0f);
            float alpha;
            if (i == 1) {
                alpha = tweenFloat(1.0f, 0.0f);
            } else {
                alpha = 1.0f;
            }
            moveObject((i << 24) | 0x1B0, t4Vector(offset, 0.0f, 14.0f, 0.0f));
            setObjectAlpha(-1, alpha);
            moveObject((i << 24) | 0x364, t4Vector(offset, 0.0f, 14.0f, 0.0f));
            setObjectAlpha(-1, alpha);
            moveObject((i << 24) | 0x1B1, t4Vector(offset, 0.0f, 16.0f, 0.0f));
            setObjectAlpha(-1, alpha);
            moveObject((i << 24) | 0x365, t4Vector(offset, 0.0f, 16.0f, 0.0f));
            setObjectAlpha(-1, alpha);
            restoreTweenTime(value, period);
        }
    }
    if (isInTweenWindow(Unknown8, 5.0f, 0.0f)) {
        float value;
        float period;
        getTweenTime(&value, &period);
        shiftTweenTime(Unknown8, 5.0f);
        float glow = fSin(tweenFloat(0.0f, 6.2831855f) * 4.0f);
        tFE3DColour from;
        from.set(1.0f, 1.0f, 0.8f, 0.0f);
        tFE3DColour to;
        to.set(1.0f, 1.0f, 0.8f, 0.7529412f);
        tFE3DColour colour;
        colour.blend(from, to, glow);
        *reinterpret_cast<tFE3DColour*>(D_00280F28) = colour;
        int id = getCursorId(UnknownB3C->Unknown46C);
        float wave;
        if (UnknownB30) {
            if (UnknownB34) {
                wave = 1.0f;
            } else {
                wave = -1.0f;
            }
        } else {
            wave = fSin(tweenFloat(0.0f, 6.2831855f) * 4.0f);
        }
        float pulse = (wave + 1.0f) / 11.0f + 1.01f;
        resetObjectMatrix(id);
        scaleObject(-1, pulse);
        int other = func_0016EF88(id);
        if (other >= 0) {
            if (findObject(other)) {
                resetObjectMatrix(other);
                scaleObject(-1, pulse);
            }
        }
        int number = func_0016C390(func_0016F2D8(id, UnknownB3C->Unknown46C), UnknownB20);
        resetObjectMatrix(number);
        scaleObject(-1, pulse);
        int* linked = getEntryObjects(id, UnknownB3C->Unknown46C);
        if (*linked >= 0) {
            resetObjectMatrix(*linked);
            scaleObject(-1, pulse);
        }
        UnknownC = pulse;
        restoreTweenTime(value, period);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FD88__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016FD88()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", changeCursor__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::changeCursor(int id, int list)
{
    unhighlightEntry(getCursorId(list), list);
    func_0016FEB8(id, list);
    highlightEntry(getCursorId(list), list);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FE18__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016FE18(int id, int list)
{
    func_0016FEB8(id, list);
    highlightEntry(getCursorId(list), list);
    if (UnknownB1C && UnknownB38 != 3) {
        UnknownB1C = 0;
        gpBXAudio->SayFrontEndLine(getSpeechList(), 0);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FEB8__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016FEB8(int id, int list)
{
    UnknownB3C->Unknown4C8.setCursor(id, list);
    Unknown8 = D_002852F8.Unknown6DC / 60.0f - Unknown0;
    UnknownC = 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FF18__11cFE3DScreenii);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016FF18(int number, int bits)
{
    int index = -1;
    while (number) {
        index++;
        number -= bits & 1;
        bits >>= 1;
    }
    return D_00280EC8[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", addCommonObjects__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::addCommonObjects()
{
    addHiddenObject(0x2000348, 0x12);
    for (int i = 0; i < 2; i++) {
        addObject((i << 24) | 0x1B0, i);
        addObject((i << 24) | 0x364, i);
        addObject((i << 24) | 0x1B1, i);
        addObject((i << 24) | 0x365, i);
    }
    addObject(0x358, 0xF);
    addObject(0x35B, 0xF);
    addObject(0x359, 0xF);
    addHiddenObject(0x35A, 0xF);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", addScreenObjects__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::addScreenObjects(int a, int b)
{
    UnknownB20 = b;
    addCommonObjects();
    addObject(0x362, 0xE);
    addObject(0x363, 0xE);
    if (a == 1) {
        addObject(0x319, 8);
        addObject(0x318, 8);
        if (b) {
            int* entry = D_00280EC8;
            do {
                if (b & 1) {
                    addObject(*entry, 0xA);
                }
                b >>= 1;
                entry++;
            } while (b);
        }
    }
    addHiddenObject(0x348, 0x11);
    addHiddenObject(0x324, 0x11);
    addHiddenObject(0x168, 0x12);
    addHiddenObject(0x169, 0x12);
    addHiddenObject(0x161, 0x12);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", countBits__11cFE3DScreeni);
#ifdef SKIP_ASM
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

INCLUDE_ASM("_Unknown/tu_0016C090", filterButtons__11cFE3DScreenii);
#ifdef SKIP_ASM
int cFE3DScreen::filterButtons(int buttons, int held)
{
    if (countBits(held & 0x1E000F) >= 2) {
        buttons &= 0xFFE1FFF0;
    }
    if (countBits(held & 0x9F0) >= 2) {
        buttons &= 0xFFFFF60F;
    }
    return buttons;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", readInput__11cFE3DScreeni);
#ifdef SKIP_ASM
// 96.57%: checked against the assembly; the behaviour is the same; register choice
// Reads the pads for one player, or for all with -1: what was pressed, with a repeat while a direction is held.
void cFE3DScreen::readInput(int player)
{
    int pressed = 0;
    int held = 0;
    if (gPadCache.GetPad(0)->Connected && (!UnknownB3C->Unknown470 || gPadCache.GetPad(1)->Connected)) {
        if (player == -1) {
            for (int i = 0; i < gPadCache.NumPads; i++) {
                cPadDevice* pad = gPadCache.GetPad(i);
                held |= pad->Buttons;
                pressed |= pad->Buttons & ~pad->LastButtons;
            }
        } else {
            cPadDevice* pad = gPadCache.GetPad(player);
            pressed = pad->Buttons & ~pad->LastButtons;
            held = pad->Buttons;
        }
        if (Unknown544) {
            int slot = player + 1;
            if (held == Unknown520[0][slot]) {
                if (D_002852F8.Unknown6DC - Unknown520[1][slot] >= 8) {
                    Unknown520[1][slot] = D_002852F8.Unknown6DC;
                    pressed |= held;
                }
            } else {
                Unknown520[0][slot] = held & 0x1E000F;
                Unknown520[1][slot] = D_002852F8.Unknown6DC + 0x17;
            }
        }
        pressed = filterButtons(pressed, held);
    }
    Unknown520[2][player + 1] = pressed;
    int any = Unknown520[2][0] & 0x130;
    Unknown520[2][1] |= any;
    Unknown520[2][2] |= any;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", getInput__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::getInput(int index)
{
    return Unknown520[2][index + 1];
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_001703D0__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_001703D0(int player)
{
    int buttons = getInput(player);
    if (buttons) {
        UnknownB24 = 0;
    }
    UnknownB24++;
    if (!UnknownB38) {
        checkIdleTimeout(0x708);
    }
    if (!UnknownB3C->Unknown4C8.Unknown8) {
        if (player == -1) {
            navigate(buttons, 0, 0);
        } else {
            navigate(buttons, player, 0);
        }
    }
    return buttons;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", sayEntry__11cFE3DScreeni);
#ifdef SKIP_ASM
// Says the line of the entry given, or of the one the module has picked.
void cFE3DScreen::sayEntry(int index)
{
    reinterpret_cast<cSpeechSys*>(gpBXAudio)->func_00209730(0);
    if (index == -1) {
        int value = func_0016F2D8(getCursorId(UnknownB3C->Unknown46C), 0) + 1;
        gpBXAudio->SayFrontEndLine(getSpeechList(), value);
    } else {
        int list = getSpeechList();
        int value = func_0016F2D8(getCursorId(index), index);
        gpBXAudio->SayFrontEndLine(list, value + 1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", navigate__11cFE3DScreeniii);
#ifdef SKIP_ASM
// 22.23%: checked against the assembly; the behaviour is the same; the loop and the switch are laid out another
// way, with the same calls and tests
void cFE3DScreen::navigate(int buttons, int player, int skip)
{
    int current = getCursorId(player);
    int first = current;
    int steps = 0;
    int next = 0;
    for (;;) {
        switch (buttons) {
        case 8:
        case 0x100000:
            next = getCursorObject(player)->UnknownC4;
            break;
        case 4:
        case 0x80000:
            next = getCursorObject(player)->UnknownC8;
            break;
        case 1:
        case 0x20000:
            next = getCursorObject(player)->UnknownCC;
            break;
        case 2:
        case 0x40000:
            next = getCursorObject(player)->UnknownD0;
            break;
        }
        if (next) {
            if (next == current) {
                return;
            }
            if (!steps) {
                gpBXAudio->PlayCharacterMove();
            }
            current = next;
            unhighlightEntry(getCursorId(player), player);
            func_0016FE18(next, player);
            highlightEntry(getCursorId(player), player);
            if (next == first && steps > 0) {
                return;
            }
        }
        if (!(buttons & 0x18000C)) {
            if (getCursorObject(player)->Unknown98 & 8) {
                buttons = 4;
            } else if (getCursorObject(player)->Unknown98 & 0x10) {
                buttons = 4;
            }
        }
        steps++;
        if (!(getCursorObject(player)->Unknown98 & 0x10)) {
            if (!skip) {
                return;
            }
            if (!(getCursorObject(player)->Unknown98 & 8)) {
                return;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", changeScreen__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::changeScreen(int screen, int value)
{
    if (screen == 7) {
        value = 0;
    }
    if (value < 0) {
        value = UnknownB3C->Unknown46C;
    }
    UnknownB3C->setNextScreen(screen, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", getUnquotedText__11cFE3DScreeni);
#ifdef SKIP_ASM
unsigned short* cFE3DScreen::getUnquotedText(int id)
{
    unsigned short* text = const_cast<unsigned short*>(
        func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), id));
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

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170838__Fv);
#ifdef SKIP_ASM
void func_00170838()
{
    D_00280F28[0] = 1.0f;
    D_00280F28[1] = 1.0f;
    D_00280F28[2] = 0.8f;
    D_00280F28[3] = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170860__9c2DRenderRC4tRGB);
#ifdef SKIP_ASM
void c2DRender::func_00170860(const tRGB& colour)
{
    setColour(colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170870__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_00170870(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170890__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_00170890(cUnknown295E90* graphics, int layer)
{
    D_002913B0.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_001708A0__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001708A0(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_001708B0__14cUnknown295E90ffff);
#ifdef SKIP_ASM
void cUnknown295E90::func_001708B0(float x, float y, float w, float h)
{
    Views[View].X = x;
    Views[View].Y = y;
    Views[View].W = w;
    Views[View].H = h;
    D_002913B0.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", resetIdleFrames__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::resetIdleFrames()
{
    UnknownB24 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", addIdleFrames__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::addIdleFrames(int frames)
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

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170928__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170928()
{
    if (UnknownB30) {
        float time = D_002852F8.Unknown6DC / 60.0f;
        UnknownB30 = 0;
        Unknown8 = time - Unknown0 - 0.25f;
    }
}
#endif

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

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170990__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170990()
{
    UnknownB48 = getTweenValue();
}
#endif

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

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170A10__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170A10()
{
    ASSERT(UnknownB10);
    UnknownB10 = 0;
    func_00170A00();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170A48__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170A48()
{
    ASSERT(!UnknownB10);
    UnknownB10 = 1;
    func_00170A08();
}
#endif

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
    addScreenObjects(1, 0xFF);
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
#ifdef SKIP_ASM
// Frees a block to the pool it came from.
extern "C" void func_00170B00(void* block)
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
int D_00280EC8[11] = { 260, 429, 428, 427, 426, 425, 424, 423, 423, 423, 423 };

int D_00280EF8[4] = { -8, 285, -999, -999 };

int D_00280F08[4] = { -8, 286, -999, -999 };

int D_00280F18[4] = { -8, 287, -999, -999 };

float D_00280F28[4] = { 0 };
#endif
