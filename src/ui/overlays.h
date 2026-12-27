// The overlays of the unit `ui/overlayman` that derive from cScreenOverlay (ui/overlayman.h). Names from the SSX Tricky
// decomp (GlitcherOG/SSXTrickyDecomp); sizes and offsets are this game's, read from retail (cOverlayMan's constructor
// at 0x1A29D8 and the destructors at the unit's tail). Only the members decompiled code uses are declared.
#ifndef UI_OVERLAYS_H
#define UI_OVERLAYS_H

#pragma interface

#include "ui/overlayman.h"
#include "main/memcard.h"
#include "ui/overlaypictures.h"

class cSaveOverlay;
struct tARGB;

// The backdrop's snow flakes, which turn up and go, and its lines, which move left (descriptive names).
struct tBackdropPanel {
    /* 0x00 */ float X;
    /* 0x04 */ float Y;
    /* 0x08 */ float Size;
    /* 0x0C */ float TimeLeft;
    /* 0x10 */ float Life;
};
struct tBackdropLine {
    /* 0x00 */ float Speed;
    /* 0x04 */ float X; // its left end before the box cuts it off
    /* 0x08 */ float Y;
    /* 0x0C */ float Left; // what is drawn
    /* 0x10 */ float Right;
};

// Descriptive names: the parts drawBar draws.
enum tBarParts { BOX_FILLING = 0x1, BOX_FRAME = 0x2 };

// Descriptive names: which answer of the message the pad gave, and its button.
enum tMessageAnswer {
    ANSWER_NONE = 0,
    ANSWER_ACCEPT = 1, // X
    ANSWER_CANCEL = 2, // triangle or select
    ANSWER_REFUSE = 3  // circle
};

// Descriptive names: how far cSaveOverlay::SaveState is.
enum tSaveState { SAVE_NONE = 0, SAVE_ASKED = 1, SAVE_RUNNING = 2 };

// The base of the overlays that slide pictures and texts in. Size 0xEC, vtable 0x002B6168.
class cBackdropOverlay : public cScreenOverlay {
public:
    cBackdropOverlay();
    virtual ~cBackdropOverlay() {}

    void drawPromptMessage();
    void drawPanels();
    void drawBackdrop();
    void drawBox(float x, float y, float w, float h); // draws a box
    void drawBar(int parts, float x, float y, float width, float height); // parts: tBarParts
    void updateBackdropLine(int index); // moves a line; descriptive name
    void setMessage(const unsigned short* line0, const unsigned short* line1, const unsigned short* accept,
                    const unsigned short* refuse, const unsigned short* cancel);
    void animateBackdrop();
    int getMessageAnswer(int pad); // a tMessageAnswer

    /* 0x1C */ tBackdropPanel Panels[5];
    /* 0x80 */ tBackdropLine Lines[3];
    /* 0xBC */ float BoxTop; // the box that the backdrop is drawn in (descriptive names)
    /* 0xC0 */ float BoxLeft;
    /* 0xC4 */ float BoxWidth;
    /* 0xC8 */ float BoxHeight;
    /* 0xCC */ const unsigned short* MessageLines[2]; // the message; no first line: none is shown (descriptive names)
    /* 0xD4 */ const unsigned short* AcceptText; // its answers, or none
    /* 0xD8 */ const unsigned short* CancelText;
    /* 0xDC */ const unsigned short* RefuseText;
    /* 0xE0 */ float MessageWidth;
    /* 0xE4 */ float MessageHeight;
    /* 0xE8 */ float AnswersMargin; // the space left of the answers, on each side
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

// Covers a rider's view with white, by his FadeAlpha, when he is put back on the course (the class has Tricky's name,
// which says black; the colour is white in both games). Size 0x1C.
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

    /* 0x1C */ int GoFrames; // frames that GO! stays up yet; descriptive name
    /* 0x20 */ int Number; // the number shown; descriptive name
    /* 0x24 */ float Progress; // the size: a number shrinks from 2 to 1, GO! grows from 0 to 1; descriptive name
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

// Enums of their own: retail loads the counts of cPopFinishOverlay ahead of stores of these.
typedef tOverlayPictureId tPopLineType;
// A picture of a view's finishing message (descriptive names); PICTURE_LIST_END ends a list. Size 0x10.
struct tPopLine {
    tPopLineType Type;
    float OffsetY;
    float ScaleX;
    float ScaleY;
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

    /* 0x1C */ float X; // where the message is drawn, and its size (descriptive names)
    /* 0x20 */ float Y;
    /* 0x24 */ float ScaleX;
    /* 0x28 */ float ScaleY;
    /* 0x2C */ int Delay[2]; // per view: frames until its message is made; descriptive name
    /* 0x34 */ tBool IsWaiting[2]; // descriptive name
    /* 0x3C */ tBool ShowsLines[2]; // whether it has lines (gPopLines); descriptive name
    /* 0x44 */ int NumLines[2]; // the end mark among them; descriptive name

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

// Descriptive names: what the lines under the results do.
enum tResultsOption {
    RESULTS_CONTINUE = 0,
    RESULTS_REPLAY = 1,
    RESULTS_RESTART = 2, // the same race
    RESULTS_QUIT = 3,
    RESULTS_HI_SCORES = 4,
    RESULTS_RESTART_ROUND = 5 // the circuit's round
};

// A line the result screens offer. Size 8.
struct tResultsPrompt {
    /* 0x00 */ int Type; // tResultsOption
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

    void setRows(float x);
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
    /* 0x4C */ const char* Names[4]; // the players' names, by column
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

    /* 0x178 */ int SaveState; // tSaveState; descriptive name
    /* 0x17C */ int TitleText; // descriptive name
};

// Descriptive names: the pause menu's lines.
enum tPauseItem {
    PAUSE_CONTINUE = 1,
    PAUSE_RESTART = 3,
    PAUSE_QUIT = 4,
    PAUSE_OPTIONS = 5,
    PAUSE_BRIGHTNESS = 6,
    PAUSE_HUD_DETAIL = 7,
    PAUSE_SPLIT_SCREEN = 8, // no menu has it
    PAUSE_SONG = 9,
    PAUSE_MASTER_VOLUME = 10,
    PAUSE_MUSIC_VOLUME = 11,
    PAUSE_SPEECH_VOLUME = 12,
    PAUSE_SFX_VOLUME = 15
};

// Descriptive names: cPauseMenuOverlay's menus.
enum tPausePage { kPausePage_Main = 0, kPausePage_Options = 1 };

// Descriptive names: drawWrappedText's flags.
enum tWrappedTextFlags {
    WRAPPED_CENTRE_SHORT = 0x1, // centre a text that fits in one line too
    WRAPPED_UP_TO_Y = 0x2,      // y is the bottom of the text
    WRAPPED_MENU_FONT = 0x4     // the menu font instead of the title font
};

// Descriptive names: cGame's getHUDDetail.
enum tHUDDetail { HUD_DETAIL_HIGH = 0, HUD_DETAIL_MEDIUM = 1, HUD_DETAIL_LOW = 2 };

// A line of a menu. Size 0x18.
struct tPauseMenuItem {
    /* 0x00 */ int Type; // tPauseItem
    /* 0x04 */ float ValueWidth; // the width of what follows the label; descriptive name
    /* 0x08 */ int Value;
    /* 0x0C */ int Max;   // how many values there are
    /* 0x10 */ tBool Wraps; // whether the value goes round
    /* 0x14 */ const unsigned short* Label; // descriptive name
};

class cPauseMenuOverlay;

// One menu of the pause screen. Size 0x138.
struct tPauseMenu {
    /* 0x00 */ float Width; // the box (descriptive names)
    /* 0x04 */ float Height;
    /* 0x08 */ float X;
    /* 0x0C */ float Y;
    /* 0x10 */ float ValuesWidth; // the widest value
    /* 0x14 */ int Selected;
    /* 0x18 */ int Count;
    /* 0x1C */ tPauseMenuItem Items[10];
    /* 0x10C */ const unsigned short* Title; // descriptive name
    /* 0x110 */ void (cPauseMenuOverlay::*Update)(); // reads the input; descriptive names, these three
    /* 0x118 */ void (cPauseMenuOverlay::*DrawBack)();
    /* 0x120 */ void (cPauseMenuOverlay::*DrawFront)();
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
    void setupMainMenu();
    void updateMainMenu(); // its input
    void setupOptionsMenu();
    void drawOptionsMenuBack(); // draws what is behind it: the selection and the bars
    void drawOptionsMenu();
    void updateOptionsMenu(); // its input
    void drawMainMenu();
    // Overrides of the memory card dialogue.
    virtual void callbackWriteStart();
    virtual int callbackWriteUpdate(int remaining);
    virtual void callbackWriteEnd();
    virtual void callbackWriteFailed();

    /* 0x180 */ tPauseMenu Menus[2];
    /* 0x3F0 */ tPauseMenu* Stack[2];
    /* 0x3F8 */ int Depth;
    /* 0x3FC */ bool IsQuitting; // what the message asks: to quit, or to restart; descriptive name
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
    void drawBestTrick(tResultsRider* rider, float x, float y, float width, float height, int align);
    void setupKnockdownResults();
    void setupShowoffResults();
    int addShowoffStats(tResultsRider* record, int row); // descriptive names, these two
    int addFreerideStats(tResultsRider* rider, int row);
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
    /* 0x1D4 */ tMedal Medal;
    /* 0x1D8 */ unsigned short Message[0x50];
    /* 0x278 */ char Unknown278[4]; // nothing uses it
    /* 0x27C */ int ShowsRaceMedal;
    /* 0x280 */ int ShowsBestTricks;
    /* 0x284 */ float MedalX;
    /* 0x288 */ int Winners[6]; // the riders with the best score
    /* 0x2A0 */ int NumWinners;
};

#endif /* UI_OVERLAYS_H */
