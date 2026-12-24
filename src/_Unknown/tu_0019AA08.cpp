// This game's box of wrapped text (SSX Tricky's cUnknown195FF0 in _Unknown/tu_00196128), written from the assembly
// with Tricky's source as the guide.
#include "common.h"

#ifdef SKIP_ASM
#include "bxassert.h"
#include "realmem.h"
#include "math/eamath.h"
#include "render/font.h"
#include "render/unknown337fe8.h"
#include "_Unknown/tu_0019AA08.h"
#include "ui/overlaytextcolours.h"

int func_0025BCF8(const char* text); // the length of a text
int func_0019A7C0(const unsigned short* text); // the length of a 16-bit string
unsigned short* func_0019A7F8(unsigned short* dest, const unsigned short* src); // copies a 16-bit string
unsigned short* func_0019A830(unsigned short* dest, const char* src); // widens a string
void func_0019A870(unsigned short* dest, const unsigned short* src); // adds src to the end of dest

extern unsigned short D_002C4FF8[2];
#endif

INCLUDE_ASM("_Unknown/tu_0019AA08", __14cUnknown19AA08);
#ifdef SKIP_ASM
cUnknown19AA08::cUnknown19AA08()
{
    func_0019AE30();
}
#endif

INCLUDE_ASM("_Unknown/tu_0019AA08", _$_14cUnknown19AA08);
#ifdef SKIP_ASM
cUnknown19AA08::~cUnknown19AA08()
{}
#endif

// An empty function; nothing is known about it.
INCLUDE_ASM("_Unknown/tu_0019AA08", func_0019AA50);
#ifdef SKIP_ASM
extern "C" void func_0019AA50()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0019AA08", func_0019AA58__14cUnknown19AA08);
#ifdef SKIP_ASM
// Draws the lines from FirstLine on through the font itself, each over a black copy if Unknown1428 is set.
void cUnknown19AA08::func_0019AA58()
{
    float y = Y;
    for (int i = FirstLine; i < 0x80 && Lines[i]; i++) {
        float x = X;
        if (Unknown1420) {
            x += Width * 0.5f - Unknown1200[i] * 0.5f;
        } else if (Unknown1424) {
            x += Width - Unknown1200[i];
        } else if (i) {
            x += Unknown142C;
        }
        if (*Lines[i]) {
            if (Unknown1428) {
                D_0028AD30.setColour(1.0f, 0.0f, 0.0f, 0.0f);
                Font->text(x + 2.0f, y + 2.0f, Lines[i], Scale);
            }
            D_0028AD30.func_00176E38(Unknown1430);
            Font->text(x, y, Lines[i], Scale);
            if (i == FirstLine) {
                Unknown1440 = EA::Math::floatToInt(x);
                Unknown1444 = EA::Math::floatToInt(y);
            }
        }
        y += LineHeight;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0019AA08", func_0019AC28__14cUnknown19AA08);
#ifdef SKIP_ASM
// Draws the text in the middle of its box.
void cUnknown19AA08::func_0019AC28()
{
    if (func_0019B358()) {
        float y = Y;
        float x = X;
        float height = LineHeight * (func_0019B358() - 1) + Font->MaxCharHeight;
        if (height < Height) {
            Y += (Height - height) * 0.5f;
        }
        float width = func_0019B388();
        if (!Unknown1420 && !Unknown1424 && width < Width) {
            X += (Width - width) * 0.5f;
        }
        func_0019AA58();
        Y = y;
        X = x;
    } else {
        func_0019AA58();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0019AA08", func_0019AD50__14cUnknown19AA08);
#ifdef SKIP_ASM
// Draws the text Unknown1448 to the right, in the middle of its box from top to bottom.
void cUnknown19AA08::func_0019AD50()
{
    if (func_0019B358()) {
        float y = Y;
        float x = X;
        float height = LineHeight * (func_0019B358() - 1) + Font->MaxCharHeight;
        if (height < Height) {
            Y += (Height - height) * 0.5f;
        }
        X += Unknown1448;
        func_0019AA58();
        Y = y;
        X = x;
    } else {
        float x = X;
        X += Unknown1448;
        func_0019AA58();
        X = x;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0019AA08", func_0019AE30__14cUnknown19AA08);
#ifdef SKIP_ASM
void cUnknown19AA08::func_0019AE30()
{
    Unknown0200[0] = 0;
    Unknown0A00[0] = 0;
    Unknown1420 = 0;
    Unknown1424 = 0;
    Unknown1430 = OverlayWhite;
    Unknown1428 = 1;
    X = 0.0f;
    Y = 0.0f;
    Width = 100.0f;
    Height = 100.0f;
    setLineHeight(9.0f);
    FirstLine = 0;
    Scale = 1.0f;
    Unknown142C = 0.0f;
    Unknown1448 = 0.0f;
    for (int i = 0; i < 0x80; i++) {
        Lines[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0019AA08", func_0019AEE0__14cUnknown19AA08);
#ifdef SKIP_ASM
// Empties the text.
void cUnknown19AA08::func_0019AEE0()
{
    Unknown0200[0] = 0;
    Unknown0A00[0] = 0;
    for (int i = 0; i < 0x80; i++) {
        Lines[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0019AA08", func_0019AF18__14cUnknown19AA08P5cFont);
#ifdef SKIP_ASM
// Sets the font, with lines three units higher than its characters.
void cUnknown19AA08::func_0019AF18(cFont* font)
{
    Font = font;
    setLineHeight(font->MaxCharHeight + 3.0f);
    func_0019B0E0();
}
#endif

INCLUDE_ASM("_Unknown/tu_0019AA08", func_0019AF40__14cUnknown19AA08ffff);
#ifdef SKIP_ASM
void cUnknown19AA08::func_0019AF40(float x, float y, float w, float h)
{
    X = x;
    Y = y;
    Width = w;
    Height = h;
}
#endif

INCLUDE_ASM("_Unknown/tu_0019AA08", func_0019AF58__14cUnknown19AA08PCUs);
#ifdef SKIP_ASM
// Adds to the text, after a space unless it ends with a backslash (which starts a new line).
int cUnknown19AA08::func_0019AF58(const unsigned short* text)
{
    ASSERT(func_0019A7C0(text) < 0x400);
    if (Unknown0A00[0]) {
        if (Unknown0A00[func_0019A7C0(Unknown0A00) - 1] != '\\') {
            func_0019A870(Unknown0A00, D_002C4FF8);
        }
        func_0019A870(Unknown0A00, text);
    } else {
        func_0019A7F8(Unknown0A00, text);
    }
    FirstLine = 0;
    return func_0019B0E0();
}
#endif

INCLUDE_ASM("_Unknown/tu_0019AA08", func_0019B000__14cUnknown19AA08PCc);
#ifdef SKIP_ASM
// Sets the text from a string of bytes; the copy has no room for the terminator.
int cUnknown19AA08::func_0019B000(const char* text)
{
    int length = func_0025BCF8(text);
    if (length <= 0) {
        return func_0019B0E0();
    }
    unsigned short* wide = new ("temp", 0x10) unsigned short[length];
    func_0019A830(wide, text);
    int result = func_0019AF58(wide);
    delete[] wide;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_0019AA08", func_0019B0B8__14cUnknown19AA08ff);
#ifdef SKIP_ASM
// Sets the text's scale, and the height of a line as a part of the font's.
void cUnknown19AA08::func_0019B0B8(float scale, float height)
{
    Scale = scale;
    setLineHeight((Font->MaxCharHeight + 3.0f) * height);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019AA08", func_0019B0E0__14cUnknown19AA08);
#ifdef SKIP_ASM
// Splits the text into lines that fit the box and gives how many there are.
int cUnknown19AA08::func_0019B0E0()
{
    FirstLine = 0;
    for (int j = 0; j < 0x80; j++) {
        Lines[j] = 0;
    }
    func_0019A7F8(Unknown0200, Unknown0A00);
    if (Unknown0200[0]) {
        unsigned short* p = Unknown0200;
        unsigned short* start = p;
        unsigned short* space = p;
        bool end = false;
        int width = Width;
        for (int i = 0; !end && i < 0x80; p++) {
            end = *p == 0;
            bool newLine = *p == '\\';
            bool blank = *p == ' ';
            if (blank || end || newLine) {
                unsigned short saved = *p;
                *p = 0;
                Unknown1200[i] = Font->textExtent(start, 0, Scale);
                float indent = 0.0f;
                if (i) {
                    indent = Unknown142C;
                }
                if (width < Unknown1200[i] + indent || newLine) {
                    if (*space == ' ' && !newLine) {
                        *space = 0;
                        Unknown1200[i] = Font->textExtent(start, 0, Scale);
                        Lines[i] = start;
                        i++;
                        space++;
                        *p = saved;
                        start = space;
                        if (end && i < 0x80) {
                            Unknown1200[i] = Font->textExtent(space, 0, Scale);
                            Lines[i] = space;
                            i++;
                        }
                    } else {
                        Lines[i] = start;
                        i++;
                        space = p + 1;
                        start = p + 1;
                    }
                } else if (end) {
                    Lines[i] = start;
                    i++;
                } else {
                    *p = saved;
                    space = p;
                }
            }
        }
    }
    return func_0019B358();
}
#endif

INCLUDE_ASM("_Unknown/tu_0019AA08", func_0019B358__14cUnknown19AA08);
#ifdef SKIP_ASM
int cUnknown19AA08::func_0019B358()
{
    int i;
    for (i = 0; i < 0x80 && Lines[i]; i++) {
    }
    return i;
}
#endif

INCLUDE_ASM("_Unknown/tu_0019AA08", func_0019B388__14cUnknown19AA08);
#ifdef SKIP_ASM
// The width of the longest line.
int cUnknown19AA08::func_0019B388()
{
    int longest = 0;
    for (int i = 0; i < 0x80 && Lines[i]; i++) {
        if (longest < Unknown1200[i]) {
            longest = Unknown1200[i];
        }
    }
    return longest;
}
#endif

INCLUDE_ASM("_Unknown/tu_0019AA08", _GLOBAL_$I$__14cUnknown19AA08);

INCLUDE_ASM("_Unknown/tu_0019AA08", func_0019B4B8__14cUnknown337FE8RC5tARGB);
#ifdef SKIP_ASM
// This file's copy of func_00176E38.
void cUnknown337FE8::func_0019B4B8(const tARGB& colour)
{
    func_00177900(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019AA08", func_0019B4D0__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void func_0019B4D0(void* block)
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

INCLUDE_ASM("_Unknown/tu_0019AA08", func_0019B538__FPv);
#ifdef SKIP_ASM
// A second copy of the same code.
void func_0019B538(void* block)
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

INCLUDE_ASM("_Unknown/tu_0019AA08", func_0019B5A0__14cUnknown337FE8ffff);
#ifdef SKIP_ASM
// This file's copy of func_00177900.
void cUnknown337FE8::func_0019B5A0(float a, float r, float g, float b)
{
    ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
    Colour.A = a;
    Colour.R = r;
    Colour.G = g;
    Colour.B = b;
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data: three wide strings (a space, a backslash and an empty one). Nothing refers to the
// last two.
unsigned short D_002C4FF8[2] = { ' ', 0 };
unsigned short D_002C5000[2] = { '\\', 0 };
unsigned short D_002C5008[1] = { 0 };
#endif
