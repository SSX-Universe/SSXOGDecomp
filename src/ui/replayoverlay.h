// The two overlays of the unit `ui/replayoverlay`. Names from the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp);
// sizes, offsets and virtual functions are this game's, read from the constructors (0x1E14C0, 0x1E52A8) and the
// vtables. Only the members decompiled code uses are declared.
#ifndef UI_REPLAYOVERLAY_H
#define UI_REPLAYOVERLAY_H

#include "ui/overlays.h"
#include "replay/replay.h"

// Descriptive names (SSX Tricky's); only the values this game's code was seen to share.
enum tReplayMenuLine {
    REPLAY_MENU_SAVE = 0,
    REPLAY_MENU_EXIT = 1,
    REPLAY_MENU_CONTINUE = 2,
};

// Descriptive names: what the replay's memory card screens are doing.
enum tReplayScreenState {
    kReplayScreen_Save = 0,
    kReplayScreen_Watch = 1, // the replay plays, under its controls
    kReplayScreen_Menu = 2,
    kReplayScreen_Resume = 3, // leaves the menu, and goes on to Watch
    kReplayScreen_AskQuit = 4,
    kReplayScreen_Leave = 5
};

class cFont;

// The replay's controls: the panel that slides up from the foot of the screen. Size 0x43C, cOverlayMan's Items[5].
class cReplayControlOverlay : public cBackdropOverlay {
public:
    cReplayControlOverlay();
    virtual ~cReplayControlOverlay();
    virtual void renderBack();
    virtual void updateOverlay();
    virtual void onShow(int arg);
    virtual void onHide(int arg);

    void snapPanel();
    void drawStateText(); // the texts
    void drawTimelineMarks(); // the close view of the recording
    void drawTimeline();
    void drawShortHelp();
    void drawHelp();
    // Descriptive name (the member's class has a constructor this one does not call).
    cHighlightPlaylist* slots() { return reinterpret_cast<cHighlightPlaylist*>(PlaylistData); }
    void slidePanel(); // slides the panel towards its target
    void showMessage(int value);
    void endTimelineView();
    // In line in the original; the unit's tail holds the copies.
    void unhide();
    void undim();
    void hide();
    void dim();

    /* 0x0EC */ cFont* MessageFont; // descriptive name
    /* 0x0F0 */ float PanelTop; // the panel's height, and the heights it has; descriptive name
    /* 0x0F4 */ float ControlsTop; // descriptive name
    /* 0x0F8 */ float FullTop; // descriptive name
    /* 0x0FC */ float PanelLeft; // the panel's left, right and width; descriptive name
    /* 0x100 */ float PanelRight; // descriptive name
    /* 0x104 */ float PanelWidth;
    /* 0x108 */ float Unknown108; // nothing uses it
    /* 0x10C */ float PanelCentre; // its middle; descriptive name
    /* 0x110 */ int TitleWidth; // descriptive name
    /* 0x114 */ int TitleHeight; // descriptive name
    /* 0x118 */ cReplaySaveInfo SaveInfo; // what the replay holds; descriptive name
    /* 0x368 */ unsigned short Title[0x20]; // a title; descriptive name
    /* 0x3A8 */ char PlaylistData[0x48]; // a cHighlightPlaylist: the slots the replay is told to follow
    /* 0x3F0 */ int ViewTicks; // how many ticks the close view covers; descriptive name
    /* 0x3F4 */ int ViewStart; // descriptive name
    /* 0x3F8 */ int ScrollTicks; // descriptive name
    /* 0x3FC */ int MarkStartTick; // descriptive name
    /* 0x400 */ int TimerTick; // from 0 to 60, blinks the light of a recording; descriptive name
    /* 0x404 */ int ScrollOffset; // descriptive name
    /* 0x408 */ float MessageAlpha; // descriptive name
    /* 0x40C */ int MessageFrames; // descriptive name
    /* 0x410 */ int MessageText; // descriptive name
    /* 0x414 */ int Player; // descriptive name
    /* 0x418 */ int Target;
    /* 0x41C */ int PanelSize; // descriptive name
    /* 0x420 */ int RepeatFrames; // descriptive name
    /* 0x424 */ int RepeatButton; // descriptive name
    /* 0x428 */ bool IsHidden; // descriptive name
    /* 0x42C */ bool IsDimmed; // descriptive name
    /* 0x430 */ bool Marking; // descriptive name
    /* 0x434 */ bool Moving;
    /* 0x438 */ bool FullControls; // descriptive name
};

// The replay's memory card screens: a save overlay. Size 0x280, cOverlayMan's Items[9].
class cReplayOverlay : public cSaveOverlay {
public:
    cReplayOverlay();
    virtual ~cReplayOverlay() {}
    virtual cReplayOverlay* getReplayOverlay() { return this; }
    virtual void renderBack(); // draws
    virtual void updateOverlay(); // the update
    virtual void onShow(int arg);
    virtual void onHide(int arg);
    // The memory card dialogue's.
    virtual void callbackWriteStart();
    virtual int callbackWriteUpdate(int remaining);
    virtual void callbackWriteEnd();
    virtual void callbackWriteFailed();
    virtual int getInput();
    virtual void onAccept();
    virtual void onCancel();
    virtual void onCursorMove();

    void setState(int state);
    void setNextOverlay(int value); // in line in the original
    void onConfirmPad(int port);
    void updateMenu();
    void updateQuitMessage();
    void drawReplayMenu();

    /* 0x180 */ int State; // a tReplayScreenState
    /* 0x184 */ int SelectedLine; // the answer chosen; descriptive name
    /* 0x188 */ int NextOverlay; // descriptive name
    /* 0x18C */ cBoarder* KeptRider; // the rider whose view is kept while the overlay shows
    /* 0x190 */ int Player; // descriptive name
};

#endif /* UI_REPLAYOVERLAY_H */