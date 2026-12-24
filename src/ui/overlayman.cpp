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
#include "_Unknown/tu_0019AA08.h"
#include "bx/bxutil.h"
#include "main/gametable.h"
#include <string.h>

extern tAIUnknownTable D_0027A598;

extern cPadCache D_00285290;
extern cBXAudio* D_002C56E8;
extern float D_002C5218;
extern float D_0028F270[];
extern float D_0028B270[];
extern int D_0028B180[];
extern cUnknown337FE8 D_0028AD30;

extern "C" {
void* func_00237408(const char* file, int flags); // opens a shape file
SHAPE* func_0023BFF0(void* file, const char* name); // finds a shape in a shape file
// Gives the display its textures (unwritten; 0x1A3D20).
void func_001A3D20(cScreenOverlay* hud, int numb, int num2, int blay, int tlay, int trak, int bost, int wrm1, int wrm2,
                   int wrm3);
void func_00104978(cBoarder* boarder);
void func_00130688(cLessonMan* man, cScreenOverlay* overlay);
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
    int Unknown04; // the texture
    float Unknown08; // width and height
    float Unknown0C;
    float Unknown10; // the texture coordinates: top, left, right, bottom
    float Unknown14;
    float Unknown18;
    float Unknown1C;
};
extern tOverlayPicture D_00290050[];
extern unsigned short D_0028ADB0[][16]; // a line of text for each view
extern unsigned short D_0028F670[];
extern const unsigned short* D_002C521C;
extern const unsigned short* D_002C5220;
extern const unsigned short* D_002C5224;
extern const unsigned short* D_002C5228;
extern const unsigned short* D_002C522C;
extern int D_0028B1A0[];
extern int D_0028B1C0[];
extern int D_0027B810[];
extern const unsigned short* D_0028AEB0[];
extern const unsigned short* D_002C5210[];
extern const unsigned short* D_0028B150[];
extern const unsigned short* D_0028AF20[];
// The result screens' texts (descriptive names).
extern const unsigned short* D_0028B140[];
extern const unsigned short* D_0028AEF0[];
extern const unsigned short* D_0028AEC0[];
extern const unsigned short* D_002C5208[];
extern char D_0028AF30[];
// A rider's line of the race results (0x78 bytes).
struct tResultsName {
    /* 0x00 */ int Index;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ char Unknown08[0x70];
};
extern tResultsName D_0028AF60[];
extern "C" void func_0025C0C8(char* dest, const char* src, int size);
extern int D_002B6440[];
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
extern tAIUnknownTable D_0027A598;

class cUnknownTextTable;
const unsigned short* func_00234E80(cUnknownTextTable* table, int id); // the text of a string id
unsigned short* func_0019A7F8(unsigned short* dest, const unsigned short* src); // copies a 16-bit string
float func_00218240(float angle);
void func_0019A8A8(unsigned short* dest, const unsigned short* format, ...);
void func_0019A8F0(unsigned short* dest, const char* format, ...);
unsigned short* func_0019A830(unsigned short* dest, const char* src);
int func_0019A7C0(const unsigned short* text); // the length of a 16-bit string
// Descriptive name: the text of a string id from the application's table.
static inline const unsigned short* text(int id)
{
    return func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), id);
}

extern "C" {
tOverlayPicture* func_001A8DF8(cScreenOverlay* overlay, int index);
void func_001A9220(cScreenOverlay* overlay, tPopLine* lines, int flags, float x, float y);
void func_001AAED0(cBackdropOverlay* overlay, int index);
void func_001AA568(cBackdropOverlay* overlay, void* title, const unsigned short** texts, int count, int selected, int y);
void func_001A90B8(cScreenOverlay* overlay, int picture, int flags, float x, float y, float width, float height);
void func_001A8E10(cScreenOverlay* overlay, int font, int value, int flags, float x, float y, float width, float height,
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
    *reinterpret_cast<int*>(item.Unknown0C) = 0;
    item.Value = 0;
    *reinterpret_cast<int*>(item.Unknown0C + 4) = 0;
}

// Descriptive names (header inlines of the original, inferred).
static inline bool IsActive04(const cScreenOverlay* overlay) { return overlay->Flags && overlay->Unknown04; }
static inline bool IsActive08(const cScreenOverlay* overlay) { return overlay->Flags && overlay->Unknown08; }
// Descriptive name: a member of an overlay whose layout is not declared yet, by its offset.
#define FIELD(type, offset) (*reinterpret_cast<type*>(reinterpret_cast<char*>(this) + (offset)))
// A digit of a number drawn out of pictures (descriptive name).
struct tDigitShape {
    /* 0x0 */ int Picture;
    /* 0x4 */ float Width;
    /* 0x8 */ float Height;
};
extern tDigitShape D_0028FF60[10];
extern tDigitShape D_0028FFD8[10];
#endif

INCLUDE_ASM("ui/overlayman", func_001A2650__FiPUs);
#ifdef SKIP_ASM
// Writes a time in hundredths of a second as text: a fixed text for 50000, another for a negative time.
void func_001A2650(int time, unsigned short* out)
{
    if (time == 50000) {
        func_0019A8A8(out, text(0));
    } else if (time < 0) {
        func_0019A8A8(out, text(1));
    } else if (time > 359999) {
        func_0019A830(out, "59:59.99");
    } else {
        int seconds = time / 100;
        time %= 100;
        int minutes = seconds / 60;
        seconds -= minutes * 60;
        func_0019A8F0(out, "%d:%02d.%02d", minutes, seconds, time);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A2738__FPCcffffRC5tARGBi);
#ifdef SKIP_ASM
// 86.9%: 28 bytes longer, in the loop that looks for the next space
// Draws a text in lines of at most width, broken at the spaces and centred on x, in the title font (flag 4: the
// menu font). Flag 1: a text that fits in one line is centred too; flag 2: y is the bottom of the text.
void func_001A2738(const char* text, float x, float y, float width, float scale, const tARGB& colour, int flags)
{
    cFont* font;
    if (flags & 4) {
        font = D_002852F8.getGame()->MenuFont;
    } else {
        font = D_002852F8.getGame()->TitleFont;
    }
    D_0028AD30.func_00176E38(colour);
    float textWidth = font->textExtent(text, 0, scale);
    if (textWidth <= width) {
        if (flags & 1) {
            x -= textWidth * 0.5f;
        }
        font->func_001A1470(scale, x, y, text);
        return;
    }
    char* ends[12];
    char buffer[112];
    strcpy(buffer, text);
    char* current = buffer;
    char* line = buffer;
    char* space = buffer;
    char** end = ends;
    float height = 0.0f;
    float lineHeight = font->MaxCharHeight * scale + 4.0f;
    while (true) {
        while (*current != ' ' && *current != 0) {
            current++;
        }
        float lineWidth;
        if (*current == 0) {
            lineWidth = font->textExtent(line, 0, scale);
        } else {
            *current = 0;
            lineWidth = font->textExtent(line, 0, scale);
            *current = ' ';
        }
        if (width < lineWidth) {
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
        font->func_001A1470(scale, x - lineWidth * 0.5f, y, line);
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
// 99%: other registers for the warm-up file and its three textures, and one address pair in the other order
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
            Items[i]->func_001A3880(-1);
            delete Items[i];
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A31C0__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::func_001A31C0()
{
    for (int i = 0; i < 15; i++) {
        Items[i]->func_001A3880(-1);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3210__11cOverlayMan);
#ifdef SKIP_ASM
bool cOverlayMan::func_001A3210()
{
    for (int i = 0; i < 15; i++) {
        if (IsActive04(Items[i])) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3260__11cOverlayMan);
#ifdef SKIP_ASM
bool cOverlayMan::func_001A3260()
{
    for (int i = 0; i < 15; i++) {
        if (IsActive08(Items[i])) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A32B0__11cOverlayManii);
#ifdef SKIP_ASM
void cOverlayMan::func_001A32B0(int index, int arg)
{
    Items[index]->func_001A37C0(arg);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A32C8__11cOverlayManii);
#ifdef SKIP_ASM
void cOverlayMan::func_001A32C8(int index, int arg)
{
    Items[index]->func_001A3880(arg);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A32E0__11cOverlayMani);
#ifdef SKIP_ASM
void cOverlayMan::func_001A32E0(int pad)
{
    D_002C5128 = D_00285290.GetPad(pad);
}
#endif

#ifdef SKIP_ASM
extern "C" void func_001A3950(cScreenOverlay* overlay);
extern "C" void func_001A3B38(cScreenOverlay* overlay);
extern "C" void func_00131848(cUnknown295E90* manager);
#endif

INCLUDE_ASM("ui/overlayman", func_001A3308);
#ifdef SKIP_ASM
// Draws every overlay over the screen: the first layers, then the second ones.
extern "C" void func_001A3308(cOverlayMan* manager)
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
    D_0028AD30.Unknown10 = 0.15f;
    D_00295E90.func_0011ED38(1);
    D_00295E90.func_0011ED28(2, 2, 0.08f);
    for (int i = 0; i < 15; i++) {
        D_00295E90.func_0011ED18(4);
        func_001A3950(manager->Items[i]);
    }
    for (int j = 0; j < 15; j++) {
        D_00295E90.func_0011ED18(9);
        func_001A3B38(manager->Items[j]);
    }
    func_00131848(&D_00295E90);
    D_00295E90.func_0011ED28(1, 2, 0.08f);
    D_00295E90.func_0011ED38(0);
    D_00295E90.func_0011ED18(layer);
}
#endif

INCLUDE_ASM("ui/overlayman", update__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::update()
{
    for (int i = 0; i < 15; i++) {
        if (Items[i]->Flags) {
            Items[i]->func_001B7188();
        }
    }
    func_00104978(D_002852F8.getGame()->func_00189B78(0));
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3638__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::func_001A3638()
{
    for (int i = 0; i < 15; i++) {
        Items[i]->func_001B71B0();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3690__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::func_001A3690()
{
    for (int i = 0; i < 15; i++) {
        Items[i]->func_001B71A0();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A36E8__11cOverlayMan);
#ifdef SKIP_ASM
cReplayOverlay* cOverlayMan::func_001A36E8()
{
    return Items[9]->func_001B71D8();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3718__11cOverlayMan);
#ifdef SKIP_ASM
cPopFinishOverlay* cOverlayMan::func_001A3718()
{
    return Items[7]->func_001B71C0();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3748__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::func_001A3748()
{
    return Items[5];
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3750__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::func_001A3750()
{
    return Items[10];
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3758__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::func_001A3758()
{
    return Items[14];
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3760__11cOverlayMan);
#ifdef SKIP_ASM
cPauseMenuOverlay* cOverlayMan::func_001A3760()
{
    return Items[6]->func_001B71D0();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3790__11cOverlayMan);
#ifdef SKIP_ASM
cRaceResultsOverlay* cOverlayMan::func_001A3790()
{
    return Items[1]->func_001B71C8();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A37C0__14cScreenOverlayi);
#ifdef SKIP_ASM
void cScreenOverlay::func_001A37C0(int arg)
{
    unsigned int bit = arg < 0 ? 0xFFFFFFFF : 1 << arg;

    if (func_001B7170()) {
        if (!(bit & Flags)) {
            func_001B7180(arg);
        }
    } else if (Flags == 0) {
        func_001B7180(arg);
    }
    Flags |= bit;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3880__14cScreenOverlayi);
#ifdef SKIP_ASM
void cScreenOverlay::func_001A3880(int arg)
{
    unsigned int bit = arg < 0 ? 0xFFFFFFFF : 1 << arg;

    if (func_001B7170()) {
        if (bit & Flags) {
            func_001B7178(arg);
        }
        Flags &= ~bit;
    } else if (Flags != 0) {
        Flags &= ~bit;
        if (Flags == 0) {
            func_001B7178(arg);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3950);
#ifdef SKIP_ASM
extern "C" void func_00131848(cUnknown295E90* manager); // goes back to the view before
extern "C" void func_001D98F0(void* overlay); // the card dialogue's update
extern "C" void func_001AA360(cScreenOverlay* overlay, float x, float y, float width, float height);
void func_0019A8A8(unsigned short* dest, const unsigned short* format, ...);
extern unsigned short D_0028F670[];
extern int D_0028B1A0[];
extern int D_0028B1C0[];
extern const unsigned short* D_002C5210[];
extern char D_0028AF30[];
extern const char D_002C50D0[];
extern "C" int func_001B0298(cRaceResultsOverlay* overlay, tResultsName* rider, int column);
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
extern tNewRecord D_0027C330[];
extern char D_0027C380[];
extern unsigned short D_0028F3F0[];
int func_0019A7C0(const unsigned short* text);
extern const char D_002C51A0[], D_002C51A8[], D_002C51B0[], D_002C51B8[], D_002C51C0[], D_002C51C8[], D_002C51D0[],
    D_002C51D8[], D_002C51E0[], D_002C51E8[], D_002C51F0[];
extern int D_0028AD68[];
const unsigned short* func_0019A998(int id);
extern int D_0027BC0C[];
extern unsigned short D_0028BA70[];
extern unsigned short D_0028C270[];
extern unsigned short D_0028CA70[];
// Descriptive name (an inline of the original, inferred): a flat 640 by 480 view over the whole screen.
static inline void pushScreenView(cUnknown295E90& graphics)
{
    ASSERT(graphics.View < 3);
    graphics.Views[graphics.View + 1] = graphics.Views[graphics.View];
    graphics.View++;
    float origin = 0.0f;
    graphics.func_001319B0(origin, origin, D_002913B0.Unknown240, D_002913B0.Unknown244);
    graphics.setOrtho(origin, origin, 640.0f, 480.0f, origin, 1000.0f);
}
// 81.0%: retail keeps the 0.0f in a saved register and takes the view's address into other registers (checked
// against the assembly)
// Draws an overlay: over the whole screen, after the last view, when all of its requests are set; otherwise in the
// view its requests name.
extern "C" void func_001A3950(cScreenOverlay* overlay)
{
    int flags = overlay->Flags;
    if (flags == 0) {
        return;
    }
    cGame* game = D_002852F8.getGame();
    int view = game->CurrentView;
    if (flags == 0xFFFFFFFFu) {
        if (view == game->Unknown298 - 1) {
            pushScreenView(D_00295E90);
            overlay->func_001B7198();
            func_00131848(&D_00295E90);
        }
    } else if (flags >> view & 1) {
        overlay->func_001B7198();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3B38);
#ifdef SKIP_ASM
// 81.0%: as func_001A3950
//    (checked against the assembly)
// Draws the second layer of an overlay: over the whole screen, after the last view, when all of its requests are set; otherwise in the
// view its requests name.
extern "C" void func_001A3B38(cScreenOverlay* overlay)
{
    int flags = overlay->Flags;
    if (flags == 0) {
        return;
    }
    cGame* game = D_002852F8.getGame();
    int view = game->CurrentView;
    if (flags == 0xFFFFFFFFu) {
        if (view == game->Unknown298 - 1) {
            pushScreenView(D_00295E90);
            overlay->func_001B7190();
            func_00131848(&D_00295E90);
        }
    } else if (flags >> view & 1) {
        overlay->func_001B7190();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3D20);

INCLUDE_ASM("ui/overlayman", func_001A8DF8);
#ifdef SKIP_ASM
extern "C" tOverlayPicture* func_001A8DF8(cScreenOverlay* overlay, int index)
{
    return &D_00290050[index];
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8E10);
#ifdef SKIP_ASM
// 83.3%: the same size; the saved registers are given out differently
//    (checked against the assembly)
// Draws a number out of pictures and returns nothing of it here: font picks one of two sets of digits. Flags: 8
// right-aligned, 4 above y, 0x20 centred, 0x40 the digits in cells of the same width; drop lets each digit fall from
// its own height.
extern "C" void func_001A8E10(cScreenOverlay* overlay, int font, int value, int flags, float x, float y, float width,
                              float height, float drop)
{
    float total = 0.0f;
    float maxHeight = 0.0f;
    float maxWidth = 0.0f;
    const tDigitShape* shapes = font ? D_0028FFD8 : D_0028FF60;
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
            func_001A90B8(overlay, shape->Picture, 0, x + (maxWidth - shapeWidth) * 0.5f, digitY, width, height);
            x += maxWidth;
        } else {
            func_001A90B8(overlay, shape->Picture, 0, x, digitY, width, height);
            x += shapeWidth;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A90B8);
#ifdef SKIP_ASM
extern "C" void func_001A90B8(cScreenOverlay* overlay, int picture, int flags, float x, float y, float width,
                             float height)
{
    tOverlayPicture* info = func_001A8DF8(overlay, picture);
    D_00295E90.func_0011ECD8(info->Unknown04, 1);
    float w = info->Unknown08 * width;
    float h = info->Unknown0C * height;
    float top = info->Unknown10;
    float bottom = info->Unknown1C;
    float left = info->Unknown14;
    float right = info->Unknown18;
    float px = x;
    float py = y;
    if (flags & 1) {
        left = info->Unknown18;
        right = info->Unknown14;
    }
    if (flags & 2) {
        top = info->Unknown1C;
        bottom = info->Unknown10;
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
        D_0028AD30.func_0019FC90(px, py, w, h, top, left, right, bottom);
    } else {
        D_0028AD30.func_0019FB08(px, py, w, h, top, left, right, bottom);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A9220);
#ifdef SKIP_ASM
// 94%: the saved registers are set up in another order
extern "C" void func_001A9220(cScreenOverlay* overlay, tPopLine* lines, int flags, float x, float y)
{
    ASSERT(overlay);
    float height = 0.0f;
    float width = height;
    float drawX = x;
    float drawY = y;
    int down = flags & 0x10;
    int type;
    if (flags & 0x2C) {
        int centred = flags & 0x20;
        int above = flags & 4;
        int left = flags & 8;
        for (tPopLine* line = lines; (type = line->Type) != -1; line++) {
            if (type == -2) {
                width += line->Unknown08 * 10.0f;
            } else {
                tOverlayPicture* picture = func_001A8DF8(overlay, type);
                float tall = (line->Unknown04 + picture->Unknown0C) * line->Unknown0C;
                width += picture->Unknown08 * line->Unknown08;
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
            func_001A90B8(overlay, type, down, drawX, drawY + line->Unknown04 * line->Unknown0C,
                          line->Unknown08, line->Unknown0C);
            tOverlayPicture* picture = func_001A8DF8(overlay, type);
            if (down) {
                drawY += picture->Unknown08 * line->Unknown08;
            } else {
                drawX += picture->Unknown08 * line->Unknown08;
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A9490__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::func_001A9490()
{
    D_002C56E8->func_001FBC78();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A9498__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::func_001A9498()
{
    D_002C56E8->func_001FBEA0();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A94A0__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::func_001A94A0()
{
    D_002C56E8->func_001FC0A0();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A94A8__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::func_001A94A8()
{
    D_002C56E8->func_001FBC78();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A94B0__14cScreenOverlayi);
#ifdef SKIP_ASM
// Reads the buttons newly pressed on a pad (the first one with a player when pad is negative).
int cScreenOverlay::func_001A94B0(int pad)
{
    if (pad < 0) {
        for (int i = 0; i < D_00285290.NumPads; i++) {
            if (D_002852F8.getGame()->Unknown1C->func_00100528(i) && D_00285290.func_001826E0(i)) {
                pad = i;
                break;
            }
        }
        if (pad < 0) {
            return 0;
        }
    }
    tOverlayPadView* device = reinterpret_cast<tOverlayPadView*>(D_00285290.GetPad(pad));
    int pressed = device->Buttons & ~device->Previous;
    if (pressed) {
        Unknown0C = 0;
        Unknown10 = 0;
    }
    device->Previous |= device->Buttons & pressed;
    D_002C5128 = reinterpret_cast<cPadDevice*>(device);
    return pressed;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A95B0__14cScreenOverlayi);
#ifdef SKIP_ASM
// Reads the buttons held on a pad, repeating them after a delay. When pad is negative it is the first one with a player
// who holds what was held last, or else the last one with a player who holds anything.
int cScreenOverlay::func_001A95B0(int pad)
{
    int buttons;
    if (pad < 0) {
        int i = 0;
        if (D_00285290.NumPads > 0) {
            do {
                if (D_002852F8.getGame()->Unknown1C->func_00100528(i)) {
                    buttons = reinterpret_cast<tOverlayPadView*>(D_00285290.GetPad(i))->Buttons;
                    if (buttons != 0) {
                        pad = i;
                        if (buttons == Unknown10) {
                            break;
                        }
                    }
                }
                i++;
            } while (i < D_00285290.NumPads);
        }
        if (pad < 0) {
            Unknown0C = 0;
            Unknown10 = 0;
            return 0;
        }
    }
    tOverlayPadView* device = reinterpret_cast<tOverlayPadView*>(D_00285290.GetPad(pad));
    buttons = device->Buttons;
    if (buttons != 0 && buttons == Unknown10) {
        Unknown0C = Unknown0C + 1;
        if (Unknown0C > 60) {
            if (Unknown0C & 1) {
                buttons = 0;
            }
        } else if (Unknown0C % 12) {
            buttons = 0;
        }
    } else {
        Unknown0C = 0;
        Unknown10 = buttons;
    }
    D_002C5128 = reinterpret_cast<cPadDevice*>(device);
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
        func_001AB130(j);
    }
    UnknownCC = 0;
    D_002C522C = text(0xB4);
    D_002C5228 = text(0xB5);
    D_002C5224 = text(0x77);
    D_002C5220 = text(0x78);
    D_002C521C = text(0x79);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A9810__16cBackdropOverlay);
#ifdef SKIP_ASM
void cBackdropOverlay::func_001A9810()
{
    D_00295E90.func_0011ED38(0);
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ECF8(1);
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    tOverlayPicture* corner = func_001A8DF8(this, 0x4C);
    func_001A90B8(this, 0x4C, 8, 660.0f, -20.0f, 1.0f, 1.0f);
    func_001A90B8(this, 0x4C, 7, -20.0f, 500.0f, 1.0f, 1.0f);
    float height = corner->Unknown0C;
    float width = corner->Unknown08;
    func_001A90B8(this, 0x4E, 0, -20.0f, -20.0f, 680.0f - width, 520.0f - height);
    func_001A90B8(this, 0x4E, 0, 660.0f - width, height + -20.0f, width, 520.0f - height);
    func_001A90B8(this, 0x4E, 0, width + -20.0f, 500.0f - height, 680.0f - (width + width), height);
    func_001A99C0();
    D_00295E90.func_0011ED38(1);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A99C0__16cBackdropOverlay);
#ifdef SKIP_ASM
void cBackdropOverlay::func_001A99C0()
{
    D_00295E90.func_0011ED18(4);
    D_00295E90.func_0011ED48(3);
    D_0028AD30.setColour(0.3f, 1.0f, 1.0f, 1.0f);
    for (int i = 0; i < 5; i++) {
        func_001A90B8(this, 0x66, 0x20, Panels[i].Unknown00[0], Panels[i].Unknown00[1], Panels[i].Unknown00[2],
                      Panels[i].Unknown00[2]);
    }
    D_00295E90.func_0011ECD8(-1, 1);
    for (int j = 0; j < 3; j++) {
        D_0028AD30.func_0019FE18(Arrows[j].Unknown08[1], Arrows[j].Unknown08[0], Arrows[j].Unknown08[2],
                                 Arrows[j].Unknown08[0]);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A9AE0__16cBackdropOverlayffff);
#ifdef SKIP_ASM
void cBackdropOverlay::func_001A9AE0(float x, float y, float w, float h)
{
    float bottom = y + h;
    float right = x + w;
    D_00295E90.func_0011ED48(3);
    tOverlayPicture* top = func_001A8DF8(this, 0x50);
    tOverlayPicture* end = func_001A8DF8(this, 0x51);
    float middle = h - (top->Unknown0C + end->Unknown0C);
    func_001A90B8(this, 0x50, 0, x, y, 1.0f, 1.0f);
    func_001A90B8(this, 0x4F, 0, x, y + top->Unknown0C, 1.0f, middle);
    func_001A90B8(this, 0x51, 0, x, bottom - end->Unknown0C, 1.0f, 1.0f);
    func_001A90B8(this, 0x50, 0xF, right, bottom, 1.0f, 1.0f);
    func_001A90B8(this, 0x4F, 9, right, y + end->Unknown0C, 1.0f, middle);
    func_001A90B8(this, 0x51, 0xB, right, y, 1.0f, 1.0f);
    func_001A90B8(this, 0x4E, 0, x + top->Unknown08, y, w - (top->Unknown08 + top->Unknown08), h);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A9CA0__16cBackdropOverlayiffff);
#ifdef SKIP_ASM
// 97%: the flags argument of the first call is loaded one instruction later
void cBackdropOverlay::func_001A9CA0(int flags, float x, float y, float width, float height)
{
    float right = x + width;
    D_00295E90.func_0011ED48(3);
    tOverlayPicture* picture = func_001A8DF8(this, 0x54);
    if (flags & 1) {
        float scale = (height - 0.5f) / picture->Unknown0C;
        func_001A90B8(this, 0x54, 0, x, y, width, scale);
    }
    if (flags & 2) {
        float scale = height / picture->Unknown0C;
        D_00295E90.func_0011ED18(D_002913B0.Unknown14 + 1);
        func_001A90B8(this, 0x55, 0, x - 9.0f, y, 0.7f, scale);
        func_001A90B8(this, 0x55, 0xB, right + 9.0f, y, 0.7f, scale);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A9E20__16cBackdropOverlayPCUsT1T1T1T1);
#ifdef SKIP_ASM
// 91.9%: 8 bytes shorter, in the sum of the answers' widths
// Opens the dialogue and measures it.
void cBackdropOverlay::func_001A9E20(const unsigned short* line0, const unsigned short* line1,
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
    int total = prompt2 ? prompts + 40 + font->textExtent(prompt2, 0, 1.0f) : prompts;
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

INCLUDE_ASM("ui/overlayman", func_001AA010__16cBackdropOverlay);
#ifdef SKIP_ASM
// 96.5%: the same size; a few registers
// Draws the dialogue: its box, up to two lines of text and the answers, each with its button.
void cBackdropOverlay::func_001AA010()
{
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ECF8(1);
    int layer = D_002913B0.Unknown14;
    D_00295E90.func_0011ED18(0x12);
    float left = 320.0f - UnknownE0 * 0.5f;
    float top = 240.0f - UnknownE4 * 0.5f;
    func_001AA360(this, left, top, UnknownE0, UnknownE4);
    D_00295E90.func_0011ED18(0x13);
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    float y = top + 20.0f;
    cFont* font = D_002852F8.getGame()->MenuFont;
    const unsigned short** lines = reinterpret_cast<const unsigned short**>(&UnknownCC);
    for (int i = 0; i < 2 && lines[i]; i++) {
        int width = font->textExtent(lines[i], 0, 1.0f);
        font->func_001A1368(left + (UnknownE0 - width) * 0.5f, y, lines[i]);
        y += 30.0f;
    }
    float x = left + UnknownE8;
    if (UnknownD4) {
        func_001A90B8(this, 0x58, 0, x, y, 1.0f, 1.0f);
        x += 23.0f;
        font->func_001A1368(x, y + 2.0f, reinterpret_cast<const unsigned short*>(UnknownD4));
        int width = font->textExtent(reinterpret_cast<const unsigned short*>(UnknownD4), 0, 1.0f);
        x += width + 40.0f - 23.0f;
    }
    if (UnknownDC) {
        func_001A90B8(this, 0x56, 0, x, y, 1.0f, 1.0f);
        x += 23.0f;
        font->func_001A1368(x, y + 2.0f, reinterpret_cast<const unsigned short*>(UnknownDC));
        int width = font->textExtent(reinterpret_cast<const unsigned short*>(UnknownDC), 0, 1.0f);
        x += width + 40.0f - 23.0f;
    }
    if (UnknownD8) {
        func_001A90B8(this, 0x57, 0, x, y, 1.0f, 1.0f);
        font->func_001A1368(x + 23.0f, y + 2.0f, reinterpret_cast<const unsigned short*>(UnknownD8));
        font->textExtent(reinterpret_cast<const unsigned short*>(UnknownD8), 0, 1.0f);
    }
    D_00295E90.func_0011ED18(layer);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AA360);
#ifdef SKIP_ASM
// Draws a box out of pictures: its two ends from the top, middle and bottom pieces, and the inside stretched.
extern "C" void func_001AA360(cScreenOverlay* overlay, float x, float y, float width, float height)
{
    float right = x + width;
    float bottom = y + height;
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ECF8(1);
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    D_00295E90.func_0011ED38(0);
    tOverlayPicture* top = func_001A8DF8(overlay, 0x50);
    tOverlayPicture* end = func_001A8DF8(overlay, 0x51);
    float middle = height - top->Unknown0C - end->Unknown0C;
    func_001A90B8(overlay, 0x50, 8, x, y, 1.0f, 1.0f);
    func_001A90B8(overlay, 0x4F, 8, x, y + top->Unknown0C, 1.0f, middle);
    func_001A90B8(overlay, 0x51, 8, x, bottom - end->Unknown0C, 1.0f, 1.0f);
    func_001A90B8(overlay, 0x50, 7, right, bottom, 1.0f, 1.0f);
    func_001A90B8(overlay, 0x4F, 1, right, y + end->Unknown0C, 1.0f, middle);
    func_001A90B8(overlay, 0x51, 7, right, y + end->Unknown0C, 1.0f, 1.0f);
    func_001A90B8(overlay, 0x4E, 0, x, y, width, height);
    D_00295E90.func_0011ED38(1);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AA568);

INCLUDE_ASM("ui/overlayman", func_001AA9D8);
#ifdef SKIP_ASM
// 84.7%: 4 bytes shorter; float registers differ
//    (checked against the assembly)
// Draws a titled list of lines down from y, with a bar and a picture on the one chosen (-1: none).
extern "C" void func_001AA9D8(cScreenOverlay* overlay, const unsigned short* title, const unsigned short** lines,
                              int count, int selected, int picture, float x, float y)
{
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ECF8(1);
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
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
        D_0028AD30.setColour(0.7f, 0.15686275f, 0.29411766f, 0.78431374f);
        D_0028AD30.func_0019F6D8(barX + 14.0f, barY + -2.0f, barWidth, barHeight);
        D_00295E90.func_0011ED18(layer + 1);
        D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        func_001A90B8(overlay, picture, 0x20, barX, barY + barHeight * 0.35f, 1.0f, 1.0f);
    }
    float middle = x + width * 0.5f;
    float lineY = y + 30.0f;
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    if (title) {
        int titleWidth = font->textExtent(title, 0, 1.0f);
        font->func_001A1368(middle - titleWidth * 0.5f, lineY, title);
        lineY += 30.0f;
    }
    float left = x + 45.0f;
    for (int j = 0; j < count; j++) {
        D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        if (j == selected) {
            D_0028AD30.setColour(1.0f, 1.0f, 0.8235294f, 0.0f);
        }
        font->func_001A1368(left, lineY, lines[j]);
        lineY += line;
    }
    D_00295E90.func_0011ED18(layer);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AAD78__16cBackdropOverlayi);
#ifdef SKIP_ASM
// Which of the dialogue's three answers the pad chooses (0: none).
int cBackdropOverlay::func_001AAD78(int pad)
{
    int pressed = func_001A94B0(pad);
    if (UnknownDC && (pressed & 0x40)) {
        func_001A94A0();
        UnknownCC = 0;
        return 3;
    }
    if (UnknownD8 && (pressed & 0x120)) {
        func_001A94A0();
        UnknownCC = 0;
        return 2;
    }
    if (UnknownD4 && (pressed & 0x800)) {
        func_001A94A8();
        UnknownCC = 0;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AAE20__16cBackdropOverlay);
#ifdef SKIP_ASM
// 93%: the registers and order of the two loops' induction variables.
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
        func_001AB130(j);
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

INCLUDE_ASM("ui/overlayman", func_001AB130__16cBackdropOverlayi);
#ifdef SKIP_ASM
void cBackdropOverlay::func_001AB130(int index)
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
    D_002C5210[0] = text(0x1F);
    D_002C5210[1] = text(0x20);
    D_0028B150[0] = text(0x21);
    D_0028B150[1] = text(0x22);
    D_0028B150[2] = text(0x23);
    func_001AB478(125.0f);
    Unknown3C = 0;
    Unknown40 = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AB478__15cResultsOverlayf);
#ifdef SKIP_ASM
// Lays out the 17 column positions: the first from x, each next one a step further.
void cResultsOverlay::func_001AB478(float x)
{
    float width = D_002852F8.getGame()->MenuFont->MaxCharHeight;
    float height = D_002852F8.getGame()->TitleFont->MaxCharHeight;
    D_002C5218 = x;
    D_0028B200[0] = x + width + 4.0f;
    float step = height + 2.0f;
    for (int i = 1; i <= 16; i++) {
        D_0028B200[i] = D_0028B200[i - 1] + step;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AB4F8__15cResultsOverlay);
#ifdef SKIP_ASM
void cResultsOverlay::func_001AB4F8()
{
    MEM_fill(D_0028F270, 0, 0x400);
    MEM_fill(D_0028B270, 0, 0x4000);
    MEM_fill(D_0028B180, 0, 0x20);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AB548__15cResultsOverlay);
#ifdef SKIP_ASM
// 85.7%: 12 bytes longer; float registers differ
// Draws what every result screen has: the course's picture, the rule under the heading, and the lines offered with a
// bar and an arrow on the one chosen.
void cResultsOverlay::func_001AB548()
{
    cBackdropOverlay* backdrop = this;
    func_001A9810();
    D_00295E90.func_0011ED18(5);
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 0);
    func_001A90B8(backdrop, D_0028AD68[D_0027B810[0x9D]], 4, 40.0f, 70.0f, 1.0f, 1.0f);
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    D_00295E90.func_0011ECD8(-1, 1);
    D_00295E90.func_0011ED48(3);
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    D_0028AD30.func_0019F6D8(100.0f, 78.5f, 500.0f, 3.0f);
    func_001A90B8(backdrop, 0x6C, 0x20, 100.0f, 80.0f, 0.5f, 0.5f);
    cFont* font = D_002852F8.getGame()->MenuFont;
    D_00295E90.func_0011ED18(6);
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
        D_0028AD30.setColour(0.7f, 0.15686275f, 0.29411766f, 0.78431374f);
        D_0028AD30.func_0019F6D8(left + 14.0f, top + -2.0f, width, line);
        D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        func_001A90B8(backdrop, 0x58, 0x20, left, top + line * 0.35f, 1.0f, 1.0f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AB870);
#ifdef SKIP_ASM
extern "C" void func_001AB870()
{
    D_00295E90.func_0011ED18(5);
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    D_00295E90.func_0011ECD8(-1, 1);
    D_00295E90.func_0011ED48(3);
    D_0028AD30.func_0019F6D8(308.5f, 80.0f, 3.0f, 400.0f);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7188__15cResultsOverlay);
#ifdef SKIP_ASM
void cResultsOverlay::func_001B7188()
{
    func_001AAE20();
    Unknown3C = 0;
    Unknown40++;
    if (Unknown40 < 36) {
        Unknown3C = 1;
    } else if (Unknown40 >= 55) {
        Unknown40 = 0;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7190__15cResultsOverlay);

INCLUDE_ASM("ui/overlayman", __17cPauseMenuOverlayi);
#ifdef SKIP_ASM
cPauseMenuOverlay::cPauseMenuOverlay()
{
    D_0028AEB0[0] = text(0x1C5);
    D_0028AEB0[1] = text(0x1C4);
    D_0028AEB0[2] = text(0x1C3);
    MEM_fill(Menus, 0, sizeof(Menus));
    func_001ACC50();
    func_001AD040();
    Depth = -1;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7180__17cPauseMenuOverlayi);
#ifdef SKIP_ASM
void cPauseMenuOverlay::func_001B7180(int arg)
{
    func_001AC988(0);
    tPauseMenu* menu = &Menus[1];
    Unknown3FC = true;
    for (int i = 0; i < menu->Count; i++) {
        tPauseMenuItem* item = &menu->Items[i];
        switch (item->Type) {
        case 10:
            item->Value = (int)(*reinterpret_cast<float*>(reinterpret_cast<char*>(D_002C56E8) + 0x8B6D8) * 50.0f);
            break;
        case 11:
            item->Value = (int)(*reinterpret_cast<float*>(reinterpret_cast<char*>(D_002C56E8) + 0x8B6DC) * 50.0f);
            break;
        case 12:
            item->Value = (int)(*reinterpret_cast<float*>(reinterpret_cast<char*>(D_002C56E8) + 0x8B6E0) * 50.0f);
            break;
        case 15:
            item->Value = (int)(*reinterpret_cast<float*>(reinterpret_cast<char*>(D_002C56E8) + 0x8B6E4) * 50.0f);
            break;
        case 9:
            item->Value = *reinterpret_cast<int*>(reinterpret_cast<char*>(D_002C56E8) + 0x35F80);
            break;
        case 6:
            item->Value = (int)(D_002852F8.getGame()->func_00187E00() * 50.0f);
            break;
        case 7:
            item->Value = D_002852F8.getGame()->func_00187DC8();
            break;
        case 8:
            item->Value = D_002852F8.getGame()->func_00188090();
            break;
        default:
            item->Value = 0;
            break;
        }
    }
    Unknown178 = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7198__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// 97.6%: 4 bytes shorter
// Draws the pause screen: the progress overlay, the memory card's dialogue, or the menu on top with its title.
void cPauseMenuOverlay::func_001B7198()
{
    tPauseMenu* menu = Stack[Depth];
    if (UnknownCC) {
        func_001AA010();
        return;
    }
    func_001A99C0();
    if (Unknown178 == 2) {
        func_001A9810();
        return;
    }
    D_00295E90.func_0011ED18(0xC);
    if (menu->Unknown118) {
        (this->*menu->Unknown118)();
    }
    const unsigned short* title = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x1C8);
    cFont* font = D_002852F8.getGame()->MenuFont;
    float fontHeight = font->MaxCharHeight;
    float y = UnknownBC + UnknownC8 - fontHeight - 5.0f;
    float x = UnknownC0 + 28.0f;
    D_00295E90.func_0011ED18(0xE);
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    func_001A90B8(this, 0x57, 0x20, x, y + fontHeight * 0.35f, 1.0f, 1.0f);
    font->func_001A1368(UnknownC0 + 45.0f, y, title);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7190__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::func_001B7190()
{
    if (!UnknownCC) {
        if (Unknown178 == 2) {
            func_001D9DC8();
        } else {
            tPauseMenu* menu = Stack[Depth];
            if (menu->OnSelect) {
                (this->*menu->OnSelect)();
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7188__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// 96.6%: 4 bytes shorter
// The pause screen's update: the save in progress, the dialogue's answer, or the menu on top.
void cPauseMenuOverlay::func_001B7188()
{
    func_001AAE20();
    if (Unknown178 == 2) {
        func_001D98F0(static_cast<cMCOverlayManager*>(this));
        if (Unknown44 == 1) {
            if (Unknown1C) {
                D_0027A598.func_00152FC8();
            }
            Unknown178 = 0;
            func_001D98B8();
        }
        return;
    }
    if (UnknownCC) {
        int result = func_001AAD78(-1);
        if (result == 0) {
            return;
        }
        if (result == 3 && Unknown178 != 1) {
            return;
        }
        if (result == 2) {
            Unknown178 = 0;
            return;
        }
        if (result == 1 && Unknown178 == result) {
            Unknown178 = 2;
            for (int i = 0; i < 4; i++) {
                D_0027A598.func_001560D8(i);
            }
            Unknown17C = 0xB1;
            func_001D9840();
            *reinterpret_cast<int*>(reinterpret_cast<char*>(Unknown16C) + 0x24) = 0x1274;
            Unknown28 = 0x20DFC;
            func_001D87A8(1);
            func_001D98F0(static_cast<cMCOverlayManager*>(this));
            func_001DC3C8();
            return;
        }
        if (Unknown3FC) {
            D_0027A598.func_00152FC8();
            D_0027A598.func_00152DF8();
            D_002852F8.getGame()->Unknown54 = true;
        } else {
            for (int i = 0; i < 4; i++) {
                D_0027A598.func_001560D8(i);
            }
            D_002852F8.getGame()->func_00189640();
        }
        func_001ACB18();
        return;
    }
    tPauseMenu* menu = Stack[Depth];
    if (menu->Unknown110) {
        (this->*menu->Unknown110)();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AC838__17cPauseMenuOverlayP10tPauseMenu);
#ifdef SKIP_ASM
// 98%: the float registers of the two maxima are swapped.
void cPauseMenuOverlay::func_001AC838(tPauseMenu* menu)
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

INCLUDE_ASM("ui/overlayman", func_001AC988__17cPauseMenuOverlayi);
#ifdef SKIP_ASM
void cPauseMenuOverlay::func_001AC988(int index)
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
        D_002C56E8->PauseAudio();
        D_002C56E8->func_001FD3C8();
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

INCLUDE_ASM("ui/overlayman", func_001ACB18__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// 93%: retail makes the stack's address in $v0 and copies it to $s1.
void cPauseMenuOverlay::func_001ACB18()
{
    tPauseStack* stack = reinterpret_cast<tPauseStack*>(Stack);
    tPauseMenu* menu = stack->Items[Depth];
    if (menu->OnClose) {
        (this->*menu->OnClose)(1);
    }
    if (--Depth < 0) {
        D_002852F8.getGame()->Unknown38->func_001A32C8(6, -1);
        if (*reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()) + 0x44) != 1) {
            D_002C56E8->ResumeAudio();
        }
    } else {
        D_002C56E8->func_00206FB8();
        tPauseMenu* top = stack->Items[Depth];
        UnknownBC = top->Unknown0C;
        UnknownC0 = top->Unknown08;
        UnknownC4 = top->Unknown00;
        UnknownC8 = top->Unknown04;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001ACC50__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::func_001ACC50()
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
    menu->Unknown110 = &cPauseMenuOverlay::func_001ACE70;
    menu->Unknown118 = &cPauseMenuOverlay::func_001ACE08;
    func_001AC838(menu);
    ASSERT(menu->Count < 11);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001ACE08__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// Draws the first menu's lines.
void cPauseMenuOverlay::func_001ACE08()
{
    const unsigned short* texts[10];
    tPauseMenu* menu = &Menus[0];
    for (int i = 0; i < menu->Count; i++) {
        texts[i] = menu->Items[i].Unknown14;
    }
    func_001AA568(this, menu->Unknown10C, texts, menu->Count, menu->Selected, 0x58);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001ACE70__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// 83.7%: 12 bytes longer; retail shares the tail of two cases' calls (checked against the assembly)
void cPauseMenuOverlay::func_001ACE70()
{
    tPauseMenu* menu = &Menus[0];
    int buttons = func_001A94B0(-1);
    if (buttons & 0x120) {
        func_001A94A0();
        func_001ACB18();
    } else if (buttons & 0x20001) {
        func_001A9498();
        if (--menu->Selected < 0) {
            menu->Selected = menu->Count - 1;
        }
    } else if (buttons & 0x40002) {
        func_001A9498();
        if (++menu->Selected == menu->Count) {
            menu->Selected = 0;
        }
    } else if (buttons & 0x800) {
        func_001A94A8();
        switch (Menus[0].Items[menu->Selected].Type) {
        case 1:
            func_001ACB18();
            break;
        case 3:
            Unknown3FC = false;
            Unknown178 = 0;
            func_001A9E20(D_002C522C, 0, D_002C5224, 0, D_002C5220);
            break;
        case 4:
            Unknown3FC = true;
            if (D_0027A598.func_00152F20()) {
                Unknown178 = 1;
                func_001A9E20(D_002C5228, 0, D_002C5224, D_002C5220, D_002C521C);
            } else {
                Unknown178 = 0;
                func_001A9E20(D_002C522C, 0, D_002C5224, 0, D_002C5220);
            }
            break;
        case 5:
            func_001AC988(1);
            break;
        }
        ASSERT(menu);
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
    *reinterpret_cast<int*>(item.Unknown0C) = count;
    *reinterpret_cast<int*>(item.Unknown0C + 4) = counted;
    item.Value = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AD040__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// 70.1%: 16 bytes shorter; retail keeps the lines' addresses and values in other registers (checked against the
// assembly: same calls, values and stores)
// Makes the second menu (the options): difficulty-like choice, the music's song and the fixed lines.
void cPauseMenuOverlay::func_001AD040()
{
    tPauseMenu* menu = &Menus[1];
    cFont* font = D_002852F8.getGame()->MenuFont;
    const unsigned short* title = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x1C9);
    const unsigned short* first = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x1CA);
    const unsigned short* labels[6];
    labels[0] = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x1CB);
    labels[1] = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x1CD);
    labels[2] = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x1CE);
    labels[3] = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x1CF);
    labels[4] = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x1D0);
    labels[5] = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x1D1);
    menu->Unknown10C = const_cast<unsigned short*>(title);
    int count = 0;
    setPauseOption(menu->Items[count], 6, first, 249.0f, 50, 0);
    count++;
    int widest = 0;
    for (int i = 0; i < 3; i++) {
        int width = font->textExtent(D_0028AEB0[i], 0, 1.0f);
        if (widest < width) {
            widest = width;
        }
    }
    setPauseOption(menu->Items[count], 7, labels[0], widest + 10.0f + 35.0f, 3, 1);
    count++;
    int songs = D_002C56E8->func_00207178();
    D_002C56E8->func_002071B8(0);
    int longest = 0;
    for (int j = 0; j < songs; j++) {
        const char* audio = reinterpret_cast<const char*>(D_002C56E8);
        int width = font->textExtent(audio + *reinterpret_cast<const int*>(audio + 0x35F80) * 32 + 0x35B7C, 0, 1.0f);
        if (longest < width) {
            longest = width;
        }
        D_002C56E8->func_00207268();
    }
    D_002C56E8->func_002071B8(0);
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
    menu->Unknown110 = &cPauseMenuOverlay::func_001ADA48;
    menu->Unknown118 = &cPauseMenuOverlay::func_001AD3F0;
    menu->OnSelect = &cPauseMenuOverlay::func_001AD7D0;
    func_001AC838(menu);
    ASSERT(menu->Count < 11);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AD3F0__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", func_001AD7D0__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// 84.3%: 4 bytes longer; the saved registers are given out differently (checked against the assembly)
// Draws the pause screen's second menu: its title, then each line with its value, the chosen one highlighted.
void cPauseMenuOverlay::func_001AD7D0()
{
    tPauseMenu* menu = &Menus[1];
    cFont* font = D_002852F8.getGame()->MenuFont;
    D_00295E90.func_0011ED18(0xE);
    float line = font->MaxCharHeight + 4.0f;
    int titleWidth = font->textExtent(reinterpret_cast<const unsigned short*>(menu->Unknown10C), 0, 1.0f);
    float x = menu->Unknown08 + menu->Unknown00 * 0.5f - titleWidth * 0.5f;
    float y = menu->Unknown0C + 30.0f;
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    font->func_001A1368(x, y, reinterpret_cast<const unsigned short*>(menu->Unknown10C));
    y += 30.0f;
    float valueX = menu->Unknown08 + menu->Unknown00 - menu->Unknown10 + 10.0f;
    for (int i = 0; i < menu->Count; i++) {
        tPauseMenuItem* item = &menu->Items[i];
        D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        if (i == menu->Selected) {
            D_0028AD30.setColour(1.0f, 1.0f, 0.8235294f, 0.0f);
        }
        font->func_001A1368(menu->Unknown08 + 45.0f, y, item->Unknown14);
        switch (item->Type) {
        case 7:
            font->func_001A1368(valueX, y, D_0028AEB0[item->Value]);
            break;
        case 9: {
            const char* audio = reinterpret_cast<const char*>(D_002C56E8);
            font->func_001A1470(1.0f, valueX, y,
                                audio + *reinterpret_cast<const int*>(audio + 0x35F80) * 32 + 0x35B7C);
            break;
        }
        }
        y += line;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001ADA48__17cPauseMenuOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// The options page: moves between its lines and changes the value of the chosen one.
void cPauseMenuOverlay::func_001ADA48()
{
    tPauseMenuPage* page = &Unknown438[1];
    int pressed = func_001A94B0(-1);
    int held = func_001A95B0(-1);
    if (pressed & 0x20) {
        func_001A9498();
        func_001ACB18();
        return;
    }
    if (pressed & 0x100) {
        func_001A9498();
        while (Unknown7E8 >= 0) {
            func_001ACB18();
        }
    } else if (held & 0x18000C) {
        tPauseMenuEntry* entry = &page->Entries[page->Unknown014];
        if (entry->Unknown0C > 0) {
            if (entry->Unknown10) {
                if (held & 0x80004) {
                    if (entry->Unknown08 < entry->Unknown0C - 1) {
                        entry->Unknown08++;
                    } else {
                        entry->Unknown08 = 0;
                    }
                } else if (entry->Unknown08 > 0) {
                    entry->Unknown08--;
                } else {
                    entry->Unknown08 = entry->Unknown0C - 1;
                }
            } else if (held & 0x80004) {
                if (entry->Unknown08 < entry->Unknown0C) {
                    entry->Unknown08++;
                }
            } else if (entry->Unknown08 > 0) {
                entry->Unknown08--;
            }
        }
        switch (entry->Unknown00) {
        case 14: {
            if (held & 0x80004) {
                D_00343050->IncCurrVolume(0);
            } else {
                D_00343050->DecCurrVolume(0);
            }
            int value = static_cast<int>(D_00343050->GetCurrSetVolume(0) * 50.0f);
            if (entry->Unknown08 != value) {
                D_00343050->func_00212E98(0);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1650 = D_00343050->GetCurrSetVolume(0);
            break;
        }
        case 15: {
            if (held & 0x80004) {
                D_00343050->IncCurrVolume(1);
            } else {
                D_00343050->DecCurrVolume(1);
            }
            int value = static_cast<int>(D_00343050->GetCurrSetVolume(1) * 50.0f);
            if (entry->Unknown08 != value) {
                D_00343050->func_00212E98(1);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1654 = D_00343050->GetCurrSetVolume(1);
            break;
        }
        case 16: {
            if (held & 0x80004) {
                D_00343050->IncCurrVolume(2);
            } else {
                D_00343050->DecCurrVolume(2);
            }
            int value = static_cast<int>(D_00343050->GetCurrSetVolume(2) * 50.0f);
            if (entry->Unknown08 != value) {
                D_00343050->func_00212E98(2);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1658 = D_00343050->GetCurrSetVolume(2);
            break;
        }
        case 19: {
            if (held & 0x80004) {
                D_00343050->IncCurrVolume(4);
            } else {
                D_00343050->DecCurrVolume(4);
            }
            int value = static_cast<int>(D_00343050->GetCurrSetVolume(4) * 50.0f);
            if (entry->Unknown08 != value) {
                D_00343050->func_00212E98(4);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1664 = D_00343050->GetCurrSetVolume(4);
            break;
        }
        case 21: {
            if (held & 0x80004) {
                D_00343050->IncCurrVolume(3);
            } else {
                D_00343050->DecCurrVolume(3);
            }
            int value = static_cast<int>(D_00343050->GetCurrSetVolume(3) * 50.0f);
            if (entry->Unknown08 != value) {
                D_00343050->func_00212E98(3);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1660 = D_00343050->GetCurrSetVolume(3);
            break;
        }
        case 13:
            D_00343050->func_00213D60();
            if (held & 0x80004) {
                D_00343050->func_00225660();
            } else {
                D_00343050->func_00225618();
            }
            D_00343050->func_00215220();
            break;
        case 8:
            D_00337C58->func_0017B980(entry->Unknown08 / 50.0f);
            func_001A94A0();
            break;
        case 9:
            D_00337C58->Unknown730->func_0017F168(entry->Unknown08);
            func_001A94A0();
            break;
        case 10:
            D_00337C58->Unknown730->func_0017F1A0(entry->Unknown08 != 0);
            func_001A94A0();
            break;
        case 11:
        case 12: {
            int view = 0;
            if (entry->Unknown00 == 12) {
                view = 1;
            }
            func_00181470(view)->func_00173E70(!(held & 0x80004));
            func_00181470(view)->func_00177078();
            entry->Unknown08 = func_00181470(view)->func_00173E08();
            if (entry->Unknown00 == 11) {
                D_0032B390.Options.Unknown16A0[0] = entry->Unknown08;
            } else if (entry->Unknown00 == 12) {
                D_0032B390.Options.Unknown16A0[1] = entry->Unknown08;
            }
            func_001A94A0();
            break;
        }
        default:
            func_001A94A0();
            break;
        }
    } else if (pressed & 0x20001) {
        func_001A9490();
        page->Unknown014--;
        if (page->Unknown014 < 0) {
            page->Unknown014 = page->Unknown018 - 1;
        }
    } else if (pressed & 0x40002) {
        func_001A9490();
        page->Unknown014++;
        if (page->Unknown014 == page->Unknown018) {
            page->Unknown014 = 0;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7180__17cCountdownOverlayi);
#ifdef SKIP_ASM
void cCountdownOverlay::func_001B7180(int arg)
{
    Unknown1C = 90;
    float time = reinterpret_cast<tOverlayAIView*>(D_002852F8.getGame()->Unknown1C)->Time * (1.0f / 60.0f);
    int count = -static_cast<int>(time);
    Unknown20 = count + 1;
    Unknown24 = 1.0f - time - count;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7188__17cCountdownOverlay);
#ifdef SKIP_ASM
void cCountdownOverlay::func_001B7188()
{
    if (!D_002852F8.getGame()->Unknown38->func_001A3260()) {
        tOverlayAIView* ai = reinterpret_cast<tOverlayAIView*>(D_002852F8.getGame()->Unknown1C);
        if (ai->State == 3) {
            float time = ai->Time * (1.0f / 60.0f);
            int count = -static_cast<int>(time);
            Unknown20 = count + 1;
            Unknown24 = 1.0f - time - count;
        } else if (--Unknown1C < 0) {
            D_002852F8.getGame()->Unknown38->func_001A32C8(4, -1);
        } else {
            float left = Unknown1C / 90.0f;
            Unknown20 = 0;
            Unknown24 = 1.0f - left;
        }
    }
    ASSERT(this); // inferred: it keeps the call above from becoming a jump
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7198__17cCountdownOverlay);
#ifdef SKIP_ASM
// 90%: retail calls func_001A90B8 and func_001A8E10 where this tail-jumps.
void cCountdownOverlay::func_001B7198()
{
    if (!D_002852F8.getGame()->Unknown38->func_001A3260()) {
        ASSERT((unsigned int)Unknown20 < 10);
        D_00295E90.func_0011ED18(9);
        if (Unknown20 == 0) {
            float alpha = 1.0f;
            if (Unknown24 > 0.5f) {
                alpha = 2.0f - (Unknown24 + Unknown24);
            }
            D_0028AD30.setColour(alpha, 1.0f, 1.0f, 1.0f);
            func_001A90B8(this, 0xB, 0x20, 320.0f, 240.0f, Unknown24 * 1.8f, Unknown24 * 1.8f);
        } else {
            D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
            func_001A8E10(this, 1, Unknown20, 0x20, 320.0f, 240.0f, Unknown24, Unknown24, 0.0f);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7188__20cPopAsyncLoadOverlay);
#ifdef SKIP_ASM
void cPopAsyncLoadOverlay::func_001B7188()
{
    Unknown1C++;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7198__20cPopAsyncLoadOverlay);
#ifdef SKIP_ASM
void cPopAsyncLoadOverlay::func_001B7198()
{
    float time = Unknown1C * (1.0f / 120.0f);
    D_00295E90.func_0011ED18(0x13);
    float size = func_00218240(time * EA::Math::kPi) * 0.5f;
    D_0028AD30.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    func_001A90B8(this, 0x66, 0x20, 542.0f, 452.0f, size, 0.5f);
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    func_001A90B8(this, 0x66, 0x20, 540.0f, 450.0f, size, 0.5f);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7190__20cPopAsyncLoadOverlay);
#ifdef SKIP_ASM
void cPopAsyncLoadOverlay::func_001B7190()
{
    cFont* font = D_002852F8.getGame()->MenuFont;
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    font->func_001A1260(560.0f, 440.0f, "Loading...");
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AE280__17cPopFinishOverlayPC8tPopLinei);
#ifdef SKIP_ASM
// 91%: the line pointer's copy and the two index registers differ
void cPopFinishOverlay::func_001AE280(const tPopLine* line, int view)
{
    ASSERT(line);
    int count = Unknown44[view];
    tPopLine* lines = D_0028ADF0[view];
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

INCLUDE_ASM("ui/overlayman", func_001AE338__17cPopFinishOverlayPC8tPopLinei);
#ifdef SKIP_ASM
void cPopFinishOverlay::func_001AE338(const tPopLine* line, int view)
{
    int count = Unknown44[view];
    int* counts = Unknown44;
    ASSERT(count < 5);
    tPopLine* lines = D_0028ADF0[view];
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

INCLUDE_ASM("ui/overlayman", func_001B7180__17cPopFinishOverlayi);
#ifdef SKIP_ASM
// 77%: the same stores; registers and the order the constants are loaded differ.
//    (checked against the assembly)
void cPopFinishOverlay::func_001B7180(int arg)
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

INCLUDE_ASM("ui/overlayman", func_001B7188__17cPopFinishOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cPopFinishOverlay::func_001B4168()
{
    if (D_00337C58->Unknown730->Unknown38->func_001A3260()) {
        return;
    }
    for (int i = 0; i < 2; i++) {
        if (Entries[i].Unknown08) {
            Entries[i].Unknown04--;
            if (Entries[i].Unknown04 == 0) {
                Entries[i].Unknown08 = false;
                Entries[i].Unknown00 = false;
                Entries[i].Unknown0C = false;
                Entries[i].Unknown16[0] = 0;
                switch (D_0032B390.Roster.Unknown320) {
                case 3:
                case 5: {
                    cBoarder* boarder = reinterpret_cast<cBoarder*>(D_00337C58->Unknown730->func_00181D40(i)->Unknown14);
                    int score = boarder->Unknown5820.Unknown74.Unknown7C;
                    if (!(static_cast<float>(boarder->Unknown418) <= 0.0f)) {
                        func_0017CE70(Entries[i].Unknown16, "%d", score);
                        const tTrickyRoster* roster = D_0032B390.getRoster();
                        if (roster->Count < 2) {
                            switch (func_0016BAA8(score, roster->Unknown31C)) {
                            case 0:
                                Entries[i].Unknown14[0] = '1';
                                Entries[i].Unknown10 = 0x29;
                                Entries[i].Unknown00 = true;
                                break;
                            case 1:
                                Entries[i].Unknown14[0] = '2';
                                Entries[i].Unknown10 = 0x28;
                                Entries[i].Unknown00 = true;
                                break;
                            case 2:
                                Entries[i].Unknown14[0] = '3';
                                Entries[i].Unknown10 = 0x27;
                                Entries[i].Unknown00 = true;
                                break;
                            default:
                                Entries[i].Unknown14[0] = 0;
                                Entries[i].Unknown10 = -1;
                                break;
                            }
                        }
                    }
                    break;
                }
                case 9: {
                    cBoarder* boarder = reinterpret_cast<cBoarder*>(D_00337C58->Unknown730->func_00181D40(i)->Unknown14);
                    Entries[i].Unknown00 = true;
                    func_001A2650(boarder->func_0010B140(), Entries[i].Unknown16);
                    break;
                }
                case 2:
                case 4: {
                    if (D_0032B390.Roster.Unknown320 == 2 || (D_0032B390.Roster.Unknown320 == 4 && D_0032B390.func_001635B0() == 2)) {
                        Entries[i].Unknown00 = true;
                    }
                    cBoarder* boarder = reinterpret_cast<cBoarder*>(D_00337C58->Unknown730->func_00181D40(i)->Unknown14);
                    int place = boarder->Unknown110;
                    int medal = func_0016BB58(place);
                    Entries[i].Unknown14[0] = place + '1';
                    switch (medal) {
                    case 0:
                        Entries[i].Unknown10 = 0x29;
                        break;
                    case 1:
                        Entries[i].Unknown10 = 0x28;
                        break;
                    case 2:
                        Entries[i].Unknown10 = 0x27;
                        break;
                    default:
                        Entries[i].Unknown10 = -1;
                        break;
                    }
                    func_001A2650(boarder->func_0010B140(), Entries[i].Unknown16);
                    break;
                }
                case 7:
                    Entries[i].Unknown00 = false;
                    Entries[i].Unknown0C = true;
                    break;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7198__17cPopFinishOverlay);
#ifdef SKIP_ASM
void cPopFinishOverlay::func_001B7198()
{
    if (D_002852F8.getGame()->Unknown38->func_001A3260()) {
        return;
    }
    cReplayOverlay* replay = D_002852F8.getGame()->Unknown38->func_001A36E8();
    if (**reinterpret_cast<int**>(reinterpret_cast<char*>(replay) + 0x174)) {
        return;
    }
    int view = D_002852F8.getGame()->CurrentView;
    if (Unknown2C[view] > 0) {
        return;
    }
    D_00295E90.func_0011ED28(0, 2, 0.0f);
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ED18(0xD);
    if (Unknown3C[view]) {
        D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        func_001A9220(this, D_0028ADF0[view], 0x20, Unknown1C, Unknown20);
    } else {
        D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        cGame* game = D_002852F8.getGame();
        char* rider = *reinterpret_cast<char**>(reinterpret_cast<char*>(game) + game->CurrentView * 0x80 + 0xA4);
        if (*reinterpret_cast<int*>(rider + 0x348) <= 0) {
            func_001A90B8(this, 0xE, 0x20, Unknown1C, Unknown20, Unknown24, Unknown28);
        } else {
            func_001A90B8(this, 0xF, 0x20, Unknown1C, Unknown20, Unknown24, Unknown28);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7190__17cPopFinishOverlay);
#ifdef SKIP_ASM
void cPopFinishOverlay::func_001B7190()
{
    int view = D_002852F8.getGame()->CurrentView;
    if (Unknown2C[view] <= 0) {
        unsigned short* text = D_0028ADB0[view];
        if (text[0]) {
            float y = Unknown20 + Unknown28 * -40.0f;
            cFont* font = D_002852F8.getGame()->TitleFont;
            int width = font->textExtent(text, 0, Unknown28);
            D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 0.0f);
            font->func_001A1578(Unknown28, Unknown1C - width / 2, y, text);
        }
    }
    ASSERT(this); // inferred: it keeps the call above from becoming a jump
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7198__17cBlackFadeOverlay);
#ifdef SKIP_ASM
// 89%: this keeps the 0.0f of the test in a saved register for the rectangle.
void cBlackFadeOverlay::func_001B7198()
{
    cGame* game = D_002852F8.getGame();
    cBoarder* rider = *reinterpret_cast<cBoarder**>(reinterpret_cast<char*>(game) + game->CurrentView * 0x80 + 0xA4);
    float fade = *reinterpret_cast<float*>(reinterpret_cast<char*>(rider) + 0x374);
    if (fade > 0.0f) {
        cReplay* replay = game->Unknown40;
        if (replay) {
            if (isReplayShown(replay) && replay->func_00198A28(rider)) {
                D_00295E90.func_0011ED18(9);
                D_00295E90.func_0011ECD8(-1, 1);
                D_00295E90.func_0011ED48(3);
                D_0028AD30.setColour(*reinterpret_cast<float*>(reinterpret_cast<char*>(rider) + 0x374), 1.0f, 1.0f,
                                     1.0f);
                D_00295E90.func_0011ED38(0);
                D_0028AD30.func_0019F6D8(0.0f, 0.0f, 640.0f, 480.0f);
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
    D_0028B140[0] = text(0x8);
    D_0028B140[1] = text(0x9);
    D_0028B140[2] = text(0xA);
    D_0028B140[3] = text(0xB);
    for (int i = 0; i < 4; i++) {
        MEM_fill(D_0028AF60[i].Unknown08, 0, 0x6E);
        D_0028AF60[i].Index = i;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7180__19cRaceResultsOverlayi);
#ifdef SKIP_ASM
// 98%: the store of 0x284 is scheduled two instructions apart
void cRaceResultsOverlay::func_001B7180(int arg)
{
    cResultsOverlay::func_001AB4F8();
    MEM_fill(reinterpret_cast<char*>(this) + 0x1D8, 0, 0xA0);
    FIELD(int, 0x2A0) = 0;
    int i;
    for (i = 0; i < 4; i++) {
        MEM_fill(D_0028AF60[i].Unknown08, 0, 0x6E);
        FIELD(int, 0x288 + i * 4) = -1;
        D_0028AF60[i].Unknown04 = 0;
    }
    Selected = 0;
    NumPrompts = 0;
    FIELD(int, 0x1C8) = 0;
    FIELD(int, 0x1C4) = D_0027A598.func_00152EC8();
    FIELD(int, 0x1D4) = 3;
    FIELD(float, 0x1CC) = 224.0f;
    FIELD(float, 0x1D0) = 320.0f;
    FIELD(int, 0x280) = 0;
    FIELD(int, 0x27C) = 0;
    FIELD(float, 0x284) = 320.0f;
    for (i = 0; i < 16; i++) {
        D_0028B1C0[i] = -1;
    }
    for (i = 0; i < 8; i++) {
        D_0028B1A0[i] = -1;
    }
    switch (D_0027A598.getRoster()->Mode) {
    case 2:
    case 4:
    case 8:
        func_001AEEE8();
        break;
    case 3:
    case 5:
        func_001AFC30();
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
    Unknown178 = 0;
    D_002C56E8->func_001F2190();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AEEE8__19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", func_001AF5F0__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// 63.4%: 32 bytes longer; the offered lines and the riders' loop take other registers (checked against the assembly)
// Sets the result screen up: the columns, the lines offered, the headings and each rider's cells.
void cRaceResultsOverlay::func_001AF5F0()
{
    func_001AB478(125.0f);
    D_0028B248[0] = 110.0f;
    D_0028B160[0] = 0;
    D_0028B160[3] = 2;
    D_0028B160[1] = 1;
    D_0028B160[2] = 1;
    D_0028B248[4] = 540.0f;
    D_0028B248[1] = 180.0f;
    D_0028B248[2] = 360.0f;
    D_0028B248[3] = 450.0f;
    addPrompt(2, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x72));
    addPrompt(1, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x71));
    addPrompt(3, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x73));
    func_0019A7F8(D_0028F670, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x10));
    unsigned short* heading = reinterpret_cast<unsigned short*>(D_0028F270);
    func_0019A7F8(heading, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x11));
    func_0019A7F8(heading + 0x40, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x12));
    func_0019A7F8(heading + 0x80, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x17));
    func_0019A7F8(heading + 0xC0, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x18));
    cResultsOverlay::Unknown08 = 4;
    int* roster = reinterpret_cast<int*>(reinterpret_cast<char*>(&D_0027A598) + 0x1278);
    cResultsOverlay::Unknown04 = *roster;
    for (int i = 0; i < *roster; i++) {
        int place = D_0027BC0C[i];
        const char* result = reinterpret_cast<const char*>(D_0027BC0C) + place * 0x74 + 0x30;
        func_0019A8F0(reinterpret_cast<unsigned short*>(D_0028B270) + i * 0x40, "%d", i + 1);
        func_0019A830(D_0028BA70 + i * 0x40, reinterpret_cast<char*>(roster) + place * 0x68 + 8);
        func_0019A8F0(D_0028C270 + i * 0x40, "%d", *reinterpret_cast<const int*>(result + 0x44));
        func_0019A8F0(D_0028CA70 + i * 0x40, "%d", *reinterpret_cast<const int*>(result + 0x48));
        signed char pad = reinterpret_cast<signed char*>(roster)[place * 0x68 + 0x58];
        D_0028B1C0[i] = pad != -1 ? 0 : -1;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AF8E8);
#ifdef SKIP_ASM
// 63.9%: 56 bytes shorter: retail works out each cell's address in another way (checked against the assembly)
// Writes a rider's statistics into two columns of the table, from the row given; gives the next free row. The first
// heading says whether the rider is among those of D_0027C330.
extern "C" int func_001AF8E8(cScreenOverlay* overlay, const int* record, int row)
{
    int first = row;
    int column = record[1];
    char* entry = reinterpret_cast<char*>(&D_0027A598) + record[0] * 0x74;
    const int* stats = reinterpret_cast<const int*>(entry + 0x16A4);
    bool found = false;
    for (int i = 0; D_0027C330[i].Index >= 0; i++) {
        if (D_0027C330[i].Index == record[0]) {
            found = true;
            break;
        }
    }
    char* table = reinterpret_cast<char*>(D_0028B270);
    char* labels = table + column * 0x800;
    if (!found) {
        func_0019A7F8(reinterpret_cast<unsigned short*>(labels + row * 0x80), func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x2C));
    } else {
        func_0019A7F8(reinterpret_cast<unsigned short*>(labels + row * 0x80), func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x69));
    }
    row++;
    func_0019A830(reinterpret_cast<unsigned short*>(labels + row * 0x80), D_002C50D0);
    row++;
    func_0019A7F8(reinterpret_cast<unsigned short*>(labels + row * 0x80), func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x2E));
    row++;
    char* values = table + (column + 2) * 0x800;
    func_0019A7F8(reinterpret_cast<unsigned short*>(labels + row * 0x80), func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x2F));
    row++;
    func_0019A7F8(reinterpret_cast<unsigned short*>(labels + row * 0x80), func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x30));
    row++;
    func_0019A7F8(reinterpret_cast<unsigned short*>(labels + row * 0x80), func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x31));
    row++;
    func_0019A7F8(reinterpret_cast<unsigned short*>(labels + row * 0x80), func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x2D));
    row = first;
    func_0019A8F0(reinterpret_cast<unsigned short*>(values + row * 0x80), "%d", stats[0x70 / 4]);
    row++;
    func_0019A830(reinterpret_cast<unsigned short*>(values + row * 0x80), D_002C50D0);
    row++;
    func_0019A8F0(reinterpret_cast<unsigned short*>(values + row * 0x80), "%d", stats[0] / 180);
    row++;
    func_0019A8F0(reinterpret_cast<unsigned short*>(values + row * 0x80), "%d", stats[1] / 360);
    row++;
    func_0019A8F0(reinterpret_cast<unsigned short*>(values + row * 0x80), "%d", stats[2]);
    row++;
    func_0019A8F0(reinterpret_cast<unsigned short*>(values + row * 0x80), "%d", stats[3]);
    row++;
    func_001A2650(static_cast<int>(*reinterpret_cast<const float*>(entry + 0x16A4 + 0x58) * 100.0f),
                  reinterpret_cast<unsigned short*>(values + row * 0x80));
    return row + 1;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AFC30__19cRaceResultsOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// 85.1%, see doc/problematic_functions.md
void cRaceResultsOverlay::func_001AFC30()
{
    tTrickyRoster* roster = D_0032B390.getRoster();
    cResultsOverlay::Unknown44 = 0;
    UnknownC8 = true;
    Unknown14 = 363.0f;
    Unknown18 = 320.0f;
    int i;
    for (i = 0; i < 16; i++) {
        D_00338510[i] = kResultsColourNone;
    }
    for (i = 0; i < 8; i++) {
        D_003384F0[i] = kResultsColourNone;
    }
    if (Unknown0C) {
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0x18D));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(1, appText(0x190));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(4, appText(0x193));
        cResultsOverlay::Unknown34++;
    } else if (roster->Unknown320 == 3) {
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0xDB5));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(2, appText(0x191));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(1, appText(0x190));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(4, appText(0x193));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(3, appText(0x18E));
        cResultsOverlay::Unknown34++;
    } else {
        if (D_0032B390.func_00164368(D_0032B390.func_00166580(0)) > 0) {
            cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0x18D));
            cResultsOverlay::Unknown34++;
        } else {
            cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0xDB5));
            cResultsOverlay::Unknown34++;
            cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(2, appText(0x191));
            cResultsOverlay::Unknown34++;
        }
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(1, appText(0x190));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(4, appText(0x193));
        cResultsOverlay::Unknown34++;
    }
    for (i = 0; i < roster->Count; i++) {
        const tAIUnknown3294& stats = D_0032B390.Unknown3264.Unknown30[roster->Entries[D_0032B390.func_00166598(i)].Index];
        gGenTrickName(D_003382D0[i].Unknown08, &stats.Unknown74);
    }
    cResultsOverlay::Unknown08 = roster->Count * 3;
    func_001BFB10(appText(0xE56));
    if (roster->Count == 1) {
        Unknown1C = func_0016BAA8(D_0032B390.Unknown3264.Unknown30[0].Unknown7C, roster->Unknown31C);
        if (roster->Unknown320 == 5) {
            func_001B0AA8();
        }
        func_001AB478(140.0f, 3.0f);
        func_001B6EE8(0, 191.0f);
    } else {
        int best = -1;
        func_001AB478(140.0f, 3.0f);
        func_001B6EE8(0, 20.0f);
        for (i = 0; i < roster->Count; i++) {
            const tAIUnknown3294& stats = D_0032B390.Unknown3264.Unknown30[roster->Entries[D_0032B390.func_00166598(i)].Index];
            if (stats.Unknown7C > best) {
                UnknownD0[0] = i;
                UnknownE8 = 1;
                best = stats.Unknown7C;
            } else if (stats.Unknown7C == best) {
                UnknownD0[UnknownE8] = i;
                UnknownE8++;
            }
        }
        if (UnknownE8 == roster->Count) {
            UnknownE8 = 0;
        } else {
            for (i = 0; i < UnknownE8; i++) {
                switch (UnknownD0[i]) {
                case 0:
                    D_003384F0[1] = kResultsColourYellow;
                    break;
                case 1:
                    D_003384F0[4] = kResultsColourYellow;
                    break;
                }
            }
        }
    }
    D_00338510[0] = kResultsColourYellow;
    D_003382D0[0].Unknown04 = 0;
    D_003382D0[1].Unknown04 = 3;
    cResultsOverlay::Unknown04 = func_001B0998(&D_003382D0[0]);
    if (D_0032B390.func_00164288() == 2) {
        func_001B0998(&D_003382D0[1]);
    }
    if (roster->Count == 1) {
        func_001B6EB8(0, 160.0f);
        func_001B6EB8(1, 90.0f);
        func_001B6EB8(2, 32.0f);
        func_001B6EB8(3, 160.0f);
        func_001B6EB8(4, 90.0f);
        func_001B6EB8(5, 32.0f);
        func_001B6EA0(0, kResultsAlignLeft);
        func_001B6EA0(1, kResultsAlignRight);
        func_001B6EA0(2, kResultsAlignRight);
        func_001B6EA0(3, kResultsAlignLeft);
        func_001B6EA0(4, kResultsAlignRight);
        func_001B6EA0(5, kResultsAlignRight);
    } else {
        func_001B6EB8(0, 140.0f);
        func_001B6EB8(1, 113.0f);
        func_001B6EB8(2, 32.0f);
        func_001B6EB8(3, 140.0f);
        func_001B6EB8(4, 113.0f);
        func_001B6EB8(5, 32.0f);
        func_001B6EA0(0, kResultsAlignLeft);
        func_001B6EA0(1, kResultsAlignRight);
        func_001B6EA0(2, kResultsAlignRight);
        func_001B6EA0(3, kResultsAlignLeft);
        func_001B6EA0(4, kResultsAlignRight);
        func_001B6EA0(5, kResultsAlignRight);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B0298);

INCLUDE_ASM("ui/overlayman", func_001B0688__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// 63.8%: 24 bytes longer; the column places are stored in another order (checked against the assembly)
// Sets the results up: the lines offered, the riders' columns and the table's places.
void cRaceResultsOverlay::func_001B0688()
{
    char* roster = reinterpret_cast<char*>(&D_0027A598) + 0x1278;
    int i;
    for (i = 0; i < cResultsOverlay::Unknown04; i++) {
        D_0028B1C0[i] = -1;
    }
    for (i = 0; i < 8; i++) {
        D_0028B1A0[i] = -1;
    }
    addPrompt(2, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x72));
    addPrompt(1, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x71));
    addPrompt(3, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x73));
    func_0019A7F8(D_0028F670, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0xD));
    func_001AB478(87.0f);
    if (*reinterpret_cast<int*>(roster) == 1) {
        D_0028B248[0] = 180.0f;
        cResultsOverlay::Unknown08 = 3;
        func_0019A830(reinterpret_cast<unsigned short*>(D_0028B270), roster + 8);
    } else {
        D_0028B248[0] = 40.0f;
        cResultsOverlay::Unknown08 = 7;
        func_0019A830(reinterpret_cast<unsigned short*>(D_0028B270), roster + 8);
        func_0019A830(reinterpret_cast<unsigned short*>(D_0028B270) + 0x1000, roster + 0x70);
    }
    D_0028AF60[0].Unknown04 = 1;
    D_0028AF60[1].Unknown04 = 5;
    cResultsOverlay::Unknown04 = 2;
    for (i = 0; i < *reinterpret_cast<int*>(roster); i++) {
        int rows = func_001B0298(this, &D_0028AF60[i], 2);
        if (cResultsOverlay::Unknown04 < rows) {
            cResultsOverlay::Unknown04 = rows;
        }
    }
    D_0028B1C0[0] = 0;
    func_001B6EA0(6, 2);
    func_001B6EA0(0, 0);
    func_001B6EB8(0, 0.0f);
    func_001B6EB8(1, 160.0f);
    func_001B6EB8(2, 90.0f);
    func_001B6EB8(3, 40.0f);
    func_001B6EB8(4, 0.0f);
    func_001B6EB8(5, 160.0f);
    func_001B6EB8(6, 90.0f);
    func_001B6EA0(1, 0);
    func_001B6EA0(2, 2);
    func_001B6EA0(3, 1);
    func_001B6EA0(4, 0);
    func_001B6EA0(5, 0);
    D_0028B180[1] = 1;
    D_0028B180[6] = 1;
    D_0028B180[2] = 1;
    D_0028B180[5] = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B09B8__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// 83%: the order of the stores around the two string lookups.
//    (checked against the assembly)
void cRaceResultsOverlay::func_001B09B8()
{
    cResultsOverlay::func_001AB478(125.0f);
    D_0028B248[0] = 110.0f;
    D_0028B248[1] = 400.0f;
    func_0019A7F8(D_0028F670, text(0xE));
    cResultsOverlay::Unknown04 = 0;
    NumPrompts = 0;
    cResultsOverlay::Unknown08 = 1;
    Prompts[0].Type = 2;
    Prompts[0].Text = text(0x72);
    NumPrompts++;
    int count = NumPrompts;
    const unsigned short* label = text(0x73);
    Prompts[count].Type = 3;
    Prompts[count].Text = label;
    NumPrompts++;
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
    ASSERT(func_0019A7C0(better) < 0x50);
    ASSERT(func_0019A7C0(worse) < 0x50);
    ASSERT(func_0019A7C0(first) < 0x50);
    ASSERT(func_0019A7C0(medal) < 0x50);
    int place = D_0027A598.func_00154948(D_0027A598.Roster.Track);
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

INCLUDE_ASM("ui/overlayman", func_001B7198__19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", func_001B0FD0__19cRaceResultsOverlayP13tResultsRideriffff);
#ifdef SKIP_ASM
// 99.2%: 4 bytes shorter
// Draws a rider's name under a heading, in a box: align 0 left, 1 centred on x, otherwise right.
void cRaceResultsOverlay::func_001B0FD0(tResultsRider* rider, int align, float x, float y, float width, float height)
{
    cUnknown19AA08 text;
    const unsigned short* title = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x32);
    cFont* font = D_002852F8.getGame()->MenuFont;
    text.func_0019AF18(font);
    text.func_0019AE30();
    text.func_0019B0B8(1.0f, 1.0f);
    float left;
    float titleX;
    switch (align) {
    default: {
        int titleWidth = font->textExtent(title, 0, 1.2f);
        left = x;
        text.Unknown1424 = 1;
        text.Unknown1420 = 0;
        titleX = x + width - titleWidth;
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
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 0.0f);
    font->func_001A1578(1.2f, titleX, y, title);
    text.func_0019AF40(left, top, width, height);
    text.func_0019B000(reinterpret_cast<const char*>(rider) + 8);
    text.func_0019B0E0();
    text.func_0019AA58();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7190__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// 89.1%: the same size; the float arguments of the two calls are loaded in another order
// Draws the race results: the card's dialogue, or the result screen with the riders' names and the event's title.
void cRaceResultsOverlay::func_001B7190()
{
    if (UnknownCC) {
        return;
    }
    if (Unknown178 == 2) {
        func_001D9DC8();
        return;
    }
    cResultsOverlay::func_001B7190();
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    cFont* font = D_002852F8.getGame()->MenuFont;
    char* members = reinterpret_cast<char*>(this);
    if (*reinterpret_cast<int*>(members + 0x280)) {
        if (D_0027B810[0] == 1) {
            func_001B0FD0(reinterpret_cast<tResultsRider*>(D_0028AF60), 1, 320.0f, 320.0f, 400.0f, 90.0f);
        } else {
            func_001B0FD0(reinterpret_cast<tResultsRider*>(D_0028AF60), 2, 135.0f, 355.0f, 160.0f, 90.0f);
            func_001B0FD0(reinterpret_cast<tResultsRider*>(D_0028AF60 + 1), 0, 325.0f, 355.0f, 160.0f, 90.0f);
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

INCLUDE_ASM("ui/overlayman", func_001B7188__19cRaceResultsOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cRaceResultsOverlay::func_001B4168()
{
    cResultsOverlay::func_001B4168();
    if (D_00337C58->Unknown730->Unknown1C->Unknown4F8) {
        cResultsOverlay::Unknown34 = 0;
    } else {
        cResultsOverlay::Unknown34 = Unknown10;
    }
    if (Unknown430 == 2) {
        update();
        if (isManagerDone()) {
            if (isManagerSaved()) {
                D_0032B390.func_00161A98();
                D_0032B390.func_00161840();
                D_0032B390.Unknown3260 = 2;
                D_00337C58->Unknown730->Unknown54 = 1;
            } else {
                Unknown430 = 0;
            }
            ManagerLoseState();
            return;
        }
    } else if (Unknown328[0] != 0) {
        int result = func_001AAD78(-1);
        if (result == 0 || (result == 3 && Unknown430 != 1)) {
            cResultsOverlay::Unknown38 = 0;
            return;
        }
        if (result == 2) {
            Unknown430 = 0;
            cResultsOverlay::Unknown38 = 0;
            return;
        }
        if (result == 1 && Unknown430 == 1) {
            Unknown430 = 2;
            Unknown434 = 0x1C4;
            ManagerGainState();
            writeSetSize(0x27D4);
            writeSetFileType(1);
            ManagerStart();
            return;
        }
        D_0032B390.func_00161A98();
        D_0032B390.func_00161840();
        D_0032B390.Unknown3260 = 2;
        D_00337C58->Unknown730->Unknown54 = 1;
    } else {
        int buttons = func_001A94B0(-1);
        if (buttons == 0 || cResultsOverlay::Unknown34 <= 0) {
            return;
        }
        if (buttons & 0x800) {
            func_001A94A0();
            switch (Entries[cResultsOverlay::Unknown38].Unknown00) {
            case 0:
                D_00337C58->Unknown730->Unknown38->func_001A32C8(1, -1);
                if (D_0032B390.Roster.Unknown320 == 1) {
                    D_0032B390.Unknown3818 = kGameMode1;
                    D_0032B390.Unknown381C = D_0032B390.func_00164288();
                    D_00337C58->Unknown730->Unknown38->func_001A3790()->func_001BDD88(true);
                    D_00337C58->Unknown730->Unknown38->func_001A32B0(0x10, -1);
                } else if (D_0032B390.Roster.Unknown320 == 5) {
                    if (D_0032B390.func_00164368(D_0032B390.func_00166580(0)) > 0) {
                        D_00337C58->Unknown730->Unknown38->func_001A7CE8()->func_001BDA30(false);
                        D_00337C58->Unknown730->Unknown38->func_001A3790()->func_001BDD88(false);
                        D_00337C58->Unknown730->Unknown38->func_001A32B0(0xF, -1);
                    } else {
                        D_00337C58->Unknown730->Unknown38->func_001A7CE8()->func_001BDA30(true);
                        D_00337C58->Unknown730->Unknown38->func_001A3790()->func_001BDD88(false);
                        D_00337C58->Unknown730->Unknown38->func_001A32B0(0x11, -1);
                    }
                } else if (D_0032B390.Roster.Unknown320 == 4) {
                    if (D_0032B390.func_001635B0() == 2) {
                        if (D_0032B390.func_00164368(D_0032B390.func_00166580(0)) > 0) {
                            D_00337C58->Unknown730->Unknown38->func_001A3790()->func_001BDD88(false);
                            D_00337C58->Unknown730->Unknown38->func_001A7CE8()->func_001BDA30(false);
                            D_00337C58->Unknown730->Unknown38->func_001A32B0(0xF, -1);
                        } else {
                            D_00337C58->Unknown730->Unknown38->func_001A7CE8()->func_001BDA30(true);
                            D_00337C58->Unknown730->Unknown38->func_001A3790()->func_001BDD88(false);
                            D_00337C58->Unknown730->Unknown38->func_001A32B0(0x11, -1);
                        }
                    } else {
                        D_00337C58->Unknown730->Unknown1C->func_00113BB0();
                    }
                } else {
                    D_00337C58->Unknown730->Unknown38->func_001A7CE8()->func_001BDA30(true);
                    D_00337C58->Unknown730->Unknown38->func_001A3790()->func_001BDD88(false);
                    D_00337C58->Unknown730->Unknown38->func_001A32B0(0x11, -1);
                }
                break;
            case 1:
                D_00337C58->Unknown730->Unknown1C->func_00113BE0();
                break;
            case 2:
                D_00337C58->Unknown730->Unknown1C->func_00113BC0();
                break;
            case 5:
                D_00337C58->Unknown730->Unknown1C->func_00113BD0();
                break;
            case 3:
                if (D_0032B390.func_00161928()) {
                    Unknown430 = 1;
                    cSaveOverlay::func_001A9E20(appText(0x1BC), 0, appText(0x1D6), appText(0x188), appText(0x154));
                } else {
                    Unknown430 = 0;
                    cSaveOverlay::func_001A9E20(appText(0x146), 0, appText(0x1D6), 0, appText(0x188));
                }
                break;
            case 4:
                D_00337C58->Unknown730->Unknown38->func_001A32C8(1, -1);
                D_00337C58->Unknown730->Unknown38->func_001A32B0(0xB, -1);
                break;
            }
        } else if (buttons & 0x20001) {
            func_001A9490();
            cResultsOverlay::Unknown38--;
            if (cResultsOverlay::Unknown38 < 0) {
                cResultsOverlay::Unknown38 = cResultsOverlay::Unknown34 - 1;
            }
        } else if (buttons & 0x40002) {
            func_001A9490();
            cResultsOverlay::Unknown38 = (cResultsOverlay::Unknown38 + 1) % cResultsOverlay::Unknown34;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7180__20cViewHiScoresOverlayi);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cViewHiScoresOverlay::func_001B7188(int arg)
{
    cBackdropOverlay::func_001B7188(arg);
    func_001AB4F8();
    cResultsOverlay::Unknown38 = 0;
    cResultsOverlay::Unknown34 = 0;
    func_001AB478(static_cast<tOverlayPicture*>(func_001C0020(0x37))->Unknown08 + 10.0f + 7.0f + 23.0f + 39.0f, 3.0f);
    D_00338598[0] = 131.0f;
    D_00338598[1] = 214.0f;
    D_00338598[2] = 342.0f;
    D_00338598[3] = 415.0f;
    D_00338598[4] = 505.0f;
    D_003384D0[0] = kResultsAlignLeft;
    D_003384D0[1] = kResultsAlignLeft;
    D_003384D0[2] = kResultsAlignLeft;
    D_003384D0[3] = kResultsAlignRight;
    for (int i = 0; i < 16; i++) {
        D_00338510[i] = kResultsColourNone;
    }
    for (int i = 0; i < 8; i++) {
        D_003384F0[i] = kResultsColourNone;
    }
    tTrickyRoster* roster = D_0032B390.getRoster();
    if (roster->Unknown320 != 7) {
        func_001BFAB0(0, appText(0xE5F));
        func_001BFAB0(1, appText(0xE5D));
        func_001BFAB0(2, appText(0x1CD));
        func_001BFAB0(3, appText(0xE61));
    }
    int mode = roster->Unknown320;
    cResultsOverlay::Unknown08 = 4;
    tAIUnknownCoursePart* part = 0;
    switch (mode) {
    case 3:
    case 5:
        part = D_0032B390.func_00163468(1, D_0032B390.Roster.Unknown31C);
        func_0017CE38(D_0033C9C0, D_003384C0[1], part->Count);
        break;
    case 2:
    case 4:
    case 9:
        part = D_0032B390.func_00163468(0, D_0032B390.Roster.Unknown31C);
        func_0017CE38(D_0033C9C0, D_003384C0[0], part->Count);
        break;
    }
    cResultsOverlay::Unknown04 = part->Count;
    if (part->Unknown6C) {
        func_001BFAB0(3, appText(0xE61));
    } else {
        func_001BFAB0(3, appText(0xE5E));
    }
    for (int i = 0; i < 8; i++) {
        D_003384F0[i] = kResultsColourNone;
    }
    for (int i = 0; i < part->Count; i++) {
        tAIUnknownCourseEntry* entry = &part->Entries[i];
        D_00338510[i] = kResultsColourNone;
        func_001BFA08(0, i, i + 1);
        func_001BFA50(1, i, entry->Unknown00);
        func_001BFA50(2, i, (D_00331EA8 + entry->Unknown0C)->Unknown04);
        if (part->Unknown6C) {
            func_001A2650(entry->Unknown10, func_001BFA70(3, i));
        } else {
            func_001BFA08(3, i, entry->Unknown10);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7198__20cViewHiScoresOverlay);
#ifdef SKIP_ASM
void cViewHiScoresOverlay::func_001B7198()
{
    func_001AB548();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7188__20cViewHiScoresOverlay);
#ifdef SKIP_ASM
void cViewHiScoresOverlay::func_001B7188()
{
    cResultsOverlay::func_001B7188();
    int pressed = func_001A94B0(-1);
    if (pressed) {
        if (pressed & 0x800) {
            func_001A94A8();
            if (Prompts[Selected].Type == 0) {
                D_002852F8.getGame()->Unknown38->func_001A32C8(0xB, -1);
                D_002852F8.getGame()->Unknown38->func_001A32B0(1, -1);
            }
        } else if (pressed & 0x20001) {
            func_001A9498();
            if (--Selected < 0) {
                Selected = NumPrompts - 1;
            }
        } else if (pressed & 0x40002) {
            func_001A9498();
            Selected = (Selected + 1) % NumPrompts;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __16cNextRaceOverlayi);
#ifdef SKIP_ASM
cNextRaceOverlay::cNextRaceOverlay()
{
    D_0028AF20[0] = text(0x1B);
    D_0028AF20[1] = text(0x1C);
    D_0028AF20[2] = text(0x1D);
    D_0028AF20[3] = text(0x1E);
    Unknown1CC = 0;
    for (int i = 0; i < 3; i++) {
        func_0019A830(reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 0x10C) + i * 0x20,
                      "No points");
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7180__16cNextRaceOverlayi);
#ifdef SKIP_ASM
// 88%: the order of the first stores and when the text table is loaded.
void cNextRaceOverlay::func_001B7180(int arg)
{
    func_001AB4F8();
    func_001AB478(155.0f);
    D_0028B248[0] = 110.0f;
    D_0028B248[1] = 290.0f;
    D_0028B160[0] = 0;
    Selected = 0;
    NumPrompts = 0;
    cResultsOverlay::Unknown08 = 1;
    Prompts[0].Text = text(0x70);
    Prompts[0].Type = 0;
    for (int i = 0; i < 16; i++) {
        D_0028B1C0[i] = -1;
    }
    for (int j = 0; j < 8; j++) {
        D_0028B1A0[j] = -1;
    }
    Unknown1CC = 0;
    switch (D_0027A598.getMode()) {
    case 2:
    case 4:
    case 8:
        func_001B1F60();
        break;
    case 3:
    case 5:
        func_001B2100();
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
    char* all = reinterpret_cast<char*>(&D_0027A598);
    tNextRaceSettings& settings = nextRaceSettings(all);
    *reinterpret_cast<float*>(Unknown44 + 0xC0) = 320.0f;
    *reinterpret_cast<unsigned short*>(Unknown44) = 0;
    if (settings.Mode == 2 || settings.Mode == 8) {
        func_0019A7F8(D_0028F670, text(0x4E));
        *reinterpret_cast<const unsigned short**>(Unknown44 + 0xC4) = text(0x52);
    } else {
        int event = func_00154078(reinterpret_cast<tAIUnknownTable*>(all));
        func_0019A7F8(D_0028F670, D_0028AF20[event]);
        *reinterpret_cast<const unsigned short**>(Unknown44 + 0xC4) = text(D_002B6440[event]);
    }
    func_0019A7F8(reinterpret_cast<unsigned short*>(D_0028F270), text(0x51));
    cResultsOverlay::Unknown04 = settings.Count;
    for (int i = 0; i < settings.Count; i++) {
        func_0019A830(reinterpret_cast<unsigned short*>(D_0028B270 + i * 0x20), settings.Riders[i].Name);
        D_0028B1C0[i] = settings.Riders[i].Unknown50 == -1 ? -1 : 0;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B2100__16cNextRaceOverlay);
#ifdef SKIP_ASM
// 78.2%: 4 bytes shorter; retail keeps the settings' addresses in saved registers (checked against the assembly)
// Sets the screen up: the heading, the event's description and its three goals.
void cNextRaceOverlay::func_001B2100()
{
    D_0028B248[0] = 110.0f;
    D_0028B248[1] = 410.0f;
    Unknown08 = 1;
    Unknown04 = 0;
    char* settings = reinterpret_cast<char*>(&D_0027A598);
    char* roster = settings + 0x1278;
    char* members = reinterpret_cast<char*>(this);
    const char* row = reinterpret_cast<const char*>(
        D_0027A598.func_00153F58(1, *reinterpret_cast<int*>(roster + 0x274)));
    unsigned short* heading = reinterpret_cast<unsigned short*>(members + 0x44);
    func_0019A8A8(heading, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x4F), *reinterpret_cast<const int*>(row + 0x14));
    int width = D_002852F8.getGame()->MenuFont->textExtent(heading, 0, 1.1f);
    *reinterpret_cast<float*>(members + 0x1D0) = 100.0f;
    Unknown1CC = 1;
    *reinterpret_cast<float*>(members + 0x104) = 320.0f - width * 0.5f;
    const unsigned short* description;
    if (*reinterpret_cast<int*>(roster + 0x278) == 3) {
        func_0019A7F8(D_0028F670, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x5C));
        if (*reinterpret_cast<int*>(settings + 0x1278) == 1) {
            description = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x54);
        } else {
            description = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x53);
            *reinterpret_cast<float*>(members + 0x1D0) = 190.0f;
            Unknown1CC = 0;
        }
    } else {
        func_0019A7F8(D_0028F670, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x5B));
        description = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x58);
    }
    *reinterpret_cast<const unsigned short**>(members + 0x108) = description;
    const unsigned short* format = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x59);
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
        func_0019A8A8(out, format, goals[i]);
        out += 0x20;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7198__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::func_001B7198()
{
    func_001AB548();
    int mode = D_0027B810[0x9E];
    if (mode == 5 || mode == 3) {
        D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 35.0f / 255.0f);
        func_001A90B8(this, 0x26, 0, *reinterpret_cast<float*>(Unknown44 + 0x18C), 160.0f, 0.7f, 0.7f);
        D_0028AD30.setColour(1.0f, 1.0f, 120.0f / 255.0f, 10.0f / 255.0f);
        func_001A90B8(this, 0x26, 0, *reinterpret_cast<float*>(Unknown44 + 0x18C), 230.0f, 0.7f, 0.7f);
        D_0028AD30.setColour(1.0f, 1.0f, 0.0f, 0.0f);
        func_001A90B8(this, 0x26, 0, *reinterpret_cast<float*>(Unknown44 + 0x18C), 300.0f, 0.7f, 0.7f);
    }
    if (Unknown1CC) {
        float y = 205.0f;
        D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        for (int i = 0; i < 3; i++) {
            func_001A90B8(this, D_002B6450[i], 0, 410.0f, y, 0.6f, 0.6f);
            y += 40.0f;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7190__16cNextRaceOverlay);
#ifdef SKIP_ASM
// Draws the next race screen: the rider's name, the event's description, the goals by the mode and the riders.
void cNextRaceOverlay::func_001B7190()
{
    cResultsOverlay::func_001B7190();
    cFont* font = D_002852F8.getGame()->MenuFont;
    char* members = reinterpret_cast<char*>(this);
    if (*reinterpret_cast<unsigned short*>(members + 0x44)) {
        D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        font->func_001A1578(1.1f, *reinterpret_cast<float*>(members + 0x104), 125.0f,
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
        const unsigned short* first = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x47);
        const unsigned short* second = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x48);
        const unsigned short* third = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x49);
        D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        float x = *reinterpret_cast<float*>(members + 0x1D0) + 60.0f;
        font->func_001A1368(x, 182.0f, first);
        font->func_001A1368(x, 252.0f, second);
        font->func_001A1368(x, 322.0f, third);
    }
    if (Unknown1CC) {
        D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        float y = 210.0f;
        for (int i = 0; i < 3; i++) {
            font->func_001A1368(445.0f, y, reinterpret_cast<unsigned short*>(members + 0x10C) + i * 0x20);
            y += 40.0f;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7188__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::func_001B7188()
{
    cResultsOverlay::func_001B7188();
    if (reinterpret_cast<tOverlayWorldView*>(D_002852F8.getGame()->Unknown1C)->Unknown438 == 0) {
        NumPrompts = 1;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __16cUnlockedOverlayi);
#ifdef SKIP_ASM
cUnlockedOverlay::cUnlockedOverlay()
{
    D_0028AEF0[0] = text(0x5E);
    D_0028AEF0[1] = text(0x5D);
    D_0028AEF0[2] = text(0x5F);
    D_0028AEF0[3] = text(0x62);
    D_0028AEF0[4] = text(0x61);
    D_0028AEF0[5] = text(0x60);
    D_0028AEF0[10] = text(0x3C0);
    D_0028AEF0[6] = text(0x1F);
    D_0028AEF0[7] = text(0x1F);
    D_0028AEF0[8] = text(0x1F);
    D_0028AEF0[9] = text(0x6A);
    D_0028AEC0[0] = text(0x64);
    D_0028AEC0[1] = text(0x63);
    D_0028AEC0[2] = text(0x65);
    D_0028AEC0[3] = text(0x68);
    D_0028AEC0[4] = text(0x67);
    D_0028AEC0[5] = text(0x66);
    D_0028AEC0[10] = text(0x3C1);
    D_0028AEC0[6] = text(0x20);
    D_0028AEC0[7] = text(0x20);
    D_0028AEC0[8] = text(0x20);
    D_0028AEC0[9] = text(0x6A);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7180__16cUnlockedOverlayi);

INCLUDE_ASM("ui/overlayman", func_001B7198__16cUnlockedOverlay);
#ifdef SKIP_ASM
void cUnlockedOverlay::func_001B7198()
{
    func_001AB548();
    if (*reinterpret_cast<int*>(Unknown44 + 4)) {
        float y = D_002852F8.getGame()->TitleFont->MaxCharHeight + 85.0f + 3.0f + 6.0f;
        D_00295E90.func_0011ED18(5);
        D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        D_00295E90.func_0011ECD8(-1, 1);
        D_00295E90.func_0011ED48(3);
        D_0028AD30.func_0019F6D8(308.5f, y, 3.0f, 480.0f - y);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7190__16cUnlockedOverlay);

INCLUDE_ASM("ui/overlayman", func_001B7188__16cUnlockedOverlay);
#ifdef SKIP_ASM
void cUnlockedOverlay::func_001B7188()
{
    cResultsOverlay::func_001B7188();
    if (reinterpret_cast<tOverlayWorldView*>(D_002852F8.getGame()->Unknown1C)->Unknown438 == 0) {
        NumPrompts = 1;
    }
    int pressed = func_001A94B0(-1);
    if (pressed) {
        if (pressed & 0x800) {
            func_001A94A8();
            if (Prompts[Selected].Type == 0) {
                D_002852F8.getGame()->Unknown38->func_001A32C8(0xD, -1);
                D_002852F8.getGame()->Unknown38->func_001A32B0(1, -1);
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
    MEM_fill(D_0028AF30, 0, 0x2A);
    func_0025C0C8(D_0028AF30, letters, 0x2A);
    D_002C5208[0] = text(0x4A);
    D_002C5208[1] = text(0x4B);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7180__21cHiScoreRecordOverlayi);
#ifdef SKIP_ASM
// 77.4%: the same size; retail calls func_001B4580 where this tail-jumps, the column places are stored in another
// order and the registers differ (checked against the assembly)
// Sets the screen up: the columns, the colours of the cells, the title by the event and the three headings.
void cHiScoreRecordOverlay::func_001B7180(int arg)
{
    func_001AB4F8();
    func_001AB478(125.0f);
    func_001B6EA0(4, 2);
    D_0028B248[0] = 110.0f;
    func_001B6EA0(0, 0);
    D_0028B248[4] = 545.0f;
    D_0028B248[1] = 140.0f;
    D_0028B248[2] = 335.0f;
    D_0028B248[3] = 455.0f;
    func_001B6EA0(3, 1);
    Unknown08 = 4;
    func_001B6EA0(1, 0);
    func_001B6EA0(2, 1);
    Selected = 0;
    NumPrompts = 0;
    *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x108) = 0;
    for (int i = 0; i < 16; i++) {
        D_0028B1C0[i] = -1;
    }
    for (int j = 0; j < 8; j++) {
        D_0028B1A0[j] = -1;
    }
    MEM_fill(reinterpret_cast<char*>(this) + 0x54, 0, 0xB);
    switch (*reinterpret_cast<int*>(reinterpret_cast<char*>(&D_0027A598) + 0x14F0)) {
    case 3:
    case 5:
        func_0019A8A8(D_0028F670, D_002C5210[1], 5);
        break;
    case 2:
    case 4:
    case 8:
        func_0019A8A8(D_0028F670, D_002C5210[0], 5);
        break;
    }
    unsigned short* heading = reinterpret_cast<unsigned short*>(D_0028F270);
    func_0019A830(heading, D_002C50D0);
    func_0019A7F8(heading + 0x40, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x12));
    func_0019A7F8(heading + 0x80, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x44));
    func_0019A7F8(heading + 0xC0, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x15));
    *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x100) = 0;
    Unknown04 = 5;
    *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x104) = -1;
    func_001B4580();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7198__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
// 96.7%: 8 bytes shorter (checked against the assembly)
// Draws the record screen: the table, the box under it with the buttons or the name being typed, and the cursor on
// the letter chosen.
int func_0025BCF8(const char* text);
void cHiScoreRecordOverlay::func_001B7198()
{
    func_001AB548();
    D_00295E90.func_0011ED48(3);
    func_001AA360(this, 110.0f, 300.0f, 430.0f, 100.0f);
    D_00295E90.func_0011ED18(7);
    if (*reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->Unknown1C) + 0x438) == 0) {
        func_001A90B8(this, 0x58, 0, 540.0f, 430.0f, 1.0f, 1.0f);
        func_001A90B8(this, 0x57, 0, 540.0f, 450.0f, 1.0f, 1.0f);
    }
    if (Unknown3C) {
        char* members = reinterpret_cast<char*>(this);
        cFont* font = D_002852F8.getGame()->TitleFont;
        char letter[2];
        letter[0] = D_0028AF30[*reinterpret_cast<int*>(members + 0x48) * 14 + *reinterpret_cast<int*>(members + 0x4C)];
        letter[1] = 0;
        font->textExtent(letter, 0, 1.0f);
        float x = *reinterpret_cast<int*>(members + 0x4C) * 35.0f + 99.0f;
        float y = *reinterpret_cast<int*>(members + 0x48) * 20.0f + 329.0f;
        D_0028AD30.setColour(1.0f, 0.7f, 0.3f, 0.3f);
        func_001A90B8(this, 0x6C, 0x20, x, y, 1.25f, 1.25f);
        char* name = members + 0x54;
        int length = func_0025BCF8(name);
        name[length] = '.';
        name[length + 1] = 0;
        int width = font->textExtent(name, 0, 1.0f);
        name[length] = 0;
        D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        func_001A90B8(this, 0x5C, 1, D_0028B248[1] + width, *reinterpret_cast<float*>(members + 0x44), 1.0f, 0.8f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7190__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
// 91.1%: the two loops over the letters take other registers (checked against the assembly)
// Draws the letters to choose from, the two buttons' names, the name typed so far under the table and the title.
void cHiScoreRecordOverlay::func_001B7190()
{
    cResultsOverlay::func_001B7190();
    cFont* font = D_002852F8.getGame()->TitleFont;
    cFont* menuFont = D_002852F8.getGame()->MenuFont;
    char letter[2];
    memset(letter, 0, 2);
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    char* members = reinterpret_cast<char*>(this);
    const unsigned short* title = reinterpret_cast<unsigned short*>(members + 0x60);
    float y = 328.0f;
    for (int row = 0; row < 3; row++) {
        float x = 97.0f;
        for (int column = 0; column < 14; column++) {
            letter[0] = D_0028AF30[row * 14 + column];
            if (!letter[0]) {
                break;
            }
            if (letter[0] == 'e') {
                char mark[] = "END";
                tRect rect;
                font->textExtent("END", &rect, 1.0f);
                font->func_001A1260(x - static_cast<int>(rect.W) / 2, y - 7.0f, "END");
            } else {
                font->func_001A2390(letter, x, y, 1.0f);
            }
            x += 35.0f;
        }
        y += 20.0f;
    }
    if (*reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->Unknown1C) + 0x438) == 0) {
        float buttonY = 432.0f;
        for (int i = 0; i < 2; i++) {
            menuFont->func_001A1368(570.0f, buttonY, D_002C5208[i]);
            buttonY += 20.0f;
        }
    }
    if (members[0x54]) {
        D_0028AD30.setColour(1.0f, 1.0f, 0.8235294f, 0);
        font->func_001A1260(D_0028B248[1], *reinterpret_cast<float*>(members + 0x44), members + 0x54);
    }
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    int width = menuFont->textExtent(title, 0, 1.0f);
    menuFont->func_001A1368(320.0f - width / 2, 265.0f, title);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7188__21cHiScoreRecordOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cHiScoreRecordOverlay::func_001B4168()
{
    cResultsOverlay::func_001B4168();
    int buttons = func_001A94B0(D_00337C58->Unknown730->Unknown38->Unknown0C);
    if (buttons == 0) {
        return;
    }
    if (buttons & 0x20001) {
        func_001A9490();
        Unknown058--;
        if (Unknown058 < 0) {
            Unknown058 = 2;
        }
        while (D_003382A0[Unknown058][Unknown05C] == 0) {
            Unknown058--;
        }
    }
    if (buttons & 0x40002) {
        func_001A9490();
        Unknown058 = (Unknown058 + 1) % 3;
        while (D_003382A0[Unknown058][Unknown05C] == 0) {
            Unknown058 = (Unknown058 + 1) % 3;
        }
    }
    if (buttons & 0x100008) {
        func_001A9490();
        Unknown05C--;
        if (Unknown05C < 0) {
            Unknown05C = 13;
        }
        while (D_003382A0[Unknown058][Unknown05C] == 0) {
            Unknown05C--;
        }
    }
    if (buttons & 0x80004) {
        func_001A9490();
        Unknown05C = (Unknown05C + 1) % 14;
        while (D_003382A0[Unknown058][Unknown05C] == 0) {
            Unknown05C = (Unknown05C + 1) % 14;
        }
    }
    if (buttons & 0x800) {
        char character = D_003382A0[Unknown058][Unknown05C];
        func_001A94A0();
        if (character == 0x64) {
            func_001A9498();
            if (Unknown114) {
                Unknown114 = false;
            }
            if (Unknown060 > 0) {
                Unknown060--;
                Unknown064[Unknown060] = 0;
            }
        } else if (character == 0x65) {
            Unknown114 = true;
            if (func_001B4580() == 0) {
                int unlocked = 0;
                int count = D_003353F8;
                const tAIUnknown335400* entries = D_00335400;
                for (int i = 0; i < count; i++) {
                    if (entries[i].Unknown04 != 7) {
                        unlocked++;
                    }
                }
                D_00337C58->Unknown730->Unknown38->func_001A32C8(2, -1);
                if (unlocked != 0) {
                    D_00337C58->Unknown730->Unknown38->func_001A32B0(0xD, -1);
                } else {
                    D_00337C58->Unknown730->Unknown38->func_001A32B0(1, -1);
                }
            }
        } else {
            if (Unknown114) {
                Unknown114 = false;
                MEM_fill(Unknown064, 0, 0xB);
                Unknown060 = 0;
            }
            if (Unknown060 < 9) {
                Unknown064[Unknown060] = character;
                Unknown060++;
            } else {
                Unknown064[Unknown060 - 1] = character;
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B4580__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
// 78.8%: 12 bytes shorter; the loop's addresses are kept in other registers (checked against the assembly)
// Shows the next table with a record to name: stores the name typed for the one before, then fills the five rows.
// Gives 0 when there are no more.
extern "C" char* libc__strcpy_newlib_(char* dest, const char* source);
int cHiScoreRecordOverlay::func_001B4580()
{
    char* members = reinterpret_cast<char*>(this);
    int table = *reinterpret_cast<int*>(members + 0x100);
    tNewRecord* entry = &D_0027C330[table];
    tHiScore* records = entry->Records;
    if (table > 0) {
        char* name = members + 0x54;
        const char* stored = D_0027A598.func_001553A8(*reinterpret_cast<int*>(members + 0x104), name);
        libc__strcpy_newlib_(name, stored);
        libc__strcpy_newlib_(D_0027C330[*reinterpret_cast<int*>(members + 0x100) - 1].New->Name, stored);
    }
    if (entry->Index < 0) {
        return 0;
    }
    MEM_fill(D_0028B270, 0, 0x4000);
    MEM_fill(D_0028B180, 0, 0x20);
    int changed = *reinterpret_cast<int*>(members + 0x104) != entry->Index;
    if (changed) {
        *reinterpret_cast<int*>(members + 0x108) = 1;
    }
    *reinterpret_cast<int*>(members + 0x104) = entry->Index;
    char* typed = members + 0x54;
    for (int i = 0; i < 5; i++) {
        tHiScore* record = &records[i];
        func_0019A8F0(reinterpret_cast<unsigned short*>(D_0028B270) + i * 0x40, "%d", i + 1);
        if (record == entry->New) {
            D_0028B1C0[i] = 0;
            *reinterpret_cast<float*>(members + 0x44) = D_0028B200[i];
            if (changed) {
                libc__strcpy_newlib_(typed, record->Name);
                const unsigned short* title = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x4D);
                unsigned int length = func_0019A7C0(title) + func_0025BCF8(typed) + 1;
                ASSERT(length < 0x50);
                func_0019A8A8(reinterpret_cast<unsigned short*>(members + 0x60), title, typed);
            }
        } else {
            D_0028B1C0[i] = -1;
            func_0019A830(D_0028BA70 + i * 0x40, record->Name);
        }
        func_0019A830(D_0028C270 + i * 0x40,
                      *reinterpret_cast<const char**>(D_0027C380 + record->Character * 0x3C + 4));
        if (reinterpret_cast<tHiScoreView*>(entry->Records)->IsTime) {
            func_001A2650(record->Score, D_0028CA70 + i * 0x40);
        } else {
            func_0019A8F0(D_0028CA70 + i * 0x40, "%d", record->Score);
        }
    }
    if (reinterpret_cast<tHiScoreView*>(entry->Records)->IsTime) {
        func_0019A7F8(D_0028F3F0, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x14));
    } else {
        func_0019A7F8(D_0028F3F0, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x15));
    }
    *reinterpret_cast<int*>(members + 0x48) = 2;
    int length = func_0025BCF8(typed);
    *reinterpret_cast<int*>(members + 0x4C) = 0xD;
    *reinterpret_cast<int*>(members + 0x50) = length;
    (*reinterpret_cast<int*>(members + 0x100))++;
    return 1;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7198__14cLessonOverlay);
#ifdef SKIP_ASM
void cLessonOverlay::func_001B7198()
{
    D_002852F8.getGame()->LessonMan->func_001304E8(this);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7198__24cLessonControllerOverlay);
#ifdef SKIP_ASM
void cLessonControllerOverlay::func_001B7198()
{
    func_00130688(D_002852F8.getGame()->LessonMan, this);
}
#endif

INCLUDE_ASM("ui/overlayman", __12cSaveOverlayi);
#ifdef SKIP_ASM
cSaveOverlay::cSaveOverlay()
{
    Unknown17C = 0xB8;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B49D0__12cSaveOverlayRC5tARGBffff);
#ifdef SKIP_ASM
void cSaveOverlay::func_001B49D0(const tARGB& colour, float x, float y, float w, float h)
{
    D_00295E90.func_0011ED48(0);
    D_00295E90.func_0011ECD8(-1, 1);
    D_0028AD30.func_00176E38(colour);
    D_0028AD30.func_0019F6D8(x, y, w, h);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B4A78);
#ifdef SKIP_ASM
// 80.6%: 24 bytes shorter; retail loads the constants in another order (checked against the assembly; the
// checker's constant message is from the order of the literals)
// Draws the box shown while the memory card is written: the message, a bar of fifteen divisions filled to the
// progress, and whatever the dialogue draws over it.
extern "C" void func_001B4A78(cSaveOverlay* overlay)
{
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ECD8(-1, 1);
    D_00295E90.func_0011ED18(0x10);
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    overlay->func_001A9AE0(96.0f, 120.0f, 448.0f, 120.0f);
    tOverlayPicture* picture = func_001A8DF8(&static_cast<cBackdropOverlay&>(*overlay), 0x54);
    float height = picture->Unknown0C * 0.8f;
    D_00295E90.func_0011ED18(0x11);
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    overlay->func_001A9CA0(1, 136.0f, 180.0f, 348.0f, height);
    cFont* font = D_002852F8.getGame()->MenuFont;
    unsigned short text[256];
    func_0019A8A8(text, func_0019A998(0x75), reinterpret_cast<char*>(overlay) + 0xE8);
    float bottom = height + 180.0f;
    float half = 0.5f;
    float step = 23.2f;
    float width = font->textExtent(text, 0, 1.0f);
    float x = 159.2f;
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    font->func_001A1368(320.0f - width * 0.5f, 147.0f, text);
    D_00295E90.func_0011ECD8(-1, 1);
    D_0028AD30.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 14; i++) {
        D_0028AD30.func_0019FE18(x, 180.0f + half, x, bottom - 1.0f);
        x += step;
    }
    float progress = overlay->Unknown38;
    if (0.0f < progress) {
        D_0028AD30.setColour(0.8f, 0.0f, 0.9f, 0.0f);
        overlay->func_001A9CA0(1, 136.0f - 1.0f, 180.0f, step * 14.0f * progress + step, height);
    }
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    overlay->func_001A9CA0(2, 136.0f, 180.0f - 0.5f, 348.0f, height);
    overlay->func_001DC450();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B4D90__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::func_001B4D90()
{
    D_00295E90.func_0011ED18(0x13);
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

INCLUDE_ASM("ui/overlayman", func_001B4E90);

INCLUDE_ASM("ui/overlayman", func_001B5750__12cSaveOverlayPCUsT1T1i);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// 98.9%, see doc/problematic_functions.md
void cSaveOverlay::func_001B5750(const unsigned short* title, const unsigned short* yes, const unsigned short* no, int flag)
{
    func_001A9BB8(300.0f, 0x10);
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9458(0x12);
    cFont* font = D_00337C58->Unknown60;
    cUnknown195FF0 text;
    text.func_00196028(font);
    float textWidth = font->textExtent(title, 0, 1.0f);
    if (textWidth < 200.0f) {
        textWidth = 200.0f;
    } else if (textWidth > 384.0f) {
        if (textWidth > 512.0f) {
            textWidth = 384.0f;
        } else {
            textWidth = 320.0f;
        }
    }
    float width = 640.0f; // the text's width isn't used
    float centre = 320.0f;
    text.func_00196070(0.0f, 204.0f, width, 120.0f);
    if (title) {
        text.func_00196088(title);
        text.func_001961E8(text.Unknown14 + 4.0f);
    }
    text.setAlign(1);
    text.func_001964A0();
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    graphics->func_001E9458(0x13);
    graphics->func_001E9418(2);
    text.func_001957D8(-1, 0);
    int yesPicture;
    int noPicture;
    if (flag) {
        yesPicture = 0x74;
        noPicture = 0x73;
    } else {
        yesPicture = 0x73;
        noPicture = 0x74;
    }
    float y = 295.0f;
    float itemX;
    if (yes && no) {
        float noWidth = font->textExtent(no, 0, 1.0f);
        float right = width * 0.13f;
        float left = width * 0.27f;
        float x = centre - (centre + right + 24.0f + noWidth - (centre - left)) * 0.5f - (centre - left) + centre;
        itemX = x - left;
        func_001C0068(yesPicture, itemX, y, 0, 1.0f, 1.0f);
        D_00337FE8.Colour.A = 1.0f;
        D_00337FE8.Colour.R = 1.0f;
        D_00337FE8.Colour.G = 1.0f;
        D_00337FE8.Colour.B = 1.0f;
        font->func_0019D568(1.0f, itemX + 24.0f, 296.0f, yes);
        itemX = x + right;
        func_001C0068(noPicture, itemX, y, 0, 1.0f, 1.0f);
        D_00337FE8.Colour.A = 1.0f;
        D_00337FE8.Colour.R = 1.0f;
        D_00337FE8.Colour.G = 1.0f;
        D_00337FE8.Colour.B = 1.0f;
        font->func_0019D568(1.0f, itemX + 24.0f, 296.0f, no);
    } else if (yes || no) {
        const unsigned short* prompt = no;
        if (yes) {
            prompt = yes;
        }
        itemX = centre - (font->textExtent(prompt, 0, 1.0f) + 24.0f) * 0.5f;
        func_001C0068(yesPicture, itemX, y, 0, 1.0f, 1.0f);
        D_00337FE8.Colour.A = 1.0f;
        D_00337FE8.Colour.R = 1.0f;
        D_00337FE8.Colour.G = 1.0f;
        D_00337FE8.Colour.B = 1.0f;
        font->func_0019D568(1.0f, itemX + 24.0f, y + 1.0f, prompt);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B5BD8__12cSaveOverlayPCUs);
#ifdef SKIP_ASM
// 91.3%: 4 bytes longer; float registers differ
// Draws a message in a box in the middle of the screen.
void cSaveOverlay::func_001B5BD8(const unsigned short* message)
{
    D_00295E90.func_0011ED18(0x12);
    cFont* font = D_002852F8.getGame()->MenuFont;
    float width = 0.0f;
    if (message) {
        width += font->textExtent(message, 0, 1.0f);
    }
    if (width < 200.0f) {
        width = 200.0f;
    } else if (384.0f < width) {
        width = 512.0f < width ? 384.0f : 320.0f;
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
    D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    func_001A9AE0(left - 30.0f, top - lineHeight * 1.5f, boxWidth + 60.0f, (lines + 3.0f) * lineHeight);
    text.func_0019AA58();
}
#endif

INCLUDE_ASM("ui/overlayman", _GLOBAL_$I$_$_14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B5EC8__14cUnknown337FE8RC5tARGB);
#ifdef SKIP_ASM
void cUnknown337FE8::func_001B5EC8(const tARGB& colour)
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
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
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
    D_002913B0.func_001C52E8(layer);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B5F20);
#ifdef SKIP_ASM
extern "C" void func_001B5F20(cUnknown295E90* graphics, int value, int value2, float f)
{
    D_002913B0.func_001C5238(value, value2, f, 1);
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
// 95%: a few instructions are in another order or register
extern "C" void func_001B5F50(cUnknown295E90* graphics)
{
    ASSERT(graphics);
    graphics->View--;
    cUnknown295E90::tView& view = graphics->Views[graphics->View];
    graphics->func_001319B0(view.X, view.Y, view.W, view.H);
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
        D_002913B0.func_001C59C0(current.X, current.Y, current.W, current.H, current.Unknown14, current.Unknown18,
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
    D_002913B0.func_001C5358(view.X, view.Y, view.W, view.H, b, c, a);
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
    D_002913B0.func_001C5860(x, y, w, h);
}
#endif

INCLUDE_ASM("ui/overlayman", _$_24cLessonControllerOverlay);

INCLUDE_ASM("ui/overlayman", __24cLessonControllerOverlay);

INCLUDE_ASM("ui/overlayman", _$_14cLessonOverlay);

INCLUDE_ASM("ui/overlayman", __14cLessonOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cBlackFadeOverlay);

INCLUDE_ASM("ui/overlayman", __17cBlackFadeOverlay);

INCLUDE_ASM("ui/overlayman", func_001B7180__20cPopAsyncLoadOverlayi);

INCLUDE_ASM("ui/overlayman", _$_20cPopAsyncLoadOverlay);

INCLUDE_ASM("ui/overlayman", __20cPopAsyncLoadOverlay);

INCLUDE_ASM("ui/overlayman", func_001B7170__17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", func_001B71C0__17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", __17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cCountdownOverlay);

INCLUDE_ASM("ui/overlayman", __17cCountdownOverlay);

INCLUDE_ASM("ui/overlayman", func_001B6280__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::func_001B6280()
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

INCLUDE_ASM("ui/overlayman", func_001B6298__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::func_001B6298()
{
    func_001DC178();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B71D0__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", _$_16cUnlockedOverlay);

INCLUDE_ASM("ui/overlayman", _$_16cNextRaceOverlay);

INCLUDE_ASM("ui/overlayman", _$_21cHiScoreRecordOverlay);

INCLUDE_ASM("ui/overlayman", _$_20cViewHiScoresOverlay);

INCLUDE_ASM("ui/overlayman", __20cViewHiScoresOverlayi);

INCLUDE_ASM("ui/overlayman", func_001B6C18__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::func_001B6C18()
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

INCLUDE_ASM("ui/overlayman", func_001B6C30__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::func_001B6C30()
{
    func_001DC178();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B71C8__19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", _$_19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", func_001B6EA0__15cResultsOverlayi13tResultsAlign);

INCLUDE_ASM("ui/overlayman", func_001B6EB8__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", func_001B6EE8__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", func_001B6F00__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", _$_15cResultsOverlay);

INCLUDE_ASM("ui/overlayman", func_001B7028__12cSaveOverlay);
#ifdef SKIP_ASM
// 84%: retail has the pad in $a0; ours takes $v1.
int cSaveOverlay::func_001B7028()
{
    ASSERT(D_002C5128);
    return reinterpret_cast<tOverlayPadView*>(D_002C5128)->takePressed();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7048__12cSaveOverlay);
#ifdef SKIP_ASM
bool cSaveOverlay::func_001B7048()
{
    return Unknown178 == 2;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7058__12cSaveOverlayi);
#ifdef SKIP_ASM
void cSaveOverlay::func_001B7058(int arg)
{
    Unknown17C = arg;
}
#endif

INCLUDE_ASM("ui/overlayman", _$_12cSaveOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Defined inline in saveoverlay.h.
#endif

INCLUDE_ASM("ui/overlayman", _$_16cBackdropOverlay);

INCLUDE_ASM("ui/overlayman", func_001B7170__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B7178__14cScreenOverlayi);

INCLUDE_ASM("ui/overlayman", func_001B7180__14cScreenOverlayi);

INCLUDE_ASM("ui/overlayman", func_001B7188__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B7190__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B7198__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B71A0__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B71B0__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B71C0__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B71C8__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B71D0__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B71D8__14cScreenOverlay);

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
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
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
