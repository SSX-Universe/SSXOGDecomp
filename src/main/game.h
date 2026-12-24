// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef MAIN_GAME_H
#define MAIN_GAME_H

// The inline functions of the game's class have out-of-line copies in _Unknown/tu_00181AD0 (SSX 3's main/game.h is
// an interface header too).
#pragma interface

#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "math/matrix.h"
#include "object/broadphasebox.h"
#include "render/ps2graphicsman.h"
#include "replay/recordheader.h"
#include "util/menu.h"

class cAI;
class cAIWorld;
class cBoarder;
class cBxCamera;
class cLessonMan;
class cOverlayMan;
class cParticleMan;
class cPostAI;
class cPreAI;
class cReplay;
class cFont;
class cVideoStreamMan;

// A near/far pair the sky and terrain nodes read (0x60 and 0x64 of what 0x2C of the 0x730 object points to).
class cAIUnknown2C {
public:
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ float Unknown24;
    /* 0x28 */ float Unknown28;
    /* 0x2C */ float Unknown2C;
    /* 0x30 */ float Unknown30;
    /* 0x34 */ float Unknown34;
    /* 0x38 */ float Unknown38;
    /* 0x3C */ float Unknown3C;
    /* 0x40 */ float Unknown40;
    /* 0x44 */ float Unknown44;
    /* 0x48 */ int Unknown48[3]; // the colour the screen is cleared to, 0 to 255
    /* 0x54 */ float Unknown54; // how likely it is to snow
    /* 0x58 */ float Unknown58;
    /* 0x5C */ float Unknown5C;
    /* 0x60 */ float Unknown60;
    /* 0x64 */ float Unknown64;
    /* 0x68 */ int Unknown68; // whether the two texture filter settings below apply
    /* 0x6C */ float Unknown6C;
    /* 0x70 */ int Unknown70;
    /* 0x74 */ float Unknown74;
    /* 0x78 */ int Unknown78;
    /* 0x7C */ int Unknown7C;
    /* 0x80 */ float Unknown80; // how much of the colour below the riders' light takes
    /* 0x84 */ t3vect Unknown84;
    /* 0x90 */ float Unknown90; // scales the riders' light
};
// The record getters at 0x181D28 and 0x181D40 use a base of 0x90 and a stride of 0x80.
// The terrain and camera routines take the view starting 0x20 bytes into that record.
class cAIUnknownView {
public:
    /* 0x00 */ t4Vector Position;
    /* 0x10 */ t4Matrix Matrix;
    /* 0x50 */ float Unknown50;
    /* 0x54 */ float Unknown54;
    /* 0x58 */ float Unknown58;
};

// The view's matrix as an assignment of a view copies it: in eights.
struct __attribute__((aligned(8))) tViewMatrix {
    float M[4][4];
};

// descriptive name
struct tGameView {
    /* 0x00 */ tRect Window; // descriptive name: the part of the screen it draws to, in pixels
    /* 0x10 */ cBxCamera* Unknown10;
    /* 0x14 */ cBoarder* Unknown14;
    /* 0x20 */ cAIUnknownView View;

    tGameView() {}
    // Retail copies a view field by field, down to the members of View (func_00180518, func_00180848).
    tGameView(const tGameView& v) : Window(v.Window)
    {
        Unknown10 = v.Unknown10;
        Unknown14 = v.Unknown14;
        View.Position = v.View.Position;
        View.Matrix = v.View.Matrix;
        View.Unknown50 = v.View.Unknown50;
        View.Unknown54 = v.View.Unknown54;
        View.Unknown58 = v.View.Unknown58;
    }
    tGameView& operator=(const tGameView& v)
    {
        Window = v.Window;
        Unknown10 = v.Unknown10;
        Unknown14 = v.Unknown14;
        View.Position = v.View.Position;
        *reinterpret_cast<tViewMatrix*>(&View.Matrix) = *reinterpret_cast<const tViewMatrix*>(&v.View.Matrix);
        View.Unknown50 = v.View.Unknown50;
        View.Unknown54 = v.View.Unknown54;
        View.Unknown58 = v.View.Unknown58;
        return *this;
    }
};

// The game's state, cGame's first base (RTTI; it has no vtable). Size 8.
class cGameState : public cReplayRecordHeader {
};

// One of the records of the object the game keeps at 0x24 (unnamed). Size 0x64.
struct tAIUnknown24 {
    /* 0x00 */ float Unknown00; // the gravity (SSX 3's Gravity)
    /* 0x04 */ float Unknown04; // the three terms of the friction, by speed
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10; // how well an edge digs in (SSX 3's Dig)
    /* 0x14 */ float Unknown14; // degrees
    /* 0x18 */ float Unknown18; // how high over the snow the rider is in the air (SSX 3's AirHeight)
    /* 0x1C */ float Unknown1C;
    /* 0x20 */ float Unknown20;
    /* 0x24 */ float Unknown24; // the snow's damping (SSX 3's PowderDamping)
    /* 0x28 */ float Unknown28;
    /* 0x2C */ float Unknown2C; // km/h (SSX 3's AutoBoostSpeed)
    /* 0x30 */ float Unknown30; // SSX 3's AutoBoostFactor
    /* 0x34 */ float Unknown34;
    /* 0x38 */ float Unknown38;
    /* 0x3C */ float Unknown3C;
    /* 0x40 */ float Unknown40;
    /* 0x44 */ int Unknown44; // the index of a texture
    /* 0x48 */ float Unknown48;
    /* 0x4C */ float Unknown4C;
    /* 0x50 */ float Unknown50;
    /* 0x54 */ int Unknown54;
    /* 0x58 */ float Unknown58;
    /* 0x5C */ float Unknown5C;
    /* 0x60 */ float Unknown60;
};

// The running game. In SSX Tricky it is cGameState at 0 and cGameModule at 8 (RTTI); this game's has no vtable.
// Two of its objects (unnamed): "SnowCache" at 0x24 and "WorldConf" at 0x28.
class cAIUnknown24 {
public:
    void func_0021AA98();
    void func_0021B420(); // empty

    /* 0x000 */ tAIUnknown24 Unknown000[20]; // one for each surface type (descriptive)
};

class cAIUnknown28 {
public:
    void func_00257DC0();
    void func_00259028(); // empty

    /* 0x000 */ cAIUnknown2C Configs[13]; // descriptive name: one per course
};

class cCamControl;
class cDebugMenu;
class cGame;
void func_00188F68(cGame* game); // divides the screen between the views

class cGame : public cGameState {
public:
    cAIUnknown30* getBroadPhase() { return Unknown30; } // descriptive name
    // This game's functions (_Unknown/tu_00186EC8). The class has no virtual functions and no constructor here.
    void func_00186EC8(); // SSX Tricky's Init
    ~cGame(); // the end of a race (0x187A38)
    void func_00187E10(float brightness);
    bool func_00187D68(); // as func_00187CE8, without the replay
    int func_00187DC8();
    void func_00187DD8(int value);
    float func_00187E00();
    bool func_00188090(); // the split screen's direction option
    void func_001880A0(int value);
    void func_00188208(); // updates the views' cameras
    bool func_001880F0(int id); // whether the rider with this id is the one to follow
    void func_00188ED0(); // deletes the cameras
    void func_001890D0();
    int func_00189350(); // the view of the leading rider
    void func_00189730();
    void func_00189820();
    void func_00189BA8(); // updates the buckets
    void func_00188270();
    void func_00188D40(); // makes the cameras
    void func_00189438(); // gives the leading rider the first view
    void func_00189900(); // runs the race
    void func_00189C70(); // one frame
    void func_00189640(); // restarts the race (SSX Tricky's func_00180A10)
    bool func_00187CE8(); // true while the nodes must not update (the menu system is active, ...)
    void func_00180A10();
    bool func_0017F1F0(int id); // whether the rider with this id is the one to follow
    void func_00180030(); // makes the cameras
    void func_001802B8(); // deletes them
    void func_00180518(); // puts the view swapped by func_00180848 back
    int func_00180760(); // the view of the leader
    void func_00180848(); // swaps the leader's view with the first
    void func_00180C70();
    void func_00181638();
    bool func_0017F078();
    bool func_0017F0F8();
    void func_0017F168(int value);
    void func_0017F1A0(int value);
    bool func_0017F190();
    void func_0017F390();
    void func_001814C0();
    bool func_001815A0();
    void func_00181878();
    cBoarder* func_00189B78(int index);
    cCamControl* func_00181B68();
    t4Matrix* func_00181B70(int index);
    t3Vector func_00181B80(const t3Vector& point, int index);
    t4Matrix* func_00181C08();
    t4Matrix* func_00181C20(int index);
    cBxCamera* func_00181C30();
    cBxCamera* func_00181C48(int index);
    float func_00181C58();
    float func_00181C70(int index);
    void func_00181C80(float value);
    float func_00181C98();
    float func_00181CB0();
    cAIUnknownView* func_00181CC8();
    cAIUnknownView* func_00181CE0(int index);
    void func_00181CF0(int value);
    int func_00181CF8();
    cBoarder* func_00181D00(int index);
    cBoarder* func_00181D10();
    // The view being drawn and a view by its index. Inline is an inference: most of retail's uses add the index to the
    // object before the array's offset, which this gives and Views[index] written in place doesn't; the game's own
    // func_00180030 and func_00180518 only match with Views[index].
    tGameView* func_00181D28() { return &Views[CurrentView]; }
    tGameView* func_00181D40(int index) { return &Views[index]; }
    void func_00181D60();
    // ai/ai's copies (inline in the original).
    void func_001036F0(); // back to the views the race uses
    void func_00103700(); // one view
    int func_00181D70();
    int func_00181D78();
    cFont* func_00181D80();
    cFont* func_00181D90();
    void func_00181DA0();
    void func_00181DA8();
    int func_00181DB8();
    float func_00181DC0();
    int func_00181DC8();
    void func_00181DD0(int value);
    int func_00181DD8();

    // This game's layout, read from func_00186EC8 (SSX Tricky's Init) and the debug menus. The members keep the
    // names they have in SSX Tricky's class, where their offsets are in the names; this game has no vtable
    // pointer, no bool at 0x0C and no video stream manager, and keeps its two fonts here.
    /* 0x08 */ int Unknown10; // the course's index
    /* 0x0C */ cAIWorld* Unknown14;
    /* 0x10 */ cPreAI* PreAI; // descriptive name
    /* 0x14 */ cAI* Unknown1C; // the AI manager
    /* 0x18 */ cPostAI* PostAI; // descriptive name
    /* 0x1C */ cAIUnknown24* Unknown24;
    /* 0x20 */ cAIUnknown28* Unknown28;
    /* 0x24 */ cAIUnknown2C* Unknown2C;
    /* 0x28 */ cAIUnknown30* Unknown30;
    /* 0x2C */ cLessonMan* LessonMan;
    /* 0x30 */ cOverlayMan* Unknown38;
    /* 0x34 */ void* Unknown3C; // the fence and flag mesh object (what func_001BFCA0 makes)
    /* 0x38 */ cReplay* Unknown40; // the replay
    /* 0x3C */ int Unknown48; // set while the debug menu's "AI Paused" is on
    /* 0x40 */ int Unknown50;
    /* 0x44 */ bool Unknown54; // set to leave the race
    /* 0x48 */ tRGB Unknown5C; // the colour the screen is cleared to
    /* 0x54 */ int Unknown68; // the view func_00189438 swapped with the first
    /* 0x58 */ cFont* TitleFont; // descriptive names: data/fonts/title.sfn and menu.sfn (in the application in
    /* 0x5C */ cFont* MenuFont;  // SSX Tricky)
    /* 0x60 */ int Unknown6C;
    /* 0x64 */ float Unknown70;
    /* 0x68 */ bool DynamicLOD; // descriptive name, from the debug menu's caption (this game only)
    /* 0x6C */ float Unknown6C_; // this game only; 1.0 when a race starts
    /* 0x70 */ bool Unknown74; // whether snow falls (the debug menu)
    /* 0x74 */ float Unknown78;
    /* 0x78 */ char Unknown7C[4];
    /* 0x7C */ void* Unknown7C_; // this game only: a 0x88-byte object (func_001D7CE8)
    /* 0x80 */ cParticleMan* ParticleMan;
    /* 0x84 */ cCamControl* CamControl; // descriptive name
    /* 0x88 */ char Unknown88[8];
    /* 0x90 */ tGameView Views[4];
    /* 0x290 */ int CurrentView;
    /* 0x294 */ int Unknown294;
    /* 0x298 */ int Unknown298; // how many views are in use
    /* 0x29C */ int Unknown29C; // the split screen's direction (the debug menu)
    /* 0x2A0 */ cDebugMenu* DebugMenu; // descriptive name
};

#endif /* MAIN_GAME_H */
