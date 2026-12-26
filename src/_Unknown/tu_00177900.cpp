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
extern int D_002837B0[9];  // the objects of the eight courses' modes
extern int D_002837D8[];
extern int D_002838A0[];
extern int D_00283AB8[];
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
extern tUnknown283E00 D_00283E00[];
extern t4Vector D_002C8010;
extern t4Vector D_002C8020;
extern t4Vector D_002C8030;
extern t4Vector D_002C8040;
extern t4Vector D_002C8050;
extern tRGB D_002C8060;
extern tRGB D_002C8070;
extern tRGB D_002C8080;
extern cUnknown146910 gAnimBankMan;
void clearLightMats(tLightMats* lights);
void setLightMats(tLightMats* lights, const t4Vector& ambient, const t4Vector& direction0, const t4Vector& colour0,
                   const t4Vector& direction1, const t4Vector& colour1, const t4Vector& direction2,
                   const t4Vector& colour2);
extern int D_00283778[];
extern int D_00283790[];
extern int D_002837A0[];
extern const char* D_00283C30[]; // the riding styles
extern const char* D_00283C40[]; // the blood types
extern const char* D_00283C60[]; // the riders' names
extern "C" int sprintf(char* buffer, const char* format, ...);
unsigned int BXrand();
int isMemoryCardOverlayLoaded(const int* object);
// The parts' flags (animation/riderload), passed to the loader by value.
extern tRiderDef gRiderRecords[];
extern tRiderCourseDefs gBoardInfo[];
extern int D_002C4910;
extern int D_00283E88[];
extern int D_00283EC0[];
// A colour set up at its first use; descriptive name.
struct tFE3DColourInit : tFE3DColour {
    tFE3DColourInit(float a, float r, float g, float b) { set(a, r, g, b); }
};
// An item's text by number or as it is, in line (retail has copies of these setters in another file).
static inline void setTextId(cFE3DWidget* item, const unsigned short* text)
{
    item->Unknown0 = 0;
    item->WideLabel = text;
}
static inline void setLabel(cFE3DWidget* item, const char* label)
{
    item->Unknown0 = label;
    item->WideLabel = 0;
}
extern int D_00283768[];
extern int D_00283E60[];
void func_001EF940(cBXAudio* audio, int channel); // the first argument isn't read
void func_001EF950(cBXAudio* audio, int channel);
class tRosterEntry; // a tRacePlayer (main/gametable.h)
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
    UnknownB3C = module;
    UnknownB38 = 0;
    UnknownB50 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_16cFE3DStartScreen);
#ifdef SKIP_ASM
cFE3DStartScreen::~cFE3DStartScreen()
{
    delete UnknownB50;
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
    setEntries(D_00283768, 0, -1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", animate__16cFE3DStartScreen);
#ifdef SKIP_ASM
// 95.55%: checked against the assembly; the behaviour is the same; how the vectors are built and which saved float
// registers hold the constants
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
            fSin(tweenFloat(0.0f, 6.2831855f) * 0.25f);
            restoreTweenTime(value, period);
        }
        if (isInTweenWindow(3.0f, 3.0f, 1.0f)) {
            float value;
            float period;
            getTweenTime(&value, &period);
            shiftTweenTime(3.0f, 3.0f);
            fSin(tweenFloat(0.0f, 6.2831855f) * 0.25f);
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
    if (UnknownB50) {
        UnknownB50->process();
        if (isMemoryCardOverlayLoaded(reinterpret_cast<const int*>(UnknownB50))) {
            UnknownB50->cleanUp();
            delete UnknownB50;
            UnknownB50 = 0;
            UnknownB3C->requestExit();
            changeScreen(0, -1);
            return 4;
        }
        if (UnknownB50->Unknown180) {
            UnknownB50->cleanUp();
            delete UnknownB50;
            UnknownB50 = 0;
        }
        return 0;
    }
    if (inputMenu(-1) & 0x880) {
        gpBXAudio->PlayFrontEndSelect();
        sayEntry(UnknownB3C->Unknown46C);
        if (getCursorId(0) == 0x31A) {
            changeScreen(2, -1);
            UnknownB3C->Unknown4F4 = 1;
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
    if (UnknownB50) {
        UnknownB50->updateScreen();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", draw__16cFE3DStartScreenP5cFont);
#ifdef SKIP_ASM
void cFE3DStartScreen::draw(cFont* font)
{
    cFE3DScreen::draw(font);
    if (UnknownB50) {
        UnknownB50->draw(font);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __22cFE3DTrackSelectScreenP11tFE3DModule);
#ifdef SKIP_ASM
cFE3DTrackSelectScreen::cFE3DTrackSelectScreen(tFE3DModule* module)
    : cFE3DScreen(module)
{
    UnknownB64 = -1;
    UnknownB38 = 3;
    UnknownB50 = module;
    UnknownB5C = 0;
    UnknownB60 = 0;
    int i;
    for (i = 0; i < 4; i++) {
        UnknownB78[i] = new ("cFE3DTrackSelectScreen", 0x10)
            cFE3DTextWidget("Init", "");
        UnknownB78[i]->Unknown18 = static_cast<tBool>(2);
    }
    UnknownB54 = 0;
    switch (gGameData.Unknown166C) {
    case 0:
        UnknownB70 = UnknownB50->Unknown470 ? D_00283790 : D_00283778;
        break;
    case 1:
        UnknownB70 = D_002837A0;
        break;
    default:
        UnknownB70 = 0;
        break;
    }
    int* list = UnknownB70;
    ASSERT(list);
    UnknownB6C = 0;
    UnknownB68 = -1;
    for (i = 0; list[i] != -1; i++) {
        if (list[i] == gRoster.Mode) {
            UnknownB68 = i;
        }
        UnknownB6C++;
    }
    if (UnknownB68 < 0 && UnknownB6C) {
        UnknownB68 = 0;
        gGameData.Roster.Mode = static_cast<tGameMode>(list[0]);
    }
    ASSERT(UnknownB6C == 0 || UnknownB68 >= 0);
    ASSERT(UnknownB6C < 5);
    if (UnknownB6C == 0) {
        UnknownB74 = -10;
        setTrackSelectMode(this, 2);
    } else {
        UnknownB74 = -10 - (UnknownB6C * 18 >> 1);
        setTrackSelectMode(this, gTrackSelectMode);
    }
}

#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
cFE3DTrackSelectScreen::~cFE3DTrackSelectScreen()
{
    for (int i = 0; i < 4; i++) {
        delete UnknownB78[i];
        UnknownB78[i] = 0;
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
        int object = getIconObject(getEntryIndex(kTrackSelectCourses[i].Id, UnknownB50->Unknown46C) + 1, 0xFF);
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
        func_001EF950(gpBXAudio, 0);
        break;
    case 1:
        func_001EF940(gpBXAudio, 0);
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
        for (i = 0; i < UnknownB6C; i++) {
            switch (UnknownB70[i]) {
            case 2:
            case 4:
                setTextId(UnknownB78[i], getUnquotedText(0x114));
                break;
            case 3:
            case 5:
                setTextId(UnknownB78[i], getUnquotedText(0x116));
                break;
        case 1:
                setTextId(UnknownB78[i], getUnquotedText(0x117));
                break;
            case 6:
                setTextId(UnknownB78[i], getUnquotedText(0x115));
                break;
            }
        }
        showObject(0x130);
        hideObject(0x132);
        hideObject(0x19A);
        hideObject(0x198);
        break;
    case 1:
        setTextId(UnknownB78[0], getUnquotedText(0x1DB));
        setTextId(UnknownB78[1], getUnquotedText(0x1DC));
        setTextId(UnknownB78[2], getUnquotedText(0x1DD));
        hideObject(0x130);
        showObject(0x132);
        hideObject(0x19A);
        hideObject(0x198);
        break;
    case 2:
        for (i = 0; i < UnknownB6C; i++) {
            setLabel(UnknownB78[i], "Unknown");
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
            if (i < UnknownB6C && (*(UnknownB70 + i)) == gRoster.Mode) {
                ASSERT(i >= 0); // compiled out; only so do the saved registers come out as retail's
                UnknownB78[i]->selectItem(0);
            } else {
                UnknownB78[i]->selectItem(1);
            }
            break;
            case 1:
            if (!(i < 3 && i == gRoster.Unknown28C)) {
                UnknownB78[i]->selectItem(1);
            } else {
                UnknownB78[i]->selectItem(0);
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
        UnknownB64 = id;
        UnknownB60 = 1;
    } else if (UnknownB60) {
        moveObject(0x1A8, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        moveObject(0x18C, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        moveObject(0x189, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        UnknownB60 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", addScreenEntries__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
void cFE3DTrackSelectScreen::addScreenEntries()
{
    addScreenObjects(1, 0xFF);
    setEntries(D_002837D8, 0, -1);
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
        if (D_002837B0[i] != -1) {
            addHiddenObject(D_002837B0[i], 9);
        }
    }
    updateCourseMarks();
    setHelpLists(D_002838A0, D_00283AB8);
    for (i = 0; i < 4; i++) {
        UnknownB78[i]->Unknown10 = kTrue;
    }
    fillList();
    updateModeItems();
    if (gTrackSelectMode != 2) {
        UnknownB34 = 0;
        UnknownB5C = 1;
        UnknownB30 = kTrue;
    } else {
        inputList(0);
    }
    UnknownB64 = getCursorId(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", inputChoice__22cFE3DTrackSelectScreeni);
#ifdef SKIP_ASM
int cFE3DTrackSelectScreen::inputChoice(int buttons)
{
    int choice = gGameData.Roster.Unknown28C;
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
        gGameData.Roster.Unknown28C = choice;
        changed = 1;
    }
    for (int i = 0; i < 9; i++) {
        if (D_002837B0[i] != -1) {
            hideObject(D_002837B0[i]);
        }
    }
    if (gTrackSelectMode != 2) {
        undimObject(D_002837B0[gGameData.getRoster()->Mode]);
        showObject(D_002837B0[gGameData.getRoster()->Mode]);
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
        ASSERT(UnknownB6C);
        gpBXAudio->PlayListMove();
        if (buttons & 0x20001) {
            if (--UnknownB68 < 0) {
                UnknownB68 = UnknownB6C - 1;
            }
        } else {
            if (++UnknownB68 >= UnknownB6C) {
                UnknownB68 = 0;
            }
        }
        tGameMode mode = static_cast<tGameMode>(UnknownB70[UnknownB68]);
        ASSERT(this);
        gRoster.Mode = mode;
        updateCourseMarks();
        changed = 1;
    }
    for (int i = 0; i < 9; i++) {
        if (D_002837B0[i] != -1) {
            hideObject(D_002837B0[i]);
        }
    }
    if (gTrackSelectMode != 2) {
        undimObject(D_002837B0[gGameData.getRoster()->Mode]);
        showObject(D_002837B0[gGameData.getRoster()->Mode]);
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
    if (UnknownB5C) {
        unhighlightEntry(getCursorId(0), 0);
        UnknownB5C = 0;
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
                func_001EF950(gpBXAudio, 1);
                break;
            case 3:
            case 5:
                func_001EF950(gpBXAudio, 2);
                break;
            case 1:
                func_001EF950(gpBXAudio, 3);
                break;
            case 6:
                func_001EF950(gpBXAudio, 4);
                break;
            default:
                ASSERT(0);
            }
            UnknownB58 = gTrackSelectMode;
            tRaceRoster* roster = gGameData.getRoster();
            if (roster->Mode == 6) {
                gGameData.Roster.Track = kVenueTrickTutorial;
                gGameData.getRoster()->NumPlayers = 1;
                gGameData.setupRoster();
                gpBXAudio->fadeOutMusic();
                gpBXAudio->func_001FD340();
                changeScreen(8, -1);
                UnknownB58 = gTrackSelectMode;
                setTrackSelectMode(this, 0);
                UnknownB54 = 1;
                UnknownB50->Unknown4F4 = 1;
                return 4;
            }
            hideObject(D_002837B0[roster->Mode]);
            if (roster->Mode != 2) {
                setTrackSelectMode(this, 2);
                highlightEntry(getCursorId(0), 0);
                releasePulse();
            } else {
                setTrackSelectMode(this, 1);
            }
            UnknownB50->Unknown4EC = 3;
            UnknownB50->UnknownScreen488->restartTween();
            fillList();
            setHelpLists(D_002838A0, D_00283AB8);
        } else if (buttons & 0x120) {
            gpBXAudio->PlayFrontEndSelect();
            UnknownB58 = gTrackSelectMode;
            gTrackSelectMode = 0;
            return 3;
        } else if (buttons & 0x10) {
            gpBXAudio->PlayFrontEndSelect();
            changeScreen(7, -1);
            UnknownB50->Unknown4F4 = 1;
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
            func_001EF940(gpBXAudio, roster->Unknown28C + 1);
            UnknownB58 = gTrackSelectMode;
            setTrackSelectMode(this, 2);
            highlightEntry(getCursorId(0), 0);
            UnknownB50->Unknown4EC = 3;
            UnknownB50->UnknownScreen488->restartTween();
            hideObject(D_002837B0[roster->Mode]);
            fillList();
            setHelpLists(D_002838A0, D_00283AB8);
            releasePulse();
        } else if (buttons & 0x120) {
            gpBXAudio->PlayFrontEndSelect();
            UnknownB58 = gTrackSelectMode;
            setTrackSelectMode(this, 0);
            fillList();
        } else if (buttons & 0x10) {
            gpBXAudio->PlayFrontEndSelect();
            changeScreen(7, -1);
            UnknownB50->Unknown4F4 = level;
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
                    sayEntry(UnknownB50->Unknown46C);
                    if (course == 0xA) {
                        setRosterMode(&gGameData, kGameModeLesson);
                    }
                    gGameData.Roster.Track = static_cast<tVenue>(course);
                    if (gGameData.getRoster()->Mode == 1) {
                        gGameData.getRoster()->NumPlayers = UnknownB50->Unknown470 ? 2 : 1;
                    } else {
                        gGameData.getRoster()->NumPlayers = gGameData.getSettings()->NumPlayers;
                    }
                    ASSERT(this);
                    gGameData.setupRoster();
                    gpBXAudio->fadeOutMusic();
                    gpBXAudio->func_001FD340();
                    changeScreen(8, -1);
                    UnknownB58 = gTrackSelectMode;
                    setTrackSelectMode(this, 0);
                    UnknownB54 = 1;
                    return 4;
                }
                gpBXAudio->PlayValueLimit();
            }
        }
    } else if (buttons & 0x120) {
        gpBXAudio->PlayFrontEndSelect();
        UnknownB58 = gTrackSelectMode;
        if (gTrackSelectMode == 0) {
            setTrackSelectMode(this, 0);
            highlightEntry(getCursorId(0), 0);
            return 3;
        }
        UnknownB50->Unknown4EC = 3;
        UnknownB50->UnknownScreen488->restartTween();
        unhighlightEntry(getCursorId(0), 0);
        UnknownB5C = 1;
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
        UnknownB50->Unknown4F4 = 1;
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
        if (gTrackSelectMode == 0 && (UnknownB50->Unknown4EC != 1 || UnknownB58 == 0)) {
            for (int i = 0; i < UnknownB6C; i++) {
                UnknownB78[i]->draw(&UnknownB50->Unknown400,
                                             -0x2F, UnknownB74 + i * 0x12, 1.0f);
            }
            return;
        }
        if (gTrackSelectMode == 1 && (UnknownB50->Unknown4EC != 1 || UnknownB58 == 1)) {
            for (int i = 0; i < 3; i++) {
                UnknownB78[i]->draw(&UnknownB50->Unknown400,
                                             -0x2F, UnknownB74 + i * 0x12, 1.0f);
            }
            return;
        }
    }
    for (int i = 0; i < 8; i++) {
        if (getCursorId(0) == kTrackSelectCourses[i].Id) {
            if (!gGameData.isCourseOpen(kTrackSelectCourses[i].Course)) {
                cTextBlock box;
                box.init();
                box.setFont(&UnknownB50->Unknown400);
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
    if (!UnknownB54) {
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
            switch (gRoster.Unknown28C) {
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
    if (gTrackSelectMode == 2 && (getCursorObject(UnknownB50->Unknown46C)->Flags & 8)) {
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

INCLUDE_ASM("_Unknown/tu_00177900", __16cFE3DPopup17E728P11tFE3DModuleP11cFE3DScreen);
#ifdef SKIP_ASM
// The rider's details: four lines of a label and a text.
cFE3DPopup17E728::cFE3DPopup17E728(tFE3DModule* module, cFE3DScreen* screen)
    : cFE3DPopup(screen, ""), Unknown44(module), Unknown48("NAME:", ""),
      Unknown80("RANKING:", ""), UnknownB8("BLOODTYPE:", ""), UnknownF0("RIDING STYLE:", "")
{
    fillDetails();
    cFE3DTextWidget* ranking = &Unknown80;
    ranking->ValueFont = &Unknown44->Unknown400;
    addItem(&Unknown48);
    addItem(ranking);
    addItem(&UnknownB8);
    addItem(&UnknownF0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", fillDetails__16cFE3DPopup17E728);
#ifdef SKIP_ASM
// Fills the rider's details for the module's player.
static inline tRiderCourseDef& courseOf(int rider, int board) { return gBoardInfo[rider].Courses[board]; }
void cFE3DPopup17E728::fillDetails()
{
    int player = Unknown44->Unknown46C;
    __typeof__(D_00283C60)& first = D_00283C60;
    Unknown48.Text = first[gGameData.getRiderId(player)];
    Unknown80.WideText = gGameData.getRankText(player);
    __typeof__(D_00283C40)& second = D_00283C40;
    UnknownB8.Text = second[gGameData.func_00155BB0(player)];
    __typeof__(D_00283C30)& names = D_00283C30;
    UnknownF0.Text = names[courseOf(gGameData.getRiderId(player), gGameData.getBoard(player)).Unknown00[2]];
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __16cFE3DPopup17E6A8P11tFE3DModuleP11cFE3DScreen);
#ifdef SKIP_ASM
// The rider's details with how many of the 50 tricks are done, for the character customise screen.
cFE3DPopup17E6A8::cFE3DPopup17E6A8(tFE3DModule* module, cFE3DScreen* screen)
    : cFE3DPopup(screen, ""), Unknown44(module), Unknown48("NAME:", ""),
      Unknown80("RANKING:", ""), UnknownB8("BLOODTYPE:", ""), UnknownF0("RIDING STYLE:", ""),
      Unknown128("TRICK STATUS:", "Unfinished")
{
    fillDetails();
    cFE3DTextWidget* ranking = &Unknown80;
    ranking->ValueFont = &Unknown44->Unknown400;
    addItem(&Unknown48);
    addItem(ranking);
    addItem(&UnknownB8);
    addItem(&UnknownF0);
    addItem(&Unknown128);
    tFE3DTrickBits* bits = reinterpret_cast<tFE3DTrickBits*>(
        gGameData.getTrickBook(static_cast<cFE3DCharCustScreen*>(screen)->UnknownBA0));
    int count = 0;
    for (int i = 0; i < 50; i++) {
        if (bits->isDone(i) || bits->isNew(i)) {
            count++;
        }
    }
    sprintf(Unknown160, "%d/%d", count, 50);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", fillDetails__16cFE3DPopup17E6A8);
#ifdef SKIP_ASM
// Fills the details for the module's player.
void cFE3DPopup17E6A8::fillDetails()
{
    int player = Unknown44->Unknown46C;
    __typeof__(D_00283C60)& first = D_00283C60;
    Unknown48.Text = first[gGameData.getRiderId(player)];
    Unknown80.WideText = gGameData.getRankText(player);
    __typeof__(D_00283C40)& second = D_00283C40;
    UnknownB8.Text = second[gGameData.func_00155BB0(player)];
    __typeof__(D_00283C30)& names = D_00283C30;
    UnknownF0.Text = names[courseOf(gGameData.getRiderId(player), gGameData.getBoard(player)).Unknown00[2]];
    Unknown128.Text = Unknown160;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __16cFE3DPopup17A710P11tFE3DModuleP11cFE3DScreeniiiii);
#ifdef SKIP_ASM
// The rider's stats as four bars and the points to spend.
cFE3DPopup17A710::cFE3DPopup17A710(tFE3DModule* module, cFE3DScreen* screen, int a, int b, int c, int d, int e)
    : cFE3DPopup(screen, "")
{
    Unknown64 = 0;
    Unknown7C = module;
    Unknown80 = b;
    Unknown84 = c;
    Unknown88 = d;
    tFE3DColourInit back(1.0f, 88.0f / 255.0f, 106.0f / 255.0f, 158.0f / 255.0f);
    tFE3DColourInit dark(1.0f, 44.0f / 255.0f, 52.0f / 255.0f, 79.0f / 255.0f);
    tFE3DColourInit orange(0.66f, 1.0f, 60.0f / 255.0f, 0.0f);
    tFE3DColourInit yellow(0.66f, 1.0f, 1.0f, 0.0f);
    tAIUnknownStat stats[4];
    gGameData.getStats(module->Unknown46C, stats);
    Unknown44[0] = stats[0].Unknown04 + stats[0].Unknown08;
    Unknown54[0] = stats[0].Unknown0C;
    cFE3DSliderWidget* edging = new ("EDGINGBar", 0) cFE3DSliderWidget("EDGING", &Unknown54[0], 0, 0, 1);
    edging->Base = &Unknown44[0];
    edging->Unknown40 = stats[0].Unknown10;
    Unknown68[0] = edging;
    edging->Unknown3C = 35.0f;
    edging->setColours(&back, &dark, &orange, a ? &orange : &yellow);
    static_cast<cFE3DSliderWidget*>(Unknown68[0])->Unknown44 = 4.0f;
    Unknown44[1] = stats[1].Unknown04 + stats[1].Unknown08;
    Unknown54[1] = stats[1].Unknown0C;
    cFE3DSliderWidget* speed = new ("SPEEDBar", 0) cFE3DSliderWidget("SPEED", &Unknown54[1], 0, 0, 1);
    speed->Base = &Unknown44[1];
    speed->Unknown40 = stats[1].Unknown10;
    Unknown68[1] = speed;
    speed->Unknown3C = 35.0f;
    speed->setColours(&back, &dark, &orange, a ? &orange : &yellow);
    static_cast<cFE3DSliderWidget*>(Unknown68[1])->Unknown44 = 4.0f;
    Unknown44[2] = stats[2].Unknown04 + stats[2].Unknown08;
    Unknown54[2] = stats[2].Unknown0C;
    cFE3DSliderWidget* stability = new ("STABILITYBar", 0) cFE3DSliderWidget("STABILITY", &Unknown54[2], 0, 0, 1);
    stability->Base = &Unknown44[2];
    stability->Unknown40 = stats[2].Unknown10;
    Unknown68[2] = stability;
    stability->Unknown3C = 35.0f;
    stability->setColours(&back, &dark, &orange, a ? &orange : &yellow);
    static_cast<cFE3DSliderWidget*>(Unknown68[2])->Unknown44 = 4.0f;
    Unknown44[3] = stats[3].Unknown04 + stats[3].Unknown08;
    Unknown54[3] = stats[3].Unknown0C;
    cFE3DSliderWidget* tricks = new ("TRICKSBar", 0) cFE3DSliderWidget("TRICKS", &Unknown54[3], 0, 0, 1);
    tricks->Base = &Unknown44[3];
    tricks->Unknown40 = stats[3].Unknown10;
    Unknown68[3] = tricks;
    tricks->Unknown3C = 35.0f;
    tricks->setColours(&back, &dark, &orange, a ? &orange : &yellow);
    static_cast<cFE3DSliderWidget*>(Unknown68[3])->Unknown44 = 4.0f;
    Unknown78 = new ("PointsBar", 0) cFE3DSliderWidget("POINTS", &Unknown64, 0, 0, 0);
    Unknown64 = gGameData.getPoints(Unknown7C->Unknown46C);
    Unknown78->Unknown3C = 35.0f;
    Unknown78->Unknown40 = Unknown64;
    if (!Unknown80) {
        Unknown78->init();
    } else {
        Unknown78->purge();
    }
    Unknown24 = c;
    Unknown28 = d + e;
    Unknown2C = e;
    for (int i = 0; i < 4; i++) {
        addItem(Unknown68[i]);
    }
}

#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_16cFE3DPopup17A710);
#ifdef SKIP_ASM
cFE3DPopup17A710::~cFE3DPopup17A710()
{
    for (int i = 0; i < 4; i++) {
        if (Unknown68[i]) {
            delete Unknown68[i];
            Unknown68[i] = 0;
        }
    }
    if (Unknown78) {
        delete Unknown78;
        Unknown78 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", draw__16cFE3DPopup17A710P5cFont);
#ifdef SKIP_ASM
// Draws the popup: its four stat bars are refreshed for the player, then the points slider.
void cFE3DPopup17A710::draw(cFont* font)
{
    int player = Unknown7C->Unknown46C;
    tAIUnknownStat stats[4];
    gGameData.getStats(player, stats);
    Unknown54[0] = stats[0].Unknown0C;
    Unknown44[0] = stats[0].Unknown04 + stats[0].Unknown08;
    static_cast<cFE3DSliderWidget*>(Unknown68[0])->Base = &Unknown44[0];
    static_cast<cFE3DSliderWidget*>(Unknown68[0])->Unknown40 = stats[0].Unknown10;
    static_cast<cFE3DSliderWidget*>(Unknown68[0])->init();
    Unknown54[1] = stats[1].Unknown0C;
    Unknown44[1] = stats[1].Unknown04 + stats[1].Unknown08;
    static_cast<cFE3DSliderWidget*>(Unknown68[1])->Base = &Unknown44[1];
    static_cast<cFE3DSliderWidget*>(Unknown68[1])->Unknown40 = stats[1].Unknown10;
    static_cast<cFE3DSliderWidget*>(Unknown68[1])->init();
    Unknown54[2] = stats[2].Unknown0C;
    Unknown44[2] = stats[2].Unknown04 + stats[2].Unknown08;
    static_cast<cFE3DSliderWidget*>(Unknown68[2])->Base = &Unknown44[2];
    static_cast<cFE3DSliderWidget*>(Unknown68[2])->Unknown40 = stats[2].Unknown10;
    static_cast<cFE3DSliderWidget*>(Unknown68[2])->init();
    Unknown54[3] = stats[3].Unknown0C;
    Unknown44[3] = stats[3].Unknown04 + stats[3].Unknown08;
    static_cast<cFE3DSliderWidget*>(Unknown68[3])->Base = &Unknown44[3];
    static_cast<cFE3DSliderWidget*>(Unknown68[3])->Unknown40 = stats[3].Unknown10;
    static_cast<cFE3DSliderWidget*>(Unknown68[3])->init();
    cFE3DPopup::draw(font);
    if (!Unknown80) {
        Unknown64 = gGameData.getPoints(player);
        Unknown78->draw(font, Unknown84, Unknown88, 0.8f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", refreshPoints__16cFE3DPopup17A710);
#ifdef SKIP_ASM
void cFE3DPopup17A710::refreshPoints()
{
    float value = gGameData.getPoints(Unknown7C->Unknown46C);
    Unknown64 = value;
    Unknown78->Unknown40 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __16cFE3DBoardObjectP11cFE3DScreenc);
#ifdef SKIP_ASM
// The board shown beside the rider of one player.
cFE3DBoardObject::cFE3DBoardObject(cFE3DScreen* screen, char player)
{
    Unknown298 = player;
    Unknown334 = screen;
    Unknown29C = 0;
    Unknown290 = 0;
    Unknown2C8 = kFalse;
    Unknown2A0 = -1;
    loadChoice();
    Unknown340 = 0;
    Unknown294.func_001E93B8();
    loadRiderModel();
    if (screen->UnknownB38 == 5) {
        Unknown2B0 = D_002C8050;
    } else {
        Unknown2B0 = D_002C8010;
    }
    ASSERT(this);
    Unknown300 = Unknown2B0;
    Unknown2C4 = 1.5707964f;
    Unknown2E4 = 0;
    Unknown310 = 1.5707964f;
    Unknown2C0 = 0;
    Unknown2F0 = static_cast<tBoardTurn>(0);
    Unknown2F4 = kFalse;
    Unknown2D0 = D_002C8030;
    Unknown320 = Unknown2D0;
    Unknown2E0 = 3.1415927f;
    Unknown330 = 3.1415927f;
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
    return Unknown334->UnknownB3C->Unknown364[Unknown298]->RiderAnim->isClipFinished();
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", isRiderModelLoaded__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::isRiderModelLoaded()
{
    return Unknown334->UnknownB3C->Unknown364[Unknown298]->Model.InUse;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", playStateClip__16cFE3DBoardObject);
#ifdef SKIP_ASM
// Plays the rider's clip for the board object's state, by the module's choice for the player.
void cFE3DBoardObject::playStateClip()
{
    cBoarder* rider = Unknown334->UnknownB3C->Unknown364[Unknown298];
    if (!rider->RiderAnim && !rider->Model.InUse) {
        return;
    }
    int state = Unknown290;
    int clip;
    switch (Unknown334->UnknownB3C->getRiderId(Unknown298)) {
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
    cBoarder* rider = Unknown334->UnknownB3C->Unknown364[Unknown298];
    if (!rider->RiderAnim && !rider->Model.InUse) {
        return;
    }
    int state = 0;
    unsigned int random = BXrand() % 3;
    if (Unknown334->UnknownB38 != 5) {
        state = random;
    }
    Unknown290 = state;
    int clip;
    switch (Unknown334->UnknownB3C->getRiderId(Unknown298)) {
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
    Unknown334->UnknownB3C->func_00168030();
    tRaceRoster* roster = gGameData.getRoster();
    tRacePlayer* entry = &roster->Players[0];
    entry->Unknown50 = 8;
    int player = static_cast<signed char>(Unknown298);
    int rider = gGameData.getRiderId(player);
    entry->Goofy = kStanceRegular;
    entry->BoardKind = static_cast<tBoardKind>(courseOf(rider, Board).Unknown00[2]);
    entry->BoardTextureId = static_cast<tRiderTexture>(gGameData.getSlotBoardTextureId(player, Board));
    entry->BodyModelId = static_cast<tRiderModel>(gGameData.getSlotBodyModelId(player));
    entry->SuitTextureId = static_cast<tRiderTexture>(gGameData.getSlotSuitTextureId(player, Outfit));
    entry->HeadModelId = static_cast<tRiderModel>(gGameData.getSlotHeadModelId(player));
    entry->HeadTextureId = static_cast<tRiderTexture>(gGameData.getSlotHeadTextureId(player));
    rider = gGameData.getRiderId(player);
    tRiderDef* record = &gRiderRecords[rider];
    entry->Unknown48 = *reinterpret_cast<float*>(&record->Unknown20);
    cBoarder* boarder = Unknown334->UnknownB3C->Unknown364[static_cast<signed char>(Unknown298)];
    if (Unknown340) {
        Unknown340 = 0;
        Unknown294.func_001E9480();
        boarder->Model.InUse = 0;
    } else {
        Unknown294.func_001E93B8();
        releaseRiderModel();
    }
    boarder->setEntry(0, reinterpret_cast<tRosterEntry*>(entry));
    ASSERT(!Unknown2A0);
    Unknown2A0 = queueRiderLoad(&Unknown334->UnknownB3C->Unknown40, boarder, 1, Unknown294);
    Unknown29C = D_002C4910;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", releaseRiderModel__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::releaseRiderModel()
{
    cBoarder* rider = Unknown334->UnknownB3C->Unknown364[Unknown298];
    if (rider) {
        rider->dropModel();
    }
    if (Unknown2A0 >= 0) {
        Unknown334->UnknownB3C->Unknown40.freeSlot(Unknown2A0);
        Unknown2A0 = -1;
    }
}
#endif

#ifdef SKIP_ASM
struct tBoardCamera {
    float X, Y, Z, Yaw, Pitch;
};
extern tBoardCamera D_00283CC0[];
extern tBoardCamera D_00283D60[];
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
    if (!static_cast<cFE3DRiderScreen*>(Unknown334)->UnknownB3C->Unknown364[Unknown298]->Model.InUse) {
        return;
    }
    gGraphicsMan.pushMatrix();
    lessonManSetViewportPerspective(&gGraphicsMan, 0.3926991f, 10.0f, 5000.0f);
    const tBoardCamera* cameras = static_cast<cFE3DRiderScreen*>(Unknown334)->UnknownB38 == 5
                                      ? D_00283D60
                                      : D_00283CC0;
    const tBoardCamera* camera = &cameras[Unknown29C];
    t4Vector vector(camera->X, camera->Y, camera->Z, 1.0f);
    func_001BD328(&gGraphicsMan, vector, camera->Pitch, camera->Yaw, 0.0f);
    if (!Unknown2C0) {
        if (Unknown2E4) {
            int elapsed = (gApplication.Unknown6DC - Unknown2E8) % 120;
            Unknown2C4 = Unknown2EC + Unknown2E4 * elapsed * 2 * 3.1415927f / 120.0f;
        }
        if (differs(Unknown300, Unknown2B0)) {
            Unknown300 = Unknown300 + (Unknown2B0 - Unknown300) / 20.0f;
        }
        if (Unknown310 != Unknown2C4) {
            Unknown310 += angleFromCentre(Unknown2C4, Unknown310) / 10.0f;
        }
    }
    float turn = angleFromCentre(Unknown310, 0.0f);
    Unknown310 = turn;
    vector = Unknown300;
    t4Matrix matrix;
    reinterpret_cast<tDrawMatrix*>(&matrix)->identity();
    matrix.translate(vector);
    matrix.rotate(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), turn);
    cBoarder* rider = static_cast<cFE3DRiderScreen*>(Unknown334)->UnknownB3C->Unknown364[Unknown298];
    tUnknown1EE3E8* body = &rider->Model;
    t4Vector scaled(reinterpret_cast<tBoardModelView*>(rider)->Scale * reinterpret_cast<tBoardModelView*>(rider)->Offset, 1.0f);
    matrix.translate(scaled);
    body->poseBody(&matrix);
    t4Matrix boardMatrix;
    if (!Unknown2C0) {
        if (Unknown2F0) {
            int elapsed = (gApplication.Unknown6DC - Unknown2F8) % 120;
            Unknown2E0 = Unknown2FC + Unknown2F0 * elapsed * 2 * 3.1415927f / 120.0f;
        }
        if (differs(Unknown320, Unknown2D0)) {
            Unknown320 = Unknown320 + (Unknown2D0 - Unknown320) / 20.0f;
        }
        if (Unknown330 != Unknown2E0) {
            Unknown330 += angleFromCentre(Unknown2E0, Unknown330) / 10.0f;
        }
    }
    tUnknown1EE3E8* model = &rider->Model;
    Unknown330 = angleFromCentre(Unknown330, 0.0f);
    reinterpret_cast<tDrawMatrix*>(&boardMatrix)->identity();
    clearRiderModelPose(&model->Unknown3E30[1]);
    boardMatrix.translate(Unknown320 + t4Vector(D_00283E00[Unknown29C].X, 0.0f, D_00283E00[Unknown29C].Y, 0.0f));
    boardMatrix.rotate(t4Vector(0.0f, 1.0f, 0.0f, 0.0f), 1.5707964f);
    boardMatrix.rotate(t4Vector(1.0f, 0.0f, 0.0f, 0.0f), Unknown330);
    model->poseBoard(&boardMatrix);
    model->poseMeshes(2);
    func_00131838(&gGraphicsMan);
    static_cast<cFE3DRiderScreen*>(Unknown334)->drawRider(rider, Unknown2C0, 0);
    static_cast<cFE3DRiderScreen*>(Unknown334)->drawPreview(rider, Unknown2C0);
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
    cBoarder* rider = Unknown334->UnknownB3C->Unknown364[Unknown298];
    if (rider->Model.InUse) {
        if (rider->RiderAnim) {
            rider->RiderAnim->updateAnimation(1.0f);
            rider->RiderAnim->expireAnimation();
        }
        return;
    }
    if (Unknown2A0 >= 0) {
        tUnknown1E8970* loader = &Unknown334->UnknownB3C->Unknown40;
        if (loader->isSlotLoaded(Unknown2A0)) {
            Unknown334->UnknownB3C->Unknown40.finishLoad(Unknown2A0);
            Unknown334->UnknownB3C->Unknown40.freeSlot(Unknown2A0);
            Unknown2A0 = -1;
            playRandomStateClip();
            float from = Unknown2C4;
            Unknown2FC = Unknown2E0;
            Unknown2E8 = gApplication.Unknown6DC;
            Unknown2EC = from;
            Unknown2F8 = gApplication.Unknown6DC;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", storeChoice__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::storeChoice()
{
    gGameData.setBoard(Unknown298, Board);
    gGameData.setOutfit(Unknown298, Outfit);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", loadChoice__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::loadChoice()
{
    Board = static_cast<tBoardChoice>(gGameData.getBoard(static_cast<signed char>(Unknown298)));
    Outfit = gGameData.getOutfit(static_cast<signed char>(Unknown298));
    if (!gGameData.hasBoard(static_cast<signed char>(Unknown298), Board)) {
        int i;
        for (i = 0; i < 0xB; i++) {
            if (gGameData.hasBoard(static_cast<signed char>(Unknown298), i)) {
                break;
            }
        }
        if (i >= 0xB) {
            i = 0;
        }
        Board = static_cast<tBoardChoice>(i);
    }
    if (!gGameData.hasOutfit(static_cast<signed char>(Unknown298), Outfit)) {
        int i;
        for (i = 0; i < 4; i++) {
            if (gGameData.hasOutfit(static_cast<signed char>(Unknown298), i)) {
                break;
            }
        }
        if (i >= 4) {
            i = 0;
        }
        Outfit = i;
    }
    if (static_cast<signed char>(Unknown298) == 1) {
        int chosen = Outfit;
        if (gGameData.getRiderId(0) == gGameData.getRiderId(1) && chosen == gGameData.getOutfit(0)) {
            chosen = 0; // the local is used again: retail keeps the counter in its register
            while (gGameData.hasOutfit(static_cast<signed char>(Unknown298), chosen)) {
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
    ValueFont = &screen->UnknownB3C->Unknown400;
}
cFE3DRiderScreen::cFE3DRiderScreen(tFE3DModule* module)
    : cFE3DScreen(module),
      UnknownB50(kTrue),
      UnknownB54("RANKING", "", this)
{
    UnknownB8C = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", addRankingObjects__16cFE3DRiderScreen);
#ifdef SKIP_ASM
void cFE3DRiderScreen::addRankingObjects()
{
    for (int i = 0; i < 10; i++) {
        addObject(D_00283E60[i], 9);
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
    if (!UnknownB50) {
        UnknownB54.draw(font, 0x2D, -0x3A, 0.8f);
        float x = UnknownB8C * 8.8f + -17.0f;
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
    screen->UnknownB50 = kTrue;
    for (int i = 0; i < 10; i++) {
        screen->hideObject(D_00283E60[i]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", showRanking__FP16cFE3DRiderScreen);
#ifdef SKIP_ASM
void showRanking(cFE3DRiderScreen* screen)
{
    screen->UnknownB50 = kFalse;
    for (int i = 0; i < 10; i++) {
        screen->showObject(D_00283E60[i]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", updateRanking__16cFE3DRiderScreen);
#ifdef SKIP_ASM
void cFE3DRiderScreen::updateRanking()
{
    static tFE3DColourInit normal(1.0f, 2.0f, 0.0f, 0.0f);
    static tFE3DColourInit chosen(1.0f, 2.0f, 2.0f, 0.0f);
    UnknownB8C = 9 - gGameData.getRank(UnknownB3C->Unknown46C);
    ASSERT(static_cast<unsigned int>(UnknownB8C) < 10);
    int i = 0;
    cFE3DTextWidget& title = UnknownB54;
    for (; i < 10; i++) {
        int id = D_00283E60[i];
        if (i != UnknownB8C) {
            resetObjectMatrix(id);
            scaleObject(id, 1.0f);
            setObjectColour(id, normal);
        } else {
            resetObjectMatrix(id);
            scaleObject(id, 1.5f);
            setObjectColour(id, chosen);
        }
    }
    title.WideText = gGameData.getRankText(UnknownB3C->Unknown46C);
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
        locked = !gGameData.hasBoard(UnknownB3C->Unknown46C, UnknownB90->Board);
    } else if (UnknownB38 == 4) {
        int player = UnknownB3C->Unknown46C;
        locked = !gGameData.isRiderOpen(gGameData.getRiderId(player));
    } else {
        locked = 0;
        if (!gGameData.hasOutfit(UnknownB3C->Unknown46C, UnknownB90->Outfit)) {
            locked = 1;
        }
        if (UnknownB3C->Unknown46C == 1) {
            int chosen = UnknownB90->Outfit;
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
    : cFE3DRiderScreen(module), UnknownBA0(player), UnknownBB0(kFalse), UnknownBB4(0), UnknownBB8(0), UnknownBC4(kFalse), UnknownBC8(0),
      UnknownBD4("BOARDNAME", "")
{
    UnknownB3C->Unknown40.setFileManagers(&UnknownB3C->Unknown10, &UnknownB3C->Unknown28);
    cFE3DTextWidget* name = &UnknownBD4;
    name->Unknown18 = kFalse;
    
    UnknownB38 = 5;
    UnknownB90 = 0;
    UnknownBBC = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_19cFE3DCharCustScreen);
#ifdef SKIP_ASM
cFE3DCharCustScreen::~cFE3DCharCustScreen()
{
    delete UnknownB90;
    delete UnknownBCC;
    delete UnknownBC8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", addScreenEntries__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
// 95.5%: checked against the assembly; the same calls and stores; the order of some and the registers
void cFE3DCharCustScreen::addScreenEntries()
{
    addScreenObjects(1, 0x1D);
    setEntries(D_00283E88, UnknownB3C->Unknown46C, -1);
    setHelpLists(0, D_00283EC0);
    addHiddenObject(0x13E, 8);
    addObject(0x141, 8);
    addHiddenObject(0x325, 9);
    if (UnknownB3C->Unknown46C == 0) {
        addObject(0x12D, 8);
        addHiddenObject(0x140, 8);
    } else {
        addObject(0x12C, 8);
        addHiddenObject(0x13F, 8);
    }
    addRankingObjects();
    ASSERT(!UnknownB90);
    cFE3DBoardObject* board = new ("3DCharObj", 0x10) cFE3DBoardObject(this, static_cast<char>(UnknownB3C->Unknown46C));
    UnknownB90 = board;
    board->Unknown2C8 = kTrue;
    int rider = gGameData.getRiderId(UnknownB3C->Unknown46C);
    UnknownBD4.WideLabel = 0;
    UnknownBC0 = kFalse;
    UnknownBD4.Unknown0 = reinterpret_cast<const char*>(courseOf(rider, UnknownB90->Board).Unknown00[0]);
    if (gGameData.getPoints(0)) {
        UnknownBC4 = kTrue;
        UnknownBC0 = kTrue;
        UnknownB30 = kTrue;
        UnknownB34 = 1;
        UnknownBAC = 0;
    } else {
        UnknownBC4 = kFalse;
    }
    UnknownBCC = 0;
    UnknownBD0 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", onInput__19cFE3DCharCustScreeni);
#ifdef SKIP_ASM
// Gives a text widget its label (an inline here; the descriptive name is setLabel's, which is the same).
static inline void setText(cFE3DTextWidget* widget, const char* label)
{
    widget->WideLabel = 0;
    widget->Unknown0 = label;
}
// Descriptive names, as is that these are inlines: starts turning the rider unless it turns that way already.
static inline void turnPitch(cFE3DBoardObject* board, int way)
{
    if (board->Unknown2E4 != way) {
        board->Unknown2EC = board->Unknown2C4;
        board->Unknown2E8 = gApplication.Unknown6DC;
        board->Unknown2E4 = way;
    }
}
static inline void turnYaw(cFE3DBoardObject* board, tBoardTurn way)
{
    board->Unknown2F4 = kFalse;
    if (board->Unknown2F0 != way) {
        board->Unknown2FC = board->Unknown2E0;
        board->Unknown2F8 = gApplication.Unknown6DC;
        board->Unknown2F0 = way;
    }
}
// The customising screen's input while the preview is used: turning and zooming the rider, and on the three lists
// choosing a rider's part.
int cFE3DCharCustScreen::onInput(int arg)
{
    if (!UnknownBC4 && !UnknownBBC) {
        int player = UnknownB3C->Unknown46C;
        int buttons = getInput(player);
        cFE3DBoardObject* board = UnknownB90;
        if (board) {
            if (UnknownBB0) {
                int held = gPadCache.GetPad(player)->Buttons;
                switch (getCursorId(player)) {
                case 0x175:
                    if (held & 0x2000) {
                        turnPitch(UnknownB90, 1);
                    } else if (held & 0x1000) {
                        turnPitch(UnknownB90, -1);
                    } else {
                        UnknownB90->Unknown2E4 = 0;
                    }
                    UnknownB90->Unknown2F0 = static_cast<tBoardTurn>(0);
                    UnknownB90->Unknown2E0 = 3.1415927f;
                    UnknownB90->Unknown2B0 = D_002C8040;
                    UnknownB90->Unknown2D0 = D_002C8030;
                    break;
                case 0x174:
                    if (held & 0x2000) {
                        turnYaw(UnknownB90, static_cast<tBoardTurn>(1));
                    } else if (held & 0x1000) {
                        turnYaw(UnknownB90, static_cast<tBoardTurn>(-1));
                    } else if (!UnknownB90->Unknown2F4) {
                        UnknownB90->Unknown2F0 = static_cast<tBoardTurn>(0);
                    }
                    UnknownB90->Unknown2E4 = 0;
                    UnknownB90->Unknown2C4 = 1.5707964f;
                    UnknownB90->Unknown2B0 = D_002C8050;
                    UnknownB90->Unknown2D0 = D_002C8020;
                    break;
                default:
                    UnknownB90->Unknown2C4 = 1.5707964f;
                    UnknownB90->Unknown2E0 = 3.1415927f;
                    UnknownB90->Unknown2E4 = 0;
                    UnknownB90->Unknown2F0 = static_cast<tBoardTurn>(0);
                    UnknownB90->Unknown2B0 = D_002C8050;
                    UnknownB90->Unknown2D0 = D_002C8030;
                    break;
                }
            } else {
                UnknownB90->Unknown2C4 = 1.5707964f;
                UnknownB90->Unknown2E0 = 3.1415927f;
                UnknownB90->Unknown2E4 = 0;
                UnknownB90->Unknown2F0 = static_cast<tBoardTurn>(0);
                UnknownB90->Unknown2F4 = kFalse;
                UnknownB90->Unknown2B0 = D_002C8050;
                UnknownB90->Unknown2D0 = D_002C8030;
            }
        }
        if (buttons) {
            if (!UnknownBB0) {
                if (buttons & 0x880) {
                    sayEntry(UnknownB3C->Unknown46C);
                } else if (buttons & 0x120) {
                    gpBXAudio->PlayFrontEndSelect();
                    UnknownB3C->func_00168030();
                    return 3;
                } else if (buttons & 0x10) {
                    gpBXAudio->PlayFrontEndSelect();
                    UnknownB3C->func_00168030();
                    changeScreen(7, -1);
                    UnknownB3C->Unknown4F4 = 1;
                    return 4;
                }
            }
            switch (getCursorId(player)) {
            case 0x173:
                if (buttons & 0x880) {
                    gpBXAudio->PlayFrontEndSelect();
                    UnknownB3C->func_00168030();
                    UnknownB90->storeChoice();
                    int screen;
                    int value;
                    UnknownB3C->getNextScreen(&screen, &value);
                    changeScreen(screen, value);
                    if (screen == 3) {
                        gGameData.saveRecords();
                        gGameData.applyOptions();
                    }
                    UnknownB3C->Unknown4F4 = 1;
                    return 4;
                }
                break;
            case 0x172:
                if (buttons & 0x880) {
                    sayEntry(UnknownB3C->Unknown46C);
                    changeScreen(6, 0);
                    UnknownB3C->Unknown4F4 = 1;
                    return 4;
                }
                break;
            case 0x175:
                if (buttons & 0x880) {
                    if (!isChoiceLocked()) {
                        sayEntry(UnknownB3C->Unknown46C);
                        gpBXAudio->PlayFrontEndSelect();
                        if (!UnknownBB0) {
                            UnknownBA4 = UnknownB90->Outfit;
                        }
                        UnknownBB0 = static_cast<tBool>(static_cast<int>((UnknownBB0 ^ 1) != 0));
                    } else {
                        gpBXAudio->PlayValueLimit();
                    }
                } else if (buttons & 0x120) {
                    gpBXAudio->PlayFrontEndSelect();
                    if (!gGameData.hasOutfit(UnknownB3C->Unknown46C, UnknownBA4)) {
                        for (UnknownBA4 = 0; UnknownBA4 < 4; UnknownBA4++) {
                            if (gGameData.hasOutfit(UnknownB3C->Unknown46C, UnknownBA4)) {
                                break;
                            }
                        }
                    }
                    if (UnknownBA4 >= 4) {
                        UnknownBA4 = 0;
                    }
                    UnknownB90->Outfit = UnknownBA4;
                    UnknownB90->storeChoice();
                    UnknownB90->Unknown340 = 1;
                    UnknownB90->loadRiderModel();
                    UnknownBB0 = kFalse;
                } else if (UnknownBB0 == 1) {
                    int index = UnknownB90->Outfit;
                    if (buttons & 0x18000C) {
                        gpBXAudio->PlayValueChange();
                    }
                    if (buttons & 0x80004) {
                        UnknownBB8 = 0;
                        index++;
                        UnknownBB4 = gApplication.Unknown6DC + 0x18;
                    } else if (buttons & 0x100008) {
                        UnknownBB4 = 0;
                        index--;
                        UnknownBB8 = gApplication.Unknown6DC + 0x18;
                    }
                    if (index >= 4) {
                        index = 0;
                    } else if (index < 0) {
                        index = 3;
                    }
                    if (UnknownB90->Outfit != index && UnknownB90) {
                        UnknownB90->Outfit = index;
                        UnknownB90->storeChoice();
                        UnknownB90->Unknown340 = 1;
                        UnknownB90->loadRiderModel();
                    }
                }
                break;
            case 0x174:
                if (buttons & 0x880) {
                    if (!isChoiceLocked()) {
                        gpBXAudio->PlayFrontEndSelect();
                        sayEntry(UnknownB3C->Unknown46C);
                        if (!UnknownBB0) {
                            UnknownBA8 = UnknownB90->Board;
                        }
                        UnknownBB0 = UnknownBB0 != 1 ? kTrue : kFalse;
                        cFE3DBoardObject* board = UnknownB90;
                        board->Unknown2F8 = gApplication.Unknown6DC;
                        board->Unknown2FC = board->Unknown2E0;
                        board->Unknown2F4 = kTrue;
                        board->Unknown2F0 = static_cast<tBoardTurn>(1);
                    } else {
                        gpBXAudio->PlayValueLimit();
                    }
                } else if (buttons & 0x120) {
                    gpBXAudio->PlayFrontEndSelect();
                    if (!gGameData.hasBoard(UnknownB3C->Unknown46C, UnknownBA8)) {
                        for (UnknownBA8 = 0; UnknownBA8 < 11; UnknownBA8++) {
                            if (gGameData.hasBoard(UnknownB3C->Unknown46C, UnknownBA8)) {
                                break;
                            }
                        }
                    }
                    if (UnknownBA8 >= 11) {
                        UnknownBA8 = 0;
                    }
                    UnknownB90->Board = static_cast<tBoardChoice>(UnknownBA8);
                    UnknownB90->storeChoice();
                    UnknownB90->loadRiderModel();
                    int rider = gGameData.getRiderId(UnknownB3C->Unknown46C);
                    UnknownBB0 = kFalse;
                    setText(&UnknownBD4, reinterpret_cast<const char*>(courseOf(rider, UnknownB90->Board).Unknown00[0]));
                } else if (UnknownBB0 == 1) {
                    int index = UnknownB90->Board;
                    if (buttons & 0x18000C) {
                        gpBXAudio->PlayValueChange();
                    }
                    if (buttons & 0x80004) {
                        UnknownBB8 = 0;
                        index++;
                        UnknownBB4 = gApplication.Unknown6DC + 0x18;
                    } else if (buttons & 0x100008) {
                        UnknownBB4 = 0;
                        index--;
                        UnknownBB8 = gApplication.Unknown6DC + 0x18;
                    }
                    if (index >= 11) {
                        index = 0;
                    } else if (index < 0) {
                        index = 10;
                    }
                    if (UnknownB90) {
                        if (UnknownB90->Board != index) {
                            UnknownB90->Board = static_cast<tBoardChoice>(index);
                            UnknownB90->loadRiderModel();
                        }
                        UnknownB90->storeChoice();
                        int rider = gGameData.getRiderId(UnknownB3C->Unknown46C);
                        setText(&UnknownBD4, reinterpret_cast<const char*>(courseOf(rider, UnknownB90->Board).Unknown00[0]));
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
    popup->Unknown2C = 0xF;
    popup->Unknown24 = x;
    popup->Unknown28 = y;
}
// Opens the popup for the item under the cursor.
void cFE3DCharCustScreen::openItemPopup()
{
    ASSERT(UnknownBC8 == 0);
    updateRanking();
    if (UnknownBC4) {
        cFE3DPopup17A710* popup = new ("CharCust", 0x80000010) cFE3DPopup17A710(UnknownB3C, this, 0, 0, 0, -0x28, 0xF);
        UnknownBC8 = popup;
        popup->Unknown8 = kFalse;
        showRanking(this);
        return;
    }
    switch (getCursorId(UnknownB3C->Unknown46C)) {
    case 0x173:
    case 0x174:
        UnknownBC8 = new ("CharCust", 0x80000010) cFE3DPopup17A710(UnknownB3C, this, 0, 1, 0, -0x28, 0xF);
        showRanking(this);
        break;
    case 0x175: {
        cFE3DPopup* popup = new ("CharCust", 0x80000010) cFE3DPopup17E728(UnknownB3C, this);
        placePopup(popup, 0x32, -0x32);
        UnknownBC8 = popup;
        hideRanking(this);
        break;
    }
    case 0x172: {
        cFE3DPopup* popup = new ("CharCust", 0x80000010) cFE3DPopup17E6A8(UnknownB3C, this);
        placePopup(popup, 0x32, -0x32);
        UnknownBC8 = popup;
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
    switch (UnknownBD0) {
    case 0: {
        if (UnknownBC0) {
            hideEntries(UnknownB3C->Unknown46C);
            unhighlightEntry(getCursorId(UnknownB3C->Unknown46C), UnknownB3C->Unknown46C);
            showObject(0x13E);
            hideObject(0x141);
            if (UnknownB3C->Unknown46C == 0) {
                hideObject(0x12D);
                showObject(0x140);
            } else {
                hideObject(0x12C);
                showObject(0x13F);
            }
            showObject(0x325);
            UnknownBC0 = kFalse;
        }
        if (!UnknownBC8) {
            openItemPopup();
        }
        int player = UnknownB3C->Unknown46C;
        if (UnknownB90) {
            UnknownB90->updateBoardClip();
        }
        if (UnknownBB0) {
            holdPulseHigh();
            int result = onInput(0);
            if (result) {
                return result;
            }
            break;
        }
        if (UnknownBC4) {
            ASSERT(UnknownBC8);
            int buttons = getInput(player);
            UnknownBC8->input(buttons);
            if (buttons & 0x80004) {
                if (gGameData.raiseStat(player, UnknownBAC)) {
                    gpBXAudio->PlayValueChange();
                } else {
                    gpBXAudio->PlayValueLimit();
                }
            } else if (buttons & 0x100008) {
                if (gGameData.lowerStat(player, UnknownBAC)) {
                    gpBXAudio->PlayValueChange();
                } else {
                    gpBXAudio->PlayValueLimit();
                }
            } else if (buttons & 0x40002) {
                if (++UnknownBAC >= 4) {
                    UnknownBAC = 0;
                }
            } else if (buttons & 0x20001) {
                if (--UnknownBAC < 0) {
                    UnknownBAC = 3;
                }
            } else if (buttons & 0x880) {
                if (!gGameData.getPoints(UnknownB3C->Unknown46C)) {
                    gpBXAudio->PlayFrontEndSelect();
                    gGameData.takeSoundOptions();
                    UnknownBD0 = 1;
                    gGameData.HasUnsavedChanges = 1;
                } else {
                    gpBXAudio->PlayValueLimit();
                }
            }
            return 0;
        }
        if (UnknownBBC) {
            int buttons = getInput(player);
            if (buttons & 0x880) {
                gGameData.resetRider(player);
                UnknownB90->loadChoice();
                UnknownB90->loadRiderModel();
            }
            if (buttons & 0x9A0) {
                gpBXAudio->PlayFrontEndSelect();
                closeMessageBox();
                releasePulse();
                UnknownBBC = 0;
            }
            return 0;
        }
        releasePulse();
        int before = getCursorId(player);
        inputMenu(player);
        int result = cFE3DScreen::process();
        if (getCursorId(player) != before) {
            delete UnknownBC8;
            UnknownBC8 = 0;
            openItemPopup();
        }
        if (result == 4) {
            UnknownB3C->Unknown4F4 = 1;
        }
        return result;
    }
    case 1:
        hideObject(0x325);
        hideRanking(this);
        UnknownBD0 = 2;
        break;
    case 2: {
        int buttons = getInput(UnknownB3C->Unknown46C);
        if (buttons & 0x880) {
            closeMessageBox();
            ASSERT(UnknownBCC == 0);
            UnknownBCC = new ("FEMCOverlay", 0x10) cFE3DMCOverlay(UnknownB3C, this, 1, 1);
            Unknown14 = 1;
            hideObject(0x35B);
            hideObject(0x358);
            hideObject(0x359);
            UnknownBD0 = 3;
        } else if (buttons & 0x120) {
            UnknownBD0 = 4;
        }
        break;
    }
    case 3:
        UnknownBCC->process();
        if (UnknownBCC->Unknown180) {
            UnknownBCC->cleanUp();
            int failed = UnknownBCC->mCanCancel;
            delete UnknownBCC;
            UnknownBCC = 0;
            resetObjectMatrix(0x35A);
            hideObject(0x35A);
            resetObjectMatrix(0x359);
            resetObjectMatrix(0x358);
            resetObjectMatrix(0x35B);
            showObject(0x35B);
            Unknown14 = 0;
            if (failed) {
                UnknownBD0 = 4;
            } else {
                showRanking(this);
                showObject(0x325);
                UnknownBD0 = 0;
            }
        }
        break;
    case 4:
        UnknownBC4 = kFalse;
        gGameData.applyOptions();
        showEntries(UnknownB3C->Unknown46C);
        highlightEntry(getCursorId(UnknownB3C->Unknown46C), UnknownB3C->Unknown46C);
        hideObject(0x13E);
        showObject(0x141);
        if (UnknownB3C->Unknown46C == 0) {
            showObject(0x12D);
            hideObject(0x140);
        } else {
            showObject(0x12C);
            hideObject(0x13F);
        }
        hideObject(0x325);
        releasePulse();
        delete UnknownBC8;
        UnknownBC8 = 0;
        openItemPopup();
        UnknownBD0 = 0;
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
    switch (UnknownBD0) {
    case 0:
    case 1:
    case 4:
        if (UnknownBC8) {
            UnknownBC8->update();
        }
        if (gAnimBankMan.updateStreaming()) {
            cFE3DBoardObject* board = UnknownB90;
            if (board) {
                int i = 1;
                do {
                    if (i == 2) {
                        board->Unknown2C0 = 1;
                    } else {
                        board->Unknown2C0 = 0;
                    }
                    board->draw();
                    board->Unknown2C0 = 0;
                } while (i++ < 2);
            }
        }
        break;
    case 2:
        break;
    case 3:
        if (UnknownBCC) {
            UnknownBCC->updateScreen();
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
    box.setFont(&UnknownB3C->Unknown434);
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
    switch (UnknownBD0) {
    case 0:
    case 1:
    case 2:
    case 4: {
        int player = UnknownB3C->Unknown46C;
        if (UnknownBC8) {
            UnknownBC8->draw(font);
        }
        UnknownB3C->func_001686C0(font);
        gGraphicsMan.SetDrawLayer(0xE);
        switch (getCursorId(player)) {
        case 0x175:
            if (UnknownBB0) {
                float shift =
                    (UnknownB90 ? D_00283E00[UnknownB90->Unknown29C].Z : D_00283E00[7].Z) * 0.5f;
                drawWrappedText("<", -188.0f - shift, 0.0f, 14.0f, 30.0f, 1, UnknownBB8);
                drawWrappedText(">", shift + -188.0f, 0.0f, 14.0f, 30.0f, 0, UnknownBB4);
            }
            break;
        case 0x174:
            if (UnknownBB0) {
                drawWrappedText("<", -146.0f, -45.0f, 14.0f, 30.0f, 1, UnknownBB8);
                drawWrappedText(">", -55.0f, -45.0f, 14.0f, 30.0f, 0, UnknownBB4);
            }
            break;
        }
        gGraphicsMan.SetDrawLayer(0xC);
        UnknownBD4.draw(font, -0x2D, 0x76, 0.8f);
        if (UnknownBD0 == 2) {
            const unsigned short* a = getUnquotedString(0x177);
            const unsigned short* b = getUnquotedString(0x77);
            const unsigned short* c = getUnquotedString(0x78);
            openMessageBox(font, a, b, c, 1);
        }
        if (UnknownBD0 == 4) {
            closeMessageBox();
        }
        break;
    }
    case 3:
        if (UnknownBCC) {
            UnknownBCC->draw(font);
        }
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", getHelpChoice__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
int cFE3DCharCustScreen::getHelpChoice()
{
    if (UnknownBD0 == 3) {
        return 0x63;
    } else if (UnknownBC4) {
        return UnknownBAC;
    } else if (UnknownBB0) {
        switch (getCursorId(UnknownB3C->Unknown46C)) {
        case 0x175:
            return UnknownB90->Outfit;
        case 0x174:
            return UnknownB90->Board;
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
    if (UnknownBC4) {
        return gGameData.getPoints(UnknownB3C->Unknown46C) != 0;
    } else if (UnknownBB0) {
        switch (getCursorId(UnknownB3C->Unknown46C)) {
        case 0x175:
            if (UnknownB3C->Unknown46C == 1) {
                int item = UnknownB90->Outfit;
                if (gGameData.getRiderId(0) == gGameData.getRiderId(1)
                    && item == gGameData.getOutfit(0)) {
                    return 1;
                }
            }
            return gGameData.hasOutfit(UnknownB3C->Unknown46C, UnknownB90->Outfit) ^ 1;
        case 0x174:
            return gGameData.hasBoard(UnknownB3C->Unknown46C, UnknownB90->Board) ^ 1;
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
    D_002C8080.R = 1.0f;
    D_002C8080.G = 0.0758f;
    D_002C8080.B = 0.002f;
    D_002C8070.R = 1.0f;
    D_002C8070.G = 0.4746f;
    D_002C8070.B = 0.0f;
    D_002C8060.R = 1.0f;
    D_002C8060.G = 0.9645f;
    D_002C8060.B = 0.0f;
    D_002C8050.x() = -100.0f;
    D_002C8050.y() = 250.0f;
    D_002C8050.z() = -100.0f;
    D_002C8050.w() = 1.0f;
    D_002C8040.x() = -100.0f;
    D_002C8040.y() = 200.0f;
    D_002C8040.z() = -100.0f;
    D_002C8040.w() = 1.0f;
    D_002C8030.x() = -30.0f;
    D_002C8030.y() = 250.0f;
    D_002C8030.z() = -100.0f;
    D_002C8030.w() = 1.0f;
    D_002C8020.x() = -30.0f;
    D_002C8020.y() = 200.0f;
    D_002C8020.z() = -100.0f;
    D_002C8020.w() = 1.0f;
    D_002C8010.x() = -100.0f;
    D_002C8010.y() = 135.0f;
    D_002C8010.z() = -100.0f;
    D_002C8010.w() = 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_16cFE3DPopup17E6A8);
#ifdef SKIP_ASM
cFE3DPopup17E6A8::~cFE3DPopup17E6A8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_16cFE3DPopup17E728);
#ifdef SKIP_ASM
cFE3DPopup17E728::~cFE3DPopup17E728()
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
    UnknownBB4 = 0;
    UnknownBB8 = gApplication.Unknown6DC + 0x18;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", flashRightArrow__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
void cFE3DCharCustScreen::flashRightArrow()
{
    UnknownBB8 = 0;
    UnknownBB4 = gApplication.Unknown6DC + 0x18;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", isSecondPromptEnabled__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
int cFE3DCharCustScreen::isSecondPromptEnabled()
{
    return UnknownBC4 ^ 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", isRankingHidden__16cFE3DRiderScreen);
#ifdef SKIP_ASM
int cFE3DRiderScreen::isRankingHidden()
{
    return UnknownB50;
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
    return UnknownB90;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_16cFE3DRiderScreen);
#ifdef SKIP_ASM
cFE3DRiderScreen::~cFE3DRiderScreen()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E920__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::func_0017E920()
{
    return Unknown340;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E928__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017E928()
{
    Unknown340 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E938__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017E938()
{
    Unknown340 = 0;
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
int D_00283768[3] = { 794, -1, -1 };

int D_00283778[5] = { 6, 2, 3, 1, -1 };

int D_00283790[4] = { 2, 3, 1, -1 };

int D_002837A0[4] = { 6, 4, 5, -1 };

int D_002837B0[9] = { -1, 772, 773, 774, 773, 774, 780, -1, -1 };

int D_002837D8[33] = {
    405, 824, 785, -1, 403, 823, 787, -1, 397, 855, 781, -1, 400, 822, 784, -1, 401, 832, 786, -1, 398, 821, 783,
    -1, 396, 837, 782, -1, 395, 836, 788, -1, -1,
};

// Each course and its object on the screen.
tFE3DCourse kTrackSelectCourses[8] = {
    { 0, 405 }, { 5, 403 }, { 1, 400 }, { 8, 397 }, { 4, 401 }, { 3, 396 }, { 6, 398 }, { 9, 395 },
};

int D_00283AB8[94] = {
    -11, 0, 273, -999, -11, 1, 272, -999, -11, 2, 274, -999, -11, 3, 478, -999, -11, 4, 479, -999, -11, 5, 480,
    -999, -11, 6, 481, -999, -4, 405, 324, -999, -6, 405, 323, -999, -4, 403, 330, -999, -6, 403, 329, -999, -4,
    397, 342, -999, -6, 397, 341, -999, -4, 400, 336, -999, -6, 400, 335, -999, -4, 401, 348, -999, -6, 401, 347,
    -999, -4, 398, 354, -999, -6, 398, 353, -999, -4, 396, 360, -999, -6, 396, 359, -999, -4, 395, 366, -999, -6,
    395, 365, -999, -999, 0,
};

int D_002838A0[134] = {
    -11, 0, -999, -11, 1, -999, -11, 2, -999, -11, 3, -999, -11, 4, -999, -11, 5, -999, -11, 6, -999, -7, 405, 368,
    320, 303, 367, 319, 303, 369, 321, 303, 370, 322, -999, -7, 403, 368, 326, 303, 367, 325, 303, 369, 327, 303,
    370, 328, -999, -7, 400, 368, 332, 303, 367, 331, 303, 369, 333, 303, 370, 334, -999, -7, 397, 368, 338, 303,
    367, 337, 303, 369, 339, 303, 370, 340, -999, -7, 401, 368, 344, 303, 367, 343, 303, 369, 345, 303, 370, 346,
    -999, -7, 398, 368, 350, 303, 367, 349, 303, 369, 351, 303, 370, 352, -999, -7, 395, 368, 362, 303, 367, 361,
    303, 369, 363, 303, 370, 364, -999, -7, 396, 368, 356, 303, 367, 355, 303, 369, 357, 303, 370, 358, -999, -999,
};

const char* D_00283C60[24] = {
    "HIRO", "KAORI", "JURGEN",
    "MAC", "MOBY", "ZOE",
    "JP", "ELISE", "UNKNOWN",
    "UNKNOWN", "UNKNOWN", "UNKNOWN",
    "UNKNOWN", "UNKNOWN", "UNKNOWN",
    "UNKNOWN", "UNKNOWN", "UNKNOWN",
    "UNKNOWN", "UNKNOWN", "UNKNOWN",
    "UNKNOWN", "UNKNOWN", "UNKNOWN",
};

tBoardCamera D_00283CC0[8] = {
    { -1e+02f, -2.7e+02f, 28.8f, 0.229283f, 0.099831f }, { -1e+02f, -2.4e+02f, 86.4f, 0.219908f, 0.235965f },
    { -1e+02f, -3e+02f, 28.8f, 0.240283f, 0.06318f }, { -1e+02f, -1.7e+02f, 28.8f, 0.213974f, 0.155334f },
    { -1e+02f, -3e+02f, 28.8f, 0.211886f, 0.027223f }, { -1e+02f, -2.8e+02f, 28.8f, 0.201407f, 0.070858f },
    { -1e+02f, -2.4e+02f, 28.8f, 0.218161f, 0.072953f }, { -1.5e+02f, -2.1e+02f, 28.8f, 0.383615f, 0.115888f },
};

tBoardCamera D_00283D60[8] = {
    { -1e+02f, -3.4e+02f, 28.8f, 0.284135f, 0.065624f }, { -1e+02f, -3.4e+02f, 28.8f, 0.285881f, 0.066323f },
    { -1e+02f, -3.4e+02f, 28.8f, 0.284831f, 0.061434f }, { -1e+02f, -3.4e+02f, 28.8f, 0.28169f, 0.091454f },
    { -1e+02f, -3.4e+02f, 28.8f, 0.27868f, 0.033157f }, { -1e+02f, -3.4e+02f, 28.8f, 0.271919f, 0.055151f },
    { -1e+02f, -3.4e+02f, 28.8f, 0.284831f, 0.050264f }, { -1e+02f, -3.4e+02f, 28.8f, 0.283086f, 0.078888f },
};

tUnknown283E00 D_00283E00[8] = {
    { 2.0f, 65.0f, 8e+01f }, { 2.0f, 75.0f, 1.1e+02f }, { 0.0f, 8e+01f, 1.1e+02f }, { 2.0f, 7e+01f, 1.1e+02f },
    { 0.0f, 95.0f, 1.2e+02f }, { 0.0f, 8e+01f, 1.1e+02f }, { 3.0f, 9e+01f, 1.1e+02f }, { 4.0f, 7e+01f, 1.1e+02f },
};

int D_00283E60[10] = { 332, 333, 331, 329, 330, 328, 326, 327, 325, 323 };

int D_00283E88[13] = { 371, 825, -1, 372, 817, -1, 373, 818, -1, 370, 819, -1, -1 };

int D_00283EC0[150] = {
    -3, 371, -11, 0, 418, 447, -999, -3, 371, -11, 1, 416, 447, -999, -3, 371, -11, 2, 419, 447, -999, -3, 371,
    -11, 3, 417, 447, -999, -3, 371, -11, -1, 399, -999, -4, 373, -11, 0, 401, -999, -4, 373, -11, 1, 402, -999,
    -4, 373, -11, 2, 403, -999, -4, 373, -11, 3, 404, -999, -3, 373, -11, -1, 400, -999, -3, 373, 406, -999, -4,
    372, -11, 0, 408, -999, -4, 372, -11, 1, 409, -999, -4, 372, -11, 2, 410, -999, -4, 372, -11, 3, 411, -999, -4,
    372, -11, 4, 412, -999, -4, 372, -11, 5, 413, -999, -4, 372, -11, 6, 414, -999, -4, 372, -11, 7, 415, -999, -4,
    372, -11, 8, 443, -999, -4, 372, -11, 9, 444, -999, -4, 372, -11, 10, 449, -999, -3, 372, -11, -1, 405, -999,
    -3, 372, 407, -999, -3, 370, 450, -999, -999, 0,
};

const char* D_00283C40[8] = {
    "A+", "B+", "AB+",
    "O+", "A-", "B-",
    "AB-", "O-",
};

const char* D_00283C30[4] = {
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
tPlainVector gBoardObjectPlaces0 asm("D_002C8010");
tPlainVector gBoardObjectPlaces1 asm("D_002C8020");
tPlainVector gBoardObjectPlaces2 asm("D_002C8030");
tPlainVector gBoardObjectPlaces3 asm("D_002C8040");
tPlainVector gBoardObjectPlaces4 asm("D_002C8050");
tPlainColour gBoardObjectColour0 asm("D_002C8060");
tPlainColour gBoardObjectColour1 asm("D_002C8070");
tPlainColour gBoardObjectColour2 asm("D_002C8080");
#endif
