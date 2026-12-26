// The start, track select (cFE3DTrackSelectScreen) and character screens ("RANKING", "BOARDNAME", "CharCust").
// SSX Tricky's fe3dstates_title and fe3dstates_character by role.
#include "common.h"
#include "ai/boarderanim.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "fe/fe3dscreen.h"
#include "fe/fe3dmodule.h"
#include "render/graphicsman.h"
#include "render/2drender.h"
#include "bx/appman.h"
#include "bxassert.h"
#include "ui/textblock.h"
#include "animation/animbank.h"
extern int gTrackSelectMode;
void setTrackSelectMode(class cFE3DScreen* screen, int mode);
#include "realmem.h"
#include "main/gametable.h"
#include "main/memcard.h"
#include "sound/bxaudio.h"
extern cGameData gGameData;
extern tRaceRoster gRoster; // gGameData.Roster by its own symbol
extern cBXAudio* gpBXAudio;
#include "input/padcache.h"
#include "math/matrix.h"
#include "render/ps2graphicsman.h"
#include "animation/riderload.h"
extern cPadCache gPadCache;
extern int kModePictureObjects[9];  // the objects of the eight courses' modes
extern int gTrackSelectEntries[];
extern int kTrackSelectHelpBeside[];
extern int kTrackSelectHelpUnder[];
struct tFE3DCourse { // descriptive name
    int Course;
    int Id;
};
extern tFE3DCourse kTrackSelectCourses[8];
float getTweenValue();
bool isInTweenWindow(float x, float length, float rate);
void getTweenTime(float* value, float* period);
void restoreTweenTime(float value, float period);
void shiftTweenTime(float delta, float period);
float tweenFloat(float a, float b);
float fSin(float angle);
float fCos(float angle);
extern "C" float fabsf(float value);
unsigned short* getUnquotedString(int id);
struct tUnknown283E00 {
    float X, Y, Z;
};
extern tUnknown283E00 kRiderPreviews[];
extern t4Vector gPreviewRiderSelect;
extern t4Vector gPreviewBoardNear;
extern t4Vector gPreviewBoardHome;
extern t4Vector gPreviewRiderNear;
extern t4Vector gPreviewRiderHome;
extern tRGB gPreviewColour0;
extern tRGB gPreviewColour1;
extern tRGB gPreviewColour2;
extern cUnknown146910 gAnimBankMan;
void clearLightMats(tLightMats* lights);
void setLightMats(tLightMats* lights, const t4Vector& ambient, const t4Vector& direction0, const t4Vector& colour0,
                   const t4Vector& direction1, const t4Vector& colour1, const t4Vector& direction2,
                   const t4Vector& colour2);
extern int kOnePlayerModes[];
extern int kTwoPlayerModes[];
extern int kCircuitModes[];
extern const char* kRidingStyleNames[]; // the riding styles
extern const char* kBloodTypeNames[]; // the blood types
extern const char* kRiderNames[]; // the riders' names
extern "C" int sprintf(char* buffer, const char* format, ...);
unsigned int BXrand();
int isMemoryCardOverlayLoaded(const int* object);
// The parts' flags (animation/riderload), passed to the loader by value.
extern tRiderDef gRiderRecords[];
extern tRiderBoards gBoardInfo[];
extern int gCharSelCursor;
extern int gCharCustomEntries[];
extern int kCharCustomHelp[];
// A colour set up at its first use; descriptive name.
struct tFE3DColourInit : tFE3DColour {
    tFE3DColourInit(float a, float r, float g, float b) { set(a, r, g, b); }
};
// An item's text by number or as it is, in line (retail has copies of these setters in another file).
static inline void setTextId(cFE3DWidget* item, const unsigned short* text)
{
    item->Label = 0;
    item->WideLabel = text;
}
static inline void setLabel(cFE3DWidget* item, const char* label)
{
    item->Label = label;
    item->WideLabel = 0;
}
extern int gStartScreenEntries[];
extern int kRankObjects[];
void sayDifficultyLine(cBXAudio* audio, int channel); // the first argument isn't read
void sayModeLine(cBXAudio* audio, int channel);
void hideRanking(cFE3DRiderScreen* screen);
void showRanking(cFE3DRiderScreen* screen);
#endif

INCLUDE_ASM("_Unknown/tu_00177900", setColourValues__9c2DRenderffff);
#ifdef SKIP_ASM
void c2DRender::setColourValues(float a, float r, float g, float b)
{
    ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
    Colour.A = a;
    Colour.R = r;
    Colour.G = g;
    Colour.B = b;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __16cFE3DStartScreenP11tFE3DModule);
#ifdef SKIP_ASM
cFE3DStartScreen::cFE3DStartScreen(tFE3DModule* module)
    : cFE3DScreen(module)
{
    Module = module;
    ScreenId = 0;
    MemoryCard = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_16cFE3DStartScreen);
#ifdef SKIP_ASM
cFE3DStartScreen::~cFE3DStartScreen()
{
    delete MemoryCard;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", addScreenEntries__16cFE3DStartScreen);
#ifdef SKIP_ASM
void cFE3DStartScreen::addScreenEntries()
{
    addCommonObjects(1);
    hideObject(0x35A);
    hideObject(0x35B);
    hideObject(0x358);
    hideObject(0x359);
    addObject(0x103, 4);
    addObject(0x102, 4);
    addObject(0x346, 4);
    addObject(0x347, 4);
    setEntries(gStartScreenEntries, 0, -1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", animate__16cFE3DStartScreen);
#ifdef SKIP_ASM
// The start screen's update: two of its objects slide in during the first second, and a six second cycle runs.
void cFE3DStartScreen::animate()
{
    cFE3DScreen::animate();
    if (isInTweenWindow(0.0f, 1.0f, 1.0f)) {
        float value;
        float period;
        getTweenTime(&value, &period);
        shiftTweenTime(0.0f, 1.0f);
        moveObject(0x103, t4Vector(tweenFloat(800.0f, 0.0f), 0.0f, 0.0f, 0.0f));
        moveObject(0x102, t4Vector(tweenFloat(800.0f, 0.0f), 0.0f, 0.0f, 0.0f));
        restoreTweenTime(value, period);
    } else {
        moveObject(0x103, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        moveObject(0x102, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
    }
    float wave = 0.0f;
    if (isInTweenWindow(1.0f, 6.0f, 0.0f)) {
        float value;
        float period;
        getTweenTime(&value, &period);
        shiftTweenTime(1.0f, 6.0f);
        if (isInTweenWindow(0.0f, 3.0f, 1.0f)) {
            float value;
            float period;
            getTweenTime(&value, &period);
            shiftTweenTime(0.0f, 3.0f);
            wave = fSin(tweenFloat(0.0f, 6.2831855f) * 0.25f);
            restoreTweenTime(value, period);
        }
        if (isInTweenWindow(3.0f, 3.0f, 1.0f)) {
            float value;
            float period;
            getTweenTime(&value, &period);
            shiftTweenTime(3.0f, 3.0f);
            wave = fSin(tweenFloat(0.0f, 6.2831855f) * 0.25f);
            restoreTweenTime(value, period);
        }
        restoreTweenTime(value, period);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", process__16cFE3DStartScreen);
#ifdef SKIP_ASM
int cFE3DStartScreen::process()
{
    cFE3DScreen::process();
    if (MemoryCard) {
        MemoryCard->process();
        if (isMemoryCardOverlayLoaded(reinterpret_cast<const int*>(MemoryCard))) {
            MemoryCard->cleanUp();
            delete MemoryCard;
            MemoryCard = 0;
            Module->requestExit();
            changeScreen(0, -1);
            return 4;
        }
        if (MemoryCard->IsClosed) {
            MemoryCard->cleanUp();
            delete MemoryCard;
            MemoryCard = 0;
        }
        return 0;
    }
    if (inputMenu(-1) & 0x880) {
        gpBXAudio->PlayFrontEndSelect();
        sayEntry(Module->Player);
        if (getCursorId(0) == 0x31A) {
            changeScreen(2, -1);
            Module->FadesToWhite = 1;
            return 4;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", update__16cFE3DStartScreen);
#ifdef SKIP_ASM
void cFE3DStartScreen::update()
{
    if (MemoryCard) {
        MemoryCard->updateScreen();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", draw__16cFE3DStartScreenP5cFont);
#ifdef SKIP_ASM
void cFE3DStartScreen::draw(cFont* font)
{
    cFE3DScreen::draw(font);
    if (MemoryCard) {
        MemoryCard->draw(font);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __22cFE3DTrackSelectScreenP11tFE3DModule);
#ifdef SKIP_ASM
cFE3DTrackSelectScreen::cFE3DTrackSelectScreen(tFE3DModule* module)
    : cFE3DScreen(module)
{
    LastCourseObject = -1;
    ScreenId = 3;
    OwnModule = module;
    MustUnhighlight = 0;
    RankObjectsMoved = 0;
    int i;
    for (i = 0; i < 4; i++) {
        Items[i] = new ("cFE3DTrackSelectScreen", 0x10)
            cFE3DTextWidget("Init", "");
        Items[i]->Align = static_cast<tBool>(2);
    }
    IsChoiceMade = 0;
    switch (gGameData.EventKind) {
    case 0:
        Modes = OwnModule->HasSecondPlayer ? kTwoPlayerModes : kOnePlayerModes;
        break;
    case 1:
        Modes = kCircuitModes;
        break;
    default:
        Modes = 0;
        break;
    }
    int* list = Modes;
    ASSERT(list);
    NumModes = 0;
    ModeCursor = -1;
    for (i = 0; list[i] != -1; i++) {
        if (list[i] == gRoster.Mode) {
            ModeCursor = i;
        }
        NumModes++;
    }
    if (ModeCursor < 0 && NumModes) {
        ModeCursor = 0;
        gGameData.Roster.Mode = static_cast<tGameMode>(list[0]);
    }
    ASSERT(NumModes == 0 || ModeCursor >= 0);
    ASSERT(NumModes < 5);
    if (NumModes == 0) {
        ListY = -10;
        setTrackSelectMode(this, 2);
    } else {
        ListY = -10 - (NumModes * 18 >> 1);
        setTrackSelectMode(this, gTrackSelectMode);
    }
}

#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
cFE3DTrackSelectScreen::~cFE3DTrackSelectScreen()
{
    for (int i = 0; i < 4; i++) {
        delete Items[i];
        Items[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", updateCourseMarks__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
void cFE3DTrackSelectScreen::updateCourseMarks()
{
    for (unsigned int i = 0; i < 8; i++) {
        int shown = -1;
        switch (kTrackSelectCourses[i].Id) {
        case 0x195:
            shown = 0x194;
            break;
        case 0x193:
            shown = 0x192;
            break;
        case 0x190:
            shown = 0x18F;
            break;
        case 0x191:
            shown = 0x186;
            break;
        case 0x18D:
            shown = 0x188;
            break;
        case 0x18E:
            shown = 0x187;
            break;
        case 0x18C:
            shown = 0x189;
            break;
        case 0x18B:
            shown = 0x18A;
            break;
        }
        int object = getIconObject(getEntryIndex(kTrackSelectCourses[i].Id, OwnModule->Player) + 1, 0xFF);
        if (gGameData.isCourseExcluded(kTrackSelectCourses[i].Course) || kTrackSelectCourses[i].Course == 0xA) {
            dimObject(kTrackSelectCourses[i].Id);
            disableObject(kTrackSelectCourses[i].Id);
            hideObject(object);
            hideObject(kTrackSelectCourses[i].Id);
            if (shown >= 0) {
                hideObject(shown);
            }
        } else if (!gGameData.isCourseOpen(kTrackSelectCourses[i].Course)) {
            dimObject(kTrackSelectCourses[i].Id);
            enableObject(kTrackSelectCourses[i].Id);
            showObject(object);
            if (shown >= 0) {
                showObject(shown);
                hideObject(kTrackSelectCourses[i].Id);
            }
        } else {
            undimObject(kTrackSelectCourses[i].Id);
            enableObject(kTrackSelectCourses[i].Id);
            showObject(object);
            showObject(kTrackSelectCourses[i].Id);
            if (shown >= 0) {
                hideObject(shown);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", setTrackSelectMode__FP11cFE3DScreeni);
#ifdef SKIP_ASM
void setTrackSelectMode(cFE3DScreen* screen, int mode)
{
    gTrackSelectMode = mode;
    switch (mode) {
    case 0:
        sayModeLine(gpBXAudio, 0);
        break;
    case 1:
        sayDifficultyLine(gpBXAudio, 0);
        break;
    case 2:
        gpBXAudio->SayFrontEndLine(screen->getSpeechList(), 0);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", fillList__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
void cFE3DTrackSelectScreen::fillList()
{
    int i;
    switch (gTrackSelectMode) {
    case 0:
        for (i = 0; i < NumModes; i++) {
            switch (Modes[i]) {
            case 2:
            case 4:
                setTextId(Items[i], getUnquotedText(0x114));
                break;
            case 3:
            case 5:
                setTextId(Items[i], getUnquotedText(0x116));
                break;
        case 1:
                setTextId(Items[i], getUnquotedText(0x117));
                break;
            case 6:
                setTextId(Items[i], getUnquotedText(0x115));
                break;
            }
        }
        showObject(0x130);
        hideObject(0x132);
        hideObject(0x19A);
        hideObject(0x198);
        break;
    case 1:
        setTextId(Items[0], getUnquotedText(0x1DB));
        setTextId(Items[1], getUnquotedText(0x1DC));
        setTextId(Items[2], getUnquotedText(0x1DD));
        hideObject(0x130);
        showObject(0x132);
        hideObject(0x19A);
        hideObject(0x198);
        break;
    case 2:
        for (i = 0; i < NumModes; i++) {
            setLabel(Items[i], "Unknown");
        }
        hideObject(0x130);
        hideObject(0x132);
        showObject(0x19A);
        showObject(0x198);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", updateModeItems__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
void cFE3DTrackSelectScreen::updateModeItems()
{
    for (int i = 0; i < 4; i++) {
        switch (gTrackSelectMode) {
        case 0:
            if (i < NumModes && (*(Modes + i)) == gRoster.Mode) {
                ASSERT(i >= 0); // compiled out; only so do the saved registers come out as retail's
                Items[i]->selectItem(0);
            } else {
                Items[i]->selectItem(1);
            }
            break;
            case 1:
            if (!(i < 3 && i == gRoster.Difficulty)) {
                Items[i]->selectItem(1);
            } else {
                Items[i]->selectItem(0);
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", moveRankObjects__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
// In the two race modes, moves the three rank objects out of the way of the item under the cursor.
void cFE3DTrackSelectScreen::moveRankObjects()
{
    if (gRoster.Mode == 3 || gRoster.Mode == 5) {
        int id = getCursorId(0);
        if (id == 0x18C) {
            offsetObject(0x1A8, t4Vector(0.0f, -33.0f, 92.0f, 0.0f));
            offsetObject(0x18C, t4Vector(0.0f, -33.0f, 92.0f, 0.0f));
            offsetObject(0x189, t4Vector(0.0f, -33.0f, 92.0f, 0.0f));
        } else {
            moveObject(0x1A8, t4Vector(0.0f, -33.0f, 92.0f, 0.0f));
            moveObject(0x18C, t4Vector(0.0f, -33.0f, 92.0f, 0.0f));
            moveObject(0x189, t4Vector(0.0f, -33.0f, 92.0f, 0.0f));
        }
        LastCourseObject = id;
        RankObjectsMoved = 1;
    } else if (RankObjectsMoved) {
        moveObject(0x1A8, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        moveObject(0x18C, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        moveObject(0x189, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        RankObjectsMoved = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", addScreenEntries__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
void cFE3DTrackSelectScreen::addScreenEntries()
{
    addScreenObjects(1, 0xFF);
    setEntries(gTrackSelectEntries, 0, -1);
    addHiddenObject(0x19A, 8);
    addHiddenObject(0x198, 8);
    addHiddenObject(0x130, 8);
    addHiddenObject(0x132, 8);
    addHiddenObject(0x183, 9);
    addHiddenObject(0x184, 9);
    addHiddenObject(0x185, 9);
    addHiddenObject(0x194, 0xC);
    addHiddenObject(0x192, 0xC);
    addHiddenObject(0x18F, 0xC);
    addHiddenObject(0x186, 0xC);
    addHiddenObject(0x188, 0xC);
    addHiddenObject(0x187, 0xC);
    addHiddenObject(0x18A, 0xC);
    addHiddenObject(0x189, 0xC);
    int i;
    for (i = 0; i < 9; i++) {
        if (kModePictureObjects[i] != -1) {
            addHiddenObject(kModePictureObjects[i], 9);
        }
    }
    updateCourseMarks();
    setHelpLists(kTrackSelectHelpBeside, kTrackSelectHelpUnder);
    for (i = 0; i < 4; i++) {
        Items[i]->HighlightStyle = kTrue;
    }
    fillList();
    updateModeItems();
    if (gTrackSelectMode != 2) {
        IsPulseHeldHigh = 0;
        MustUnhighlight = 1;
        IsPulseHeld = kTrue;
    } else {
        inputList(0);
    }
    LastCourseObject = getCursorId(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", inputChoice__22cFE3DTrackSelectScreeni);
#ifdef SKIP_ASM
int cFE3DTrackSelectScreen::inputChoice(int buttons)
{
    int choice = gGameData.Roster.Difficulty;
    int changed = 0;
    if (buttons & 0x60003) {
        gpBXAudio->PlayListMove();
        if (buttons & 0x20001) {
            if (--choice < 0) {
                choice = 2;
            }
        } else {
            if (++choice >= 3) {
                choice = 0;
            }
        }
        gGameData.Roster.Difficulty = choice;
        changed = 1;
    }
    for (int i = 0; i < 9; i++) {
        if (kModePictureObjects[i] != -1) {
            hideObject(kModePictureObjects[i]);
        }
    }
    if (gTrackSelectMode != 2) {
        undimObject(kModePictureObjects[gGameData.getRoster()->Mode]);
        showObject(kModePictureObjects[gGameData.getRoster()->Mode]);
    }
    return changed;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", inputList__22cFE3DTrackSelectScreeni);
#ifdef SKIP_ASM
int cFE3DTrackSelectScreen::inputList(int buttons)
{
    int changed = 0;
    if (buttons & 0x60003) {
        ASSERT(NumModes);
        gpBXAudio->PlayListMove();
        if (buttons & 0x20001) {
            if (--ModeCursor < 0) {
                ModeCursor = NumModes - 1;
            }
        } else {
            if (++ModeCursor >= NumModes) {
                ModeCursor = 0;
            }
        }
        tGameMode mode = static_cast<tGameMode>(Modes[ModeCursor]);
        ASSERT(this);
        gRoster.Mode = mode;
        updateCourseMarks();
        changed = 1;
    }
    for (int i = 0; i < 9; i++) {
        if (kModePictureObjects[i] != -1) {
            hideObject(kModePictureObjects[i]);
        }
    }
    if (gTrackSelectMode != 2) {
        undimObject(kModePictureObjects[gGameData.getRoster()->Mode]);
        showObject(kModePictureObjects[gGameData.getRoster()->Mode]);
    }
    return changed;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", process__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
// Descriptive name.
static inline void setRosterMode(cGameData* data, int mode)
{
    data->Roster.Mode = static_cast<__typeof__(data->Roster.Mode)>(mode);
}

int cFE3DTrackSelectScreen::process()
{
    hideObject(0x183);
    hideObject(0x184);
    hideObject(0x185);
    if (MustUnhighlight) {
        unhighlightEntry(getCursorId(0), 0);
        MustUnhighlight = 0;
    }
    int level = gTrackSelectMode;
    if (level == 0) {
        int buttons = getInput(-1);
        inputList(buttons);
        updateModeItems();
        if (buttons & 0x880) {
            gpBXAudio->PlayFrontEndSelect();
            gpBXAudio->ClearAndPurge(0);
            switch (gGameData.getRoster()->Mode) {
            case 2:
            case 4:
                sayModeLine(gpBXAudio, 1);
                break;
            case 3:
            case 5:
                sayModeLine(gpBXAudio, 2);
                break;
            case 1:
                sayModeLine(gpBXAudio, 3);
                break;
            case 6:
                sayModeLine(gpBXAudio, 4);
                break;
            default:
                ASSERT(0);
            }
            PreviousMode = gTrackSelectMode;
            tRaceRoster* roster = gGameData.getRoster();
            if (roster->Mode == 6) {
                gGameData.Roster.Track = kVenueWarmUp;
                gGameData.getRoster()->NumPlayers = 1;
                gGameData.setupRoster();
                gpBXAudio->fadeOutMusic();
                gpBXAudio->func_001FD340();
                changeScreen(8, -1);
                PreviousMode = gTrackSelectMode;
                setTrackSelectMode(this, 0);
                IsChoiceMade = 1;
                OwnModule->FadesToWhite = 1;
                return 4;
            }
            hideObject(kModePictureObjects[roster->Mode]);
            if (roster->Mode != 2) {
                setTrackSelectMode(this, 2);
                highlightEntry(getCursorId(0), 0);
                releasePulse();
            } else {
                setTrackSelectMode(this, 1);
            }
            OwnModule->FadeState = 3;
            OwnModule->CurrentScreen->restartTween();
            fillList();
            setHelpLists(kTrackSelectHelpBeside, kTrackSelectHelpUnder);
        } else if (buttons & 0x120) {
            gpBXAudio->PlayFrontEndSelect();
            PreviousMode = gTrackSelectMode;
            gTrackSelectMode = 0;
            return 3;
        } else if (buttons & 0x10) {
            gpBXAudio->PlayFrontEndSelect();
            changeScreen(7, -1);
            OwnModule->FadesToWhite = 1;
            return 4;
        }
    } else if (level == 1) {
        int buttons = getInput(-1);
        inputChoice(buttons);
        updateModeItems();
        if (buttons & 0x880) {
            gpBXAudio->PlayFrontEndSelect();
            gpBXAudio->ClearAndPurge(0);
            tRaceRoster* roster = gGameData.getRoster();
            sayDifficultyLine(gpBXAudio, roster->Difficulty + 1);
            PreviousMode = gTrackSelectMode;
            setTrackSelectMode(this, 2);
            highlightEntry(getCursorId(0), 0);
            OwnModule->FadeState = 3;
            OwnModule->CurrentScreen->restartTween();
            hideObject(kModePictureObjects[roster->Mode]);
            fillList();
            setHelpLists(kTrackSelectHelpBeside, kTrackSelectHelpUnder);
            releasePulse();
        } else if (buttons & 0x120) {
            gpBXAudio->PlayFrontEndSelect();
            PreviousMode = gTrackSelectMode;
            setTrackSelectMode(this, 0);
            fillList();
        } else if (buttons & 0x10) {
            gpBXAudio->PlayFrontEndSelect();
            changeScreen(7, -1);
            OwnModule->FadesToWhite = level;
            return 4;
        }
    } else {
    cFE3DScreen::process();
    int course = 0;
    int buttons = inputMenu(-1);
    switch (getCursorId(0)) {
    case 0x195:
        course = 0;
        break;
    case 0x193:
        course = 5;
        break;
    case 0x190:
        course = 1;
        break;
    case 0x18D:
        course = 8;
        break;
    case 0x191:
        course = 4;
        break;
    case 0x18C:
        course = 3;
        break;
    case 0x18E:
        course = 6;
        break;
    case 0x18B:
        course = 9;
        break;
    }
    switch (gGameData.getMedal(course)) {
    case 0:
        showObject(0x183);
        break;
    case 1:
        showObject(0x184);
        break;
    case 2:
        showObject(0x185);
        break;
    }
    if (buttons & 0x880) {
        for (unsigned int i = 0; i < 8; i++) {
            if (getCursorId(0) == kTrackSelectCourses[i].Id) {
                if (gGameData.isCourseOpen(kTrackSelectCourses[i].Course)) {
                    gpBXAudio->PlayFrontEndSelect();
                    sayEntry(OwnModule->Player);
                    if (course == 0xA) {
                        setRosterMode(&gGameData, kGameModeLesson);
                    }
                    gGameData.Roster.Track = static_cast<tVenue>(course);
                    if (gGameData.getRoster()->Mode == 1) {
                        gGameData.getRoster()->NumPlayers = OwnModule->HasSecondPlayer ? 2 : 1;
                    } else {
                        gGameData.getRoster()->NumPlayers = gGameData.getSettings()->MaxBoarders;
                    }
                    ASSERT(this);
                    gGameData.setupRoster();
                    gpBXAudio->fadeOutMusic();
                    gpBXAudio->func_001FD340();
                    changeScreen(8, -1);
                    PreviousMode = gTrackSelectMode;
                    setTrackSelectMode(this, 0);
                    IsChoiceMade = 1;
                    return 4;
                }
                gpBXAudio->PlayValueLimit();
            }
        }
    } else if (buttons & 0x120) {
        gpBXAudio->PlayFrontEndSelect();
        PreviousMode = gTrackSelectMode;
        if (gTrackSelectMode == 0) {
            setTrackSelectMode(this, 0);
            highlightEntry(getCursorId(0), 0);
            return 3;
        }
        OwnModule->FadeState = 3;
        OwnModule->CurrentScreen->restartTween();
        unhighlightEntry(getCursorId(0), 0);
        MustUnhighlight = 1;
        holdPulseLow();
        if (gGameData.getRoster()->Mode != 2) {
            setTrackSelectMode(this, 0);
        } else {
            setTrackSelectMode(this, 1);
        }
        fillList();
    } else if (buttons & 0x10) {
        gpBXAudio->PlayFrontEndSelect();
        changeScreen(7, -1);
        OwnModule->FadesToWhite = 1;
        return 4;
    }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", animate__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
void cFE3DTrackSelectScreen::animate()
{
    cFE3DScreen::animate();
    moveRankObjects();
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", draw__22cFE3DTrackSelectScreenP5cFont);
#ifdef SKIP_ASM
// Draws the track screen: the list's items, or the notice for a course that is still locked.
void cFE3DTrackSelectScreen::draw(cFont* font)
{
    cFE3DScreen::draw(font);
    if (gTrackSelectMode != 2) {
        if (gTrackSelectMode == 0 && (OwnModule->FadeState != 1 || PreviousMode == 0)) {
            for (int i = 0; i < NumModes; i++) {
                Items[i]->draw(&OwnModule->LocaleFont,
                                             -0x2F, ListY + i * 0x12, 1.0f);
            }
            return;
        }
        if (gTrackSelectMode == 1 && (OwnModule->FadeState != 1 || PreviousMode == 1)) {
            for (int i = 0; i < 3; i++) {
                Items[i]->draw(&OwnModule->LocaleFont,
                                             -0x2F, ListY + i * 0x12, 1.0f);
            }
            return;
        }
    }
    for (int i = 0; i < 8; i++) {
        if (getCursorId(0) == kTrackSelectCourses[i].Id) {
            if (!gGameData.isCourseOpen(kTrackSelectCourses[i].Course)) {
                cTextBlock box;
                box.init();
                box.setFont(&OwnModule->LocaleFont);
                box.setRect(-95.0f, -50.0f, 90.0f, 76.0f);
                box.setScale(1.25f, 1.25f);
                box.setLineFlags(1, 0);
                box.addText(getUnquotedText(0x1E2));
                box.wrapText();
                box.drawCentred();
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", getHelpChoice__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
// The override of getHelpChoice: which of the screen's choices the cursor is on, -1 for none.
int cFE3DTrackSelectScreen::getHelpChoice()
{
    if (!IsChoiceMade) {
        if (gTrackSelectMode == 0) {
            switch (gRoster.Mode) {
            case 2:
            case 4:
                return 0;
            case 3:
            case 5:
                return 1;
            case 1:
                return 2;
            case 6:
                return 3;
            }
        } else if (gTrackSelectMode == 1) {
            switch (gRoster.Difficulty) {
            case 0:
                return 4;
            case 1:
                return 5;
            case 2:
                return 6;
            }
        }
    } else if (gRoster.Mode == 6) {
        return 3;
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", isChoiceLocked__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
int cFE3DTrackSelectScreen::isChoiceLocked()
{
    if (gTrackSelectMode == 2 && (getCursorObject(OwnModule->Player)->Flags & 8)) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", deactivate__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
void cFE3DTrackSelectScreen::deactivate()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __22cFE3DRiderDetailsPopupP11tFE3DModuleP11cFE3DScreen);
#ifdef SKIP_ASM
// The rider's details: four lines of a label and a text.
cFE3DRiderDetailsPopup::cFE3DRiderDetailsPopup(tFE3DModule* module, cFE3DScreen* screen)
    : cFE3DPopup(screen, ""), Module(module), Name("NAME:", ""),
      Ranking("RANKING:", ""), BloodType("BLOODTYPE:", ""), RidingStyle("RIDING STYLE:", "")
{
    fillDetails();
    cFE3DTextWidget* ranking = &Ranking;
    ranking->ValueFont = &Module->LocaleFont;
    addItem(&Name);
    addItem(ranking);
    addItem(&BloodType);
    addItem(&RidingStyle);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", fillDetails__22cFE3DRiderDetailsPopup);
#ifdef SKIP_ASM
// Fills the rider's details for the module's player.
static inline tBoardInfo& courseOf(int rider, int board) { return gBoardInfo[rider].Boards[board]; }
void cFE3DRiderDetailsPopup::fillDetails()
{
    int player = Module->Player;
    __typeof__(kRiderNames)& first = kRiderNames;
    Name.Text = first[gGameData.getRiderId(player)];
    Ranking.WideText = gGameData.getRankText(player);
    __typeof__(kBloodTypeNames)& second = kBloodTypeNames;
    BloodType.Text = second[gGameData.getBloodType(player)];
    __typeof__(kRidingStyleNames)& names = kRidingStyleNames;
    RidingStyle.Text = names[courseOf(gGameData.getRiderId(player), gGameData.getBoard(player)).Kind];
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __22cFE3DTrickDetailsPopupP11tFE3DModuleP11cFE3DScreen);
#ifdef SKIP_ASM
// The rider's details with how many of the 50 tricks are done, for the character customise screen.
cFE3DTrickDetailsPopup::cFE3DTrickDetailsPopup(tFE3DModule* module, cFE3DScreen* screen)
    : cFE3DPopup(screen, ""), Module(module), Name("NAME:", ""),
      Ranking("RANKING:", ""), BloodType("BLOODTYPE:", ""), RidingStyle("RIDING STYLE:", ""),
      TrickStatus("TRICK STATUS:", "Unfinished")
{
    fillDetails();
    cFE3DTextWidget* ranking = &Ranking;
    ranking->ValueFont = &Module->LocaleFont;
    addItem(&Name);
    addItem(ranking);
    addItem(&BloodType);
    addItem(&RidingStyle);
    addItem(&TrickStatus);
    tTrickBook* bits = gGameData.getTrickBook(static_cast<cFE3DCharCustScreen*>(screen)->Player);
    int count = 0;
    for (int i = 0; i < 50; i++) {
        if (bits->isNew(i) || bits->isSeen(i)) {
            count++;
        }
    }
    sprintf(TrickStatusText, "%d/%d", count, 50);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", fillDetails__22cFE3DTrickDetailsPopup);
#ifdef SKIP_ASM
// Fills the details for the module's player.
void cFE3DTrickDetailsPopup::fillDetails()
{
    int player = Module->Player;
    __typeof__(kRiderNames)& first = kRiderNames;
    Name.Text = first[gGameData.getRiderId(player)];
    Ranking.WideText = gGameData.getRankText(player);
    __typeof__(kBloodTypeNames)& second = kBloodTypeNames;
    BloodType.Text = second[gGameData.getBloodType(player)];
    __typeof__(kRidingStyleNames)& names = kRidingStyleNames;
    RidingStyle.Text = names[courseOf(gGameData.getRiderId(player), gGameData.getBoard(player)).Kind];
    TrickStatus.Text = TrickStatusText;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __15cFE3DStatsPopupP11tFE3DModuleP11cFE3DScreeniiiii);
#ifdef SKIP_ASM
// The rider's stats as four bars and the points to spend.
cFE3DStatsPopup::cFE3DStatsPopup(tFE3DModule* module, cFE3DScreen* screen, int a, int b, int c, int d, int e)
    : cFE3DPopup(screen, "")
{
    Points = 0;
    Module = module;
    HidesPoints = b;
    PointsX = c;
    PointsY = d;
    tFE3DColourInit back(1.0f, 88.0f / 255.0f, 106.0f / 255.0f, 158.0f / 255.0f);
    tFE3DColourInit dark(1.0f, 44.0f / 255.0f, 52.0f / 255.0f, 79.0f / 255.0f);
    tFE3DColourInit orange(0.66f, 1.0f, 60.0f / 255.0f, 0.0f);
    tFE3DColourInit yellow(0.66f, 1.0f, 1.0f, 0.0f);
    tRiderStat stats[4];
    gGameData.getStats(module->Player, stats);
    Stats[0] = stats[0].Current + stats[0].SpecialBoardBonus;
    BoardBonuses[0] = stats[0].BoardBonus;
    cFE3DSliderWidget* edging = new ("EDGINGBar", 0) cFE3DSliderWidget("EDGING", &BoardBonuses[0], 0, 0, 1);
    edging->Base = &Stats[0];
    edging->Maximum = stats[0].Total;
    Items[0] = edging;
    edging->FullScale = 35.0f;
    edging->setColours(&back, &dark, &orange, a ? &orange : &yellow);
    static_cast<cFE3DSliderWidget*>(Items[0])->SegmentWidth = 4.0f;
    Stats[1] = stats[1].Current + stats[1].SpecialBoardBonus;
    BoardBonuses[1] = stats[1].BoardBonus;
    cFE3DSliderWidget* speed = new ("SPEEDBar", 0) cFE3DSliderWidget("SPEED", &BoardBonuses[1], 0, 0, 1);
    speed->Base = &Stats[1];
    speed->Maximum = stats[1].Total;
    Items[1] = speed;
    speed->FullScale = 35.0f;
    speed->setColours(&back, &dark, &orange, a ? &orange : &yellow);
    static_cast<cFE3DSliderWidget*>(Items[1])->SegmentWidth = 4.0f;
    Stats[2] = stats[2].Current + stats[2].SpecialBoardBonus;
    BoardBonuses[2] = stats[2].BoardBonus;
    cFE3DSliderWidget* stability = new ("STABILITYBar", 0) cFE3DSliderWidget("STABILITY", &BoardBonuses[2], 0, 0, 1);
    stability->Base = &Stats[2];
    stability->Maximum = stats[2].Total;
    Items[2] = stability;
    stability->FullScale = 35.0f;
    stability->setColours(&back, &dark, &orange, a ? &orange : &yellow);
    static_cast<cFE3DSliderWidget*>(Items[2])->SegmentWidth = 4.0f;
    Stats[3] = stats[3].Current + stats[3].SpecialBoardBonus;
    BoardBonuses[3] = stats[3].BoardBonus;
    cFE3DSliderWidget* tricks = new ("TRICKSBar", 0) cFE3DSliderWidget("TRICKS", &BoardBonuses[3], 0, 0, 1);
    tricks->Base = &Stats[3];
    tricks->Maximum = stats[3].Total;
    Items[3] = tricks;
    tricks->FullScale = 35.0f;
    tricks->setColours(&back, &dark, &orange, a ? &orange : &yellow);
    static_cast<cFE3DSliderWidget*>(Items[3])->SegmentWidth = 4.0f;
    PointsSlider = new ("PointsBar", 0) cFE3DSliderWidget("POINTS", &Points, 0, 0, 0);
    Points = gGameData.getPoints(Module->Player);
    PointsSlider->FullScale = 35.0f;
    PointsSlider->Maximum = Points;
    if (!HidesPoints) {
        PointsSlider->init();
    } else {
        PointsSlider->purge();
    }
    ItemX = c;
    ItemY = d + e;
    ItemSpacing = e;
    for (int i = 0; i < 4; i++) {
        addItem(Items[i]);
    }
}

#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_15cFE3DStatsPopup);
#ifdef SKIP_ASM
cFE3DStatsPopup::~cFE3DStatsPopup()
{
    for (int i = 0; i < 4; i++) {
        if (Items[i]) {
            delete Items[i];
            Items[i] = 0;
        }
    }
    if (PointsSlider) {
        delete PointsSlider;
        PointsSlider = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", draw__15cFE3DStatsPopupP5cFont);
#ifdef SKIP_ASM
// Draws the popup: its four stat bars are refreshed for the player, then the points slider.
void cFE3DStatsPopup::draw(cFont* font)
{
    int player = Module->Player;
    tRiderStat stats[4];
    gGameData.getStats(player, stats);
    BoardBonuses[0] = stats[0].BoardBonus;
    Stats[0] = stats[0].Current + stats[0].SpecialBoardBonus;
    static_cast<cFE3DSliderWidget*>(Items[0])->Base = &Stats[0];
    static_cast<cFE3DSliderWidget*>(Items[0])->Maximum = stats[0].Total;
    static_cast<cFE3DSliderWidget*>(Items[0])->init();
    BoardBonuses[1] = stats[1].BoardBonus;
    Stats[1] = stats[1].Current + stats[1].SpecialBoardBonus;
    static_cast<cFE3DSliderWidget*>(Items[1])->Base = &Stats[1];
    static_cast<cFE3DSliderWidget*>(Items[1])->Maximum = stats[1].Total;
    static_cast<cFE3DSliderWidget*>(Items[1])->init();
    BoardBonuses[2] = stats[2].BoardBonus;
    Stats[2] = stats[2].Current + stats[2].SpecialBoardBonus;
    static_cast<cFE3DSliderWidget*>(Items[2])->Base = &Stats[2];
    static_cast<cFE3DSliderWidget*>(Items[2])->Maximum = stats[2].Total;
    static_cast<cFE3DSliderWidget*>(Items[2])->init();
    BoardBonuses[3] = stats[3].BoardBonus;
    Stats[3] = stats[3].Current + stats[3].SpecialBoardBonus;
    static_cast<cFE3DSliderWidget*>(Items[3])->Base = &Stats[3];
    static_cast<cFE3DSliderWidget*>(Items[3])->Maximum = stats[3].Total;
    static_cast<cFE3DSliderWidget*>(Items[3])->init();
    cFE3DPopup::draw(font);
    if (!HidesPoints) {
        Points = gGameData.getPoints(player);
        PointsSlider->draw(font, PointsX, PointsY, 0.8f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", refreshPoints__15cFE3DStatsPopup);
#ifdef SKIP_ASM
void cFE3DStatsPopup::refreshPoints()
{
    float value = gGameData.getPoints(Module->Player);
    Points = value;
    PointsSlider->Maximum = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __16cFE3DBoardObjectP11cFE3DScreenc);
#ifdef SKIP_ASM
// The board shown beside the rider of one player.
cFE3DBoardObject::cFE3DBoardObject(cFE3DScreen* screen, char player)
{
    Player = player;
    Screen = screen;
    Rider = 0;
    ClipState = 0;
    Unknown2C8 = kFalse;
    LoadSlot = -1;
    loadChoice();
    KeepsModel = 0;
    PartFlags.func_001E93B8();
    loadRiderModel();
    if (screen->ScreenId == 5) {
        RiderPlace = gPreviewRiderHome;
    } else {
        RiderPlace = gPreviewRiderSelect;
    }
    ASSERT(this);
    RiderPlaceNow = RiderPlace;
    RiderAngle = 1.5707964f;
    RiderTurn = 0;
    RiderAngleNow = 1.5707964f;
    IsShadowPass = 0;
    BoardTurn = static_cast<tBoardTurn>(0);
    BoardKeepsTurning = kFalse;
    BoardPlace = gPreviewBoardHome;
    BoardPlaceNow = BoardPlace;
    BoardAngle = 3.1415927f;
    BoardAngleNow = 3.1415927f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_16cFE3DBoardObject);
#ifdef SKIP_ASM
cFE3DBoardObject::~cFE3DBoardObject()
{
    releaseRiderModel();
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", isClipFinished__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::isClipFinished()
{
    return Screen->Module->Riders[Player]->RiderAnim->isClipFinished();
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", isRiderModelLoaded__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::isRiderModelLoaded()
{
    return Screen->Module->Riders[Player]->Model.InUse;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", playStateClip__16cFE3DBoardObject);
#ifdef SKIP_ASM
// Plays the rider's clip for the board object's state, by the module's choice for the player.
void cFE3DBoardObject::playStateClip()
{
    cBoarder* rider = Screen->Module->Riders[Player];
    if (!rider->RiderAnim && !rider->Model.InUse) {
        return;
    }
    int state = ClipState;
    int clip;
    switch (Screen->Module->getRiderId(Player)) {
    case 6:
        switch (state) {
        case 0:
            clip = 0x135;
            break;
        case 1:
            clip = 0x136;
            break;
        default:
            clip = 0x137;
            break;
        }
        break;
    case 7:
        switch (state) {
        case 0:
            clip = 0x115;
            break;
        case 1:
            clip = 0x116;
            break;
        default:
            clip = 0x117;
            break;
        }
        break;
    case 0:
        switch (state) {
        case 0:
            clip = 0x125;
            break;
        case 1:
            clip = 0x126;
            break;
        default:
            clip = 0x127;
            break;
        }
        break;
    case 2:
        switch (state) {
        case 0:
            clip = 0x145;
            break;
        case 1:
            clip = 0x146;
            break;
        default:
            clip = 0x147;
            break;
        }
        break;
    case 1:
        switch (state) {
        case 0:
            clip = 0x153;
            break;
        case 1:
            clip = 0x154;
            break;
        default:
            clip = 0x155;
            break;
        }
        break;
    case 3:
        switch (state) {
        case 0:
            clip = 0x165;
            break;
        case 1:
            clip = 0x164;
            break;
        default:
            clip = 0x163;
            break;
        }
        break;
    case 4:
        switch (state) {
        case 0:
            clip = 0x172;
            break;
        case 1:
            clip = 0x171;
            break;
        default:
            clip = 0x173;
            break;
        }
        break;
    default:
        switch (state) {
        case 0:
            clip = 0x182;
            break;
        case 1:
            clip = 0x183;
            break;
        default:
            clip = 0x181;
            break;
        }
        break;
    }
    rider->RiderAnim->play(clip, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", playRandomStateClip__16cFE3DBoardObject);
#ifdef SKIP_ASM
// The same with one of three clips picked at random (the first one unless the screen's state is 5).
void cFE3DBoardObject::playRandomStateClip()
{
    cBoarder* rider = Screen->Module->Riders[Player];
    if (!rider->RiderAnim && !rider->Model.InUse) {
        return;
    }
    int state = 0;
    unsigned int random = BXrand() % 3;
    if (Screen->ScreenId != 5) {
        state = random;
    }
    ClipState = state;
    int clip;
    switch (Screen->Module->getRiderId(Player)) {
    case 6:
        switch (state) {
        case 0:
            clip = 0x138;
            break;
        case 1:
            clip = 0x139;
            break;
        default:
            clip = 0x13A;
            break;
        }
        break;
    case 7:
        switch (state) {
        case 0:
            clip = 0x118;
            break;
        case 1:
            clip = 0x119;
            break;
        default:
            clip = 0x11A;
            break;
        }
        break;
    case 0:
        switch (state) {
        case 0:
            clip = 0x128;
            break;
        case 1:
            clip = 0x129;
            break;
        default:
            clip = 0x12A;
            break;
        }
        break;
    case 2:
        clip = 0x148;
        break;
    case 1:
        clip = 0x156;
        break;
    case 3:
        clip = 0x166;
        break;
    case 4:
        switch (state) {
        case 0:
            clip = 0x175;
            break;
        case 1:
            clip = 0x174;
            break;
        default:
            clip = 0x176;
            break;
        }
        break;
    default:
        switch (state) {
        case 0:
            clip = 0x185;
            break;
        case 1:
            clip = 0x186;
            break;
        default:
            clip = 0x184;
            break;
        }
        break;
    }
    rider->RiderAnim->play(clip, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", loadRiderModel__16cFE3DBoardObject);
#ifdef SKIP_ASM
// 96.2%: checked against the assembly; the same calls and stores; registers
void cFE3DBoardObject::loadRiderModel()
{
    Screen->Module->func_00168030();
    tRaceRoster* roster = gGameData.getRoster();
    tRosterEntry* entry = &roster->Players[0];
    entry->SpecialBoard = kSpecialBoardNone;
    int player = static_cast<signed char>(Player);
    int rider = gGameData.getRiderId(player);
    entry->Goofy = kStanceRegular;
    entry->BoardKind = static_cast<tBoardKind>(courseOf(rider, Board).Kind);
    entry->BoardTextureId = static_cast<tRiderTexture>(gGameData.getSlotBoardTextureId(player, Board));
    entry->BodyModelId = static_cast<tRiderModel>(gGameData.getSlotBodyModelId(player));
    entry->SuitTextureId = static_cast<tRiderTexture>(gGameData.getSlotSuitTextureId(player, Outfit));
    entry->HeadModelId = static_cast<tRiderModel>(gGameData.getSlotHeadModelId(player));
    entry->HeadTextureId = static_cast<tRiderTexture>(gGameData.getSlotHeadTextureId(player));
    rider = gGameData.getRiderId(player);
    tRiderDef* record = &gRiderRecords[rider];
    entry->Scale = record->Scale;
    cBoarder* boarder = Screen->Module->Riders[static_cast<signed char>(Player)];
    if (KeepsModel) {
        KeepsModel = 0;
        PartFlags.func_001E9480();
        boarder->Model.InUse = 0;
    } else {
        PartFlags.func_001E93B8();
        releaseRiderModel();
    }
    boarder->setEntry(0, entry);
    ASSERT(!LoadSlot);
    LoadSlot = queueRiderLoad(&Screen->Module->RiderLoader, boarder, 1, PartFlags);
    Rider = gCharSelCursor;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", releaseRiderModel__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::releaseRiderModel()
{
    cBoarder* rider = Screen->Module->Riders[Player];
    if (rider) {
        rider->dropModel();
    }
    if (LoadSlot >= 0) {
        Screen->Module->RiderLoader.freeSlot(LoadSlot);
        LoadSlot = -1;
    }
}
#endif

#ifdef SKIP_ASM
struct tBoardCamera {
    float X, Y, Z, Yaw, Pitch;
};
extern tBoardCamera kCharSelectCameras[];
extern tBoardCamera kCharCustomCameras[];
void func_001BD328(cGraphicsMan* graphics, const t4Vector& position, float pitch, float yaw, float roll);
float angleFromCentre(float angle, float centre);
void clearRiderModelPose(tRiderModelPose* pose);
extern "C" void func_00131838(cGraphicsMan* graphics);
extern "C" void lessonManSetViewportPerspective(cGraphicsMan* graphics, float fov, float zNear, float zFar);
#endif

INCLUDE_ASM("_Unknown/tu_00177900", draw__16cFE3DBoardObject);
#ifdef SKIP_ASM
// The pose of the rider's model that the picture is framed on (descriptive view).
struct tBoardModelView {
    /* 0x0000 */ char Unknown0000[0x472C];
    /* 0x472C */ t3Vector Offset;
    /* 0x4738 */ int Unknown4738;
    /* 0x473C */ float Scale;
};
// Descriptive name (an inline of the original).
static inline bool differs(const t4Vector& a, const t4Vector& b)
{
    return !(a.Vector.X == b.Vector.X && a.Vector.Y == b.Vector.Y && a.Vector.Z == b.Vector.Z &&
             a.Vector.W == b.Vector.W);
}
// Draws the board screen's rider and board: a camera of the board's own, the two turns moving on, and both models.
void cFE3DBoardObject::draw()
{
    if (!static_cast<cFE3DRiderScreen*>(Screen)->Module->Riders[Player]->Model.InUse) {
        return;
    }
    gGraphicsMan.pushMatrix();
    lessonManSetViewportPerspective(&gGraphicsMan, 0.3926991f, 10.0f, 5000.0f);
    const tBoardCamera* cameras = static_cast<cFE3DRiderScreen*>(Screen)->ScreenId == 5
                                      ? kCharCustomCameras
                                      : kCharSelectCameras;
    const tBoardCamera* camera = &cameras[Rider];
    t4Vector vector(camera->X, camera->Y, camera->Z, 1.0f);
    func_001BD328(&gGraphicsMan, vector, camera->Pitch, camera->Yaw, 0.0f);
    if (!IsShadowPass) {
        if (RiderTurn) {
            int elapsed = (gApplication.Unknown6DC - RiderTurnFrame) % 120;
            RiderAngle = RiderTurnStart + RiderTurn * elapsed * 2 * 3.1415927f / 120.0f;
        }
        if (differs(RiderPlaceNow, RiderPlace)) {
            RiderPlaceNow = RiderPlaceNow + (RiderPlace - RiderPlaceNow) / 20.0f;
        }
        if (RiderAngleNow != RiderAngle) {
            RiderAngleNow += angleFromCentre(RiderAngle, RiderAngleNow) / 10.0f;
        }
    }
    float turn = angleFromCentre(RiderAngleNow, 0.0f);
    RiderAngleNow = turn;
    vector = RiderPlaceNow;
    t4Matrix matrix;
    reinterpret_cast<tDrawMatrix*>(&matrix)->identity();
    matrix.translate(vector);
    matrix.rotate(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), turn);
    cBoarder* rider = static_cast<cFE3DRiderScreen*>(Screen)->Module->Riders[Player];
    tUnknown1EE3E8* body = &rider->Model;
    t4Vector scaled(reinterpret_cast<tBoardModelView*>(rider)->Scale * reinterpret_cast<tBoardModelView*>(rider)->Offset, 1.0f);
    matrix.translate(scaled);
    body->poseBody(&matrix);
    t4Matrix boardMatrix;
    if (!IsShadowPass) {
        if (BoardTurn) {
            int elapsed = (gApplication.Unknown6DC - BoardTurnFrame) % 120;
            BoardAngle = BoardTurnStart + BoardTurn * elapsed * 2 * 3.1415927f / 120.0f;
        }
        if (differs(BoardPlaceNow, BoardPlace)) {
            BoardPlaceNow = BoardPlaceNow + (BoardPlace - BoardPlaceNow) / 20.0f;
        }
        if (BoardAngleNow != BoardAngle) {
            BoardAngleNow += angleFromCentre(BoardAngle, BoardAngleNow) / 10.0f;
        }
    }
    tUnknown1EE3E8* model = &rider->Model;
    BoardAngleNow = angleFromCentre(BoardAngleNow, 0.0f);
    reinterpret_cast<tDrawMatrix*>(&boardMatrix)->identity();
    clearRiderModelPose(&model->Unknown3E30[1]);
    boardMatrix.translate(BoardPlaceNow + t4Vector(kRiderPreviews[Rider].X, 0.0f, kRiderPreviews[Rider].Y, 0.0f));
    boardMatrix.rotate(t4Vector(0.0f, 1.0f, 0.0f, 0.0f), 1.5707964f);
    boardMatrix.rotate(t4Vector(1.0f, 0.0f, 0.0f, 0.0f), BoardAngleNow);
    model->poseBoard(&boardMatrix);
    model->poseMeshes(2);
    func_00131838(&gGraphicsMan);
    static_cast<cFE3DRiderScreen*>(Screen)->drawRider(rider, IsShadowPass, 0);
    static_cast<cFE3DRiderScreen*>(Screen)->drawPreview(rider, IsShadowPass);
    gGraphicsMan.popMatrix();
    gPS2GraphicsMan.SetVu1Program(0, 0);
    func_00131838(&gGraphicsMan);
}

#endif

INCLUDE_ASM("_Unknown/tu_00177900", updateBoardClip__16cFE3DBoardObject);
#ifdef SKIP_ASM
// Ends the player's board clip: stops the part while it is shown, else loads the requested one once it is ready.
void cFE3DBoardObject::updateBoardClip()
{
    cBoarder* rider = Screen->Module->Riders[Player];
    if (rider->Model.InUse) {
        if (rider->RiderAnim) {
            rider->RiderAnim->updateAnimation(1.0f);
            rider->RiderAnim->expireAnimation();
        }
        return;
    }
    if (LoadSlot >= 0) {
        tUnknown1E8970* loader = &Screen->Module->RiderLoader;
        if (loader->isSlotLoaded(LoadSlot)) {
            Screen->Module->RiderLoader.finishLoad(LoadSlot);
            Screen->Module->RiderLoader.freeSlot(LoadSlot);
            LoadSlot = -1;
            playRandomStateClip();
            float from = RiderAngle;
            BoardTurnStart = BoardAngle;
            RiderTurnFrame = gApplication.Unknown6DC;
            RiderTurnStart = from;
            BoardTurnFrame = gApplication.Unknown6DC;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", storeChoice__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::storeChoice()
{
    gGameData.setBoard(Player, Board);
    gGameData.setOutfit(Player, Outfit);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", loadChoice__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::loadChoice()
{
    Board = static_cast<tBoardChoice>(gGameData.getBoard(static_cast<signed char>(Player)));
    Outfit = gGameData.getOutfit(static_cast<signed char>(Player));
    if (!gGameData.hasBoard(static_cast<signed char>(Player), Board)) {
        int i;
        for (i = 0; i < 0xB; i++) {
            if (gGameData.hasBoard(static_cast<signed char>(Player), i)) {
                break;
            }
        }
        if (i >= 0xB) {
            i = 0;
        }
        Board = static_cast<tBoardChoice>(i);
    }
    if (!gGameData.hasOutfit(static_cast<signed char>(Player), Outfit)) {
        int i;
        for (i = 0; i < 4; i++) {
            if (gGameData.hasOutfit(static_cast<signed char>(Player), i)) {
                break;
            }
        }
        if (i >= 4) {
            i = 0;
        }
        Outfit = i;
    }
    if (static_cast<signed char>(Player) == 1) {
        int chosen = Outfit;
        if (gGameData.getRiderId(0) == gGameData.getRiderId(1) && chosen == gGameData.getOutfit(0)) {
            chosen = 0; // the local is used again: retail keeps the counter in its register
            while (gGameData.hasOutfit(static_cast<signed char>(Player), chosen)) {
                if (chosen != gGameData.getOutfit(0)) {
                    Outfit = chosen;
                    return;
                }
                chosen++;
                ASSERT(chosen < 4);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __16cFE3DRiderScreenP11tFE3DModule);
#ifdef SKIP_ASM
// The value's font is the module's, read through the screen after the label's widget is set up.
inline cFE3DTextWidget::cFE3DTextWidget(const char* label, const char* text, cFE3DScreen* screen)
    : cFE3DWidget(label)
{
    Text = text;
    ExtentFont = 0;
    WideText = 0;
    ValueFont = &screen->Module->LocaleFont;
}
cFE3DRiderScreen::cFE3DRiderScreen(tFE3DModule* module)
    : cFE3DScreen(module),
      RankingHidden(kTrue),
      RankingItem("RANKING", "", this)
{
    RankColumn = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", addRankingObjects__16cFE3DRiderScreen);
#ifdef SKIP_ASM
void cFE3DRiderScreen::addRankingObjects()
{
    for (int i = 0; i < 10; i++) {
        addObject(kRankObjects[i], 9);
    }
    updateRanking();
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", draw__16cFE3DRiderScreenP5cFont);
#ifdef SKIP_ASM
// The rider screen's draw: the heading and a marker under it.
void cFE3DRiderScreen::draw(cFont* font)
{
    cFE3DScreen::draw(font);
    if (!RankingHidden) {
        RankingItem.draw(font, 0x2D, -0x3A, 0.8f);
        float x = RankColumn * 8.8f + -17.0f;
        gGraphicsMan.SetDrawLayer(0xC);
        gGraphicsMan.SetBlendMode(3);
        gGraphicsMan.BoarderRenderSetTexture(-1, 1);
        tARGB colour;
        colour.A = 1.0f;
        colour.R = 1.0f;
        colour.G = 1.0f;
        colour.B = 1.0f;
        gShapeRenderer.setColour(colour);
        gShapeRenderer.drawTriangle(x - 3.5f, -83.0f, x, -79.0f, x + 3.5f, -83.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", hideRanking__FP16cFE3DRiderScreen);
#ifdef SKIP_ASM
void hideRanking(cFE3DRiderScreen* screen)
{
    screen->RankingHidden = kTrue;
    for (int i = 0; i < 10; i++) {
        screen->hideObject(kRankObjects[i]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", showRanking__FP16cFE3DRiderScreen);
#ifdef SKIP_ASM
void showRanking(cFE3DRiderScreen* screen)
{
    screen->RankingHidden = kFalse;
    for (int i = 0; i < 10; i++) {
        screen->showObject(kRankObjects[i]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", updateRanking__16cFE3DRiderScreen);
#ifdef SKIP_ASM
void cFE3DRiderScreen::updateRanking()
{
    static tFE3DColourInit normal(1.0f, 2.0f, 0.0f, 0.0f);
    static tFE3DColourInit chosen(1.0f, 2.0f, 2.0f, 0.0f);
    RankColumn = 9 - gGameData.getRank(Module->Player);
    ASSERT(static_cast<unsigned int>(RankColumn) < 10);
    int i = 0;
    cFE3DTextWidget& title = RankingItem;
    for (; i < 10; i++) {
        int id = kRankObjects[i];
        if (i != RankColumn) {
            resetObjectMatrix(id);
            scaleObject(id, 1.0f);
            setObjectColour(id, normal);
        } else {
            resetObjectMatrix(id);
            scaleObject(id, 1.5f);
            setObjectColour(id, chosen);
        }
    }
    title.WideText = gGameData.getRankText(Module->Player);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", drawRider__16cFE3DRiderScreenP8cBoarderii);
#ifdef SKIP_ASM
// Draws the rider (or with `board` its board) lit by one light: dimmed when what is chosen is locked, and not at
// all then in the pass that `shadow` asks for.
void cFE3DRiderScreen::drawRider(cBoarder* rider, int shadow, int board)
{
    int locked;
    float brightness = 1.0f;
    if (board) {
        locked = !gGameData.hasBoard(Module->Player, Board->Board);
    } else if (ScreenId == 4) {
        int player = Module->Player;
        locked = !gGameData.isRiderOpen(gGameData.getRiderId(player));
    } else {
        locked = 0;
        if (!gGameData.hasOutfit(Module->Player, Board->Outfit)) {
            locked = 1;
        }
        if (Module->Player == 1) {
            int chosen = Board->Outfit;
            if (gGameData.getRiderId(0) == gGameData.getRiderId(1)) {
                if (chosen == gGameData.getOutfit(0)) {
                    locked = 1;
                }
            }
        }
    }
    if (!locked && shadow) {
        return;
    }
    int layer = gGraphicsMan.getDrawLayer();
    float ambient;
    if (!shadow) {
        if (locked) {
            ambient = 0.0f;
            gGraphicsMan.SetBlendMode(1);
            gGraphicsMan.SetDrawLayer(0xC);
        } else {
            ambient = 1.0f;
            gGraphicsMan.SetBlendMode(0);
            gGraphicsMan.SetDrawLayer(0xD);
        }
    } else {
        ambient = 0.3f;
        gGraphicsMan.SetBlendMode(3);
        gGraphicsMan.SetDrawLayer(0xD);
    }
    float level = brightness * 0.4f;
    tLightMats lights;
    setLightMats(&lights, t4Vector(ambient, level, level, level), t4Vector(0.0f, 0.0f, 0.0f, 0.0f),
                 t4Vector(0.0f, 0.0f, 0.0f, 0.0f), t4Vector(0.707f, -0.707f, 0.0f, 0.0f),
                 t4Vector(0.0f, brightness, brightness, brightness), t4Vector(0.0f, 0.0f, 0.0f, 0.0f),
                 t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
    gPS2GraphicsMan.SetLightMats(lights);
    gGraphicsMan.SetPixelTest(1, 0, 0.08f);
    gGraphicsMan.SetDepthMask(0);
    tUnknown1EE3E8* mesh = &rider->Model;
    mesh->drawParts(board);
    if (!board) {
        mesh->drawBlended();
    }
    gGraphicsMan.SetDepthMask(1);
    gGraphicsMan.SetPixelTest(2, 0, 0.08f);
    gGraphicsMan.SetDrawLayer(layer);
    clearLightMats(&lights);
    gPS2GraphicsMan.SetLightMats(lights);
}

#endif

INCLUDE_ASM("_Unknown/tu_00177900", __19cFE3DCharCustScreenP11tFE3DModulei);
#ifdef SKIP_ASM
cFE3DCharCustScreen::cFE3DCharCustScreen(tFE3DModule* module, int player)
    : cFE3DRiderScreen(module), Player(player), IsChoosing(kFalse), RightArrowUntil(0), LeftArrowUntil(0), IsSpendingPoints(kFalse),
        Popup(0),
      BoardName("BOARDNAME", "")
{
    Module->RiderLoader.setFileManagers(&Module->ModelFile, &Module->TextureFile);
    cFE3DTextWidget* name = &BoardName;
    name->Align = kFalse;
    
    ScreenId = 5;
    Board = 0;
    AsksToReset = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_19cFE3DCharCustScreen);
#ifdef SKIP_ASM
cFE3DCharCustScreen::~cFE3DCharCustScreen()
{
    delete Board;
    delete MemoryCard;
    delete Popup;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", addScreenEntries__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
// 95.5%: checked against the assembly; the same calls and stores; the order of some and the registers
void cFE3DCharCustScreen::addScreenEntries()
{
    addScreenObjects(1, 0x1D);
    setEntries(gCharCustomEntries, Module->Player, -1);
    setHelpLists(0, kCharCustomHelp);
    addHiddenObject(0x13E, 8);
    addObject(0x141, 8);
    addHiddenObject(0x325, 9);
    if (Module->Player == 0) {
        addObject(0x12D, 8);
        addHiddenObject(0x140, 8);
    } else {
        addObject(0x12C, 8);
        addHiddenObject(0x13F, 8);
    }
    addRankingObjects();
    ASSERT(!Board);
    cFE3DBoardObject* board = new ("3DCharObj", 0x10) cFE3DBoardObject(this, static_cast<char>(Module->Player));
    Board = board;
    board->Unknown2C8 = kTrue;
    int rider = gGameData.getRiderId(Module->Player);
    BoardName.WideLabel = 0;
    MustShowPoints = kFalse;
    BoardName.Label = reinterpret_cast<const char*>(courseOf(rider, Board->Board).Name);
    if (gGameData.getPoints(0)) {
        IsSpendingPoints = kTrue;
        MustShowPoints = kTrue;
        IsPulseHeld = kTrue;
        IsPulseHeldHigh = 1;
        StatCursor = 0;
    } else {
        IsSpendingPoints = kFalse;
    }
    MemoryCard = 0;
    State = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", onInput__19cFE3DCharCustScreeni);
#ifdef SKIP_ASM
// Gives a text widget its label (an inline here; the descriptive name is setLabel's, which is the same).
static inline void setText(cFE3DTextWidget* widget, const char* label)
{
    widget->WideLabel = 0;
    widget->Label = label;
}
// Descriptive names, as is that these are inlines: starts turning the rider unless it turns that way already.
static inline void turnPitch(cFE3DBoardObject* board, int way)
{
    if (board->RiderTurn != way) {
        board->RiderTurnStart = board->RiderAngle;
        board->RiderTurnFrame = gApplication.Unknown6DC;
        board->RiderTurn = way;
    }
}
static inline void turnYaw(cFE3DBoardObject* board, tBoardTurn way)
{
    board->BoardKeepsTurning = kFalse;
    if (board->BoardTurn != way) {
        board->BoardTurnStart = board->BoardAngle;
        board->BoardTurnFrame = gApplication.Unknown6DC;
        board->BoardTurn = way;
    }
}
// The customising screen's input while the preview is used: turning and zooming the rider, and on the three lists
// choosing a rider's part.
int cFE3DCharCustScreen::onInput(int arg)
{
    if (!IsSpendingPoints && !AsksToReset) {
        int player = Module->Player;
        int buttons = getInput(player);
        cFE3DBoardObject* board = Board;
        if (board) {
            if (IsChoosing) {
                int held = gPadCache.GetPad(player)->Buttons;
                switch (getCursorId(player)) {
                case 0x175:
                    if (held & 0x2000) {
                        turnPitch(Board, 1);
                    } else if (held & 0x1000) {
                        turnPitch(Board, -1);
                    } else {
                        Board->RiderTurn = 0;
                    }
                    Board->BoardTurn = static_cast<tBoardTurn>(0);
                    Board->BoardAngle = 3.1415927f;
                    Board->RiderPlace = gPreviewRiderNear;
                    Board->BoardPlace = gPreviewBoardHome;
                    break;
                case 0x174:
                    if (held & 0x2000) {
                        turnYaw(Board, static_cast<tBoardTurn>(1));
                    } else if (held & 0x1000) {
                        turnYaw(Board, static_cast<tBoardTurn>(-1));
                    } else if (!Board->BoardKeepsTurning) {
                        Board->BoardTurn = static_cast<tBoardTurn>(0);
                    }
                    Board->RiderTurn = 0;
                    Board->RiderAngle = 1.5707964f;
                    Board->RiderPlace = gPreviewRiderHome;
                    Board->BoardPlace = gPreviewBoardNear;
                    break;
                default:
                    Board->RiderAngle = 1.5707964f;
                    Board->BoardAngle = 3.1415927f;
                    Board->RiderTurn = 0;
                    Board->BoardTurn = static_cast<tBoardTurn>(0);
                    Board->RiderPlace = gPreviewRiderHome;
                    Board->BoardPlace = gPreviewBoardHome;
                    break;
                }
            } else {
                Board->RiderAngle = 1.5707964f;
                Board->BoardAngle = 3.1415927f;
                Board->RiderTurn = 0;
                Board->BoardTurn = static_cast<tBoardTurn>(0);
                Board->BoardKeepsTurning = kFalse;
                Board->RiderPlace = gPreviewRiderHome;
                Board->BoardPlace = gPreviewBoardHome;
            }
        }
        if (buttons) {
            if (!IsChoosing) {
                if (buttons & 0x880) {
                    sayEntry(Module->Player);
                } else if (buttons & 0x120) {
                    gpBXAudio->PlayFrontEndSelect();
                    Module->func_00168030();
                    return 3;
                } else if (buttons & 0x10) {
                    gpBXAudio->PlayFrontEndSelect();
                    Module->func_00168030();
                    changeScreen(7, -1);
                    Module->FadesToWhite = 1;
                    return 4;
                }
            }
            switch (getCursorId(player)) {
            case 0x173:
                if (buttons & 0x880) {
                    gpBXAudio->PlayFrontEndSelect();
                    Module->func_00168030();
                    Board->storeChoice();
                    int screen;
                    int value;
                    Module->getNextScreen(&screen, &value);
                    changeScreen(screen, value);
                    if (screen == 3) {
                        gGameData.saveRecords();
                        gGameData.applyOptions();
                    }
                    Module->FadesToWhite = 1;
                    return 4;
                }
                break;
            case 0x172:
                if (buttons & 0x880) {
                    sayEntry(Module->Player);
                    changeScreen(6, 0);
                    Module->FadesToWhite = 1;
                    return 4;
                }
                break;
            case 0x175:
                if (buttons & 0x880) {
                    if (!isChoiceLocked()) {
                        sayEntry(Module->Player);
                        gpBXAudio->PlayFrontEndSelect();
                        if (!IsChoosing) {
                            OutfitBefore = Board->Outfit;
                        }
                        IsChoosing = static_cast<tBool>(static_cast<int>((IsChoosing ^ 1) != 0));
                    } else {
                        gpBXAudio->PlayValueLimit();
                    }
                } else if (buttons & 0x120) {
                    gpBXAudio->PlayFrontEndSelect();
                    if (!gGameData.hasOutfit(Module->Player, OutfitBefore)) {
                        for (OutfitBefore = 0; OutfitBefore < 4; OutfitBefore++) {
                            if (gGameData.hasOutfit(Module->Player, OutfitBefore)) {
                                break;
                            }
                        }
                    }
                    if (OutfitBefore >= 4) {
                        OutfitBefore = 0;
                    }
                    Board->Outfit = OutfitBefore;
                    Board->storeChoice();
                    Board->KeepsModel = 1;
                    Board->loadRiderModel();
                    IsChoosing = kFalse;
                } else if (IsChoosing == 1) {
                    int index = Board->Outfit;
                    if (buttons & 0x18000C) {
                        gpBXAudio->PlayValueChange();
                    }
                    if (buttons & 0x80004) {
                        LeftArrowUntil = 0;
                        index++;
                        RightArrowUntil = gApplication.Unknown6DC + 0x18;
                    } else if (buttons & 0x100008) {
                        RightArrowUntil = 0;
                        index--;
                        LeftArrowUntil = gApplication.Unknown6DC + 0x18;
                    }
                    if (index >= 4) {
                        index = 0;
                    } else if (index < 0) {
                        index = 3;
                    }
                    if (Board->Outfit != index && Board) {
                        Board->Outfit = index;
                        Board->storeChoice();
                        Board->KeepsModel = 1;
                        Board->loadRiderModel();
                    }
                }
                break;
            case 0x174:
                if (buttons & 0x880) {
                    if (!isChoiceLocked()) {
                        gpBXAudio->PlayFrontEndSelect();
                        sayEntry(Module->Player);
                        if (!IsChoosing) {
                            BoardBefore = Board->Board;
                        }
                        IsChoosing = IsChoosing != 1 ? kTrue : kFalse;
                        cFE3DBoardObject* board = Board;
                        board->BoardTurnFrame = gApplication.Unknown6DC;
                        board->BoardTurnStart = board->BoardAngle;
                        board->BoardKeepsTurning = kTrue;
                        board->BoardTurn = static_cast<tBoardTurn>(1);
                    } else {
                        gpBXAudio->PlayValueLimit();
                    }
                } else if (buttons & 0x120) {
                    gpBXAudio->PlayFrontEndSelect();
                    if (!gGameData.hasBoard(Module->Player, BoardBefore)) {
                        for (BoardBefore = 0; BoardBefore < 11; BoardBefore++) {
                            if (gGameData.hasBoard(Module->Player, BoardBefore)) {
                                break;
                            }
                        }
                    }
                    if (BoardBefore >= 11) {
                        BoardBefore = 0;
                    }
                    Board->Board = static_cast<tBoardChoice>(BoardBefore);
                    Board->storeChoice();
                    Board->loadRiderModel();
                    int rider = gGameData.getRiderId(Module->Player);
                    IsChoosing = kFalse;
                    setText(&BoardName, reinterpret_cast<const char*>(courseOf(rider, Board->Board).Name));
                } else if (IsChoosing == 1) {
                    int index = Board->Board;
                    if (buttons & 0x18000C) {
                        gpBXAudio->PlayValueChange();
                    }
                    if (buttons & 0x80004) {
                        LeftArrowUntil = 0;
                        index++;
                        RightArrowUntil = gApplication.Unknown6DC + 0x18;
                    } else if (buttons & 0x100008) {
                        RightArrowUntil = 0;
                        index--;
                        LeftArrowUntil = gApplication.Unknown6DC + 0x18;
                    }
                    if (index >= 11) {
                        index = 0;
                    } else if (index < 0) {
                        index = 10;
                    }
                    if (Board) {
                        if (Board->Board != index) {
                            Board->Board = static_cast<tBoardChoice>(index);
                            Board->loadRiderModel();
                        }
                        Board->storeChoice();
                        int rider = gGameData.getRiderId(Module->Player);
                        setText(&BoardName, reinterpret_cast<const char*>(courseOf(rider, Board->Board).Name));
                    }
                }
                break;
            }
        }
    }
    return 0;
}

#endif

INCLUDE_ASM("_Unknown/tu_00177900", openItemPopup__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
// Descriptive name (an inline of the original, inferred from the order of the loads and stores).
static inline void placePopup(cFE3DPopup* popup, int x, int y)
{
    popup->ItemSpacing = 0xF;
    popup->ItemX = x;
    popup->ItemY = y;
}
// Opens the popup for the item under the cursor.
void cFE3DCharCustScreen::openItemPopup()
{
    ASSERT(Popup == 0);
    updateRanking();
    if (IsSpendingPoints) {
        cFE3DStatsPopup* popup = new ("CharCust", 0x80000010) cFE3DStatsPopup(Module, this, 0, 0, 0, -0x28, 0xF);
        Popup = popup;
        popup->ItemsTakeInput = kFalse;
        showRanking(this);
        return;
    }
    switch (getCursorId(Module->Player)) {
    case 0x173:
    case 0x174:
        Popup = new ("CharCust", 0x80000010) cFE3DStatsPopup(Module, this, 0, 1, 0, -0x28, 0xF);
        showRanking(this);
        break;
    case 0x175: {
        cFE3DPopup* popup = new ("CharCust", 0x80000010) cFE3DRiderDetailsPopup(Module, this);
        placePopup(popup, 0x32, -0x32);
        Popup = popup;
        hideRanking(this);
        break;
    }
    case 0x172: {
        cFE3DPopup* popup = new ("CharCust", 0x80000010) cFE3DTrickDetailsPopup(Module, this);
        placePopup(popup, 0x32, -0x32);
        Popup = popup;
        hideRanking(this);
        break;
    }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", process__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
// The customising screen's input, by its state: the lists and the points popup, the save question, the save itself
// and the return from it.
int cFE3DCharCustScreen::process()
{
    switch (State) {
    case 0: {
        if (MustShowPoints) {
            hideEntries(Module->Player);
            unhighlightEntry(getCursorId(Module->Player), Module->Player);
            showObject(0x13E);
            hideObject(0x141);
            if (Module->Player == 0) {
                hideObject(0x12D);
                showObject(0x140);
            } else {
                hideObject(0x12C);
                showObject(0x13F);
            }
            showObject(0x325);
            MustShowPoints = kFalse;
        }
        if (!Popup) {
            openItemPopup();
        }
        int player = Module->Player;
        if (Board) {
            Board->updateBoardClip();
        }
        if (IsChoosing) {
            holdPulseHigh();
            int result = onInput(0);
            if (result) {
                return result;
            }
            break;
        }
        if (IsSpendingPoints) {
            ASSERT(Popup);
            int buttons = getInput(player);
            Popup->input(buttons);
            if (buttons & 0x80004) {
                if (gGameData.raiseStat(player, StatCursor)) {
                    gpBXAudio->PlayValueChange();
                } else {
                    gpBXAudio->PlayValueLimit();
                }
            } else if (buttons & 0x100008) {
                if (gGameData.lowerStat(player, StatCursor)) {
                    gpBXAudio->PlayValueChange();
                } else {
                    gpBXAudio->PlayValueLimit();
                }
            } else if (buttons & 0x40002) {
                if (++StatCursor >= 4) {
                    StatCursor = 0;
                }
            } else if (buttons & 0x20001) {
                if (--StatCursor < 0) {
                    StatCursor = 3;
                }
            } else if (buttons & 0x880) {
                if (!gGameData.getPoints(Module->Player)) {
                    gpBXAudio->PlayFrontEndSelect();
                    gGameData.takeSoundOptions();
                    State = 1;
                    gGameData.HasUnsavedChanges = 1;
                } else {
                    gpBXAudio->PlayValueLimit();
                }
            }
            return 0;
        }
        if (AsksToReset) {
            int buttons = getInput(player);
            if (buttons & 0x880) {
                gGameData.resetRider(player);
                Board->loadChoice();
                Board->loadRiderModel();
            }
            if (buttons & 0x9A0) {
                gpBXAudio->PlayFrontEndSelect();
                closeMessageBox();
                releasePulse();
                AsksToReset = 0;
            }
            return 0;
        }
        releasePulse();
        int before = getCursorId(player);
        inputMenu(player);
        int result = cFE3DScreen::process();
        if (getCursorId(player) != before) {
            delete Popup;
            Popup = 0;
            openItemPopup();
        }
        if (result == 4) {
            Module->FadesToWhite = 1;
        }
        return result;
    }
    case 1:
        hideObject(0x325);
        hideRanking(this);
        State = 2;
        break;
    case 2: {
        int buttons = getInput(Module->Player);
        if (buttons & 0x880) {
            closeMessageBox();
            ASSERT(MemoryCard == 0);
            MemoryCard = new ("FEMCOverlay", 0x10) cFE3DMCOverlay(Module, this, 1, 1);
            IsHelpHidden = 1;
            hideObject(0x35B);
            hideObject(0x358);
            hideObject(0x359);
            State = 3;
        } else if (buttons & 0x120) {
            State = 4;
        }
        break;
    }
    case 3:
        MemoryCard->process();
        if (MemoryCard->IsClosed) {
            MemoryCard->cleanUp();
            int saved = MemoryCard->mSaved;
            delete MemoryCard;
            MemoryCard = 0;
            resetObjectMatrix(0x35A);
            hideObject(0x35A);
            resetObjectMatrix(0x359);
            resetObjectMatrix(0x358);
            resetObjectMatrix(0x35B);
            showObject(0x35B);
            IsHelpHidden = 0;
            if (saved) {
                State = 4;
            } else {
                showRanking(this);
                showObject(0x325);
                State = 0;
            }
        }
        break;
    case 4:
        IsSpendingPoints = kFalse;
        gGameData.applyOptions();
        showEntries(Module->Player);
        highlightEntry(getCursorId(Module->Player), Module->Player);
        hideObject(0x13E);
        showObject(0x141);
        if (Module->Player == 0) {
            showObject(0x12D);
            hideObject(0x140);
        } else {
            showObject(0x12C);
            hideObject(0x13F);
        }
        hideObject(0x325);
        releasePulse();
        delete Popup;
        Popup = 0;
        openItemPopup();
        State = 0;
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", drawPreview__19cFE3DCharCustScreenP8cBoarderi);
#ifdef SKIP_ASM
void cFE3DCharCustScreen::drawPreview(cBoarder* rider, int shadow)
{
    drawRider(rider, shadow, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", update__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
void cFE3DCharCustScreen::update()
{
    cFE3DScreen::update();
    switch (State) {
    case 0:
    case 1:
    case 4:
        if (Popup) {
            Popup->update();
        }
        if (gAnimBankMan.updateStreaming()) {
            cFE3DBoardObject* board = Board;
            if (board) {
                int i = 1;
                do {
                    if (i == 2) {
                        board->IsShadowPass = 1;
                    } else {
                        board->IsShadowPass = 0;
                    }
                    board->draw();
                    board->IsShadowPass = 0;
                } while (i++ < 2);
            }
        }
        break;
    case 2:
        break;
    case 3:
        if (MemoryCard) {
            MemoryCard->updateScreen();
        }
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", drawWrappedText__19cFE3DCharCustScreenPCcffffii);
#ifdef SKIP_ASM
// Draws a wrapped text in a box: right aligned if asked, red until the given frame, else pulsing.
void cFE3DCharCustScreen::drawWrappedText(const char* text, float x, float y, float width, float height, int right,
    int until)
{
    cTextBlock box;
    box.init();
    box.setFont(&Module->MenuFont);
    box.setRect(x, y, width, height);
    box.setScale(1.5f, 1.0f);
    box.addText(text);
    if (right) {
        box.Centred = 0;
        box.RightAligned = 1;
    }
    if (gApplication.Unknown6DC < until) {
        box.TextColour = tARGB(1.0f, 1.0f, 0.0f, 0.0f);
    } else {
        float pulse = fCos((gApplication.Unknown6DC % 180) / 60.0f * 3.14159274f);
        box.TextColour = tARGB(EA::Math::fAbs(pulse) * 0.4f + 0.6f, 1.0f, 1.0f, 1.0f);
    }
    box.draw();
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", draw__19cFE3DCharCustScreenP5cFont);
#ifdef SKIP_ASM
// Draws the character screen: the two hints over the board or item, the title, the buttons and the popup.
void cFE3DCharCustScreen::draw(cFont* font)
{
    cFE3DRiderScreen::draw(font);
    switch (State) {
    case 0:
    case 1:
    case 2:
    case 4: {
        int player = Module->Player;
        if (Popup) {
            Popup->draw(font);
        }
        Module->func_001686C0(font);
        gGraphicsMan.SetDrawLayer(0xE);
        switch (getCursorId(player)) {
        case 0x175:
            if (IsChoosing) {
                float shift =
                    (Board ? kRiderPreviews[Board->Rider].Z : kRiderPreviews[7].Z) * 0.5f;
                drawWrappedText("<", -188.0f - shift, 0.0f, 14.0f, 30.0f, 1, LeftArrowUntil);
                drawWrappedText(">", shift + -188.0f, 0.0f, 14.0f, 30.0f, 0, RightArrowUntil);
            }
            break;
        case 0x174:
            if (IsChoosing) {
                drawWrappedText("<", -146.0f, -45.0f, 14.0f, 30.0f, 1, LeftArrowUntil);
                drawWrappedText(">", -55.0f, -45.0f, 14.0f, 30.0f, 0, RightArrowUntil);
            }
            break;
        }
        gGraphicsMan.SetDrawLayer(0xC);
        BoardName.draw(font, -0x2D, 0x76, 0.8f);
        if (State == 2) {
            const unsigned short* a = getUnquotedString(0x177);
            const unsigned short* b = getUnquotedString(0x77);
            const unsigned short* c = getUnquotedString(0x78);
            openMessageBox(font, a, b, c, 1);
        }
        if (State == 4) {
            closeMessageBox();
        }
        break;
    }
    case 3:
        if (MemoryCard) {
            MemoryCard->draw(font);
        }
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", getHelpChoice__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
int cFE3DCharCustScreen::getHelpChoice()
{
    if (State == 3) {
        return 0x63;
    } else if (IsSpendingPoints) {
        return StatCursor;
    } else if (IsChoosing) {
        switch (getCursorId(Module->Player)) {
        case 0x175:
            return Board->Outfit;
        case 0x174:
            return Board->Board;
        }
        return -1;
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", isChoiceLocked__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
// Whether what the screen shows cannot be taken (the start menu, or an item not owned or worn by the other player).
int cFE3DCharCustScreen::isChoiceLocked()
{
    if (IsSpendingPoints) {
        return gGameData.getPoints(Module->Player) != 0;
    } else if (IsChoosing) {
        switch (getCursorId(Module->Player)) {
        case 0x175:
            if (Module->Player == 1) {
                int item = Board->Outfit;
                if (gGameData.getRiderId(0) == gGameData.getRiderId(1)
                    && item == gGameData.getOutfit(0)) {
                    return 1;
                }
            }
            return gGameData.hasOutfit(Module->Player, Board->Outfit) ^ 1;
        case 0x174:
            return gGameData.hasBoard(Module->Player, Board->Board) ^ 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", initBoardObjectValues__Fv);
#ifdef SKIP_ASM
// Sets up the three colours the board object is lit with and its five positions, last first.
void initBoardObjectValues()
{
    gPreviewColour2.R = 1.0f;
    gPreviewColour2.G = 0.0758f;
    gPreviewColour2.B = 0.002f;
    gPreviewColour1.R = 1.0f;
    gPreviewColour1.G = 0.4746f;
    gPreviewColour1.B = 0.0f;
    gPreviewColour0.R = 1.0f;
    gPreviewColour0.G = 0.9645f;
    gPreviewColour0.B = 0.0f;
    gPreviewRiderHome.x() = -100.0f;
    gPreviewRiderHome.y() = 250.0f;
    gPreviewRiderHome.z() = -100.0f;
    gPreviewRiderHome.w() = 1.0f;
    gPreviewRiderNear.x() = -100.0f;
    gPreviewRiderNear.y() = 200.0f;
    gPreviewRiderNear.z() = -100.0f;
    gPreviewRiderNear.w() = 1.0f;
    gPreviewBoardHome.x() = -30.0f;
    gPreviewBoardHome.y() = 250.0f;
    gPreviewBoardHome.z() = -100.0f;
    gPreviewBoardHome.w() = 1.0f;
    gPreviewBoardNear.x() = -30.0f;
    gPreviewBoardNear.y() = 200.0f;
    gPreviewBoardNear.z() = -100.0f;
    gPreviewBoardNear.w() = 1.0f;
    gPreviewRiderSelect.x() = -100.0f;
    gPreviewRiderSelect.y() = 135.0f;
    gPreviewRiderSelect.z() = -100.0f;
    gPreviewRiderSelect.w() = 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_22cFE3DTrickDetailsPopup);
#ifdef SKIP_ASM
cFE3DTrickDetailsPopup::~cFE3DTrickDetailsPopup()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_22cFE3DRiderDetailsPopup);
#ifdef SKIP_ASM
cFE3DRiderDetailsPopup::~cFE3DRiderDetailsPopup()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", custScreenSetTexture__FP12cGraphicsManii);
#ifdef SKIP_ASM
void custScreenSetTexture(cGraphicsMan* graphics, int textureId, int context)
{
    if (textureId < 0) {
        gPS2GraphicsMan.SetTexture(-1, context);
    } else {
        gPS2GraphicsMan.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", custScreenSetDrawLayer__FP12cGraphicsMani);
#ifdef SKIP_ASM
void custScreenSetDrawLayer(cGraphicsMan* graphics, int layer)
{
    gPS2GraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", custScreenSetPixelTest__FP12cGraphicsManiif);
#ifdef SKIP_ASM
void custScreenSetPixelTest(cGraphicsMan* graphics, int value, int value2, float f)
{
    gPS2GraphicsMan.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", custScreenSetDepthMask__FP12cGraphicsMani);
#ifdef SKIP_ASM
void custScreenSetDepthMask(cGraphicsMan* graphics, int value)
{
    gPS2GraphicsMan.SetDepthMask(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", custScreenSetBlendMode__FP12cGraphicsMani);
#ifdef SKIP_ASM
void custScreenSetBlendMode(cGraphicsMan* graphics, int value)
{
    gPS2GraphicsMan.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", custScreenApplyView__FP12cGraphicsMan);
#ifdef SKIP_ASM
void custScreenApplyView(cGraphicsMan* graphics)
{
    gPS2GraphicsMan.ApplyView();
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", CustScreenSetViewportPerspective__12cGraphicsManfff);
#ifdef SKIP_ASM
void cGraphicsMan::CustScreenSetViewportPerspective(float fov, float zNear, float zFar)
{
    tView& view = ViewportStack[mViewportStackIdx];
    view.IsOrthographic = 0;
    view.ZNear = zNear;
    view.ZFar = zFar;
    view.Fov = fov;
    gPS2GraphicsMan.SetViewportPerspective(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", custScreenSetColour__9c2DRenderRC5tARGB);
#ifdef SKIP_ASM
void c2DRender::custScreenSetColour(const tARGB& colour)
{
    setColourValues(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", flashLeftArrow__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
void cFE3DCharCustScreen::flashLeftArrow()
{
    RightArrowUntil = 0;
    LeftArrowUntil = gApplication.Unknown6DC + 0x18;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", flashRightArrow__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
void cFE3DCharCustScreen::flashRightArrow()
{
    LeftArrowUntil = 0;
    RightArrowUntil = gApplication.Unknown6DC + 0x18;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", isSecondPromptEnabled__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
int cFE3DCharCustScreen::isSecondPromptEnabled()
{
    return IsSpendingPoints ^ 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", isRankingHidden__16cFE3DRiderScreen);
#ifdef SKIP_ASM
int cFE3DRiderScreen::isRankingHidden()
{
    return RankingHidden;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", drawPreview__16cFE3DRiderScreenP8cBoarderi);
#ifdef SKIP_ASM
// The rider screen's slot 22, empty.
void cFE3DRiderScreen::drawPreview(cBoarder* rider, int shadow)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", getBoardObject__16cFE3DRiderScreen);
#ifdef SKIP_ASM
cFE3DBoardObject* cFE3DRiderScreen::getBoardObject()
{
    return Board;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_16cFE3DRiderScreen);
#ifdef SKIP_ASM
cFE3DRiderScreen::~cFE3DRiderScreen()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", keepsModel__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::keepsModel()
{
    return KeepsModel;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", keepModel__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::keepModel()
{
    KeepsModel = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", dontKeepModel__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::dontKeepModel()
{
    KeepsModel = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", setOutfit__16cFE3DBoardObjecti);
#ifdef SKIP_ASM
void cFE3DBoardObject::setOutfit(int value)
{
    Outfit = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", setBoard__16cFE3DBoardObjecti);
#ifdef SKIP_ASM
void cFE3DBoardObject::setBoard(int value)
{
    Board = static_cast<tBoardChoice>(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", getOutfit__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::getOutfit()
{
    return Outfit;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", getBoard__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::getBoard()
{
    return Board;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E960__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017E960()
{
    Unknown2C8 = kTrue;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E970__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017E970()
{
    Unknown2C8 = kFalse;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E978__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::func_0017E978()
{
    return Unknown2C8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", clearRiderModelPose__FP15tRiderModelPose);
#ifdef SKIP_ASM
void clearRiderModelPose(tRiderModelPose* pose)
{
    MEM_fill(&pose->Entries[2], 0, 0x84);
    MEM_fill(pose->Offset, 0, sizeof(pose->Offset));
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", custScreenSetColour__9c2DRenderffff);
#ifdef SKIP_ASM
void c2DRender::custScreenSetColour(float a, float r, float g, float b)
{
    ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
    Colour.A = a;
    Colour.R = r;
    Colour.G = g;
    Colour.B = b;
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
int gStartScreenEntries[3] = { 794, -1, -1 };

int kOnePlayerModes[5] = { 6, 2, 3, 1, -1 };

int kTwoPlayerModes[4] = { 2, 3, 1, -1 };

int kCircuitModes[4] = { 6, 4, 5, -1 };

int kModePictureObjects[9] = { -1, 772, 773, 774, 773, 774, 780, -1, -1 };

int gTrackSelectEntries[33] = {
    405, 824, 785, -1, 403, 823, 787, -1, 397, 855, 781, -1, 400, 822, 784, -1, 401, 832, 786, -1, 398, 821, 783,
    -1, 396, 837, 782, -1, 395, 836, 788, -1, -1,
};

// Each course and its object on the screen.
tFE3DCourse kTrackSelectCourses[8] = {
    { 0, 405 }, { 5, 403 }, { 1, 400 }, { 8, 397 }, { 4, 401 }, { 3, 396 }, { 6, 398 }, { 9, 395 },
};

int kTrackSelectHelpUnder[94] = {
    -11, 0, 273, -999, -11, 1, 272, -999, -11, 2, 274, -999, -11, 3, 478, -999, -11, 4, 479, -999, -11, 5, 480,
    -999, -11, 6, 481, -999, -4, 405, 324, -999, -6, 405, 323, -999, -4, 403, 330, -999, -6, 403, 329, -999, -4,
    397, 342, -999, -6, 397, 341, -999, -4, 400, 336, -999, -6, 400, 335, -999, -4, 401, 348, -999, -6, 401, 347,
    -999, -4, 398, 354, -999, -6, 398, 353, -999, -4, 396, 360, -999, -6, 396, 359, -999, -4, 395, 366, -999, -6,
    395, 365, -999, -999, 0,
};

int kTrackSelectHelpBeside[134] = {
    -11, 0, -999, -11, 1, -999, -11, 2, -999, -11, 3, -999, -11, 4, -999, -11, 5, -999, -11, 6, -999, -7, 405, 368,
    320, 303, 367, 319, 303, 369, 321, 303, 370, 322, -999, -7, 403, 368, 326, 303, 367, 325, 303, 369, 327, 303,
    370, 328, -999, -7, 400, 368, 332, 303, 367, 331, 303, 369, 333, 303, 370, 334, -999, -7, 397, 368, 338, 303,
    367, 337, 303, 369, 339, 303, 370, 340, -999, -7, 401, 368, 344, 303, 367, 343, 303, 369, 345, 303, 370, 346,
    -999, -7, 398, 368, 350, 303, 367, 349, 303, 369, 351, 303, 370, 352, -999, -7, 395, 368, 362, 303, 367, 361,
    303, 369, 363, 303, 370, 364, -999, -7, 396, 368, 356, 303, 367, 355, 303, 369, 357, 303, 370, 358, -999, -999,
};

const char* kRiderNames[24] = {
    "HIRO", "KAORI", "JURGEN",
    "MAC", "MOBY", "ZOE",
    "JP", "ELISE", "UNKNOWN",
    "UNKNOWN", "UNKNOWN", "UNKNOWN",
    "UNKNOWN", "UNKNOWN", "UNKNOWN",
    "UNKNOWN", "UNKNOWN", "UNKNOWN",
    "UNKNOWN", "UNKNOWN", "UNKNOWN",
    "UNKNOWN", "UNKNOWN", "UNKNOWN",
};

tBoardCamera kCharSelectCameras[8] = {
    { -1e+02f, -2.7e+02f, 28.8f, 0.229283f, 0.099831f }, { -1e+02f, -2.4e+02f, 86.4f, 0.219908f, 0.235965f },
    { -1e+02f, -3e+02f, 28.8f, 0.240283f, 0.06318f }, { -1e+02f, -1.7e+02f, 28.8f, 0.213974f, 0.155334f },
    { -1e+02f, -3e+02f, 28.8f, 0.211886f, 0.027223f }, { -1e+02f, -2.8e+02f, 28.8f, 0.201407f, 0.070858f },
    { -1e+02f, -2.4e+02f, 28.8f, 0.218161f, 0.072953f }, { -1.5e+02f, -2.1e+02f, 28.8f, 0.383615f, 0.115888f },
};

tBoardCamera kCharCustomCameras[8] = {
    { -1e+02f, -3.4e+02f, 28.8f, 0.284135f, 0.065624f }, { -1e+02f, -3.4e+02f, 28.8f, 0.285881f, 0.066323f },
    { -1e+02f, -3.4e+02f, 28.8f, 0.284831f, 0.061434f }, { -1e+02f, -3.4e+02f, 28.8f, 0.28169f, 0.091454f },
    { -1e+02f, -3.4e+02f, 28.8f, 0.27868f, 0.033157f }, { -1e+02f, -3.4e+02f, 28.8f, 0.271919f, 0.055151f },
    { -1e+02f, -3.4e+02f, 28.8f, 0.284831f, 0.050264f }, { -1e+02f, -3.4e+02f, 28.8f, 0.283086f, 0.078888f },
};

tUnknown283E00 kRiderPreviews[8] = {
    { 2.0f, 65.0f, 8e+01f }, { 2.0f, 75.0f, 1.1e+02f }, { 0.0f, 8e+01f, 1.1e+02f }, { 2.0f, 7e+01f, 1.1e+02f },
    { 0.0f, 95.0f, 1.2e+02f }, { 0.0f, 8e+01f, 1.1e+02f }, { 3.0f, 9e+01f, 1.1e+02f }, { 4.0f, 7e+01f, 1.1e+02f },
};

int kRankObjects[10] = { 332, 333, 331, 329, 330, 328, 326, 327, 325, 323 };

int gCharCustomEntries[13] = { 371, 825, -1, 372, 817, -1, 373, 818, -1, 370, 819, -1, -1 };

int kCharCustomHelp[150] = {
    -3, 371, -11, 0, 418, 447, -999, -3, 371, -11, 1, 416, 447, -999, -3, 371, -11, 2, 419, 447, -999, -3, 371,
    -11, 3, 417, 447, -999, -3, 371, -11, -1, 399, -999, -4, 373, -11, 0, 401, -999, -4, 373, -11, 1, 402, -999,
    -4, 373, -11, 2, 403, -999, -4, 373, -11, 3, 404, -999, -3, 373, -11, -1, 400, -999, -3, 373, 406, -999, -4,
    372, -11, 0, 408, -999, -4, 372, -11, 1, 409, -999, -4, 372, -11, 2, 410, -999, -4, 372, -11, 3, 411, -999, -4,
    372, -11, 4, 412, -999, -4, 372, -11, 5, 413, -999, -4, 372, -11, 6, 414, -999, -4, 372, -11, 7, 415, -999, -4,
    372, -11, 8, 443, -999, -4, 372, -11, 9, 444, -999, -4, 372, -11, 10, 449, -999, -3, 372, -11, -1, 405, -999,
    -3, 372, 407, -999, -3, 370, 450, -999, -999, 0,
};

const char* kBloodTypeNames[8] = {
    "A+", "B+", "AB+",
    "O+", "A-", "B-",
    "AB-", "O-",
};

const char* kRidingStyleNames[4] = {
    "BX", "FREESTYLE", "ALPINE", 0,
};
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int gTrackSelectMode = 0;
#endif

#ifdef SKIP_ASM
// The unit's uninitialised data: the five positions and three colours that initBoardObjectValues, a static initialiser
// of retail's, sets. They are plain structs here, under names of their own, because the classes' constructors would
// make a second initialiser.
struct tPlainVector {
    float X, Y, Z, W;
} __attribute__((aligned(16)));
struct tPlainColour {
    float R, G, B;
} __attribute__((aligned(16)));
tPlainVector gBoardObjectPlaces0 asm("gPreviewRiderSelect");
tPlainVector gBoardObjectPlaces1 asm("gPreviewBoardNear");
tPlainVector gBoardObjectPlaces2 asm("gPreviewBoardHome");
tPlainVector gBoardObjectPlaces3 asm("gPreviewRiderNear");
tPlainVector gBoardObjectPlaces4 asm("gPreviewRiderHome");
tPlainColour gBoardObjectColour0 asm("gPreviewColour0");
tPlainColour gBoardObjectColour1 asm("gPreviewColour1");
tPlainColour gBoardObjectColour2 asm("gPreviewColour2");
#endif
