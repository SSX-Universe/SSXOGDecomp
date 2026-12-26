// Descriptive file name (the real one isn't known): SSX Tricky's decomp calls its loading screens' file this.
#include "common.h"
#include "bxassert.h"
#include "main/loadmodules.h"
#include "filesys.h"
#include "realmem.h"
#include "render/font.h"
#include "render/graphicsman.h"
#include "render/2drender.h"
#include "sound/bxaudio.h"

// The application object as far as this file reads it (bx/appman.h has Tricky's layout).
struct tLoadApplication {
    /* 0x0 */ char Unknown0[4];
    /* 0x4 */ cTextTable* TextTable;
};

const unsigned short* LOCALE_getstr(cTextTable* table, int id); // the text of a string id
float fCos(float x); // the cosine
extern "C" SHAPE* SHAPE_findentry(void* file, const char* name); // finds a shape in a shape file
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
    gPS2GraphicsMan.ScreenClearColour = static_cast<unsigned int>(colour.R * 255.0f) |
                                   (static_cast<unsigned int>(colour.G * 255.0f) << 8) |
                                   (static_cast<unsigned int>(colour.B * 255.0f) << 16);
}
// Descriptive name; one of the graphics object's inline functions, which works on the other one.
static inline void setTintAlpha(cGraphicsMan*, float alpha)
{
    gPS2GraphicsMan.RGBAScale[3] = static_cast<unsigned int>(clampColour(alpha, 1.0f) * 128.0f);
}
#endif
// (unnamed) Asked whether the game was finished: the rider screen then shows data/textures/congrats.ssh.
#include "main/gametable.h"
extern cGameData gGameData;

// The pictures of the track screen.
extern const char* const D_002BDB10[9];

// The riders' pictures and the string ids of the track screen's 70 tips.
extern const char* const D_002BD938[8];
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

INCLUDE_ASM("main/loadmodules", show__11cLoadModule);
#ifdef SKIP_ASM
void cLoadModule::show()
{
    gGraphicsMan.ModuleUploadTextures();
    while (!gPS2GraphicsMan.IsFrameReady()) {
    }
    ASSERT(gpLoadModule == 0);
    gpLoadModule = this;
}
#endif

INCLUDE_ASM("main/loadmodules", hide__11cLoadModule);
#ifdef SKIP_ASM
void cLoadModule::hide()
{
    onHide();
    ASSERT(gpLoadModule == this);
    gpLoadModule = 0;
    while (!gPS2GraphicsMan.isRenderThreadIdle()) {
    }
    gGraphicsMan.ModulePurgeTextures();
}
#endif

INCLUDE_ASM("main/loadmodules", drawCurrentModule__11cLoadModule);
#ifdef SKIP_ASM
void cLoadModule::drawCurrentModule()
{
    cLoadModule* module = gpLoadModule;
    if (module != 0) {
        module->draw();
    }
}
#endif

INCLUDE_ASM("main/loadmodules", onHide__11cLoadModule);
#ifdef SKIP_ASM
void cLoadModule::onHide()
{
}
#endif

INCLUDE_ASM("main/loadmodules", __14cUnknown216900);
#ifdef SKIP_ASM
// Makes the font and the two fade colours, clears the screen to black and loads the turning picture and the font.
cUnknown216900::cUnknown216900()
{
    Unknown44 = 0;
    Fade = 1.0f;
    Unknown3C = 0.0f;
    Unknown48 = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    Unknown58 = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    setTintAlpha(&gGraphicsMan, 1.0f);
    tRGB clear(0.0f, 0.0f, 0.0f);
    setClearColour(clear);
    gGraphicsMan.ModuleInitTextures(0x10);
    void* file = REAL__loadfileadr_("data/textures/hud.ssh", 0);
    SHAPE* shape = SHAPE_findentry(file, "blay");
    Texture = gGraphicsMan.AddTexture(shape, "blay", 0);
    REAL__MEM_free(file);
    cFont* font = &Font;
    font->loadFont("data/fonts/locale.sfn", 0x10);
    font->ScaleY = 1.0f;
    font->ScaleX = 1.25f;
}
#endif

INCLUDE_ASM("main/loadmodules", _$_14cUnknown216900);
#ifdef SKIP_ASM
cUnknown216900::~cUnknown216900()
{
    Font.purge();
}
#endif

INCLUDE_ASM("main/loadmodules", draw__14cUnknown216900);
#ifdef SKIP_ASM
// One frame, from the vertical-blank handler: moves the fade, then draws the background, the text, the bar and the
// fade over them if the drawing can be taken over.
void cUnknown216900::draw()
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
    if (gPS2GraphicsMan.IsFrameReady()) {
        gGraphicsMan.SetViewportWindow(0.0f, 0.0f, gPS2GraphicsMan.FrameWidth, gPS2GraphicsMan.FrameHeight);
        gGraphicsMan.setOrtho(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
        gGraphicsMan.CurrentView->identity();
        gPS2GraphicsMan.setView(*gGraphicsMan.CurrentView);
        gGraphicsMan.SetDrawLayer(4);
        drawBackground();
        gGraphicsMan.SetDrawLayer(6);
        tARGB* drawColour = &gShapeRenderer.Colour;
        drawColour->A = 1.0f;
        drawColour->R = 1.0f;
        drawColour->G = 1.0f;
        drawColour->B = 1.0f;
        Font.textShadowed(560.0f, 440.0f, "Loading...");
        drawTurningPicture(Unknown3C * (EA::Math::kPi / 2.0f));
        if (Fade > 0.0f) {
            gGraphicsMan.SetDrawLayer(0x13);
            gGraphicsMan.BoarderRenderSetTexture(-1, 1);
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
        gGraphicsMan.ModuleDrawFrame();
    }
}
#endif

INCLUDE_ASM("main/loadmodules", onHide__14cUnknown216900);
#ifdef SKIP_ASM
void cUnknown216900::onHide()
{
    Unknown44 = 1;
    while (Fade != 1.0f) {
    }
}
#endif

INCLUDE_ASM("main/loadmodules", drawTurningPicture__14cUnknown216900f);
#ifdef SKIP_ASM
// Draws the picture that turns, as wide as the angle's cosine, over its shadow.
void cUnknown216900::drawTurningPicture(float angle)
{
    float top = 113.0f / 255.0f;
    float bottom = 204.0f / 255.0f;
    float left = 94.0f / 255.0f;
    float right = 174.0f / 255.0f;
    gGraphicsMan.BoarderRenderSetTexture(Texture, 1);
    float w = fCos(angle) * 40.5f;
    float x = 540.0f - w * 0.5f;
    float h = 45.0f;
    gGraphicsMan.SetDrawLayer(6);
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    gShapeRenderer.drawTexturedRect(x + 2.0f, 429.5f, w, h, top, left, right, bottom);
    gGraphicsMan.SetDrawLayer(7);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    gShapeRenderer.drawTexturedRect(x, 427.5f, w, h, top, left, right, bottom);
}
#endif

INCLUDE_ASM("main/loadmodules", __14cUnknown216FF8);
#ifdef SKIP_ASM
cUnknown216FF8::cUnknown216FF8()
{
    void* file = REAL__loadfileadr_("data/textures/load.ssh", 0);
    Background = gGraphicsMan.AddTexture(static_cast<SHAPE*>(SHAPE_pointer(file, 0)), "back", 0);
    REAL__MEM_free(file);
    Unknown48 = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    Unknown58 = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    show();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_14cUnknown216FF8);
#ifdef SKIP_ASM
cUnknown216FF8::~cUnknown216FF8()
{
}
#endif

INCLUDE_ASM("main/loadmodules", drawBackground__14cUnknown216FF8);
#ifdef SKIP_ASM
void cUnknown216FF8::drawBackground()
{
    gGraphicsMan.BoarderRenderSetTexture(Background, 1);
    gShapeRenderer.setColour(1.0f, 0.5f, 0.5f, 0.5f);
    gGraphicsMan.SetTextureClamp(1);
    gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
    gGraphicsMan.SetTextureClamp(0);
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
    Background = gGraphicsMan.AddTexture(static_cast<SHAPE*>(SHAPE_pointer(file, 0)), "back", 0);
    REAL__MEM_free(file);
    Text.setFont(&Font);
    Text.setRect(200.0f, 192.0f, 340.0f, 248.0f);
    Text.setUnknown1420(0, 0, 1);
    Text.setScale(1.25f, 1.25f);
    if (gShowTrackTips == 0) {
        Text.addText(gGameData.getNextTip());
    } else {
        Unknown14C0 = 0.0f;
        Unknown14C4 = 0;
        Text.addText(
            LOCALE_getstr(reinterpret_cast<tLoadApplication*>(&gApplication)->TextTable, D_002BDB38[Unknown14C4]));
    }
    Unknown48 = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    Unknown58 = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    show();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_14cUnknown2171B0);
#ifdef SKIP_ASM
cUnknown2171B0::~cUnknown2171B0()
{
    gpBXAudio->UnloadLoadingScreenBank();
}
#endif

INCLUDE_ASM("main/loadmodules", draw__14cUnknown2171B0);
#ifdef SKIP_ASM
void cUnknown2171B0::draw()
{
    cUnknown216900::draw();
    if (gShowTrackTips != 0) {
        Unknown14C0 += 1.0f / 60.0f;
        if (Unknown14C0 > 4.0f) {
            Unknown14C0 = 0.0f;
            Unknown14C4++;
            if (Unknown14C4 < 70) {
                Text.clearText();
                Text.addText(
                    LOCALE_getstr(reinterpret_cast<tLoadApplication*>(&gApplication)->TextTable, D_002BDB38[Unknown14C4]));
            }
        }
    }
}
#endif

INCLUDE_ASM("main/loadmodules", onHide__14cUnknown2171B0);
#ifdef SKIP_ASM
void cUnknown2171B0::onHide()
{
    if (gShowTrackTips != 0) {
        while (Unknown14C4 < 70) {
        }
    }
    cUnknown216900::onHide();
}
#endif

INCLUDE_ASM("main/loadmodules", drawBackground__14cUnknown2171B0);
#ifdef SKIP_ASM
void cUnknown2171B0::drawBackground()
{
    gGraphicsMan.BoarderRenderSetTexture(Background, 1);
    gGraphicsMan.SetTextureClamp(1);
    gShapeRenderer.setColour(1.0f, 0.5f, 0.5f, 0.5f);
    gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
    gGraphicsMan.SetTextureClamp(0);
    Text.draw();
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
    Background = gGraphicsMan.AddTexture(static_cast<SHAPE*>(SHAPE_pointer(file, 0)), "back", 0);
    REAL__MEM_free(file);
    Unknown48 = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    Unknown58 = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    show();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_14cUnknown217618);
#ifdef SKIP_ASM
cUnknown217618::~cUnknown217618()
{
}
#endif

INCLUDE_ASM("main/loadmodules", drawBackground__14cUnknown217618);
#ifdef SKIP_ASM
void cUnknown217618::drawBackground()
{
    gGraphicsMan.BoarderRenderSetTexture(Background, 1);
    gShapeRenderer.setColour(1.0f, 0.5f, 0.5f, 0.5f);
    gGraphicsMan.SetTextureClamp(1);
    gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
    gGraphicsMan.SetTextureClamp(0);
}
#endif

// This file's copies of the graphics manager's inline functions.
INCLUDE_ASM("main/loadmodules", loadModulesPurgeTextures__12cGraphicsMan);
#ifdef SKIP_ASM
void cGraphicsMan::loadModulesPurgeTextures()
{
    gPS2GraphicsMan.PurgeTextures();
}
#endif

INCLUDE_ASM("main/loadmodules", loadModulesUploadTextures__12cGraphicsMan);
#ifdef SKIP_ASM
void cGraphicsMan::loadModulesUploadTextures()
{
    gPS2GraphicsMan.UploadTextures();
}
#endif

INCLUDE_ASM("main/loadmodules", loadModulesInitTextures__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::loadModulesInitTextures(int value)
{
    gPS2GraphicsMan.InitTextures(value);
}
#endif

INCLUDE_ASM("main/loadmodules", loadModulesSetTexture__12cGraphicsManii);
#ifdef SKIP_ASM
void cGraphicsMan::loadModulesSetTexture(int textureId, int context)
{
    if (textureId < 0) {
        gPS2GraphicsMan.SetTexture(-1, context);
    } else {
        gPS2GraphicsMan.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", loadModulesSetTextureClamp__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::loadModulesSetTextureClamp(int value)
{
    gPS2GraphicsMan.SetTextureClamp(value, 1);
}
#endif

INCLUDE_ASM("main/loadmodules", loadModulesSetDrawLayer__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::loadModulesSetDrawLayer(int layer)
{
    gPS2GraphicsMan.SetDrawLayer(layer);
}
#endif

// The copy of the function that sets the view's rectangle (0x1319B0 is the one called).
INCLUDE_ASM("main/loadmodules", loadModulesSetViewportWindow__12cGraphicsManffff);
#ifdef SKIP_ASM
void cGraphicsMan::loadModulesSetViewportWindow(float x, float y, float w, float h)
{
    ViewportStack[mViewportStackIdx].X = x;
    ViewportStack[mViewportStackIdx].Y = y;
    ViewportStack[mViewportStackIdx].W = w;
    ViewportStack[mViewportStackIdx].H = h;
    gPS2GraphicsMan.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("main/loadmodules", loadModulesDrawFrame__12cGraphicsMan);
#ifdef SKIP_ASM
void cGraphicsMan::loadModulesDrawFrame()
{
    gPS2GraphicsMan.DrawFrame();
}
#endif

INCLUDE_ASM("main/loadmodules", loadModulesFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void loadModulesFreeBlock(void* block)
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
int D_002BDB38[70] = {
    491, 507, 514, 502, 511, 518, 519, 520, 521, 522, 523, 524, 525, 526, 527, 528, 529, 530, 531, 532, 533, 534,
    517, 509, 508, 506, 504, 535, 488, 543, 501, 503, 536, 538, 539, 540, 541, 542, 544, 512, 515, 505, 510, 513,
    516, 545, 546, 547, 548, 549, 550, 551, 552, 553, 554, 555, 556, 557, 558, 559, 492, 493, 494, 495, 496, 497,
    498, 537, 499, 500,
};
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int gShowTrackTips = 0;
cLoadModule* volatile gpLoadModule = 0;
#endif

#ifdef SKIP_ASM
// The riders' textures.
const char* const D_002BD938[8] = {
    "data/textures/hiro.ssh",
    "data/textures/kaori.ssh",
    "data/textures/jurgen.ssh",
    "data/textures/mac.ssh",
    "data/textures/moby.ssh",
    "data/textures/zoe.ssh",
    "data/textures/jp.ssh",
    "data/textures/elise.ssh",
};
// The courses' pictures.
const char* const D_002BDB10[9] = {
    "data/textures/snow.ssh",
    "data/textures/elys.ssh",
    "data/textures/mega.ssh",
    "data/textures/mesa.ssh",
    "data/textures/icej.ssh",
    "data/textures/merq.ssh",
    "data/textures/pipe.ssh",
    "data/textures/untr.ssh",
    "data/textures/circ.ssh",
};
#endif
