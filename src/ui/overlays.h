// The overlays of the unit `ui/overlayman` that derive from cScreenOverlay (ui/overlayman.h). Names from the SSX Tricky
// decomp (GlitcherOG/SSXTrickyDecomp); sizes and offsets are this game's, read from retail (cOverlayMan's constructor
// at 0x1A29D8 and the destructors at the unit's tail). Only the members decompiled code uses are declared.
#ifndef UI_OVERLAYS_H
#define UI_OVERLAYS_H

#pragma interface

#include "ui/overlayman.h"
#include "main/memcard.h"

class cSaveOverlay;
struct tARGB;

// A picture that fades, and an arrow that moves (descriptive names). Size 0x14.
struct tBackdropPanel {
    /* 0x00 */ float Unknown00[3];
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ int Unknown10;
};
struct tBackdropArrow {
    /* 0x00 */ float Unknown00;
    /* 0x04 */ float Unknown04;
    /* 0x08 */ float Unknown08[3];
};

// The base of the overlays that slide pictures and texts in. Size 0xEC, vtable D_002B6168.
class cBackdropOverlay : public cScreenOverlay {
public:
    cBackdropOverlay();
    virtual ~cBackdropOverlay() {}

    void func_001AA010();
    void func_001A99C0();
    void func_001A9810();
    void func_001A9AE0(float x, float y, float w, float h); // draws a box
    void func_001A9CA0(int flags, float x, float y, float width, float height); // a box of pictures
    void func_001AB130(int index); // moves an arrow
    void func_001A9E20(const unsigned short* a, const unsigned short* b, const unsigned short* c, const unsigned short* d,
                       const unsigned short* e);
    void func_001AAE20();
    int getMessageAnswer(int pad);

    /* 0x1C */ tBackdropPanel Panels[5];
    /* 0x80 */ tBackdropArrow Arrows[3];
    /* 0xBC */ float UnknownBC; // the dialogue's place and size (descriptive: from the pause menu's)
    /* 0xC0 */ float UnknownC0;
    /* 0xC4 */ float UnknownC4;
    /* 0xC8 */ float UnknownC8;
    /* 0xCC */ int UnknownCC;
    /* 0xD0 */ int UnknownD0;
    /* 0xD4 */ int UnknownD4; // set for each of the dialogue's answers
    /* 0xD8 */ int UnknownD8;
    /* 0xDC */ int UnknownDC;
    /* 0xE0 */ float UnknownE0; // the dialogue's width
    /* 0xE4 */ float UnknownE4; // and height
    /* 0xE8 */ float UnknownE8; // the space left of the answers, on each side
};

// The lesson's two overlays. Size 0xEC.
class cLessonOverlay : public cBackdropOverlay {
public:
    cLessonOverlay() {}
    virtual ~cLessonOverlay() {}
    virtual void renderBack();
};

class cLessonControllerOverlay : public cBackdropOverlay {
public:
    cLessonControllerOverlay() {}
    virtual ~cLessonControllerOverlay() {}
    virtual void renderBack();
};

// Fades the screen to black. Size 0x1C.
class cBlackFadeOverlay : public cScreenOverlay {
public:
    cBlackFadeOverlay() {}
    virtual ~cBlackFadeOverlay() {}
    virtual void renderBack();
};

// The countdown before a race. Size 0x28.
class cCountdownOverlay : public cScreenOverlay {
public:
    cCountdownOverlay() {}
    virtual ~cCountdownOverlay() {}
    virtual void renderBack();
    virtual void updateOverlay();
    virtual void onShow(int arg);

    /* 0x1C */ int GoFrames; // frames before the count starts; descriptive name
    /* 0x20 */ int Number; // the number shown; descriptive name
    /* 0x24 */ float Progress; // its fraction; descriptive name
};

// Size 0x20.
class cPopAsyncLoadOverlay : public cScreenOverlay {
public:
    cPopAsyncLoadOverlay() {}
    virtual ~cPopAsyncLoadOverlay() {}
    virtual void renderBack();
    virtual void renderFront();
    virtual void updateOverlay();
    virtual void onShow(int arg) { Frames = 0; }

    /* 0x1C */ int Frames; // descriptive name
};

// A line of a view's finishing messages (descriptive name); a type of -1 ends a list. Size 0x10.
struct tPopLine {
    int Type;
    float Unknown04;
    float Unknown08;
    float Unknown0C;
};
extern tPopLine D_0028ADF0[2][6];

// Size 0x4C.
class cPopFinishOverlay : public cScreenOverlay {
public:
    cPopFinishOverlay() {}
    virtual ~cPopFinishOverlay() {}
    virtual cPopFinishOverlay* getPopFinishOverlay() { return this; }
    virtual void renderBack();
    virtual void renderFront();
    virtual void updateOverlay();
    virtual void onShow(int arg);
    virtual void onHide(int arg);
    virtual bool isPerView() { return true; }

    /* 0x1C */ float Unknown1C;
    /* 0x20 */ float Unknown20;
    /* 0x24 */ float Unknown24;
    /* 0x28 */ float Unknown28;
    /* 0x2C */ int Unknown2C[2]; // per view
    /* 0x34 */ int Unknown34[2];
    /* 0x3C */ int Unknown3C[2]; // per view: show the lines
    /* 0x44 */ int Unknown44[2]; // per view: the number of lines, the end mark among them

    void func_001AE280(const tPopLine* lines, int view);
    void func_001AE338(const tPopLine* line, int view);
};

extern float gResultsRowPositions[]; // the columns' places
extern float gResultsColumnPositions[];
extern int gResultsColumnAlign[];

// A line the result screens offer. Size 8.
struct tResultsPrompt {
    /* 0x00 */ int Type;
    /* 0x04 */ const unsigned short* Text;

    void set(int type, const unsigned short* text) // descriptive name (an inline of the original, inferred)
    {
        Type = type;
        Text = text;
    }
};

// The base of the result screens: its data (0x44 bytes), then the virtual base.
class cResultsOverlay : public virtual cBackdropOverlay {
public:
    cResultsOverlay();
    virtual ~cResultsOverlay() {}
    virtual void renderFront();
    virtual void updateOverlay();

    // Inline setters of the column layout, declared in the reverse of their retail address order.
    void setRowHeight(int index, float delta) { gResultsRowPositions[index + 1] = gResultsRowPositions[index] + delta; }
    void setColumnX(int index, float value) { gResultsColumnPositions[index] = value; }
    void setColumnWidth(int index, float delta) { gResultsColumnPositions[index + 1] = gResultsColumnPositions[index] + delta; }
    void setColumnAlign(int index, int align) { gResultsColumnAlign[index] = align; }

    void func_001AB478(float x);
    void func_001AB548();
    void clear();

    void addPrompt(int type, const unsigned short* label) // descriptive name (an inline of the original, inferred)
    {
        Prompts[NumPrompts].Type = type;
        Prompts[NumPrompts].Text = label;
        NumPrompts++;
    }

    /* 0x04 */ int NumRows; // descriptive name
    /* 0x08 */ int NumColumns; // descriptive name
    /* 0x0C */ tResultsPrompt Prompts[5];
    /* 0x34 */ int NumPrompts;
    /* 0x38 */ int Selected;
    /* 0x3C */ int BlinkOn; // the blinking cursor's state; descriptive name
    /* 0x40 */ int BlinkTicks; // and its frame; descriptive name
};

class cViewHiScoresOverlay : public cResultsOverlay {
public:
    cViewHiScoresOverlay() {}
    virtual ~cViewHiScoresOverlay() {}
    virtual void renderBack();
    virtual void updateOverlay();
    virtual void onShow(int arg);
};

class cUnlockedOverlay : public cResultsOverlay {
public:
    cUnlockedOverlay();
    virtual ~cUnlockedOverlay() {}
    virtual void renderBack();
    virtual void renderFront();
    virtual void updateOverlay();
    virtual void onShow(int arg);

    /* 0x44 */ char Unknown44[0x28];
};

class cHiScoreRecordOverlay : public cResultsOverlay {
public:
    int func_001B4580(); // fills the next table; 0 when there is none
    cHiScoreRecordOverlay();
    virtual ~cHiScoreRecordOverlay() {}
    virtual void renderBack();
    virtual void renderFront();
    virtual void updateOverlay();
    virtual void onShow(int arg);

    /* 0x044 */ char Unknown44[0x4];
    /* 0x048 */ int CursorRow; // the row of the letter table; descriptive name
    /* 0x04C */ int CursorColumn; // and the column; descriptive name
    /* 0x050 */ int NameLength; // the name's length; descriptive name
    /* 0x054 */ char Name[0xB0]; // the name; descriptive name
    /* 0x104 */ int Unknown104; // the pad
    /* 0x108 */ int ReplaceName; // set while the name is to be started afresh; descriptive name
};

class cNextRaceOverlay : public cResultsOverlay {
public:
    cNextRaceOverlay();
    virtual ~cNextRaceOverlay() {}
    virtual void renderBack();
    virtual void renderFront();
    virtual void updateOverlay();
    virtual void onShow(int arg);

    void func_001B1F60();
    void setupNextShowoff();

    /* 0x44 */ char Unknown44[0x188]; // the riders' names and the event's title
    /* 0x1CC */ int ShowsMedals; // descriptive name
    /* 0x1D0 */ int Unknown1D0;
};

// The overlays that save: a memory card dialogue over a backdrop. Size 0x180 without the backdrop.
class cSaveOverlay : public cMCOverlayManager, public virtual cBackdropOverlay {
public:
    cSaveOverlay();
    virtual ~cSaveOverlay() {}
    // The memory card dialogue's drawing.
    virtual void func_001DC478(const unsigned short* title, const unsigned short* yes, const unsigned short* no,
                               int flag); // a question with the answers under it
    virtual void func_001DC470(const unsigned short* message); // draws it in a box
    virtual void func_001DC468();
    virtual void func_001D9078();
    virtual int func_001DC460(); // the buttons pressed on the last pad that was read
    virtual void func_001DC458();

    bool func_001B7048();
    void drawRect(const tARGB& colour, float x, float y, float w, float h); // draws a rectangle
    void func_001B7058(int arg);

    /* 0x178 */ int SaveState; // the screen shown; descriptive name
    /* 0x17C */ int TitleText; // descriptive name
};

// A line of a menu. Size 0x18.
struct tPauseMenuItem {
    /* 0x00 */ int Type;
    /* 0x04 */ float Unknown04; // the width of what follows the label
    /* 0x08 */ int Value;
    /* 0x0C */ int Max;   // how many values there are
    /* 0x10 */ int Wraps; // whether the value goes round
    /* 0x14 */ const unsigned short* Unknown14; // the label
};

class cPauseMenuOverlay;

// One menu of the pause screen. Size 0x138.
struct tPauseMenu {
    /* 0x00 */ float Unknown00;
    /* 0x04 */ float Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10; // where the values are drawn
    /* 0x14 */ int Selected;
    /* 0x18 */ int Count;
    /* 0x1C */ tPauseMenuItem Items[10];
    /* 0x10C */ void* Unknown10C;
    /* 0x110 */ void (cPauseMenuOverlay::*Unknown110)(); // reads the input
    /* 0x118 */ void (cPauseMenuOverlay::*Unknown118)(); // draws
    /* 0x120 */ void (cPauseMenuOverlay::*OnSelect)();
    /* 0x128 */ void (cPauseMenuOverlay::*OnOpen)();
    /* 0x130 */ void (cPauseMenuOverlay::*OnClose)(int);
};

class cPauseMenuOverlay : public cSaveOverlay {
public:
    cPauseMenuOverlay();
    virtual ~cPauseMenuOverlay() {}
    virtual cPauseMenuOverlay* getPauseMenuOverlay() { return this; }
    virtual void renderBack();
    virtual void renderFront();
    virtual void updateOverlay();
    virtual void onShow(int arg);

    void func_001AC838(tPauseMenu* menu); // sizes the menu's box
    void func_001AC988(int index);
    void func_001ACB18(); // closes the top menu
    void func_001ACC50(); // makes the first menu
    void func_001ACE70(); // the first menu's input
    void func_001AD040();
    void func_001AD3F0(); // the second menu's input
    void func_001AD7D0(); // draws the second menu
    void func_001ADA48(); // the options page
    void func_001ACE08();
    // Overrides of the memory card dialogue.
    virtual void func_001DC4C0();
    virtual int callbackWriteUpdate(int remaining);
    virtual void callbackWriteEnd();
    virtual void func_001DC4A8();

    /* 0x180 */ tPauseMenu Menus[2];
    /* 0x3F0 */ tPauseMenu* Stack[2];
    /* 0x3F8 */ int Depth;
    /* 0x3FC */ bool Unknown3FC;
};

struct tResultsRider; // a rider's line of the race results

class cRaceResultsOverlay : public cSaveOverlay, public cResultsOverlay {
public:
    cRaceResultsOverlay();
    virtual ~cRaceResultsOverlay() {}
    virtual cRaceResultsOverlay* getRaceResultsOverlay() { return this; }
    virtual void renderBack();
    virtual void renderFront();
    virtual void updateOverlay();
    virtual void onShow(int arg);

    void func_001AEEE8();
    void func_001B0FD0(tResultsRider* rider, int align, float x, float y, float width, float height);
    void func_001AF5F0();
    void func_001AFC30();
    void func_001B0688();
    void func_001B09B8();
    void func_001B0AA8();
    virtual void func_001DC4C0();
    virtual int callbackWriteUpdate(int remaining);
    virtual void callbackWriteEnd();
    virtual void func_001DC4A8();

    char Unknown1C4[0xE0];
};

#endif /* UI_OVERLAYS_H */
