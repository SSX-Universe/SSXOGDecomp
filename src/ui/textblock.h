// This game's box of wrapped text, written from the assembly (0x19AA08-0x19B5E0). SSX Tricky's version is
// cTextBlock (_Unknown/tu_00196128), with its members in another order and a different draw function.
#ifndef UI_TEXTBLOCK_H
#define UI_TEXTBLOCK_H

#include "render/bxps2tex.h"

class cFont;

// A box of wrapped text: a font, the box it is drawn in and a 16-bit string split into lines. Size 0x144C. The
// class is named after its first function; no name for it is known.
class cUnknown19AA08 {
public:
    cUnknown19AA08();
    ~cUnknown19AA08();
    void draw(); // draws the lines from FirstLine on
    void drawCentred(); // draws the text in the middle of its box
    void drawVCentred(); // draws the text ShiftX to the right, in the middle of its box from top to bottom
    void init(); // sets every member to its default
    void clearText(); // empties it
    void setFont(cFont* font);
    void setRect(float x, float y, float w, float h);
    int addText(const unsigned short* text); // adds to the text; gives the number of lines
    int addText(const char* text); // widens the string first
    void setScale(float scale, float height);
    int wrapText(); // splits the text into lines that fit the box and gives how many there are
    int getNumLines(); // how many lines the text has
    int getWidth(); // the width of the longest line
    // Descriptive name (an inline of the original, inferred: the track screen's constructor stores the three through
    // the box's address).
    void setUnknown1420(int a, int b, int c)
    {
        RightAligned = b;
        Centred = a;
        HasShadow = c;
    }
    // Sets both flags of the lines' place (SSX Tricky's name).
    void setLineFlags(int centred, int rightAligned)
    {
        RightAligned = rightAligned;
        Centred = centred;
    }
    void setCentred(int centred) { Centred = centred; } // descriptive names
    void setRightAligned(int rightAligned) { RightAligned = rightAligned; }
    void setShadow(int shadow) { HasShadow = shadow; } // SSX Tricky's name
    // Descriptive name: sets the height of a line (Tricky's func_001961E8, out of line there).
    void setLineHeight(float value) { LineHeight = value; }

    /* 0x0000 */ unsigned short* Lines[0x80]; // descriptive name: the start of each line in SplitText
    /* 0x0200 */ unsigned short SplitText[0x400]; // the string, split into lines
    /* 0x0A00 */ unsigned short Text[0x400]; // the string
    /* 0x1200 */ int LineWidths[0x80]; // the width of each line
    /* 0x1400 */ cFont* Font;
    /* 0x1404 */ float X; // the box (descriptive names)
    /* 0x1408 */ float Y;
    /* 0x140C */ float Width;
    /* 0x1410 */ float Height;
    /* 0x1414 */ float LineHeight;
    /* 0x1418 */ float Scale;
    /* 0x141C */ int FirstLine; // the first line drawn
    /* 0x1420 */ int Centred; // set: each line is centred
    /* 0x1424 */ int RightAligned; // set: each line is aligned right
    /* 0x1428 */ int HasShadow; // set: the text has a black shadow
    /* 0x142C */ float LineIndent; // how far every line but the first starts to the right
    /* 0x1430 */ tARGB TextColour; // the colour
    /* 0x1440 */ int FirstLineX; // where the first line was drawn
    /* 0x1444 */ int FirstLineY;
    /* 0x1448 */ float ShiftX; // how far to the right drawVCentred draws the text
};

#endif /* UI_TEXTBLOCK_H */
