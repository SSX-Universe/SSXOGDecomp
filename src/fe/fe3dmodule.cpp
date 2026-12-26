// The front-end module: loads the front end's fonts and data and makes the screens by name ("FE3DStartScreen"
// ... "FE3DLoadScreen"). Evidence: strings, the screen factory 0x167648. Role of SSX Tricky's fe/fe3dscene
// (cFE3D); no code match.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
#include "render/graphicsman.h"
#include "sound/bxaudio.h"
#include "bxassert.h"
#include "fe/fe3dscreen.h"
#include "fe/fe3dmodule.h"
#include "ai/ai.h"
#include "main/gametable.h"
#include "math/eamath.h"
#include "render/2drender.h"
extern cGameData gGameData;
void setTweenTime(float value, float period);
extern float gTweenTime;
extern float gTweenPeriod;
extern int gFE3DHistoryCount;
#include "input/padcache.h"
#include "sound/musicsys.h"
extern cBXAudio* gpBXAudio;
extern cPadCache gPadCache;
struct tFE3DHistory { // a screen to go back to; descriptive name
    int Screen;
    int Selected;
    int Player;
};
extern tFE3DHistory gFE3DHistory[];
extern cGraphicsMan gGraphicsMan;
extern "C" void freeCourse(cCourseData* table);
extern "C" void lessonManSetViewportPerspective(cGraphicsMan* graphics, float fov, float zNear, float zFar);
t3Vector matrixToAngles(const tDrawMatrix* matrix);
float arcTangent2(float y, float x);
void wrapAngle(float* angle);
t3Vector wrapEulerAngles(float* angles);
float fCos(float angle);
extern "C" int SNDover(int handle);
extern "C" int SNDautovol(int handle, int fadetime, int volume);
extern "C" float fmodf(float x, float y);
#include "filesys.h"
#include "animation/animbank.h"
#include "render/font.h"
#include "render/ps2graphicsman.h"
#include "math/vector.h"
#include "world/coursedata.h"
#include "ai/asyncbigfile.h"
#include "math/matrix.h"
#include "bx/appman.h"
#include "animation/riderload.h"
extern c2DRender gShapeRenderer;
extern int gStartMoviesPlayed;
void blankForMovie();
void restoreAfterMovie();
int playMovie(const char* name);
void debug_printf(const char* format, ...);
extern "C" void loadCourse(cCourseData* table, int index);
void listGroupsNear(cCourseData* table, const t4Vector& position, int count);
extern "C" {
void loadFrontEnd(tFE3DModule* module);
void renderFrontEnd(tFE3DModule* module);
int SYNCTASK_run(int mode);
int MEM_totalunused(void);
extern "C" void* SHAPE_findentry(void* file, const char* name);
cBoarder* __8cBoarder(void* memory);
}
t3Vector matrixToAnglesInYZX(const tDrawMatrix* matrix);
float hermite(float from, float to, float fromSlope, float toSlope, float amount);
extern "C" void lessonManApplyView(cGraphicsMan* graphics);
extern "C" void PopViewport(cGraphicsMan* manager);
extern "C" void renderObjectList(cFE3DList* list, tLightMats* lights);
extern "C" void clipGroups(cCourseData* table, const t4Vector& position, float distance);
void setLightMats(tLightMats* lights, const t4Vector& ambient, const t4Vector& direction0, const t4Vector& colour0,
                   const t4Vector& direction1, const t4Vector& colour1, const t4Vector& direction2,
                   const t4Vector& colour2);
extern "C" unsigned int fptoui(float value);
// cFont::text(int, int, const char*, ...) under its symbol: a call with a double as the fourth argument would pick the
// overload that takes a scale.
extern "C" void text__5cFontiiPCce(cFont* font, int x, int y, const char* format, ...);
#endif

INCLUDE_ASM("fe/fe3dmodule", setTweenClock__11cFE3DScreenf);
#ifdef SKIP_ASM
// Sets the screens' clock to this one's age, with a period of two weeks: longer than any screen is up.
void cFE3DScreen::setTweenClock(float now)
{
    setTweenTime(now - StartTime, 1209600.0f);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", setTweenTime__Fff);
#ifdef SKIP_ASM
// The time that the functions below work with, and the time that a change from one value to the other takes.
void setTweenTime(float value, float period)
{
    gTweenTime = value;
    gTweenPeriod = period;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", isInTweenWindow__Ffff);
#ifdef SKIP_ASM
// Whether the time is in the window that starts at x and is length * rate long; a rate of 0 is a window with no end.
bool isInTweenWindow(float x, float length, float rate)
{
    if (rate == 0.0f) {
        if (x <= gTweenTime) {
            return true;
        }
    } else if (x <= gTweenTime && gTweenTime < x + length * rate) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", getTweenTime__FPfT0);
#ifdef SKIP_ASM
void getTweenTime(float* value, float* period)
{
    *value = gTweenTime;
    *period = gTweenPeriod;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", restoreTweenTime__Fff);
#ifdef SKIP_ASM
void restoreTweenTime(float value, float period)
{
    gTweenTime = value;
    gTweenPeriod = period;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", shiftTweenTime__Fff);
#ifdef SKIP_ASM
// Moves the time back by delta and wraps it into the period.
void shiftTweenTime(float delta, float period)
{
    gTweenTime -= delta;
    float value = fmodf(gTweenTime, period);
    gTweenPeriod = period;
    gTweenTime = value;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", getTweenValue__Fv);
#ifdef SKIP_ASM
float getTweenValue()
{
    return gTweenTime;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", tweenFloat__Fff);
#ifdef SKIP_ASM
// The value at the time now, from one to the other in a period.
float tweenFloat(float from, float to)
{
    return (to - from) * gTweenTime / gTweenPeriod + from;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", tweenInt__Fii);
#ifdef SKIP_ASM
// The same for a whole number.

int tweenInt(int from, int to)
{
    return static_cast<int>((to - from) * gTweenTime / gTweenPeriod) + from;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", __11tFE3DModule);
#ifdef SKIP_ASM
// The front-end module's constructor: its archives, fonts and lists, and the riders' two big files.
tFE3DModule::tFE3DModule()
{
    Player = 0;
    CameraNodes.init();
    Objects.init();
    Unknown351 = 0;
    Unknown350 = 0;
    FieldOfView = 0.7853982f;
    Camera.Position = t3Vector(0.0f, -5000.0f, 5000.0f);
    NextScreen = 0;
    gPS2GraphicsMan.Widescreen = kFalse;
    CurrentScreen = 0;
    Camera.Yaw = 0.0f;
    Camera.Pitch = 0.0f;
    Camera.Roll = 0.0f;
    Fade = 0.0f;
    Unknown358 = 0;
    Unknown4BC = 0;
    FadeState = kFEFade_In;
    HasChosenRider[0] = 0;
    HasChosenRider[1] = 0;
    Unknown474[0] = 0;
    Unknown474[1] = 0;
    HasSecondPlayer = 0;
    FadesToWhite = 1;
    MusicEvent = -1;
    EventSound = -1;
    Unknown370 = 1;
    DrawEnabled = 1;
    Camera.FieldOfView = 0.7853982f;
    TextureFile.open("data/char/texps2.big", 0x10);
    ModelFile.open("data/char/mdlps2hi.big", 0x10);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", _$_11tFE3DModule);
#ifdef SKIP_ASM
// Leaves the screens, stops the sound and frees the riders.
tFE3DModule::~tFE3DModule()
{
    if (CurrentScreen) {
        CurrentScreen->deactivate();
        delete CurrentScreen;
        CurrentScreen = 0;
    }
    if (NextScreen) {
        NextScreen->deactivate();
        delete NextScreen;
        NextScreen = 0;
    }
    unloadFrontEnd();
    gpBXAudio->FrontEndPurge();
    for (int i = 0; i < 2; i++) {
        delete Riders[i];
    }
    TextureFile.close();
    ModelFile.close();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", run__11tFE3DModule);
#ifdef SKIP_ASM
// The front end's loop: loads it, plays the two films the first time, picks the screen to start with, then takes the
// pads' input and draws until a screen asks to leave. Returns Result.
int tFE3DModule::run()
{
    if (gGameData.NextModule & kNext_Start) {
        gApplication.setReadsPads(1);
        gApplication.setReadsPads(0);
    }
    loadFrontEnd(this);
    ASSERT(!(gGameData.NextModule & kNext_Race));
    IsExitRequested = 0;
    Result = 0;
    if (!gStartMoviesPlayed) {
        gStartMoviesPlayed = 1;
        gApplication.endLoadModule();
        blankForMovie();
        playMovie("data/video/big_5_7.mpc");
        gApplication.setReadsPads(1);
        playMovie("data/video/ssx_5_7.mpc");
        gApplication.setReadsPads(0);
        restoreAfterMovie();
    }
    gpBXAudio->FrontEndLoad();
    int flags = gGameData.NextModule;
    if (flags & kNext_CharCustom) {
        returnToScreen(kFEScreen_CharCustom);
    } else if (flags & kNext_TrackSelect) {
        gGameData.Roster.Mode = kGameModeCircuitRace;
        returnToScreen(kFEScreen_TrackSelect);
    } else {
        resetHistory();
        cFE3DScreen* screen = createScreen(kFEScreen_Start);
        CurrentScreen = screen;
        screen->activate();
    }
    gApplication.endLoadModule();
    gGraphicsMan.ModuleUploadTextures();
    gApplication.setReadsPads(1);
    LastFrame = gApplication.TimerTick;
    int first = 1;
    while (1) {
        gAnimBankMan.updateStreaming();
        do {
            while (!IsExitRequested && gPadCache.GetInputs()) {
                func_001681A8();
                first = 0;
                if (FadeState != kFEFade_Out) {
                    CurrentScreen->readInput(-1);
                    CurrentScreen->readInput(0);
                    CurrentScreen->readInput(1);
                    int result = CurrentScreen->process();
                    if (result == kFEAnswer_Forward) {
                        goForward();
                        FadeState = kFEFade_Out;
                        CurrentScreen->restartTween();
                    } else if (result == kFEAnswer_Back) {
                        goBack();
                        FadeState = kFEFade_Out;
                        CurrentScreen->restartTween();
                    }
                }
                CurrentScreen->animate();
            }
        } while (!IsExitRequested && (first || !gPS2GraphicsMan.IsFrameReady()));
        if (IsExitRequested) {
            break;
        }
        updateAudio();
        SYNCTASK_run(0);
        renderFrontEnd(this);
    }
    gApplication.setReadsPads(0);
    return Result;
}


#endif

INCLUDE_ASM("fe/fe3dmodule", arcTangent2__Fff);
#ifdef SKIP_ASM
// The angle of (x, y): an arc tangent over all four quarters.
float arcTangent2(float y, float x)
{
    return EA::Math::fATan2(y, x);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", wrapAngle__FPf);
#ifdef SKIP_ASM
// Wraps the angle into -pi..pi, in place.
void wrapAngle(float* angle)
{
    float a = *angle;
    if (3.1415927f <= a) {
        float turn = 6.2831855f;
        *angle = a - static_cast<int>((a + 3.1415927f) * 0.5f / 3.1415927f) * turn;
    } else if (a < -3.1415927f) {
        float turn = 6.2831855f;
        *angle = a + static_cast<int>((3.1415927f - a) * 0.5f / 3.1415927f) * turn;
    }
}
#endif

INCLUDE_ASM("fe/fe3dmodule", wrapEulerAngles__FPf);
#ifdef SKIP_ASM
// The same rotation with its second angle brought within a quarter turn.
t3Vector wrapEulerAngles(float* angles)
{
    wrapAngle(&angles[1]);
    float y = angles[1];
    if (1.5707964f <= y) {
        angles[1] = 3.1415927f - y;
        angles[0] += 3.1415927f;
        angles[2] += 3.1415927f;
    } else if (y < -1.5707964f) {
        angles[0] += 3.1415927f;
        angles[1] = -y - 3.1415927f;
        angles[2] += 3.1415927f;
    }
    wrapAngle(&angles[0]);
    wrapAngle(&angles[2]);
    return *reinterpret_cast<t3Vector*>(angles);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", matrixToAngles__FPC11tDrawMatrix);
#ifdef SKIP_ASM
// The matrix's rotation as three angles.
t3Vector matrixToAngles(const tDrawMatrix* matrix)
{
    const float* m = reinterpret_cast<const float*>(matrix);
    t3Vector v;
    v.Vector.Z = arcTangent2(m[1], -m[0]);
    float c = fCos(v.Vector.Z);
    float y = arcTangent2(c * m[2], m[0]);
    float middle = c < 0.0f ? y + 3.1415927f : y + 0.0f;
    v.Vector.Y = middle;
    v.Vector.X = arcTangent2(m[6], -m[10]);
    float angles[3];
    angles[0] = v.Vector.X;
    angles[1] = v.Vector.Y;
    angles[2] = v.Vector.Z;
    return wrapEulerAngles(angles);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", matrixToAnglesInYZX__FPC11tDrawMatrix);
#ifdef SKIP_ASM
// The same, taking the rotation's axes in another order.
t3Vector matrixToAnglesInYZX(const tDrawMatrix* matrix)
{
    const float* m = reinterpret_cast<const float*>(matrix);
    t3Vector v;
    v.Vector.Z = arcTangent2(m[4], m[0]);
    float c = fCos(v.Vector.Z);
    float y = arcTangent2(-c * m[8], m[0]);
    float middle = c < 0.0f ? y + 3.1415927f : y + 0.0f;
    v.Vector.Y = middle;
    v.Vector.X = arcTangent2(m[9], m[10]);
    float angles[3];
    angles[0] = v.Vector.X;
    angles[1] = v.Vector.Y;
    angles[2] = v.Vector.Z;
    return wrapEulerAngles(angles);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", renderFrontEnd);
#ifdef SKIP_ASM
// Descriptive names, inferred: inlines of the original.
static inline float clampColour(float value, float max)
{
    if (value < 0.0f) {
        return 0.0f;
    }
    if (value > max) {
        return max;
    }
    return value;
}
static inline void setFade(cPS2GraphicsMan* graphics, float fade)
{
    graphics->RGBAScale[3] = static_cast<unsigned int>((1.0f - clampColour(fade, 1.0f)) * 128.0f);
}
static inline void setClearColour(cPS2GraphicsMan* state, tRGB colour)
{
    state->ScreenClearColour = static_cast<unsigned int>(colour.R * 255.0f) |
                         (static_cast<unsigned int>(colour.G * 255.0f) << 8) |
                         (static_cast<unsigned int>(colour.B * 255.0f) << 16);
}
// Draws a frame of the front end: the camera from the node the module's list is at, the screen's scene and its own
// things, the flat layer over it, and the fade in, out, or the flash of the screen change.
extern "C" void renderFrontEnd(tFE3DModule* module)
{
    int frames = gApplication.TimerTick - module->LastFrame;
    module->LastFrame = gApplication.TimerTick;
    float& rate = module->FrameRate;
    if (frames > 0) {
        rate = rate * 0.95f + 60.0f / frames * 0.05f;
    }
    if (frames >= 3) {
        frames = 2;
    }
    if (!module->DrawEnabled) {
        return;
    }
    float width = gGraphicsMan.getWidth();
    float height = gGraphicsMan.getHeight();
    gGraphicsMan.SetViewportWindow(0.0f, 0.0f, width, height);
    lessonManSetViewportPerspective(&gGraphicsMan, module->FieldOfView, 1.0f, 7500.0f);
    t3Vector angles = matrixToAnglesInYZX(&module->CameraNodes.Current->Object->Matrix);
    const t4Matrix& node = reinterpret_cast<const t4Matrix&>(module->CameraNodes.Current->Object->Matrix);
    t3Vector eye(getMatrixPosition(node).Vector.X, getMatrixPosition(node).Vector.Y, getMatrixPosition(node).Vector.Z);
    eye.Vector.X = -50.0f;
    eye.Vector.Y = 0.0f;
    eye.Vector.Z = -30.0f;
    module->Camera.Position = eye;
    t4Matrix view;
    {
        float roll = -module->Camera.Roll;
        float pitch = -module->Camera.Pitch;
        float yaw = -module->Camera.Yaw;
        reinterpret_cast<tDrawMatrix*>(&view)->identity();
        view.Rows[1].Vector.Y = 0.0f;
        view.Rows[2].Vector.Y = 1.0f;
        view.Rows[1].Vector.Z = 1.0f;
        view.Rows[2].Vector.Z = 0.0f;
        view.rotate(t4Vector(0.0f, 1.0f, 0.0f, 0.0f), roll);
        view.rotate(t4Vector(1.0f, 0.0f, 0.0f, 0.0f), pitch);
        view.rotate(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), yaw - 1.5707964f);
        view.translate(t4Vector(-eye, 1.0f));
    }
    tDrawMatrix* matrix = gGraphicsMan.CurrentView;
    *matrix = *reinterpret_cast<const tDrawMatrix*>(&view);
    gPS2GraphicsMan.setView(*gGraphicsMan.CurrentView);
    *reinterpret_cast<t3Vector*>(module->CameraNodes.Current->Object->ViewAngles) = angles;
    gGraphicsMan.SetTextureClamp(GM_CLAMP_REPEAT);
    listGroupsNear(&gCourseData, t4Vector(eye, 1.0f), 5);
    clipGroups(&gCourseData, t4Vector(module->Camera.Position, 1.0f), 30000.0f);
    lessonManApplyView(&gGraphicsMan);
    tLightMats lights;
    setLightMats(&lights, t4Vector(1.0f, 1.0f, 1.0f, 1.0f), t4Vector(1.0f, 0.0f, 0.0f, 1.0f),
                 t4Vector(0.0f, 0.0f, 0.0f, 0.0f), t4Vector(1.0f, 0.0f, 0.0f, 1.0f), t4Vector(0.0f, 0.0f, 0.0f, 0.0f),
                 t4Vector(1.0f, 0.0f, 0.0f, 1.0f), t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
    int saved = gGraphicsMan.getAlphaSort();
    gGraphicsMan.SetAlphaSort(2, 0);
    gShapeRenderer.setDepth(2.0f);
    gGraphicsMan.SetDrawLayer(kFELayer_Scene);
    gGraphicsMan.SetDepthMask(1);
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_ALWAYS, GM_ALPHATEST_NONE, 0.08f);
    renderObjectList(&module->Objects, &lights);
    module->CurrentScreen->drawModels();
    gGraphicsMan.SetDepthMask(1);
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_ALWAYS, GM_ALPHATEST_NONE, 0.08f);
    gGraphicsMan.SetDrawLayer(kFELayer_Text);
    module->CurrentScreen->draw(&module->MenuFont);
    module->CurrentScreen->drawHelp();
    gGraphicsMan.pushView();
    gGraphicsMan.pushMatrix();
    float flatWidth = gGraphicsMan.getWidth();
    float flatHeight = gGraphicsMan.getHeight();
    gGraphicsMan.SetViewportWindow(0.0f, 0.0f, flatWidth, flatHeight);
    gGraphicsMan.setOrtho(-flatWidth * 0.5f, -flatHeight * 0.5f, flatWidth, flatHeight, 1.0f, 7500.0f);
    gGraphicsMan.CurrentView->identity();
    gPS2GraphicsMan.setView(*gGraphicsMan.CurrentView);
    gGraphicsMan.SetDepthMask(1);
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_ALWAYS, GM_ALPHATEST_NONE, 0.08f);
    switch (module->FadeState) {
    case kFEFade_Out:
        module->Fade -= frames / 60.0f * 8.0f;
        if (module->Fade < 0.0f) {
            debug_printf("Load Next Screen called\n");
            module->FadeState = kFEFade_Restart;
            module->switchScreen();
            module->LastFrame = gApplication.TimerTick;
        }
        module->Fade = bracket(0.0f, module->Fade, 1.0f);
        if (module->FadesToWhite) {
            gGraphicsMan.SetDrawLayer(kFELayer_Fade);
            gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
            gGraphicsMan.BoarderRenderSetTexture(-1, 1);
            gShapeRenderer.setColour(1.0f - module->Fade, 1.0f, 1.0f, 1.0f);
            gShapeRenderer.drawRect(-256.0f, -224.0f, 512.0f, 448.0f);
        } else {
            setFade(&gPS2GraphicsMan, 1.0f - module->Fade);
        }
        break;
    case kFEFade_Restart:
        module->Fade = 0.0f;
        module->FadeState = kFEFade_In;
    case kFEFade_In:
        if (frames >= 5) {
            module->Fade += 0.5f;
        } else {
            module->Fade += frames / 60.0f * 2.0f;
        }
        if (module->Fade > 1.0f) {
            module->Fade = 1.0f;
            module->FadeState = kFEFade_Done;
        }
        module->Fade = bracket(0.0f, module->Fade, 1.0f);
        if (module->FadesToWhite) {
            gGraphicsMan.SetDrawLayer(kFELayer_Fade);
            gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
            gGraphicsMan.BoarderRenderSetTexture(-1, 1);
            gShapeRenderer.setColour(1.0f - module->Fade, 1.0f, 1.0f, 1.0f);
            gShapeRenderer.drawRect(-256.0f, -224.0f, 512.0f, 448.0f);
        } else {
            setFade(&gPS2GraphicsMan, hermite(1.0f, 0.0f, 0.0f, -1.0f, module->Fade));
        }
        break;
    case kFEFade_Done:
        {
            tRGB black;
            black.R = 0.0f;
            black.G = 0.0f;
            black.B = 0.0f;
            setClearColour(&gPS2GraphicsMan, black);
        }
        module->Fade = bracket(0.0f, module->Fade, 1.0f);
        setFade(&gPS2GraphicsMan, 0.0f);
        setLightMats(&lights, t4Vector(module->Fade, 1.0f, 1.0f, 1.0f), t4Vector(1.0f, 0.0f, 0.0f, 1.0f),
                     t4Vector(0.0f, 0.0f, 0.0f, 0.0f), t4Vector(1.0f, 0.0f, 0.0f, 1.0f),
                     t4Vector(0.0f, 0.0f, 0.0f, 0.0f), t4Vector(1.0f, 0.0f, 0.0f, 1.0f),
                     t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        module->FadesToWhite = 0;
        break;
    }
    PopViewport(&gGraphicsMan);
    gGraphicsMan.popMatrix();
    gGraphicsMan.SetAlphaSort(saved, 0);
    gGraphicsMan.ModuleDrawFrame();
}

#endif

INCLUDE_ASM("fe/fe3dmodule", createScreen__11tFE3DModulei);
#ifdef SKIP_ASM
// Makes a screen by its number.
cFE3DScreen* tFE3DModule::createScreen(int screen)
{
    switch (screen) {
    case kFEScreen_Start:
        return new ("FE3DStartScreen", 0x80000000) cFE3DStartScreen(this);
    case kFEScreen_Mode:
        return new ("FE3DModeScreen", 0x80000000) cFE3DModeScreen(this);
    case kFEScreen_Player:
        return new ("FE3DPlayerScreen", 0x80000000) cFE3DPlayerScreen(this);
    case kFEScreen_TrackSelect:
        return new ("FE3DTrackSelectScreen", 0x80000000) cFE3DTrackSelectScreen(this);
    case kFEScreen_CharSelect:
        return new ("FE3DCharSelScreen", 0x80000000) cFE3DCharSelScreen(this);
    case kFEScreen_CharCustom:
        return new ("FE3DCharCustScreen", 0x80000000) cFE3DCharCustScreen(this, Player);
    case kFEScreen_Flipbook:
        return new ("FE3DCharFlipbookScreen", 0x80000000) cFE3DCharFlipbookScreen(this, Player);
    case kFEScreen_Options:
        return new ("FE3DOptionScreen", 0x80000000) cFE3DOptionScreen(this);
    case kFEScreen_Load:
        return new ("FE3DLoadScreen", 0x80000000) cFE3DLoadScreen(this);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", switchScreen__11tFE3DModule);
#ifdef SKIP_ASM
// The fade out has ended: the next screen takes over. On the way back the cursor returns to the entry it was on.
void tFE3DModule::switchScreen()
{
    playScreenMusic();
    if (CurrentScreen) {
        CurrentScreen->deactivate();
        delete CurrentScreen;
        CurrentScreen = 0;
    }
    activateNextScreen();
    if (RestoredEntry >= 0) {
        int player = Player;
        CurrentScreen->changeCursor(CurrentScreen->getEntry(RestoredEntry, player), player);
        RestoredEntry = -1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dmodule", func_00167990__Fv);
#ifdef SKIP_ASM
// Empty; nothing calls it.
void func_00167990()
{
}
#endif

INCLUDE_ASM("fe/fe3dmodule", drawFrameRate);
#ifdef SKIP_ASM
// Draws the frame rate.
extern "C" void drawFrameRate(tFE3DModule* module)
{
    gGraphicsMan.SetViewportWindow(0.0f, 0.0f, 640.0f, 480.0f);
    gGraphicsMan.setOrtho(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    tDrawMatrix* matrix = gGraphicsMan.CurrentView;
    matrix->identity();
    gPS2GraphicsMan.setView(*matrix);
    tRGB colour(0.859375f, 0.15625f, 0.05859375f);
    gShapeRenderer.setColour(colour);
    text__5cFontiiPCce(&module->SmallFont, 10, 34,
                       "framerate = %8.2f fps",
                       static_cast<double>(module->FrameRate));
}
#endif

INCLUDE_ASM("fe/fe3dmodule", initCamera__11tFE3DModule);
#ifdef SKIP_ASM
// Loads the node that the camera is on (instance 0) and takes the view's angles from its matrix.
void tFE3DModule::initCamera()
{
    CameraNodes.add(0);
    t3Vector v = matrixToAngles(&CameraNodes.Current->Object->Matrix);
    Camera.Roll = v.Vector.X;
    Camera.Pitch = v.Vector.Y;
    Camera.Yaw = v.Vector.Z;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", loadFrontEnd);
#ifdef SKIP_ASM
// Loads what the front end needs: the scene, its instances without their nodes and with their flags as the course has
// them, the fonts, the HUD's texture, the two riders and the lists.
extern "C" void loadFrontEnd(tFE3DModule* module)
{
    gGraphicsMan.ModuleInitTextures(0);
    loadCourse(&gCourseData, -1);
    for (int i = 0; i < gCourseData.getNumGroups(); i++) {
        tPS2TGroup* group = gCourseData.getSection(i);
        if (group) {
            for (int j = 0; j < gCourseData.getNumNodes(); j++) {
                tPS2INode* node = group->getNode(j);
                if (node) {
                    int count = node->NumModelsAndGems;
                    tGroupRef* refs = &group->Refs[node->FirstModel];
                    for (int k = 0; k < count; k++) {
                        char* instance = reinterpret_cast<char*>(group->Instances) + refs[k].Index * 0x110;
                        int flags = *reinterpret_cast<int*>(instance + 0xE8);
                        *reinterpret_cast<int*>(instance + 0x100) = 0;
                        flags &= 0xFFFF0000;
                        flags |= flags >> 16;
                        flags |= 2;
                        *reinterpret_cast<int*>(instance + 0xE8) = flags;
                    }
                }
            }
        }
    }
    module->initCamera();
    module->SmallFont.loadFont("data/fonts/smlfont.sfn", 0);
    module->MenuFont.loadFont("data/fonts/fehemi.sfn", 0);
    cFont* locale = &module->LocaleFont;
    locale->loadFont("data/fonts/locale.sfn", 0);
    locale->ScaleX = 1.25f;
    locale->ScaleY = 1.0f;
    void* file = REAL__loadfileadr_("data/textures/hud.ssh", 0);
    module->HUDTexture =
        gGraphicsMan.AddTexture(reinterpret_cast<SHAPE*>(SHAPE_findentry(file, "blay")), "blay", 0);
    REAL__MEM_free(file);
    for (int n = 0; n < 2; n++) {
        cBdrLoad loader;
        module->Riders[n] = __8cBoarder(operator new(0x8590, "FeBdr", 0x10));
        loader.createTextures(module->Riders[n], 0);
    }
    module->Objects.remAll();
    t4Vector position(0.0f, 0.0f, 0.0f, 1.0f);
    listGroupsNear(&gCourseData, position, 0x14);
    int used = MEM_totalunused();
    debug_printf("FE memory unused(%d) used(%d)\n", used, 0x8000002 - MEM_totalunused());
}
#endif

INCLUDE_ASM("fe/fe3dmodule", unloadFrontEnd__11tFE3DModule);
#ifdef SKIP_ASM
// Frees the course, the lists, the textures and the screen.
void tFE3DModule::unloadFrontEnd()
{
    freeCourse(&gCourseData);
    Objects.remAll();
    CameraNodes.remAll();
    gGraphicsMan.ModulePurgeTextures();
    if (CurrentScreen) {
        CurrentScreen->deactivate();
        delete CurrentScreen;
        CurrentScreen = 0;
    }
    delete Unknown4C4;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", updateCamera__11tFE3DModule);
#ifdef SKIP_ASM
// Plays the camera node's animation and goes back to the first node, which the view follows.
void tFE3DModule::updateCamera()
{
    if (!CameraNodes.IsEmpty) {
        CameraNodes.updateAnims();
        CameraNodes.poseAll();
        CameraNodes.toHead();
    }
}
#endif

INCLUDE_ASM("fe/fe3dmodule", updateObjects__11tFE3DModule);
#ifdef SKIP_ASM
// Plays the animations of the screen's objects.
void tFE3DModule::updateObjects()
{
    if (!Objects.IsEmpty) {
        Objects.updateAnims();
        Objects.poseAll();
    }
}
#endif

INCLUDE_ASM("fe/fe3dmodule", playForwardSound__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::playForwardSound()
{
    gpBXAudio->PlayFrontEndForward();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", playBackSound__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::playBackSound()
{
    gpBXAudio->PlayFrontEndBack();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", stopCharacterSound__11tFE3DModule);
#ifdef SKIP_ASM
// Stops the last sound of the riders' bank that the front end started.
void tFE3DModule::stopCharacterSound()
{
    gpBXAudio->StopCharacterSound();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", updateAudio__11tFE3DModule);
#ifdef SKIP_ASM
// Moves the sound on by a frame.
void tFE3DModule::updateAudio()
{
    gpBXAudio->Update(1.0f / 60.0f);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", playEventSound__11tFE3DModulei);
#ifdef SKIP_ASM
// Starts the front end's sound for one of its events, or, if the last one is still playing, fades that out instead.
void tFE3DModule::playEventSound(int event)
{
    if (static_cast<unsigned int>(event) < 4 || event == 0x10 || event == 0x11) {
        int handle = EventSound;
        if (handle != -1 && !SNDover(handle)) {
            SNDautovol(EventSound, 0x64, -1);
            EventSound = -1;
        } else {
            gpBXAudio->SFX_Play2D(0, event);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dmodule", func_00168120__Fv);
#ifdef SKIP_ASM
// Empty; nothing calls it.
void func_00168120()
{
}
#endif

INCLUDE_ASM("fe/fe3dmodule", playScreenMusic__11tFE3DModule);
#ifdef SKIP_ASM
// Tells the music which screen comes next.
void tFE3DModule::playScreenMusic()
{
    Unknown351 = 0;
    Unknown350 = 0;
    if (NextScreen) {
        switch (NextScreen->ScreenId) {
        case kFEScreen_Start:
            MusicEvent = kFEMusic_Start;
            break;
        case kFEScreen_Mode:
            MusicEvent = kFEMusic_Mode;
            break;
        case kFEScreen_TrackSelect:
            MusicEvent = kFEMusic_TrackSelect;
            break;
        case kFEScreen_CharSelect:
            MusicEvent = kFEMusic_CharSelect;
            break;
        case kFEScreen_Options:
            MusicEvent = kFEMusic_Options;
            break;
        default:
            MusicEvent = kFEMusic_Other;
            break;
        }
        gpBXAudio->MUSIC_Event(MusicEvent);
    }
}
#endif

INCLUDE_ASM("fe/fe3dmodule", func_001681A8__11tFE3DModule);
#ifdef SKIP_ASM
// Empty: run calls it for each step of input.
void tFE3DModule::func_001681A8()
{
}
#endif

INCLUDE_ASM("fe/fe3dmodule", checkSecondPlayerJoin__11tFE3DModule);
#ifdef SKIP_ASM
// In a single event the second pad can join with X or START.
void tFE3DModule::checkSecondPlayerJoin()
{
    if (gGameData.isSingleEvent() && !HasSecondPlayer && gPadCache.NumPads >= 2) {
        cPadDevice* pad = gPadCache.GetPad(1);
        if ((pad->Buttons & ~pad->LastButtons) & (PAD_X | PAD_START)) {
            gpBXAudio->PlayFrontEndSelect();
            HasSecondPlayer = 1;
            gGameData.setupSlot(1, 1);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dmodule", getRiderId__11tFE3DModulei);
#ifdef SKIP_ASM
int tFE3DModule::getRiderId(int player)
{
    ASSERT(player < 2);
    return gGameData.getRiderId(player);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", requestExit__11tFE3DModule);
#ifdef SKIP_ASM
// The front end is left at the next step.
void tFE3DModule::requestExit()
{
    IsExitRequested = 1;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", goBack__11tFE3DModule);
#ifdef SKIP_ASM
// To the screen before; undoes what the player chose on this one's way in.
void tFE3DModule::goBack()
{
    switch (CurrentScreen->ScreenId) {
    case kFEScreen_CharSelect:
        if (!Player && HasSecondPlayer) {
            HasSecondPlayer = 0;
        }
        break;
    case kFEScreen_CharCustom:
        ASSERT(Player < 2);
        HasChosenRider[Player] = 0;
        break;
    }
    popHistory();
    playBackSound();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", goForward__11tFE3DModule);
#ifdef SKIP_ASM
// To the next screen, which process has set; this one is kept in the history.
void tFE3DModule::goForward()
{
    pushHistory();
    playForwardSound();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", getNextScreen__11tFE3DModulePiT1);
#ifdef SKIP_ASM
// Which screen comes after this one, and for which player.
void tFE3DModule::getNextScreen(int* screen, int* value)
{
    *value = Player;
    switch (CurrentScreen->ScreenId) {
    case 1:
        *screen = kFEScreen_Mode;
        break;
    case kFEScreen_Mode:
        *screen = gGameData.EventKind != kEventKind_Circuit && gPadCache.GetPad(1)->Connected ? kFEScreen_Player
                                                                                         : kFEScreen_CharSelect;
        break;
    case kFEScreen_Player:
        *screen = kFEScreen_CharSelect;
        *value = 0;
        break;
    case kFEScreen_CharSelect:
        *screen = kFEScreen_CharCustom;
        break;
    case kFEScreen_CharCustom:
        if (HasSecondPlayer && Player == 0) {
            *screen = kFEScreen_CharSelect;
            *value = 1;
        } else {
            ASSERT(Player != 3);
            *screen = kFEScreen_TrackSelect;
            *value = 0;
        }
        break;
    case kFEScreen_TrackSelect:
        *screen = kFEScreen_Load;
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dmodule", activateNextScreen__11tFE3DModule);
#ifdef SKIP_ASM
// Makes the next screen the current one, for the player it is for.
void tFE3DModule::activateNextScreen()
{
    CurrentScreen = NextScreen;
    NextScreen = 0;
    ASSERT(NextPlayer < 2);
    Player = NextPlayer;
    CurrentScreen->activate();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", setNextScreen__11tFE3DModuleii);
#ifdef SKIP_ASM
// Makes the screen to change to, and says which player it is for.
void tFE3DModule::setNextScreen(int screen, int player)
{
    NextScreen = createScreen(screen);
    NextPlayer = player;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", resetHistory__11tFE3DModule);
#ifdef SKIP_ASM
// Forgets the screens before and starts with one player.
void tFE3DModule::resetHistory()
{
    gGameData.clearSlot(0);
    gGameData.clearSlot(1);
    gGameData.setupSlot(0, 1);
    gFE3DHistoryCount = 0;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", returnToScreen__11tFE3DModulei);
#ifdef SKIP_ASM
// Goes straight to a screen that is in the history, after a race. Without it, to the start.
void tFE3DModule::returnToScreen(int screen)
{
    for (int i = 0; i < gFE3DHistoryCount; i++) {
        if (gFE3DHistory[i].Screen == screen) {
            gFE3DHistoryCount = i + 1;
            popHistory();
            switchScreen();
            return;
        }
    }
    resetHistory();
    CurrentScreen = createScreen(kFEScreen_Start);
    CurrentScreen->activate();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", popHistory__11tFE3DModule);
#ifdef SKIP_ASM
// Makes the screen before this one the next one.
void tFE3DModule::popHistory()
{
    ASSERT(gFE3DHistoryCount);
    gFE3DHistoryCount--;
    RestoredEntry = gFE3DHistory[gFE3DHistoryCount].Selected;
    NextPlayer = gFE3DHistory[gFE3DHistoryCount].Player;
    NextScreen = createScreen(gFE3DHistory[gFE3DHistoryCount].Screen);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", pushHistory__11tFE3DModule);
#ifdef SKIP_ASM
// Keeps the screen, its player and the entry the cursor is on.
void tFE3DModule::pushHistory()
{
    ASSERT(gFE3DHistoryCount < 10);
    cFE3DScreen* screen = CurrentScreen;
    int player = Player;
    int selected = screen->getEntryIndex(screen->getCursorId(player), player);
    gFE3DHistory[gFE3DHistoryCount].Selected = selected;
    gFE3DHistory[gFE3DHistoryCount].Screen = CurrentScreen->ScreenId;
    gFE3DHistory[gFE3DHistoryCount].Player = player;
    gFE3DHistoryCount++;
    RestoredEntry = -1;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", func_001686C0__11tFE3DModuleP5cFont);
#ifdef SKIP_ASM
// Empty: three of the screens' draw functions call it.
void tFE3DModule::func_001686C0(cFont* font)
{
}
#endif

INCLUDE_ASM("fe/fe3dmodule", _GLOBAL_$I$setTweenClock__11cFE3DScreenf);

INCLUDE_ASM("fe/fe3dmodule", setColour__9c2DRenderRC4tRGB);
#ifdef SKIP_ASM
// From here on the copies of the small functions of the two graphics managers.
void c2DRender::setColour(const tRGB& colour)
{
    setColour(colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", ModulePurgeTextures__12cGraphicsMan);
#ifdef SKIP_ASM
void cGraphicsMan::ModulePurgeTextures()
{
    gPS2GraphicsMan.PurgeTextures();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", ModuleUploadTextures__12cGraphicsMan);
#ifdef SKIP_ASM
void cGraphicsMan::ModuleUploadTextures()
{
    gPS2GraphicsMan.UploadTextures();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", ModuleInitTextures__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::ModuleInitTextures(int value)
{
    gPS2GraphicsMan.InitTextures(value);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", moduleSetTexture__FP12cGraphicsManii);
#ifdef SKIP_ASM
void moduleSetTexture(cGraphicsMan* graphics, int textureId, int context)
{
    if (textureId < 0) {
        gPS2GraphicsMan.SetTexture(-1, context);
    } else {
        gPS2GraphicsMan.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("fe/fe3dmodule", moduleSetTextureClamp__FP12cGraphicsMani);
#ifdef SKIP_ASM
void moduleSetTextureClamp(cGraphicsMan* graphics, int value)
{
    gPS2GraphicsMan.SetTextureClamp(value, 1);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", moduleSetAlphaSort__FP12cGraphicsManii);
#ifdef SKIP_ASM
void moduleSetAlphaSort(cGraphicsMan* graphics, int value, int value2)
{
    gPS2GraphicsMan.SetAlphaSort(value, value2);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", moduleSetDrawLayer__FP12cGraphicsMani);
#ifdef SKIP_ASM
void moduleSetDrawLayer(cGraphicsMan* graphics, int layer)
{
    gPS2GraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", moduleSetPixelTest__FP12cGraphicsManiif);
#ifdef SKIP_ASM
void moduleSetPixelTest(cGraphicsMan* graphics, int value, int value2, float f)
{
    gPS2GraphicsMan.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", moduleSetDepthMask__FP12cGraphicsMani);
#ifdef SKIP_ASM
void moduleSetDepthMask(cGraphicsMan* graphics, int value)
{
    gPS2GraphicsMan.SetDepthMask(value, 1);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", moduleSetBlendMode__FP12cGraphicsMani);
#ifdef SKIP_ASM
void moduleSetBlendMode(cGraphicsMan* graphics, int value)
{
    gPS2GraphicsMan.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", moduleApplyView__FP12cGraphicsMan);
#ifdef SKIP_ASM
void moduleApplyView(cGraphicsMan* graphics)
{
    gPS2GraphicsMan.ApplyView();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", modulePopViewport);
#ifdef SKIP_ASM
// Goes back to the view before (a copy of tu_0012F290's PopViewport).
extern "C" void modulePopViewport(cGraphicsMan* graphics)
{
    ASSERT(graphics);
    ASSERT(graphics->mViewportStackIdx > 0);
    graphics->mViewportStackIdx--;
    cGraphicsMan::tView& view = graphics->ViewportStack[graphics->mViewportStackIdx];
    graphics->SetViewportWindow(view.X, view.Y, view.W, view.H);
    if (view.IsOrthographic == 0) {
        lessonManSetViewportPerspective(graphics, view.Fov, view.ZNear, view.ZFar);
    } else {
        float left = view.Left;
        float top = view.Top;
        float right = view.Right;
        float bottom = view.Bottom;
        float zNear = view.ZNear;
        float zFar = view.ZFar;
        cGraphicsMan::tView& current = graphics->ViewportStack[graphics->mViewportStackIdx];
        current.IsOrthographic = 1;
        current.Left = left;
        current.Top = top;
        current.Right = right;
        current.Bottom = bottom;
        current.ZNear = zNear;
        current.ZFar = zFar;
        gPS2GraphicsMan.SetViewportOrthographic(current.X, current.Y, current.W, current.H, current.ZNear, current.ZFar,
                                 current.Left, current.Top, current.Right, current.Bottom);
    }
}
#endif

INCLUDE_ASM("fe/fe3dmodule", ModuleSetViewportPerspective__12cGraphicsManfff);
#ifdef SKIP_ASM
void cGraphicsMan::ModuleSetViewportPerspective(float fov, float zNear, float zFar)
{
    tView& view = ViewportStack[mViewportStackIdx];
    view.IsOrthographic = 0;
    view.ZNear = zNear;
    view.ZFar = zFar;
    view.Fov = fov;
    gPS2GraphicsMan.SetViewportPerspective(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", ModuleSetViewportWindow__12cGraphicsManffff);
#ifdef SKIP_ASM
void cGraphicsMan::ModuleSetViewportWindow(float x, float y, float w, float h)
{
    ViewportStack[mViewportStackIdx].X = x;
    ViewportStack[mViewportStackIdx].Y = y;
    ViewportStack[mViewportStackIdx].W = w;
    ViewportStack[mViewportStackIdx].H = h;
    gPS2GraphicsMan.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", ModuleDrawFrame__12cGraphicsMan);
#ifdef SKIP_ASM
void cGraphicsMan::ModuleDrawFrame()
{
    gPS2GraphicsMan.DrawFrame();
}
#endif

// The destructor of the riders' loader's base: inline in its class.
INCLUDE_ASM("fe/fe3dmodule", _$_8cBdrLoad);

INCLUDE_ASM("fe/fe3dmodule", moduleFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void moduleFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
tFE3DHistory gFE3DHistory[10] = { 0 };
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int gFE3DHistoryCount = 0;
int gStartMoviesPlayed = 0;
float gTweenPeriod;
#endif

#ifdef SKIP_ASM
// The unit's uninitialised data.
float gTweenTime;
#endif
