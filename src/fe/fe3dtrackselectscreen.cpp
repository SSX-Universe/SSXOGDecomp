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
#include "main/textids.h"
#include "ui/overlays.h"
#include "ai/ridersequenceinfo.h"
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
extern int kModePictureObjects[9];  // the picture beside the list for each mode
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
struct tRiderPreview { // descriptive names
    float BoardX, BoardZ; // the board beside the rider
    float ArrowDistance; // of the arrows on both sides of the rider
};
extern tRiderPreview kRiderPreviews[];
extern t4Vector gPreviewRiderSelect;
extern t4Vector gPreviewBoardNear;
extern t4Vector gPreviewBoardHome;
extern t4Vector gPreviewRiderNear;
extern t4Vector gPreviewRiderHome;
extern tRGB gPreviewColour0;
extern tRGB gPreviewColour1;
extern tRGB gPreviewColour2;
extern cAnimBankMan gAnimBankMan;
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

INCLUDE_ASM("fe/fe3dtrackselectscreen", setColourValues__9c2DRenderffff);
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

INCLUDE_ASM("fe/fe3dtrackselectscreen", __16cFE3DStartScreenP11tFE3DModule);
#ifdef SKIP_ASM
cFE3DStartScreen::cFE3DStartScreen(tFE3DModule* module)
    : cFE3DScreen(module)
{
    Module = module;
    ScreenId = kFEScreen_Start;
    MemoryCard = 0;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", _$_16cFE3DStartScreen);
#ifdef SKIP_ASM
cFE3DStartScreen::~cFE3DStartScreen()
{
    delete MemoryCard;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", addScreenEntries__16cFE3DStartScreen);
#ifdef SKIP_ASM
void cFE3DStartScreen::addScreenEntries()
{
    addCommonObjects(1);
    hideObject(kMenuObject_ButtonCircle);
    hideObject(kMenuObject_ButtonSquare);
    hideObject(kMenuObject_ButtonTriangle);
    hideObject(kMenuObject_ButtonX);
    addObject(kMenuObject_StartPart0, 4);
    addObject(kMenuObject_StartPart1, 4);
    addObject(0x346, 4);
    addObject(0x347, 4);
    setEntries(gStartScreenEntries, 0, -1);
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", animate__16cFE3DStartScreen);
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
        moveObject(kMenuObject_StartPart0, t4Vector(tweenFloat(800.0f, 0.0f), 0.0f, 0.0f, 0.0f));
        moveObject(kMenuObject_StartPart1, t4Vector(tweenFloat(800.0f, 0.0f), 0.0f, 0.0f, 0.0f));
        restoreTweenTime(value, period);
    } else {
        moveObject(kMenuObject_StartPart0, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        moveObject(kMenuObject_StartPart1, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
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

INCLUDE_ASM("fe/fe3dtrackselectscreen", process__16cFE3DStartScreen);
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
            changeScreen(kFEScreen_Start, -1);
            return kFEAnswer_Forward;
        }
        if (MemoryCard->IsClosed) {
            MemoryCard->cleanUp();
            delete MemoryCard;
            MemoryCard = 0;
        }
        return kFEAnswer_None;
    }
    if (inputMenu(-1) & (PAD_X | PAD_START)) {
        gpBXAudio->PlayFrontEndSelect();
        sayEntry(Module->Player);
        if (getCursorId(0) == kMenuObject_Start) {
            changeScreen(kFEScreen_Mode, -1);
            Module->FadesToWhite = 1;
            return kFEAnswer_Forward;
        }
    }
    return kFEAnswer_None;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", drawModels__16cFE3DStartScreen);
#ifdef SKIP_ASM
void cFE3DStartScreen::drawModels()
{
    if (MemoryCard) {
        MemoryCard->updateScreen();
    }
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", draw__16cFE3DStartScreenP5cFont);
#ifdef SKIP_ASM
void cFE3DStartScreen::draw(cFont* font)
{
    cFE3DScreen::draw(font);
    if (MemoryCard) {
        MemoryCard->draw(font);
    }
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", __22cFE3DTrackSelectScreenP11tFE3DModule);
#ifdef SKIP_ASM
cFE3DTrackSelectScreen::cFE3DTrackSelectScreen(tFE3DModule* module)
    : cFE3DScreen(module)
{
    LastCourseObject = -1;
    ScreenId = kFEScreen_TrackSelect;
    OwnModule = module;
    MustUnhighlight = 0;
    IsPipedreamMoved = 0;
    int i;
    for (i = 0; i < 4; i++) {
        Items[i] = new ("cFE3DTrackSelectScreen", 0x10)
            cFE3DTextWidget("Init", "");
        Items[i]->Align = static_cast<tBool>(static_cast<int>(kTextAlign_Centre));
    }
    IsChoiceMade = 0;
    switch (gGameData.EventKind) {
    case kEventKind_Single:
        Modes = OwnModule->HasSecondPlayer ? kTwoPlayerModes : kOnePlayerModes;
        break;
    case kEventKind_Circuit:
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
        setTrackSelectMode(this, kTrackSelect_Courses);
    } else {
        ListY = -10 - (NumModes * 18 >> 1);
        setTrackSelectMode(this, gTrackSelectMode);
    }
}

#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", _$_22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
cFE3DTrackSelectScreen::~cFE3DTrackSelectScreen()
{
    for (int i = 0; i < 4; i++) {
        delete Items[i];
        Items[i] = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", updateCourseMarks__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
// Shows each course as the mode has it: hidden, locked (its stand-in, dimmed) or open.
void cFE3DTrackSelectScreen::updateCourseMarks()
{
    for (unsigned int i = 0; i < 8; i++) {
        int shown = -1;
        switch (kTrackSelectCourses[i].Id) {
        case kMenuObject_Course_Snowdream:
            shown = kMenuObject_Locked_Snowdream;
            break;
        case kMenuObject_Course_ElysiumAlps:
            shown = kMenuObject_Locked_ElysiumAlps;
            break;
        case kMenuObject_Course_Mesablanca:
            shown = kMenuObject_Locked_Mesablanca;
            break;
        case kMenuObject_Course_TokyoMegaplex:
            shown = kMenuObject_Locked_TokyoMegaplex;
            break;
        case kMenuObject_Course_MerquryCity:
            shown = kMenuObject_Locked_MerquryCity;
            break;
        case kMenuObject_Course_AlohaIceJam:
            shown = kMenuObject_Locked_AlohaIceJam;
            break;
        case kMenuObject_Course_Pipedream:
            shown = kMenuObject_Locked_Pipedream;
            break;
        case kMenuObject_Course_Untracked:
            shown = kMenuObject_Locked_Untracked;
            break;
        }
        int object = getIconObject(getEntryIndex(kTrackSelectCourses[i].Id, OwnModule->Player) + 1, 0xFF);
        if (gGameData.isCourseExcluded(kTrackSelectCourses[i].Course) ||
            kTrackSelectCourses[i].Course == kVenueWarmUp) {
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

INCLUDE_ASM("fe/fe3dtrackselectscreen", setTrackSelectMode__FP11cFE3DScreeni);
#ifdef SKIP_ASM
// Changes the track screen's list, and the narrator says its heading.
void setTrackSelectMode(cFE3DScreen* screen, int mode)
{
    gTrackSelectMode = mode;
    switch (mode) {
    case kTrackSelect_Modes:
        sayModeLine(gpBXAudio, kModeLine_Heading);
        break;
    case kTrackSelect_Difficulties:
        sayDifficultyLine(gpBXAudio, 0);
        break;
    case kTrackSelect_Courses:
        gpBXAudio->SayFrontEndLine(screen->getSpeechList(), 0);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", fillList__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
// Fills the list's texts and shows the heading that goes with it.
void cFE3DTrackSelectScreen::fillList()
{
    int i;
    switch (gTrackSelectMode) {
    case kTrackSelect_Modes:
        for (i = 0; i < NumModes; i++) {
            switch (Modes[i]) {
            case kGameModePracticeRace:
            case kGameModeCircuitRace:
                setTextId(Items[i], getUnquotedText(kFEMode_Race));
                break;
            case kGameModePracticeShowoff:
            case kGameModeCircuitShowoff:
                setTextId(Items[i], getUnquotedText(kFEMode_Showoff));
                break;
            case kGameModePracticeFreeride:
                setTextId(Items[i], getUnquotedText(kFEMode_Freeride));
                break;
            case kGameModeLesson:
                setTextId(Items[i], getUnquotedText(kFEMode_WarmUp));
                break;
            }
        }
        showObject(kMenuObject_ModeHeading);
        hideObject(kMenuObject_DifficultyHeading);
        hideObject(kMenuObject_CourseView0);
        hideObject(kMenuObject_CourseView1);
        break;
    case kTrackSelect_Difficulties:
        setTextId(Items[0], getUnquotedText(kFEDifficulty_SemiPro));
        setTextId(Items[1], getUnquotedText(kFEDifficulty_Pro));
        setTextId(Items[2], getUnquotedText(kFEDifficulty_SuperPro));
        hideObject(kMenuObject_ModeHeading);
        showObject(kMenuObject_DifficultyHeading);
        hideObject(kMenuObject_CourseView0);
        hideObject(kMenuObject_CourseView1);
        break;
    case kTrackSelect_Courses:
        for (i = 0; i < NumModes; i++) {
            setLabel(Items[i], "Unknown");
        }
        hideObject(kMenuObject_ModeHeading);
        hideObject(kMenuObject_DifficultyHeading);
        showObject(kMenuObject_CourseView0);
        showObject(kMenuObject_CourseView1);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", updateModeItems__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
// Highlights the item under the cursor.
void cFE3DTrackSelectScreen::updateModeItems()
{
    for (int i = 0; i < 4; i++) {
        switch (gTrackSelectMode) {
        case kTrackSelect_Modes:
            if (i < NumModes && (*(Modes + i)) == gRoster.Mode) {
                ASSERT(i >= 0); // compiled out; only so do the saved registers come out as retail's
                Items[i]->selectItem(0);
            } else {
                Items[i]->selectItem(1);
            }
            break;
        case kTrackSelect_Difficulties:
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

INCLUDE_ASM("fe/fe3dtrackselectscreen", placePipedream__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
// In the two showoff modes, puts Pipedream's three objects where the menu has room for them, and otherwise back.
void cFE3DTrackSelectScreen::placePipedream()
{
    if (gRoster.Mode == kGameModePracticeShowoff || gRoster.Mode == kGameModeCircuitShowoff) {
        int id = getCursorId(0);
        if (id == kMenuObject_Course_Pipedream) {
            offsetObject(kMenuObject_PipedreamPart, t4Vector(0.0f, -33.0f, 92.0f, 0.0f));
            offsetObject(kMenuObject_Course_Pipedream, t4Vector(0.0f, -33.0f, 92.0f, 0.0f));
            offsetObject(kMenuObject_Locked_Pipedream, t4Vector(0.0f, -33.0f, 92.0f, 0.0f));
        } else {
            moveObject(kMenuObject_PipedreamPart, t4Vector(0.0f, -33.0f, 92.0f, 0.0f));
            moveObject(kMenuObject_Course_Pipedream, t4Vector(0.0f, -33.0f, 92.0f, 0.0f));
            moveObject(kMenuObject_Locked_Pipedream, t4Vector(0.0f, -33.0f, 92.0f, 0.0f));
        }
        LastCourseObject = id;
        IsPipedreamMoved = 1;
    } else if (IsPipedreamMoved) {
        moveObject(kMenuObject_PipedreamPart, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        moveObject(kMenuObject_Course_Pipedream, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        moveObject(kMenuObject_Locked_Pipedream, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        IsPipedreamMoved = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", addScreenEntries__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
void cFE3DTrackSelectScreen::addScreenEntries()
{
    addScreenObjects(1, 0xFF);
    setEntries(gTrackSelectEntries, 0, -1);
    addHiddenObject(kMenuObject_CourseView0, 8);
    addHiddenObject(kMenuObject_CourseView1, 8);
    addHiddenObject(kMenuObject_ModeHeading, 8);
    addHiddenObject(kMenuObject_DifficultyHeading, 8);
    addHiddenObject(kMenuObject_MedalGold, 9);
    addHiddenObject(kMenuObject_MedalSilver, 9);
    addHiddenObject(kMenuObject_MedalBronze, 9);
    addHiddenObject(kMenuObject_Locked_Snowdream, 0xC);
    addHiddenObject(kMenuObject_Locked_ElysiumAlps, 0xC);
    addHiddenObject(kMenuObject_Locked_Mesablanca, 0xC);
    addHiddenObject(kMenuObject_Locked_TokyoMegaplex, 0xC);
    addHiddenObject(kMenuObject_Locked_MerquryCity, 0xC);
    addHiddenObject(kMenuObject_Locked_AlohaIceJam, 0xC);
    addHiddenObject(kMenuObject_Locked_Untracked, 0xC);
    addHiddenObject(kMenuObject_Locked_Pipedream, 0xC);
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
    if (gTrackSelectMode != kTrackSelect_Courses) {
        IsPulseHeldHigh = 0;
        MustUnhighlight = 1;
        IsPulseHeld = kTrue;
    } else {
        inputList(0);
    }
    LastCourseObject = getCursorId(0);
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", inputChoice__22cFE3DTrackSelectScreeni);
#ifdef SKIP_ASM
// Moves the cursor in the list of difficulties; returns whether it moved. Shows the mode's picture.
int cFE3DTrackSelectScreen::inputChoice(int buttons)
{
    int choice = gGameData.Roster.Difficulty;
    int changed = 0;
    if (buttons & (PAD_UP | PAD_DOWN)) {
        gpBXAudio->PlayListMove();
        if (buttons & PAD_UP) {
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
    if (gTrackSelectMode != kTrackSelect_Courses) {
        undimObject(kModePictureObjects[gGameData.getRoster()->Mode]);
        showObject(kModePictureObjects[gGameData.getRoster()->Mode]);
    }
    return changed;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", inputList__22cFE3DTrackSelectScreeni);
#ifdef SKIP_ASM
// Moves the cursor in the list of modes; returns whether it moved. Shows the mode's picture.
int cFE3DTrackSelectScreen::inputList(int buttons)
{
    int changed = 0;
    if (buttons & (PAD_UP | PAD_DOWN)) {
        ASSERT(NumModes);
        gpBXAudio->PlayListMove();
        if (buttons & PAD_UP) {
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
    if (gTrackSelectMode != kTrackSelect_Courses) {
        undimObject(kModePictureObjects[gGameData.getRoster()->Mode]);
        showObject(kModePictureObjects[gGameData.getRoster()->Mode]);
    }
    return changed;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", process__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
// Descriptive name.
static inline void setRosterMode(cGameData* data, int mode)
{
    data->Roster.Mode = static_cast<__typeof__(data->Roster.Mode)>(mode);
}

int cFE3DTrackSelectScreen::process()
{
    hideObject(kMenuObject_MedalGold);
    hideObject(kMenuObject_MedalSilver);
    hideObject(kMenuObject_MedalBronze);
    if (MustUnhighlight) {
        unhighlightEntry(getCursorId(0), 0);
        MustUnhighlight = 0;
    }
    int level = gTrackSelectMode;
    if (level == kTrackSelect_Modes) {
        int buttons = getInput(-1);
        inputList(buttons);
        updateModeItems();
        if (buttons & (PAD_X | PAD_START)) {
            gpBXAudio->PlayFrontEndSelect();
            gpBXAudio->ClearAndPurge(0);
            switch (gGameData.getRoster()->Mode) {
            case kGameModePracticeRace:
            case kGameModeCircuitRace:
                sayModeLine(gpBXAudio, kModeLine_Race);
                break;
            case kGameModePracticeShowoff:
            case kGameModeCircuitShowoff:
                sayModeLine(gpBXAudio, kModeLine_Showoff);
                break;
            case kGameModePracticeFreeride:
                sayModeLine(gpBXAudio, kModeLine_Freeride);
                break;
            case kGameModeLesson:
                sayModeLine(gpBXAudio, kModeLine_WarmUp);
                break;
            default:
                ASSERT(0);
            }
            PreviousMode = gTrackSelectMode;
            tRaceRoster* roster = gGameData.getRoster();
            if (roster->Mode == kGameModeLesson) {
                gGameData.Roster.Track = kVenueWarmUp;
                gGameData.getRoster()->NumPlayers = 1;
                gGameData.setupRoster();
                gpBXAudio->fadeOutMusic();
                gpBXAudio->StopCharacterSound();
                changeScreen(kFEScreen_Load, -1);
                PreviousMode = gTrackSelectMode;
                setTrackSelectMode(this, kTrackSelect_Modes);
                IsChoiceMade = 1;
                OwnModule->FadesToWhite = 1;
                return kFEAnswer_Forward;
            }
            hideObject(kModePictureObjects[roster->Mode]);
            if (roster->Mode != kGameModePracticeRace) {
                setTrackSelectMode(this, kTrackSelect_Courses);
                highlightEntry(getCursorId(0), 0);
                releasePulse();
            } else {
                setTrackSelectMode(this, kTrackSelect_Difficulties);
            }
            OwnModule->FadeState = kFEFade_Restart;
            OwnModule->CurrentScreen->restartTween();
            fillList();
            setHelpLists(kTrackSelectHelpBeside, kTrackSelectHelpUnder);
        } else if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
            gpBXAudio->PlayFrontEndSelect();
            PreviousMode = gTrackSelectMode;
            gTrackSelectMode = kTrackSelect_Modes;
            return kFEAnswer_Back;
        } else if (buttons & PAD_SQUARE) {
            gpBXAudio->PlayFrontEndSelect();
            changeScreen(kFEScreen_Options, -1);
            OwnModule->FadesToWhite = 1;
            return kFEAnswer_Forward;
        }
    } else if (level == kTrackSelect_Difficulties) {
        int buttons = getInput(-1);
        inputChoice(buttons);
        updateModeItems();
        if (buttons & (PAD_X | PAD_START)) {
            gpBXAudio->PlayFrontEndSelect();
            gpBXAudio->ClearAndPurge(0);
            tRaceRoster* roster = gGameData.getRoster();
            sayDifficultyLine(gpBXAudio, roster->Difficulty + 1);
            PreviousMode = gTrackSelectMode;
            setTrackSelectMode(this, kTrackSelect_Courses);
            highlightEntry(getCursorId(0), 0);
            OwnModule->FadeState = kFEFade_Restart;
            OwnModule->CurrentScreen->restartTween();
            hideObject(kModePictureObjects[roster->Mode]);
            fillList();
            setHelpLists(kTrackSelectHelpBeside, kTrackSelectHelpUnder);
            releasePulse();
        } else if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
            gpBXAudio->PlayFrontEndSelect();
            PreviousMode = gTrackSelectMode;
            setTrackSelectMode(this, kTrackSelect_Modes);
            fillList();
        } else if (buttons & PAD_SQUARE) {
            gpBXAudio->PlayFrontEndSelect();
            changeScreen(kFEScreen_Options, -1);
            OwnModule->FadesToWhite = level;
            return kFEAnswer_Forward;
        }
    } else {
    cFE3DScreen::process();
    int course = kVenueSnowdream;
    int buttons = inputMenu(-1);
    switch (getCursorId(0)) {
    case kMenuObject_Course_Snowdream:
        course = kVenueSnowdream;
        break;
    case kMenuObject_Course_ElysiumAlps:
        course = kVenueElysiumAlps;
        break;
    case kMenuObject_Course_Mesablanca:
        course = kVenueMesablanca;
        break;
    case kMenuObject_Course_MerquryCity:
        course = kVenueMerquryCity;
        break;
    case kMenuObject_Course_TokyoMegaplex:
        course = kVenueTokyoMegaplex;
        break;
    case kMenuObject_Course_Pipedream:
        course = kVenuePipedream;
        break;
    case kMenuObject_Course_AlohaIceJam:
        course = kVenueAlohaIceJam;
        break;
    case kMenuObject_Course_Untracked:
        course = kVenueUntracked;
        break;
    }
    switch (gGameData.getMedal(course)) {
    case kMedalGold:
        showObject(kMenuObject_MedalGold);
        break;
    case kMedalSilver:
        showObject(kMenuObject_MedalSilver);
        break;
    case kMedalBronze:
        showObject(kMenuObject_MedalBronze);
        break;
    }
    if (buttons & (PAD_X | PAD_START)) {
        for (unsigned int i = 0; i < 8; i++) {
            if (getCursorId(0) == kTrackSelectCourses[i].Id) {
                if (gGameData.isCourseOpen(kTrackSelectCourses[i].Course)) {
                    gpBXAudio->PlayFrontEndSelect();
                    sayEntry(OwnModule->Player);
                    if (course == kVenueWarmUp) {
                        setRosterMode(&gGameData, kGameModeLesson);
                    }
                    gGameData.Roster.Track = static_cast<tVenue>(course);
                    if (gGameData.getRoster()->Mode == kGameModePracticeFreeride) {
                        gGameData.getRoster()->NumPlayers = OwnModule->HasSecondPlayer ? 2 : 1;
                    } else {
                        gGameData.getRoster()->NumPlayers = gGameData.getSettings()->MaxBoarders;
                    }
                    ASSERT(this);
                    gGameData.setupRoster();
                    gpBXAudio->fadeOutMusic();
                    gpBXAudio->StopCharacterSound();
                    changeScreen(kFEScreen_Load, -1);
                    PreviousMode = gTrackSelectMode;
                    setTrackSelectMode(this, kTrackSelect_Modes);
                    IsChoiceMade = 1;
                    return kFEAnswer_Forward;
                }
                gpBXAudio->PlayValueLimit();
            }
        }
    } else if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
        gpBXAudio->PlayFrontEndSelect();
        PreviousMode = gTrackSelectMode;
        if (gTrackSelectMode == kTrackSelect_Modes) {
            setTrackSelectMode(this, kTrackSelect_Modes);
            highlightEntry(getCursorId(0), 0);
            return kFEAnswer_Back;
        }
        OwnModule->FadeState = kFEFade_Restart;
        OwnModule->CurrentScreen->restartTween();
        unhighlightEntry(getCursorId(0), 0);
        MustUnhighlight = 1;
        holdPulseLow();
        if (gGameData.getRoster()->Mode != kGameModePracticeRace) {
            setTrackSelectMode(this, kTrackSelect_Modes);
        } else {
            setTrackSelectMode(this, kTrackSelect_Difficulties);
        }
        fillList();
    } else if (buttons & PAD_SQUARE) {
        gpBXAudio->PlayFrontEndSelect();
        changeScreen(kFEScreen_Options, -1);
        OwnModule->FadesToWhite = 1;
        return kFEAnswer_Forward;
    }
    }
    return kFEAnswer_None;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", animate__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
void cFE3DTrackSelectScreen::animate()
{
    cFE3DScreen::animate();
    placePipedream();
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", draw__22cFE3DTrackSelectScreenP5cFont);
#ifdef SKIP_ASM
// Draws the track screen: the list's items, or the notice for a course that is still locked.
void cFE3DTrackSelectScreen::draw(cFont* font)
{
    cFE3DScreen::draw(font);
    if (gTrackSelectMode != kTrackSelect_Courses) {
        if (gTrackSelectMode == kTrackSelect_Modes &&
            (OwnModule->FadeState != kFEFade_Out || PreviousMode == kTrackSelect_Modes)) {
            for (int i = 0; i < NumModes; i++) {
                Items[i]->draw(&OwnModule->LocaleFont,
                                             -0x2F, ListY + i * 0x12, 1.0f);
            }
            return;
        }
        if (gTrackSelectMode == kTrackSelect_Difficulties &&
            (OwnModule->FadeState != kFEFade_Out || PreviousMode == kTrackSelect_Difficulties)) {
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
                box.addText(getUnquotedText(kFECourseNotAvailable));
                box.wrapText();
                box.drawCentred();
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", getHelpChoice__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
// Which help to show: 0 to 3 for the modes and 4 to 6 for the difficulties, as the help lists number them.
int cFE3DTrackSelectScreen::getHelpChoice()
{
    if (!IsChoiceMade) {
        if (gTrackSelectMode == kTrackSelect_Modes) {
            switch (gRoster.Mode) {
            case kGameModePracticeRace:
            case kGameModeCircuitRace:
                return 0;
            case kGameModePracticeShowoff:
            case kGameModeCircuitShowoff:
                return 1;
            case kGameModePracticeFreeride:
                return 2;
            case kGameModeLesson:
                return 3;
            }
        } else if (gTrackSelectMode == kTrackSelect_Difficulties) {
            switch (gRoster.Difficulty) {
            case kDifficulty_SemiPro:
                return 4;
            case kDifficulty_Pro:
                return 5;
            case kDifficulty_SuperPro:
                return 6;
            }
        }
    } else if (gRoster.Mode == kGameModeLesson) {
        return 3;
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", isChoiceLocked__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
int cFE3DTrackSelectScreen::isChoiceLocked()
{
    if (gTrackSelectMode == kTrackSelect_Courses && (getCursorObject(OwnModule->Player)->Flags & kObject_Dimmed)) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", deactivate__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
void cFE3DTrackSelectScreen::deactivate()
{
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", __22cFE3DRiderDetailsPopupP11tFE3DModuleP11cFE3DScreen);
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

INCLUDE_ASM("fe/fe3dtrackselectscreen", fillDetails__22cFE3DRiderDetailsPopup);
#ifdef SKIP_ASM
// Fills the rider's details for the module's player.
static inline tBoardInfo& boardInfoOf(int rider, int board) { return gBoardInfo[rider].Boards[board]; }
void cFE3DRiderDetailsPopup::fillDetails()
{
    int player = Module->Player;
    __typeof__(kRiderNames)& first = kRiderNames;
    Name.Text = first[gGameData.getRiderId(player)];
    Ranking.WideText = gGameData.getRankText(player);
    __typeof__(kBloodTypeNames)& second = kBloodTypeNames;
    BloodType.Text = second[gGameData.getBloodType(player)];
    __typeof__(kRidingStyleNames)& names = kRidingStyleNames;
    RidingStyle.Text = names[boardInfoOf(gGameData.getRiderId(player), gGameData.getBoard(player)).Kind];
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", __22cFE3DTrickDetailsPopupP11tFE3DModuleP11cFE3DScreen);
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

INCLUDE_ASM("fe/fe3dtrackselectscreen", fillDetails__22cFE3DTrickDetailsPopup);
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
    RidingStyle.Text = names[boardInfoOf(gGameData.getRiderId(player), gGameData.getBoard(player)).Kind];
    TrickStatus.Text = TrickStatusText;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", __15cFE3DStatsPopupP11tFE3DModuleP11cFE3DScreeniiiii);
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

INCLUDE_ASM("fe/fe3dtrackselectscreen", _$_15cFE3DStatsPopup);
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

INCLUDE_ASM("fe/fe3dtrackselectscreen", draw__15cFE3DStatsPopupP5cFont);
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

INCLUDE_ASM("fe/fe3dtrackselectscreen", refreshPoints__15cFE3DStatsPopup);
#ifdef SKIP_ASM
// Reads the points left again, and makes them the bar's length.
void cFE3DStatsPopup::refreshPoints()
{
    float value = gGameData.getPoints(Module->Player);
    Points = value;
    PointsSlider->Maximum = value;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", __16cFE3DBoardObjectP11cFE3DScreenc);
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
    PartFlags.setForFrontEnd();
    loadRiderModel();
    if (screen->ScreenId == kFEScreen_CharCustom) {
        RiderPlace = gPreviewRiderHome;
    } else {
        RiderPlace = gPreviewRiderSelect;
    }
    ASSERT(this);
    RiderPlaceNow = RiderPlace;
    RiderAngle = 1.5707964f;
    RiderTurn = 0;
    RiderAngleNow = 1.5707964f;
    IsLockedPass = 0;
    BoardTurn = kBoardStill;
    BoardKeepsTurning = kFalse;
    BoardPlace = gPreviewBoardHome;
    BoardPlaceNow = BoardPlace;
    BoardAngle = 3.1415927f;
    BoardAngleNow = 3.1415927f;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", _$_16cFE3DBoardObject);
#ifdef SKIP_ASM
cFE3DBoardObject::~cFE3DBoardObject()
{
    releaseRiderModel();
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", isClipFinished__16cFE3DBoardObject);
#ifdef SKIP_ASM
// Whether the rider's clip has ended.
int cFE3DBoardObject::isClipFinished()
{
    return Screen->Module->Riders[Player]->RiderAnim->isClipFinished();
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", isRiderModelLoaded__16cFE3DBoardObject);
#ifdef SKIP_ASM
// Whether the rider can be drawn.
int cFE3DBoardObject::isRiderModelLoaded()
{
    return Screen->Module->Riders[Player]->Model.InUse;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", playStateClip__16cFE3DBoardObject);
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
    case kRiderJP:
        switch (state) {
        case 0:
            clip = kAID_JPFeFete;
            break;
        case 1:
            clip = kAID_JPFeGagner;
            break;
        default:
            clip = kAID_JPFeMeilleur;
            break;
        }
        break;
    case kRiderElise:
        switch (state) {
        case 0:
            clip = kAID_EliseFeBeautiful;
            break;
        case 1:
            clip = kAID_EliseFeLoveMe;
            break;
        default:
            clip = kAID_EliseFePerfect;
            break;
        }
        break;
    case kRiderHiro:
        switch (state) {
        case 0:
            clip = kAID_HiroFeDomo;
            break;
        case 1:
            clip = kAID_HiroFeSaveApplause;
            break;
        default:
            clip = kAID_HiroFeWinning;
            break;
        }
        break;
    case kRiderJurgen:
        switch (state) {
        case 0:
            clip = kAID_JurgenFeGlammapus;
            break;
        case 1:
            clip = kAID_JurgenFeWunderbar;
            break;
        default:
            clip = kAID_JurgenFeYaahHaHa;
            break;
        }
        break;
    case kRiderKaori:
        switch (state) {
        case 0:
            clip = kAID_KaoriFeRyokairyok;
            break;
        case 1:
            clip = kAID_KaoriFeWakarimash;
            break;
        default:
            clip = kAID_KaoriFeYoshiikkuz;
            break;
        }
        break;
    case kRiderMac:
        switch (state) {
        case 0:
            clip = kAID_MacFeYahBlah;
            break;
        case 1:
            clip = kAID_MacFeWow;
            break;
        default:
            clip = kAID_MacFeWhatever;
            break;
        }
        break;
    case kRiderMoby:
        switch (state) {
        case 0:
            clip = kAID_MobyFeCrazy;
            break;
        case 1:
            clip = kAID_MobyFeBrilliant;
            break;
        default:
            clip = kAID_MobyFeWinner;
            break;
        }
        break;
    default:
        switch (state) {
        case 0:
            clip = kAID_ZoeFePickMe;
            break;
        case 1:
            clip = kAID_ZoeFeYouRock;
            break;
        default:
            clip = kAID_ZoeFeGirlsKickButt;
            break;
        }
        break;
    }
    rider->RiderAnim->play(clip, 0, 5);
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", playRandomStateClip__16cFE3DBoardObject);
#ifdef SKIP_ASM
// Plays the swaying form of one of the rider's three clips, picked at random; the first one on the customise screen.
void cFE3DBoardObject::playRandomStateClip()
{
    cBoarder* rider = Screen->Module->Riders[Player];
    if (!rider->RiderAnim && !rider->Model.InUse) {
        return;
    }
    int state = 0;
    unsigned int random = BXrand() % 3;
    if (Screen->ScreenId != kFEScreen_CharCustom) {
        state = random;
    }
    ClipState = state;
    int clip;
    switch (Screen->Module->getRiderId(Player)) {
    case kRiderJP:
        switch (state) {
        case 0:
            clip = kAID_JPFeFeteSway;
            break;
        case 1:
            clip = kAID_JPFeGagnerSway;
            break;
        default:
            clip = kAID_JPFeMeilleurSway;
            break;
        }
        break;
    case kRiderElise:
        switch (state) {
        case 0:
            clip = kAID_EliseFeBeautifulSway;
            break;
        case 1:
            clip = kAID_EliseFeLoveMeSway;
            break;
        default:
            clip = kAID_EliseFePerfectSway;
            break;
        }
        break;
    case kRiderHiro:
        switch (state) {
        case 0:
            clip = kAID_HiroFeDomoSway;
            break;
        case 1:
            clip = kAID_HiroFeSaveApplauseSway;
            break;
        default:
            clip = kAID_HiroFeWinningSway;
            break;
        }
        break;
    case kRiderJurgen:
        clip = kAID_JurgenFeSway;
        break;
    case kRiderKaori:
        clip = kAID_KaoriFeRyokairyokSway;
        break;
    case kRiderMac:
        clip = kAID_MacFeSway;
        break;
    case kRiderMoby:
        switch (state) {
        case 0:
            clip = kAID_MobyFeCrazySway;
            break;
        case 1:
            clip = kAID_MobyFeBrilliantSway;
            break;
        default:
            clip = kAID_MobyFeWinnerSway;
            break;
        }
        break;
    default:
        switch (state) {
        case 0:
            clip = kAID_ZoeFePickMeSway;
            break;
        case 1:
            clip = kAID_ZoeFeYouRockSway;
            break;
        default:
            clip = kAID_ZoeFeGirlsKickButtSway;
            break;
        }
        break;
    }
    rider->RiderAnim->play(clip, 0, 5);
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", loadRiderModel__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::loadRiderModel()
{
    Screen->Module->stopCharacterSound();
    tRaceRoster* roster = gGameData.getRoster();
    tRosterEntry* entry = &roster->Players[0];
    entry->SpecialBoard = kSpecialBoardNone;
    int player = static_cast<signed char>(Player);
    int rider = gGameData.getRiderId(player);
    entry->Goofy = kStanceRegular;
    entry->BoardKind = static_cast<tBoardKind>(boardInfoOf(rider, Board).Kind);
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
        PartFlags.setForNewSuit();
        boarder->Model.InUse = 0;
    } else {
        PartFlags.setForFrontEnd();
        releaseRiderModel();
    }
    boarder->setEntry(0, entry);
    ASSERT(!LoadSlot);
    LoadSlot = queueRiderLoad(&Screen->Module->RiderLoader, boarder, 1, PartFlags);
    Rider = gCharSelCursor;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", releaseRiderModel__16cFE3DBoardObject);
#ifdef SKIP_ASM
// Lets the rider's model go, and what was still being loaded.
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
void setViewFromAngles(cGraphicsMan* graphics, const t4Vector& position, float pitch, float yaw, float roll);
float angleFromCentre(float angle, float centre);
void clearRiderModelPose(tBlendedPose* pose);
extern "C" void lessonManApplyView(cGraphicsMan* graphics);
extern "C" void lessonManSetViewportPerspective(cGraphicsMan* graphics, float fov, float zNear, float zFar);
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", draw__16cFE3DBoardObject);
#ifdef SKIP_ASM
// Descriptive name (an inline of the original).
static inline bool differs(const t4Vector& a, const t4Vector& b)
{
    return !(a.Vector.X == b.Vector.X && a.Vector.Y == b.Vector.Y && a.Vector.Z == b.Vector.Z &&
             a.Vector.W == b.Vector.W);
}
// Draws the rider and the board with the camera for the rider, after moving their turns and places on. That is done in
// the first pass only.
void cFE3DBoardObject::draw()
{
    if (!static_cast<cFE3DRiderScreen*>(Screen)->Module->Riders[Player]->Model.InUse) {
        return;
    }
    gGraphicsMan.pushMatrix();
    lessonManSetViewportPerspective(&gGraphicsMan, 0.3926991f, 10.0f, 5000.0f);
    const tBoardCamera* cameras = static_cast<cFE3DRiderScreen*>(Screen)->ScreenId == kFEScreen_CharCustom
                                      ? kCharCustomCameras
                                      : kCharSelectCameras;
    const tBoardCamera* camera = &cameras[Rider];
    t4Vector vector(camera->X, camera->Y, camera->Z, 1.0f);
    setViewFromAngles(&gGraphicsMan, vector, camera->Pitch, camera->Yaw, 0.0f);
    if (!IsLockedPass) {
        if (RiderTurn) {
            int elapsed = (gApplication.TimerTick - RiderTurnFrame) % 120;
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
    cBoarderModel* body = &rider->Model;
    t4Vector scaled(rider->Model.Poses[kModelPart_Body].Scale.Vector.X * rider->Model.Poses[kModelPart_Body].Position,
                    1.0f);
    matrix.translate(scaled);
    body->poseBody(&matrix);
    t4Matrix boardMatrix;
    if (!IsLockedPass) {
        if (BoardTurn) {
            int elapsed = (gApplication.TimerTick - BoardTurnFrame) % 120;
            BoardAngle = BoardTurnStart + BoardTurn * elapsed * 2 * 3.1415927f / 120.0f;
        }
        if (differs(BoardPlaceNow, BoardPlace)) {
            BoardPlaceNow = BoardPlaceNow + (BoardPlace - BoardPlaceNow) / 20.0f;
        }
        if (BoardAngleNow != BoardAngle) {
            BoardAngleNow += angleFromCentre(BoardAngle, BoardAngleNow) / 10.0f;
        }
    }
    cBoarderModel* model = &rider->Model;
    BoardAngleNow = angleFromCentre(BoardAngleNow, 0.0f);
    reinterpret_cast<tDrawMatrix*>(&boardMatrix)->identity();
    clearRiderModelPose(&model->Poses[kModelPart_Board]);
    boardMatrix.translate(BoardPlaceNow + t4Vector(kRiderPreviews[Rider].BoardX, 0.0f, kRiderPreviews[Rider].BoardZ,
                                                   0.0f));
    boardMatrix.rotate(t4Vector(0.0f, 1.0f, 0.0f, 0.0f), 1.5707964f);
    boardMatrix.rotate(t4Vector(1.0f, 0.0f, 0.0f, 0.0f), BoardAngleNow);
    model->poseBoard(&boardMatrix);
    model->poseMeshes(2);
    lessonManApplyView(&gGraphicsMan);
    static_cast<cFE3DRiderScreen*>(Screen)->drawRider(rider, IsLockedPass, 0);
    static_cast<cFE3DRiderScreen*>(Screen)->drawBoard(rider, IsLockedPass);
    gGraphicsMan.popMatrix();
    gPS2GraphicsMan.SetVu1Program(0, 0);
    lessonManApplyView(&gGraphicsMan);
}

#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", updateRider__16cFE3DBoardObject);
#ifdef SKIP_ASM
// Moves the rider's animation on while his model is in; once a model that was asked for has been read, puts it in and
// starts one of his clips.
void cFE3DBoardObject::updateRider()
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
        cAsyncBdrLoad* loader = &Screen->Module->RiderLoader;
        if (loader->isSlotLoaded(LoadSlot)) {
            Screen->Module->RiderLoader.finishLoad(LoadSlot);
            Screen->Module->RiderLoader.freeSlot(LoadSlot);
            LoadSlot = -1;
            playRandomStateClip();
            float from = RiderAngle;
            BoardTurnStart = BoardAngle;
            RiderTurnFrame = gApplication.TimerTick;
            RiderTurnStart = from;
            BoardTurnFrame = gApplication.TimerTick;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", storeChoice__16cFE3DBoardObject);
#ifdef SKIP_ASM
// Gives the player's rider the board and the outfit shown.
void cFE3DBoardObject::storeChoice()
{
    gGameData.setBoard(Player, Board);
    gGameData.setOutfit(Player, Outfit);
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", loadChoice__16cFE3DBoardObject);
#ifdef SKIP_ASM
// Takes them from the player's rider: those the rider doesn't have give way to the first one had, and the second
// player with the same rider gets another outfit than the first.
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

INCLUDE_ASM("fe/fe3dtrackselectscreen", __16cFE3DRiderScreenP11tFE3DModule);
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

INCLUDE_ASM("fe/fe3dtrackselectscreen", addRankingObjects__16cFE3DRiderScreen);
#ifdef SKIP_ASM
// Adds the row of the ten ranks.
void cFE3DRiderScreen::addRankingObjects()
{
    for (int i = 0; i < 10; i++) {
        addObject(kRankObjects[i], 9);
    }
    updateRanking();
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", draw__16cFE3DRiderScreenP5cFont);
#ifdef SKIP_ASM
// The rider screen's draw: the heading and a marker under it.
void cFE3DRiderScreen::draw(cFont* font)
{
    cFE3DScreen::draw(font);
    if (!RankingHidden) {
        RankingItem.draw(font, 0x2D, -0x3A, 0.8f);
        float x = RankColumn * 8.8f + -17.0f;
        gGraphicsMan.SetDrawLayer(0xC);
        gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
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

INCLUDE_ASM("fe/fe3dtrackselectscreen", hideRanking__FP16cFE3DRiderScreen);
#ifdef SKIP_ASM
void hideRanking(cFE3DRiderScreen* screen)
{
    screen->RankingHidden = kTrue;
    for (int i = 0; i < 10; i++) {
        screen->hideObject(kRankObjects[i]);
    }
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", showRanking__FP16cFE3DRiderScreen);
#ifdef SKIP_ASM
void showRanking(cFE3DRiderScreen* screen)
{
    screen->RankingHidden = kFalse;
    for (int i = 0; i < 10; i++) {
        screen->showObject(kRankObjects[i]);
    }
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", updateRanking__16cFE3DRiderScreen);
#ifdef SKIP_ASM
// Makes the player's rank stand out in the row: larger and yellow.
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

INCLUDE_ASM("fe/fe3dtrackselectscreen", drawRider__16cFE3DRiderScreenP8cBoarderii);
#ifdef SKIP_ASM
// Draws the rider (or with `board` his board) lit by one light. What is open is drawn in the first pass only. What is
// locked is drawn there with an alpha of 0, for the depth buffer, and in the second, `lockedPass`, with one of 0.3.
void cFE3DRiderScreen::drawRider(cBoarder* rider, int lockedPass, int board)
{
    int locked;
    float brightness = 1.0f;
    if (board) {
        locked = !gGameData.hasBoard(Module->Player, Board->Board);
    } else if (ScreenId == kFEScreen_CharSelect) {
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
    if (!locked && lockedPass) {
        return;
    }
    int layer = gGraphicsMan.getDrawLayer();
    float ambient;
    if (!lockedPass) {
        if (locked) {
            ambient = 0.0f;
            gGraphicsMan.SetBlendMode(1);
            gGraphicsMan.SetDrawLayer(0xC);
        } else {
            ambient = 1.0f;
            gGraphicsMan.SetBlendMode(GM_BLEND_OPAQUE);
            gGraphicsMan.SetDrawLayer(0xD);
        }
    } else {
        ambient = 0.3f;
        gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
        gGraphicsMan.SetDrawLayer(0xD);
    }
    float level = brightness * 0.4f;
    tLightMats lights;
    setLightMats(&lights, t4Vector(ambient, level, level, level), t4Vector(0.0f, 0.0f, 0.0f, 0.0f),
                 t4Vector(0.0f, 0.0f, 0.0f, 0.0f), t4Vector(0.707f, -0.707f, 0.0f, 0.0f),
                 t4Vector(0.0f, brightness, brightness, brightness), t4Vector(0.0f, 0.0f, 0.0f, 0.0f),
                 t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
    gPS2GraphicsMan.SetLightMats(lights);
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GEQUAL, GM_ALPHATEST_NONE, 0.08f);
    gGraphicsMan.SetDepthMask(0);
    cBoarderModel* mesh = &rider->Model;
    mesh->drawParts(board);
    if (!board) {
        mesh->drawBlended();
    }
    gGraphicsMan.SetDepthMask(1);
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_ALWAYS, GM_ALPHATEST_NONE, 0.08f);
    gGraphicsMan.SetDrawLayer(layer);
    clearLightMats(&lights);
    gPS2GraphicsMan.SetLightMats(lights);
}

#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", __19cFE3DCharCustScreenP11tFE3DModulei);
#ifdef SKIP_ASM
cFE3DCharCustScreen::cFE3DCharCustScreen(tFE3DModule* module, int player)
    : cFE3DRiderScreen(module), Player(player), IsChoosing(kFalse), RightArrowUntil(0), LeftArrowUntil(0),
IsSpendingPoints(kFalse),
        Popup(0),
      BoardName("BOARDNAME", "")
{
    Module->RiderLoader.setArchives(&Module->ModelFile, &Module->TextureFile);
    cFE3DTextWidget* name = &BoardName;
    name->Align = kFalse;
    
    ScreenId = kFEScreen_CharCustom;
    Board = 0;
    AsksToReset = 0;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", _$_19cFE3DCharCustScreen);
#ifdef SKIP_ASM
cFE3DCharCustScreen::~cFE3DCharCustScreen()
{
    delete Board;
    delete MemoryCard;
    delete Popup;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", addScreenEntries__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
void cFE3DCharCustScreen::addScreenEntries()
{
    addScreenObjects(1, 0x1D);
    setEntries(gCharCustomEntries, Module->Player, -1);
    setHelpLists(0, kCharCustomHelp);
    addHiddenObject(kMenuObject_PointsBackdrop, 8);
    addObject(kMenuObject_CustomBackdrop, 8);
    addHiddenObject(kMenuObject_PointsHelp, 9);
    if (Module->Player == 0) {
        addObject(kMenuObject_Player1Entries, 8);
        addHiddenObject(kMenuObject_Player1Points, 8);
    } else {
        addObject(kMenuObject_Player2Entries, 8);
        addHiddenObject(kMenuObject_Player2Points, 8);
    }
    addRankingObjects();
    ASSERT(!Board);
    cFE3DBoardObject* board = new ("3DCharObj", 0x10) cFE3DBoardObject(this, static_cast<char>(Module->Player));
    Board = board;
    board->Unknown2C8 = kTrue;
    int rider = gGameData.getRiderId(Module->Player);
    BoardName.WideLabel = 0;
    MustShowPoints = kFalse;
    BoardName.Label = reinterpret_cast<const char*>(boardInfoOf(rider, Board->Board).Name);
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
    State = kCharCustom_Menu;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", onInput__19cFE3DCharCustScreeni);
#ifdef SKIP_ASM
// Gives a text widget its label (an inline here; the descriptive name is setLabel's, which is the same).
static inline void setText(cFE3DTextWidget* widget, const char* label)
{
    widget->WideLabel = 0;
    widget->Label = label;
}
// Descriptive names, as is that these are inlines: starts turning the rider unless it turns that way already.
static inline void turnRider(cFE3DBoardObject* board, int way)
{
    if (board->RiderTurn != way) {
        board->RiderTurnStart = board->RiderAngle;
        board->RiderTurnFrame = gApplication.TimerTick;
        board->RiderTurn = way;
    }
}
static inline void turnBoard(cFE3DBoardObject* board, tBoardTurn way)
{
    board->BoardKeepsTurning = kFalse;
    if (board->BoardTurn != way) {
        board->BoardTurnStart = board->BoardAngle;
        board->BoardTurnFrame = gApplication.TimerTick;
        board->BoardTurn = way;
    }
}
// The customising screen's input: the menu's four entries, and while an outfit or a board is being chosen, stepping
// through them and turning the rider or the board, which comes nearer.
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
                case kMenuObject_Custom_Outfit:
                    if (held & PAD_RSHIFT2) {
                        turnRider(Board, 1);
                    } else if (held & PAD_LSHIFT2) {
                        turnRider(Board, -1);
                    } else {
                        Board->RiderTurn = 0;
                    }
                    Board->BoardTurn = kBoardStill;
                    Board->BoardAngle = 3.1415927f;
                    Board->RiderPlace = gPreviewRiderNear;
                    Board->BoardPlace = gPreviewBoardHome;
                    break;
                case kMenuObject_Custom_Board:
                    if (held & PAD_RSHIFT2) {
                        turnBoard(Board, kBoardTurnOn);
                    } else if (held & PAD_LSHIFT2) {
                        turnBoard(Board, kBoardTurnBack);
                    } else if (!Board->BoardKeepsTurning) {
                        Board->BoardTurn = kBoardStill;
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
                    Board->BoardTurn = kBoardStill;
                    Board->RiderPlace = gPreviewRiderHome;
                    Board->BoardPlace = gPreviewBoardHome;
                    break;
                }
            } else {
                Board->RiderAngle = 1.5707964f;
                Board->BoardAngle = 3.1415927f;
                Board->RiderTurn = 0;
                Board->BoardTurn = kBoardStill;
                Board->BoardKeepsTurning = kFalse;
                Board->RiderPlace = gPreviewRiderHome;
                Board->BoardPlace = gPreviewBoardHome;
            }
        }
        if (buttons) {
            if (!IsChoosing) {
                if (buttons & (PAD_X | PAD_START)) {
                    sayEntry(Module->Player);
                } else if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
                    gpBXAudio->PlayFrontEndSelect();
                    Module->stopCharacterSound();
                    return kFEAnswer_Back;
                } else if (buttons & PAD_SQUARE) {
                    gpBXAudio->PlayFrontEndSelect();
                    Module->stopCharacterSound();
                    changeScreen(kFEScreen_Options, -1);
                    Module->FadesToWhite = 1;
                    return kFEAnswer_Forward;
                }
            }
            switch (getCursorId(player)) {
            case kMenuObject_Custom_Accept:
                if (buttons & (PAD_X | PAD_START)) {
                    gpBXAudio->PlayFrontEndSelect();
                    Module->stopCharacterSound();
                    Board->storeChoice();
                    int screen;
                    int value;
                    Module->getNextScreen(&screen, &value);
                    changeScreen(screen, value);
                    if (screen == kFEScreen_TrackSelect) {
                        gGameData.saveRecords();
                        gGameData.applyOptions();
                    }
                    Module->FadesToWhite = 1;
                    return kFEAnswer_Forward;
                }
                break;
            case kMenuObject_Custom_TrickBook:
                if (buttons & (PAD_X | PAD_START)) {
                    sayEntry(Module->Player);
                    changeScreen(kFEScreen_Flipbook, 0);
                    Module->FadesToWhite = 1;
                    return kFEAnswer_Forward;
                }
                break;
            case kMenuObject_Custom_Outfit:
                if (buttons & (PAD_X | PAD_START)) {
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
                } else if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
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
                    if (buttons & (PAD_LEFT | PAD_RIGHT)) {
                        gpBXAudio->PlayValueChange();
                    }
                    if (buttons & PAD_RIGHT) {
                        LeftArrowUntil = 0;
                        index++;
                        RightArrowUntil = gApplication.TimerTick + 0x18;
                    } else if (buttons & PAD_LEFT) {
                        RightArrowUntil = 0;
                        index--;
                        LeftArrowUntil = gApplication.TimerTick + 0x18;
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
            case kMenuObject_Custom_Board:
                if (buttons & (PAD_X | PAD_START)) {
                    if (!isChoiceLocked()) {
                        gpBXAudio->PlayFrontEndSelect();
                        sayEntry(Module->Player);
                        if (!IsChoosing) {
                            BoardBefore = Board->Board;
                        }
                        IsChoosing = IsChoosing != 1 ? kTrue : kFalse;
                        cFE3DBoardObject* board = Board;
                        board->BoardTurnFrame = gApplication.TimerTick;
                        board->BoardTurnStart = board->BoardAngle;
                        board->BoardKeepsTurning = kTrue;
                        board->BoardTurn = kBoardTurnOn;
                    } else {
                        gpBXAudio->PlayValueLimit();
                    }
                } else if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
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
                    setText(&BoardName, reinterpret_cast<const char*>(boardInfoOf(rider, Board->Board).Name));
                } else if (IsChoosing == 1) {
                    int index = Board->Board;
                    if (buttons & (PAD_LEFT | PAD_RIGHT)) {
                        gpBXAudio->PlayValueChange();
                    }
                    if (buttons & PAD_RIGHT) {
                        LeftArrowUntil = 0;
                        index++;
                        RightArrowUntil = gApplication.TimerTick + 0x18;
                    } else if (buttons & PAD_LEFT) {
                        RightArrowUntil = 0;
                        index--;
                        LeftArrowUntil = gApplication.TimerTick + 0x18;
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
                        setText(&BoardName, reinterpret_cast<const char*>(boardInfoOf(rider, Board->Board).Name));
                    }
                }
                break;
            }
        }
    }
    return kFEAnswer_None;
}

#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", openItemPopup__19cFE3DCharCustScreen);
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
    case kMenuObject_Custom_Accept:
    case kMenuObject_Custom_Board:
        Popup = new ("CharCust", 0x80000010) cFE3DStatsPopup(Module, this, 0, 1, 0, -0x28, 0xF);
        showRanking(this);
        break;
    case kMenuObject_Custom_Outfit: {
        cFE3DPopup* popup = new ("CharCust", 0x80000010) cFE3DRiderDetailsPopup(Module, this);
        placePopup(popup, 0x32, -0x32);
        Popup = popup;
        hideRanking(this);
        break;
    }
    case kMenuObject_Custom_TrickBook: {
        cFE3DPopup* popup = new ("CharCust", 0x80000010) cFE3DTrickDetailsPopup(Module, this);
        placePopup(popup, 0x32, -0x32);
        Popup = popup;
        hideRanking(this);
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", process__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
// The customising screen's input, by its state: the lists and the points popup, the save question, the save itself
// and the return from it.
int cFE3DCharCustScreen::process()
{
    switch (State) {
    case kCharCustom_Menu: {
        if (MustShowPoints) {
            hideEntries(Module->Player);
            unhighlightEntry(getCursorId(Module->Player), Module->Player);
            showObject(kMenuObject_PointsBackdrop);
            hideObject(kMenuObject_CustomBackdrop);
            if (Module->Player == 0) {
                hideObject(kMenuObject_Player1Entries);
                showObject(kMenuObject_Player1Points);
            } else {
                hideObject(kMenuObject_Player2Entries);
                showObject(kMenuObject_Player2Points);
            }
            showObject(kMenuObject_PointsHelp);
            MustShowPoints = kFalse;
        }
        if (!Popup) {
            openItemPopup();
        }
        int player = Module->Player;
        if (Board) {
            Board->updateRider();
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
            if (buttons & PAD_RIGHT) {
                if (gGameData.raiseStat(player, StatCursor)) {
                    gpBXAudio->PlayValueChange();
                } else {
                    gpBXAudio->PlayValueLimit();
                }
            } else if (buttons & PAD_LEFT) {
                if (gGameData.lowerStat(player, StatCursor)) {
                    gpBXAudio->PlayValueChange();
                } else {
                    gpBXAudio->PlayValueLimit();
                }
            } else if (buttons & PAD_DOWN) {
                if (++StatCursor >= 4) {
                    StatCursor = 0;
                }
            } else if (buttons & PAD_UP) {
                if (--StatCursor < 0) {
                    StatCursor = 3;
                }
            } else if (buttons & (PAD_X | PAD_START)) {
                if (!gGameData.getPoints(Module->Player)) {
                    gpBXAudio->PlayFrontEndSelect();
                    gGameData.takeSoundOptions();
                    State = kCharCustom_AskToSave;
                    gGameData.HasUnsavedChanges = 1;
                } else {
                    gpBXAudio->PlayValueLimit();
                }
            }
            return kFEAnswer_None;
        }
        if (AsksToReset) {
            int buttons = getInput(player);
            if (buttons & (PAD_X | PAD_START)) {
                gGameData.resetRider(player);
                Board->loadChoice();
                Board->loadRiderModel();
            }
            if (buttons & (PAD_X | PAD_START | PAD_TRIANGLE | PAD_SELECT)) {
                gpBXAudio->PlayFrontEndSelect();
                closeMessageBox();
                releasePulse();
                AsksToReset = 0;
            }
            return kFEAnswer_None;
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
        if (result == kFEAnswer_Forward) {
            Module->FadesToWhite = 1;
        }
        return result;
    }
    case kCharCustom_AskToSave:
        hideObject(kMenuObject_PointsHelp);
        hideRanking(this);
        State = kCharCustom_SaveQuestion;
        break;
    case kCharCustom_SaveQuestion: {
        int buttons = getInput(Module->Player);
        if (buttons & (PAD_X | PAD_START)) {
            closeMessageBox();
            ASSERT(MemoryCard == 0);
            MemoryCard = new ("FEMCOverlay", 0x10) cFE3DMCOverlay(Module, this, 1, 1);
            IsHelpHidden = 1;
            hideObject(kMenuObject_ButtonSquare);
            hideObject(kMenuObject_ButtonTriangle);
            hideObject(kMenuObject_ButtonX);
            State = kCharCustom_Saving;
        } else if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
            State = kCharCustom_Done;
        }
        break;
    }
    case kCharCustom_Saving:
        MemoryCard->process();
        if (MemoryCard->IsClosed) {
            MemoryCard->cleanUp();
            int saved = MemoryCard->mSaved;
            delete MemoryCard;
            MemoryCard = 0;
            resetObjectMatrix(kMenuObject_ButtonCircle);
            hideObject(kMenuObject_ButtonCircle);
            resetObjectMatrix(kMenuObject_ButtonX);
            resetObjectMatrix(kMenuObject_ButtonTriangle);
            resetObjectMatrix(kMenuObject_ButtonSquare);
            showObject(kMenuObject_ButtonSquare);
            IsHelpHidden = 0;
            if (saved) {
                State = kCharCustom_Done;
            } else {
                showRanking(this);
                showObject(kMenuObject_PointsHelp);
                State = kCharCustom_Menu;
            }
        }
        break;
    case kCharCustom_Done:
        IsSpendingPoints = kFalse;
        gGameData.applyOptions();
        showEntries(Module->Player);
        highlightEntry(getCursorId(Module->Player), Module->Player);
        hideObject(kMenuObject_PointsBackdrop);
        showObject(kMenuObject_CustomBackdrop);
        if (Module->Player == 0) {
            showObject(kMenuObject_Player1Entries);
            hideObject(kMenuObject_Player1Points);
        } else {
            showObject(kMenuObject_Player2Entries);
            hideObject(kMenuObject_Player2Points);
        }
        hideObject(kMenuObject_PointsHelp);
        releasePulse();
        delete Popup;
        Popup = 0;
        openItemPopup();
        State = kCharCustom_Menu;
        break;
    }
    return kFEAnswer_None;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", drawBoard__19cFE3DCharCustScreenP8cBoarderi);
#ifdef SKIP_ASM
void cFE3DCharCustScreen::drawBoard(cBoarder* rider, int lockedPass)
{
    drawRider(rider, lockedPass, 1);
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", drawModels__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
void cFE3DCharCustScreen::drawModels()
{
    cFE3DScreen::drawModels();
    switch (State) {
    case kCharCustom_Menu:
    case kCharCustom_AskToSave:
    case kCharCustom_Done:
        if (Popup) {
            Popup->update();
        }
        if (gAnimBankMan.updateStreaming()) {
            cFE3DBoardObject* board = Board;
            if (board) {
                int i = 1;
                do {
                    if (i == 2) {
                        board->IsLockedPass = 1;
                    } else {
                        board->IsLockedPass = 0;
                    }
                    board->draw();
                    board->IsLockedPass = 0;
                } while (i++ < 2);
            }
        }
        break;
    case kCharCustom_SaveQuestion:
        break;
    case kCharCustom_Saving:
        if (MemoryCard) {
            MemoryCard->updateScreen();
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", drawWrappedText__19cFE3DCharCustScreenPCcffffii);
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
    if (gApplication.TimerTick < until) {
        box.TextColour = tARGB(1.0f, 1.0f, 0.0f, 0.0f);
    } else {
        float pulse = fCos((gApplication.TimerTick % 180) / 60.0f * 3.14159274f);
        box.TextColour = tARGB(EA::Math::fAbs(pulse) * 0.4f + 0.6f, 1.0f, 1.0f, 1.0f);
    }
    box.draw();
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", draw__19cFE3DCharCustScreenP5cFont);
#ifdef SKIP_ASM
// Draws the customise screen's texts: the popup, the arrows beside the outfit or board being chosen, the board's name
// and the question whether to save.
void cFE3DCharCustScreen::draw(cFont* font)
{
    cFE3DRiderScreen::draw(font);
    switch (State) {
    case kCharCustom_Menu:
    case kCharCustom_AskToSave:
    case kCharCustom_SaveQuestion:
    case kCharCustom_Done: {
        int player = Module->Player;
        if (Popup) {
            Popup->draw(font);
        }
        Module->func_001686C0(font);
        gGraphicsMan.SetDrawLayer(0xE);
        switch (getCursorId(player)) {
        case kMenuObject_Custom_Outfit:
            if (IsChoosing) {
                float shift =
                    (Board ? kRiderPreviews[Board->Rider].ArrowDistance : kRiderPreviews[7].ArrowDistance) * 0.5f;
                drawWrappedText("<", -188.0f - shift, 0.0f, 14.0f, 30.0f, 1, LeftArrowUntil);
                drawWrappedText(">", shift + -188.0f, 0.0f, 14.0f, 30.0f, 0, RightArrowUntil);
            }
            break;
        case kMenuObject_Custom_Board:
            if (IsChoosing) {
                drawWrappedText("<", -146.0f, -45.0f, 14.0f, 30.0f, 1, LeftArrowUntil);
                drawWrappedText(">", -55.0f, -45.0f, 14.0f, 30.0f, 0, RightArrowUntil);
            }
            break;
        }
        gGraphicsMan.SetDrawLayer(0xC);
        BoardName.draw(font, -0x2D, 0x76, 0.8f);
        if (State == kCharCustom_SaveQuestion) {
            const unsigned short* a = getUnquotedString(kFEHelp_SaveOptions);
            const unsigned short* b = getUnquotedString(0x77);
            const unsigned short* c = getUnquotedString(0x78);
            openMessageBox(font, a, b, c, 1);
        }
        if (State == kCharCustom_Done) {
            closeMessageBox();
        }
        break;
    }
    case kCharCustom_Saving:
        if (MemoryCard) {
            MemoryCard->draw(font);
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", getHelpChoice__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
int cFE3DCharCustScreen::getHelpChoice()
{
    if (State == kCharCustom_Saving) {
        return 0x63;
    } else if (IsSpendingPoints) {
        return StatCursor;
    } else if (IsChoosing) {
        switch (getCursorId(Module->Player)) {
        case kMenuObject_Custom_Outfit:
            return Board->Outfit;
        case kMenuObject_Custom_Board:
            return Board->Board;
        }
        return -1;
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", isChoiceLocked__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
// Whether what the screen shows cannot be accepted: points still to spend, or an item that isn't owned or that the
// other player has on.
int cFE3DCharCustScreen::isChoiceLocked()
{
    if (IsSpendingPoints) {
        return gGameData.getPoints(Module->Player) != 0;
    } else if (IsChoosing) {
        switch (getCursorId(Module->Player)) {
        case kMenuObject_Custom_Outfit:
            if (Module->Player == 1) {
                int item = Board->Outfit;
                if (gGameData.getRiderId(0) == gGameData.getRiderId(1)
                    && item == gGameData.getOutfit(0)) {
                    return 1;
                }
            }
            return gGameData.hasOutfit(Module->Player, Board->Outfit) ^ 1;
        case kMenuObject_Custom_Board:
            return gGameData.hasBoard(Module->Player, Board->Board) ^ 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", initBoardObjectValues__Fv);
#ifdef SKIP_ASM
// Sets up the five positions of the board object, last first, and three colours that nothing uses.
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

INCLUDE_ASM("fe/fe3dtrackselectscreen", _$_22cFE3DTrickDetailsPopup);
#ifdef SKIP_ASM
cFE3DTrickDetailsPopup::~cFE3DTrickDetailsPopup()
{
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", _$_22cFE3DRiderDetailsPopup);
#ifdef SKIP_ASM
cFE3DRiderDetailsPopup::~cFE3DRiderDetailsPopup()
{
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", custScreenSetTexture__FP12cGraphicsManii);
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

INCLUDE_ASM("fe/fe3dtrackselectscreen", custScreenSetDrawLayer__FP12cGraphicsMani);
#ifdef SKIP_ASM
void custScreenSetDrawLayer(cGraphicsMan* graphics, int layer)
{
    gPS2GraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", custScreenSetPixelTest__FP12cGraphicsManiif);
#ifdef SKIP_ASM
void custScreenSetPixelTest(cGraphicsMan* graphics, int value, int value2, float f)
{
    gPS2GraphicsMan.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", custScreenSetDepthMask__FP12cGraphicsMani);
#ifdef SKIP_ASM
void custScreenSetDepthMask(cGraphicsMan* graphics, int value)
{
    gPS2GraphicsMan.SetDepthMask(value, 1);
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", custScreenSetBlendMode__FP12cGraphicsMani);
#ifdef SKIP_ASM
void custScreenSetBlendMode(cGraphicsMan* graphics, int value)
{
    gPS2GraphicsMan.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", custScreenApplyView__FP12cGraphicsMan);
#ifdef SKIP_ASM
void custScreenApplyView(cGraphicsMan* graphics)
{
    gPS2GraphicsMan.ApplyView();
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", CustScreenSetViewportPerspective__12cGraphicsManfff);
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

INCLUDE_ASM("fe/fe3dtrackselectscreen", custScreenSetColour__9c2DRenderRC5tARGB);
#ifdef SKIP_ASM
void c2DRender::custScreenSetColour(const tARGB& colour)
{
    setColourValues(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", flashLeftArrow__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
void cFE3DCharCustScreen::flashLeftArrow()
{
    RightArrowUntil = 0;
    LeftArrowUntil = gApplication.TimerTick + 0x18;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", flashRightArrow__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
void cFE3DCharCustScreen::flashRightArrow()
{
    LeftArrowUntil = 0;
    RightArrowUntil = gApplication.TimerTick + 0x18;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", isSecondPromptEnabled__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
int cFE3DCharCustScreen::isSecondPromptEnabled()
{
    return IsSpendingPoints ^ 1;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", isRankingHidden__16cFE3DRiderScreen);
#ifdef SKIP_ASM
int cFE3DRiderScreen::isRankingHidden()
{
    return RankingHidden;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", drawBoard__16cFE3DRiderScreenP8cBoarderi);
#ifdef SKIP_ASM
// Slot 22: the customise screen draws the board here.
void cFE3DRiderScreen::drawBoard(cBoarder* rider, int lockedPass)
{
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", getBoardObject__16cFE3DRiderScreen);
#ifdef SKIP_ASM
cFE3DBoardObject* cFE3DRiderScreen::getBoardObject()
{
    return Board;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", _$_16cFE3DRiderScreen);
#ifdef SKIP_ASM
cFE3DRiderScreen::~cFE3DRiderScreen()
{
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", keepsModel__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::keepsModel()
{
    return KeepsModel;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", keepModel__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::keepModel()
{
    KeepsModel = 1;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", dontKeepModel__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::dontKeepModel()
{
    KeepsModel = 0;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", setOutfit__16cFE3DBoardObjecti);
#ifdef SKIP_ASM
void cFE3DBoardObject::setOutfit(int value)
{
    Outfit = value;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", setBoard__16cFE3DBoardObjecti);
#ifdef SKIP_ASM
void cFE3DBoardObject::setBoard(int value)
{
    Board = static_cast<tBoardChoice>(value);
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", getOutfit__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::getOutfit()
{
    return Outfit;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", getBoard__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::getBoard()
{
    return Board;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", func_0017E960__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017E960()
{
    Unknown2C8 = kTrue;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", func_0017E970__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017E970()
{
    Unknown2C8 = kFalse;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", func_0017E978__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::func_0017E978()
{
    return Unknown2C8;
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", clearRiderModelPose__FP12tBlendedPose);
#ifdef SKIP_ASM
void clearRiderModelPose(tBlendedPose* pose)
{
    MEM_fill(pose->Joints, 0, sizeof(pose->Joints));
    MEM_fill(&pose->Position, 0, sizeof(pose->Position));
}
#endif

INCLUDE_ASM("fe/fe3dtrackselectscreen", custScreenSetColour__9c2DRenderffff);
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
int gStartScreenEntries[3] = {
    kMenuObject_Start, -1,
    -1,
};

int kOnePlayerModes[5] = {
    kGameModeLesson, kGameModePracticeRace, kGameModePracticeShowoff, kGameModePracticeFreeride, -1,
};

int kTwoPlayerModes[4] = {
    kGameModePracticeRace, kGameModePracticeShowoff, kGameModePracticeFreeride, -1,
};

int kCircuitModes[4] = {
    kGameModeLesson, kGameModeCircuitRace, kGameModeCircuitShowoff, -1,
};

int kModePictureObjects[9] = {
    kMenuObject_None, // kGameModePracticeKnockdown
    kMenuObject_Mode_Freeride, // kGameModePracticeFreeride
    kMenuObject_Mode_Race, // kGameModePracticeRace
    kMenuObject_Mode_Showoff, // kGameModePracticeShowoff
    kMenuObject_Mode_Race, // kGameModeCircuitRace
    kMenuObject_Mode_Showoff, // kGameModeCircuitShowoff
    kMenuObject_Mode_WarmUp, // kGameModeLesson
    kMenuObject_None, // kGameModePracticeTimedRace
    kMenuObject_None, // kGameModeDemo
};

int gTrackSelectEntries[33] = {
    kMenuObject_Course_Snowdream, 824, 785, -1,
    kMenuObject_Course_ElysiumAlps, 823, 787, -1,
    kMenuObject_Course_MerquryCity, 855, 781, -1,
    kMenuObject_Course_Mesablanca, 822, 784, -1,
    kMenuObject_Course_TokyoMegaplex, 832, 786, -1,
    kMenuObject_Course_AlohaIceJam, 821, 783, -1,
    kMenuObject_Course_Pipedream, 837, 782, -1,
    kMenuObject_Course_Untracked, 836, 788, -1,
    -1,
};

// Each course and its object on the screen.
tFE3DCourse kTrackSelectCourses[8] = {
    { kVenueSnowdream, kMenuObject_Course_Snowdream },
    { kVenueElysiumAlps, kMenuObject_Course_ElysiumAlps },
    { kVenueMesablanca, kMenuObject_Course_Mesablanca },
    { kVenueMerquryCity, kMenuObject_Course_MerquryCity },
    { kVenueTokyoMegaplex, kMenuObject_Course_TokyoMegaplex },
    { kVenuePipedream, kMenuObject_Course_Pipedream },
    { kVenueAlohaIceJam, kMenuObject_Course_AlohaIceJam },
    { kVenueUntracked, kMenuObject_Course_Untracked },
};

int kTrackSelectHelpUnder[94] = {
    kHelp_IfAnswer, 0, kFEHelp_Race, kHelp_End,
    kHelp_IfAnswer, 1, kFEHelp_Showoff, kHelp_End,
    kHelp_IfAnswer, 2, kFEHelp_Freeride, kHelp_End,
    kHelp_IfAnswer, 3, kFEHelp_WarmUp, kHelp_End,
    kHelp_IfAnswer, 4, kFEHelp_Easy, kHelp_End,
    kHelp_IfAnswer, 5, kFEHelp_Medium, kHelp_End,
    kHelp_IfAnswer, 6, kFEHelp_Hard, kHelp_End,
    kHelp_IfLocked, kMenuObject_Course_Snowdream, kSnowdream_howtounlock, kHelp_End,
    kHelp_IfOpen, kMenuObject_Course_Snowdream, kSnowdream_description, kHelp_End,
    kHelp_IfLocked, kMenuObject_Course_ElysiumAlps, kElysium_howtounlock, kHelp_End,
    kHelp_IfOpen, kMenuObject_Course_ElysiumAlps, kElysium_description, kHelp_End,
    kHelp_IfLocked, kMenuObject_Course_MerquryCity, kMerquery_howtounlock, kHelp_End,
    kHelp_IfOpen, kMenuObject_Course_MerquryCity, kMerquery_description, kHelp_End,
    kHelp_IfLocked, kMenuObject_Course_Mesablanca, kMesaBlanca_howtounlock, kHelp_End,
    kHelp_IfOpen, kMenuObject_Course_Mesablanca, kMesaBlanca_description, kHelp_End,
    kHelp_IfLocked, kMenuObject_Course_TokyoMegaplex, kTokyo_howtounlock, kHelp_End,
    kHelp_IfOpen, kMenuObject_Course_TokyoMegaplex, kTokyo_description, kHelp_End,
    kHelp_IfLocked, kMenuObject_Course_AlohaIceJam, kAloha_howtounlock, kHelp_End,
    kHelp_IfOpen, kMenuObject_Course_AlohaIceJam, kAloha_description, kHelp_End,
    kHelp_IfLocked, kMenuObject_Course_Pipedream, kPipedream_howtounlock, kHelp_End,
    kHelp_IfOpen, kMenuObject_Course_Pipedream, kPipedream_description, kHelp_End,
    kHelp_IfLocked, kMenuObject_Course_Untracked, kUntracked_howtounlock, kHelp_End,
    kHelp_IfOpen, kMenuObject_Course_Untracked, kUntracked_description, kHelp_End,
    kHelp_End,
    0,
};

int kTrackSelectHelpBeside[134] = {
    kHelp_IfAnswer, 0, kHelp_End,
    kHelp_IfAnswer, 1, kHelp_End,
    kHelp_IfAnswer, 2, kHelp_End,
    kHelp_IfAnswer, 3, kHelp_End,
    kHelp_IfAnswer, 4, kHelp_End,
    kHelp_IfAnswer, 5, kHelp_End,
    kHelp_IfAnswer, 6, kHelp_End,
    kHelp_IfOpenIndented, kMenuObject_Course_Snowdream, kFEHelp_Difficulty, kSnowdream_difficulty, kFEHelp_LineBreak,
        kFEHelp_Location, kSnowdream_location, kFEHelp_LineBreak, kFEHelp_VerticalDrop, kSnowdream_verticaldrop,
        kFEHelp_LineBreak, kFEHelp_Length, kSnowdream_length, kHelp_End,
    kHelp_IfOpenIndented, kMenuObject_Course_ElysiumAlps, kFEHelp_Difficulty, kElysium_difficulty, kFEHelp_LineBreak,
        kFEHelp_Location, kElysium_location, kFEHelp_LineBreak, kFEHelp_VerticalDrop, kElysium_verticaldrop,
        kFEHelp_LineBreak, kFEHelp_Length, kElysium_length, kHelp_End,
    kHelp_IfOpenIndented, kMenuObject_Course_Mesablanca, kFEHelp_Difficulty, kMesaBlanca_difficulty,
        kFEHelp_LineBreak, kFEHelp_Location, kMesaBlanca_location, kFEHelp_LineBreak, kFEHelp_VerticalDrop,
        kMesaBlanca_verticaldrop, kFEHelp_LineBreak, kFEHelp_Length, kMesaBlanca_length, kHelp_End,
    kHelp_IfOpenIndented, kMenuObject_Course_MerquryCity, kFEHelp_Difficulty, kMerquery_difficulty,
        kFEHelp_LineBreak, kFEHelp_Location, kMerquery_location, kFEHelp_LineBreak, kFEHelp_VerticalDrop,
        kMerquery_verticaldrop, kFEHelp_LineBreak, kFEHelp_Length, kMerquery_length, kHelp_End,
    kHelp_IfOpenIndented, kMenuObject_Course_TokyoMegaplex, kFEHelp_Difficulty, kTokyo_difficulty, kFEHelp_LineBreak,
        kFEHelp_Location, kTokyo_location, kFEHelp_LineBreak, kFEHelp_VerticalDrop, kTokyo_verticaldrop,
        kFEHelp_LineBreak, kFEHelp_Length, kTokyo_length, kHelp_End,
    kHelp_IfOpenIndented, kMenuObject_Course_AlohaIceJam, kFEHelp_Difficulty, kAloha_difficulty, kFEHelp_LineBreak,
        kFEHelp_Location, kAloha_location, kFEHelp_LineBreak, kFEHelp_VerticalDrop, kAloha_verticaldrop,
        kFEHelp_LineBreak, kFEHelp_Length, kAloha_length, kHelp_End,
    kHelp_IfOpenIndented, kMenuObject_Course_Untracked, kFEHelp_Difficulty, kUntracked_difficulty, kFEHelp_LineBreak,
        kFEHelp_Location, kUntracked_location, kFEHelp_LineBreak, kFEHelp_VerticalDrop, kUntracked_verticaldrop,
        kFEHelp_LineBreak, kFEHelp_Length, kUntracked_length, kHelp_End,
    kHelp_IfOpenIndented, kMenuObject_Course_Pipedream, kFEHelp_Difficulty, kPipedream_difficulty, kFEHelp_LineBreak,
        kFEHelp_Location, kPipedream_location, kFEHelp_LineBreak, kFEHelp_VerticalDrop, kPipedream_verticaldrop,
        kFEHelp_LineBreak, kFEHelp_Length, kPipedream_length, kHelp_End,
    kHelp_End,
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

// Where the character select screen looks at each rider from.
tBoardCamera kCharSelectCameras[8] = {
    { -1e+02f, -2.7e+02f, 28.8f, 0.229283f, 0.099831f }, { -1e+02f, -2.4e+02f, 86.4f, 0.219908f, 0.235965f },
    { -1e+02f, -3e+02f, 28.8f, 0.240283f, 0.06318f }, { -1e+02f, -1.7e+02f, 28.8f, 0.213974f, 0.155334f },
    { -1e+02f, -3e+02f, 28.8f, 0.211886f, 0.027223f }, { -1e+02f, -2.8e+02f, 28.8f, 0.201407f, 0.070858f },
    { -1e+02f, -2.4e+02f, 28.8f, 0.218161f, 0.072953f }, { -1.5e+02f, -2.1e+02f, 28.8f, 0.383615f, 0.115888f },
};

// The same for the customise screen.
tBoardCamera kCharCustomCameras[8] = {
    { -1e+02f, -3.4e+02f, 28.8f, 0.284135f, 0.065624f }, { -1e+02f, -3.4e+02f, 28.8f, 0.285881f, 0.066323f },
    { -1e+02f, -3.4e+02f, 28.8f, 0.284831f, 0.061434f }, { -1e+02f, -3.4e+02f, 28.8f, 0.28169f, 0.091454f },
    { -1e+02f, -3.4e+02f, 28.8f, 0.27868f, 0.033157f }, { -1e+02f, -3.4e+02f, 28.8f, 0.271919f, 0.055151f },
    { -1e+02f, -3.4e+02f, 28.8f, 0.284831f, 0.050264f }, { -1e+02f, -3.4e+02f, 28.8f, 0.283086f, 0.078888f },
};

tRiderPreview kRiderPreviews[8] = {
    { 2.0f, 65.0f, 8e+01f }, { 2.0f, 75.0f, 1.1e+02f }, { 0.0f, 8e+01f, 1.1e+02f }, { 2.0f, 7e+01f, 1.1e+02f },
    { 0.0f, 95.0f, 1.2e+02f }, { 0.0f, 8e+01f, 1.1e+02f }, { 3.0f, 9e+01f, 1.1e+02f }, { 4.0f, 7e+01f, 1.1e+02f },
};

int kRankObjects[10] = { 332, 333, 331, 329, 330, 328, 326, 327, 325, 323 };

int gCharCustomEntries[13] = {
    kMenuObject_Custom_Accept, 825, -1,
    kMenuObject_Custom_Board, 817, -1,
    kMenuObject_Custom_Outfit, 818, -1,
    kMenuObject_Custom_TrickBook, 819, -1,
    -1,
};

int kCharCustomHelp[150] = {
    kHelp_IfEntry, kMenuObject_Custom_Accept, kHelp_IfAnswer, 0, kFEHelp_StatEdging, kFEHelp_MustSpendPoints,
        kHelp_End,
    kHelp_IfEntry, kMenuObject_Custom_Accept, kHelp_IfAnswer, 1, kFEHelp_StatSpeed, kFEHelp_MustSpendPoints,
        kHelp_End,
    kHelp_IfEntry, kMenuObject_Custom_Accept, kHelp_IfAnswer, 2, kFEHelp_StatStability, kFEHelp_MustSpendPoints,
        kHelp_End,
    kHelp_IfEntry, kMenuObject_Custom_Accept, kHelp_IfAnswer, 3, kFEHelp_StatTricks, kFEHelp_MustSpendPoints,
        kHelp_End,
    kHelp_IfEntry, kMenuObject_Custom_Accept, kHelp_IfAnswer, -1, kFEHelp_AcceptCharacter, kHelp_End,
    kHelp_IfLocked, kMenuObject_Custom_Outfit, kHelp_IfAnswer, 0, kFEHelp_PrimaryOutfit, kHelp_End,
    kHelp_IfLocked, kMenuObject_Custom_Outfit, kHelp_IfAnswer, 1, kFEHelp_AlternateOutfit, kHelp_End,
    kHelp_IfLocked, kMenuObject_Custom_Outfit, kHelp_IfAnswer, 2, kFEHelp_LockedOutfit1, kHelp_End,
    kHelp_IfLocked, kMenuObject_Custom_Outfit, kHelp_IfAnswer, 3, kFEHelp_LockedOutfit2, kHelp_End,
    kHelp_IfEntry, kMenuObject_Custom_Outfit, kHelp_IfAnswer, -1, kFEHelp_ModifyOutfit, kHelp_End,
    kHelp_IfEntry, kMenuObject_Custom_Outfit, kFEHelp_RotateCharacter, kHelp_End,
    kHelp_IfLocked, kMenuObject_Custom_Board, kHelp_IfAnswer, 0, kFEHelp_PrimaryBoard, kHelp_End,
    kHelp_IfLocked, kMenuObject_Custom_Board, kHelp_IfAnswer, 1, kFEHelp_AlternateBoard, kHelp_End,
    kHelp_IfLocked, kMenuObject_Custom_Board, kHelp_IfAnswer, 2, kFEHelp_LockedBoard1, kHelp_End,
    kHelp_IfLocked, kMenuObject_Custom_Board, kHelp_IfAnswer, 3, kFEHelp_LockedBoard2, kHelp_End,
    kHelp_IfLocked, kMenuObject_Custom_Board, kHelp_IfAnswer, 4, kFEHelp_LockedBoard3, kHelp_End,
    kHelp_IfLocked, kMenuObject_Custom_Board, kHelp_IfAnswer, 5, kFEHelp_LockedBoard4, kHelp_End,
    kHelp_IfLocked, kMenuObject_Custom_Board, kHelp_IfAnswer, 6, kFEHelp_LockedBoard5, kHelp_End,
    kHelp_IfLocked, kMenuObject_Custom_Board, kHelp_IfAnswer, 7, kFEHelp_LockedBoard6, kHelp_End,
    kHelp_IfLocked, kMenuObject_Custom_Board, kHelp_IfAnswer, 8, kFEHelp_LockedBoard7, kHelp_End,
    kHelp_IfLocked, kMenuObject_Custom_Board, kHelp_IfAnswer, 9, kFEHelp_LockedBoard8, kHelp_End,
    kHelp_IfLocked, kMenuObject_Custom_Board, kHelp_IfAnswer, 10, kFEHelp_LockedBoard9, kHelp_End,
    kHelp_IfEntry, kMenuObject_Custom_Board, kHelp_IfAnswer, -1, kFEHelp_ModifyBoard, kHelp_End,
    kHelp_IfEntry, kMenuObject_Custom_Board, kFEHelp_RotateBoard, kHelp_End,
    kHelp_IfEntry, kMenuObject_Custom_TrickBook, kFEHelp_TrickBook, kHelp_End,
    kHelp_End,
    0,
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
