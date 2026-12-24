#include "common.h"
#ifdef SKIP_ASM
#include "math/eamath.h"
#include "util/debugmenu.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "main/game.h"
#include "render/unknown295e90.h"
#include "replay/replay.h"
#include "sound/bxaudio.h"
#include "ui/overlaytextcolours.h"

// This game's debug menus. SSX Tricky's _Unknown/tu_00186BB0 has the same six classes, but most of their members
// and what they change differ, so the functions are written from this game's code.

extern cMenuSys D_0028ABE0;
extern char D_0028ABC0[]; // the caption of the debug menu's second line
struct tUnknown27A598;
extern tUnknown27A598 D_0027A598; // the game's data (SSX Tricky's D_0032B390)

void func_0018DB98(const char* format, ...); // an empty log function; this file's copy
void func_00188F68(cGame* game);
extern "C" {
int func_0025B630(char* out, const char* format, ...); // sprintf
// Not named yet, in units that are not split.
void func_001839D0(cApplication* application, int value);
void func_001C3160(cUnknown2913B0* state, int mode); // sets the display mode
void func_00152DF8(tUnknown27A598* data);
void func_001A32B0(cOverlayMan* overlays, int id, int value);
void* func_001A36E8(cOverlayMan* overlays);
void func_001E5608(void* object, int value);
void func_001FD358(cBXAudio* audio);
void func_001FD3C8(cBXAudio* audio);
void func_001FD400(cBXAudio* audio);
void func_001FAC48(cBXAudio* audio, float volume);
void func_001FACA0(cBXAudio* audio, float volume);
void func_001FAD00(cBXAudio* audio, float volume);
void func_001FCDA0(cBXAudio* audio);
}

static const tCFMEnumTag StereoModeNames[] = { // descriptive name
    { "Mono", 0 },
    { "Stereo", 1 },
    { "3D", 2 },
};
static const tCFMEnumTag LanguageNames[] = { // descriptive name
    { "English", 0 },
    { "German", 1 },
    { "French", 2 },
    { "Japanese", 3 },
};
static const tCFMEnumTag PresetNames[] = { // descriptive name
    { "Tasty Mix", 0 },
    { "Music/SFX Only", 1 },
    { "Speech/SFX Only", 2 },
    { "SFX Only", 3 },
    { "Music Only", 4 },
    { "No Sound", 5 },
};

// Descriptive names: inlines of the original, inferred from the assertion and the repeated code.
static inline const char* getDisplayModeName(cUnknown2913B0* state, int mode)
{
    ASSERT(mode >= 0 && mode < state->NumDisplayModes);
    return state->DisplayModes[mode].Name;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", __15cResolutionMenu);
#ifdef SKIP_ASM
cResolutionMenu::cResolutionMenu()
    : Title("Resolution Menu"), Space(10)
{
    addItem(&Title, -1);
    addItem(&Space, -1);
    for (int i = 0; i < D_002913B0.NumDisplayModes; i++) {
        const char* name = getDisplayModeName(&D_002913B0, i);
        cCommandMenuItem* item = &Modes[i];
        item->ID = i;
        item->setCaption(name);
        addItem(item, -1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", onGainFocus__15cResolutionMenuP8cMenuSys);
#ifdef SKIP_ASM
void cResolutionMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
    int mode = D_002913B0.DisplayMode;
    for (int i = 0; i < NumItems; i++) {
        if (Items[i]->canHaveFocus() && Items[i]->ID == mode) {
            setFocus(i);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", onCommand__15cResolutionMenuP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cResolutionMenu::onCommand(cMenuItem* item, int command)
{
    func_001839D0(&D_002852F8, 0);
    func_001C3160(&D_002913B0, item->ID);
    func_00188F68(D_002852F8.getGame());
    func_001839D0(&D_002852F8, 1);
    return MIR_PopMenu;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", __18cRenderOptionsMenu);
#ifdef SKIP_ASM
cRenderOptionsMenu::cRenderOptionsMenu()
    : Title("Render Options"), Space(10), BezierItem(&BezierMenu, "Bezier Options"),
      DynamicLODItem(0, &DynamicLOD, "Dynamic LOD", "On", "Off"), SnowFallItem(1, &SnowFall, "Snow fall:", "On", "Off"),
      SplitScreenItem(2, &SplitScreen, "Split Screen Mode:", "Horz", "Vert"),
      BrightnessItem(3, &Brightness, 0.5f, 2.0f, "Screen Brightness:"),
      AspectRatioItem(4, &AspectRatio, "Aspect Ratio:", "16/9", "4/3"),
      WideScreenItem(5, &WideScreen, "WideScreen:", "On", "Off"), ResolutionItem(&ResolutionMenu, "Resolution")
{
    DynamicLOD = D_002852F8.getGame()->DynamicLOD;
    SnowFall = D_002852F8.getGame()->Unknown74;
    SplitScreen = true;
    Brightness = D_002913B0.Brightness;
    if (D_002913B0.Unknown13C4 == 1) {
        AspectRatio = true;
    } else {
        AspectRatio = false;
    }
    WideScreen = false;
    addItem(&Title, -1);
    addItem(&Space, -1);
    addItem(&ResolutionItem, -1);
    addItem(&BezierItem, -1);
    addItem(&DynamicLODItem, -1);
    addItem(&SnowFallItem, -1);
    if (D_002852F8.getGame()->Unknown298 == 2) {
        addItem(&SplitScreenItem, -1);
    }
    addItem(&BrightnessItem, -1);
    addItem(&AspectRatioItem, -1);
    addItem(&WideScreenItem, -1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", onChange__18cRenderOptionsMenuP9cMenuItem);
#ifdef SKIP_ASM
// 90.8%: retail builds the saved colour at sp+0x10 and copies it to sp+0; here it is built in place.
// Descriptive names: inlines of the original, inferred from the repeated code. The draw state's colour is read
// before the brightness is set and put back after it.
static inline tRGB getStateColour(cUnknown2913B0* state)
{
    return tRGB(state->Unknown22C[0] * (1.0f / 128.0f), state->Unknown22C[1] * (1.0f / 128.0f),
                state->Unknown22C[2] * (1.0f / 128.0f));
}
static inline void setStateColour(cUnknown2913B0* state, tRGB colour)
{
    state->Unknown22C[0] = static_cast<unsigned int>(bracket(0.0f, colour.R, 1.0f) * 128.0f);
    state->Unknown22C[1] = static_cast<unsigned int>(bracket(0.0f, colour.G, 1.0f) * 128.0f);
    state->Unknown22C[2] = static_cast<unsigned int>(bracket(0.0f, colour.B, 1.0f) * 128.0f);
}

void cRenderOptionsMenu::onChange(cMenuItem* item)
{
    switch (item->ID) {
    case 0:
        D_002852F8.getGame()->DynamicLOD = DynamicLOD;
        break;
    case 1:
        D_002852F8.getGame()->Unknown74 = SnowFall;
        break;
    case 2:
        D_002852F8.getGame()->Unknown29C = SplitScreen;
        func_00188F68(D_002852F8.getGame());
        break;
    case 3: {
        tRGB colour = getStateColour(&D_002913B0);
        D_002913B0.Brightness = bracket(0.0f, Brightness, 2.0f);
        D_002852F8.getGame()->func_00187E10(Brightness);
        setStateColour(&D_002913B0, colour);
        break;
    }
    case 4:
        if (AspectRatio) {
            D_002913B0.Unknown13C4 = 1;
        } else {
            D_002913B0.Unknown13C4 = 0;
        }
        break;
    case 5:
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", __18cBezierOptionsMenu);
#ifdef SKIP_ASM
cBezierOptionsMenu::cBezierOptionsMenu()
    : Title("Bezier Options"), Space(10), WireModeItem(0, &WireMode, "Wire Mode", "On", "Off"),
      LightMapsItem(1, &LightMaps, "Light Maps", "On", "Off"), NearLODItem(2, &NearLOD, 0.0f, 500.0f, "Near LOD"),
      FarLODItem(3, &FarLOD, 0.0f, 1000.0f, "Far LOD"), FarDistItem(4, &FarDist, 100.0f, 500000.0f, "Far Dist"),
      TesselateItem(5, &Tesselate, "Tesselate", "On", "Off")
{
    WireMode = D_002852F8.Unknown6D8->WireMode;
    LightMaps = false;
    NearLOD = D_002852F8.Unknown6D8->NearLOD;
    FarLOD = D_002852F8.Unknown6D8->FarLOD;
    FarDist = D_002852F8.Unknown6D8->FarDist;
    Tesselate = D_002852F8.Unknown6D8->Tesselate;
    addItem(&Title, -1);
    addItem(&Space, -1);
    addItem(&WireModeItem, -1);
    addItem(&LightMapsItem, -1);
    addItem(&NearLODItem, -1);
    addItem(&FarLODItem, -1);
    addItem(&FarDistItem, -1);
    addItem(&TesselateItem, -1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", onChange__18cBezierOptionsMenuP9cMenuItem);
#ifdef SKIP_ASM
void cBezierOptionsMenu::onChange(cMenuItem* item)
{
    switch (item->ID) {
    case 0:
        D_002852F8.Unknown6D8->WireMode = WireMode;
        break;
    case 1:
        LightMaps = false;
        break;
    case 2:
        D_002852F8.Unknown6D8->NearLOD = NearLOD;
        break;
    case 3:
        D_002852F8.Unknown6D8->FarLOD = FarLOD;
        break;
    case 4:
        D_002852F8.Unknown6D8->FarDist = FarDist;
        break;
    case 5:
        D_002852F8.Unknown6D8->Tesselate = Tesselate;
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", __16cGameOptionsMenu);
#ifdef SKIP_ASM
cGameOptionsMenu::cGameOptionsMenu()
    : Title("Game Options"), Space(10), GameRateItem(-1, &D_002852F8.Unknown6E0, 0.01f, 1.0f, "Game Rate:"),
      AIPausedItem(0, &AIPaused, "AI Paused:", "On", "Off"), EndRankItem(1, &EndRank, 1, 6, "End Race: User Rank"),
      EndGameItem(2, "Force End Game", 0)
{
    AIPaused = D_002852F8.getGame()->func_00187CE8();
    EndRank = 1;
    EndRankItem.setMinMax(1, D_002852F8.getGame()->Unknown1C->Unknown88);
    addItem(&Title, -1);
    addItem(&Space, -1);
    addItem(&GameRateItem, -1);
    addItem(&AIPausedItem, -1);
    addItem(&EndRankItem, -1);
    addItem(&EndGameItem, -1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", onCommand__16cGameOptionsMenuP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cGameOptionsMenu::onCommand(cMenuItem* item, int command)
{
    if (item->ID == 2) {
        D_002852F8.getGame()->Unknown1C->func_00111738(EndRank - 1);
        return MIR_ExitMenu;
    }
    return MIR_Null;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", onChange__16cGameOptionsMenuP9cMenuItem);
#ifdef SKIP_ASM
void cGameOptionsMenu::onChange(cMenuItem* item)
{
    if (item->ID == 0) {
        D_002852F8.getGame()->Unknown48 = AIPaused;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", __10cDebugMenu);
#ifdef SKIP_ASM
cDebugMenu::cDebugMenu()
    : Title("BX Debug Menu"), NameItem(D_0028ABC0), Space(10), ReturnItem("Return To Race"),
      ReplayItem(2, "Instant Replay", 0), RestartItem(1, "Restart Race", 0), RenderItem(&RenderMenu, "Render Options"),
      GameItem(&GameMenu, "Game Options"), SoundItem(&SoundMenu, "Sound Options"), ExitItem(0, "Exit the Game", 0)
{
    func_0025B630(D_0028ABC0, "BX(%2.2f) Data(%2.2f)", 0.21f, 9.71f);
    NameItem.setCaption(D_0028ABC0);
    addItem(&Title, -1);
    addItem(&NameItem, -1);
    addItem(&Space, -1);
    addItem(&ReturnItem, -1);
    if (D_002852F8.getGame()->Unknown40) {
        addItem(&ReplayItem, -1);
    }
    addItem(&RestartItem, -1);
    addItem(&RenderItem, -1);
    addItem(&GameItem, -1);
    addItem(&SoundItem, -1);
    addItem(&ExitItem, -1);
    func_0018CF28();
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", func_0018CF28__10cDebugMenu);
#ifdef SKIP_ASM
void cDebugMenu::func_0018CF28()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", onCommand__10cDebugMenuP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cDebugMenu::onCommand(cMenuItem* item, int command)
{
    switch (item->ID) {
    case 0:
        D_002852F8.getGame()->Unknown54 = true;
        func_00152DF8(&D_0027A598);
        return MIR_PopMenu;
    case 1:
        D_002852F8.getGame()->func_00189640();
        return MIR_PopMenu;
    case 2:
        D_0028ABE0.activate(0);
        func_001A32B0(D_002852F8.getGame()->Unknown38, 9, -1);
        func_001E5608(func_001A36E8(D_002852F8.getGame()->Unknown38), 1);
        return MIR_Null;
    }
    return MIR_Null;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", onGainFocus__10cDebugMenuP8cMenuSys);
#ifdef SKIP_ASM
void cDebugMenu::onGainFocus(cMenuSys* menuSys)
{
    func_001FD358(D_002C56E8);
    func_001FD3C8(D_002C56E8);
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", onLoseFocus__10cDebugMenu);
#ifdef SKIP_ASM
void cDebugMenu::onLoseFocus()
{
    if (!MenuSys->MenuDepth && !D_002852F8.getGame()->Unknown54) {
        func_0018DB98("Resume\n");
        func_001FD400(D_002C56E8);
    }
    if (D_002852F8.getGame()->Unknown40 && D_002852F8.getGame()->Unknown40->Loaded) {
        func_001A32B0(D_002852F8.getGame()->Unknown38, 9, -1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", __16cSoundVolumeMenu);
#ifdef SKIP_ASM
cSoundVolumeMenu::cSoundVolumeMenu()
    : MusicVolumeItem(0, &MusicVolume, 0, 11, "Music Volume"), SFXVolumeItem(1, &SFXVolume, 0, 11, "SFX Volume"),
      PAVolumeItem(2, &PAVolume, 0, 11, "PA Volume"), MCVolumeItem(3, &MCVolume, 0, 11, "MC Volume"),
      SpeechVolumeItem(4, &SpeechVolume, 0, 11, "Character Speech Volume"),
      DSPVolumeItem(5, &DSPVolume, 0, 11, "DSP Volume"), BassVolumeItem(6, &BassVolume, 0, 11, "Bass Volume"),
      MasterVolumeItem(7, &MasterVolume, 0, 11, "Master Volume"),
      StereoModeItem(8, &StereoMode, "Stereo Mode", 3, StereoModeNames),
      PresetItem(9, &Preset, "Presets", 6, PresetNames), LanguageItem(10, &Language, "Language", 4, LanguageNames),
      SongItem(11)
{
    Preset = D_002C56E8->Unknown8B6D4;
    MasterVolume = static_cast<int>(D_002C56E8->Unknown8B6D8);
    MusicVolume = static_cast<int>(D_002C56E8->Unknown8B6DC);
    SFXVolume = static_cast<int>(D_002C56E8->Unknown8B6E4);
    PAVolume = static_cast<int>(D_002C56E8->Unknown8B6E0);
    func_0018D378();
    addItem(&MasterVolumeItem, -1);
    addItem(&MusicVolumeItem, -1);
    addItem(&SFXVolumeItem, -1);
    addItem(&PAVolumeItem, -1);
    addItem(&PresetItem, -1);
    addItem(&SongItem, -1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", func_0018D378__16cSoundVolumeMenu);
#ifdef SKIP_ASM
void cSoundVolumeMenu::func_0018D378()
{
    int count = D_002C56E8->func_00207178();
    for (int i = 0; i < count; i++) {
        Songs[i].Text = D_002C56E8->SongNames[D_002C56E8->CurrentSong];
        Songs[i].Value = i;
        D_002C56E8->func_00207268();
    }
    Song = 0;
    D_002C56E8->func_002071B8(0);
    SongItem.setEnumTags(count, Songs);
    SongItem.setEnum(&Song);
    SongItem.setCaption("Music Selection");
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", input__16cSoundVolumeMenu);
#ifdef SKIP_ASM
tMIR cSoundVolumeMenu::input()
{
    tMIR result = cMenu::input();
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", onChange__16cSoundVolumeMenuP9cMenuItem);
#ifdef SKIP_ASM
void cSoundVolumeMenu::onChange(cMenuItem* item)
{
    switch (item->ID) {
    case 7:
        D_002C56E8->func_001FABC8(bracket(0.0f, MasterVolume * (1.0f / 11.0f), 1.0f));
        break;
    case 0:
        func_001FAC48(D_002C56E8, bracket(0.0f, MusicVolume * (1.0f / 11.0f), 1.0f));
        break;
    case 1:
        func_001FAD00(D_002C56E8, bracket(0.0f, SFXVolume * (1.0f / 11.0f), 1.0f));
        break;
    case 2:
        func_001FACA0(D_002C56E8, bracket(0.0f, PAVolume * (1.0f / 11.0f), 1.0f));
        break;
    case 9:
        D_002C56E8->func_00204108(Preset);
        MasterVolume = static_cast<int>(D_002C56E8->Unknown8B6D8);
        MusicVolume = static_cast<int>(D_002C56E8->Unknown8B6DC);
        SFXVolume = static_cast<int>(D_002C56E8->Unknown8B6E4);
        PAVolume = static_cast<int>(D_002C56E8->Unknown8B6E0);
        break;
    case 11:
        D_002C56E8->func_002071B8(Song);
        func_001FCDA0(D_002C56E8);
        break;
    }
}
#endif

// The static initialiser: builds the file's copy of the colours of ui/overlaytextcolours.h.
INCLUDE_ASM("_Unknown/tu_0018BFE0", _GLOBAL_$I$__15cResolutionMenu);

// The rest are the header's inline functions, emitted with the vtables.
INCLUDE_ASM("_Unknown/tu_0018BFE0", func_0018D778__10cDebugMenu);
#ifdef SKIP_ASM
cSoundVolumeMenu* cDebugMenu::func_0018D778()
{
    return &SoundMenu;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018BFE0", _$_10cDebugMenu);

INCLUDE_ASM("_Unknown/tu_0018BFE0", _$_16cSoundVolumeMenu);

INCLUDE_ASM("_Unknown/tu_0018BFE0", _$_16cGameOptionsMenu);

INCLUDE_ASM("_Unknown/tu_0018BFE0", _$_18cRenderOptionsMenu);

INCLUDE_ASM("_Unknown/tu_0018BFE0", _$_15cResolutionMenu);

INCLUDE_ASM("_Unknown/tu_0018BFE0", _$_18cBezierOptionsMenu);

// An empty variadic log function: a copy of an inline, as util/menu's at 0x193020 is. A variadic function
// cannot match yet (docs/notes/tricky_differences.md, point 50), so it has no C++.
INCLUDE_ASM("_Unknown/tu_0018BFE0", func_0018DB98__FPCce);

#ifdef SKIP_ASM
// The unit's initialised data.
char D_0028ABC0[] = "0123456789012345678901234567890"; // the caption of the debug menu's second line
#endif
