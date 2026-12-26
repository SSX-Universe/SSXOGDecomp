// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef MAIN_LOADMODULES_H
#define MAIN_LOADMODULES_H

// The loading screens (RTTI classes cFlakeSpinnerLoad and the eight screens derived from it). The file they were
// written in isn't known (SSX 3 has no counterpart), so they sit in the header of their unit.

#include "common.h"
#include "ui/textblock.h"
#include "bx/asyncbigfile.h"
#include "bx/appman.h"
#include "shape.h"
#include "render/bxps2tex.h"
#include "render/font.h"
#include "_Unknown/tu_001F8C98.h"

class cBXAudio;
class cPS2GraphicsMan;

// The sound system object (gpBXAudio).
extern cBXAudio* gpBXAudio;

// Descriptive names: the places in kTrackLoadPictures.
enum tTrackLoadPicture {
    kTrackPicture_Snowdream = 0,
    kTrackPicture_Elysium = 1,
    kTrackPicture_Megaplex = 2,
    kTrackPicture_Mesablanca = 3,
    kTrackPicture_AlohaIceJam = 4,
    kTrackPicture_Merqury = 5,
    kTrackPicture_Pipedream = 6,
    kTrackPicture_Untracked = 7,
    kTrackPicture_WarmUp = 8,
    kNumTrackPictures = 9
};

enum { kNumLoadTips = 70 }; // descriptive name

// This game's loading screens (main/loadmodules, 0x2167D8-0x217948), written from its assembly. They are not
// Tricky's: a module here has four virtual functions and draws from the vertical-blank handler while the main
// thread loads. Only cLoadModule's name is known (Tricky's RTTI).

class cTextTable;
class cLoadModule;

// The module the vertical-blank handler draws, or 0 (0x2C58B4). It is volatile: retail does not move its reads
// into a delay slot.
extern cLoadModule* volatile gpLoadModule;
// Nonzero when the track screen shows its tips (0x2C58B0).
extern int gShowTrackTips;

// The base of the modules that run while something loads (Tricky's RTTI name; vtable 0x2BDA18, size 4).
class cLoadModule {
public:
    cLoadModule();
    virtual ~cLoadModule();
    virtual void draw() = 0; // one frame: called from the handler
    virtual void onHide(); // called before the module stops; empty here

    void show(); // starts drawing it
    void hide(); // stops drawing it
    static void drawCurrentModule(); // the handler's call

    // vtable pointer at 0x0
};

// The screen with "Loading..." and a picture that turns, and the base of the other three (size 0x68; descriptive
// name). In SSX
// Tricky cFlakeSpinnerLoad is in this place, whose members' names these are. The handler reads Fade while the main
// thread waits on it.
class cLoadScreen : public cLoadModule {
public:
    cLoadScreen();
    virtual ~cLoadScreen();
    virtual void draw();
    virtual void onHide(); // waits for the screen to fade in
    virtual void drawBackground() = 0;

    void drawTurningPicture(float angle);

    /* 0x04 */ cFont Font;
    /* 0x38 */ int Texture; // "blay" of data/textures/hud.ssh
    /* 0x3C */ float Seconds; // how long it has been up
    /* 0x40 */ volatile float Fade; // 0 to 1: how much of the colour lies over the screen
    /* 0x44 */ volatile int FadingIn; // set: the colour comes back to cover the screen; else it goes away
    /* 0x48 */ tARGB FadeOutColour; // the colour the screen appears from
    /* 0x58 */ tARGB FadeInColour; // and goes away to
};

// The screen with data/textures/load.ssh behind it (size 0x6C). SSX Tricky's name; the allocation is
// "FirstLoadMan".
class cFirstLoad : public cLoadScreen {
public:
    cFirstLoad();
    virtual ~cFirstLoad();
    virtual void drawBackground();

    /* 0x68 */ int Background;
};

// The screen for a track, with its picture and a tip that changes every four seconds (size 0x14C8).
// Named after its allocation "TrackLoadMan".
class cTrackLoad : public cLoadScreen {
public:
    cTrackLoad(int track);
    virtual ~cTrackLoad();
    virtual void draw();
    virtual void onHide(); // waits for the last tip
    virtual void drawBackground();

    /* 0x0068 */ int Track;
    /* 0x006C */ cTextBlock Text;
    /* 0x14B8 */ int Picture; // a tTrackLoadPicture
    /* 0x14BC */ int Background;
    /* 0x14C0 */ volatile float TipSeconds; // the time the tip has been up
    /* 0x14C4 */ volatile int Tip; // the tip
};

// The screen with a rider's picture (size 0x6C). Named after its allocation "FELoadMan".
class cFrontEndLoad : public cLoadScreen {
public:
    cFrontEndLoad(int rider);
    virtual ~cFrontEndLoad();
    virtual void drawBackground();

    /* 0x68 */ int Background;
};

#endif /* MAIN_LOADMODULES_H */
