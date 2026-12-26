// The in-game screen overlays (SSX Tricky's RTTI names) and the manager that owns them. The class and member names
// follow the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, src/ui/overlayman.h); the layouts and the virtual slot
// order are this game's, read from retail (vtable 0x002B6228 and cOverlayMan's constructor at 0x1A29D8). Placeholder
// names (func_<addr>, Unknown<offset>) use this game's addresses and offsets.
// Inline functions have out-of-line copies in the unit `ui/overlayman` (#pragma implementation in the .cpp): retail
// has them at 0x1B7170-0x1B71E0, in the reverse of the declaration order.
#ifndef UI_OVERLAYMAN_H
#define UI_OVERLAYMAN_H

#pragma interface

#include "bx/bxobjnode.h"
#include "bx/appman.h"
#include "fe3d_callees.h"

class cPadDevice;
class cReplayOverlay;
class cPauseMenuOverlay;
class cRaceResultsOverlay;
class cPopFinishOverlay;
extern cPadDevice* gOverlayInputPad; // the pad of the overlay that read the input last

// The base of the overlays. Size 0x1C: the data, then a vtable pointer at 0x18. Flags has a bit for each view that the
// overlay is up in (show sets the bit of its argument and hide clears it; -1 is every bit: over the whole screen).
class cScreenOverlay {
public:
    cScreenOverlay() { Flags = 0; }
    virtual ~cScreenOverlay() {}
    // Each of these is overridden by one class only, which returns itself.
    virtual cReplayOverlay* getReplayOverlay() { return 0; }
    virtual cPauseMenuOverlay* getPauseMenuOverlay() { return 0; }
    virtual cRaceResultsOverlay* getRaceResultsOverlay() { return 0; }
    virtual cPopFinishOverlay* getPopFinishOverlay() { return 0; }
    virtual void saveFlags() { SavedFlags = Flags; }
    virtual void restoreFlags() { Flags = SavedFlags; }
    virtual void renderBack() {} // draws
    virtual void renderFront() {}
    virtual void updateOverlay() {} // the update
    virtual void onShow(int arg) {}
    virtual void onHide(int arg) {}
    virtual bool isPerView() { return false; }

    void setBlocking(bool a, bool b) // descriptive name (inline in the manager's constructor)
    {
        BlocksInput = a;
        PausesGame = b;
    }
    void show(int arg);
    void hide(int arg);
    int getPressed(int pad);
    int getPressedRepeat(int pad);
    void playSelectSound();
    void playMoveSound();
    void playBackSound();
    void playConfirmSound();

    /* 0x00 */ int Flags;
    /* 0x04 */ bool BlocksInput; // descriptive name
    /* 0x08 */ bool PausesGame; // descriptive name
    /* 0x0C */ int HeldFrames; // how long the buttons have been held; descriptive name
    /* 0x10 */ int HeldButtons; // the buttons held; descriptive name
    /* 0x14 */ int SavedFlags; // Flags saved by saveFlags; descriptive name
    /* 0x18 */ // vtable pointer
};

// The overlays, by their place in cOverlayMan::Items (names from SSX Tricky's class names, its constructor makes them).
enum tOverlayId {
    kOverlayHUD = 0,
    kOverlayRaceResults = 1,
    kOverlayHiScoreRecord = 2,
    kOverlayNextRace = 3,
    kOverlayCountdown = 4,
    kOverlayReplayControl = 5,
    kOverlayPauseMenu = 6,
    kOverlayPopFinish = 7,
    kOverlayPopAsyncLoad = 8,
    kOverlayReplay = 9,
    kOverlayLesson = 10,
    kOverlayViewHiScores = 11,
    kOverlayBlackFade = 12,
    kOverlayUnlocked = 13,
    kOverlayLessonController = 14,
    kNumOverlays = 15
};

// Keeps the overlays. The game holds it at 0x30 of cGame. Size 0x48.
class cOverlayMan : public cBxObjNode {
public:
    cOverlayMan(int bucket);
    virtual ~cOverlayMan();
    virtual void update();
    virtual void render();

    void hideAll();
    bool isInputBlocked();
    bool isGamePaused();
    void showOverlay(int index, int arg);
    void hideOverlay(int index, int arg);
    void setActivePad(int pad);
    void saveAllFlags();
    void restoreAllFlags();
    cReplayOverlay* getReplayOverlay();
    cPopFinishOverlay* getPopFinishOverlay();
    cScreenOverlay* getReplayControlOverlay();
    cScreenOverlay* getLessonOverlay();
    cScreenOverlay* getLessonControllerOverlay();
    cPauseMenuOverlay* getPauseMenuOverlay();
    cRaceResultsOverlay* getRaceResultsOverlay();

    /* 0x08 */ // vtable pointer
    /* 0x0C */ cScreenOverlay* Items[kNumOverlays];
};

struct tARGB;
extern "C" void drawPicture(cScreenOverlay* overlay, int picture, float x, float y, int flags, float width,
                            float height);
extern "C" void drawTitledList(cScreenOverlay* overlay, const unsigned short* title, const unsigned short** lines,
                               int count, int selected, int picture, float x, float y);
void formatTime(int time, unsigned short* out); // ui/overlayman
void drawWrappedText(const char* text, float x, float y, float width, float scale, const tARGB& colour, int flags);
extern "C" void drawNumber(cScreenOverlay* overlay, int font, int value, int flags, float x, float y, float width,
                           float height, float drop);

// A picture's record (descriptive name). Size 0x20.
struct tOverlayPicture {
    int Id; // its tOverlayPictureId; descriptive name
    int TextureId; // the texture; descriptive name
    float Width; // width and height; descriptive name
    float Height; // descriptive name
    float TexTop; // the texture coordinates: top, left, right, bottom; descriptive name
    float TexLeft; // descriptive name
    float TexRight; // descriptive name
    float TexBottom; // descriptive name
};
extern "C" tOverlayPicture* getOverlayPicture(cScreenOverlay* overlay, int index);
class cBackdropOverlay;
extern "C" void drawDialogue(cBackdropOverlay* overlay, const unsigned short* title, const unsigned short** texts, int count,
                             int selected, int arrow);
#endif /* UI_OVERLAYMAN_H */
