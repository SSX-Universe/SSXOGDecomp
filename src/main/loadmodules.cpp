// Descriptive file name (the real one isn't known): SSX Tricky's decomp calls its loading screens' file this.
#include "common.h"
#include "bxassert.h"
#include "main/loadmodules.h"
#include "filesys.h"
#include "realmem.h"
#include "render/font.h"
#include "render/unknown295e90.h"
#include "render/unknown337fe8.h"
#include "sound/bxaudio.h"

// The application object as far as this file reads it (bx/appman.h has Tricky's layout).
struct tLoadApplication {
    /* 0x0 */ char Unknown0[4];
    /* 0x4 */ cUnknownTextTable* TextTable;
};

const unsigned short* func_00234E80(cUnknownTextTable* table, int id); // the text of a string id
float fCos(float x); // the cosine
extern "C" SHAPE* func_0023BFF0(void* file, const char* name); // finds a shape in a shape file
extern char D_002C58A0[]; // "blay"
#ifdef SKIP_ASM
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
static inline void setClearColour(tRGB colour)
{
    D_002913B0.Unknown12D4 = static_cast<unsigned int>(colour.B * 255.0f) << 16;
}
static inline void setTintAlpha(float alpha)
{
    D_002913B0.Unknown22C[3] = static_cast<unsigned int>(clampColour(alpha, 1.0f) * 128.0f);
}
#endif
// (unnamed) Asked whether the game was finished: the rider screen then shows data/textures/congrats.ssh.
#include "main/gametable.h"
extern cGameData gGameData;

// The pictures of the track screen.
extern const char* D_002BDB10[9];

// The riders' pictures and the string ids of the track screen's 70 tips.
extern const char* D_002BD938[8];
extern int D_002BDB38[70];

INCLUDE_ASM("main/loadmodules", __11cLoadModule);
#ifdef SKIP_ASM
cLoadModule::cLoadModule()
{
}
#endif

INCLUDE_ASM("main/loadmodules", _$_11cLoadModule);
#ifdef SKIP_ASM
cLoadModule::~cLoadModule()
{
}
#endif

INCLUDE_ASM("main/loadmodules", func_00216818__11cLoadModule);
#ifdef SKIP_ASM
void cLoadModule::func_00216818()
{
    D_00295E90.func_00168740();
    while (!D_002913B0.IsFrameReady()) {
    }
    ASSERT(D_002C58B4 == 0);
    D_002C58B4 = this;
}
#endif

INCLUDE_ASM("main/loadmodules", func_00216870__11cLoadModule);
#ifdef SKIP_ASM
void cLoadModule::func_00216870()
{
    func_002168F8();
    ASSERT(D_002C58B4 == this);
    D_002C58B4 = 0;
    while (!D_002913B0.isRenderThreadIdle()) {
    }
    D_00295E90.func_00168730();
}
#endif

INCLUDE_ASM("main/loadmodules", func_002168C8__11cLoadModule);
#ifdef SKIP_ASM
void cLoadModule::func_002168C8()
{
    cLoadModule* module = D_002C58B4;
    if (module != 0) {
        module->func_00216B18();
    }
}
#endif

INCLUDE_ASM("main/loadmodules", func_002168F8__11cLoadModule);
#ifdef SKIP_ASM
void cLoadModule::func_002168F8()
{
}
#endif

INCLUDE_ASM("main/loadmodules", __14cUnknown216900);
#ifdef SKIP_ASM
// 76.3%: registers and the frame's layout. Of the clear colour retail computes only the blue channel (the others are 0).
// Makes the font and the two fade colours, clears the screen to black and loads the turning picture and the font.
cUnknown216900::cUnknown216900()
{
    Unknown44 = 0;
    Fade = 1.0f;
    Unknown3C = 0.0f;
    Unknown48 = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    Unknown58 = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    tRGB clear(0.0f, 0.0f, 0.0f);
    setTintAlpha(1.0f);
    setClearColour(clear);
    D_00295E90.func_00168750(0x10);
    void* file = REAL__loadfileadr_("data/textures/hud.ssh", 0);
    SHAPE* shape = func_0023BFF0(file, D_002C58A0);
    Texture = D_00295E90.func_001BE538(shape, D_002C58A0, 0);
    REAL__MEM_free(file);
    Font.loadFont("data/fonts/locale.sfn", 0x10);
    Font.ScaleY = 1.0f;
    Font.ScaleX = 1.25f;
}
#endif

INCLUDE_ASM("main/loadmodules", _$_14cUnknown216900);
#ifdef SKIP_ASM
cUnknown216900::~cUnknown216900()
{
    Font.purge();
}
#endif

INCLUDE_ASM("main/loadmodules", func_00216B18__14cUnknown216900);
#ifdef SKIP_ASM
// 99.2%: the fade's colour pick has its three registers permuted (retail reads Unknown44 into $v0 first and has
// the two addresses in $v1 and $a0; here the addresses come first). Five ways of writing the pick give this or worse.
// One frame, from the vertical-blank handler: moves the fade, then draws the background, the text, the bar and the
// fade over them if the drawing can be taken over.
void cUnknown216900::func_00216B18()
{
    Unknown3C += 1.0f / 60.0f;
    if (Unknown44 != 0) {
        Fade += 8.0f / 60.0f;
        if (Fade > 1.0f) {
            Fade = 1.0f;
        }
    } else {
        Fade -= 2.0f / 60.0f;
        if (Fade < 0.0f) {
            Fade = 0.0f;
        }
    }
    if (D_002913B0.IsFrameReady()) {
        D_00295E90.SetViewportWindow(0.0f, 0.0f, D_002913B0.Unknown240, D_002913B0.Unknown244);
        D_00295E90.setOrtho(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
        D_00295E90.Unknown3D4->identity();
        D_002913B0.setView(*D_00295E90.Unknown3D4);
        D_00295E90.SetDrawLayer(4);
        func_00217110();
        D_00295E90.SetDrawLayer(6);
        tARGB* drawColour = &gShapeRenderer.Colour;
        drawColour->A = 1.0f;
        drawColour->R = 1.0f;
        drawColour->G = 1.0f;
        drawColour->B = 1.0f;
        Font.func_001A1260(560.0f, 440.0f, "Loading...");
        func_00216E88(Unknown3C * (EA::Math::kPi / 2.0f));
        if (Fade > 0.0f) {
            D_00295E90.SetDrawLayer(0x13);
            D_00295E90.func_0011ECD8(-1, 1);
            const tARGB* colour = &Unknown48;
            if (Unknown44 != 0) {
                colour = &Unknown58;
            }
            float alpha = Fade;
            float r = colour->R;
            float g = colour->G;
            float b = colour->B;
            ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
            drawColour->A = alpha;
            drawColour->R = r;
            drawColour->G = g;
            drawColour->B = b;
            gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
        }
        D_00295E90.func_001689A8();
    }
}
#endif

INCLUDE_ASM("main/loadmodules", func_002168F8__14cUnknown216900);
#ifdef SKIP_ASM
void cUnknown216900::func_002168F8()
{
    Unknown44 = 1;
    while (Fade != 1.0f) {
    }
}
#endif

INCLUDE_ASM("main/loadmodules", func_00216E88__14cUnknown216900f);
#ifdef SKIP_ASM
// Draws the picture that turns, as wide as the angle's cosine, over its shadow.
void cUnknown216900::func_00216E88(float angle)
{
    float top = 113.0f / 255.0f;
    float bottom = 204.0f / 255.0f;
    float left = 94.0f / 255.0f;
    float right = 174.0f / 255.0f;
    D_00295E90.func_0011ECD8(Texture, 1);
    float w = fCos(angle) * 40.5f;
    float x = 540.0f - w * 0.5f;
    float h = 45.0f;
    D_00295E90.SetDrawLayer(6);
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    gShapeRenderer.func_0019FB08(x + 2.0f, 429.5f, w, h, top, left, right, bottom);
    D_00295E90.SetDrawLayer(7);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    gShapeRenderer.func_0019FB08(x, 427.5f, w, h, top, left, right, bottom);
}
#endif

INCLUDE_ASM("main/loadmodules", __14cUnknown216FF8);
#ifdef SKIP_ASM
cUnknown216FF8::cUnknown216FF8()
{
    void* file = REAL__loadfileadr_("data/textures/load.ssh", 0);
    Background = D_00295E90.func_001BE538(static_cast<SHAPE*>(SHAPE_pointer(file, 0)), "back", 0);
    REAL__MEM_free(file);
    Unknown48 = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    Unknown58 = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    func_00216818();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_14cUnknown216FF8);
#ifdef SKIP_ASM
cUnknown216FF8::~cUnknown216FF8()
{
}
#endif

INCLUDE_ASM("main/loadmodules", func_00217110__14cUnknown216FF8);
#ifdef SKIP_ASM
void cUnknown216FF8::func_00217110()
{
    D_00295E90.func_0011ECD8(Background, 1);
    gShapeRenderer.setColour(1.0f, 0.5f, 0.5f, 0.5f);
    D_00295E90.func_0011ECF8(1);
    gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
    D_00295E90.func_0011ECF8(0);
}
#endif

INCLUDE_ASM("main/loadmodules", __14cUnknown2171B0i);
#ifdef SKIP_ASM
cUnknown2171B0::cUnknown2171B0(int track)
{
    gpBXAudio->LoadLoadingScreenBank();
    Track = track;
    switch (track) {
    case 0:
    default:
        Picture = 0;
        break;
    case 5:
        Picture = 1;
        break;
    case 4:
        Picture = 2;
        break;
    case 1:
        Picture = 3;
        break;
    case 6:
        Picture = 4;
        break;
    case 8:
        Picture = 5;
        break;
    case 3:
        Picture = 6;
        break;
    case 9:
        Picture = 7;
        break;
    case 10:
        Picture = 8;
        break;
    }
    ASSERT(static_cast<unsigned int>(Picture) < 9);
    void* file = REAL__loadfileadr_(D_002BDB10[Picture], 0);
    Background = D_00295E90.func_001BE538(static_cast<SHAPE*>(SHAPE_pointer(file, 0)), "back", 0);
    REAL__MEM_free(file);
    Text.func_0019AF18(&Font);
    Text.func_0019AF40(200.0f, 192.0f, 340.0f, 248.0f);
    Text.setUnknown1420(0, 0, 1);
    Text.func_0019B0B8(1.25f, 1.25f);
    if (D_002C58B0 == 0) {
        Text.func_0019AF58(gGameData.getNextTip());
    } else {
        Unknown14C0 = 0.0f;
        Unknown14C4 = 0;
        Text.func_0019AF58(
            func_00234E80(reinterpret_cast<tLoadApplication*>(&D_002852F8)->TextTable, D_002BDB38[Unknown14C4]));
    }
    Unknown48 = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    Unknown58 = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    func_00216818();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_14cUnknown2171B0);
#ifdef SKIP_ASM
cUnknown2171B0::~cUnknown2171B0()
{
    gpBXAudio->UnloadLoadingScreenBank();
}
#endif

INCLUDE_ASM("main/loadmodules", func_00216B18__14cUnknown2171B0);
#ifdef SKIP_ASM
void cUnknown2171B0::func_00216B18()
{
    cUnknown216900::func_00216B18();
    if (D_002C58B0 != 0) {
        Unknown14C0 += 1.0f / 60.0f;
        if (Unknown14C0 > 4.0f) {
            Unknown14C0 = 0.0f;
            Unknown14C4++;
            if (Unknown14C4 < 70) {
                Text.func_0019AEE0();
                Text.func_0019AF58(
                    func_00234E80(reinterpret_cast<tLoadApplication*>(&D_002852F8)->TextTable, D_002BDB38[Unknown14C4]));
            }
        }
    }
}
#endif

INCLUDE_ASM("main/loadmodules", func_002168F8__14cUnknown2171B0);
#ifdef SKIP_ASM
void cUnknown2171B0::func_002168F8()
{
    if (D_002C58B0 != 0) {
        while (Unknown14C4 < 70) {
        }
    }
    cUnknown216900::func_002168F8();
}
#endif

INCLUDE_ASM("main/loadmodules", func_00217110__14cUnknown2171B0);
#ifdef SKIP_ASM
void cUnknown2171B0::func_00217110()
{
    D_00295E90.func_0011ECD8(Background, 1);
    D_00295E90.func_0011ECF8(1);
    gShapeRenderer.setColour(1.0f, 0.5f, 0.5f, 0.5f);
    gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
    D_00295E90.func_0011ECF8(0);
    Text.func_0019AA58();
}
#endif

INCLUDE_ASM("main/loadmodules", __14cUnknown217618i);
#ifdef SKIP_ASM
cUnknown217618::cUnknown217618(int rider)
{
    ASSERT(static_cast<unsigned int>(rider) < 8);
    void* file;
    if (gGameData.getPoints(0)) {
        file = REAL__loadfileadr_("data/textures/congrats.ssh", 0);
    } else {
        file = REAL__loadfileadr_(D_002BD938[rider], 0);
    }
    Background = D_00295E90.func_001BE538(static_cast<SHAPE*>(SHAPE_pointer(file, 0)), "back", 0);
    REAL__MEM_free(file);
    Unknown48 = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    Unknown58 = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    func_00216818();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_14cUnknown217618);
#ifdef SKIP_ASM
cUnknown217618::~cUnknown217618()
{
}
#endif

INCLUDE_ASM("main/loadmodules", func_00217110__14cUnknown217618);
#ifdef SKIP_ASM
void cUnknown217618::func_00217110()
{
    D_00295E90.func_0011ECD8(Background, 1);
    gShapeRenderer.setColour(1.0f, 0.5f, 0.5f, 0.5f);
    D_00295E90.func_0011ECF8(1);
    gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
    D_00295E90.func_0011ECF8(0);
}
#endif

// This file's copies of the graphics manager's inline functions.
INCLUDE_ASM("main/loadmodules", func_00217810__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::func_00217810()
{
    D_002913B0.PurgeTextures();
}
#endif

INCLUDE_ASM("main/loadmodules", func_00217820__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::func_00217820()
{
    D_002913B0.UploadTextures();
}
#endif

INCLUDE_ASM("main/loadmodules", func_00217830__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_00217830(int value)
{
    D_002913B0.InitTextures(value);
}
#endif

INCLUDE_ASM("main/loadmodules", func_00217840__14cUnknown295E90ii);
#ifdef SKIP_ASM
void cUnknown295E90::func_00217840(int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", func_00217860__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_00217860(int value)
{
    D_002913B0.func_001C5198(value, 1);
}
#endif

INCLUDE_ASM("main/loadmodules", func_00217870__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_00217870(int layer)
{
    D_002913B0.SetDrawLayer(layer);
}
#endif

// The copy of the function that sets the view's rectangle (0x1319B0 is the one called).
INCLUDE_ASM("main/loadmodules", func_00217880__14cUnknown295E90ffff);
#ifdef SKIP_ASM
void cUnknown295E90::func_00217880(float x, float y, float w, float h)
{
    Views[View].X = x;
    Views[View].Y = y;
    Views[View].W = w;
    Views[View].H = h;
    D_002913B0.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("main/loadmodules", func_002178D0__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::func_002178D0()
{
    D_002913B0.DrawFrame();
}
#endif

INCLUDE_ASM("main/loadmodules", func_002178E0__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_002178E0(void* block)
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
int D_002BDB38[70] = {
    491, 507, 514, 502, 511, 518, 519, 520, 521, 522, 523, 524, 525, 526, 527, 528, 529, 530, 531, 532, 533, 534,
    517, 509, 508, 506, 504, 535, 488, 543, 501, 503, 536, 538, 539, 540, 541, 542, 544, 512, 515, 505, 510, 513,
    516, 545, 546, 547, 548, 549, 550, 551, 552, 553, 554, 555, 556, 557, 558, 559, 492, 493, 494, 495, 496, 497,
    498, 537, 499, 500,
};
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int D_002C58B0 = 0;
cLoadModule* volatile D_002C58B4 = 0;
#endif
