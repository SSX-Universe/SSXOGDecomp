// The front-end module: loads the front end's fonts and data and makes the screens by name ("FE3DStartScreen"
// ... "FE3DLoadScreen"). Evidence: strings, the screen factory 0x167648. Role of SSX Tricky's fe/fe3dscene
// (cFE3D); no code match.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
#include "render/unknown295e90.h"
#include "sound/bxaudio.h"
#include "bxassert.h"
#include "fe/fe3dscreen.h"
#include "fe/fe3dmodule.h"
#include "ai/ai.h"
#include "main/gametable.h"
#include "math/eamath.h"
#include "render/unknown337fe8.h"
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
extern cUnknown295E90 D_00295E90;
extern "C" void freeCourse(cCourseData* table);
extern "C" void func_00131958(cUnknown295E90* graphics, float fov, float zNear, float zFar);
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
extern char D_002B0258[];
void blankForMovie();
void restoreAfterMovie();
int playMovie(const char* name);
void func_001681A8();
void debug_printf(const char* format, ...);
extern "C" void loadCourse(cCourseData* table, int index);
void listGroupsNear(cCourseData* table, const t4Vector* position, int count);
extern "C" {
void loadFrontEnd(tFE3DModule* module);
void renderFrontEnd(tFE3DModule* module);
void func_001689B8(void* loader, int flags);
int SYNCTASK_run(int mode);
int MEM_totalunused(void);
extern "C" void* SHAPE_findentry(void* file, const char* name);
cBoarder* __8cBoarder(void* memory);
}
extern char D_002B0070[];
t3Vector func_00166510(const tDrawMatrix* matrix);
float hermite(float from, float to, float fromSlope, float toSlope, float amount);
extern "C" void func_00131838(cUnknown295E90* graphics);
extern "C" void PopViewport(cUnknown295E90* manager);
extern "C" void renderObjectList(cFE3DList* list, tLightMats* lights);
extern "C" void clipGroups(cCourseData* table, const t4Vector* position, float distance);
void setLightMats(tLightMats* lights, const t4Vector* ambient, const t4Vector* direction0, const t4Vector* colour0,
                   const t4Vector* direction1, const t4Vector* colour1, const t4Vector* direction2,
                   const t4Vector* colour2);
extern "C" unsigned int fptoui(float value);
// cFont::text(int, int, const char*, ...) under its symbol: a call with a double as the fourth argument would pick the
// overload that takes a scale.
extern "C" void text__5cFontiiPCce(cFont* font, int x, int y, const char* format, ...);
struct tFE3DModelData { // descriptive name: what the loop over the level's models reads
    int Unknown0;
    char* Patches;
    char* Groups;
    char* Materials;
};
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
// 28.7%: checked against the assembly; the same final values; retail builds the camera at 0x374 as a member object
// (first 1.6 at 0x38C and zeroes, overwritten by the body) before the fonts, so most code is in another order
// The front-end module's constructor: its archives, fonts and lists, and the riders' two big files.
tFE3DModule::tFE3DModule()
{
    Unknown498.init();
    Unknown4C8.init();
    Unknown390 = 100.0f;
    Unknown394 = 0;
    Unknown3A4 = 0;
    Unknown3C8 = 0;
    Unknown46C = 0;
    Unknown374 = 0.0f;
    Unknown378 = -5000.0f;
    Unknown37C = 5000.0f;
    Unknown380 = 0.0f;
    Unknown384 = 0.0f;
    Unknown388 = 0.0f;
    Unknown38C = 0.7853982f;
    Unknown351 = 0;
    Unknown350 = 0;
    Unknown36C = 0.7853982f;
    UnknownScreen48C = 0;
    UnknownScreen488 = 0;
    *reinterpret_cast<int*>(reinterpret_cast<char*>(&D_002913B0) + 0x13C4) = 0;
    Unknown4F0 = 0.0f;
    Unknown358 = 0;
    Unknown4BC = 0;
    Unknown4EC = 0;
    Unknown47C[0] = 0;
    Unknown47C[1] = 0;
    Unknown474[0] = 0;
    Unknown474[1] = 0;
    Unknown470 = 0;
    Unknown360 = -1;
    Unknown484 = 1;
    Unknown4F4 = 1;
    Unknown354 = -1;
    Unknown370 = 1;
    Unknown28.open("data/char/texps2.big", 0x10);
    Unknown10.open("data/char/mdlps2hi.big", 0x10);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", _$_11tFE3DModule);
#ifdef SKIP_ASM
// 99.2%: the destructor of the member at 0x40 is not in line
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
// 67.0%: checked against the assembly; registers and the layout of the main loop; agrees with retail when run (100 trials, 84% covered)
// Runs the front end until it is left; returns what it was left with.
int tFE3DModule::run()
{
    if (gGameData.Unknown1670 & 1) {
        D_002852F8.func_001839D0(1);
        D_002852F8.func_001839D0(0);
    }
    loadFrontEnd(this);
    Unknown0 = 0;
    Unknown4 = 0;
    if (!D_002C48B0) {
        D_002C48B0 = 1;
        D_002852F8.endLoadModule();
        blankForMovie();
        playMovie("data/video/big_5_7.mpc");
        D_002852F8.func_001839D0(1);
        playMovie("data/video/ssx_5_7.mpc");
        D_002852F8.func_001839D0(0);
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
    D_002852F8.endLoadModule();
    D_00295E90.ModuleUploadTextures();
    D_002852F8.func_001839D0(1);
    Unknown8 = D_002852F8.Unknown6DC;
    int first = 1;
    for (;;) {
        gAnimBankMan.updateStreaming();
        while (!Unknown0) {
            if (gPadCache.GetInputs()) {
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
                        float time = getTweenValue();
                        UnknownScreen488->UnknownB48 = time;
                    } else if (result == 3) {
                        goBack();
                        Unknown4EC = 1;
                        float time = getTweenValue();
                        UnknownScreen488->UnknownB48 = time;
                    }
                }
                UnknownScreen488->animate();
            } else {
                if (Unknown0) {
                    break;
                }
                if (!first && D_002913B0.IsFrameReady()) {
                    break;
                }
            }
        }
        if (Unknown0) {
            break;
        }
        updateAudio();
        SYNCTASK_run(0);
        renderFrontEnd(this);
    }
    D_002852F8.func_001839D0(0);
    return Unknown4;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", arcTangent2__Fff);
#ifdef SKIP_ASM
// 96.0%: checked against the assembly; retail keeps y and the zero in each other's saved registers and divides the
// saved copy of y
// The angle of (x, y): an arc tangent over all four quarters.
float arcTangent2(float y, float x)
{
    float from = y;
    if (x == 0.0f) {
        if (from == 0.0f) {
            return from;
        }
        if (!(0.0f <= from)) {
            return -1.5707964f;
        }
        return 1.5707964f;
    }
    y = EA::Math::fATan(from / x);
    if (x < 0.0f) {
        if (0.0f < from) {
            y += 3.1415927f;
        } else {
            y -= 3.1415927f;
        }
    }
    return y;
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
// 93.9%: checked against the assembly; the order of the loads and stores in the second arm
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
        angles[1] = -y - 3.1415927f;
        angles[0] += 3.1415927f;
        angles[2] += 3.1415927f;
    }
    wrapAngle(&angles[0]);
    wrapAngle(&angles[2]);
    return *reinterpret_cast<t3Vector*>(angles);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", matrixToAngles__FPC11tDrawMatrix);
#ifdef SKIP_ASM
// 90.0%: checked against the assembly; the order of two loads and where the middle angle is stored
// The matrix's rotation as three angles.
t3Vector matrixToAngles(const tDrawMatrix* matrix)
{
    const float* m = reinterpret_cast<const float*>(matrix);
    t3Vector v;
    v.Vector.Z = arcTangent2(m[1], -m[0]);
    float c = fCos(v.Vector.Z);
    float y = arcTangent2(c * m[2], m[0]);
    if (c < 0.0f) {
        v.Vector.Y = y + 3.1415927f;
    } else {
        v.Vector.Y = y + 0.0f;
    }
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
// 91.6%: checked against the assembly; where the middle angle is stored before the last call
// The same, taking the rotation's axes in another order.
t3Vector func_00166510(const tDrawMatrix* matrix)
{
    const float* m = reinterpret_cast<const float*>(matrix);
    t3Vector v;
    v.Vector.Z = arcTangent2(m[4], m[0]);
    float c = fCos(v.Vector.Z);
    float y = arcTangent2(-c * m[8], m[0]);
    if (c < 0.0f) {
        v.Vector.Y = y + 3.1415927f;
    } else {
        v.Vector.Y = y + 0.0f;
    }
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
// 51.5%: checked against the assembly; the same calls, arguments and constants; the matrices are built from C++
// and the shared inlines, the flat camera and the lights are laid out otherwise, and retail builds the last case's
// lights over the first ones
// Draws a frame of the front end: the camera from the node the module's list is at, the screen's scene and its own
// things, the flat layer over it, and the fade in, out, or the flash of the screen change.
extern "C" void renderFrontEnd(tFE3DModule* module)
{
    int frames = D_002852F8.Unknown6DC - module->Unknown8;
    module->Unknown8 = D_002852F8.Unknown6DC;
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
    float width = D_002913B0.FrameWidth;
    float height = D_002913B0.FrameHeight;
    D_00295E90.SetViewportWindow(0.0f, 0.0f, width, height);
    func_00131958(&D_00295E90, module->Unknown36C, 1.0f, 7500.0f);
    t3Vector angles = func_00166510(&module->Unknown498.Current->Object->Unknown50);
    t4Vector eye(-50.0f, 0.0f, -30.0f, 1.0f);
    float* kept = &module->Unknown374;
    kept[0] = eye.Vector.X;
    kept[1] = eye.Vector.Y;
    kept[2] = eye.Vector.Z;
    float roll = -module->Unknown388;
    float pitch = -module->Unknown384;
    float yaw = -module->Unknown380;
    t4Matrix view;
    for (int i = 0; i < 4; i++) {
        view.Rows[i] = t4Vector(i == 0 ? 1.0f : 0.0f, i == 1 ? 1.0f : 0.0f, i == 2 ? 1.0f : 0.0f,
                                i == 3 ? 1.0f : 0.0f);
    }
    view.rotate(t4Vector(0.0f, 1.0f, 0.0f, 0.0f), roll);
    view.rotate(t4Vector(1.0f, 0.0f, 0.0f, 0.0f), pitch);
    view.rotate(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), yaw - 1.5707964f);
    t4Vector back(-eye.Vector.X, -eye.Vector.Y, -eye.Vector.Z, 1.0f);
    view.translate(back);
    tDrawMatrix* matrix = D_00295E90.CurrentView;
    *matrix = *reinterpret_cast<const tDrawMatrix*>(&view);
    D_002913B0.setView(*matrix);
    *reinterpret_cast<t3Vector*>(module->Unknown498.Current->Object->UnknownFC) = angles;
    D_00295E90.SetTextureClamp(0);
    t4Vector at(eye.Vector.X, eye.Vector.Y, eye.Vector.Z, 1.0f);
    listGroupsNear(&gCourseData, &at, 5);
    t4Vector from(kept[0], kept[1], kept[2], 1.0f);
    clipGroups(&gCourseData, &from, 30000.0f);
    func_00131838(&D_00295E90);
    tLightMats lights;
    t4Vector ambient(1.0f, 1.0f, 1.0f, 1.0f);
    t4Vector direction0(1.0f, 0.0f, 0.0f, 1.0f);
    t4Vector colour0(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector direction1(1.0f, 0.0f, 0.0f, 1.0f);
    t4Vector colour1(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector direction2(1.0f, 0.0f, 0.0f, 1.0f);
    t4Vector colour2(0.0f, 0.0f, 0.0f, 0.0f);
    setLightMats(&lights, &ambient, &direction0, &colour0, &direction1, &colour1, &direction2, &colour2);
    int saved = *reinterpret_cast<int*>(reinterpret_cast<char*>(&D_002913B0) + 0xC);
    D_00295E90.SetAlphaSort(2, 0);
    *reinterpret_cast<float*>(reinterpret_cast<char*>(&gShapeRenderer) + 0x10) = 2.0f;
    D_00295E90.SetDrawLayer(8);
    D_00295E90.SetDepthMask(1);
    D_00295E90.SetPixelTest(2, 0, 0.08f);
    renderObjectList(&module->Unknown4C8, &lights);
    module->UnknownScreen488->update();
    D_00295E90.SetDepthMask(1);
    D_00295E90.SetPixelTest(2, 0, 0.08f);
    D_00295E90.SetDrawLayer(0xC);
    module->UnknownScreen488->draw(&module->Unknown434);
    module->UnknownScreen488->drawHelp();
    ASSERT(D_00295E90.mViewportStackIdx < 3);
    D_00295E90.ViewportStack[D_00295E90.mViewportStackIdx + 1] = D_00295E90.ViewportStack[D_00295E90.mViewportStackIdx];
    D_00295E90.mViewportStackIdx++;
    ASSERT(D_00295E90.mViewStackIdx < 12);
    D_00295E90.CurrentView[1] = D_00295E90.CurrentView[0];
    D_00295E90.CurrentView++;
    D_00295E90.mViewStackIdx++;
    float flatWidth = D_002913B0.FrameWidth;
    float flatHeight = D_002913B0.FrameHeight;
    D_00295E90.SetViewportWindow(0.0f, 0.0f, flatWidth, flatHeight);
    D_00295E90.setOrtho(-flatWidth * 0.5f, -flatHeight * 0.5f, flatWidth, flatHeight, 1.0f, 7500.0f);
    D_00295E90.CurrentView->identity();
    D_002913B0.setView(*D_00295E90.CurrentView);
    D_00295E90.SetDepthMask(1);
    D_00295E90.SetPixelTest(2, 0, 0.08f);
    int& state = module->Unknown4EC;
    float& fade = module->Unknown4F0;
    int black = 0;
    int fading = 0;
    float shown = 0.0f;
    switch (state) {
    case 1:
        fade -= frames / 60.0f * 8.0f;
        if (fade < 0.0f) {
            debug_printf(D_002B0070);
            state = 3;
            module->switchScreen();
            module->Unknown8 = D_002852F8.Unknown6DC;
        }
        fade = fade < 0.0f ? 0.0f : (fade > 1.0f ? 1.0f : fade);
        if (module->Unknown4F4) {
            black = 1;
        } else {
            shown = 1.0f - fade;
            fading = 1;
        }
        break;
    case 3:
        fade = 0.0f;
        state = 0;
    case 0:
        if (frames >= 5) {
            fade += 0.5f;
        } else {
            fade += frames / 60.0f * 2.0f;
        }
        if (fade > 1.0f) {
            fade = 1.0f;
            state = 2;
        }
        fade = fade < 0.0f ? 0.0f : (fade > 1.0f ? 1.0f : fade);
        if (module->Unknown4F4) {
            black = 1;
        } else {
            shown = hermite(1.0f, 0.0f, 0.0f, -1.0f, fade);
            fading = 1;
        }
        break;
    case 2:
        *reinterpret_cast<int*>(reinterpret_cast<char*>(&D_002913B0) + 0x12D4) =
            fptoui(0.0f * 255.0f) << 16;
        fade = fade < 0.0f ? 0.0f : (fade > 1.0f ? 1.0f : fade);
        *reinterpret_cast<int*>(reinterpret_cast<char*>(&D_002913B0) + 0x238) = fptoui(128.0f);
        {
            tLightMats after;
            t4Vector light(fade, 1.0f, 1.0f, 1.0f);
            setLightMats(&after, &light, &direction0, &colour0, &direction1, &colour1, &direction2, &colour2);
        }
        module->Unknown4F4 = 0;
        break;
    }
    if (black) {
        D_00295E90.SetDrawLayer(0x13);
        D_00295E90.SetBlendMode(3);
        D_00295E90.BoarderRenderSetTexture(-1, 1);
        gShapeRenderer.setColour(1.0f - fade, 1.0f, 1.0f, 1.0f);
        gShapeRenderer.drawRect(-256.0f, -224.0f, 512.0f, 448.0f);
    } else if (fading) {
        shown = shown < 0.0f ? 0.0f : (shown > 1.0f ? 1.0f : shown);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&D_002913B0) + 0x238) =
            fptoui((1.0f - shown) * 128.0f);
    }
    PopViewport(&D_00295E90);
    D_00295E90.mViewStackIdx--;
    D_00295E90.CurrentView--;
    D_002913B0.setView(*D_00295E90.CurrentView);
    D_00295E90.SetAlphaSort(saved, 0);
    D_00295E90.ModuleDrawFrame();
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
// 94.7%: checked against the assembly; the colour is addressed through a register in retail
// Draws the frame rate.
extern "C" void drawFrameRate(tFE3DModule* module)
{
    D_00295E90.SetViewportWindow(0.0f, 0.0f, 640.0f, 480.0f);
    D_00295E90.setOrtho(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    tDrawMatrix* matrix = D_00295E90.CurrentView;
    matrix->identity();
    D_002913B0.setView(*matrix);
    tRGB colour;
    colour.R = 0.859375f;
    colour.G = 0.15625f;
    colour.B = 0.05859375f;
    gShapeRenderer.setColour(colour);
    text__5cFontiiPCce(&module->Unknown3CC, 10, 34,
                       "framerate = %8.2f fps",
                       static_cast<double>(module->UnknownC));
}
#endif

INCLUDE_ASM("fe/fe3dmodule", initCamera__11tFE3DModule);
#ifdef SKIP_ASM
// 99%: the same code; check_func pairs the callee differently.
void tFE3DModule::initCamera()
{
    Unknown498.add(0);
    t3Vector v = matrixToAngles(&Unknown498.Current->Object->Unknown50);
    Unknown388 = v.Vector.X;
    Unknown384 = v.Vector.Y;
    Unknown380 = v.Vector.Z;
}
#endif

INCLUDE_ASM("fe/fe3dmodule", loadFrontEnd);
#ifdef SKIP_ASM
// 73.8%: checked against the assembly; registers and how the patch loop is addressed; agrees with retail when run (100 trials, 74% covered)
// Loads what the front end needs: the level's materials made plain, the fonts, the HUD's texture, the two riders
// and the lists.
extern "C" void loadFrontEnd(tFE3DModule* module)
{
    D_00295E90.ModuleInitTextures(0);
    loadCourse(&gCourseData, -1);
    char* level = reinterpret_cast<char*>(&gCourseData);
    for (int i = 0; i < (*reinterpret_cast<int*>(level) ? *reinterpret_cast<int*>(level + 0xAE4) : 0); i++) {
        tFE3DModelData* model = 0;
        if (i != 0xFFFF) {
            ASSERT(i >= 0 && i < *reinterpret_cast<int*>(level + 0xAE4));
            model = *reinterpret_cast<tFE3DModelData**>(*reinterpret_cast<char**>(level + 0xC) + i * 8);
        }
        if (model) {
            short side = *reinterpret_cast<short*>(*reinterpret_cast<char**>(level) + 0x42);
            for (int j = 0; j < side * side; j++) {
                char* patch = model->Patches + j * 0x30;
                if (patch) {
                    char* group = model->Groups + *reinterpret_cast<short*>(patch + 0x10) * 4;
                    int count = *reinterpret_cast<short*>(patch + 4);
                    unsigned short* index = reinterpret_cast<unsigned short*>(group + 2);
                    for (int k = 0; k < count; k++, index += 2) {
                        char* material = model->Materials + *index * 0x110;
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
    module->Unknown400.loadFont("data/fonts/locale.sfn", 0);
    module->Unknown400.ScaleX = 1.25f;
    module->Unknown400.ScaleY = 1.0f;
    void* file = REAL__loadfileadr_("data/textures/hud.ssh", 0);
    SHAPE* shape = reinterpret_cast<SHAPE*>(SHAPE_findentry(file, "blay"));
    module->Unknown468 = D_00295E90.AddTexture(shape, "blay", 0);
    REAL__MEM_free(file);
    for (int n = 0; n < 2; n++) {
        char loader[0x10];
        *reinterpret_cast<char**>(loader + 4) = D_002B0258;
        module->Unknown364[n] = __8cBoarder(operator new(0x8590, "FeBdr", 0x10));
        reinterpret_cast<tUnknown1E8970*>(loader)->initRiderTextures(module->Unknown364[n], 0);
        func_001689B8(loader, 2);
    }
    module->Unknown4C8.remAll();
    t4Vector position(0.0f, 0.0f, 0.0f, 1.0f);
    listGroupsNear(&gCourseData, &position, 0x14);
    int used = MEM_totalunused();
    debug_printf("FE memory unused(%d) used(%d)\n", used, 0x8000002 - MEM_totalunused());
}
#endif

INCLUDE_ASM("fe/fe3dmodule", unloadFrontEnd__11tFE3DModule);
#ifdef SKIP_ASM
// 99%: the same code; check_func pairs one reference differently.
void tFE3DModule::unloadFrontEnd()
{
    freeCourse(&gCourseData);
    Unknown4C8.remAll();
    Unknown498.remAll();
    D_00295E90.ModulePurgeTextures();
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

INCLUDE_ASM("fe/fe3dmodule", func_001681A8__Fv);
#ifdef SKIP_ASM
void func_001681A8()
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
// 96.1%: checked against the assembly; retail loads D_0027BC04 through lui and shares the last store otherwise
// Which screen comes after this one, and for which player.
void tFE3DModule::getNextScreen(int* screen, int* value)
{
    *value = Unknown46C;
    switch (UnknownScreen488->UnknownB38) {
    case 1:
        *screen = 2;
        break;
    case 2:
        if (D_0027BC04[0] != 1 && gPadCache.GetPad(1)->Connected) {
            *screen = 9;
        } else {
            *screen = 4;
        }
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
// 67.7%: checked against the assembly; retail keeps a second copy of the entry's address for the screen number
void tFE3DModule::popHistory()
{
    gFE3DHistoryCount--;
    Unknown490 = gFE3DHistory[gFE3DHistoryCount].Selected;
    Unknown494 = gFE3DHistory[gFE3DHistoryCount].Player;
    UnknownScreen48C = createScreen(gFE3DHistory[gFE3DHistoryCount].Screen);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", pushHistory__11tFE3DModule);
#ifdef SKIP_ASM
// 82.6%: checked against the assembly; the same calls and stores; retail computes the entry's address twice and
// saves registers in another order
void tFE3DModule::pushHistory()
{
    if (gFE3DHistoryCount < 10) {
        cFE3DScreen* screen = UnknownScreen488;
        int player = Unknown46C;
        int selected = screen->getEntryIndex(screen->getCursorId(player), player);
        gFE3DHistory[gFE3DHistoryCount].Selected = selected;
        gFE3DHistory[gFE3DHistoryCount].Screen = UnknownScreen488->UnknownB38;
        gFE3DHistory[gFE3DHistoryCount].Player = player;
        gFE3DHistoryCount++;
        Unknown490 = -1;
    }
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

INCLUDE_ASM("fe/fe3dmodule", ModulePurgeTextures__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::ModulePurgeTextures()
{
    D_002913B0.PurgeTextures();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", ModuleUploadTextures__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::ModuleUploadTextures()
{
    D_002913B0.UploadTextures();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", ModuleInitTextures__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::ModuleInitTextures(int value)
{
    D_002913B0.InitTextures(value);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", moduleSetTexture__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void moduleSetTexture(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("fe/fe3dmodule", moduleSetTextureClamp__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void moduleSetTextureClamp(cUnknown295E90* graphics, int value)
{
    D_002913B0.SetTextureClamp(value, 1);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", moduleSetAlphaSort__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void moduleSetAlphaSort(cUnknown295E90* graphics, int value, int value2)
{
    D_002913B0.SetAlphaSort(value, value2);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", moduleSetDrawLayer__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void moduleSetDrawLayer(cUnknown295E90* graphics, int layer)
{
    D_002913B0.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", moduleSetPixelTest__FP14cUnknown295E90iif);
#ifdef SKIP_ASM
void moduleSetPixelTest(cUnknown295E90* graphics, int value, int value2, float f)
{
    D_002913B0.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", moduleSetDepthMask__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void moduleSetDepthMask(cUnknown295E90* graphics, int value)
{
    D_002913B0.SetDepthMask(value, 1);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", moduleSetBlendMode__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void moduleSetBlendMode(cUnknown295E90* graphics, int value)
{
    D_002913B0.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", moduleApplyView__FP14cUnknown295E90);
#ifdef SKIP_ASM
void moduleApplyView(cUnknown295E90* graphics)
{
    D_002913B0.ApplyView();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", modulePopViewport);
#ifdef SKIP_ASM
// 92.9%: checked against the assembly; the prologue's saves and the view pointer's set-up are in another order;
// two instructions short
// Goes back to the view before (a copy of tu_0012F290's PopViewport).
extern "C" void modulePopViewport(cUnknown295E90* graphics)
{
    graphics->mViewportStackIdx--;
    cUnknown295E90::tView& view = graphics->ViewportStack[graphics->mViewportStackIdx];
    graphics->SetViewportWindow(view.X, view.Y, view.W, view.H);
    if (view.IsOrthographic == 0) {
        func_00131958(graphics, view.Fov, view.ZNear, view.ZFar);
    } else {
        float left = view.Left;
        float top = view.Top;
        float right = view.Right;
        float bottom = view.Bottom;
        float zNear = view.ZNear;
        float zFar = view.ZFar;
        cUnknown295E90::tView& current = graphics->ViewportStack[graphics->mViewportStackIdx];
        current.IsOrthographic = 1;
        current.Left = left;
        current.Top = top;
        current.Right = right;
        current.Bottom = bottom;
        current.ZNear = zNear;
        current.ZFar = zFar;
        D_002913B0.SetViewportOrthographic(current.X, current.Y, current.W, current.H, current.ZNear, current.ZFar,
                                 current.Left, current.Top, current.Right, current.Bottom);
    }
}
#endif

INCLUDE_ASM("fe/fe3dmodule", ModuleSetViewportPerspective__14cUnknown295E90fff);
#ifdef SKIP_ASM
void cUnknown295E90::ModuleSetViewportPerspective(float fov, float zNear, float zFar)
{
    tView& view = ViewportStack[mViewportStackIdx];
    view.IsOrthographic = 0;
    view.ZNear = zNear;
    view.ZFar = zFar;
    view.Fov = fov;
    D_002913B0.SetViewportPerspective(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", ModuleSetViewportWindow__14cUnknown295E90ffff);
#ifdef SKIP_ASM
void cUnknown295E90::ModuleSetViewportWindow(float x, float y, float w, float h)
{
    ViewportStack[mViewportStackIdx].X = x;
    ViewportStack[mViewportStackIdx].Y = y;
    ViewportStack[mViewportStackIdx].W = w;
    ViewportStack[mViewportStackIdx].H = h;
    D_002913B0.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("fe/fe3dmodule", ModuleDrawFrame__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::ModuleDrawFrame()
{
    D_002913B0.DrawFrame();
}
#endif

INCLUDE_ASM("fe/fe3dmodule", func_001689B8);
#ifdef SKIP_ASM
// This unit's copy of the loader's destructor.
extern "C" void func_001689B8(void* loader, int flags)
{
    *reinterpret_cast<char**>(static_cast<char*>(loader) + 4) = D_002B0258;
    if (flags & 1) {
        ::operator delete(loader);
    }
}
#endif

INCLUDE_ASM("fe/fe3dmodule", moduleFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void moduleFreeBlock(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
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
