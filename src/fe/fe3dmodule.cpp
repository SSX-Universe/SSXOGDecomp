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
class cCourseData;
extern cCourseData gCourseData;
extern cGraphicsMan gGraphicsMan;
extern "C" void freeCourse(cCourseData* table);
extern "C" void lessonManSetViewportPerspective(cGraphicsMan* graphics, float fov, float zNear, float zFar);
t3Vector matrixToAngles(const tDrawMatrix* matrix);
float arcTangent2(float y, float x);
void wrapAngle(float* angle);
t3Vector wrapEulerAngles(float* angles);
float fCos(float angle);
extern "C" int SNDover(int handle);
extern "C" int SNDautovol(int handle, int volume, int flags);
extern "C" float fmodf(float x, float y);
#include "filesys.h"
#include "render/font.h"
#include "render/ps2graphicsman.h"
#include "math/vector.h"
#include "object/objunknown346488.h"
#include "ai/asyncbigfile.h"
#include "math/matrix.h"
#include "bx/appman.h"
#include "animation/riderload.h"
class cUnknown146910 {
public:
    char Unknown0000[0x100]; // placeholder: the object is not small data
    int updateStreaming();
};
extern cUnknown146910 gAnimBankMan;
extern c2DRender gShapeRenderer;
extern cCourseData gCourseData;
extern int D_002C48B0;
extern int D_0027BC04[];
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
t3Vector func_00166510(const tDrawMatrix* matrix);
float hermite(float from, float to, float fromSlope, float toSlope, float amount);
extern "C" void func_00131838(cGraphicsMan* graphics);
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
void cFE3DScreen::setTweenClock(float now)
{
    setTweenTime(now - Unknown0, 1209600.0f);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", setTweenTime__Fff);
#ifdef SKIP_ASM
void setTweenTime(float value, float period)
{
    gTweenTime = value;
    gTweenPeriod = period;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", isInTweenWindow__Ffff);
#ifdef SKIP_ASM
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
float tweenFloat(float from, float to)
{
    return (to - from) * gTweenTime / gTweenPeriod + from;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", tweenInt__Fii);
#ifdef SKIP_ASM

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
    Unknown46C = 0;
    Unknown498.init();
    Unknown4C8.init();
    Unknown351 = 0;
    Unknown350 = 0;
    Unknown36C = 0.7853982f;
    Camera.Position = t3Vector(0.0f, -5000.0f, 5000.0f);
    UnknownScreen48C = 0;
    gPS2GraphicsMan.Widescreen = kFalse;
    UnknownScreen488 = 0;
    Camera.Yaw = 0.0f;
    Camera.Pitch = 0.0f;
    Camera.Roll = 0.0f;
    Unknown4F0 = 0.0f;
    Unknown358 = 0;
    Unknown4BC = 0;
    Unknown4EC = 0;
    Unknown47C[0] = 0;
    Unknown47C[1] = 0;
    Unknown474[0] = 0;
    Unknown474[1] = 0;
    Unknown470 = 0;
    Unknown4F4 = 1;
    Unknown354 = -1;
    Unknown360 = -1;
    Unknown370 = 1;
    Unknown484 = 1;
    Camera.FieldOfView = 0.7853982f;
    Unknown28.open("data/char/texps2.big", 0x10);
    Unknown10.open("data/char/mdlps2hi.big", 0x10);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", _$_11tFE3DModule);
#ifdef SKIP_ASM
// Leaves the screens, stops the sound and frees the riders.
tFE3DModule::~tFE3DModule()
{
    if (UnknownScreen488) {
        UnknownScreen488->deactivate();
        delete UnknownScreen488;
        UnknownScreen488 = 0;
    }
    if (UnknownScreen48C) {
        UnknownScreen48C->deactivate();
        delete UnknownScreen48C;
        UnknownScreen48C = 0;
    }
    unloadFrontEnd();
    gpBXAudio->FrontEndPurge();
    for (int i = 0; i < 2; i++) {
        delete Unknown364[i];
    }
    Unknown28.close();
    Unknown10.close();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", run__11tFE3DModule);
#ifdef SKIP_ASM
int tFE3DModule::run()
{
    if (gGameData.Unknown1670 & 1) {
        gApplication.func_001839D0(1);
        gApplication.func_001839D0(0);
    }
    loadFrontEnd(this);
    ASSERT(!(gGameData.Unknown1670 & 4));
    Unknown0 = 0;
    Unknown4 = 0;
    if (!D_002C48B0) {
        D_002C48B0 = 1;
        gApplication.endLoadModule();
        blankForMovie();
        playMovie("data/video/big_5_7.mpc");
        gApplication.func_001839D0(1);
        playMovie("data/video/ssx_5_7.mpc");
        gApplication.func_001839D0(0);
        restoreAfterMovie();
    }
    gpBXAudio->FrontEndLoad();
    int flags = gGameData.Unknown1670;
    if (flags & 8) {
        returnToScreen(5);
    } else if (flags & 0x10) {
        *reinterpret_cast<int*>(reinterpret_cast<char*>(&gGameData) + 0x14F0) = 4;
        returnToScreen(3);
    } else {
        resetHistory();
        cFE3DScreen* screen = createScreen(0);
        UnknownScreen488 = screen;
        screen->activate();
    }
    gApplication.endLoadModule();
    gGraphicsMan.ModuleUploadTextures();
    gApplication.func_001839D0(1);
    Unknown8 = gApplication.Unknown6DC;
    int first = 1;
    while (1) {
        gAnimBankMan.updateStreaming();
        do {
            while (!Unknown0 && gPadCache.GetInputs()) {
                func_001681A8();
                first = 0;
                if (Unknown4EC != 1) {
                    UnknownScreen488->readInput(-1);
                    UnknownScreen488->readInput(0);
                    UnknownScreen488->readInput(1);
                    int result = UnknownScreen488->process();
                    if (result == 4) {
                        goForward();
                        Unknown4EC = 1;
                        UnknownScreen488->restartTween();
                    } else if (result == 3) {
                        goBack();
                        Unknown4EC = 1;
                        UnknownScreen488->restartTween();
                    }
                }
                UnknownScreen488->animate();
            }
        } while (!Unknown0 && (first || !gPS2GraphicsMan.IsFrameReady()));
        if (Unknown0) {
            break;
        }
        updateAudio();
        SYNCTASK_run(0);
        renderFrontEnd(this);
    }
    gApplication.func_001839D0(0);
    return Unknown4;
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

INCLUDE_ASM("fe/fe3dmodule", func_00166510__FPC11tDrawMatrix);
#ifdef SKIP_ASM
// The same, taking the rotation's axes in another order.
t3Vector func_00166510(const tDrawMatrix* matrix)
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
    int frames = gApplication.Unknown6DC - module->Unknown8;
    module->Unknown8 = gApplication.Unknown6DC;
    float& rate = module->UnknownC;
    if (frames > 0) {
        rate = rate * 0.95f + 60.0f / frames * 0.05f;
    }
    if (frames >= 3) {
        frames = 2;
    }
    if (!module->Unknown484) {
        return;
    }
    float width = gGraphicsMan.getWidth();
    float height = gGraphicsMan.getHeight();
    gGraphicsMan.SetViewportWindow(0.0f, 0.0f, width, height);
    lessonManSetViewportPerspective(&gGraphicsMan, module->Unknown36C, 1.0f, 7500.0f);
    t3Vector angles = func_00166510(&module->Unknown498.Current->Object->Unknown50);
    const t4Matrix& node = reinterpret_cast<const t4Matrix&>(module->Unknown498.Current->Object->Unknown50);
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
    *reinterpret_cast<t3Vector*>(module->Unknown498.Current->Object->UnknownFC) = angles;
    gGraphicsMan.SetTextureClamp(0);
    listGroupsNear(&gCourseData, t4Vector(eye, 1.0f), 5);
    clipGroups(&gCourseData, t4Vector(module->Camera.Position, 1.0f), 30000.0f);
    func_00131838(&gGraphicsMan);
    tLightMats lights;
    setLightMats(&lights, t4Vector(1.0f, 1.0f, 1.0f, 1.0f), t4Vector(1.0f, 0.0f, 0.0f, 1.0f),
                 t4Vector(0.0f, 0.0f, 0.0f, 0.0f), t4Vector(1.0f, 0.0f, 0.0f, 1.0f), t4Vector(0.0f, 0.0f, 0.0f, 0.0f),
                 t4Vector(1.0f, 0.0f, 0.0f, 1.0f), t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
    int saved = gGraphicsMan.getAlphaSort();
    gGraphicsMan.SetAlphaSort(2, 0);
    gShapeRenderer.setDepth(2.0f);
    gGraphicsMan.SetDrawLayer(8);
    gGraphicsMan.SetDepthMask(1);
    gGraphicsMan.SetPixelTest(2, 0, 0.08f);
    renderObjectList(&module->Unknown4C8, &lights);
    module->UnknownScreen488->update();
    gGraphicsMan.SetDepthMask(1);
    gGraphicsMan.SetPixelTest(2, 0, 0.08f);
    gGraphicsMan.SetDrawLayer(0xC);
    module->UnknownScreen488->draw(&module->Unknown434);
    module->UnknownScreen488->drawHelp();
    gGraphicsMan.pushView();
    gGraphicsMan.pushMatrix();
    float flatWidth = gGraphicsMan.getWidth();
    float flatHeight = gGraphicsMan.getHeight();
    gGraphicsMan.SetViewportWindow(0.0f, 0.0f, flatWidth, flatHeight);
    gGraphicsMan.setOrtho(-flatWidth * 0.5f, -flatHeight * 0.5f, flatWidth, flatHeight, 1.0f, 7500.0f);
    gGraphicsMan.CurrentView->identity();
    gPS2GraphicsMan.setView(*gGraphicsMan.CurrentView);
    gGraphicsMan.SetDepthMask(1);
    gGraphicsMan.SetPixelTest(2, 0, 0.08f);
    switch (module->Unknown4EC) {
    case 1:
        module->Unknown4F0 -= frames / 60.0f * 8.0f;
        if (module->Unknown4F0 < 0.0f) {
            debug_printf("Load Next Screen called\n");
            module->Unknown4EC = 3;
            module->switchScreen();
            module->Unknown8 = gApplication.Unknown6DC;
        }
        module->Unknown4F0 = bracket(0.0f, module->Unknown4F0, 1.0f);
        if (module->Unknown4F4) {
            gGraphicsMan.SetDrawLayer(0x13);
            gGraphicsMan.SetBlendMode(3);
            gGraphicsMan.BoarderRenderSetTexture(-1, 1);
            gShapeRenderer.setColour(1.0f - module->Unknown4F0, 1.0f, 1.0f, 1.0f);
            gShapeRenderer.drawRect(-256.0f, -224.0f, 512.0f, 448.0f);
        } else {
            setFade(&gPS2GraphicsMan, 1.0f - module->Unknown4F0);
        }
        break;
    case 3:
        module->Unknown4F0 = 0.0f;
        module->Unknown4EC = 0;
    case 0:
        if (frames >= 5) {
            module->Unknown4F0 += 0.5f;
        } else {
            module->Unknown4F0 += frames / 60.0f * 2.0f;
        }
        if (module->Unknown4F0 > 1.0f) {
            module->Unknown4F0 = 1.0f;
            module->Unknown4EC = 2;
        }
        module->Unknown4F0 = bracket(0.0f, module->Unknown4F0, 1.0f);
        if (module->Unknown4F4) {
            gGraphicsMan.SetDrawLayer(0x13);
            gGraphicsMan.SetBlendMode(3);
            gGraphicsMan.BoarderRenderSetTexture(-1, 1);
            gShapeRenderer.setColour(1.0f - module->Unknown4F0, 1.0f, 1.0f, 1.0f);
            gShapeRenderer.drawRect(-256.0f, -224.0f, 512.0f, 448.0f);
        } else {
            setFade(&gPS2GraphicsMan, hermite(1.0f, 0.0f, 0.0f, -1.0f, module->Unknown4F0));
        }
        break;
    case 2:
        {
            tRGB black;
            black.R = 0.0f;
            black.G = 0.0f;
            black.B = 0.0f;
            setClearColour(&gPS2GraphicsMan, black);
        }
        module->Unknown4F0 = bracket(0.0f, module->Unknown4F0, 1.0f);
        setFade(&gPS2GraphicsMan, 0.0f);
        setLightMats(&lights, t4Vector(module->Unknown4F0, 1.0f, 1.0f, 1.0f), t4Vector(1.0f, 0.0f, 0.0f, 1.0f),
                     t4Vector(0.0f, 0.0f, 0.0f, 0.0f), t4Vector(1.0f, 0.0f, 0.0f, 1.0f),
                     t4Vector(0.0f, 0.0f, 0.0f, 0.0f), t4Vector(1.0f, 0.0f, 0.0f, 1.0f),
                     t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        module->Unknown4F4 = 0;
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
    case 0:
        return new ("FE3DStartScreen", 0x80000000) cFE3DStartScreen(this);
    case 2:
        return new ("FE3DModeScreen", 0x80000000) cFE3DModeScreen(this);
    case 9:
        return new ("FE3DPlayerScreen", 0x80000000) cFE3DPlayerScreen(this);
    case 3:
        return new ("FE3DTrackSelectScreen", 0x80000000) cFE3DTrackSelectScreen(this);
    case 4:
        return new ("FE3DCharSelScreen", 0x80000000) cFE3DCharSelScreen(this);
    case 5:
        return new ("FE3DCharCustScreen", 0x80000000) cFE3DCharCustScreen(this, Unknown46C);
    case 6:
        return new ("FE3DCharFlipbookScreen", 0x80000000) cFE3DCharFlipbookScreen(this, Unknown46C);
    case 7:
        return new ("FE3DOptionScreen", 0x80000000) cFE3DOptionScreen(this);
    case 8:
        return new ("FE3DLoadScreen", 0x80000000) cFE3DLoadScreen(this);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", switchScreen__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::switchScreen()
{
    playScreenMusic();
    if (UnknownScreen488) {
        UnknownScreen488->deactivate();
        delete UnknownScreen488;
        UnknownScreen488 = 0;
    }
    activateNextScreen();
    if (Unknown490 >= 0) {
        int player = Unknown46C;
        UnknownScreen488->changeCursor(UnknownScreen488->getEntry(Unknown490, player), player);
        Unknown490 = -1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dmodule", func_00167990__Fv);
#ifdef SKIP_ASM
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
    text__5cFontiiPCce(&module->Unknown3CC, 10, 34,
                       "framerate = %8.2f fps",
                       static_cast<double>(module->UnknownC));
}
#endif

INCLUDE_ASM("fe/fe3dmodule", initCamera__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::initCamera()
{
    Unknown498.add(0);
    t3Vector v = matrixToAngles(&Unknown498.Current->Object->Unknown50);
    Camera.Roll = v.Vector.X;
    Camera.Pitch = v.Vector.Y;
    Camera.Yaw = v.Vector.Z;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", loadFrontEnd);
#ifdef SKIP_ASM
// Loads what the front end needs: the level's materials made plain, the fonts, the HUD's texture, the two riders
// and the lists.
// The course data (gCourseData) as far as this unit reads it; world/coursedata.h has the whole class.
struct tFECourseHeader {
    char Unknown00[0x42];
    short NodesWide;
};
struct tFENode {
    char Unknown00[4];
    short NumModelsAndGems;
    char Unknown06[0xA];
    short FirstModel;
    char Unknown12[0x1E];
};
struct tFERef {
    unsigned short Unknown0;
    unsigned short Index;
};
struct tFEGroup {
    int Unknown0;
    tFENode* Nodes;
    tFERef* Refs;
    char* Instances;
    tFENode* getNode(int i) { return &Nodes[i]; }
};
struct tFEGroupEntry {
    tFEGroup* Group;
    int Unknown4;
};
struct tFECourse {
    tFECourseHeader* Header;
    char Unknown004[8];
    tFEGroupEntry* Groups;
    char Unknown010[0xAD4];
    int NumGroups;
    int getNumGroups() { return Header ? NumGroups : 0; }
    int getNumNodes() { ASSERT(Header != 0); return Header->NodesWide * Header->NodesWide; }
    tFEGroup* getGroup(int index)
    {
        ASSERT(index >= 0 && index < NumGroups);
        return Groups[index].Group;
    }
    tFEGroup* getSection(int section)
    {
        if (section == 0xFFFF) {
            return 0;
        }
        return getGroup(section);
    }
};
extern "C" void loadFrontEnd(tFE3DModule* module)
{
    gGraphicsMan.ModuleInitTextures(0);
    loadCourse(&gCourseData, -1);
    for (int i = 0; i < reinterpret_cast<tFECourse&>(gCourseData).getNumGroups(); i++) {
        tFEGroup* group = reinterpret_cast<tFECourse&>(gCourseData).getSection(i);
        if (group) {
            for (int j = 0; j < reinterpret_cast<tFECourse&>(gCourseData).getNumNodes(); j++) {
                tFENode* node = group->getNode(j);
                if (node) {
                    int count = node->NumModelsAndGems;
                    tFERef* refs = &group->Refs[node->FirstModel];
                    for (int k = 0; k < count; k++) {
                        char* material = group->Instances + refs[k].Index * 0x110;
                        int flags = *reinterpret_cast<int*>(material + 0xE8);
                        *reinterpret_cast<int*>(material + 0x100) = 0;
                        flags &= 0xFFFF0000;
                        flags |= flags >> 16;
                        flags |= 2;
                        *reinterpret_cast<int*>(material + 0xE8) = flags;
                    }
                }
            }
        }
    }
    module->initCamera();
    module->Unknown3CC.loadFont("data/fonts/smlfont.sfn", 0);
    module->Unknown434.loadFont("data/fonts/fehemi.sfn", 0);
    cFont* locale = &module->Unknown400;
    locale->loadFont("data/fonts/locale.sfn", 0);
    locale->ScaleX = 1.25f;
    locale->ScaleY = 1.0f;
    void* file = REAL__loadfileadr_("data/textures/hud.ssh", 0);
    module->Unknown468 =
        gGraphicsMan.AddTexture(reinterpret_cast<SHAPE*>(SHAPE_findentry(file, "blay")), "blay", 0);
    REAL__MEM_free(file);
    for (int n = 0; n < 2; n++) {
        tUnknown1E9478 loader;
        module->Unknown364[n] = __8cBoarder(operator new(0x8590, "FeBdr", 0x10));
        loader.initRiderTextures(module->Unknown364[n], 0);
    }
    module->Unknown4C8.remAll();
    t4Vector position(0.0f, 0.0f, 0.0f, 1.0f);
    listGroupsNear(&gCourseData, position, 0x14);
    int used = MEM_totalunused();
    debug_printf("FE memory unused(%d) used(%d)\n", used, 0x8000002 - MEM_totalunused());
}
#endif

INCLUDE_ASM("fe/fe3dmodule", unloadFrontEnd__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::unloadFrontEnd()
{
    freeCourse(&gCourseData);
    Unknown4C8.remAll();
    Unknown498.remAll();
    gGraphicsMan.ModulePurgeTextures();
    if (UnknownScreen488) {
        UnknownScreen488->deactivate();
        delete UnknownScreen488;
        UnknownScreen488 = 0;
    }
    delete Unknown4C4;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", updateCamera__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::updateCamera()
{
    if (!Unknown498.Unknown8) {
        Unknown498.updateAnims();
        Unknown498.poseAll();
        Unknown498.toHead();
    }
}
#endif

INCLUDE_ASM("fe/fe3dmodule", updateObjects__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::updateObjects()
{
    if (!Unknown4C8.Unknown8) {
        Unknown4C8.updateAnims();
        Unknown4C8.poseAll();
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

INCLUDE_ASM("fe/fe3dmodule", func_00168030__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_00168030()
{
    gpBXAudio->func_001FD340();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", updateAudio__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::updateAudio()
{
    gpBXAudio->Update(1.0f / 60.0f);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", playEventSound__11tFE3DModulei);
#ifdef SKIP_ASM
// Starts the front end's sound for one of its events, unless it is still playing.
void tFE3DModule::playEventSound(int event)
{
    if (static_cast<unsigned int>(event) < 4 || event == 0x10 || event == 0x11) {
        int handle = Unknown360;
        if (handle != -1 && !SNDover(handle)) {
            SNDautovol(Unknown360, 0x64, -1);
            Unknown360 = -1;
        } else {
            gpBXAudio->SFX_Play2D(0, event);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dmodule", func_00168120__Fv);
#ifdef SKIP_ASM
void func_00168120()
{
}
#endif

INCLUDE_ASM("fe/fe3dmodule", playScreenMusic__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::playScreenMusic()
{
    Unknown351 = 0;
    Unknown350 = 0;
    if (UnknownScreen48C) {
        switch (UnknownScreen48C->UnknownB38) {
        case 0:
            Unknown354 = 0;
            break;
        case 2:
            Unknown354 = 1;
            break;
        case 3:
            Unknown354 = 2;
            break;
        case 4:
            Unknown354 = 3;
            break;
        case 7:
            Unknown354 = 4;
            break;
        default:
            Unknown354 = 5;
            break;
        }
        gpBXAudio->MUSIC_Event(Unknown354);
    }
}
#endif

INCLUDE_ASM("fe/fe3dmodule", func_001681A8__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_001681A8()
{
}
#endif

INCLUDE_ASM("fe/fe3dmodule", checkSecondPlayerJoin__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::checkSecondPlayerJoin()
{
    if (gGameData.isSingleEvent() && !Unknown470 && gPadCache.NumPads >= 2) {
        cPadDevice* pad = gPadCache.GetPad(1);
        if ((pad->Buttons & ~pad->LastButtons) & 0x880) {
            gpBXAudio->PlayFrontEndSelect();
            Unknown470 = 1;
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
void tFE3DModule::requestExit()
{
    Unknown0 = 1;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", goBack__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::goBack()
{
    switch (UnknownScreen488->UnknownB38) {
    case 4:
        if (!Unknown46C && Unknown470) {
            Unknown470 = 0;
        }
        break;
    case 5:
        ASSERT(Unknown46C < 2);
        Unknown47C[Unknown46C] = 0;
        break;
    }
    popHistory();
    playBackSound();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", goForward__11tFE3DModule);
#ifdef SKIP_ASM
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
    *value = Unknown46C;
    switch (UnknownScreen488->UnknownB38) {
    case 1:
        *screen = 2;
        break;
    case 2:
        *screen = D_0027BC04[0] != 1 && gPadCache.GetPad(1)->Connected ? 9 : 4;
        break;
    case 9:
        *screen = 4;
        *value = 0;
        break;
    case 4:
        *screen = 5;
        break;
    case 5:
        if (Unknown470 && Unknown46C == 0) {
            *screen = 4;
            *value = 1;
        } else {
            ASSERT(Unknown46C != 3);
            *screen = 3;
            *value = 0;
        }
        break;
    case 3:
        *screen = 8;
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dmodule", activateNextScreen__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::activateNextScreen()
{
    UnknownScreen488 = UnknownScreen48C;
    UnknownScreen48C = 0;
    ASSERT(Unknown494 < 2);
    Unknown46C = Unknown494;
    UnknownScreen488->activate();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", setNextScreen__11tFE3DModuleii);
#ifdef SKIP_ASM
void tFE3DModule::setNextScreen(int screen, int unknown494)
{
    UnknownScreen48C = createScreen(screen);
    Unknown494 = unknown494;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", resetHistory__11tFE3DModule);
#ifdef SKIP_ASM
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
    UnknownScreen488 = createScreen(0);
    UnknownScreen488->activate();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", popHistory__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::popHistory()
{
    ASSERT(gFE3DHistoryCount);
    gFE3DHistoryCount--;
    Unknown490 = gFE3DHistory[gFE3DHistoryCount].Selected;
    Unknown494 = gFE3DHistory[gFE3DHistoryCount].Player;
    UnknownScreen48C = createScreen(gFE3DHistory[gFE3DHistoryCount].Screen);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", pushHistory__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::pushHistory()
{
    ASSERT(gFE3DHistoryCount < 10);
    cFE3DScreen* screen = UnknownScreen488;
    int player = Unknown46C;
    int selected = screen->getEntryIndex(screen->getCursorId(player), player);
    gFE3DHistory[gFE3DHistoryCount].Selected = selected;
    gFE3DHistory[gFE3DHistoryCount].Screen = UnknownScreen488->UnknownB38;
    gFE3DHistory[gFE3DHistoryCount].Player = player;
    gFE3DHistoryCount++;
    Unknown490 = -1;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", func_001686C0__11tFE3DModuleP5cFont);
#ifdef SKIP_ASM
void tFE3DModule::func_001686C0(cFont* font)
{
}
#endif

INCLUDE_ASM("fe/fe3dmodule", _GLOBAL_$I$setTweenClock__11cFE3DScreenf);

INCLUDE_ASM("fe/fe3dmodule", setColour__9c2DRenderRC4tRGB);
#ifdef SKIP_ASM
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
INCLUDE_ASM("fe/fe3dmodule", _$_14tUnknown1E9478);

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
int D_002C48B0 = 0;
float gTweenPeriod;
#endif

#ifdef SKIP_ASM
// The unit's uninitialised data.
float gTweenTime;
#endif
