// The front end's shared classes: the screens, their popups and menu items, and the 3D things they show.
// File name, class layouts and member names are this project's; the game's own names come from the allocation
// names passed to REAL__MEM_alloc ("FE3DStartScreen" ... "FE3DLoadScreen" in 0x167648,
// "cFE3DTrackSelectScreen", "AudioPopup", "ControllerPopup", "GamePopup", "CreditsPopup"). SSX Tricky's
// fe/ units (cFE3DState, cFE3DWidget and their subclasses) are a later rewrite with other classes and vtables,
// so only the "cFE3D" prefix is shared with them.
//
// Evidence: sizes are the `new` calls; vtable slots are retail's (scripts/vtable_slots.py on 0x2B0258-0x2B16D8,
// 0x2B2D38); members are those the written functions use. A virtual is named after the address of the base
// class's version, and overrides keep that name.
#ifndef FE_FE3DSCREEN_H
#define FE_FE3DSCREEN_H

#include "bx/appman.h"
#include "math/vector.h"
#include "object/instanceid.h"
#include "main/memcard.h"
#include "render/graphicsman.h" // tDrawMatrix
#include "animation/riderload.h" // tPartFlags

class cFont;
float getTweenValue(); // fe/fe3dmodule
class cFE3DWidget;
class cFE3DPopup;
class cFE3DObject;
class cBoarder;
struct tFE3DModule; // fe/fe3dmodule.h
struct tInstanceRecord; // object/counternode.h
struct tLightMats;
struct tRGB;
struct tARGB;

// A colour as the front end keeps it: alpha first. Descriptive name.
struct tFE3DColour {
    float A, R, G, B;
    void setRGB(float r, float g, float b);
    tFE3DColour& blend(const tFE3DColour& from, const tFE3DColour& to, float t);
    void set(float a, float r, float g, float b) // descriptive name
    {
        A = a;
        R = r;
        G = g;
        B = b;
    }
    void scale(float s) // descriptive name
    {
        A *= s;
        R *= s;
        G *= s;
        B *= s;
    }
//@methods tFE3DColour
};

// The base of the screens and of the list a menu item embeds: one word, then the vtable pointer; the only
// virtual is the destructor (vtable 0x2B05D0, destructor copies 0x170AD8 and 0x177870).
class cFE3DListBase {
public:
    /* 0x00 */ float Unknown0; // a screen keeps its start time here
    cFE3DListBase() {}
    cFE3DListBase(float time) : Unknown0(time) {}
    virtual ~cFE3DListBase();
//@methods cFE3DListBase
};

// A node of the list below: an object and its neighbours ("objlink", size 0x10; destructor 0x16A5A0).
// Descriptive name.
class cFE3DLink {
public:
    /* 0x0 */ cFE3DObject* Object;
    /* 0x4 */ cFE3DLink* Previous;
    /* 0x8 */ cFE3DLink* Next;
    /* 0xC */ int Layer; // the draw layer
    cFE3DLink()
    {
        Next = 0;
        Previous = 0;
    }
    ~cFE3DLink();
    void init();
    void purge();
//@methods cFE3DLink
};

// A list of 3D objects with a cursor (constructor 0x1697D0, destructor 0x1697F0, the accessors at
// 0x169C98-0x169D20). Size 0x20: one in each cFE3DObject and two in the front-end module. Descriptive name.
class cFE3DList {
public:
    /* 0x00 */ cFE3DLink* Head;
    /* 0x04 */ cFE3DLink* Tail;
    /* 0x08 */ int Unknown8;  // set while the list is empty
    /* 0x0C */ cFE3DObject* Owner; // the object a list is in, 0 until it gets a node
    /* 0x10 */ cFE3DLink* Current;
    /* 0x14 */ cFE3DLink* Selected[3];
    // Not a constructor: retail calls it in the middle of the constructors' bodies.
    cFE3DList* init();
    ~cFE3DList();
    int func_00169738();
    void toHead();
    void toTail();
    int isAtTail();
    int isAtHead();
    int add(int id);
    void addNode(tInstanceRecord* inst, int value);
    cFE3DLink* findSelected();
    void remAll();
    void setCursor(int id, int list);
    void updateAnims();
    void poseAll();
    void toNext();
    void toPrev();
    cFE3DLink* find(int id);
//@methods cFE3DList
};

// A 3D thing a screen shows (vtable 0x2B02F0, 10 slots, vtable pointer at 0x284, size 0x290; constructor
// func_00168A98). Descriptive name.
class cFE3DObject {
public:
    // Three callbacks, each a value and a function (set together, called when both are set).
    struct tCallback;
    typedef void (*tCallbackFunc)(cFE3DObject* object, tCallback* callback);
    struct tCallback {
        int Unknown0;
        tCallbackFunc Func;
        void call(cFE3DObject* object) // descriptive name
        {
            if (Unknown0 && Func) {
                Func(object, this);
            }
        }
    };
    /* 0x000 */ tCallback UnknownCallback0;
    /* 0x008 */ tCallback UnknownCallback8;
    /* 0x010 */ tCallback UnknownCallback10;
    /* 0x018 */ int Focused; // descriptive name
    /* 0x01C */ char Unknown1C[0x4];
    /* 0x020 */ t4Vector BoundsMax; // position
    /* 0x030 */ t4Vector BoundsMin; // rotation
    /* 0x040 */ int Unknown40;
    /* 0x044 */ int Unknown44; // nonzero while it is to be drawn
    /* 0x048 */ int Id; // descriptive name
    /* 0x04C */ tInstanceRecord* Instance; // the world instance it was made from (its matrix is where it starts)
    /* 0x050 */ tDrawMatrix Unknown50;  // its matrix
    /* 0x090 */ float Unknown90; // added to the posed matrix's place
    /* 0x094 */ float Unknown94;
    /* 0x098 */ int Flags; // flags (descriptive name)
    /* 0x09C */ float Alpha; // descriptive name
    /* 0x0A0 */ tFE3DColour UnknownA0; // times 128; used when UnknownB0 is set
    /* 0x0B0 */ int UnknownB0;
    /* 0x0B4 */ float UnknownB4; // the time it was last added to a list
    /* 0x0B8 */ float UnknownB8;
    // Set together by setNeighbours (and by the screens' addLinkedObject).
    /* 0x0BC */ int UnknownBC;
    /* 0x0C0 */ int UnknownC0;
    /* 0x0C4 */ int UnknownC4;
    /* 0x0C8 */ int UnknownC8;
    /* 0x0CC */ int UnknownCC;
    /* 0x0D0 */ int UnknownD0;
    /* 0x0D4 */ int UnknownD4;
    /* 0x0D8 */ int UnknownD8;
    /* 0x0DC */ int UnknownDC;
    /* 0x0E0 */ int UnknownE0;
    /* 0x0E4 */ int UnknownE4;
    /* 0x0E8 */ int UnknownE8;
    /* 0x0EC */ int UnknownEC;
    /* 0x0F0 */ float UnknownF0; // scale
    /* 0x0F4 */ float UnknownF4;
    /* 0x0F8 */ float UnknownF8;
    /* 0x0FC */ char UnknownFC[0xC];
    /* 0x108 */ int Unknown108;
    /* 0x10C */ int Unknown10C;
    /* 0x110 */ float Unknown110;
    /* 0x114 */ cFE3DList* Unknown114; // the list it was added to
    /* 0x118 */ cFE3DList Unknown118; // the nodes added by addInstance
    /* 0x138 */ char Unknown138[0x4];
    /* 0x13C */ int SelectFlags; // flags (descriptive name)
    /* 0x140 */ int PlayFlags; // flags (descriptive name)
    /* 0x144 */ float AnimTime; // descriptive name
    /* 0x148 */ char Unknown148[0x4];
    /* 0x14C */ float AnimStart; // descriptive name
    /* 0x150 */ float AnimEnd; // descriptive name
    /* 0x154 */ int NumQueued; // descriptive name
    /* 0x158 */ struct tEntry { int Unknown0; int Unknown4; int Unknown8; } Unknown154Entries[20];
    /* 0x248 */ int Unknown248;
    /* 0x24C */ int Unknown24C;
    /* 0x250 */ tInstanceId Unknown250[10];
    /* 0x278 */ int Unknown278;
    /* 0x27C */ int Unknown27C;
    /* 0x280 */ int Unknown280;

    cFE3DObject();
    virtual ~cFE3DObject();
    virtual void update();
    virtual void onGainFocus();
    virtual void onLoseFocus();
    virtual int onInput(int buttons);
    virtual int input(int buttons);
    virtual void onDraw();
    virtual void draw();
    virtual void reset();
    virtual void func_0016A968();
    void setAnimTime(float value);
    float getAnimEnd();
    float getAnimStart();
    float getAnimTime();
    int isAnimating();
    void loopBackward();
    void loopForward();
    void playBackward();
    void playForward();
    void pauseAnim();
    void stopAnim();
    int isPingPong();
    int isLoopingBackward();
    int isLoopingForward();
    int isPlayingBackward();
    int isPlayingForward();
    int isAnimPaused();
    int isAnimStopped();
    int getPingPongBackwardFlags();
    int getPingPongForwardFlags();
    int getLoopBackwardFlags();
    int getLoopForwardFlags();
    int getPlayBackwardFlags();
    int getPlayForwardFlags();
    int getPauseFlags();
    int getStopFlags();
    int isSelected();
    void deselect();
    void select();
    void clearColour();
    void setAlpha(float value);
    int isDisabled();
    int isDimmed();
    int isShown();
    void enable();
    void undim();
    void hide();
    void disable();
    void dim();
    void show();
    int getFlags();
    void clearFlags();
    void func_0016A8E8(int value, int value2, float time);
    void setScale(float scale);
    void enableDraw();
    void disableDraw();
    int isDrawEnabled();
    void func_0016A970();
    void func_0016A980();
    int func_0016A988();
    void setBoundsMin(const t4vect& value);
    void setBoundsMax(const t4vect& value);
    void getBoundsMin(t4vect& value);
    void getBoundsMax(t4vect& value);
    int hasFocus();
    void clearFocus();
    void func_0016AB88(int value, tCallbackFunc func);
    void setLoseFocusCallback(int value, tCallbackFunc func);
    void setGainFocusCallback(int value, tCallbackFunc func);
    void setDrawLayer(int layer);
    void clearAnimQueue();
    void getBoundsSize(t4vect& out);
    void getBoundsCentre(t4vect& out);
    void setNeighbours(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j);
    tInstanceRecord* findInstance(int id);
    int addSwapInstance(int id);
    void loseFocus();
    void gainFocus();
    void advanceAnim(float value);
    void setColour(const tFE3DColour& colour);
    int addInstance(int id, int value);
    void playRange(float a, float b, float c);
    void render(const tLightMats* lights);
    t3Vector getPosition();
    int isAnimFinished();
    void nextSwapInstance();
    void func_0016AB98();
    void callLoseFocusCallback();
    void callGainFocusCallback();
    int queueAnim(int id, int frames, int type);
//@methods cFE3DObject
};

// The model view a screen holds two of (vtable 0x2B0290, size 0x2E0; constructor 0x16A198): a cFE3DObject
// with a list of up to sixteen entries. Descriptive name.
class cFE3DModelView : public cFE3DObject {
public:
    /* 0x290 */ cFE3DObject* Entries[16];
    /* 0x2D0 */ int Unknown2D0; // the number of entries

    cFE3DModelView();
    virtual ~cFE3DModelView();
    virtual void update();
    virtual int input(int buttons);
    virtual void onDraw();
    virtual void draw();
    virtual void reset();
    virtual void func_0016A578(); // slot 11, not in the base
    void remAllEntries();
    void addEntry(cFE3DObject* object);
    int getNumEntries();
    cFE3DObject* getEntry(int index);
    void remEntry(cFE3DObject* object);
    cFE3DObject* getFocusedEntry();
    int getFocusedIndex();
    int inputEntries(int buttons);
//@methods cFE3DModelView
};

// Descriptive name: which way the board is turning.
enum tBoardTurn { kBoardTurnBack = -1, kBoardStill, kBoardTurnOn };

// Descriptive name: the rider's board, by index.
enum tBoardChoice { kBoardChoiceNone = -1, kBoardChoice0 };

// The board the character screens show (vtable 0x2B1670, a cFE3DObject). Descriptive name.
class cFE3DBoardObject : public cFE3DObject {
public:
    /* 0x290 */ int Unknown290; // which of three clips
    /* 0x294 */ tPartFlags Unknown294; // the parts' flags
    /* 0x298 */ char Unknown298; // the player
    /* 0x299 */ char Unknown299[0x3];
    /* 0x29C */ int Unknown29C;
    /* 0x2A0 */ int Unknown2A0;
    /* 0x2A4 */ char Unknown2A4[0xC];
    /* 0x2B0 */ t4Vector Unknown2B0;
    /* 0x2C0 */ int Unknown2C0;
    /* 0x2C4 */ float Unknown2C4;
    /* 0x2C8 */ tBool Unknown2C8;
    /* 0x2CC */ char Unknown2CC[0x4];
    /* 0x2D0 */ t4Vector Unknown2D0;
    /* 0x2E0 */ float Unknown2E0;
    /* 0x2E4 */ int Unknown2E4;
    /* 0x2E8 */ int Unknown2E8; // the frame a turn started
    /* 0x2EC */ float Unknown2EC;
    /* 0x2F0 */ tBoardTurn Unknown2F0;
    /* 0x2F4 */ tBool Unknown2F4;
    /* 0x2F8 */ int Unknown2F8;
    /* 0x2FC */ float Unknown2FC;
    /* 0x300 */ t4Vector Unknown300;
    /* 0x310 */ float Unknown310;
    /* 0x314 */ char Unknown314[0xC];
    /* 0x320 */ t4Vector Unknown320;
    /* 0x330 */ float Unknown330;
    /* 0x334 */ class cFE3DScreen* Unknown334;
    /* 0x338 */ tBoardChoice Board; // descriptive name
    /* 0x33C */ int Outfit; // descriptive name
    /* 0x340 */ int Unknown340;
    cFE3DBoardObject(class cFE3DScreen* screen, char player);
    cFE3DBoardObject() {}
    int func_0017E920();
    void func_0017E928();
    void func_0017E938();
    void setOutfit(int value);
    void setBoard(int value);
    int getOutfit();
    int getBoard();
    void func_0017E960();
    void func_0017E970();
    int func_0017E978();
    void loadChoice();
    void loadRiderModel();
    virtual ~cFE3DBoardObject();
    void releaseRiderModel();
    int isRiderModelLoaded();
    int isClipFinished();
    void storeChoice();
    void updateBoardClip();
    void playStateClip();
    void playRandomStateClip();
    virtual void draw();
//@methods cFE3DBoardObject
};

// Descriptive names: the models of the menu's scene, by the numbers that showObject and hideObject take. Only those
// whose use shows what they are.
enum tMenuObject {
    kMenuObject_ButtonTriangle = 0x358,
    kMenuObject_ButtonX = 0x359,
    kMenuObject_ButtonCircle = 0x35A
};

// The memory card screen's overlay ("FEMCOverlay", vtable 0x2B0358; fe/fe3dmcoverlay).
class cFE3DMCOverlay : public cMCOverlayManager {
public:
    // Descriptive names.
    /* 0x174 */ struct tFE3DModule* Module;
    /* 0x178 */ class cFE3DScreen* Screen;
    /* 0x17C */ class cFont* Font; // the module's font
    /* 0x180 */ int IsClosed; // the player is done with it
    /* 0x184 */ int IsLoaded; // a replay is in memory
    /* 0x188 */ tBool ReadsHeader; // the next bytes are the replay's header, not a block
    /* 0x18C */ int SavedKeyRepeat; // the screen's, given back at the end
    /* 0x190 */ int FileType; // a tMCFileType
    /* 0x194 */ int TitleText; // a tTextId
    // The block read or written at a time.
    /* 0x198 */ int BlockChecksum; // its checksum
    /* 0x19C */ int BlockSize; // its size
    /* 0x1A0 */ char Block[0x3FF8];
    /* 0x4198 */ char* Destination; // where the next block goes
    /* 0x419C */ char Settings[0x126C]; // the settings as they are read
    /* 0x5408 */ int SettingsChecksum;
    /* 0x540C */ unsigned int SettingsMagic;

    cFE3DMCOverlay(struct tFE3DModule* module, class cFE3DScreen* screen, int mode, int saving);
    void process();

    virtual ~cFE3DMCOverlay();
    virtual void callbackWriteStart();
    virtual int callbackWriteUpdate(int);
    virtual void callbackWriteEnd();
    virtual void callbackWriteFailed();
    virtual void callbackLoadStart();
    virtual void callbackReadStart();
    virtual int callbackReadUpdate(int size);
    virtual int callbackReadEnd();
    virtual void callbackReadFailed();
    virtual void drawQuestion(const unsigned short* a, const unsigned short* b, const unsigned short* c, int d);
    virtual void drawMessage(const unsigned short* text);
    virtual void drawSaveScreen();
    virtual void drawSaving();
    virtual int getInput();
    virtual void drawCardWarning();
    virtual void onAccept();
    virtual void onCancel();
    virtual void onCursorMove();
    virtual void onDeviceMove();
    virtual void onCursorBlocked();
    virtual void func_001DC3E8();
    virtual void closeMessageBox();
    virtual void drawLoadScreen();
    virtual void drawLoading();
    virtual void UpdateLoadDone();
    void updateScreen();
    void draw(cFont* font);
//@methods cFE3DMCOverlay
};

// The base of the menu screens (vtable 0x2B0528, 20 slots, vtable pointer at 0x4, size 0xB50; constructor
// 0x16C3D0, which every screen's constructor calls). The argument it keeps at 0xB3C is the front-end
// module (the object 0x167648 makes screens for). Descriptive name, after the screens' allocation names.
class cFE3DScreen : public cFE3DListBase {
public:
    /* 0x008 */ float Unknown8;
    /* 0x00C */ float UnknownC;
    /* 0x010 */ int Unknown10;
    /* 0x014 */ int Unknown14;
    /* 0x018 */ unsigned short Unknown18[0x280]; // the message box's text: the message, and the choices at 0x200 and 0x240
    /* 0x518 */ int Unknown518;
    /* 0x51C */ const unsigned short* Unknown51C; // the text of the notice
    /* 0x520 */ int Unknown520[3][3];
    /* 0x544 */ int Unknown544;
    /* 0x548 */ char Unknown548[0x8];
    /* 0x550 */ cFE3DModelView Unknown550[2];
    /* 0xB10 */ int UnknownB10;
    /* 0xB14 */ int* UnknownB14[2]; // lists of object ids: groups ending in -1
    /* 0xB1C */ tBool UnknownB1C;
    /* 0xB20 */ int UnknownB20; // a bit for each of D_00280EC8's entries
    /* 0xB24 */ int UnknownB24; // frames since the last input
    /* 0xB28 */ const int* UnknownB28; // the help column beside the menu
    /* 0xB2C */ const int* UnknownB2C; // the help column under it
    /* 0xB30 */ tBool UnknownB30;
    /* 0xB34 */ int UnknownB34;
    /* 0xB38 */ int UnknownB38;
    /* 0xB3C */ struct tFE3DModule* UnknownB3C;
    /* 0xB40 */ char UnknownB40[0x8];
    /* 0xB48 */ float UnknownB48;
    /* 0xB4C */ char UnknownB4C[0x4];

    cFE3DScreen() {}
    cFE3DScreen(struct tFE3DModule* module);
    virtual ~cFE3DScreen();
    virtual int isSelectDisabled();
    virtual int isSecondPromptEnabled();
    virtual int getHelpChoice();
    virtual int isChoiceLocked();
    virtual int process();
    virtual void update(); // update
    virtual void draw(cFont* font); // draw
    virtual void func_0016DC58();
    virtual void deactivate();
    virtual void activate();
    virtual void animate();
    virtual void addScreenEntries();
    virtual int inputMenu(int buttons); // input
    virtual void onGainFocus();
    virtual void onLoseFocus();
    virtual int onInput(int arg);
    virtual int input(int arg);
    virtual int getEntryIndex(int value, int list);
    virtual void setCursorObject(int id, int list);
    void func_0016FD88();
    void remAllObjects();
    cFE3DObject* getCurrentObject();
    class cFE3DObject* getCursorObject(int index);
    int getInput(int index);
    void resetIdleFrames() { UnknownB24 = 0; }
    void addIdleFrames(int frames) { UnknownB24 += frames; }
    void setHelpLists(const int* beside, const int* under)
    {
        UnknownB28 = beside;
        UnknownB2C = under;
    }
    void holdPulseLow()
    {
        UnknownB30 = kTrue;
        UnknownB34 = 0;
    }
    void holdPulseHigh()
    {
        UnknownB30 = kTrue;
        UnknownB34 = 1;
    }
    int hasFocus();
    void clearFocus();
    float func_00170AA8();
    void setHelpHidden(int value);
    void addScreenObjects(int a, int b);
    void navigate(int buttons, int player, int c);
    void checkIdleTimeout(int frames);
    void setTweenClock(float now);
    int setKeyRepeat(int value);
    void openMessageBox(struct cFont* font, const unsigned short* a, const unsigned short* b, const unsigned short* c, int d);
    void closeMessageBox();
    cFE3DObject* findObject(int id);
    void hideNotice();
    int hasObject(int id);
    cFE3DLink* findObjectNode(int id);
    void addHiddenObject(int id, int value);
    void enableObject(int id);
    void disableObject(int id);
    void showObject(int id);
    void hideObject(int id);
    void undimObject(int id);
    void dimObject(int id);
    int isObjectShown(int id);
    int getEntry(int index, int list);
    int* getEntryGroup(int index, int list);
    int getCursorId(int index);
    void setObjectAlpha(int id, float value);
    void clearObjectColour(int id);
    void changeScreen(int screen, int value);
    void restartTween() { UnknownB48 = getTweenValue(); }
    void loseFocus();
    void gainFocus();
    void addObject(int id, int value);
    void setEntries(int* list, int a, int b);
    void sayEntry(int character);
    int getIconObject(int number, int bits);
    int countBits(int bits);
    void hideEntries(int list);
    void showEntries(int list);
    void showIcons();
    void hideIcons();
    void showNotice(int a, int value);
    void addLinkedObject(int id, int a, int b, int c, int d, int e, int f, int g, int h, int i, int j);
    void addCommonObjects(int type); // type is not read
    void selectEntry(int id, int list);
    void scaleObject(int id, float scale);
    void translateObject(int id, float a, float b, float c);
    void rotateObject(int id, const t4vect& axis, float angle);
    void rotateObjectAboutX(int id, float angle);
    void swingObject(int id, float from, float to);
    void moveObject(int id, const t4Vector& delta);
    void offsetObject(int id, const t4Vector& delta);
    void slideObject(int id, const float* offset, int in);
    void setObjectColour(int id, const tFE3DColour& colour);
    void addViewObject(int index, cFE3DObject* object);
    void renderObject(int id, const tLightMats* lights);
    void getObjectPosition2D(int id, int* x, int* y);
    void getObjectPosition(int id, int* x, int* y, int* z);
    void getObjectTranslation(int id, t4vect& out);
    void setObjectPosition2D(int id, int x, int y);
    void setObjectPosition(int id, int x, int y, int z);
    void func_0016E0B8(int id, const t4vect& v);
    void setObjectTranslation(int id, const t4vect& v);
    void resetObjectMatrix(int id);
    void setObjectIdentity(int id);
    void releasePulse()
    {
        if (UnknownB30) {
            float time = gApplication.Unknown6DC / 60.0f;
            UnknownB30 = kFalse;
            Unknown8 = time - Unknown0 - 0.25f;
        }
    }
    void showObjects(int* ids);
    void hideObjects(int* ids);
    int getLastEntry(int list);
    int* getEntryObjects(int id, int list);
    unsigned short* getUnquotedText(int id);
    void rotatePoint(float* x, float* y, float angle);
    void changeCursor(int id, int list);
    void unhighlightEntry(int value, int list);
    void highlightEntry(int value, int list);
    int filterButtons(int buttons, int held);
    void addPlayingObject(int id, int value);
    void addLoopingObject(int id, int value);
    int getSpeechList();
    void drawHelpColumn(const int* list, int x, int y, int width, int height, float scale, float lineHeight,
        int dim);
    void drawHelp();
    void renderInstanceAt(int id, const t4Vector& position);
    void readInput(int player);
};

// A menu item (vtable 0x2B1028, 6 slots, vtable pointer at 0x24, size 0x28; constructor 0x177810). The
// items with a value add members from 0x28 and are 0x38 bytes. Descriptive name.
class cFE3DWidget {
public:
    /* 0x00 */ const char* Unknown0; // the label
    /* 0x04 */ const unsigned short* WideLabel; // drawn when Label is 0
    /* 0x08 */ tBool Unknown8; // whether it can be selected
    /* 0x0C */ tBool UnknownC; // whether it is selected
    /* 0x10 */ tBool Unknown10;
    /* 0x14 */ cFont* Font; // of the shadowed texts
    /* 0x18 */ tBool Unknown18;
    /* 0x1C */ tBool Unknown1C;
    /* 0x20 */ cFE3DWidget* Unknown20; // the next item

    cFE3DWidget() {}
    cFE3DWidget(const char* label);
    cFE3DWidget(const unsigned short* label);
    virtual ~cFE3DWidget();
    virtual void input(int buttons); // input
    virtual void draw(cFont* font, int x, int y, float scale); // draw
    virtual void restore();            // update
    virtual void init();
    virtual void purge();
    static void drawSelectionBar(int x, int y, int width, int height); // no this: x is in a0
    void func_00177698(int value);
    cFont* getFont();
    void setFont(cFont* font);
    int getHighlightStyle();
    void setHighlightStyle(int value);
    int isSelected();
    int isSelectable();
    void enableSelect();
    void disableSelect();
    void setLabelId(const unsigned short* label);
    void setLabel(const char* value);
    void setAlign(int value);
    void selectItem(int index);
    void drawText(cFont* font, float scale, int x, int y, const char* text, int align);
    void drawText(cFont* font, float scale, int x, int y, const tARGB& colour, const char* text, int align);
    void drawWideText(cFont* font, float scale, int x, int y, const unsigned short* text, int align);
    void drawWideText(cFont* font, float scale, int x, int y, const tARGB& colour, const unsigned short* text,
        int align);
//@methods cFE3DWidget
};

// The other kinds of menu item: names describe what the members show (vtables 0x2B0F10, 0x2B0F48, 0x2B0F80,
// 0x2B0FB8 and 0x2B0FF0).
// (also a cFE3DListBase at 0x28: its secondary vtable is D_002B0F00)
class cFE3DListWidget : public cFE3DWidget, public cFE3DListBase {
public:
    /* 0x30 */ int Unknown30; // the number of line breaks in the text
    /* 0x34 */ int Unknown34;
    /* 0x38 */ const char* Unknown38; // the text shown
    /* 0x3C */ float Unknown3C;
    /* 0x40 */ float Unknown40;
    cFE3DListWidget() {}
    cFE3DListWidget(const char* label, const char* text, float a, float b);
    void countLines();
    virtual ~cFE3DListWidget();
    virtual void input(int buttons);
    virtual void draw(cFont* font, int x, int y, float scale);
//@methods cFE3DListWidget
};
class cFE3DNumberWidget : public cFE3DWidget {
public:
    /* 0x28 */ int Unknown28; // the number at the start
    /* 0x2C */ int* Unknown2C;
    /* 0x30 */ int Unknown30; // how many numbers there are
    /* 0x34 */ const char* const* Names; // by number; 0 leaves the number out
    virtual void restore();
    virtual void input(int buttons);
    virtual void draw(cFont* font, int x, int y, float scale);
    cFE3DNumberWidget(const char* label, int* value, int count, const char* const* names);
    void setCount(int value);
    int getValue();
    void setValue(int value);
//@methods cFE3DNumberWidget
};
class cFE3DSliderWidget : public cFE3DWidget {
public:
    /* 0x28 */ float InitialValue;
    /* 0x2C */ float* Value;
    /* 0x30 */ float* Base; // drawn under Value, 0 for none
    /* 0x34 */ int Unknown34;
    /* 0x38 */ int Unknown38;
    /* 0x3C */ float Unknown3C;
    /* 0x40 */ float Unknown40;
    /* 0x44 */ float Unknown44;
    /* 0x48 */ tFE3DColour Unknown48[4];
    /* 0x88 */ int Unknown88;
    cFE3DSliderWidget(const char* label, float* value, int a, int b, int c);

    virtual ~cFE3DSliderWidget();
    virtual void input(int buttons);
    virtual void draw(cFont* font, int x, int y, float scale);
    virtual void restore();
    void setColours(const tFE3DColour* a, const tFE3DColour* b, const tFE3DColour* c, const tFE3DColour* d);
    virtual void init();
    virtual void purge();
    float getValue();
    void setSegmentWidth(float value);
    void setBase(float* base);
    void setMaximum(float value);
    void setFullScale(float value);
//@methods cFE3DSliderWidget
};
class cFE3DTextWidget : public cFE3DWidget {
public:
    /* 0x28 */ cFont* ExtentFont; // the font the text's offset is measured with, 0 for the drawing one
    /* 0x2C */ cFont* ValueFont; // the font of the texts, 0 for the drawing one
    /* 0x30 */ const char* Text;
    /* 0x34 */ const unsigned short* WideText;
    void setValueFont(cFont* font);
    void setExtentFont(cFont* font);
    void setWideText(const unsigned short* text);
    void setText(const char* text);
    cFE3DTextWidget() {}
    cFE3DTextWidget(const char* label, const unsigned short* wideText);
    virtual void draw(cFont* font, int x, int y, float scale);
    cFE3DTextWidget(const char* label, const char* text);
    cFE3DTextWidget(const char* label, const char* text, cFont* valueFont);
    cFE3DTextWidget(const char* label, const char* text, class cFE3DScreen* screen);
//@methods cFE3DTextWidget
};
class cFE3DToggleWidget : public cFE3DWidget {
public:
    /* 0x28 */ int Unknown28; // the value at the start
    /* 0x2C */ int* Unknown2C;
    /* 0x30 */ const char* OnLabel;
    /* 0x34 */ const char* OffLabel;
    virtual void input(int buttons);
    virtual void draw(cFont* font, int x, int y, float scale);
    virtual void restore();
    cFE3DToggleWidget(const char* label, int* value, const char* onLabel, const char* offLabel);
    int getValue();
    void setValue(int value);
//@methods cFE3DToggleWidget
};

// The screen with the rider beside the menu ("RANKING", vtable 0x2B15B0, 23 slots): the base of the character
// select, character customise and flipbook screens. Descriptive name.
class cFE3DRiderScreen : public cFE3DScreen {
public:
    /* 0xB50 */ tBool UnknownB50; // whether the ranking is hidden
    /* 0xB54 */ cFE3DTextWidget UnknownB54;
    /* 0xB8C */ int UnknownB8C;
    /* 0xB90 */ cFE3DBoardObject* UnknownB90;
    cFE3DRiderScreen() {}
    cFE3DRiderScreen(struct tFE3DModule* module);
    void updateRanking();
    virtual ~cFE3DRiderScreen();
    virtual void drawRider(cBoarder* rider, int shadow, int board);
    virtual void drawPreview(cBoarder* rider, int shadow);
    virtual void addRankingObjects();
    int isRankingHidden();
    cFE3DBoardObject* getBoardObject();
    virtual void draw(cFont* font);
//@methods cFE3DRiderScreen
};


// "FE3DStartScreen" (vtable 0x2B1080, size 0xB60; constructor 0x177940).
class cFE3DStartScreen : public cFE3DScreen {
public:
    /* 0xB50 */ cFE3DMCOverlay* UnknownB50;
    cFE3DStartScreen(struct tFE3DModule* module);
    virtual int process();
    virtual ~cFE3DStartScreen();
    virtual void draw(cFont* font);
    virtual void addScreenEntries();
    virtual void animate();
    virtual void update();
//@methods cFE3DStartScreen
};

// "FE3DModeScreen" (vtable 0x2B0980, size 0xB60; constructor 0x1720C0).
class cFE3DModeScreen : public cFE3DScreen {
public:
    virtual int process();
    /* 0xB50 */ tFE3DModule* UnknownB50;
    virtual void addScreenEntries();
    virtual void deactivate();
    cFE3DModeScreen(struct tFE3DModule* module);
    virtual ~cFE3DModeScreen();
//@methods cFE3DModeScreen
};

// "FE3DOptionScreen" (vtable 0x2B0D08, size 0xB70; constructor 0x172380).
class cFE3DOptionScreen : public cFE3DScreen {
public:
    virtual int process();
    virtual int getHelpChoice();
    int getPopupChoice();
    virtual void update();
    virtual void draw(cFont* font);
    virtual void addScreenEntries();
    void openOptionPopup();
    void showMenuCursor();
    /* 0xB50 */ struct tFE3DModule* UnknownB50;
    /* 0xB54 */ int UnknownB54;
    /* 0xB58 */ tBool UnknownB58;
    /* 0xB5C */ int UnknownB5C;
    /* 0xB60 */ cFE3DPopup* UnknownB60; // the popup that is open
    /* 0xB64 */ char UnknownB64[0xC];

    cFE3DOptionScreen(struct tFE3DModule* module);
    virtual ~cFE3DOptionScreen();
    virtual int isSelectDisabled();
    virtual void deactivate();
//@methods cFE3DOptionScreen
};

// "cFE3DTrackSelectScreen" (vtable 0x2B1218, size 0xB90; constructor 0x177E90).
class cFE3DTrackSelectScreen : public cFE3DScreen {
public:
    /* 0xB50 */ tFE3DModule* UnknownB50;
    /* 0xB54 */ int UnknownB54; // set once the choice is made
    /* 0xB58 */ int UnknownB58; // the menu level before
    /* 0xB5C */ int UnknownB5C;
    /* 0xB60 */ int UnknownB60; // the rank objects are moved
    /* 0xB64 */ int UnknownB64;
    /* 0xB68 */ int UnknownB68; // the cursor in the list
    /* 0xB6C */ int UnknownB6C; // its length
    /* 0xB70 */ int* UnknownB70; // the list
    /* 0xB74 */ int UnknownB74; // where the list is drawn
    /* 0xB78 */ cFE3DWidget* UnknownB78[4];
    cFE3DTrackSelectScreen(struct tFE3DModule* module);
    virtual int getHelpChoice();
    virtual void deactivate();
    virtual void addScreenEntries();
    virtual int process();
    virtual void draw(cFont* font);
    void updateCourseMarks();
    void fillList();
    void updateModeItems();
    int inputChoice(int buttons);
    int inputList(int buttons);
    virtual ~cFE3DTrackSelectScreen();
    void moveRankObjects();
    virtual int isChoiceLocked();
    virtual void animate();
//@methods cFE3DTrackSelectScreen
};

// "FE3DCharSelScreen" (vtable 0x2B08B0, size 0xBB0; constructor 0x171540).
class cFE3DCharSelScreen : public cFE3DRiderScreen {
public:
    /* 0xBA0 */ int UnknownBA0;
    /* 0xBA4 */ cFE3DPopup* UnknownBA4;
    /* 0xBA8 */ int UnknownBA8;
    /* 0xBAC */ int UnknownBAC;

    cFE3DCharSelScreen(struct tFE3DModule* module);
    virtual int process();
    virtual void addScreenEntries();
    virtual void animate();
    virtual void update();
    virtual void draw(cFont* font);
    int getRiderForObject(int id);
    void setPlayerRider(int player, cFE3DBoardObject* board);
    virtual int isChoiceLocked();
    virtual ~cFE3DCharSelScreen();
    virtual int isSecondPromptEnabled();
//@methods cFE3DCharSelScreen
};

// "FE3DCharCustScreen" (vtable 0x2B14B8, size 0xC10; constructor 0x17C8E0).
class cFE3DCharCustScreen : public cFE3DRiderScreen {
public:
    /* 0xBA0 */ int UnknownBA0; // the player
    /* 0xBA4 */ int UnknownBA4;
    /* 0xBA8 */ int UnknownBA8;
    /* 0xBAC */ int UnknownBAC;
    /* 0xBB0 */ tBool UnknownBB0;
    /* 0xBB4 */ int UnknownBB4; // frame numbers, 0x18 after the current one
    /* 0xBB8 */ int UnknownBB8;
    /* 0xBBC */ int UnknownBBC;
    /* 0xBC0 */ tBool UnknownBC0;
    /* 0xBC4 */ tBool UnknownBC4;
    /* 0xBC8 */ cFE3DPopup* UnknownBC8;
    /* 0xBCC */ cFE3DMCOverlay* UnknownBCC;
    /* 0xBD0 */ int UnknownBD0;
    /* 0xBD4 */ cFE3DTextWidget UnknownBD4;

    virtual int isSecondPromptEnabled();
    virtual int getHelpChoice();
    virtual void addScreenEntries();
    virtual int isChoiceLocked();
    virtual void draw(cFont* font);
    virtual void update();
    cFE3DCharCustScreen(struct tFE3DModule* module, int player);
    virtual int process();
    virtual int onInput(int arg);
    virtual ~cFE3DCharCustScreen();
    void drawWrappedText(const char* text, float x, float y, float width, float height, int right, int until);
    void flashLeftArrow();
    void flashRightArrow();
    void openItemPopup();
    virtual void drawPreview(cBoarder* rider, int shadow);
//@methods cFE3DCharCustScreen
};

// A player's tricks as bits, 31 to a word (descriptive names).
struct tFE3DTrickBits {
    char Unknown0[4];
    int Unknown4[2];
    int UnknownC[2];
    int isNew(int trick) const
    {
        int high = trick >= 31;
        int bit = high ? trick - 30 : trick;
        return Unknown4[high] >> bit & 1;
    }
    int isDone(int trick) const
    {
        int high = trick >= 31;
        int bit = high ? trick - 30 : trick;
        return UnknownC[high] >> bit & 1;
    }
};

// "FE3DCharFlipbookScreen" (vtable 0x2B2D38, size 0xCA0; constructor 0x17EC88).
class cFE3DCharFlipbookScreen : public cFE3DRiderScreen {
public:
    /* 0xBA0 */ int UnknownBA0;
    /* 0xBA4 */ int UnknownBA4;
    /* 0xBA8 */ int UnknownBA8;
    /* 0xBAC */ int UnknownBAC; // the first trick shown
    /* 0xBB0 */ int UnknownBB0;
    /* 0xBB4 */ int UnknownBB4; // how many tricks are completed
    /* 0xBB8 */ int PageOfTrick[50]; // descriptive name: which of the ten page textures each trick uses
    /* 0xC80 */ struct tFE3DTrickBits* UnknownC80;
    /* 0xC84 */ struct SHAPE* UnknownC84;
    /* 0xC88 */ int UnknownC88;
    /* 0xC8C */ int UnknownC8C;
    /* 0xC90 */ int UnknownC90; // a file being read
    /* 0xC94 */ int UnknownC94; // nonzero while it is
    /* 0xC98 */ float UnknownC98;
    /* 0xC9C */ char UnknownC9C[0x4];

    // Whether a trick has been completed, and whether that is new (descriptive names).
    int isTrickDone(int trick) const
    {
        int high = trick >= 31;
        int bit = high ? trick - 30 : trick;
        return UnknownC80->UnknownC[high] >> bit & 1;
    }
    int isTrickNew(int trick) const
    {
        int high = trick >= 31;
        int bit = high ? trick - 30 : trick;
        return UnknownC80->Unknown4[high] >> bit & 1;
    }

    cFE3DCharFlipbookScreen(struct tFE3DModule* module, int player);
    virtual int process();
    virtual void draw(cFont* font);
    virtual int onInput(int arg);
    virtual ~cFE3DCharFlipbookScreen();
    virtual void addScreenEntries();
    void loadPageTextures();
    void updateTrickMarks();
    void greyUntriedTricks();
    void updatePageArrows();
    virtual int getHelpChoice();
    virtual int isChoiceLocked();
    virtual void update();
    virtual void drawPreview(cBoarder* rider, int shadow);
//@methods cFE3DCharFlipbookScreen
};

// "FE3DLoadScreen" (vtable 0x2B16D8, size 0xB50; constructor 0x17EA00).
class cFE3DLoadScreen : public cFE3DScreen {
public:
    virtual void draw(cFont* font);
    virtual void addScreenEntries();
    virtual int process();
    virtual void update();
    cFE3DLoadScreen(struct tFE3DModule* module);
    virtual ~cFE3DLoadScreen();
//@methods cFE3DLoadScreen
};

// The player screen (vtable D_002B2E08; constructor 0x180DF0, fe/fe3dplayerscreen). Its name is one of the
// allocation names, FE3DPlayerScreen.
class cFE3DPlayerScreen : public cFE3DScreen {
public:
    /* 0xB50 */ tFE3DModule* UnknownB50;

    virtual int process();
    virtual void deactivate() {}
    virtual void addScreenEntries();
    cFE3DPlayerScreen(struct tFE3DModule* module);
    virtual ~cFE3DPlayerScreen();
//@methods cFE3DPlayerScreen
};

// A popup of menu items (vtable 0x2B0EC8, 6 slots, vtable pointer at 0x40; constructor 0x177108).
// Descriptive name.
class cFE3DPopup {
public:
    /* 0x00 */ int Unknown0; // the number of items
    /* 0x04 */ tBool Unknown4;
    /* 0x08 */ tBool Unknown8;
    /* 0x0C */ cFE3DWidget* UnknownC; // the first item
    /* 0x10 */ class cFE3DScreen* Unknown10; // the screen it is on
    /* 0x14 */ cFont* Font;
    /* 0x18 */ const char* Title; // set, not read by anything written
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ float Unknown20;
    /* 0x24 */ int Unknown24;
    /* 0x28 */ int Unknown28;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ int Unknown30; // the box: left
    /* 0x34 */ int Unknown34; // top
    /* 0x38 */ int BoxWidth;
    /* 0x3C */ int Unknown3C; // height

    cFE3DPopup() {}
    cFE3DPopup(class cFE3DScreen* screen, const char* title);
    virtual ~cFE3DPopup();
    virtual int input(int buttons); // input
    virtual void update();            // update
    virtual void draw(cFont* font);     // draw
    virtual void open();
    virtual int getSelectedItem();             // the selected item's number
    void setFont(cFont* font);
    void setItemX(int value);
    void setItemY(int value);
    void setItemSpacing(int value);
    void setBox(int a, int b, int c, int d);
    void func_00177050();
    void func_00177058();
    void addItem(cFE3DWidget* item);
    void countLines();
//@methods cFE3DPopup
};

// The options screen's popups (their allocation names, 0x172550; the save popup's name is descriptive).
class cFE3DAudioPopup : public cFE3DPopup {
public:
    /* 0x044 */ cFE3DToggleWidget Unknown44;
    /* 0x07C */ cFE3DSliderWidget Unknown7C;
    /* 0x108 */ cFE3DSliderWidget Unknown108;
    /* 0x194 */ cFE3DSliderWidget Unknown194;
    /* 0x220 */ cFE3DSliderWidget Unknown220;
    /* 0x2AC */ cFE3DNumberWidget Unknown2AC;
    cFE3DAudioPopup(class cFE3DScreen* screen, const char* title);
    virtual ~cFE3DAudioPopup();
    virtual void update();
    virtual void draw(cFont* font);
//@methods cFE3DAudioPopup
    virtual int input(int buttons);
};
class cFE3DControllerPopup : public cFE3DPopup {
public:
    /* 0x044 */ cFE3DToggleWidget Unknown44;
    /* 0x07C */ cFE3DToggleWidget Unknown7C;
    /* 0x0B4 */ cFE3DNumberWidget UnknownB4;
    /* 0x0EC */ cFE3DNumberWidget UnknownEC;
    cFE3DControllerPopup(class cFE3DScreen* screen, const char* title);
    virtual void update();
    virtual int input(int buttons);
    virtual void draw(cFont* font);
    virtual void open();
//@methods cFE3DControllerPopup
    virtual ~cFE3DControllerPopup();
};
class cFE3DGamePopup : public cFE3DPopup {
public:
    /* 0x044 */ cFE3DToggleWidget Unknown44;
    /* 0x07C */ cFE3DToggleWidget Unknown7C;
    /* 0x0B4 */ cFE3DToggleWidget UnknownB4;
    /* 0x0EC */ cFE3DToggleWidget UnknownEC;
    /* 0x124 */ cFE3DToggleWidget Unknown124;
    /* 0x15C */ cFE3DNumberWidget Unknown15C;
    /* 0x194 */ cFE3DSliderWidget Unknown194;
    cFE3DGamePopup(class cFE3DScreen* screen, const char* title);
    virtual ~cFE3DGamePopup();
    virtual void update();
    virtual void draw(cFont* font);
    virtual int input(int buttons);
//@methods cFE3DGamePopup
};
class cFE3DCreditsPopup : public cFE3DPopup {
public:
    /* 0x044 */ cFE3DListWidget Unknown44;
    cFE3DCreditsPopup(class cFE3DScreen* screen, const char* title, float a, float b);
    virtual int input(int buttons);
    virtual void update();
    virtual void draw(cFont* font);
    virtual void open();
//@methods cFE3DCreditsPopup
    virtual ~cFE3DCreditsPopup();
};
// Popups whose real names aren't known.
class cFE3DPopup17A710 : public cFE3DPopup {
public:
    cFE3DPopup17A710(struct tFE3DModule* module, class cFE3DScreen* screen, int a, int b, int c, int d, int e);
    /* 0x44 */ float Unknown44[4]; // the four stats shown
    /* 0x54 */ float Unknown54[4];
    /* 0x64 */ float Unknown64;
    /* 0x68 */ cFE3DWidget* Unknown68[4];
    /* 0x78 */ cFE3DSliderWidget* Unknown78;
    /* 0x7C */ tFE3DModule* Unknown7C;
    /* 0x80 */ int Unknown80;
    /* 0x84 */ int Unknown84; // where the slider is drawn
    /* 0x88 */ int Unknown88;
    virtual ~cFE3DPopup17A710();
    virtual void draw(cFont* font);
    void refreshPoints();
//@methods cFE3DPopup17A710
};
// The rider's details and the other popup of the character screen (named after their constructors).
class cFE3DPopup17E728 : public cFE3DPopup {
public:
    /* 0x44 */ struct tFE3DModule* Unknown44;
    /* 0x48 */ cFE3DTextWidget Unknown48;
    /* 0x80 */ cFE3DTextWidget Unknown80;
    /* 0xB8 */ cFE3DTextWidget UnknownB8;
    /* 0xF0 */ cFE3DTextWidget UnknownF0;
    cFE3DPopup17E728(struct tFE3DModule* module, class cFE3DScreen* screen);
    virtual ~cFE3DPopup17E728();
    void fillDetails();
//@methods cFE3DPopup17E728
};
class cFE3DPopup17E6A8 : public cFE3DPopup {
public:
    /* 0x044 */ struct tFE3DModule* Unknown44;
    /* 0x048 */ cFE3DTextWidget Unknown48;
    /* 0x080 */ cFE3DTextWidget Unknown80;
    /* 0x0B8 */ cFE3DTextWidget UnknownB8;
    /* 0x0F0 */ cFE3DTextWidget UnknownF0;
    /* 0x128 */ cFE3DTextWidget Unknown128;
    /* 0x160 */ char Unknown160[0x14];
    cFE3DPopup17E6A8(struct tFE3DModule* module, class cFE3DScreen* screen);
    virtual ~cFE3DPopup17E6A8();
    void fillDetails();
//@methods cFE3DPopup17E6A8
};
class cFE3DSavePopup : public cFE3DPopup {
public:
    /* 0x44 */ struct tFE3DModule* Unknown44;
    /* 0x48 */ int* Unknown48; // set to 1 when something has been loaded
    /* 0x4C */ cFE3DTextWidget Unknown4C;
    /* 0x84 */ cFE3DTextWidget Unknown84;
    /* 0xBC */ cFE3DTextWidget UnknownBC;
    /* 0xF4 */ class cFE3DMCOverlay* UnknownF4; // the memory card screen while one is open

    cFE3DSavePopup(struct tFE3DModule* module, class cFE3DScreen* screen, const char* title, int* loaded);
    virtual int input(int buttons);
    virtual void update();
    virtual void draw(cFont* font);
    virtual int getSelectedItem();
    virtual ~cFE3DSavePopup();
//@methods cFE3DSavePopup
};

inline cFE3DWidget::cFE3DWidget(const char* label)
{
    // Font is cleared as a truth value: as a pointer GCC 2.9 schedules the stores otherwise.
    Unknown0 = label;
    WideLabel = 0;
    Unknown8 = kTrue;
    UnknownC = kFalse;
    Unknown10 = kTrue;
    *reinterpret_cast<tBool*>(&Font) = kFalse;
    Unknown18 = kTrue;
    Unknown1C = kTrue;
    Unknown20 = 0;
    init();
}
inline cFE3DTextWidget::cFE3DTextWidget(const char* label, const char* text)
    : cFE3DWidget(label)
{
    ExtentFont = 0;
    ValueFont = 0;
    Text = text;
    WideText = 0;
}
inline cFE3DTextWidget::cFE3DTextWidget(const char* label, const char* text, cFont* valueFont)
    : cFE3DWidget(label)
{
    Text = text;
    ExtentFont = 0;
    ValueFont = valueFont;
    WideText = 0;
}
inline cFE3DPopup::cFE3DPopup(class cFE3DScreen* screen, const char* title)
{
    Unknown0 = 0;
    Unknown4 = kFalse;
    Unknown8 = kTrue;
    Unknown10 = screen;
    UnknownC = 0;
    Font = 0;
    Unknown1C = 0;
    Title = title;
    Unknown2C = 15;
    Unknown20 = 0.0f;
    Unknown24 = 0;
    Unknown28 = 0;
    BoxWidth = 0;
}

#endif /* FE_FE3DSCREEN_H */
