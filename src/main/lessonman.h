// The lesson manager (this game's layout, read from its constructor, state handlers and vtables). The handler
// classes' names are SSX Tricky's, given by role: this game has seven of them for Tricky's eleven. The names of
// the picture and script classes are descriptive (the real names aren't known).
#ifndef MAIN_LESSONMAN_H
#define MAIN_LESSONMAN_H

#include "ai/aiworld.h"
#include "ai/trickname.h"
#include "bx/bxobjnode.h"
#include "input/input.h"
#include "_Unknown/tu_00154688.h"
#include "bx/asyncbigfile.h"
#include "ui/overlayman_callees.h"

class cLessonMan;
class cAsyncBdrLoad;
class cBoarder;
class cBoarderHandler;
class cFont;
class cScreenOverlay;
class tUnknown1E8970;

// A picture animation of the lesson (descriptive name).
struct tLessonAnim {
    void func_0012F290(); // calls func_0012F298
    void func_0012F298(); // back to the start, stopped
    void func_0012F2A8(); // a frame
    void func_0012F428(); // plays
    void func_0012F448(); // plays backwards
    void func_0012F460(cScreenOverlay* overlay, float x, float y);

    /* 0x00 */ int NumFrames;
    /* 0x04 */ float X;
    /* 0x08 */ float Y;
    /* 0x0C */ int Flags;
    /* 0x10 */ float Duration;
    /* 0x14 */ int Frame;
    /* 0x18 */ int State; // 0 stopped at the start, 1 held at the end, 2 playing, 3 playing backwards
    /* 0x1C */ float Time;
    /* 0x20 */ int Frames[1]; // NumFrames of them: the overlay's picture numbers
};

// The animations of the lesson's pictures and where they are drawn from (descriptive name; D_00278068).
struct tLessonAnimSet {
    void func_0012F4B8(cScreenOverlay* overlay);
    void func_00131AC0(int index); // func_0012F448 of one
    void func_00131B00(int index); // func_0012F428 of one

    /* 0x00 */ float X;
    /* 0x04 */ float Y;
    /* 0x08 */ tLessonAnim* Anims[18];
};
extern tLessonAnimSet D_00278068;

// A cue of the lesson: a line of speech and up to four picture scripts that go with it (descriptive names).
struct tLessonCue {
    /* 0x00 */ int Speech;
    /* 0x04 */ int* Scripts[4];
};
struct tLessonCueList {
    /* 0x0 */ int Count; // one of them is picked at random
    /* 0x4 */ tLessonCue* Cues;
};
extern tLessonCueList D_002AA050[12];

// One running picture script (descriptive name). A word of a script is a command in its top half and the
// command's argument in the bottom half.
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
    void func_0012F620(); // calls func_0012F628
    void func_0012F628(); // stops every script and animation
    void func_0012F698(); // the same
    void func_0012F708(int* script); // starts a script
    void func_0012F748(); // a frame
    int func_0012F9E0(int anim); // the animation of an argument
    void func_0012FA08(int anim);
    void func_0012FA30(int anim);
    void func_0012FA58(cScreenOverlay* overlay); // draws

    /* 0x00 */ bool Unknown00; // set while the lesson's background fades in or out
    /* 0x04 */ bool Unknown04; // which background
    /* 0x08 */ int Unknown08; // how many frames of the fade are left
    /* 0x0C */ tLessonTrack Tracks[32];
};

// The cue being said and its scripts (descriptive name).
class cLessonCues {
public:
    ~cLessonCues();
    void func_0012F528(int cue);
    void func_00131A38(cScreenOverlay* overlay); // draws
    void func_00131A40();                        // a frame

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

class cLessonInitHandler : public cLessonStateHandler { // state 1
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonIntroHandler : public cLessonStateHandler { // state 2
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);

    /* 0x4 */ int Unknown04;
};

class cLessonStartHandler : public cLessonStateHandler { // state 3
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonWaitHandler : public cLessonStateHandler { // state 4
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonPracticeHandler : public cLessonStateHandler { // state 5
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnLoseState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonEndHandler : public cLessonStateHandler { // state 6
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

// Leaves the lesson.
class cLessonExitHandler : public cLessonStateHandler { // state 7
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

// The lesson manager: a node that runs the lesson's state handlers. Size 0x2FC.
class cLessonMan : public cBxObjNode {
public:
    cLessonMan(tUnknown1E8970* loader, int bucket);
    virtual ~cLessonMan();
    virtual void update();
    virtual void func_00186DC8(); // draws the rider in his corner of the screen

    bool func_0012FD90();              // whether the lesson hides something in this state
    void func_0012FDC8();              // starts the lesson again
    void func_0012FE30();              // stops the cues
    void func_0012FF48(int state);     // asks for a state
    void func_0012FF98(int state);     // changes to it
    void func_001304E8(cScreenOverlay* overlay); // draws the lesson
    int func_00130C18();               // reads the menu's buttons
    void func_00130D50();
    void func_00130DB8();              // puts the rider back at the start
    void func_00130E40(int cue);       // a path event's cue, from 1
    void func_00130E50();
    void func_00130E70();              // the two choices of the menu
    void func_00130ED0();              // the one choice
    const unsigned short* func_001316F0(int id);
    void func_00131A00(int value);
    int func_00131A08();               // the rider's character
    int func_00131A18();

    /* 0x00C */ int State;
    /* 0x010 */ int NextState; // what func_0012FF48 asked for; update changes to it
    /* 0x014 */ int PreviousState;
    /* 0x018 */ cLessonInitHandler InitHandler;
    /* 0x01C */ cLessonIntroHandler IntroHandler;
    /* 0x024 */ cLessonStartHandler StartHandler;
    /* 0x028 */ cLessonWaitHandler WaitHandler;
    /* 0x02C */ cLessonPracticeHandler PracticeHandler;
    /* 0x030 */ cLessonEndHandler EndHandler;
    /* 0x034 */ cLessonExitHandler ExitHandler;
    /* 0x038 */ cFont* Font;
    /* 0x03C */ int Unknown3C; // set while the rider is drawn
    /* 0x040 */ cBoarder* Rider; // the rider who shows the trick
    /* 0x044 */ cLessonStateHandler* CurrentHandler;
    /* 0x048 */ cLessonStateHandler* PreviousHandler;
    /* 0x04C */ cLessonCues Cues;
    /* 0x2DC */ int Unknown2DC;   // set once the rider has been asked to show the trick
    /* 0x2E0 */ float Unknown2E0; // how long ago
    /* 0x2E4 */ int Selected;     // the menu choice (index into Choices)
    /* 0x2E8 */ int NumChoices;
    /* 0x2EC */ const unsigned short* Choices[4];
};

void func_00130688(cLessonMan* man, cScreenOverlay* overlay); // draws the lesson's controller

// Unnamed functions of the game's own code the lesson system calls.
void func_00174C48();
void func_00136EA0(cBoarderHandler* object);
int func_002FD260(const char* text);

#endif /* MAIN_LESSONMAN_H */
