// The in-race display (SSX Tricky's unit ui/hudoverlay). Drafts under `#if 0` are SSX Tricky's source, to be
// rewritten against this game's layouts.
#include "common.h"

#ifdef SKIP_ASM
#include "ui/hudoverlay.h"
#include "bx/appman.h"
#include "math/eamath.h"
#include "main/game.h"
#include "render/graphicsman.h"
#include "realmem.h"
#include "bxassert.h"
#include "ai/ai.h"
#include "ai/boarder.h"
#include "path/pathsys.h"
#include "main/gametable.h"
#include "ui/overlaytextcolours.h"
#include "ui/replayoverlay.h"
#include "main/lessonman.h"
#include "sound/bxaudio.h"
#include "render/font.h"
#include "replay/replay.h"
#include "main/textids.h"
#include "ui/overlaypictures.h"

extern cBXAudio* gpBXAudio;

extern cGameData gGameData;
extern cPathSys gPaths;
// The layouts of the marker bar's 14 pieces; only the first member is read here.
struct tHUDPieceLayout {
    /* 0x00 */ float Unknown00; // the size of an unlit piece
    /* 0x04 */ float Unknown04;
    /* 0x08 */ int Unknown08;   // the shape
    /* 0x0C */ float Unknown0C; // where it is, from the meter's position
    /* 0x10 */ float Unknown10;
};
extern tHUDPieceLayout gHUDMeterParts[];

float fSin(float angle);

// The run's counts inside the scoring state, 0x60 into it (descriptive).
struct tHUDRunCounts {
    char Unknown00[0x70];
    int Unknown70;
};
// One of the scoring state's ten events (at 0x100 of it; descriptive names).
struct tHUDScoreEvent {
    /* 0x0 */ int Type;
    /* 0x4 */ int Unknown4;
    /* 0x8 */ float Duration;
    /* 0xC */ float Time;

    int getType() const { return Type; }
};
// Descriptive names (header inlines of the original, inferred).
static inline int slideTo(int current, int target, int rate)
{
    if (target + rate < current) {
        return current - rate;
    }
    if (current < target - rate) {
        return current + rate;
    }
    return target;
}
// Descriptive names (inlines of the original, inferred from the xori tests): the screen of a save overlay that
// hides the display, and whether the lesson is in its riding state (the word at 0xC of cLessonMan).
static inline bool isHidingScreen(const cSaveOverlay* overlay)
{
    return overlay->SaveState == 2;
}
static inline bool isLessonRiding(const cLessonMan* man)
{
    return reinterpret_cast<const int*>(man)[3] == 5;
}
void formatTime(int time, unsigned short* out); // ui/overlayman
void drawWrappedText(const char* text, float x, float y, float width, float scale, const tARGB& colour, int flags);
void USTR_asciisprintf(unsigned short* dest, const char* format, ...);
extern "C" int sprintf(char* out, const char* format, ...);
const unsigned short* LOCALE_getstr(cTextTable* table, int id);
extern int gHUDLayout; // the layout in use
extern "C" {
void drawPicture(cScreenOverlay* overlay, int picture, float x, float y, int flags, float width, float height);
void drawNumber(cScreenOverlay* overlay, int font, int value, int flags, float x, float y, float width,
                    float height, float drop);
}
// Descriptive name: an entry of the layout in use.
static inline const tHUDEntry& hudEntry(int n)
{
    return gHUDLayouts[gHUDLayout].Entries[n];
}
#endif

INCLUDE_ASM("ui/hudoverlay", __11cHUDOverlay);
#ifdef SKIP_ASM
cHUDOverlay::cHUDOverlay()
{
    findTrackMarkers();
    LastTime = gApplication.getGame()->AI->EventTimer;
    ShownParts = 0;
    Unknown0F8 = 0;
    Unknown0FC = 0;
    Unknown100 = 0;
    if (gGameData.getRoster()->Track == 4) {
        Unknown0FC = Unknown0F8 = 0x400;
    }
    if (gGameData.getRoster()->NumPlayers >= 2) {
        Unknown0F8 |= 0x200;
        Unknown0FC |= 0x300;
    }
    Unknown0F8 |= 0x1000;
    Unknown0FC |= 0x59C0;
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[0] = (tHUDEntry){3.2e+02f, 2.4e+02f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[1] = (tHUDEntry){66.0f, 24.0f, 0x8, 1.1f, 1.1f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[2] = (tHUDEntry){71.0f, 24.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[3] = (tHUDEntry){66.0f, 42.0f, 0x0, 1.3f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[4] = (tHUDEntry){66.0f, 1e+02f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[5] = (tHUDEntry){66.0f, 2.5e+02f, 0x2, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[6] = (tHUDEntry){66.0f, 2.5e+02f, 0x8, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[7] = (tHUDEntry){588.0f, 4.3e+02f, 0x20, 0.8f, 0.8f};
    gHUDLayouts[0].Entries[8] = (tHUDEntry){3.2e+02f, 38.0f, 0x60, 1.0f, 1.5f};
    gHUDLayouts[0].Entries[9] = (tHUDEntry){0.0f, 306.0f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[10] = (tHUDEntry){0.0f, 184.0f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[11] = (tHUDEntry){0.0f, 83.0f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[12] = (tHUDEntry){0.0f, 2.0f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[13] = (tHUDEntry){-3.0f, 0.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[14] = (tHUDEntry){-3.0f, 1.5e+02f, 0x2, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[15] = (tHUDEntry){0.0f, 4e+01f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[16] = (tHUDEntry){0.0f, 98.0f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[17] = (tHUDEntry){0.0f, 156.0f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[18] = (tHUDEntry){0.0f, 214.0f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[19] = (tHUDEntry){0.0f, 272.0f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[20] = (tHUDEntry){588.0f, 1e+02f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[21] = (tHUDEntry){3.2e+02f, 8e+01f, 0x60, 1.0f, 2.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[22] = (tHUDEntry){3.2e+02f, 1.1e+02f, 0x20, 2.5f, 2.5f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[23] = (tHUDEntry){6.2e+02f, 2e+01f, 0x8, 1.2f, 1.5f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[24] = (tHUDEntry){3.2e+02f, 38.0f, 0x3, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[25] = (tHUDEntry){3.2e+02f, 38.0f, 0x60, 1.0f, 1.3f};
    gHUDLayouts[0].Entries[26] = (tHUDEntry){26.0f, 4.4e+02f, 0x0, 1.5f, 1.2f};
    gHUDLayouts[0].Entries[27] = (tHUDEntry){542.0f, 4.4e+02f, 0x8, 1.5f, 1.2f};
    gHUDLayouts[0].Entries[28] = (tHUDEntry){3.2e+02f, 2.4e+02f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[29] = (tHUDEntry){3.2e+02f, 1.6e+02f, 0x20, 1.3f, 1.3f};
    gHUDLayouts[0].Entries[30] = (tHUDEntry){46.0f, 46.0f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[31] = (tHUDEntry){7e+01f, 5e+01f, 0x20, 1.5f, 1.1f};
    gHUDLayouts[0].Entries[32] = (tHUDEntry){3e+01f, 46.0f, 0x0, 1.0f, 1.8f};
    gHUDLayouts[0].Entries[33] = (tHUDEntry){7e+01f, 46.0f, 0x0, 1.0f, 1.8f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[34] = (tHUDEntry){3.2e+02f, 2.4e+02f, 0x60, 2.0f, 1.8f};
    gHUDLayouts[0].Entries[35] = (tHUDEntry){3.2e+02f, 2.4e+02f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[1].Entries[0] = (tHUDEntry){3.2e+02f, 2.4e+02f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[1].Entries[1] = (tHUDEntry){274.0f, 24.0f, 0x8, 1.1f, 1.1f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[2] = (tHUDEntry){279.0f, 24.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[3] = (tHUDEntry){274.0f, 42.0f, 0x0, 1.3f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[4] = (tHUDEntry){317.0f, 0.0f, 0x2, 1.0f, 4.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[5] = (tHUDEntry){0.0f, 0.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[6] = (tHUDEntry){317.0f, 2.5e+02f, 0x8, 1.0f, 1.0f};
    gHUDLayouts[1].Entries[7] = (tHUDEntry){38.0f, 426.0f, 0x20, 0.8f, 0.8f};
    gHUDLayouts[1].Entries[8] = (tHUDEntry){1.7e+02f, 38.0f, 0x60, 0.6f, 1.2f};
    gHUDLayouts[1].Entries[9] = (tHUDEntry){0.0f, 306.0f, 0x20, 0.75f, 0.75f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[10] = (tHUDEntry){0.0f, 184.0f, 0x20, 0.75f, 0.75f};
    gHUDLayouts[1].Entries[11] = (tHUDEntry){0.0f, 83.0f, 0x20, 0.75f, 0.75f};
    gHUDLayouts[1].Entries[12] = (tHUDEntry){0.0f, 2.0f, 0x20, 0.75f, 0.75f};
    gHUDLayouts[1].Entries[13] = (tHUDEntry){-3.0f, 0.0f, 0x0, 0.75f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[14] = (tHUDEntry){-3.0f, 1.5e+02f, 0x2, 0.75f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[15] = (tHUDEntry){0.0f, 4e+01f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[16] = (tHUDEntry){0.0f, 98.0f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[17] = (tHUDEntry){0.0f, 156.0f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[1].Entries[18] = (tHUDEntry){0.0f, 214.0f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[1].Entries[19] = (tHUDEntry){0.0f, 272.0f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[1].Entries[20] = (tHUDEntry){36.0f, 1e+02f, 0x0, 0.75f, 1.0f};
    gHUDLayouts[1].Entries[21] = (tHUDEntry){1.6e+02f, 8e+01f, 0x60, 0.75f, 1.5f};
    gHUDLayouts[1].Entries[22] = (tHUDEntry){1.6e+02f, 1.1e+02f, 0x20, 2.0f, 2.0f};
    gHUDLayouts[1].Entries[23] = (tHUDEntry){24.0f, 2e+01f, 0x0, 1.2f, 1.5f};
    gHUDLayouts[1].Entries[24] = (tHUDEntry){1.6e+02f, 7e+01f, 0x3, 1.0f, 1.0f};
    gHUDLayouts[1].Entries[25] = (tHUDEntry){1.6e+02f, 38.0f, 0x60, 1.0f, 1.3f};
    gHUDLayouts[1].Entries[26] = (tHUDEntry){322.0f, 4.4e+02f, 0x20, 1.5f, 1.2f};
    gHUDLayouts[1].Entries[27] = (tHUDEntry){6e+01f, 4.4e+02f, 0x0, 1.5f, 1.2f};
    gHUDLayouts[1].Entries[28] = (tHUDEntry){1.6e+02f, 2.4e+02f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[1].Entries[29] = (tHUDEntry){1.6e+02f, 1.6e+02f, 0x20, 1.3f, 1.3f};
    gHUDLayouts[1].Entries[30] = (tHUDEntry){294.0f, 56.0f, 0x20, 0.5f, 0.5f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[31] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[32] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[33] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[34] = (tHUDEntry){1.6e+02f, 2.4e+02f, 0x60, 2.0f, 1.8f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[35] = (tHUDEntry){1.6e+02f, 2.4e+02f, 0x60, 0.75f, 0.75f};
    gHUDLayouts[2].Entries[0] = (tHUDEntry){3.2e+02f, 2.4e+02f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[2].Entries[1] = (tHUDEntry){49.0f, 24.0f, 0x8, 1.1f, 1.1f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[2] = (tHUDEntry){54.0f, 24.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[3] = (tHUDEntry){49.0f, 42.0f, 0x0, 1.3f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[4] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[5] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[6] = (tHUDEntry){323.0f, 2.5e+02f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[2].Entries[7] = (tHUDEntry){276.0f, 426.0f, 0x20, 0.8f, 0.8f};
    gHUDLayouts[2].Entries[8] = (tHUDEntry){1.6e+02f, 38.0f, 0x60, 0.6f, 1.2f};
    gHUDLayouts[2].Entries[9] = (tHUDEntry){0.0f, 306.0f, 0x20, 0.75f, 0.75f};
    gHUDLayouts[2].Entries[10] = (tHUDEntry){0.0f, 184.0f, 0x20, 0.75f, 0.75f};
    gHUDLayouts[2].Entries[11] = (tHUDEntry){0.0f, 83.0f, 0x20, 0.75f, 0.75f};
    gHUDLayouts[2].Entries[12] = (tHUDEntry){0.0f, 2.0f, 0x20, 0.75f, 0.75f};
    gHUDLayouts[2].Entries[13] = (tHUDEntry){-3.0f, 0.0f, 0x0, 0.75f, 1.0f};
    gHUDLayouts[2].Entries[14] = (tHUDEntry){-3.0f, 1.5e+02f, 0x2, 0.75f, 1.0f};
    gHUDLayouts[2].Entries[15] = (tHUDEntry){0.0f, 4e+01f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[2].Entries[16] = (tHUDEntry){0.0f, 98.0f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[2].Entries[17] = (tHUDEntry){0.0f, 156.0f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[2].Entries[18] = (tHUDEntry){0.0f, 214.0f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[2].Entries[19] = (tHUDEntry){0.0f, 272.0f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[2].Entries[20] = (tHUDEntry){276.0f, 1e+02f, 0x0, 0.75f, 1.0f};
    gHUDLayouts[2].Entries[21] = (tHUDEntry){1.6e+02f, 8e+01f, 0x60, 0.75f, 1.5f};
    gHUDLayouts[2].Entries[22] = (tHUDEntry){1.6e+02f, 1.1e+02f, 0x20, 2.0f, 2.0f};
    gHUDLayouts[2].Entries[23] = (tHUDEntry){296.0f, 2e+01f, 0x8, 1.2f, 1.5f};
    gHUDLayouts[2].Entries[24] = (tHUDEntry){1.6e+02f, 7e+01f, 0x3, 1.0f, 1.0f};
    gHUDLayouts[2].Entries[25] = (tHUDEntry){1.6e+02f, 38.0f, 0x60, 1.0f, 1.3f};
    gHUDLayouts[2].Entries[26] = (tHUDEntry){0.0f, 0.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[2].Entries[27] = (tHUDEntry){215.0f, 4.4e+02f, 0x0, 1.5f, 1.2f};
    gHUDLayouts[2].Entries[28] = (tHUDEntry){1.6e+02f, 2.4e+02f, 0x20, 1.0f, 1.0f};
    gHUDLayouts[2].Entries[29] = (tHUDEntry){1.6e+02f, 1.6e+02f, 0x20, 1.3f, 1.3f};
    gHUDLayouts[2].Entries[30] = (tHUDEntry){68.0f, 56.0f, 0x20, 0.5f, 0.5f};
    gHUDLayouts[2].Entries[31] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[32] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[33] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[34] = (tHUDEntry){1.6e+02f, 2.4e+02f, 0x60, 2.0f, 1.8f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[35] = (tHUDEntry){1.6e+02f, 2.4e+02f, 0x60, 0.75f, 0.75f};

    int track = gGameData.getRoster()->Track;
    if (track == 0) {
        Unknown0E8[0] = 100000;
        Unknown0E8[1] = 50000;
        Unknown0E8[2] = 10000;
    }
    if (track == 5) {
        Unknown0E8[0] = 150000;
        Unknown0E8[1] = 100000;
        Unknown0E8[2] = 50000;
    }
    if (track == 8) {
        Unknown0E8[0] = 90000;
        Unknown0E8[1] = 60000;
        Unknown0E8[2] = 40000;
    }
    if (track == 1) {
        Unknown0E8[0] = 90000;
        Unknown0E8[1] = 60000;
        Unknown0E8[2] = 30000;
    }
    if (track == 4) {
        Unknown0E8[0] = 120000;
        Unknown0E8[1] = 80000;
        Unknown0E8[2] = 50000;
    }
    if (track == 3) {
        Unknown0E8[0] = 150000;
        Unknown0E8[1] = 100000;
        Unknown0E8[2] = 75000;
    }
    switch (gGameData.getRoster()->Mode) {
    case kGameModePracticeKnockdown:
        break;
    case kGameModePracticeFreeride:
    case kGameModeLesson:
        Unknown100 &= ~0x300;
        Unknown0F8 &= ~0x300;
        Unknown0FC &= ~0x300;
        break;
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
    case kGameModeDemo:
        Unknown0F8 |= 0x82009;
        Unknown0FC |= 0x82009;
        break;
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        Unknown100 |= 0x180000;
        Unknown0F8 |= 0x1A2009;
        Unknown0FC |= 0x3A2009;
        break;
    case kGameModePracticeTimedRace:
        Unknown0F8 = 0x10000;
        Unknown0FC = 0x10000;
        Unknown100 = 0x10000;
        break;
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", onShow__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::onShow(int arg)
{
    findTrackMarkers();
}
#endif

INCLUDE_ASM("ui/hudoverlay", onHide__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::onHide(int arg)
{
    findTrackMarkers();
}
#endif

INCLUDE_ASM("ui/hudoverlay", findTrackMarkers__11cHUDOverlay);
#ifdef SKIP_ASM
// 99.2%: retail forms gPaths's address again where ours keeps it.
void cHUDOverlay::findTrackMarkers()
{
    NumMarkers = 0;
    for (int i = 0; i < 25; i++) {
        MarkerPositions[i] = 0.0f;
        MarkerTypes[i] = -1;
    }
    MarkerTypes[0] = NumMarkers = 1;
    MarkerPositions[0] = 0.0f;
    int count = 1;
    for (int i = 0; i < gPaths.NumTrackPaths; i++) {
        ASSERT(count >= 0);
        ASSERT(i >= 0 && i < gPaths.NumTrackPaths);
        cEventPath* path = &gPaths.TrackPaths[i];
        float length = path->BaseDistanceLeft;
        tPathEventNode* event = path->Events;
        for (int j = 0; j < path->NumEvents; j++, event++) {
            switch (event->Type) {
            case 12:
                if (gGameData.getRoster()->Track == 4) {
                    float lapLength = gPaths.getMainPath()->BaseDistanceLeft;
                    for (int lap = 0; lap < 3; lap++) {
                        float position = length - event->ParamStart + lap * lapLength;
                        if (!hasMarkerNear(position, 0)) {
                            MarkerTypes[count] = 0;
                            MarkerPositions[count] = position;
                            count++;
                        }
                    }
                } else {
                    float position = length - event->ParamStart;
                    if (!hasMarkerNear(position, 0)) {
                        MarkerTypes[count] = 0;
                        MarkerPositions[count] = position;
                        count++;
                    }
                }
                break;
            case 13:
                if (gGameData.getRoster()->Track == 4) {
                    float lapLength = gPaths.getMainPath()->BaseDistanceLeft;
                    for (int lap = 1; lap < 3; lap++) {
                        float position = length - event->ParamStart + lap * lapLength;
                        if (!hasMarkerNear(position, 2)) {
                            MarkerTypes[count] = 2;
                            MarkerPositions[count] = position;
                            count++;
                        }
                    }
                } else {
                    float position = length - event->ParamStart;
                    if (!hasMarkerNear(position, 2)) {
                        MarkerTypes[count] = 2;
                        MarkerPositions[count] = position;
                        count++;
                    }
                }
                break;
            }
        }
    }
    NumMarkers = count;
    for (int i = 0; i < 4; i++) {
        tHUDRider* rider = &Riders[i];
        cBoarder* boarder = gApplication.getGame()->getView(i)->Boarder;
        if (boarder) {
            rider->Boost = 0.0f;
            rider->TrickPower = 0.0f;
            for (int j = 0; j < 14; j++) {
                rider->Pieces[j].Unknown4 = 0;
                rider->Pieces[j].Unknown0 = gHUDMeterParts[j].Unknown00;
            }
            rider->WipeoutFrames = 0;
            rider->WipeoutBlink = 0;
            rider->LeadTime = 1.0f;
            rider->PointsScale = 1.0f;
            rider->IsFast = 0;
            rider->SpeedBounceTime = 0.0f;
            rider->Medal = 0;
            rider->MedalBounceTime = 0.0f;
            rider->LandingTime = 0.0f;
            rider->IsFakie = 0;
            for (int j = 0; j < gApplication.getGame()->AI->NumberOfRidersAllocated; j++) {
                rider->RiderDistances[j] = 0.0f;
            }
            for (int j = 0; j < 25; j++) {
                rider->MarkerDistances[j] = MarkerPositions[j] - boarder->getTotalPathDistance();
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", hasMarkerNear__11cHUDOverlayfi);
#ifdef SKIP_ASM
bool cHUDOverlay::hasMarkerNear(float position, int type)
{
    for (int i = 0; i < 25; i++) {
        if (MarkerTypes[i] == type) {
            float distance = position - MarkerPositions[i];
            if (EA::Math::fAbs(distance) < 500.0f) {
                return true;
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/hudoverlay", chooseShownParts__11cHUDOverlay);
#ifdef SKIP_ASM
void cHUDOverlay::chooseShownParts()
{
    if (gApplication.getGame()->getHUDDetail() == 0) {
        ShownParts = Unknown0FC;
    } else if (gApplication.getGame()->getHUDDetail() == 1) {
        ShownParts = Unknown0F8;
    } else {
        ShownParts = Unknown100;
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", updateOverlay__11cHUDOverlay);
#ifdef SKIP_ASM
void cHUDOverlay::updateOverlay()
{
    chooseShownParts();
    if (gApplication.getGame()->OverlayMan->isGamePaused()) {
        return;
    }
    switch (gGameData.getRoster()->Mode) {
    case kGameModePracticeFreeride:
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
    case kGameModeLesson:
        break;
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff: {
        int last = EA::Math::floatToInt(LastTime);
        int time = EA::Math::floatToInt(gApplication.getGame()->AI->EventTimer);
        if (time >= 1 && time <= 10 && time == last - 1) {
            for (int i = 0; i < 4; i++) {
                cBoarder* boarder = (gApplication.getGame()->Views + i)->Boarder;
                if (boarder && boarder->FinishTime < 0) {
                    if (time == 10) {
                        gpBXAudio->SayTenSecondsLeft();
                    }
                    gpBXAudio->CountdownBeep();
                    break;
                }
            }
        }
        break;
    }
    }
    LastTime = EA::Math::floatToInt(gApplication.getGame()->AI->EventTimer);
    for (int i = 0; i < 4; i++) {
        cBoarder* boarder = gApplication.getGame()->getView(i)->Boarder;
        if (boarder) {
            tHUDRider* rider = &Riders[i];
            int state = boarder->ControlState;
            rider->WipeoutFrames = (rider->WipeoutFrames + 1) % 54;
            rider->WipeoutBlink = 0;
            rider->IsFakie = 0;
            if (state == 0x14 || boarder->SurfaceType == eST_Reset) {
                if (rider->WipeoutFrames >= 0x13) {
                    rider->WipeoutBlink = 1;
                }
            } else {
                rider->WipeoutFrames = 0;
            }
            int points = boarder->getScoring()->getCurTrickPointsWithMult();
            if (points > 0 && points >= rider->CountedPoints) {
                float previous = rider->CountedPoints;
                rider->CountedPoints = slideTo(rider->CountedPoints, points, 50);
                rider->TrickPoints = boarder->getScoring()->getCurTrickPoints();
                if (ShownParts & 0x2000) {
                    if (rider->CountedPoints % 100 < EA::Math::floatToInt(previous) % 100) {
                        gpBXAudio->PlayPointsCount();
                    }
                }
            } else {
                rider->CountedPoints = 0;
                rider->TrickPoints = 0;
            }
            float shown = rateslide(rider->Boost, boarder->BoostPowerBar, 0.3f * (1.0f / 60.0f));
            if ((rider->Boost < 1.0f / 3.0f && shown >= 1.0f / 3.0f)
                || (rider->Boost < 2.0f / 3.0f && shown >= 2.0f / 3.0f)
                || (rider->Boost < 1.0f && shown >= 1.0f)) {
                gpBXAudio->PlayBoostSectionFull();
            }
            rider->Boost = shown;
            rider->TrickPower = rateslide(rider->TrickPower, boarder->getScoring()->getCurTrickPower(),
                                        0.3f * (1.0f / 60.0f));
            float first = rider->Boost;
            float second = rider->TrickPower;
            for (int j = 0; j < 14; j++) {
                float part;
                if (first > 0.0f) {
                    if (!rider->Pieces[j].Unknown4) {
                        gpBXAudio->func_00200AA8(j);
                    }
                    rider->Pieces[j].Unknown4 = 1;
                    part = first / (1.0f / 14.0f);
                } else {
                    rider->Pieces[j].Unknown4 = 0;
                    part = (second + first) / (1.0f / 14.0f);
                }
                part = bracket(0.0f, part, 1.0f);
                rider->Pieces[j].Unknown0 = part * gHUDMeterParts[j].Unknown04 + (1.0f - part) * gHUDMeterParts[j].Unknown00;
                first -= 1.0f / 14.0f;
            }
            rider->PointsScale = 1.0f;
            rider->LandingTime = 0.0f;
            const tHUDScoreEvent* events =
                reinterpret_cast<const tHUDScoreEvent*>(reinterpret_cast<const char*>(boarder) + 0x8470);
            for (int j = 0; j < 10; j++) {
                const tHUDScoreEvent& event = events[j];
                if (event.getType() == kHFX_EarnPoints || event.getType() == kHFX_EarnRepeatPoints) {
                    rider->PointsScale = getBounceOffset(event.Time / event.Duration, 0.6f) + 1.0f;
                    rider->LandingTime = event.Time / event.Duration;
                }
            }
            if (rider->SpeedBounceTime > 0.0f) {
                rider->SpeedBounceTime += 1.0f / 120.0f;
                if (rider->SpeedBounceTime > 1.0f) {
                    rider->SpeedBounceTime = 0.0f;
                }
            }
            if (boarder->Speed >= 3319.4443f) {
                if (!rider->IsFast) {
                    rider->SpeedBounceTime = 1.0f / 120.0f;
                    rider->IsFast = 1;
                }
            } else {
                rider->IsFast = 0;
            }
            float position = boarder->getDistanceLeft();
            if (boarder->FinishTime >= 0) {
                position = 0.0f;
            }
            for (int j = 0; j < gApplication.getGame()->AI->NumberOfRidersAllocated; j++) {
                float distance = gApplication.getGame()->getRider(j)->getDistanceLeft() - position;
                rider->RiderDistances[j] -= (rider->RiderDistances[j] - distance) / 36.0f;
            }
            for (int j = 0; j < NumMarkers; j++) {
                float distance = MarkerPositions[j] - position;
                rider->MarkerDistances[j] -= (rider->MarkerDistances[j] - distance) / 36.0f;
            }
            if (!boarder->RaceRanking) {
                if (rider->LeadTime < 1.0f) {
                    rider->LeadTime += 1.0f / 180.0f;
                } else {
                    rider->LeadTime = 1.0f;
                }
            } else {
                rider->LeadTime = 0.0f;
            }
            if (boarder->IsRidingFakie != reinterpret_cast<const int*>(boarder->Entry)[0x28 / 4]) {
                rider->IsFakie = 1;
            }
            if (gGameData.getRoster()->Mode == kGameModePracticeShowoff ||
                gGameData.getRoster()->Mode == kGameModeCircuitShowoff) {
                const tHUDRunCounts* counts = reinterpret_cast<const tHUDRunCounts*>(
                    reinterpret_cast<const char*>(boarder->getScoring()) + 0x60);
                if (rider->MedalBounceTime > 0.0f) {
                    rider->MedalBounceTime += 1.0f / 120.0f;
                    if (rider->MedalBounceTime > 1.0f) {
                        rider->MedalBounceTime = 0.0f;
                    }
                } else {
                    int score = counts->Unknown70;
                    if (score >= static_cast<int>(Unknown0E8[0]) && rider->Medal == 2) {
                        rider->Medal = 3;
                        rider->MedalBounceTime += 1.0f / 120.0f;
                    } else if (counts->Unknown70 >= static_cast<int>(Unknown0E8[1]) && rider->Medal == 1) {
                        rider->Medal = 2;
                        rider->MedalBounceTime += 1.0f / 120.0f;
                    } else if (counts->Unknown70 >= static_cast<int>(Unknown0E8[2]) && rider->Medal == 0) {
                        rider->Medal = 1;
                        rider->MedalBounceTime += 1.0f / 120.0f;
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", renderBack__11cHUDOverlay);
#ifdef SKIP_ASM
void cHUDOverlay::renderBack()
{
    if (gApplication.getGame()->OverlayMan->getReplayOverlay()->Flags) {
        return;
    }
    if (isHidingScreen(gApplication.getGame()->OverlayMan->getRaceResultsOverlay())) {
        return;
    }
    if (isHidingScreen(gApplication.getGame()->OverlayMan->getPauseMenuOverlay())) {
        return;
    }
    if (gApplication.getGame()->LessonMan && !isLessonRiding(gApplication.getGame()->LessonMan)) {
        return;
    }
    float scaleX = 640.0f / gPS2GraphicsMan.FrameWidth;
    float scaleY = 480.0f / gPS2GraphicsMan.FrameHeight;
    for (int i = 0; i < gApplication.getGame()->NumViews; i++) {
        selectLayout(i);
        tGameView* view = &gApplication.getGame()->Views[i];
        drawPictures(i, view->Window.Y * scaleY, view->Window.X * scaleX, view->Window.W * scaleX,
                      view->Window.H * scaleY);
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", renderFront__11cHUDOverlay);
#ifdef SKIP_ASM
void cHUDOverlay::renderFront()
{
    if (gApplication.getGame()->OverlayMan->getReplayOverlay()->Flags) {
        return;
    }
    if (isHidingScreen(gApplication.getGame()->OverlayMan->getRaceResultsOverlay())) {
        return;
    }
    if (isHidingScreen(gApplication.getGame()->OverlayMan->getPauseMenuOverlay())) {
        return;
    }
    if (gApplication.getGame()->LessonMan && !isLessonRiding(gApplication.getGame()->LessonMan)) {
        return;
    }
    gGraphicsMan.SetDrawLayer(5);
    float scaleX = 640.0f / gPS2GraphicsMan.FrameWidth;
    float scaleY = 480.0f / gPS2GraphicsMan.FrameHeight;
    for (int i = 0; i < gApplication.getGame()->NumViews; i++) {
        selectLayout(i);
        tGameView* view = &gApplication.getGame()->Views[i];
        drawText(i, view->Window.Y * scaleY, view->Window.X * scaleX, view->Window.W * scaleX,
                      view->Window.H * scaleY);
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", drawPictures__11cHUDOverlayiffff);
#ifdef SKIP_ASM
// Descriptive name: the progress bar is on the other side in the third layout.
static inline void setSide(int& side)
{
    switch (gHUDLayout) {
    case 0:
    case 1:
        break;
    case 2:
        side = 1;
        break;
    }
}
// The HUD's first layer: one view's shapes. The place, the medal won, the boost meter (its pieces, the rider's
// labels and the lit bars), the rider's icon, the progress bar with the other riders and the markers, and the
// score (the tally, the popping numbers and the countdown).
void cHUDOverlay::drawPictures(int index, float top, float left, float width, float height)
{
    cBoarder* boarder = gApplication.getGame()->getView(index)->Boarder;
    tHUDRider* rider = &Riders[index];
    float alpha;
    if (gApplication.getGame()->OverlayMan->isInputBlocked() || boarder->FinishTime >= 0) {
        alpha = 0.5f;
    } else {
        alpha = 1.0f;
    }
    float scaleY, scaleX;
    scaleX = width / 640.0f;
    scaleY = height / 480.0f;
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gGraphicsMan.SetTextureClamp(GM_CLAMP_EDGE);
    if (ShownParts & 0x200) {
        const tHUDEntry& entry = hudEntry(1);
        const tHUDEntry& suffix = hudEntry(2);
        float bounce = getBounceOffset(rider->LeadTime, 0.8f);
        float scale = entry.Unknown0C + bounce;
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        int place = boarder->RaceRanking + 1;
        if (boarder->RaceRanking == 0) {
            drawPicture(this, PICTURE_DIGIT_1, left + entry.Unknown00, top + entry.Unknown04, entry.Unknown08, scale,
                        scale);
            drawPicture(this, PICTURE_ST, left + suffix.Unknown00, top + suffix.Unknown04, suffix.Unknown08,
                suffix.Unknown0C, suffix.Unknown0C);
        } else {
            // only first place bounces
            drawPicture(this, boarder->RaceRanking + 0x15, left + entry.Unknown00, top + entry.Unknown04,
                entry.Unknown08, entry.Unknown0C, entry.Unknown0C);
            if (place >= 4) {
                place = 4;
            }
            drawPicture(this, place + 0x1D, left + suffix.Unknown00, top + suffix.Unknown04, suffix.Unknown08,
                suffix.Unknown0C, suffix.Unknown0C);
        }
    }
    if (ShownParts & 0x200000) {
        int medal = rider->Medal;
        if (medal) {
            gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
            const tHUDEntry& entry = hudEntry(30);
            int shape = medal + 0x2E;
            float scale = entry.Unknown0C + getBounceOffset(rider->MedalBounceTime, 0.7f);
            drawPicture(this, shape, left + entry.Unknown00, top + entry.Unknown04, entry.Unknown08, scale,
                scale);
        }
    }
    if (ShownParts & 0x1000) {
        float meterAlpha = alpha;
        if (rider->Pieces[0].Unknown0 == gHUDMeterParts[0].Unknown00) {
            meterAlpha = 0.5f;
        }
        const tHUDEntry& meter = hudEntry(20);
        int last = -1;
        float x = meter.Unknown00 + left;
        float y = meter.Unknown04 + top;
        gGraphicsMan.SetDrawLayer(6);
        for (int i = 0; i < 14; i++) {
            float scale = meter.Unknown0C;
            int shape = 0x3E;
            if (rider->Pieces[i].Unknown4) {
                gShapeRenderer.setColour(meterAlpha, 1.0f, 1.0f, 1.0f);
                last = i;
                shape = gHUDMeterParts[i].Unknown08;
                scale *= rider->PointsScale;
            } else {
                gShapeRenderer.setColour(meterAlpha, 1.0f, 1.0f, 1.0f);
            }
            float size = rider->Pieces[i].Unknown0;
            drawPicture(this, shape, x + gHUDMeterParts[i].Unknown0C, y + gHUDMeterParts[i].Unknown10, PICTURE_CENTRED,
                scale * size, size);
        }
        gGraphicsMan.SetDrawLayer(4);
        gShapeRenderer.setColour(meterAlpha, 1.0f, 1.0f, 1.0f);
        {
            const tHUDEntry& part = hudEntry(13);
            drawPicture(this, PICTURE_LONG_LINE, x + part.Unknown00, y + part.Unknown04, part.Unknown08, part.Unknown0C,
                part.Unknown10);
        }
        {
            const tHUDEntry& part = hudEntry(14);
            drawPicture(this, PICTURE_LONG_LINE, x + part.Unknown00, y + part.Unknown04, part.Unknown08, part.Unknown0C,
                part.Unknown10);
        }
        gGraphicsMan.SetDrawLayer(5);
        {
            const tHUDEntry& part = hudEntry(9);
            drawPicture(this, PICTURE_METER_SECTION_LOW, x + part.Unknown00, y + part.Unknown04, part.Unknown08,
                        part.Unknown0C,
                part.Unknown10);
        }
        {
            const tHUDEntry& part = hudEntry(10);
            drawPicture(this, PICTURE_METER_SECTION_MEDIUM, x + part.Unknown00, y + part.Unknown04, part.Unknown08,
                        part.Unknown0C,
                part.Unknown10);
        }
        {
            const tHUDEntry& part = hudEntry(11);
            drawPicture(this, PICTURE_METER_SECTION_HIGH, x + part.Unknown00, y + part.Unknown04, part.Unknown08,
                        part.Unknown0C,
                part.Unknown10);
        }
        const tHUDEntry& icon = hudEntry(12);
        float iconScale = icon.Unknown0C * rider->PointsScale;
        drawPicture(this, PICTURE_METER_TOP, x + icon.Unknown00, y + icon.Unknown04, icon.Unknown08, iconScale,
                    iconScale);
        int shape = 0x3A;
        if (last != -1) {
            shape = 0x39;
            if (last >= 6) {
                shape = 0x37;
                if (!(10 < last)) {
                    shape = 0x38;
                }
            }
        }
        gShapeRenderer.setColour(meterAlpha, 1.0f, 1.0f, 1.0f);
        drawPicture(this, shape, x + icon.Unknown00, y + icon.Unknown04, icon.Unknown08, iconScale, iconScale);
        if (0.0f < rider->LandingTime) {
            int frame = static_cast<int>(rider->LandingTime * 14.0f) % 7;
            gGraphicsMan.SetDrawLayer(7);
            switch (frame) {
            case 6:
            case 5: {
                const tHUDEntry& part = hudEntry(19);
                drawPicture(this, PICTURE_SPARK_3, x + part.Unknown00, y + part.Unknown04, part.Unknown08,
                            part.Unknown0C,
                    part.Unknown10);
            }
            case 4: {
                const tHUDEntry& part = hudEntry(18);
                drawPicture(this, PICTURE_SPARK_2, x + part.Unknown00, y + part.Unknown04, part.Unknown08,
                            part.Unknown0C,
                    part.Unknown10);
            }
            case 3: {
                const tHUDEntry& part = hudEntry(17);
                drawPicture(this, PICTURE_SPARK_1, x + part.Unknown00, y + part.Unknown04, part.Unknown08,
                            part.Unknown0C,
                    part.Unknown10);
            }
            case 2: {
                const tHUDEntry& part = hudEntry(16);
                drawPicture(this, PICTURE_SPARK_1, x + part.Unknown00, y + part.Unknown04, part.Unknown08,
                            part.Unknown0C,
                    part.Unknown10);
            }
            case 1: {
                const tHUDEntry& part = hudEntry(15);
                drawPicture(this, PICTURE_SPARK_0, x + part.Unknown00, y + part.Unknown04, part.Unknown08,
                            part.Unknown0C,
                    part.Unknown10);
            }
            case 0:
                break;
            }
        }
    }
    if ((ShownParts & 0x80) && rider->IsFakie) {
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        const tHUDEntry& entry = hudEntry(7);
        drawPicture(this, PICTURE_FAKIE, left + entry.Unknown00, top + entry.Unknown04, entry.Unknown08,
                    entry.Unknown0C,
            entry.Unknown10);
    }
    if (ShownParts & 0x100) {
        int side = 0;
        float lapLength = gPaths.getMainPath()->BaseDistanceLeft;
        setSide(side);
        const tHUDEntry& bar = hudEntry(6);
        gGraphicsMan.SetDrawLayer(8);
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        if (!side) {
            drawPicture(this, PICTURE_OWN_MARKER_LEFT, bar.Unknown00, bar.Unknown04 - 14.0f, bar.Unknown08,
                        bar.Unknown0C,
                bar.Unknown10);
        } else {
            drawPicture(this, PICTURE_OWN_MARKER_RIGHT, bar.Unknown00, bar.Unknown04 - 14.0f, bar.Unknown08,
                        bar.Unknown0C,
                bar.Unknown10);
        }
        for (int i = 0; i < gApplication.getGame()->AI->NumberOfRidersAllocated; i++) {
            cBoarder* other = gApplication.getGame()->getRider(i);
            if (other != boarder && 0.0f < lapLength) {
                float distance = rider->RiderDistances[i];
                distance /= 20000.0f;
                if (other->DistanceLeft < 0.0f) {
                    distance = boarder->getDistanceLeft();
                }
                if (distance > -1.0f && distance < 1.0f) {
                    float offset = distance * 150.0f;
                    float fade = (EA::Math::fAbs(distance) - 0.5f) * 2.0f;
                    if (fade < 0.0f) {
                        fade = alpha;
                    } else {
                        fade = (1.0f - fade) * alpha;
                    }
                    gShapeRenderer.setColour(fade, 1.0f, 1.0f, 1.0f);
                    if (reinterpret_cast<const signed char*>(other->Entry)[0x54] >= 0) {
                        gGraphicsMan.SetDrawLayer(7);
                        drawPicture(this, side + 0x28, bar.Unknown00, bar.Unknown04 + offset - 14.0f, bar.Unknown08,
                            bar.Unknown0C, bar.Unknown10);
                    } else {
                        gGraphicsMan.SetDrawLayer(6);
                        drawPicture(this, side + 0x2B, bar.Unknown00, bar.Unknown04 + offset - 10.0f, bar.Unknown08,
                            bar.Unknown0C, bar.Unknown10);
                    }
                }
            }
        }
        gGraphicsMan.SetDrawLayer(5);
        for (int j = 0; j < NumMarkers; j++) {
            float distance = rider->MarkerDistances[j];
            distance /= 20000.0f;
            if (distance > -1.0f && distance < 1.0f) {
                float offset = distance * 150.0f;
                float fade;
                if (offset > 0.0f) {
                    fade = (EA::Math::fAbs(distance) - 0.25f) * 4.0f;
                } else {
                    fade = (EA::Math::fAbs(distance) - 0.5f) * 2.0f;
                }
                if (fade < 0.0f) {
                    fade = alpha;
                } else if (1.0f < fade) {
                    fade = 0.0f;
                } else {
                    fade = (1.0f - fade) * alpha;
                }
                gShapeRenderer.setColour(fade, 1.0f, 1.0f, 1.0f);
                int shape = 0;
                switch (MarkerTypes[j]) {
                case 1:
                    if (0.0f < offset) {
                        offset = 0.0f;
                    }
                    shape = 0x2D;
                    break;
                case 0:
                case 2:
                    shape = 0x2E;
                    break;
                }
                switch (gHUDLayout) {
                case 0:
                    drawPicture(this, shape, bar.Unknown00, bar.Unknown04 + offset, PICTURE_FROM_RIGHT, bar.Unknown0C,
                                bar.Unknown10);
                    drawPicture(this, shape, bar.Unknown00, bar.Unknown04 + offset, 0, bar.Unknown0C, bar.Unknown10);
                    break;
                case 1:
                    drawPicture(this, shape, bar.Unknown00, bar.Unknown04 + offset, PICTURE_FROM_RIGHT, bar.Unknown0C,
                                bar.Unknown10);
                    break;
                case 2:
                    drawPicture(this, shape, bar.Unknown00, bar.Unknown04 + offset, 0, bar.Unknown0C, bar.Unknown10);
                    break;
                default:
                    shape = 0;
                    break;
                }
            }
        }
        gGraphicsMan.SetDrawLayer(4);
        gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GEQUAL, GM_ALPHATEST_NONE, 0.08f);
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        const tHUDEntry& icon = hudEntry(4);
        if (0.0f < icon.Unknown0C) {
            drawPicture(this, PICTURE_LONG_LINE, left + icon.Unknown00, top + icon.Unknown04, icon.Unknown08,
                        icon.Unknown0C,
                icon.Unknown10);
            const tHUDEntry& second = hudEntry(5);
            drawPicture(this, PICTURE_LONG_LINE, left + second.Unknown00, top + second.Unknown04, second.Unknown08,
                second.Unknown0C, second.Unknown10);
        }
        gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GEQUAL, GM_ALPHATEST_GREATER, 0.08f);
    }
    if (gApplication.getGame()->OverlayMan->isGamePaused()) {
        return;
    }
    if (ShownParts & 0x2000) {
        const tHUDEntry& total = hudEntry(21);
        if (rider->TrickPoints > 0) {
            gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
            drawNumber(this, 0, rider->TrickPoints, total.Unknown08, left + total.Unknown00, top + total.Unknown04,
                          total.Unknown0C, total.Unknown0C, 0.0f);
        }
        if (boarder->FinishTime < 0) {
            for (int i = 0; i < 10; i++) {
                const tHUDScoreEvent* events =
                    reinterpret_cast<const tHUDScoreEvent*>(reinterpret_cast<const char*>(boarder) + 0x8470);
                const tHUDScoreEvent& event = events[i];
                int type = event.Type;
                if (event.getType() == 2 || event.getType() == 3) {
                    const tHUDEntry& target = hudEntry(23);
                    float time = event.Time / event.Duration;
                    float x = left + total.Unknown00 + (target.Unknown00 - total.Unknown00) * time;
                    float y = top + total.Unknown04 + (target.Unknown04 - total.Unknown04) * time;
                    float scale = 1.0f - time * 0.5f;
                    scale *= rider->PointsScale * total.Unknown10;
                    float fade = (1.0f - time) * alpha;
                    if (type == 3) {
                        gShapeRenderer.setColour(fade, 1.0f, 0.5f, 0.5f);
                    } else {
                        gShapeRenderer.setColour(fade, 1.0f, 1.0f, 1.0f);
                    }
                    drawNumber(this, 1, event.Unknown4, total.Unknown08, x, y, scale * total.Unknown0C,
                                  scale * total.Unknown0C, 0.0f);
                } else if (type == 1) {
                    float time = event.Time / event.Duration;
                    gShapeRenderer.setColour((1.0f - time) * alpha, 1.0f, 1.0f, 1.0f);
                    drawNumber(this, 0, event.Unknown4, total.Unknown08, left + total.Unknown00,
                                  top + total.Unknown04, total.Unknown0C, total.Unknown0C, time);
                } else if (type == 14) {
                    float time = event.Time / event.Duration;
                    const tHUDEntry& target = hudEntry(35);
                    gShapeRenderer.setColour((1.0f - time) * alpha, 1.0f, 1.0f, 1.0f);
                    float scale = target.Unknown0C + time * 0.75f;
                    drawPicture(this, 36, left + target.Unknown00, top + target.Unknown04, target.Unknown08,
                        scale, scale);
                }
            }
        }
    }
    if (ShownParts & 0x80000) {
        for (int i = 0; i < 10; i++) {
            const tHUDScoreEvent* events =
                reinterpret_cast<const tHUDScoreEvent*>(reinterpret_cast<const char*>(boarder) + 0x8470);
            const tHUDEntry& entry = hudEntry(8);
            if (events[i].Type == 11) {
                float time = events[i].Time / events[i].Duration * 2.0f;
                float x = left + entry.Unknown00;
                float y = top + entry.Unknown04;
                if (time < 1.0f) {
                    gShapeRenderer.setColour((1.0f - time) * alpha, 1.0f, 1.0f, 1.0f);
                    drawPicture(this, PICTURE_CHECKPOINT_TIME, x, y, entry.Unknown08, scaleX, scaleY);
                }
            } else if (events[i].Type == 10) {
                float time = events[i].Time / events[i].Duration * 2.0f;
                float x = left + entry.Unknown00;
                float y = top + entry.Unknown04;
                if (time < 1.0f) {
                    gShapeRenderer.setColour((1.0f - time) * alpha, 1.0f, 1.0f, 1.0f);
                    drawPicture(this, PICTURE_CHECKPOINT_LEAD, x, y, entry.Unknown08, scaleX, scaleY);
                }
            }
        }
    }
    if (ShownParts & 0x100000) {
        if (!boarder->hasFinishedWaiting() && boarder->FinishTime < 0) {
            float time = gApplication.getGame()->AI->EventTimer;
            if (time < 11.0f && 1.0f < time) {
                const tHUDEntry& entry = hudEntry(34);
                int seconds = EA::Math::floatToInt(time);
                float part = time - static_cast<float>(seconds);
                gShapeRenderer.setColour(part * alpha, 230.0f / 255.0f, 24.0f / 255.0f, 24.0f / 255.0f);
                float scale = entry.Unknown0C + (1.0f - part);
                drawNumber(this, 0, seconds, entry.Unknown08, left + entry.Unknown00, top + entry.Unknown04,
                              scale, scale, 0.0f);
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", drawText__11cHUDOverlayiffff);
#ifdef SKIP_ASM
// 80.2%: checked against the assembly; the frame is 0x10 larger here, the float registers differ from the start and retail's buffers are laid out differently
// The HUD's second layer: one view's texts (time, speed, rider count, laps, score, combo, trick name, score
// events, the progress bar's captions, the medal to beat) and the replay error.
void cHUDOverlay::drawText(int index, float top, float left, float width, float height)
{
    cFont* font = gApplication.getGame()->TitleFont;
    cBoarder* boarder = gApplication.getGame()->Views[index].Boarder;
    tHUDRider* rider = &Riders[index];
    float alpha;
    if (gApplication.getGame()->OverlayMan->isInputBlocked() || boarder->FinishTime >= 0) {
        alpha = 0.5f;
    } else {
        alpha = 1.0f;
    }
    gGraphicsMan.SetDrawLayer(5);
    if (ShownParts & 1) {
        const tHUDEntry& entry = hudEntry(26);
        float fade = alpha;
        int time = boarder->getRaceTime();
        if (boarder->FinishTime >= 0 && gHUDLayout == 1) {
            cBoarder* other = gApplication.getGame()->Views[1].Boarder;
            time = other->getRaceTime();
            if (other->FinishTime < 0 && !gApplication.getGame()->OverlayMan->isInputBlocked()) {
                fade = 1.0f;
            }
        }
        unsigned short text[32];
        formatTime(time, text);
        float x = left + entry.Unknown00;
        float timeX;
        if (entry.Unknown08 & 0x20) {
            int textWidth = font->textExtent("TIME", 0, entry.Unknown0C);
            timeX = x - 50.0f;
            x -= textWidth * 0.5f;
        } else {
            timeX = x;
        }
        gShapeRenderer.setColour(fade, 1.0f, 1.0f, 1.0f);
        font->textShadowed(entry.Unknown0C, timeX, top + entry.Unknown04, text);
        font->textShadowed(entry.Unknown10, x, top + entry.Unknown04 - 24.0f, "TIME");
    }
    if (ShownParts & 0x800) {
        char speed[32];
        char unit[32];
        if (gGameData.Unknown0738) {
            sprintf(speed, "%d", static_cast<int>(boarder->Speed * (0.01f * 0.001f * 3600.0f)));
            sprintf(unit, " km/h");
        } else {
            sprintf(speed, "%d", static_cast<int>(boarder->Speed * 0.022369362f));
            sprintf(unit, " mph");
        }
        const tHUDEntry& entry = hudEntry(27);
        float bounce = getBounceOffset(rider->SpeedBounceTime, 1.5f);
        int textWidth = font->textExtent(speed, 0, entry.Unknown0C + bounce);
        float x = left + entry.Unknown00;
        float drop = font->MaxCharHeight * (entry.Unknown10 + bounce) - font->MaxCharHeight;
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        font->textShadowed(entry.Unknown0C + bounce, x - textWidth, top + entry.Unknown04 - drop, speed);
        font->textShadowed(entry.Unknown10 + bounce, left + entry.Unknown00, top + entry.Unknown04 - drop + 4.0f,
                            unit);
    }
    if ((ShownParts & 0x200200) == 0x200) {
        char count[4];
        count[0] = '/';
        count[1] = '0' + gApplication.getGame()->AI->NumberOfRidersAllocated;
        count[2] = 0;
        const tHUDEntry& entry = hudEntry(3);
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        font->textShadowed(entry.Unknown0C, left + entry.Unknown00, top + entry.Unknown04, count);
    }
    if (ShownParts & 0x400) {
        const tHUDScoreEvent* events =
            reinterpret_cast<const tHUDScoreEvent*>(reinterpret_cast<const char*>(boarder) + 0x8470);
        for (int i = 0; i < 10; i++) {
            const tHUDScoreEvent& event = events[i];
            if (event.Type == 13) {
                float time = event.Time / event.Duration;
                const tHUDEntry& entry = hudEntry(29);
                int left_ = event.Unknown4 - 1;
                float scale = entry.Unknown10 + time * 2.0f;
                float fade = (1.0f - time) * alpha;
                char text[64];
                if (left_ == 1) {
                    sprintf(text, "FINAL LAP");
                } else {
                    sprintf(text, "%d LAPS TO GO", left_);
                }
                int textWidth = font->textExtent(text, 0, scale);
                gShapeRenderer.setColour(fade, 1.0f, 224.0f / 255.0f, 35.0f / 255.0f);
                font->textShadowed(scale, left + entry.Unknown00 - textWidth * 0.5f, top + entry.Unknown04, text);
                break;
            }
        }
    }
    if (ShownParts & 8) {
        const tHUDEntry& entry = hudEntry(23);
        char score[32];
        sprintf(score, "%d", boarder->getRaceStats().Score);
        float x = left + entry.Unknown00;
        if (entry.Unknown08 & 8) {
            x -= font->textExtent("SCORE", 0, entry.Unknown0C);
        }
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        font->textShadowed(entry.Unknown0C, x, top + entry.Unknown04, "SCORE");
        float scale = entry.Unknown10 * rider->PointsScale;
        float scoreX = left + entry.Unknown00;
        if (entry.Unknown08 & 8) {
            scoreX -= font->textExtent(score, 0, scale);
        }
        if (rider->PointsScale == 1.0f) {
            gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        } else {
            gShapeRenderer.setColour(alpha, 0.0f, 1.0f, 0.0f);
        }
        font->textShadowed(scale, scoreX, top + entry.Unknown04 + 18.0f, score);
    }
    if (ShownParts & 0x20000) {
        const tHUDScoreEvent* events =
            reinterpret_cast<const tHUDScoreEvent*>(reinterpret_cast<const char*>(boarder) + 0x8470);
        for (int i = 0; i < 10; i++) {
            const tHUDScoreEvent& event = events[i];
            if (event.Type == 12) {
                const tHUDEntry& entry = hudEntry(22);
                if (event.Unknown4 == 2) {
                    gShapeRenderer.setColour(alpha, 1.0f, 224.0f / 255.0f, 35.0f / 255.0f);
                } else if (event.Unknown4 == 3) {
                    gShapeRenderer.setColour(alpha, 1.0f, 120.0f / 255.0f, 10.0f / 255.0f);
                } else if (event.Unknown4 == 5) {
                    gShapeRenderer.setColour(alpha, 253.0f / 255.0f, 0.0f, 0.0f);
                }
                char combo[4];
                combo[0] = 'X';
                combo[1] = event.Unknown4 + '0';
                combo[2] = 0;
                int textWidth = font->textExtent(combo, 0, entry.Unknown0C);
                font->textShadowed(entry.Unknown0C, left + entry.Unknown00 - textWidth * 0.5f, top + entry.Unknown04,
                                    combo);
                break;
            }
        }
    }
    if (ShownParts & 0x4000) {
        int flags;
        const char* trick = boarder->getScoring()->getShownTrickName(&flags);
        tARGB colour(alpha, 1.0f, 221.0f / 255.0f, 0.0f);
        const tHUDEntry& entry = hudEntry(24);
        if (trick) {
            drawWrappedText(trick, left + entry.Unknown00, top + height - entry.Unknown04, width * 0.5f, entry.Unknown0C,
                          colour, entry.Unknown08);
        }
    }
    if (ShownParts & 0x80000) {
        const tHUDScoreEvent* events =
            reinterpret_cast<const tHUDScoreEvent*>(reinterpret_cast<const char*>(boarder) + 0x8470);
        for (int i = 0; i < 10; i++) {
            const tHUDScoreEvent& event = events[i];
            unsigned short text[32];
            const tHUDEntry* entry;
            float x;
            if (event.Type == 11) {
                float time = event.Time / event.Duration * 2.0f;
                if (!(1.0f < time)) {
                    break;
                }
                entry = &hudEntry(8);
                USTR_asciisprintf(text, "%d seconds", event.Unknown4);
                x = entry->Unknown00;
            } else if (event.Type == 10) {
                float time = event.Time / event.Duration * 2.0f;
                if (!(1.0f < time)) {
                    break;
                }
                entry = &hudEntry(8);
                float fade = (1.0f - (time - 1.0f)) * alpha;
                if (event.Unknown4 < 0) {
                    gShapeRenderer.setColour(fade, 1.0f, 0.0f, 0.0f);
                    text[0] = '-';
                    formatTime(-event.Unknown4, text + 1);
                } else {
                    gShapeRenderer.setColour(fade, 0.0f, 1.0f, 0.0f);
                    text[0] = '+';
                    formatTime(event.Unknown4, text + 1);
                }
                x = entry->Unknown00;
            } else {
                continue;
            }
            x += left;
            int textWidth = font->textExtent(text, 0, entry->Unknown10);
            font->textShadowed(entry->Unknown10, x - textWidth * 0.5f,
                                top + entry->Unknown04 - font->MaxCharHeight * entry->Unknown10 * 0.5f, text);
            break;
        }
    }
    if (ShownParts & 0x100) {
        const tHUDEntry& entry = hudEntry(6);
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        for (int i = 0; i < NumMarkers; i++) {
            float distance = rider->MarkerDistances[i] / 20000.0f;
            if (distance > -1.0f && distance < 1.0f) {
                float offset = distance * 150.0f;
                float fade;
                if (offset > 0.0f) {
                    fade = (EA::Math::fAbs(distance) - 0.25f) * 4.0f;
                } else {
                    fade = (EA::Math::fAbs(distance) - 0.5f) * 2.0f;
                }
                if (fade < 0.0f) {
                    fade = alpha;
                } else if (1.0f < fade) {
                    fade = 0.0f;
                } else {
                    fade = (1.0f - fade) * alpha;
                }
                gShapeRenderer.setColour(fade, 1.0f, 1.0f, 1.0f);
                float y = entry.Unknown04 - font->MaxCharHeight;
                float x = entry.Unknown00;
                switch (MarkerTypes[i]) {
                case 1: {
                    int textWidth = font->textExtent("FINISH", 0, 1.0f);
                    if (0.0f < offset) {
                        offset = 0.0f;
                    }
                    switch (gHUDLayout) {
                    case 0:
                        x -= textWidth * 0.5f;
                        break;
                    case 1:
                        x -= textWidth + 3.0f;
                        break;
                    case 2:
                        x += 3.0f;
                        break;
                    }
                    font->textShadowed(1.0f, x, y + offset, "FINISH");
                    break;
                }
                case 0: {
                    int textWidth = font->textExtent("CHECKPOINT", 0, 1.0f);
                    switch (gHUDLayout) {
                    case 0:
                        x -= textWidth * 0.5f;
                        break;
                    case 1:
                        x -= textWidth + 3.0f;
                        break;
                    case 2:
                        x += 3.0f;
                        break;
                    }
                    font->textShadowed(1.0f, x, y + offset, "CHECKPOINT");
                    break;
                }
                case 2: {
                    int textWidth = font->textExtent("LAP", 0, 1.0f);
                    switch (gHUDLayout) {
                    case 0:
                        x -= textWidth * 0.5f;
                        break;
                    case 1:
                        x -= textWidth + 3.0f;
                        break;
                    case 2:
                        x += 3.0f;
                        break;
                    }
                    font->textShadowed(1.0f, x, y + offset, "LAP");
                    break;
                }
                }
            }
        }
    }
    if (ShownParts & 0x200000) {
        if (gApplication.getGame()->AI->NumberOfRidersAllocated == 1) {
            const tHUDEntry& entry = hudEntry(31);
            char heading[16];
            char name[16];
            char reason[48];
            char needed[16];
            sprintf(heading, "MEDAL");
            switch (rider->Medal) {
            case 3:
                sprintf(name, "GOLD");
                break;
            case 2:
                sprintf(name, "SILVER");
                sprintf(reason, "FOR GOLD");
                sprintf(needed, "%d", Unknown0E8[0]);
                break;
            case 1:
                sprintf(name, "BRONZE");
                sprintf(reason, "FOR SILVER");
                sprintf(needed, "%d", Unknown0E8[1]);
                break;
            case 0:
                sprintf(reason, "FOR BRONZE");
                sprintf(needed, "%d", Unknown0E8[2]);
                break;
            }
            gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
            if (rider->MedalBounceTime != 0.0f) {
                float bounce = getBounceOffset(rider->MedalBounceTime, 0.7f);
                float scale = entry.Unknown0C + bounce;
                font->textShadowed(scale, left + entry.Unknown00,
                                    top + entry.Unknown04 - font->MaxCharHeight * scale, name);
                font->textShadowed(entry.Unknown10 + bounce, left + entry.Unknown00, top + entry.Unknown04, heading);
            } else if (rider->Medal < 3) {
                const tHUDEntry* line;
                if (rider->Medal == 0) {
                    line = &hudEntry(32);
                } else {
                    line = &hudEntry(33);
                }
                font->textShadowed(line->Unknown0C, left + line->Unknown00,
                                    top + line->Unknown04 - font->MaxCharHeight * line->Unknown0C, reason);
                font->textShadowed(line->Unknown10, left + line->Unknown00, top + line->Unknown04, needed);
            }
        }
    }
    cReplay* replay = gApplication.getGame()->Replay;
    if (replay && replay->ReplayError && replay->State == 0 && replay->ShowError > 0) {
        int textWidth = gApplication.getGame()->MenuFont->textExtent(
            LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVReplayFull), 0, 1.0f);
        float x = left + width * 0.5f - textWidth * 0.5f;
        float y = top + height - 30.0f;
        gShapeRenderer.setColour(alpha, 1.0f, 198.0f / 255.0f, 0.0f);
        gApplication.getGame()->MenuFont->textShadowed(
            x, y, LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVReplayFull));
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", selectLayout__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::selectLayout(int index)
{
    switch (gApplication.getGame()->NumViews) {
    case 1:
        gHUDLayout = 0;
        break;
    case 2:
        if (!gApplication.getGame()->getSplitMode()) {
            if (index == 0) {
                gHUDLayout = 1;
            } else if (index == 1) {
                gHUDLayout = 2;
            }
        }
        break;
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", getBounceOffset__11cHUDOverlayff);
#ifdef SKIP_ASM
float cHUDOverlay::getBounceOffset(float time, float scale)
{
    if (time > 0.25f) {
        return 0.0f;
    }
    float angle = time * EA::Math::kPi * 4.0f;
    float size = (1.0f - time) * 0.5f;
    if (size < 0.05f) {
        return 0.0f;
    }
    return fSin(angle) * size * scale;
}
#endif

INCLUDE_ASM("ui/hudoverlay", _GLOBAL_$I$__11cHUDOverlay);

INCLUDE_ASM("ui/hudoverlay", hudSetTextureClamp);
#ifdef SKIP_ASM
// This file's copy of one of cGraphicsMan's inline forwarders.
extern "C" void hudSetTextureClamp(cGraphicsMan* graphics, int value)
{
    gPS2GraphicsMan.SetTextureClamp(value, 1);
}
#endif

INCLUDE_ASM("ui/hudoverlay", hudSetDrawLayer);
#ifdef SKIP_ASM
extern "C" void hudSetDrawLayer(cGraphicsMan* graphics, int layer)
{
    gPS2GraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("ui/hudoverlay", hudSetPixelTest);
#ifdef SKIP_ASM
extern "C" void hudSetPixelTest(cGraphicsMan* graphics, int value, int value2, float f)
{
    gPS2GraphicsMan.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("ui/hudoverlay", hudSetBlendMode);
#ifdef SKIP_ASM
// This file's copy of one of cGraphicsMan's inline forwarders.
extern "C" void hudSetBlendMode(cGraphicsMan* graphics, int value)
{
    gPS2GraphicsMan.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("ui/hudoverlay", setHUDLayout);
#ifdef SKIP_ASM
// The layout in use: set and read (header inlines of the original).
extern "C" void setHUDLayout(cHUDOverlay* hud, int layout)
{
    gHUDLayout = layout;
}
#endif

INCLUDE_ASM("ui/hudoverlay", getHUDLayout);
#ifdef SKIP_ASM
extern "C" int getHUDLayout(cHUDOverlay* hud)
{
    return gHUDLayout;
}
#endif

INCLUDE_ASM("ui/hudoverlay", getHUDEntry);
#ifdef SKIP_ASM
extern "C" tHUDEntry* getHUDEntry(cHUDOverlay* hud, int index)
{
    return &gHUDLayouts[gHUDLayout].Entries[index];
}
#endif

INCLUDE_ASM("ui/hudoverlay", _$_11cHUDOverlay);

INCLUDE_ASM("ui/hudoverlay", hudIsPerView);
#ifdef SKIP_ASM
extern "C" int hudIsPerView(cScreenOverlay* overlay)
{
    return 0;
}
#endif

INCLUDE_ASM("ui/hudoverlay", hudRestoreFlags);
#ifdef SKIP_ASM
// This file's copies of cScreenOverlay's inline virtuals.
extern "C" void hudRestoreFlags(cScreenOverlay* overlay)
{
    overlay->Flags = overlay->SavedFlags;
}
#endif

INCLUDE_ASM("ui/hudoverlay", hudSaveFlags);
#ifdef SKIP_ASM
extern "C" void hudSaveFlags(cScreenOverlay* overlay)
{
    overlay->SavedFlags = overlay->Flags;
}
#endif

INCLUDE_ASM("ui/hudoverlay", hudGetPopFinishOverlay);
#ifdef SKIP_ASM
extern "C" int hudGetPopFinishOverlay(cScreenOverlay* overlay)
{
    return 0;
}
#endif

INCLUDE_ASM("ui/hudoverlay", hudGetRaceResultsOverlay);
#ifdef SKIP_ASM
extern "C" int hudGetRaceResultsOverlay(cScreenOverlay* overlay)
{
    return 0;
}
#endif

INCLUDE_ASM("ui/hudoverlay", hudGetPauseMenuOverlay);
#ifdef SKIP_ASM
extern "C" int hudGetPauseMenuOverlay(cScreenOverlay* overlay)
{
    return 0;
}
#endif

INCLUDE_ASM("ui/hudoverlay", hudGetReplayOverlay);
#ifdef SKIP_ASM
extern "C" int hudGetReplayOverlay(cScreenOverlay* overlay)
{
    return 0;
}
#endif

INCLUDE_ASM("ui/hudoverlay", _$_14cUnknown1BD240);
#ifdef SKIP_ASM
// This file's copy of cScreenOverlay's inline destructor (the table it stores is D_002B6228, that class's). A unit
// cannot give a destructor a second name, so the copy has a class of its own here, as ui/replayoverlay's does.
struct cUnknown1BD240 {
    char Unknown00[0x18];
    virtual ~cUnknown1BD240();
};
cUnknown1BD240::~cUnknown1BD240()
{
}
#endif

INCLUDE_ASM("ui/hudoverlay", hudFreeArray);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete[]).
extern "C" void hudFreeArray(void* block)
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
tHUDTable gHUDLayouts[3] = { 0 };

// The pieces of the boost meter.
tHUDPieceLayout gHUDMeterParts[14] = {
    { 0.2f, 0.75f, 65, 0.0f, 288.0f }, { 0.2f, 0.75f, 65, 0.0f, 2.7e+02f }, { 0.2f, 0.75f, 65, 0.0f, 252.0f },
    { 0.2f, 0.75f, 65, 0.0f, 234.0f }, { 0.2f, 0.75f, 65, 0.0f, 216.0f }, { 0.2f, 0.75f, 65, 0.0f, 198.0f },
    { 0.2f, 0.75f, 64, 0.0f, 1.7e+02f }, { 0.2f, 0.75f, 64, 0.0f, 152.0f }, { 0.2f, 0.75f, 64, 0.0f, 134.0f },
    { 0.2f, 0.75f, 64, 0.0f, 116.0f }, { 0.2f, 0.75f, 64, 0.0f, 98.0f }, { 0.2f, 0.75f, 63, 0.0f, 68.0f },
    { 0.2f, 0.75f, 63, 0.0f, 5e+01f }, { 0.2f, 0.75f, 63, 0.0f, 32.0f },
};
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int gHUDLayout = 0;
#endif
