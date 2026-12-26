// The user interface: the screen overlays and the manager that owns them (SSX Tricky's unit ui/overlayman).
#include "common.h"

#ifdef SKIP_ASM
#pragma implementation "overlayman.h"
#pragma implementation "overlays.h"
#include "ui/overlayman.h"
#include "ui/overlays.h"
#include "ui/hudoverlay.h"
#include "ui/replayoverlay.h"
#include "ui/overlaytextcolours.h"
#include "bx/appman.h"
#include "bxassert.h"
#include "math/eamath.h"
#include "main/game.h"
#include "main/lessonman.h"
#include "input/padcache.h"
#include "render/font.h"
#include "render/graphicsman.h"
#include "render/2drender.h"
#include "sound/bxaudio.h"
#include "render/bxps2tex.h"
#include "util/bxps2memcard.h"
#include "realmem.h"
#include "replay/replay.h"
#include "ui/textblock.h"
#include "bx/bxutil.h"
#include "main/gametable.h"
#include "main/news.h"
#include "main/textids.h"
#include <string.h>

extern cGameData gGameData;

extern cPadCache gPadCache;
extern cBXAudio* gpBXAudio;
extern float gResultsHeadingY;
extern tBool gResultsColumnUsesMenuFont[];
extern c2DRender gShapeRenderer;

extern "C" {
void* FILESYNC_loadfileadr(const char* file, int flags); // opens a shape file
extern "C" SHAPE* SHAPE_findentry(void* file, const char* name); // finds a shape in a shape file
// Gives the display its textures (unwritten; 0x1A3D20).
void setupPictures(cScreenOverlay* hud, int numb, int num2, int blay, int tlay, int trak, int bost, int wrm1, int wrm2,
                   int wrm3);
void startNearbyEmitters(cBoarder* boarder);
void lessonManSetViewportPerspective(cGraphicsMan* graphics, float a, float b, float c);
}

// Descriptive name (an inline of the original, inferred): the buttons newly pressed on a pad.
static inline int takePressed(cPadDevice* device)
{
    int pressed = device->Buttons & ~device->LastButtons;
    device->Key = 0;
    return pressed;
}

// A picture's record (descriptive name). Size 0x20.
struct tOverlayPicture {
    int Id; // its tOverlayPictureId; descriptive name
    int TextureId; // the texture; descriptive name
    float Width; // width and height; descriptive name
    float Height; // descriptive name
    float TexTop; // the texture coordinates: top, left, right, bottom; descriptive name
    float TexLeft; // descriptive name
    float TexRight; // descriptive name
    float TexBottom; // descriptive name
};
extern tOverlayPicture gOverlayPictures[];
extern unsigned short gViewPopText[][16]; // a line of text for each view
extern const unsigned short* gCancelText;
extern const unsigned short* gNoText;
extern const unsigned short* gYesText;
extern const unsigned short* gSaveBeforeExitText;
extern const unsigned short* gAreYouSureText;
extern tResultsColour gResultsColumnColours[];
extern tResultsColour gResultsRowColours[];
extern tRaceRoster gRoster;
extern const unsigned short* gHUDDetailTexts[];
extern const unsigned short* gHiScoreTitles[];
extern const unsigned short* gHiScoreColumnTitles[];
extern const unsigned short* gNextRaceTitles[];
// The result screens' texts (descriptive names).
extern const unsigned short* gRaceResultsTitles[];
extern const unsigned short* gUnlockedTexts[];
extern const unsigned short* gUnlockedTextsPlural[];
extern const unsigned short* gNameEntryButtonTexts[];
extern char gNameEntryCharacters[];
extern tResultsRider gResultsRiders[];
extern "C" void libc__strncpy(char* dest, const char* src, int size);
extern const int kNextRaceDescriptions[];
extern const int kMedalPictures[3];   // the pictures of the three medals (descriptive names)
extern const float kWinnerPictureX[6]; // and their places
// draws the line that divides the result screens; its callers in cRaceResultsOverlay pass the results, which it ignores
extern "C" void drawColumnDivider(cResultsOverlay* overlay);
extern const int kGoalMedalPictures[];
extern cGameData gGameData;

class cTextTable;
const unsigned short* LOCALE_getstr(cTextTable* table, int id); // the text of a string id
unsigned short* copyText(unsigned short* dest, const unsigned short* src); // copies a 16-bit string
float fSin(float angle);
void formatText(unsigned short* dest, const unsigned short* format, ...);
void USTR_asciisprintf(unsigned short* dest, const char* format, ...);
unsigned short* widenText(unsigned short* dest, const char* src);
int textLength(const unsigned short* text); // the length of a 16-bit string
// Descriptive name: the text of a string id from the application's table.
static inline const unsigned short* text(int id)
{
    return LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), id);
}

// Retail takes the slot's address before it looks up the string.
#define ADD_PROMPT(type, label) (Prompts[NumPrompts].set(type, label), NumPrompts++)

extern "C" {
tOverlayPicture* getOverlayPicture(cScreenOverlay* overlay, int index);
void drawPopLines(cScreenOverlay* overlay, tPopLine* lines, int flags, float x, float y);
void animateBackdropPanel(cBackdropOverlay* overlay, int index);
void drawDialogue(cBackdropOverlay* overlay, const unsigned short* title, const unsigned short** texts, int count,
                  int selected, int picture);
void drawPicture(cScreenOverlay* overlay, int picture, float x, float y, int flags, float width, float height);
void drawNumber(cScreenOverlay* overlay, int font, int value, int flags, float x, float y, float width, float height,
                   float drop);
}


static inline void setPauseItem(tPauseMenuItem& item, int type, const unsigned short* label) // descriptive name
{
    item.Type = type;
    item.Label = label;
    item.ValueWidth = 0.0f;
    item.Max = 0;
    item.Value = 0;
    item.Wraps = kFalse;
}

enum { kLongestShownTime = 359999 }; // an hour, less a hundredth of a second; descriptive name

// Descriptive names (header inlines of the original, inferred).
static inline bool isBlockingInput(const cScreenOverlay* overlay) { return overlay->Flags && overlay->BlocksInput; }
static inline bool isPausingGame(const cScreenOverlay* overlay) { return overlay->Flags && overlay->PausesGame; }
// A digit of a number drawn out of pictures (descriptive name).
struct tDigitShape {
    /* 0x0 */ int Picture;
    /* 0x4 */ float Width;
    /* 0x8 */ float Height;
};
extern tDigitShape gAltDigitShapes[10];
extern tDigitShape gDigitShapes[10];
#endif

INCLUDE_ASM("ui/overlayman", formatTime__FiPUs);
#ifdef SKIP_ASM
// Writes a time in hundredths of a second as text: with a text of its own for a rider who didn't finish and another for
// a negative time.
void formatTime(int time, unsigned short* out)
{
    if (time == kDidNotFinishTime) {
        formatText(out, text(kOvDidNotFinish));
    } else if (time < 0) {
        formatText(out, text(kOvNotApplicable));
    } else if (time > kLongestShownTime) {
        widenText(out, "59:59.99");
    } else {
        int seconds = time / 100;
        time %= 100;
        int minutes = seconds / 60;
        seconds -= minutes * 60;
        USTR_asciisprintf(out, "%d:%02d.%02d", minutes, seconds, time);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawWrappedText__FPCcffffRC5tARGBi);
#ifdef SKIP_ASM
// Draws a text in lines of at most width, broken at the spaces and centred on x, in the title font.
// flags: tWrappedTextFlags.
extern "C" char* libc__strcpy_newlib_(char* dest, const char* source);
void drawWrappedText(const char* text, float x, float y, float width, float scale, const tARGB& colour, int flags)
{
    cFont* font;
    if (flags & WRAPPED_MENU_FONT) {
        font = gApplication.getGame()->MenuFont;
    } else {
        font = gApplication.getGame()->TitleFont;
    }
    gShapeRenderer.setColour(colour);
    float textWidth = font->textExtent(text, 0, scale);
    if (textWidth <= width) {
        if (flags & WRAPPED_CENTRE_SHORT) {
            x -= textWidth * 0.5f;
        }
        font->textShadowed(scale, x, y, text);
        return;
    }
    char* ends[12];
    char buffer[112];
    libc__strcpy_newlib_(buffer, text);
    char* current = buffer;
    char* line = buffer;
    char* space = buffer;
    char** end = ends;
    float height = 0.0f;
    float lineHeight = font->MaxCharHeight + 4.0f;
    while (true) {
        if (*current == ' ' || *current == 0) {
            int lineWidth;
            if (*current == 0) {
                lineWidth = font->textExtent(line, 0, scale);
            } else {
                *current = 0;
                lineWidth = font->textExtent(line, 0, scale);
                *current = ' ';
            }
            if (lineWidth > width) {
                ASSERT(*space);
                height += lineHeight;
                *end = space;
                line = space + 1;
                end++;
            }
            if (*current == 0) {
                *end = current;
                if (flags & WRAPPED_UP_TO_Y) {
                    y -= height;
                }
                break;
            }
            space = current;
        }
        current++;
    }
    line = buffer;
    end = ends;
    while (true) {
        **end = 0;
        float lineWidth = font->textExtent(line, 0, scale);
        font->textShadowed(scale, x - lineWidth * 0.5f, y, line);
        if (*end == current) {
            break;
        }
        **end = ' ';
        y += lineHeight;
        line = *end + 1;
        end++;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __11cOverlayMani);
#ifdef SKIP_ASM
// Makes the overlays, says which of them take the pads' input and pause the game, and loads the HUD's pictures; a
// lesson has three more, for its warm-up.
cOverlayMan::cOverlayMan(int bucket) : cBxObjNode(bucket)
{
    Items[kOverlayHUD] = new ("Overlays", 0) cHUDOverlay;
    Items[kOverlayHUD]->setBlocking(false, false);
    Items[kOverlayRaceResults] = new ("Overlays", 0) cRaceResultsOverlay;
    Items[kOverlayRaceResults]->setBlocking(true, false);
    Items[kOverlayHiScoreRecord] = new ("Overlays", 0) cHiScoreRecordOverlay;
    Items[kOverlayHiScoreRecord]->setBlocking(true, false);
    Items[kOverlayNextRace] = new ("Overlays", 0) cNextRaceOverlay;
    Items[kOverlayNextRace]->setBlocking(false, false);
    Items[kOverlayCountdown] = new ("Overlays", 0) cCountdownOverlay;
    Items[kOverlayCountdown]->setBlocking(false, false);
    Items[kOverlayReplayControl] = new ("Overlays", 0) cReplayControlOverlay;
    Items[kOverlayReplayControl]->setBlocking(false, false);
    Items[kOverlayPauseMenu] = new ("Overlays", 0) cPauseMenuOverlay;
    Items[kOverlayPauseMenu]->setBlocking(true, true);
    Items[kOverlayPopFinish] = new ("Overlays", 0) cPopFinishOverlay;
    Items[kOverlayPopFinish]->setBlocking(false, false);
    Items[kOverlayPopAsyncLoad] = new ("Overlays", 0) cPopAsyncLoadOverlay;
    Items[kOverlayPopAsyncLoad]->setBlocking(false, false);
    Items[kOverlayReplay] = new ("Overlays", 0) cReplayOverlay;
    Items[kOverlayReplay]->setBlocking(false, true);
    Items[kOverlayLesson] = new ("Overlays", 0) cLessonOverlay;
    Items[kOverlayLesson]->setBlocking(true, false);
    Items[kOverlayViewHiScores] = new ("Overlays", 0) cViewHiScoresOverlay;
    Items[kOverlayViewHiScores]->setBlocking(true, false);
    Items[kOverlayBlackFade] = new ("Overlays", 0) cBlackFadeOverlay;
    Items[kOverlayBlackFade]->setBlocking(false, false);
    Items[kOverlayUnlocked] = new ("Overlays", 0) cUnlockedOverlay;
    Items[kOverlayUnlocked]->setBlocking(true, false);
    Items[kOverlayLessonController] = new ("Overlays", 0) cLessonControllerOverlay;
    Items[kOverlayLessonController]->setBlocking(false, false);
    void* file = FILESYNC_loadfileadr("data/textures/hud.ssh", 0x10);
    ASSERT(file);
    int numb = gGraphicsMan.AddTexture(SHAPE_findentry(file, "numb"), "numb", 0);
    int num2 = gGraphicsMan.AddTexture(SHAPE_findentry(file, "num2"), "num2", 0);
    int blay = gGraphicsMan.AddTexture(SHAPE_findentry(file, "blay"), "blay", 0);
    int tlay = gGraphicsMan.AddTexture(SHAPE_findentry(file, "tlay"), "tlay", 0);
    int trak = gGraphicsMan.AddTexture(SHAPE_findentry(file, "trak"), "trak", 0);
    int bost = gGraphicsMan.AddTexture(SHAPE_findentry(file, "bost"), "bost", 0);
    if (gApplication.getGame()->LessonMan) {
        void* warmup;
        int wrm1;
        int wrm2;
        int wrm3;
        warmup = FILESYNC_loadfileadr("data/textures/warmup.ssh", 0x10);
        ASSERT(warmup);
        wrm1 = gGraphicsMan.AddTexture(SHAPE_findentry(warmup, "wrm1"), "wrm1", 0);
        wrm2 = gGraphicsMan.AddTexture(SHAPE_findentry(warmup, "wrm2"), "wrm2", 0);
        wrm3 = gGraphicsMan.AddTexture(SHAPE_findentry(warmup, "wrm3"), "wrm3", 0);
        setupPictures(Items[kOverlayHUD], numb, num2, blay, tlay, trak, bost, wrm1, wrm2, wrm3);
        REAL__MEM_free(warmup);
    } else {
        setupPictures(Items[kOverlayHUD], numb, num2, blay, tlay, trak, bost, -1, -1, -1);
    }
    REAL__MEM_free(file);
}
#endif

INCLUDE_ASM("ui/overlayman", _$_11cOverlayMan);
#ifdef SKIP_ASM
cOverlayMan::~cOverlayMan()
{
    for (int i = 0; i < kNumOverlays; i++) {
        if (Items[i]) {
            Items[i]->hide(-1);
            delete Items[i];
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", hideAll__11cOverlayMan);
#ifdef SKIP_ASM
// Hides every overlay in all views.
void cOverlayMan::hideAll()
{
    for (int i = 0; i < kNumOverlays; i++) {
        Items[i]->hide(-1);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", isInputBlocked__11cOverlayMan);
#ifdef SKIP_ASM
// Whether an overlay is up that keeps the riders from getting input.
bool cOverlayMan::isInputBlocked()
{
    for (int i = 0; i < kNumOverlays; i++) {
        if (isBlockingInput(Items[i])) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/overlayman", isGamePaused__11cOverlayMan);
#ifdef SKIP_ASM
// Whether an overlay is up that stops the game: the pause menu or the replay.
bool cOverlayMan::isGamePaused()
{
    for (int i = 0; i < kNumOverlays; i++) {
        if (isPausingGame(Items[i])) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/overlayman", showOverlay__11cOverlayManii);
#ifdef SKIP_ASM
// arg: the view, or -1 for all of them.
void cOverlayMan::showOverlay(int index, int arg)
{
    Items[index]->show(arg);
}
#endif

INCLUDE_ASM("ui/overlayman", hideOverlay__11cOverlayManii);
#ifdef SKIP_ASM
void cOverlayMan::hideOverlay(int index, int arg)
{
    Items[index]->hide(arg);
}
#endif

INCLUDE_ASM("ui/overlayman", setActivePad__11cOverlayMani);
#ifdef SKIP_ASM
// Whose pad the overlays that ask one player listen to.
void cOverlayMan::setActivePad(int pad)
{
    gOverlayInputPad = gPadCache.GetPad(pad);
}
#endif

#ifdef SKIP_ASM
extern "C" void renderBackForView(cScreenOverlay* overlay);
extern "C" void renderFrontForView(cScreenOverlay* overlay);
extern "C" void PopViewport(cGraphicsMan* manager);
#endif

INCLUDE_ASM("ui/overlayman", render__11cOverlayMan);
#ifdef SKIP_ASM
// Draws every overlay over the screen: the first layers, then the second ones.
void cOverlayMan::render()
{
    int layer = gGraphicsMan.getDrawLayer();
    cGraphicsMan& graphics = gGraphicsMan;
    ASSERT(graphics.mViewportStackIdx < 3);
    graphics.ViewportStack[graphics.mViewportStackIdx + 1] = graphics.ViewportStack[graphics.mViewportStackIdx];
    graphics.mViewportStackIdx++;
    graphics.setOrtho(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    graphics.CurrentView->identity();
    gPS2GraphicsMan.setView(*graphics.CurrentView);
    gGraphicsMan.SetBlendMode(GM_BLEND_OPAQUE);
    gShapeRenderer.Depth = 0.15f;
    gGraphicsMan.SetDepthMask(1);
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_ALWAYS, GM_ALPHATEST_GREATER, 0.08f);
    for (int i = 0; i < kNumOverlays; i++) {
        gGraphicsMan.SetDrawLayer(4);
        renderBackForView(Items[i]);
    }
    for (int j = 0; j < kNumOverlays; j++) {
        gGraphicsMan.SetDrawLayer(9);
        renderFrontForView(Items[j]);
    }
    PopViewport(&gGraphicsMan);
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GEQUAL, GM_ALPHATEST_GREATER, 0.08f);
    gGraphicsMan.SetDepthMask(0);
    gGraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("ui/overlayman", update__11cOverlayMan);
#ifdef SKIP_ASM
// Updates the overlays that are up, and starts the course's emitters near the first rider.
void cOverlayMan::update()
{
    for (int i = 0; i < kNumOverlays; i++) {
        if (Items[i]->Flags) {
            Items[i]->updateOverlay();
        }
    }
    startNearbyEmitters(gApplication.getGame()->getRider(0));
}
#endif

INCLUDE_ASM("ui/overlayman", saveAllFlags__11cOverlayMan);
#ifdef SKIP_ASM
// Remembers which overlays are up (restoreAllFlags puts them back).
void cOverlayMan::saveAllFlags()
{
    for (int i = 0; i < kNumOverlays; i++) {
        Items[i]->saveFlags();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", restoreAllFlags__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::restoreAllFlags()
{
    for (int i = 0; i < kNumOverlays; i++) {
        Items[i]->restoreFlags();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", getReplayOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cReplayOverlay* cOverlayMan::getReplayOverlay()
{
    return Items[kOverlayReplay]->getReplayOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getPopFinishOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cPopFinishOverlay* cOverlayMan::getPopFinishOverlay()
{
    return Items[kOverlayPopFinish]->getPopFinishOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getReplayControlOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::getReplayControlOverlay()
{
    return Items[kOverlayReplayControl];
}
#endif

INCLUDE_ASM("ui/overlayman", getLessonOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::getLessonOverlay()
{
    return Items[kOverlayLesson];
}
#endif

INCLUDE_ASM("ui/overlayman", getLessonControllerOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::getLessonControllerOverlay()
{
    return Items[kOverlayLessonController];
}
#endif

INCLUDE_ASM("ui/overlayman", getPauseMenuOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cPauseMenuOverlay* cOverlayMan::getPauseMenuOverlay()
{
    return Items[kOverlayPauseMenu]->getPauseMenuOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getRaceResultsOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cRaceResultsOverlay* cOverlayMan::getRaceResultsOverlay()
{
    return Items[kOverlayRaceResults]->getRaceResultsOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", show__14cScreenOverlayi);
#ifdef SKIP_ASM
// Puts it up in a view, or in all of them for -1. One that is per view is told for each view, any other only when it
// was down.
void cScreenOverlay::show(int arg)
{
    unsigned int bit = arg < 0 ? 0xFFFFFFFF : 1 << arg;

    if (isPerView()) {
        if (!(bit & Flags)) {
            onShow(arg);
        }
    } else if (Flags == 0) {
        onShow(arg);
    }
    Flags |= bit;
}
#endif

INCLUDE_ASM("ui/overlayman", hide__14cScreenOverlayi);
#ifdef SKIP_ASM
// Takes it down in a view, or in all of them for -1; the same rule as show.
void cScreenOverlay::hide(int arg)
{
    unsigned int bit = arg < 0 ? 0xFFFFFFFF : 1 << arg;

    if (isPerView()) {
        if (bit & Flags) {
            onHide(arg);
        }
        Flags &= ~bit;
    } else if (Flags != 0) {
        Flags &= ~bit;
        if (Flags == 0) {
            onHide(arg);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderBackForView);
#ifdef SKIP_ASM
extern "C" void PopViewport(cGraphicsMan* manager); // goes back to the view before
extern "C" void drawPictureBox(cScreenOverlay* overlay, float x, float y, float width, float height);
void formatText(unsigned short* dest, const unsigned short* format, ...);
extern tResultsColour gResultsColumnColours[];
extern tResultsColour gResultsRowColours[];
extern const unsigned short* gHiScoreTitles[];
extern char gNameEntryCharacters[];
// A new record that waits for a player's name; an Index below 0 ends the list (descriptive names).
struct tNewRecord {
    /* 0x0 */ int Index;
    /* 0x4 */ int Kind; // tRecordListKind; descriptive name
    /* 0x8 */ tRecordTable* Records; // the list it is in
    /* 0xC */ tRecordEntry* New;
};
extern tNewRecord gNewRecords[];
extern tRiderDef gRiderRecords[];
int textLength(const unsigned short* text);
extern int gCoursePictures[];
const unsigned short* getUnquotedString(int id);
// Descriptive name (an inline of the original, inferred): a flat 640 by 480 view over the whole screen.
static inline void pushScreenView(cGraphicsMan& graphics)
{
    ASSERT(graphics.mViewportStackIdx < 3);
    graphics.ViewportStack[graphics.mViewportStackIdx + 1] = graphics.ViewportStack[graphics.mViewportStackIdx];
    graphics.mViewportStackIdx++;
    float origin = 0.0f;
    graphics.SetViewportWindow(origin, origin, gPS2GraphicsMan.FrameWidth, gPS2GraphicsMan.FrameHeight);
    ASSERT(origin == 0.0f); // compiled out; it keeps the zero in a register, as retail has it
    graphics.setOrtho(origin, origin, 640.0f, 480.0f, origin, 1000.0f);
}
// Draws an overlay's first layer: over the whole screen, after the last view, when it is up in all views (-1);
// otherwise in this view, if it is up in it.
extern "C" void renderBackForView(cScreenOverlay* overlay)
{
    int flags = overlay->Flags;
    if (flags == 0) {
        return;
    }
    cGame* game = gApplication.getGame();
    int view = game->CurrentView;
    if (flags == 0xFFFFFFFFu) {
        if (view == game->NumViews - 1) {
            pushScreenView(gGraphicsMan);
            overlay->renderBack();
            PopViewport(&gGraphicsMan);
        }
    } else if (flags >> view & 1) {
        overlay->renderBack();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFrontForView);
#ifdef SKIP_ASM
// Draws an overlay's second layer, by the same rule.
extern "C" void renderFrontForView(cScreenOverlay* overlay)
{
    int flags = overlay->Flags;
    if (flags == 0) {
        return;
    }
    cGame* game = gApplication.getGame();
    int view = game->CurrentView;
    if (flags == 0xFFFFFFFFu) {
        if (view == game->NumViews - 1) {
            pushScreenView(gGraphicsMan);
            overlay->renderFront();
            PopViewport(&gGraphicsMan);
        }
    } else if (flags >> view & 1) {
        overlay->renderFront();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", setupPictures);
#ifdef SKIP_ASM

// Descriptive name: puts one picture into the table. Retail clears it on the stack and stores only what isn't 0, as GCC
// does for an initialiser.
#define SET_PICTURE(index, texture, width, height, top, left, right, bottom)                                           \
    {                                                                                                                  \
        tOverlayPicture picture = { index, texture, width, height, top, left, right, bottom };                         \
        gOverlayPictures[index] = picture;                                                                             \
    }

// Fills the table of the display's pictures: size, texture and where in the texture (in 255ths). The arguments after
// hud (which is not used) are the textures.
extern "C" void setupPictures(cScreenOverlay* hud, int numb, int num2, int blay, int tlay, int trak, int bost, int wrm1,
                              int wrm2, int wrm3)
{
    SET_PICTURE(0, numb, 40.0f, 45.0f, 45.0f / 255.0f, 80.0f / 255.0f, 119.0f / 255.0f, 89.0f / 255.0f);
    SET_PICTURE(1, numb, 19.0f, 45.0f, 0.0f, 1.0f / 255.0f, 19.0f / 255.0f, 44.0f / 255.0f);
    SET_PICTURE(2, numb, 39.0f, 45.0f, 0.0f, 20.0f / 255.0f, 60.0f / 255.0f, 44.0f / 255.0f);
    SET_PICTURE(3, numb, 40.0f, 45.0f, 0.0f, 61.0f / 255.0f, 100.0f / 255.0f, 44.0f / 255.0f);
    SET_PICTURE(4, numb, 34.0f, 45.0f, 0.0f, 101.0f / 255.0f, 134.0f / 255.0f, 44.0f / 255.0f);
    SET_PICTURE(5, numb, 41.0f, 45.0f, 0.0f, 136.0f / 255.0f, 176.0f / 255.0f, 44.0f / 255.0f);
    SET_PICTURE(6, numb, 41.0f, 45.0f, 0.0f, 177.0f / 255.0f, 217.0f / 255.0f, 44.0f / 255.0f);
    SET_PICTURE(7, numb, 37.0f, 45.0f, 0.0f, 218.0f / 255.0f, 254.0f / 255.0f, 44.0f / 255.0f);
    SET_PICTURE(8, numb, 40.0f, 45.0f, 45.0f / 255.0f, 0.0f, 39.0f / 255.0f, 89.0f / 255.0f);
    SET_PICTURE(9, numb, 40.0f, 45.0f, 45.0f / 255.0f, 40.0f / 255.0f, 79.0f / 255.0f, 89.0f / 255.0f);
    SET_PICTURE(10, numb, 13.0f, 15.0f, 78.0f / 255.0f, 119.0f / 255.0f, 131.0f / 255.0f, 92.0f / 255.0f);
    SET_PICTURE(11, numb, 102.0f, 45.0f, 45.0f / 255.0f, 133.0f / 255.0f, 234.0f / 255.0f, 89.0f / 255.0f);
    SET_PICTURE(12, numb, 228.0f, 28.0f, 93.0f / 255.0f, 0.0f, 227.0f / 255.0f, 120.0f / 255.0f);
    SET_PICTURE(13, numb, 222.0f, 28.0f, 121.0f / 255.0f, 0.0f, 221.0f / 255.0f, 148.0f / 255.0f);
    SET_PICTURE(14, numb, 239.0f, 45.0f, 167.0f / 255.0f, 0.0f, 238.0f / 255.0f, 211.0f / 255.0f);
    SET_PICTURE(15, numb, 215.0f, 44.0f, 212.0f / 255.0f, 0.0f, 214.0f / 255.0f, 1.0f);
    SET_PICTURE(16, numb, 34.0f, 20.0f, 211.0f / 255.0f, 219.0f / 255.0f, 252.0f / 255.0f, 230.0f / 255.0f);
    SET_PICTURE(17, numb, 34.0f, 20.0f, 233.0f / 255.0f, 219.0f / 255.0f, 252.0f / 255.0f, 252.0f / 255.0f);
    SET_PICTURE(18, numb, 34.0f, 20.0f, 128.0f / 255.0f, 222.0f / 255.0f, 1.0f, 147.0f / 255.0f);
    SET_PICTURE(19, numb, 29.0f, 20.0f, 92.0f / 255.0f, 227.0f / 255.0f, 1.0f, 111.0f / 255.0f);
    SET_PICTURE(20, num2, 40.0f, 45.0f, 45.0f / 255.0f, 80.0f / 255.0f, 119.0f / 255.0f, 89.0f / 255.0f);
    SET_PICTURE(21, num2, 19.0f, 45.0f, 0.0f, 1.0f / 255.0f, 19.0f / 255.0f, 44.0f / 255.0f);
    SET_PICTURE(22, num2, 39.0f, 45.0f, 0.0f, 20.0f / 255.0f, 60.0f / 255.0f, 44.0f / 255.0f);
    SET_PICTURE(23, num2, 40.0f, 45.0f, 0.0f, 61.0f / 255.0f, 100.0f / 255.0f, 44.0f / 255.0f);
    SET_PICTURE(24, num2, 34.0f, 45.0f, 0.0f, 101.0f / 255.0f, 134.0f / 255.0f, 44.0f / 255.0f);
    SET_PICTURE(25, num2, 41.0f, 45.0f, 0.0f, 136.0f / 255.0f, 176.0f / 255.0f, 44.0f / 255.0f);
    SET_PICTURE(26, num2, 41.0f, 45.0f, 0.0f, 177.0f / 255.0f, 217.0f / 255.0f, 44.0f / 255.0f);
    SET_PICTURE(27, num2, 37.0f, 45.0f, 0.0f, 218.0f / 255.0f, 254.0f / 255.0f, 44.0f / 255.0f);
    SET_PICTURE(28, num2, 40.0f, 45.0f, 45.0f / 255.0f, 0.0f, 39.0f / 255.0f, 89.0f / 255.0f);
    SET_PICTURE(29, num2, 40.0f, 45.0f, 45.0f / 255.0f, 40.0f / 255.0f, 79.0f / 255.0f, 89.0f / 255.0f);
    SET_PICTURE(30, num2, 13.0f, 15.0f, 78.0f / 255.0f, 119.0f / 255.0f, 131.0f / 255.0f, 92.0f / 255.0f);
    SET_PICTURE(31, num2, 34.0f, 20.0f, 45.0f / 255.0f, 133.0f / 255.0f, 166.0f / 255.0f, 64.0f / 255.0f);
    SET_PICTURE(32, num2, 34.0f, 20.0f, 67.0f / 255.0f, 133.0f / 255.0f, 166.0f / 255.0f, 86.0f / 255.0f);
    SET_PICTURE(33, num2, 29.0f, 20.0f, 45.0f / 255.0f, 170.0f / 255.0f, 198.0f / 255.0f, 64.0f / 255.0f);
    SET_PICTURE(34, num2, 192.0f, 47.0f, 90.0f / 255.0f, 0.0f, 191.0f / 255.0f, 136.0f / 255.0f);
    SET_PICTURE(35, num2, 252.0f, 45.0f, 138.0f / 255.0f, 0.0f, 251.0f / 255.0f, 182.0f / 255.0f);
    SET_PICTURE(36, num2, 253.0f, 47.0f, 184.0f / 255.0f, 0.0f, 229.0f / 255.0f, 230.0f / 255.0f);
    SET_PICTURE(37, bost, 7.0f, 154.0f, 78.0f / 255.0f, 0.0f, 6.0f / 255.0f, 229.0f / 255.0f);
    SET_PICTURE(38, bost, 75.0f, 83.0f, 61.0f / 255.0f, 15.0f / 255.0f, 89.0f / 255.0f, 143.0f / 255.0f);
    SET_PICTURE(39, bost, 29.0f, 29.0f, 178.0f / 255.0f, 9.0f / 255.0f, 37.0f / 255.0f, 206.0f / 255.0f);
    SET_PICTURE(40, bost, 29.0f, 29.0f, 148.0f / 255.0f, 9.0f / 255.0f, 37.0f / 255.0f, 176.0f / 255.0f);
    SET_PICTURE(41, bost, 29.0f, 29.0f, 178.0f / 255.0f, 39.0f / 255.0f, 67.0f / 255.0f, 206.0f / 255.0f);
    SET_PICTURE(42, bost, 29.0f, 29.0f, 148.0f / 255.0f, 39.0f / 255.0f, 67.0f / 255.0f, 176.0f / 255.0f);
    SET_PICTURE(43, bost, 20.0f, 20.0f, 210.0f / 255.0f, 9.0f / 255.0f, 28.0f / 255.0f, 229.0f / 255.0f);
    SET_PICTURE(44, bost, 20.0f, 20.0f, 210.0f / 255.0f, 30.0f / 255.0f, 48.0f / 255.0f, 229.0f / 255.0f);
    SET_PICTURE(45, bost, 33.0f, 9.0f, 220.0f / 255.0f, 51.0f / 255.0f, 83.0f / 255.0f, 228.0f / 255.0f);
    SET_PICTURE(46, bost, 33.0f, 9.0f, 210.0f / 255.0f, 51.0f / 255.0f, 83.0f / 255.0f, 218.0f / 255.0f);
    SET_PICTURE(47, bost, 49.0f, 49.0f, 71.0f / 255.0f, 104.0f / 255.0f, 152.0f / 255.0f, 119.0f / 255.0f);
    SET_PICTURE(48, bost, 49.0f, 49.0f, 125.0f / 255.0f, 104.0f / 255.0f, 152.0f / 255.0f, 173.0f / 255.0f);
    SET_PICTURE(49, bost, 49.0f, 49.0f, 179.0f / 255.0f, 104.0f / 255.0f, 152.0f / 255.0f, 227.0f / 255.0f);
    SET_PICTURE(50, bost, 25.0f, 27.0f, 121.0f / 255.0f, 163.0f / 255.0f, 187.0f / 255.0f, 146.0f / 255.0f);
    SET_PICTURE(51, bost, 26.0f, 26.0f, 148.0f / 255.0f, 162.0f / 255.0f, 187.0f / 255.0f, 173.0f / 255.0f);
    SET_PICTURE(52, bost, 26.0f, 26.0f, 175.0f / 255.0f, 161.0f / 255.0f, 186.0f / 255.0f, 200.0f / 255.0f);
    SET_PICTURE(53, bost, 20.0f, 26.0f, 202.0f / 255.0f, 165.0f / 255.0f, 184.0f / 255.0f, 227.0f / 255.0f);
    SET_PICTURE(54, bost, 42.0f, 42.0f, 57.0f / 255.0f, 212.0f / 255.0f, 253.0f / 255.0f, 98.0f / 255.0f);
    SET_PICTURE(55, bost, 34.0f, 34.0f, 2.0f / 255.0f, 81.0f / 255.0f, 114.0f / 255.0f, 35.0f / 255.0f);
    SET_PICTURE(56, bost, 34.0f, 34.0f, 2.0f / 255.0f, 118.0f / 255.0f, 151.0f / 255.0f, 35.0f / 255.0f);
    SET_PICTURE(57, bost, 34.0f, 34.0f, 2.0f / 255.0f, 155.0f / 255.0f, 188.0f / 255.0f, 35.0f / 255.0f);
    SET_PICTURE(58, bost, 34.0f, 34.0f, 104.0f / 255.0f, 216.0f / 255.0f, 249.0f / 255.0f, 137.0f / 255.0f);
    SET_PICTURE(59, bost, 16.0f, 15.0f, 169.0f / 255.0f, 207.0f / 255.0f, 221.0f / 255.0f, 184.0f / 255.0f);
    SET_PICTURE(60, bost, 16.0f, 15.0f, 169.0f / 255.0f, 223.0f / 255.0f, 237.0f / 255.0f, 184.0f / 255.0f);
    SET_PICTURE(61, bost, 16.0f, 15.0f, 169.0f / 255.0f, 239.0f / 255.0f, 253.0f / 255.0f, 184.0f / 255.0f);
    SET_PICTURE(62, bost, 63.0f, 17.0f, 185.0f / 255.0f, 191.0f / 255.0f, 253.0f / 255.0f, 201.0f / 255.0f);
    SET_PICTURE(63, bost, 63.0f, 17.0f, 1.0f / 255.0f, 191.0f / 255.0f, 253.0f / 255.0f, 17.0f / 255.0f);
    SET_PICTURE(64, bost, 63.0f, 17.0f, 19.0f / 255.0f, 191.0f / 255.0f, 253.0f / 255.0f, 35.0f / 255.0f);
    SET_PICTURE(65, bost, 63.0f, 17.0f, 38.0f / 255.0f, 191.0f / 255.0f, 253.0f / 255.0f, 54.0f / 255.0f);
    SET_PICTURE(66, bost, 63.0f, 17.0f, 38.0f / 255.0f, 110.0f / 255.0f, 172.0f / 255.0f, 54.0f / 255.0f);
    SET_PICTURE(67, bost, 28.0f, 28.0f, 202.0f / 255.0f, 227.0f / 255.0f, 254.0f / 255.0f, 229.0f / 255.0f);
    SET_PICTURE(68, trak, 255.0f, 30.0f, 0.0f, 0.0f, 1.0f, 30.0f / 255.0f);
    SET_PICTURE(69, trak, 254.0f, 30.0f, 31.0f / 255.0f, 0.0f, 254.0f / 255.0f, 61.0f / 255.0f);
    SET_PICTURE(70, trak, 238.0f, 28.0f, 62.0f / 255.0f, 0.0f, 238.0f / 255.0f, 90.0f / 255.0f);
    SET_PICTURE(71, trak, 251.0f, 48.0f, 91.0f / 255.0f, 0.0f, 251.0f / 255.0f, 139.0f / 255.0f);
    SET_PICTURE(72, trak, 232.0f, 31.0f, 140.0f / 255.0f, 0.0f, 232.0f / 255.0f, 171.0f / 255.0f);
    SET_PICTURE(73, trak, 218.0f, 30.0f, 172.0f / 255.0f, 0.0f, 218.0f / 255.0f, 202.0f / 255.0f);
    SET_PICTURE(74, trak, 255.0f, 27.0f, 203.0f / 255.0f, 0.0f, 1.0f, 230.0f / 255.0f);
    SET_PICTURE(75, trak, 251.0f, 24.0f, 231.0f / 255.0f, 0.0f, 251.0f / 255.0f, 1.0f);
    SET_PICTURE(76, tlay, 198.0f, 256.0f, 0.0f, 60.0f / 255.0f, 1.0f, 1.0f);
    SET_PICTURE(77, tlay, 25.0f, 25.0f, 0.0f, 0.0f, 19.0f / 255.0f, 25.0f / 255.0f);
    SET_PICTURE(78, tlay, 1.0f, 1.0f, 140.0f / 255.0f, 140.0f / 255.0f, 140.0f / 255.0f, 140.0f / 255.0f);
    SET_PICTURE(79, tlay, 60.0f, 1.0f, 88.0f / 255.0f, 0.0f, 58.0f / 255.0f, 88.0f / 255.0f);
    SET_PICTURE(80, tlay, 60.0f, 60.0f, 27.0f / 255.0f, 0.0f, 58.0f / 255.0f, 87.0f / 255.0f);
    SET_PICTURE(81, tlay, 60.0f, 24.0f, 107.0f / 255.0f, 0.0f, 58.0f / 255.0f, 130.0f / 255.0f);
    SET_PICTURE(82, blay, 54.0f, 54.0f, 200.0f / 255.0f, 195.0f / 255.0f, 249.0f / 255.0f, 254.0f / 255.0f);
    SET_PICTURE(83, blay, 15.0f, 14.0f, 79.0f / 255.0f, 1.0f / 255.0f, 17.0f / 255.0f, 94.0f / 255.0f);
    SET_PICTURE(84, blay, 1.0f, 30.0f, 36.0f / 255.0f, 2.0f / 255.0f, 3.0f / 255.0f, 66.0f / 255.0f);
    SET_PICTURE(85, blay, 128.0f, 29.0f, 1.0f / 255.0f, 1.0f / 255.0f, 130.0f / 255.0f, 28.0f / 255.0f);
    SET_PICTURE(86, blay, 20.0f, 20.0f, 42.0f / 255.0f, 25.0f / 255.0f, 47.0f / 255.0f, 64.0f / 255.0f);
    SET_PICTURE(87, blay, 20.0f, 20.0f, 42.0f / 255.0f, 50.0f / 255.0f, 72.0f / 255.0f, 64.0f / 255.0f);
    SET_PICTURE(88, blay, 20.0f, 20.0f, 42.0f / 255.0f, 74.0f / 255.0f, 96.0f / 255.0f, 64.0f / 255.0f);
    SET_PICTURE(89, blay, 20.0f, 20.0f, 42.0f / 255.0f, 99.0f / 255.0f, 121.0f / 255.0f, 64.0f / 255.0f);
    SET_PICTURE(90, blay, 23.0f, 23.0f, 72.0f / 255.0f, 40.0f / 255.0f, 62.0f / 255.0f, 94.0f / 255.0f);
    SET_PICTURE(91, blay, 10.0f, 10.0f, 81.0f / 255.0f, 73.0f / 255.0f, 83.0f / 255.0f, 91.0f / 255.0f);
    SET_PICTURE(92, blay, 20.0f, 20.0f, 76.0f / 255.0f, 88.0f / 255.0f, 102.0f / 255.0f, 92.0f / 255.0f);
    SET_PICTURE(93, blay, 22.0f, 18.0f, 45.0f / 255.0f, 123.0f / 255.0f, 146.0f / 255.0f, 64.0f / 255.0f);
    SET_PICTURE(94, blay, 23.0f, 19.0f, 44.0f / 255.0f, 155.0f / 255.0f, 179.0f / 255.0f, 64.0f / 255.0f);
    SET_PICTURE(95, blay, 43.0f, 43.0f, 31.0f / 255.0f, 184.0f / 255.0f, 229.0f / 255.0f, 75.0f / 255.0f);
    SET_PICTURE(96, blay, 43.0f, 43.0f, 68.0f / 255.0f, 113.0f / 255.0f, 157.0f / 255.0f, 110.0f / 255.0f);
    SET_PICTURE(97, blay, 28.0f, 18.0f, 112.0f / 255.0f, 12.0f / 255.0f, 39.0f / 255.0f, 131.0f / 255.0f);
    SET_PICTURE(98, blay, 28.0f, 36.0f, 132.0f / 255.0f, 12.0f / 255.0f, 39.0f / 255.0f, 169.0f / 255.0f);
    SET_PICTURE(99, blay, 28.0f, 18.0f, 112.0f / 255.0f, 50.0f / 255.0f, 77.0f / 255.0f, 131.0f / 255.0f);
    SET_PICTURE(100, blay, 28.0f, 36.0f, 132.0f / 255.0f, 50.0f / 255.0f, 77.0f / 255.0f, 169.0f / 255.0f);
    SET_PICTURE(101, blay, 25.0f, 20.0f, 180.0f / 255.0f, 0.0f, 65.0f / 255.0f, 212.0f / 255.0f);
    SET_PICTURE(102, blay, 81.0f, 90.0f, 113.0f / 255.0f, 94.0f / 255.0f, 174.0f / 255.0f, 204.0f / 255.0f);
    SET_PICTURE(103, blay, 20.0f, 20.0f, 76.0f / 255.0f, 102.0f / 255.0f, 88.0f / 255.0f, 92.0f / 255.0f);
    SET_PICTURE(104, blay, 65.0f, 31.0f, 181.0f / 255.0f, 0.0f, 64.0f / 255.0f, 211.0f / 255.0f);
    SET_PICTURE(105, blay, 1.0f, 4.0f, 126.0f / 255.0f, 198.0f / 255.0f, 198.0f / 255.0f, 129.0f / 255.0f);
    SET_PICTURE(106, blay, 7.0f, 7.0f, 122.0f / 255.0f, 218.0f / 255.0f, 224.0f / 255.0f, 128.0f / 255.0f);
    SET_PICTURE(107, blay, 7.0f, 7.0f, 128.0f / 255.0f, 224.0f / 255.0f, 218.0f / 255.0f, 122.0f / 255.0f);
    SET_PICTURE(108, blay, 23.0f, 23.0f, 72.0f / 255.0f, 40.0f / 255.0f, 62.0f / 255.0f, 95.0f / 255.0f);
    SET_PICTURE(109, blay, 24.0f, 27.0f, 228.0f / 255.0f, 35.0f / 255.0f, 58.0f / 255.0f, 252.0f / 255.0f);
    SET_PICTURE(110, blay, 7.0f, 11.0f, 240.0f / 255.0f, 16.0f / 255.0f, 22.0f / 255.0f, 250.0f / 255.0f);
    SET_PICTURE(111, blay, 7.0f, 11.0f, 240.0f / 255.0f, 25.0f / 255.0f, 31.0f / 255.0f, 250.0f / 255.0f);
    SET_PICTURE(112, blay, 10.0f, 7.0f, 237.0f / 255.0f, 3.0f / 255.0f, 12.0f / 255.0f, 243.0f / 255.0f);
    SET_PICTURE(113, blay, 10.0f, 7.0f, 246.0f / 255.0f, 3.0f / 255.0f, 12.0f / 255.0f, 252.0f / 255.0f);
    SET_PICTURE(114, blay, 20.0f, 16.0f, 220.0f / 255.0f, 63.0f / 255.0f, 82.0f / 255.0f, 235.0f / 255.0f);
    SET_PICTURE(115, blay, 19.0f, 14.0f, 239.0f / 255.0f, 63.0f / 255.0f, 81.0f / 255.0f, 252.0f / 255.0f);
    SET_PICTURE(116, blay, 39.0f, 39.0f, 214.0f / 255.0f, 90.0f / 255.0f, 128.0f / 255.0f, 252.0f / 255.0f);
    SET_PICTURE(117, blay, 31.0f, 19.0f, 215.0f / 255.0f, 2.0f / 255.0f, 32.0f / 255.0f, 233.0f / 255.0f);
    SET_PICTURE(118, blay, 32.0f, 36.0f, 217.0f / 255.0f, 132.0f / 255.0f, 163.0f / 255.0f, 252.0f / 255.0f);
    SET_PICTURE(119, blay, 39.0f, 39.0f, 158.0f / 255.0f, 201.0f / 255.0f, 239.0f / 255.0f, 196.0f / 255.0f);
    SET_PICTURE(120, blay, 14.0f, 13.0f, 83.0f / 255.0f, 174.0f / 255.0f, 187.0f / 255.0f, 95.0f / 255.0f);
    SET_PICTURE(121, blay, 14.0f, 12.0f, 84.0f / 255.0f, 195.0f / 255.0f, 208.0f / 255.0f, 95.0f / 255.0f);
    SET_PICTURE(122, blay, 12.0f, 14.0f, 72.0f / 255.0f, 157.0f / 255.0f, 168.0f / 255.0f, 85.0f / 255.0f);
    SET_PICTURE(123, blay, 12.0f, 14.0f, 92.0f / 255.0f, 157.0f / 255.0f, 168.0f / 255.0f, 105.0f / 255.0f);
    SET_PICTURE(124, blay, 10.0f, 10.0f, 228.0f / 255.0f, 40.0f / 255.0f, 1.0f, 67.0f / 255.0f);
    SET_PICTURE(125, wrm1, 256.0f, 160.0f, 96.0f / 255.0f, 0.0f, 1.0f, 1.0f);
    SET_PICTURE(126, wrm1, 256.0f, 96.0f, 0.0f, 0.0f, 1.0f, 95.0f / 255.0f);
    SET_PICTURE(127, wrm2, 20.0f, 21.0f, 11.0f / 255.0f, 82.0f / 255.0f, 102.0f / 255.0f, 33.0f / 255.0f);
    SET_PICTURE(128, wrm2, 22.0f, 23.0f, 12.0f / 255.0f, 34.0f / 255.0f, 55.0f / 255.0f, 34.0f / 255.0f);
    SET_PICTURE(129, wrm2, 22.0f, 21.0f, 11.0f / 255.0f, 58.0f / 255.0f, 79.0f / 255.0f, 33.0f / 255.0f);
    SET_PICTURE(130, wrm2, 22.0f, 23.0f, 12.0f / 255.0f, 9.0f / 255.0f, 30.0f / 255.0f, 34.0f / 255.0f);
    SET_PICTURE(131, wrm2, 53.0f, 44.0f, 57.0f / 255.0f, 151.0f / 255.0f, 202.0f / 255.0f, 100.0f / 255.0f);
    SET_PICTURE(132, wrm2, 40.0f, 56.0f, 45.0f / 255.0f, 4.0f / 255.0f, 43.0f / 255.0f, 100.0f / 255.0f);
    SET_PICTURE(133, wrm2, 55.0f, 44.0f, 57.0f / 255.0f, 47.0f / 255.0f, 101.0f / 255.0f, 100.0f / 255.0f);
    SET_PICTURE(134, wrm2, 40.0f, 58.0f, 57.0f / 255.0f, 106.0f / 255.0f, 145.0f / 255.0f, 115.0f / 255.0f);
    SET_PICTURE(135, wrm2, 23.0f, 21.0f, 205.0f / 255.0f, 142.0f / 255.0f, 164.0f / 255.0f, 225.0f / 255.0f);
    SET_PICTURE(136, wrm2, 21.0f, 23.0f, 204.0f / 255.0f, 172.0f / 255.0f, 192.0f / 255.0f, 226.0f / 255.0f);
    SET_PICTURE(137, wrm2, 23.0f, 21.0f, 205.0f / 255.0f, 110.0f / 255.0f, 132.0f / 255.0f, 225.0f / 255.0f);
    SET_PICTURE(138, wrm2, 21.0f, 23.0f, 204.0f / 255.0f, 202.0f / 255.0f, 222.0f / 255.0f, 226.0f / 255.0f);
    SET_PICTURE(139, wrm2, 27.0f, 17.0f, 155.0f / 255.0f, 121.0f / 255.0f, 147.0f / 255.0f, 171.0f / 255.0f);
    SET_PICTURE(140, wrm2, 26.0f, 34.0f, 149.0f / 255.0f, 47.0f / 255.0f, 72.0f / 255.0f, 182.0f / 255.0f);
    SET_PICTURE(141, wrm2, 27.0f, 17.0f, 155.0f / 255.0f, 157.0f / 255.0f, 183.0f / 255.0f, 171.0f / 255.0f);
    SET_PICTURE(142, wrm2, 27.0f, 34.0f, 149.0f / 255.0f, 80.0f / 255.0f, 106.0f / 255.0f, 182.0f / 255.0f);
    SET_PICTURE(143, wrm2, 19.0f, 13.0f, 210.0f / 255.0f, 50.0f / 255.0f, 68.0f / 255.0f, 222.0f / 255.0f);
    SET_PICTURE(144, wrm2, 19.0f, 13.0f, 210.0f / 255.0f, 82.0f / 255.0f, 100.0f / 255.0f, 222.0f / 255.0f);
    SET_PICTURE(145, wrm3, 188.0f, 30.0f, 1.0f / 255.0f, 1.0f / 255.0f, 188.0f / 255.0f, 30.0f / 255.0f);

    // Two lists of sizes, one for each set of digits: of this table's pictures 0 to 9 and 20 to 29.
    for (int i = 0, j = 0; i < 10; i++, j++) {
        gDigitShapes[i].Picture = j;
        gDigitShapes[i].Width = gOverlayPictures[j].Width;
        gDigitShapes[i].Height = gOverlayPictures[j].Height;
    }
    for (int i = 0, j = 20; i < 10; i++, j++) {
        gAltDigitShapes[i].Picture = j;
        gAltDigitShapes[i].Width = gOverlayPictures[j].Width;
        gAltDigitShapes[i].Height = gOverlayPictures[j].Height;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", getOverlayPicture);
#ifdef SKIP_ASM
extern "C" tOverlayPicture* getOverlayPicture(cScreenOverlay* overlay, int index)
{
    return &gOverlayPictures[index];
}
#endif

INCLUDE_ASM("ui/overlayman", drawNumber);
#ifdef SKIP_ASM
// Draws a number out of pictures: font picks one of the two sets of digits, flags are ePictureFlags, and drop lets
// each digit fall from its own height.
extern "C" void drawNumber(cScreenOverlay* overlay, int font, int value, int flags, float x, float y, float width,
                              float height, float drop)
{
    float total = 0.0f;
    float maxHeight = 0.0f;
    float maxWidth = 0.0f;
    const tDigitShape* shapes = font ? gDigitShapes : gAltDigitShapes;
    int count = 0;
    int digits[12];
    do {
        int digit = value % 10;
        value /= 10;
        const tDigitShape* shape = &shapes[digit];
        if (maxWidth < shape->Width) {
            maxWidth = shape->Width;
        }
        total += shape->Width;
        if (maxHeight < shape->Height) {
            maxHeight = shape->Height;
        }
        digits[count] = digit;
        count++;
        ASSERT(count < 11);
    } while (value > 0);
    if (flags & PICTURE_EVEN_DIGITS) {
        total = count * maxWidth;
        maxWidth *= width;
    }
    total *= width;
    maxHeight *= height;
    if (flags & PICTURE_CENTRED) {
        x -= total * 0.5f;
        y -= maxHeight * 0.5f;
    } else {
        if (flags & PICTURE_FROM_RIGHT) {
            x -= total;
        }
        if (flags & PICTURE_FROM_BOTTOM) {
            y -= maxHeight;
        }
    }
    for (int i = 0; i < count; i++) {
        int digit = digits[count - i - 1];
        const tDigitShape* shape = &shapes[digit];
        float fall = static_cast<float>(i ^ digit) + 2.0f;
        float shapeWidth = width * shape->Width;
        if (4.0f < fall) {
            fall *= 0.5f;
        }
        float digitY = y + fall * 200.0f * drop;
        if (flags & PICTURE_EVEN_DIGITS) {
            drawPicture(overlay, shape->Picture, x + (maxWidth - shapeWidth) * 0.5f, digitY, 0, width, height);
            x += maxWidth;
        } else {
            drawPicture(overlay, shape->Picture, x, digitY, 0, width, height);
            x += shapeWidth;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawPicture);
#ifdef SKIP_ASM
// Draws a picture of gOverlayPictures. width and height are factors of its size; flags (PICTURE_...) turn it and say
// which point of it x and y are.
extern "C" void drawPicture(cScreenOverlay* overlay, int picture, float x, float y, int flags, float width,
    float height)
{
    tOverlayPicture* info = getOverlayPicture(overlay, picture);
    gGraphicsMan.BoarderRenderSetTexture(info->TextureId, 1);
    float w = info->Width * width;
    float h = info->Height * height;
    float top = info->TexTop;
    float bottom = info->TexBottom;
    float left = info->TexLeft;
    float right = info->TexRight;
    float px = x;
    float py = y;
    if (flags & PICTURE_MIRRORED) {
        left = info->TexRight;
        right = info->TexLeft;
    }
    if (flags & PICTURE_UPSIDE_DOWN) {
        top = info->TexBottom;
        bottom = info->TexTop;
    }
    if (flags & PICTURE_FROM_BOTTOM) {
        if (flags & PICTURE_ON_SIDE) {
            py -= w;
        } else {
            py -= h;
        }
    }
    if (flags & PICTURE_FROM_RIGHT) {
        if (flags & PICTURE_ON_SIDE) {
            px -= h;
        } else {
            px -= w;
        }
    }
    if (flags & PICTURE_CENTRED) {
        if (flags & PICTURE_ON_SIDE) {
            px -= h * 0.5f;
            py -= w * 0.5f;
        } else {
            px -= w * 0.5f;
            py -= h * 0.5f;
        }
    }
    if (flags & PICTURE_ON_SIDE) {
        gShapeRenderer.drawRotatedTexturedRect(px, py, w, h, top, left, right, bottom);
    } else {
        gShapeRenderer.drawTexturedRect(px, py, w, h, top, left, right, bottom);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawPopLines);
#ifdef SKIP_ASM
// Draws a list of pictures one after the other, side by side or, on their side, one below the other.
extern "C" void drawPopLines(cScreenOverlay* overlay, tPopLine* lines, int flags, float x, float y)
{
    ASSERT(lines);
    float height = 0.0f;
    tPopLine* line = lines;
    float drawX = x;
    float drawY = y;
    float width = 0.0f;
    int down = flags & PICTURE_ON_SIDE;
    int type;
    if (flags & (PICTURE_CENTRED | PICTURE_FROM_RIGHT | PICTURE_FROM_BOTTOM)) {
        int centred = flags & PICTURE_CENTRED;
        int left = flags & PICTURE_FROM_RIGHT;
        int above = flags & PICTURE_FROM_BOTTOM;
        for (; (type = line->Type) != PICTURE_LIST_END; line++) {
            if (type == PICTURE_SPACE) {
                width += line->ScaleX * 10.0f;
            } else {
                tOverlayPicture* picture = getOverlayPicture(overlay, type);
                float tall = (line->OffsetY + picture->Height) * line->ScaleY;
                width += picture->Width * line->ScaleX;
                if (height < tall) {
                    height = tall;
                }
            }
        }
        if (above) {
            drawY = down ? y - width : y - height;
        }
        if (left) {
            drawX = down ? x - height : x - width;
        }
        if (centred) {
            if (down) {
                drawX -= height * 0.5f;
                drawY -= width * 0.5f;
            } else {
                drawX -= width * 0.5f;
                drawY -= height * 0.5f;
            }
        }
    }
    for (line = lines; (type = line->Type) != PICTURE_LIST_END; line++) {
        if (type == PICTURE_SPACE) {
            if (down) {
                drawY += line->ScaleX * 10.0f;
            } else {
                drawX += line->ScaleX * 10.0f;
            }
        } else {
            drawPicture(overlay, type, drawX, drawY + line->OffsetY * line->ScaleY, down, line->ScaleX,
                line->ScaleY);
            tOverlayPicture* picture = getOverlayPicture(overlay, type);
            if (down) {
                drawY += picture->Width * line->ScaleX;
            } else {
                drawX += picture->Width * line->ScaleX;
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", playSelectSound__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::playSelectSound()
{
    gpBXAudio->PlayMenuSelect();
}
#endif

INCLUDE_ASM("ui/overlayman", playMoveSound__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::playMoveSound()
{
    gpBXAudio->PlayMenuMove();
}
#endif

INCLUDE_ASM("ui/overlayman", playBackSound__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::playBackSound()
{
    gpBXAudio->PlayMenuBack();
}
#endif

INCLUDE_ASM("ui/overlayman", playConfirmSound__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::playConfirmSound()
{
    gpBXAudio->PlayMenuSelect();
}
#endif

INCLUDE_ASM("ui/overlayman", getPressed__14cScreenOverlayi);
#ifdef SKIP_ASM
// Reads the buttons newly pressed on a pad (the first one with a player when pad is negative).
int cScreenOverlay::getPressed(int pad)
{
    if (pad < 0) {
        for (int i = 0; i < gPadCache.NumPads; i++) {
            if (gApplication.getGame()->AI->isPadInUse(i) && gPadCache.getKey(i)) {
                pad = i;
                break;
            }
        }
        if (pad < 0) {
            return 0;
        }
    }
    cPadDevice* device = gPadCache.GetPad(pad);
    int pressed = device->Buttons & ~device->LastButtons;
    if (pressed) {
        HeldFrames = 0;
        HeldButtons = 0;
    }
    device->LastButtons |= device->Buttons & pressed;
    gOverlayInputPad = device;
    return pressed;
}
#endif

INCLUDE_ASM("ui/overlayman", getPressedRepeat__14cScreenOverlayi);
#ifdef SKIP_ASM
// Reads the buttons held on a pad, repeating them after a delay. When pad is negative it is the first one with a player
// who holds what was held last, or else the last one with a player who holds anything.
int cScreenOverlay::getPressedRepeat(int pad)
{
    int buttons;
    if (pad < 0) {
        int i = 0;
        if (gPadCache.NumPads > 0) {
            do {
                if (gApplication.getGame()->AI->isPadInUse(i)) {
                    buttons = gPadCache.GetPad(i)->Buttons;
                    if (buttons != 0) {
                        pad = i;
                        if (buttons == HeldButtons) {
                            break;
                        }
                    }
                }
                i++;
            } while (i < gPadCache.NumPads);
        }
        if (pad < 0) {
            HeldFrames = 0;
            HeldButtons = 0;
            return 0;
        }
    }
    cPadDevice* device = gPadCache.GetPad(pad);
    buttons = device->Buttons;
    if (buttons != 0 && buttons == HeldButtons) {
        HeldFrames = HeldFrames + 1;
        if (HeldFrames > 60) {
            if (HeldFrames & 1) {
                buttons = 0;
            }
        } else if (HeldFrames % 12) {
            buttons = 0;
        }
    } else {
        HeldFrames = 0;
        HeldButtons = buttons;
    }
    gOverlayInputPad = device;
    return buttons;
}
#endif

INCLUDE_ASM("ui/overlayman", __16cBackdropOverlay);
#ifdef SKIP_ASM
// Fills the screen with the box, starts the snow flakes and the lines, and looks up the messages' texts.
cBackdropOverlay::cBackdropOverlay()
{
    BoxTop = 0.0f;
    BoxLeft = 0.0f;
    BoxWidth = 640.0f;
    BoxHeight = 480.0f;
    for (int i = 0; i < 5; i++) {
        Panels[i].TimeLeft = 0.0f;
        animateBackdropPanel(this, i);
    }
    for (int j = 0; j < 3; j++) {
        Lines[j].Speed = 0.0f;
        updateBackdropLine(j);
    }
    MessageLines[0] = 0;
    gAreYouSureText = text(kOVAreYouSure);
    gSaveBeforeExitText = text(kOVSaveBeforeExit);
    gYesText = text(kOVYes);
    gNoText = text(kOVNo);
    gCancelText = text(kOVCancel);
}
#endif

INCLUDE_ASM("ui/overlayman", drawBackdrop__16cBackdropOverlay);
#ifdef SKIP_ASM
// Covers the whole screen, with a rounded corner at the top right and one at the bottom left.
void cBackdropOverlay::drawBackdrop()
{
    gGraphicsMan.SetDepthMask(0);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gGraphicsMan.SetTextureClamp(GM_CLAMP_EDGE);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    tOverlayPicture* corner = getOverlayPicture(this, PICTURE_PANEL_CORNER);
    drawPicture(this, PICTURE_PANEL_CORNER, 660.0f, -20.0f, PICTURE_FROM_RIGHT, 1.0f, 1.0f);
    drawPicture(this, PICTURE_PANEL_CORNER, -20.0f, 500.0f, PICTURE_MIRRORED | PICTURE_UPSIDE_DOWN |
                PICTURE_FROM_BOTTOM, 1.0f, 1.0f);
    float height = corner->Height;
    float width = corner->Width;
    drawPicture(this, PICTURE_PLAIN, -20.0f, -20.0f, 0, 680.0f - width, 520.0f - height);
    drawPicture(this, PICTURE_PLAIN, 660.0f - width, height + -20.0f, 0, width, 520.0f - height);
    drawPicture(this, PICTURE_PLAIN, width + -20.0f, 500.0f - height, 0, 680.0f - (width + width), height);
    drawPanels();
    gGraphicsMan.SetDepthMask(1);
}
#endif

INCLUDE_ASM("ui/overlayman", drawPanels__16cBackdropOverlay);
#ifdef SKIP_ASM
// The moving part of the backdrop: five snow flakes and three lines.
void cBackdropOverlay::drawPanels()
{
    gGraphicsMan.SetDrawLayer(4);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gShapeRenderer.setColour(0.3f, 1.0f, 1.0f, 1.0f);
    for (int i = 0; i < 5; i++) {
        drawPicture(this, PICTURE_LOADING, Panels[i].X, Panels[i].Y, PICTURE_CENTRED, Panels[i].Size,
            Panels[i].Size);
    }
    gGraphicsMan.BoarderRenderSetTexture(-1, 1);
    for (int j = 0; j < 3; j++) {
        gShapeRenderer.drawLine(Lines[j].Left, Lines[j].Y, Lines[j].Right,
                                 Lines[j].Y);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawBox__16cBackdropOverlayffff);
#ifdef SKIP_ASM
// A box of nine pictures: corners at two sizes, sides, and a plain middle.
void cBackdropOverlay::drawBox(float x, float y, float w, float h)
{
    float bottom = y + h;
    float right = x + w;
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    tOverlayPicture* top = getOverlayPicture(this, PICTURE_BOX_CORNER);
    tOverlayPicture* end = getOverlayPicture(this, PICTURE_BOX_OTHER_CORNER);
    float middle = h - (top->Height + end->Height);
    drawPicture(this, PICTURE_BOX_CORNER, x, y, 0, 1.0f, 1.0f);
    drawPicture(this, PICTURE_BOX_SIDE, x, y + top->Height, 0, 1.0f, middle);
    drawPicture(this, PICTURE_BOX_OTHER_CORNER, x, bottom - end->Height, 0, 1.0f, 1.0f);
    drawPicture(this, PICTURE_BOX_CORNER, right, bottom, PICTURE_MIRRORED | PICTURE_UPSIDE_DOWN | PICTURE_FROM_BOTTOM |
                PICTURE_FROM_RIGHT, 1.0f, 1.0f);
    drawPicture(this, PICTURE_BOX_SIDE, right, y + end->Height, PICTURE_MIRRORED | PICTURE_FROM_RIGHT, 1.0f, middle);
    drawPicture(this, PICTURE_BOX_OTHER_CORNER, right, y, PICTURE_MIRRORED | PICTURE_UPSIDE_DOWN | PICTURE_FROM_RIGHT,
                1.0f, 1.0f);
    drawPicture(this, PICTURE_PLAIN, x + top->Width, y, 0, w - (top->Width + top->Width), h);
}
#endif

INCLUDE_ASM("ui/overlayman", drawBar__16cBackdropOverlayiffff);
#ifdef SKIP_ASM
// A volume bar: its filling, and the two ends of its frame.
void cBackdropOverlay::drawBar(int parts, float x, float y, float width, float height)
{
    float right = x + width;
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    tOverlayPicture* picture = getOverlayPicture(this, PICTURE_BAR);
    if (parts & BOX_FILLING) {
        float scale = (height - 0.5f) / picture->Height;
        drawPicture(this, PICTURE_BAR, x, y, 0, width, scale);
    }
    if (parts & BOX_FRAME) {
        float scale = height / picture->Height;
        gGraphicsMan.SetDrawLayer(gGraphicsMan.getDrawLayer() + 1);
        drawPicture(this, PICTURE_BAR_END, x - 9.0f, y, 0, 0.7f, scale);
        drawPicture(this, PICTURE_BAR_END, right + 9.0f, y, PICTURE_MIRRORED | PICTURE_UPSIDE_DOWN |
                    PICTURE_FROM_RIGHT, 0.7f, scale);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", setMessage__16cBackdropOverlayPCUsT1T1T1T1);
#ifdef SKIP_ASM
// Descriptive: the width of the answers with one more, 40 apart.
static inline int withAnswer(int total, int width)
{
    total += 40;
    return total + width;
}

// Opens the message and measures it. The second line and each of the answers can be missing.
void cBackdropOverlay::setMessage(const unsigned short* line0, const unsigned short* line1,
                                     const unsigned short* accept, const unsigned short* refuse,
                                     const unsigned short* cancel)
{
    MessageLines[0] = line0;
    MessageLines[1] = line1;
    AcceptText = accept;
    CancelText = cancel;
    RefuseText = refuse;
    cFont* font = gApplication.getGame()->MenuFont;
    int width0 = line0 ? font->textExtent(line0, 0, 1.0f) : 0;
    int width1 = line1 ? font->textExtent(line1, 0, 1.0f) : 0;
    int prompts = accept ? font->textExtent(accept, 0, 1.0f) + 40 : 0;
    if (refuse) {
        prompts = withAnswer(prompts, font->textExtent(refuse, 0, 1.0f));
    }
    int total;
    if (cancel) {
        total = withAnswer(prompts, font->textExtent(cancel, 0, 1.0f));
    } else {
        total = prompts;
    }
    int width = width1 < width0 ? width0 : width1;
    if (!(total < width)) {
        width = total;
    }
    float margin = 0.0f;
    MessageHeight = 70.0f;
    MessageWidth = width + margin + margin;
    if (line0) {
        MessageHeight = 100.0f;
    }
    if (line1) {
        MessageHeight += 30.0f;
    }
    AnswersMargin = (MessageWidth - total) * 0.5f;
}
#endif

INCLUDE_ASM("ui/overlayman", drawPromptMessage__16cBackdropOverlay);
#ifdef SKIP_ASM
// Draws the dialogue: its box, up to two lines of text and the answers, each with its button.
void cBackdropOverlay::drawPromptMessage()
{
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gGraphicsMan.SetTextureClamp(GM_CLAMP_EDGE);
    int layer = gGraphicsMan.getDrawLayer();
    gGraphicsMan.SetDrawLayer(0x12);
    float left = 320.0f - MessageWidth * 0.5f;
    float top = 240.0f - MessageHeight * 0.5f;
    drawPictureBox(this, left, top, MessageWidth, MessageHeight);
    gGraphicsMan.SetDrawLayer(0x13);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    float y = top + 20.0f;
    cFont* font = gApplication.getGame()->MenuFont;
    int i = 0;
    const unsigned short** lines = MessageLines;
    for (; i < 2 && lines[i]; i++) {
        int width = font->textExtent(lines[i], 0, 1.0f);
        font->textShadowed(left + (MessageWidth - width) * 0.5f, y, lines[i]);
        y += 30.0f;
    }
    float x = left + AnswersMargin;
    if (AcceptText) {
        drawPicture(this, PICTURE_X, x, y, 0, 1.0f, 1.0f);
        x += 23.0f;
        font->textShadowed(x, y + 2.0f, AcceptText);
        int width = font->textExtent(AcceptText, 0, 1.0f);
        x += width + 40.0f - 23.0f;
    }
    if (RefuseText) {
        drawPicture(this, PICTURE_CIRCLE, x, y, 0, 1.0f, 1.0f);
        x += 23.0f;
        font->textShadowed(x, y + 2.0f, RefuseText);
        int width = font->textExtent(RefuseText, 0, 1.0f);
        x += width + 40.0f - 23.0f;
    }
    if (CancelText) {
        drawPicture(this, PICTURE_TRIANGLE, x, y, 0, 1.0f, 1.0f);
        font->textShadowed(x + 23.0f, y + 2.0f, CancelText);
        font->textExtent(CancelText, 0, 1.0f);
    }
    gGraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("ui/overlayman", drawPictureBox);
#ifdef SKIP_ASM
// Draws a box out of pictures: its two ends from the top, middle and bottom pieces, and the inside stretched.
extern "C" void drawPictureBox(cScreenOverlay* overlay, float x, float y, float width, float height)
{
    float right = x + width;
    float bottom = y + height;
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gGraphicsMan.SetTextureClamp(GM_CLAMP_EDGE);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    gGraphicsMan.SetDepthMask(0);
    tOverlayPicture* top = getOverlayPicture(overlay, PICTURE_BOX_CORNER);
    tOverlayPicture* end = getOverlayPicture(overlay, PICTURE_BOX_OTHER_CORNER);
    float middle = height - top->Height - end->Height;
    drawPicture(overlay, PICTURE_BOX_CORNER, x, y, PICTURE_FROM_RIGHT, 1.0f, 1.0f);
    drawPicture(overlay, PICTURE_BOX_SIDE, x, y + top->Height, PICTURE_FROM_RIGHT, 1.0f, middle);
    drawPicture(overlay, PICTURE_BOX_OTHER_CORNER, x, bottom - end->Height, PICTURE_FROM_RIGHT, 1.0f, 1.0f);
    drawPicture(overlay, PICTURE_BOX_CORNER, right, bottom, PICTURE_MIRRORED | PICTURE_UPSIDE_DOWN |
                PICTURE_FROM_BOTTOM, 1.0f, 1.0f);
    drawPicture(overlay, PICTURE_BOX_SIDE, right, y + end->Height, PICTURE_MIRRORED, 1.0f, middle);
    drawPicture(overlay, PICTURE_BOX_OTHER_CORNER, right, y + end->Height, PICTURE_MIRRORED | PICTURE_UPSIDE_DOWN |
                PICTURE_FROM_BOTTOM, 1.0f, 1.0f);
    drawPicture(overlay, PICTURE_PLAIN, x, y, 0, width, height);
    gGraphicsMan.SetDepthMask(1);
}
#endif

INCLUDE_ASM("ui/overlayman", drawDialogue);
#ifdef SKIP_ASM
// Draws a dialogue in the middle of the screen: its box, the title and the answers, the chosen one with a bar and
// an arrow.
void drawDialogue(cBackdropOverlay* overlay, const unsigned short* title, const unsigned short** texts, int count, int selected,
                   int arrow)
{
    ASSERT(selected < count);
    const unsigned short* heading = title;
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gGraphicsMan.SetTextureClamp(GM_CLAMP_EDGE);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    cFont* font = gApplication.getGame()->MenuFont;
    float line = font->MaxCharHeight + 4.0f;
    float height = count * line + 60.0f;
    int widest = 0;
    if (heading) {
        widest = font->textExtent(heading, 0, 1.2f);
        height += 35.0f;
    }
    for (int i = 0; i < count; i++) {
        int width = font->textExtent(texts[i], 0, 1.0f);
        if (widest < width) {
            widest = width;
        }
    }
    float width = widest + 90.0f;
    overlay->BoxHeight = height;
    overlay->BoxWidth = width;
    float top = 240.0f - height * 0.5f;
    float left = 320.0f - width * 0.5f;
    overlay->BoxTop = top;
    overlay->BoxLeft = left;
    drawPictureBox(overlay, left + 45.0f, top, width - 90.0f, height);
    int layer = gGraphicsMan.getDrawLayer();
    if (selected >= 0) {
        float bar = font->MaxCharHeight;
        float y = top + 30.0f + selected * line;
        float x = left + 28.0f;
        float barWidth = width - 25.0f;
        if (heading) {
            y += 30.0f;
        }
        gGraphicsMan.BoarderRenderSetTexture(-1, 1);
        gShapeRenderer.setColour(0.7f, 40.0f / 255.0f, 75.0f / 255.0f, 200.0f / 255.0f);
        gShapeRenderer.drawRect(x + 14.0f, y + -2.0f, barWidth - 25.0f, bar);
        float one = 1.0f;
        ASSERT(one == 1.0f); // compiled out; it keeps the 1.0f in a register, as retail has it
        gGraphicsMan.SetDrawLayer(layer + 1);
        gShapeRenderer.setColour(one, one, one, one);
        drawPicture(overlay, arrow, x, y + bar * 0.35, PICTURE_CENTRED, one, one);
    }
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    float y = top + 30.0f;
    width = left + width * 0.5f; // from here on the middle
    if (heading) {
        int titleWidth = font->textExtent(heading, 0, 1.2f);
        font->textShadowed(1.2f, width - titleWidth * 0.5f, y - 4.0f, heading);
        y += 30.0f;
    }
    float x = left + 45.0f;
    for (int i = 0; i < count; i++, y += line) {
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        if (i == selected) {
            gShapeRenderer.setColour(1.0f, 1.0f, 0.8235294f, 0.0f);
        }
        font->textShadowed(x, y, texts[i]);
    }
    gGraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("ui/overlayman", drawTitledList);
#ifdef SKIP_ASM
// 99.5%: the two argument loads of the arrow's drawPicture are in the other order
// Draws a titled list of lines down from y, with a bar and a picture on the one chosen (-1: none).
extern "C" void drawTitledList(cScreenOverlay* overlay, const unsigned short* title, const unsigned short** lines,
                              int count, int selected, int picture, float x, float y)
{
    ASSERT(selected < count);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gGraphicsMan.SetTextureClamp(GM_CLAMP_EDGE);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    cFont* font = gApplication.getGame()->MenuFont;
    int widest = 0;
    float line = font->MaxCharHeight + 4.0f;
    if (title) {
        widest = font->textExtent(title, 0, 1.0f);
    }
    float chosen = selected;
    for (int i = 0; i < count; i++) {
        int width = font->textExtent(lines[i], 0, 1.0f);
        if (widest < width) {
            widest = width;
        }
    }
    int layer = gGraphicsMan.getDrawLayer();
    float width = widest + 90.0f;
    if (selected >= 0) {
        float barHeight = font->MaxCharHeight;
        float barX = x + 28.0f;
        float barWidth = width - 25.0f;
        float barY = y + 30.0f + chosen * line;
        if (title) {
            barY += 30.0f;
        }
        float one = 1.0f;
        ASSERT(one == 1.0f); // compiled out; it keeps the 1.0f in a register, as retail has it
        gGraphicsMan.BoarderRenderSetTexture(-1, 1);
        gShapeRenderer.setColour(0.7f, 0.15686275f, 0.29411766f, 0.78431374f);
        gShapeRenderer.drawRect(barX + 14.0f, barY + -2.0f, barWidth, barHeight);
        gGraphicsMan.SetDrawLayer(layer + 1);
        gShapeRenderer.setColour(one, one, one, one);
        drawPicture(overlay, picture, barX, barY + barHeight * 0.35f, PICTURE_CENTRED, one, one);
    }
    float middle = x + width * 0.5f;
    float lineY = y + 30.0f;
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    if (title) {
        int titleWidth = font->textExtent(title, 0, 1.0f);
        font->textShadowed(middle - titleWidth * 0.5f, lineY, title);
        lineY += 30.0f;
    }
    float left = x + 45.0f;
    for (int j = 0; j < count; j++, lineY += line) {
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        if (j == selected) {
            gShapeRenderer.setColour(1.0f, 1.0f, 0.8235294f, 0.0f);
        }
        font->textShadowed(left, lineY, lines[j]);
    }
    gGraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("ui/overlayman", getMessageAnswer__16cBackdropOverlayi);
#ifdef SKIP_ASM
// Which of the dialogue's three answers the pad chooses (tMessageAnswer).
int cBackdropOverlay::getMessageAnswer(int pad)
{
    int pressed = getPressed(pad);
    if (RefuseText && (pressed & PAD_CIRCLE)) {
        playBackSound();
        MessageLines[0] = 0;
        return ANSWER_REFUSE;
    }
    if (CancelText && (pressed & (PAD_TRIANGLE | PAD_SELECT))) {
        playBackSound();
        MessageLines[0] = 0;
        return ANSWER_CANCEL;
    }
    if (AcceptText && (pressed & PAD_X)) {
        playConfirmSound();
        MessageLines[0] = 0;
        return ANSWER_ACCEPT;
    }
    return ANSWER_NONE;
}
#endif

INCLUDE_ASM("ui/overlayman", animateBackdrop__16cBackdropOverlay);
#ifdef SKIP_ASM
// Moves the snow flakes and the lines by one frame.
void cBackdropOverlay::animateBackdrop()
{
    tBackdropPanel* panel = Panels;
    for (int i = 0; i < 5; i++, panel++) {
        panel->TimeLeft -= 1.0f / 60.0f;
        animateBackdropPanel(this, i);
    }
    int j = 0;
    tBackdropLine* line = Lines;
    for (; j < 3; j++, line++) {
        line->X -= line->Speed * (1.0f / 60.0f);
        updateBackdropLine(j);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", animateBackdropPanel);
#ifdef SKIP_ASM
// Turns up one of the backdrop's five snow flakes and lets it go by its size; a new one is placed inside the dialogue when it has faded or
// left it (retail tests the lower edge with x).
void animateBackdropPanel(cBackdropOverlay* overlay, int index)
{
    tBackdropPanel* panel = &overlay->Panels[index];
    if (panel->TimeLeft <= 0.0f || panel->X < overlay->BoxLeft + 35.0f
        || overlay->BoxLeft + overlay->BoxWidth - 35.0f < panel->X
        || panel->Y < overlay->BoxTop + 35.0f
        || overlay->BoxTop + overlay->BoxHeight - 35.0f < panel->X) {
        float life = 2.0f - static_cast<float>(BXrand() % 100) * 0.01f;
        panel->Life = life;
        panel->TimeLeft = life;
        panel->X = overlay->BoxLeft + 35.0f
            + static_cast<float>(BXrand() % static_cast<int>(overlay->BoxWidth - 70.0f));
        panel->Y = overlay->BoxTop + 35.0f
            + static_cast<float>(BXrand() % static_cast<int>(overlay->BoxHeight - 70.0f));
    }
    float life = panel->Life;
    if (panel->TimeLeft < life * 0.5f) {
        panel->Size = panel->TimeLeft;
    } else {
        panel->Size = life - panel->TimeLeft;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateBackdropLine__16cBackdropOverlayi);
#ifdef SKIP_ASM
// Cuts a line off at the box's edges; one that has left the box starts again at the right with another speed.
void cBackdropOverlay::updateBackdropLine(int index)
{
    tBackdropLine* line = &Lines[index];
    if (line->Speed <= 0.0f || line->X + BoxWidth * 0.8f < BoxLeft || line->Y < BoxTop ||
        BoxTop + BoxHeight < line->Y) {
        line->X = BoxLeft + BoxWidth;
        unsigned int chance = BXrand() % 100u;
        line->Speed = (1.0f - chance * 0.002f) * 200.0f;
        line->Y = BoxTop + BoxHeight * (0.9f - index * 0.04f);
    }
    line->Left = line->X;
    line->Right = line->X + BoxWidth * 0.8f;
    if (line->Left < BoxLeft) {
        line->Left = BoxLeft;
    }
    if (BoxLeft + BoxWidth < line->Right) {
        line->Right = BoxLeft + BoxWidth;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __15cResultsOverlayi);
#ifdef SKIP_ASM
// Looks up the headings that the result screens share.
cResultsOverlay::cResultsOverlay()
{
    gHiScoreTitles[kRecordList_Race] = text(kHSTopTimes);
    gHiScoreTitles[kRecordList_Showoff] = text(kHSTopScores);
    gHiScoreColumnTitles[0] = text(kOvHeatQuarters);
    gHiScoreColumnTitles[1] = text(kOvHeatSemis);
    gHiScoreColumnTitles[2] = text(kOvHeatFinal);
    setRows(125.0f);
    BlinkOn = 0;
    BlinkTicks = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", setRows__15cResultsOverlayf);
#ifdef SKIP_ASM
// Lays out the rows from y down: the headings' line, then the places of 17 rows.
void cResultsOverlay::setRows(float y)
{
    float width = gApplication.getGame()->MenuFont->MaxCharHeight;
    float height = gApplication.getGame()->TitleFont->MaxCharHeight;
    gResultsHeadingY = y;
    gResultsRowPositions[0] = y + width + 4.0f;
    float step = height + 2.0f;
    for (int i = 1; i <= 16; i++) {
        gResultsRowPositions[i] = gResultsRowPositions[i - 1] + step;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", clear__15cResultsOverlay);
#ifdef SKIP_ASM
// Empties the table's headings and cells. Every column is back in the title font.
void cResultsOverlay::clear()
{
    MEM_fill(gResultsHeadings, 0, 0x400);
    MEM_fill(gResultsCells, 0, 0x4000);
    MEM_fill(gResultsColumnUsesMenuFont, 0, 0x20);
}
#endif

INCLUDE_ASM("ui/overlayman", drawResultsBackground__15cResultsOverlay);
#ifdef SKIP_ASM
// Draws what every result screen has: the course's picture, the rule under the heading, and the lines offered with a
// bar and the X button on the one chosen.
void cResultsOverlay::drawResultsBackground()
{
    drawBackdrop();
    gGraphicsMan.SetDrawLayer(5);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 0);
    drawPicture(this, gCoursePictures[gRoster.Track], 40.0f, 70.0f, PICTURE_FROM_BOTTOM, 1.0f, 1.0f);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    gGraphicsMan.BoarderRenderSetTexture(-1, 1);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    gShapeRenderer.drawRect(100.0f, 78.5f, 500.0f, 3.0f);
    drawPicture(this, PICTURE_DISC, 100.0f, 80.0f, PICTURE_CENTRED, 0.5f, 0.5f);
    cFont* font = gApplication.getGame()->MenuFont;
    gGraphicsMan.SetDrawLayer(6);
    float line = font->MaxCharHeight;
    float spacing = line + 4.0f;
    if (NumPrompts > 0 && Selected >= 0) {
        int widest = 0;
        for (int i = 0; i < NumPrompts; i++) {
            int width = font->textExtent(Prompts[i].Text, 0, 1.0f);
            if (widest < width) {
                widest = width;
            }
        }
        float left = 615.0f - widest - 20.0f;
        float top = 450.0f - spacing * (NumPrompts - Selected - 1);
        float width = 640.0f - left;
        float one = 1.0f;
        gGraphicsMan.BoarderRenderSetTexture(-1, 1);
        gShapeRenderer.setColour(0.7f, 0.15686275f, 0.29411766f, 0.78431374f);
        ASSERT(one == 1.0f); // compiled out; it keeps the 1.0f in a register, as retail has it
        gShapeRenderer.drawRect(left + 14.0f, top + -2.0f, width, line);
        gShapeRenderer.setColour(one, one, one, one);
        drawPicture(this, PICTURE_X, left, top + line * 0.35f, PICTURE_CENTRED, one, one);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawColumnDivider);
#ifdef SKIP_ASM
// The white line down the middle of the screen, between two players.
extern "C" void drawColumnDivider(cResultsOverlay* overlay)
{
    gGraphicsMan.SetDrawLayer(5);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    gGraphicsMan.BoarderRenderSetTexture(-1, 1);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gShapeRenderer.drawRect(308.5f, 80.0f, 3.0f, 400.0f);
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__15cResultsOverlay);
#ifdef SKIP_ASM
// Moves the backdrop and blinks the cursor: 36 frames on, 19 off.
void cResultsOverlay::updateOverlay()
{
    animateBackdrop();
    BlinkOn = 0;
    BlinkTicks++;
    if (BlinkTicks < 36) {
        BlinkOn = 1;
    } else if (BlinkTicks >= 55) {
        BlinkTicks = 0;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__15cResultsOverlay);
#ifdef SKIP_ASM
extern "C" void drawLessonResults(void*);
// Draws a results screen: the title, the column headings, the table and the prompts at the bottom right.
void cResultsOverlay::renderFront()
{
    ASSERT(NumRows < 17);
    ASSERT(NumPrompts < 6);
    cFont* title = gApplication.getGame()->TitleFont;
    cFont* menu = gApplication.getGame()->MenuFont;
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    menu->textf(1.2f, 110.0f, 85.0f, gResultsTitle);

    for (int i = 0; i < NumColumns; i++) {
        if (gResultsHeadings[i]) {
            float x;
            switch (gResultsColumnAlign[i]) {
            case kResultsAlignLeft:
                x = gResultsColumnPositions[i];
                break;
            case kResultsAlignCentre:
                x = (gResultsColumnPositions[i + 1] + gResultsColumnPositions[i] - menu->textExtent(gResultsHeadings[i], 0, 1.0f)) * 0.5f;
                break;
            case kResultsAlignRight:
                x = gResultsColumnPositions[i + 1] - menu->textExtent(gResultsHeadings[i], 0, 1.0f);
                break;
            default:
                ASSERT(0);
                x = gResultsColumnPositions[i];
                break;
            }
            tResultsColour colour = gResultsColumnColours[i];
            gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
            switch (colour) {
            case kResultsColourYellow:
                gShapeRenderer.setColour(1.0f, 1.0f, 0.8235294f, 0.0f);
                break;
            case kResultsColourOrange:
                gShapeRenderer.setColour(1.0f, 1.0f, 0.3f, 0.3f);
                break;
            }
            menu->textShadowed(x, gResultsHeadingY, gResultsHeadings[i]);
        }
    }

    for (int row = 0; row < NumRows; row++) {
        for (int column = 0; column < NumColumns; column++) {
            gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
            if (gResultsRowColours[row] != kResultsColourNone || gResultsColumnColours[column] != kResultsColourNone) {
                tResultsColour colour = gResultsColumnColours[column];
                if (colour < gResultsRowColours[row]) {
                    colour = gResultsRowColours[row];
                }
                switch (colour) {
                case kResultsColourYellow:
                    gShapeRenderer.setColour(1.0f, 1.0f, 0.8235294f, 0.0f);
                    break;
                case kResultsColourOrange:
                    gShapeRenderer.setColour(1.0f, 1.0f, 0.5f, 0.0f);
                    break;
                }
            }
            if (gResultsCells[column][row]) {
                cFont* font = gResultsColumnUsesMenuFont[column] ? menu : title;
                float x;
                switch (gResultsColumnAlign[column]) {
                case kResultsAlignLeft:
                    x = gResultsColumnPositions[column];
                    break;
                case kResultsAlignCentre:
                    x = (gResultsColumnPositions[column + 1] + gResultsColumnPositions[column] - font->textExtent(gResultsCells[column][row], 0, 1.0f)) * 0.5f;
                    break;
                case kResultsAlignRight:
                    x = gResultsColumnPositions[column + 1] - font->textExtent(gResultsCells[column][row], 0, 1.0f);
                    break;
                default:
                    ASSERT(0);
                    x = gResultsColumnPositions[column];
                    break;
                }
                font->textShadowed(x, gResultsRowPositions[row], gResultsCells[column][row]);
            }
        }
    }

    if (NumPrompts > 0) {
        int widest = 0;
        for (int i = 0; i < NumPrompts; i++) {
            int width = menu->textExtent(Prompts[i].Text, 0, 1.0f);
            if (widest < width) {
                widest = width;
            }
        }
        float line = menu->MaxCharHeight + 4.0f;
        float y = 450.0f;
        float x = 615.0f - widest;
        for (int i = NumPrompts - 1; i >= 0; i--) {
            gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
            if (i == Selected) {
                gShapeRenderer.setColour(1.0f, 1.0f, 0.8235294f, 0.0f);
            }
            menu->textShadowed(x, y, Prompts[i].Text);
            y -= line;
        }
    }
    void* extra = gApplication.getGame()->LessonMan;
    if (extra) {
        drawLessonResults(extra);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __17cPauseMenuOverlayi);
#ifdef SKIP_ASM
// Makes the two menus; none is open yet.
cPauseMenuOverlay::cPauseMenuOverlay()
{
    gHUDDetailTexts[HUD_DETAIL_HIGH] = text(kPauseHUDDetailHi);
    gHUDDetailTexts[HUD_DETAIL_MEDIUM] = text(kPauseHUDDetailMed);
    gHUDDetailTexts[HUD_DETAIL_LOW] = text(kPauseHUDDetailLow);
    MEM_fill(Menus, 0, sizeof(Menus));
    setupMainMenu();
    setupOptionsMenu();
    Depth = -1;
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__17cPauseMenuOverlayi);
#ifdef SKIP_ASM
// Opens the main menu and gives the options menu's lines the values of now. Volumes and brightness go from 0 to 50
// here.
void cPauseMenuOverlay::onShow(int arg)
{
    pushMenu(kPausePage_Main);
    tPauseMenu* menu = &Menus[kPausePage_Options];
    IsQuitting = true;
    for (int i = 0; i < menu->Count; i++) {
        tPauseMenuItem* item = &menu->Items[i];
        switch (item->Type) {
        case PAUSE_MASTER_VOLUME:
            item->Value = (int)(gpBXAudio->MasterVolume * 50.0f);
            break;
        case PAUSE_MUSIC_VOLUME:
            item->Value = (int)(gpBXAudio->MusicVolume * 50.0f);
            break;
        case PAUSE_SPEECH_VOLUME:
            item->Value = (int)(gpBXAudio->SpeechVolume * 50.0f);
            break;
        case PAUSE_SFX_VOLUME:
            item->Value = (int)(gpBXAudio->SFXVolume * 50.0f);
            break;
        case PAUSE_SONG:
            item->Value = gpBXAudio->CurrentSong;
            break;
        case PAUSE_BRIGHTNESS:
            item->Value = (int)(gApplication.getGame()->getBrightness() * 50.0f);
            break;
        case PAUSE_HUD_DETAIL:
            item->Value = gApplication.getGame()->getHUDDetail();
            break;
        case PAUSE_SPLIT_SCREEN:
            item->Value = gApplication.getGame()->getSplitMode();
            break;
        default:
            item->Value = 0;
            break;
        }
    }
    SaveState = SAVE_NONE;
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__17cPauseMenuOverlay);
#ifdef SKIP_ASM

// Draws the message if there is one. Otherwise the moving backdrop, and over it the whole backdrop while a save
// runs, or the menu on top with the line that says that triangle goes back.
void cPauseMenuOverlay::renderBack()
{
    tPauseMenu* menu = Stack[Depth];
    if (MessageLines[0]) {
        drawPromptMessage();
        return;
    }
    drawPanels();
    if (SaveState == SAVE_RUNNING) {
        drawBackdrop();
        return;
    }
    gGraphicsMan.SetDrawLayer(0xC);
    if (menu->DrawBack) {
        (this->*menu->DrawBack)();
    }
    const unsigned short* title = text(kPauseBack);
    cFont* font = gApplication.getGame()->MenuFont;
    float fontHeight = font->MaxCharHeight;
    float x = BoxLeft + 28.0f;
    float y = BoxTop + BoxHeight - fontHeight - 5.0f;
    gGraphicsMan.SetDrawLayer(0xE);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    drawPicture(this, PICTURE_TRIANGLE, x, y + fontHeight * 0.35f, PICTURE_CENTRED, 1.0f, 1.0f);
    font->textShadowed(BoxLeft + 45.0f, y, title);
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// The open menu's texts, or the memory card dialogue's; none under a message.
void cPauseMenuOverlay::renderFront()
{
    if (!MessageLines[0]) {
        if (SaveState == SAVE_RUNNING) {
            drawManagerState();
        } else {
            tPauseMenu* menu = Stack[Depth];
            if (menu->DrawFront) {
                (this->*menu->DrawFront)();
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// The pause screen's update: the save in progress, the dialogue's answer, or the menu on top.
void cPauseMenuOverlay::updateOverlay()
{
    animateBackdrop();
    if (SaveState == SAVE_RUNNING) {
        update();
        if (isDone()) {
            if (mSaved) {
                gGameData.applyOptions();
            }
            SaveState = SAVE_NONE;
            ManagerLoseState();
        }
        return;
    }
    if (MessageLines[0]) {
        int result = getMessageAnswer(-1);
        if (result == ANSWER_NONE) {
            return;
        }
        if (result == ANSWER_REFUSE && SaveState != SAVE_ASKED) {
            return;
        }
        if (result == ANSWER_CANCEL) {
            SaveState = SAVE_NONE;
            return;
        }
        if (result == ANSWER_ACCEPT && SaveState == result) {
            SaveState = SAVE_RUNNING;
            for (int i = 0; i < 4; i++) {
                gGameData.clearNew(i);
            }
            TitleText = kOVSaveSettings;
            ManagerGainState();
            setSaveSize(kSettingsSaveSize);
            writeSetFileType(kMCFileType_Settings);
            update();
            ManagerStart();
            return;
        }
        if (IsQuitting) {
            gGameData.applyOptions();
            gGameData.clearAllNew();
            gApplication.getGame()->IsLeaving = true;
        } else {
            for (int i = 0; i < 4; i++) {
                gGameData.clearNew(i);
            }
            gApplication.getGame()->restart();
        }
        popMenu();
        return;
    }
    tPauseMenu* menu = Stack[Depth];
    if (menu->Update) {
        (this->*menu->Update)();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", measureMenu__17cPauseMenuOverlayP10tPauseMenu);
#ifdef SKIP_ASM
// Sizes a menu for its widest label and value, and puts it in the middle of the screen.
void cPauseMenuOverlay::measureMenu(tPauseMenu* menu)
{
    cFont* font = gApplication.getGame()->MenuFont;
    float labels, values;
    values = labels = 0.0f;
    for (int i = 0; i < menu->Count; i++) {
        if (values < menu->Items[i].ValueWidth) {
            values = menu->Items[i].ValueWidth;
        }
        float width = font->textExtent(menu->Items[i].Label, 0, 1.0f);
        if (labels < width) {
            labels = width;
        }
    }
    float line = font->MaxCharHeight + 4.0f;
    menu->ValuesWidth = values;
    float width = labels + values + 90.0f;
    float height = menu->Count * line + 90.0f;
    menu->Width = width;
    menu->Height = height;
    menu->X = 320.0f - width * 0.5f;
    menu->Y = 240.0f - height * 0.5f;
}
#endif

#ifdef SKIP_ASM
struct tPauseStack { // the menus open, and their number (descriptive name)
    tPauseMenu* Items[2];
};
#endif

INCLUDE_ASM("ui/overlayman", pushMenu__17cPauseMenuOverlayi);
#ifdef SKIP_ASM
// Opens a menu over the one that is open; the first one pauses the sound.
void cPauseMenuOverlay::pushMenu(int index)
{
    ASSERT(index);
    tPauseStack* stack = reinterpret_cast<tPauseStack*>(Stack);
    if (Depth >= 0) {
        tPauseMenu* menu = stack->Items[Depth];
        if (menu->OnClose) {
            (this->*menu->OnClose)(0);
        }
    }
    Depth++;
    stack->Items[Depth] = &Menus[index];
    if (Depth == 0) {
        gpBXAudio->PauseAudio();
        gpBXAudio->PlayPauseSound();
    }
    tPauseMenu* menu = stack->Items[Depth];
    menu->Selected = 0;
    BoxTop = menu->Y;
    BoxLeft = menu->X;
    BoxWidth = menu->Width;
    BoxHeight = menu->Height;
    if (menu->OnOpen) {
        (this->*menu->OnOpen)();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", popMenu__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// Closes the top menu. After the last one the game goes on, with its sound unless it is being left.
void cPauseMenuOverlay::popMenu()
{
    ASSERT(Depth >= 0);
    tPauseMenu* menu = Stack[Depth];
    if (menu->OnClose) {
        (this->*menu->OnClose)(1);
    }
    if (--Depth < 0) {
        gApplication.getGame()->OverlayMan->hideOverlay(kOverlayPauseMenu, -1);
        if (gApplication.getGame()->IsLeaving != 1) {
            gpBXAudio->ResumeAudio();
        }
    } else {
        gpBXAudio->MUSIC_Pause();
        menu = Stack[Depth];
        BoxTop = menu->Y;
        BoxLeft = menu->X;
        BoxWidth = menu->Width;
        BoxHeight = menu->Height;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", setupMainMenu__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// Makes the main menu. A circuit has no restart.
void cPauseMenuOverlay::setupMainMenu()
{
    int mode = gRoster.Mode;
    const unsigned short* title = text(kPauseMainTitle);
    const unsigned short* resume = text(kPauseMainContinue);
    const unsigned short* restart = text(kPauseMainRestart);
    const unsigned short* options = text(kPauseMainOptions);
    const unsigned short* quit = text(kPauseMainQuit);
    tPauseMenu* menu = &Menus[kPausePage_Main];
    menu->Title = title;
    int count = 0;
    setPauseItem(menu->Items[count], PAUSE_CONTINUE, resume);
    count++;
    if (!(mode == kGameModeCircuitRace || mode == kGameModeCircuitShowoff)) {
        setPauseItem(menu->Items[count++], PAUSE_RESTART, restart);
    }
    setPauseItem(menu->Items[count++], PAUSE_OPTIONS, options);
    setPauseItem(menu->Items[count++], PAUSE_QUIT, quit);
    menu->Count = count;
    menu->Update = &cPauseMenuOverlay::updateMainMenu;
    menu->DrawBack = &cPauseMenuOverlay::drawMainMenu;
    measureMenu(menu);
    ASSERT(menu->Count < 11);
}
#endif

INCLUDE_ASM("ui/overlayman", drawMainMenu__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// Draws the first menu's lines.
void cPauseMenuOverlay::drawMainMenu()
{
    const unsigned short* texts[10];
    tPauseMenu* menu = &Menus[kPausePage_Main];
    for (int i = 0; i < menu->Count; i++) {
        texts[i] = menu->Items[i].Label;
    }
    drawDialogue(this, menu->Title, texts, menu->Count, menu->Selected, PICTURE_X);
}
#endif

INCLUDE_ASM("ui/overlayman", updateMainMenu__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// The main menu's input. To restart or quit it asks first, and offers to save what isn't saved yet.
void cPauseMenuOverlay::updateMainMenu()
{
    tPauseMenu* menu = &Menus[kPausePage_Main];
    int buttons = getPressed(-1);
    if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
        playBackSound();
        popMenu();
        return;
    } else if (buttons & PAD_UP) {
        playMoveSound();
        if (--menu->Selected < 0) {
            menu->Selected = menu->Count - 1;
        }
    } else if (buttons & PAD_DOWN) {
        playMoveSound();
        if (++menu->Selected == menu->Count) {
            menu->Selected = 0;
        }
    } else if (buttons & PAD_X) {
        playConfirmSound();
        switch (Menus[kPausePage_Main].Items[menu->Selected].Type) {
        case PAUSE_CONTINUE:
            popMenu();
            break;
        case PAUSE_RESTART:
            IsQuitting = false;
            SaveState = SAVE_NONE;
            setMessage(gAreYouSureText, 0, gYesText, 0, gNoText);
            break;
        case PAUSE_OPTIONS:
            pushMenu(kPausePage_Options);
            break;
        case PAUSE_QUIT:
            IsQuitting = true;
            if (gGameData.takeSoundOptions()) {
                SaveState = SAVE_ASKED;
                setMessage(gSaveBeforeExitText, 0, gYesText, gNoText, gCancelText);
            } else {
                SaveState = SAVE_NONE;
                setMessage(gAreYouSureText, 0, gYesText, 0, gNoText);
            }
            break;
        default:
            ASSERT(0);
        }
    }
}
#endif

#ifdef SKIP_ASM
// Descriptive name: a line of the options menu (0xC and 0x10 are its count and whether it has one).
static inline void setPauseOption(tPauseMenuItem& item, int type, const unsigned short* label, float width, int count,
                                  int counted)
{
    item.Type = type;
    item.Label = label;
    item.ValueWidth = width;
    item.Max = count;
    item.Wraps = static_cast<tBool>(counted);
    item.Value = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", setupOptionsMenu__17cPauseMenuOverlay);
#ifdef SKIP_ASM
static inline void setPauseOptionQ(tPauseMenuItem& item, int type, const unsigned short* label, float width, int count, int counted)
{
    item.Type = type;
    item.Label = label;
    item.ValueWidth = width;
    item.Max = count;
    item.Value = 0;
    item.Wraps = static_cast<tBool>(counted);
}
// Makes the options menu.
void cPauseMenuOverlay::setupOptionsMenu()
{
    tPauseMenu* menu = &Menus[kPausePage_Options];
    cFont* font = gApplication.getGame()->MenuFont;
    const unsigned short* title = text(kPauseOptTitle);
    const unsigned short* first = text(kPauseOptBrightness);
    const unsigned short* label0 = text(kPauseOptHUDDetail);
    const unsigned short* label1 = text(kPauseOptSongName);
    const unsigned short* label2 = text(kPauseOptMasterVolume);
    const unsigned short* label3 = text(kPauseOptSpeechVolume);
    const unsigned short* label4 = text(kPauseOptSFXVolume);
    const unsigned short* label5 = text(kPauseOptMusicVolume);
    menu->Title = title;
    int count = 0;
    setPauseOptionQ(menu->Items[count], PAUSE_BRIGHTNESS, first, 249.0f, 50, 0);
    count++;
    int width;
    int widest = 0;
    for (int i = 0; i < 3; i++) {
        width = font->textExtent(gHUDDetailTexts[i], 0, 1.0f);
                if (widest < width) {
            widest = width;
        }
    }
    setPauseOptionQ(menu->Items[count], PAUSE_HUD_DETAIL, label0, widest + 10.0f + 35.0f, 3, 1);
    count++;
    int songs = gpBXAudio->getNumActiveSongs();
    gpBXAudio->MUSIC_SelectSong(0);
    widest = 0;
    for (int j = 0; j < songs; j++) {
                width = font->textExtent(gpBXAudio->SongNames[gpBXAudio->CurrentSong], 0, 1.0f);
                if (widest < width) {
            widest = width;
        }
        gpBXAudio->MUSIC_NextSong();
    }
    gpBXAudio->MUSIC_SelectSong(0);
    setPauseOptionQ(menu->Items[count], PAUSE_SONG, label1, widest + 10.0f + 35.0f, songs, 1);
    count++;
    setPauseOptionQ(menu->Items[count], PAUSE_MASTER_VOLUME, label2, 249.0f, 50, 0);
    count++;
    setPauseOptionQ(menu->Items[count], PAUSE_SPEECH_VOLUME, label3, 249.0f, 50, 0);
    count++;
    setPauseOptionQ(menu->Items[count], PAUSE_SFX_VOLUME, label4, 249.0f, 50, 0);
    count++;
    setPauseOptionQ(menu->Items[count], PAUSE_MUSIC_VOLUME, label5, 249.0f, 50, 0);
    count++;
    menu->Count = count;
    menu->Update = &cPauseMenuOverlay::updateOptionsMenu;
    menu->DrawBack = &cPauseMenuOverlay::drawOptionsMenuBack;
    menu->DrawFront = &cPauseMenuOverlay::drawOptionsMenu;
    measureMenu(menu);
    ASSERT(menu->Count < 11);
}
#endif

INCLUDE_ASM("ui/overlayman", drawOptionsMenuBack__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// Draws the second menu's frame: its box, the bar and arrows of the line chosen, and the sliders.
void cPauseMenuOverlay::drawOptionsMenuBack()
{
    tPauseMenu* menu = &Menus[kPausePage_Options];
    cFont* font = gApplication.getGame()->MenuFont;
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gGraphicsMan.SetTextureClamp(GM_CLAMP_EDGE);
    gGraphicsMan.SetDrawLayer(0xC);
    drawPictureBox(this, menu->X + 45.0f, menu->Y, menu->Width - 90.0f, menu->Height);
    float height = font->MaxCharHeight;
    float line = height + 4.0f;
    float x = BoxLeft + 28.0f;
    float width = BoxWidth - menu->ValuesWidth - 35.0f;
    float y = menu->Y + 2.0f + 30.0f + 30.0f + menu->Selected * line;
    gGraphicsMan.BoarderRenderSetTexture(-1, 1);
    gShapeRenderer.setColour(0.7f, 40.0f / 255.0f, 75.0f / 255.0f, 200.0f / 255.0f);
    gShapeRenderer.drawRect(x + 14.0f, y + -2.0f - 1.0f, width, height);
    gGraphicsMan.SetDrawLayer(0xE);
    gShapeRenderer.setColour(1.0f, 1.0f, 0.8235294f, 0.0f);
    drawPicture(this, PICTURE_ARROWS, x, y + height * 0.3f, PICTURE_CENTRED, 1.0f, 0.7f);
    y = menu->Y + 30.0f + 30.0f;
    x = menu->X + menu->Width - menu->ValuesWidth + 10.0f;
    tOverlayPicture* bar = getOverlayPicture(this, PICTURE_BAR);
    float offset = (line - bar->Height * 0.55f) * 0.5f;
    for (int i = 0; i < menu->Count; i++) {
        tPauseMenuItem* item = &menu->Items[i];
        if (item->Wraps == 0) {
            float part = static_cast<float>(item->Value) / item->Max;
            float top = y + offset;
            gShapeRenderer.setColour(1.0f, 1.0f, 0.2f, 0.2f);
            float from = x + 17.0f;
            float filled = part * 170.0f;
            drawPicture(this, PICTURE_BAR, from, top, 0, filled, 0.55f);
            gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
            drawPicture(this, PICTURE_BAR, from + filled, top, 0, (1.0f - part) * 170.0f, 0.55f);
            drawPicture(this, PICTURE_BAR_END, x, top, 0, 1.0f, 0.55f);
            drawPicture(this, PICTURE_BAR_END, x + 170.0f + 17.0f + 17.0f, top, PICTURE_MIRRORED |
                        PICTURE_UPSIDE_DOWN | PICTURE_FROM_RIGHT, 1.0f, 0.55f);
        }
        y += line;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawOptionsMenu__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// Draws the pause screen's second menu: its title, then each line with its value, the chosen one highlighted.
void cPauseMenuOverlay::drawOptionsMenu()
{
    tPauseMenu* menu = &Menus[kPausePage_Options];
    cFont* font = gApplication.getGame()->MenuFont;
    gGraphicsMan.SetDrawLayer(0xE);
    float line = font->MaxCharHeight + 4.0f;
    int titleWidth = font->textExtent(menu->Title, 0, 1.0f);
    float x = menu->X + menu->Width * 0.5f - titleWidth * 0.5f;
    float y = menu->Y + 30.0f;
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    font->textShadowed(x, y, menu->Title);
    y += 30.0f;
    float valueX = menu->X + menu->Width - menu->ValuesWidth + 10.0f;
    for (int i = 0; i < menu->Count; i++) {
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        if (i == menu->Selected) {
            gShapeRenderer.setColour(1.0f, 1.0f, 0.8235294f, 0.0f);
        }
        float left = 45.0f;
        left += menu->X;
        font->textShadowed(left, y, (&menu->Items[i])->Label);
        switch ((&menu->Items[i])->Type) {
        case PAUSE_HUD_DETAIL:
            font->textShadowed(valueX, y, gHUDDetailTexts[(&menu->Items[i])->Value]);
            break;
        case PAUSE_SONG: {
                        font->textShadowed(1.0f, valueX, y,
                                gpBXAudio->SongNames[gpBXAudio->CurrentSong]);
            break;
        }
        default:
            left = 0.0f;
            break;
        }
        y += line;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOptionsMenu__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// The options menu's input: left and right change the line's value at once, select closes both menus.
void cPauseMenuOverlay::updateOptionsMenu()
{
    tPauseMenu* page = &Menus[kPausePage_Options];
    int pressed = getPressed(-1);
    int held = getPressedRepeat(-1);
    if (pressed & PAD_TRIANGLE) {
        playBackSound();
        popMenu();
        return;
    }
    ASSERT(this);
    if (pressed & PAD_SELECT) {
        playBackSound();
        while (Depth >= 0) {
            popMenu();
        }
    } else if (held & (PAD_RIGHT | PAD_LEFT)) {
        tPauseMenuItem* item = &page->Items[page->Selected];
        if (item->Wraps) {
            if (held & PAD_RIGHT) {
                if (item->Value < item->Max - 1) {
                    item->Value++;
                } else {
                    item->Value = 0;
                }
            } else if (item->Value > 0) {
                item->Value--;
            } else {
                item->Value = item->Max - 1;
            }
        } else if (held & PAD_RIGHT) {
            if (item->Value < item->Max) {
                item->Value++;
            }
        } else if (item->Value > 0) {
            item->Value--;
        }
        switch (item->Type) {
        case PAUSE_MASTER_VOLUME: {
            if (held & PAD_RIGHT) {
                gpBXAudio->IncMasterVolume();
            } else {
                gpBXAudio->DecMasterVolume();
            }
            int value = static_cast<int>(gpBXAudio->MasterVolume * 50.0f);
            if (item->Value != value) {
                gpBXAudio->PlayVolumeTick(kVolume_Master);
            }
            item->Value = value;
            return;
        }
        case PAUSE_MUSIC_VOLUME: {
            if (held & PAD_RIGHT) {
                gpBXAudio->IncMusicVolume();
            } else {
                gpBXAudio->DecMusicVolume();
            }
            int value = static_cast<int>(gpBXAudio->MusicVolume * 50.0f);
            if (item->Value != value) {
                gpBXAudio->PlayVolumeTick(kVolume_Music);
            }
            item->Value = value;
            return;
        }
        case PAUSE_SPEECH_VOLUME: {
            if (held & PAD_RIGHT) {
                gpBXAudio->IncSpeechVolume();
            } else {
                gpBXAudio->DecSpeechVolume();
            }
            int value = static_cast<int>(gpBXAudio->SpeechVolume * 50.0f);
            if (item->Value != value) {
                gpBXAudio->PlayVolumeTick(kVolume_Speech);
            }
            item->Value = value;
            return;
        }
        case PAUSE_SFX_VOLUME: {
            if (held & PAD_RIGHT) {
                gpBXAudio->IncSFXVolume();
            } else {
                gpBXAudio->DecSFXVolume();
            }
            int value = static_cast<int>(gpBXAudio->SFXVolume * 50.0f);
            if (item->Value != value) {
                gpBXAudio->PlayVolumeTick(kVolume_SFX);
            }
            item->Value = value;
            return;
        }
        case PAUSE_SONG:
            if (held & PAD_RIGHT) {
                gpBXAudio->MUSIC_NextSong();
            } else {
                gpBXAudio->MUSIC_PrevSong();
            }
            gpBXAudio->StartMusic();
            ASSERT(this);
            return;
        case PAUSE_BRIGHTNESS:
            gApplication.getGame()->setBrightness(item->Value / 50.0f);
            break;
        case PAUSE_HUD_DETAIL:
            gApplication.getGame()->setHUDDetail(item->Value);
            break;
        case PAUSE_SPLIT_SCREEN:
            gApplication.getGame()->setSplitMode(item->Value != 0);
            break;
        }
        playConfirmSound();
    } else if (pressed & PAD_UP) {
        playMoveSound();
        if (--page->Selected < 0) {
            page->Selected = page->Count - 1;
        }
    } else if (pressed & PAD_DOWN) {
        playMoveSound();
        if (++page->Selected == page->Count) {
            page->Selected = 0;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__17cCountdownOverlayi);
#ifdef SKIP_ASM
// Shows the first number. The race's timer runs from -300 to 0 by 2 a frame, so that each of the five numbers stays
// for half a second.
void cCountdownOverlay::onShow(int arg)
{
    GoFrames = 90;
    float time = gApplication.getGame()->AI->EventTimer * (1.0f / 60.0f);
    int count = -static_cast<int>(time);
    Number = count + 1;
    Progress = 1.0f - time - count;
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__17cCountdownOverlay);
#ifdef SKIP_ASM
// Follows the countdown, then keeps GO! up for a second and a half and goes.
void cCountdownOverlay::updateOverlay()
{
    if (!gApplication.getGame()->OverlayMan->isGamePaused()) {
        cAI* ai = gApplication.getGame()->AI;
        if (ai->CurrentAIState == AIS_Countdown) {
            float time = ai->EventTimer * (1.0f / 60.0f);
            int count = -static_cast<int>(time);
            Number = count + 1;
            Progress = 1.0f - time - count;
        } else if (--GoFrames < 0) {
            gApplication.getGame()->OverlayMan->hideOverlay(kOverlayCountdown, -1);
        } else {
            float left = GoFrames / 90.0f;
            Number = 0;
            Progress = 1.0f - left;
        }
    }
    ASSERT(this); // inferred: it keeps the call above from becoming a jump
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__17cCountdownOverlay);
#ifdef SKIP_ASM
// The number, which shrinks from twice its size to its size, or GO!, which grows and fades out in its second half.
void cCountdownOverlay::renderBack()
{
    if (!gApplication.getGame()->OverlayMan->isGamePaused()) {
        int done;
        ASSERT((unsigned int)Number < 10);
        gGraphicsMan.SetDrawLayer(9);
        if (Number == 0) {
            float alpha = 1.0f;
            if (Progress > 0.5f) {
                alpha = 2.0f - (Progress + Progress);
            }
            gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
            drawPicture(this, PICTURE_GO, 320.0f, 240.0f, PICTURE_CENTRED, Progress * 1.8f, Progress * 1.8f);
            ASSERT(this);
        } else {
            gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
            drawNumber(this, 1, Number, PICTURE_CENTRED, 320.0f, 240.0f, Progress, Progress, 0.0f);
            // Retail calls rather than tail-jumps: a dead local is assigned after the call.
            done = 1;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__20cPopAsyncLoadOverlay);
#ifdef SKIP_ASM
void cPopAsyncLoadOverlay::updateOverlay()
{
    Frames++;
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__20cPopAsyncLoadOverlay);
#ifdef SKIP_ASM
// A turning snow flake with a shadow, at the bottom right.
void cPopAsyncLoadOverlay::renderBack()
{
    float time = Frames * (1.0f / 120.0f);
    gGraphicsMan.SetDrawLayer(0x13);
    float size = fSin(time * EA::Math::kPi) * 0.5f;
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    drawPicture(this, PICTURE_LOADING, 542.0f, 452.0f, PICTURE_CENTRED, size, 0.5f);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    drawPicture(this, PICTURE_LOADING, 540.0f, 450.0f, PICTURE_CENTRED, size, 0.5f);
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__20cPopAsyncLoadOverlay);
#ifdef SKIP_ASM
void cPopAsyncLoadOverlay::renderFront()
{
    cFont* font = gApplication.getGame()->MenuFont;
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    font->textShadowed(560.0f, 440.0f, "Loading...");
}
#endif

INCLUDE_ASM("ui/overlayman", addPopLines__17cPopFinishOverlayPC8tPopLinei);
#ifdef SKIP_ASM
// Adds a list of pictures to a view's finishing message, over the old end mark.
void cPopFinishOverlay::addPopLines(const tPopLine* line, int view)
{
    ASSERT(line);
    int count = NumLines[view];
    tPopLine* lines = gPopLines[view];
    if (count > 0) {
        count--;
    }
    while (line->Type != PICTURE_LIST_END) {
        ASSERT(count < 5);
        lines[count].Type = line->Type;
        lines[count].OffsetY = line->OffsetY;
        lines[count].ScaleX = line->ScaleX * ScaleX;
        lines[count].ScaleY = line->ScaleY * ScaleY;
        count++;
        line++;
    }
    lines[count].Type = line->Type;
    count++;
    NumLines[view] = count;
}
#endif

INCLUDE_ASM("ui/overlayman", addPopLine__17cPopFinishOverlayPC8tPopLinei);
#ifdef SKIP_ASM
// Adds one picture and an end mark.
void cPopFinishOverlay::addPopLine(const tPopLine* line, int view)
{
    int count = NumLines[view];
    int* counts = NumLines;
    ASSERT(count < 5);
    tPopLine* lines = gPopLines[view];
    if (count > 0) {
        count--;
    }
    lines[count].Type = line->Type;
    lines[count].OffsetY = line->OffsetY;
    lines[count].ScaleX = line->ScaleX * ScaleX;
    lines[count].ScaleY = line->ScaleY * ScaleY;
    count++;
    lines[count].Type = PICTURE_LIST_END;
    count++;
    counts[view] = count;
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__17cPopFinishOverlayi);
#ifdef SKIP_ASM
// Starts a view's message, eight frames from now.
void cPopFinishOverlay::onShow(int arg)
{
    if (arg < 0) {
        arg = 0;
    }
    int view = arg;
    ASSERT(view < 2);
    Delay[view] = 8;
    IsWaiting[view] = kTrue;
    X = 320.0f;
    Y = 240.0f;
    ScaleX = 1.8f;
    ScaleY = 1.8f;
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__17cPopFinishOverlay);
#ifdef SKIP_ASM
extern const tPopLine kMedalPopLines[3]; // the medals' lines
extern const tPopLine kPlaceWordPopLines[3];
extern const tPopLine* kPlacePopLines[];
int getShowoffMedal(int score, int track);
int getRaceMedal(int place);
void cPopFinishOverlay::updateOverlay()
{
    if (gApplication.getGame()->OverlayMan->isGamePaused()) {
        return;
    }
    for (int i = 0; i < 2; i++) {
        if (IsWaiting[i] && --Delay[i] == 0) {
            IsWaiting[i] = kFalse;
            ShowsLines[i] = kFalse;
            NumLines[i] = 0;
            gViewPopText[i][0] = 0;
            switch (gGameData.Roster.Mode) {
            case kGameModePracticeShowoff:
            case kGameModeCircuitShowoff: {
                cBoarder* rider = gApplication.getGame()->getView(i)->Boarder;
                tRiderResult& stats = rider->getRaceStats();
                int score = stats.Score;
                if (!(static_cast<float>(rider->FinishTime) <= 0.0f)) {
                    USTR_asciisprintf(gViewPopText[i], "%d", score);
                    tRaceRoster* roster = gGameData.getRoster();
                    if (roster->NumPlayers < 2) {
                        score = getShowoffMedal(score, roster->Track);
                        if (score != kMedalNone) {
                            ShowsLines[i] = kTrue;
                            addPopLine(&kMedalPopLines[score], i);
                            addPopLines(kPlacePopLines[score], i);
                            addPopLines(kPlaceWordPopLines, i);
                        }
                    }
                }
                break;
            }
            case kGameModePracticeRace:
            case kGameModeDemo: {
                cBoarder* rider = gApplication.getGame()->getView(i)->Boarder;
                ShowsLines[i] = kTrue;
                addPopLines(kPlacePopLines[rider->RaceRanking], i);
                addPopLines(kPlaceWordPopLines, i);
                formatTime(rider->estimateFinishTime(), gViewPopText[i]);
                break;
            }
            case kGameModeCircuitRace: {
                ShowsLines[i] = kTrue;
                cBoarder* rider = gApplication.getGame()->getView(i)->Boarder;
                int place = rider->RaceRanking;
                int round = getCircuitRound(&gGameData);
                if (round == kRoundFinal) {
                    int medal = getRaceMedal(place);
                    if (medal != round) { // the round is 3 here, and so is kMedalNone
                        addPopLine(&kMedalPopLines[medal], i);
                    }
                }
                addPopLines(kPlacePopLines[place], i);
                addPopLines(kPlaceWordPopLines, i);
                formatTime(rider->estimateFinishTime(), gViewPopText[i]);
                break;
            }
            }
        }
    }
}

#endif

INCLUDE_ASM("ui/overlayman", renderBack__17cPopFinishOverlay);
#ifdef SKIP_ASM
// A view's message, not over the pause menu or the replay: its pictures if it has any, otherwise whether the rider
// finished.
void cPopFinishOverlay::renderBack()
{
    if (gApplication.getGame()->OverlayMan->isGamePaused()) {
        return;
    }
    cReplayOverlay* replay = gApplication.getGame()->OverlayMan->getReplayOverlay();
    if (replay->Flags) {
        return;
    }
    int view = gApplication.getGame()->CurrentView;
    if (Delay[view] > 0) {
        return;
    }
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.0f);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gGraphicsMan.SetDrawLayer(0xD);
    if (ShowsLines[view]) {
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        drawPopLines(this, gPopLines[view], PICTURE_CENTRED, X, Y);
    } else {
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        cGame* game = gApplication.getGame();
        cBoarder* rider = game->getCurrentView()->Boarder;
        if (rider->FinishTime <= 0) {
            drawPicture(this, PICTURE_NOT_FINISHED, X, Y, PICTURE_CENTRED, ScaleX, ScaleY);
        } else {
            drawPicture(this, PICTURE_FINISHED, X, Y, PICTURE_CENTRED, ScaleX, ScaleY);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__17cPopFinishOverlay);
#ifdef SKIP_ASM
// The text above a view's message.
void cPopFinishOverlay::renderFront()
{
    int view = gApplication.getGame()->CurrentView;
    if (Delay[view] <= 0) {
        unsigned short* text = gViewPopText[view];
        if (text[0]) {
            float y = Y + ScaleY * -40.0f;
            cFont* font = gApplication.getGame()->TitleFont;
            int width = font->textExtent(text, 0, ScaleY);
            gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 0.0f);
            font->textShadowed(ScaleY, X - width / 2, y, text);
        }
    }
    ASSERT(this); // inferred: it keeps the call above from becoming a jump
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__17cBlackFadeOverlay);
#ifdef SKIP_ASM
// Outside a replay, and in one only for the rider the camera follows.
void cBlackFadeOverlay::renderBack()
{
    cGame* game = gApplication.getGame();
    cBoarder* rider = (*(game->Views + game->CurrentView)).Boarder;
    if (rider->FadeAlpha > 0.0f) {
        if (!gApplication.getGame()->Replay || !gApplication.getGame()->Replay->isPlayback() ||
            gApplication.getGame()->Replay->isCameraTarget(rider)) {
            gGraphicsMan.SetDrawLayer(9);
            gGraphicsMan.BoarderRenderSetTexture(-1, 1);
            gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
            gShapeRenderer.setColour(rider->FadeAlpha, 1.0f, 1.0f, 1.0f);
            gGraphicsMan.SetDepthMask(0);
            gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
            gGraphicsMan.SetDepthMask(1);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __19cRaceResultsOverlayi);
#ifdef SKIP_ASM
// Looks up the titles of the race's rounds.
cRaceResultsOverlay::cRaceResultsOverlay()
{
    gRaceResultsTitles[0] = text(kOvTimeTrialResults);
    gRaceResultsTitles[1] = text(kOvQuarterFinalResults);
    gRaceResultsTitles[2] = text(kOvSemiFinalResults);
    gRaceResultsTitles[3] = text(kOvFinalResults);
    for (int i = 0; i < 4; i++) {
        MEM_fill(gResultsRiders[i].TrickName, 0, 0x6E);
        gResultsRiders[i].Index = i;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__19cRaceResultsOverlayi);
#ifdef SKIP_ASM
// Empties the table and fills it for the race's mode.
void cRaceResultsOverlay::onShow(int arg)
{
    cResultsOverlay::clear();
    MEM_fill(Message, 0, 0xA0);
    NumWinners = 0;
    int i;
    for (i = 0; i < 4; i++) {
        MEM_fill(gResultsRiders[i].TrickName, 0, 0x6E);
        Winners[i] = -1;
        gResultsRiders[i].Column = 0;
    }
    Selected = 0;
    NumPrompts = 0;
    SavedNumPrompts = 0;
    HasOpenedUntracked = gGameData.hasOpenedUntracked();
    Medal = kMedalNone;
    MessageY = 224.0f;
    ShowsBestTricks = 0;
    ShowsRaceMedal = 0;
    MedalX = 320.0f;
    MessageX = 320.0f;
    for (i = 0; i < 16; i++) {
        gResultsRowColours[i] = kResultsColourNone;
    }
    for (i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
    }
    switch (gGameData.getRoster()->Mode) {
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
    case kGameModeDemo:
        setupRaceStandings();
        break;
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        setupShowoffResults();
        break;
    case kGameModePracticeKnockdown:
        setupKnockdownResults();
        break;
    case kGameModePracticeFreeride:
        setupFreerideResults();
        break;
    case kGameModeLesson:
        setupLessonResults();
        break;
    }
    SavedNumPrompts = NumPrompts;
    SaveState = SAVE_NONE;
    gpBXAudio->SayResultsScreen();
}
#endif

INCLUDE_ASM("ui/overlayman", setupRaceStandings__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// Sets up a race's final standings: the headings, the prompts for the game's mode and a line per rider.
void cRaceResultsOverlay::setupRaceStandings()
{
    tRaceRoster* roster = gGameData.getRoster();
    tRaceResults* results = gGameData.getResults();

    setRows(125.0f);
    setColumnX(0, 110.0f);
    setColumnWidth(0, 70.0f);
    setColumnWidth(1, 180.0f);
    setColumnWidth(2, 120.0f);
    setColumnWidth(3, 90.0f);
    setColumnAlign(0, kResultsAlignLeft);
    setColumnAlign(1, kResultsAlignCentre);
    setColumnAlign(2, kResultsAlignCentre);
    setColumnAlign(3, kResultsAlignRight);
    copyText(gResultsHeadings[0], text(kOvTitleRank));
    copyText(gResultsHeadings[1], text(kOvTitleName));
    copyText(gResultsHeadings[2], text(kOvTitleWith));
    copyText(gResultsHeadings[3], text(kOvTitleTime));
    cResultsOverlay::NumColumns = 4;
    cResultsOverlay::NumRows = roster->NumPlayers;
    MessageY = 345.0f;
    MessageX = 320.0f;

    int mode = roster->Mode;
    if (mode == kGameModePracticeRace || mode == kGameModeDemo) {
        ADD_PROMPT(RESULTS_RESTART, text(kOvOptionRestart));
        ADD_PROMPT(RESULTS_REPLAY, text(kOvOptionReplay));
        ADD_PROMPT(RESULTS_HI_SCORES, text(kOvOptionViewHiScores));
        ADD_PROMPT(RESULTS_QUIT, text(kOvOptionQuit));
        copyText(gResultsTitle, text(kOvSingleEventResults));
    } else {
        int round = getCircuitRound(&gGameData);
        ASSERT(round >= 0);
        copyText(gResultsTitle, gRaceResultsTitles[round]);
        if (HasOpenedUntracked || round == kRoundFinal) {
            ADD_PROMPT(RESULTS_CONTINUE, text(kOvOptionContinue));
            if (round == kRoundFinal) {
                ADD_PROMPT(RESULTS_RESTART_ROUND, text(kOvOptionRestart));
            }
            ADD_PROMPT(RESULTS_REPLAY, text(kOvOptionReplay));
            ADD_PROMPT(RESULTS_HI_SCORES, text(kOvOptionViewHiScores));
            setRowHeight(0, 40.0f);
            setRowHeight(1, 40.0f);
            setRowHeight(2, 40.0f);
            ShowsRaceMedal = 1;
            setRowHeight(3, 20.0f);
            setRowHeight(4, 20.0f);
            setRowHeight(5, 20.0f);
        } else {
            // Whether none of the better half is a player.
            int beaten = 1;
            for (int i = 0; i < roster->NumPlayers / 2; i++) {
                if (roster->Players[results->Places[i]].Rider >= 0) {
                    beaten = 0;
                    break;
                }
            }
            const unsigned short* better;
            if (round == kRoundQuarterFinal) {
                better = text(kOvRaceQualifiedSemi); ASSERT(better);
            } else {
                better = text(kOvRaceQualifiedFinal);
            }
            const unsigned short* worse = text(kOvRaceEliminated);
            unsigned short* message = Message;
            ASSERT(textLength(better) < 0x50);
            ASSERT(textLength(worse) < 0x50);
            if (beaten) {
                ADD_PROMPT(RESULTS_RESTART_ROUND, text(kOvOptionRestart));
                copyText(message, worse);
            } else {
                ADD_PROMPT(RESULTS_CONTINUE, text(kOvOptionContinue));
                copyText(message, better);
            }
            ADD_PROMPT(RESULTS_REPLAY, text(kOvOptionReplay));
            ADD_PROMPT(RESULTS_HI_SCORES, text(kOvOptionViewHiScores));
            ADD_PROMPT(RESULTS_QUIT, text(kOvOptionQuit));
        }
    }

    for (int i = 0; i < roster->NumPlayers; i++) {
        int rider = results->Places[i];
        USTR_asciisprintf(gResultsCells[0][i], "%d", i + 1);
        widenText(gResultsCells[1][i], roster->Players[rider].Name);
        widenText(gResultsCells[2][i],
                      (gRiderRecords + roster->Players[rider].RiderRecord)->Name);
        formatTime(results->Times[rider], gResultsCells[3][i]);
        int player = roster->Players[rider].Rider;
        gResultsRowColours[i] = player == -1 ? kResultsColourNone : kResultsColourYellow;
        if (ShowsRaceMedal && player >= 0) {
            Medal = static_cast<tMedal>(getRaceMedal(i));
            setupMedalMessage();
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", setupKnockdownResults__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// Sets the result screen up: the columns, the lines offered, the headings and each rider's cells.
void cRaceResultsOverlay::setupKnockdownResults()
{
    tRaceRoster* roster = gGameData.getRoster();
    setRows(125.0f);
    setColumnX(0, 110.0f);
    setColumnAlign(1, kResultsAlignCentre);
    setColumnWidth(0, 70.0f);
    setColumnWidth(1, 180.0f);
    setColumnAlign(2, kResultsAlignCentre);
    setColumnWidth(2, 90.0f);
    setColumnAlign(0, kResultsAlignLeft);
    setColumnWidth(3, 90.0f);
    setColumnAlign(3, kResultsAlignRight);
    ADD_PROMPT(RESULTS_RESTART, text(kOvOptionRestart));
    ADD_PROMPT(RESULTS_REPLAY, text(kOvOptionReplay));
    ADD_PROMPT(RESULTS_QUIT, text(kOvOptionQuit));
    copyText(gResultsTitle, text(kOvKnockdownResults));
    copyText(gResultsHeadings[0], text(kOvTitleRank));
    copyText(gResultsHeadings[1], text(kOvTitleName));
    copyText(gResultsHeadings[2], text(kOvTitleHits));
    copyText(gResultsHeadings[3], text(kOvTitleFalls));
    cResultsOverlay::NumColumns = 4;
    cResultsOverlay::NumRows = roster->NumPlayers;
    tRaceResults* results = gGameData.getResults();
    for (int i = 0; i < roster->NumPlayers; i++) {
        int place = results->Places[i];
        const tRiderResult* result = &results->Records[place];
        USTR_asciisprintf(gResultsCells[0][i], "%d", i + 1);
        widenText(gResultsCells[1][i], roster->Players[place].Name);
        USTR_asciisprintf(gResultsCells[2][i], "%d", result->Hits);
        USTR_asciisprintf(gResultsCells[3][i], "%d", result->Falls);
        signed char pad = roster->Players[place].Rider;
        gResultsRowColours[i] = pad != -1 ? kResultsColourYellow : kResultsColourNone;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", addShowoffStats__19cRaceResultsOverlayP13tResultsRideri);
#ifdef SKIP_ASM
// Writes a rider's statistics into two columns of the table, from the row given; gives the next free row. The first
// heading says whether the rider is among those of gNewRecords.
int cRaceResultsOverlay::addShowoffStats(tResultsRider* record, int row)
{
    int first = row;
    int column = record->Column;
    cGameData* table = &gGameData;
    const tRiderResult* stats = &table->getResults()->Records[record->Index];
    bool found = false;
    const tNewRecord* records = gNewRecords;
    for (int i = 0; records[i].Index >= 0; i++) {
        if (records[i].Index == record->Index) {
            found = true;
            break;
        }
    }
    if (!found) {
        copyText(gResultsCells[column][row], text(kResultsStylePoints));
    } else {
        copyText(gResultsCells[column][row], text(kOvNewRecord));
    }
    row++;
    widenText(gResultsCells[column][row], "");
    row++;
    copyText(gResultsCells[column][row], text(kResult180s));
    row++;
    copyText(gResultsCells[column][row], text(kResultFlips));
    row++;
    copyText(gResultsCells[column][row], text(kResultGrabs));
    row++;
    copyText(gResultsCells[column][row], text(kResultRails));
    row++;
    copyText(gResultsCells[column][row], text(kResultBiggestAir));
    row = first;
    column += 2;
    USTR_asciisprintf(gResultsCells[column][row], "%d", stats->Score);
    row++;
    widenText(gResultsCells[column][row], "");
    row++;
    USTR_asciisprintf(gResultsCells[column][row], "%d", stats->SpinDegrees / 180);
    row++;
    USTR_asciisprintf(gResultsCells[column][row], "%d", stats->FlipDegrees / 360);
    row++;
    USTR_asciisprintf(gResultsCells[column][row], "%d", stats->NumGrabs);
    row++;
    USTR_asciisprintf(gResultsCells[column][row], "%d", stats->NumRails);
    row++;
    formatTime(EA::Math::floatToInt(stats->LongestAir * 100.0f), gResultsCells[column][row]);
    return row + 1;
}
#endif

INCLUDE_ASM("ui/overlayman", setupShowoffResults__19cRaceResultsOverlay);
#ifdef SKIP_ASM
struct tTrickName;
extern "C" void gGenTrickName(char* text, const tTrickName* trick);
// Sets up a showoff's results: the prompts, a column of statistics for each rider, the winners and the medal.
void cRaceResultsOverlay::setupShowoffResults()
{
    int i;
    tRaceRoster* roster = gGameData.getRoster();
    tRaceResults* results = gGameData.getResults();

    MessageY = 400.0f;
    MessageX = 325.0f;
    ShowsBestTricks = 1;
    for (i = 0; i < 16; i++) {
        gResultsRowColours[i] = kResultsColourNone;
    }
    for (i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
    }

    if (HasOpenedUntracked) {
        ADD_PROMPT(RESULTS_CONTINUE, text(kOvOptionContinue));
        ADD_PROMPT(RESULTS_REPLAY, text(kOvOptionReplay));
        ADD_PROMPT(RESULTS_HI_SCORES, text(kOvOptionViewHiScores));
    } else if (roster->Mode == kGameModePracticeShowoff) {
        ADD_PROMPT(RESULTS_RESTART, text(kOvOptionRestart));
        ADD_PROMPT(RESULTS_REPLAY, text(kOvOptionReplay));
        ADD_PROMPT(RESULTS_HI_SCORES, text(kOvOptionViewHiScores));
        ADD_PROMPT(RESULTS_QUIT, text(kOvOptionQuit));
    } else {
        ADD_PROMPT(RESULTS_CONTINUE, text(kOvOptionContinue));
        ADD_PROMPT(RESULTS_RESTART, text(kOvOptionRestart));
        ADD_PROMPT(RESULTS_REPLAY, text(kOvOptionReplay));
        ADD_PROMPT(RESULTS_HI_SCORES, text(kOvOptionViewHiScores));
    }

    for (i = 0; i < roster->NumPlayers; i++) {
        gGenTrickName(gResultsRiders[i].TrickName,
                      reinterpret_cast<const tTrickName*>(results->Records[i].TrickName));
    }
    cResultsOverlay::NumColumns = roster->NumPlayers * 4;
    copyText(gResultsTitle, text(kOvShowoffResults));

    if (roster->NumPlayers == 1) {
        Medal = static_cast<tMedal>(getShowoffMedal(results->Records[0].Score,
                                          roster->Track));
        if (roster->Mode == kGameModeCircuitShowoff) {
            setupMedalMessage();
        }
        setRows(95.0f);
        setColumnX(0, 160.0f);
        widenText(gResultsCells[2][0], roster->Players[0].Name);
        ASSERT(this);
    } else {
        setRows(130.0f);
        setColumnX(0, 60.0f);
        widenText(gResultsCells[0][0], roster->Players[0].Name);
        widenText(gResultsCells[7][0], roster->Players[1].Name);

        // The riders with the best score are highlighted, unless they all have it.
        int best = -1;
        for (i = 0; i < roster->NumPlayers; i++) {
            const int* score = &results->Records[i].Score;
            if (best < *score) {
                Winners[0] = i;
                NumWinners = 1;
                best = *score;
            } else if (*score == best) {
                Winners[NumWinners] = i;
                NumWinners++;
            }
        }
        ASSERT(NumWinners);
        if (NumWinners != roster->NumPlayers) {
            for (i = 0; i < NumWinners; i++) {
                switch (Winners[i]) {
                case 0:
                    gResultsColumnColours[3] = kResultsColourYellow;
                    break;
                case 1:
                    gResultsColumnColours[6] = kResultsColourYellow;
                    break;
                }
            }
        } else {
            NumWinners = 0;
        }
    }

    gResultsRiders[1].Column = 4;
    gResultsRowColours[0] = kResultsColourYellow;
    gResultsRowColours[2] = kResultsColourOrange;
    gResultsRiders[0].Column = 1;
    cResultsOverlay::NumRows = 2;
    for (i = 0; i < roster->NumPlayers; i++) {
        int rows = addShowoffStats(&gResultsRiders[i], 2);
        if (cResultsOverlay::NumRows < rows) {
            cResultsOverlay::NumRows = rows;
        }
    }

    setColumnWidth(0, 10.0f);
    setColumnWidth(1, 160.0f);
    setColumnWidth(2, 10.0f);
    setColumnWidth(3, 90.0f);
    setColumnWidth(4, 160.0f);
    setColumnWidth(5, 10.0f);
    setColumnWidth(6, 90.0f);
    setColumnWidth(7, 10.0f);
    setColumnAlign(0, kResultsAlignLeft);
    setColumnAlign(1, kResultsAlignRight);
    setColumnAlign(2, kResultsAlignCentre);
    setColumnAlign(3, kResultsAlignLeft);
    setColumnAlign(4, kResultsAlignRight);
    setColumnAlign(5, kResultsAlignCentre);
    setColumnAlign(6, kResultsAlignLeft);
    setColumnAlign(7, kResultsAlignRight);
    gResultsColumnUsesMenuFont[1] = kTrue;
    gResultsColumnUsesMenuFont[3] = kTrue;
    gResultsColumnUsesMenuFont[4] = kTrue;
    gResultsColumnUsesMenuFont[6] = kTrue;

    if (Medal != kMedalNone) {
        int width = gApplication.getGame()->MenuFont->textExtent(gResultsCells[2][0], 0, 1.0f);
        MedalX = (gResultsColumnPositions[3] + gResultsColumnPositions[2]) * 0.5f - width / 2 - 5.0f;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", addFreerideStats__19cRaceResultsOverlayP13tResultsRideri);
#ifdef SKIP_ASM
// Writes a rider's result as eleven lines, labels in one column and values in the next, and returns the line after.
int cRaceResultsOverlay::addFreerideStats(tResultsRider* rider, int row)
{
    const tRiderResult* result = &gGameData.getResults()->Records[rider->Index];
    int column = rider->Column;
    int line = row;

    copyText(gResultsCells[column][line], text(kResultsStylePoints));
    line++;
    copyText(gResultsCells[column][line], text(kResultAvgSpeed));
    line++;
    copyText(gResultsCells[column][line], text(kResultTricksLanded));
    line++;
    copyText(gResultsCells[column][line], text(kResultWipeouts));
    line++;
    copyText(gResultsCells[column][line], text(kResultResets));
    line++;
    copyText(gResultsCells[column][line], text(kResultBiggestAir));
    line++;
    copyText(gResultsCells[column][line], text(kResultAirTime));
    line++;
    copyText(gResultsCells[column][line], text(kResultGrabTime));
    line++;
    copyText(gResultsCells[column][line], text(kResultRailTime));
    line++;
    widenText(gResultsCells[column][line], "");
    line++;
    copyText(gResultsCells[column][line], text(kResultTotalTime));
    line++;
    line = row;
    column++;
    USTR_asciisprintf(gResultsCells[column][line], "%d", result->Score);
    line++;
    USTR_asciisprintf(gResultsCells[column][line], "%d km/h",
                  static_cast<int>(result->SpeedSum /
                                   result->SpeedCount));
    line++;
    USTR_asciisprintf(gResultsCells[column][line], "%d", result->TricksLanded);
    line++;
    USTR_asciisprintf(gResultsCells[column][line], "%d", result->Wipeouts);
    line++;
    USTR_asciisprintf(gResultsCells[column][line], "%d", result->Resets);
    line++;
    formatTime(EA::Math::floatToInt(result->LongestAir * 100.0f),
                  gResultsCells[column][line]);
    line++;
    formatTime(EA::Math::floatToInt(result->AirTime * 100.0f),
                  gResultsCells[column][line]);
    line++;
    formatTime(EA::Math::floatToInt(result->GrabTime * 100.0f),
                  gResultsCells[column][line]);
    line++;
    formatTime(EA::Math::floatToInt(result->RailTime * 100.0f),
                  gResultsCells[column][line]);
    line++;
    widenText(gResultsCells[column][line], "");
    line++;
    formatTime(gGameData.getResults()->Times[rider->Index], gResultsCells[column][line]);
    line++;
    return line;
}
#endif

INCLUDE_ASM("ui/overlayman", setupFreerideResults__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// Sets the results up: the lines offered, the riders' columns and the table's places.
void cRaceResultsOverlay::setupFreerideResults()
{
    tRaceRoster* roster = gGameData.getRoster();
    int i;
    for (i = 0; i < cResultsOverlay::NumRows; i++) {
        gResultsRowColours[i] = kResultsColourNone;
    }
    for (i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
    }
    ADD_PROMPT(RESULTS_RESTART, text(kOvOptionRestart));
    ADD_PROMPT(RESULTS_REPLAY, text(kOvOptionReplay));
    ADD_PROMPT(RESULTS_QUIT, text(kOvOptionQuit));
    copyText(gResultsTitle, text(kOvFreerideResults));
    setRows(87.0f);
    if (roster->NumPlayers == 1) {
        setColumnX(0, 180.0f);
        cResultsOverlay::NumColumns = 3;
        widenText(gResultsCells[0][0], roster->Players[0].Name);
    } else {
        setColumnX(0, 40.0f);
        cResultsOverlay::NumColumns = 7;
        widenText(gResultsCells[0][0], roster->Players[0].Name);
        widenText(gResultsCells[4][0], roster->Players[1].Name);
    }
    gResultsRiders[0].Column = 1;
    gResultsRiders[1].Column = 5;
    cResultsOverlay::NumRows = 2;
    for (i = 0; i < roster->NumPlayers; i++) {
        int rows = addFreerideStats(&gResultsRiders[i], 2);
        if (cResultsOverlay::NumRows < rows) {
            cResultsOverlay::NumRows = rows;
        }
    }
    gResultsRowColours[0] = kResultsColourYellow;
    setColumnWidth(0, 0.0f);
    setColumnWidth(1, 160.0f);
    setColumnWidth(2, 90.0f);
    setColumnWidth(3, 40.0f);
    setColumnWidth(4, 0.0f);
    setColumnWidth(5, 160.0f);
    setColumnWidth(6, 90.0f);
    setColumnAlign(0, kResultsAlignLeft);
    setColumnAlign(1, kResultsAlignLeft);
    setColumnAlign(2, kResultsAlignRight);
    setColumnAlign(3, kResultsAlignCentre);
    setColumnAlign(4, kResultsAlignLeft);
    setColumnAlign(5, kResultsAlignLeft);
    setColumnAlign(6, kResultsAlignRight);
    gResultsColumnUsesMenuFont[1] = kTrue;
    gResultsColumnUsesMenuFont[2] = kTrue;
    gResultsColumnUsesMenuFont[5] = kTrue;
    gResultsColumnUsesMenuFont[6] = kTrue;
}
#endif

INCLUDE_ASM("ui/overlayman", setupLessonResults__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// Sets the screen up with its two offered lines alone.
void cRaceResultsOverlay::setupLessonResults()
{
    cResultsOverlay::setRows(125.0f);
    setColumnX(0, 110.0f);
    setColumnX(1, 400.0f);
    copyText(gResultsTitle, text(kOvLessonResults));
    cResultsOverlay::NumColumns = 1;
    cResultsOverlay::NumRows = 0;
    NumPrompts = 0;
    ADD_PROMPT(RESULTS_RESTART, text(kOvOptionRestart));
    ADD_PROMPT(RESULTS_QUIT, text(kOvOptionQuit));
}
#endif

INCLUDE_ASM("ui/overlayman", setupMedalMessage__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// What to say about the medal: none, a better one is held already, gold, or one won.
void cRaceResultsOverlay::setupMedalMessage()
{
    const unsigned short* lesserText = text(kWonLesserMedal);
    const unsigned short* firstText = text(kWonFirstMedal);
    const unsigned short* goldText = text(kWonGoldMedal);
    const unsigned short* noneText = text(kWonNoMedal);
    ASSERT(textLength(lesserText) < 0x50);
    ASSERT(textLength(firstText) < 0x50);
    ASSERT(textLength(goldText) < 0x50);
    ASSERT(textLength(noneText) < 0x50);
    int held = gGameData.getMedal(gGameData.Roster.Track);
    if (held == kMedalNone) {
        copyText(Message, noneText);
    } else if (held < Medal) {
        copyText(Message, lesserText);
    } else if (Medal == kMedalGold) {
        copyText(Message, goldText);
    } else {
        copyText(Message, firstText);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// Draws the message, the backdrop of a save, or the results' background with their pictures: the winner's mark or the
// medal beside a showoff's names, or the three medals of a circuit's final, the one won blinking.
void cRaceResultsOverlay::renderBack()
{
    if (MessageLines[0]) {
        drawBackdrop();
        drawPromptMessage();
        return;
    }
    cResultsOverlay* results = this;
    if (SaveState == SAVE_RUNNING) {
        drawBackdrop();
        return;
    }
    results->drawResultsBackground();
    if (ShowsBestTricks) {
        if (gRoster.NumPlayers == 2) {
            ASSERT(Medal == kMedalNone);
            drawColumnDivider(results);
            if (NumWinners && cResultsOverlay::BlinkOn) {
                gGraphicsMan.SetDrawLayer(7);
                gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
                for (int i = 0; i < NumWinners; i++) {
                    drawPicture(this, PICTURE_WINNER, kWinnerPictureX[Winners[i]], 118.0f, 0, 0.5f, 0.5f);
                }
            }
        } else if (Medal != kMedalNone && cResultsOverlay::BlinkOn) {
            drawPicture(this, kMedalPictures[Medal], MedalX, 117.0f, PICTURE_FROM_RIGHT, 0.5f, 0.5f);
        }
    } else if (ShowsRaceMedal) {
        gGraphicsMan.SetDrawLayer(5);
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        gGraphicsMan.BoarderRenderSetTexture(-1, 1);
        gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
        gShapeRenderer.drawRect(100.0f, 260.0f, 540.0f, 3.0f);
        gGraphicsMan.SetDrawLayer(6);
        float y = 145.0f;
        for (int i = 0; i < 3; i++) {
            if (Medal == i && cResultsOverlay::BlinkOn) {
                gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
            } else {
                gShapeRenderer.setColour(1.0f, 0.6f, 0.6f, 0.6f);
            }
            drawPicture(this, kMedalPictures[i], gResultsColumnPositions[0] - 3.0f, y, PICTURE_FROM_RIGHT, 0.7f, 0.7f);
            y += 40.0f;
        }
    } else {
        if (gGameData.Roster.Mode == kGameModePracticeFreeride && gGameData.Roster.NumPlayers == 2) {
            drawColumnDivider(results);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawBestTrick__19cRaceResultsOverlayP13tResultsRiderffffi);
#ifdef SKIP_ASM
// Draws the name of a rider's best trick under a heading, in a box. align: tResultsAlign (centred: on x).
void cRaceResultsOverlay::drawBestTrick(tResultsRider* rider, float x, float y, float width, float height, int align)
{
    cTextBlock text;
    const unsigned short* title = LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kResultBestTrick);
    cFont* font = gApplication.getGame()->MenuFont;
    text.setFont(font);
    text.init();
    text.setScale(1.0f, 1.0f);
    float left;
    float titleX;
    switch (align) {
    default: {
        int titleWidth = font->textExtent(title, 0, 1.2f);
        text.RightAligned = 1;
        text.Centred = 0;
        titleX = x + width - titleWidth;
        left = x;
        break;
    }
    case kResultsAlignLeft:
        left = x;
        text.Centred = 0;
        titleX = left;
        text.RightAligned = 0;
        break;
    case kResultsAlignCentre: {
        int titleWidth = font->textExtent(title, 0, 1.2f);
        text.Centred = align;
        text.RightAligned = 0;
        left = x - width * 0.5f;
        titleX = x - titleWidth / 2;
        break;
    }
    }
    float line = font->MaxCharHeight * 1.2f + -3.0f;
    height -= line;
    float top = y + line;
    ASSERT(height > 0.0f);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 0.0f);
    font->textShadowed(1.2f, titleX, y, title);
    text.setRect(left, top, width, height);
    text.addText(rider->TrickName);
    text.wrapText();
    text.draw();
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// Draws the memory card's dialogue, or the results' texts: the table, the best tricks and the medal's message.
void cRaceResultsOverlay::renderFront()
{
    if (MessageLines[0]) {
        return;
    }
    if (SaveState == SAVE_RUNNING) {
        drawManagerState();
        return;
    }
    cResultsOverlay::renderFront();
    cFont* font = gApplication.getGame()->MenuFont;
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    if (ShowsBestTricks) {
        if (gRoster.NumPlayers == 1) {
            drawBestTrick(gResultsRiders, 320.0f, 320.0f, 400.0f, 90.0f, kResultsAlignCentre);
        } else {
            drawBestTrick(gResultsRiders, 135.0f, 355.0f, 160.0f, 90.0f, kResultsAlignRight);
            drawBestTrick(gResultsRiders + 1, 325.0f, 355.0f, 160.0f, 90.0f, kResultsAlignLeft);
        }
    }
    if (Message[0]) {
        cTextBlock text;
        text.setFont(font);
        text.init();
        text.TextColour = tARGB(1.0f, 1.0f, 1.0f, 0.0f);
        text.setScale(1.3f, 1.3f);
        text.Centred = 1;
        text.RightAligned = 0;
        text.setRect(MessageX - 150.0f,
                           MessageY, 300.0f, 60.0f);
        text.addText(Message);
        text.wrapText();
        text.draw();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// The memory card dialogue, the message's answer, or the choice of a line; nothing can be chosen while the next race
// loads.
void cRaceResultsOverlay::updateOverlay()
{
    if (gApplication.getGame()->AI->IsLoading) {
        cResultsOverlay::NumPrompts = 0;
    } else {
        cResultsOverlay::NumPrompts = SavedNumPrompts;
    }
    if (SaveState == SAVE_RUNNING) {
        update();
        bool ready = mState == kMCOverlay_Done;
        if (!ready) {
            return;
        }
        if (mSaved) {
            gGameData.applyOptions();
            gGameData.clearAllNew();
            gApplication.getGame()->IsLeaving = true;
        } else {
            SaveState = SAVE_NONE;
            ASSERT(this);
        }
        ManagerLoseState();
        return;
    }
    cResultsOverlay::updateOverlay();
    if (MessageLines[0]) {
        int result = getMessageAnswer(-1);
        if (result == ANSWER_NONE || (result == ANSWER_REFUSE && SaveState != SAVE_ASKED)) {
            cResultsOverlay::Selected = 0;
            return;
        }
        if (result == ANSWER_CANCEL) {
            SaveState = SAVE_NONE;
            ASSERT(this);
            cResultsOverlay::Selected = 0;
            return;
        }
        if (result == ANSWER_ACCEPT && SaveState == SAVE_ASKED) {
            SaveState = SAVE_RUNNING;
            TitleText = kOVSaveSettings;
            ManagerGainState();
            setSaveSize(kSettingsSaveSize);
            writeSetFileType(kMCFileType_Settings);
            update();
            ManagerStart();
            return;
        }
        gGameData.applyOptions();
        gGameData.clearAllNew();
        gApplication.getGame()->IsLeaving = true;
        return;
    }
    int buttons = getPressed(-1);
    if (!buttons || cResultsOverlay::NumPrompts <= 0) {
        return;
    }
    if (buttons & PAD_X) {
        playConfirmSound();
        tResultsPrompt* prompts = cResultsOverlay::Prompts;
        switch (prompts[cResultsOverlay::Selected].Type) {
        case RESULTS_CONTINUE:
            gApplication.getGame()->AI->endRaceGoOn();
            break;
        case RESULTS_REPLAY:
            gApplication.getGame()->AI->endWatchReplay();
            break;
        case RESULTS_RESTART:
            gApplication.getGame()->AI->endRestartSameRace();
            break;
        case RESULTS_RESTART_ROUND:
            gApplication.getGame()->AI->endRestart();
            break;
        case RESULTS_QUIT:
            if (gGameData.takeSoundOptions()) {
                SaveState = SAVE_ASKED;
                setMessage(gSaveBeforeExitText, 0, gYesText, gNoText, gCancelText);
            } else {
                SaveState = SAVE_NONE;
                setMessage(gAreYouSureText, 0, gYesText, 0, gNoText);
            }
            break;
        case RESULTS_HI_SCORES:
            gApplication.getGame()->OverlayMan->hideOverlay(kOverlayRaceResults, -1);
            gApplication.getGame()->OverlayMan->showOverlay(kOverlayViewHiScores, -1);
            break;
        }
    } else if (buttons & PAD_UP) {
        playMoveSound();
        cResultsOverlay::Selected--;
        if (cResultsOverlay::Selected < 0) {
            cResultsOverlay::Selected = cResultsOverlay::NumPrompts - 1;
        }
    } else if (buttons & PAD_DOWN) {
        playMoveSound();
        cResultsOverlay::Selected = (cResultsOverlay::Selected + 1) % cResultsOverlay::NumPrompts;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__20cViewHiScoresOverlayi);
#ifdef SKIP_ASM
// Sets the screen up: the column headings and the five best of the course that was raced.
void cViewHiScoresOverlay::onShow(int arg)
{
    clear();
    setRows(125.0f);
    setColumnX(0, 110.0f);
    setColumnWidth(0, 30.0f);
    setColumnAlign(1, kResultsAlignLeft);
    setColumnWidth(1, 180.0f);
    setColumnWidth(2, 120.0f);
    setColumnAlign(0, kResultsAlignLeft);
    setColumnAlign(2, kResultsAlignCentre);
    setColumnAlign(3, kResultsAlignRight);
    setColumnWidth(3, 90.0f);
    Selected = 0;
    NumPrompts = 0;
    ADD_PROMPT(RESULTS_CONTINUE, text(kPauseBack));
    for (int i = 0; i < 16; i++) {
        gResultsRowColours[i] = kResultsColourNone;
    }
    for (int i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
    }
    widenText(gResultsHeadings[0], "");
    copyText(gResultsHeadings[1], text(kOvTitleName));
    copyText(gResultsHeadings[2], text(kOvTitleWith));
    const tRecordTable* part = 0;
    NumColumns = 4;
    NumRows = 5;
    switch (gGameData.Roster.Mode) {
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        formatText(gResultsTitle, gHiScoreTitles[kRecordList_Showoff], 5);
        part = gGameData.getRecords(kRecordList_Showoff, gGameData.Roster.Track);
        break;
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
    case kGameModeDemo:
        formatText(gResultsTitle, gHiScoreTitles[kRecordList_Race], 5);
        part = gGameData.getRecords(kRecordList_Race, gGameData.Roster.Track);
        break;
    default:
        ASSERT(0);
    }
    if (part->IsTime) {
        copyText(gResultsHeadings[3], text(kOvTitleTime));
    } else {
        copyText(gResultsHeadings[3], text(kOvTitlePoints));
    }
    for (int i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
    }
    for (int i = 0; i < 5; i++) {
        const tRecordEntry* entry = &part->Entries[i];
        gResultsRowColours[i] = kResultsColourNone;
        USTR_asciisprintf(gResultsCells[0][i], "%d", i + 1);
        widenText(gResultsCells[1][i], entry->Name);
        widenText(gResultsCells[2][i],
                      (gRiderRecords + entry->Rider)->Name);
        if (part->IsTime) {
            formatTime(entry->Value, gResultsCells[3][i]);
        } else {
            USTR_asciisprintf(gResultsCells[3][i], "%d", entry->Value);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__20cViewHiScoresOverlay);
#ifdef SKIP_ASM
void cViewHiScoresOverlay::renderBack()
{
    drawResultsBackground();
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__20cViewHiScoresOverlay);
#ifdef SKIP_ASM
// Its only line goes back to the results.
void cViewHiScoresOverlay::updateOverlay()
{
    cResultsOverlay::updateOverlay();
    int pressed = getPressed(-1);
    if (pressed) {
        if (pressed & PAD_X) {
            playConfirmSound();
            if (Prompts[Selected].Type == RESULTS_CONTINUE) {
                gApplication.getGame()->OverlayMan->hideOverlay(kOverlayViewHiScores, -1);
                gApplication.getGame()->OverlayMan->showOverlay(kOverlayRaceResults, -1);
            }
        } else if (pressed & PAD_UP) {
            playMoveSound();
            if (--Selected < 0) {
                Selected = NumPrompts - 1;
            }
        } else if (pressed & PAD_DOWN) {
            playMoveSound();
            Selected = (Selected + 1) % NumPrompts;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __16cNextRaceOverlayi);
#ifdef SKIP_ASM
// Looks up the titles of the rounds; the goals start as "No points".
cNextRaceOverlay::cNextRaceOverlay()
{
    gNextRaceTitles[0] = text(kOvNextRaceTimeTrial);
    gNextRaceTitles[1] = text(kOvNextRaceQuarterFinal);
    gNextRaceTitles[2] = text(kOvNextRaceSemiFinal);
    gNextRaceTitles[3] = text(kOvNextRaceFinal);
    ShowsMedals = 0;
    for (int i = 0; i < 3; i++) {
        widenText(Goals[i],
                      "No points");
    }
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__16cNextRaceOverlayi);
#ifdef SKIP_ASM
// Fills the screen for a race or a showoff; a lesson and a timed race have none.
void cNextRaceOverlay::onShow(int arg)
{
    clear();
    setRows(155.0f);
    setColumnX(0, 110.0f);
    setColumnWidth(0, 180.0f);
    setColumnAlign(0, kResultsAlignLeft);
    Selected = 0;
    NumPrompts = 0;
    cResultsOverlay::NumColumns = 1;
    Prompts[0].Text = text(kOvOptionContinue);
    Prompts[0].Type = RESULTS_CONTINUE;
    for (int i = 0; i < 16; i++) {
        gResultsRowColours[i] = kResultsColourNone;
    }
    for (int j = 0; j < 8; j++) {
        gResultsColumnColours[j] = kResultsColourNone;
    }
    ShowsMedals = 0;
    switch (gGameData.getMode()) {
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
    case kGameModeDemo:
        setupNextRace();
        break;
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        setupNextShowoff();
        break;
    case kGameModeLesson:
    case kGameModePracticeTimedRace:
        break;
    }
}
#endif

// The race's roster as setupNextRace reads it: retail only comes out with the riders as an array of records that
// begin with their names (tRaceRoster's Players[i] from its Name on). Descriptive names.
struct tNextRaceRider {
    char Name[0x50];
    signed char Rider;
    char Rest[0x17];
};
struct tNextRaceSettings {
    int Count;
    char Pad[4];
    tNextRaceRider Riders[6];
    int Mode;
};

INCLUDE_ASM("ui/overlayman", setupNextRace__16cNextRaceOverlay);
#ifdef SKIP_ASM
// The round, its description and the list of riders, with the players in yellow.
void cNextRaceOverlay::setupNextRace()
{
    char* all = reinterpret_cast<char*>(&gGameData);
    tNextRaceSettings& settings = *reinterpret_cast<tNextRaceSettings*>(all + 0x1278);
    HeadingX = 320.0f;
    Heading[0] = 0;
    if (settings.Mode == kGameModePracticeRace || settings.Mode == kGameModeDemo) {
        copyText(gResultsTitle, text(kSingleEventRaceTitle));
        Description = text(kOVSERaceDesc);
    } else {
        int round = getCircuitRound(reinterpret_cast<cGameData*>(all));
        copyText(gResultsTitle, gNextRaceTitles[round]);
        Description = text(kNextRaceDescriptions[round]);
    }
    copyText(gResultsHeadings[0], text(kOVTitleRiders));
    cResultsOverlay::NumRows = settings.Count;
    for (int i = 0; i < settings.Count; i++) {
        widenText(gResultsCells[0][i], settings.Riders[i].Name);
        gResultsRowColours[i] = settings.Riders[i].Rider == -1 ? kResultsColourNone : kResultsColourYellow;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", setupNextShowoff__16cNextRaceOverlay);
#ifdef SKIP_ASM
// Sets the screen up: the heading, the event's description and its three goals.
void cNextRaceOverlay::setupNextShowoff()
{
    setColumnX(0, 110.0f);
    setColumnWidth(0, 300.0f);
    NumColumns = 1;
    NumRows = 0;
    const tRecordTable* row = gGameData.getRecords(kRecordList_Showoff, gGameData.getRoster()->Track);
    unsigned short* heading = Heading;
    formatText(heading, text(kOVBestScore), row->Entries[0].Value);
    int width = gApplication.getGame()->MenuFont->textExtent(heading, 0, 1.1f);
    IconX = 100.0f;
    ShowsMedals = 1;
    HeadingX = 320.0f - width * 0.5f;
    if (gGameData.getRoster()->Mode == kGameModePracticeShowoff) {
        copyText(gResultsTitle, text(kSETitleShowOff));
        if (gGameData.getRoster()->NumPlayers == 1) {
            Description = text(kOVSEShowoffDesc1P);
        } else {
            Description = text(kOVSEShowoffDesc2P);
            IconX = 190.0f;
            ShowsMedals = 0;
        }
    } else {
        copyText(gResultsTitle, text(kWCTitleShowOff));
        Description = text(kOVWCShowoffDesc);
    }
    int track = gGameData.getRoster()->Track;
    const unsigned short* format = text(kOVMedalPoints);
    const char* goals[3];
    if (track == kVenueSnowdream) {
        goals[0] = "100000";
        goals[1] = "50000";
        goals[2] = "10000";
    }
    if (track == kVenueElysiumAlps) {
        goals[0] = "150000";
        goals[1] = "100000";
        goals[2] = "50000";
    }
    if (track == kVenueMerquryCity) {
        goals[0] = "90000";
        goals[1] = "60000";
        goals[2] = "40000";
    }
    if (track == kVenueMesablanca) {
        goals[0] = "90000";
        goals[1] = "60000";
        goals[2] = "30000";
    }
    if (track == kVenueTokyoMegaplex) {
        goals[0] = "120000";
        goals[1] = "80000";
        goals[2] = "50000";
    }
    if (track == kVenuePipedream) {
        goals[0] = "150000";
        goals[1] = "100000";
        goals[2] = "75000";
    }
    for (int i = 0; i < 3; i++) {
        formatText(Goals[i], format, goals[i]);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__16cNextRaceOverlay);
#ifdef SKIP_ASM
// The three multipliers of a showoff (2, 3 and 5) in their colours (yellow, orange, red), or the three medals beside the goals.
void cNextRaceOverlay::renderBack()
{
    drawResultsBackground();
    int mode = gRoster.Mode;
    if (mode == kGameModeCircuitShowoff || mode == kGameModePracticeShowoff) {
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 35.0f / 255.0f);
        drawPicture(this, PICTURE_MULTIPLIER, IconX, 160.0f, 0, 0.7f, 0.7f);
        gShapeRenderer.setColour(1.0f, 1.0f, 120.0f / 255.0f, 10.0f / 255.0f);
        drawPicture(this, PICTURE_MULTIPLIER, IconX, 230.0f, 0, 0.7f, 0.7f);
        gShapeRenderer.setColour(1.0f, 1.0f, 0.0f, 0.0f);
        drawPicture(this, PICTURE_MULTIPLIER, IconX, 300.0f, 0, 0.7f, 0.7f);
    }
    if (ShowsMedals) {
        float y = 205.0f;
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        for (int i = 0; i < 3; i++) {
            drawPicture(this, kGoalMedalPictures[i], 410.0f, y, 0, 0.6f, 0.6f);
            y += 40.0f;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__16cNextRaceOverlay);
#ifdef SKIP_ASM
// Draws the next race's texts: the table, the best score so far, the event's description, what the three multipliers
// are and the points that each medal needs.
void cNextRaceOverlay::renderFront()
{
    cResultsOverlay::renderFront();
    cFont* font = gApplication.getGame()->MenuFont;
    if (Heading[0]) {
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        font->textShadowed(1.1f, HeadingX, 125.0f,
                            Heading);
    }
    cTextBlock text;
    text.setFont(font);
    text.init();
    text.setScale(1.0f, 1.0f);
    text.TextColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    text.setRect(100.0f, 350.0f, 440.0f, 100.0f);
    text.addText(Description);
    text.wrapText();
    text.drawCentred();
    int mode = gRoster.Mode;
    if (mode == kGameModeCircuitShowoff || mode == kGameModePracticeShowoff) {
        const unsigned short* first = LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable),
                                                    kShowoffLegendMult2);
        const unsigned short* second = LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable),
                                                     kShowoffLegendMult3);
        const unsigned short* third = LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable),
                                                    kShowoffLegendMult5);
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        float x = IconX + 60.0f;
        font->textShadowed(x, 182.0f, first);
        font->textShadowed(x, 252.0f, second);
        font->textShadowed(x, 322.0f, third);
    }
    if (ShowsMedals) {
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        float y = 210.0f;
        for (int i = 0; i < 3; i++) {
            font->textShadowed(445.0f, y, Goals[i]);
            y += 40.0f;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__16cNextRaceOverlay);
#ifdef SKIP_ASM
// Offers to go on once the race is loaded.
void cNextRaceOverlay::updateOverlay()
{
    cResultsOverlay::updateOverlay();
    if (gApplication.getGame()->AI->IsLoading == 0) {
        NumPrompts = 1;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __16cUnlockedOverlayi);
#ifdef SKIP_ASM
// Looks up what each kind of news says, for one thing and for more. Four kinds have a text that doesn't fit them (the
// high scores' titles).
cUnlockedOverlay::cUnlockedOverlay()
{
    gUnlockedTexts[kNewsShowoffOpen] = text(kUnlockShowoffCourseSingular);
    gUnlockedTexts[kNewsRaceOpen] = text(kUnlockSSXCourseSingular);
    gUnlockedTexts[kNewsCourseOpen] = text(kUnlockCourseSingular);
    gUnlockedTexts[kNewsRiderOpen] = text(kUnlockCharSingular);
    gUnlockedTexts[kNewsBoardOpen] = text(kUnlockBoardSingular);
    gUnlockedTexts[kNewsOutfitOpen] = text(kUnlockOutfitSingular);
    gUnlockedTexts[kNewsTrickBookEntries] = text(kUnlockTrickBookSingular);
    gUnlockedTexts[kNewsBoardAffordable] = text(kHSTopTimes);
    gUnlockedTexts[kNewsLevel] = text(kHSTopTimes);
    gUnlockedTexts[kNewsMedal] = text(kHSTopTimes);
    gUnlockedTexts[kNewsAllTricks] = text(kTrickBookCompleted);
    gUnlockedTextsPlural[kNewsShowoffOpen] = text(kUnlockShowoffCoursePlural);
    gUnlockedTextsPlural[kNewsRaceOpen] = text(kUnlockSSXCoursePlural);
    gUnlockedTextsPlural[kNewsCourseOpen] = text(kUnlockCoursePlural);
    gUnlockedTextsPlural[kNewsRiderOpen] = text(kUnlockCharPlural);
    gUnlockedTextsPlural[kNewsBoardOpen] = text(kUnlockBoardPlural);
    gUnlockedTextsPlural[kNewsOutfitOpen] = text(kUnlockOutfitPlural);
    gUnlockedTextsPlural[kNewsTrickBookEntries] = text(kUnlockTrickBookPlural);
    gUnlockedTextsPlural[kNewsBoardAffordable] = text(kHSTopScores);
    gUnlockedTextsPlural[kNewsLevel] = text(kHSTopScores);
    gUnlockedTextsPlural[kNewsMedal] = text(kHSTopScores);
    gUnlockedTextsPlural[kNewsAllTricks] = text(kTrickBookCompleted);
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__16cUnlockedOverlayi);
#ifdef SKIP_ASM
// 95.5%: registers in the loop over the news; the values below share the layout of the other results screens
// Lays out the unlocked screen: a column for each player who unlocked something, listing how many of each kind.
void cUnlockedOverlay::onShow(int arg)
{
    clear();
    TwoColumns = 0;
    Selected = 0;
    NumPrompts = 0;
    Prompts[0].Text = text(kOvOptionContinue);
    Prompts[0].Type = RESULTS_CONTINUE;
    for (int i = 0; i < 16; i++) {
        gResultsRowColours[i] = kResultsColourNone;
    }
    for (int i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
    }
    widenText(gResultsTitle, "");
    HasOpenedUntracked = gGameData.hasOpenedUntracked();
    const tNews* news = gNews;
    int numNews = gNumNews;

    int counts[4][kNumNewsTypes];
    ASSERT(numNews >= 0);
    int used[4];
    for (int i = 0; i < 4; i++) {
        used[i] = 0;
        Names[i] = 0;
        Details[i] = 0;
        for (int j = 0; j < kNumNewsTypes; j++) {
    ASSERT(numNews >= 0);
            counts[i][j] = 0;
        }
    }
    int i;
    ASSERT(i >= 0);
    for (i = 0; i < numNews; i++) {
        int player = news[i].Player;
        ASSERT(player < 4);
        if (player <= -1) {
            player = 0;
        }
        if (news[i].Type == kNewsTrickBookEntries) {
            counts[player][news[i].Type] = news[i].Value;
        } else {
            counts[player][news[i].Type]++;
        }
        used[player] = 1;
    }

    cResultsOverlay::NumColumns = 0;
    cResultsOverlay::NumRows = 0;
    // The order the kinds are listed in; a line is left empty after the first two.
    int columns = 0;
    int line = 0;
    int column = 0;
#define LIST(kind)                                                                                     \
    if (counts[i][kind] > 1) {                                                                         \
        formatText(gResultsCells[column][line], gUnlockedTextsPlural[kind], counts[i][kind]);        \
        line++;                                                                                        \
    } else if (counts[i][kind] > 0) {                                                                  \
        formatText(gResultsCells[column][line], gUnlockedTexts[kind], counts[i][kind]);        \
        line++;                                                                                        \
    }
    for (i = 0; i < 4; i++) {
        if (used[i]) {
            columns++;
            LIST(kNewsOutfitOpen)
            LIST(kNewsBoardOpen)
            line++;
            LIST(kNewsRiderOpen)
            LIST(kNewsCourseOpen)
            LIST(kNewsRaceOpen)
            LIST(kNewsShowoffOpen)
            LIST(kNewsAllTricks)
            LIST(kNewsTrickBookEntries)
            cResultsOverlay::NumColumns++;
            Names[column] = gGameData.getPlayerName(i);
            if (counts[i][kNewsOutfitOpen] > 0 || counts[i][kNewsBoardOpen] > 0) {
                Details[column] =
                    ((gRiderRecords + gGameData.getRiderId(i))->Name);
            }
            if (cResultsOverlay::NumRows < line) {
                cResultsOverlay::NumRows = line;
            }
            column++;
            line = 0;
        }
    }
#undef LIST

    if (columns > 1) {
        TwoColumns = 1;
        setColumnX(0, 60.0f);
    } else {
        setColumnX(0, 180.0f);
    }
    setRows(145.0f);
    setColumnAlign(0, kResultsAlignLeft);
    setColumnWidth(0, 280.0f);
    setColumnWidth(1, 280.0f);
    setColumnAlign(1, kResultsAlignLeft);
    gResultsColumnUsesMenuFont[1] = kTrue;
    gResultsColumnUsesMenuFont[0] = kTrue;
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__16cUnlockedOverlay);
#ifdef SKIP_ASM
// The backdrop, with a line between the two players' columns.
void cUnlockedOverlay::renderBack()
{
    drawResultsBackground();
    if (TwoColumns) {
        float y = gApplication.getGame()->TitleFont->MaxCharHeight + 85.0f + 3.0f + 6.0f;
        gGraphicsMan.SetDrawLayer(5);
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        gGraphicsMan.BoarderRenderSetTexture(-1, 1);
        gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
        gShapeRenderer.drawRect(308.5f, y, 3.0f, 480.0f - y);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__16cUnlockedOverlay);
#ifdef SKIP_ASM
// Draws the unlocked screen's texts: the title, what was unlocked and, when the course Untracked was opened, the three
// lines about it.
void cUnlockedOverlay::renderFront()
{
    cResultsOverlay::renderFront();
    cFont* font = gApplication.getGame()->TitleFont;
    int width = font->textExtent(text(kCongratsUnlocked), 0, 1.2f);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 0.0f);
    font->textShadowed(1.2f, 320.0f - width * 0.5f, 85.0f, text(kCongratsUnlocked));
    float line = font->MaxCharHeight + 85.0f + 3.0f + 6.0f;
    gGraphicsMan.BoarderRenderSetTexture(-1, 1);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    gShapeRenderer.drawRect(100.0f, line - 1.5f, 518.0f, 3.0f);
    int* headed = &TwoColumns;
    if (*headed == 0) {
        cFont* big = gApplication.getGame()->TitleFont;
        cFont* small = gApplication.getGame()->MenuFont;
        if (Names[0]) {
            int nameWidth = big->textExtent(Names[0], 0, 1.2f);
            gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 0.0f);
            big->textShadowed(1.2f, 320.0f - nameWidth / 2, 120.0f, Names[0]);
        }
        if (Details[0]) {
            int detailWidth = small->textExtent(Details[0], 0, 1.2f);
            gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
            small->textShadowed(1.2f, 320.0f - detailWidth / 2, 145.0f, Details[0]);
        }
    } else {
        cFont* big = gApplication.getGame()->TitleFont;
        cFont* small = gApplication.getGame()->MenuFont;
        float x = 170.0f;
        for (int i = 0; i < 4; i++) {
            if (Names[i]) {
                int nameWidth = big->textExtent(Names[i], 0, 1.2f);
                gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 0.0f);
                big->textShadowed(1.2f, x - nameWidth / 2, 120.0f, Names[i]);
            }
            if (Details[i]) {
                int detailWidth = small->textExtent(Details[i], 0, 1.2f);
                gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
                small->textShadowed(1.2f, x - detailWidth / 2, 145.0f, Details[i]);
            }
            x += 280.0f;
        }
    }
    if (HasOpenedUntracked) {
        cFont* small = gApplication.getGame()->MenuFont;
        float y = 345.0f;
        const unsigned short* lines[3] = { text(kUntrackedOpenedLine1), text(kUntrackedOpenedLine2),
            text(kUntrackedOpenedLine3) };
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        for (int i = 0; i < 3; i++) {
            int lineWidth = small->textExtent(lines[i], 0, 1.2f);
            small->textShadowed(1.2f, 320.0f - lineWidth * 0.5f, y, lines[i]);
            y += 20.0f;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__16cUnlockedOverlay);
#ifdef SKIP_ASM
// Once the next race is loaded, X goes on to the results.
void cUnlockedOverlay::updateOverlay()
{
    cResultsOverlay::updateOverlay();
    if (gApplication.getGame()->AI->IsLoading == 0) {
        NumPrompts = 1;
    }
    int pressed = getPressed(-1);
    if (pressed) {
        if (pressed & PAD_X) {
            playConfirmSound();
            if (Prompts[Selected].Type == RESULTS_CONTINUE) {
                gApplication.getGame()->OverlayMan->hideOverlay(kOverlayUnlocked, -1);
                gApplication.getGame()->OverlayMan->showOverlay(kOverlayRaceResults, -1);
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __21cHiScoreRecordOverlayi);
#ifdef SKIP_ASM
// The letters of the name entry, by row; the last one, e, ends the name.
cHiScoreRecordOverlay::cHiScoreRecordOverlay()
{
    char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890 !$()e";
    MEM_fill(gNameEntryCharacters, 0, 0x2A);
    libc__strncpy(gNameEntryCharacters, letters, 0x2A);
    gNameEntryButtonTexts[0] = text(kHSButtonSelect);
    gNameEntryButtonTexts[1] = text(kHSButtonDelete);
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__21cHiScoreRecordOverlayi);
#ifdef SKIP_ASM
// Sets the screen up: the columns, the colours of the cells, the title by the event and the three headings.
void cHiScoreRecordOverlay::onShow(int arg)
{
    int done;
    clear();
    setRows(125.0f);
    setColumnX(0, 110.0f);
    setColumnAlign(1, kResultsAlignLeft);
    setColumnWidth(0, 30.0f);
    setColumnWidth(1, 195.0f);
    setColumnWidth(2, 120.0f);
    setColumnAlign(0, kResultsAlignLeft);
    setColumnAlign(2, kResultsAlignCentre);
    setColumnAlign(3, kResultsAlignCentre);
    setColumnAlign(4, kResultsAlignRight);
    setColumnWidth(3, 90.0f);
    NumColumns = 4;
    Selected = 0;
    NumPrompts = 0;
    ReplaceName = 0;
    for (int i = 0; i < 16; i++) {
        gResultsRowColours[i] = kResultsColourNone;
    }
    for (int j = 0; j < 8; j++) {
        gResultsColumnColours[j] = kResultsColourNone;
    }
    MEM_fill(Name, 0, 0xB);
    switch (gGameData.Roster.Mode) {
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        formatText(gResultsTitle, gHiScoreTitles[kRecordList_Showoff], 5);
        break;
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
    case kGameModeDemo:
        formatText(gResultsTitle, gHiScoreTitles[kRecordList_Race], 5);
        break;
    default:
        ASSERT(0);
    }
    widenText(gResultsHeadings[0], "");
    copyText(gResultsHeadings[1], text(kOvTitleName));
    copyText(gResultsHeadings[2], text(kOvTitleWith));
    copyText(gResultsHeadings[3], text(kOvTitlePoints));
    Table = 0;
    NumRows = 5;
    Player = -1;
    showNextRecordTable();
    done = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
// Draws the record screen: the table, the box under it with the buttons or the name being typed, and the cursor on
// the letter chosen.
int libc__strlen(const char* text);
void cHiScoreRecordOverlay::renderBack()
{
    drawResultsBackground();
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    drawPictureBox(this, 110.0f, 300.0f, 430.0f, 100.0f);
    gGraphicsMan.SetDrawLayer(7);
    if (gApplication.getGame()->AI->IsLoading == 0) {
        drawPicture(this, PICTURE_X, 540.0f, 430.0f, 0, 1.0f, 1.0f);
        drawPicture(this, PICTURE_TRIANGLE, 540.0f, 450.0f, 0, 1.0f, 1.0f);
    }
    if (BlinkOn) {
            cFont* font = gApplication.getGame()->TitleFont;
        char letter[2];
        letter[0] = gNameEntryCharacters[CursorColumn + CursorRow * 14];
        letter[1] = 0;
        font->textExtent(letter, 0, 1.0f);
        float x = CursorColumn * 35.0f + 99.0f;
        float y = CursorRow * 20.0f + 329.0f;
        gShapeRenderer.setColour(1.0f, 0.7f, 0.3f, 0.3f);
        drawPicture(this, PICTURE_DISC, x, y, PICTURE_CENTRED, 1.25f, 1.25f);
        int length = libc__strlen(Name);
        Name[length] = '.';
        Name[length + 1] = 0;
        int width = font->textExtent(Name, 0, 1.0f);
        Name[length] = 0;
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        drawPicture(this, PICTURE_NAME_CURSOR, gResultsColumnPositions[1] + width, RecordY, PICTURE_MIRRORED, 1.0f,
                    0.8f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
// Draws the letters to choose from, the two buttons' names, the name typed so far under the table and the title.
void cHiScoreRecordOverlay::renderFront()
{
    cResultsOverlay::renderFront();
    cFont* font = gApplication.getGame()->TitleFont;
    cFont* menuFont = gApplication.getGame()->MenuFont;
    char letter[2];
    memset(letter, 0, 2);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    const unsigned short* title = Prompt;
    float y = 328.0f;
    for (int row = 0; row < 3; row++) {
        float x = 97.0f;
        for (int column = 0; column < 14; column++) {
            letter[0] = gNameEntryCharacters[row * 14 + column];
            if (!letter[0]) {
                break;
            }
            if (letter[0] != 'e') {
                font->textCentredShadowed(x, y, 1.0f, letter);
            } else {
                char mark[] = "END";
                tRect rect;
                font->textExtent("END", &rect, 1.0f);
                font->textShadowed(x - static_cast<int>(rect.W) / 2, y - 7.0f, "END");
            }
            x += 35.0f;
        }
        y += 20.0f;
    }
    if (gApplication.getGame()->AI->IsLoading == 0) {
        y = 432.0f;
        for (int i = 0; i < 2; i++) {
            menuFont->textShadowed(570.0f, y, gNameEntryButtonTexts[i]);
            y += 20.0f;
        }
    }
    if (Name[0]) {
        gShapeRenderer.setColour(1.0f, 1.0f, 0.8235294f, 0);
        font->textShadowed(gResultsColumnPositions[1], RecordY, Name);
    }
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    int width = menuFont->textExtent(title, 0, 1.0f);
    menuFont->textShadowed(320.0f - width / 2, 265.0f, title);
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
#define LETTER(row, column) gNameEntryCharacters[(column) + (row) * 14]
 // 3 rows of 14; 'e' ends the name
void cHiScoreRecordOverlay::updateOverlay()
{
    cResultsOverlay::updateOverlay();
    int buttons = getPressed(Player);
    if (!buttons) {
        return;
    }
    if (buttons & PAD_UP) {
        playMoveSound();
        if (--CursorRow < 0) {
            CursorRow = 2;
        }
        while (!LETTER(CursorRow, CursorColumn)) {
            CursorRow--;
        }
    }
    if (buttons & PAD_DOWN) {
        playMoveSound();
        CursorRow = (CursorRow + 1) % 3;
        while (!LETTER(CursorRow, CursorColumn)) {
            CursorRow = (CursorRow + 1) % 3;
        }
    }
    if (buttons & PAD_LEFT) {
        playMoveSound();
        if (--CursorColumn < 0) {
            CursorColumn = 0xD;
        }
        while (!LETTER(CursorRow, CursorColumn)) {
            CursorColumn--;
        }
    }
    if (buttons & PAD_RIGHT) {
        playMoveSound();
        CursorColumn = (CursorColumn + 1) % 14;
        while (!LETTER(CursorRow, CursorColumn)) {
            CursorColumn = (CursorColumn + 1) % 14;
        }
    }
    if (buttons & PAD_TRIANGLE) {
        playBackSound();
        if (ReplaceName) {
            ReplaceName = 0;
            MEM_fill(Name, 0, 0xB);
            NameLength = 0;
        }
        if (NameLength > 0) {
            NameLength--;
            Name[NameLength] = 0;
        }
    } else if (buttons & PAD_X) {
        char character = LETTER(CursorRow, CursorColumn);
        playConfirmSound();
        if (character != 'e') {
            if (ReplaceName) {
                ReplaceName = 0;
                MEM_fill(Name, 0, 0xB);
                NameLength = 0;
            }
            if (NameLength < 9) {
                Name[NameLength] = character;
                NameLength++;
            } else {
                Name[NameLength - 1] = character;
            }
        } else {
            if (!showNextRecordTable()) {
                int unlocked = 0;
                const tNews* news = gNews;
                int count = gNumNews;
                for (int i = 0; i < count; i++) {
                    if (static_cast<unsigned int>(news[i].Type - kNewsBoardAffordable) >= 3) {
                        unlocked++;
                    }
                }
                gApplication.getGame()->OverlayMan->hideOverlay(kOverlayHiScoreRecord, -1);
                if (unlocked) {
                    gApplication.getGame()->OverlayMan->showOverlay(kOverlayUnlocked, -1);
                } else {
                    gApplication.getGame()->OverlayMan->showOverlay(kOverlayRaceResults, -1);
                }
            }
        }
    }
}

#endif

INCLUDE_ASM("ui/overlayman", showNextRecordTable__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
// Shows the next table with a record to name: stores the name typed for the one before, then fills the five rows.
// Gives 0 when there are no more.
extern "C" char* libc__strcpy_newlib_(char* dest, const char* source);
int cHiScoreRecordOverlay::showNextRecordTable()
{
    int table = Table;
    tNewRecord* entry = &gNewRecords[table];
    tRecordEntry* records = entry->Records->Entries;
    if (table > 0) {
        char* name = Name;
        int player = Player;
        ASSERT(this);
        const char* stored = gGameData.setPlayerName(player, name);
        libc__strcpy_newlib_(Name, stored);
        tNewRecord* last = &gNewRecords[Table];
        libc__strcpy_newlib_(last[-1].New->Name, stored);
    }
    if (entry->Index < 0) {
        return 0;
    }
    MEM_fill(gResultsCells, 0, 0x4000);
    MEM_fill(gResultsColumnUsesMenuFont, 0, 0x20);
    int changed = Player != entry->Index;
    if (changed) {
        ReplaceName = 1;
    }
    Player = entry->Index;
    char* typed = Name;
    for (int i = 0; i < 5; i++) {
        tRecordEntry* record = &records[i];
        USTR_asciisprintf(gResultsCells[0][i], "%d", i + 1);
        if (record == entry->New) {
            gResultsRowColours[i] = kResultsColourYellow;
            RecordY = gResultsRowPositions[i];
            if (changed) {
                libc__strcpy_newlib_(Name, record->Name);
                cApplication& app = gApplication;
                const unsigned short* title = LOCALE_getstr(static_cast<cTextTable*>(app.TextTable), kHSNameEntryMessage);
                unsigned int length = textLength(title) + libc__strlen(Name) + 1;
                ASSERT(length < 0x50);
                formatText(Prompt, title, typed);
            }
        } else {
            gResultsRowColours[i] = kResultsColourNone;
            widenText(gResultsCells[1][i], record->Name);
        }
        const tRiderDef* rider = &gRiderRecords[record->Rider];
        widenText(gResultsCells[2][i], rider->Name);
        if (entry->Records->IsTime) {
            formatTime(record->Value, gResultsCells[3][i]);
        } else {
            USTR_asciisprintf(gResultsCells[3][i], "%d", record->Value);
        }
    }
    if (entry->Records->IsTime) {
        copyText(gResultsHeadings[3], text(kOvTitleTime));
    } else {
        copyText(gResultsHeadings[3], text(kOvTitlePoints));
    }
    CursorRow = 2;
    CursorColumn = 0xD;
    NameLength = libc__strlen(typed);
    Table++;
    return 1;
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__14cLessonOverlay);
#ifdef SKIP_ASM
void cLessonOverlay::renderBack()
{
    gApplication.getGame()->LessonMan->drawOverlay(this);
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__24cLessonControllerOverlay);
#ifdef SKIP_ASM
void cLessonControllerOverlay::renderBack()
{
    drawController(gApplication.getGame()->LessonMan, this);
}
#endif

INCLUDE_ASM("ui/overlayman", __12cSaveOverlayi);
#ifdef SKIP_ASM
cSaveOverlay::cSaveOverlay()
{
    TitleText = kOVSaveReplay;
}
#endif

INCLUDE_ASM("ui/overlayman", drawRect__12cSaveOverlayRC5tARGBffff);
#ifdef SKIP_ASM
// A plain rectangle, not blended.
void cSaveOverlay::drawRect(const tARGB& colour, float x, float y, float w, float h)
{
    gGraphicsMan.SetBlendMode(GM_BLEND_OPAQUE);
    gGraphicsMan.BoarderRenderSetTexture(-1, 1);
    gShapeRenderer.setColour(colour);
    gShapeRenderer.drawRect(x, y, w, h);
}
#endif

INCLUDE_ASM("ui/overlayman", drawSaving__12cSaveOverlay);
#ifdef SKIP_ASM
// 99.4%: three saved float registers are handed out in another order.
// Draws the box shown while the memory card is written: the message, a bar of fifteen divisions filled to the
// progress, and whatever the dialogue draws over it.
void cSaveOverlay::drawSaving()
{
    float height = 120.0f;
    float top = 180.0f;
    float left = 136.0f;
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gGraphicsMan.BoarderRenderSetTexture(-1, 1);
    gGraphicsMan.SetDrawLayer(0x10);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    drawBox(96.0f, height, 448.0f, height);
    float half = 0.5f;
    height = getOverlayPicture(&static_cast<cBackdropOverlay&>(*this), PICTURE_BAR)->Height * 0.8f;
    gGraphicsMan.SetDrawLayer(0x11);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    drawBar(BOX_FILLING, left, top, 348.0f, height);
    cFont* font = gApplication.getGame()->MenuFont;
    unsigned short text[256];
    float bottom = top + height;
    formatText(text, getUnquotedString(kOvSaveSaving), mActiveTitleString);
    float step = 348.0f / 15.0f;
    float width = font->textExtent(text, 0, 1.0f) * half;
    float x = 159.2f;
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    font->textShadowed(320.0f - width, 147.0f, text);
    gGraphicsMan.BoarderRenderSetTexture(-1, 1);
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 14; i++, x += step) {
        gShapeRenderer.drawLine(x, top + 0.5f, x, bottom - 1.0f);
    }
    float progress = mProgress;
    if (0.0f < progress) {
        gShapeRenderer.setColour(0.8f, 0.0f, 0.9f, 0.0f);
        drawBar(BOX_FILLING, left - 1.0f, top, step * 14.0f * progress + step, height);
    }
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    drawBar(BOX_FRAME, left, top - 0.5f, 348.0f, height);
    drawCardWarning();
}
#endif

INCLUDE_ASM("ui/overlayman", drawCardWarning__12cSaveOverlay);
#ifdef SKIP_ASM
// The flashing warning not to take the card out.
void cSaveOverlay::drawCardWarning()
{
    gGraphicsMan.SetDrawLayer(0x13);
    cTextBlock box;
    box.setFont(gApplication.getGame()->MenuFont);
    box.Centred = 1;
    box.RightAligned = 0;
    box.setRect(128.0f, 336.0f, 384.0f, 96.0f);
    box.addText(text(kOVDontRemoveCard));
    box.TextColour = tARGB(cMCOverlayManager::mFlash, 1.0f, 1.0f, 1.0f);
    box.draw();
}
#endif

INCLUDE_ASM("ui/overlayman", drawSaveScreen__12cSaveOverlay);
#ifdef SKIP_ASM
void getCardStatus(cPS2MemCard* card, unsigned short* name);
// Draws the save screen: the card's name, its saves with the chosen one behind a bar, and the three buttons.
void cSaveOverlay::drawSaveScreen()
{
    tARGB normal(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB faded(0.5f, 1.0f, 1.0f, 1.0f);
    tARGB chosen(1.0f, 1.0f, 0.8203125f, 0.0f);
    tARGB bar(0.7f, 40.0f / 256.0f, 75.0f / 256.0f, 200.0f / 256.0f);
    if (cMCOverlayManager::mState != kMCOverlay_Save) {
        normal = tARGB(1.0f, 0.4f, 0.4f, 0.4f);
        chosen = tARGB(0.4f, 1.0f, 0.8203125f, 0.0f);
        bar = tARGB(0.4f, 40.0f / 256.0f, 75.0f / 256.0f, 200.0f / 256.0f);
    }
    cFont* font = gApplication.getGame()->MenuFont;

    float x = 0.0f;
    float y = 48.0f;
    gGraphicsMan.SetDrawLayer(0xB);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gGraphicsMan.SetTextureClamp(GM_CLAMP_EDGE);
    gGraphicsMan.BoarderRenderSetTexture(-1, 1);
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    gShapeRenderer.drawRect(0.0f, 0.0f, 383.0f, y);
    gGraphicsMan.SetDrawLayer(0xC);
    gShapeRenderer.setColour(normal);
    gShapeRenderer.drawRect(0.0f, y, 512.0f, 1.0f);

    x = 256.0f;
    tOverlayPicture* edge = getOverlayPicture(this, PICTURE_BAR);
    drawPicture(this, PICTURE_LINE_END, x, y, PICTURE_MIRRORED | PICTURE_UPSIDE_DOWN | PICTURE_FROM_RIGHT,
                edge->Width, 1.0f);
    drawPicture(this, PICTURE_LINE_END, x, y, PICTURE_UPSIDE_DOWN, edge->Width, 1.0f);
    x = 384.0f; // (the lines below have their own 256)
    drawPicture(this, PICTURE_LINE_END, x, 49.0f, PICTURE_MIRRORED | PICTURE_FROM_BOTTOM | PICTURE_FROM_RIGHT,
                edge->Width, 1.0f);
    drawPicture(this, PICTURE_LINE_END, 385.0f, 49.0f, PICTURE_FROM_BOTTOM, edge->Width, 1.0f);
    drawPicture(this, PICTURE_LINE_END, 512.0f - edge->Width, y, PICTURE_MIRRORED | PICTURE_UPSIDE_DOWN |
                PICTURE_FROM_RIGHT, edge->Width, 1.0f);

    tARGB clear(0.0f, 1.0f, 1.0f, 1.0f);
    gGraphicsMan.BoarderRenderSetTexture(-1, 1);
    gShapeRenderer.drawLine(256.0f, y, 256.0f, 360.0f, normal, clear);
    gShapeRenderer.drawLine(385.0f, 0.0f, 385.0f, 43.2f);
    gShapeRenderer.drawLine(511.0f, y, 511.0f, 360.0f, normal, clear);

    gGraphicsMan.SetDrawLayer(0xD);
    font->textf(1.3f, 38.399998f, 19.2f, text(TitleText));

    // The results of these are not used.
    switch (cMCOverlayManager::mpMemCard->GetCardType(cMCOverlayManager::mpMemCard->Device)) {
    case kMemCardType_PS1:
        text(kOVMemDevicePS1);
        break;
    case kMemCardType_PS2:
        text(kOVMemDevice);
        break;
    case kMemCardType_PocketStation:
        text(kOVPocketStation);
        break;
    }
    x = 128.0f;
    unsigned short line[0x40];
    USTR_asciisprintf(line, "%s %d", text(kOVCardSlot), cMCOverlayManager::mpMemCard->Device + 1);
    float width = font->textExtent(line, 0, 1.0f);
    gShapeRenderer.setColour(normal);
    font->textShadowed(x - width * 0.5f, 67.2f, line);

    unsigned short name[0x80];
    getCardStatus(cMCOverlayManager::mpMemCard, name);
    width = font->textExtent(name, 0, 0.8f);
    gShapeRenderer.setColour(normal);
    font->textShadowed(0.8f, x - width * 0.5f, 91.2f, name);

    gGraphicsMan.SetDrawLayer(0xE);
    y = 168.0f;
    float step = 36.0f;
    unsigned short title[0x40];
    for (int i = 0; i < cMCOverlayManager::mpMemCard->MaxFiles; i++) {
        getSlotText(i, title);
        if (i == cMCOverlayManager::mFileCursor) {
            if (textLength(title)) {
                gGraphicsMan.SetDrawLayer(0xA);
                gGraphicsMan.BoarderRenderSetTexture(-1, 1);
                gShapeRenderer.setColour(bar);
                gShapeRenderer.drawRect(217.6f, y - 10.5599995f, 292.4f, 36.0f);
                gGraphicsMan.SetDrawLayer(0xE);
                gShapeRenderer.setColour(chosen);
            }
        }
        // (retail too sets this over the chosen colour)
        gShapeRenderer.setColour(normal);
        USTR_asciisprintf(line, "%d", i + 1);
        font->textShadowed(230.40001f, y, line);
        font->textShadowed(288.0f, y, title);
        y += step;
    }

    y = 340.8f;
    step = -2.0f;
    x = 531.2f;
    const unsigned short* first = text(kOVSave);
    const unsigned short* third = text(kOVCancel);
    const unsigned short* second = text(kOVDelete);
    gGraphicsMan.BoarderRenderSetTexture(-1, 1);
    float row = font->MaxCharHeight + 4.0f;
    float y1 = row + row + y;
    float y3 = row * 3.0f + y;
    float y2 = row * 4.0f + y;
    gShapeRenderer.setColour(cMCOverlayManager::mCanSaveTo ? normal : faded);
    font->textShadowed(x, y1, first);
    y1 += step;
    gShapeRenderer.setColour(cMCOverlayManager::mCanDelete ? normal : faded);
    font->textShadowed(x, y2, second);
    y2 += step;
    gShapeRenderer.setColour(cMCOverlayManager::mCanCancel ? normal : faded);
    font->textShadowed(x, y3, third);
    gShapeRenderer.setColour(cMCOverlayManager::mCanSaveTo ? normal : faded);
    y3 += step;
    x = 503.2f;
    drawPicture(this, PICTURE_X, x, y1, 0, 1.0f, 1.0f);
    gShapeRenderer.setColour(cMCOverlayManager::mCanDelete ? normal : faded);
    drawPicture(this, PICTURE_CIRCLE, x, y2, 0, 1.0f, 1.0f);
    gShapeRenderer.setColour(normal);
    drawPicture(this, PICTURE_TRIANGLE, x, y3, 0, 1.0f, 1.0f);

    if (cMCOverlayManager::mState != kMCOverlay_Save) {
        gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
        gGraphicsMan.BoarderRenderSetTexture(-1, 1);
        gShapeRenderer.setColour(0.8f, 0.0f, 0.0f, 0.0f);
        gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawQuestion__12cSaveOverlayPCUsT1T1i);
#ifdef SKIP_ASM
// 90.7%: float registers; retail computes the first answer's place before the box's last sums
// Draws a question in a box with up to two answers under it, each with its button's picture.
void cSaveOverlay::drawQuestion(const unsigned short* title, const unsigned short* yes, const unsigned short* no,
                                 int flag)
{
    gGraphicsMan.SetDrawLayer(0x12);
    cFont* font = gApplication.getGame()->MenuFont;
    float width = font->textExtent(title, 0, 1.0f);
    if (width < 200.0f) {
        width = 200.0f;
    } else if (width > 384.0f) {
        if (width > 512.0f) {
            width = 384.0f;
        } else {
            width = 256.0f;
        }
    }
    float boxWidth = width + 10.0f;
    float left = 320.0f - boxWidth * 0.5f;
    float top = 180.0f;
    float middle = left + boxWidth * 0.5f;
    cTextBlock text;
    text.setFont(font);
    text.setRect(left, top, boxWidth, 120.0f);
    text.Centred = 1;
    text.RightAligned = 0;
    if (title) {
        text.addText(title);
    }
    int lines = text.getNumLines();
    float lineHeight = font->MaxCharHeight;
    float boxHeight = (lines + 4.0f) * lineHeight;
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    drawBox(left - 30.0f, top - lineHeight * 1.5f, boxWidth + 60.0f, boxHeight);
    gGraphicsMan.SetDrawLayer(0x13);
    gGraphicsMan.SetBlendMode(2);
    text.draw();
    int yesPicture;
    int noPicture;
    if (flag) {
        yesPicture = 0x58;
        noPicture = 0x57;
    } else {
        yesPicture = 0x57;
        noPicture = 0x58;
    }
    float y;
    float buttonX;
    if (yes && no) {
        int noWidth = font->textExtent(no, 0, 1.0f);
        float gap = boxWidth * 0.13f;
        float side = boxWidth * 0.27f;
        float x = middle - (middle + gap + 24.0f + noWidth - (middle - side)) * 0.5f - (middle - side) + middle;
    ASSERT(noWidth >= 0);
        buttonX = x - side;
        y = top + boxHeight - font->MaxCharHeight * 3.5f;
    ASSERT(noWidth >= 0);
        drawPicture(this, yesPicture, buttonX, y, 0, 1.0f, 1.0f);
        float textY = y + 1.0f;
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        font->textShadowed(buttonX + 24.0f, textY, yes);
        buttonX = x + gap;
        drawPicture(this, noPicture, buttonX, y, 0, 1.0f, 1.0f);
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        font->textShadowed(buttonX + 24.0f, textY, no);
    } else if (yes || no) {
        const unsigned short* answer = no;
        if (yes) {
            answer = yes;
        }
        int answerWidth = font->textExtent(answer, 0, 1.0f);
        y = top + boxHeight - font->MaxCharHeight * 3.5f;
        buttonX = middle - (answerWidth + 24.0f) * 0.5f;
        drawPicture(this, yesPicture, buttonX, y, 0, 1.0f, 1.0f);
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        font->textShadowed(buttonX + 24.0f, y + 1.0f, answer);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawMessage__12cSaveOverlayPCUs);
#ifdef SKIP_ASM
// Draws a message in a box in the middle of the screen.
void cSaveOverlay::drawMessage(const unsigned short* message)
{
    gGraphicsMan.SetDrawLayer(0x12);
    cFont* font = gApplication.getGame()->MenuFont;
    float width = 0.0f;
    if (message) {
        width += font->textExtent(message, 0, 1.0f);
    }
    if (width < 200.0f) {
        width = 200.0f;
    } else if (width > 384.0f) {
        if (width > 512.0f) {
            width = 384.0f;
        } else {
            width = 320.0f;
        }
    }
    float boxWidth = width + 10.0f;
    float left = 320.0f - boxWidth * 0.5f;
    float top = 180.0f;
    cTextBlock text;
    text.setFont(font);
    text.setRect(left, top, boxWidth, 120.0f);
    text.Centred = 1;
    text.RightAligned = 0;
    if (message) {
        text.addText(message);
    }
    int lines = text.getNumLines();
    float lineHeight = font->MaxCharHeight;
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    drawBox(left - 30.0f, top - lineHeight * 1.5f, boxWidth + 60.0f, (lines + 3.0f) * lineHeight);
    // Has no effect: retail still has the corner in use here, which decides the order of the sums above.
    if (left < top) {
        width = 0.0f;
    }
    text.draw();
}
#endif

// The static initialiser: builds the file's copies of the colours of ui/overlaytextcolours.h.
INCLUDE_ASM("ui/overlayman", _GLOBAL_$I$_$_14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", overlaySetColour__9c2DRenderRC5tARGB);
#ifdef SKIP_ASM
void c2DRender::overlaySetColour(const tARGB& colour)
{
    setColourValues(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("ui/overlayman", overlaySetTexture);
#ifdef SKIP_ASM
// Copies of cGraphicsMan's inline forwarders (they belong in render/graphicsman.h).
extern "C" void overlaySetTexture(cGraphicsMan* graphics, int textureId, int context)
{
    if (textureId < 0) {
        gPS2GraphicsMan.SetTexture(-1, context);
    } else {
        gPS2GraphicsMan.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", overlaySetTextureClamp);
#ifdef SKIP_ASM
extern "C" void overlaySetTextureClamp(cGraphicsMan* graphics, int value)
{
    gPS2GraphicsMan.SetTextureClamp(value, 1);
}
#endif

INCLUDE_ASM("ui/overlayman", overlaySetDrawLayer);
#ifdef SKIP_ASM
extern "C" void overlaySetDrawLayer(cGraphicsMan* graphics, int layer)
{
    gPS2GraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("ui/overlayman", overlaySetPixelTest);
#ifdef SKIP_ASM
extern "C" void overlaySetPixelTest(cGraphicsMan* graphics, int value, int value2, float f)
{
    gPS2GraphicsMan.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("ui/overlayman", overlaySetDepthMask);
#ifdef SKIP_ASM
extern "C" void overlaySetDepthMask(cGraphicsMan* graphics, int value)
{
    gPS2GraphicsMan.SetDepthMask(value, 1);
}
#endif

INCLUDE_ASM("ui/overlayman", overlaySetBlendMode);
#ifdef SKIP_ASM
extern "C" void overlaySetBlendMode(cGraphicsMan* graphics, int value)
{
    gPS2GraphicsMan.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("ui/overlayman", overlayPopViewport);
#ifdef SKIP_ASM
extern "C" void overlayPopViewport(cGraphicsMan* graphics)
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

INCLUDE_ASM("ui/overlayman", overlaySetViewportPerspective);
#ifdef SKIP_ASM
extern "C" void overlaySetViewportPerspective(cGraphicsMan* graphics, float a, float b, float c)
{
    cGraphicsMan::tView& view = graphics->ViewportStack[graphics->mViewportStackIdx];
    view.IsOrthographic = 0;
    view.ZNear = b;
    view.ZFar = c;
    view.Fov = a;
    gPS2GraphicsMan.SetViewportPerspective(view.X, view.Y, view.W, view.H, b, c, a);
}
#endif

INCLUDE_ASM("ui/overlayman", overlaySetViewportWindow);
#ifdef SKIP_ASM
extern "C" void overlaySetViewportWindow(cGraphicsMan* graphics, float x, float y, float w, float h)
{
    graphics->ViewportStack[graphics->mViewportStackIdx].X = x;
    graphics->ViewportStack[graphics->mViewportStackIdx].Y = y;
    graphics->ViewportStack[graphics->mViewportStackIdx].W = w;
    graphics->ViewportStack[graphics->mViewportStackIdx].H = h;
    gPS2GraphicsMan.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("ui/overlayman", _$_24cLessonControllerOverlay);

INCLUDE_ASM("ui/overlayman", __24cLessonControllerOverlay);

INCLUDE_ASM("ui/overlayman", _$_14cLessonOverlay);

INCLUDE_ASM("ui/overlayman", __14cLessonOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cBlackFadeOverlay);

INCLUDE_ASM("ui/overlayman", __17cBlackFadeOverlay);

INCLUDE_ASM("ui/overlayman", onShow__20cPopAsyncLoadOverlayi);

INCLUDE_ASM("ui/overlayman", _$_20cPopAsyncLoadOverlay);

INCLUDE_ASM("ui/overlayman", __20cPopAsyncLoadOverlay);

INCLUDE_ASM("ui/overlayman", isPerView__17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", getPopFinishOverlay__17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", __17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cCountdownOverlay);

INCLUDE_ASM("ui/overlayman", __17cCountdownOverlay);

INCLUDE_ASM("ui/overlayman", callbackWriteFailed__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::callbackWriteFailed()
{
}
#endif

INCLUDE_ASM("ui/overlayman", callbackWriteEnd__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::callbackWriteEnd()
{
}
#endif

INCLUDE_ASM("ui/overlayman", callbackWriteUpdate__17cPauseMenuOverlayi);
#ifdef SKIP_ASM
int cPauseMenuOverlay::callbackWriteUpdate(int remaining)
{
    return 0;
}
#endif

INCLUDE_ASM("ui/overlayman", callbackWriteStart__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::callbackWriteStart()
{
    SettingsWriteStart();
}
#endif

INCLUDE_ASM("ui/overlayman", getPauseMenuOverlay__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", _$_16cUnlockedOverlay);

INCLUDE_ASM("ui/overlayman", _$_16cNextRaceOverlay);

INCLUDE_ASM("ui/overlayman", _$_21cHiScoreRecordOverlay);

INCLUDE_ASM("ui/overlayman", _$_20cViewHiScoresOverlay);

INCLUDE_ASM("ui/overlayman", __20cViewHiScoresOverlayi);

INCLUDE_ASM("ui/overlayman", callbackWriteFailed__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::callbackWriteFailed()
{
}
#endif

INCLUDE_ASM("ui/overlayman", callbackWriteEnd__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::callbackWriteEnd()
{
}
#endif

INCLUDE_ASM("ui/overlayman", callbackWriteUpdate__19cRaceResultsOverlayi);
#ifdef SKIP_ASM
int cRaceResultsOverlay::callbackWriteUpdate(int remaining)
{
    return 0;
}
#endif

INCLUDE_ASM("ui/overlayman", callbackWriteStart__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::callbackWriteStart()
{
    SettingsWriteStart();
}
#endif

INCLUDE_ASM("ui/overlayman", getRaceResultsOverlay__19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", _$_19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", setColumnAlign__15cResultsOverlayi13tResultsAlign);

INCLUDE_ASM("ui/overlayman", setColumnWidth__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", setColumnX__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", setRowHeight__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", _$_15cResultsOverlay);

INCLUDE_ASM("ui/overlayman", getInput__12cSaveOverlay);
#ifdef SKIP_ASM
// The buttons just pressed on the active pad.
int cSaveOverlay::getInput()
{
    ASSERT(gOverlayInputPad);
    return takePressed(gOverlayInputPad);
}
#endif

INCLUDE_ASM("ui/overlayman", isSaving__12cSaveOverlay);
#ifdef SKIP_ASM
bool cSaveOverlay::isSaving()
{
    return SaveState == SAVE_RUNNING;
}
#endif

INCLUDE_ASM("ui/overlayman", setTitleText__12cSaveOverlayi);
#ifdef SKIP_ASM
// The number of the text above the dialogue.
void cSaveOverlay::setTitleText(int arg)
{
    TitleText = arg;
}
#endif

INCLUDE_ASM("ui/overlayman", _$_12cSaveOverlay);

INCLUDE_ASM("ui/overlayman", _$_16cBackdropOverlay);

INCLUDE_ASM("ui/overlayman", isPerView__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", onHide__14cScreenOverlayi);

INCLUDE_ASM("ui/overlayman", onShow__14cScreenOverlayi);

INCLUDE_ASM("ui/overlayman", updateOverlay__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", renderFront__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", renderBack__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", restoreFlags__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", saveFlags__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", getPopFinishOverlay__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", getRaceResultsOverlay__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", getPauseMenuOverlay__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", getReplayOverlay__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", _$_14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", getMemCardStatus);
#ifdef SKIP_ASM
// Writes what the card is doing into text.
extern "C" void getMemCardStatus(cPS2MemCard* card, unsigned short* text)
{
    card->GetStatus(card->Device, text);
}
#endif

INCLUDE_ASM("ui/overlayman", overlayFreeArray__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete[]).
void overlayFreeArray(void* block)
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

INCLUDE_ASM("ui/overlayman", overlaySetColourValues);
#ifdef SKIP_ASM
extern "C" void overlaySetColourValues(float* colour, float a, float r, float g, float b)
{
    ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
    colour[0] = a;
    colour[1] = r;
    colour[2] = g;
    colour[3] = b;
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
unsigned short gViewPopText[2][16] = { 0 };

tPopLine gPopLines[2][6] = { { { PICTURE_DIGIT_0 } } };

const unsigned short* gHUDDetailTexts[4] = { 0 };

const unsigned short* gUnlockedTextsPlural[12] = { 0 };

const unsigned short* gUnlockedTexts[12] = { 0 };

const unsigned short* gNextRaceTitles[4] = { 0 };

const unsigned short* gRaceResultsTitles[4] = { 0 };

const unsigned short* gHiScoreColumnTitles[4] = { 0 };

char gNameEntryCharacters[48] = { 0 };

tResultsRider gResultsRiders[4] = { 0 };

tResultsAlign gResultsColumnAlign[8] = { kResultsAlignLeft };

tBool gResultsColumnUsesMenuFont[8] = { kFalse };

tResultsColour gResultsColumnColours[8] = { kResultsColourYellow };

tResultsColour gResultsRowColours[16] = { kResultsColourYellow };

float gResultsRowPositions[18] = { 0 };

float gResultsColumnPositions[10] = { 0 };

unsigned short gResultsCells[8][16][0x40] = { 0 };

unsigned short gResultsHeadings[8][0x40] = { 0 };

unsigned short gResultsTitle[64] = { 0 };

tDigitShape gAltDigitShapes[10] = { 0 };

tDigitShape gDigitShapes[10] = { 0 };

tOverlayPicture gOverlayPictures[kNumOverlayPictures] = { 0 };

const tPopLine kPlace1PopLines[3] = { { PICTURE_DIGIT_1, 0.0f, 1.0f, 1.0f }, { PICTURE_ST, 0.0f, 1.0f, 1.0f },
    { PICTURE_LIST_END, 0.0f, 1.0f, 1.0f } };

const tPopLine kPlace2PopLines[3] = { { PICTURE_DIGIT_2, 0.0f, 1.0f, 1.0f }, { PICTURE_ND, 0.0f, 1.0f, 1.0f },
    { PICTURE_LIST_END, 0.0f, 1.0f, 1.0f } };

const tPopLine kPlace3PopLines[3] = { { PICTURE_DIGIT_3, 0.0f, 1.0f, 1.0f }, { PICTURE_RD, 0.0f, 1.0f, 1.0f },
    { PICTURE_LIST_END, 0.0f, 1.0f, 1.0f } };

const tPopLine kPlace4PopLines[3] = { { PICTURE_DIGIT_4, 0.0f, 1.0f, 1.0f }, { PICTURE_TH, 0.0f, 1.0f, 1.0f },
    { PICTURE_LIST_END, 0.0f, 1.0f, 1.0f } };

const tPopLine kPlace5PopLines[3] = { { PICTURE_DIGIT_5, 0.0f, 1.0f, 1.0f }, { PICTURE_TH, 0.0f, 1.0f, 1.0f },
    { PICTURE_LIST_END, 0.0f, 1.0f, 1.0f } };

const tPopLine kPlace6PopLines[3] = { { PICTURE_DIGIT_6, 0.0f, 1.0f, 1.0f }, { PICTURE_TH, 0.0f, 1.0f, 1.0f },
    { PICTURE_LIST_END, 0.0f, 1.0f, 1.0f } };

const tPopLine* kPlacePopLines[6] = { kPlace1PopLines, kPlace2PopLines, kPlace3PopLines, kPlace4PopLines,
    kPlace5PopLines, kPlace6PopLines };

const unsigned short* gNameEntryButtonTexts[2] = { 0 };

const unsigned short* gHiScoreTitles[2] = { 0 };

int gCoursePictures[12] = {
    PICTURE_SNOWDREAM,      PICTURE_MESABLANCA,   PICTURE_NO_COURSE,     PICTURE_PIPEDREAM,
    PICTURE_TOKYO_MEGAPLEX, PICTURE_ELYSIUM_ALPS, PICTURE_ALOHA_ICE_JAM, PICTURE_NO_COURSE,
    PICTURE_MERQURY_CITY,   PICTURE_NO_COURSE,    PICTURE_NO_COURSE,
};

// Nothing in the program refers to these grades.
const char* kGradeNames[7] = { "A", "B", "C", "D", "E", "F", "G" };
#endif

#ifdef SKIP_ASM
// The unit's small variables.
cPadDevice* gOverlayInputPad = 0;
float gResultsHeadingY = 0;
const unsigned short* gCancelText = 0;
const unsigned short* gNoText = 0;
const unsigned short* gYesText = 0;
const unsigned short* gSaveBeforeExitText = 0;
const unsigned short* gAreYouSureText = 0;
#endif

#ifdef SKIP_ASM
const int kNextRaceDescriptions[4] = { kOVWCRaceQFDesc, kOVWCRaceQFDesc, kOVWCRaceSFDesc, kOVWCRaceFDesc };
const int kGoalMedalPictures[3] = { PICTURE_MEDAL_GOLD, PICTURE_MEDAL_SILVER, PICTURE_MEDAL_BRONZE };

const tPopLine kMedalPopLines[3] = {
    { PICTURE_MEDAL_GOLD, -3.0f, 1.0f, 1.0f },
    { PICTURE_MEDAL_SILVER, -3.0f, 1.0f, 1.0f },
    { PICTURE_MEDAL_BRONZE, -3.0f, 1.0f, 1.0f },
};

const tPopLine kPlaceWordPopLines[3] = {
    { PICTURE_SPACE, 0.0f, 1.0f, 1.0f },
    { PICTURE_PLACE, 0.0f, 1.0f, 1.0f },
    { PICTURE_LIST_END, 0.0f, 1.0f, 1.0f },
};

const int kMedalPictures[3] = { PICTURE_MEDAL_GOLD, PICTURE_MEDAL_SILVER, PICTURE_MEDAL_BRONZE };

const float kWinnerPictureX[6] = { 130.0f, 380.0f };
#endif
