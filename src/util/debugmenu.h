// This game's debug menu and the menus it opens, written from this game's code (util/debugmenu). SSX Tricky's
// classes of the same names (its util/debugmenu.h) have other members: the class names are Tricky's RTTI names,
// the member names are descriptive (from the items' captions).
#ifndef UTIL_DEBUGMENU_H
#define UTIL_DEBUGMENU_H

#include "util/menu.h"

// SSX Tricky's names; only the values this game's code was seen to share.
enum tGameMenuItem {
    kGameItem_AIPaused = 0,
    kGameItem_EndRank = 1,
    kGameItem_EndGame = 2,
};

enum tSoundMenuItem {
    kSoundItem_MusicVolume = 0,
    kSoundItem_SFXVolume = 1,
    kSoundItem_PAVolume = 2,
    kSoundItem_SpeechVolume = 4,
    kSoundItem_DSPVolume = 5,
    kSoundItem_BassVolume = 6,
    kSoundItem_MasterVolume = 7,
    kSoundItem_StereoMode = 8,
    kSoundItem_Preset = 9,
    kSoundItem_Language = 10,
    kSoundItem_Song = 11,
};

// Picks the display mode. Size 0x944.
class cResolutionMenu : public cMenu {
public:
    cResolutionMenu();
    virtual tMIR onCommand(cMenuItem* item, int command);
    virtual void onGainFocus(cMenuSys* menuSys);

    /* 0x118 */ cNullMenuItem Title;
    /* 0x130 */ cSpaceMenuItem Space;
    /* 0x144 */ cCommandMenuItem Modes[64];
};

// The settings of the patch renderer. Size 0x26C.
class cBezierOptionsMenu : public cMenu {
public:
    cBezierOptionsMenu();
    virtual void onChange(cMenuItem* item);

    /* 0x118 */ bool LightMaps;
    /* 0x11C */ bool WireMode;
    /* 0x120 */ float NearLOD;
    /* 0x124 */ float FarLOD;
    /* 0x128 */ float FarDist;
    /* 0x12C */ char Unknown12C[8];
    /* 0x134 */ bool Tesselate;
    /* 0x138 */ cNullMenuItem Title;
    /* 0x150 */ cSpaceMenuItem Space;
    /* 0x164 */ cBoolMenuItem WireModeItem;
    /* 0x188 */ cBoolMenuItem LightMapsItem;
    /* 0x1AC */ cFloatMenuItem NearLODItem;
    /* 0x1E0 */ cFloatMenuItem FarLODItem;
    /* 0x214 */ cFloatMenuItem FarDistItem;
    /* 0x248 */ cBoolMenuItem TesselateItem;
};

// Size 0xE24.
class cRenderOptionsMenu : public cMenu {
public:
    cRenderOptionsMenu();
    virtual void onChange(cMenuItem* item);

    /* 0x118 */ bool DynamicLOD;
    /* 0x11C */ bool SnowFall;
    /* 0x120 */ bool SplitScreen;
    /* 0x124 */ float Brightness;
    /* 0x128 */ bool AspectRatio;
    /* 0x12C */ bool WideScreen;
    /* 0x130 */ cNullMenuItem Title;
    /* 0x148 */ cSpaceMenuItem Space;
    /* 0x15C */ cBezierOptionsMenu BezierMenu;
    /* 0x3C8 */ cSubMenuItem BezierItem;
    /* 0x3E0 */ cBoolMenuItem DynamicLODItem;
    /* 0x404 */ cBoolMenuItem SnowFallItem;
    /* 0x428 */ cBoolMenuItem SplitScreenItem;
    /* 0x44C */ cResolutionMenu ResolutionMenu;
    /* 0xD90 */ cFloatMenuItem BrightnessItem;
    /* 0xDC4 */ cBoolMenuItem AspectRatioItem;
    /* 0xDE8 */ cBoolMenuItem WideScreenItem;
    /* 0xE0C */ cSubMenuItem ResolutionItem;
};

// Size 0x1F4.
class cGameOptionsMenu : public cMenu {
public:
    cGameOptionsMenu();
    virtual tMIR onCommand(cMenuItem* item, int command);
    virtual void onChange(cMenuItem* item);

    /* 0x118 */ bool AIPaused;
    /* 0x11C */ int EndRank;
    /* 0x120 */ cNullMenuItem Title;
    /* 0x138 */ cSpaceMenuItem Space;
    /* 0x14C */ cFloatMenuItem GameRateItem;
    /* 0x180 */ cBoolMenuItem AIPausedItem;
    /* 0x1A4 */ cIntMenuItem EndRankItem;
    /* 0x1D4 */ cCommandMenuItem EndGameItem;
};

// Size 0x448.
class cSoundVolumeMenu : public cMenu {
public:
    cSoundVolumeMenu();
    virtual tMIR input();
    virtual void onChange(cMenuItem* item);
    void fillSongList(); // lists the songs

    /* 0x118 */ int MusicVolume;
    /* 0x11C */ int SFXVolume;
    /* 0x120 */ int PAVolume;
    /* 0x124 */ int MCVolume;
    /* 0x128 */ int SpeechVolume;
    /* 0x12C */ int DSPVolume;
    /* 0x130 */ int BassVolume;
    /* 0x134 */ int MasterVolume;
    /* 0x138 */ int Language;
    /* 0x13C */ int StereoMode;
    /* 0x140 */ int Preset;
    /* 0x144 */ int Song;
    /* 0x148 */ tCFMEnumTag Songs[32];
    /* 0x248 */ cIntMenuItem MusicVolumeItem;
    /* 0x278 */ cIntMenuItem SFXVolumeItem;
    /* 0x2A8 */ cIntMenuItem PAVolumeItem;
    /* 0x2D8 */ cIntMenuItem MCVolumeItem;
    /* 0x308 */ cIntMenuItem SpeechVolumeItem;
    /* 0x338 */ cIntMenuItem DSPVolumeItem;
    /* 0x368 */ cIntMenuItem BassVolumeItem;
    /* 0x398 */ cIntMenuItem MasterVolumeItem;
    /* 0x3C8 */ cEnumMenuItem StereoModeItem;
    /* 0x3E8 */ cEnumMenuItem PresetItem;
    /* 0x408 */ cEnumMenuItem LanguageItem;
    /* 0x428 */ cEnumMenuItem SongItem;
};

// Size 0x1678.
class cDebugMenu : public cMenu {
public:
    cDebugMenu();
    virtual tMIR onCommand(cMenuItem* item, int command);
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();
    void func_0018CF28(); // empty
    cSoundVolumeMenu* getSoundMenu();

    /* 0x118 */ cNullMenuItem Title;
    /* 0x130 */ cNullMenuItem NameItem;
    /* 0x148 */ cSpaceMenuItem Space;
    /* 0x15C */ cPopMenuItem ReturnItem;
    /* 0x170 */ cCommandMenuItem ReplayItem;
    /* 0x190 */ cCommandMenuItem RestartItem;
    /* 0x1B0 */ cSubMenuItem RenderItem;
    /* 0x1C8 */ cSubMenuItem GameItem;
    /* 0x1E0 */ cSubMenuItem SoundItem;
    /* 0x1F8 */ cCommandMenuItem ExitItem;
    /* 0x218 */ cGameOptionsMenu GameMenu;
    /* 0x40C */ cRenderOptionsMenu RenderMenu;
    /* 0x1230 */ cSoundVolumeMenu SoundMenu;
};

void bxLogPrint(const char* format, ...); // a print (unnamed)

#endif /* UTIL_DEBUGMENU_H */
