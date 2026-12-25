// The user interface: the screen overlays and the manager that owns them (SSX Tricky's unit ui/overlayman).
// Drafts under `#if 0` are SSX Tricky's source, to be rewritten against this game's layouts.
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
#include "render/unknown295e90.h"
#include "render/unknown337fe8.h"
#include "sound/bxaudio.h"
#include "render/bxps2tex.h"
#include "util/bxps2memcard.h"
#include "realmem.h"
#include "replay/replay.h"
#include "ui/textblock.h"
#include "bx/bxutil.h"
#include "main/gametable.h"
#include <string.h>

extern cGameData gGameData;

extern cPadCache gPadCache;
extern cBXAudio* gpBXAudio;
extern float D_002C5218;
extern float gResultsHeadings[];
extern float gResultsCells[];
extern int gResultsText[];
extern c2DRender gShapeRenderer;

extern "C" {
void* func_00237408(const char* file, int flags); // opens a shape file
extern "C" SHAPE* func_0023BFF0(void* file, const char* name); // finds a shape in a shape file
// Gives the display its textures (unwritten; 0x1A3D20).
void func_001A3D20(cScreenOverlay* hud, int numb, int num2, int blay, int tlay, int trak, int bost, int wrm1, int wrm2,
                   int wrm3);
void func_00104978(cBoarder* boarder);
void func_00131958(cUnknown295E90* graphics, float a, float b, float c);
}

// Views of classes whose headers still have SSX Tricky's layout: only the members read here.
struct tOverlayAIView {
    /* 0x00 */ char Unknown00[0x14];
    /* 0x14 */ float Time;
    /* 0x18 */ char Unknown18[0xC];
    /* 0x24 */ int State;
};
struct tOverlayWorldView {
    /* 0x000 */ char Unknown000[0x438];
    /* 0x438 */ int Unknown438;
};
struct tOverlayPadView {
    /* 0x00 */ void* Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Previous; // the buttons already seen
    /* 0x0C */ int Buttons;  // the buttons held
    /* 0x10 */ char Unknown10[0x18];
    /* 0x28 */ int Unknown28;

    int takePressed() // descriptive name (an inline of the original, inferred)
    {
        int pressed = Buttons & ~Previous;
        Unknown28 = 0;
        return pressed;
    }
};

// A picture's record (descriptive name). Size 0x20.
struct tOverlayPicture {
    int Unknown00;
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
extern unsigned short gResultsTitle[];
extern const unsigned short* D_002C521C;
extern const unsigned short* D_002C5220;
extern const unsigned short* D_002C5224;
extern const unsigned short* D_002C5228;
extern const unsigned short* D_002C522C;
extern int gResultsColumnColours[];
extern int gResultsRowColours[];
extern int D_0027B810[];
extern const unsigned short* gPauseOptionTexts[];
extern const unsigned short* gHiScoreTitles[];
extern const unsigned short* gHiScoreColumnTitles[];
extern const unsigned short* gNextRaceTitles[];
// The result screens' texts (descriptive names).
extern const unsigned short* gRaceResultsTitles[];
extern const unsigned short* gUnlockedTexts[];
extern const unsigned short* gUnlockedTextsPlural[];
extern const unsigned short* D_002C5208[];
extern char gNameEntryCharacters[];
// A rider's line of the race results (0x78 bytes).
struct tResultsName {
    /* 0x00 */ int Index;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ char Unknown08[0x70];
};
extern tResultsName gResultsRiders[];
extern "C" void func_0025C0C8(char* dest, const char* src, int size);
extern int D_002B6440[];
extern int D_002B6418[];   // the pictures of the three medals (descriptive names)
extern float D_002B6428[]; // and their places
extern "C" void func_001AB870(); // draws the line that divides the result screens
extern int D_002B6450[];
// A rider of the next race's settings and the sub-object of the settings that lists them (descriptive names).
struct tNextRaceRider {
    char Name[0x50];
    signed char Unknown50;
    char Unknown51[0x17];
};
struct tNextRaceSettings {
    int Count;
    char Unknown004[4];
    tNextRaceRider Riders[6];
    char Unknown278[0x278 - 8 - 6 * 0x68];
    int Mode;
};
extern cGameData gGameData;

class cUnknownTextTable;
const unsigned short* func_00234E80(cUnknownTextTable* table, int id); // the text of a string id
unsigned short* func_0019A7F8(unsigned short* dest, const unsigned short* src); // copies a 16-bit string
float fSin(float angle);
void formatText(unsigned short* dest, const unsigned short* format, ...);
void func_0019A8F0(unsigned short* dest, const char* format, ...);
unsigned short* widenText(unsigned short* dest, const char* src);
int textLength(const unsigned short* text); // the length of a 16-bit string
// Descriptive name: the text of a string id from the application's table.
static inline const unsigned short* text(int id)
{
    return func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), id);
}

// Retail takes the slot's address before it looks up the string.
#define ADD_PROMPT(type, label) (Prompts[NumPrompts].set(type, label), NumPrompts++)

extern "C" {
tOverlayPicture* getOverlayPicture(cScreenOverlay* overlay, int index);
void drawPopLines(cScreenOverlay* overlay, tPopLine* lines, int flags, float x, float y);
void func_001AAED0(cBackdropOverlay* overlay, int index);
void drawDialogue(cBackdropOverlay* overlay, void* title, const unsigned short** texts, int count, int selected, int y);
void drawPicture(cScreenOverlay* overlay, int picture, int flags, float x, float y, float width, float height);
void drawNumber(cScreenOverlay* overlay, int font, int value, int flags, float x, float y, float width, float height,
                   float drop);
}

// Descriptive name: whether the replay (its state at 0x18) is being watched.
static inline bool isReplayShown(const cReplay* replay)
{
    int state = *reinterpret_cast<const int*>(reinterpret_cast<const char*>(replay) + 0x18);
    return state && state < 10;
}


static inline tNextRaceSettings& nextRaceSettings(char* settings) // descriptive name
{
    return *reinterpret_cast<tNextRaceSettings*>(settings + 0x1278);
}

static inline void setPauseItem(tPauseMenuItem& item, int type, const unsigned short* label) // descriptive name
{
    item.Type = type;
    item.Unknown14 = label;
    item.Unknown04 = 0.0f;
    item.Max = 0;
    item.Value = 0;
    item.Wraps = 0;
}

// Descriptive names (header inlines of the original, inferred).
static inline bool IsActive04(const cScreenOverlay* overlay) { return overlay->Flags && overlay->BlocksInput; }
static inline bool IsActive08(const cScreenOverlay* overlay) { return overlay->Flags && overlay->PausesGame; }
// Descriptive name: a member of an overlay whose layout is not declared yet, by its offset.
#define FIELD(type, offset) (*reinterpret_cast<type*>(reinterpret_cast<char*>(this) + (offset)))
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
// Writes a time in hundredths of a second as text: a fixed text for 50000, another for a negative time.
void formatTime(int time, unsigned short* out)
{
    if (time == 50000) {
        formatText(out, text(0));
    } else if (time < 0) {
        formatText(out, text(1));
    } else if (time > 359999) {
        widenText(out, "59:59.99");
    } else {
        int seconds = time / 100;
        time %= 100;
        int minutes = seconds / 60;
        seconds -= minutes * 60;
        func_0019A8F0(out, "%d:%02d.%02d", minutes, seconds, time);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawWrappedText__FPCcffffRC5tARGBi);
#ifdef SKIP_ASM
// 91.0%: checked against the assembly; 20 bytes longer, in the loop that looks for the next space
// Draws a text in lines of at most width, broken at the spaces and centred on x, in the title font (flag 4: the
// menu font). Flag 1: a text that fits in one line is centred too; flag 2: y is the bottom of the text.
extern "C" char* libc__strcpy_newlib_(char* dest, const char* source);
void drawWrappedText(const char* text, float x, float y, float width, float scale, const tARGB& colour, int flags)
{
    cFont* font;
    if (flags & 4) {
        font = D_002852F8.getGame()->MenuFont;
    } else {
        font = D_002852F8.getGame()->TitleFont;
    }
    gShapeRenderer.setColour(colour);
    float textWidth = font->textExtent(text, 0, scale);
    if (textWidth <= width) {
        if (flags & 1) {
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
        while (*current != ' ' && *current != 0) {
            current++;
        }
        int extent;
        if (*current == 0) {
            extent = font->textExtent(line, 0, scale);
        } else {
            *current = 0;
            extent = font->textExtent(line, 0, scale);
            *current = ' ';
        }
        float lineWidth = extent;
        if (width < lineWidth) {
            ASSERT(*space);
            height += lineHeight;
            *end = space;
            line = space + 1;
            end++;
        }
        space = current;
        if (*current == 0) {
            *end = current;
            if (flags & 2) {
                y -= height;
            }
            break;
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
cOverlayMan::cOverlayMan(int bucket) : cBxObjNode(bucket)
{
    Items[0] = new ("Overlays", 0) cHUDOverlay;
    Items[0]->SetUnknown04(false, false);
    Items[1] = new ("Overlays", 0) cRaceResultsOverlay;
    Items[1]->SetUnknown04(true, false);
    Items[2] = new ("Overlays", 0) cHiScoreRecordOverlay;
    Items[2]->SetUnknown04(true, false);
    Items[3] = new ("Overlays", 0) cNextRaceOverlay;
    Items[3]->SetUnknown04(false, false);
    Items[4] = new ("Overlays", 0) cCountdownOverlay;
    Items[4]->SetUnknown04(false, false);
    Items[5] = new ("Overlays", 0) cReplayControlOverlay;
    Items[5]->SetUnknown04(false, false);
    Items[6] = new ("Overlays", 0) cPauseMenuOverlay;
    Items[6]->SetUnknown04(true, true);
    Items[7] = new ("Overlays", 0) cPopFinishOverlay;
    Items[7]->SetUnknown04(false, false);
    Items[8] = new ("Overlays", 0) cPopAsyncLoadOverlay;
    Items[8]->SetUnknown04(false, false);
    Items[9] = new ("Overlays", 0) cReplayOverlay;
    Items[9]->SetUnknown04(false, true);
    Items[10] = new ("Overlays", 0) cLessonOverlay;
    Items[10]->SetUnknown04(true, false);
    Items[11] = new ("Overlays", 0) cViewHiScoresOverlay;
    Items[11]->SetUnknown04(true, false);
    Items[12] = new ("Overlays", 0) cBlackFadeOverlay;
    Items[12]->SetUnknown04(false, false);
    Items[13] = new ("Overlays", 0) cUnlockedOverlay;
    Items[13]->SetUnknown04(true, false);
    Items[14] = new ("Overlays", 0) cLessonControllerOverlay;
    Items[14]->SetUnknown04(false, false);
    void* file = func_00237408("data/textures/hud.ssh", 0x10);
    ASSERT(file);
    int numb = D_00295E90.func_001BE538(func_0023BFF0(file, "numb"), "numb", 0);
    int num2 = D_00295E90.func_001BE538(func_0023BFF0(file, "num2"), "num2", 0);
    int blay = D_00295E90.func_001BE538(func_0023BFF0(file, "blay"), "blay", 0);
    int tlay = D_00295E90.func_001BE538(func_0023BFF0(file, "tlay"), "tlay", 0);
    int trak = D_00295E90.func_001BE538(func_0023BFF0(file, "trak"), "trak", 0);
    int bost = D_00295E90.func_001BE538(func_0023BFF0(file, "bost"), "bost", 0);
    if (D_002852F8.getGame()->LessonMan) {
        void* warmup;
        int wrm1;
        int wrm2;
        int wrm3;
        warmup = func_00237408("data/textures/warmup.ssh", 0x10);
        ASSERT(warmup);
        wrm1 = D_00295E90.func_001BE538(func_0023BFF0(warmup, "wrm1"), "wrm1", 0);
        wrm2 = D_00295E90.func_001BE538(func_0023BFF0(warmup, "wrm2"), "wrm2", 0);
        wrm3 = D_00295E90.func_001BE538(func_0023BFF0(warmup, "wrm3"), "wrm3", 0);
        func_001A3D20(Items[0], numb, num2, blay, tlay, trak, bost, wrm1, wrm2, wrm3);
        REAL__MEM_free(warmup);
    } else {
        func_001A3D20(Items[0], numb, num2, blay, tlay, trak, bost, -1, -1, -1);
    }
    REAL__MEM_free(file);
}
#endif

INCLUDE_ASM("ui/overlayman", _$_11cOverlayMan);
#ifdef SKIP_ASM
cOverlayMan::~cOverlayMan()
{
    for (int i = 0; i < 15; i++) {
        if (Items[i]) {
            Items[i]->hide(-1);
            delete Items[i];
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", hideAll__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::hideAll()
{
    for (int i = 0; i < 15; i++) {
        Items[i]->hide(-1);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", isInputBlocked__11cOverlayMan);
#ifdef SKIP_ASM
bool cOverlayMan::isInputBlocked()
{
    for (int i = 0; i < 15; i++) {
        if (IsActive04(Items[i])) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/overlayman", isGamePaused__11cOverlayMan);
#ifdef SKIP_ASM
bool cOverlayMan::isGamePaused()
{
    for (int i = 0; i < 15; i++) {
        if (IsActive08(Items[i])) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/overlayman", showOverlay__11cOverlayManii);
#ifdef SKIP_ASM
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
void cOverlayMan::setActivePad(int pad)
{
    gOverlayInputPad = gPadCache.GetPad(pad);
}
#endif

#ifdef SKIP_ASM
extern "C" void renderBackForView(cScreenOverlay* overlay);
extern "C" void renderFrontForView(cScreenOverlay* overlay);
extern "C" void PopViewport(cUnknown295E90* manager);
#endif

INCLUDE_ASM("ui/overlayman", render__11cOverlayMan);
#ifdef SKIP_ASM
// Draws every overlay over the screen: the first layers, then the second ones.
void cOverlayMan::render()
{
    int layer = D_002913B0.Unknown14;
    cUnknown295E90& graphics = D_00295E90;
    ASSERT(graphics.View < 3);
    graphics.Views[graphics.View + 1] = graphics.Views[graphics.View];
    graphics.View++;
    graphics.setOrtho(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    graphics.Unknown3D4->identity();
    D_002913B0.setView(*graphics.Unknown3D4);
    D_00295E90.func_0011ED48(0);
    gShapeRenderer.Depth = 0.15f;
    D_00295E90.func_0011ED38(1);
    D_00295E90.SetPixelTest(2, 2, 0.08f);
    for (int i = 0; i < 15; i++) {
        D_00295E90.SetDrawLayer(4);
        renderBackForView(Items[i]);
    }
    for (int j = 0; j < 15; j++) {
        D_00295E90.SetDrawLayer(9);
        renderFrontForView(Items[j]);
    }
    PopViewport(&D_00295E90);
    D_00295E90.SetPixelTest(1, 2, 0.08f);
    D_00295E90.func_0011ED38(0);
    D_00295E90.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("ui/overlayman", update__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::update()
{
    for (int i = 0; i < 15; i++) {
        if (Items[i]->Flags) {
            Items[i]->updateOverlay();
        }
    }
    func_00104978(D_002852F8.getGame()->getRider(0));
}
#endif

INCLUDE_ASM("ui/overlayman", saveAllFlags__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::saveAllFlags()
{
    for (int i = 0; i < 15; i++) {
        Items[i]->saveFlags();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", restoreAllFlags__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::restoreAllFlags()
{
    for (int i = 0; i < 15; i++) {
        Items[i]->restoreFlags();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", getReplayOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cReplayOverlay* cOverlayMan::getReplayOverlay()
{
    return Items[9]->getReplayOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getPopFinishOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cPopFinishOverlay* cOverlayMan::getPopFinishOverlay()
{
    return Items[7]->getPopFinishOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getReplayControlOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::getReplayControlOverlay()
{
    return Items[5];
}
#endif

INCLUDE_ASM("ui/overlayman", getLessonOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::getLessonOverlay()
{
    return Items[10];
}
#endif

INCLUDE_ASM("ui/overlayman", getLessonControllerOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::getLessonControllerOverlay()
{
    return Items[14];
}
#endif

INCLUDE_ASM("ui/overlayman", getPauseMenuOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cPauseMenuOverlay* cOverlayMan::getPauseMenuOverlay()
{
    return Items[6]->getPauseMenuOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getRaceResultsOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cRaceResultsOverlay* cOverlayMan::getRaceResultsOverlay()
{
    return Items[1]->getRaceResultsOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", show__14cScreenOverlayi);
#ifdef SKIP_ASM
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
extern "C" void PopViewport(cUnknown295E90* manager); // goes back to the view before
extern "C" void drawPictureBox(cScreenOverlay* overlay, float x, float y, float width, float height);
void formatText(unsigned short* dest, const unsigned short* format, ...);
extern unsigned short gResultsTitle[];
extern int gResultsColumnColours[];
extern int gResultsRowColours[];
extern const unsigned short* gHiScoreTitles[];
extern char gNameEntryCharacters[];
extern const char D_002C50D0[];
extern "C" int addResultRows(cRaceResultsOverlay* overlay, tResultsName* rider, int column);
// A table's five records and whether its scores are times, and one table with a record to name (descriptive names).
struct tHiScore {
    /* 0x00 */ char Name[0x10];
    /* 0x10 */ int Character;
    /* 0x14 */ int Score;
};
struct tHiScoreView {
    char Unknown00[0x7C];
    int IsTime;
};
struct tNewRecord {
    /* 0x0 */ int Index;
    /* 0x4 */ int Unknown4;
    /* 0x8 */ tHiScore* Records;
    /* 0xC */ tHiScore* New;
};
extern tNewRecord gNewRecords[];
extern char gRiderRecords[];
extern unsigned short gResultsScoreHeading[];
int textLength(const unsigned short* text);
extern const char D_002C51A0[], D_002C51A8[], D_002C51B0[], D_002C51B8[], D_002C51C0[], D_002C51C8[], D_002C51D0[],
    D_002C51D8[], D_002C51E0[], D_002C51E8[], D_002C51F0[];
extern int D_0028AD68[];
const unsigned short* func_0019A998(int id);
extern int D_0027BC0C[];
extern unsigned short gResultsColumn1[];
extern unsigned short gResultsColumn2[];
extern unsigned short gResultsColumn3[];
// Descriptive name (an inline of the original, inferred): a flat 640 by 480 view over the whole screen.
static inline void pushScreenView(cUnknown295E90& graphics)
{
    ASSERT(graphics.View < 3);
    graphics.Views[graphics.View + 1] = graphics.Views[graphics.View];
    graphics.View++;
    float origin = 0.0f;
    graphics.SetViewportWindow(origin, origin, D_002913B0.Unknown240, D_002913B0.Unknown244);
    graphics.setOrtho(origin, origin, 640.0f, 480.0f, origin, 1000.0f);
}
// 81.0%: checked against the assembly; retail keeps the 0.0f in a saved register and takes the view's address into
// other registers
// Draws an overlay: over the whole screen, after the last view, when all of its requests are set; otherwise in the
// view its requests name.
extern "C" void renderBackForView(cScreenOverlay* overlay)
{
    int flags = overlay->Flags;
    if (flags == 0) {
        return;
    }
    cGame* game = D_002852F8.getGame();
    int view = game->CurrentView;
    if (flags == 0xFFFFFFFFu) {
        if (view == game->NumViews - 1) {
            pushScreenView(D_00295E90);
            overlay->renderBack();
            PopViewport(&D_00295E90);
        }
    } else if (flags >> view & 1) {
        overlay->renderBack();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFrontForView);
#ifdef SKIP_ASM
// 81.0%: checked against the assembly; as renderBackForView
// Draws the second layer of an overlay: over the whole screen, after the last view, when all of its requests are set; otherwise in the
// view its requests name.
extern "C" void renderFrontForView(cScreenOverlay* overlay)
{
    int flags = overlay->Flags;
    if (flags == 0) {
        return;
    }
    cGame* game = D_002852F8.getGame();
    int view = game->CurrentView;
    if (flags == 0xFFFFFFFFu) {
        if (view == game->NumViews - 1) {
            pushScreenView(D_00295E90);
            overlay->renderFront();
            PopViewport(&D_00295E90);
        }
    } else if (flags >> view & 1) {
        overlay->renderFront();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3D20);
#ifdef SKIP_ASM
// 68.8%: the three tables it writes are retail's byte for byte (the two compiled functions were interpreted side by
// side); retail reaches the table through other base registers and keeps other constants in registers

// Descriptive name (an inline of the original, inferred: retail builds every picture in one place on the stack, cleared
// first, and copies it into the table).
static inline void setPicture(int index, int texture, float width, float height, float top, float left, float right,
                              float bottom)
{
    tOverlayPicture picture;
    memset(&picture, 0, sizeof(picture));
    picture.Unknown00 = index;
    picture.TextureId = texture;
    picture.Width = width;
    picture.Height = height;
    picture.TexTop = top;
    picture.TexLeft = left;
    picture.TexRight = right;
    picture.TexBottom = bottom;
    gOverlayPictures[index] = picture;
}

// Fills the table of the display's pictures: size, texture and where in the texture (in 255ths). The arguments after
// hud (which is not used) are the textures.
extern "C" void func_001A3D20(cScreenOverlay* hud, int numb, int num2, int blay, int tlay, int trak, int bost, int wrm1,
                              int wrm2, int wrm3)
{
    setPicture(0, numb, 40.0f, 45.0f, 45.0f / 255.0f, 80.0f / 255.0f, 119.0f / 255.0f, 89.0f / 255.0f);
    setPicture(1, numb, 19.0f, 45.0f, 0.0f, 1.0f / 255.0f, 19.0f / 255.0f, 44.0f / 255.0f);
    setPicture(2, numb, 39.0f, 45.0f, 0.0f, 20.0f / 255.0f, 60.0f / 255.0f, 44.0f / 255.0f);
    setPicture(3, numb, 40.0f, 45.0f, 0.0f, 61.0f / 255.0f, 100.0f / 255.0f, 44.0f / 255.0f);
    setPicture(4, numb, 34.0f, 45.0f, 0.0f, 101.0f / 255.0f, 134.0f / 255.0f, 44.0f / 255.0f);
    setPicture(5, numb, 41.0f, 45.0f, 0.0f, 136.0f / 255.0f, 176.0f / 255.0f, 44.0f / 255.0f);
    setPicture(6, numb, 41.0f, 45.0f, 0.0f, 177.0f / 255.0f, 217.0f / 255.0f, 44.0f / 255.0f);
    setPicture(7, numb, 37.0f, 45.0f, 0.0f, 218.0f / 255.0f, 254.0f / 255.0f, 44.0f / 255.0f);
    setPicture(8, numb, 40.0f, 45.0f, 45.0f / 255.0f, 0.0f, 39.0f / 255.0f, 89.0f / 255.0f);
    setPicture(9, numb, 40.0f, 45.0f, 45.0f / 255.0f, 40.0f / 255.0f, 79.0f / 255.0f, 89.0f / 255.0f);
    setPicture(10, numb, 13.0f, 15.0f, 78.0f / 255.0f, 119.0f / 255.0f, 131.0f / 255.0f, 92.0f / 255.0f);
    setPicture(11, numb, 102.0f, 45.0f, 45.0f / 255.0f, 133.0f / 255.0f, 234.0f / 255.0f, 89.0f / 255.0f);
    setPicture(12, numb, 228.0f, 28.0f, 93.0f / 255.0f, 0.0f, 227.0f / 255.0f, 120.0f / 255.0f);
    setPicture(13, numb, 222.0f, 28.0f, 121.0f / 255.0f, 0.0f, 221.0f / 255.0f, 148.0f / 255.0f);
    setPicture(14, numb, 239.0f, 45.0f, 167.0f / 255.0f, 0.0f, 238.0f / 255.0f, 211.0f / 255.0f);
    setPicture(15, numb, 215.0f, 44.0f, 212.0f / 255.0f, 0.0f, 214.0f / 255.0f, 1.0f);
    setPicture(16, numb, 34.0f, 20.0f, 211.0f / 255.0f, 219.0f / 255.0f, 252.0f / 255.0f, 230.0f / 255.0f);
    setPicture(17, numb, 34.0f, 20.0f, 233.0f / 255.0f, 219.0f / 255.0f, 252.0f / 255.0f, 252.0f / 255.0f);
    setPicture(18, numb, 34.0f, 20.0f, 128.0f / 255.0f, 222.0f / 255.0f, 1.0f, 147.0f / 255.0f);
    setPicture(19, numb, 29.0f, 20.0f, 92.0f / 255.0f, 227.0f / 255.0f, 1.0f, 111.0f / 255.0f);
    setPicture(20, num2, 40.0f, 45.0f, 45.0f / 255.0f, 80.0f / 255.0f, 119.0f / 255.0f, 89.0f / 255.0f);
    setPicture(21, num2, 19.0f, 45.0f, 0.0f, 1.0f / 255.0f, 19.0f / 255.0f, 44.0f / 255.0f);
    setPicture(22, num2, 39.0f, 45.0f, 0.0f, 20.0f / 255.0f, 60.0f / 255.0f, 44.0f / 255.0f);
    setPicture(23, num2, 40.0f, 45.0f, 0.0f, 61.0f / 255.0f, 100.0f / 255.0f, 44.0f / 255.0f);
    setPicture(24, num2, 34.0f, 45.0f, 0.0f, 101.0f / 255.0f, 134.0f / 255.0f, 44.0f / 255.0f);
    setPicture(25, num2, 41.0f, 45.0f, 0.0f, 136.0f / 255.0f, 176.0f / 255.0f, 44.0f / 255.0f);
    setPicture(26, num2, 41.0f, 45.0f, 0.0f, 177.0f / 255.0f, 217.0f / 255.0f, 44.0f / 255.0f);
    setPicture(27, num2, 37.0f, 45.0f, 0.0f, 218.0f / 255.0f, 254.0f / 255.0f, 44.0f / 255.0f);
    setPicture(28, num2, 40.0f, 45.0f, 45.0f / 255.0f, 0.0f, 39.0f / 255.0f, 89.0f / 255.0f);
    setPicture(29, num2, 40.0f, 45.0f, 45.0f / 255.0f, 40.0f / 255.0f, 79.0f / 255.0f, 89.0f / 255.0f);
    setPicture(30, num2, 13.0f, 15.0f, 78.0f / 255.0f, 119.0f / 255.0f, 131.0f / 255.0f, 92.0f / 255.0f);
    setPicture(31, num2, 34.0f, 20.0f, 45.0f / 255.0f, 133.0f / 255.0f, 166.0f / 255.0f, 64.0f / 255.0f);
    setPicture(32, num2, 34.0f, 20.0f, 67.0f / 255.0f, 133.0f / 255.0f, 166.0f / 255.0f, 86.0f / 255.0f);
    setPicture(33, num2, 29.0f, 20.0f, 45.0f / 255.0f, 170.0f / 255.0f, 198.0f / 255.0f, 64.0f / 255.0f);
    setPicture(34, num2, 192.0f, 47.0f, 90.0f / 255.0f, 0.0f, 191.0f / 255.0f, 136.0f / 255.0f);
    setPicture(35, num2, 252.0f, 45.0f, 138.0f / 255.0f, 0.0f, 251.0f / 255.0f, 182.0f / 255.0f);
    setPicture(36, num2, 253.0f, 47.0f, 184.0f / 255.0f, 0.0f, 229.0f / 255.0f, 230.0f / 255.0f);
    setPicture(37, bost, 7.0f, 154.0f, 78.0f / 255.0f, 0.0f, 6.0f / 255.0f, 229.0f / 255.0f);
    setPicture(38, bost, 75.0f, 83.0f, 61.0f / 255.0f, 15.0f / 255.0f, 89.0f / 255.0f, 143.0f / 255.0f);
    setPicture(39, bost, 29.0f, 29.0f, 178.0f / 255.0f, 9.0f / 255.0f, 37.0f / 255.0f, 206.0f / 255.0f);
    setPicture(40, bost, 29.0f, 29.0f, 148.0f / 255.0f, 9.0f / 255.0f, 37.0f / 255.0f, 176.0f / 255.0f);
    setPicture(41, bost, 29.0f, 29.0f, 178.0f / 255.0f, 39.0f / 255.0f, 67.0f / 255.0f, 206.0f / 255.0f);
    setPicture(42, bost, 29.0f, 29.0f, 148.0f / 255.0f, 39.0f / 255.0f, 67.0f / 255.0f, 176.0f / 255.0f);
    setPicture(43, bost, 20.0f, 20.0f, 210.0f / 255.0f, 9.0f / 255.0f, 28.0f / 255.0f, 229.0f / 255.0f);
    setPicture(44, bost, 20.0f, 20.0f, 210.0f / 255.0f, 30.0f / 255.0f, 48.0f / 255.0f, 229.0f / 255.0f);
    setPicture(45, bost, 33.0f, 9.0f, 220.0f / 255.0f, 51.0f / 255.0f, 83.0f / 255.0f, 228.0f / 255.0f);
    setPicture(46, bost, 33.0f, 9.0f, 210.0f / 255.0f, 51.0f / 255.0f, 83.0f / 255.0f, 218.0f / 255.0f);
    setPicture(47, bost, 49.0f, 49.0f, 71.0f / 255.0f, 104.0f / 255.0f, 152.0f / 255.0f, 119.0f / 255.0f);
    setPicture(48, bost, 49.0f, 49.0f, 125.0f / 255.0f, 104.0f / 255.0f, 152.0f / 255.0f, 173.0f / 255.0f);
    setPicture(49, bost, 49.0f, 49.0f, 179.0f / 255.0f, 104.0f / 255.0f, 152.0f / 255.0f, 227.0f / 255.0f);
    setPicture(50, bost, 25.0f, 27.0f, 121.0f / 255.0f, 163.0f / 255.0f, 187.0f / 255.0f, 146.0f / 255.0f);
    setPicture(51, bost, 26.0f, 26.0f, 148.0f / 255.0f, 162.0f / 255.0f, 187.0f / 255.0f, 173.0f / 255.0f);
    setPicture(52, bost, 26.0f, 26.0f, 175.0f / 255.0f, 161.0f / 255.0f, 186.0f / 255.0f, 200.0f / 255.0f);
    setPicture(53, bost, 20.0f, 26.0f, 202.0f / 255.0f, 165.0f / 255.0f, 184.0f / 255.0f, 227.0f / 255.0f);
    setPicture(54, bost, 42.0f, 42.0f, 57.0f / 255.0f, 212.0f / 255.0f, 253.0f / 255.0f, 98.0f / 255.0f);
    setPicture(55, bost, 34.0f, 34.0f, 2.0f / 255.0f, 81.0f / 255.0f, 114.0f / 255.0f, 35.0f / 255.0f);
    setPicture(56, bost, 34.0f, 34.0f, 2.0f / 255.0f, 118.0f / 255.0f, 151.0f / 255.0f, 35.0f / 255.0f);
    setPicture(57, bost, 34.0f, 34.0f, 2.0f / 255.0f, 155.0f / 255.0f, 188.0f / 255.0f, 35.0f / 255.0f);
    setPicture(58, bost, 34.0f, 34.0f, 104.0f / 255.0f, 216.0f / 255.0f, 249.0f / 255.0f, 137.0f / 255.0f);
    setPicture(59, bost, 16.0f, 15.0f, 169.0f / 255.0f, 207.0f / 255.0f, 221.0f / 255.0f, 184.0f / 255.0f);
    setPicture(60, bost, 16.0f, 15.0f, 169.0f / 255.0f, 223.0f / 255.0f, 237.0f / 255.0f, 184.0f / 255.0f);
    setPicture(61, bost, 16.0f, 15.0f, 169.0f / 255.0f, 239.0f / 255.0f, 253.0f / 255.0f, 184.0f / 255.0f);
    setPicture(62, bost, 63.0f, 17.0f, 185.0f / 255.0f, 191.0f / 255.0f, 253.0f / 255.0f, 201.0f / 255.0f);
    setPicture(63, bost, 63.0f, 17.0f, 1.0f / 255.0f, 191.0f / 255.0f, 253.0f / 255.0f, 17.0f / 255.0f);
    setPicture(64, bost, 63.0f, 17.0f, 19.0f / 255.0f, 191.0f / 255.0f, 253.0f / 255.0f, 35.0f / 255.0f);
    setPicture(65, bost, 63.0f, 17.0f, 38.0f / 255.0f, 191.0f / 255.0f, 253.0f / 255.0f, 54.0f / 255.0f);
    setPicture(66, bost, 63.0f, 17.0f, 38.0f / 255.0f, 110.0f / 255.0f, 172.0f / 255.0f, 54.0f / 255.0f);
    setPicture(67, bost, 28.0f, 28.0f, 202.0f / 255.0f, 227.0f / 255.0f, 254.0f / 255.0f, 229.0f / 255.0f);
    setPicture(68, trak, 255.0f, 30.0f, 0.0f, 0.0f, 1.0f, 30.0f / 255.0f);
    setPicture(69, trak, 254.0f, 30.0f, 31.0f / 255.0f, 0.0f, 254.0f / 255.0f, 61.0f / 255.0f);
    setPicture(70, trak, 238.0f, 28.0f, 62.0f / 255.0f, 0.0f, 238.0f / 255.0f, 90.0f / 255.0f);
    setPicture(71, trak, 251.0f, 48.0f, 91.0f / 255.0f, 0.0f, 251.0f / 255.0f, 139.0f / 255.0f);
    setPicture(72, trak, 232.0f, 31.0f, 140.0f / 255.0f, 0.0f, 232.0f / 255.0f, 171.0f / 255.0f);
    setPicture(73, trak, 218.0f, 30.0f, 172.0f / 255.0f, 0.0f, 218.0f / 255.0f, 202.0f / 255.0f);
    setPicture(74, trak, 255.0f, 27.0f, 203.0f / 255.0f, 0.0f, 1.0f, 230.0f / 255.0f);
    setPicture(75, trak, 251.0f, 24.0f, 231.0f / 255.0f, 0.0f, 251.0f / 255.0f, 1.0f);
    setPicture(76, tlay, 198.0f, 256.0f, 0.0f, 60.0f / 255.0f, 1.0f, 1.0f);
    setPicture(77, tlay, 25.0f, 25.0f, 0.0f, 0.0f, 19.0f / 255.0f, 25.0f / 255.0f);
    setPicture(78, tlay, 1.0f, 1.0f, 140.0f / 255.0f, 140.0f / 255.0f, 140.0f / 255.0f, 140.0f / 255.0f);
    setPicture(79, tlay, 60.0f, 1.0f, 88.0f / 255.0f, 0.0f, 58.0f / 255.0f, 88.0f / 255.0f);
    setPicture(80, tlay, 60.0f, 60.0f, 27.0f / 255.0f, 0.0f, 58.0f / 255.0f, 87.0f / 255.0f);
    setPicture(81, tlay, 60.0f, 24.0f, 107.0f / 255.0f, 0.0f, 58.0f / 255.0f, 130.0f / 255.0f);
    setPicture(82, blay, 54.0f, 54.0f, 200.0f / 255.0f, 195.0f / 255.0f, 249.0f / 255.0f, 254.0f / 255.0f);
    setPicture(83, blay, 15.0f, 14.0f, 79.0f / 255.0f, 1.0f / 255.0f, 17.0f / 255.0f, 94.0f / 255.0f);
    setPicture(84, blay, 1.0f, 30.0f, 36.0f / 255.0f, 2.0f / 255.0f, 3.0f / 255.0f, 66.0f / 255.0f);
    setPicture(85, blay, 128.0f, 29.0f, 1.0f / 255.0f, 1.0f / 255.0f, 130.0f / 255.0f, 28.0f / 255.0f);
    setPicture(86, blay, 20.0f, 20.0f, 42.0f / 255.0f, 25.0f / 255.0f, 47.0f / 255.0f, 64.0f / 255.0f);
    setPicture(87, blay, 20.0f, 20.0f, 42.0f / 255.0f, 50.0f / 255.0f, 72.0f / 255.0f, 64.0f / 255.0f);
    setPicture(88, blay, 20.0f, 20.0f, 42.0f / 255.0f, 74.0f / 255.0f, 96.0f / 255.0f, 64.0f / 255.0f);
    setPicture(89, blay, 20.0f, 20.0f, 42.0f / 255.0f, 99.0f / 255.0f, 121.0f / 255.0f, 64.0f / 255.0f);
    setPicture(90, blay, 23.0f, 23.0f, 72.0f / 255.0f, 40.0f / 255.0f, 62.0f / 255.0f, 94.0f / 255.0f);
    setPicture(91, blay, 10.0f, 10.0f, 81.0f / 255.0f, 73.0f / 255.0f, 83.0f / 255.0f, 91.0f / 255.0f);
    setPicture(92, blay, 20.0f, 20.0f, 76.0f / 255.0f, 88.0f / 255.0f, 102.0f / 255.0f, 92.0f / 255.0f);
    setPicture(93, blay, 22.0f, 18.0f, 45.0f / 255.0f, 123.0f / 255.0f, 146.0f / 255.0f, 64.0f / 255.0f);
    setPicture(94, blay, 23.0f, 19.0f, 44.0f / 255.0f, 155.0f / 255.0f, 179.0f / 255.0f, 64.0f / 255.0f);
    setPicture(95, blay, 43.0f, 43.0f, 31.0f / 255.0f, 184.0f / 255.0f, 229.0f / 255.0f, 75.0f / 255.0f);
    setPicture(96, blay, 43.0f, 43.0f, 68.0f / 255.0f, 113.0f / 255.0f, 157.0f / 255.0f, 110.0f / 255.0f);
    setPicture(97, blay, 28.0f, 18.0f, 112.0f / 255.0f, 12.0f / 255.0f, 39.0f / 255.0f, 131.0f / 255.0f);
    setPicture(98, blay, 28.0f, 36.0f, 132.0f / 255.0f, 12.0f / 255.0f, 39.0f / 255.0f, 169.0f / 255.0f);
    setPicture(99, blay, 28.0f, 18.0f, 112.0f / 255.0f, 50.0f / 255.0f, 77.0f / 255.0f, 131.0f / 255.0f);
    setPicture(100, blay, 28.0f, 36.0f, 132.0f / 255.0f, 50.0f / 255.0f, 77.0f / 255.0f, 169.0f / 255.0f);
    setPicture(101, blay, 25.0f, 20.0f, 180.0f / 255.0f, 0.0f, 65.0f / 255.0f, 212.0f / 255.0f);
    setPicture(102, blay, 81.0f, 90.0f, 113.0f / 255.0f, 94.0f / 255.0f, 174.0f / 255.0f, 204.0f / 255.0f);
    setPicture(103, blay, 20.0f, 20.0f, 76.0f / 255.0f, 102.0f / 255.0f, 88.0f / 255.0f, 92.0f / 255.0f);
    setPicture(104, blay, 65.0f, 31.0f, 181.0f / 255.0f, 0.0f, 64.0f / 255.0f, 211.0f / 255.0f);
    setPicture(105, blay, 1.0f, 4.0f, 126.0f / 255.0f, 198.0f / 255.0f, 198.0f / 255.0f, 129.0f / 255.0f);
    setPicture(106, blay, 7.0f, 7.0f, 122.0f / 255.0f, 218.0f / 255.0f, 224.0f / 255.0f, 128.0f / 255.0f);
    setPicture(107, blay, 7.0f, 7.0f, 128.0f / 255.0f, 224.0f / 255.0f, 218.0f / 255.0f, 122.0f / 255.0f);
    setPicture(108, blay, 23.0f, 23.0f, 72.0f / 255.0f, 40.0f / 255.0f, 62.0f / 255.0f, 95.0f / 255.0f);
    setPicture(109, blay, 24.0f, 27.0f, 228.0f / 255.0f, 35.0f / 255.0f, 58.0f / 255.0f, 252.0f / 255.0f);
    setPicture(110, blay, 7.0f, 11.0f, 240.0f / 255.0f, 16.0f / 255.0f, 22.0f / 255.0f, 250.0f / 255.0f);
    setPicture(111, blay, 7.0f, 11.0f, 240.0f / 255.0f, 25.0f / 255.0f, 31.0f / 255.0f, 250.0f / 255.0f);
    setPicture(112, blay, 10.0f, 7.0f, 237.0f / 255.0f, 3.0f / 255.0f, 12.0f / 255.0f, 243.0f / 255.0f);
    setPicture(113, blay, 10.0f, 7.0f, 246.0f / 255.0f, 3.0f / 255.0f, 12.0f / 255.0f, 252.0f / 255.0f);
    setPicture(114, blay, 20.0f, 16.0f, 220.0f / 255.0f, 63.0f / 255.0f, 82.0f / 255.0f, 235.0f / 255.0f);
    setPicture(115, blay, 19.0f, 14.0f, 239.0f / 255.0f, 63.0f / 255.0f, 81.0f / 255.0f, 252.0f / 255.0f);
    setPicture(116, blay, 39.0f, 39.0f, 214.0f / 255.0f, 90.0f / 255.0f, 128.0f / 255.0f, 252.0f / 255.0f);
    setPicture(117, blay, 31.0f, 19.0f, 215.0f / 255.0f, 2.0f / 255.0f, 32.0f / 255.0f, 233.0f / 255.0f);
    setPicture(118, blay, 32.0f, 36.0f, 217.0f / 255.0f, 132.0f / 255.0f, 163.0f / 255.0f, 252.0f / 255.0f);
    setPicture(119, blay, 39.0f, 39.0f, 158.0f / 255.0f, 201.0f / 255.0f, 239.0f / 255.0f, 196.0f / 255.0f);
    setPicture(120, blay, 14.0f, 13.0f, 83.0f / 255.0f, 174.0f / 255.0f, 187.0f / 255.0f, 95.0f / 255.0f);
    setPicture(121, blay, 14.0f, 12.0f, 84.0f / 255.0f, 195.0f / 255.0f, 208.0f / 255.0f, 95.0f / 255.0f);
    setPicture(122, blay, 12.0f, 14.0f, 72.0f / 255.0f, 157.0f / 255.0f, 168.0f / 255.0f, 85.0f / 255.0f);
    setPicture(123, blay, 12.0f, 14.0f, 92.0f / 255.0f, 157.0f / 255.0f, 168.0f / 255.0f, 105.0f / 255.0f);
    setPicture(124, blay, 10.0f, 10.0f, 228.0f / 255.0f, 40.0f / 255.0f, 1.0f, 67.0f / 255.0f);
    setPicture(125, wrm1, 256.0f, 160.0f, 96.0f / 255.0f, 0.0f, 1.0f, 1.0f);
    setPicture(126, wrm1, 256.0f, 96.0f, 0.0f, 0.0f, 1.0f, 95.0f / 255.0f);
    setPicture(127, wrm2, 20.0f, 21.0f, 11.0f / 255.0f, 82.0f / 255.0f, 102.0f / 255.0f, 33.0f / 255.0f);
    setPicture(128, wrm2, 22.0f, 23.0f, 12.0f / 255.0f, 34.0f / 255.0f, 55.0f / 255.0f, 34.0f / 255.0f);
    setPicture(129, wrm2, 22.0f, 21.0f, 11.0f / 255.0f, 58.0f / 255.0f, 79.0f / 255.0f, 33.0f / 255.0f);
    setPicture(130, wrm2, 22.0f, 23.0f, 12.0f / 255.0f, 9.0f / 255.0f, 30.0f / 255.0f, 34.0f / 255.0f);
    setPicture(131, wrm2, 53.0f, 44.0f, 57.0f / 255.0f, 151.0f / 255.0f, 202.0f / 255.0f, 100.0f / 255.0f);
    setPicture(132, wrm2, 40.0f, 56.0f, 45.0f / 255.0f, 4.0f / 255.0f, 43.0f / 255.0f, 100.0f / 255.0f);
    setPicture(133, wrm2, 55.0f, 44.0f, 57.0f / 255.0f, 47.0f / 255.0f, 101.0f / 255.0f, 100.0f / 255.0f);
    setPicture(134, wrm2, 40.0f, 58.0f, 57.0f / 255.0f, 106.0f / 255.0f, 145.0f / 255.0f, 115.0f / 255.0f);
    setPicture(135, wrm2, 23.0f, 21.0f, 205.0f / 255.0f, 142.0f / 255.0f, 164.0f / 255.0f, 225.0f / 255.0f);
    setPicture(136, wrm2, 21.0f, 23.0f, 204.0f / 255.0f, 172.0f / 255.0f, 192.0f / 255.0f, 226.0f / 255.0f);
    setPicture(137, wrm2, 23.0f, 21.0f, 205.0f / 255.0f, 110.0f / 255.0f, 132.0f / 255.0f, 225.0f / 255.0f);
    setPicture(138, wrm2, 21.0f, 23.0f, 204.0f / 255.0f, 202.0f / 255.0f, 222.0f / 255.0f, 226.0f / 255.0f);
    setPicture(139, wrm2, 27.0f, 17.0f, 155.0f / 255.0f, 121.0f / 255.0f, 147.0f / 255.0f, 171.0f / 255.0f);
    setPicture(140, wrm2, 26.0f, 34.0f, 149.0f / 255.0f, 47.0f / 255.0f, 72.0f / 255.0f, 182.0f / 255.0f);
    setPicture(141, wrm2, 27.0f, 17.0f, 155.0f / 255.0f, 157.0f / 255.0f, 183.0f / 255.0f, 171.0f / 255.0f);
    setPicture(142, wrm2, 27.0f, 34.0f, 149.0f / 255.0f, 80.0f / 255.0f, 106.0f / 255.0f, 182.0f / 255.0f);
    setPicture(143, wrm2, 19.0f, 13.0f, 210.0f / 255.0f, 50.0f / 255.0f, 68.0f / 255.0f, 222.0f / 255.0f);
    setPicture(144, wrm2, 19.0f, 13.0f, 210.0f / 255.0f, 82.0f / 255.0f, 100.0f / 255.0f, 222.0f / 255.0f);
    setPicture(145, wrm3, 188.0f, 30.0f, 1.0f / 255.0f, 1.0f / 255.0f, 188.0f / 255.0f, 30.0f / 255.0f);

    // Two lists of sizes, one for each set of digits: of this table's pictures 0 to 9 and 20 to 29.
    for (int i = 0; i < 10; i++) {
        gDigitShapes[i].Picture = i;
        gDigitShapes[i].Width = gOverlayPictures[i].Width;
        gDigitShapes[i].Height = gOverlayPictures[i].Height;
    }
    for (int i = 0; i < 10; i++) {
        gAltDigitShapes[i].Picture = 20 + i;
        gAltDigitShapes[i].Width = gOverlayPictures[20 + i].Width;
        gAltDigitShapes[i].Height = gOverlayPictures[20 + i].Height;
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
// 83.3%: checked against the assembly; the same size; the saved registers are given out differently
// Draws a number out of pictures and returns nothing of it here: font picks one of two sets of digits. Flags: 8
// right-aligned, 4 above y, 0x20 centred, 0x40 the digits in cells of the same width; drop lets each digit fall from
// its own height.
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
        if (maxHeight < shape->Height) {
            maxHeight = shape->Height;
        }
        total += shape->Width;
        digits[count] = digit;
        count++;
        ASSERT(count < 11);
    } while (value > 0);
    if (flags & 0x40) {
        total = count * maxWidth;
        maxWidth *= width;
    }
    total *= width;
    maxHeight *= height;
    if (flags & 0x20) {
        y -= maxHeight * 0.5f;
        x -= total * 0.5f;
    } else {
        if (flags & 8) {
            x -= total;
        }
        if (flags & 4) {
            y -= maxHeight;
        }
    }
    for (int i = 0; i < count; i++) {
        int digit = digits[count - 1 - i];
        const tDigitShape* shape = &shapes[digit];
        float fall = static_cast<float>(i ^ digit) + 2.0f;
        float shapeWidth = width * shape->Width;
        if (4.0f < fall) {
            fall *= 0.5f;
        }
        float digitY = y + fall * 200.0f * drop;
        if (flags & 0x40) {
            drawPicture(overlay, shape->Picture, 0, x + (maxWidth - shapeWidth) * 0.5f, digitY, width, height);
            x += maxWidth;
        } else {
            drawPicture(overlay, shape->Picture, 0, x, digitY, width, height);
            x += shapeWidth;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawPicture);
#ifdef SKIP_ASM
extern "C" void drawPicture(cScreenOverlay* overlay, int picture, int flags, float x, float y, float width,
                             float height)
{
    tOverlayPicture* info = getOverlayPicture(overlay, picture);
    D_00295E90.func_0011ECD8(info->TextureId, 1);
    float w = info->Width * width;
    float h = info->Height * height;
    float top = info->TexTop;
    float bottom = info->TexBottom;
    float left = info->TexLeft;
    float right = info->TexRight;
    float px = x;
    float py = y;
    if (flags & 1) {
        left = info->TexRight;
        right = info->TexLeft;
    }
    if (flags & 2) {
        top = info->TexBottom;
        bottom = info->TexTop;
    }
    if (flags & 4) {
        if (flags & 0x10) {
            py -= w;
        } else {
            py -= h;
        }
    }
    if (flags & 8) {
        if (flags & 0x10) {
            px -= h;
        } else {
            px -= w;
        }
    }
    if (flags & 0x20) {
        if (flags & 0x10) {
            px -= h * 0.5f;
            py -= w * 0.5f;
        } else {
            px -= w * 0.5f;
            py -= h * 0.5f;
        }
    }
    if (flags & 0x10) {
        gShapeRenderer.func_0019FC90(px, py, w, h, top, left, right, bottom);
    } else {
        gShapeRenderer.func_0019FB08(px, py, w, h, top, left, right, bottom);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawPopLines);
#ifdef SKIP_ASM
// 97.1%: the saved registers are set up in another order
extern "C" void drawPopLines(cScreenOverlay* overlay, tPopLine* lines, int flags, float x, float y)
{
    ASSERT(overlay);
    float height = 0.0f;
    float drawX = x;
    float drawY = y;
    float width = height;
    tPopLine* line = lines;
    int down = flags & 0x10;
    int type;
    if (flags & 0x2C) {
        int centred = flags & 0x20;
        int above = flags & 4;
        int left = flags & 8;
        for (; (type = line->Type) != -1; line++) {
            if (type == -2) {
                width += line->Unknown08 * 10.0f;
            } else {
                tOverlayPicture* picture = getOverlayPicture(overlay, type);
                float tall = (line->Unknown04 + picture->Height) * line->Unknown0C;
                width += picture->Width * line->Unknown08;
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
                drawY -= width * 0.5f;
                drawX -= height * 0.5f;
            } else {
                drawY -= height * 0.5f;
                drawX -= width * 0.5f;
            }
        }
    }
    for (tPopLine* line = lines; (type = line->Type) != -1; line++) {
        if (type == -2) {
            if (down) {
                drawY += line->Unknown08 * 10.0f;
            } else {
                drawX += line->Unknown08 * 10.0f;
            }
        } else {
            drawPicture(overlay, type, down, drawX, drawY + line->Unknown04 * line->Unknown0C,
                          line->Unknown08, line->Unknown0C);
            tOverlayPicture* picture = getOverlayPicture(overlay, type);
            if (down) {
                drawY += picture->Width * line->Unknown08;
            } else {
                drawX += picture->Width * line->Unknown08;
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
            if (D_002852F8.getGame()->AI->isPadInUse(i) && gPadCache.getKey(i)) {
                pad = i;
                break;
            }
        }
        if (pad < 0) {
            return 0;
        }
    }
    tOverlayPadView* device = reinterpret_cast<tOverlayPadView*>(gPadCache.GetPad(pad));
    int pressed = device->Buttons & ~device->Previous;
    if (pressed) {
        HeldFrames = 0;
        HeldButtons = 0;
    }
    device->Previous |= device->Buttons & pressed;
    gOverlayInputPad = reinterpret_cast<cPadDevice*>(device);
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
                if (D_002852F8.getGame()->AI->isPadInUse(i)) {
                    buttons = reinterpret_cast<tOverlayPadView*>(gPadCache.GetPad(i))->Buttons;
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
    tOverlayPadView* device = reinterpret_cast<tOverlayPadView*>(gPadCache.GetPad(pad));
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
    gOverlayInputPad = reinterpret_cast<cPadDevice*>(device);
    return buttons;
}
#endif

INCLUDE_ASM("ui/overlayman", __16cBackdropOverlay);
#ifdef SKIP_ASM
cBackdropOverlay::cBackdropOverlay()
{
    UnknownBC = 0.0f;
    UnknownC0 = 0.0f;
    UnknownC4 = 640.0f;
    UnknownC8 = 480.0f;
    for (int i = 0; i < 5; i++) {
        Panels[i].Unknown0C = 0.0f;
        func_001AAED0(this, i);
    }
    for (int j = 0; j < 3; j++) {
        Arrows[j].Unknown00 = 0.0f;
        updateArrow(j);
    }
    UnknownCC = 0;
    D_002C522C = text(0xB4);
    D_002C5228 = text(0xB5);
    D_002C5224 = text(0x77);
    D_002C5220 = text(0x78);
    D_002C521C = text(0x79);
}
#endif

INCLUDE_ASM("ui/overlayman", drawBackdrop__16cBackdropOverlay);
#ifdef SKIP_ASM
void cBackdropOverlay::drawBackdrop()
{
    D_00295E90.func_0011ED38(0);
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ECF8(1);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    tOverlayPicture* corner = getOverlayPicture(this, 0x4C);
    drawPicture(this, 0x4C, 8, 660.0f, -20.0f, 1.0f, 1.0f);
    drawPicture(this, 0x4C, 7, -20.0f, 500.0f, 1.0f, 1.0f);
    float height = corner->Height;
    float width = corner->Width;
    drawPicture(this, 0x4E, 0, -20.0f, -20.0f, 680.0f - width, 520.0f - height);
    drawPicture(this, 0x4E, 0, 660.0f - width, height + -20.0f, width, 520.0f - height);
    drawPicture(this, 0x4E, 0, width + -20.0f, 500.0f - height, 680.0f - (width + width), height);
    drawPanels();
    D_00295E90.func_0011ED38(1);
}
#endif

INCLUDE_ASM("ui/overlayman", drawPanels__16cBackdropOverlay);
#ifdef SKIP_ASM
void cBackdropOverlay::drawPanels()
{
    D_00295E90.SetDrawLayer(4);
    D_00295E90.func_0011ED48(3);
    gShapeRenderer.setColour(0.3f, 1.0f, 1.0f, 1.0f);
    for (int i = 0; i < 5; i++) {
        drawPicture(this, 0x66, 0x20, Panels[i].Unknown00[0], Panels[i].Unknown00[1], Panels[i].Unknown00[2],
                      Panels[i].Unknown00[2]);
    }
    D_00295E90.func_0011ECD8(-1, 1);
    for (int j = 0; j < 3; j++) {
        gShapeRenderer.drawLine(Arrows[j].Unknown08[1], Arrows[j].Unknown08[0], Arrows[j].Unknown08[2],
                                 Arrows[j].Unknown08[0]);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawBox__16cBackdropOverlayffff);
#ifdef SKIP_ASM
void cBackdropOverlay::drawBox(float x, float y, float w, float h)
{
    float bottom = y + h;
    float right = x + w;
    D_00295E90.func_0011ED48(3);
    tOverlayPicture* top = getOverlayPicture(this, 0x50);
    tOverlayPicture* end = getOverlayPicture(this, 0x51);
    float middle = h - (top->Height + end->Height);
    drawPicture(this, 0x50, 0, x, y, 1.0f, 1.0f);
    drawPicture(this, 0x4F, 0, x, y + top->Height, 1.0f, middle);
    drawPicture(this, 0x51, 0, x, bottom - end->Height, 1.0f, 1.0f);
    drawPicture(this, 0x50, 0xF, right, bottom, 1.0f, 1.0f);
    drawPicture(this, 0x4F, 9, right, y + end->Height, 1.0f, middle);
    drawPicture(this, 0x51, 0xB, right, y, 1.0f, 1.0f);
    drawPicture(this, 0x4E, 0, x + top->Width, y, w - (top->Width + top->Width), h);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A9CA0__16cBackdropOverlayiffff);
#ifdef SKIP_ASM
// 96.9%: checked against the assembly; the flags argument of the first call is loaded one instruction later
void cBackdropOverlay::func_001A9CA0(int flags, float x, float y, float width, float height)
{
    float right = x + width;
    D_00295E90.func_0011ED48(3);
    tOverlayPicture* picture = getOverlayPicture(this, 0x54);
    if (flags & 1) {
        float scale = (height - 0.5f) / picture->Height;
        drawPicture(this, 0x54, 0, x, y, width, scale);
    }
    if (flags & 2) {
        float scale = height / picture->Height;
        D_00295E90.SetDrawLayer(D_002913B0.Unknown14 + 1);
        drawPicture(this, 0x55, 0, x - 9.0f, y, 0.7f, scale);
        drawPicture(this, 0x55, 0xB, right + 9.0f, y, 0.7f, scale);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", setMessage__16cBackdropOverlayPCUsT1T1T1T1);
#ifdef SKIP_ASM
// 93.72%: checked against the assembly; still differs in the sum of the answers' widths
// Opens the dialogue and measures it.
void cBackdropOverlay::setMessage(const unsigned short* line0, const unsigned short* line1,
                                     const unsigned short* prompt0, const unsigned short* prompt1,
                                     const unsigned short* prompt2)
{
    cFont* font = D_002852F8.getGame()->MenuFont;
    UnknownCC = reinterpret_cast<int>(line0);
    UnknownD0 = reinterpret_cast<int>(line1);
    UnknownD4 = reinterpret_cast<int>(prompt0);
    UnknownD8 = reinterpret_cast<int>(prompt2);
    UnknownDC = reinterpret_cast<int>(prompt1);
    int width0 = line0 ? font->textExtent(line0, 0, 1.0f) : 0;
    int width1 = line1 ? font->textExtent(line1, 0, 1.0f) : 0;
    int prompts = prompt0 ? font->textExtent(prompt0, 0, 1.0f) + 40 : 0;
    if (prompt1) {
        prompts = prompts + 40 + font->textExtent(prompt1, 0, 1.0f);
    }
    int total;
    if (prompt2) {
        total = prompts + 40 + font->textExtent(prompt2, 0, 1.0f);
    } else {
        total = prompts;
    }
    int width = width1 < width0 ? width0 : width1;
    if (!(total < width)) {
        width = total;
    }
    float margin = 0.0f;
    UnknownE4 = 70.0f;
    UnknownE0 = width + margin + margin;
    if (line0) {
        UnknownE4 = 100.0f;
    }
    if (line1) {
        UnknownE4 += 30.0f;
    }
    UnknownE8 = (UnknownE0 - total) * 0.5f;
}
#endif

INCLUDE_ASM("ui/overlayman", drawPromptMessage__16cBackdropOverlay);
#ifdef SKIP_ASM
// 96.5%: checked against the assembly; the same size; a few registers
// Draws the dialogue: its box, up to two lines of text and the answers, each with its button.
void cBackdropOverlay::drawPromptMessage()
{
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ECF8(1);
    int layer = D_002913B0.Unknown14;
    D_00295E90.SetDrawLayer(0x12);
    float left = 320.0f - UnknownE0 * 0.5f;
    float top = 240.0f - UnknownE4 * 0.5f;
    drawPictureBox(this, left, top, UnknownE0, UnknownE4);
    D_00295E90.SetDrawLayer(0x13);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    float y = top + 20.0f;
    cFont* font = D_002852F8.getGame()->MenuFont;
    const unsigned short** lines = reinterpret_cast<const unsigned short**>(&UnknownCC);
    for (int i = 0; i < 2 && lines[i]; i++) {
        int width = font->textExtent(lines[i], 0, 1.0f);
        font->textShadowed(left + (UnknownE0 - width) * 0.5f, y, lines[i]);
        y += 30.0f;
    }
    float x = left + UnknownE8;
    if (UnknownD4) {
        drawPicture(this, 0x58, 0, x, y, 1.0f, 1.0f);
        x += 23.0f;
        font->textShadowed(x, y + 2.0f, reinterpret_cast<const unsigned short*>(UnknownD4));
        int width = font->textExtent(reinterpret_cast<const unsigned short*>(UnknownD4), 0, 1.0f);
        x += width + 40.0f - 23.0f;
    }
    if (UnknownDC) {
        drawPicture(this, 0x56, 0, x, y, 1.0f, 1.0f);
        x += 23.0f;
        font->textShadowed(x, y + 2.0f, reinterpret_cast<const unsigned short*>(UnknownDC));
        int width = font->textExtent(reinterpret_cast<const unsigned short*>(UnknownDC), 0, 1.0f);
        x += width + 40.0f - 23.0f;
    }
    if (UnknownD8) {
        drawPicture(this, 0x57, 0, x, y, 1.0f, 1.0f);
        font->textShadowed(x + 23.0f, y + 2.0f, reinterpret_cast<const unsigned short*>(UnknownD8));
        font->textExtent(reinterpret_cast<const unsigned short*>(UnknownD8), 0, 1.0f);
    }
    D_00295E90.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("ui/overlayman", drawPictureBox);
#ifdef SKIP_ASM
// Draws a box out of pictures: its two ends from the top, middle and bottom pieces, and the inside stretched.
extern "C" void drawPictureBox(cScreenOverlay* overlay, float x, float y, float width, float height)
{
    float right = x + width;
    float bottom = y + height;
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ECF8(1);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    D_00295E90.func_0011ED38(0);
    tOverlayPicture* top = getOverlayPicture(overlay, 0x50);
    tOverlayPicture* end = getOverlayPicture(overlay, 0x51);
    float middle = height - top->Height - end->Height;
    drawPicture(overlay, 0x50, 8, x, y, 1.0f, 1.0f);
    drawPicture(overlay, 0x4F, 8, x, y + top->Height, 1.0f, middle);
    drawPicture(overlay, 0x51, 8, x, bottom - end->Height, 1.0f, 1.0f);
    drawPicture(overlay, 0x50, 7, right, bottom, 1.0f, 1.0f);
    drawPicture(overlay, 0x4F, 1, right, y + end->Height, 1.0f, middle);
    drawPicture(overlay, 0x51, 7, right, y + end->Height, 1.0f, 1.0f);
    drawPicture(overlay, 0x4E, 0, x, y, width, height);
    D_00295E90.func_0011ED38(1);
}
#endif

INCLUDE_ASM("ui/overlayman", drawDialogue);
#ifdef SKIP_ASM
// 85.8%: checked against the assembly; registers; one subtraction of 2 is an addition of -2 in retail
// Draws a dialogue in the middle of the screen: its box, the title and the answers, the chosen one with a bar and
// an arrow.
void drawDialogue(cBackdropOverlay* overlay, void* title, const unsigned short** texts, int count, int selected,
                   int arrow)
{
    const unsigned short* heading = reinterpret_cast<const unsigned short*>(title);
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ECF8(1);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    cFont* font = D_002852F8.getGame()->MenuFont;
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
    overlay->UnknownC8 = height;
    overlay->UnknownC4 = width;
    float top = 240.0f - height * 0.5f;
    float left = 320.0f - width * 0.5f;
    overlay->UnknownBC = top;
    overlay->UnknownC0 = left;
    drawPictureBox(overlay, left + 45.0f, top, width - 90.0f, height);
    int layer = D_002913B0.Unknown14;
    if (selected >= 0) {
        float bar = font->MaxCharHeight;
        float y = top + 30.0f + selected * line;
        float x = left + 28.0f;
        if (heading) {
            y += 30.0f;
        }
        D_00295E90.func_0011ECD8(-1, 1);
        gShapeRenderer.setColour(0.7f, 40.0f / 255.0f, 75.0f / 255.0f, 200.0f / 255.0f);
        gShapeRenderer.drawRect(x + 14.0f, y - 2.0f, width - 25.0f - 25.0f, bar);
        D_00295E90.SetDrawLayer(layer + 1);
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        drawPicture(overlay, arrow, 0x20, x, y + bar * 0.35, 1.0f, 1.0f);
    }
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    float y = top + 30.0f;
    float middle = left + width * 0.5f;
    if (heading) {
        int titleWidth = font->textExtent(heading, 0, 1.2f);
        font->textShadowed(1.2f, middle - titleWidth * 0.5f, y - 4.0f, heading);
        y += 30.0f;
    }
    float x = left + 45.0f;
    for (int i = 0; i < count; i++) {
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        if (i == selected) {
            gShapeRenderer.setColour(1.0f, 1.0f, 0.8235294f, 0.0f);
        }
        font->textShadowed(x, y, texts[i]);
        y += line;
    }
    D_00295E90.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("ui/overlayman", drawTitledList);
#ifdef SKIP_ASM
// 84.7%: checked against the assembly; 4 bytes shorter; float registers differ
// Draws a titled list of lines down from y, with a bar and a picture on the one chosen (-1: none).
extern "C" void drawTitledList(cScreenOverlay* overlay, const unsigned short* title, const unsigned short** lines,
                              int count, int selected, int picture, float x, float y)
{
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ECF8(1);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    cFont* font = D_002852F8.getGame()->MenuFont;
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
    int layer = D_002913B0.Unknown14;
    float width = widest + 90.0f;
    if (selected >= 0) {
        float barHeight = font->MaxCharHeight;
        float barX = x + 28.0f;
        float barWidth = width - 25.0f;
        float barY = y + 30.0f + chosen * line;
        if (title) {
            barY += 30.0f;
        }
        D_00295E90.func_0011ECD8(-1, 1);
        gShapeRenderer.setColour(0.7f, 0.15686275f, 0.29411766f, 0.78431374f);
        gShapeRenderer.drawRect(barX + 14.0f, barY + -2.0f, barWidth, barHeight);
        D_00295E90.SetDrawLayer(layer + 1);
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        drawPicture(overlay, picture, 0x20, barX, barY + barHeight * 0.35f, 1.0f, 1.0f);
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
    for (int j = 0; j < count; j++) {
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        if (j == selected) {
            gShapeRenderer.setColour(1.0f, 1.0f, 0.8235294f, 0.0f);
        }
        font->textShadowed(left, lineY, lines[j]);
        lineY += line;
    }
    D_00295E90.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("ui/overlayman", getMessageAnswer__16cBackdropOverlayi);
#ifdef SKIP_ASM
// Which of the dialogue's three answers the pad chooses (0: none).
int cBackdropOverlay::getMessageAnswer(int pad)
{
    int pressed = getPressed(pad);
    if (UnknownDC && (pressed & 0x40)) {
        playBackSound();
        UnknownCC = 0;
        return 3;
    }
    if (UnknownD8 && (pressed & 0x120)) {
        playBackSound();
        UnknownCC = 0;
        return 2;
    }
    if (UnknownD4 && (pressed & 0x800)) {
        playConfirmSound();
        UnknownCC = 0;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AAE20__16cBackdropOverlay);
#ifdef SKIP_ASM
// 93.0%: checked against the assembly; the registers and order of the two loops' induction variables
void cBackdropOverlay::func_001AAE20()
{
    tBackdropPanel* panel = Panels;
    for (int i = 0; i < 5; i++, panel++) {
        panel->Unknown0C -= 1.0f / 60.0f;
        func_001AAED0(this, i);
    }
    int j = 0;
    tBackdropArrow* arrow = Arrows;
    for (; j < 3; j++, arrow++) {
        arrow->Unknown04 -= arrow->Unknown00 * (1.0f / 60.0f);
        updateArrow(j);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AAED0);
#ifdef SKIP_ASM
// Fades one of the backdrop's five pictures in and out; a new one is placed inside the dialogue when it has faded or
// left it (retail tests the lower edge with x).
void func_001AAED0(cBackdropOverlay* overlay, int index)
{
    tBackdropPanel* panel = &overlay->Panels[index];
    if (panel->Unknown0C <= 0.0f || panel->Unknown00[0] < overlay->UnknownC0 + 35.0f
        || overlay->UnknownC0 + overlay->UnknownC4 - 35.0f < panel->Unknown00[0]
        || panel->Unknown00[1] < overlay->UnknownBC + 35.0f
        || overlay->UnknownBC + overlay->UnknownC8 - 35.0f < panel->Unknown00[0]) {
        float life = 2.0f - static_cast<float>(BXrand() % 100) * 0.01f;
        *reinterpret_cast<float*>(&panel->Unknown10) = life;
        panel->Unknown0C = life;
        panel->Unknown00[0] = overlay->UnknownC0 + 35.0f
            + static_cast<float>(BXrand() % static_cast<int>(overlay->UnknownC4 - 70.0f));
        panel->Unknown00[1] = overlay->UnknownBC + 35.0f
            + static_cast<float>(BXrand() % static_cast<int>(overlay->UnknownC8 - 70.0f));
    }
    float life = *reinterpret_cast<float*>(&panel->Unknown10);
    if (panel->Unknown0C < life * 0.5f) {
        panel->Unknown00[2] = panel->Unknown0C;
    } else {
        panel->Unknown00[2] = life - panel->Unknown0C;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateArrow__16cBackdropOverlayi);
#ifdef SKIP_ASM
void cBackdropOverlay::updateArrow(int index)
{
    tBackdropArrow* arrow = &Arrows[index];
    if (arrow->Unknown00 <= 0.0f || arrow->Unknown04 + UnknownC4 * 0.8f < UnknownC0 || arrow->Unknown08[0] < UnknownBC ||
        UnknownBC + UnknownC8 < arrow->Unknown08[0]) {
        arrow->Unknown04 = UnknownC0 + UnknownC4;
        unsigned int chance = BXrand() % 100u;
        arrow->Unknown00 = (1.0f - chance * 0.002f) * 200.0f;
        arrow->Unknown08[0] = UnknownBC + UnknownC8 * (0.9f - index * 0.04f);
    }
    arrow->Unknown08[1] = arrow->Unknown04;
    arrow->Unknown08[2] = arrow->Unknown04 + UnknownC4 * 0.8f;
    if (arrow->Unknown08[1] < UnknownC0) {
        arrow->Unknown08[1] = UnknownC0;
    }
    if (UnknownC0 + UnknownC4 < arrow->Unknown08[2]) {
        arrow->Unknown08[2] = UnknownC0 + UnknownC4;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __15cResultsOverlayi);
#ifdef SKIP_ASM
cResultsOverlay::cResultsOverlay()
{
    gHiScoreTitles[0] = text(0x1F);
    gHiScoreTitles[1] = text(0x20);
    gHiScoreColumnTitles[0] = text(0x21);
    gHiScoreColumnTitles[1] = text(0x22);
    gHiScoreColumnTitles[2] = text(0x23);
    setColumns(125.0f);
    BlinkOn = 0;
    BlinkTicks = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", setColumns__15cResultsOverlayf);
#ifdef SKIP_ASM
// Lays out the 17 column positions: the first from x, each next one a step further.
void cResultsOverlay::setColumns(float x)
{
    float width = D_002852F8.getGame()->MenuFont->MaxCharHeight;
    float height = D_002852F8.getGame()->TitleFont->MaxCharHeight;
    D_002C5218 = x;
    gResultsRowPositions[0] = x + width + 4.0f;
    float step = height + 2.0f;
    for (int i = 1; i <= 16; i++) {
        gResultsRowPositions[i] = gResultsRowPositions[i - 1] + step;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", clear__15cResultsOverlay);
#ifdef SKIP_ASM
void cResultsOverlay::clear()
{
    MEM_fill(gResultsHeadings, 0, 0x400);
    MEM_fill(gResultsCells, 0, 0x4000);
    MEM_fill(gResultsText, 0, 0x20);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AB548__15cResultsOverlay);
#ifdef SKIP_ASM
// 85.7%: checked against the assembly; 12 bytes longer; float registers differ
// Draws what every result screen has: the course's picture, the rule under the heading, and the lines offered with a
// bar and an arrow on the one chosen.
void cResultsOverlay::func_001AB548()
{
    cBackdropOverlay* backdrop = this;
    drawBackdrop();
    D_00295E90.SetDrawLayer(5);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 0);
    drawPicture(backdrop, D_0028AD68[D_0027B810[0x9D]], 4, 40.0f, 70.0f, 1.0f, 1.0f);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    D_00295E90.func_0011ECD8(-1, 1);
    D_00295E90.func_0011ED48(3);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    gShapeRenderer.drawRect(100.0f, 78.5f, 500.0f, 3.0f);
    drawPicture(backdrop, 0x6C, 0x20, 100.0f, 80.0f, 0.5f, 0.5f);
    cFont* font = D_002852F8.getGame()->MenuFont;
    D_00295E90.SetDrawLayer(6);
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
        D_00295E90.func_0011ECD8(-1, 1);
        gShapeRenderer.setColour(0.7f, 0.15686275f, 0.29411766f, 0.78431374f);
        gShapeRenderer.drawRect(left + 14.0f, top + -2.0f, width, line);
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        drawPicture(backdrop, 0x58, 0x20, left, top + line * 0.35f, 1.0f, 1.0f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AB870);
#ifdef SKIP_ASM
extern "C" void func_001AB870()
{
    D_00295E90.SetDrawLayer(5);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    D_00295E90.func_0011ECD8(-1, 1);
    D_00295E90.func_0011ED48(3);
    gShapeRenderer.drawRect(308.5f, 80.0f, 3.0f, 400.0f);
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__15cResultsOverlay);
#ifdef SKIP_ASM
void cResultsOverlay::updateOverlay()
{
    func_001AAE20();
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
// 74.2%: checked against the assembly; registers; retail stores the colour again in places where ours does not
extern "C" void func_00130720(void*);
// Draws a results screen: the title, the column headings, the table and the prompts at the bottom right.
void cResultsOverlay::renderFront()
{
    ASSERT(NumRows < 17);
    ASSERT(NumPrompts < 6);
    cFont* title = D_002852F8.getGame()->TitleFont;
    cFont* menu = D_002852F8.getGame()->MenuFont;
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    menu->textf(1.2f, 110.0f, 85.0f, gResultsTitle);

    unsigned short* headings = reinterpret_cast<unsigned short*>(gResultsHeadings);
    for (int i = 0; i < NumColumns; i++) {
        const unsigned short* heading = headings + i * 0x40;
        if (heading) {
            float x;
            switch (gResultsColumnAlign[i]) {
            case 0:
                x = gResultsColumnPositions[i];
                break;
            case 1:
                x = (gResultsColumnPositions[i + 1] + gResultsColumnPositions[i] - menu->textExtent(heading, 0, 1.0f)) * 0.5f;
                break;
            case 2:
                x = gResultsColumnPositions[i + 1] - menu->textExtent(heading, 0, 1.0f);
                break;
            default:
                x = gResultsColumnPositions[i];
                break;
            }
            int colour = gResultsColumnColours[i];
            gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
            if (colour == 0) {
                gShapeRenderer.setColour(1.0f, 1.0f, 0.8235294f, 0.0f);
            } else if (colour == 1) {
                gShapeRenderer.setColour(1.0f, 1.0f, 0.3f, 0.3f);
            }
            menu->textShadowed(x, D_002C5218, heading);
        }
    }

    for (int row = 0; row < NumRows; row++) {
        for (int column = 0; column < NumColumns; column++) {
            gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
            if (gResultsRowColours[row] != -1 || gResultsColumnColours[column] != -1) {
                int colour = gResultsColumnColours[column];
                if (colour < gResultsRowColours[row]) {
                    colour = gResultsRowColours[row];
                }
                if (colour == 0) {
                    gShapeRenderer.setColour(1.0f, 1.0f, 0.8235294f, 0.0f);
                } else if (colour == 1) {
                    gShapeRenderer.setColour(1.0f, 1.0f, 0.5f, 0.0f);
                }
            }
            const unsigned short* cell =
                reinterpret_cast<unsigned short*>(gResultsCells) + column * 0x400 + row * 0x40;
            if (cell) {
                cFont* font = gResultsText[column] ? menu : title;
                float x;
                switch (gResultsColumnAlign[column]) {
                case 0:
                    x = gResultsColumnPositions[column];
                    break;
                case 1:
                    x = (gResultsColumnPositions[column + 1] + gResultsColumnPositions[column] - font->textExtent(cell, 0, 1.0f)) * 0.5f;
                    break;
                case 2:
                    x = gResultsColumnPositions[column + 1] - font->textExtent(cell, 0, 1.0f);
                    break;
                default:
                    x = gResultsColumnPositions[column];
                    break;
                }
                font->textShadowed(x, gResultsRowPositions[row], cell);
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
        float x = 615.0f - widest;
        float y = 450.0f;
        float line = menu->MaxCharHeight + 4.0f;
        for (int i = NumPrompts - 1; i >= 0; i--) {
            gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
            if (i == Selected) {
                gShapeRenderer.setColour(1.0f, 1.0f, 0.8235294f, 0.0f);
            }
            menu->textShadowed(x, y, Prompts[i].Text);
            y -= line;
        }
    }
    void* extra = *reinterpret_cast<void**>(reinterpret_cast<char*>(D_002852F8.getGame()) + 0x2C);
    if (extra) {
        func_00130720(extra);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __17cPauseMenuOverlayi);
#ifdef SKIP_ASM
cPauseMenuOverlay::cPauseMenuOverlay()
{
    gPauseOptionTexts[0] = text(0x1C5);
    gPauseOptionTexts[1] = text(0x1C4);
    gPauseOptionTexts[2] = text(0x1C3);
    MEM_fill(Menus, 0, sizeof(Menus));
    setupMainMenu();
    setupOptionsMenu();
    Depth = -1;
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__17cPauseMenuOverlayi);
#ifdef SKIP_ASM
void cPauseMenuOverlay::onShow(int arg)
{
    pushMenu(0);
    tPauseMenu* menu = &Menus[1];
    Unknown3FC = true;
    for (int i = 0; i < menu->Count; i++) {
        tPauseMenuItem* item = &menu->Items[i];
        switch (item->Type) {
        case 10:
            item->Value = (int)(*reinterpret_cast<float*>(reinterpret_cast<char*>(gpBXAudio) + 0x8B6D8) * 50.0f);
            break;
        case 11:
            item->Value = (int)(*reinterpret_cast<float*>(reinterpret_cast<char*>(gpBXAudio) + 0x8B6DC) * 50.0f);
            break;
        case 12:
            item->Value = (int)(*reinterpret_cast<float*>(reinterpret_cast<char*>(gpBXAudio) + 0x8B6E0) * 50.0f);
            break;
        case 15:
            item->Value = (int)(*reinterpret_cast<float*>(reinterpret_cast<char*>(gpBXAudio) + 0x8B6E4) * 50.0f);
            break;
        case 9:
            item->Value = *reinterpret_cast<int*>(reinterpret_cast<char*>(gpBXAudio) + 0x35F80);
            break;
        case 6:
            item->Value = (int)(D_002852F8.getGame()->getBrightness() * 50.0f);
            break;
        case 7:
            item->Value = D_002852F8.getGame()->getHUDDetail();
            break;
        case 8:
            item->Value = D_002852F8.getGame()->getSplitMode();
            break;
        default:
            item->Value = 0;
            break;
        }
    }
    SaveState = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__17cPauseMenuOverlay);
#ifdef SKIP_ASM

// Draws the pause screen: the progress overlay, the memory card's dialogue, or the menu on top with its title.
void cPauseMenuOverlay::renderBack()
{
    tPauseMenu* menu = Stack[Depth];
    if (UnknownCC) {
        drawPromptMessage();
        return;
    }
    drawPanels();
    if (SaveState == 2) {
        drawBackdrop();
        return;
    }
    D_00295E90.SetDrawLayer(0xC);
    if (menu->Unknown118) {
        (this->*menu->Unknown118)();
    }
    const unsigned short* title = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x1C8);
    cFont* font = D_002852F8.getGame()->MenuFont;
    float fontHeight = font->MaxCharHeight;
    float x = UnknownC0 + 28.0f;
    float y = UnknownBC + UnknownC8 - fontHeight - 5.0f;
    D_00295E90.SetDrawLayer(0xE);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    drawPicture(this, 0x57, 0x20, x, y + fontHeight * 0.35f, 1.0f, 1.0f);
    font->textShadowed(UnknownC0 + 45.0f, y, title);
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::renderFront()
{
    if (!UnknownCC) {
        if (SaveState == 2) {
            drawManagerState();
        } else {
            tPauseMenu* menu = Stack[Depth];
            if (menu->OnSelect) {
                (this->*menu->OnSelect)();
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// 97.0%: 4 bytes shorter
// The pause screen's update: the save in progress, the dialogue's answer, or the menu on top.
void cPauseMenuOverlay::updateOverlay()
{
    func_001AAE20();
    if (SaveState == 2) {
        update();
        if (Unknown44 == 1) {
            if (mCanCancel) {
                gGameData.applyOptions();
            }
            SaveState = 0;
            ManagerLoseState();
        }
        return;
    }
    if (UnknownCC) {
        int result = getMessageAnswer(-1);
        if (result == 0) {
            return;
        }
        if (result == 3 && SaveState != 1) {
            return;
        }
        if (result == 2) {
            SaveState = 0;
            return;
        }
        if (result == 1 && SaveState == result) {
            SaveState = 2;
            for (int i = 0; i < 4; i++) {
                gGameData.clearNew(i);
            }
            TitleText = 0xB1;
            ManagerGainState();
            *reinterpret_cast<int*>(reinterpret_cast<char*>(Unknown16C) + 0x24) = 0x1274;
            Unknown28 = 0x20DFC;
            ASSERT(this);
            writeSetFileType(1);
            update();
            ManagerStart();
            return;
        }
        if (Unknown3FC) {
            gGameData.applyOptions();
            gGameData.clearAllNew();
            D_002852F8.getGame()->IsLeaving = true;
        } else {
            for (int i = 0; i < 4; i++) {
                gGameData.clearNew(i);
            }
            D_002852F8.getGame()->restart();
        }
        popMenu();
        return;
    }
    tPauseMenu* menu = Stack[Depth];
    if (menu->Unknown110) {
        (this->*menu->Unknown110)();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", measureMenu__17cPauseMenuOverlayP10tPauseMenu);
#ifdef SKIP_ASM
// 98%: the float registers of the two maxima are swapped.
void cPauseMenuOverlay::measureMenu(tPauseMenu* menu)
{
    cFont* font = D_002852F8.getGame()->MenuFont;
    float values = 0.0f;
    float labels = values;
    for (int i = 0; i < menu->Count; i++) {
        if (values < menu->Items[i].Unknown04) {
            values = menu->Items[i].Unknown04;
        }
        float width = font->textExtent(menu->Items[i].Unknown14, 0, 1.0f);
        if (labels < width) {
            labels = width;
        }
    }
    float line = font->MaxCharHeight + 4.0f;
    float width = labels + values + 90.0f;
    float height = menu->Count * line + 90.0f;
    menu->Unknown10 = values;
    menu->Unknown00 = width;
    menu->Unknown04 = height;
    menu->Unknown08 = 320.0f - width * 0.5f;
    menu->Unknown0C = 240.0f - height * 0.5f;
}
#endif

#ifdef SKIP_ASM
struct tPauseStack { // the menus open, and their number (descriptive name)
    tPauseMenu* Items[2];
};
#endif

INCLUDE_ASM("ui/overlayman", pushMenu__17cPauseMenuOverlayi);
#ifdef SKIP_ASM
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
    UnknownBC = menu->Unknown0C;
    UnknownC0 = menu->Unknown08;
    UnknownC4 = menu->Unknown00;
    UnknownC8 = menu->Unknown04;
    if (menu->OnOpen) {
        (this->*menu->OnOpen)();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", popMenu__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// 92.9%: checked against the assembly; retail makes the stack's address in $v0 and copies it to $s1
void cPauseMenuOverlay::popMenu()
{
    tPauseStack* stack = reinterpret_cast<tPauseStack*>(Stack);
    tPauseMenu* menu = stack->Items[Depth];
    if (menu->OnClose) {
        (this->*menu->OnClose)(1);
    }
    if (--Depth < 0) {
        D_002852F8.getGame()->OverlayMan->hideOverlay(6, -1);
        if (*reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()) + 0x44) != 1) {
            gpBXAudio->ResumeAudio();
        }
    } else {
        gpBXAudio->MUSIC_Pause();
        tPauseMenu* top = stack->Items[Depth];
        UnknownBC = top->Unknown0C;
        UnknownC0 = top->Unknown08;
        UnknownC4 = top->Unknown00;
        UnknownC8 = top->Unknown04;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", setupMainMenu__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// 96.2%: checked against the assembly; registers
void cPauseMenuOverlay::setupMainMenu()
{
    int mode = D_0027B810[0x9E];
    const unsigned short* title = text(0x1D2);
    const unsigned short* resume = text(0x1D3);
    const unsigned short* restart = text(0x1D4);
    const unsigned short* options = text(0x1D5);
    const unsigned short* quit = text(0x1D6);
    tPauseMenu* menu = &Menus[0];
    menu->Unknown10C = const_cast<unsigned short*>(title);
    int count = 0;
    setPauseItem(menu->Items[count++], 1, resume);
    if (!(mode == 4 || mode == 5)) {
        setPauseItem(menu->Items[count++], 3, restart);
    }
    setPauseItem(menu->Items[count++], 5, options);
    setPauseItem(menu->Items[count++], 4, quit);
    menu->Count = count;
    menu->Unknown110 = &cPauseMenuOverlay::updateMainMenu;
    menu->Unknown118 = &cPauseMenuOverlay::drawMainMenu;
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
    tPauseMenu* menu = &Menus[0];
    for (int i = 0; i < menu->Count; i++) {
        texts[i] = menu->Items[i].Unknown14;
    }
    drawDialogue(this, menu->Unknown10C, texts, menu->Count, menu->Selected, 0x58);
}
#endif

INCLUDE_ASM("ui/overlayman", updateMainMenu__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// 89.4%: checked against the assembly; retail shares one call of setMessage between case 3 and both ways of
// case 4; here they are separate
void cPauseMenuOverlay::updateMainMenu()
{
    tPauseMenu* menu = &Menus[0];
    int buttons = getPressed(-1);
    if (buttons & 0x120) {
        playBackSound();
        popMenu();
        return;
    } else if (buttons & 0x20001) {
        playMoveSound();
        if (--menu->Selected < 0) {
            menu->Selected = menu->Count - 1;
        }
    } else if (buttons & 0x40002) {
        playMoveSound();
        if (++menu->Selected == menu->Count) {
            menu->Selected = 0;
        }
    } else if (buttons & 0x800) {
        playConfirmSound();
        switch (Menus[0].Items[menu->Selected].Type) {
        case 1:
            popMenu();
            break;
        case 3:
            Unknown3FC = false;
            SaveState = 0;
            setMessage(D_002C522C, 0, D_002C5224, 0, D_002C5220);
            break;
        case 5:
            pushMenu(1);
            break;
        case 4:
            Unknown3FC = true;
            if (gGameData.takeSoundOptions()) {
                SaveState = 1;
                setMessage(D_002C5228, 0, D_002C5224, D_002C5220, D_002C521C);
            } else {
                SaveState = 0;
                setMessage(D_002C522C, 0, D_002C5224, 0, D_002C5220);
            }
            break;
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
    item.Unknown14 = label;
    item.Unknown04 = width;
    item.Max = count;
    item.Wraps = counted;
    item.Value = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", setupOptionsMenu__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// 70.1%: checked against the assembly; 16 bytes shorter; retail keeps the lines' addresses and values in other
// registers
// Makes the second menu (the options): difficulty-like choice, the music's song and the fixed lines.
void cPauseMenuOverlay::setupOptionsMenu()
{
    tPauseMenu* menu = &Menus[1];
    cFont* font = D_002852F8.getGame()->MenuFont;
    const unsigned short* title = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x1C9);
    const unsigned short* first = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x1CA);
    const unsigned short* labels[6];
    labels[0] = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x1CB);
    labels[1] = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x1CD);
    labels[2] = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x1CE);
    labels[3] = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x1CF);
    labels[4] = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x1D0);
    labels[5] = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x1D1);
    menu->Unknown10C = const_cast<unsigned short*>(title);
    int count = 0;
    setPauseOption(menu->Items[count], 6, first, 249.0f, 50, 0);
    count++;
    int widest = 0;
    for (int i = 0; i < 3; i++) {
        int width = font->textExtent(gPauseOptionTexts[i], 0, 1.0f);
        if (widest < width) {
            widest = width;
        }
    }
    setPauseOption(menu->Items[count], 7, labels[0], widest + 10.0f + 35.0f, 3, 1);
    count++;
    int songs = gpBXAudio->getNumActiveSongs();
    gpBXAudio->MUSIC_SelectSong(0);
    int longest = 0;
    for (int j = 0; j < songs; j++) {
        const char* audio = reinterpret_cast<const char*>(gpBXAudio);
        int width = font->textExtent(audio + *reinterpret_cast<const int*>(audio + 0x35F80) * 32 + 0x35B7C, 0, 1.0f);
        if (longest < width) {
            longest = width;
        }
        gpBXAudio->func_00207268();
    }
    gpBXAudio->MUSIC_SelectSong(0);
    setPauseOption(menu->Items[count], 9, labels[1], longest + 10.0f + 35.0f, songs, 1);
    count++;
    setPauseOption(menu->Items[count], 10, labels[2], 249.0f, 50, 0);
    count++;
    setPauseOption(menu->Items[count], 12, labels[3], 249.0f, 50, 0);
    count++;
    setPauseOption(menu->Items[count], 15, labels[4], 249.0f, 50, 0);
    count++;
    setPauseOption(menu->Items[count], 11, labels[5], 249.0f, 50, 0);
    count++;
    menu->Count = count;
    menu->Unknown110 = &cPauseMenuOverlay::updateOptionsMenu;
    menu->Unknown118 = &cPauseMenuOverlay::drawOptionsMenuBack;
    menu->OnSelect = &cPauseMenuOverlay::drawOptionsMenu;
    measureMenu(menu);
    ASSERT(menu->Count < 11);
}
#endif

INCLUDE_ASM("ui/overlayman", drawOptionsMenuBack__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// 65.3%: checked against the assembly; registers and the float constants' order
// Draws the second menu's frame: its box, the bar and arrow behind the chosen line, and the sliders.
void cPauseMenuOverlay::drawOptionsMenuBack()
{
    tPauseMenu* menu = &Menus[1];
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    cFont* font = D_002852F8.getGame()->MenuFont;
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ECF8(1);
    D_00295E90.SetDrawLayer(0xC);
    drawPictureBox(this, menu->Unknown08 + 45.0f, menu->Unknown0C, menu->Unknown00 - 90.0f, menu->Unknown04);
    float height = font->MaxCharHeight;
    float line = height + 4.0f;
    float left = UnknownC0 + 28.0f;
    float width = UnknownC4 - menu->Unknown10 - 35.0f;
    D_00295E90.func_0011ECD8(-1, 1);
    float chosen = menu->Unknown0C + 2.0f + 30.0f + 30.0f + menu->Selected * line;
    gShapeRenderer.setColour(0.7f, 40.0f / 255.0f, 75.0f / 255.0f, 200.0f / 255.0f);
    gShapeRenderer.drawRect(left + 14.0f, chosen - 2.0f - 1.0f, width, height);
    D_00295E90.SetDrawLayer(0xE);
    gShapeRenderer.setColour(1.0f, 1.0f, 0.8235294f, 0.0f);
    drawPicture(this, 0x65, 0x20, left, chosen + height * 0.3f, 1.0f, 0.7f);
    float x = menu->Unknown08 + menu->Unknown00 - menu->Unknown10 + 10.0f;
    float y = menu->Unknown0C + 30.0f + 30.0f;
    tOverlayPicture* bar = getOverlayPicture(this, 0x54);
    float offset = (line - bar->Height * 0.55f) * 0.5f;
    for (int i = 0; i < menu->Count; i++) {
        tPauseMenuItem* item = &menu->Items[i];
        if (item->Wraps == 0) {
            float part = static_cast<float>(item->Value) / item->Max;
            float top = y + offset;
            float from = x + 17.0f;
            float filled = part * 170.0f;
            gShapeRenderer.setColour(1.0f, 1.0f, 0.2f, 0.2f);
            drawPicture(this, 0x54, 0, from, top, filled, 0.55f);
            gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
            drawPicture(this, 0x54, 0, from + filled, top, (1.0f - part) * 170.0f, 0.55f);
            drawPicture(this, 0x55, 0, x, top, 1.0f, 0.55f);
            drawPicture(this, 0x55, 0xB, x + 170.0f + 17.0f + 17.0f, top, 1.0f, 0.55f);
        }
        y += line;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawOptionsMenu__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// 84.3%: checked against the assembly; 4 bytes longer; the saved registers are given out differently
// Draws the pause screen's second menu: its title, then each line with its value, the chosen one highlighted.
void cPauseMenuOverlay::drawOptionsMenu()
{
    tPauseMenu* menu = &Menus[1];
    cFont* font = D_002852F8.getGame()->MenuFont;
    D_00295E90.SetDrawLayer(0xE);
    float line = font->MaxCharHeight + 4.0f;
    int titleWidth = font->textExtent(reinterpret_cast<const unsigned short*>(menu->Unknown10C), 0, 1.0f);
    float x = menu->Unknown08 + menu->Unknown00 * 0.5f - titleWidth * 0.5f;
    float y = menu->Unknown0C + 30.0f;
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    font->textShadowed(x, y, reinterpret_cast<const unsigned short*>(menu->Unknown10C));
    y += 30.0f;
    float valueX = menu->Unknown08 + menu->Unknown00 - menu->Unknown10 + 10.0f;
    for (int i = 0; i < menu->Count; i++) {
        tPauseMenuItem* item = &menu->Items[i];
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        if (i == menu->Selected) {
            gShapeRenderer.setColour(1.0f, 1.0f, 0.8235294f, 0.0f);
        }
        font->textShadowed(menu->Unknown08 + 45.0f, y, item->Unknown14);
        switch (item->Type) {
        case 7:
            font->textShadowed(valueX, y, gPauseOptionTexts[item->Value]);
            break;
        case 9: {
            const char* audio = reinterpret_cast<const char*>(gpBXAudio);
            font->textShadowed(1.0f, valueX, y,
                                audio + *reinterpret_cast<const int*>(audio + 0x35F80) * 32 + 0x35B7C);
            break;
        }
        }
        y += line;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOptionsMenu__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// 95.7%: checked against the assembly; registers and branch layout
void cPauseMenuOverlay::updateOptionsMenu()
{
    tPauseMenu* page = &Menus[1];
    int pressed = getPressed(-1);
    int held = getPressedRepeat(-1);
    if (pressed & 0x20) {
        playBackSound();
        popMenu();
        return;
    }
    if (pressed & 0x100) {
        playBackSound();
        while (Depth >= 0) {
            popMenu();
        }
    } else if (held & 0x18000C) {
        tPauseMenuItem* item = &page->Items[page->Selected];
        if (item->Wraps) {
            if (held & 0x80004) {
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
        } else if (held & 0x80004) {
            if (item->Value < item->Max) {
                item->Value++;
            }
        } else if (item->Value > 0) {
            item->Value--;
        }
        switch (item->Type) {
        case 10: {
            if (held & 0x80004) {
                gpBXAudio->IncMasterVolume();
            } else {
                gpBXAudio->DecMasterVolume();
            }
            int value = static_cast<int>(gpBXAudio->Unknown8B6D8 * 50.0f);
            if (item->Value != value) {
                gpBXAudio->PlayVolumeTick(2);
            }
            item->Value = value;
            return;
        }
        case 11: {
            if (held & 0x80004) {
                gpBXAudio->IncMusicVolume();
            } else {
                gpBXAudio->DecMusicVolume();
            }
            int value = static_cast<int>(gpBXAudio->Unknown8B6DC * 50.0f);
            if (item->Value != value) {
                gpBXAudio->PlayVolumeTick(5);
            }
            item->Value = value;
            return;
        }
        case 12: {
            if (held & 0x80004) {
                gpBXAudio->IncSpeechVolume();
            } else {
                gpBXAudio->DecSpeechVolume();
            }
            int value = static_cast<int>(gpBXAudio->Unknown8B6E0 * 50.0f);
            if (item->Value != value) {
                gpBXAudio->PlayVolumeTick(3);
            }
            item->Value = value;
            return;
        }
        case 15: {
            if (held & 0x80004) {
                gpBXAudio->IncSpeechAmount();
            } else {
                gpBXAudio->DecSpeechAmount();
            }
            int value = static_cast<int>(gpBXAudio->Unknown8B6E4 * 50.0f);
            if (item->Value != value) {
                gpBXAudio->PlayVolumeTick(4);
            }
            item->Value = value;
            return;
        }
        case 9:
            if (held & 0x80004) {
                gpBXAudio->func_00207268();
            } else {
                gpBXAudio->func_00207218();
            }
            gpBXAudio->StartMusic();
            return;
        case 6:
            D_002852F8.getGame()->setBrightness(item->Value / 50.0f);
            break;
        case 7:
            D_002852F8.getGame()->setHUDDetail(item->Value);
            break;
        case 8:
            D_002852F8.getGame()->setSplitMode(item->Value != 0);
            break;
        }
        playConfirmSound();
    } else if (pressed & 0x20001) {
        playMoveSound();
        if (--page->Selected < 0) {
            page->Selected = page->Count - 1;
        }
    } else if (pressed & 0x40002) {
        playMoveSound();
        if (++page->Selected == page->Count) {
            page->Selected = 0;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__17cCountdownOverlayi);
#ifdef SKIP_ASM
void cCountdownOverlay::onShow(int arg)
{
    GoFrames = 90;
    float time = reinterpret_cast<tOverlayAIView*>(D_002852F8.getGame()->AI)->Time * (1.0f / 60.0f);
    int count = -static_cast<int>(time);
    Number = count + 1;
    Progress = 1.0f - time - count;
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__17cCountdownOverlay);
#ifdef SKIP_ASM
void cCountdownOverlay::updateOverlay()
{
    if (!D_002852F8.getGame()->OverlayMan->isGamePaused()) {
        tOverlayAIView* ai = reinterpret_cast<tOverlayAIView*>(D_002852F8.getGame()->AI);
        if (ai->State == 3) {
            float time = ai->Time * (1.0f / 60.0f);
            int count = -static_cast<int>(time);
            Number = count + 1;
            Progress = 1.0f - time - count;
        } else if (--GoFrames < 0) {
            D_002852F8.getGame()->OverlayMan->hideOverlay(4, -1);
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
// 89.9%: checked against the assembly; retail calls drawPicture and drawNumber where ours tail-jumps
void cCountdownOverlay::renderBack()
{
    if (!D_002852F8.getGame()->OverlayMan->isGamePaused()) {
        ASSERT((unsigned int)Number < 10);
        D_00295E90.SetDrawLayer(9);
        if (Number == 0) {
            float alpha = 1.0f;
            if (Progress > 0.5f) {
                alpha = 2.0f - (Progress + Progress);
            }
            gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
            drawPicture(this, 0xB, 0x20, 320.0f, 240.0f, Progress * 1.8f, Progress * 1.8f);
        } else {
            gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
            drawNumber(this, 1, Number, 0x20, 320.0f, 240.0f, Progress, Progress, 0.0f);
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
void cPopAsyncLoadOverlay::renderBack()
{
    float time = Frames * (1.0f / 120.0f);
    D_00295E90.SetDrawLayer(0x13);
    float size = fSin(time * EA::Math::kPi) * 0.5f;
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    drawPicture(this, 0x66, 0x20, 542.0f, 452.0f, size, 0.5f);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    drawPicture(this, 0x66, 0x20, 540.0f, 450.0f, size, 0.5f);
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__20cPopAsyncLoadOverlay);
#ifdef SKIP_ASM
void cPopAsyncLoadOverlay::renderFront()
{
    cFont* font = D_002852F8.getGame()->MenuFont;
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    font->textShadowed(560.0f, 440.0f, "Loading...");
}
#endif

INCLUDE_ASM("ui/overlayman", addPopLines__17cPopFinishOverlayPC8tPopLinei);
#ifdef SKIP_ASM
// 91.3%: checked against the assembly; the line pointer's copy and the two index registers differ
void cPopFinishOverlay::addPopLines(const tPopLine* line, int view)
{
    ASSERT(line);
    int count = Unknown44[view];
    tPopLine* lines = gPopLines[view];
    if (count > 0) {
        count--;
    }
    while (line->Type != -1) {
        ASSERT(count < 5);
        lines[count].Type = line->Type;
        lines[count].Unknown04 = line->Unknown04;
        lines[count].Unknown08 = line->Unknown08 * Unknown24;
        lines[count].Unknown0C = line->Unknown0C * Unknown28;
        count++;
        line++;
    }
    lines[count].Type = line->Type;
    count++;
    Unknown44[view] = count;
}
#endif

INCLUDE_ASM("ui/overlayman", addPopLine__17cPopFinishOverlayPC8tPopLinei);
#ifdef SKIP_ASM
void cPopFinishOverlay::addPopLine(const tPopLine* line, int view)
{
    int count = Unknown44[view];
    int* counts = Unknown44;
    ASSERT(count < 5);
    tPopLine* lines = gPopLines[view];
    if (count > 0) {
        count--;
    }
    lines[count].Type = line->Type;
    lines[count].Unknown04 = line->Unknown04;
    lines[count].Unknown08 = line->Unknown08 * Unknown24;
    lines[count].Unknown0C = line->Unknown0C * Unknown28;
    count++;
    lines[count].Type = -1;
    count++;
    counts[view] = count;
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__17cPopFinishOverlayi);
#ifdef SKIP_ASM
// 76.6%: checked against the assembly; the same stores; registers and the order the constants are loaded differ
void cPopFinishOverlay::onShow(int arg)
{
    if (arg < 0) {
        arg = 0;
    }
    ASSERT(arg < 2);
    Unknown2C[arg] = 8;
    Unknown34[arg] = 1;
    Unknown1C = 320.0f;
    Unknown20 = 240.0f;
    Unknown24 = 1.8f;
    Unknown28 = 1.8f;
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__17cPopFinishOverlay);
#ifdef SKIP_ASM
// 84.9%: checked against the assembly; registers, and where the tables' addresses are made
extern tPopLine D_002B63B8[]; // the medals' lines
extern tPopLine D_002B63E8[];
extern const tPopLine* kPlacePopLines[];
int getShowoffMedal(int score, int track);
int getRaceMedal(int place);
void cPopFinishOverlay::updateOverlay()
{
    if (D_002852F8.getGame()->OverlayMan->isGamePaused()) {
        return;
    }
    for (int i = 0; i < 2; i++) {
        if (Unknown34[i] && --Unknown2C[i] == 0) {
            Unknown34[i] = 0;
            Unknown3C[i] = 0;
            Unknown44[i] = 0;
            gViewPopText[i][0] = 0;
            switch (gGameData.Roster.Mode) {
            case 3:
            case 5: {
                char* game = reinterpret_cast<char*>(D_002852F8.getGame());
                char* rider = *reinterpret_cast<char**>(game + i * 0x80 + 0xA4);
                if (!(static_cast<float>(*reinterpret_cast<int*>(rider + 0x348)) <= 0.0f)) {
                    int score = *reinterpret_cast<int*>(rider + 0x8440);
                    func_0019A8F0(gViewPopText[i], "%d", score);
                    tRaceRoster* roster = gGameData.getRoster();
                    if (roster->NumPlayers < 2) {
                        int place = getShowoffMedal(score, roster->Track);
                        if (place != 3) {
                            Unknown3C[i] = 1;
                            addPopLine(&D_002B63B8[place], i);
                            addPopLines(kPlacePopLines[place], i);
                            addPopLines(D_002B63E8, i);
                        }
                    }
                }
                break;
            }
            case 2:
            case 8: {
                char* game = reinterpret_cast<char*>(D_002852F8.getGame());
                cBoarder* rider = *reinterpret_cast<cBoarder**>(game + i * 0x80 + 0xA4);
                Unknown3C[i] = 1;
                addPopLines(kPlacePopLines[*reinterpret_cast<int*>(reinterpret_cast<char*>(rider) + 0x9C)], i);
                addPopLines(D_002B63E8, i);
                formatTime(rider->estimateFinishTime(), gViewPopText[i]);
                break;
            }
            case 4: {
                Unknown3C[i] = 1;
                char* game = reinterpret_cast<char*>(D_002852F8.getGame());
                cBoarder* rider = *reinterpret_cast<cBoarder**>(game + i * 0x80 + 0xA4);
                int place = *reinterpret_cast<int*>(reinterpret_cast<char*>(rider) + 0x9C);
                int event = func_00154078(&gGameData);
                if (event == 3) {
                    int medal = getRaceMedal(place);
                    if (medal != event) {
                        addPopLine(&D_002B63B8[medal], i);
                    }
                }
                addPopLines(kPlacePopLines[place], i);
                addPopLines(D_002B63E8, i);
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
void cPopFinishOverlay::renderBack()
{
    if (D_002852F8.getGame()->OverlayMan->isGamePaused()) {
        return;
    }
    cReplayOverlay* replay = D_002852F8.getGame()->OverlayMan->getReplayOverlay();
    if (**reinterpret_cast<int**>(reinterpret_cast<char*>(replay) + 0x174)) {
        return;
    }
    int view = D_002852F8.getGame()->CurrentView;
    if (Unknown2C[view] > 0) {
        return;
    }
    D_00295E90.SetPixelTest(0, 2, 0.0f);
    D_00295E90.func_0011ED48(GM_BLEND_ALPHA);
    D_00295E90.SetDrawLayer(0xD);
    if (Unknown3C[view]) {
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        drawPopLines(this, gPopLines[view], 0x20, Unknown1C, Unknown20);
    } else {
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        cGame* game = D_002852F8.getGame();
        char* rider = *reinterpret_cast<char**>(reinterpret_cast<char*>(game) + game->CurrentView * 0x80 + 0xA4);
        if (*reinterpret_cast<int*>(rider + 0x348) <= 0) {
            drawPicture(this, 0xE, 0x20, Unknown1C, Unknown20, Unknown24, Unknown28);
        } else {
            drawPicture(this, 0xF, 0x20, Unknown1C, Unknown20, Unknown24, Unknown28);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__17cPopFinishOverlay);
#ifdef SKIP_ASM
void cPopFinishOverlay::renderFront()
{
    int view = D_002852F8.getGame()->CurrentView;
    if (Unknown2C[view] <= 0) {
        unsigned short* text = gViewPopText[view];
        if (text[0]) {
            float y = Unknown20 + Unknown28 * -40.0f;
            cFont* font = D_002852F8.getGame()->TitleFont;
            int width = font->textExtent(text, 0, Unknown28);
            gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 0.0f);
            font->textShadowed(Unknown28, Unknown1C - width / 2, y, text);
        }
    }
    ASSERT(this); // inferred: it keeps the call above from becoming a jump
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__17cBlackFadeOverlay);
#ifdef SKIP_ASM
// 88.7%: checked against the assembly; the 0.0f of the test is kept in a saved register for the rectangle
void cBlackFadeOverlay::renderBack()
{
    cGame* game = D_002852F8.getGame();
    cBoarder* rider = *reinterpret_cast<cBoarder**>(reinterpret_cast<char*>(game) + game->CurrentView * 0x80 + 0xA4);
    float fade = *reinterpret_cast<float*>(reinterpret_cast<char*>(rider) + 0x374);
    if (fade > 0.0f) {
        cReplay* replay = game->Replay;
        if (replay) {
            if (isReplayShown(replay) && replay->isCameraTarget(rider)) {
                D_00295E90.SetDrawLayer(9);
                D_00295E90.func_0011ECD8(-1, 1);
                D_00295E90.func_0011ED48(GM_BLEND_ALPHA);
                gShapeRenderer.setColour(*reinterpret_cast<float*>(reinterpret_cast<char*>(rider) + 0x374), 1.0f, 1.0f,
                                     1.0f);
                D_00295E90.func_0011ED38(0);
                gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
                D_00295E90.func_0011ED38(1);
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __19cRaceResultsOverlayi);
#ifdef SKIP_ASM
cRaceResultsOverlay::cRaceResultsOverlay()
{
    gRaceResultsTitles[0] = text(0x8);
    gRaceResultsTitles[1] = text(0x9);
    gRaceResultsTitles[2] = text(0xA);
    gRaceResultsTitles[3] = text(0xB);
    for (int i = 0; i < 4; i++) {
        MEM_fill(gResultsRiders[i].Unknown08, 0, 0x6E);
        gResultsRiders[i].Index = i;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__19cRaceResultsOverlayi);
#ifdef SKIP_ASM
// 98%: the store of 0x284 is scheduled two instructions apart
void cRaceResultsOverlay::onShow(int arg)
{
    cResultsOverlay::clear();
    MEM_fill(reinterpret_cast<char*>(this) + 0x1D8, 0, 0xA0);
    FIELD(int, 0x2A0) = 0;
    int i;
    for (i = 0; i < 4; i++) {
        MEM_fill(gResultsRiders[i].Unknown08, 0, 0x6E);
        FIELD(int, 0x288 + i * 4) = -1;
        gResultsRiders[i].Unknown04 = 0;
    }
    Selected = 0;
    NumPrompts = 0;
    FIELD(int, 0x1C8) = 0;
    FIELD(int, 0x1C4) = gGameData.hasOpenedUntracked();
    FIELD(int, 0x1D4) = 3;
    FIELD(float, 0x1CC) = 224.0f;
    FIELD(int, 0x280) = 0;
    FIELD(int, 0x27C) = 0;
    FIELD(float, 0x284) = 320.0f;
    FIELD(float, 0x1D0) = 320.0f;
    for (i = 0; i < 16; i++) {
        gResultsRowColours[i] = -1;
    }
    for (i = 0; i < 8; i++) {
        gResultsColumnColours[i] = -1;
    }
    switch (gGameData.getRoster()->Mode) {
    case 2:
    case 4:
    case 8:
        setupRaceStandings();
        break;
    case 3:
    case 5:
        setupRaceResults();
        break;
    case 0:
        func_001AF5F0();
        break;
    case 1:
        func_001B0688();
        break;
    case 6:
        func_001B09B8();
        break;
    }
    FIELD(int, 0x1C8) = NumPrompts;
    SaveState = 0;
    gpBXAudio->SayResultsScreen();
}
#endif

INCLUDE_ASM("ui/overlayman", setupRaceStandings__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// 81.4%: checked against the assembly; retail keeps the roster's address and the order's in registers of their own
// Sets up a race's final standings: the headings, the prompts for the game's mode and a line per rider.
void cRaceResultsOverlay::setupRaceStandings()
{
    char* all = reinterpret_cast<char*>(&gGameData);
    char* roster = all + 0x1278;
    const int* order = reinterpret_cast<const int*>(all + 0x1674); // the riders, first to last

    setColumns(125.0f);
    gResultsColumnPositions[0] = 110.0f;
    gResultsColumnPositions[4] = 570.0f;
    gResultsColumnPositions[1] = 180.0f;
    gResultsColumnPositions[2] = 360.0f;
    gResultsColumnPositions[3] = 480.0f;
    setColumnAlign(0, 0);
    setColumnAlign(3, 2);
    setColumnAlign(1, 1);
    setColumnAlign(2, 1);
    unsigned short* headings = reinterpret_cast<unsigned short*>(gResultsHeadings);
    func_0019A7F8(headings, text(0x11));
    func_0019A7F8(headings + 0x40, text(0x12));
    func_0019A7F8(headings + 0x80, text(0x44));
    func_0019A7F8(headings + 0xC0, text(0x14));
    cResultsOverlay::NumColumns = 4;
    cResultsOverlay::NumRows = *reinterpret_cast<int*>(roster);
    FIELD(float, 0x1CC) = 345.0f;
    FIELD(float, 0x1D0) = 320.0f;

    int mode = *reinterpret_cast<int*>(roster + 0x278);
    if (mode == 2 || mode == 8) {
        ADD_PROMPT(2, text(0x72));
        ADD_PROMPT(1, text(0x71));
        ADD_PROMPT(4, text(0x29));
        ADD_PROMPT(3, text(0x73));
        func_0019A7F8(gResultsTitle, text(0xF));
    } else {
        int event = func_00154078(&gGameData);
        func_0019A7F8(gResultsTitle, gRaceResultsTitles[event]);
        if (FIELD(int, 0x1C4) || event == 3) {
            ADD_PROMPT(0, text(0x70));
            if (event == 3) {
                ADD_PROMPT(5, text(0x72));
            }
            ADD_PROMPT(1, text(0x71));
            ADD_PROMPT(4, text(0x29));
            setRowHeight(0, 40.0f);
            setRowHeight(1, 40.0f);
            setRowHeight(2, 40.0f);
            FIELD(int, 0x27C) = 1;
            setRowHeight(3, 20.0f);
            setRowHeight(4, 20.0f);
            setRowHeight(5, 20.0f);
        } else {
            // Whether none of the better half is a player.
            int beaten = 1;
            for (int i = 0; i < *reinterpret_cast<int*>(roster) / 2; i++) {
                if (*reinterpret_cast<signed char*>(roster + order[i] * 0x68 + 0x58) >= 0) {
                    beaten = 0;
                    break;
                }
            }
            const unsigned short* better = event == 1 ? text(0x6D) : text(0x6E);
            const unsigned short* worse = text(0x28);
            unsigned short* message = &FIELD(unsigned short, 0x1D8);
            ASSERT(textLength(better) < 0x50);
            ASSERT(textLength(worse) < 0x50);
            if (beaten) {
                ADD_PROMPT(5, text(0x72));
                func_0019A7F8(message, worse);
            } else {
                ADD_PROMPT(0, text(0x70));
                func_0019A7F8(message, better);
            }
            ADD_PROMPT(1, text(0x71));
            ADD_PROMPT(4, text(0x29));
            ADD_PROMPT(3, text(0x73));
        }
    }

    unsigned short* table = reinterpret_cast<unsigned short*>(gResultsCells);
    for (int i = 0; i < *reinterpret_cast<int*>(roster); i++) {
        int rider = order[i];
        char* entry = roster + rider * 0x68;
        func_0019A8F0(table + i * 0x40, "%d", i + 1);
        widenText(table + 0x400 + i * 0x40, entry + 8);
        widenText(table + 0x800 + i * 0x40,
                      *reinterpret_cast<char**>(gRiderRecords + *reinterpret_cast<int*>(entry + 0x28) * 0x3C + 4));
        formatTime(order[6 + rider], gResultsColumn3 + i * 0x40);
        int player = *reinterpret_cast<signed char*>(entry + 0x58);
        gResultsRowColours[i] = player == -1 ? -1 : 0;
        if (FIELD(int, 0x27C) && player >= 0) {
            FIELD(int, 0x1D4) = getRaceMedal(i);
            func_001B0AA8();
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AF5F0__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// 68.4%: checked against the assembly; the offered lines and the riders' loop take other registers
// Sets the result screen up: the columns, the lines offered, the headings and each rider's cells.
void cRaceResultsOverlay::func_001AF5F0()
{
    setColumns(125.0f);
    gResultsColumnPositions[0] = 110.0f;
    gResultsColumnAlign[0] = 0;
    gResultsColumnAlign[3] = 2;
    gResultsColumnAlign[1] = 1;
    gResultsColumnAlign[2] = 1;
    gResultsColumnPositions[4] = 540.0f;
    gResultsColumnPositions[1] = 180.0f;
    gResultsColumnPositions[2] = 360.0f;
    gResultsColumnPositions[3] = 450.0f;
    ADD_PROMPT(2, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x72));
    ADD_PROMPT(1, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x71));
    ADD_PROMPT(3, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x73));
    func_0019A7F8(gResultsTitle, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x10));
    unsigned short* heading = reinterpret_cast<unsigned short*>(gResultsHeadings);
    func_0019A7F8(heading, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x11));
    func_0019A7F8(heading + 0x40, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x12));
    func_0019A7F8(heading + 0x80, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x17));
    func_0019A7F8(heading + 0xC0, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x18));
    cResultsOverlay::NumColumns = 4;
    int* roster = reinterpret_cast<int*>(reinterpret_cast<char*>(&gGameData) + 0x1278);
    cResultsOverlay::NumRows = *roster;
    for (int i = 0; i < *roster; i++) {
        int place = D_0027BC0C[i];
        const char* result = reinterpret_cast<const char*>(D_0027BC0C) + place * 0x74 + 0x30;
        func_0019A8F0(reinterpret_cast<unsigned short*>(gResultsCells) + i * 0x40, "%d", i + 1);
        widenText(gResultsColumn1 + i * 0x40, reinterpret_cast<char*>(roster) + place * 0x68 + 8);
        func_0019A8F0(gResultsColumn2 + i * 0x40, "%d", *reinterpret_cast<const int*>(result + 0x44));
        func_0019A8F0(gResultsColumn3 + i * 0x40, "%d", *reinterpret_cast<const int*>(result + 0x48));
        signed char pad = reinterpret_cast<signed char*>(roster)[place * 0x68 + 0x58];
        gResultsRowColours[i] = pad != -1 ? 0 : -1;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", addStatRows);
#ifdef SKIP_ASM
// 63.9%: 56 bytes shorter: retail works out each cell's address in another way (checked against the assembly)
// Writes a rider's statistics into two columns of the table, from the row given; gives the next free row. The first
// heading says whether the rider is among those of gNewRecords.
extern "C" int addStatRows(cScreenOverlay* overlay, const int* record, int row)
{
    int first = row;
    int column = record[1];
    char* entry = reinterpret_cast<char*>(&gGameData) + record[0] * 0x74;
    const int* stats = reinterpret_cast<const int*>(entry + 0x16A4);
    bool found = false;
    for (int i = 0; gNewRecords[i].Index >= 0; i++) {
        if (gNewRecords[i].Index == record[0]) {
            found = true;
            break;
        }
    }
    char* table = reinterpret_cast<char*>(gResultsCells);
    char* labels = table + column * 0x800;
    if (!found) {
        func_0019A7F8(reinterpret_cast<unsigned short*>(labels + row * 0x80), func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x2C));
    } else {
        func_0019A7F8(reinterpret_cast<unsigned short*>(labels + row * 0x80), func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x69));
    }
    row++;
    widenText(reinterpret_cast<unsigned short*>(labels + row * 0x80), D_002C50D0);
    row++;
    func_0019A7F8(reinterpret_cast<unsigned short*>(labels + row * 0x80), func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x2E));
    row++;
    char* values = table + (column + 2) * 0x800;
    func_0019A7F8(reinterpret_cast<unsigned short*>(labels + row * 0x80), func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x2F));
    row++;
    func_0019A7F8(reinterpret_cast<unsigned short*>(labels + row * 0x80), func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x30));
    row++;
    func_0019A7F8(reinterpret_cast<unsigned short*>(labels + row * 0x80), func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x31));
    row++;
    func_0019A7F8(reinterpret_cast<unsigned short*>(labels + row * 0x80), func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x2D));
    row = first;
    func_0019A8F0(reinterpret_cast<unsigned short*>(values + row * 0x80), "%d", stats[0x70 / 4]);
    row++;
    widenText(reinterpret_cast<unsigned short*>(values + row * 0x80), D_002C50D0);
    row++;
    func_0019A8F0(reinterpret_cast<unsigned short*>(values + row * 0x80), "%d", stats[0] / 180);
    row++;
    func_0019A8F0(reinterpret_cast<unsigned short*>(values + row * 0x80), "%d", stats[1] / 360);
    row++;
    func_0019A8F0(reinterpret_cast<unsigned short*>(values + row * 0x80), "%d", stats[2]);
    row++;
    func_0019A8F0(reinterpret_cast<unsigned short*>(values + row * 0x80), "%d", stats[3]);
    row++;
    formatTime(static_cast<int>(*reinterpret_cast<const float*>(entry + 0x16A4 + 0x58) * 100.0f),
                  reinterpret_cast<unsigned short*>(values + row * 0x80));
    return row + 1;
}
#endif

INCLUDE_ASM("ui/overlayman", setupRaceResults__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// 74.2%: checked against the assembly; merges the branches differently; registers
struct tTrickName;
extern "C" void gGenTrickName(char* text, const tTrickName* trick);
extern "C" int addStatRows(cScreenOverlay* overlay, const int* record, int row);
// Sets up the race results: the prompts, the riders' table, the winners' highlight and the column positions.
void cRaceResultsOverlay::setupRaceResults()
{
    char* records = reinterpret_cast<char*>(&gGameData) + 0x1674;
    char* roster = reinterpret_cast<char*>(&gGameData) + 0x1278;

    FIELD(int, 0x280) = 1;
    FIELD(float, 0x1CC) = 400.0f;
    FIELD(float, 0x1D0) = 325.0f;
    for (int i = 15; i >= 0; i--) {
        gResultsRowColours[i] = -1;
    }
    for (int i = 7; i >= 0; i--) {
        gResultsColumnColours[i] = -1;
    }

    if (FIELD(int, 0x1C4)) {
        ADD_PROMPT(0, text(0x70));
        ADD_PROMPT(1, text(0x71));
        ADD_PROMPT(4, text(0x29));
    } else if (*reinterpret_cast<int*>(roster + 0x278) == 3) {
        ADD_PROMPT(2, text(0x72));
        ADD_PROMPT(1, text(0x71));
        ADD_PROMPT(4, text(0x29));
        ADD_PROMPT(3, text(0x73));
    } else {
        ADD_PROMPT(0, text(0x70));
        ADD_PROMPT(2, text(0x72));
        ADD_PROMPT(1, text(0x71));
        ADD_PROMPT(4, text(0x29));
    }

    for (int i = 0; i < *reinterpret_cast<int*>(roster); i++) {
        gGenTrickName(reinterpret_cast<char*>(gResultsRiders[i].Unknown08),
                      reinterpret_cast<const tTrickName*>(records + 0x98 + i * 0x74));
    }
    cResultsOverlay::NumColumns = *reinterpret_cast<int*>(roster) * 4;
    func_0019A7F8(gResultsTitle, text(0xC));

    if (*reinterpret_cast<int*>(roster) == 1) {
        FIELD(int, 0x1D4) = getShowoffMedal(*reinterpret_cast<int*>(records + 0xA0),
                                          *reinterpret_cast<int*>(roster + 0x274));
        if (*reinterpret_cast<int*>(roster + 0x278) == 5) {
            func_001B0AA8();
        }
        setColumns(95.0f);
        gResultsColumnPositions[0] = 160.0f;
        widenText(gResultsColumn2, roster + 8);
    } else {
        setColumns(130.0f);
        gResultsColumnPositions[0] = 60.0f;
        widenText(reinterpret_cast<unsigned short*>(gResultsCells), roster + 8);
        widenText(reinterpret_cast<unsigned short*>(gResultsCells) + 0x1C00, roster + 0x70);

        // The riders with the best score are highlighted, unless they all have it.
        int* winners = &FIELD(int, 0x288);
        int& count = FIELD(int, 0x2A0);
        int best = -1;
        for (int i = 0; i < *reinterpret_cast<int*>(roster); i++) {
            const int* score = reinterpret_cast<const int*>(records + 0x30 + i * 0x74 + 0x70);
            if (best < *score) {
                winners[0] = i;
                count = 1;
                best = *score;
            } else if (*score == best) {
                winners[count] = i;
                count++;
            }
        }
        if (count == *reinterpret_cast<int*>(roster)) {
            count = 0;
        } else {
            for (int i = 0; i < count; i++) {
                if (winners[i] == 0) {
                    gResultsColumnColours[3] = 0;
                } else if (winners[i] == 1) {
                    gResultsColumnColours[6] = 0;
                }
            }
        }
    }

    gResultsRiders[1].Unknown04 = 4;
    gResultsRiders[0].Unknown04 = 1;
    cResultsOverlay::NumRows = 2;
    gResultsRowColours[0] = 0;
    gResultsRowColours[2] = 1;
    for (int i = 0; i < *reinterpret_cast<int*>(roster); i++) {
        int rows = addStatRows(reinterpret_cast<cScreenOverlay*>(this),
                                 reinterpret_cast<const int*>(&gResultsRiders[i]), 2);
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
    setColumnAlign(7, 2);
    setColumnAlign(0, 0);
    setColumnAlign(1, 2);
    setColumnAlign(2, 1);
    setColumnAlign(3, 0);
    setColumnAlign(4, 2);
    setColumnAlign(5, 1);
    setColumnAlign(6, 0);
    gResultsText[6] = 1;
    gResultsText[1] = 1;
    gResultsText[3] = 1;
    gResultsText[4] = 1;

    if (FIELD(int, 0x1D4) != 3) {
        int width = D_002852F8.getGame()->MenuFont->textExtent(gResultsColumn2, 0, 1.0f);
        FIELD(float, 0x284) = (gResultsColumnPositions[3] + gResultsColumnPositions[2]) * 0.5f - width / 2 - 5.0f;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", addResultRows);
#ifdef SKIP_ASM
// 59.7%: checked against the assembly; retail keeps each line number (row + n) from the labels for the values;
// registers
// Writes a rider's result as eleven lines, labels in one column and values in the next, and returns the line after.
extern "C" int addResultRows(cRaceResultsOverlay* overlay, tResultsName* rider, int row)
{
    char* table = reinterpret_cast<char*>(&gGameData);
    const char* result = table + rider->Index * 0x74 + 0x16A4;
    int column = rider->Unknown04;
    // Columns of 16 lines of 64 characters.
    unsigned short* labels = reinterpret_cast<unsigned short*>(gResultsCells) + column * 0x400;
    unsigned short* values = reinterpret_cast<unsigned short*>(gResultsCells) + (column + 1) * 0x400;

    func_0019A7F8(labels + row * 0x40, text(0x2C));
    func_0019A7F8(labels + (row + 1) * 0x40, text(0x33));
    func_0019A7F8(labels + (row + 2) * 0x40, text(0x34));
    func_0019A7F8(labels + (row + 3) * 0x40, text(0x35));
    func_0019A7F8(labels + (row + 4) * 0x40, text(0x36));
    func_0019A7F8(labels + (row + 5) * 0x40, text(0x2D));
    func_0019A7F8(labels + (row + 6) * 0x40, text(0x37));
    func_0019A7F8(labels + (row + 7) * 0x40, text(0x38));
    func_0019A7F8(labels + (row + 8) * 0x40, text(0x39));
    widenText(labels + (row + 9) * 0x40, D_002C50D0);
    func_0019A7F8(labels + (row + 10) * 0x40, text(0x3A));

    func_0019A8F0(values + row * 0x40, "%d", *reinterpret_cast<const int*>(result + 0x70));
    func_0019A8F0(values + (row + 1) * 0x40, "%d km/h",
                  static_cast<int>(*reinterpret_cast<const float*>(result + 0x5C) /
                                   *reinterpret_cast<const float*>(result + 0x60)));
    func_0019A8F0(values + (row + 2) * 0x40, "%d", *reinterpret_cast<const int*>(result + 0x10));
    func_0019A8F0(values + (row + 3) * 0x40, "%d", *reinterpret_cast<const int*>(result + 0x18));
    func_0019A8F0(values + (row + 4) * 0x40, "%d", *reinterpret_cast<const int*>(result + 0x14));
    formatTime(static_cast<int>(*reinterpret_cast<const float*>(result + 0x58) * 100.0f),
                  values + (row + 5) * 0x40);
    formatTime(static_cast<int>(*reinterpret_cast<const float*>(result + 0x4C) * 100.0f),
                  values + (row + 6) * 0x40);
    formatTime(static_cast<int>(*reinterpret_cast<const float*>(result + 0x50) * 100.0f),
                  values + (row + 7) * 0x40);
    formatTime(static_cast<int>(*reinterpret_cast<const float*>(result + 0x54) * 100.0f),
                  values + (row + 8) * 0x40);
    widenText(values + (row + 9) * 0x40, D_002C50D0);
    formatTime(*reinterpret_cast<int*>(table + 0x168C + rider->Index * 4), values + (row + 10) * 0x40);
    return row + 11;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B0688__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// 80.4%: checked against the assembly; the column places are stored in another order
// Sets the results up: the lines offered, the riders' columns and the table's places.
void cRaceResultsOverlay::func_001B0688()
{
    char* roster = reinterpret_cast<char*>(&gGameData) + 0x1278;
    int i;
    for (i = 0; i < cResultsOverlay::NumRows; i++) {
        gResultsRowColours[i] = -1;
    }
    for (i = 0; i < 8; i++) {
        gResultsColumnColours[i] = -1;
    }
    ADD_PROMPT(2, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x72));
    ADD_PROMPT(1, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x71));
    ADD_PROMPT(3, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x73));
    func_0019A7F8(gResultsTitle, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0xD));
    setColumns(87.0f);
    if (*reinterpret_cast<int*>(roster) == 1) {
        gResultsColumnPositions[0] = 180.0f;
        cResultsOverlay::NumColumns = 3;
        widenText(reinterpret_cast<unsigned short*>(gResultsCells), roster + 8);
    } else {
        gResultsColumnPositions[0] = 40.0f;
        cResultsOverlay::NumColumns = 7;
        widenText(reinterpret_cast<unsigned short*>(gResultsCells), roster + 8);
        widenText(reinterpret_cast<unsigned short*>(gResultsCells) + 0x1000, roster + 0x70);
    }
    gResultsRiders[0].Unknown04 = 1;
    gResultsRiders[1].Unknown04 = 5;
    cResultsOverlay::NumRows = 2;
    for (i = 0; i < *reinterpret_cast<int*>(roster); i++) {
        int rows = addResultRows(this, &gResultsRiders[i], 2);
        if (cResultsOverlay::NumRows < rows) {
            cResultsOverlay::NumRows = rows;
        }
    }
    gResultsRowColours[0] = 0;
    setColumnAlign(6, 2);
    setColumnAlign(0, 0);
    setColumnWidth(0, 0.0f);
    setColumnWidth(1, 160.0f);
    setColumnWidth(2, 90.0f);
    setColumnWidth(3, 40.0f);
    setColumnWidth(4, 0.0f);
    setColumnWidth(5, 160.0f);
    setColumnWidth(6, 90.0f);
    setColumnAlign(1, 0);
    setColumnAlign(2, 2);
    setColumnAlign(3, 1);
    setColumnAlign(4, 0);
    setColumnAlign(5, 0);
    gResultsText[1] = 1;
    gResultsText[6] = 1;
    gResultsText[2] = 1;
    gResultsText[5] = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B09B8__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// Sets the screen up with its two offered lines alone.
void cRaceResultsOverlay::func_001B09B8()
{
    cResultsOverlay::setColumns(125.0f);
    gResultsColumnPositions[0] = 110.0f;
    gResultsColumnPositions[1] = 400.0f;
    func_0019A7F8(gResultsTitle, text(0xE));
    cResultsOverlay::NumColumns = 1;
    cResultsOverlay::NumRows = 0;
    NumPrompts = 0;
    ADD_PROMPT(2, text(0x72));
    ADD_PROMPT(3, text(0x73));
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B0AA8__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::func_001B0AA8()
{
    const unsigned short* better = text(0x3D);
    const unsigned short* worse = text(0x3E);
    const unsigned short* first = text(0x3F);
    const unsigned short* medal = text(0x40);
    ASSERT(textLength(better) < 0x50);
    ASSERT(textLength(worse) < 0x50);
    ASSERT(textLength(first) < 0x50);
    ASSERT(textLength(medal) < 0x50);
    int place = gGameData.getMedal(gGameData.Roster.Track);
    if (place == 3) {
        func_0019A7F8(reinterpret_cast<unsigned short*>(Unknown1C4 + 0x14), medal);
    } else if (place < *reinterpret_cast<int*>(Unknown1C4 + 0x10)) {
        func_0019A7F8(reinterpret_cast<unsigned short*>(Unknown1C4 + 0x14), better);
    } else if (*reinterpret_cast<int*>(Unknown1C4 + 0x10) == 0) {
        func_0019A7F8(reinterpret_cast<unsigned short*>(Unknown1C4 + 0x14), first);
    } else {
        func_0019A7F8(reinterpret_cast<unsigned short*>(Unknown1C4 + 0x14), worse);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// 90.8%: checked against the assembly; retail reloads the backdrop's pointer
// Draws the race results' pictures: the medals or the three choices, or the dialogue over them.
void cRaceResultsOverlay::renderBack()
{
    cBackdropOverlay* backdrop = this;
    if (backdrop->UnknownCC) {
        backdrop->drawBackdrop();
        backdrop->drawPromptMessage();
        return;
    }
    if (SaveState == 2) {
        backdrop->drawBackdrop();
        return;
    }
    func_001AB548();
    if (FIELD(int, 0x280)) {
        if (D_0027B810[0] == 2) {
            func_001AB870();
            if (FIELD(int, 0x2A0) && cResultsOverlay::BlinkOn) {
                D_00295E90.SetDrawLayer(7);
                gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
                for (int i = 0; i < FIELD(int, 0x2A0); i++) {
                    drawPicture(backdrop, 0x23, 0, D_002B6428[(&FIELD(int, 0x288))[i]], 118.0f, 0.5f, 0.5f);
                }
            }
        } else if (FIELD(int, 0x1D4) != 3 && cResultsOverlay::BlinkOn) {
            drawPicture(backdrop, D_002B6418[FIELD(int, 0x1D4)], 8, FIELD(float, 0x284), 117.0f, 0.5f, 0.5f);
        }
    } else if (FIELD(int, 0x27C)) {
        D_00295E90.SetDrawLayer(5);
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        D_00295E90.func_0011ECD8(-1, 1);
        D_00295E90.func_0011ED48(3);
        gShapeRenderer.drawRect(100.0f, 260.0f, 540.0f, 3.0f);
        D_00295E90.SetDrawLayer(6);
        float y = 145.0f;
        for (int i = 0; i < 3; i++) {
            if (FIELD(int, 0x1D4) == i && cResultsOverlay::BlinkOn) {
                gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
            } else {
                gShapeRenderer.setColour(1.0f, 0.6f, 0.6f, 0.6f);
            }
            drawPicture(backdrop, D_002B6418[i], 8, gResultsColumnPositions[0] - 3.0f, y, 0.7f, 0.7f);
            y += 40.0f;
        }
    } else {
        char* table = reinterpret_cast<char*>(&gGameData);
        if (*reinterpret_cast<int*>(table + 0x14F0) == 1 && *reinterpret_cast<int*>(table + 0x1278) == 2) {
            func_001AB870();
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawRiderName__19cRaceResultsOverlayP13tResultsRideriffff);
#ifdef SKIP_ASM
// Draws a rider's name under a heading, in a box: align 0 left, 1 centred on x, otherwise right.
void cRaceResultsOverlay::drawRiderName(tResultsRider* rider, int align, float x, float y, float width, float height)
{
    cUnknown19AA08 text;
    const unsigned short* title = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x32);
    cFont* font = D_002852F8.getGame()->MenuFont;
    text.func_0019AF18(font);
    text.func_0019AE30();
    text.func_0019B0B8(1.0f, 1.0f);
    float left;
    float titleX;
    switch (align) {
    default: {
        int titleWidth = font->textExtent(title, 0, 1.2f);
        text.Unknown1424 = 1;
        text.Unknown1420 = 0;
        titleX = x + width - titleWidth;
        left = x;
        break;
    }
    case 0:
        left = x;
        text.Unknown1420 = 0;
        titleX = left;
        text.Unknown1424 = 0;
        break;
    case 1: {
        int titleWidth = font->textExtent(title, 0, 1.2f);
        text.Unknown1420 = align;
        text.Unknown1424 = 0;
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
    text.func_0019AF40(left, top, width, height);
    text.func_0019B000(reinterpret_cast<const char*>(rider) + 8);
    text.func_0019B0E0();
    text.func_0019AA58();
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// 89.1%: checked against the assembly; the same size; the float arguments of the two calls are loaded in another
// order
// Draws the race results: the card's dialogue, or the result screen with the riders' names and the event's title.
void cRaceResultsOverlay::renderFront()
{
    if (UnknownCC) {
        return;
    }
    if (SaveState == 2) {
        drawManagerState();
        return;
    }
    cResultsOverlay::renderFront();
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    cFont* font = D_002852F8.getGame()->MenuFont;
    char* members = reinterpret_cast<char*>(this);
    if (*reinterpret_cast<int*>(members + 0x280)) {
        if (D_0027B810[0] == 1) {
            drawRiderName(reinterpret_cast<tResultsRider*>(gResultsRiders), 1, 320.0f, 320.0f, 400.0f, 90.0f);
        } else {
            drawRiderName(reinterpret_cast<tResultsRider*>(gResultsRiders), 2, 135.0f, 355.0f, 160.0f, 90.0f);
            drawRiderName(reinterpret_cast<tResultsRider*>(gResultsRiders + 1), 0, 325.0f, 355.0f, 160.0f, 90.0f);
        }
    }
    if (*reinterpret_cast<unsigned short*>(members + 0x1D8)) {
        cUnknown19AA08 text;
        text.func_0019AF18(font);
        text.func_0019AE30();
        text.Unknown1430 = tARGB(1.0f, 1.0f, 1.0f, 0.0f);
        text.func_0019B0B8(1.3f, 1.3f);
        text.Unknown1420 = 1;
        text.Unknown1424 = 0;
        text.func_0019AF40(*reinterpret_cast<float*>(members + 0x1D0) - 150.0f,
                           *reinterpret_cast<float*>(members + 0x1CC), 300.0f, 60.0f);
        text.func_0019AF58(reinterpret_cast<unsigned short*>(members + 0x1D8));
        text.func_0019B0E0();
        text.func_0019AA58();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// 98.3%: checked against the assembly; retail forms the address of the results base later; registers
void cRaceResultsOverlay::updateOverlay()
{
    if (*reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->AI) + 0x438)) {
        cResultsOverlay::NumPrompts = 0;
    } else {
        cResultsOverlay::NumPrompts = *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x1C8);
    }
    if (SaveState == 2) {
        update();
        bool ready = Unknown44 == 1;
        if (!ready) {
            return;
        }
        if (mCanCancel) {
            gGameData.applyOptions();
            gGameData.clearAllNew();
            D_002852F8.getGame()->IsLeaving = true;
        } else {
            SaveState = 0;
            ASSERT(this);
        }
        ManagerLoseState();
        return;
    }
    cResultsOverlay::updateOverlay();
    if (UnknownCC) {
        int result = getMessageAnswer(-1);
        if (result == 0 || (result == 3 && SaveState != 1)) {
            cResultsOverlay::Selected = 0;
            return;
        }
        if (result == 2) {
            SaveState = 0;
            ASSERT(this);
            cResultsOverlay::Selected = 0;
            return;
        }
        if (result == 1 && SaveState == 1) {
            SaveState = 2;
            TitleText = 0xB1;
            ManagerGainState();
            *reinterpret_cast<int*>(reinterpret_cast<char*>(Unknown16C) + 0x24) = 0x1274;
            Unknown28 = 0x20DFC;
            writeSetFileType(1);
            update();
            ManagerStart();
            return;
        }
        gGameData.applyOptions();
        gGameData.clearAllNew();
        D_002852F8.getGame()->IsLeaving = true;
        return;
    }
    int buttons = getPressed(-1);
    if (!buttons || cResultsOverlay::NumPrompts <= 0) {
        return;
    }
    if (buttons & 0x800) {
        playConfirmSound();
        switch (cResultsOverlay::Prompts[cResultsOverlay::Selected].Type) {
        case 0:
            D_002852F8.getGame()->AI->endRaceGoOn();
            break;
        case 1:
            D_002852F8.getGame()->AI->endWatchReplay();
            break;
        case 2:
            D_002852F8.getGame()->AI->endRestartSameRace();
            break;
        case 5:
            D_002852F8.getGame()->AI->endRestart();
            break;
        case 3:
            if (gGameData.takeSoundOptions()) {
                SaveState = 1;
                setMessage(D_002C5228, 0, D_002C5224, D_002C5220, D_002C521C);
            } else {
                SaveState = 0;
                setMessage(D_002C522C, 0, D_002C5224, 0, D_002C5220);
            }
            break;
        case 4:
            D_002852F8.getGame()->OverlayMan->hideOverlay(1, -1);
            D_002852F8.getGame()->OverlayMan->showOverlay(0xB, -1);
            break;
        }
    } else if (buttons & 0x20001) {
        playMoveSound();
        if (--cResultsOverlay::Selected < 0) {
            cResultsOverlay::Selected = cResultsOverlay::NumPrompts - 1;
        }
    } else if (buttons & 0x40002) {
        playMoveSound();
        cResultsOverlay::Selected = (cResultsOverlay::Selected + 1) % cResultsOverlay::NumPrompts;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__20cViewHiScoresOverlayi);
#ifdef SKIP_ASM
// 83.7%: checked against the assembly; registers
// Sets the screen up: the column headings and the five best of the course that was raced.
void cViewHiScoresOverlay::onShow(int arg)
{
    clear();
    setColumns(125.0f);
    gResultsColumnAlign[3] = 2;
    gResultsColumnPositions[0] = 110.0f;
    gResultsColumnAlign[0] = 0;
    gResultsColumnPositions[4] = 530.0f;
    gResultsColumnPositions[1] = 140.0f;
    gResultsColumnPositions[2] = 320.0f;
    gResultsColumnPositions[3] = 440.0f;
    gResultsColumnAlign[2] = 1;
    gResultsColumnAlign[1] = 0;
    Selected = 0;
    NumPrompts = 0;
    ADD_PROMPT(0, text(0x1C8));
    for (int i = 0; i < 16; i++) {
        gResultsRowColours[i] = -1;
    }
    for (int i = 0; i < 8; i++) {
        gResultsColumnColours[i] = -1;
    }
    unsigned short* heading = reinterpret_cast<unsigned short*>(gResultsHeadings);
    widenText(heading, D_002C50D0);
    func_0019A7F8(heading + 0x40, text(0x12));
    func_0019A7F8(heading + 0x80, text(0x44));
    const tCoursePart* part = 0;
    int mode = *reinterpret_cast<int*>(reinterpret_cast<char*>(&gGameData) + 0x14F0);
    NumRows = 5;
    NumColumns = 4;
    switch (mode) {
    int which;
    case 3:
    case 5:
        formatText(gResultsTitle, gHiScoreTitles[1], 5);
        which = 1;
        goto found;
    case 2:
    case 4:
    case 8:
        formatText(gResultsTitle, gHiScoreTitles[0], 5);
        which = 0;
    found:
        part = gGameData.getRecords(which, *reinterpret_cast<int*>(reinterpret_cast<char*>(&gGameData) + 0x14EC));
        break;
    }
    if (part->Unknown7C) {
        func_0019A7F8(gResultsScoreHeading, text(0x14));
    } else {
        func_0019A7F8(gResultsScoreHeading, text(0x15));
    }
    for (int i = 0; i < 8; i++) {
        gResultsColumnColours[i] = -1;
    }
    for (int i = 0; i < 5; i++) {
        const char* entry = reinterpret_cast<const char*>(part) + i * 0x18;
        gResultsRowColours[i] = -1;
        func_0019A8F0(reinterpret_cast<unsigned short*>(gResultsCells) + i * 0x40, "%d", i + 1);
        widenText(gResultsColumn1 + i * 0x40, entry);
        widenText(gResultsColumn2 + i * 0x40,
                      *reinterpret_cast<const char**>(gRiderRecords + *reinterpret_cast<const int*>(entry + 0x10) * 0x3C + 4));
        if (part->Unknown7C) {
            formatTime(*reinterpret_cast<const int*>(entry + 0x14), gResultsColumn3 + i * 0x40);
        } else {
            func_0019A8F0(gResultsColumn3 + i * 0x40, "%d", *reinterpret_cast<const int*>(entry + 0x14));
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__20cViewHiScoresOverlay);
#ifdef SKIP_ASM
void cViewHiScoresOverlay::renderBack()
{
    func_001AB548();
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__20cViewHiScoresOverlay);
#ifdef SKIP_ASM
void cViewHiScoresOverlay::updateOverlay()
{
    cResultsOverlay::updateOverlay();
    int pressed = getPressed(-1);
    if (pressed) {
        if (pressed & 0x800) {
            playConfirmSound();
            if (Prompts[Selected].Type == 0) {
                D_002852F8.getGame()->OverlayMan->hideOverlay(0xB, -1);
                D_002852F8.getGame()->OverlayMan->showOverlay(1, -1);
            }
        } else if (pressed & 0x20001) {
            playMoveSound();
            if (--Selected < 0) {
                Selected = NumPrompts - 1;
            }
        } else if (pressed & 0x40002) {
            playMoveSound();
            Selected = (Selected + 1) % NumPrompts;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __16cNextRaceOverlayi);
#ifdef SKIP_ASM
cNextRaceOverlay::cNextRaceOverlay()
{
    gNextRaceTitles[0] = text(0x1B);
    gNextRaceTitles[1] = text(0x1C);
    gNextRaceTitles[2] = text(0x1D);
    gNextRaceTitles[3] = text(0x1E);
    ShowsMedals = 0;
    for (int i = 0; i < 3; i++) {
        widenText(reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 0x10C) + i * 0x20,
                      "No points");
    }
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__16cNextRaceOverlayi);
#ifdef SKIP_ASM
// 88.1%: checked against the assembly; the order of the first stores and when the text table is loaded
void cNextRaceOverlay::onShow(int arg)
{
    clear();
    setColumns(155.0f);
    gResultsColumnPositions[0] = 110.0f;
    gResultsColumnPositions[1] = 290.0f;
    gResultsColumnAlign[0] = 0;
    Selected = 0;
    NumPrompts = 0;
    cResultsOverlay::NumColumns = 1;
    Prompts[0].Text = text(0x70);
    Prompts[0].Type = 0;
    for (int i = 0; i < 16; i++) {
        gResultsRowColours[i] = -1;
    }
    for (int j = 0; j < 8; j++) {
        gResultsColumnColours[j] = -1;
    }
    ShowsMedals = 0;
    switch (gGameData.getMode()) {
    case 2:
    case 4:
    case 8:
        func_001B1F60();
        break;
    case 3:
    case 5:
        setupNextShowoff();
        break;
    case 6:
    case 7:
        break;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B1F60__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::func_001B1F60()
{
    char* all = reinterpret_cast<char*>(&gGameData);
    tNextRaceSettings& settings = nextRaceSettings(all);
    *reinterpret_cast<float*>(Unknown44 + 0xC0) = 320.0f;
    *reinterpret_cast<unsigned short*>(Unknown44) = 0;
    if (settings.Mode == 2 || settings.Mode == 8) {
        func_0019A7F8(gResultsTitle, text(0x4E));
        *reinterpret_cast<const unsigned short**>(Unknown44 + 0xC4) = text(0x52);
    } else {
        int event = func_00154078(reinterpret_cast<cGameData*>(all));
        func_0019A7F8(gResultsTitle, gNextRaceTitles[event]);
        *reinterpret_cast<const unsigned short**>(Unknown44 + 0xC4) = text(D_002B6440[event]);
    }
    func_0019A7F8(reinterpret_cast<unsigned short*>(gResultsHeadings), text(0x51));
    cResultsOverlay::NumRows = settings.Count;
    for (int i = 0; i < settings.Count; i++) {
        widenText(reinterpret_cast<unsigned short*>(gResultsCells + i * 0x20), settings.Riders[i].Name);
        gResultsRowColours[i] = settings.Riders[i].Unknown50 == -1 ? -1 : 0;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", setupNextShowoff__16cNextRaceOverlay);
#ifdef SKIP_ASM
// 78.2%: checked against the assembly; 4 bytes shorter; retail keeps the settings' addresses in saved registers
// Sets the screen up: the heading, the event's description and its three goals.
void cNextRaceOverlay::setupNextShowoff()
{
    gResultsColumnPositions[0] = 110.0f;
    gResultsColumnPositions[1] = 410.0f;
    NumColumns = 1;
    NumRows = 0;
    char* settings = reinterpret_cast<char*>(&gGameData);
    char* roster = settings + 0x1278;
    char* members = reinterpret_cast<char*>(this);
    const char* row = reinterpret_cast<const char*>(
        gGameData.getRecords(1, *reinterpret_cast<int*>(roster + 0x274)));
    unsigned short* heading = reinterpret_cast<unsigned short*>(members + 0x44);
    formatText(heading, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x4F), *reinterpret_cast<const int*>(row + 0x14));
    int width = D_002852F8.getGame()->MenuFont->textExtent(heading, 0, 1.1f);
    *reinterpret_cast<float*>(members + 0x1D0) = 100.0f;
    ShowsMedals = 1;
    *reinterpret_cast<float*>(members + 0x104) = 320.0f - width * 0.5f;
    const unsigned short* description;
    if (*reinterpret_cast<int*>(roster + 0x278) == 3) {
        func_0019A7F8(gResultsTitle, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x5C));
        if (*reinterpret_cast<int*>(settings + 0x1278) == 1) {
            description = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x54);
        } else {
            description = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x53);
            *reinterpret_cast<float*>(members + 0x1D0) = 190.0f;
            ShowsMedals = 0;
        }
    } else {
        func_0019A7F8(gResultsTitle, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x5B));
        description = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x58);
    }
    *reinterpret_cast<const unsigned short**>(members + 0x108) = description;
    const unsigned short* format = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x59);
    int event = *reinterpret_cast<int*>(settings + 0x14EC);
    const char* goals[3];
    if (event == 0) {
        goals[0] = D_002C51A0;
        goals[1] = D_002C51A8;
        goals[2] = D_002C51B0;
    }
    if (event == 5) {
        goals[0] = D_002C51B8;
        goals[1] = D_002C51A0;
        goals[2] = D_002C51A8;
    }
    if (event == 8) {
        goals[0] = D_002C51C0;
        goals[1] = D_002C51C8;
        goals[2] = D_002C51D0;
    }
    if (event == 1) {
        goals[0] = D_002C51C0;
        goals[1] = D_002C51C8;
        goals[2] = D_002C51D8;
    }
    if (event == 4) {
        goals[0] = D_002C51E0;
        goals[1] = D_002C51E8;
        goals[2] = D_002C51A8;
    }
    if (event == 3) {
        goals[0] = D_002C51B8;
        goals[1] = D_002C51A0;
        goals[2] = D_002C51F0;
    }
    unsigned short* out = reinterpret_cast<unsigned short*>(members + 0x10C);
    for (int i = 0; i < 3; i++) {
        formatText(out, format, goals[i]);
        out += 0x20;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::renderBack()
{
    func_001AB548();
    int mode = D_0027B810[0x9E];
    if (mode == 5 || mode == 3) {
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 35.0f / 255.0f);
        drawPicture(this, 0x26, 0, *reinterpret_cast<float*>(Unknown44 + 0x18C), 160.0f, 0.7f, 0.7f);
        gShapeRenderer.setColour(1.0f, 1.0f, 120.0f / 255.0f, 10.0f / 255.0f);
        drawPicture(this, 0x26, 0, *reinterpret_cast<float*>(Unknown44 + 0x18C), 230.0f, 0.7f, 0.7f);
        gShapeRenderer.setColour(1.0f, 1.0f, 0.0f, 0.0f);
        drawPicture(this, 0x26, 0, *reinterpret_cast<float*>(Unknown44 + 0x18C), 300.0f, 0.7f, 0.7f);
    }
    if (ShowsMedals) {
        float y = 205.0f;
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        for (int i = 0; i < 3; i++) {
            drawPicture(this, D_002B6450[i], 0, 410.0f, y, 0.6f, 0.6f);
            y += 40.0f;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__16cNextRaceOverlay);
#ifdef SKIP_ASM
// Draws the next race screen: the rider's name, the event's description, the goals by the mode and the riders.
void cNextRaceOverlay::renderFront()
{
    cResultsOverlay::renderFront();
    cFont* font = D_002852F8.getGame()->MenuFont;
    char* members = reinterpret_cast<char*>(this);
    if (*reinterpret_cast<unsigned short*>(members + 0x44)) {
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        font->textShadowed(1.1f, *reinterpret_cast<float*>(members + 0x104), 125.0f,
                            reinterpret_cast<unsigned short*>(members + 0x44));
    }
    cUnknown19AA08 text;
    text.func_0019AF18(font);
    text.func_0019AE30();
    text.func_0019B0B8(1.0f, 1.0f);
    text.Unknown1430 = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    text.func_0019AF40(100.0f, 350.0f, 440.0f, 100.0f);
    text.func_0019AF58(*reinterpret_cast<unsigned short**>(members + 0x108));
    text.func_0019B0E0();
    text.func_0019AC28();
    int mode = D_0027B810[0x9E];
    if (mode == 5 || mode == 3) {
        const unsigned short* first = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x47);
        const unsigned short* second = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x48);
        const unsigned short* third = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x49);
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        float x = *reinterpret_cast<float*>(members + 0x1D0) + 60.0f;
        font->textShadowed(x, 182.0f, first);
        font->textShadowed(x, 252.0f, second);
        font->textShadowed(x, 322.0f, third);
    }
    if (ShowsMedals) {
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        float y = 210.0f;
        for (int i = 0; i < 3; i++) {
            font->textShadowed(445.0f, y, reinterpret_cast<unsigned short*>(members + 0x10C) + i * 0x20);
            y += 40.0f;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::updateOverlay()
{
    cResultsOverlay::updateOverlay();
    if (reinterpret_cast<tOverlayWorldView*>(D_002852F8.getGame()->AI)->Unknown438 == 0) {
        NumPrompts = 1;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __16cUnlockedOverlayi);
#ifdef SKIP_ASM
cUnlockedOverlay::cUnlockedOverlay()
{
    gUnlockedTexts[0] = text(0x5E);
    gUnlockedTexts[1] = text(0x5D);
    gUnlockedTexts[2] = text(0x5F);
    gUnlockedTexts[3] = text(0x62);
    gUnlockedTexts[4] = text(0x61);
    gUnlockedTexts[5] = text(0x60);
    gUnlockedTexts[10] = text(0x3C0);
    gUnlockedTexts[6] = text(0x1F);
    gUnlockedTexts[7] = text(0x1F);
    gUnlockedTexts[8] = text(0x1F);
    gUnlockedTexts[9] = text(0x6A);
    gUnlockedTextsPlural[0] = text(0x64);
    gUnlockedTextsPlural[1] = text(0x63);
    gUnlockedTextsPlural[2] = text(0x65);
    gUnlockedTextsPlural[3] = text(0x68);
    gUnlockedTextsPlural[4] = text(0x67);
    gUnlockedTextsPlural[5] = text(0x66);
    gUnlockedTextsPlural[10] = text(0x3C1);
    gUnlockedTextsPlural[6] = text(0x20);
    gUnlockedTextsPlural[7] = text(0x20);
    gUnlockedTextsPlural[8] = text(0x20);
    gUnlockedTextsPlural[9] = text(0x6A);
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__16cUnlockedOverlayi);
#ifdef SKIP_ASM
// 74.7%: checked against the assembly; retail works out each column offset again at every line (ours keeps it);
// registers
struct tAIUnknown27E9A8Entry { // descriptive name
    int Unknown00;
    int Unknown04;
    int Unknown08;
};
extern tAIUnknown27E9A8Entry gNews[];
extern int gNumNews; // how many of gNews there are
// Lays out the unlocked screen: a column for each player who unlocked something, listing how many of each kind.
void cUnlockedOverlay::onShow(int arg)
{
    clear();
    FIELD(int, 0x48) = 0;
    Selected = 0;
    NumPrompts = 0;
    Prompts[0].Text = text(0x70);
    Prompts[0].Type = 0;
    for (int i = 15; i >= 0; i--) {
        gResultsRowColours[i] = -1;
    }
    char** names = &FIELD(char*, 0x4C);
    char** details = &FIELD(char*, 0x5C);
    for (int i = 7; i >= 0; i--) {
        gResultsColumnColours[i] = -1;
    }
    widenText(gResultsTitle, D_002C50D0);
    FIELD(int, 0x44) = gGameData.hasOpenedUntracked();

    int counts[4][11];
    int used[4];
    for (int i = 0; i < 4; i++) {
        used[i] = 0;
        names[i] = 0;
        details[i] = 0;
        for (int j = 10; j >= 0; j--) {
            counts[i][j] = 0;
        }
    }
    for (int i = 0; i < gNumNews; i++) {
        int player = gNews[i].Unknown00;
        int kind = gNews[i].Unknown04;
        ASSERT(player < 4);
        if (player <= -1) {
            player = 0;
        }
        if (kind == 10) {
            counts[player][10] = gNews[i].Unknown08;
        } else {
            counts[player][kind]++;
        }
        used[player] = 1;
    }

    cResultsOverlay::NumColumns = 0;
    cResultsOverlay::NumRows = 0;
    // The order the kinds are listed in; a line is left empty after the first two.
    int columns = 0;
    int column = 0;
    int line = 0;
    unsigned short* lines = reinterpret_cast<unsigned short*>(gResultsCells);
#define LIST(kind)                                                                                     \
    if (counts[i][kind] > 1) {                                                                         \
        formatText(lines + column * 0x400 + line * 0x40, gUnlockedTextsPlural[kind], counts[i][kind]);        \
        line++;                                                                                        \
    } else if (counts[i][kind] > 0) {                                                                  \
        formatText(lines + column * 0x400 + line * 0x40, gUnlockedTexts[kind], counts[i][kind]);        \
        line++;                                                                                        \
    }
    for (int i = 0; i < 4; i++) {
        if (used[i]) {
            columns++;
            LIST(5)
            LIST(4)
            line++;
            LIST(3)
            LIST(2)
            LIST(1)
            LIST(0)
            LIST(9)
            LIST(10)
            cResultsOverlay::NumColumns++;
            names[column] = gGameData.getPlayerName(i);
            if (counts[i][5] > 0 || counts[i][4] > 0) {
                details[column] =
                    *reinterpret_cast<char**>(gRiderRecords + gGameData.getRiderId(i) * 0x3C + 4);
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
        FIELD(int, 0x48) = 1;
        gResultsColumnPositions[0] = 60.0f;
    } else {
        gResultsColumnPositions[0] = 180.0f;
    }
    setColumns(145.0f);
    setColumnAlign(0, 0);
    setColumnWidth(0, 280.0f);
    setColumnWidth(1, 280.0f);
    setColumnAlign(1, 0);
    gResultsText[1] = 1;
    gResultsText[0] = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__16cUnlockedOverlay);
#ifdef SKIP_ASM
void cUnlockedOverlay::renderBack()
{
    func_001AB548();
    if (*reinterpret_cast<int*>(Unknown44 + 4)) {
        float y = D_002852F8.getGame()->TitleFont->MaxCharHeight + 85.0f + 3.0f + 6.0f;
        D_00295E90.SetDrawLayer(5);
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        D_00295E90.func_0011ECD8(-1, 1);
        D_00295E90.func_0011ED48(3);
        gShapeRenderer.drawRect(308.5f, y, 3.0f, 480.0f - y);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__16cUnlockedOverlay);
#ifdef SKIP_ASM
// 96.6%: checked against the assembly; registers
// Draws the unlocked screen's texts: the title, what was unlocked and, if there is room, the three lines of help.
void cUnlockedOverlay::renderFront()
{
    cResultsOverlay::renderFront();
    cFont* font = D_002852F8.getGame()->TitleFont;
    int width = font->textExtent(text(0x6F), 0, 1.2f);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 0.0f);
    font->textShadowed(1.2f, 320.0f - width * 0.5f, 85.0f, text(0x6F));
    float line = font->MaxCharHeight + 85.0f + 3.0f + 6.0f;
    D_00295E90.func_0011ECD8(-1, 1);
    D_00295E90.func_0011ED48(3);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    gShapeRenderer.drawRect(100.0f, line - 1.5f, 518.0f, 3.0f);
    int* headed = &FIELD(int, 0x48);
    char** names = &FIELD(char*, 0x4C);
    char** details = &FIELD(char*, 0x5C);
    if (*headed == 0) {
        cFont* big = D_002852F8.getGame()->TitleFont;
        cFont* small = D_002852F8.getGame()->MenuFont;
        if (names[0]) {
            int nameWidth = big->textExtent(names[0], 0, 1.2f);
            gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 0.0f);
            big->textShadowed(1.2f, 320.0f - nameWidth / 2, 120.0f, names[0]);
        }
        if (details[0]) {
            int detailWidth = small->textExtent(details[0], 0, 1.2f);
            gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
            small->textShadowed(1.2f, 320.0f - detailWidth / 2, 145.0f, details[0]);
        }
    } else {
        cFont* big = D_002852F8.getGame()->TitleFont;
        cFont* small = D_002852F8.getGame()->MenuFont;
        float x = 170.0f;
        for (int i = 0; i < 4; i++) {
            if (names[i]) {
                int nameWidth = big->textExtent(names[i], 0, 1.2f);
                gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 0.0f);
                big->textShadowed(1.2f, x - nameWidth / 2, 120.0f, names[i]);
            }
            if (details[i]) {
                int detailWidth = small->textExtent(details[i], 0, 1.2f);
                gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
                small->textShadowed(1.2f, x - detailWidth / 2, 145.0f, details[i]);
            }
            x += 280.0f;
        }
    }
    if (FIELD(int, 0x44)) {
        cFont* small = D_002852F8.getGame()->MenuFont;
        float y = 345.0f;
        const unsigned short* lines[3] = { text(0x41), text(0x42), text(0x43) };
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
void cUnlockedOverlay::updateOverlay()
{
    cResultsOverlay::updateOverlay();
    if (reinterpret_cast<tOverlayWorldView*>(D_002852F8.getGame()->AI)->Unknown438 == 0) {
        NumPrompts = 1;
    }
    int pressed = getPressed(-1);
    if (pressed) {
        if (pressed & 0x800) {
            playConfirmSound();
            if (Prompts[Selected].Type == 0) {
                D_002852F8.getGame()->OverlayMan->hideOverlay(0xD, -1);
                D_002852F8.getGame()->OverlayMan->showOverlay(1, -1);
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __21cHiScoreRecordOverlayi);
#ifdef SKIP_ASM
cHiScoreRecordOverlay::cHiScoreRecordOverlay()
{
    char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890 !$()e";
    MEM_fill(gNameEntryCharacters, 0, 0x2A);
    func_0025C0C8(gNameEntryCharacters, letters, 0x2A);
    D_002C5208[0] = text(0x4A);
    D_002C5208[1] = text(0x4B);
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__21cHiScoreRecordOverlayi);
#ifdef SKIP_ASM
// 77.4%: checked against the assembly; the same size; retail calls showNextRecordTable where ours tail-jumps, and the
// column places are stored in another order
// Sets the screen up: the columns, the colours of the cells, the title by the event and the three headings.
void cHiScoreRecordOverlay::onShow(int arg)
{
    clear();
    setColumns(125.0f);
    setColumnAlign(4, 2);
    gResultsColumnPositions[0] = 110.0f;
    setColumnAlign(0, 0);
    gResultsColumnPositions[4] = 545.0f;
    gResultsColumnPositions[1] = 140.0f;
    gResultsColumnPositions[2] = 335.0f;
    gResultsColumnPositions[3] = 455.0f;
    setColumnAlign(3, 1);
    NumColumns = 4;
    setColumnAlign(1, 0);
    setColumnAlign(2, 1);
    Selected = 0;
    NumPrompts = 0;
    *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x108) = 0;
    for (int i = 0; i < 16; i++) {
        gResultsRowColours[i] = -1;
    }
    for (int j = 0; j < 8; j++) {
        gResultsColumnColours[j] = -1;
    }
    MEM_fill(reinterpret_cast<char*>(this) + 0x54, 0, 0xB);
    switch (*reinterpret_cast<int*>(reinterpret_cast<char*>(&gGameData) + 0x14F0)) {
    case 3:
    case 5:
        formatText(gResultsTitle, gHiScoreTitles[1], 5);
        break;
    case 2:
    case 4:
    case 8:
        formatText(gResultsTitle, gHiScoreTitles[0], 5);
        break;
    }
    unsigned short* heading = reinterpret_cast<unsigned short*>(gResultsHeadings);
    widenText(heading, D_002C50D0);
    func_0019A7F8(heading + 0x40, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x12));
    func_0019A7F8(heading + 0x80, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x44));
    func_0019A7F8(heading + 0xC0, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x15));
    *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x100) = 0;
    NumRows = 5;
    *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x104) = -1;
    showNextRecordTable();
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
// 96.7%: 8 bytes shorter (checked against the assembly)
// Draws the record screen: the table, the box under it with the buttons or the name being typed, and the cursor on
// the letter chosen.
int libc__strlen(const char* text);
void cHiScoreRecordOverlay::renderBack()
{
    func_001AB548();
    D_00295E90.func_0011ED48(3);
    drawPictureBox(this, 110.0f, 300.0f, 430.0f, 100.0f);
    D_00295E90.SetDrawLayer(7);
    if (*reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->AI) + 0x438) == 0) {
        drawPicture(this, 0x58, 0, 540.0f, 430.0f, 1.0f, 1.0f);
        drawPicture(this, 0x57, 0, 540.0f, 450.0f, 1.0f, 1.0f);
    }
    if (BlinkOn) {
        char* members = reinterpret_cast<char*>(this);
        cFont* font = D_002852F8.getGame()->TitleFont;
        char letter[2];
        letter[0] = gNameEntryCharacters[*reinterpret_cast<int*>(members + 0x48) * 14 + *reinterpret_cast<int*>(members + 0x4C)];
        letter[1] = 0;
        font->textExtent(letter, 0, 1.0f);
        float x = *reinterpret_cast<int*>(members + 0x4C) * 35.0f + 99.0f;
        float y = *reinterpret_cast<int*>(members + 0x48) * 20.0f + 329.0f;
        gShapeRenderer.setColour(1.0f, 0.7f, 0.3f, 0.3f);
        drawPicture(this, 0x6C, 0x20, x, y, 1.25f, 1.25f);
        char* name = members + 0x54;
        int length = libc__strlen(name);
        name[length] = '.';
        name[length + 1] = 0;
        int width = font->textExtent(name, 0, 1.0f);
        name[length] = 0;
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        drawPicture(this, 0x5C, 1, gResultsColumnPositions[1] + width, *reinterpret_cast<float*>(members + 0x44), 1.0f, 0.8f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
// 91.1%: the two loops over the letters take other registers (checked against the assembly)
// Draws the letters to choose from, the two buttons' names, the name typed so far under the table and the title.
void cHiScoreRecordOverlay::renderFront()
{
    cResultsOverlay::renderFront();
    cFont* font = D_002852F8.getGame()->TitleFont;
    cFont* menuFont = D_002852F8.getGame()->MenuFont;
    char letter[2];
    memset(letter, 0, 2);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    char* members = reinterpret_cast<char*>(this);
    const unsigned short* title = reinterpret_cast<unsigned short*>(members + 0x60);
    float y = 328.0f;
    for (int row = 0; row < 3; row++) {
        float x = 97.0f;
        for (int column = 0; column < 14; column++) {
            letter[0] = gNameEntryCharacters[row * 14 + column];
            if (!letter[0]) {
                break;
            }
            if (letter[0] == 'e') {
                char mark[] = "END";
                tRect rect;
                font->textExtent("END", &rect, 1.0f);
                font->textShadowed(x - static_cast<int>(rect.W) / 2, y - 7.0f, "END");
            } else {
                font->textCentredShadowed(letter, x, y, 1.0f);
            }
            x += 35.0f;
        }
        y += 20.0f;
    }
    if (*reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->AI) + 0x438) == 0) {
        float buttonY = 432.0f;
        for (int i = 0; i < 2; i++) {
            menuFont->textShadowed(570.0f, buttonY, D_002C5208[i]);
            buttonY += 20.0f;
        }
    }
    if (members[0x54]) {
        gShapeRenderer.setColour(1.0f, 1.0f, 0.8235294f, 0);
        font->textShadowed(gResultsColumnPositions[1], *reinterpret_cast<float*>(members + 0x44), members + 0x54);
    }
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    int width = menuFont->textExtent(title, 0, 1.0f);
    menuFont->textShadowed(320.0f - width / 2, 265.0f, title);
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
// 82.4%: checked against the assembly; the same calls (retail keeps two calls of showOverlay apart where ours
// merges them); loop layout
#define LETTER(row, column) gNameEntryCharacters[(row) * 14 + (column)] // 3 rows of 14; 0x65 ends the name
void cHiScoreRecordOverlay::updateOverlay()
{
    cResultsOverlay::updateOverlay();
    int buttons = getPressed(Unknown104);
    if (!buttons) {
        return;
    }
    if (buttons & 0x20001) {
        playMoveSound();
        if (--CursorRow < 0) {
            CursorRow = 2;
        }
        while (!LETTER(CursorRow, CursorColumn)) {
            CursorRow--;
        }
    }
    if (buttons & 0x40002) {
        playMoveSound();
        CursorRow = (CursorRow + 1) % 3;
        while (!LETTER(CursorRow, CursorColumn)) {
            CursorRow = (CursorRow + 1) % 3;
        }
    }
    if (buttons & 0x100008) {
        playMoveSound();
        if (--CursorColumn < 0) {
            CursorColumn = 0xD;
        }
        while (!LETTER(CursorRow, CursorColumn)) {
            CursorColumn--;
        }
    }
    if (buttons & 0x80004) {
        playMoveSound();
        CursorColumn = (CursorColumn + 1) % 14;
        while (!LETTER(CursorRow, CursorColumn)) {
            CursorColumn = (CursorColumn + 1) % 14;
        }
    }
    if (buttons & 0x20) {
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
    } else if (buttons & 0x800) {
        char character = LETTER(CursorRow, CursorColumn);
        playConfirmSound();
        if (character == 0x65) {
            if (!showNextRecordTable()) {
                int unlocked = 0;
                int count = gNumNews;
                for (int i = 0; i < count; i++) {
                    if (static_cast<unsigned int>(gNews[i].Unknown04 - 6) >= 3) {
                        unlocked++;
                    }
                }
                D_002852F8.getGame()->OverlayMan->hideOverlay(2, -1);
                if (unlocked) {
                    D_002852F8.getGame()->OverlayMan->showOverlay(0xD, -1);
                } else {
                    D_002852F8.getGame()->OverlayMan->showOverlay(1, -1);
                }
            }
        } else {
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
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", showNextRecordTable__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
// 78.8%: 12 bytes shorter; the loop's addresses are kept in other registers (checked against the assembly)
// Shows the next table with a record to name: stores the name typed for the one before, then fills the five rows.
// Gives 0 when there are no more.
extern "C" char* libc__strcpy_newlib_(char* dest, const char* source);
int cHiScoreRecordOverlay::showNextRecordTable()
{
    char* members = reinterpret_cast<char*>(this);
    int table = *reinterpret_cast<int*>(members + 0x100);
    tNewRecord* entry = &gNewRecords[table];
    tHiScore* records = entry->Records;
    if (table > 0) {
        char* name = members + 0x54;
        const char* stored = gGameData.setPlayerName(*reinterpret_cast<int*>(members + 0x104), name);
        libc__strcpy_newlib_(name, stored);
        libc__strcpy_newlib_(gNewRecords[*reinterpret_cast<int*>(members + 0x100) - 1].New->Name, stored);
    }
    if (entry->Index < 0) {
        return 0;
    }
    MEM_fill(gResultsCells, 0, 0x4000);
    MEM_fill(gResultsText, 0, 0x20);
    int changed = *reinterpret_cast<int*>(members + 0x104) != entry->Index;
    if (changed) {
        *reinterpret_cast<int*>(members + 0x108) = 1;
    }
    *reinterpret_cast<int*>(members + 0x104) = entry->Index;
    char* typed = members + 0x54;
    for (int i = 0; i < 5; i++) {
        tHiScore* record = &records[i];
        func_0019A8F0(reinterpret_cast<unsigned short*>(gResultsCells) + i * 0x40, "%d", i + 1);
        if (record == entry->New) {
            gResultsRowColours[i] = 0;
            *reinterpret_cast<float*>(members + 0x44) = gResultsRowPositions[i];
            if (changed) {
                libc__strcpy_newlib_(typed, record->Name);
                const unsigned short* title = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x4D);
                unsigned int length = textLength(title) + libc__strlen(typed) + 1;
                ASSERT(length < 0x50);
                formatText(reinterpret_cast<unsigned short*>(members + 0x60), title, typed);
            }
        } else {
            gResultsRowColours[i] = -1;
            widenText(gResultsColumn1 + i * 0x40, record->Name);
        }
        widenText(gResultsColumn2 + i * 0x40,
                      *reinterpret_cast<const char**>(gRiderRecords + record->Character * 0x3C + 4));
        if (reinterpret_cast<tHiScoreView*>(entry->Records)->IsTime) {
            formatTime(record->Score, gResultsColumn3 + i * 0x40);
        } else {
            func_0019A8F0(gResultsColumn3 + i * 0x40, "%d", record->Score);
        }
    }
    if (reinterpret_cast<tHiScoreView*>(entry->Records)->IsTime) {
        func_0019A7F8(gResultsScoreHeading, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x14));
    } else {
        func_0019A7F8(gResultsScoreHeading, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x15));
    }
    *reinterpret_cast<int*>(members + 0x48) = 2;
    int length = libc__strlen(typed);
    *reinterpret_cast<int*>(members + 0x4C) = 0xD;
    *reinterpret_cast<int*>(members + 0x50) = length;
    (*reinterpret_cast<int*>(members + 0x100))++;
    return 1;
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__14cLessonOverlay);
#ifdef SKIP_ASM
void cLessonOverlay::renderBack()
{
    D_002852F8.getGame()->LessonMan->drawOverlay(this);
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__24cLessonControllerOverlay);
#ifdef SKIP_ASM
void cLessonControllerOverlay::renderBack()
{
    drawController(D_002852F8.getGame()->LessonMan, this);
}
#endif

INCLUDE_ASM("ui/overlayman", __12cSaveOverlayi);
#ifdef SKIP_ASM
cSaveOverlay::cSaveOverlay()
{
    TitleText = 0xB8;
}
#endif

INCLUDE_ASM("ui/overlayman", drawRect__12cSaveOverlayRC5tARGBffff);
#ifdef SKIP_ASM
void cSaveOverlay::drawRect(const tARGB& colour, float x, float y, float w, float h)
{
    D_00295E90.func_0011ED48(GM_BLEND_OPAQUE);
    D_00295E90.func_0011ECD8(-1, 1);
    gShapeRenderer.setColour(colour);
    gShapeRenderer.drawRect(x, y, w, h);
}
#endif

INCLUDE_ASM("ui/overlayman", drawSaving__12cSaveOverlay);
#ifdef SKIP_ASM
// 80.6%: 24 bytes shorter; retail loads the constants in another order (checked against the assembly; the
// checker's constant message is from the order of the literals)
// Draws the box shown while the memory card is written: the message, a bar of fifteen divisions filled to the
// progress, and whatever the dialogue draws over it.
void cSaveOverlay::drawSaving()
{
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ECD8(-1, 1);
    D_00295E90.SetDrawLayer(0x10);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    drawBox(96.0f, 120.0f, 448.0f, 120.0f);
    tOverlayPicture* picture = getOverlayPicture(&static_cast<cBackdropOverlay&>(*this), 0x54);
    float height = picture->Height * 0.8f;
    D_00295E90.SetDrawLayer(0x11);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    func_001A9CA0(1, 136.0f, 180.0f, 348.0f, height);
    cFont* font = D_002852F8.getGame()->MenuFont;
    unsigned short text[256];
    formatText(text, func_0019A998(0x75), reinterpret_cast<char*>(this) + 0xE8);
    float bottom = height + 180.0f;
    float half = 0.5f;
    float step = 23.2f;
    float width = font->textExtent(text, 0, 1.0f);
    float x = 159.2f;
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    font->textShadowed(320.0f - width * 0.5f, 147.0f, text);
    D_00295E90.func_0011ECD8(-1, 1);
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 14; i++) {
        gShapeRenderer.drawLine(x, 180.0f + half, x, bottom - 1.0f);
        x += step;
    }
    float progress = Unknown38;
    if (0.0f < progress) {
        gShapeRenderer.setColour(0.8f, 0.0f, 0.9f, 0.0f);
        func_001A9CA0(1, 136.0f - 1.0f, 180.0f, step * 14.0f * progress + step, height);
    }
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    func_001A9CA0(2, 136.0f, 180.0f - 0.5f, 348.0f, height);
    drawCardWarning();
}
#endif

INCLUDE_ASM("ui/overlayman", drawCardWarning__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::drawCardWarning()
{
    D_00295E90.SetDrawLayer(0x13);
    cUnknown19AA08 box;
    box.func_0019AF18(D_002852F8.getGame()->MenuFont);
    box.Unknown1420 = 1;
    box.Unknown1424 = 0;
    box.func_0019AF40(128.0f, 336.0f, 384.0f, 96.0f);
    box.func_0019AF58(text(0xAC));
    box.Unknown1430 = tARGB(cMCOverlayManager::Unknown3C, 1.0f, 1.0f, 1.0f);
    box.func_0019AA58();
}
#endif

INCLUDE_ASM("ui/overlayman", drawSaveScreen__12cSaveOverlay);
#ifdef SKIP_ASM
// 76.0%: checked against the assembly; registers; retail also loads the card's slot number before the call of
// func_00211DA0 and does not use it
void getCardStatus(cPS2MemCard* card, unsigned short* name);
// Draws the save screen: the card's name, its saves with the chosen one behind a bar, and the three buttons.
void cSaveOverlay::drawSaveScreen()
{
    tARGB normal(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB faded(0.5f, 1.0f, 1.0f, 1.0f);
    tARGB chosen(1.0f, 1.0f, 0.8203125f, 0.0f);
    tARGB bar(0.7f, 40.0f / 256.0f, 75.0f / 256.0f, 200.0f / 256.0f);
    if (cMCOverlayManager::Unknown44 != 8) {
        normal = tARGB(1.0f, 0.4f, 0.4f, 0.4f);
        chosen = tARGB(0.4f, 1.0f, 0.8203125f, 0.0f);
        bar = tARGB(0.4f, 40.0f / 256.0f, 75.0f / 256.0f, 200.0f / 256.0f);
    }
    cFont* font = D_002852F8.getGame()->MenuFont;

    D_00295E90.SetDrawLayer(0xB);
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ECF8(1);
    D_00295E90.func_0011ECD8(-1, 1);
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    gShapeRenderer.drawRect(0.0f, 0.0f, 383.0f, 48.0f);
    D_00295E90.SetDrawLayer(0xC);
    gShapeRenderer.setColour(normal);
    gShapeRenderer.drawRect(0.0f, 48.0f, 512.0f, 1.0f);

    tOverlayPicture* edge = getOverlayPicture(this, 0x54);
    drawPicture(this, 0x4D, 0xB, 256.0f, 48.0f, edge->Width, 1.0f);
    drawPicture(this, 0x4D, 2, 256.0f, 48.0f, edge->Width, 1.0f);
    drawPicture(this, 0x4D, 0xD, 384.0f, 49.0f, edge->Width, 1.0f);
    drawPicture(this, 0x4D, 4, 385.0f, 49.0f, edge->Width, 1.0f);
    drawPicture(this, 0x4D, 0xB, 512.0f - edge->Width, 48.0f, edge->Width, 1.0f);

    tARGB clear(0.0f, 1.0f, 1.0f, 1.0f);
    D_00295E90.func_0011ECD8(-1, 1);
    gShapeRenderer.func_0019FF30(256.0f, 48.0f, 256.0f, 360.0f, normal, clear);
    gShapeRenderer.drawLine(385.0f, 0.0f, 385.0f, 43.2f);
    gShapeRenderer.func_0019FF30(511.0f, 48.0f, 511.0f, 360.0f, normal, clear);

    D_00295E90.SetDrawLayer(0xD);
    font->textf(1.3f, 38.399998f, 19.2f, text(TitleText));

    // The results of these are not used.
    switch (cMCOverlayManager::Unknown16C->func_00211DA0()) {
    case 1:
        text(0x98);
        break;
    case 2:
        text(0x7A);
        break;
    case 3:
        text(0x99);
        break;
    }
    unsigned short line[0x40];
    func_0019A8F0(line, "%s %d", text(0x84), *reinterpret_cast<int*>(reinterpret_cast<char*>(cMCOverlayManager::Unknown16C) + 0xC) + 1);
    int width = font->textExtent(line, 0, 1.0f);
    gShapeRenderer.setColour(normal);
    font->textShadowed(128.0f - width * 0.5f, 67.2f, line);

    unsigned short name[0x80];
    getCardStatus(cMCOverlayManager::Unknown16C, name);
    int nameWidth = font->textExtent(name, 0, 0.8f);
    gShapeRenderer.setColour(normal);
    font->textShadowed(0.8f, 128.0f - nameWidth * 0.5f, 91.2f, name);

    D_00295E90.SetDrawLayer(0xE);
    float y = 168.0f;
    unsigned short title[0x80];
    for (int i = 0; i < *reinterpret_cast<int*>(reinterpret_cast<char*>(cMCOverlayManager::Unknown16C) + 0x10); i++) {
        getSlotText(i, title);
        if (i == cMCOverlayManager::Unknown2C) {
            if (textLength(title)) {
                D_00295E90.SetDrawLayer(0xA);
                D_00295E90.func_0011ECD8(-1, 1);
                gShapeRenderer.setColour(bar);
                gShapeRenderer.drawRect(217.6f, y - 10.5599995f, 292.4f, 36.0f);
                D_00295E90.SetDrawLayer(0xE);
                gShapeRenderer.setColour(chosen);
            }
        }
        // (retail too sets this over the chosen colour)
        gShapeRenderer.setColour(normal);
        func_0019A8F0(line, "%d", i + 1);
        font->textShadowed(230.40001f, y, line);
        font->textShadowed(288.0f, y, title);
        y += 36.0f;
    }

    const unsigned short* first = text(0x7C);
    const unsigned short* third = text(0x79);
    const unsigned short* second = text(0x7B);
    D_00295E90.func_0011ECD8(-1, 1);
    float step = font->MaxCharHeight + 4.0f;
    float y1 = step * 2.0f + 340.8f;
    float y2 = step * 4.0f + 340.8f;
    float y3 = step * 3.0f + 340.8f;
    gShapeRenderer.setColour(cMCOverlayManager::Unknown0C ? normal : faded);
    font->textShadowed(531.2f, y1, first);
    y1 += -2.0f;
    gShapeRenderer.setColour(cMCOverlayManager::mCanLoadFrom ? normal : faded);
    font->textShadowed(531.2f, y2, second);
    y2 += -2.0f;
    gShapeRenderer.setColour(cMCOverlayManager::mCanDelete ? normal : faded);
    font->textShadowed(531.2f, y3, third);
    gShapeRenderer.setColour(cMCOverlayManager::Unknown0C ? normal : faded);
    y3 += -2.0f;
    drawPicture(this, 0x58, 0, 503.2f, y1, 1.0f, 1.0f);
    gShapeRenderer.setColour(cMCOverlayManager::mCanLoadFrom ? normal : faded);
    drawPicture(this, 0x56, 0, 503.2f, y2, 1.0f, 1.0f);
    gShapeRenderer.setColour(normal);
    drawPicture(this, 0x57, 0, 503.2f, y3, 1.0f, 1.0f);

    if (cMCOverlayManager::Unknown44 != 8) {
        D_00295E90.func_0011ED48(3);
        D_00295E90.func_0011ECD8(-1, 1);
        gShapeRenderer.setColour(0.8f, 0.0f, 0.0f, 0.0f);
        gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawQuestion__12cSaveOverlayPCUsT1T1i);
#ifdef SKIP_ASM
// 86.3%: checked against the assembly; float registers and the order of the sums
// Draws a question in a box with up to two answers under it, each with its button's picture.
void cSaveOverlay::drawQuestion(const unsigned short* title, const unsigned short* yes, const unsigned short* no,
                                 int flag)
{
    D_00295E90.SetDrawLayer(0x12);
    cFont* font = D_002852F8.getGame()->MenuFont;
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
    cUnknown19AA08 text;
    float middle = left + boxWidth * 0.5f;
    text.func_0019AF18(font);
    text.func_0019AF40(left, top, boxWidth, 120.0f);
    text.Unknown1420 = 1;
    text.Unknown1424 = 0;
    if (title) {
        text.func_0019AF58(title);
    }
    int lines = text.func_0019B358();
    float lineHeight = font->MaxCharHeight;
    float boxHeight = (lines + 4.0f) * lineHeight;
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    drawBox(left - 30.0f, top - lineHeight * 1.5f, boxWidth + 60.0f, boxHeight);
    D_00295E90.SetDrawLayer(0x13);
    D_00295E90.func_0011ED48(2);
    text.func_0019AA58();
    int yesPicture;
    int noPicture;
    if (flag) {
        yesPicture = 0x58;
        noPicture = 0x57;
    } else {
        yesPicture = 0x57;
        noPicture = 0x58;
    }
    if (yes && no) {
        int noWidth = font->textExtent(no, 0, 1.0f);
        float gap = boxWidth * 0.13f;
        float side = boxWidth * 0.27f;
        float from = middle - side;
        float x = middle - (middle + gap + 24.0f + noWidth - from) * 0.5f - from + middle;
        float buttonX = x - side;
        float y = top + boxHeight - font->MaxCharHeight * 3.5f;
        drawPicture(this, yesPicture, 0, buttonX, y, 1.0f, 1.0f);
        float textY = y + 1.0f;
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        font->textShadowed(buttonX + 24.0f, textY, yes);
        buttonX = x + gap;
        drawPicture(this, noPicture, 0, buttonX, y, 1.0f, 1.0f);
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        font->textShadowed(buttonX + 24.0f, textY, no);
    } else if (yes || no) {
        const unsigned short* answer = yes ? yes : no;
        int answerWidth = font->textExtent(answer, 0, 1.0f);
        float y = top + boxHeight - font->MaxCharHeight * 3.5f;
        float x = middle - (answerWidth + 24.0f) * 0.5f;
        drawPicture(this, yesPicture, 0, x, y, 1.0f, 1.0f);
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        font->textShadowed(x + 24.0f, y + 1.0f, answer);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawMessage__12cSaveOverlayPCUs);
#ifdef SKIP_ASM
// 96.2%: checked against the assembly; float registers differ
// Draws a message in a box in the middle of the screen.
void cSaveOverlay::drawMessage(const unsigned short* message)
{
    D_00295E90.SetDrawLayer(0x12);
    cFont* font = D_002852F8.getGame()->MenuFont;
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
    cUnknown19AA08 text;
    text.func_0019AF18(font);
    text.func_0019AF40(left, top, boxWidth, 120.0f);
    text.Unknown1420 = 1;
    text.Unknown1424 = 0;
    if (message) {
        text.func_0019AF58(message);
    }
    int lines = text.func_0019B358();
    float lineHeight = font->MaxCharHeight;
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    drawBox(left - 30.0f, top - lineHeight * 1.5f, boxWidth + 60.0f, (lines + 3.0f) * lineHeight);
    text.func_0019AA58();
}
#endif

// The static initialiser: builds the file's copies of the colours of ui/overlaytextcolours.h.
INCLUDE_ASM("ui/overlayman", _GLOBAL_$I$_$_14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B5EC8__9c2DRenderRC5tARGB);
#ifdef SKIP_ASM
void c2DRender::func_001B5EC8(const tARGB& colour)
{
    func_00177900(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B5EE0);
#ifdef SKIP_ASM
// Copies of cUnknown295E90's inline forwarders (they belong in render/unknown295e90.h).
extern "C" void func_001B5EE0(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B5F00);
#ifdef SKIP_ASM
extern "C" void func_001B5F00(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5198(value, 1);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B5F10);
#ifdef SKIP_ASM
extern "C" void func_001B5F10(cUnknown295E90* graphics, int layer)
{
    D_002913B0.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B5F20);
#ifdef SKIP_ASM
extern "C" void func_001B5F20(cUnknown295E90* graphics, int value, int value2, float f)
{
    D_002913B0.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B5F30);
#ifdef SKIP_ASM
extern "C" void func_001B5F30(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C51E8(value, 1);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B5F40);
#ifdef SKIP_ASM
extern "C" void func_001B5F40(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B5F50);
#ifdef SKIP_ASM
// 95.3%: checked against the assembly; a few instructions are in another order or register
extern "C" void func_001B5F50(cUnknown295E90* graphics)
{
    ASSERT(graphics);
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

INCLUDE_ASM("ui/overlayman", func_001B6060);
#ifdef SKIP_ASM
extern "C" void func_001B6060(cUnknown295E90* graphics, float a, float b, float c)
{
    cUnknown295E90::tView& view = graphics->Views[graphics->View];
    view.Unknown00 = 0;
    view.Unknown14 = b;
    view.Unknown18 = c;
    view.Unknown1C = a;
    D_002913B0.SetViewportPerspective(view.X, view.Y, view.W, view.H, b, c, a);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B60B8);
#ifdef SKIP_ASM
extern "C" void func_001B60B8(cUnknown295E90* graphics, float x, float y, float w, float h)
{
    graphics->Views[graphics->View].X = x;
    graphics->Views[graphics->View].Y = y;
    graphics->Views[graphics->View].W = w;
    graphics->Views[graphics->View].H = h;
    D_002913B0.SetViewportWindow(x, y, w, h);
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

INCLUDE_ASM("ui/overlayman", setColumnAlign__15cResultsOverlayii);

INCLUDE_ASM("ui/overlayman", setColumnWidth__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", setColumnX__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", setRowHeight__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", _$_15cResultsOverlay);

INCLUDE_ASM("ui/overlayman", getInput__12cSaveOverlay);
#ifdef SKIP_ASM
// 84.0%: checked against the assembly; retail has the pad in a0; ours takes v1
int cSaveOverlay::getInput()
{
    ASSERT(gOverlayInputPad);
    return reinterpret_cast<tOverlayPadView*>(gOverlayInputPad)->takePressed();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7048__12cSaveOverlay);
#ifdef SKIP_ASM
bool cSaveOverlay::func_001B7048()
{
    return SaveState == 2;
}
#endif

INCLUDE_ASM("ui/overlayman", setTitleText__12cSaveOverlayi);
#ifdef SKIP_ASM
void cSaveOverlay::setTitleText(int arg)
{
    TitleText = arg;
}
#endif

INCLUDE_ASM("ui/overlayman", _$_12cSaveOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Defined inline in saveoverlay.h.
#endif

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

INCLUDE_ASM("ui/overlayman", func_001B7208);
#ifdef SKIP_ASM
extern "C" void func_001B7208(cPS2MemCard* card, unsigned short* text)
{
    card->GetStatus(*reinterpret_cast<int*>(reinterpret_cast<char*>(card) + 0xC), text);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7218__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete[]).
void func_001B7218(void* block)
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

INCLUDE_ASM("ui/overlayman", func_001B7280);
#ifdef SKIP_ASM
extern "C" void func_001B7280(float* colour, float a, float r, float g, float b)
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

tPopLine gPopLines[2][6] = { 0 };

const unsigned short* gPauseOptionTexts[4] = { 0 };

const unsigned short* gUnlockedTextsPlural[12] = { 0 };

const unsigned short* gUnlockedTexts[12] = { 0 };

const unsigned short* gNextRaceTitles[4] = { 0 };

const unsigned short* gRaceResultsTitles[4] = { 0 };

const unsigned short* gHiScoreColumnTitles[4] = { 0 };

char gNameEntryCharacters[48] = { 0 };

tResultsName gResultsRiders[4] = { 0 };

int gResultsColumnAlign[8] = { 0 };

int gResultsText[8] = { 0 };

int gResultsColumnColours[8] = { 0 };

int gResultsRowColours[16] = { 0 };

float gResultsRowPositions[18] = { 0 };

float gResultsColumnPositions[10] = { 0 };

float gResultsCells[512] = { 0 };

unsigned short gResultsColumn1[1024] = { 0 };

unsigned short gResultsColumn2[1024] = { 0 };

unsigned short gResultsColumn3[5120] = { 0 };

float gResultsHeadings[96] = { 0 };

unsigned short gResultsScoreHeading[320] = { 0 };

unsigned short gResultsTitle[64] = { 0 };

tDigitShape gAltDigitShapes[10] = { 0 };

tDigitShape gDigitShapes[10] = { 0 };

tOverlayPicture gOverlayPictures[86] = { 0 };

tOverlayPicture D_00290B10[42] = { 0 };

tOverlayPicture D_00291050[18] = { 0 };

const tPopLine D_002B6298[3] = { { 1, 0.0f, 1.0f, 1.0f }, { 16, 0.0f, 1.0f, 1.0f }, { -1, 0.0f, 1.0f, 1.0f } };

const tPopLine D_002B62C8[3] = { { 2, 0.0f, 1.0f, 1.0f }, { 17, 0.0f, 1.0f, 1.0f }, { -1, 0.0f, 1.0f, 1.0f } };

const tPopLine D_002B62F8[3] = { { 3, 0.0f, 1.0f, 1.0f }, { 18, 0.0f, 1.0f, 1.0f }, { -1, 0.0f, 1.0f, 1.0f } };

const tPopLine D_002B6328[3] = { { 4, 0.0f, 1.0f, 1.0f }, { 19, 0.0f, 1.0f, 1.0f }, { -1, 0.0f, 1.0f, 1.0f } };

const tPopLine D_002B6358[3] = { { 5, 0.0f, 1.0f, 1.0f }, { 19, 0.0f, 1.0f, 1.0f }, { -1, 0.0f, 1.0f, 1.0f } };

const tPopLine D_002B6388[3] = { { 6, 0.0f, 1.0f, 1.0f }, { 19, 0.0f, 1.0f, 1.0f }, { -1, 0.0f, 1.0f, 1.0f } };

const tPopLine* kPlacePopLines[6] = { D_002B6298, D_002B62C8, D_002B62F8, D_002B6328, D_002B6358, D_002B6388 };

const unsigned short* D_002C5208[2] = { 0 };

const unsigned short* gHiScoreTitles[1] = { 0 };

int D_0028AD68[12] = { 68, 69, 72, 73, 75, 70, 74, 72, 71, 72, 72, 0 };
#endif

#ifdef SKIP_ASM
// The unit's small variables.
cPadDevice* gOverlayInputPad = 0;
float D_002C5218 = 0;
const unsigned short* D_002C521C = 0;
const unsigned short* D_002C5220 = 0;
const unsigned short* D_002C5224 = 0;
const unsigned short* D_002C5228 = 0;
const unsigned short* D_002C522C = 0;
#endif
