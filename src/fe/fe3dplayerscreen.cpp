// The player screen ("FE3DPlayerScreen", vtable _vt$17cFE3DPlayerScreen). Its own file: the load screen's tail inlines end
// just before it, and the vtable's inline empty virtual (0x1810A8) ends it.
#include "common.h"
#ifdef SKIP_ASM
#include "fe/fe3dscreen.h"
#include "fe/fe3dmodule.h"
#include "input/padcache.h"
#include "main/gametable.h"
#include "main/textids.h"
extern cGameData gGameData;
#include "sound/bxaudio.h"
extern cBXAudio* gpBXAudio;
extern int gPlayerScreenIcons;
extern cPadCache gPadCache;
extern int gPlayerScreenEntries[];
extern int gPlayerScreenHelpBeside[];
extern int gPlayerScreenHelpUnder[];
#endif

INCLUDE_ASM("fe/fe3dplayerscreen", __17cFE3DPlayerScreenP11tFE3DModule);
#ifdef SKIP_ASM
// One or two players. It starts with one.
cFE3DPlayerScreen::cFE3DPlayerScreen(tFE3DModule* module)
    : cFE3DScreen(module)
{
    OwnModule = module;
    ScreenId = kFEScreen_Player;
    gGameData.clearSlot(1);
}
#endif

INCLUDE_ASM("fe/fe3dplayerscreen", _$_17cFE3DPlayerScreen);
#ifdef SKIP_ASM
cFE3DPlayerScreen::~cFE3DPlayerScreen()
{
}
#endif

INCLUDE_ASM("fe/fe3dplayerscreen", addScreenEntries__17cFE3DPlayerScreen);
#ifdef SKIP_ASM
// The two entries with their pictures, and the help.
void cFE3DPlayerScreen::addScreenEntries()
{
    addScreenObjects(1, gPlayerScreenIcons);
    addObject(kMenuObject_PlayerBackdrop, kFELayer_Scene);
    setEntries(gPlayerScreenEntries, 0, -1);
    setHelpLists(gPlayerScreenHelpBeside, gPlayerScreenHelpUnder);
}
#endif

INCLUDE_ASM("fe/fe3dplayerscreen", process__17cFE3DPlayerScreen);
#ifdef SKIP_ASM
// Without a second pad there is no entry for two players. X goes on, triangle back, square to the options.
int cFE3DPlayerScreen::process()
{
    int buttons = cFE3DScreen::process();
    int input = inputMenu(-1);
    int character = getIconObject(getEntryIndex(kMenuObject_TwoPlayers, OwnModule->Player) + 1, gPlayerScreenIcons);
    if (!gPadCache.GetPad(1)->Connected) {
        dimObject(kMenuObject_TwoPlayers);
        disableObject(kMenuObject_TwoPlayers);
        hideObject(character);
        hideObject(kMenuObject_TwoPlayers);
    } else {
        undimObject(kMenuObject_TwoPlayers);
        enableObject(kMenuObject_TwoPlayers);
        showObject(character);
        showObject(kMenuObject_TwoPlayers);
    }
    if (input & (PAD_X | PAD_START)) {
        gpBXAudio->PlayFrontEndSelect();
        sayEntry(OwnModule->Player);
        if (getCursorId(0) == kMenuObject_TwoPlayers) {
            OwnModule->HasSecondPlayer = 1;
            gGameData.setupSlot(1, 3);
        }
        int screen;
        int value;
        OwnModule->getNextScreen(&screen, &value);
        changeScreen(screen, -1);
        return kFEAnswer_Forward;
    } else if (input & (PAD_TRIANGLE | PAD_SELECT)) {
        gpBXAudio->PlayFrontEndSelect();
        return kFEAnswer_Back;
    } else if (input & PAD_SQUARE) {
        gpBXAudio->PlayFrontEndSelect();
        changeScreen(kFEScreen_Options, -1);
        OwnModule->FadesToWhite = 1;
        return kFEAnswer_Forward;
    }
    return kFEAnswer_None;
}
#endif

INCLUDE_ASM("fe/fe3dplayerscreen", deactivate__17cFE3DPlayerScreen);
#ifdef SKIP_ASM
// emitted in line by the header (cFE3DPlayerScreen::deactivate)
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
int gPlayerScreenEntries[11] = {
    kMenuObject_OnePlayer, 803, 771, 770, kMenuObject_None,
    kMenuObject_TwoPlayers, 802, 769, 768, kMenuObject_None,
    kMenuObject_None,
};

int gPlayerScreenHelpBeside[7] = {
    kHelp_IfEntry, kMenuObject_OnePlayer, kHelp_End,
    kHelp_IfEntry, kMenuObject_TwoPlayers, kHelp_End,
    kHelp_End,
};

int gPlayerScreenHelpUnder[9] = {
    kHelp_IfEntry, kMenuObject_OnePlayer, kFEHelp_OnePlayer, kHelp_End,
    kHelp_IfEntry, kMenuObject_TwoPlayers, kFEHelp_TwoPlayers, kHelp_End,
    kHelp_End,
};
#endif

#ifdef SKIP_ASM
int gPlayerScreenIcons = 3;
#endif
