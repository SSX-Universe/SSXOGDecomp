// This game's box of wrapped text, written from the assembly (0x19AA08-0x19B5E0). SSX Tricky's version is
// cUnknown195FF0 (_Unknown/tu_00196128), with its members in another order and a different draw function.
#ifndef UNKNOWN_TU_0019AA08_H
#define UNKNOWN_TU_0019AA08_H

#include "render/bxps2tex.h"

class cFont;

// A box of wrapped text: a font, the box it is drawn in and a 16-bit string split into lines. Size 0x144C. The
// class is named after its first function; no name for it is known.
class cUnknown19AA08 {
public:
    cUnknown19AA08();
    ~cUnknown19AA08();
    void func_0019AA58(); // draws the lines from FirstLine on
    void func_0019AC28(); // draws the text in the middle of its box
    void func_0019AD50(); // draws the text Unknown1448 to the right, in the middle of its box from top to bottom
    void func_0019AE30(); // sets every member to its default
    void func_0019AEE0(); // empties it
    void func_0019AF18(cFont* font);
    void func_0019AF40(float x, float y, float w, float h);
    int func_0019AF58(const unsigned short* text); // adds to the text; gives the number of lines
    int func_0019B000(const char* text); // widens the string first
    void func_0019B0B8(float scale, float height);
    int func_0019B0E0(); // splits the text into lines that fit the box and gives how many there are
    int func_0019B358(); // how many lines the text has
    int func_0019B388(); // the width of the longest line
    // Descriptive name (an inline of the original, inferred: the track screen's constructor stores the three through
    // the box's address).
    void setUnknown1420(int a, int b, int c)
    {
        Unknown1424 = b;
        Unknown1420 = a;
        Unknown1428 = c;
    }
    // Descriptive name: sets the height of a line (Tricky's func_001961E8, out of line there).
    void setLineHeight(float value) { LineHeight = value; }

    /* 0x0000 */ unsigned short* Lines[0x80]; // descriptive name: the start of each line in Unknown0200
    /* 0x0200 */ unsigned short Unknown0200[0x400]; // the string, split into lines
    /* 0x0A00 */ unsigned short Unknown0A00[0x400]; // the string
    /* 0x1200 */ int Unknown1200[0x80]; // the width of each line
    /* 0x1400 */ cFont* Font;
    /* 0x1404 */ float X; // the box (descriptive names)
    /* 0x1408 */ float Y;
    /* 0x140C */ float Width;
    /* 0x1410 */ float Height;
    /* 0x1414 */ float LineHeight;
    /* 0x1418 */ float Scale;
    /* 0x141C */ int FirstLine; // the first line drawn
    /* 0x1420 */ int Unknown1420; // set: each line is centred
    /* 0x1424 */ int Unknown1424; // set: each line is aligned right
    /* 0x1428 */ int Unknown1428; // set: the text has a black shadow
    /* 0x142C */ float Unknown142C; // how far every line but the first starts to the right
    /* 0x1430 */ tARGB Unknown1430; // the colour
    /* 0x1440 */ int Unknown1440; // where the first line was drawn
    /* 0x1444 */ int Unknown1444;
    /* 0x1448 */ float Unknown1448; // how far to the right func_0019AD50 draws the text
};

#endif /* UNKNOWN_TU_0019AA08_H */
