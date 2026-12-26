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
    /* 0x10 */ float Life;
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

    void drawPromptMessage();
    void drawPanels();
    void drawBackdrop();
    void drawBox(float x, float y, float w, float h); // draws a box
    void drawBar(int flags, float x, float y, float width, float height); // a box of pictures
    void updateArrow(int index); // moves an arrow
    void setMessage(const unsigned short* a, const unsigned short* b, const unsigned short* c, const unsigned short* d,
                       const unsigned short* e);
    void animateBackdrop();
    int getMessageAnswer(int pad);

    /* 0x1C */ tBackdropPanel Panels[5];
    /* 0x80 */ tBackdropArrow Arrows[3];
    /* 0xBC */ float UnknownBC; // the dialogue's place and size (descriptive: from the pause menu's)
    /* 0xC0 */ float UnknownC0;
    /* 0xC4 */ float UnknownC4;
    /* 0xC8 */ float UnknownC8;
    /* 0xCC */ const unsigned short* UnknownCC;
    /* 0xD0 */ const unsigned short* UnknownD0;
    /* 0xD4 */ const unsigned short* UnknownD4; // set for each of the dialogue's answers
    /* 0xD8 */ const unsigned short* UnknownD8;
    /* 0xDC */ const unsigned short* UnknownDC;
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

// Descriptive names: the text of a finishing message, and whether a view shows its messages. Enums: retail loads the
// counts of cPopFinishOverlay ahead of stores of these.
enum tPopLineType {
    kPopLineEnd = -1, kPopLine0, kPopLine1, kPopLine2, kPopLine3, kPopLine4, kPopLine5, kPopLine6, kPopLine7,
    kPopLine8, kPopLine9, kPopLine10, kPopLine11, kPopLine12, kPopLine13, kPopLine14, kPopLine15, kPopLine16,
    kPopLine17, kPopLine18, kPopLine19
};
// A line of a view's finishing messages (descriptive name); a type of -1 ends a list. Size 0x10.
struct tPopLine {
    tPopLineType Type;
    float Unknown04;
    float Unknown08;
    float Unknown0C;
};
extern tPopLine gPopLines[2][6];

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
    virtual bool isPerView() { return true; }

    /* 0x1C */ float Unknown1C;
    /* 0x20 */ float Unknown20;
    /* 0x24 */ float Unknown24;
    /* 0x28 */ float Unknown28;
    /* 0x2C */ int Unknown2C[2]; // per view
    /* 0x34 */ tBool Unknown34[2];
    /* 0x3C */ tBool Unknown3C[2]; // per view: show the lines
    /* 0x44 */ int Unknown44[2]; // per view: the number of lines, the end mark among them

    void addPopLines(const tPopLine* lines, int view);
    void addPopLine(const tPopLine* line, int view);
};

extern float gResultsRowPositions[]; // the columns' places
extern float gResultsColumnPositions[];
// Which side a column's text keeps to (names from SSX Tricky).
enum tResultsAlign {
    kResultsAlignLeft = 0,
    kResultsAlignCentre = 1,
    kResultsAlignRight = 2
};

// The colour of a row or a column (names from SSX Tricky).
enum tResultsColour {
    kResultsColourNone = -1,
    kResultsColourYellow = 0,
    kResultsColourOrange = 1
};

extern tResultsAlign gResultsColumnAlign[];
extern unsigned short gResultsCells[8][16][0x40]; // the table's texts, by column and row
extern unsigned short gResultsHeadings[8][0x40]; // the columns' headings
extern unsigned short gResultsTitle[];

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
    void setColumnAlign(int index, tResultsAlign align) { gResultsColumnAlign[index] = align; }

    void setColumns(float x);
    void drawResultsBackground();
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

    // Descriptive names.
    /* 0x44 */ int HasOpenedUntracked;
    /* 0x48 */ int TwoColumns;
    /* 0x4C */ char* Names[4];   // the players' names, by column
    /* 0x5C */ const char* Details[4]; // and their riders'
};

class cHiScoreRecordOverlay : public cResultsOverlay {
public:
    int showNextRecordTable(); // fills the next table; 0 when there is none
    cHiScoreRecordOverlay();
    virtual ~cHiScoreRecordOverlay() {}
    virtual void renderBack();
    virtual void renderFront();
    virtual void updateOverlay();
    virtual void onShow(int arg);

    /* 0x044 */ float RecordY; // the new record's line; descriptive name
    /* 0x048 */ int CursorRow; // the row of the letter table; descriptive name
    /* 0x04C */ int CursorColumn; // and the column; descriptive name
    /* 0x050 */ int NameLength; // the name's length; descriptive name
    /* 0x054 */ char Name[0xC]; // the name; descriptive name
    /* 0x060 */ unsigned short Prompt[0x50]; // the line that asks for it; descriptive name
    /* 0x100 */ int Table; // the next table of gNewRecords; descriptive name
    /* 0x104 */ int Player; // the pad; descriptive name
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

    void setupNextRace();
    void setupNextShowoff();

    // Descriptive names.
    /* 0x044 */ unsigned short Heading[0x60];
    /* 0x104 */ float HeadingX;
    /* 0x108 */ const unsigned short* Description; // of the event
    /* 0x10C */ unsigned short Goals[3][0x20];
    /* 0x1CC */ int ShowsMedals; // descriptive name
    /* 0x1D0 */ float IconX;
};

// The overlays that save: a memory card dialogue over a backdrop. Size 0x180 without the backdrop.
class cSaveOverlay : public cMCOverlayManager, public virtual cBackdropOverlay {
public:
    cSaveOverlay();
    virtual ~cSaveOverlay() {}
    // The memory card dialogue's drawing.
    virtual void drawQuestion(const unsigned short* title, const unsigned short* yes, const unsigned short* no,
                               int flag); // a question with the answers under it
    virtual void drawMessage(const unsigned short* message); // draws it in a box
    virtual void drawSaveScreen();
    virtual void drawSaving();
    virtual int getInput(); // the buttons pressed on the last pad that was read
    virtual void drawCardWarning();

    bool isSaving();
    void drawRect(const tARGB& colour, float x, float y, float w, float h); // draws a rectangle
    void setTitleText(int arg);

    /* 0x178 */ int SaveState; // the screen shown; descriptive name
    /* 0x17C */ int TitleText; // descriptive name
};

// A line of a menu. Size 0x18.
struct tPauseMenuItem {
    /* 0x00 */ int Type;
    /* 0x04 */ float Unknown04; // the width of what follows the label
    /* 0x08 */ int Value;
    /* 0x0C */ int Max;   // how many values there are
    /* 0x10 */ tBool Wraps; // whether the value goes round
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
    /* 0x10C */ const unsigned short* Unknown10C; // the title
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

    void measureMenu(tPauseMenu* menu); // sizes the menu's box
    void pushMenu(int index);
    void popMenu(); // closes the top menu
    void setupMainMenu(); // makes the first menu
    void updateMainMenu(); // the first menu's input
    void setupOptionsMenu();
    void drawOptionsMenuBack(); // the second menu's input
    void drawOptionsMenu(); // draws the second menu
    void updateOptionsMenu(); // the options page
    void drawMainMenu();
    // Overrides of the memory card dialogue.
    virtual void callbackWriteStart();
    virtual int callbackWriteUpdate(int remaining);
    virtual void callbackWriteEnd();
    virtual void callbackWriteFailed();

    /* 0x180 */ tPauseMenu Menus[2];
    /* 0x3F0 */ tPauseMenu* Stack[2];
    /* 0x3F8 */ int Depth;
    /* 0x3FC */ bool Unknown3FC;
};

// A rider's line of the race results (descriptive names).
struct tResultsRider {
    /* 0x00 */ int Index; // the rider
    /* 0x04 */ int Column;
    /* 0x08 */ char TrickName[0x70];
};

// The medals as SSX Tricky numbers them.
enum tMedal { kMedalGold = 0, kMedalSilver = 1, kMedalBronze = 2, kMedalNone = 3 };

class cRaceResultsOverlay : public cSaveOverlay, public cResultsOverlay {
public:
    cRaceResultsOverlay();
    virtual ~cRaceResultsOverlay() {}
    virtual cRaceResultsOverlay* getRaceResultsOverlay() { return this; }
    virtual void renderBack();
    virtual void renderFront();
    virtual void updateOverlay();
    virtual void onShow(int arg);

    void setupRaceStandings();
    void drawRiderName(tResultsRider* rider, float x, float y, float width, float height, int align);
    void setupKnockdownResults();
    void setupRaceResults();
    int addStatRows(tResultsRider* record, int row); // descriptive names, these two
    int addResultRows(tResultsRider* rider, int row);
    void setupFreerideResults();
    void setupLessonResults();
    void setupMedalMessage();
    virtual void callbackWriteStart();
    virtual int callbackWriteUpdate(int remaining);
    virtual void callbackWriteEnd();
    virtual void callbackWriteFailed();

    // Descriptive names.
    /* 0x1C4 */ int HasOpenedUntracked;
    /* 0x1C8 */ int SavedNumPrompts; // NumPrompts, given back when the pads may answer
    /* 0x1CC */ float MessageY;
    /* 0x1D0 */ float MessageX;
    /* 0x1D4 */ tMedal Medal; // 3: none
    /* 0x1D8 */ unsigned short Message[0x50];
    /* 0x278 */ char Unknown278[4];
    /* 0x27C */ int ShowsRaceMedal;
    /* 0x280 */ int ShowsRiderNames;
    /* 0x284 */ float MedalX;
    /* 0x288 */ int Winners[6]; // the riders with the best score
    /* 0x2A0 */ int NumWinners;
};

#endif /* UI_OVERLAYS_H */
