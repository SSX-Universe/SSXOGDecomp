// The front-end module (fe/fe3dmodule): it holds the front end's fonts, lists and two riders and makes the screens.
// Class, file and member names are descriptive. Size 0x4F8 (the `new ("Front End")` of bx/appman); constructor
// 0x165B58, destructor 0x165D08. SSX Tricky's counterpart by role is fe/fe3dscene's cFE3D; no code match.
#ifndef FE_FE3DMODULE_H
#define FE_FE3DMODULE_H

#include "ai/asyncbigfile.h"
#include "animation/riderload.h"
#include "camera/camera.h"
#include "fe/fe3dscreen.h"
#include "render/font.h"

// Descriptive names: how far the change of screens is (tFE3DModule::FadeState).
enum tFEFadeState {
    kFEFade_In = 0,
    kFEFade_Out = 1, // the next screen is made at its end
    kFEFade_Done = 2,
    kFEFade_Restart = 3 // starts to fade in
};

// Descriptive names: what playScreenMusic tells the music, by the screen that comes next.
enum tFEMusicEvent {
    kFEMusic_Start = 0,
    kFEMusic_Mode = 1,
    kFEMusic_TrackSelect = 2,
    kFEMusic_CharSelect = 3,
    kFEMusic_Options = 4,
    kFEMusic_Other = 5
};

struct tFE3DModule {
    /* 0x000 */ int IsExitRequested; // set when the front end is to be left
    /* 0x004 */ int Result; // what it was left with
    /* 0x008 */ int LastFrame; // TimerTick when the last frame was drawn
    /* 0x00C */ float FrameRate; // the frame rate
    /* 0x010 */ cMemoryBigFile ModelFile; // the riders' models
    /* 0x028 */ cMemoryBigFile TextureFile; // their textures
    /* 0x040 */ cAsyncBdrLoad RiderLoader; // the riders' loader
    /* 0x350 */ char Unknown350; // these two are only cleared
    /* 0x351 */ char Unknown351;
    /* 0x354 */ int MusicEvent; // a tFEMusicEvent, -1 before the first
    /* 0x358 */ int Unknown358; // only cleared
    /* 0x35C */ char Unknown35C[0x4]; // nothing uses these four bytes, or those at 0x4B8, 0x4C0 and 0x4E8
    /* 0x360 */ int EventSound; // a sound handle, -1 for none
    /* 0x364 */ cBoarder* Riders[2]; // the two players' riders
    /* 0x36C */ float FieldOfView; // the camera's field of view
    /* 0x370 */ int Unknown370; // set to 1, never read
    /* 0x374 */ tCamShot Camera; // where the view stands and looks
    /* 0x3CC */ cFont SmallFont; // smlfont
    /* 0x400 */ cFont LocaleFont; // locale
    /* 0x434 */ cFont MenuFont; // fehemi
    cFont* getFont() { return &MenuFont; } // descriptive name
    /* 0x468 */ int HUDTexture; // the HUD's texture
    /* 0x46C */ int Player; // the player
    /* 0x470 */ int HasSecondPlayer; // 1 with two players
    /* 0x474 */ int Unknown474[2]; // by player; only cleared
    /* 0x47C */ int HasChosenRider[2]; // set when the player chooses a rider, cleared on the way back; nothing reads it
    /* 0x484 */ int DrawEnabled; // whether to draw
    /* 0x488 */ cFE3DScreen* CurrentScreen; // the screen being shown
    /* 0x48C */ cFE3DScreen* NextScreen; // the next one
    /* 0x490 */ int RestoredEntry; // the entry that the cursor goes to on the way back, else -1
    /* 0x494 */ int NextPlayer; // the player that the next screen is for
    /* 0x498 */ cFE3DList CameraNodes; // the camera's nodes
    /* 0x4B8 */ char Unknown4B8[0x4];
    /* 0x4BC */ int Unknown4BC; // only cleared
    /* 0x4C0 */ char Unknown4C0[0x4];
    /* 0x4C4 */ char* Unknown4C4; // freed with the front end; nothing sets it
    /* 0x4C8 */ cFE3DList Objects; // the screen's objects
    /* 0x4E8 */ char Unknown4E8[0x4];
    /* 0x4EC */ int FadeState; // a tFEFadeState
    /* 0x4F0 */ float Fade; // the fade
    /* 0x4F4 */ int FadesToWhite; // otherwise the picture darkens

    tFE3DModule();
    ~tFE3DModule();
    int run();
    void pushHistory();
    void updateAudio();
    void func_001681A8(); // empty; run calls it for every input step
    void playEventSound(int event);
    void getNextScreen(int* a, int* b);
    int getRiderId(int player);
    void requestExit();
    void goForward();
    void activateNextScreen();
    cFE3DScreen* createScreen(int screen);
    void setNextScreen(int screen, int player);
    void resetHistory();
    void initCamera();
    void playBackSound();
    void popHistory();
    void playScreenMusic();
    void goBack();
    void unloadFrontEnd();
    void returnToScreen(int screen);
    void switchScreen();
    void checkSecondPlayerJoin();
    void updateCamera();
    void updateObjects();
    void func_001686C0(cFont* font); // does nothing
    void playForwardSound();
    void stopCharacterSound();
//@methods tFE3DModule
};

void getTweenTime(float* value, float* period);
void restoreTweenTime(float value, float period);
void shiftTweenTime(float delta, float period);
bool isInTweenWindow(float x, float length, float rate);
float tweenFloat(float from, float to);

#endif /* FE_FE3DMODULE_H */
