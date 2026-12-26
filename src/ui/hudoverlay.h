// The in-race display (SSX Tricky's cHUDOverlay). Member names follow the SSX Tricky decomp
// (GlitcherOG/SSXTrickyDecomp, src/ui/hudoverlay.h); offsets are this game's. Only the members decompiled code uses
// are declared. Size 0x598, vtable 0x002B6C10.
#ifndef UI_HUDOVERLAY_H
#define UI_HUDOVERLAY_H

#include "ui/overlayman.h"

// Descriptive names (Tricky's, whose bits differ): the parts of the HUD, a bit for each (cHUDOverlay::ShownParts).
enum tHUDPart {
    HUD_RACE_TIME = 0x1,
    HUD_POINTS = 0x8,
    // 0x40: shown with much detail, but nothing is drawn for it
    HUD_FAKIE = 0x80,     // a sign while the rider rides fakie
    HUD_PROGRESS = 0x100, // the bar with the riders, checkpoints and the finish
    HUD_PLACE = 0x200,
    HUD_LAPS_LEFT = 0x400,
    HUD_SPEED = 0x800,
    HUD_METER = 0x1000,        // the boost meter
    HUD_TRICK_POINTS = 0x2000, // the points of the trick that is being done
    HUD_TRICK_NAME = 0x4000,
    HUD_TIMED_RACE = 0x10000, // the only bit set in a timed race; nothing is drawn for it
    HUD_MULTIPLIER = 0x20000,
    HUD_CHECKPOINT = 0x80000,     // the time bonus or the lead at a checkpoint
    HUD_LAST_SECONDS = 0x100000, // the count of the last ten seconds
    HUD_MEDAL = 0x200000,        // the medal so far and the points for the next one

    // The parts that each kind of event adds.
    HUD_RACE_PARTS = HUD_RACE_TIME | HUD_POINTS | HUD_TRICK_POINTS | HUD_CHECKPOINT,
    HUD_SHOWOFF_PARTS = HUD_RACE_PARTS | HUD_MULTIPLIER | HUD_LAST_SECONDS
};

// Descriptive names (Tricky's, whose numbers differ): where the parts of the HUD are drawn (tHUDTable::Entries).
// Nothing draws at 0, 25 and 28.
enum tHUDPlace {
    HUD_AT_PLACE = 1,
    HUD_AT_PLACE_SUFFIX = 2,
    HUD_AT_NUM_RIDERS = 3,
    HUD_AT_PROGRESS_LINE = 4, // the line beside the bar with the progress, in two halves
    HUD_AT_PROGRESS_OTHER_LINE = 5,
    HUD_AT_PROGRESS = 6,
    HUD_AT_FAKIE = 7,
    HUD_AT_CHECKPOINT = 8,
    HUD_AT_METER_SECTION_LOW = 9, // these up to the sparks are from the meter's place
    HUD_AT_METER_SECTION_MEDIUM = 10,
    HUD_AT_METER_SECTION_HIGH = 11,
    HUD_AT_METER_TOP = 12,
    HUD_AT_METER_LINE = 13,
    HUD_AT_METER_OTHER_LINE = 14,
    HUD_AT_SPARK_0 = 15,
    HUD_AT_SPARK_1 = 16,
    HUD_AT_SPARK_2 = 17,
    HUD_AT_SPARK_3 = 18,
    HUD_AT_SPARK_4 = 19,
    HUD_AT_METER = 20,
    HUD_AT_TRICK_POINTS = 21,
    HUD_AT_MULTIPLIER = 22,
    HUD_AT_POINTS = 23,
    HUD_AT_TRICK_NAME = 24,
    HUD_AT_RACE_TIME = 26,
    HUD_AT_SPEED = 27,
    HUD_AT_LAPS_LEFT = 29,
    HUD_AT_MEDAL = 30,
    HUD_AT_MEDAL_NAME = 31,
    HUD_AT_FIRST_GOAL = 32,
    HUD_AT_NEXT_GOAL = 33,
    HUD_AT_LAST_SECONDS = 34,
    HUD_AT_TRICK_PICTURE = 35, // the picture for a special grab or certain flips
    NUM_HUD_PLACES = 36
};

// Descriptive names (Tricky's): the tables of gHUDLayouts. The screen is one view, or two side by side.
enum tHUDLayout {
    HUD_LAYOUT_FULL = 0,
    HUD_LAYOUT_LEFT = 1,
    HUD_LAYOUT_RIGHT = 2,
};

// Descriptive names (after Tricky's, whose numbers differ): the draw layers of the HUD.
enum tHUDLayer {
    HUD_LAYER_LINES = 4,
    HUD_LAYER_PICTURES = 5,
    HUD_LAYER_TEXT = 5,
    HUD_LAYER_MARKERS = 5,
    HUD_LAYER_METER = 6,
    HUD_LAYER_COMPUTERS = 6, // on the bar with the progress
    HUD_LAYER_PLAYERS = 7,
    HUD_LAYER_SPARKS = 7,
    HUD_LAYER_OWN_MARKER = 8
};

// Descriptive names (Tricky's): the medal so far in a showoff (tHUDRider::Medal).
enum tHUDMedal {
    kHUDMedal_None = 0,
    kHUDMedal_Bronze = 1,
    kHUDMedal_Silver = 2,
    kHUDMedal_Gold = 3
};

// Descriptive names (Tricky's): the marks on the bar with the riders' progress (cHUDOverlay::MarkerTypes).
enum tHUDMarker { MARKER_NONE = -1, MARKER_CHECKPOINT = 0, MARKER_FINISH = 1, MARKER_LAP = 2 };

// Descriptive names (Tricky's): how many pieces the boost meter has, and how many marks the bar can have.
enum { NUM_HUD_METER_PARTS = 14, MAX_HUD_MARKERS = 25 };

// Where and how one part of the HUD is drawn. Size 0x14, descriptive names (Tricky's).
struct tHUDEntry {
    /* 0x00 */ float X;
    /* 0x04 */ float Y;
    /* 0x08 */ int Flags; // ePictureFlags; for HUD_AT_TRICK_NAME tWrappedTextFlags
    /* 0x0C */ float ScaleX;
    /* 0x10 */ float ScaleY;
};

class cBoarder;

// How a piece of the boost meter is drawn for a rider (descriptive names, Tricky's).
struct tHUDMeterPartState {
    /* 0x0 */ float Scale;
    /* 0x4 */ int IsLit;
};

// What the display keeps for each rider. Size 0x124.
struct tHUDRider {
    /* 0x000 */ float LeadTime; // descriptive name
    /* 0x004 */ int CountedPoints; // the score shown; descriptive name
    /* 0x008 */ int TrickPoints; // descriptive name
    /* 0x00C */ tHUDMeterPartState MeterParts[NUM_HUD_METER_PARTS]; // descriptive name
    /* 0x07C */ float Boost; // descriptive name
    /* 0x080 */ float TrickPower; // descriptive name
    /* 0x084 */ float PointsScale; // descriptive name
    /* 0x088 */ float LandingTime; // descriptive name
    /* 0x08C */ int IsFast; // descriptive name
    /* 0x090 */ float SpeedBounceTime; // descriptive name
    /* 0x094 */ int Medal; // a tHUDMedal; descriptive name
    /* 0x098 */ float MedalBounceTime; // descriptive name
    /* 0x09C */ int WipeoutFrames; // descriptive name
    /* 0x0A0 */ int WipeoutBlink; // descriptive name
    /* 0x0A4 */ int IsFakie; // descriptive name
    /* 0x0A8 */ float RiderDistances[6]; // one for each rider; descriptive name
    /* 0x0C0 */ float MarkerDistances[MAX_HUD_MARKERS];
};

// One layout (the screen whole, and each half of a split one). Size 0x2D0.
struct tHUDTable {
    tHUDEntry Entries[NUM_HUD_PLACES];
};

extern int gHUDLayout; // the layout in use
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
    void drawPictures(int view, float top, float left, float width, float height);
    void drawText(int view, float top, float left, float width, float height);
    void selectLayout(int index); // picks the layout for one of the views
    float getBounceOffset(float time, float scale); // a bounce that dies out

    /* 0x01C */ int NumMarkers;
    /* 0x020 */ float MarkerPositions[MAX_HUD_MARKERS];
    /* 0x084 */ int MarkerTypes[MAX_HUD_MARKERS]; // tHUDMarker
    /* 0x0E8 */ unsigned int MedalScores[3]; // the points for gold, silver and bronze; descriptive name
    /* 0x0F4 */ unsigned int ShownParts; // tHUDPart: one of the three below; descriptive name
    /* 0x0F8 */ unsigned int MediumDetailParts; // the parts for each detail that the pause menu offers;
    /* 0x0FC */ unsigned int HighDetailParts; // descriptive names
    /* 0x100 */ unsigned int LowDetailParts;
    /* 0x104 */ tHUDRider Riders[4];
    /* 0x594 */ float LastTime; // the race time at the last update, for the count of the last ten seconds; descriptive name
};

#endif /* UI_HUDOVERLAY_H */
