// The in-race display (SSX Tricky's cHUDOverlay). Member names follow the SSX Tricky decomp
// (GlitcherOG/SSXTrickyDecomp, src/ui/hudoverlay.h); offsets are this game's. Only the members decompiled code uses
// are declared. Size 0x598, vtable D_002B6C10.
#ifndef UI_HUDOVERLAY_H
#define UI_HUDOVERLAY_H

#include "ui/overlayman.h"

// A piece of the display's layout. Size 0x14.
struct tHUDEntry {
    /* 0x00 */ float Unknown00; // x
    /* 0x04 */ float Unknown04; // y
    /* 0x08 */ int Unknown08;   // alignment flags
    /* 0x0C */ float Unknown0C; // scales
    /* 0x10 */ float Unknown10;
};

class cBoarder;

// One of a marker bar's 14 pieces (descriptive name).
struct tHUDPiece {
    /* 0x0 */ float Unknown0;
    /* 0x4 */ int Unknown4;
};

// What the display keeps for each rider. Size 0x124.
struct tHUDRider {
    /* 0x000 */ float Unknown000;
    /* 0x004 */ int Unknown004; // the score shown
    /* 0x008 */ int Unknown008;
    /* 0x00C */ tHUDPiece Pieces[14];
    /* 0x07C */ float Unknown07C;
    /* 0x080 */ float Unknown080;
    /* 0x084 */ float Unknown084;
    /* 0x088 */ float Unknown088;
    /* 0x08C */ int Unknown08C;
    /* 0x090 */ float Unknown090;
    /* 0x094 */ int Unknown094;
    /* 0x098 */ float Unknown098;
    /* 0x09C */ int Unknown09C;
    /* 0x0A0 */ int Unknown0A0;
    /* 0x0A4 */ int Unknown0A4;
    /* 0x0A8 */ float Unknown0A8[6]; // one for each rider
    /* 0x0C0 */ float MarkerDistances[25];
};

// One layout (the screen whole, and each half of a split one). Size 0x2D0.
struct tHUDTable {
    tHUDEntry Entries[36];
};

extern int D_002C512C; // the layout in use
extern tHUDTable D_0028F6F0[];

class cHUDOverlay : public cScreenOverlay {
public:
    cHUDOverlay();
    virtual ~cHUDOverlay() {}
    virtual void func_001B7198(); // draws
    virtual void func_001B7190(); // draws the second layer
    virtual void func_001B7188(); // the update
    virtual void func_001B7180(int arg);
    virtual void func_001B7178(int arg);

    void func_001B9A78();
    bool func_001B9F10(float position, int type); // whether a marker of this type is within 500 units
    void func_001B9F68();
    void func_001BAAA8(int view, float x, float y, float width, float height);
    void func_001BBE30(int view, float x, float y, float width, float height);
    void func_001BCF68(int index); // picks the layout for one of the views
    float func_001BCFF0(float time, float scale); // a bounce that dies out

    /* 0x01C */ int NumMarkers;
    /* 0x020 */ float MarkerPositions[25];
    /* 0x084 */ int MarkerTypes[25];
    /* 0x0E8 */ unsigned int Unknown0E8[3]; // the score thresholds
    /* 0x0F4 */ unsigned int Unknown0F4; // one of the three below, by the number of players
    /* 0x0F8 */ unsigned int Unknown0F8;
    /* 0x0FC */ unsigned int Unknown0FC;
    /* 0x100 */ unsigned int Unknown100;
    /* 0x104 */ tHUDRider Riders[4];
    /* 0x594 */ float Unknown594; // the race time when the display was made
};

#endif /* UI_HUDOVERLAY_H */
