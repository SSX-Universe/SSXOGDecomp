// The in-race display (SSX Tricky's unit ui/hudoverlay). Drafts under `#if 0` are SSX Tricky's source, to be
// rewritten against this game's layouts.
#include "common.h"

#ifdef SKIP_ASM
#include "ui/hudoverlay.h"
#include "bx/appman.h"
#include "math/eamath.h"
#include "main/game.h"
#include "render/unknown295e90.h"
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

extern cBXAudio* D_002C56E8;

extern tAIUnknownTable D_0027A598;
extern cPathSys D_0028ACF8;
// The layouts of the marker bar's 14 pieces; only the first member is read here.
struct tHUDPieceLayout {
    float Unknown00;
    float Unknown04;
    char Unknown08[0xC];
};
extern tHUDPieceLayout D_00291290[];

float func_00218240(float angle);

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
    return overlay->Unknown178 == 2;
}
static inline bool isLessonRiding(const cLessonMan* man)
{
    return reinterpret_cast<const int*>(man)[3] == 5;
}
void func_001A2650(int time, unsigned short* out); // ui/overlayman
void func_001A2738(const char* text, float x, float y, float width, float scale, const tARGB& colour, int flags);
void func_0019A8F0(unsigned short* dest, const char* format, ...);
extern "C" int func_0025B630(char* out, const char* format, ...); // sprintf
const unsigned short* func_00234E80(cUnknownTextTable* table, int id);
extern int D_002C512C; // the layout in use
// Descriptive name: an entry of the layout in use.
static inline const tHUDEntry& hudEntry(int n)
{
    return D_0028F6F0[D_002C512C].Entries[n];
}
#endif

INCLUDE_ASM("ui/hudoverlay", __11cHUDOverlay);
#ifdef SKIP_ASM
// 99%: retail loads the track before it stores Unknown0FC (and keeps the NumPlayers load out of the delay slot)
cHUDOverlay::cHUDOverlay()
{
    func_001B9A78();
    Unknown594 = D_002852F8.getGame()->Unknown1C->Unknown08;
    Unknown0F4 = 0;
    Unknown0F8 = 0;
    Unknown0FC = 0;
    Unknown100 = 0;
    if (D_0027A598.getRoster()->Track == 4) {
        Unknown0FC = Unknown0F8 = 0x400;
    }
    if (D_0027A598.getRoster()->NumPlayers >= 2) {
        Unknown0F8 |= 0x200;
        Unknown0FC |= 0x300;
    }
    Unknown0F8 |= 0x1000;
    Unknown0FC |= 0x59C0;
    D_0028F6F0[0].Entries[0] = (tHUDEntry){3.2e+02f, 2.4e+02f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[1] = (tHUDEntry){66.0f, 24.0f, 0x8, 1.1f, 1.1f};
    D_0028F6F0[0].Entries[2] = (tHUDEntry){71.0f, 24.0f, 0x0, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[3] = (tHUDEntry){66.0f, 42.0f, 0x0, 1.3f, 1.0f};
    D_0028F6F0[0].Entries[4] = (tHUDEntry){66.0f, 1e+02f, 0x0, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[5] = (tHUDEntry){66.0f, 2.5e+02f, 0x2, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[6] = (tHUDEntry){66.0f, 2.5e+02f, 0x8, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[7] = (tHUDEntry){588.0f, 4.3e+02f, 0x20, 0.8f, 0.8f};
    D_0028F6F0[0].Entries[8] = (tHUDEntry){3.2e+02f, 38.0f, 0x60, 1.0f, 1.5f};
    D_0028F6F0[0].Entries[9] = (tHUDEntry){0.0f, 306.0f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[10] = (tHUDEntry){0.0f, 184.0f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[11] = (tHUDEntry){0.0f, 83.0f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[12] = (tHUDEntry){0.0f, 2.0f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[13] = (tHUDEntry){-3.0f, 0.0f, 0x0, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[14] = (tHUDEntry){-3.0f, 1.5e+02f, 0x2, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[15] = (tHUDEntry){0.0f, 4e+01f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[16] = (tHUDEntry){0.0f, 98.0f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[17] = (tHUDEntry){0.0f, 156.0f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[18] = (tHUDEntry){0.0f, 214.0f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[19] = (tHUDEntry){0.0f, 272.0f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[20] = (tHUDEntry){588.0f, 1e+02f, 0x0, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[21] = (tHUDEntry){3.2e+02f, 8e+01f, 0x60, 1.0f, 2.0f};
    D_0028F6F0[0].Entries[22] = (tHUDEntry){3.2e+02f, 1.1e+02f, 0x20, 2.5f, 2.5f};
    D_0028F6F0[0].Entries[23] = (tHUDEntry){6.2e+02f, 2e+01f, 0x8, 1.2f, 1.5f};
    D_0028F6F0[0].Entries[24] = (tHUDEntry){3.2e+02f, 38.0f, 0x3, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[25] = (tHUDEntry){3.2e+02f, 38.0f, 0x60, 1.0f, 1.3f};
    D_0028F6F0[0].Entries[26] = (tHUDEntry){26.0f, 4.4e+02f, 0x0, 1.5f, 1.2f};
    D_0028F6F0[0].Entries[27] = (tHUDEntry){542.0f, 4.4e+02f, 0x8, 1.5f, 1.2f};
    D_0028F6F0[0].Entries[28] = (tHUDEntry){3.2e+02f, 2.4e+02f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[29] = (tHUDEntry){3.2e+02f, 1.6e+02f, 0x20, 1.3f, 1.3f};
    D_0028F6F0[0].Entries[30] = (tHUDEntry){46.0f, 46.0f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[0].Entries[31] = (tHUDEntry){7e+01f, 5e+01f, 0x20, 1.5f, 1.1f};
    D_0028F6F0[0].Entries[32] = (tHUDEntry){3e+01f, 46.0f, 0x0, 1.0f, 1.8f};
    D_0028F6F0[0].Entries[33] = (tHUDEntry){7e+01f, 46.0f, 0x0, 1.0f, 1.8f};
    D_0028F6F0[0].Entries[34] = (tHUDEntry){3.2e+02f, 2.4e+02f, 0x60, 2.0f, 1.8f};
    D_0028F6F0[0].Entries[35] = (tHUDEntry){3.2e+02f, 2.4e+02f, 0x60, 1.0f, 1.0f};
    D_0028F6F0[1].Entries[0] = (tHUDEntry){3.2e+02f, 2.4e+02f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[1].Entries[1] = (tHUDEntry){274.0f, 24.0f, 0x8, 1.1f, 1.1f};
    D_0028F6F0[1].Entries[2] = (tHUDEntry){279.0f, 24.0f, 0x0, 1.0f, 1.0f};
    D_0028F6F0[1].Entries[3] = (tHUDEntry){274.0f, 42.0f, 0x0, 1.3f, 1.0f};
    D_0028F6F0[1].Entries[4] = (tHUDEntry){317.0f, 0.0f, 0x2, 1.0f, 4.0f};
    D_0028F6F0[1].Entries[5] = (tHUDEntry){0.0f, 0.0f, 0x0, 0.0f, 0.0f};
    D_0028F6F0[1].Entries[6] = (tHUDEntry){317.0f, 2.5e+02f, 0x8, 1.0f, 1.0f};
    D_0028F6F0[1].Entries[7] = (tHUDEntry){38.0f, 426.0f, 0x20, 0.8f, 0.8f};
    D_0028F6F0[1].Entries[8] = (tHUDEntry){1.7e+02f, 38.0f, 0x60, 0.6f, 1.2f};
    D_0028F6F0[1].Entries[9] = (tHUDEntry){0.0f, 306.0f, 0x20, 0.75f, 0.75f};
    D_0028F6F0[1].Entries[10] = (tHUDEntry){0.0f, 184.0f, 0x20, 0.75f, 0.75f};
    D_0028F6F0[1].Entries[11] = (tHUDEntry){0.0f, 83.0f, 0x20, 0.75f, 0.75f};
    D_0028F6F0[1].Entries[12] = (tHUDEntry){0.0f, 2.0f, 0x20, 0.75f, 0.75f};
    D_0028F6F0[1].Entries[13] = (tHUDEntry){-3.0f, 0.0f, 0x0, 0.75f, 1.0f};
    D_0028F6F0[1].Entries[14] = (tHUDEntry){-3.0f, 1.5e+02f, 0x2, 0.75f, 1.0f};
    D_0028F6F0[1].Entries[15] = (tHUDEntry){0.0f, 4e+01f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[1].Entries[16] = (tHUDEntry){0.0f, 98.0f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[1].Entries[17] = (tHUDEntry){0.0f, 156.0f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[1].Entries[18] = (tHUDEntry){0.0f, 214.0f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[1].Entries[19] = (tHUDEntry){0.0f, 272.0f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[1].Entries[20] = (tHUDEntry){36.0f, 1e+02f, 0x0, 0.75f, 1.0f};
    D_0028F6F0[1].Entries[21] = (tHUDEntry){1.6e+02f, 8e+01f, 0x60, 0.75f, 1.5f};
    D_0028F6F0[1].Entries[22] = (tHUDEntry){1.6e+02f, 1.1e+02f, 0x20, 2.0f, 2.0f};
    D_0028F6F0[1].Entries[23] = (tHUDEntry){24.0f, 2e+01f, 0x0, 1.2f, 1.5f};
    D_0028F6F0[1].Entries[24] = (tHUDEntry){1.6e+02f, 7e+01f, 0x3, 1.0f, 1.0f};
    D_0028F6F0[1].Entries[25] = (tHUDEntry){1.6e+02f, 38.0f, 0x60, 1.0f, 1.3f};
    D_0028F6F0[1].Entries[26] = (tHUDEntry){322.0f, 4.4e+02f, 0x20, 1.5f, 1.2f};
    D_0028F6F0[1].Entries[27] = (tHUDEntry){6e+01f, 4.4e+02f, 0x0, 1.5f, 1.2f};
    D_0028F6F0[1].Entries[28] = (tHUDEntry){1.6e+02f, 2.4e+02f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[1].Entries[29] = (tHUDEntry){1.6e+02f, 1.6e+02f, 0x20, 1.3f, 1.3f};
    D_0028F6F0[1].Entries[30] = (tHUDEntry){294.0f, 56.0f, 0x20, 0.5f, 0.5f};
    D_0028F6F0[1].Entries[31] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    D_0028F6F0[1].Entries[32] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    D_0028F6F0[1].Entries[33] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    D_0028F6F0[1].Entries[34] = (tHUDEntry){1.6e+02f, 2.4e+02f, 0x60, 2.0f, 1.8f};
    D_0028F6F0[1].Entries[35] = (tHUDEntry){1.6e+02f, 2.4e+02f, 0x60, 0.75f, 0.75f};
    D_0028F6F0[2].Entries[0] = (tHUDEntry){3.2e+02f, 2.4e+02f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[2].Entries[1] = (tHUDEntry){49.0f, 24.0f, 0x8, 1.1f, 1.1f};
    D_0028F6F0[2].Entries[2] = (tHUDEntry){54.0f, 24.0f, 0x0, 1.0f, 1.0f};
    D_0028F6F0[2].Entries[3] = (tHUDEntry){49.0f, 42.0f, 0x0, 1.3f, 1.0f};
    D_0028F6F0[2].Entries[4] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    D_0028F6F0[2].Entries[5] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    D_0028F6F0[2].Entries[6] = (tHUDEntry){323.0f, 2.5e+02f, 0x0, 1.0f, 1.0f};
    D_0028F6F0[2].Entries[7] = (tHUDEntry){276.0f, 426.0f, 0x20, 0.8f, 0.8f};
    D_0028F6F0[2].Entries[8] = (tHUDEntry){1.6e+02f, 38.0f, 0x60, 0.6f, 1.2f};
    D_0028F6F0[2].Entries[9] = (tHUDEntry){0.0f, 306.0f, 0x20, 0.75f, 0.75f};
    D_0028F6F0[2].Entries[10] = (tHUDEntry){0.0f, 184.0f, 0x20, 0.75f, 0.75f};
    D_0028F6F0[2].Entries[11] = (tHUDEntry){0.0f, 83.0f, 0x20, 0.75f, 0.75f};
    D_0028F6F0[2].Entries[12] = (tHUDEntry){0.0f, 2.0f, 0x20, 0.75f, 0.75f};
    D_0028F6F0[2].Entries[13] = (tHUDEntry){-3.0f, 0.0f, 0x0, 0.75f, 1.0f};
    D_0028F6F0[2].Entries[14] = (tHUDEntry){-3.0f, 1.5e+02f, 0x2, 0.75f, 1.0f};
    D_0028F6F0[2].Entries[15] = (tHUDEntry){0.0f, 4e+01f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[2].Entries[16] = (tHUDEntry){0.0f, 98.0f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[2].Entries[17] = (tHUDEntry){0.0f, 156.0f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[2].Entries[18] = (tHUDEntry){0.0f, 214.0f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[2].Entries[19] = (tHUDEntry){0.0f, 272.0f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[2].Entries[20] = (tHUDEntry){276.0f, 1e+02f, 0x0, 0.75f, 1.0f};
    D_0028F6F0[2].Entries[21] = (tHUDEntry){1.6e+02f, 8e+01f, 0x60, 0.75f, 1.5f};
    D_0028F6F0[2].Entries[22] = (tHUDEntry){1.6e+02f, 1.1e+02f, 0x20, 2.0f, 2.0f};
    D_0028F6F0[2].Entries[23] = (tHUDEntry){296.0f, 2e+01f, 0x8, 1.2f, 1.5f};
    D_0028F6F0[2].Entries[24] = (tHUDEntry){1.6e+02f, 7e+01f, 0x3, 1.0f, 1.0f};
    D_0028F6F0[2].Entries[25] = (tHUDEntry){1.6e+02f, 38.0f, 0x60, 1.0f, 1.3f};
    D_0028F6F0[2].Entries[26] = (tHUDEntry){0.0f, 0.0f, 0x0, 0.0f, 0.0f};
    D_0028F6F0[2].Entries[27] = (tHUDEntry){215.0f, 4.4e+02f, 0x0, 1.5f, 1.2f};
    D_0028F6F0[2].Entries[28] = (tHUDEntry){1.6e+02f, 2.4e+02f, 0x20, 1.0f, 1.0f};
    D_0028F6F0[2].Entries[29] = (tHUDEntry){1.6e+02f, 1.6e+02f, 0x20, 1.3f, 1.3f};
    D_0028F6F0[2].Entries[30] = (tHUDEntry){68.0f, 56.0f, 0x20, 0.5f, 0.5f};
    D_0028F6F0[2].Entries[31] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    D_0028F6F0[2].Entries[32] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    D_0028F6F0[2].Entries[33] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    D_0028F6F0[2].Entries[34] = (tHUDEntry){1.6e+02f, 2.4e+02f, 0x60, 2.0f, 1.8f};
    D_0028F6F0[2].Entries[35] = (tHUDEntry){1.6e+02f, 2.4e+02f, 0x60, 0.75f, 0.75f};

    int track = D_0027A598.getRoster()->Track;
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
    switch (D_0027A598.getRoster()->Mode) {
    case 0:
        break;
    case 1:
    case 6:
        Unknown100 &= ~0x300;
        Unknown0F8 &= ~0x300;
        Unknown0FC &= ~0x300;
        break;
    case 2:
    case 4:
    case 8:
        Unknown0F8 |= 0x82009;
        Unknown0FC |= 0x82009;
        break;
    case 3:
    case 5:
        Unknown100 |= 0x180000;
        Unknown0F8 |= 0x1A2009;
        Unknown0FC |= 0x3A2009;
        break;
    case 7:
        Unknown100 = 0x10000;
        Unknown0F8 = 0x10000;
        Unknown0FC = 0x10000;
        break;
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001B7180__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::func_001B7180(int arg)
{
    func_001B9A78();
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001B7178__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::func_001B7178(int arg)
{
    func_001B9A78();
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001B9A78__11cHUDOverlay);
#ifdef SKIP_ASM
// 97%: retail forms D_0028ACF8's address again where ours keeps it, and swaps two argument registers for it
void cHUDOverlay::func_001B9A78()
{
    NumMarkers = 0;
    for (int i = 0; i < 25; i++) {
        MarkerPositions[i] = 0.0f;
        MarkerTypes[i] = -1;
    }
    MarkerTypes[0] = NumMarkers = 1;
    MarkerPositions[0] = 0.0f;
    int count = 1;
    for (int i = 0; i < D_0028ACF8.NumTrackPaths; i++) {
        ASSERT(i >= 0 && i < D_0028ACF8.NumTrackPaths);
        cEventPath* path = &D_0028ACF8.TrackPaths[i];
        float length = path->Unknown38;
        tPathEventNode* event = path->Events;
        for (int j = 0; j < path->NumEvents; j++, event++) {
            switch (event->Type) {
            case 12:
                if (D_0027A598.getRoster()->Track == 4) {
                    float lapLength = D_0028ACF8.func_0019C4D0()->Unknown38;
                    for (int lap = 0; lap < 3; lap++) {
                        float position = length - event->ParamStart + lap * lapLength;
                        if (!func_001B9F10(position, 0)) {
                            MarkerTypes[count] = 0;
                            MarkerPositions[count] = position;
                            count++;
                        }
                    }
                } else {
                    float position = length - event->ParamStart;
                    if (!func_001B9F10(position, 0)) {
                        MarkerTypes[count] = 0;
                        MarkerPositions[count] = position;
                        count++;
                    }
                }
                break;
            case 13:
                if (D_0027A598.getRoster()->Track == 4) {
                    float lapLength = D_0028ACF8.func_0019C4D0()->Unknown38;
                    for (int lap = 1; lap < 3; lap++) {
                        float position = length - event->ParamStart + lap * lapLength;
                        if (!func_001B9F10(position, 2)) {
                            MarkerTypes[count] = 2;
                            MarkerPositions[count] = position;
                            count++;
                        }
                    }
                } else {
                    float position = length - event->ParamStart;
                    if (!func_001B9F10(position, 2)) {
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
        cBoarder* boarder = D_002852F8.getGame()->Views[i].Unknown14;
        if (boarder) {
            rider->Unknown07C = 0.0f;
            rider->Unknown080 = 0.0f;
            for (int j = 0; j < 14; j++) {
                rider->Pieces[j].Unknown4 = 0;
                rider->Pieces[j].Unknown0 = D_00291290[j].Unknown00;
            }
            rider->Unknown09C = 0;
            rider->Unknown0A0 = 0;
            rider->Unknown000 = 1.0f;
            rider->Unknown084 = 1.0f;
            rider->Unknown08C = 0;
            rider->Unknown090 = 0.0f;
            rider->Unknown094 = 0;
            rider->Unknown098 = 0.0f;
            rider->Unknown088 = 0.0f;
            rider->Unknown0A4 = 0;
            for (int j = 0; j < D_002852F8.getGame()->Unknown1C->Unknown88; j++) {
                rider->Unknown0A8[j] = 0.0f;
            }
            for (int j = 0; j < 25; j++) {
                rider->MarkerDistances[j] = MarkerPositions[j] - boarder->func_0010AF78();
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001B9F10__11cHUDOverlayfi);
#ifdef SKIP_ASM
bool cHUDOverlay::func_001B9F10(float position, int type)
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

INCLUDE_ASM("ui/hudoverlay", func_001B9F68__11cHUDOverlay);
#ifdef SKIP_ASM
void cHUDOverlay::func_001B9F68()
{
    if (D_002852F8.getGame()->func_00187DC8() == 0) {
        Unknown0F4 = Unknown0FC;
    } else if (D_002852F8.getGame()->func_00187DC8() == 1) {
        Unknown0F4 = Unknown0F8;
    } else {
        Unknown0F4 = Unknown100;
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001B7188__11cHUDOverlay);
#ifdef SKIP_ASM
// 99%: register order in the first loop's address, the order of the two loads of the 0x144 test, and one score copy
void cHUDOverlay::func_001B7188()
{
    func_001B9F68();
    if (D_002852F8.getGame()->Unknown38->func_001A3260()) {
        return;
    }
    switch (D_0027A598.getRoster()->Mode) {
    case 1:
    case 2:
    case 4:
    case 6:
        break;
    case 3:
    case 5: {
        int last = EA::Math::floatToInt(Unknown594);
        int time = EA::Math::floatToInt(D_002852F8.getGame()->Unknown1C->Unknown08);
        if (time >= 1 && time <= 10 && time == last - 1) {
            for (int i = 0; i < 4; i++) {
                cBoarder* boarder = D_002852F8.getGame()->Views[i].Unknown14;
                if (boarder && boarder->Unknown418 < 0) {
                    if (time == 10) {
                        D_002C56E8->func_001F20A8();
                    }
                    D_002C56E8->func_001FEB30();
                    break;
                }
            }
        }
        break;
    }
    }
    Unknown594 = EA::Math::floatToInt(D_002852F8.getGame()->Unknown1C->Unknown08);
    for (int i = 0; i < 4; i++) {
        cBoarder* boarder = D_002852F8.getGame()->func_00181D40(i)->Unknown14;
        if (boarder) {
            tHUDRider* rider = &Riders[i];
            int state = boarder->Unknown428;
            rider->Unknown09C = (rider->Unknown09C + 1) % 54;
            rider->Unknown0A0 = 0;
            rider->Unknown0A4 = 0;
            if (state == 0x14 || boarder->Unknown290 == 0) {
                if (rider->Unknown09C >= 0x13) {
                    rider->Unknown0A0 = 1;
                }
            } else {
                rider->Unknown09C = 0;
            }
            int points = boarder->getScoring()->func_00136A70();
            if (points > 0 && points >= rider->Unknown004) {
                float previous = rider->Unknown004;
                rider->Unknown004 = slideTo(rider->Unknown004, points, 50);
                rider->Unknown008 = boarder->getScoring()->func_00136AF0();
                if (Unknown0F4 & 0x2000) {
                    if (rider->Unknown004 % 100 < EA::Math::floatToInt(previous) % 100) {
                        D_002C56E8->func_00202200();
                    }
                }
            } else {
                rider->Unknown004 = 0;
                rider->Unknown008 = 0;
            }
            float shown = rateslide(rider->Unknown07C, boarder->Unknown1C, 0.3f * (1.0f / 60.0f));
            if ((rider->Unknown07C < 1.0f / 3.0f && shown >= 1.0f / 3.0f)
                || (rider->Unknown07C < 2.0f / 3.0f && shown >= 2.0f / 3.0f)
                || (rider->Unknown07C < 1.0f && shown >= 1.0f)) {
                D_002C56E8->func_00200AB0();
            }
            rider->Unknown07C = shown;
            rider->Unknown080 = rateslide(rider->Unknown080, boarder->getScoring()->func_00136A48(),
                                        0.3f * (1.0f / 60.0f));
            float first = rider->Unknown07C;
            float second = rider->Unknown080;
            for (int j = 0; j < 14; j++) {
                float part;
                if (first > 0.0f) {
                    if (!rider->Pieces[j].Unknown4) {
                        D_002C56E8->func_00200AA8(j);
                    }
                    rider->Pieces[j].Unknown4 = 1;
                    part = first / (1.0f / 14.0f);
                } else {
                    rider->Pieces[j].Unknown4 = 0;
                    part = (second + first) / (1.0f / 14.0f);
                }
                part = bracket(0.0f, part, 1.0f);
                rider->Pieces[j].Unknown0 = part * D_00291290[j].Unknown04 + (1.0f - part) * D_00291290[j].Unknown00;
                first -= 1.0f / 14.0f;
            }
            rider->Unknown084 = 1.0f;
            rider->Unknown088 = 0.0f;
            const tHUDScoreEvent* events =
                reinterpret_cast<const tHUDScoreEvent*>(reinterpret_cast<const char*>(boarder) + 0x8470);
            for (int j = 0; j < 10; j++) {
                const tHUDScoreEvent& event = events[j];
                if (event.getType() == 2 || event.getType() == 3) {
                    rider->Unknown084 = func_001BCFF0(event.Time / event.Duration, 0.6f) + 1.0f;
                    rider->Unknown088 = event.Time / event.Duration;
                }
            }
            if (rider->Unknown090 > 0.0f) {
                rider->Unknown090 += 1.0f / 120.0f;
                if (rider->Unknown090 > 1.0f) {
                    rider->Unknown090 = 0.0f;
                }
            }
            if (boarder->Unknown160 >= 3319.4443f) {
                if (!rider->Unknown08C) {
                    rider->Unknown090 = 1.0f / 120.0f;
                    rider->Unknown08C = 1;
                }
            } else {
                rider->Unknown08C = 0;
            }
            float position = boarder->func_001055F8();
            if (boarder->Unknown418 >= 0) {
                position = 0.0f;
            }
            for (int j = 0; j < D_002852F8.getGame()->Unknown1C->Unknown88; j++) {
                float distance = D_002852F8.getGame()->func_00189B78(j)->func_001055F8() - position;
                rider->Unknown0A8[j] -= (rider->Unknown0A8[j] - distance) / 36.0f;
            }
            for (int j = 0; j < NumMarkers; j++) {
                float distance = MarkerPositions[j] - position;
                rider->MarkerDistances[j] -= (rider->MarkerDistances[j] - distance) / 36.0f;
            }
            if (!boarder->Unknown110) {
                if (rider->Unknown000 < 1.0f) {
                    rider->Unknown000 += 1.0f / 180.0f;
                } else {
                    rider->Unknown000 = 1.0f;
                }
            } else {
                rider->Unknown000 = 0.0f;
            }
            if (reinterpret_cast<const int*>(boarder->Unknown464)[0x28 / 4] != boarder->Unknown1B4) {
                rider->Unknown0A4 = 1;
            }
            if (D_0027A598.getRoster()->Mode == 3 || D_0027A598.getRoster()->Mode == 5) {
                const tHUDRunCounts* counts = reinterpret_cast<const tHUDRunCounts*>(
                    reinterpret_cast<const char*>(boarder->getScoring()) + 0x60);
                if (rider->Unknown098 > 0.0f) {
                    rider->Unknown098 += 1.0f / 120.0f;
                    if (rider->Unknown098 > 1.0f) {
                        rider->Unknown098 = 0.0f;
                    }
                } else {
                    int score = counts->Unknown70;
                    if (score >= static_cast<int>(Unknown0E8[0]) && rider->Unknown094 == 2) {
                        rider->Unknown094 = 3;
                        rider->Unknown098 += 1.0f / 120.0f;
                    } else if (score >= static_cast<int>(Unknown0E8[1]) && rider->Unknown094 == 1) {
                        rider->Unknown094 = 2;
                        rider->Unknown098 += 1.0f / 120.0f;
                    } else if (score >= static_cast<int>(Unknown0E8[2]) && rider->Unknown094 == 0) {
                        rider->Unknown094 = 1;
                        rider->Unknown098 += 1.0f / 120.0f;
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001B7198__11cHUDOverlay);
#ifdef SKIP_ASM
void cHUDOverlay::func_001B7198()
{
    if (D_002852F8.getGame()->Unknown38->func_001A36E8()->Flags) {
        return;
    }
    if (isHidingScreen(D_002852F8.getGame()->Unknown38->func_001A3790())) {
        return;
    }
    if (isHidingScreen(D_002852F8.getGame()->Unknown38->func_001A3760())) {
        return;
    }
    if (D_002852F8.getGame()->LessonMan && !isLessonRiding(D_002852F8.getGame()->LessonMan)) {
        return;
    }
    float scaleX = 640.0f / D_002913B0.Unknown240;
    float scaleY = 480.0f / D_002913B0.Unknown244;
    for (int i = 0; i < D_002852F8.getGame()->Unknown298; i++) {
        func_001BCF68(i);
        tGameView* view = &D_002852F8.getGame()->Views[i];
        func_001BAAA8(i, view->Window.Y * scaleY, view->Window.X * scaleX, view->Window.W * scaleX,
                      view->Window.H * scaleY);
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001B7190__11cHUDOverlay);
#ifdef SKIP_ASM
void cHUDOverlay::func_001B7190()
{
    if (D_002852F8.getGame()->Unknown38->func_001A36E8()->Flags) {
        return;
    }
    if (isHidingScreen(D_002852F8.getGame()->Unknown38->func_001A3790())) {
        return;
    }
    if (isHidingScreen(D_002852F8.getGame()->Unknown38->func_001A3760())) {
        return;
    }
    if (D_002852F8.getGame()->LessonMan && !isLessonRiding(D_002852F8.getGame()->LessonMan)) {
        return;
    }
    D_00295E90.func_0011ED18(5);
    float scaleX = 640.0f / D_002913B0.Unknown240;
    float scaleY = 480.0f / D_002913B0.Unknown244;
    for (int i = 0; i < D_002852F8.getGame()->Unknown298; i++) {
        func_001BCF68(i);
        tGameView* view = &D_002852F8.getGame()->Views[i];
        func_001BBE30(i, view->Window.Y * scaleY, view->Window.X * scaleX, view->Window.W * scaleX,
                      view->Window.H * scaleY);
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001BAAA8__11cHUDOverlayiffff);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// 99.4%, see doc/problematic_functions.md
// Draws one view's shapes and the texts of the score events. The panel positions are the layout's, moved by the view's.
void cHUDOverlay::func_001BAAA8(int index, float top, float left, float width, float height)
{
    int layout = D_003381E4;
    cBoarder* boarder = D_00337C58->Unknown730->Views[index].Unknown14;
    tHUDRider* rider = &Riders[index];
    float alpha;
    if (D_00337C58->Unknown730->Unknown38->func_001A77A8() || boarder->Unknown418 >= 0) {
        alpha = 0.5f;
    } else {
        alpha = 1.0f;
    }
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9418(3);
    graphics->func_001E9338(1, 0);
    graphics->func_001E9458(6);
    if (Unknown104 & 0x1000000) {
        int medal = rider->Unknown094;
        if (medal) {
            int shape = medal + 0x26;
            const tHUDEntry& entry = *getEntry(36);
            D_00337FE8.setColour(alpha, 1.0f, 1.0f, 1.0f);
            float scale = entry.ScaleX + func_001BCFF0(rider->Unknown098, 0.7f);
            func_001C0068(shape, left + entry.X, top + entry.Y, entry.Flags, scale, scale);
        }
    }
    if (Unknown104 & 0x1000) {
        float meterAlpha = alpha;
        int layer = graphics->func_001E9448();
        if (rider->Unknown00C[0].Unknown0 == D_00338008[0].Unknown00) {
            meterAlpha = 0.5f;
        }
        const tHUDEntry& meter = *getEntry(14);
        float x = meter.X + left;
        float y = meter.Y + top;
        graphics->func_001E9458(8);
        int last = -1;
        for (int i = 0; i < 14; i++) {
            float size = rider->Unknown00C[i].Unknown0;
            float scale = meter.ScaleX;
            int shape = 0x15;
            D_00337FE8.setColour(meterAlpha, 1.0f, 1.0f, 1.0f);
            if (rider->Unknown00C[i].Unknown4) {
                last = i;
                shape = D_00338008[i].Unknown08;
                scale *= rider->Unknown084;
            }
            func_001C0068(shape, x + D_00338008[i].Unknown0C, y + D_00338008[i].Unknown10, 0x60,
                          scale * size, size);
        }
        graphics->func_001E9458(layer);
        D_00337FE8.setColour(meterAlpha, 1.0f, 1.0f, 1.0f);
        {
            const tHUDEntry& part = *getEntry(15);
            func_001C0068(0x17, x + part.X, y + part.Y, part.Flags, part.ScaleX, part.ScaleY);
        }
        if (Unknown104 & 0x2000) {
            const tHUDEntry& entry = *getEntry(22);
            rider->Unknown0A8 = true;
            float entryX = x + entry.X;
            float entryY = y + entry.Y;
            float time = boarder->Unknown24;
            if (time > 0.0f) {
                float elapsed = 20.0f - time;
                float part;
                if (elapsed < 0.7f) {
                    part = elapsed / 0.7f;
                } else {
                    part = time / 19.3f;
                }
                rider->Unknown0AC = part * 40.0f;
                float speed = (1.0f - rider->Unknown0AC / 40.0f) * 0.15f;
                float spin = rider->Unknown0B0;
                if (boarder->Unknown418 < 0) {
                    rider->Unknown0B0 = spin - speed;
                }
                if (spin <= -3.0f) {
                    spin = 1.0f - EA::Math::fAbs(spin + 3.0f);
                    rider->Unknown0B0 = spin;
                } else if (spin <= -2.0f) {
                    spin = EA::Math::fAbs(spin + 2.0f);
                } else if (spin < -1.0f) {
                    spin = -(spin + 2.0f);
                }
                D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
                D_00337FE8.Colour.A *= meterAlpha;
                func_001C0068(0x25, entryX, entryY - rider->Unknown0AC, entry.Flags, entry.ScaleX * spin, entry.ScaleY);
            } else {
                rider->Unknown0B0 = 1.0f;
                rider->Unknown0AC = 0.0f;
                D_00337FE8.func_0014EEE8(tARGB(0.7f, 1.0f, 1.0f, 1.0f));
                D_00337FE8.Colour.A *= meterAlpha;
                func_001C0068(0x26, entryX, entryY - rider->Unknown0AC, entry.Flags, entry.ScaleX, entry.ScaleY);
            }
        }
        if (Unknown104 & 0x8000) {
            const tHUDEntry& first = *getEntry(23);
            const tHUDEntry& second = *getEntry(22);
            rider->Unknown0C0 = true;
            float entryX = x + first.X + second.X;
            float entryY = y + first.Y + second.Y - rider->Unknown0AC;
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            D_00337FE8.Colour.A *= alpha;
            int count = boarder->Unknown5820.Unknown74.Unknown14;
            for (int i = 0; i < 6; i++) {
                const tHUDEntry& entry = *getEntry(D_00338198[i].Entry);
                if (i < count) {
                    func_001C0068(D_00338198[i].OnShape, entryX + entry.X, entryY + entry.Y, entry.Flags,
                                  entry.ScaleX, entry.ScaleY);
                } else {
                    func_001C0068(D_00338198[i].OffShape, entryX + entry.X, entryY + entry.Y, entry.Flags,
                                  entry.ScaleX, entry.ScaleY);
                }
            }
        } else {
            rider->Unknown0C0 = false;
        }
        if (Unknown104 & 0x4000) {
            if (rider->Unknown088 > 0.0f && !rider->Unknown0C0 && !rider->Unknown0A8) {
                int frame = static_cast<int>(rider->Unknown088 * 14.0f) % 7;
                const tHUDEntry& entry = *getEntry(16);
                float entryX = x + entry.X;
                float entryY = y + entry.Y;
                int layer = graphics->func_001E9448();
                graphics->func_001E9458(8);
                if (D_00338008[last].Unknown08 == 0x12) {
                    D_00337FE8.setColour(1.0f, 246.0f / 255.0f, 56.0f / 255.0f, 36.0f / 255.0f);
                } else if (D_00338008[last].Unknown08 == 0x13) {
                    D_00337FE8.setColour(1.0f, 243.0f / 255.0f, 168.0f / 255.0f, 16.0f / 255.0f);
                } else {
                    D_00337FE8.setColour(1.0f, 251.0f / 255.0f, 251.0f / 255.0f, 86.0f / 255.0f);
                }
                switch (frame) {
                case 5:
                case 6:
                    {
                        const tHUDEntry& part = *getEntry(21);
                        func_001C0068(0x11, entryX + part.X, entryY + part.Y, part.Flags, part.ScaleX, part.ScaleY);
                    }
                case 4:
                    {
                        const tHUDEntry& part = *getEntry(20);
                        func_001C0068(0x10, entryX + part.X, entryY + part.Y, part.Flags, part.ScaleX, part.ScaleY);
                    }
                case 3:
                    {
                        const tHUDEntry& part = *getEntry(19);
                        func_001C0068(0xF, entryX + part.X, entryY + part.Y, part.Flags, part.ScaleX, part.ScaleY);
                    }
                case 2:
                    {
                        const tHUDEntry& part = *getEntry(18);
                        func_001C0068(0xE, entryX + part.X, entryY + part.Y, part.Flags, part.ScaleX, part.ScaleY);
                    }
                case 1:
                    {
                        const tHUDEntry& part = *getEntry(17);
                        func_001C0068(0xD, entryX + part.X, entryY + part.Y, part.Flags, part.ScaleX, part.ScaleY);
                    }
                case 0:
                    break;
                }
                graphics->func_001E9458(layer);
            }
        }
    }
    if (Unknown104 & 0x80) {
        const tHUDEntry& entry = *getEntry(12);
        D_00337FE8.setColour(alpha, 1.0f, 1.0f, 1.0f);
        if (rider->Unknown0A4) {
            func_001C0068(0x18, left + entry.X, top + entry.Y, entry.Flags, entry.ScaleX, entry.ScaleY);
        }
    }
    if (Unknown104 & 0x100) {
        int layer = graphics->func_001E9448();
        float length = D_00337FB8.func_00197EF0()->Unknown38;
        const tHUDEntry& bar = *getEntry(7);
        const tHUDEntry& track = *getEntry(8);
        graphics->func_001E9458(10);
        D_00337FE8.setColour(alpha, 1.0f, 1.0f, 1.0f);
        float x = left + bar.X + track.X;
        float y = top + bar.Y + track.Y;
        if (layout == 0 || layout == 1) {
            func_001C0068(3, x, y, 0x48, track.ScaleX, bar.ScaleY);
        } else {
            func_001C0068(2, x, y, 0x40, bar.ScaleX, bar.ScaleY);
        }
        for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->getNumRiders(); i++) {
            cBoarder* other = D_00337C58->Unknown730->func_001814A8(i);
            if (other != boarder && length > 0.0f) {
                float distance = rider->Unknown0C4[i] / 20000.0f;
                if (other->Unknown374 < 0.0f) {
                    distance = boarder->func_001055F8();
                }
                if (distance > -1.0f && distance < 1.0f) {
                    float offset = distance * 150.0f;
                    float fade = (EA::Math::fAbs(distance) - 0.5f) * 2.0f;
                    if (fade < 0.0f) {
                        fade = alpha;
                    } else {
                        fade = (1.0f - fade) * alpha;
                    }
                    D_00337FE8.setColour(fade, 1.0f, 1.0f, 1.0f);
                    if (other->Unknown464->Unknown65 >= 0) {
                        graphics->func_001E9458(9);
                        if (layout == 2) {
                            func_001C0068(1, x, y + offset, 0x40, bar.ScaleX, bar.ScaleY);
                        } else if (layout == 1) {
                            func_001C0068(4, x, y + offset, 0x48, bar.ScaleX, bar.ScaleY);
                        }
                    } else {
                        graphics->func_001E9458(8);
                        if (layout == 0 || layout == 2) {
                            func_001C0068(5, x, y + offset, 0x40, bar.ScaleX, bar.ScaleY);
                        } else {
                            func_001C0068(6, x, y + offset, 0x48, bar.ScaleX, bar.ScaleY);
                        }
                    }
                }
            }
        }
        graphics->func_001E9458(7);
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
                } else if (fade > 1.0f) {
                    fade = 0.0f;
                } else {
                    fade = (1.0f - fade) * alpha;
                }
                D_00337FE8.setColour(fade, 1.0f, 1.0f, 1.0f);
                int shape = 0;
                switch (MarkerTypes[i]) {
                case 1:
                    if (offset > 0.0f) {
                        offset = 0.0f;
                    }
                    shape = 7;
                    break;
                case 0:
                    shape = 8;
                    break;
                case 2:
                    shape = 8;
                    break;
                }
                float markerX = left + bar.X + track.X;
                float markerY = top + bar.Y + track.Y + offset;
                switch (layout) {
                case 0:
                    func_001C0068(shape, markerX, markerY, 8, bar.ScaleX, bar.ScaleY);
                    func_001C0068(shape, markerX, markerY, 1, bar.ScaleX, bar.ScaleY);
                    break;
                case 1:
                    func_001C0068(shape, markerX, markerY, 8, bar.ScaleX, bar.ScaleY);
                    break;
                case 2:
                    func_001C0068(shape, markerX, markerY, 1, bar.ScaleX, bar.ScaleY);
                    break;
                }
            }
        }
        graphics->func_001E9478(1, 0, 0.08f);
        graphics->func_001E9458(layer);
        D_00337FE8.setColour(alpha, 1.0f, 1.0f, 1.0f);
        const tHUDEntry& end = *getEntry(9);
        if (end.ScaleX > 0.0f) {
            const tHUDEntry& otherEnd = *getEntry(11);
            const tHUDEntry& middle = *getEntry(10);
            float barX = left + bar.X;
            float barY = top + bar.Y;
            func_001C0068(9, barX + end.X, barY + end.Y, end.Flags, end.ScaleX, end.ScaleY);
            func_001C0068(10, barX + middle.X, barY + middle.Y, middle.Flags, middle.ScaleX, middle.ScaleY);
            func_001C0068(9, barX + otherEnd.X, barY + otherEnd.Y, otherEnd.Flags, otherEnd.ScaleX, otherEnd.ScaleY);
        }
        graphics->func_001E9478(1, 2, 0.08f);
    }
    if (D_00337C58->Unknown730->Unknown38->func_001A77F8()) {
        return;
    }
    bool shown = false;
    if (Unknown104 & 0x4000000) {
        for (int i = 0; i < 12; i++) {
            const tRiderScoreEvent& event = boarder->Unknown5820.getEvent(i);
            if (event.Type == 15) {
                char name[32];
                char points[32];
                float textX = width * 0.5f;
                shown = true;
                float nameY = 175.0f;
                float pointsY = 225.0f;
                float scale = 0.94f;
                if (layout != 0) {
                    scale = 0.6f;
                }
                float size = scale;
                float fade = (1.0f - event.Time / event.Duration) * alpha;
                float shift = getFont()->MaxCharHeight * (size - scale) * 0.5f;
                int tier = boarder->Unknown5820.func_00156900(event.getValue());
                if (tier == 2) {
                    func_0017CCF8(name, appText(0xEB3));
                } else if (tier == 3) {
                    func_0017CCF8(name, appText(0xEB4));
                } else if (tier == 4) {
                    func_0017CCF8(name, appText(0xEB5));
                } else if (tier >= 5) {
                    func_0017CCF8(name, appText(0xEB6));
                }
                sprintf(points, "+%d", event.getValue());
                float x = left + textX;
                D_00337FE8.setColour(fade, 0.953f, 0.729f, 0.106f);
                getFont()->func_0019D6E0(size, x, top + nameY - shift, name);
                getFont()->func_0019D6E0(size, x - 15.0f, top + pointsY - shift, points);
            }
        }
    }
    bool shownSecond = false;
    if (Unknown104 & 0x8000000) {
        for (int i = 0; i < 12; i++) {
            const tRiderScoreEvent& event = boarder->Unknown5820.getEvent(i);
            if (event.Type == 16) {
                char name[32];
                char points[32];
                float textX = width * 0.5f;
                shownSecond = true;
                float nameY = 175.0f;
                float pointsY = 225.0f;
                if (shown) {
                    nameY = 275.0f;
                    pointsY = 325.0f;
                }
                float scale = 0.94f;
                if (layout != 0) {
                    scale = 0.6f;
                }
                float size = scale;
                float fade = (1.0f - event.Time / event.Duration) * alpha;
                float shift = getFont()->MaxCharHeight * (size - scale) * 0.5f;
                func_0017CCF8(name, appText(0xE94));
                sprintf(points, "+%d", event.getValue());
                float x = left + textX;
                D_00337FE8.setColour(fade, 0.953f, 0.729f, 0.106f);
                getFont()->func_0019D6E0(size, x, top + nameY - shift, name);
                getFont()->func_0019D6E0(size, x - 15.0f, top + pointsY - shift, points);
            }
        }
    }
    if (Unknown104 & 0x10000000) {
        if (!shown || !shownSecond) {
            for (int i = 0; i < 12; i++) {
                const tRiderScoreEvent& event = boarder->Unknown5820.getEvent(i);
                if (event.Type == 4) {
                    float textX = width * 0.5f;
                    float textY = 210.0f;
                    if (shown || shownSecond) {
                        textY = 300.0f;
                    }
                    float scale = 1.0f;
                    if (layout != 0) {
                        scale = 0.7f;
                    }
                    float x = left + textX;
                    float y = top + textY;
                    D_00337FE8.setColour((1.0f - event.Time / event.Duration) * alpha, 0.953f, 0.729f, 0.106f);
                    getFont()->func_0019D770(scale, x, y, appText(0xE93));
                }
            }
        }
    }
    if (Unknown104 & 0x40000000) {
        const tHUDEntry& entry = *getEntry(52);
        for (int i = 0; i < 12; i++) {
            if (boarder->Unknown5820.getEvent(i).Type == 17) {
                float x = entry.X;
                float y = entry.Y;
                float scale = entry.ScaleX;
                int layer = graphics->func_001E9448();
                graphics->func_001E9458(7);
                D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
                D_00337FE8.Colour.A = alpha;
                func_001C0068(0x35, x, y, 0x60, scale, scale);
                graphics->func_001E9458(layer);
            }
        }
    }
    if (Unknown104 & 0x10000) {
        const tHUDEntry& entry = *getEntry(30);
        if (rider->Unknown008 > 0) {
            float scale = entry.ScaleX;
            if (Unknown104 & 0x2000000) {
                float y = top + entry.Y;
                float x = left + entry.X;
                int layer = graphics->func_001E9448();
                if (rider->Unknown008 < D_00338120[0].Points) {
                    rider->Unknown0B4 = 0;
                    rider->Unknown0B8 = 0.0f;
                }
                tARGB colour;
                int level = func_0019E7A0(rider->Unknown008, &colour);
                if (level != rider->Unknown0B4) {
                    if (rider->Unknown0B8 != 0.0f) {
                        rider->Unknown0BC = D_00337C58->Unknown10 - rider->Unknown0B8 / 0.8f * 18.0f;
                    } else {
                        rider->Unknown0B8 = 0.0f;
                        rider->Unknown0BC = D_00337C58->Unknown10;
                    }
                    rider->Unknown0B4 = level;
                } else {
                    float age = D_00337C58->Unknown10 - rider->Unknown0BC;
                    if (age <= 36.0f) {
                        if (age < 18.0f) {
                            rider->Unknown0B8 = scale * 0.8f * age / 18.0f;
                        } else {
                            rider->Unknown0B8 = scale * 0.8f * (1.0f - (age - 18.0f) / 36.0f);
                        }
                    } else {
                        rider->Unknown0B8 = 0.0f;
                    }
                }
                scale += rider->Unknown0B8;
                D_00337FE8.setColour(alpha, 1.0f, 1.0f, 1.0f);
                graphics->func_001E9458(layer + 2);
                float textWidth = func_001A82E8(this, rider->Unknown008, entry.Flags, x, y, scale, 0.0f);
                graphics->func_001E9458(layer);
                D_00337FE8.setColour(alpha * colour.A, colour.R, colour.G, colour.B);
                float boxHeight = getFont()->MaxCharHeight * scale + scale * 14.0f;
                float endWidth = static_cast<tOverlayRecord*>(func_001C0020(0x38))->ScaleX + boxHeight * 0.37f;
                y -= scale * 7.0f;
                func_001FC728(func_001C0020(0x3A), x, y, textWidth, boxHeight, 0x20, textWidth, 1.0f);
                func_001FC178(func_001C0020(0x38), x - textWidth * 0.5f, y, endWidth, boxHeight, 8);
                func_001FC178(func_001C0020(0x39), x + textWidth * 0.5f, y, endWidth, boxHeight, 0);
            } else {
                D_00337FE8.setColour(alpha, 1.0f, 1.0f, 1.0f);
                func_001A82E8(this, rider->Unknown008, entry.Flags, left + entry.X, top + entry.Y, scale, 0.0f);
            }
        } else {
            rider->Unknown0B4 = -1;
        }
        if (boarder->Unknown418 < 0) {
            for (int i = 0; i < 12; i++) {
                const tRiderScoreEvent& event = boarder->Unknown5820.getEvent(i);
                if (event.getType() == 2 || event.getType() == 3) {
                    float time = event.Time / event.Duration;
                    const tHUDEntry& target = *getEntry(4);
                    float path = time * time + time;
                    float x = left + entry.X + (target.X - entry.X) * path;
                    float scale = 1.0f - time * 0.5f;
                    scale *= rider->Unknown084 * entry.ScaleY * entry.ScaleX;
                    float y = top + entry.Y + (target.Y - entry.Y) * path;
                    float fade = (1.0f - time) * alpha;
                    if (event.getType() == 3) {
                        D_00337FE8.setColour(fade, 1.0f, 0.5f, 0.5f);
                    } else {
                        D_00337FE8.setColour(fade, 1.0f, 1.0f, 1.0f);
                    }
                    int layer = graphics->func_001E9448();
                    if (Unknown104 & 0x2000000) {
                        graphics->func_001E9458(layer + 2);
                    }
                    float textWidth = func_001A82E8(this, event.getValue(), entry.Flags, x, y, scale, 0.0f);
                    if (Unknown104 & 0x2000000) {
                        tARGB colour;
                        graphics->func_001E9458(layer);
                        func_0019E7A0(event.Unknown10, &colour);
                        D_00337FE8.setColour(fade * colour.A, colour.R, colour.G, colour.B);
                        float boxHeight = getFont()->MaxCharHeight * scale + scale * 14.0f;
                        float endWidth = static_cast<tOverlayRecord*>(func_001C0020(0x38))->ScaleX + boxHeight * 0.37f;
                        y -= scale * 7.0f;
                        func_001FC178(func_001C0020(0x3A), x, y, textWidth, boxHeight, 0x20);
                        func_001FC178(func_001C0020(0x38), x - textWidth * 0.5f, y, endWidth, boxHeight, 8);
                        func_001FC178(func_001C0020(0x39), x + textWidth * 0.5f, y, endWidth, boxHeight, 0);
                    }
                } else if (event.getType() == 1) {
                    float time = event.Time / event.Duration;
                    D_00337FE8.setColour((1.0f - time) * alpha, 1.0f, 1.0f, 1.0f);
                    func_001A82E8(this, event.getValue(), entry.Flags, left + entry.X, top + entry.Y, entry.ScaleX, time);
                } else if (event.getType() == 14) {
                    float time = event.Time / event.Duration;
                    const tHUDEntry& target = *getEntry(41);
                    float scale = target.ScaleX + time * 0.75f;
                    float x = left + target.X;
                    float y = top + target.Y;
                    D_00337FE8.setColour((1.0f - time) * alpha, 1.0f, 1.0f, 1.0f);
                    getFont()->func_0019D770(scale, x, y, appText(0xE41));
                }
            }
        }
    }
    if (Unknown104 & 0x400000) {
        for (int i = 0; i < 12; i++) {
            const tRiderScoreEvent& event = boarder->Unknown5820.getEvent(i);
            const tHUDEntry& entry = *getEntry(13);
            if (event.Type == 11) {
                float time = event.Time / event.Duration * 2.0f;
                float x = left + entry.X;
                float y = top + entry.Y;
                if (time < 1.0f) {
                    D_00337FE8.setColour((1.0f - time) * alpha, 0.0f, 1.0f, 1.0f);
                    getFont()->func_0019D770(entry.ScaleX, x, y, appText(0xE59));
                }
            } else if (event.Type == 10) {
                float time = event.Time / event.Duration * 2.0f;
                float x = left + entry.X;
                float y = top + entry.Y;
                if (time < 1.0f) {
                    D_00337FE8.setColour((1.0f - time) * alpha, 1.0f, 1.0f, 1.0f);
                    getFont()->func_0019D770(entry.ScaleX, x, y, appText(0xE40));
                }
            }
        }
    }
    if (Unknown104 & 0x800000) {
        if (!boarder->func_0010A100() && boarder->Unknown418 < 0) {
            float time = D_00337C58->Unknown730->Unknown1C->Unknown08;
            if (time < 11.0f && time > 1.0f) {
                const tHUDEntry& entry = *getEntry(40);
                int seconds = EA::Math::floatToInt(time);
                float part = time - seconds;
                D_00337FE8.setColour(part * alpha, 230.0f / 255.0f, 24.0f / 255.0f, 24.0f / 255.0f);
                func_001A82E8(this, seconds, entry.Flags, left + entry.X, top + entry.Y, entry.ScaleX + (1.0f - part),
                              0.0f);
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001BBE30__11cHUDOverlayiffff);
#ifdef SKIP_ASM
// 80.2%: the frame is 0x10 larger here and the float registers differ from the start; the string literals and float
// constants are the unit's own, and retail's buffers are laid out differently
// The HUD's second layer: one view's texts (time, speed, rider count, laps, score, combo, trick name, score
// events, the progress bar's captions, the medal to beat) and the replay error.
void cHUDOverlay::func_001BBE30(int index, float top, float left, float width, float height)
{
    cFont* font = D_002852F8.getGame()->TitleFont;
    cBoarder* boarder = D_002852F8.getGame()->Views[index].Unknown14;
    tHUDRider* rider = &Riders[index];
    float alpha;
    if (D_002852F8.getGame()->Unknown38->func_001A3210() || boarder->Unknown418 >= 0) {
        alpha = 0.5f;
    } else {
        alpha = 1.0f;
    }
    D_00295E90.func_0011ED18(5);
    if (Unknown0F4 & 1) {
        const tHUDEntry& entry = hudEntry(26);
        float fade = alpha;
        int time = boarder->func_0010AF80();
        if (boarder->Unknown418 >= 0 && D_002C512C == 1) {
            cBoarder* other = D_002852F8.getGame()->Views[1].Unknown14;
            time = other->func_0010AF80();
            if (other->Unknown418 < 0 && !D_002852F8.getGame()->Unknown38->func_001A3210()) {
                fade = 1.0f;
            }
        }
        unsigned short text[32];
        func_001A2650(time, text);
        float x = left + entry.Unknown00;
        float timeX;
        if (entry.Unknown08 & 0x20) {
            int textWidth = font->textExtent("TIME", 0, entry.Unknown0C);
            timeX = x - 50.0f;
            x -= textWidth * 0.5f;
        } else {
            timeX = x;
        }
        D_0028AD30.setColour(fade, 1.0f, 1.0f, 1.0f);
        font->func_001A1578(entry.Unknown0C, timeX, top + entry.Unknown04, text);
        font->func_001A1470(entry.Unknown10, x, top + entry.Unknown04 - 24.0f, "TIME");
    }
    if (Unknown0F4 & 0x800) {
        char speed[32];
        char unit[32];
        if (D_0027A598.Unknown0738) {
            func_0025B630(speed, "%d", static_cast<int>(boarder->Unknown160 * (0.01f * 0.001f * 3600.0f)));
            func_0025B630(unit, " km/h");
        } else {
            func_0025B630(speed, "%d", static_cast<int>(boarder->Unknown160 * 0.022369362f));
            func_0025B630(unit, " mph");
        }
        const tHUDEntry& entry = hudEntry(27);
        float bounce = func_001BCFF0(rider->Unknown090, 1.5f);
        int textWidth = font->textExtent(speed, 0, entry.Unknown0C + bounce);
        float x = left + entry.Unknown00;
        float drop = font->MaxCharHeight * (entry.Unknown10 + bounce) - font->MaxCharHeight;
        D_0028AD30.setColour(alpha, 1.0f, 1.0f, 1.0f);
        font->func_001A1470(entry.Unknown0C + bounce, x - textWidth, top + entry.Unknown04 - drop, speed);
        font->func_001A1470(entry.Unknown10 + bounce, left + entry.Unknown00, top + entry.Unknown04 - drop + 4.0f,
                            unit);
    }
    if ((Unknown0F4 & 0x200200) == 0x200) {
        char count[4];
        count[0] = '/';
        count[1] = '0' + D_002852F8.getGame()->Unknown1C->Unknown88;
        count[2] = 0;
        const tHUDEntry& entry = hudEntry(3);
        D_0028AD30.setColour(alpha, 1.0f, 1.0f, 1.0f);
        font->func_001A1470(entry.Unknown0C, left + entry.Unknown00, top + entry.Unknown04, count);
    }
    if (Unknown0F4 & 0x400) {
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
                    func_0025B630(text, "FINAL LAP");
                } else {
                    func_0025B630(text, "%d LAPS TO GO", left_);
                }
                int textWidth = font->textExtent(text, 0, scale);
                D_0028AD30.setColour(fade, 1.0f, 224.0f / 255.0f, 35.0f / 255.0f);
                font->func_001A1470(scale, left + entry.Unknown00 - textWidth * 0.5f, top + entry.Unknown04, text);
                break;
            }
        }
    }
    if (Unknown0F4 & 8) {
        const tHUDEntry& entry = hudEntry(23);
        char score[32];
        func_0025B630(score, "%d", boarder->getUnknown83D0().Unknown70);
        float x = left + entry.Unknown00;
        if (entry.Unknown08 & 8) {
            x -= font->textExtent("SCORE", 0, entry.Unknown0C);
        }
        D_0028AD30.setColour(alpha, 1.0f, 1.0f, 1.0f);
        font->func_001A1470(entry.Unknown0C, x, top + entry.Unknown04, "SCORE");
        float scale = entry.Unknown10 * rider->Unknown084;
        float scoreX = left + entry.Unknown00;
        if (entry.Unknown08 & 8) {
            scoreX -= font->textExtent(score, 0, scale);
        }
        if (rider->Unknown084 == 1.0f) {
            D_0028AD30.setColour(alpha, 1.0f, 1.0f, 1.0f);
        } else {
            D_0028AD30.setColour(alpha, 0.0f, 1.0f, 0.0f);
        }
        font->func_001A1470(scale, scoreX, top + entry.Unknown04 + 18.0f, score);
    }
    if (Unknown0F4 & 0x20000) {
        const tHUDScoreEvent* events =
            reinterpret_cast<const tHUDScoreEvent*>(reinterpret_cast<const char*>(boarder) + 0x8470);
        for (int i = 0; i < 10; i++) {
            const tHUDScoreEvent& event = events[i];
            if (event.Type == 12) {
                const tHUDEntry& entry = hudEntry(22);
                if (event.Unknown4 == 2) {
                    D_0028AD30.setColour(alpha, 1.0f, 224.0f / 255.0f, 35.0f / 255.0f);
                } else if (event.Unknown4 == 3) {
                    D_0028AD30.setColour(alpha, 1.0f, 120.0f / 255.0f, 10.0f / 255.0f);
                } else if (event.Unknown4 == 5) {
                    D_0028AD30.setColour(alpha, 253.0f / 255.0f, 0.0f, 0.0f);
                }
                char combo[4];
                combo[0] = 'X';
                combo[1] = event.Unknown4 + '0';
                combo[2] = 0;
                int textWidth = font->textExtent(combo, 0, entry.Unknown0C);
                font->func_001A1470(entry.Unknown0C, left + entry.Unknown00 - textWidth * 0.5f, top + entry.Unknown04,
                                    combo);
                break;
            }
        }
    }
    if (Unknown0F4 & 0x4000) {
        int flags;
        const char* trick = boarder->getScoring()->func_00136B58(&flags);
        tARGB colour(alpha, 1.0f, 221.0f / 255.0f, 0.0f);
        const tHUDEntry& entry = hudEntry(24);
        if (trick) {
            func_001A2738(trick, left + entry.Unknown00, top + height - entry.Unknown04, width * 0.5f, entry.Unknown0C,
                          colour, entry.Unknown08);
        }
    }
    if (Unknown0F4 & 0x80000) {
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
                func_0019A8F0(text, "%d seconds", event.Unknown4);
                x = entry->Unknown00;
            } else if (event.Type == 10) {
                float time = event.Time / event.Duration * 2.0f;
                if (!(1.0f < time)) {
                    break;
                }
                entry = &hudEntry(8);
                float fade = (1.0f - (time - 1.0f)) * alpha;
                if (event.Unknown4 < 0) {
                    D_0028AD30.setColour(fade, 1.0f, 0.0f, 0.0f);
                    text[0] = '-';
                    func_001A2650(-event.Unknown4, text + 1);
                } else {
                    D_0028AD30.setColour(fade, 0.0f, 1.0f, 0.0f);
                    text[0] = '+';
                    func_001A2650(event.Unknown4, text + 1);
                }
                x = entry->Unknown00;
            } else {
                continue;
            }
            x += left;
            int textWidth = font->textExtent(text, 0, entry->Unknown10);
            font->func_001A1578(entry->Unknown10, x - textWidth * 0.5f,
                                top + entry->Unknown04 - font->MaxCharHeight * entry->Unknown10 * 0.5f, text);
            break;
        }
    }
    if (Unknown0F4 & 0x100) {
        const tHUDEntry& entry = hudEntry(6);
        D_0028AD30.setColour(alpha, 1.0f, 1.0f, 1.0f);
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
                D_0028AD30.setColour(fade, 1.0f, 1.0f, 1.0f);
                float y = entry.Unknown04 - font->MaxCharHeight;
                float x = entry.Unknown00;
                switch (MarkerTypes[i]) {
                case 1: {
                    int textWidth = font->textExtent("FINISH", 0, 1.0f);
                    if (0.0f < offset) {
                        offset = 0.0f;
                    }
                    switch (D_002C512C) {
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
                    font->func_001A1470(1.0f, x, y + offset, "FINISH");
                    break;
                }
                case 0: {
                    int textWidth = font->textExtent("CHECKPOINT", 0, 1.0f);
                    switch (D_002C512C) {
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
                    font->func_001A1470(1.0f, x, y + offset, "CHECKPOINT");
                    break;
                }
                case 2: {
                    int textWidth = font->textExtent("LAP", 0, 1.0f);
                    switch (D_002C512C) {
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
                    font->func_001A1470(1.0f, x, y + offset, "LAP");
                    break;
                }
                }
            }
        }
    }
    if (Unknown0F4 & 0x200000) {
        if (D_002852F8.getGame()->Unknown1C->Unknown88 == 1) {
            const tHUDEntry& entry = hudEntry(31);
            char heading[16];
            char name[16];
            char reason[48];
            char needed[16];
            func_0025B630(heading, "MEDAL");
            switch (rider->Unknown094) {
            case 3:
                func_0025B630(name, "GOLD");
                break;
            case 2:
                func_0025B630(name, "SILVER");
                func_0025B630(reason, "FOR GOLD");
                func_0025B630(needed, "%d", Unknown0E8[0]);
                break;
            case 1:
                func_0025B630(name, "BRONZE");
                func_0025B630(reason, "FOR SILVER");
                func_0025B630(needed, "%d", Unknown0E8[1]);
                break;
            case 0:
                func_0025B630(reason, "FOR BRONZE");
                func_0025B630(needed, "%d", Unknown0E8[2]);
                break;
            }
            D_0028AD30.setColour(alpha, 1.0f, 1.0f, 1.0f);
            if (rider->Unknown098 != 0.0f) {
                float bounce = func_001BCFF0(rider->Unknown098, 0.7f);
                float scale = entry.Unknown0C + bounce;
                font->func_001A1470(scale, left + entry.Unknown00,
                                    top + entry.Unknown04 - font->MaxCharHeight * scale, name);
                font->func_001A1470(entry.Unknown10 + bounce, left + entry.Unknown00, top + entry.Unknown04, heading);
            } else if (rider->Unknown094 < 3) {
                const tHUDEntry* line;
                if (rider->Unknown094 == 0) {
                    line = &hudEntry(32);
                } else {
                    line = &hudEntry(33);
                }
                font->func_001A1470(line->Unknown0C, left + line->Unknown00,
                                    top + line->Unknown04 - font->MaxCharHeight * line->Unknown0C, reason);
                font->func_001A1470(line->Unknown10, left + line->Unknown00, top + line->Unknown04, needed);
            }
        }
    }
    cReplay* replay = D_002852F8.getGame()->Unknown40;
    if (replay && replay->ReplayError && replay->State == 0 && replay->ShowError > 0) {
        int textWidth = D_002852F8.getGame()->MenuFont->textExtent(
            func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0xDB), 0, 1.0f);
        float x = left + width * 0.5f - textWidth * 0.5f;
        float y = top + height - 30.0f;
        D_0028AD30.setColour(alpha, 1.0f, 198.0f / 255.0f, 0.0f);
        D_002852F8.getGame()->MenuFont->func_001A1368(
            x, y, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0xDB));
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001BCF68__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::func_001BCF68(int index)
{
    switch (D_002852F8.getGame()->Unknown298) {
    case 1:
        D_002C512C = 0;
        break;
    case 2:
        if (!D_002852F8.getGame()->func_00188090()) {
            if (index == 0) {
                D_002C512C = 1;
            } else if (index == 1) {
                D_002C512C = 2;
            }
        }
        break;
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001BCFF0__11cHUDOverlayff);
#ifdef SKIP_ASM
float cHUDOverlay::func_001BCFF0(float time, float scale)
{
    if (time > 0.25f) {
        return 0.0f;
    }
    float angle = time * EA::Math::kPi * 4.0f;
    float size = (1.0f - time) * 0.5f;
    if (size < 0.05f) {
        return 0.0f;
    }
    return func_00218240(angle) * size * scale;
}
#endif

INCLUDE_ASM("ui/hudoverlay", _GLOBAL_$I$__11cHUDOverlay);

INCLUDE_ASM("ui/hudoverlay", func_001BD168);
#ifdef SKIP_ASM
// This file's copy of one of cUnknown295E90's inline forwarders.
extern "C" void func_001BD168(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5198(value, 1);
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001BD178);
#ifdef SKIP_ASM
extern "C" void func_001BD178(cUnknown295E90* graphics, int layer)
{
    D_002913B0.func_001C52E8(layer);
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001BD188);
#ifdef SKIP_ASM
extern "C" void func_001BD188(cUnknown295E90* graphics, int value, int value2, float f)
{
    D_002913B0.func_001C5238(value, value2, f, 1);
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001BD198);
#ifdef SKIP_ASM
// This file's copy of one of cUnknown295E90's inline forwarders.
extern "C" void func_001BD198(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001BD1A8);
#ifdef SKIP_ASM
// The layout in use: set and read (header inlines of the original).
extern "C" void func_001BD1A8(cHUDOverlay* hud, int layout)
{
    D_002C512C = layout;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001BD1B0);
#ifdef SKIP_ASM
extern "C" int func_001BD1B0(cHUDOverlay* hud)
{
    return D_002C512C;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001BD1B8);
#ifdef SKIP_ASM
extern "C" tHUDEntry* func_001BD1B8(cHUDOverlay* hud, int index)
{
    return &D_0028F6F0[D_002C512C].Entries[index];
}
#endif

INCLUDE_ASM("ui/hudoverlay", _$_11cHUDOverlay);

INCLUDE_ASM("ui/hudoverlay", func_001BD1F8);
#ifdef SKIP_ASM
extern "C" int func_001BD1F8(cScreenOverlay* overlay)
{
    return 0;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001BD200);
#ifdef SKIP_ASM
// This file's copies of cScreenOverlay's inline virtuals.
extern "C" void func_001BD200(cScreenOverlay* overlay)
{
    overlay->Flags = overlay->Unknown14;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001BD210);
#ifdef SKIP_ASM
extern "C" void func_001BD210(cScreenOverlay* overlay)
{
    overlay->Unknown14 = overlay->Flags;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001BD220);
#ifdef SKIP_ASM
extern "C" int func_001BD220(cScreenOverlay* overlay)
{
    return 0;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001BD228);
#ifdef SKIP_ASM
extern "C" int func_001BD228(cScreenOverlay* overlay)
{
    return 0;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001BD230);
#ifdef SKIP_ASM
extern "C" int func_001BD230(cScreenOverlay* overlay)
{
    return 0;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001BD238);
#ifdef SKIP_ASM
extern "C" int func_001BD238(cScreenOverlay* overlay)
{
    return 0;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001BD240);

INCLUDE_ASM("ui/hudoverlay", func_001BD268);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete[]).
extern "C" void func_001BD268(void* block)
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
