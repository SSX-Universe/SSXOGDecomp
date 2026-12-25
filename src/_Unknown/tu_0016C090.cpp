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
float func_00165B00();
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
void func_0016C090(cFont* font, int x, int y, const char* text, int align, float scale);
void func_0016C210(cFont* font, int x, int y, const unsigned short* text, int align, float scale);
float func_00165B08(float from, float to);
int func_0016C390(int number, int bits);
extern cApplication D_002852F8;
class cUnknownTextTable;
const unsigned short* func_00234E80(cUnknownTextTable* table, int id);
int textLength(const unsigned short* text);
void func_00170BB8();
void func_00170F50(const char* name);
void func_00170C30();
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
void func_00165A98(float* value, float* period);
void func_00165AB0(float value, float period);
void func_00165AC0(float delta, float period);
bool func_00165A30(float x, float length, float rate);
// In line, so that the constructor's call goes through the vtable.
static inline void startScreen(cFE3DScreen* screen)
{
    screen->func_00170A08();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016C090__FP5cFontiiPCcif);
#ifdef SKIP_ASM
void func_0016C090(cFont* font, int x, int y, const char* text, int align, float scale)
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

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016C210__FP5cFontiiPCUsif);
#ifdef SKIP_ASM
void func_0016C210(cFont* font, int x, int y, const unsigned short* text, int align, float scale)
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
        view->func_0016AAB0();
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
        reinterpret_cast<cFE3DModelView*>(reinterpret_cast<char*>(*screen) + 0x550)[i].func_0016A238(value);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016C6F0__11cFE3DScreenP5cFontPCUsT2T2i);
#ifdef SKIP_ASM
// 97.96%: checked against the assembly; the behaviour is the same; the text buffer is addressed from the screen
// where ours takes its start, the frame and the registers
// Opens the message box: the message and up to two choices, `first` choosing which of the two places is the first.
void cFE3DScreen::func_0016C6F0(cFont* font, const unsigned short* message, const unsigned short* choice0,
                                const unsigned short* choice1, int first)
{
    if (!Unknown10) {
        D_002C5B94 = func_0016EB38(0x358);
        D_002C5B8C = func_0016EB38(0x359);
        D_002C5B90 = func_0016EB38(0x35B);
        D_002C5B88 = func_0016EB38(0x35A);
    }
    func_0016EB08(0x35A);
    func_0016EB08(0x359);
    func_0016EB08(0x35B);
    func_0016EB08(0x358);
    func_0016EB08(0x161);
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
        func_0016EAE0(0x348);
        func_0016EB08(0x324);
        if (first) {
            if (choice0) {
                func_0016EAE0(0x169);
                func_0016E100(-1);
                func_0016F538(-1, t4Vector(0.0f, 103.0f, 15.0f, 0.0f));
            } else {
                func_0016EB08(0x169);
            }
            if (choice1) {
                func_0016EAE0(0x161);
                func_0016E100(-1);
                func_0016F538(-1, t4Vector(0.0f, 125.0f, 15.0f, 0.0f));
            } else {
                func_0016EB08(0x161);
            }
        } else {
            if (choice0) {
                func_0016EAE0(0x161);
                func_0016E100(-1);
                func_0016F538(-1, t4Vector(0.0f, 103.0f, 15.0f, 0.0f));
            } else {
                func_0016EB08(0x161);
            }
            if (choice1) {
                func_0016EAE0(0x169);
                func_0016E100(-1);
                func_0016F538(-1, t4Vector(0.0f, 125.0f, 15.0f, 0.0f));
            } else {
                func_0016EB08(0x169);
            }
        }
    } else {
        func_0016EB08(0x348);
        func_0016EAE0(0x324);
        if (first) {
            if (choice0) {
                func_0016EAE0(0x169);
                func_0016E100(-1);
                func_0016F538(-1, t4Vector(0.0f, 124.0f, -80.0f, 0.0f));
            } else {
                func_0016EB08(0x169);
            }
            if (choice1) {
                func_0016EAE0(0x161);
                func_0016E100(-1);
                func_0016F538(-1, t4Vector(0.0f, 146.0f, -80.0f, 0.0f));
            } else {
                func_0016EB08(0x161);
            }
        } else {
            if (choice0) {
                func_0016EAE0(0x161);
                func_0016E100(-1);
                func_0016F538(-1, t4Vector(0.0f, 124.0f, -80.0f, 0.0f));
            } else {
                func_0016EB08(0x161);
            }
            if (choice1) {
                func_0016EAE0(0x169);
                func_0016E100(-1);
                func_0016F538(-1, t4Vector(0.0f, 146.0f, -80.0f, 0.0f));
            } else {
                func_0016EB08(0x169);
            }
        }
    }
    Unknown10 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CB78__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016CB78()
{
    if (Unknown10) {
        func_0016EB08(0x348);
        func_0016EB08(0x324);
        func_0016EB08(0x168);
        func_0016EB08(0x169);
        func_0016EB08(0x161);
        if (D_002C5B88) {
            func_0016EAE0(0x35A);
        }
        if (D_002C5B8C) {
            func_0016EAE0(0x359);
        }
        if (D_002C5B90) {
            func_0016EAE0(0x35B);
        }
        if (D_002C5B94) {
            func_0016EAE0(0x358);
        }
        Unknown10 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CC30__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016CC30(int a, int value)
{
    if (!Unknown518) {
        func_0016EAE0(0x2000348);
        Unknown51C = value;
    }
    Unknown518 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CC80__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016CC80()
{
    if (Unknown518) {
        func_0016EB08(0x2000348);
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
        if (func_0016DD88(id)) {
            func_0016EAE0(-1);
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
        if (func_0016DD88(id)) {
            func_0016EB08(-1);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CDA0__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016CDA0(int list)
{
    int* entry = UnknownB14[list];
    if (entry) {
        while (*entry != -1) {
            func_0016EB08(*entry);
            while (*entry != -1) {
                entry++;
            }
            entry++;
        }
        func_0016CD30();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CE58__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016CE58(int list)
{
    int* entry = UnknownB14[list];
    if (entry) {
        while (*entry != -1) {
            func_0016EAE0(*entry);
            while (*entry != -1) {
                entry++;
            }
            entry++;
        }
        func_0016CCC0();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CF10__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016CF10(int index, int value)
{
    ASSERT(index < 2);
    Unknown550[index].func_0016A1F0(value);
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
            if (func_0016EB38(0x324)) {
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
            if (func_0016EB38(0x324)) {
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
            if (func_0016EB38(0x324)) {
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
    func_0016CC80();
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

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016D5D0__11cFE3DScreenPCiiiiiiff);
#ifdef SKIP_ASM
// 93.89%: checked against the assembly; the behaviour is the same; registers, and how the dimmed colour is stored
// Draws one column of a screen's help text. The list has text ids and, below zero, commands (the text's scale, its
// alignment, and whether the group of items that follows is left out), each group ending in -999, and another -999
// after the last.
void cFE3DScreen::func_0016D5D0(const int* list, int x, int y, int width, int height, int dim, float scale,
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
            int chosen = func_0016F348(UnknownB3C->Unknown46C);
            i++;
            skip = chosen != list[i];
            break;
        }
        case -5:
            box.Unknown1448 = 20.0f;
            raised = 1;
        case -4: {
            int chosen = func_0016F348(UnknownB3C->Unknown46C);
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
            int chosen = func_0016F348(UnknownB3C->Unknown46C);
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

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016D9A8__11cFE3DScreen);
#ifdef SKIP_ASM
// 86.51%: checked against the assembly; the behaviour is the same; retail loads two words where ours loads a
// doubleword, and the order the arguments are set up
// Draws the screen's help: its two lists, and under the menus the button legend.
void cFE3DScreen::func_0016D9A8()
{
    D_00295E90.SetDrawLayer(0xC);
    func_0016D5D0(reinterpret_cast<const int*>(UnknownB28), -139, -61, 191, 97, 0, 1.0f, 0.75f);
    if (func_0016EB38(0x362)) {
        D_00295E90.SetDrawLayer(0xF);
        func_0016D5D0(reinterpret_cast<const int*>(UnknownB2C), -211, 170, 344, 40, 0, 0.8f, 0.65f);
    }
    if (UnknownB38 && UnknownB38 != 8) {
        D_00295E90.SetDrawLayer(0xF);
        if (!Unknown10 && !Unknown14) {
            if (func_00170AB0() || func_00170AD0()) {
                func_0016D5D0(D_00280EF8, 0, 164, 227, 20, 1, 1.0f, 1.0f);
            } else {
                func_0016D5D0(D_00280EF8, 0, 164, 227, 20, 0, 1.0f, 1.0f);
            }
            if (func_00170AC8()) {
                func_0016D5D0(D_00280F08, 0, 181, 227, 20, 0, 1.0f, 1.0f);
            } else {
                func_0016D5D0(D_00280F08, 0, 181, 227, 20, 1, 1.0f, 1.0f);
            }
            if (static_cast<unsigned int>(UnknownB38 - 6) < 2 || (UnknownB30 == 1 && UnknownB34 == 1)) {
                func_0016D5D0(D_00280F18, 0, 198, 227, 20, 1, 1.0f, 1.0f);
            } else {
                func_0016D5D0(D_00280F18, 0, 198, 227, 20, 0, 1.0f, 1.0f);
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
    int input = func_001703B8(UnknownB3C->Unknown46C);
    if (UnknownB10) {
        return func_001709B8(input);
    }
    for (int j = 0; j < 2; j++) {
        Unknown550[j].func_0016AA60(input);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DD50__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DD50()
{
    UnknownB3C->Unknown4C8.func_00169BE8();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DD60__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016DD60(int id)
{
    return UnknownB3C->Unknown4C8.func_00169D28(id) != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DD88__11cFE3DScreeni);
#ifdef SKIP_ASM
cFE3DObject* cFE3DScreen::func_0016DD88(int id)
{
    if (id == -1) {
        return reinterpret_cast<cFE3DObject*>(func_0016DDF0());
    }
    int* node = reinterpret_cast<int*>(UnknownB3C->Unknown4C8.func_00169D28(id));
    if (node) {
        return reinterpret_cast<cFE3DObject*>(*node);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DDD0__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016DDD0(int id)
{
    return UnknownB3C->Unknown4C8.func_00169D28(id);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DDF0__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016DDF0()
{
    return *UnknownB3C->Unknown4C8.Current;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DE00__11cFE3DScreeni);
#ifdef SKIP_ASM
cFE3DObject* cFE3DScreen::func_0016DE00(int index)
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
    screen->UnknownB48 = func_00165B00();
    UnknownB3C->Unknown4C8.func_00169BE8();
    func_00170A90();
    func_00170590(0, 0, 1);
    UnknownB24 = 0;
    func_0016F8F8();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DEA0__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DEA0(int frames)
{
    if (UnknownB24 >= frames) {
        gpBXAudio->FrontEndPurge();
        func_00170BB8();
        func_00170F50(D_002B0468);
        func_00170C30();
        gpBXAudio->FrontEndLoad();
        UnknownB24 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DF00__11cFE3DScreeniPiT2);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DF00(int id, int* x, int* y)
{
    cFE3DObject* object = func_0016DD88(id);
    *x = static_cast<int>(object->Unknown50.M[3][2]);
    *y = static_cast<int>(object->Unknown50.M[3][1]);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DF48__11cFE3DScreeniPiT2T2);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DF48(int id, int* x, int* y, int* z)
{
    cFE3DObject* object = func_0016DD88(id);
    *x = static_cast<int>(object->Unknown50.M[3][2]);
    *y = static_cast<int>(object->Unknown50.M[3][1]);
    *z = static_cast<int>(object->Unknown50.M[3][0]);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DFA8__11cFE3DScreeniR6t4vect);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DFA8(int id, t4vect& out)
{
    tDrawMatrix& m = func_0016DD88(id)->Unknown50;
    out = t4Vector(m.M[3][0], m.M[3][1], m.M[3][2], m.M[3][3]);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DFF8__11cFE3DScreeniii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DFF8(int id, int x, int y)
{
    cFE3DObject* object = func_0016DD88(id);
    object->Unknown50.M[3][2] = static_cast<float>(x);
    object->Unknown50.M[3][1] = static_cast<float>(y);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E048__11cFE3DScreeniiii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E048(int id, int x, int y, int z)
{
    cFE3DObject* object = func_0016DD88(id);
    object->Unknown50.M[3][2] = static_cast<float>(x);
    object->Unknown50.M[3][1] = static_cast<float>(y);
    object->Unknown50.M[3][0] = static_cast<float>(z);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E0B8__11cFE3DScreeniRC6t4vect);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E0B8(int id, const t4vect& v)
{
    tDrawMatrix& m = func_0016DD88(id)->Unknown50;
    m.M[3][0] = v.x();
    m.M[3][1] = v.y();
    m.M[3][2] = v.z();
    m.M[3][3] = v.w();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E100__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E100(int id)
{
    cFE3DObject* object = func_0016DD88(id);
    object->Unknown50 = *reinterpret_cast<const tDrawMatrix*>(&checkAligned(object->Unknown4C));
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E168__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E168(int id)
{
    func_0016DD88(id)->Unknown50.identity();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E1D0__11cFE3DScreenifff);
#ifdef SKIP_ASM
// 80.60%: checked against the assembly; the behaviour is the same; where the matrix and the translation vector are
// on the stack, and the order of their stores
void cFE3DScreen::func_0016E1D0(int id, float a, float b, float c)
{
    cFE3DObject* object = func_0016DD88(id);
    t4Vector position(c, b, a, 1.0f);
    t4Matrix m(1.0f, 0.0f, 0.0f, position.x(), 0.0f, 1.0f, 0.0f, position.y(), 0.0f, 0.0f, 1.0f, position.z(), 0.0f,
               0.0f, 0.0f, position.w());
    reinterpret_cast<t4Matrix&>(object->Unknown50) *= m;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E2F8__11cFE3DScreeniRC6t4vect);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E2F8(int id, const t4vect& v)
{
    tDrawMatrix& m = func_0016DD88(id)->Unknown50;
    m.M[3][0] = v.x();
    m.M[3][1] = v.y();
    m.M[3][2] = v.z();
    m.M[3][3] = v.w();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E340__11cFE3DScreenif);
#ifdef SKIP_ASM
// 92.85%: checked against the assembly; the behaviour is the same; retail stores the diagonal's first two elements
// after the zeros
void cFE3DScreen::func_0016E340(int id, float scale)
{
    cFE3DObject* object = func_0016DD88(id);
    t4Matrix m(scale, 0.0f, 0.0f, 0.0f, 0.0f, scale, 0.0f, 0.0f, 0.0f, 0.0f, scale, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    reinterpret_cast<t4Matrix&>(object->Unknown50) *= m;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E420__11cFE3DScreenifRC6t4vect);
#ifdef SKIP_ASM
// 96.30%: checked against the assembly; the behaviour is the same; float registers and the order of the element
// stores
void cFE3DScreen::func_0016E420(int id, float angle, const t4vect& axis)
{
    cFE3DObject* object = func_0016DD88(id);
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

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E5B0__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E5B0(int id, int value)
{
    func_0016DD88(id)->func_001695F0(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E5E0__11cFE3DScreeniRC8t4Vector);
#ifdef SKIP_ASM
// 95.68%: checked against the assembly; the behaviour is the same; registers and the rows' loop
// Draws an instance at a place, unturned and fully lit.
void cFE3DScreen::func_0016E5E0(int id, const t4Vector& position)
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

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E7E0__11cFE3DScreenPfT1f);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E7E0(float* x, float* y, float angle)
{
    float c = fCos(angle);
    float s = fSin(angle);
    float x0 = *x;
    float y0 = *y;
    *x = x0 * c + y0 * s;
    *y = y0 * c - x0 * s;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E858__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E858(int id, int value)
{
    UnknownB3C->Unknown4C8.func_00169B50(id);
    reinterpret_cast<int*>(func_0016DDD0(id))[3] = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E8B0__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E8B0(int id, int value)
{
    func_0016E858(id, value);
    func_0016DD88(id)->Unknown140 = 4;
    func_0016DD88(id)->func_00168F68(1.0f, -1.0f, 4.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E920__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E920(int id, int value)
{
    func_0016E858(id, value);
    func_0016DD88(id)->Unknown140 = 0x14;
    func_0016DD88(id)->func_00168F68(1.0f, -1.0f, 4.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E990__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E990(int id, int value)
{
    func_0016E858(id, value);
    func_0016EB08(-1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E9C0__11cFE3DScreeniiiiiiiiiii);
#ifdef SKIP_ASM
// 90.50%: checked against the assembly; the behaviour is the same; registers and order
void cFE3DScreen::func_0016E9C0(int id, int a, int b, int c, int d, int e, int f, int g, int h, int i, int j)
{
    func_0016E858(id, 0xB);
    tFE3DNode* node = reinterpret_cast<tFE3DNode*>(func_0016DDF0());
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
    func_0016DD88(id)->Unknown98 &= ~0x10;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EAB8__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016EAB8(int id)
{
    func_0016DD88(id)->Unknown98 |= 0x10;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EAE0__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016EAE0(int id)
{
    func_0016DD88(id)->Unknown98 |= 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EB08__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016EB08(int id)
{
    func_0016DD88(id)->Unknown98 &= ~1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EB38__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016EB38(int id)
{
    if (func_0016DD88(id)) {
        return func_0016DD88(id)->Unknown98 & 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EB88__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016EB88(int id)
{
    func_0016DD88(id)->Unknown98 &= ~8;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EBB8__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016EBB8(int id)
{
    func_0016DD88(id)->Unknown98 |= 8;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EBE0__11cFE3DScreenPi);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016EBE0(int* ids)
{
    while (*ids != -1) {
        func_0016EAE0(*ids++);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EC40__11cFE3DScreenPi);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016EC40(int* ids)
{
    while (*ids != -1) {
        func_0016EB08(*ids++);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016ECA0__11cFE3DScreenPiii);
#ifdef SKIP_ASM
// 88.10%: checked against the assembly; the behaviour is the same; registers; retail keeps an unused range check of
// the second mode
void cFE3DScreen::func_0016ECA0(int* list, int side, int count)
{
    UnknownB14[side] = list;
    int i = 0;
    while (count < 0 || count >= i) {
        int id = func_0016F2A8(i, side);
        if (id == -1) {
            break;
        }
        if (!func_0016DD60(id)) {
            int previous = func_0016F2A8(i - 1, side);
            if (previous == -1) {
                if (count == previous) {
                    previous = func_0016F0F8(side);
                } else {
                    previous = func_0016F2A8(count, side);
                }
            }
            int next = func_0016F2A8(i + 1, side);
            if (next == -1) {
                next = func_0016F2A8(0, side);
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
                func_0016E990(*p, 9);
            } else {
                func_0016E990(*p, 0xA);
            }
            first = 0;
            p++;
        }
        p++;
    }
    UnknownB1C = 1;
    func_0016FE18(*UnknownB14[side], side);
    func_0016EEC0(*UnknownB14[side], side);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EEC0__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016EEC0(int value, int list)
{
    if (UnknownB14[list]) {
        int flag = func_0016DD88(value)->Unknown98 & 8;
        for (int* entry = func_0016F230(value, list); *entry != -1; entry++) {
            func_0016EAE0(*entry);
            if (flag) {
                func_0016EBB8(*entry);
            } else {
                func_0016EB88(*entry);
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

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F018__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016F018(int value, int list)
{
    func_0016E100(value);
    int other = func_0016EF88(value);
    if (other >= 0) {
        func_0016E100(other);
    }
    int icon = func_0016C390(func_0016F2D8(value, list), UnknownB20);
    if (icon >= 0) {
        func_0016E100(icon);
    }
    if (UnknownB14[list]) {
        for (int* entry = func_0016F230(value, list); *entry != -1; entry++) {
            func_0016EB08(*entry);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F0F8__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016F0F8(int list)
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

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F160__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016F160()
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

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F1C8__11cFE3DScreenii);
#ifdef SKIP_ASM
int* cFE3DScreen::func_0016F1C8(int index, int list)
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

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F230__11cFE3DScreenii);
#ifdef SKIP_ASM
int* cFE3DScreen::func_0016F230(int id, int list)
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

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F2A8__11cFE3DScreenii);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016F2A8(int index, int list)
{
    if (index >= 0) {
        return *func_0016F1C8(index, list);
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

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F348__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016F348(int index)
{
    return func_0016DE00(index)->Unknown48;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F368__11cFE3DScreenif);
#ifdef SKIP_ASM
// 79.80%: checked against the assembly; the behaviour is the same; registers and which address the vector is
// reached through
void cFE3DScreen::func_0016F368(int id, float angle)
{
    float* row = func_0016DD88(id)->Unknown50.M[3];
    t3Vector position(row[0], row[1], row[2]);
    func_0016E420(-1, angle, t4Vector(1.0f, 0.0f, 0.0f, 0.0f));
    float c = fCos(angle);
    float s = fSin(angle);
    func_0016E2F8(-1, t4Vector(0.0f, c * position.Vector.Y + s * position.Vector.Z,
                               c * position.Vector.Z - s * position.Vector.Y, 0.0f));
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F448__11cFE3DScreeniff);
#ifdef SKIP_ASM
// 76.78%: checked against the assembly; the behaviour is the same; registers and order
void cFE3DScreen::func_0016F448(int id, float from, float to)
{
    if (func_0016DD88(id)) {
        func_0016E100(-1);
        tDrawMatrix& m = func_0016DD88(-1)->Unknown50;
        t4Vector v(m.M[3][0], m.M[3][1] - 400.0f, m.M[3][2] - 100.0f, m.M[3][3]);
        func_0016E7E0(&v.Vector.Y, &v.Vector.Z, func_00165B08(from, to));
        v.Vector.Z += 100.0f;
        v.Vector.Y += 400.0f;
        func_0016E2F8(-1, v);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F538__11cFE3DScreeniRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016F538(int id, const t4Vector& delta)
{
    if (func_0016DD88(id)) {
        func_0016E100(-1);
        tDrawMatrix& m = func_0016DD88(-1)->Unknown50;
        t4Vector position(m.M[3][0], m.M[3][1], m.M[3][2], m.M[3][3]);
        func_0016E2F8(-1, position + delta);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F5D8__11cFE3DScreeniRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016F5D8(int id, const t4Vector& delta)
{
    if (func_0016DD88(id)) {
        tDrawMatrix& m = func_0016DD88(-1)->Unknown50;
        t4Vector position(m.M[3][0], m.M[3][1], m.M[3][2], m.M[3][3]);
        func_0016E2F8(-1, position + delta);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F668__11cFE3DScreeniPCfi);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016F668(int id, const float* offset, int in)
{
    if (func_0016DD88(id)) {
        if (in) {
            float x = func_00165B08(offset[0], 0.0f);
            float y = func_00165B08(offset[1], 0.0f);
            float z = func_00165B08(offset[2], 0.0f);
            func_0016F538(-1, t4Vector(x, y, z, 0.0f));
        } else {
            float x = func_00165B08(0.0f, offset[0]);
            float y = func_00165B08(0.0f, offset[1]);
            float z = func_00165B08(0.0f, offset[2]);
            func_0016F538(-1, t4Vector(x, y, z, 0.0f));
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F770__11cFE3DScreenif);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016F770(int id, float value)
{
    cFE3DObject* object = func_0016DD88(id);
    if (object) {
        object->Unknown9C = value;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F7A0__11cFE3DScreeniRC11tFE3DColour);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016F7A0(int id, const tFE3DColour& colour)
{
    cFE3DObject* object = func_0016DD88(id);
    if (object) {
        object->UnknownA0 = colour;
        object->UnknownB0 = 1;
        object->UnknownA0.scale(128.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F830__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016F830(int id)
{
    cFE3DObject* object = func_0016DD88(id);
    if (object) {
        object->UnknownB0 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F858__11tFE3DColourRC11tFE3DColourT1f);
#ifdef SKIP_ASM
tFE3DColour& tFE3DColour::func_0016F858(const tFE3DColour& from, const tFE3DColour& to, float t)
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
    func_00165A10(D_002852F8.Unknown6DC / 60.0f);
    for (int i = 0; i < 2; i++) {
        if (func_00165A30(0.0f, 4.0f, 0.0f)) {
            float value;
            float period;
            func_00165A98(&value, &period);
            func_00165AC0(0.0f, 4.0f);
            float part = (1.0f - fSin(func_00165B08(0.0f, 6.2831855f))) * 0.5f;
            ASSERT(part >= 0.0f && part <= 1.0f);
            float offset = -func_00165B08(i * 0.5f * 100.0f, (i + 1) * 0.5f * 100.0f);
            float alpha;
            if (i == 1) {
                alpha = func_00165B08(1.0f, 0.0f);
            } else {
                alpha = 1.0f;
            }
            func_0016F538((i << 24) | 0x1B0, t4Vector(offset, 0.0f, 14.0f, 0.0f));
            func_0016F770(-1, alpha);
            func_0016F538((i << 24) | 0x364, t4Vector(offset, 0.0f, 14.0f, 0.0f));
            func_0016F770(-1, alpha);
            func_0016F538((i << 24) | 0x1B1, t4Vector(offset, 0.0f, 16.0f, 0.0f));
            func_0016F770(-1, alpha);
            func_0016F538((i << 24) | 0x365, t4Vector(offset, 0.0f, 16.0f, 0.0f));
            func_0016F770(-1, alpha);
            func_00165AB0(value, period);
        }
    }
    if (func_00165A30(Unknown8, 5.0f, 0.0f)) {
        float value;
        float period;
        func_00165A98(&value, &period);
        func_00165AC0(Unknown8, 5.0f);
        float glow = fSin(func_00165B08(0.0f, 6.2831855f) * 4.0f);
        tFE3DColour from;
        from.set(1.0f, 1.0f, 0.8f, 0.0f);
        tFE3DColour to;
        to.set(1.0f, 1.0f, 0.8f, 0.7529412f);
        tFE3DColour colour;
        colour.func_0016F858(from, to, glow);
        *reinterpret_cast<tFE3DColour*>(D_00280F28) = colour;
        int id = func_0016F348(UnknownB3C->Unknown46C);
        float wave;
        if (UnknownB30) {
            if (UnknownB34) {
                wave = 1.0f;
            } else {
                wave = -1.0f;
            }
        } else {
            wave = fSin(func_00165B08(0.0f, 6.2831855f) * 4.0f);
        }
        float pulse = (wave + 1.0f) / 11.0f + 1.01f;
        func_0016E100(id);
        func_0016E340(-1, pulse);
        int other = func_0016EF88(id);
        if (other >= 0) {
            if (func_0016DD88(other)) {
                func_0016E100(other);
                func_0016E340(-1, pulse);
            }
        }
        int number = func_0016C390(func_0016F2D8(id, UnknownB3C->Unknown46C), UnknownB20);
        func_0016E100(number);
        func_0016E340(-1, pulse);
        int* linked = func_0016F230(id, UnknownB3C->Unknown46C);
        if (*linked >= 0) {
            func_0016E100(*linked);
            func_0016E340(-1, pulse);
        }
        UnknownC = pulse;
        func_00165AB0(value, period);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FD88__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016FD88()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FD90__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016FD90(int id, int list)
{
    func_0016F018(func_0016F348(list), list);
    func_0016FEB8(id, list);
    func_0016EEC0(func_0016F348(list), list);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FE18__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016FE18(int id, int list)
{
    func_0016FEB8(id, list);
    func_0016EEC0(func_0016F348(list), list);
    if (UnknownB1C && UnknownB38 != 3) {
        UnknownB1C = 0;
        gpBXAudio->SayFrontEndLine(func_0016F160(), 0);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FEB8__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016FEB8(int id, int list)
{
    UnknownB3C->Unknown4C8.func_00169E00(id, list);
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

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FF58__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016FF58()
{
    func_0016E990(0x2000348, 0x12);
    for (int i = 0; i < 2; i++) {
        func_0016E858((i << 24) | 0x1B0, i);
        func_0016E858((i << 24) | 0x364, i);
        func_0016E858((i << 24) | 0x1B1, i);
        func_0016E858((i << 24) | 0x365, i);
    }
    func_0016E858(0x358, 0xF);
    func_0016E858(0x35B, 0xF);
    func_0016E858(0x359, 0xF);
    func_0016E990(0x35A, 0xF);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170030__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170030(int a, int b)
{
    UnknownB20 = b;
    func_0016FF58();
    func_0016E858(0x362, 0xE);
    func_0016E858(0x363, 0xE);
    if (a == 1) {
        func_0016E858(0x319, 8);
        func_0016E858(0x318, 8);
        if (b) {
            int* entry = D_00280EC8;
            do {
                if (b & 1) {
                    func_0016E858(*entry, 0xA);
                }
                b >>= 1;
                entry++;
            } while (b);
        }
    }
    func_0016E990(0x348, 0x11);
    func_0016E990(0x324, 0x11);
    func_0016E990(0x168, 0x12);
    func_0016E990(0x169, 0x12);
    func_0016E990(0x161, 0x12);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170138__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_00170138(int bits)
{
    int count = 0;
    while (bits) {
        count += bits & 1;
        bits >>= 1;
    }
    return count;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170168__11cFE3DScreenii);
#ifdef SKIP_ASM
int cFE3DScreen::func_00170168(int buttons, int held)
{
    if (func_00170138(held & 0x1E000F) >= 2) {
        buttons &= 0xFFE1FFF0;
    }
    if (func_00170138(held & 0x9F0) >= 2) {
        buttons &= 0xFFFFF60F;
    }
    return buttons;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_001701F0__11cFE3DScreeni);
#ifdef SKIP_ASM
// 96.57%: checked against the assembly; the behaviour is the same; register choice
// Reads the pads for one player, or for all with -1: what was pressed, with a repeat while a direction is held.
void cFE3DScreen::func_001701F0(int player)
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
        pressed = func_00170168(pressed, held);
    }
    Unknown520[2][player + 1] = pressed;
    int any = Unknown520[2][0] & 0x130;
    Unknown520[2][1] |= any;
    Unknown520[2][2] |= any;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_001703B8__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_001703B8(int index)
{
    return Unknown520[2][index + 1];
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

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170480__11cFE3DScreeni);
#ifdef SKIP_ASM
// Says the line of the entry given, or of the one the module has picked.
void cFE3DScreen::func_00170480(int index)
{
    reinterpret_cast<cSpeechSys*>(gpBXAudio)->func_00209730(0);
    if (index == -1) {
        int value = func_0016F2D8(func_0016F348(UnknownB3C->Unknown46C), 0) + 1;
        gpBXAudio->SayFrontEndLine(func_0016F160(), value);
    } else {
        int list = func_0016F160();
        int value = func_0016F2D8(func_0016F348(index), index);
        gpBXAudio->SayFrontEndLine(list, value + 1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170590__11cFE3DScreeniii);
#ifdef SKIP_ASM
// 22.23%: checked against the assembly; the behaviour is the same; the loop and the switch are laid out another
// way, with the same calls and tests
void cFE3DScreen::func_00170590(int buttons, int player, int skip)
{
    int current = func_0016F348(player);
    int first = current;
    int steps = 0;
    int next = 0;
    for (;;) {
        switch (buttons) {
        case 8:
        case 0x100000:
            next = func_0016DE00(player)->UnknownC4;
            break;
        case 4:
        case 0x80000:
            next = func_0016DE00(player)->UnknownC8;
            break;
        case 1:
        case 0x20000:
            next = func_0016DE00(player)->UnknownCC;
            break;
        case 2:
        case 0x40000:
            next = func_0016DE00(player)->UnknownD0;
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
            func_0016F018(func_0016F348(player), player);
            func_0016FE18(next, player);
            func_0016EEC0(func_0016F348(player), player);
            if (next == first && steps > 0) {
                return;
            }
        }
        if (!(buttons & 0x18000C)) {
            if (func_0016DE00(player)->Unknown98 & 8) {
                buttons = 4;
            } else if (func_0016DE00(player)->Unknown98 & 0x10) {
                buttons = 4;
            }
        }
        steps++;
        if (!(func_0016DE00(player)->Unknown98 & 0x10)) {
            if (!skip) {
                return;
            }
            if (!(func_0016DE00(player)->Unknown98 & 8)) {
                return;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_001707A8__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_001707A8(int screen, int value)
{
    if (screen == 7) {
        value = 0;
    }
    if (value < 0) {
        value = UnknownB3C->Unknown46C;
    }
    UnknownB3C->func_00168470(screen, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_001707C8__11cFE3DScreeni);
#ifdef SKIP_ASM
unsigned short* cFE3DScreen::func_001707C8(int id)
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
    func_00168A48(colour.R, colour.G, colour.B);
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
    UnknownB48 = func_00165B00();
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
