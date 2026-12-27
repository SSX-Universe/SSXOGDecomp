#include "common.h"
#ifdef SKIP_ASM
#include "math/eamath.h"
#include "util/debugmenu.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "main/game.h"
#include "render/graphicsman.h"
#include "replay/replay.h"
#include "sound/bxaudio.h"
#include "ui/overlayman.h"
#include "ui/replayoverlay.h"
#include "ui/overlaytextcolours.h"
#include "main/gametable.h"
#include "render/ps2graphicsman.h"
#include "stdio.h"
#include "util/menu.h"

// This game's debug menus. SSX Tricky's _Unknown/tu_00186BB0 has the same six classes, but most of their members
// and what they change differ, so the functions are written from this game's code.

extern char gDebugMenuCaption[]; // the caption of the debug menu's second line
#include "main/gametable.h"
#include "render/ps2bezierman.h"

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
    for (int i = 0; i < gPS2GraphicsMan.NumDisplayModes; i++) {
        const char* name = getDisplayModeName(&gPS2GraphicsMan, i);
        cCommandMenuItem* item = &Modes[i];
        item->ID = i;
        item->setCaption(name);
        addItem(item, -1);
    }
}
#endif

INCLUDE_ASM("util/debugmenu", onGainFocus__15cResolutionMenuP8cMenuSys);
#ifdef SKIP_ASM
// Puts the focus on the mode that is in use.
void cResolutionMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
    int mode = gPS2GraphicsMan.CurrentDisplayMode;
    for (int i = 0; i < NumItems; i++) {
        if (Items[i]->canHaveFocus() && Items[i]->ID == mode) {
            setFocus(i);
        }
    }
}
#endif

INCLUDE_ASM("util/debugmenu", onCommand__15cResolutionMenuP9cMenuItemi);
#ifdef SKIP_ASM
// Changes to the mode, without the pads being read meanwhile, and closes the menu.
tMIR cResolutionMenu::onCommand(cMenuItem* item, int command)
{
    gApplication.setReadsPads(0);
    SetDisplayMode(&gPS2GraphicsMan, item->ID);
    divideScreen(gApplication.getGame());
    gApplication.setReadsPads(1);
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
    DynamicLOD = gApplication.getGame()->DynamicLOD;
    SnowFall = gApplication.getGame()->IsSnowing;
    SplitScreen = true;
    Brightness = gPS2GraphicsMan.FilterBrightness;
    if (gPS2GraphicsMan.Widescreen == kTrue) {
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
    if (gApplication.getGame()->NumViews == 2) {
        addItem(&SplitScreenItem, -1);
    }
    addItem(&BrightnessItem, -1);
    addItem(&AspectRatioItem, -1);
    addItem(&WideScreenItem, -1);
}
#endif

INCLUDE_ASM("util/debugmenu", onChange__18cRenderOptionsMenuP9cMenuItem);
#ifdef SKIP_ASM

void cRenderOptionsMenu::onChange(cMenuItem* item)
{
    switch (item->ID) {
    case 0:
        gApplication.getGame()->DynamicLOD = DynamicLOD;
        break;
    case 1:
        gApplication.getGame()->IsSnowing = SnowFall;
        break;
    case 2:
        gApplication.getGame()->SideBySide = SplitScreen;
        divideScreen(gApplication.getGame());
        break;
    case 3: {
        tRGB colour = gPS2GraphicsMan.GetRGBScale();
        gPS2GraphicsMan.SetFilterBrightness(Brightness);
        gApplication.getGame()->setBrightness(Brightness);
        gPS2GraphicsMan.SetRGBScale(colour);
        break;
    }
    case 4:
        if (AspectRatio) {
            gPS2GraphicsMan.Widescreen = kTrue;
        } else {
            gPS2GraphicsMan.Widescreen = kFalse;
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
    WireMode = gApplication.BezierMan->WireMode;
    LightMaps = false;
    NearLOD = gApplication.BezierMan->NearLOD;
    FarLOD = gApplication.BezierMan->FarLOD;
    FarDist = gApplication.BezierMan->FarDist;
    Tesselate = gApplication.BezierMan->Tesselate;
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
        gApplication.BezierMan->WireMode = WireMode;
        break;
    case 1:
        LightMaps = false;
        break;
    case 2:
        gApplication.BezierMan->NearLOD = NearLOD;
        break;
    case 3:
        gApplication.BezierMan->FarLOD = FarLOD;
        break;
    case 4:
        gApplication.BezierMan->FarDist = FarDist;
        break;
    case 5:
        gApplication.BezierMan->Tesselate = Tesselate;
        break;
    }
}
#endif

INCLUDE_ASM("util/debugmenu", __16cGameOptionsMenu);
#ifdef SKIP_ASM
cGameOptionsMenu::cGameOptionsMenu()
    : Title("Game Options"), Space(10), GameRateItem(-1, &gApplication.GameRate, 0.01f, 1.0f, "Game Rate:"),
      AIPausedItem(kGameItem_AIPaused, &AIPaused, "AI Paused:", "On", "Off"), EndRankItem(kGameItem_EndRank, &EndRank, 1, 6, "End Race: User Rank"),
      EndGameItem(kGameItem_EndGame, "Force End Game", 0)
{
    AIPaused = gApplication.getGame()->isPaused();
    EndRank = 1;
    EndRankItem.setMinMax(1, gApplication.getGame()->AI->NumberOfRidersAllocated);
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
    if (item->ID == kGameItem_EndGame) {
        gApplication.getGame()->AI->finishRace(EndRank - 1);
        return MIR_ExitMenu;
    }
    return MIR_Null;
}
#endif

INCLUDE_ASM("util/debugmenu", onChange__16cGameOptionsMenuP9cMenuItem);
#ifdef SKIP_ASM
void cGameOptionsMenu::onChange(cMenuItem* item)
{
    if (item->ID == kGameItem_AIPaused) {
        gApplication.getGame()->AIPaused = static_cast<tBool>(static_cast<int>(AIPaused));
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
    if (gApplication.getGame()->Replay) {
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
        gApplication.getGame()->IsLeaving = true;
        gGameData.clearAllNew();
        return MIR_PopMenu;
    case 1:
        gApplication.getGame()->restart();
        return MIR_PopMenu;
    case 2:
        gMenuSystem.activate(0);
        gApplication.getGame()->OverlayMan->showOverlay(kOverlayReplay, -1);
        gApplication.getGame()->OverlayMan->getReplayOverlay()->setState(1);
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
    if (!MenuSys->MenuDepth && !gApplication.getGame()->IsLeaving) {
        bxLogPrint("Resume\n");
        gpBXAudio->ResumeAudio();
    }
    if (gApplication.getGame()->Replay && gApplication.getGame()->Replay->Loaded) {
        gApplication.getGame()->OverlayMan->showOverlay(kOverlayReplay, -1);
    }
}
#endif

INCLUDE_ASM("util/debugmenu", __16cSoundVolumeMenu);
#ifdef SKIP_ASM
// Only six of the twelve items are added: the ones for the MC, the characters' speech, the DSP, the bass, the
// stereo mode and the language are made but never shown.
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
    MasterVolume = static_cast<int>(gpBXAudio->MasterVolume);
    MusicVolume = static_cast<int>(gpBXAudio->MusicVolume);
    SFXVolume = static_cast<int>(gpBXAudio->SFXVolume);
    PAVolume = static_cast<int>(gpBXAudio->SpeechVolume);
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
        gpBXAudio->SetSFXVolume(bracket(0.0f, SFXVolume * (1.0f / 11.0f), 1.0f));
        break;
    case kSoundItem_PAVolume:
        gpBXAudio->SetSpeechVolume(bracket(0.0f, PAVolume * (1.0f / 11.0f), 1.0f));
        break;
    case kSoundItem_Preset:
        gpBXAudio->SetPreset(Preset);
        MasterVolume = static_cast<int>(gpBXAudio->MasterVolume);
        MusicVolume = static_cast<int>(gpBXAudio->MusicVolume);
        SFXVolume = static_cast<int>(gpBXAudio->SFXVolume);
        PAVolume = static_cast<int>(gpBXAudio->SpeechVolume);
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

// An empty variadic log function: a copy of an inline, as util/menu's at 0x193020 is.
INCLUDE_ASM("util/debugmenu", bxLogPrint__FPCce);
#ifdef SKIP_ASM
void bxLogPrint(const char* format, ...)
{
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data.
char gDebugMenuCaption[] = "0123456789012345678901234567890"; // the caption of the debug menu's second line
#endif
