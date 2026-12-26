// The movie player ("mpegbuff", "streambuff") and the character select screen (cFE3DCharSelScreen, "CharSel",
// "3DCharObj", vtable 0x2B08B0). SSX Tricky's fe3dstates_character by role.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "render/graphicsman.h"
#include "bxassert.h"
#include "eeasm.h"
#include "fe/fe3dscreen.h"
#include "fe/fe3dmodule.h"
#include "fe/fe3dcharselscreen.h"
#include "fe/fe3dtrackselectscreen.h"
#include "filesys_state.h"
#include "input/padcache.h"
#include "main/gametable.h"
#include "main/loadmodules.h"
#include "render/ps2graphicsman.h"
#include "snd_stream.h"
static int gCheatSequencePos[12];
#include "realmem.h"
#include "input/padcache.h"
#include "main/gametable.h"
#include "main/textids.h"
#include "bx/appman.h"
#include "animation/animbank.h"
#include "render/ps2graphicsman.h"
#include "sound/bxaudio.h"
#include "sound/sndplayopts.h"
#include "snd.h"
#include "string.h"
extern int gMovieSavedDisplayMode; // the display mode the movie screen replaces
static inline void setClearColour(tRGB colour)
{
    gPS2GraphicsMan.ScreenClearColour = static_cast<unsigned int>(colour.R * 255.0f) |
                         (static_cast<unsigned int>(colour.G * 255.0f) << 8) |
                         (static_cast<unsigned int>(colour.B * 255.0f) << 16);
}
extern int gMovieStopped;
extern int gMovieStream;
extern char* gMovieFeedBuffer;
extern char* gMovieFeedUncached;
extern int gCharSelEntries[];
extern int gCharSelHelp[];
struct tFE3DRiderItem { // descriptive name
    int Rider;
    int Item;
};
extern tFE3DRiderItem gRiderChoices[8];
struct tFE3DButtonCode { // descriptive name
    int Code;
    int Buttons[10];
};
extern const tFE3DButtonCode kCheatCodes[];
class cPS2GraphicsMan;
void resetCheatProgress();
void checkMovieSkip();
void drainMovieStream(void* movie);
void uploadMovieFrame(const int* size, int address);
extern "C" {
int feedMovieData(void* stream);
void sceMpegInit(void);
void sceMpegCreate(void* player, void* memory, int size);
void sceMpegAddCallback(void* player, int a, int (*callback)(void*), int b);
int sceMpegIsEnd(void* player);
int sceMpegGetPicture(void* player, int picture, int a);
void sceMpegDelete(void* player);
int sceMpegAddBs(void* stream, const void* data, int size);
}
struct tFE3DRiderMark { // descriptive name
    int Rider;
    int Object;
};
extern tFE3DRiderMark gTrickBookMarks[8];
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", setRGB__11tFE3DColourfff);
#ifdef SKIP_ASM
void tFE3DColour::setRGB(float r, float g, float b)
{
    ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
    A = 1.0f;
    R = r;
    G = g;
    B = b;
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", blankForMovie__Fv);
#ifdef SKIP_ASM
// Clears to black with the filter off, keeping the display mode the movie replaces.
void blankForMovie()
{
    tRGB black(0.0f, 0.0f, 0.0f);
    setClearColour(black);
    gPS2GraphicsMan.FilterEnabled = kFalse;
    gMovieSavedDisplayMode = *reinterpret_cast<int*>(reinterpret_cast<char*>(&gPS2GraphicsMan) + 0x214);
    SetDisplayMode(&gPS2GraphicsMan, 2);
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", restoreAfterMovie__Fv);
#ifdef SKIP_ASM
// The other way: black, the filter back on and the display mode restored.
void restoreAfterMovie()
{
    tRGB black(0.0f, 0.0f, 0.0f);
    setClearColour(black);
    gPS2GraphicsMan.FilterEnabled = kTrue;
    SetDisplayMode(&gPS2GraphicsMan, gMovieSavedDisplayMode);
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", checkMovieSkip__Fv);
#ifdef SKIP_ASM
// Stops the movie when either pad presses a button other than the d-pad.
void checkMovieSkip()
{
    while (gPadCache.GetInputs()) {
        if (gPadCache.GetPad(0)->Buttons & ~(PAD_DPAD_UP | PAD_DPAD_DOWN | PAD_DPAD_RIGHT | PAD_DPAD_LEFT) & 0xFFFF) {
            gMovieStopped = 1;
        }
        if (gPadCache.GetPad(1)->Buttons & ~(PAD_DPAD_UP | PAD_DPAD_DOWN | PAD_DPAD_RIGHT | PAD_DPAD_LEFT) & 0xFFFF) {
            gMovieStopped = 1;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", drainMovieStream__FPv);
#ifdef SKIP_ASM
// Throws away what the stream has ready: the sound, when it is not being played.
void drainMovieStream(void* movie)
{
    int stream = reinterpret_cast<int>(movie);
    void* frame = STREAM_get(stream);
    if (frame) {
        do {
            STREAM_release(stream, frame);
            frame = STREAM_get(stream);
        } while (frame);
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", uploadMovieFrame__FPCii);
#ifdef SKIP_ASM
// Sends a decoded picture to the graphics memory in columns of 16 pixels, at most 640 by 480.
void uploadMovieFrame(const int* size, int address)
{
    int columns = size[0] >> 4;
    int height = size[1];
    if (height > 480) {
        height = 480;
    }
    int rows = size[1] >> 4;
    if (columns > 40) {
        columns = 40;
    }
    for (int i = 0; i < columns; i++) {
        gPS2GraphicsMan.UploadImage(i << 4, 0, 0x10, height, address);
        SYNCTASK_run(0);
        address += rows << 10;
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", feedMovieData);
#ifdef SKIP_ASM
// The decoder's callback for the next piece of picture data: copies it behind the uncached address, padded to 16
// bytes, or MPEG's sequence end code when there is none left. The size it gives is 0x10 less than what it wrote, and
// that is right: sceMpegAddBs adds 4 and rounds up to 16, so the decoder gets all of it.
extern "C" int feedMovieData(void* stream)
{
    void* frame;
    unsigned int start;
    EE_READ_COUNT(start); // timing left from the debug build; the count is never used
    while (!(frame = STREAM_get(gMovieStream))) {
        if (STREAM_isendofstream(gMovieStream)) {
            break;
        }
        SYNCTASK_run(0);
    }
    int total;
    int size;
    if (frame) {
        size = static_cast<int*>(frame)[1];
        total = (size + 7) & -16;
        size -= 8;
        MEM_copy(gMovieFeedUncached, static_cast<char*>(frame) + 8, size);
        for (; size < total; size += 4) {
            *reinterpret_cast<int*>(gMovieFeedUncached + size) = 0;
        }
        STREAM_release(gMovieStream, frame);
    } else {
        total = 0x10;
        unsigned int value = 0xB7010000;
        unsigned int* code = reinterpret_cast<unsigned int*>(gMovieFeedUncached + 0xC);
        for (size = 0xC; size >= 0; size -= 4) {
            *code-- = value;
        }
    }
    sceMpegAddBs(stream, gMovieFeedBuffer, total - 0x10);
    unsigned int end;
    EE_READ_COUNT(end);
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", playMovie__FPCc);
#ifdef SKIP_ASM
// Plays a movie with its sound until it ends or a button is pressed.
int playMovie(const char* name)
{
    void* memory = REAL__MEM_alloc("mpegbuff", 0x152000, mb_default | 0x40);
    int picture = reinterpret_cast<int>(REAL__MEM_alloc("rgbbuff", 0x12C000, mb_default | 0x40));
    void* streamBuffer = REAL__MEM_alloc("streambuff", 0x12C000, mb_default | 0x40);
    char* feed = static_cast<char*>(REAL__MEM_alloc("chunkbuff", 0x32000, mb_default | 0x40));
    gMovieFeedBuffer = feed;
    gMovieFeedUncached = reinterpret_cast<char*>((reinterpret_cast<unsigned int>(feed) & 0xFFFFFFF) | 0x30000000);
    gMovieStream = STREAM_create(2, 2, 2, streamBuffer, 0x12C000);
    int sound = STREAM_taphandle(gMovieStream, 2);
    STREAM_setfilter(gMovieStream, 1, 0xFFFF, 0x4353, 2);
    int file = STREAM_queuefile(gMovieStream, name, 0, 0);
    sceMpegInit();
    SNDPLAYOPTS header;
    SNDREQUESTSTATUS status;
    int player[0x14];
    sceMpegCreate(player, memory, 0x152000);
    sceMpegAddCallback(player, 1, feedMovieData, 0);
    while (STREAM_gettable(gMovieStream) <= 0x63FFF && STREAM_state(gMovieStream) == 1) {
        SYNCTASK_run(0);
    }
    SNDplaysetdef(&header);
    int size = SNDSTRM_overheadtap(3, 0x1E);
    void* soundBuffer = REAL__MEM_alloc("audiobuff", size, mb_default);
    int stream = SNDSTRM_createtap(sound, &header, 3, 0x1E, soundBuffer, size);
    int request;
    if (!STREAM_gettable(sound)) {
        request = -1;
    } else {
        request = SNDSTRM_queuerequestid(stream, 0, file);
    }
    gMovieStopped = 0;
    while (!sceMpegIsEnd(player) && !gMovieStopped) {
        unsigned short start; // 16 bits: with int the second count goes to another register
        unsigned short end;
        EE_READ_COUNT(start); // timing left from the debug build, here and below; the counts are never used
        sceMpegGetPicture(player, picture, 0x4B0);
        EE_READ_COUNT(end);
        uploadMovieFrame(player, picture);
        if (request < 0) {
            drainMovieStream(reinterpret_cast<void*>(sound));
        }
        EE_READ_COUNT(start);
        while (*reinterpret_cast<volatile long*>(0x12001000) & 0x2000) {
            SYNCTASK_run(0);
        }
        EE_READ_COUNT(start);
        movieFlipDisplayBuffers(&gPS2GraphicsMan, 1);
        EE_READ_COUNT(end);
        checkMovieSkip();
    }
    if (request >= 0) {
        do {
            SNDSTRM_requeststatus(request, &status);
            SYNCTASK_run(0);
            checkMovieSkip();
        } while (*reinterpret_cast<int*>(&status) != 3 && !gMovieStopped);
    }
    SNDSTRM_destroy(stream);
    STREAM_destroy(gMovieStream);
    sceMpegDelete(player);
    REAL__MEM_free(soundBuffer);
    REAL__MEM_free(gMovieFeedBuffer);
    REAL__MEM_free(streamBuffer);
    REAL__MEM_free(reinterpret_cast<void*>(picture));
    REAL__MEM_free(memory);
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", movieFlipDisplayBuffers__FP15cPS2GraphicsMani);
#ifdef SKIP_ASM
void movieFlipDisplayBuffers(cPS2GraphicsMan* state, int value)
{
    state->FlipDisplayBuffers(value, 1);
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", resetCheatProgress__Fv);
#ifdef SKIP_ASM
void resetCheatProgress()
{
    for (int i = 11; i >= 0; i--) {
        gCheatSequencePos[i] = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", checkCheatCodes);
#ifdef SKIP_ASM
// Watches the pad for the button codes while the four shoulder buttons are held: gives back the code that was
// completed, 11 for none. Returns whether they are held.
extern "C" int checkCheatCodes(int* code)
{
    *code = kCheat_None;
    cPadDevice* pad = gPadCache.GetPad(0);
    if (pad && pad->Connected) {
        int buttons = pad->Buttons;
        int pressed = buttons & ~pad->LastButtons;
        if ((buttons & PAD_SHOULDERS) == PAD_SHOULDERS) {
            if (pressed & (PAD_DPAD_UP | PAD_DPAD_DOWN | PAD_DPAD_RIGHT | PAD_DPAD_LEFT | PAD_SQUARE | PAD_TRIANGLE | PAD_CIRCLE |
                           PAD_X)) {
                int button = 8;
                if (pressed & PAD_SQUARE) {
                    button = 0;
                } else if (pressed & PAD_TRIANGLE) {
                    button = 1;
                } else if (pressed & PAD_CIRCLE) {
                    button = 2;
                } else if (pressed & PAD_X) {
                    button = 3;
                } else if (pressed & PAD_DPAD_LEFT) {
                    button = 4;
                } else if (pressed & PAD_DPAD_RIGHT) {
                    button = 5;
                } else if (pressed & PAD_DPAD_UP) {
                    button = 6;
                } else if (pressed & PAD_DPAD_DOWN) {
                    button = 7;
                }
                ASSERT(button != 8);
                for (int i = 0; i < 12; i++) {
                    if (kCheatCodes[i].Buttons[gCheatSequencePos[i]] == button) {
                        if (kCheatCodes[i].Buttons[++gCheatSequencePos[i]] == 8) {
                            *code = kCheatCodes[i].Code;
                            resetCheatProgress();
                            gpBXAudio->PlayFrontEndSelect();
                            goto done;
                        }
                    } else {
                        gCheatSequencePos[i] = 0;
                    }
                }
            }
            done:
            return 1;
        }
    }
    resetCheatProgress();
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", toggleCheat__Fi);
#ifdef SKIP_ASM
// Turns a cheat on, or off again. The codes 1, 2, 8 and 9 can be entered as well, but do nothing.
void toggleCheat(int which)
{
    if (which == kCheat_None) {
        return;
    }
    switch (which) {
    case kCheat_UnlockAll:
        gCheatUnlockAll ^= 1;
        break;
    case kCheat_RidersWalk:
        gRidersWalk ^= 1;
        break;
    case kCheat_UnusedFlag:
        gUnusedRiderFlag ^= 1;
        break;
    case kCheat_MaxStats:
        gMaxStats = static_cast<tBool>(gMaxStats ^ 1);
        break;
    case kCheat_ShowTips:
        gShowTrackTips ^= 1;
        break;
    case kCheat_Board:
        gCheatBoard ^= 1;
        gMaxStats = static_cast<tBool>(gMaxStats ^ 1);
        break;
    case kCheat_10:
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", __18cFE3DCharSelScreenP11tFE3DModule);
#ifdef SKIP_ASM
// Points the module's rider loader at its archives and makes the popup with the rider's stats.
cFE3DCharSelScreen::cFE3DCharSelScreen(tFE3DModule* module)
    : cFE3DRiderScreen(module)
{
    State = 0;
    StatsPopup = 0;
    Module->RiderLoader.setArchives(&Module->ModelFile, &Module->TextureFile);
    ScreenId = kFEScreen_CharSelect;
    Board = 0;
    StartFrame = gApplication.TimerTick;
    gCharSelCursor = 0;
    StatsPopup = new ("CharSel", 0x80000010) cFE3DStatsPopup(Module, this, 1, 1, 0, -0x28, 0xF);
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", _$_18cFE3DCharSelScreen);
#ifdef SKIP_ASM
cFE3DCharSelScreen::~cFE3DCharSelScreen()
{
    delete Board;
    delete StatsPopup;
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", setPlayerRider__18cFE3DCharSelScreeniP16cFE3DBoardObject);
#ifdef SKIP_ASM
// Gives the player the rider under the cursor, if that isn't his already, and starts to load the model.
void cFE3DCharSelScreen::setPlayerRider(int player, cFE3DBoardObject* board)
{
    int id = getRiderForObject(getCursorId(player));
    ASSERT(player >= 0);
    if (id != Module->getRiderId(player)) {
        gGameData.setupSlot(player, id);
        updateRanking();
        gCharSelCursor = getEntryIndex(getCursorId(Module->Player), Module->Player);
        board->loadChoice();
        board->loadRiderModel();
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", getRiderForObject__18cFE3DCharSelScreeni);
#ifdef SKIP_ASM
// The rider an entry of the menu stands for, a tGameRider; -1 for any other object.
int cFE3DCharSelScreen::getRiderForObject(int id)
{
    unsigned int result = 0xFFFFFFFF;
    switch (id) {
    case kMenuObject_Rider_Mac:
        result = kRiderMac;
        break;
    case kMenuObject_Rider_Moby:
        result = kRiderMoby;
        break;
    case kMenuObject_Rider_Elise:
        result = kRiderElise;
        break;
    case kMenuObject_Rider_Zoe:
        result = kRiderZoe;
        break;
    case kMenuObject_Rider_Hiro:
        result = kRiderHiro;
        break;
    case kMenuObject_Rider_JP:
        result = kRiderJP;
        break;
    case kMenuObject_Rider_Kaori:
        result = kRiderKaori;
        break;
    case kMenuObject_Rider_Jurgen:
        result = kRiderJurgen;
        break;
    }
    return result;
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", addScreenEntries__18cFE3DCharSelScreen);
#ifdef SKIP_ASM
// Sets the screen up: the board object with the chosen rider, the locked riders hidden and the items of the
// riders' unlocks shown.
void cFE3DCharSelScreen::addScreenEntries()
{
    addObject(0x182, 8);
    addObject(0x181, 8);
    if (Module->Player == 0) {
        addObject(0x12D, 8);
    } else {
        addObject(0x12C, 8);
    }
    addScreenObjects(1, 0xFF);
    int language = gApplication.Language;
    if (language < kLanguageJapanese) if (!(language < 0)) {
        setEntries(gCharSelEntries, Module->Player, -1);
    }
    setHelpLists(0, gCharSelHelp);
    int player = Module->Player;
    int rider = getRiderForObject(getCursorId(player));
    gGameData.setupSlot(player, rider);
    ASSERT(Board == 0);
    Board = new ("3DCharObj", 0x10) cFE3DBoardObject(this, Module->Player);
    addRankingObjects();
    setPlayerRider(Module->Player, Board);
    addHiddenObject(kMenuObject_Locked_Jurgen, 0xC);
    addHiddenObject(kMenuObject_Locked_JP, 0xC);
    addHiddenObject(kMenuObject_Locked_Zoe, 0xC);
    addHiddenObject(kMenuObject_Locked_Hiro, 0xC);
    for (unsigned int i = 0; i < 8; i++) {
        if (!gGameData.isRiderOpen(gRiderChoices[i].Rider)) {
            int object = -1;
            switch (gRiderChoices[i].Item) {
            case kMenuObject_Rider_Jurgen:
                object = kMenuObject_Locked_Jurgen;
                break;
            case kMenuObject_Rider_JP:
                object = kMenuObject_Locked_JP;
                break;
            case kMenuObject_Rider_Hiro:
                object = kMenuObject_Locked_Hiro;
                break;
            case kMenuObject_Rider_Zoe:
                object = kMenuObject_Locked_Zoe;
                break;
            }
            if (object >= 0) {
                showObject(object);
                dimObject(gRiderChoices[i].Item);
                hideObject(gRiderChoices[i].Item);
            }
        }
    }
    showRanking(this);
    for (unsigned int j = 0; j < 8; j++) {
        if (gGameData.Careers[gTrickBookMarks[j].Rider].TrickBook.IsComplete) {
            addObject(gTrickBookMarks[j].Object, 9);
        } else {
            addHiddenObject(gTrickBookMarks[j].Object, 9);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", process__18cFE3DCharSelScreen);
#ifdef SKIP_ASM
// The screen's input: choosing a rider waits for the board object's animations, then leaves; returns the menu's
// answer.
int cFE3DCharSelScreen::process()
{
    cFE3DScreen::process();
    cFE3DBoardObject* board = Board;
    if (board) {
        setPlayerRider(Module->Player, board);
        board->updateRider();
        int buttons = getInput(Module->Player);
        if (State == 1) {
            if (board->isClipFinished()) {
                board->playStateClip();
                State = 2;
            }
            if (buttons & (PAD_X | PAD_START)) {
                Module->stopCharacterSound();
                Module->FadesToWhite = 1;
                return kFEAnswer_Forward;
            }
            return kFEAnswer_None;
        }
        if (State == 2) {
            if (board->isClipFinished() || (buttons & (PAD_X | PAD_START))) {
                Module->stopCharacterSound();
                Module->FadesToWhite = 1;
                return kFEAnswer_Forward;
            }
            return kFEAnswer_None;
        }
    }
    int buttons = inputMenu(Module->Player);
    gCharSelCursor = getEntryIndex(getCursorId(Module->Player), Module->Player);
    if (buttons & (PAD_X | PAD_START)) {
        for (unsigned int i = 0; i < 8; i++) {
            if (getCursorId(Module->Player) != gRiderChoices[i].Item) {
                continue;
            }
            if (gGameData.isRiderOpen(gRiderChoices[i].Rider)) {
                gpBXAudio->PlayFrontEndSelect();
                IsPulseHeld = kTrue;
                int entry = Module->Player;
                IsPulseHeldHigh = 1;
                sayEntry(entry);
                int player = Module->Player;
                ASSERT(player < 2);
                Module->HasChosenRider[player] = 1;
                int screen;
                int value;
                Module->getNextScreen(&screen, &value);
                changeScreen(screen, value);
                ASSERT(board);
                if (!board || board->isRiderModelLoaded() != 1) {
                    Module->FadesToWhite = 1;
                    return kFEAnswer_Forward;
                }
                State = 1;
            } else {
                gpBXAudio->PlayValueLimit();
            }
        }
    } else if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
        gpBXAudio->PlayFrontEndSelect();
        int player = Module->Player;
        ASSERT(player < 2);
        Module->Unknown474[player] = 0;
        Module->stopCharacterSound();
        return kFEAnswer_Back;
    } else if (buttons & PAD_SQUARE) {
        gpBXAudio->PlayFrontEndSelect();
        Module->stopCharacterSound();
        changeScreen(kFEScreen_Options, -1);
        Module->FadesToWhite = 1;
        return kFEAnswer_Forward;
    }
    return kFEAnswer_None;
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", drawModels__18cFE3DCharSelScreen);
#ifdef SKIP_ASM
// Draws the scene and, once the animation banks have been read, the rider in two passes (cFE3DRiderScreen::drawRider).
void cFE3DCharSelScreen::drawModels()
{
    cFE3DScreen::drawModels();
    if (gAnimBankMan.updateStreaming()) {
        cFE3DBoardObject* view = Board;
        if (view) {
            int i = 1;
            do {
                if (i == 2) {
                    view->IsLockedPass = 1;
                } else {
                    view->IsLockedPass = 0;
                }
                view->draw();
                view->IsLockedPass = 0;
            } while (i++ < 2);
        }
    }
    StatsPopup->update();
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", draw__18cFE3DCharSelScreenP5cFont);
#ifdef SKIP_ASM
void cFE3DCharSelScreen::draw(cFont* font)
{
    cFE3DRiderScreen::draw(font);
    Module->func_001686C0(font);
    StatsPopup->draw(font);
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", isChoiceLocked__18cFE3DCharSelScreen);
#ifdef SKIP_ASM
int cFE3DCharSelScreen::isChoiceLocked()
{
    int flags = getCursorObject(Module->Player)->Flags & 8;
    return flags != 0;
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", animate__18cFE3DCharSelScreen);
#ifdef SKIP_ASM
// Pulses the marks of the complete trick books: their opacity, and the size of the chosen rider's.
void cFE3DCharSelScreen::animate()
{
    cFE3DScreen::animate();
    if (isInTweenWindow(0.0f, 4.0f, 0.0f)) {
        float value;
        float period;
        getTweenTime(&value, &period);
        shiftTweenTime(0.0f, 4.0f);
        float alpha = (PulseScale - 1.0f) * 0.5f * 5.5f + 0.5f;
        int selected = getRiderForObject(getCursorId(Module->Player));
        for (unsigned int i = 0; i < 8; i++) {
            int object = gTrickBookMarks[i].Object;
            if (isObjectShown(object)) {
                resetObjectMatrix(object);
                if (selected == gTrickBookMarks[i].Rider) {
                    scaleObject(object, PulseScale);
                }
                setObjectAlpha(object, alpha);
            }
        }
        restoreTweenTime(value, period);
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharselscreen", _GLOBAL_$I$setRGB__11tFE3DColourfff);

INCLUDE_ASM("fe/fe3dcharselscreen", isSecondPromptEnabled__18cFE3DCharSelScreen);
#ifdef SKIP_ASM
int cFE3DCharSelScreen::isSecondPromptEnabled()
{
    return State == 0;
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
int gCharSelEntries[26] = {
    kMenuObject_Rider_Mac, 853, kMenuObject_None,
    kMenuObject_Rider_Moby, 852, kMenuObject_None,
    kMenuObject_Rider_Elise, 848, kMenuObject_None,
    kMenuObject_Rider_Kaori, 851, kMenuObject_None,
    kMenuObject_Rider_Jurgen, 847, kMenuObject_None,
    kMenuObject_Rider_JP, 850, kMenuObject_None,
    kMenuObject_Rider_Zoe, 849, kMenuObject_None,
    kMenuObject_Rider_Hiro, 854, kMenuObject_None,
    kMenuObject_None,
    0,
};

tFE3DRiderItem gRiderChoices[8] = {
    { kRiderMac, kMenuObject_Rider_Mac },
    { kRiderMoby, kMenuObject_Rider_Moby },
    { kRiderElise, kMenuObject_Rider_Elise },
    { kRiderZoe, kMenuObject_Rider_Zoe },
    { kRiderHiro, kMenuObject_Rider_Hiro },
    { kRiderJP, kMenuObject_Rider_JP },
    { kRiderKaori, kMenuObject_Rider_Kaori },
    { kRiderJurgen, kMenuObject_Rider_Jurgen },
};

// The objects beside the riders whose trick book is complete.
tFE3DRiderMark gTrickBookMarks[8] = {
    { kRiderKaori, 282 },
    { kRiderMoby, 284 },
    { kRiderElise, 283 },
    { kRiderMac, 285 },
    { kRiderJurgen, 281 },
    { kRiderJP, 280 },
    { kRiderZoe, 279 },
    { kRiderHiro, 278 },
};

int gCharSelHelp[49] = {
    kHelp_IfEntry, kMenuObject_Rider_Kaori, kFEHelp_Kaori, kHelp_End,
    kHelp_IfEntry, kMenuObject_Rider_Moby, kFEHelp_Moby, kHelp_End,
    kHelp_IfEntry, kMenuObject_Rider_Elise, kFEHelp_Elise, kHelp_End,
    kHelp_IfEntry, kMenuObject_Rider_Mac, kFEHelp_Mac, kHelp_End,
    kHelp_IfLocked, kMenuObject_Rider_Jurgen, kFEHelp_UnlockJurgen, kHelp_End,
    kHelp_IfLocked, kMenuObject_Rider_JP, kFEHelp_UnlockJP, kHelp_End,
    kHelp_IfLocked, kMenuObject_Rider_Zoe, kFEHelp_UnlockZoe, kHelp_End,
    kHelp_IfLocked, kMenuObject_Rider_Hiro, kFEHelp_UnlockHiro, kHelp_End,
    kHelp_IfOpen, kMenuObject_Rider_Jurgen, kFEHelp_Jurgen, kHelp_End,
    kHelp_IfOpen, kMenuObject_Rider_JP, kFEHelp_JP, kHelp_End,
    kHelp_IfOpen, kMenuObject_Rider_Zoe, kFEHelp_Zoe, kHelp_End,
    kHelp_IfOpen, kMenuObject_Rider_Hiro, kFEHelp_Hiro, kHelp_End,
    kHelp_End,
};
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int gCharSelCursor = 0;
int gMovieStream;
char* gMovieFeedBuffer;
char* gMovieFeedUncached;
int gMovieStopped;
int gMovieSavedDisplayMode;
// The button codes: the buttons to press in turn, ended by 8.
extern const tFE3DButtonCode kCheatCodes[12] = {
    { 0, { 7, 4, 6, 5, 3, 2, 1, 0, 8, 0 } },
    { 1, { 2, 2, 2, 2, 0, 0, 0, 0, 8, 0 } },
    { 2, { 3, 1, 3, 1, 3, 1, 3, 1, 8, 0 } },
    { 3, { 0, 1, 2, 3, 0, 1, 2, 3, 8, 0 } },
    { 4, { 3, 3, 3, 3, 3, 3, 3, 3, 8, 0 } },
    { 6, { 3, 3, 3, 3, 3, 3, 3, 0, 8, 0 } },
    { 5, { 2, 3, 2, 3, 2, 3, 2, 3, 8, 0 } },
    { 7, { 2, 2, 2, 2, 2, 3, 1, 0, 8, 0 } },
    { 8, { 3, 3, 3, 3, 3, 3, 3, 2, 8, 0 } },
    { 9, { 3, 3, 3, 3, 3, 3, 3, 1, 8, 0 } },
    { 10, { 3, 3, 3, 3, 1, 1, 1, 1, 8, 0 } },
    { 11, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
};
#endif
