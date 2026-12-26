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

// One course's settings (SSX Tricky's cCourseConf, intersect/worldconf.h; the member names are its). The game keeps a
// pointer to the current one at 0x24. Size 0x7C: this game's layout, as initCourseConfigs fills it (Tricky's record is
// 0x94 bytes, the same up to here). The colours are 0 to 255.
class cCourseConf {
public:
    /* 0x00 */ int SunEnabled;
    /* 0x04 */ int RayRed; // the sun's rays
    /* 0x08 */ int RayGreen;
    /* 0x0C */ int RayBlue;
    /* 0x10 */ float RayAlpha;
    /* 0x14 */ float SunSize;
    /* 0x18 */ int SunRed;
    /* 0x1C */ int SunGreen;
    /* 0x20 */ int SunBlue;
    /* 0x24 */ float SunAlpha;
    /* 0x28 */ float SunHeading; // degrees
    /* 0x2C */ float SunPitch;   // degrees
    /* 0x30 */ float SunDistance;
    /* 0x34 */ float HaloSize;       // the least size of a light's second square, as a factor of its size
    /* 0x38 */ float TurnedHaloSize; // the same for the third, which turns with its place on the screen
    /* 0x3C */ float HaloAlphas[3];  // one per square
    /* 0x48 */ int ScreenColour[3];  // the colour the screen is cleared to
    /* 0x54 */ float SnowChance;     // how likely it is to snow, 0 to 1
    /* 0x58 */ float Unknown58;
    /* 0x5C */ float HaloDistance; // lights further away have no flare; it fades out from half of this
    /* 0x60 */ float FarClip;      // how far the view reaches
    /* 0x64 */ float SplitFarClip; // the same on a split screen
    /* 0x68 */ int HasMipSettings; // whether the four settings below are used
    /* 0x6C */ float MipDistance;  // from here on the textures' smaller versions are drawn
    /* 0x70 */ int MipShift;       // how quickly they get smaller beyond it
    /* 0x74 */ float SplitMipDistance;
    /* 0x78 */ int SplitMipShift;
};
// The record getters at 0x181D28 and 0x181D40 use a base of 0x90 and a stride of 0x80.
// The terrain and camera routines take the view starting 0x20 bytes into that record.
class cRenderView {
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
    /* 0x10 */ cBxCamera* Camera;
    /* 0x14 */ cBoarder* Boarder;
    /* 0x20 */ cRenderView View;

    tGameView() {}
    // Retail copies a view field by field, down to the members of View (func_00180518, func_00180848).
    tGameView(const tGameView& v) : Window(v.Window)
    {
        Camera = v.Camera;
        Boarder = v.Boarder;
        View.Position = v.View.Position;
        View.Matrix = v.View.Matrix;
        View.Unknown50 = v.View.Unknown50;
        View.Unknown54 = v.View.Unknown54;
        View.Unknown58 = v.View.Unknown58;
    }
    tGameView& operator=(const tGameView& v)
    {
        Window = v.Window;
        Camera = v.Camera;
        Boarder = v.Boarder;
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

// One surface's settings, as init fills them (the table the game keeps at 0x1C). Size 0x60.
struct tSurfData {
    /* 0x00 */ float Gravity; // the gravity (SSX 3's Gravity)
    /* 0x04 */ float Unknown04; // the three terms of the friction, by speed
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Dig; // how well an edge digs in (SSX 3's Dig)
    /* 0x14 */ float AirHeight; // degrees
    /* 0x18 */ float PowderDepth1G; // how high over the snow the rider is in the air (SSX 3's AirHeight)
    /* 0x1C */ float PowderDepth3G;
    /* 0x20 */ float PowderDamping; // the snow's damping (SSX 3's PowderDamping)
    /* 0x24 */ float RideHeight;
    /* 0x28 */ float Unknown28; // km/h (SSX 3's AutoBoostSpeed)
    /* 0x2C */ float AutoBoostFactor; // SSX 3's AutoBoostFactor
    /* 0x30 */ float Unknown30; // the spray: rate, size, shortest and longest life
    /* 0x34 */ float Unknown34;
    /* 0x38 */ float Unknown38;
    /* 0x3C */ float Unknown3C;
    /* 0x40 */ int Unknown40; // the spray's texture index
    /* 0x44 */ float Unknown44; // the spray's grey, lightening and opacity
    /* 0x48 */ float Unknown48;
    /* 0x4C */ float Unknown4C;
    /* 0x50 */ int Unknown50; // the spray's blend mode
    /* 0x54 */ float StripOpacity;
    /* 0x58 */ float StripTilt;
    /* 0x5C */ float StripPush;
};

// The running game. In SSX Tricky it is cGameState at 0 and cGameModule at 8 (RTTI); this game's has no vtable.
// Two of its objects (unnamed): "SnowCache" at 0x1C and "WorldConf" at 0x20.
class cSurfPropCache {
public:
    void init();
    void func_0021B420(); // empty

    /* 0x000 */ tSurfData Unknown000[18]; // one for each surface type (descriptive)
};

class cWorldConf {
public:
    void func_00257DC0();
    void func_00259028(); // empty
    // Descriptive name.
    cCourseConf* getConfig(int course)
    {
        ASSERT(static_cast<unsigned int>(course) < 11);
        return &Configs[course];
    }

    /* 0x000 */ cCourseConf Configs[11]; // descriptive name: one per course
};

class cCamControl;
class cEffectsLoader;
class cDebugMenu;
class cGame;
void divideScreen(cGame* game); // divides the screen between the views

class cGame : public cGameState {
public:
    cOverlapMan* getBroadPhase() { return OverlapMan; } // descriptive name
    // This game's functions (main/game). The class has no virtual functions and no constructor here.
    void Init(); // SSX Tricky's Init
    ~cGame(); // the end of a race (0x187A38)
    void setBrightness(float brightness);
    bool isPausedOrInMenu(); // as isPaused, without the replay
    int getHUDDetail();
    void setHUDDetail(int value);
    float getBrightness();
    bool getSplitMode(); // the split screen's direction option
    void setSplitMode(int value);
    void restartCameras(); // updates the views' cameras
    bool isFocusRider(int id); // whether the rider with this id is the one to follow
    void deleteViews(); // deletes the cameras
    void resetViews();
    int getLeader(); // the view of the leading rider
    void restartRiders();
    void finishInit();
    void updateBuckets(); // updates the buckets
    void updateViews();
    void createViews(); // makes the cameras
    void showLeaderFirst(); // gives the leading rider the first view
    void run(); // runs the race
    void updateGame(); // one frame
    void restart(); // restarts the race (SSX Tricky's func_00180A10)
    bool isPaused(); // true while the nodes must not update (the menu system is active, ...)
    void func_00180A10();
    bool func_0017F1F0(int id); // whether the rider with this id is the one to follow
    void func_00180030(); // makes the cameras
    void func_001802B8(); // deletes them
    void func_00180518(); // puts the view swapped by func_00180848 back
    int func_00180760(); // the view of the leader
    void func_00180848(); // swaps the leader's view with the first
    void func_00180C70();
    void inputCheckExact();
    bool func_0017F078();
    bool func_0017F0F8();
    void func_0017F168(int value);
    void func_0017F1A0(int value);
    bool func_0017F190();
    void func_0017F390();
    void func_001814C0();
    bool func_001815A0();
    void func_00181878();
    cBoarder* getRider(int index);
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
    cRenderView* func_00181CC8();
    cRenderView* func_00181CE0(int index);
    void func_00181CF0(int value);
    int func_00181CF8();
    cBoarder* func_00181D00(int index);
    cBoarder* func_00181D10();
    // The view being drawn and a view by its index. Inline is an inference: most of retail's uses add the index to the
    // object before the array's offset, which this gives and Views[index] written in place doesn't; the game's own
    // func_00180030 and func_00180518 only match with Views[index].
    tGameView* parseButtons() { return &Views[CurrentView]; }
    tGameView* func_00181D40(int index) { return &Views[index]; }
    void func_00181D60();
    // ai/ai's copies (inline in the original).
    void restoreViews(); // back to the views the race uses
    void useOneView(); // one view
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

    // This game's layout, read from Init (SSX Tricky's Init) and the debug menus: it has no vtable pointer,
    // no bool at 0x0C and no video stream manager, and keeps its two fonts here. An Unknown member is named after
    // its offset in this game.
    /* 0x08 */ int CourseIndex; // the course's index
    /* 0x0C */ cAIWorld* AIWorld;
    /* 0x10 */ cPreAI* PreAI; // descriptive name
    /* 0x14 */ cAI* AI; // the AI manager
    /* 0x18 */ cPostAI* PostAI; // descriptive name
    /* 0x1C */ cSurfPropCache* SnowCache;
    /* 0x20 */ cWorldConf* WorldConf;
    /* 0x24 */ cCourseConf* CourseConf;
    /* 0x28 */ cOverlapMan* OverlapMan;
    /* 0x2C */ cLessonMan* LessonMan;
    /* 0x30 */ cOverlayMan* OverlayMan;
    /* 0x34 */ class cUnknownGame34* Unknown34; // the fence and flag meshes (object/railmannode.h)
    /* 0x38 */ cReplay* Replay; // the replay
    /* 0x3C */ int AIPaused; // set while the debug menu's "AI Paused" is on
    /* 0x40 */ int UpdatesSinceAudio;
    /* 0x44 */ bool IsLeaving; // set to leave the race
    /* 0x48 */ tRGB ClearColour; // the colour the screen is cleared to
    /* 0x54 */ int LeaderView; // the view showLeaderFirst swapped with the first
    /* 0x58 */ cFont* TitleFont; // descriptive names: data/fonts/title.sfn and menu.sfn (in the application in
    /* 0x5C */ cFont* MenuFont;  // SSX Tricky)
    /* 0x60 */ int LastDrawTick;
    /* 0x64 */ float FrameRate;
    /* 0x68 */ bool DynamicLOD; // descriptive name, from the debug menu's caption (this game only)
    /* 0x6C */ float Unknown6C; // this game only; 1.0 when a race starts
    /* 0x70 */ bool IsSnowing; // whether snow falls (the debug menu)
    /* 0x74 */ float SnowDensity;
    /* 0x78 */ char Unknown78[4];
    /* 0x7C */ cEffectsLoader* EffectsLoader; // the particle and effect textures (visualfx/effectsloader.h)
    /* 0x80 */ cParticleMan* ParticleMan;
    /* 0x84 */ cCamControl* CamControl; // descriptive name
    /* 0x88 */ char Unknown88[8];
    /* 0x90 */ tGameView Views[4];
    /* 0x290 */ int CurrentView;
    /* 0x294 */ int UsualNumViews;
    /* 0x298 */ int NumViews; // how many views are in use
    /* 0x29C */ int SideBySide; // the split screen's direction (the debug menu)
    /* 0x2A0 */ cDebugMenu* DebugMenu; // descriptive name
};

#endif /* MAIN_GAME_H */
