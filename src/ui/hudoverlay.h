// The in-race display (SSX Tricky's cHUDOverlay). Member names follow the SSX Tricky decomp
// (GlitcherOG/SSXTrickyDecomp, src/ui/hudoverlay.h); offsets are this game's. Only the members decompiled code uses
// are declared. Size 0x598, vtable D_002B6C10.
#ifndef UI_HUDOVERLAY_H
#define UI_HUDOVERLAY_H

#include "ui/overlayman.h"

// Descriptive names (SSX Tricky's); only the values this game's code was seen to share.
enum tHUDLayout {
    HUD_LAYOUT_FULL = 0,
    HUD_LAYOUT_LEFT = 1,
    HUD_LAYOUT_RIGHT = 2,
};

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
    /* 0x000 */ float LeadTime; // descriptive name
    /* 0x004 */ int CountedPoints; // the score shown; descriptive name
    /* 0x008 */ int TrickPoints; // descriptive name
    /* 0x00C */ tHUDPiece Pieces[14];
    /* 0x07C */ float Boost; // descriptive name
    /* 0x080 */ float TrickPower; // descriptive name
    /* 0x084 */ float PointsScale; // descriptive name
    /* 0x088 */ float LandingTime; // descriptive name
    /* 0x08C */ int IsFast; // descriptive name
    /* 0x090 */ float SpeedBounceTime; // descriptive name
    /* 0x094 */ int Medal; // descriptive name
    /* 0x098 */ float MedalBounceTime; // descriptive name
    /* 0x09C */ int WipeoutFrames; // descriptive name
    /* 0x0A0 */ int WipeoutBlink; // descriptive name
    /* 0x0A4 */ int IsFakie; // descriptive name
    /* 0x0A8 */ float RiderDistances[6]; // one for each rider; descriptive name
    /* 0x0C0 */ float MarkerDistances[25];
};

// One layout (the screen whole, and each half of a split one). Size 0x2D0.
struct tHUDTable {
    tHUDEntry Entries[36];
};

extern int D_002C512C; // the layout in use
extern tHUDTable gHUDLayouts[];

class cHUDOverlay : public cScreenOverlay {
public:
    cHUDOverlay();
    virtual ~cHUDOverlay() {}
    virtual void renderBack(); // draws
    virtual void renderFront(); // draws the second layer
    virtual void updateOverlay(); // the update
    virtual void onShow(int arg);
    virtual void onHide(int arg);

    void findTrackMarkers();
    bool hasMarkerNear(float position, int type); // whether a marker of this type is within 500 units
    void chooseShownParts();
    void drawPictures(int view, float x, float y, float width, float height);
    void drawText(int view, float x, float y, float width, float height);
    void selectLayout(int index); // picks the layout for one of the views
    float getBounceOffset(float time, float scale); // a bounce that dies out

    /* 0x01C */ int NumMarkers;
    /* 0x020 */ float MarkerPositions[25];
    /* 0x084 */ int MarkerTypes[25];
    /* 0x0E8 */ unsigned int Unknown0E8[3]; // the score thresholds
    /* 0x0F4 */ unsigned int ShownParts; // one of the three below, by the number of players; descriptive name
    /* 0x0F8 */ unsigned int Unknown0F8;
    /* 0x0FC */ unsigned int Unknown0FC;
    /* 0x100 */ unsigned int Unknown100;
    /* 0x104 */ tHUDRider Riders[4];
    /* 0x594 */ float LastTime; // the race time when the display was made; descriptive name
};

#endif /* UI_HUDOVERLAY_H */
