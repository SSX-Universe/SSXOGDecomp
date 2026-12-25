// This game's box of wrapped text (SSX Tricky's cTextBlock in _Unknown/tu_00196128), written from the assembly
// with Tricky's source as the guide.
#include "common.h"

#ifdef SKIP_ASM
#include "bxassert.h"
#include "realmem.h"
#include "math/eamath.h"
#include "render/font.h"
#include "render/unknown337fe8.h"
#include "ui/textblock.h"
#include "ui/overlaytextcolours.h"

int libc__strlen(const char* text); // the length of a text
int textLength(const unsigned short* text); // the length of a 16-bit string
unsigned short* copyText(unsigned short* dest, const unsigned short* src); // copies a 16-bit string
unsigned short* widenText(unsigned short* dest, const char* src); // widens a string
void appendText(unsigned short* dest, const unsigned short* src); // adds src to the end of dest

extern unsigned short kWideSpace[2];
#endif

INCLUDE_ASM("ui/textblock", __14cUnknown19AA08);
#ifdef SKIP_ASM
cUnknown19AA08::cUnknown19AA08()
{
    init();
}
#endif

INCLUDE_ASM("ui/textblock", _$_14cUnknown19AA08);
#ifdef SKIP_ASM
cUnknown19AA08::~cUnknown19AA08()
{}
#endif

// An empty function; nothing is known about it.
INCLUDE_ASM("ui/textblock", func_0019AA50);
#ifdef SKIP_ASM
extern "C" void func_0019AA50()
{
}
#endif

INCLUDE_ASM("ui/textblock", draw__14cUnknown19AA08);
#ifdef SKIP_ASM
// Draws the lines from FirstLine on through the font itself, each over a black copy if Unknown1428 is set.
void cUnknown19AA08::draw()
{
    float y = Y;
    for (int i = FirstLine; i < 0x80 && Lines[i]; i++) {
        float x = X;
        if (Centred) {
            x += Width * 0.5f - LineWidths[i] * 0.5f;
        } else if (RightAligned) {
            x += Width - LineWidths[i];
        } else if (i) {
            x += LineIndent;
        }
        if (*Lines[i]) {
            if (HasShadow) {
                gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
                Font->text(x + 2.0f, y + 2.0f, Lines[i], Scale);
            }
            gShapeRenderer.setColour(TextColour);
            Font->text(x, y, Lines[i], Scale);
            if (i == FirstLine) {
                FirstLineX = EA::Math::floatToInt(x);
                FirstLineY = EA::Math::floatToInt(y);
            }
        }
        y += LineHeight;
    }
}
#endif

INCLUDE_ASM("ui/textblock", drawCentred__14cUnknown19AA08);
#ifdef SKIP_ASM
// Draws the text in the middle of its box.
void cUnknown19AA08::drawCentred()
{
    if (getNumLines()) {
        float y = Y;
        float x = X;
        float height = LineHeight * (getNumLines() - 1) + Font->MaxCharHeight;
        if (height < Height) {
            Y += (Height - height) * 0.5f;
        }
        float width = getWidth();
        if (!Centred && !RightAligned && width < Width) {
            X += (Width - width) * 0.5f;
        }
        draw();
        Y = y;
        X = x;
    } else {
        draw();
    }
}
#endif

INCLUDE_ASM("ui/textblock", drawVCentred__14cUnknown19AA08);
#ifdef SKIP_ASM
// Draws the text Unknown1448 to the right, in the middle of its box from top to bottom.
void cUnknown19AA08::drawVCentred()
{
    if (getNumLines()) {
        float y = Y;
        float x = X;
        float height = LineHeight * (getNumLines() - 1) + Font->MaxCharHeight;
        if (height < Height) {
            Y += (Height - height) * 0.5f;
        }
        X += ShiftX;
        draw();
        Y = y;
        X = x;
    } else {
        float x = X;
        X += ShiftX;
        draw();
        X = x;
    }
}
#endif

INCLUDE_ASM("ui/textblock", init__14cUnknown19AA08);
#ifdef SKIP_ASM
void cUnknown19AA08::init()
{
    SplitText[0] = 0;
    Text[0] = 0;
    Centred = 0;
    RightAligned = 0;
    TextColour = OverlayWhite;
    HasShadow = 1;
    X = 0.0f;
    Y = 0.0f;
    Width = 100.0f;
    Height = 100.0f;
    setLineHeight(9.0f);
    FirstLine = 0;
    Scale = 1.0f;
    LineIndent = 0.0f;
    ShiftX = 0.0f;
    for (int i = 0; i < 0x80; i++) {
        Lines[i] = 0;
    }
}
#endif

INCLUDE_ASM("ui/textblock", clearText__14cUnknown19AA08);
#ifdef SKIP_ASM
// Empties the text.
void cUnknown19AA08::clearText()
{
    SplitText[0] = 0;
    Text[0] = 0;
    for (int i = 0; i < 0x80; i++) {
        Lines[i] = 0;
    }
}
#endif

INCLUDE_ASM("ui/textblock", setFont__14cUnknown19AA08P5cFont);
#ifdef SKIP_ASM
// Sets the font, with lines three units higher than its characters.
void cUnknown19AA08::setFont(cFont* font)
{
    Font = font;
    setLineHeight(font->MaxCharHeight + 3.0f);
    wrapText();
}
#endif

INCLUDE_ASM("ui/textblock", setRect__14cUnknown19AA08ffff);
#ifdef SKIP_ASM
void cUnknown19AA08::setRect(float x, float y, float w, float h)
{
    X = x;
    Y = y;
    Width = w;
    Height = h;
}
#endif

INCLUDE_ASM("ui/textblock", addText__14cUnknown19AA08PCUs);
#ifdef SKIP_ASM
// Adds to the text, after a space unless it ends with a backslash (which starts a new line).
int cUnknown19AA08::addText(const unsigned short* text)
{
    ASSERT(textLength(text) < 0x400);
    if (Text[0]) {
        if (Text[textLength(Text) - 1] != '\\') {
            appendText(Text, kWideSpace);
        }
        appendText(Text, text);
    } else {
        copyText(Text, text);
    }
    FirstLine = 0;
    return wrapText();
}
#endif

INCLUDE_ASM("ui/textblock", addText__14cUnknown19AA08PCc);
#ifdef SKIP_ASM
// Sets the text from a string of bytes; the copy has no room for the terminator.
int cUnknown19AA08::addText(const char* text)
{
    int length = libc__strlen(text);
    if (length <= 0) {
        return wrapText();
    }
    unsigned short* wide = new ("temp", 0x10) unsigned short[length];
    widenText(wide, text);
    int result = addText(wide);
    delete[] wide;
    return result;
}
#endif

INCLUDE_ASM("ui/textblock", setScale__14cUnknown19AA08ff);
#ifdef SKIP_ASM
// Sets the text's scale, and the height of a line as a part of the font's.
void cUnknown19AA08::setScale(float scale, float height)
{
    Scale = scale;
    setLineHeight((Font->MaxCharHeight + 3.0f) * height);
}
#endif

INCLUDE_ASM("ui/textblock", wrapText__14cUnknown19AA08);
#ifdef SKIP_ASM
// Splits the text into lines that fit the box and gives how many there are.
int cUnknown19AA08::wrapText()
{
    FirstLine = 0;
    for (int j = 0; j < 0x80; j++) {
        Lines[j] = 0;
    }
    copyText(SplitText, Text);
    if (SplitText[0]) {
        unsigned short* p = SplitText;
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
                LineWidths[i] = Font->textExtent(start, 0, Scale);
                float indent = 0.0f;
                if (i) {
                    indent = LineIndent;
                }
                if (width < LineWidths[i] + indent || newLine) {
                    if (*space == ' ' && !newLine) {
                        *space = 0;
                        LineWidths[i] = Font->textExtent(start, 0, Scale);
                        Lines[i] = start;
                        i++;
                        space++;
                        *p = saved;
                        start = space;
                        if (end && i < 0x80) {
                            LineWidths[i] = Font->textExtent(space, 0, Scale);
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
    return getNumLines();
}
#endif

INCLUDE_ASM("ui/textblock", getNumLines__14cUnknown19AA08);
#ifdef SKIP_ASM
int cUnknown19AA08::getNumLines()
{
    int i;
    for (i = 0; i < 0x80 && Lines[i]; i++) {
    }
    return i;
}
#endif

INCLUDE_ASM("ui/textblock", getWidth__14cUnknown19AA08);
#ifdef SKIP_ASM
// The width of the longest line.
int cUnknown19AA08::getWidth()
{
    int longest = 0;
    for (int i = 0; i < 0x80 && Lines[i]; i++) {
        if (longest < LineWidths[i]) {
            longest = LineWidths[i];
        }
    }
    return longest;
}
#endif

INCLUDE_ASM("ui/textblock", _GLOBAL_$I$__14cUnknown19AA08);

INCLUDE_ASM("ui/textblock", textBlockSetColour__9c2DRenderRC5tARGB);
#ifdef SKIP_ASM
// This file's copy of setColour.
void c2DRender::textBlockSetColour(const tARGB& colour)
{
    setColourValues(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("ui/textblock", textBlockFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void textBlockFreeBlock(void* block)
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

INCLUDE_ASM("ui/textblock", textBlockFreeArray__FPv);
#ifdef SKIP_ASM
// A second copy of the same code.
void textBlockFreeArray(void* block)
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

INCLUDE_ASM("ui/textblock", textBlockSetColourValues__9c2DRenderffff);
#ifdef SKIP_ASM
// This file's copy of setColourValues.
void c2DRender::textBlockSetColourValues(float a, float r, float g, float b)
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
unsigned short kWideSpace[2] = { ' ', 0 };
unsigned short kWideBackslash[2] = { '\\', 0 };
unsigned short kWideEmptyString[1] = { 0 };
#endif
