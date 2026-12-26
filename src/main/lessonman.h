// The lesson manager (this game's layout, read from its constructor, state handlers and vtables). The handler
// classes' names are SSX Tricky's, given by role: this game has seven of them for Tricky's eleven. The names of
// the picture and script classes are descriptive (the real names aren't known).
#ifndef MAIN_LESSONMAN_H
#define MAIN_LESSONMAN_H

#include "ai/aiworld.h"
#include "ai/trickname.h"
#include "bx/bxobjnode.h"
#include "input/input.h"
#include "ai/trickinfo.h"
#include "bx/asyncbigfile.h"
#include "bx/appman.h"
#include "main/gametable.h"
#include "render/2drender.h"

class cLessonMan;
class cBoarder;
class cBoarderHandler;
class cFont;
class cScreenOverlay;
class cAsyncBdrLoad;

// The lesson's states: SSX Tricky's names, whose numbers differ. The manager's member holds an int.
enum tLessonState {
    kLessonStateNull = 0,
    kLessonStateInit = 1,
    kLessonStateIntro = 2,    // the camera flies in and the rider greets
    kLessonStateStart = 3,    // until the camera's script is over
    kLessonStateWait = 4,     // the text and the menu before the lesson
    kLessonStatePractice = 5, // on the course
    kLessonStateEnd = 6,      // the menu after it
    kLessonStateExit = 7
};

// Descriptive names: what a picture animation does (tLessonAnim::State).
enum tLessonAnimState {
    kLessonAnim_Hidden = 0,
    kLessonAnim_Shown = 1,      // held at its last frame
    kLessonAnim_Appearing = 2,  // playing forwards, to shown
    kLessonAnim_Disappearing = 3 // playing backwards, to hidden
};

// Descriptive names: the lit parts of the controller, by their place in gLessonAnims.
enum tLessonButton {
    kLessonButton_Up = 0,
    kLessonButton_Down = 1,
    kLessonButton_Left = 2,
    kLessonButton_Right = 3,
    kLessonButton_Square = 4,
    kLessonButton_Triangle = 5,
    kLessonButton_Circle = 6,
    kLessonButton_X = 7,
    kLessonButton_StickUp = 8,
    kLessonButton_StickDown = 9,
    kLessonButton_StickLeft = 10,
    kLessonButton_StickRight = 11,
    kLessonButton_Select = 12,
    kLessonButton_Start = 13,
    kLessonButton_ShoulderRightUpper = 14, // by where they are on the picture (139, 141, 140, 142)
    kLessonButton_ShoulderLeftUpper = 15,
    kLessonButton_ShoulderRightLower = 16,
    kLessonButton_ShoulderLeftLower = 17,
    kNumLessonButtons = 18,
    // Two more numbers a script can have (getAnimIndex).
    kLessonButton_XToo = 19,
    kLessonButton_SquareToo = 20
};

// Descriptive names: the commands of a picture script. A word is a command and its argument in the low half.
enum tLessonCommand {
    kLessonCmd_Show = 0x100000,              // | tLessonButton: light it
    kLessonCmd_Hide = 0x200000,              // | tLessonButton
    kLessonCmd_Wait = 0x300000,              // the next word is how many frames
    kLessonCmd_End = 0x400000,
    kLessonCmd_ShowController = 0x500000,    // fade in
    kLessonCmd_ShowControllerTop = 0x600000, // the same with the picture that has the shoulder buttons
    kLessonCmd_HideController = 0x700000,    // fade out
    kLessonCmd_Repeat = 0x800000,            // the next word is how many more times
    kLessonCmd_EndRepeat = 0x900000
};
enum { kLessonCmd_Mask = 0xFFFF0000, kLessonCmd_ArgMask = 0xFFFF };

enum { kLessonFadeFrames = 60, kNumLessonTracks = 32, kNumLessonCues = 12, kMaxLessonChoices = 4 }; // descriptive

// A picture animation of the lesson (descriptive name).
struct tLessonAnim {
    void init();
    void reset(); // back to the start, stopped
    void update(); // a frame
    void play(); // plays
    void playBackwards(); // plays backwards
    void draw(cScreenOverlay* overlay, float x, float y);

    /* 0x00 */ int NumFrames;
    /* 0x04 */ float X;
    /* 0x08 */ float Y;
    /* 0x0C */ int Flags; // ePictureFlags
    /* 0x10 */ float Duration;
    /* 0x14 */ int Frame;
    /* 0x18 */ int State; // a tLessonAnimState
    /* 0x1C */ float Time;
    /* 0x20 */ int Frames[1]; // NumFrames of them: the overlay's picture numbers
};

// The animations of the lesson's pictures and where they are drawn from (descriptive name; gLessonAnims).
struct tLessonAnimSet {
    void draw(cScreenOverlay* overlay);
    void playBackwards(int index); // playBackwards of one
    void play(int index); // play of one

    /* 0x00 */ float X;
    /* 0x04 */ float Y;
    /* 0x08 */ tLessonAnim* Anims[kNumLessonButtons];
};
extern tLessonAnimSet gLessonAnims;

// A cue of the lesson: a line of speech and up to four picture scripts that go with it (descriptive names).
struct tLessonCue {
    /* 0x00 */ int Speech; // cBXAudio::SayLessonLine's number
    /* 0x04 */ int* Scripts[4];
};
struct tLessonCueList {
    /* 0x0 */ int Count; // one of them is picked at random
    /* 0x4 */ tLessonCue* Cues;
};
extern tLessonCueList kLessonCueLists[kNumLessonCues];

// One running picture script (descriptive name). The words of a script are tLessonCommands.
struct tLessonTrack {
    /* 0x00 */ int Wait;
    /* 0x04 */ int Pc;
    /* 0x08 */ int LoopPc;
    /* 0x0C */ int LoopCount;
    /* 0x10 */ int* Script; // 0: free
};

// Runs the picture scripts (descriptive name).
class cLessonScript {
public:
    cLessonScript();
    ~cLessonScript();
    void init();
    void reset(); // stops every script and animation
    void stopAll(); // the same
    void startScript(int* script); // starts a script
    void update(); // a frame
    int getAnimIndex(int anim); // the animation of an argument
    void playAnim(int anim);
    void playAnimBackwards(int anim);
    void draw(cScreenOverlay* overlay); // draws

    /* 0x00 */ bool IsControllerShown; // or fading in; clear while it fades out
    /* 0x04 */ bool ShowsTop;          // the picture of the controller's upper part instead
    /* 0x08 */ int FadeFrames;         // how many frames of the fade are left
    /* 0x0C */ tLessonTrack Tracks[kNumLessonTracks];
};

// The cue being said and its scripts (descriptive name).
class cLessonCues {
public:
    ~cLessonCues();
    void playCue(int cue);
    void draw(cScreenOverlay* overlay); // draws
    void update();                        // a frame

    /* 0x00 */ int Current; // -1: none
    /* 0x04 */ cLessonScript Script;
};

// The lesson state handlers: the same three-slot interface as the AI's cAIStateHandler, called with the lesson
// manager.
class cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnLoseState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonInitHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonIntroHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);

    /* 0x4 */ int Unknown04; // nothing uses it
};

class cLessonStartHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonWaitHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonPracticeHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnLoseState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonEndHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonExitHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

// The lesson manager: a node that runs the lesson's state handlers. Size 0x2FC.
class cLessonMan : public cBxObjNode {
public:
    cLessonMan(cAsyncBdrLoad* loader, int bucket);
    virtual ~cLessonMan();
    virtual void update();
    virtual void render(); // draws the rider in his corner of the screen

    bool func_0012FD90(); // true in the states 2, 3, 5, 6 and 7; nothing calls it
    void reset();              // starts the lesson again
    void stopCues();              // stops the cues
    void setNextState(int state);     // asks for a state
    void changeState(int state);     // changes to it
    void drawOverlay(cScreenOverlay* overlay); // draws the lesson
    int updateMenu();               // reads the menu's buttons
    void clearWorld();
    void resetPlayer();              // puts the rider back at the start
    void playCue(int cue);       // a path event's cue, from 1
    void onFinishLine();
    void setupLessonEndMenu();              // the two choices of the menu
    void setupWaitMenu();              // the one choice
    const unsigned short* getText(int id);
    void showRider(int show); // nothing calls it
    int getCharacter(); // the rider's place in gRiderRecords
    int isOffCourse(); // SSX Tricky's; nothing calls it

    /* 0x00C */ int State; // a tLessonState
    /* 0x010 */ int NextState; // what setNextState asked for; update changes to it
    /* 0x014 */ int PreviousState;
    /* 0x018 */ cLessonInitHandler InitHandler;
    /* 0x01C */ cLessonIntroHandler IntroHandler;
    /* 0x024 */ cLessonStartHandler StartHandler;
    /* 0x028 */ cLessonWaitHandler WaitHandler;
    /* 0x02C */ cLessonPracticeHandler PracticeHandler;
    /* 0x030 */ cLessonEndHandler EndHandler;
    /* 0x034 */ cLessonExitHandler ExitHandler;
    /* 0x038 */ cFont* Font;
    /* 0x03C */ int IsRiderShown; // while he greets and cheers
    /* 0x040 */ cBoarder* Rider; // the one in the corner of the screen
    /* 0x044 */ cLessonStateHandler* CurrentHandler;
    /* 0x048 */ cLessonStateHandler* PreviousHandler;
    /* 0x04C */ cLessonCues Cues;
    /* 0x2DC */ int IsFinished; // the finish line was crossed
    /* 0x2E0 */ float FinishTime; // seconds since
    /* 0x2E4 */ int Selected;     // the menu choice (index into Choices)
    /* 0x2E8 */ int NumChoices;
    /* 0x2EC */ const unsigned short* Choices[kMaxLessonChoices];
};

void drawController(cLessonMan* man, cScreenOverlay* overlay); // draws the lesson's controller

class cGraphicsMan;
extern "C" void PopViewport(cGraphicsMan* graphics); // goes back to the view before
extern "C" void lessonManSetViewportPerspective(cGraphicsMan* graphics, float fov, float zNear, float zFar);
extern "C" void lessonManApplyView(cGraphicsMan* graphics);
extern "C" void drawLessonResults();

#endif /* MAIN_LESSONMAN_H */
