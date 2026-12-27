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

#include "main/gametable.h"
#include "bx/appman.h"
#include "math/vector.h"
#include "object/instanceid.h"
#include "main/memcard.h"
#include "render/graphicsman.h" // tDrawMatrix
#include "animation/riderload.h" // tBoarderLoadFlags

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
    tFE3DColour& blend(float t, const tFE3DColour& from, const tFE3DColour& to);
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
    /* 0x00 */ float StartTime; // a screen keeps its start time here
    cFE3DListBase() {}
    cFE3DListBase(float time) : StartTime(time) {}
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
    /* 0x08 */ int IsEmpty;  // set while the list is empty
    /* 0x0C */ cFE3DObject* Owner; // the object a list is in, 0 until it gets a node
    /* 0x10 */ cFE3DLink* Current;
    /* 0x14 */ cFE3DLink* Selected[3];
    // Not a constructor: retail calls it in the middle of the constructors' bodies.
    cFE3DList* init();
    ~cFE3DList();
    int func_00169738(); // always 0; nothing calls it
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

// Descriptive names: the layers that the front end draws in, from the back to the front.
enum tFEDrawLayer {
    kFELayer_Scene = 8,
    kFELayer_Icons = 0xA, // what belongs to the entry under the cursor
    kFELayer_Entries = 0xB,
    kFELayer_Text = 0xC,
    kFELayer_HelpPanel = 0xE, // behind the help under the menu
    kFELayer_Help = 0xF, // it and the legend of the buttons
    kFELayer_MessageShade = 0x10, // darkens all behind a message
    kFELayer_MessageBox = 0x11,
    kFELayer_MessageText = 0x12,
    kFELayer_Fade = 0x13 // the change of screens, and a notice's text
};

// Descriptive names, all below: cFE3DObject::Flags.
enum tObjectFlags {
    kObject_Shown = 0x1,
    // 2 and 4: nothing tests them
    kObject_Dimmed = 0x8, // drawn at a third, as what is locked is
    kObject_Disabled = 0x10 // the cursor passes over it
};

// cFE3DObject::PlayFlags: how its animation plays. The looping kinds have their direction too.
enum tPlayFlags {
    kPlay_Stopped = 0x1,
    kPlay_Paused = 0x2,
    kPlay_Forward = 0x4,
    kPlay_Backward = 0x8,
    kPlay_LoopForward = 0x10,
    kPlay_LoopBackward = 0x20,
    kPlay_PingPong = 0x40
};

// The same as queueAnim takes it.
enum tQueueAnim {
    kQueueAnim_Stopped = 0,
    kQueueAnim_Forward = 1,
    kQueueAnim_Backward = 2,
    kQueueAnim_LoopForward = 3,
    kQueueAnim_LoopBackward = 4,
    kQueueAnim_PingPongForward = 5,
    kQueueAnim_PingPongBackward = 6
};

// A 3D thing a screen shows (vtable 0x2B02F0, 10 slots, vtable pointer at 0x284, size 0x290; constructor
// 0x168A98). Descriptive name.
class cFE3DObject {
public:
    // Three callbacks, each a value and a function (set together, called when both are set).
    struct tCallback;
    typedef void (*tCallbackFunc)(cFE3DObject* object, tCallback* callback);
    struct tCallback {
        int Target; // what it is for, the screen itself for the objects of a screen
        tCallbackFunc Func;
        void call(cFE3DObject* object) // descriptive name
        {
            if (Target && Func) {
                Func(object, this);
            }
        }
    };
    /* 0x000 */ tCallback GainFocusCallback;
    /* 0x008 */ tCallback LoseFocusCallback;
    /* 0x010 */ tCallback ThirdCallback; // set and called by functions that nothing uses
    /* 0x018 */ int Focused; // descriptive name
    /* 0x020 */ t4Vector BoundsMax; // the box around it
    /* 0x030 */ t4Vector BoundsMin;
    /* 0x040 */ int Unknown40; // set and cleared; nothing reads it
    /* 0x044 */ int DrawEnabled; // nonzero while it is to be drawn
    /* 0x048 */ int Id; // descriptive name
    /* 0x04C */ tInstanceRecord* Instance; // the world instance it was made from (its matrix is where it starts)
    /* 0x050 */ tDrawMatrix Matrix;  // its matrix
    /* 0x090 */ float OffsetX; // added to the posed matrix's place
    /* 0x094 */ float OffsetY;
    /* 0x098 */ int Flags; // of tObjectFlags (descriptive name)
    /* 0x09C */ float Alpha; // descriptive name
    /* 0x0A0 */ tFE3DColour Colour; // times 128; used when HasColour is set
    /* 0x0B0 */ int HasColour;
    /* 0x0B4 */ float AnimFrame; // the frame it was last moved on in
    /* 0x0B8 */ float AnimSpeed; // set, but updateAnims moves all by the same step
    // Set together by setNeighbours (and by the screens' addLinkedObject).
    /* 0x0BC */ int HasNeighbours;
    /* 0x0C0 */ int UnknownC0; // nothing uses it
    /* 0x0C4 */ int Left;
    /* 0x0C8 */ int Right;
    /* 0x0CC */ int Up;
    /* 0x0D0 */ int Down;
    /* 0x0D4 */ int UnknownD4; // these six: set with the neighbours, nothing reads them
    /* 0x0D8 */ int UnknownD8;
    /* 0x0DC */ int UnknownDC;
    /* 0x0E0 */ int UnknownE0;
    /* 0x0E4 */ int UnknownE4;
    /* 0x0E8 */ int UnknownE8;
    /* 0x0EC */ int UnknownEC; // cleared, never read
    /* 0x0F0 */ float ScaleX;
    /* 0x0F4 */ float ScaleY;
    /* 0x0F8 */ float ScaleZ;
    /* 0x0FC */ char ViewAngles[0xC]; // a t3Vector: for the node the camera is on, the angles it was drawn with
    /* 0x108 */ int Unknown108; // these three: set together, nothing reads them
    /* 0x10C */ int Unknown10C;
    /* 0x110 */ float Unknown110;
    /* 0x114 */ cFE3DList* List; // the list it was added to
    /* 0x118 */ cFE3DList Children; // the nodes added by addInstance
    /* 0x138 */ char Unknown138[0x4]; // nothing uses it, here and at 0x148
    /* 0x13C */ int SelectFlags; // 1 while a cursor is on it (descriptive name)
    /* 0x140 */ int PlayFlags; // of tPlayFlags (descriptive name)
    /* 0x144 */ float AnimTime; // descriptive name
    /* 0x148 */ char Unknown148[0x4];
    /* 0x14C */ float AnimStart; // descriptive name
    /* 0x150 */ float AnimEnd; // descriptive name
    /* 0x154 */ int NumQueued; // descriptive name
    /* 0x158 */ struct tEntry { int Id; int PlayFlags; int Speed; } AnimQueue[20];
    /* 0x248 */ int MaxSwapInstances;
    /* 0x24C */ int NumSwapInstances;
    /* 0x250 */ tInstanceId SwapInstances[10]; // drawn by turns, one a frame, in place of its own
    /* 0x278 */ int SwapIndex;
    /* 0x27C */ int AcceptsAnims; // always
    /* 0x280 */ int StartedQueued;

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
    virtual void func_0016A968(); // empty in every class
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
    void func_0016A8E8(int value, int value2, float time); // sets Unknown108 to Unknown110
    void setScale(float scale);
    void enableDraw();
    void disableDraw();
    int isDrawEnabled();
    void func_0016A970(); // these three set, clear and get Unknown40; nothing calls them
    void func_0016A980();
    int func_0016A988();
    void setBoundsMin(const t4vect& value);
    void setBoundsMax(const t4vect& value);
    void getBoundsMin(t4vect& value);
    void getBoundsMax(t4vect& value);
    int hasFocus();
    void clearFocus();
    void setThirdCallback(int value, tCallbackFunc func);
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
    void callThirdCallback();
    void callLoseFocusCallback();
    void callGainFocusCallback();
    int queueAnim(int id, int speed, int type);
//@methods cFE3DObject
};

// The model view a screen holds two of (vtable 0x2B0290, size 0x2E0; constructor 0x16A198): a cFE3DObject
// with a list of up to sixteen entries. Descriptive name.
class cFE3DModelView : public cFE3DObject {
public:
    /* 0x290 */ cFE3DObject* Entries[16];
    /* 0x2D0 */ int NumEntries; // the number of entries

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

// The rider and his board that the character screens show (vtable 0x2B1670, a cFE3DObject). Descriptive name.
class cFE3DBoardObject : public cFE3DObject {
public:
    /* 0x290 */ int ClipState; // which of three clips
    /* 0x294 */ tBoarderLoadFlags PartFlags; // what the next load reads
    /* 0x298 */ char Player; // the player
    // Descriptive names, to 0x340.
    /* 0x29C */ int Rider; // the rider shown, a tGameRider; -1 before
    /* 0x2A0 */ int LoadSlot; // the slot of the module's rider loader while the model is read, else -1
    /* 0x2B0 */ t4Vector RiderPlace; // where the rider should be
    /* 0x2C0 */ int IsLockedPass; // draw's second pass, which shows only what is locked, see-through
    /* 0x2C4 */ float RiderAngle; // the turn it should have
    /* 0x2C8 */ tBool Unknown2C8; // set by the custom screen, never read
    /* 0x2D0 */ t4Vector BoardPlace; // the same for the board
    /* 0x2E0 */ float BoardAngle;
    /* 0x2E4 */ int RiderTurn; // which way the player turns it, 0 for not
    /* 0x2E8 */ int RiderTurnFrame; // the frame the turn started
    /* 0x2EC */ float RiderTurnStart; // its angle then
    /* 0x2F0 */ tBoardTurn BoardTurn;
    /* 0x2F4 */ tBool BoardKeepsTurning; // turns with no button held
    /* 0x2F8 */ int BoardTurnFrame;
    /* 0x2FC */ float BoardTurnStart;
    /* 0x300 */ t4Vector RiderPlaceNow; // where it is: a twentieth of the way each frame
    /* 0x310 */ float RiderAngleNow;
    /* 0x320 */ t4Vector BoardPlaceNow;
    /* 0x330 */ float BoardAngleNow;
    /* 0x334 */ class cFE3DScreen* Screen;
    /* 0x338 */ tBoardChoice Board; // descriptive name
    /* 0x33C */ int Outfit; // descriptive name
    /* 0x340 */ int KeepsModel; // only the textures change: the next load keeps the model
    cFE3DBoardObject(class cFE3DScreen* screen, char player);
    cFE3DBoardObject() {}
    int keepsModel();
    void keepModel();
    void dontKeepModel();
    void setOutfit(int value);
    void setBoard(int value);
    int getOutfit();
    int getBoard();
    void func_0017E960(); // these three set, clear and get Unknown2C8
    void func_0017E970();
    int func_0017E978();
    void loadChoice();
    void loadRiderModel();
    virtual ~cFE3DBoardObject();
    void releaseRiderModel();
    int isRiderModelLoaded();
    int isClipFinished();
    void storeChoice();
    void updateRider();
    void playStateClip();
    void playRandomStateClip();
    virtual void draw();
//@methods cFE3DBoardObject
};

// Descriptive names: the models of the menu's scene, by the numbers that showObject and hideObject take. Only those
// whose use shows what they are; the high byte of a number is the copy.
enum tMenuObject {
    kMenuObject_None = -1, // ends a list, or stands for the last object looked for
    kMenuObject_Option_MemoryCard = 0x100,
    kMenuObject_TwoPlayers = 0x12E,
    kMenuObject_OnePlayer = 0x12F,
    kMenuObject_PlayerBackdrop = 0x12B, // behind those two
    kMenuObject_MessageTriangle = 0x161, // the message box's two choices, by their button
    kMenuObject_MessageX = 0x169,
    kMenuObject_ControllerPage = 0x164, // shown while the controller's settings are open, the credits, and otherwise
    kMenuObject_CreditsPage = 0x165,
    kMenuObject_OptionsPage = 0x170,
    kMenuObject_ControllerPart1 = 0x16A, // the controller's picture
    kMenuObject_ControllerPart0 = 0x16B,
    kMenuObject_ControllerPart2 = 0x34C,
    kMenuObject_ControllerPart3 = 0x34D,
    kMenuObject_Option_Audio = 0x16C,
    kMenuObject_Option_Controller = 0x16D,
    kMenuObject_Option_Game = 0x16E,
    kMenuObject_Option_Credits = 0x16F,
    kMenuObject_Rider_Jurgen = 0x179, // the riders to choose from
    kMenuObject_Rider_Kaori = 0x17A,
    kMenuObject_Rider_JP = 0x17B,
    kMenuObject_Rider_Hiro = 0x17C,
    kMenuObject_Rider_Zoe = 0x17D,
    kMenuObject_Rider_Elise = 0x17E,
    kMenuObject_Rider_Moby = 0x17F,
    kMenuObject_Rider_Mac = 0x180,
    kMenuObject_Locked_Jurgen = 0x178, // stand in for the riders that aren't open yet
    kMenuObject_Locked_JP = 0x176,
    kMenuObject_Locked_Zoe = 0x177,
    kMenuObject_Locked_Hiro = 0x131,
    kMenuObject_SingleEvent = 0x19E,
    kMenuObject_WorldCircuit = 0x19F,
    kMenuObject_CreditsPart3 = 0x1AE, // behind the credits
    kMenuObject_CreditsPart2 = 0x1AF,
    kMenuObject_CreditsPart1 = 0x360,
    kMenuObject_CreditsPart0 = 0x361,
    kMenuObject_Backdrop0 = 0x1B0, // the strips that slide past behind everything, two of each
    kMenuObject_Backdrop1 = 0x364,
    kMenuObject_Backdrop2 = 0x1B1,
    kMenuObject_Backdrop3 = 0x365,
    kMenuObject_MenuPart1 = 0x318, // behind the entries; put away with them
    kMenuObject_MenuPart0 = 0x319,
    kMenuObject_WideMessageBox = 0x324, // for texts of four lines or more
    kMenuObject_MessageBox = 0x348,
    kMenuObject_NoticeBox = 0x2000348, // another copy of it
    kMenuObject_ButtonTriangle = 0x358, // the buttons of the legend
    kMenuObject_ButtonX = 0x359,
    kMenuObject_ButtonCircle = 0x35A,
    kMenuObject_ButtonSquare = 0x35B,
    kMenuObject_HelpPart0 = 0x362, // behind the help under the menu
    kMenuObject_HelpPart1 = 0x363,
    kMenuObject_StartPart0 = 0x103, // slide in on the start screen
    kMenuObject_StartPart1 = 0x102,
    kMenuObject_ModeHeading = 0x130, // the track screen's headings, over the modes and the difficulties
    kMenuObject_DifficultyHeading = 0x132,
    kMenuObject_CourseView0 = 0x19A, // shown with the courses
    kMenuObject_CourseView1 = 0x198,
    kMenuObject_MedalGold = 0x183, // the medal for the course under the cursor
    kMenuObject_MedalSilver = 0x184,
    kMenuObject_MedalBronze = 0x185,
    kMenuObject_Course_Snowdream = 0x195, // the courses to choose from
    kMenuObject_Course_ElysiumAlps = 0x193,
    kMenuObject_Course_Mesablanca = 0x190,
    kMenuObject_Course_TokyoMegaplex = 0x191,
    kMenuObject_Course_MerquryCity = 0x18D,
    kMenuObject_Course_AlohaIceJam = 0x18E,
    kMenuObject_Course_Pipedream = 0x18C,
    kMenuObject_Course_Untracked = 0x18B,
    kMenuObject_Locked_Snowdream = 0x194, // stand in for the courses that aren't open yet
    kMenuObject_Locked_ElysiumAlps = 0x192,
    kMenuObject_Locked_Mesablanca = 0x18F,
    kMenuObject_Locked_TokyoMegaplex = 0x186,
    kMenuObject_Locked_MerquryCity = 0x188,
    kMenuObject_Locked_AlohaIceJam = 0x187,
    kMenuObject_Locked_Pipedream = 0x189,
    kMenuObject_Locked_Untracked = 0x18A,
    kMenuObject_PipedreamPart = 0x1A8, // moves with Pipedream's
    kMenuObject_PointsBackdrop = 0x13E, // the customise screen, while points are spent and otherwise
    kMenuObject_CustomBackdrop = 0x141,
    kMenuObject_Player1Entries = 0x12D, // behind the entries, by player
    kMenuObject_Player2Entries = 0x12C,
    kMenuObject_Player1Points = 0x140, // the same while points are spent
    kMenuObject_Player2Points = 0x13F,
    kMenuObject_PointsHelp = 0x325,
    kMenuObject_Custom_Accept = 0x173,
    kMenuObject_Custom_Board = 0x174,
    kMenuObject_Custom_Outfit = 0x175,
    kMenuObject_Custom_TrickBook = 0x172, // the customise screen's entries
    kMenuObject_Start = 0x31A, // the start screen's only entry
    kMenuObject_Mode_Freeride = 0x304, // the pictures beside the list of modes
    kMenuObject_Mode_Race = 0x305,
    kMenuObject_Mode_Showoff = 0x306,
    kMenuObject_Mode_WarmUp = 0x30C,
};

// Descriptive names, all below. The screens, as changeScreen and tFE3DModule::createScreen number them.
enum tFEScreenId {
    kFEScreen_Start = 0,
    // 1: the mode screen follows it, but nothing makes it
    kFEScreen_Mode = 2,
    kFEScreen_TrackSelect = 3,
    kFEScreen_CharSelect = 4,
    kFEScreen_CharCustom = 5,
    kFEScreen_Flipbook = 6,
    kFEScreen_Options = 7,
    kFEScreen_Load = 8,
    kFEScreen_Player = 9
};

// What a screen's process and a popup's input answer.
enum tFEAnswer {
    kFEAnswer_None = 0,
    // 2: a popup's caller knows it; no popup gives it
    kFEAnswer_Back = 3,   // to the screen before; for a popup, closed
    kFEAnswer_Forward = 4 // to the screen that changeScreen set; for a popup, accepted
};

// The commands in a help list (cFE3DScreen::drawHelpColumn); any other number is a tTextId. A command that depends on
// the menu leaves out the rest of its group, up to kHelp_End, when it doesn't hold.
enum tHelpCommand {
    kHelp_End = -999, // of a group; an empty group ends the list
    kHelp_IfAnswer = -11, // then a number: getHelpChoice's
    kHelp_AlignLeft = -10,
    kHelp_Centre = -9,
    kHelp_AlignRight = -8,
    kHelp_IfOpenIndented = -7, // as the next, the text moved in
    kHelp_IfOpen = -6,         // then an entry: it is chosen and not locked
    kHelp_IfLockedIndented = -5,
    kHelp_IfLocked = -4, // then an entry: it is chosen and locked
    kHelp_IfEntry = -3,  // then an entry: it is chosen
    kHelp_Scale = -2     // then the text's width and height, 256 for one
};

// The track screen's lists (gTrackSelectMode).
enum tTrackSelectMode { kTrackSelect_Modes = 0, kTrackSelect_Difficulties = 1, kTrackSelect_Courses = 2 };

// Which of the narrator's lists of lines cBXAudio::SayFrontEndLine speaks from: one for each screen (getSpeechList).
enum tFESpeech {
    kFESpeech_Start = 0x1,
    kFESpeech_Mode = 0x2,
    kFESpeech_Options = 0x4,
    kFESpeech_Player = 0x8,
    kFESpeech_CharSelect = 0x10,
    // 0x20 and 0x80: nothing asks for them
    kFESpeech_CharCustom = 0x40,
    kFESpeech_DifficultyLines = 0x100, // sayDifficultyLine
    kFESpeech_ModeLines = 0x200,       // sayModeLine
    kFESpeech_TrackSelect = 0x400
};

// The narrator's lines for the list of modes (sayModeLine). sayDifficultyLine's are 0 for the heading, then one more
// than the tDifficulty.
enum tModeLine {
    kModeLine_Heading = 0,
    kModeLine_Race = 1,
    kModeLine_Showoff = 2,
    kModeLine_Freeride = 3,
    kModeLine_WarmUp = 4
};

// What the customise screen is doing (cFE3DCharCustScreen::State).
enum tCharCustomState {
    kCharCustom_Menu = 0, // or the points
    kCharCustom_AskToSave = 1,
    kCharCustom_SaveQuestion = 2,
    kCharCustom_Saving = 3,
    kCharCustom_Done = 4 // back to the menu
};

// How a text stands to its x: drawTextAligned and what draws with it.
enum tTextAlign { kTextAlign_Left = 0, kTextAlign_Right = 1, kTextAlign_Centre = 2 };

// The colour of a chosen menu item (cFE3DWidget::HighlightStyle).
enum tHighlightStyle { kHighlight_None = 0, kHighlight_Pulse = 1, kHighlight_Yellow = 2 };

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
    virtual void drawQuestion(const unsigned short* text, const unsigned short* first, const unsigned short* second,
                              int firstOnX);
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
    virtual void onCardIdle();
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
    /* 0x008 */ float PulseStart;
    /* 0x00C */ float PulseScale;
    /* 0x010 */ int IsMessageBoxOpen;
    /* 0x014 */ int IsHelpHidden;
    /* 0x018 */ unsigned short MessageText[0x280]; // the message; the choices at 0x200 and 0x240
    /* 0x518 */ int IsNoticeShown;
    /* 0x51C */ const unsigned short* NoticeText; // the text of the notice
    /* 0x520 */ int KeyStates[3][3]; // held, the frame of the last repeat, and pressed; each for either player, 0 and 1
    /* 0x544 */ int RepeatsKeys;
    /* 0x550 */ cFE3DModelView ModelViews[2];
    /* 0xB10 */ int Focused;
    /* 0xB14 */ int* EntryLists[2]; // lists of object ids: groups ending in -1
    /* 0xB1C */ tBool SaysScreenName;
    /* 0xB20 */ int EntryIcons; // a bit for each of gEntryIcons's entries
    /* 0xB24 */ int IdleFrames; // frames since the last input
    /* 0xB28 */ const int* HelpBeside; // the help column beside the menu
    /* 0xB2C */ const int* HelpUnder; // the help column under it
    /* 0xB30 */ tBool IsPulseHeld;
    /* 0xB34 */ int IsPulseHeldHigh;
    /* 0xB38 */ int ScreenId; // a tFEScreenId
    /* 0xB3C */ struct tFE3DModule* Module;
    /* 0xB40 */ char UnknownB40[0x8]; // nothing uses it
    /* 0xB48 */ float TweenStart;

    cFE3DScreen() {}
    cFE3DScreen(struct tFE3DModule* module);
    virtual ~cFE3DScreen();
    virtual int isSelectDisabled();
    virtual int isSecondPromptEnabled();
    virtual int getHelpChoice();
    virtual int isChoiceLocked();
    virtual int process();
    virtual void drawModels(); // the scene; descriptive name
    virtual void draw(cFont* font); // what is drawn over it: the texts and boxes
    virtual void func_0016DC58(); // empty, and no screen has its own
    virtual void deactivate();
    virtual void activate();
    virtual void animate();
    virtual void addScreenEntries();
    virtual int inputMenu(int player); // -1 for both
    virtual void onGainFocus();
    virtual void onLoseFocus();
    virtual int onInput(int arg);
    virtual int input(int arg);
    virtual int getEntryIndex(int id, int list);
    virtual void setCursorObject(int id, int list);
    void func_0016FD88(); // nothing calls it
    void remAllObjects();
    cFE3DObject* getCurrentObject();
    class cFE3DObject* getCursorObject(int index);
    int getInput(int index);
    void resetIdleFrames() { IdleFrames = 0; }
    void addIdleFrames(int frames) { IdleFrames += frames; }
    void setHelpLists(const int* beside, const int* under)
    {
        HelpBeside = beside;
        HelpUnder = under;
    }
    void holdPulseLow()
    {
        IsPulseHeld = kTrue;
        IsPulseHeldHigh = 0;
    }
    void holdPulseHigh()
    {
        IsPulseHeld = kTrue;
        IsPulseHeldHigh = 1;
    }
    int hasFocus();
    void clearFocus();
    float getPulseScale();
    void setHelpHidden(int value);
    void addScreenObjects(int hasMenu, int icons); // icons: a bit for each of gEntryIcons
    void navigate(int buttons, int player, int skip);
    void checkIdleTimeout(int frames);
    void setTweenClock(float now);
    int setKeyRepeat(int value);
    void openMessageBox(struct cFont* font, const unsigned short* message, const unsigned short* choice0,
                        const unsigned short* choice1, int first);
    void closeMessageBox();
    cFE3DObject* findObject(int id);
    void hideNotice();
    int hasObject(int id);
    cFE3DLink* findObjectNode(int id);
    void addHiddenObject(int id, int layer);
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
    void restartTween() { TweenStart = getTweenValue(); }
    void loseFocus();
    void gainFocus();
    void addObject(int id, int layer);
    void setEntries(int* list, int side, int last);
    void sayEntry(int player);
    int getIconObject(int number, int bits);
    int countBits(int bits);
    void hideEntries(int list);
    void showEntries(int list);
    void showIcons();
    void hideIcons();
    void showNotice(int unused, int text);
    void addLinkedObject(int id, int left, int right, int up, int down, int e, int f, int g, int h, int i, int j);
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
    void placeObject(int id, const t4vect& v);
    void setObjectTranslation(int id, const t4vect& v);
    void resetObjectMatrix(int id);
    void setObjectIdentity(int id);
    void releasePulse()
    {
        if (IsPulseHeld) {
            float time = gApplication.TimerTick / 60.0f;
            IsPulseHeld = kFalse;
            PulseStart = time - StartTime - 0.25f;
        }
    }
    void showObjects(int* ids);
    void hideObjects(int* ids);
    int getLastEntry(int list);
    int* getEntryObjects(int id, int list);
    unsigned short* getUnquotedText(int id);
    void rotatePoint(float* x, float* y, float angle);
    void changeCursor(int id, int list);
    void unhighlightEntry(int id, int list);
    void highlightEntry(int id, int list);
    int filterButtons(int buttons, int held);
    void addPlayingObject(int id, int layer);
    void addLoopingObject(int id, int layer);
    int getSpeechList();
    void drawHelpColumn(const int* list, int x, int y, int width, int height, float scale, float heightScale,
        int dim);
    void drawHelp();
    void renderInstanceAt(int id, const t4Vector& position);
    void readInput(int player);
};

// A menu item (vtable 0x2B1028, 6 slots, vtable pointer at 0x24, size 0x28; constructor 0x177810). The
// items with a value add members from 0x28 and are 0x38 bytes. Descriptive name.
class cFE3DWidget {
public:
    /* 0x00 */ const char* Label; // the label
    /* 0x04 */ const unsigned short* WideLabel; // drawn when Label is 0
    /* 0x08 */ tBool Selectable; // whether it can be selected
    /* 0x0C */ tBool Selected; // whether it is selected
    /* 0x10 */ tBool HighlightStyle; // a tHighlightStyle
    /* 0x14 */ cFont* Font; // of the shadowed texts
    /* 0x18 */ tBool Align; // a tTextAlign
    /* 0x1C */ tBool PlaysSounds;
    /* 0x20 */ cFE3DWidget* Next; // the next item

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
    void setSounds(int value);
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
// (also a cFE3DListBase at 0x28: its secondary vtable is at 0x2B0F00)
class cFE3DListWidget : public cFE3DWidget, public cFE3DListBase {
public:
    /* 0x30 */ int NumLines; // the number of line breaks in the text
    /* 0x34 */ int Unknown34; // nothing uses it
    /* 0x38 */ const char* Text; // the text shown
    /* 0x3C */ float Top;
    /* 0x40 */ float Bottom;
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
    /* 0x28 */ int InitialValue; // the number at the start
    /* 0x2C */ int* Value;
    /* 0x30 */ int Count; // how many numbers there are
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
    /* 0x34 */ int Unknown34; // the constructor's second and third number, always 0; nothing reads them
    /* 0x38 */ int Unknown38;
    /* 0x3C */ float FullScale;
    /* 0x40 */ float Maximum;
    /* 0x44 */ float SegmentWidth;
    /* 0x48 */ tFE3DColour Colours[4];
    /* 0x88 */ int ShowsValue;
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
    /* 0x28 */ int InitialValue; // the value at the start
    /* 0x2C */ int* Value;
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
    /* 0xB50 */ tBool RankingHidden; // whether the ranking is hidden
    /* 0xB54 */ cFE3DTextWidget RankingItem;
    /* 0xB8C */ int RankColumn; // which of the ten rank objects is the player's
    /* 0xB90 */ cFE3DBoardObject* Board;
    cFE3DRiderScreen() {}
    cFE3DRiderScreen(struct tFE3DModule* module);
    void updateRanking();
    virtual ~cFE3DRiderScreen();
    virtual void drawRider(cBoarder* rider, int lockedPass, int board);
    virtual void drawBoard(cBoarder* rider, int lockedPass);
    virtual void addRankingObjects();
    int isRankingHidden();
    cFE3DBoardObject* getBoardObject();
    virtual void draw(cFont* font);
//@methods cFE3DRiderScreen
};

// "FE3DStartScreen" (vtable 0x2B1080, size 0xB60; constructor 0x177940).
class cFE3DStartScreen : public cFE3DScreen {
public:
    /* 0xB50 */ cFE3DMCOverlay* MemoryCard;
    cFE3DStartScreen(struct tFE3DModule* module);
    virtual int process();
    virtual ~cFE3DStartScreen();
    virtual void draw(cFont* font);
    virtual void addScreenEntries();
    virtual void animate();
    virtual void drawModels();
//@methods cFE3DStartScreen
};

// "FE3DModeScreen" (vtable 0x2B0980, size 0xB60; constructor 0x1720C0).
class cFE3DModeScreen : public cFE3DScreen {
public:
    virtual int process();
    /* 0xB50 */ tFE3DModule* OwnModule;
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
    virtual void drawModels();
    virtual void draw(cFont* font);
    virtual void addScreenEntries();
    void openOptionPopup();
    void showMenuCursor();
    /* 0xB50 */ struct tFE3DModule* OwnModule;
    /* 0xB54 */ int ReplayLoaded;
    /* 0xB58 */ tBool InPopup;
    /* 0xB5C */ int HadUnsavedChanges;
    /* 0xB60 */ cFE3DPopup* Popup; // the popup that is open

    cFE3DOptionScreen(struct tFE3DModule* module);
    virtual ~cFE3DOptionScreen();
    virtual int isSelectDisabled();
    virtual void deactivate();
//@methods cFE3DOptionScreen
};

// "cFE3DTrackSelectScreen" (vtable 0x2B1218, size 0xB90; constructor 0x177E90).
class cFE3DTrackSelectScreen : public cFE3DScreen {
public:
    /* 0xB50 */ tFE3DModule* OwnModule;
    /* 0xB54 */ int IsChoiceMade; // set once the choice is made
    /* 0xB58 */ int PreviousMode; // the list before, a tTrackSelectMode
    /* 0xB5C */ int MustUnhighlight; // the next process puts the highlight off
    /* 0xB60 */ int IsPipedreamMoved; // Pipedream's objects are at their place in the showoff modes
    /* 0xB64 */ int LastCourseObject; // the course under the cursor when last looked at
    /* 0xB68 */ int ModeCursor; // the cursor in the list
    /* 0xB6C */ int NumModes; // its length
    /* 0xB70 */ int* Modes; // the list
    /* 0xB74 */ int ListY; // where the list is drawn
    /* 0xB78 */ cFE3DWidget* Items[4];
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
    void placePipedream();
    virtual int isChoiceLocked();
    virtual void animate();
//@methods cFE3DTrackSelectScreen
};

// "FE3DCharSelScreen" (vtable 0x2B08B0, size 0xBB0; constructor 0x171540).
class cFE3DCharSelScreen : public cFE3DRiderScreen {
public:
    /* 0xBA0 */ int State;
    /* 0xBA4 */ cFE3DPopup* StatsPopup;
    /* 0xBA8 */ int StartFrame;
    /* 0xBAC */ int UnknownBAC; // nothing uses it

    cFE3DCharSelScreen(struct tFE3DModule* module);
    virtual int process();
    virtual void addScreenEntries();
    virtual void animate();
    virtual void drawModels();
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
    /* 0xBA0 */ int Player; // the player
    /* 0xBA4 */ int OutfitBefore; // what was worn before choosing, for going back
    /* 0xBA8 */ int BoardBefore;
    /* 0xBAC */ int StatCursor; // a tShownStat
    /* 0xBB0 */ tBool IsChoosing; // the outfit or the board is being changed
    /* 0xBB4 */ int RightArrowUntil; // the frame until which the arrow stays red
    /* 0xBB8 */ int LeftArrowUntil;
    /* 0xBBC */ int AsksToReset; // the message box asks whether to reset the rider
    /* 0xBC0 */ tBool MustShowPoints; // the menu is still to be swapped for the points
    /* 0xBC4 */ tBool IsSpendingPoints;
    /* 0xBC8 */ cFE3DPopup* Popup;
    /* 0xBCC */ cFE3DMCOverlay* MemoryCard;
    /* 0xBD0 */ int State; // a tCharCustomState
    /* 0xBD4 */ cFE3DTextWidget BoardName;

    virtual int isSecondPromptEnabled();
    virtual int getHelpChoice();
    virtual void addScreenEntries();
    virtual int isChoiceLocked();
    virtual void draw(cFont* font);
    virtual void drawModels();
    cFE3DCharCustScreen(struct tFE3DModule* module, int player);
    virtual int process();
    virtual int onInput(int arg);
    virtual ~cFE3DCharCustScreen();
    void drawWrappedText(const char* text, float x, float y, float width, float height, int right, int until);
    void flashLeftArrow();
    void flashRightArrow();
    void openItemPopup();
    virtual void drawBoard(cBoarder* rider, int lockedPass);
//@methods cFE3DCharCustScreen
};


// "FE3DCharFlipbookScreen" (vtable 0x2B2D38, size 0xCA0; constructor 0x17EC88).
class cFE3DCharFlipbookScreen : public cFE3DRiderScreen {
public:
    /* 0xBA0 */ int TrickBook;
    /* 0xBA4 */ int Trick;
    /* 0xBA8 */ int CursorRow;
    /* 0xBAC */ int FirstTrick; // the first trick shown
    /* 0xBB0 */ int IsPageOpen;
    /* 0xBB4 */ int NumCompleted; // how many tricks are completed
    /* 0xBB8 */ int PageOfTrick[50]; // descriptive name: which of the ten page textures each trick uses
    /* 0xC80 */ tTrickBook* TrickBits;
    /* 0xC84 */ struct SHAPE* Pictures;
    /* 0xC88 */ int UpArrowFrames;
    /* 0xC8C */ int DownArrowFrames;
    /* 0xC90 */ int FileHandle; // a file being read
    /* 0xC94 */ int IsFileLoading; // nonzero while it is
    /* 0xC98 */ float LoadSeconds;

    // Whether a trick has been done and not looked at yet, and whether it was looked at since (descriptive names).
    int isTrickNew(int trick) const
    {
        int high = trick >= 31;
        int bit = high ? trick - 30 : trick;
        return TrickBits->New[high] >> bit & 1;
    }
    int isTrickSeen(int trick) const
    {
        int high = trick >= 31;
        int bit = high ? trick - 30 : trick;
        return TrickBits->Seen[high] >> bit & 1;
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
    void updateRowLevels();
    virtual int getHelpChoice();
    virtual int isChoiceLocked();
    virtual void drawModels();
    virtual void drawBoard(cBoarder* rider, int lockedPass);
//@methods cFE3DCharFlipbookScreen
};

// "FE3DLoadScreen" (vtable 0x2B16D8, size 0xB50; constructor 0x17EA00).
class cFE3DLoadScreen : public cFE3DScreen {
public:
    virtual void draw(cFont* font);
    virtual void addScreenEntries();
    virtual int process();
    virtual void drawModels();
    cFE3DLoadScreen(struct tFE3DModule* module);
    virtual ~cFE3DLoadScreen();
//@methods cFE3DLoadScreen
};

// The player screen (vtable _vt$17cFE3DPlayerScreen; constructor 0x180DF0, fe/fe3dplayerscreen). Its name is one of the
// allocation names, FE3DPlayerScreen.
class cFE3DPlayerScreen : public cFE3DScreen {
public:
    /* 0xB50 */ tFE3DModule* OwnModule;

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
    /* 0x00 */ int NumItems; // the number of items
    /* 0x04 */ tBool HasTwoAnswers; // confirming and cancelling give different answers; nothing sets it (descriptive name)
    /* 0x08 */ tBool ItemsTakeInput;
    /* 0x0C */ cFE3DWidget* FirstItem; // the first item
    /* 0x10 */ class cFE3DScreen* Screen; // the screen it is on
    /* 0x14 */ cFont* Font;
    /* 0x18 */ const char* Title; // set, not read by anything written
    /* 0x1C */ int Selected;
    /* 0x20 */ float Unknown20; // set to 0, never read
    /* 0x24 */ int ItemX;
    /* 0x28 */ int ItemY;
    /* 0x2C */ int ItemSpacing;
    /* 0x30 */ int BoxX; // the box: left
    /* 0x34 */ int BoxY; // top
    /* 0x38 */ int BoxWidth;
    /* 0x3C */ int BoxHeight; // height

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
    void disableItemInput();
    void enableItemInput();
    void addItem(cFE3DWidget* item);
    void countLines();
//@methods cFE3DPopup
};

// The options screen's popups (their allocation names, 0x172550; the save popup's name is descriptive).
class cFE3DAudioPopup : public cFE3DPopup {
public:
    /* 0x044 */ cFE3DToggleWidget Speaker;
    /* 0x07C */ cFE3DSliderWidget Master;
    /* 0x108 */ cFE3DSliderWidget Speech;
    /* 0x194 */ cFE3DSliderWidget SoundEffects;
    /* 0x220 */ cFE3DSliderWidget Music;
    /* 0x2AC */ cFE3DNumberWidget Preset;
    cFE3DAudioPopup(class cFE3DScreen* screen, const char* title);
    virtual ~cFE3DAudioPopup();
    virtual void update();
    virtual void draw(cFont* font);
//@methods cFE3DAudioPopup
    virtual int input(int buttons);
};
class cFE3DControllerPopup : public cFE3DPopup {
public:
    /* 0x044 */ cFE3DToggleWidget Vibration1;
    /* 0x07C */ cFE3DToggleWidget Vibration2;
    /* 0x0B4 */ cFE3DNumberWidget Controller1;
    /* 0x0EC */ cFE3DNumberWidget Controller2;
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
    /* 0x044 */ cFE3DToggleWidget SpeedUnits;
    /* 0x07C */ cFE3DToggleWidget Widescreen;
    /* 0x0B4 */ cFE3DToggleWidget SplitScreen;
    /* 0x0EC */ cFE3DToggleWidget AutoLoad;
    /* 0x124 */ cFE3DToggleWidget ReplayMode;
    /* 0x15C */ cFE3DNumberWidget MaxBoarders;
    /* 0x194 */ cFE3DSliderWidget Brightness;
    cFE3DGamePopup(class cFE3DScreen* screen, const char* title);
    virtual ~cFE3DGamePopup();
    virtual void update();
    virtual void draw(cFont* font);
    virtual int input(int buttons);
//@methods cFE3DGamePopup
};
class cFE3DCreditsPopup : public cFE3DPopup {
public:
    /* 0x044 */ cFE3DListWidget Credits;
    cFE3DCreditsPopup(class cFE3DScreen* screen, const char* title, float a, float b);
    virtual int input(int buttons);
    virtual void update();
    virtual void draw(cFont* font);
    virtual void open();
//@methods cFE3DCreditsPopup
    virtual ~cFE3DCreditsPopup();
};
// Popups whose real names aren't known.
class cFE3DStatsPopup : public cFE3DPopup {
public:
    cFE3DStatsPopup(struct tFE3DModule* module, class cFE3DScreen* screen, int a, int b, int c, int d, int e);
    /* 0x44 */ float Stats[4]; // the four stats shown
    /* 0x54 */ float BoardBonuses[4]; // the part of each stat that is the board's
    /* 0x64 */ float Points;
    /* 0x68 */ cFE3DWidget* Items[4];
    /* 0x78 */ cFE3DSliderWidget* PointsSlider;
    /* 0x7C */ tFE3DModule* Module;
    /* 0x80 */ int HidesPoints;
    /* 0x84 */ int PointsX; // where the points are drawn
    /* 0x88 */ int PointsY;
    virtual ~cFE3DStatsPopup();
    virtual void draw(cFont* font);
    void refreshPoints();
//@methods cFE3DStatsPopup
};
// The rider's details and the other popup of the character screen (named after their constructors).
class cFE3DRiderDetailsPopup : public cFE3DPopup {
public:
    /* 0x44 */ struct tFE3DModule* Module;
    /* 0x48 */ cFE3DTextWidget Name;
    /* 0x80 */ cFE3DTextWidget Ranking;
    /* 0xB8 */ cFE3DTextWidget BloodType;
    /* 0xF0 */ cFE3DTextWidget RidingStyle;
    cFE3DRiderDetailsPopup(struct tFE3DModule* module, class cFE3DScreen* screen);
    virtual ~cFE3DRiderDetailsPopup();
    void fillDetails();
//@methods cFE3DRiderDetailsPopup
};
class cFE3DTrickDetailsPopup : public cFE3DPopup {
public:
    /* 0x044 */ struct tFE3DModule* Module;
    /* 0x048 */ cFE3DTextWidget Name;
    /* 0x080 */ cFE3DTextWidget Ranking;
    /* 0x0B8 */ cFE3DTextWidget BloodType;
    /* 0x0F0 */ cFE3DTextWidget RidingStyle;
    /* 0x128 */ cFE3DTextWidget TrickStatus;
    /* 0x160 */ char TrickStatusText[0x14]; // "12/50"
    cFE3DTrickDetailsPopup(struct tFE3DModule* module, class cFE3DScreen* screen);
    virtual ~cFE3DTrickDetailsPopup();
    void fillDetails();
//@methods cFE3DTrickDetailsPopup
};
class cFE3DSavePopup : public cFE3DPopup {
public:
    /* 0x44 */ struct tFE3DModule* Module;
    /* 0x48 */ int* ReplayLoaded; // set to 1 when something has been loaded
    /* 0x4C */ cFE3DTextWidget SaveGame;
    /* 0x84 */ cFE3DTextWidget LoadGame;
    /* 0xBC */ cFE3DTextWidget LoadReplay;
    /* 0xF4 */ class cFE3DMCOverlay* MemoryCard; // the memory card screen while one is open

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
    Label = label;
    WideLabel = 0;
    Selectable = kTrue;
    Selected = kFalse;
    HighlightStyle = kTrue;
    *reinterpret_cast<tBool*>(&Font) = kFalse;
    Align = kTrue;
    PlaysSounds = kTrue;
    Next = 0;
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
    NumItems = 0;
    HasTwoAnswers = kFalse;
    ItemsTakeInput = kTrue;
    Screen = screen;
    FirstItem = 0;
    Font = 0;
    Selected = 0;
    Title = title;
    ItemSpacing = 15;
    Unknown20 = 0.0f;
    ItemX = 0;
    ItemY = 0;
    BoxWidth = 0;
}

extern float gPulseColour[];
void drawTextAligned(cFont* font, float scale, int x, int y, const char* text, int align);
void drawWideTextAligned(cFont* font, float scale, int x, int y, const unsigned short* text, int align);

#endif /* FE_FE3DSCREEN_H */
