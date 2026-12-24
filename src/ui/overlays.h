// The overlays of the unit `ui/overlayman` that derive from cScreenOverlay (ui/overlayman.h). Names from the SSX Tricky
// decomp (GlitcherOG/SSXTrickyDecomp); sizes and offsets are this game's, read from retail (cOverlayMan's constructor
// at 0x1A29D8 and the destructors at the unit's tail). Only the members decompiled code uses are declared.
#ifndef UI_OVERLAYS_H
#define UI_OVERLAYS_H

#pragma interface

#include "ui/overlayman.h"
#include "main/memcard.h"

class cSaveOverlay;
extern "C" void func_001D9DC8(cSaveOverlay* overlay);

// The base of the overlays that slide pictures and texts in. Size 0xEC, vtable D_002B6168.
class cBackdropOverlay : public cScreenOverlay {
public:
    cBackdropOverlay();
    virtual ~cBackdropOverlay() {}

    void func_001AAE20();

    /* 0x1C */ char Unknown1C[0xA0];
    /* 0xBC */ float UnknownBC; // the dialogue's place and size (descriptive: from the pause menu's)
    /* 0xC0 */ float UnknownC0;
    /* 0xC4 */ float UnknownC4;
    /* 0xC8 */ float UnknownC8;
    /* 0xCC */ int UnknownCC;
    /* 0xD0 */ char UnknownD0[0x1C];
};

// The lesson's two overlays. Size 0xEC.
class cLessonOverlay : public cBackdropOverlay {
public:
    cLessonOverlay() {}
    virtual ~cLessonOverlay() {}
    virtual void func_001B7198();
};

class cLessonControllerOverlay : public cBackdropOverlay {
public:
    cLessonControllerOverlay() {}
    virtual ~cLessonControllerOverlay() {}
    virtual void func_001B7198();
};

// Fades the screen to black. Size 0x1C.
class cBlackFadeOverlay : public cScreenOverlay {
public:
    cBlackFadeOverlay() {}
    virtual ~cBlackFadeOverlay() {}
    virtual void func_001B7198();
};

// The countdown before a race. Size 0x28.
class cCountdownOverlay : public cScreenOverlay {
public:
    cCountdownOverlay() {}
    virtual ~cCountdownOverlay() {}
    virtual void func_001B7198();
    virtual void func_001B7188();
    virtual void func_001B7180(int arg);

    /* 0x1C */ int Unknown1C; // frames before the count starts
    /* 0x20 */ int Unknown20; // the number shown
    /* 0x24 */ float Unknown24; // its fraction
};

// Size 0x20.
class cPopAsyncLoadOverlay : public cScreenOverlay {
public:
    cPopAsyncLoadOverlay() {}
    virtual ~cPopAsyncLoadOverlay() {}
    virtual void func_001B7198();
    virtual void func_001B7190();
    virtual void func_001B7188();
    virtual void func_001B7180(int arg) { Unknown1C = 0; }

    /* 0x1C */ int Unknown1C;
};

// Size 0x4C.
class cPopFinishOverlay : public cScreenOverlay {
public:
    cPopFinishOverlay() {}
    virtual ~cPopFinishOverlay() {}
    virtual cPopFinishOverlay* func_001B71C0() { return this; }
    virtual void func_001B7198();
    virtual void func_001B7190();
    virtual void func_001B7188();
    virtual void func_001B7180(int arg);
    virtual void func_001B7178(int arg);
    virtual bool func_001B7170() { return true; }

    /* 0x1C */ float Unknown1C;
    /* 0x20 */ float Unknown20;
    /* 0x24 */ float Unknown24;
    /* 0x28 */ float Unknown28;
    /* 0x2C */ int Unknown2C[2]; // per view
    /* 0x34 */ int Unknown34[2];
    /* 0x3C */ char Unknown3C[0x10];
};

extern float D_0028B200[]; // the columns' places
extern float D_0028B248[];
extern int D_0028B160[];

// The base of the result screens: its data (0x44 bytes), then the virtual base.
class cResultsOverlay : public virtual cBackdropOverlay {
public:
    cResultsOverlay();
    virtual ~cResultsOverlay() {}
    virtual void func_001B7190();
    virtual void func_001B7188();

    // Inline setters of the column layout, declared in the reverse of their retail address order.
    void func_001B6F00(int index, float delta) { D_0028B200[index + 1] = D_0028B200[index] + delta; }
    void func_001B6EE8(int index, float value) { D_0028B200[index] = value; }
    void func_001B6EB8(int index, float delta) { D_0028B248[index + 1] = D_0028B248[index] + delta; }
    void func_001B6EA0(int index, int align) { D_0028B160[index] = align; }

    void func_001AB478(float x);
    void func_001AB548();
    void func_001AB4F8();

    /* 0x04 */ char Unknown04[0x30];
    /* 0x34 */ int Unknown34;
    /* 0x38 */ int Unknown38;
    /* 0x3C */ int Unknown3C; // the blinking cursor's state
    /* 0x40 */ int Unknown40; // and its frame
};

class cViewHiScoresOverlay : public cResultsOverlay {
public:
    cViewHiScoresOverlay() {}
    virtual ~cViewHiScoresOverlay() {}
    virtual void func_001B7198();
    virtual void func_001B7188();
    virtual void func_001B7180(int arg);
};

class cUnlockedOverlay : public cResultsOverlay {
public:
    cUnlockedOverlay();
    virtual ~cUnlockedOverlay() {}
    virtual void func_001B7198();
    virtual void func_001B7190();
    virtual void func_001B7188();
    virtual void func_001B7180(int arg);

    /* 0x44 */ char Unknown44[0x28];
};

class cHiScoreRecordOverlay : public cResultsOverlay {
public:
    cHiScoreRecordOverlay();
    virtual ~cHiScoreRecordOverlay() {}
    virtual void func_001B7198();
    virtual void func_001B7190();
    virtual void func_001B7188();
    virtual void func_001B7180(int arg);

    /* 0x44 */ char Unknown44[0xC8];
};

class cNextRaceOverlay : public cResultsOverlay {
public:
    cNextRaceOverlay();
    virtual ~cNextRaceOverlay() {}
    virtual void func_001B7198();
    virtual void func_001B7190();
    virtual void func_001B7188();
    virtual void func_001B7180(int arg);

    /* 0x44 */ char Unknown44[0x190];
};

// The overlays that save: a memory card dialogue over a backdrop. Size 0x180 without the backdrop.
class cSaveOverlay : public cMCOverlayManager, public virtual cBackdropOverlay {
public:
    cSaveOverlay();
    virtual ~cSaveOverlay() {}

    int func_001B7028(); // the buttons pressed on the last pad that was read
    bool func_001B7048();
    void func_001B7058(int arg);

    /* 0x178 */ int Unknown178; // the screen shown
    /* 0x17C */ int Unknown17C;
};

// A line of a menu. Size 0x18.
struct tPauseMenuItem {
    /* 0x00 */ int Type;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Value;
    /* 0x0C */ char Unknown0C[0xC];
};

class cPauseMenuOverlay;

// One menu of the pause screen. Size 0x138.
struct tPauseMenu {
    /* 0x00 */ float Unknown00;
    /* 0x04 */ float Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Selected;
    /* 0x18 */ int Count;
    /* 0x1C */ tPauseMenuItem Items[10];
    /* 0x10C */ char Unknown10C[0x14];
    /* 0x120 */ void (cPauseMenuOverlay::*OnSelect)();
    /* 0x128 */ void (cPauseMenuOverlay::*OnOpen)();
    /* 0x130 */ void (cPauseMenuOverlay::*OnClose)(int);
};

class cPauseMenuOverlay : public cSaveOverlay {
public:
    cPauseMenuOverlay();
    virtual ~cPauseMenuOverlay() {}
    virtual cPauseMenuOverlay* func_001B71D0() { return this; }
    virtual void func_001B7198();
    virtual void func_001B7190();
    virtual void func_001B7188();
    virtual void func_001B7180(int arg);

    void func_001AC988(int index);
    // Overrides of the memory card dialogue.
    void func_001B6280();
    void callbackWriteEnd();
    int callbackWriteUpdate(int remaining);
    void func_001B6298();

    /* 0x180 */ tPauseMenu Menus[2];
    /* 0x3F0 */ tPauseMenu* Stack[2];
    /* 0x3F8 */ int Depth;
    /* 0x3FC */ bool Unknown3FC;
};

class cRaceResultsOverlay : public cSaveOverlay, public cResultsOverlay {
public:
    cRaceResultsOverlay();
    virtual ~cRaceResultsOverlay() {}
    virtual cRaceResultsOverlay* func_001B71C8() { return this; }
    virtual void func_001B7198();
    virtual void func_001B7190();
    virtual void func_001B7188();
    virtual void func_001B7180(int arg);

    void func_001B6C18();
    void callbackWriteEnd();
    int callbackWriteUpdate(int remaining);
    void func_001B6C30();

    char Unknown1C4[0xE0];
};

#endif /* UI_OVERLAYS_H */
