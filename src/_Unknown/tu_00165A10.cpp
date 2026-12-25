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
#include "main/gametable.h"
#include "math/eamath.h"
#include "render/unknown337fe8.h"
extern cGameData gGameData;
void func_00165A20(float value, float period);
extern float D_002C5B80;
extern float D_002C5B84;
extern int D_002C48AC;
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
t3Vector func_00166448(const tDrawMatrix* matrix);
float func_00166208(float y, float x);
void func_001662B8(float* angle);
t3Vector func_00166368(float* angles);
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
class cUnknown146910 {
public:
    char Unknown0000[0x100]; // placeholder: the object is not small data
    int updateStreaming();
};
extern cUnknown146910 D_002795B8;
extern c2DRender gShapeRenderer;
extern cCourseData gCourseData;
extern int D_002C48B0;
extern int D_0027BC04[];
extern char D_002B0258[];
void func_00170BB8();
void func_00170C30();
int func_00170F50(const char* name);
void func_001681A8();
void debug_printf(const char* format, ...);
extern "C" void loadCourse(cCourseData* table, int index);
void listGroupsNear(cCourseData* table, const t4Vector* position, int count);
class tUnknown1E8970 {
public:
    void func_001E94D0(); // the constructor
    void func_001E8970(char* rider, int flag);
};
void func_001E9510(tUnknown1E8970* loader, int flags);
extern "C" {
void func_00167BE0(tFE3DModule* module);
void func_001665D0(tFE3DModule* module);
void func_001689B8(void* loader, int flags);
int SYNCTASK_run(int mode);
int MEM_totalunused(void);
extern "C" void* func_0023BFF0(void* file, const char* name);
void* __8cBoarder(void* memory);
}
extern char D_002B0070[];
t3Vector func_00166510(const tDrawMatrix* matrix);
float hermite(float from, float to, float fromSlope, float toSlope, float amount);
extern "C" void func_00131838(cUnknown295E90* graphics);
extern "C" void PopViewport(cUnknown295E90* manager);
extern "C" void func_00169E50(cFE3DList* list, tLightMats* lights);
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
struct cModuleLoader { // the member at 0x40, a tUnknown1E8970 (descriptive name)
    char Unknown0[0x324];
    cModuleLoader() { reinterpret_cast<tUnknown1E8970*>(this)->func_001E94D0(); }
    ~cModuleLoader() { func_001E9510(reinterpret_cast<tUnknown1E8970*>(this), 2); }
};
struct tFE3DRiderObject { // descriptive name: a rider, of which only the destructor is needed
    virtual ~tFE3DRiderObject();
};
// The front-end module as its own code sees it; the screens read it as tFE3DModule (fe/fe3dscreen).
class cUnknown165B58 {
public:
    /* 0x000 */ int Unknown0; // set when the front end is to be left
    /* 0x004 */ int Unknown4; // what it was left with
    /* 0x008 */ int Unknown8;
    /* 0x00C */ float UnknownC;
    /* 0x010 */ cMemoryBigFile Unknown10;
    /* 0x028 */ cMemoryBigFile Unknown28;
    /* 0x040 */ cModuleLoader Unknown40;
    /* 0x364 */ tFE3DRiderObject* Unknown364[2];
    /* 0x36C */ float Unknown36C;
    /* 0x370 */ int Unknown370;
    /* 0x374 */ float Unknown374;
    /* 0x378 */ float Unknown378;
    /* 0x37C */ float Unknown37C;
    /* 0x380 */ float Unknown380;
    /* 0x384 */ float Unknown384;
    /* 0x388 */ float Unknown388;
    /* 0x38C */ float Unknown38C;
    /* 0x390 */ char Unknown390[0x3C];
    /* 0x3CC */ cFont Unknown3CC;
    /* 0x400 */ cFont Unknown400;
    /* 0x434 */ cFont Unknown434;
    /* 0x468 */ int Unknown468;
    /* 0x46C */ int Unknown46C;
    /* 0x470 */ int Unknown470;
    /* 0x474 */ int Unknown474[2];
    /* 0x47C */ int Unknown47C[2];
    /* 0x484 */ int Unknown484;
    /* 0x488 */ cFE3DScreen* Unknown488;
    /* 0x48C */ cFE3DScreen* Unknown48C;
    /* 0x490 */ char Unknown490[0x8];
    /* 0x498 */ cFE3DObjectUnknown118 Unknown498;
    /* 0x4B8 */ char Unknown4B8[0x4];
    /* 0x4BC */ int Unknown4BC;
    /* 0x4C0 */ char Unknown4C0[0x8];
    /* 0x4C8 */ cFE3DObjectUnknown118 Unknown4C8;
    /* 0x4E8 */ char Unknown4E8[0x4];
    /* 0x4EC */ int Unknown4EC;
    /* 0x4F0 */ float Unknown4F0;
    /* 0x4F4 */ int Unknown4F4;

    // The other fields below 0x364.
    char& byte(int offset) { return reinterpret_cast<char*>(this)[offset]; }
    cUnknown165B58();
    ~cUnknown165B58();
    int func_00165F18();
};
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165A10__11cFE3DScreenf);
#ifdef SKIP_ASM
void cFE3DScreen::func_00165A10(float now)
{
    func_00165A20(now - Unknown0, 1209600.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165A20__Fff);
#ifdef SKIP_ASM
void func_00165A20(float value, float period)
{
    D_002C5B80 = value;
    D_002C5B84 = period;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165A30__Ffff);
#ifdef SKIP_ASM
bool func_00165A30(float x, float length, float rate)
{
    if (rate == 0.0f) {
        if (x <= D_002C5B80) {
            return true;
        }
    } else if (x <= D_002C5B80 && D_002C5B80 < x + length * rate) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165A98__FPfT0);
#ifdef SKIP_ASM
void func_00165A98(float* value, float* period)
{
    *value = D_002C5B80;
    *period = D_002C5B84;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165AB0__Fff);
#ifdef SKIP_ASM
void func_00165AB0(float value, float period)
{
    D_002C5B80 = value;
    D_002C5B84 = period;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165AC0__Fff);
#ifdef SKIP_ASM
void func_00165AC0(float delta, float period)
{
    D_002C5B80 -= delta;
    float value = fmodf(D_002C5B80, period);
    D_002C5B84 = period;
    D_002C5B80 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165B00__Fv);
#ifdef SKIP_ASM
float func_00165B00()
{
    return D_002C5B80;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165B08__Fff);
#ifdef SKIP_ASM
float func_00165B08(float from, float to)
{
    return (to - from) * D_002C5B80 / D_002C5B84 + from;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165B28__Fii);
#ifdef SKIP_ASM

int func_00165B28(int from, int to)
{
    return static_cast<int>((to - from) * D_002C5B80 / D_002C5B84) + from;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", __14cUnknown165B58);
#ifdef SKIP_ASM
// 28.7%: checked against the assembly; the same final values; retail builds the camera at 0x374 as a member object
// (first 1.6 at 0x38C and zeroes, overwritten by the body) before the fonts, so most code is in another order
// The front-end module's constructor: its archives, fonts and lists, and the riders' two big files.
cUnknown165B58::cUnknown165B58()
{
    reinterpret_cast<cFE3DLink*>(&Unknown498)->func_001697D0();
    reinterpret_cast<cFE3DLink*>(&Unknown4C8)->func_001697D0();
    *reinterpret_cast<float*>(&byte(0x390)) = 100.0f;
    *reinterpret_cast<int*>(&byte(0x394)) = 0;
    *reinterpret_cast<int*>(&byte(0x3A4)) = 0;
    *reinterpret_cast<int*>(&byte(0x3C8)) = 0;
    Unknown46C = 0;
    Unknown374 = 0.0f;
    Unknown378 = -5000.0f;
    Unknown37C = 5000.0f;
    Unknown380 = 0.0f;
    Unknown384 = 0.0f;
    Unknown388 = 0.0f;
    Unknown38C = 0.7853982f;
    byte(0x351) = 0;
    byte(0x350) = 0;
    Unknown36C = 0.7853982f;
    Unknown48C = 0;
    Unknown488 = 0;
    *reinterpret_cast<int*>(reinterpret_cast<char*>(&D_002913B0) + 0x13C4) = 0;
    Unknown4F0 = 0.0f;
    *reinterpret_cast<int*>(&byte(0x358)) = 0;
    Unknown4BC = 0;
    Unknown4EC = 0;
    Unknown47C[0] = 0;
    Unknown47C[1] = 0;
    Unknown474[0] = 0;
    Unknown474[1] = 0;
    Unknown470 = 0;
    *reinterpret_cast<int*>(&byte(0x360)) = -1;
    Unknown484 = 1;
    Unknown4F4 = 1;
    *reinterpret_cast<int*>(&byte(0x354)) = -1;
    Unknown370 = 1;
    Unknown28.open("data/char/texps2.big", 0x10);
    Unknown10.open("data/char/mdlps2hi.big", 0x10);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", _$_14cUnknown165B58);
#ifdef SKIP_ASM
// 99.2%: the destructor of the member at 0x40 is not in line
// Leaves the screens, stops the sound and frees the riders.
cUnknown165B58::~cUnknown165B58()
{
    if (Unknown488) {
        Unknown488->func_00170AA0();
        delete Unknown488;
        Unknown488 = 0;
    }
    if (Unknown48C) {
        Unknown48C->func_00170AA0();
        delete Unknown48C;
        Unknown48C = 0;
    }
    reinterpret_cast<tFE3DModule*>(this)->func_00167EF8();
    gpBXAudio->FrontEndPurge();
    for (int i = 0; i < 2; i++) {
        delete Unknown364[i];
    }
    Unknown28.close();
    Unknown10.close();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00165F18__14cUnknown165B58);
#ifdef SKIP_ASM
// 67.0%: checked against the assembly; registers and the layout of the main loop; agrees with retail when run (100 trials, 84% covered)
// Runs the front end until it is left; returns what it was left with.
int cUnknown165B58::func_00165F18()
{
    if (*reinterpret_cast<int*>(reinterpret_cast<char*>(&gGameData) + 0x1670) & 1) {
        D_002852F8.func_001839D0(1);
        D_002852F8.func_001839D0(0);
    }
    tFE3DModule* module = reinterpret_cast<tFE3DModule*>(this);
    func_00167BE0(module);
    Unknown0 = 0;
    Unknown4 = 0;
    if (!D_002C48B0) {
        D_002C48B0 = 1;
        D_002852F8.func_00184088();
        func_00170BB8();
        func_00170F50("data/video/big_5_7.mpc");
        D_002852F8.func_001839D0(1);
        func_00170F50("data/video/ssx_5_7.mpc");
        D_002852F8.func_001839D0(0);
        func_00170C30();
    }
    gpBXAudio->FrontEndLoad();
    int flags = *reinterpret_cast<int*>(reinterpret_cast<char*>(&gGameData) + 0x1670);
    if (flags & 8) {
        module->func_001684F8(5);
    } else if (flags & 0x10) {
        *reinterpret_cast<int*>(reinterpret_cast<char*>(&gGameData) + 0x14F0) = 4;
        module->func_001684F8(3);
    } else {
        module->func_001684A8();
        cFE3DScreen* screen = module->func_00167648(0);
        Unknown488 = screen;
        screen->func_0016DE18();
    }
    D_002852F8.func_00184088();
    D_00295E90.func_00168740();
    D_002852F8.func_001839D0(1);
    Unknown8 = D_002852F8.Unknown6DC;
    int first = 1;
    for (;;) {
        D_002795B8.updateStreaming();
        while (!Unknown0) {
            if (gPadCache.GetInputs()) {
                func_001681A8();
                first = 0;
                if (Unknown4EC != 1) {
                    Unknown488->func_001701F0(-1);
                    Unknown488->func_001701F0(0);
                    Unknown488->func_001701F0(1);
                    int result = Unknown488->func_0016DC60();
                    if (result == 4) {
                        module->func_00168320();
                        Unknown4EC = 1;
                        float time = func_00165B00();
                        Unknown488->UnknownB48 = time;
                    } else if (result == 3) {
                        module->func_001682A0();
                        Unknown4EC = 1;
                        float time = func_00165B00();
                        Unknown488->UnknownB48 = time;
                    }
                }
                Unknown488->func_0016F8F8();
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
        module->func_00168038();
        SYNCTASK_run(0);
        func_001665D0(module);
    }
    D_002852F8.func_001839D0(0);
    return Unknown4;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00166208__Fff);
#ifdef SKIP_ASM
// 96.0%: checked against the assembly; retail keeps y and the zero in each other's saved registers and divides the
// saved copy of y
// The angle of (x, y): an arc tangent over all four quarters.
float func_00166208(float y, float x)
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

INCLUDE_ASM("_Unknown/tu_00165A10", func_001662B8__FPf);
#ifdef SKIP_ASM
// Wraps the angle into -pi..pi, in place.
void func_001662B8(float* angle)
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

INCLUDE_ASM("_Unknown/tu_00165A10", func_00166368__FPf);
#ifdef SKIP_ASM
// 93.9%: checked against the assembly; the order of the loads and stores in the second arm
// The same rotation with its second angle brought within a quarter turn.
t3Vector func_00166368(float* angles)
{
    func_001662B8(&angles[1]);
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
    func_001662B8(&angles[0]);
    func_001662B8(&angles[2]);
    return *reinterpret_cast<t3Vector*>(angles);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00166448__FPC11tDrawMatrix);
#ifdef SKIP_ASM
// 90.0%: checked against the assembly; the order of two loads and where the middle angle is stored
// The matrix's rotation as three angles.
t3Vector func_00166448(const tDrawMatrix* matrix)
{
    const float* m = reinterpret_cast<const float*>(matrix);
    t3Vector v;
    v.Vector.Z = func_00166208(m[1], -m[0]);
    float c = fCos(v.Vector.Z);
    float y = func_00166208(c * m[2], m[0]);
    if (c < 0.0f) {
        v.Vector.Y = y + 3.1415927f;
    } else {
        v.Vector.Y = y + 0.0f;
    }
    v.Vector.X = func_00166208(m[6], -m[10]);
    float angles[3];
    angles[0] = v.Vector.X;
    angles[1] = v.Vector.Y;
    angles[2] = v.Vector.Z;
    return func_00166368(angles);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00166510__FPC11tDrawMatrix);
#ifdef SKIP_ASM
// 91.6%: checked against the assembly; where the middle angle is stored before the last call
// The same, taking the rotation's axes in another order.
t3Vector func_00166510(const tDrawMatrix* matrix)
{
    const float* m = reinterpret_cast<const float*>(matrix);
    t3Vector v;
    v.Vector.Z = func_00166208(m[4], m[0]);
    float c = fCos(v.Vector.Z);
    float y = func_00166208(-c * m[8], m[0]);
    if (c < 0.0f) {
        v.Vector.Y = y + 3.1415927f;
    } else {
        v.Vector.Y = y + 0.0f;
    }
    v.Vector.X = func_00166208(m[9], m[10]);
    float angles[3];
    angles[0] = v.Vector.X;
    angles[1] = v.Vector.Y;
    angles[2] = v.Vector.Z;
    return func_00166368(angles);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001665D0);
#ifdef SKIP_ASM
// 51.5%: checked against the assembly; the same calls, arguments and constants; the matrices are built from C++
// and the shared inlines, the flat camera and the lights are laid out otherwise, and retail builds the last case's
// lights over the first ones
// Draws a frame of the front end: the camera from the node the module's list is at, the screen's scene and its own
// things, the flat layer over it, and the fade in, out, or the flash of the screen change.
extern "C" void func_001665D0(tFE3DModule* module)
{
    char* bytes = reinterpret_cast<char*>(module);
    int frames = D_002852F8.Unknown6DC - *reinterpret_cast<int*>(bytes + 8);
    *reinterpret_cast<int*>(bytes + 8) = D_002852F8.Unknown6DC;
    float& rate = *reinterpret_cast<float*>(bytes + 0xC);
    if (frames > 0) {
        rate = rate * 0.95f + 60.0f / frames * 0.05f;
    }
    if (frames >= 3) {
        frames = 2;
    }
    if (!module->Unknown484) {
        return;
    }
    float width = D_002913B0.Unknown240;
    float height = D_002913B0.Unknown244;
    D_00295E90.SetViewportWindow(0.0f, 0.0f, width, height);
    func_00131958(&D_00295E90, *reinterpret_cast<float*>(bytes + 0x36C), 1.0f, 7500.0f);
    char* object = reinterpret_cast<char*>(**reinterpret_cast<int***>(bytes + 0x4A8));
    t3Vector angles = func_00166510(reinterpret_cast<const tDrawMatrix*>(object + 0x50));
    t4Vector eye(-50.0f, 0.0f, -30.0f, 1.0f);
    float* kept = reinterpret_cast<float*>(bytes + 0x374);
    kept[0] = eye.Vector.X;
    kept[1] = eye.Vector.Y;
    kept[2] = eye.Vector.Z;
    float roll = -*reinterpret_cast<float*>(bytes + 0x388);
    float pitch = -*reinterpret_cast<float*>(bytes + 0x384);
    float yaw = -*reinterpret_cast<float*>(bytes + 0x380);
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
    tDrawMatrix* matrix = D_00295E90.Unknown3D4;
    *matrix = *reinterpret_cast<const tDrawMatrix*>(&view);
    D_002913B0.setView(*matrix);
    *reinterpret_cast<t3Vector*>(reinterpret_cast<char*>(**reinterpret_cast<int***>(bytes + 0x4A8)) + 0xFC) = angles;
    D_00295E90.func_0011ECF8(0);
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
    D_00295E90.func_0011ED08(2, 0);
    *reinterpret_cast<float*>(reinterpret_cast<char*>(&gShapeRenderer) + 0x10) = 2.0f;
    D_00295E90.SetDrawLayer(8);
    D_00295E90.func_0011ED38(1);
    D_00295E90.SetPixelTest(2, 0, 0.08f);
    func_00169E50(reinterpret_cast<cFE3DList*>(bytes + 0x4C8), &lights);
    module->UnknownScreen488->func_0016CF38();
    D_00295E90.func_0011ED38(1);
    D_00295E90.SetPixelTest(2, 0, 0.08f);
    D_00295E90.SetDrawLayer(0xC);
    module->UnknownScreen488->func_0016CF98(reinterpret_cast<int>(bytes + 0x434));
    module->UnknownScreen488->func_0016D9A8();
    ASSERT(D_00295E90.View < 3);
    D_00295E90.Views[D_00295E90.View + 1] = D_00295E90.Views[D_00295E90.View];
    D_00295E90.View++;
    ASSERT(D_00295E90.Unknown3D0 < 12);
    D_00295E90.Unknown3D4[1] = D_00295E90.Unknown3D4[0];
    D_00295E90.Unknown3D4++;
    D_00295E90.Unknown3D0++;
    float flatWidth = D_002913B0.Unknown240;
    float flatHeight = D_002913B0.Unknown244;
    D_00295E90.SetViewportWindow(0.0f, 0.0f, flatWidth, flatHeight);
    D_00295E90.setOrtho(-flatWidth * 0.5f, -flatHeight * 0.5f, flatWidth, flatHeight, 1.0f, 7500.0f);
    D_00295E90.Unknown3D4->identity();
    D_002913B0.setView(*D_00295E90.Unknown3D4);
    D_00295E90.func_0011ED38(1);
    D_00295E90.SetPixelTest(2, 0, 0.08f);
    int& state = *reinterpret_cast<int*>(bytes + 0x4EC);
    float& fade = *reinterpret_cast<float*>(bytes + 0x4F0);
    int black = 0;
    int fading = 0;
    float shown = 0.0f;
    switch (state) {
    case 1:
        fade -= frames / 60.0f * 8.0f;
        if (fade < 0.0f) {
            debug_printf(D_002B0070);
            state = 3;
            module->func_001678E0();
            *reinterpret_cast<int*>(bytes + 8) = D_002852F8.Unknown6DC;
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
        D_00295E90.func_0011ED48(3);
        D_00295E90.func_0011ECD8(-1, 1);
        gShapeRenderer.setColour(1.0f - fade, 1.0f, 1.0f, 1.0f);
        gShapeRenderer.drawRect(-256.0f, -224.0f, 512.0f, 448.0f);
    } else if (fading) {
        shown = shown < 0.0f ? 0.0f : (shown > 1.0f ? 1.0f : shown);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&D_002913B0) + 0x238) =
            fptoui((1.0f - shown) * 128.0f);
    }
    PopViewport(&D_00295E90);
    D_00295E90.Unknown3D0--;
    D_00295E90.Unknown3D4--;
    D_002913B0.setView(*D_00295E90.Unknown3D4);
    D_00295E90.func_0011ED08(saved, 0);
    D_00295E90.func_001689A8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167648__11tFE3DModulei);
#ifdef SKIP_ASM
// Makes a screen by its number.
cFE3DScreen* tFE3DModule::func_00167648(int screen)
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

INCLUDE_ASM("_Unknown/tu_00165A10", func_001678E0__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_001678E0()
{
    func_00168128();
    if (UnknownScreen488) {
        UnknownScreen488->func_00170AA0();
        delete UnknownScreen488;
        UnknownScreen488 = 0;
    }
    func_00168430();
    if (Unknown490 >= 0) {
        int player = Unknown46C;
        UnknownScreen488->func_0016FD90(UnknownScreen488->func_0016F2A8(Unknown490, player), player);
        Unknown490 = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167990__Fv);
#ifdef SKIP_ASM
void func_00167990()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167998);
#ifdef SKIP_ASM
// 94.7%: checked against the assembly; the colour is addressed through a register in retail
// Draws the frame rate.
extern "C" void func_00167998(tFE3DModule* module)
{
    D_00295E90.SetViewportWindow(0.0f, 0.0f, 640.0f, 480.0f);
    D_00295E90.setOrtho(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    tDrawMatrix* matrix = D_00295E90.Unknown3D4;
    matrix->identity();
    D_002913B0.setView(*matrix);
    tRGB colour;
    colour.R = 0.859375f;
    colour.G = 0.15625f;
    colour.B = 0.05859375f;
    gShapeRenderer.setColour(colour);
    text__5cFontiiPCce(reinterpret_cast<cFont*>(reinterpret_cast<char*>(module) + 0x3CC), 10, 34,
                       "framerate = %8.2f fps",
                       static_cast<double>(*reinterpret_cast<float*>(reinterpret_cast<char*>(module) + 0xC)));
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167B88__11tFE3DModule);
#ifdef SKIP_ASM
// 99%: the same code; check_func pairs the callee differently.
void tFE3DModule::func_00167B88()
{
    Unknown498.func_00169B50(0);
    t3Vector v = func_00166448(&reinterpret_cast<cFE3DObject*>(*Unknown498.Current)->Unknown50);
    Unknown388 = v.Vector.X;
    Unknown384 = v.Vector.Y;
    Unknown380 = v.Vector.Z;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167BE0);
#ifdef SKIP_ASM
// 73.8%: checked against the assembly; registers and how the patch loop is addressed; agrees with retail when run (100 trials, 74% covered)
// Loads what the front end needs: the level's materials made plain, the fonts, the HUD's texture, the two riders
// and the lists.
extern "C" void func_00167BE0(tFE3DModule* module)
{
    char* bytes = reinterpret_cast<char*>(module);
    D_00295E90.func_00168750(0);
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
    module->func_00167B88();
    reinterpret_cast<cFont*>(bytes + 0x3CC)->loadFont("data/fonts/smlfont.sfn", 0);
    reinterpret_cast<cFont*>(bytes + 0x434)->loadFont("data/fonts/fehemi.sfn", 0);
    reinterpret_cast<cFont*>(bytes + 0x400)->loadFont("data/fonts/locale.sfn", 0);
    *reinterpret_cast<float*>(bytes + 0x418) = 1.25f;
    *reinterpret_cast<float*>(bytes + 0x41C) = 1.0f;
    void* file = REAL__loadfileadr_("data/textures/hud.ssh", 0);
    SHAPE* shape = reinterpret_cast<SHAPE*>(func_0023BFF0(file, "blay"));
    *reinterpret_cast<int*>(bytes + 0x468) = D_00295E90.func_001BE538(shape, "blay", 0);
    REAL__MEM_free(file);
    for (int n = 0; n < 2; n++) {
        char loader[0x10];
        *reinterpret_cast<char**>(loader + 4) = D_002B0258;
        module->Unknown364[n] = reinterpret_cast<tFE3DRider*>(__8cBoarder(
            operator new(0x8590, "FeBdr", 0x10)));
        reinterpret_cast<tUnknown1E8970*>(loader)->func_001E8970(reinterpret_cast<char*>(module->Unknown364[n]), 0);
        func_001689B8(loader, 2);
    }
    reinterpret_cast<cFE3DList*>(bytes + 0x4C8)->func_00169BE8();
    t4Vector position(0.0f, 0.0f, 0.0f, 1.0f);
    listGroupsNear(&gCourseData, &position, 0x14);
    int used = MEM_totalunused();
    debug_printf("FE memory unused(%d) used(%d)\n", used, 0x8000002 - MEM_totalunused());
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167EF8__11tFE3DModule);
#ifdef SKIP_ASM
// 99%: the same code; check_func pairs one reference differently.
void tFE3DModule::func_00167EF8()
{
    freeCourse(&gCourseData);
    Unknown4C8.func_00169BE8();
    Unknown498.func_00169BE8();
    D_00295E90.func_00168730();
    if (UnknownScreen488) {
        UnknownScreen488->func_00170AA0();
        delete UnknownScreen488;
        UnknownScreen488 = 0;
    }
    delete Unknown4C4;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167F88__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_00167F88()
{
    if (!Unknown498.Unknown8) {
        Unknown498.func_00169EF8();
        Unknown498.func_00169F70();
        Unknown498.func_00169C98();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00167FD8__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_00167FD8()
{
    if (!Unknown4C8.Unknown8) {
        Unknown4C8.func_00169EF8();
        Unknown4C8.func_00169F70();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168020__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_00168020()
{
    gpBXAudio->func_001FAED8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168028__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_00168028()
{
    gpBXAudio->func_001FAF10();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168030__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_00168030()
{
    gpBXAudio->func_001FD340();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168038__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_00168038()
{
    gpBXAudio->Update(1.0f / 60.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168070__11tFE3DModulei);
#ifdef SKIP_ASM
// Starts the front end's sound for one of its events, unless it is still playing.
void tFE3DModule::func_00168070(int event)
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

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168120__Fv);
#ifdef SKIP_ASM
void func_00168120()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168128__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_00168128()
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
        gpBXAudio->func_00207088(Unknown354);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001681A8__Fv);
#ifdef SKIP_ASM
void func_001681A8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001681B0__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_001681B0()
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

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168268__11tFE3DModulei);
#ifdef SKIP_ASM
int tFE3DModule::func_00168268(int player)
{
    ASSERT(player < 2);
    return gGameData.getRiderId(player);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168290__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_00168290()
{
    Unknown0 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001682A0__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_001682A0()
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
    func_00168598();
    func_00168028();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168320__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_00168320()
{
    func_00168600();
    func_00168020();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168348__11tFE3DModulePiT1);
#ifdef SKIP_ASM
// 96.1%: checked against the assembly; retail loads D_0027BC04 through lui and shares the last store otherwise
// Which screen comes after this one, and for which player.
void tFE3DModule::func_00168348(int* screen, int* value)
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

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168430__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_00168430()
{
    UnknownScreen488 = UnknownScreen48C;
    UnknownScreen48C = 0;
    ASSERT(Unknown494 < 2);
    Unknown46C = Unknown494;
    UnknownScreen488->func_0016DE18();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168470__11tFE3DModuleii);
#ifdef SKIP_ASM
void tFE3DModule::func_00168470(int screen, int unknown494)
{
    UnknownScreen48C = func_00167648(screen);
    Unknown494 = unknown494;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001684A8__11tFE3DModule);
#ifdef SKIP_ASM
void tFE3DModule::func_001684A8()
{
    gGameData.clearSlot(0);
    gGameData.clearSlot(1);
    gGameData.setupSlot(0, 1);
    D_002C48AC = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001684F8__11tFE3DModulei);
#ifdef SKIP_ASM
void tFE3DModule::func_001684F8(int screen)
{
    for (int i = 0; i < D_002C48AC; i++) {
        if (gFE3DHistory[i].Screen == screen) {
            D_002C48AC = i + 1;
            func_00168598();
            func_001678E0();
            return;
        }
    }
    func_001684A8();
    UnknownScreen488 = func_00167648(0);
    UnknownScreen488->func_0016DE18();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168598__11tFE3DModule);
#ifdef SKIP_ASM
// 67.7%: checked against the assembly; retail keeps a second copy of the entry's address for the screen number
void tFE3DModule::func_00168598()
{
    D_002C48AC--;
    Unknown490 = gFE3DHistory[D_002C48AC].Selected;
    Unknown494 = gFE3DHistory[D_002C48AC].Player;
    UnknownScreen48C = func_00167648(gFE3DHistory[D_002C48AC].Screen);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168600__11tFE3DModule);
#ifdef SKIP_ASM
// 82.6%: checked against the assembly; the same calls and stores; retail computes the entry's address twice and
// saves registers in another order
void tFE3DModule::func_00168600()
{
    if (D_002C48AC < 10) {
        cFE3DScreen* screen = UnknownScreen488;
        int player = Unknown46C;
        int selected = screen->func_0016F2D8(screen->func_0016F348(player), player);
        gFE3DHistory[D_002C48AC].Selected = selected;
        gFE3DHistory[D_002C48AC].Screen = UnknownScreen488->UnknownB38;
        gFE3DHistory[D_002C48AC].Player = player;
        D_002C48AC++;
        Unknown490 = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001686C0__11tFE3DModulei);
#ifdef SKIP_ASM
void tFE3DModule::func_001686C0(int arg)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", _GLOBAL_$I$func_00165A10__11cFE3DScreenf);

INCLUDE_ASM("_Unknown/tu_00165A10", setColour__9c2DRenderRC4tRGB);
#ifdef SKIP_ASM
void c2DRender::setColour(const tRGB& colour)
{
    func_00168A48(colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168730__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::func_00168730()
{
    D_002913B0.PurgeTextures();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168740__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::func_00168740()
{
    D_002913B0.UploadTextures();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168750__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_00168750(int value)
{
    D_002913B0.InitTextures(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168760__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_00168760(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168780__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_00168780(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5198(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168790__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_00168790(cUnknown295E90* graphics, int value, int value2)
{
    D_002913B0.func_001C5310(value, value2);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001687A0__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001687A0(cUnknown295E90* graphics, int layer)
{
    D_002913B0.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001687B0__FP14cUnknown295E90iif);
#ifdef SKIP_ASM
void func_001687B0(cUnknown295E90* graphics, int value, int value2, float f)
{
    D_002913B0.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001687C0__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001687C0(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C51E8(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001687D0__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001687D0(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001687E0__FP14cUnknown295E90);
#ifdef SKIP_ASM
void func_001687E0(cUnknown295E90* graphics)
{
    D_002913B0.ApplyView();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001687F0);
#ifdef SKIP_ASM
// 92.9%: checked against the assembly; the prologue's saves and the view pointer's set-up are in another order;
// two instructions short
// Goes back to the view before (a copy of tu_0012F290's PopViewport).
extern "C" void func_001687F0(cUnknown295E90* graphics)
{
    graphics->View--;
    cUnknown295E90::tView& view = graphics->Views[graphics->View];
    graphics->SetViewportWindow(view.X, view.Y, view.W, view.H);
    if (view.Unknown00 == 0) {
        func_00131958(graphics, view.Unknown1C, view.Unknown14, view.Unknown18);
    } else {
        float left = view.Unknown20;
        float top = view.Unknown24;
        float right = view.Unknown28;
        float bottom = view.Unknown2C;
        float zNear = view.Unknown14;
        float zFar = view.Unknown18;
        cUnknown295E90::tView& current = graphics->Views[graphics->View];
        current.Unknown00 = 1;
        current.Unknown20 = left;
        current.Unknown24 = top;
        current.Unknown28 = right;
        current.Unknown2C = bottom;
        current.Unknown14 = zNear;
        current.Unknown18 = zFar;
        D_002913B0.SetViewportOrthographic(current.X, current.Y, current.W, current.H, current.Unknown14, current.Unknown18,
                                 current.Unknown20, current.Unknown24, current.Unknown28, current.Unknown2C);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168900__14cUnknown295E90fff);
#ifdef SKIP_ASM
void cUnknown295E90::func_00168900(float fov, float zNear, float zFar)
{
    tView& view = Views[View];
    view.Unknown00 = 0;
    view.Unknown14 = zNear;
    view.Unknown18 = zFar;
    view.Unknown1C = fov;
    D_002913B0.SetViewportPerspective(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_00168958__14cUnknown295E90ffff);
#ifdef SKIP_ASM
void cUnknown295E90::func_00168958(float x, float y, float w, float h)
{
    Views[View].X = x;
    Views[View].Y = y;
    Views[View].W = w;
    Views[View].H = h;
    D_002913B0.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001689A8__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::func_001689A8()
{
    D_002913B0.DrawFrame();
}
#endif

INCLUDE_ASM("_Unknown/tu_00165A10", func_001689B8);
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

INCLUDE_ASM("_Unknown/tu_00165A10", func_001689E0__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001689E0(void* block)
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
int D_002C48AC = 0;
int D_002C48B0 = 0;
float D_002C5B84;
#endif
