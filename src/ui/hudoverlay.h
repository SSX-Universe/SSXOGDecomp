// The in-race display (SSX Tricky's cHUDOverlay). Member names follow the SSX Tricky decomp
// (GlitcherOG/SSXTrickyDecomp, src/ui/hudoverlay.h); offsets are this game's. Only the members decompiled code uses
// are declared. Size 0x598, vtable D_002B6C10.
#ifndef UI_HUDOVERLAY_H
#define UI_HUDOVERLAY_H

#include "ui/overlayman.h"

// A piece of the display's layout. Size 0x14.
struct tHUDEntry {
    char Unknown00[0x14];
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
    virtual void func_001B7190();
    virtual void func_001B7188(); // the update
    virtual void func_001B7180(int arg);
    virtual void func_001B7178(int arg);

    void func_001B9A78();
    bool func_001B9F10(float position, int type); // whether a marker of this type is within 500 units
    void func_001B9F68();
    void func_001BCF68(int index); // picks the layout for one of the views
    float func_001BCFF0(float time, float scale); // a bounce that dies out

    /* 0x01C */ int NumMarkers;
    /* 0x020 */ float MarkerPositions[25];
    /* 0x084 */ int MarkerTypes[25];
    /* 0x0E8 */ char Unknown0E8[0xC];
    /* 0x0F4 */ unsigned int Unknown0F4; // one of the three below, by the number of players
    /* 0x0F8 */ unsigned int Unknown0F8;
    /* 0x0FC */ unsigned int Unknown0FC;
    /* 0x100 */ unsigned int Unknown100;
    /* 0x104 */ char Unknown104[0x494];
};

#endif /* UI_HUDOVERLAY_H */
