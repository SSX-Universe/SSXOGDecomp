// The front-end module (fe/fe3dmodule): it holds the front end's fonts, lists and two riders and makes the screens.
// Class, file and member names are descriptive. Size 0x4F8 (the `new ("Front End")` of bx/appman); constructor
// 0x165B58, destructor 0x165D08. SSX Tricky's counterpart by role is fe/fe3dscene's cFE3D; no code match.
#ifndef FE_FE3DMODULE_H
#define FE_FE3DMODULE_H

#include "ai/asyncbigfile.h"
#include "animation/riderload.h"
#include "fe/fe3dscreen.h"
#include "render/font.h"

// The riders' loader as the module holds it: made and purged with it. Descriptive name.
struct cFE3DLoader : tUnknown1E8970 {
    cFE3DLoader() { init(); }
    ~cFE3DLoader() { func_001E9510(this, 2); }
};

struct tFE3DModule {
    /* 0x000 */ int Unknown0; // set when the front end is to be left
    /* 0x004 */ int Unknown4; // what it was left with
    /* 0x008 */ int Unknown8; // the frame last drawn
    /* 0x00C */ float UnknownC; // the frame rate
    /* 0x010 */ cMemoryBigFile Unknown10; // the riders' models
    /* 0x028 */ cMemoryBigFile Unknown28; // their textures
    /* 0x040 */ cFE3DLoader Unknown40;
    /* 0x350 */ char Unknown350;
    /* 0x351 */ char Unknown351;
    /* 0x354 */ int Unknown354;
    /* 0x358 */ int Unknown358;
    /* 0x35C */ char Unknown35C[0x4];
    /* 0x360 */ int Unknown360; // a sound handle, -1 for none
    /* 0x364 */ cBoarder* Unknown364[2]; // the two players' riders
    /* 0x36C */ float Unknown36C; // the camera's field of view
    /* 0x370 */ int Unknown370;
    /* 0x374 */ float Unknown374; // the camera's place
    /* 0x378 */ float Unknown378;
    /* 0x37C */ float Unknown37C;
    /* 0x380 */ float Unknown380; // and angles
    /* 0x384 */ float Unknown384;
    /* 0x388 */ float Unknown388;
    /* 0x38C */ float Unknown38C;
    /* 0x390 */ float Unknown390;
    /* 0x394 */ int Unknown394;
    /* 0x398 */ char Unknown398[0xC];
    /* 0x3A4 */ int Unknown3A4;
    /* 0x3A8 */ char Unknown3A8[0x20];
    /* 0x3C8 */ int Unknown3C8;
    /* 0x3CC */ cFont Unknown3CC; // smlfont
    /* 0x400 */ cFont Unknown400; // locale
    /* 0x434 */ cFont Unknown434; // fehemi
    /* 0x468 */ int Unknown468; // the HUD's texture
    /* 0x46C */ int Unknown46C; // the player
    /* 0x470 */ int Unknown470;
    /* 0x474 */ int Unknown474[2];
    /* 0x47C */ int Unknown47C[2];
    /* 0x484 */ int Unknown484; // whether to draw
    /* 0x488 */ cFE3DScreen* UnknownScreen488; // the screen being shown
    /* 0x48C */ cFE3DScreen* UnknownScreen48C; // the next one
    /* 0x490 */ int Unknown490;
    /* 0x494 */ int Unknown494;
    /* 0x498 */ cFE3DList Unknown498; // the camera's nodes
    /* 0x4B8 */ char Unknown4B8[0x4];
    /* 0x4BC */ int Unknown4BC;
    /* 0x4C0 */ char Unknown4C0[0x4];
    /* 0x4C4 */ char* Unknown4C4;
    /* 0x4C8 */ cFE3DList Unknown4C8; // the screen's objects
    /* 0x4E8 */ char Unknown4E8[0x4];
    /* 0x4EC */ int Unknown4EC; // the state of the change of screens
    /* 0x4F0 */ float Unknown4F0; // the fade
    /* 0x4F4 */ int Unknown4F4;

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
    void setNextScreen(int screen, int unknown494);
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
    void func_00168030();
//@methods tFE3DModule
};

#endif /* FE_FE3DMODULE_H */
