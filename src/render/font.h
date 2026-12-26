// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef RENDER_FONT_H
#define RENDER_FONT_H

#include "common.h"
#include "stdarg.h"
#include "render/unknown337fe8.h"

struct SHAPE;
struct tRect;

// One character of a font texture (SSX 3's name and members). Size 0xC.
struct tGlyph {
    /* 0x0 */ unsigned short code;
    /* 0x2 */ unsigned char width;
    /* 0x3 */ unsigned char height;
    /* 0x4 */ unsigned short u;
    /* 0x6 */ unsigned short v;
    /* 0x8 */ signed char advance;
    /* 0x9 */ signed char xoffset;
    /* 0xA */ signed char yoffset;
    /* 0xB */ unsigned char pad;
};

// A character in font files older than version 200, not aligned (descriptive name; the members are tGlyph's). Size 0xB.
struct tPackedGlyph {
    /* 0x0 */ unsigned char code[2];
    /* 0x2 */ unsigned char width;
    /* 0x3 */ unsigned char height;
    /* 0x4 */ unsigned char u[2];
    /* 0x6 */ unsigned char v[2];
    /* 0x8 */ unsigned char advance;
    /* 0x9 */ unsigned char xoffset;
    /* 0xA */ unsigned char yoffset;
};

// The header of a font file in memory (SSX 3's stand-in). Only the fields linkFont reads are named.
struct tFontFile {
    /* 0x00 */ int Magic; // 'FNTS'
    /* 0x04 */ char Unknown04[0x4];
    /* 0x08 */ short Version; // the file's version (Tricky reads glyphs of 12 bytes from 200 on; this game doesn't look)
    /* 0x0A */ short NumGlyphs;
    /* 0x0C */ char Unknown0C[0x4];
    /* 0x10 */ signed char OffsetX;
    /* 0x11 */ signed char OffsetY;
    /* 0x12 */ char Unknown12[0x2];
    /* 0x14 */ int GlyphTableOffset;
    /* 0x18 */ char Unknown18[0x4];
    /* 0x1C */ int ShapeOffset;
};

// A bitmap font (SSX 3's cFont). Size 0x34: this game's has no position offset (Tricky's Unknown20 and Unknown24),
// and it draws its text itself (Tricky's cPS2GraphicsMan::DrawString3D). Checked against render/font's functions.
// The names with an address in them are this game's.
class cFont {
public:
    cFont();
    cFont(const char* fileName, int memFlags); // memFlags isn't used
    ~cFont();
    void loadFont(const char* fileName, int memFlags);
    void purge();
    void linkFont(const char* data, int advance, int offsetY);
    const tGlyph* findChar(int code) const;
    void downloadTexture(const SHAPE* shape);
    // Formatted text at a position, at the font's own size (the names follow Tricky's text and textf).
    void text(int x, int y, const char* format, ...);
    void text(int x, int y, const unsigned short* format, ...);
    void text(float x, float y, const char* format, ...);
    void text(float x, float y, const unsigned short* format, ...);
    // The same at a scale.
    void textf(float scale, float x, float y, const char* format, ...);
    void textf(float scale, float x, float y, const unsigned short* format, ...);
    void textf(float scale, int x, int y, const char* format, ...); // where the scale sits in the list is a guess
    void textf(float scale, int x, int y, const unsigned short* format, ...);
    // Formatted text over a black copy of itself two units down and to the right.
    void textShadowed(float x, float y, const char* format, ...);
    void textShadowed(float x, float y, const unsigned short* format, ...);
    void textShadowed(float scale, float x, float y, const char* format, ...);
    void textShadowed(float scale, float x, float y, const unsigned short* format, ...);
    // The functions the variadic ones end in.
    void vtextf(float x, float y, const char* format, va_list args);
    void vtextf(float x, float y, const unsigned short* format, va_list args);
    void vtextf(float scale, float x, float y, const char* format, va_list args);
    void vtextf(float scale, float x, float y, const unsigned short* format, va_list args);
    // Draws str at (x, y).
    void text(float x, float y, const char* str, float scale);
    void text(float x, float y, const unsigned short* str, float scale);
    // Formats value with format and draws it, with a shadow, so that the glyph of format's first character is
    // centred on (x, y). The string is last: retail loads it after the floats (renderFront of the record table).
    void textCentredShadowed(float x, float y, float value, const char* format);
    void textCentredShadowed(float x, float y, float value, const unsigned short* format);
    // Descriptive name. An inline, as retail reads the scale before the call it is multiplied with (func_00154E20).
    float getScaleX() const { return ScaleX; }
    float getScaleY() const { return ScaleY; } // descriptive name, as are the two below
    void setScale(float x, float y)
    {
        ScaleX = x;
        ScaleY = y;
    }
    float getCharWidth(char ch) const { return getScaleX() * charAdvance(ch); } // its advance at the font's size
    int textExtent(const char* str, tRect* rect, float scale) const; // the width, and the bounds if rect isn't 0
    int textExtent(const unsigned short* str, tRect* rect, float scale) const;
    int charAdvance(char ch) const;
    int charAdvance(unsigned short ch) const;

    /* 0x00 */ int MemFlags; // the memory flags it was loaded with
    /* 0x04 */ int NumGlyphs;
    /* 0x08 */ tGlyph* Glyphs;
    /* 0x0C */ int MaxCharHeight;
    /* 0x10 */ int OffsetX;
    /* 0x14 */ int OffsetY;
    /* 0x18 */ float ScaleX;
    /* 0x1C */ float ScaleY;
    /* 0x20 */ int FirstCode;
    /* 0x24 */ int LastLinearCode;
    /* 0x28 */ int TextureWidth; // the texture's width and height; text() divides v by this one and u by the next
    /* 0x2C */ int TextureHeight;
    /* 0x30 */ int TextureID;
};

// What draws a line of text with a font, all of it or its first count characters (named after its first function).
class cTextPrinter {
public:
    cTextPrinter();
    ~cTextPrinter();
    void func_0019DEF0(int align, const char* text, float scale, float x, float y, int count, int shadow);
    void func_0019DF90(int align, float scale, float x, float y, const unsigned short* text, int count, int shadow,
                       int unknown);
    void func_0019E380(cFont* font);
    // Descriptive name: whether the characters typed play a sound. func_001C0058__16cUnlockedOverlay has it inlined:
    // it writes the member through a kept address of the object, where a direct write uses the stack pointer.
    void setSound(int value) { Unknown04 = value; }

    /* 0x0 */ cFont* Unknown00;
    /* 0x4 */ int Unknown04; // set: each character typed plays a sound
};

// The same with a blinking cursor after the text (named after its first function).
class cCursorTextPrinter : public cTextPrinter {
public:
    cCursorTextPrinter();
    ~cCursorTextPrinter();
    void func_0019E3B8(int align, const char* text, float scale, float x, float y, int count, int shadow, int cursor);
    void func_0019E460(int align, float scale, float x, float y, const unsigned short* text, int count, int shadow,
                       int cursor);
};

unsigned short* widenText(unsigned short* out, const char* text); // widens a string

#endif /* RENDER_FONT_H */
