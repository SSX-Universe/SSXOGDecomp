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
#include "ui/overlayman.h"
#include "ui/replayoverlay.h"
#include "ui/overlaytextcolours.h"

// This game's debug menus. SSX Tricky's _Unknown/tu_00186BB0 has the same six classes, but most of their members
// and what they change differ, so the functions are written from this game's code.

extern cMenuSys gMenuSystem;
extern char gDebugMenuCaption[]; // the caption of the debug menu's second line
#include "main/gametable.h"
#include "render/ps2bezierman.h"
extern cGameData gGameData;

void bxLogPrint(const char* format, ...); // an empty log function; this file's copy
void divideScreen(cGame* game);

extern "C" {
int sprintf(char* out, const char* format, ...);
// Not named yet, in units that are not split.
void SetDisplayMode(cPS2GraphicsMan* state, int mode); // sets the display mode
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
static inline const char* getDisplayModeName(cPS2GraphicsMan* state, int mode)
{
    ASSERT(mode >= 0 && mode < state->NumDisplayModes);
    return state->DisplayModes[mode].Name;
}
#endif

INCLUDE_ASM("util/debugmenu", __15cResolutionMenu);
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

INCLUDE_ASM("util/debugmenu", onGainFocus__15cResolutionMenuP8cMenuSys);
#ifdef SKIP_ASM
void cResolutionMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
    int mode = D_002913B0.CurrentDisplayMode;
    for (int i = 0; i < NumItems; i++) {
        if (Items[i]->canHaveFocus() && Items[i]->ID == mode) {
            setFocus(i);
        }
    }
}
#endif

INCLUDE_ASM("util/debugmenu", onCommand__15cResolutionMenuP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cResolutionMenu::onCommand(cMenuItem* item, int command)
{
    D_002852F8.func_001839D0(0);
    SetDisplayMode(&D_002913B0, item->ID);
    divideScreen(D_002852F8.getGame());
    D_002852F8.func_001839D0(1);
    return MIR_PopMenu;
}
#endif

INCLUDE_ASM("util/debugmenu", __18cRenderOptionsMenu);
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
    SnowFall = D_002852F8.getGame()->IsSnowing;
    SplitScreen = true;
    Brightness = D_002913B0.FilterBrightness;
    if (D_002913B0.Widescreen == 1) {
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
    if (D_002852F8.getGame()->NumViews == 2) {
        addItem(&SplitScreenItem, -1);
    }
    addItem(&BrightnessItem, -1);
    addItem(&AspectRatioItem, -1);
    addItem(&WideScreenItem, -1);
}
#endif

INCLUDE_ASM("util/debugmenu", onChange__18cRenderOptionsMenuP9cMenuItem);
#ifdef SKIP_ASM
// 90.8%: retail builds the saved colour at sp+0x10 and copies it to sp+0; here it is built in place.
// Descriptive names: inlines of the original, inferred from the repeated code. The draw state's colour is read
// before the brightness is set and put back after it.
static inline tRGB getStateColour(cPS2GraphicsMan* state)
{
    return tRGB(state->RGBAScale[0] * (1.0f / 128.0f), state->RGBAScale[1] * (1.0f / 128.0f),
                state->RGBAScale[2] * (1.0f / 128.0f));
}
static inline void setStateColour(cPS2GraphicsMan* state, tRGB colour)
{
    state->RGBAScale[0] = static_cast<unsigned int>(bracket(0.0f, colour.R, 1.0f) * 128.0f);
    state->RGBAScale[1] = static_cast<unsigned int>(bracket(0.0f, colour.G, 1.0f) * 128.0f);
    state->RGBAScale[2] = static_cast<unsigned int>(bracket(0.0f, colour.B, 1.0f) * 128.0f);
}

void cRenderOptionsMenu::onChange(cMenuItem* item)
{
    switch (item->ID) {
    case 0:
        D_002852F8.getGame()->DynamicLOD = DynamicLOD;
        break;
    case 1:
        D_002852F8.getGame()->IsSnowing = SnowFall;
        break;
    case 2:
        D_002852F8.getGame()->SideBySide = SplitScreen;
        divideScreen(D_002852F8.getGame());
        break;
    case 3: {
        tRGB colour = getStateColour(&D_002913B0);
        D_002913B0.FilterBrightness = bracket(0.0f, Brightness, 2.0f);
        D_002852F8.getGame()->setBrightness(Brightness);
        setStateColour(&D_002913B0, colour);
        break;
    }
    case 4:
        if (AspectRatio) {
            D_002913B0.Widescreen = 1;
        } else {
            D_002913B0.Widescreen = 0;
        }
        break;
    case 5:
        break;
    }
}
#endif

INCLUDE_ASM("util/debugmenu", __18cBezierOptionsMenu);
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

INCLUDE_ASM("util/debugmenu", onChange__18cBezierOptionsMenuP9cMenuItem);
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

INCLUDE_ASM("util/debugmenu", __16cGameOptionsMenu);
#ifdef SKIP_ASM
cGameOptionsMenu::cGameOptionsMenu()
    : Title("Game Options"), Space(10), GameRateItem(-1, &D_002852F8.Unknown6E0, 0.01f, 1.0f, "Game Rate:"),
      AIPausedItem(0, &AIPaused, "AI Paused:", "On", "Off"), EndRankItem(1, &EndRank, 1, 6, "End Race: User Rank"),
      EndGameItem(2, "Force End Game", 0)
{
    AIPaused = D_002852F8.getGame()->isPaused();
    EndRank = 1;
    EndRankItem.setMinMax(1, D_002852F8.getGame()->AI->NumberOfRidersAllocated);
    addItem(&Title, -1);
    addItem(&Space, -1);
    addItem(&GameRateItem, -1);
    addItem(&AIPausedItem, -1);
    addItem(&EndRankItem, -1);
    addItem(&EndGameItem, -1);
}
#endif

INCLUDE_ASM("util/debugmenu", onCommand__16cGameOptionsMenuP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cGameOptionsMenu::onCommand(cMenuItem* item, int command)
{
    if (item->ID == 2) {
        D_002852F8.getGame()->AI->finishRace(EndRank - 1);
        return MIR_ExitMenu;
    }
    return MIR_Null;
}
#endif

INCLUDE_ASM("util/debugmenu", onChange__16cGameOptionsMenuP9cMenuItem);
#ifdef SKIP_ASM
void cGameOptionsMenu::onChange(cMenuItem* item)
{
    if (item->ID == 0) {
        D_002852F8.getGame()->AIPaused = AIPaused;
    }
}
#endif

INCLUDE_ASM("util/debugmenu", __10cDebugMenu);
#ifdef SKIP_ASM
cDebugMenu::cDebugMenu()
    : Title("BX Debug Menu"), NameItem(gDebugMenuCaption), Space(10), ReturnItem("Return To Race"),
      ReplayItem(2, "Instant Replay", 0), RestartItem(1, "Restart Race", 0), RenderItem(&RenderMenu, "Render Options"),
      GameItem(&GameMenu, "Game Options"), SoundItem(&SoundMenu, "Sound Options"), ExitItem(0, "Exit the Game", 0)
{
    sprintf(gDebugMenuCaption, "BX(%2.2f) Data(%2.2f)", 0.21f, 9.71f);
    NameItem.setCaption(gDebugMenuCaption);
    addItem(&Title, -1);
    addItem(&NameItem, -1);
    addItem(&Space, -1);
    addItem(&ReturnItem, -1);
    if (D_002852F8.getGame()->Replay) {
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

INCLUDE_ASM("util/debugmenu", func_0018CF28__10cDebugMenu);
#ifdef SKIP_ASM
void cDebugMenu::func_0018CF28()
{
}
#endif

INCLUDE_ASM("util/debugmenu", onCommand__10cDebugMenuP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cDebugMenu::onCommand(cMenuItem* item, int command)
{
    switch (item->ID) {
    case 0:
        D_002852F8.getGame()->IsLeaving = true;
        gGameData.clearAllNew();
        return MIR_PopMenu;
    case 1:
        D_002852F8.getGame()->restart();
        return MIR_PopMenu;
    case 2:
        gMenuSystem.activate(0);
        D_002852F8.getGame()->OverlayMan->showOverlay(9, -1);
        D_002852F8.getGame()->OverlayMan->getReplayOverlay()->setState(1);
        return MIR_Null;
    }
    return MIR_Null;
}
#endif

INCLUDE_ASM("util/debugmenu", onGainFocus__10cDebugMenuP8cMenuSys);
#ifdef SKIP_ASM
void cDebugMenu::onGainFocus(cMenuSys* menuSys)
{
    gpBXAudio->PauseAudio();
    gpBXAudio->PlayPauseSound();
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("util/debugmenu", onLoseFocus__10cDebugMenu);
#ifdef SKIP_ASM
void cDebugMenu::onLoseFocus()
{
    if (!MenuSys->MenuDepth && !D_002852F8.getGame()->IsLeaving) {
        bxLogPrint("Resume\n");
        gpBXAudio->ResumeAudio();
    }
    if (D_002852F8.getGame()->Replay && D_002852F8.getGame()->Replay->Loaded) {
        D_002852F8.getGame()->OverlayMan->showOverlay(9, -1);
    }
}
#endif

INCLUDE_ASM("util/debugmenu", __16cSoundVolumeMenu);
#ifdef SKIP_ASM
cSoundVolumeMenu::cSoundVolumeMenu()
    : MusicVolumeItem(kSoundItem_MusicVolume, &MusicVolume, 0, 11, "Music Volume"), SFXVolumeItem(kSoundItem_SFXVolume, &SFXVolume, 0, 11, "SFX Volume"),
      PAVolumeItem(kSoundItem_PAVolume, &PAVolume, 0, 11, "PA Volume"), MCVolumeItem(3, &MCVolume, 0, 11, "MC Volume"),
      SpeechVolumeItem(kSoundItem_SpeechVolume, &SpeechVolume, 0, 11, "Character Speech Volume"),
      DSPVolumeItem(kSoundItem_DSPVolume, &DSPVolume, 0, 11, "DSP Volume"), BassVolumeItem(kSoundItem_BassVolume, &BassVolume, 0, 11, "Bass Volume"),
      MasterVolumeItem(kSoundItem_MasterVolume, &MasterVolume, 0, 11, "Master Volume"),
      StereoModeItem(kSoundItem_StereoMode, &StereoMode, "Stereo Mode", 3, StereoModeNames),
      PresetItem(kSoundItem_Preset, &Preset, "Presets", 6, PresetNames), LanguageItem(kSoundItem_Language, &Language, "Language", 4, LanguageNames),
      SongItem(kSoundItem_Song)
{
    Preset = gpBXAudio->mPreset;
    MasterVolume = static_cast<int>(gpBXAudio->Unknown8B6D8);
    MusicVolume = static_cast<int>(gpBXAudio->Unknown8B6DC);
    SFXVolume = static_cast<int>(gpBXAudio->Unknown8B6E4);
    PAVolume = static_cast<int>(gpBXAudio->Unknown8B6E0);
    fillSongList();
    addItem(&MasterVolumeItem, -1);
    addItem(&MusicVolumeItem, -1);
    addItem(&SFXVolumeItem, -1);
    addItem(&PAVolumeItem, -1);
    addItem(&PresetItem, -1);
    addItem(&SongItem, -1);
}
#endif

INCLUDE_ASM("util/debugmenu", fillSongList__16cSoundVolumeMenu);
#ifdef SKIP_ASM
void cSoundVolumeMenu::fillSongList()
{
    int count = gpBXAudio->getNumActiveSongs();
    for (int i = 0; i < count; i++) {
        Songs[i].Text = gpBXAudio->SongNames[gpBXAudio->CurrentSong];
        Songs[i].Value = i;
        gpBXAudio->MUSIC_NextSong();
    }
    Song = 0;
    gpBXAudio->MUSIC_SelectSong(0);
    SongItem.setEnumTags(count, Songs);
    SongItem.setEnum(&Song);
    SongItem.setCaption("Music Selection");
}
#endif

INCLUDE_ASM("util/debugmenu", input__16cSoundVolumeMenu);
#ifdef SKIP_ASM
tMIR cSoundVolumeMenu::input()
{
    tMIR result = cMenu::input();
    return result;
}
#endif

INCLUDE_ASM("util/debugmenu", onChange__16cSoundVolumeMenuP9cMenuItem);
#ifdef SKIP_ASM
void cSoundVolumeMenu::onChange(cMenuItem* item)
{
    switch (item->ID) {
    case kSoundItem_MasterVolume:
        gpBXAudio->SetMasterVolume(bracket(0.0f, MasterVolume * (1.0f / 11.0f), 1.0f));
        break;
    case kSoundItem_MusicVolume:
        gpBXAudio->SetMusicVolume(bracket(0.0f, MusicVolume * (1.0f / 11.0f), 1.0f));
        break;
    case kSoundItem_SFXVolume:
        gpBXAudio->SetSpeechAmount(bracket(0.0f, SFXVolume * (1.0f / 11.0f), 1.0f));
        break;
    case kSoundItem_PAVolume:
        gpBXAudio->SetSpeechVolume(bracket(0.0f, PAVolume * (1.0f / 11.0f), 1.0f));
        break;
    case kSoundItem_Preset:
        gpBXAudio->SetPreset(Preset);
        MasterVolume = static_cast<int>(gpBXAudio->Unknown8B6D8);
        MusicVolume = static_cast<int>(gpBXAudio->Unknown8B6DC);
        SFXVolume = static_cast<int>(gpBXAudio->Unknown8B6E4);
        PAVolume = static_cast<int>(gpBXAudio->Unknown8B6E0);
        break;
    case kSoundItem_Song:
        gpBXAudio->MUSIC_SelectSong(Song);
        gpBXAudio->StartMusic();
        break;
    }
}
#endif

// The static initialiser: builds the file's copy of the colours of ui/overlaytextcolours.h.
INCLUDE_ASM("util/debugmenu", _GLOBAL_$I$__15cResolutionMenu);

// The rest are the header's inline functions, emitted with the vtables.
INCLUDE_ASM("util/debugmenu", getSoundMenu__10cDebugMenu);
#ifdef SKIP_ASM
cSoundVolumeMenu* cDebugMenu::getSoundMenu()
{
    return &SoundMenu;
}
#endif

INCLUDE_ASM("util/debugmenu", _$_10cDebugMenu);

INCLUDE_ASM("util/debugmenu", _$_16cSoundVolumeMenu);

INCLUDE_ASM("util/debugmenu", _$_16cGameOptionsMenu);

INCLUDE_ASM("util/debugmenu", _$_18cRenderOptionsMenu);

INCLUDE_ASM("util/debugmenu", _$_15cResolutionMenu);

INCLUDE_ASM("util/debugmenu", _$_18cBezierOptionsMenu);

// An empty variadic log function: a copy of an inline, as util/menu's at 0x193020 is. A variadic function
// cannot match yet (docs/notes/tricky_differences.md, point 50).
INCLUDE_ASM("util/debugmenu", bxLogPrint__FPCce);
#ifdef SKIP_ASM
// 71.4%: variadic (point 50)
void bxLogPrint(const char* format, ...)
{
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data.
char gDebugMenuCaption[] = "0123456789012345678901234567890"; // the caption of the debug menu's second line
#endif
