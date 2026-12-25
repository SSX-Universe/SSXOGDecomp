// The movie player ("mpegbuff", "streambuff") and the character select screen (cFE3DCharSelScreen, "CharSel",
// "3DCharObj", vtable 0x2B08B0). SSX Tricky's fe3dstates_character by role.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "render/unknown295e90.h"
#include "bxassert.h"
#include "eeasm.h"
#include "fe/fe3dscreen.h"
#include "fe/fe3dmodule.h"
extern "C" void* STREAM_get(void* movie);
extern "C" void STREAM_release(void* movie, void* frame);
extern int gCheatSequencePos[12];
#include "realmem.h"
#include "input/padcache.h"
#include "main/gametable.h"
#include "bx/appman.h"
#include "animation/animbank.h"
extern cGameData gGameData;
#include "render/ps2graphicsman.h"
#include "sound/bxaudio.h"
#include "sound/sndplayopts.h"
#include "snd.h"
#include "string.h"
extern int gMovieSavedDisplayMode; // the display mode the movie screen replaces
extern "C" void SetDisplayMode(cPS2GraphicsMan* graphics, int index);
static inline void setClearColour(tRGB colour)
{
    D_002913B0.ScreenClearColour = static_cast<unsigned int>(colour.B * 255.0f) << 16;
}
extern cPadCache gPadCache;
extern int gMovieStopped;
extern int gCheatUnlockAll;
extern int D_002C4668;
extern int D_002C466C;
extern int D_002C4670;
extern int D_002C4674;
extern int gShowTrackTips;
extern int mb_default;
extern void* gMovieStream;
extern char* gMovieFeedBuffer;
extern char* gMovieFeedUncached;
extern int D_002C4910;
extern cBXAudio* gpBXAudio;
extern char D_002B05E0[];
extern char D_002C48F8[];
extern char D_002B05F0[];
extern char D_002B0600[];
extern char D_002B0610[];
extern int D_00280F38[];
extern int D_00281020[];
struct tFE3DRiderItem { // descriptive name
    int Rider;
    int Item;
};
extern tFE3DRiderItem D_00280FA0[8];
struct tFE3DButtonCode { // descriptive name
    int Code;
    int Buttons[10];
};
extern const tFE3DButtonCode D_002B0660[];
class cPS2GraphicsMan;
void resetCheatProgress();
void func_001712C0(cPS2GraphicsMan* state, int value);
void checkMovieSkip();
void drainMovieStream(void* movie);
void uploadMovieFrame(const int* size, int address);
void showRanking(cFE3DRiderScreen* screen);
extern "C" {
int feedMovieData(void* stream);
int STREAM_isendofstream(void* movie);
void* STREAM_create(int a, int b, int c, void* buffer, int size);
void* STREAM_taphandle(void* movie, int a);
void STREAM_setfilter(void* movie, int a, int b, int c, int d);
int STREAM_queuefile(void* movie, const char* name, int a, int b);
void func_0024A290(void);
void func_0024A2E0(void* player, void* memory, int size);
void func_0024A740(void* player, int a, int (*callback)(void*), int b);
int STREAM_gettable(void* movie);
int STREAM_state(void* movie);
int func_0024A678(void* player);
void func_0024A560(void* player, int picture, int a);
void STREAM_destroy(void* movie);
void func_0024A520(void* player);
void func_0024A528(void* stream, const void* data, int size);
}
struct tFE3DSlot { // descriptive name
    int Id;
    int Object;
};
extern tFE3DSlot D_00280FE0[8];
extern "C" int SYNCTASK_run(int mode);
void getTweenTime(float* value, float* period);
void restoreTweenTime(float value, float period);
void shiftTweenTime(float delta, float period);
bool isInTweenWindow(float x, float length, float rate);
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", setRGB__11tFE3DColourfff);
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

INCLUDE_ASM("_Unknown/tu_00170B68", blankForMovie__Fv);
#ifdef SKIP_ASM
// 48.3%: checked against the assembly; retail builds the black colour on the stack and converts it with fptoui;
// ours folds that away
// Clears to black with the filter off, keeping the display mode the movie replaces.
void blankForMovie()
{
    setClearColour(tRGB(0.0f, 0.0f, 0.0f));
    D_002913B0.FilterEnabled = 0;
    gMovieSavedDisplayMode = *reinterpret_cast<int*>(reinterpret_cast<char*>(&D_002913B0) + 0x214);
    SetDisplayMode(&D_002913B0, 2);
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", restoreAfterMovie__Fv);
#ifdef SKIP_ASM
// 26.7%: checked against the assembly; as above: retail converts the black colour with fptoui; ours folds it away
// The other way: black, the filter back on and the display mode restored.
void restoreAfterMovie()
{
    setClearColour(tRGB(0.0f, 0.0f, 0.0f));
    D_002913B0.FilterEnabled = 1;
    SetDisplayMode(&D_002913B0, gMovieSavedDisplayMode);
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", checkMovieSkip__Fv);
#ifdef SKIP_ASM
void checkMovieSkip()
{
    while (gPadCache.GetInputs()) {
        if (gPadCache.GetPad(0)->Buttons & 0xFFF0) {
            gMovieStopped = 1;
        }
        if (gPadCache.GetPad(1)->Buttons & 0xFFF0) {
            gMovieStopped = 1;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", drainMovieStream__FPv);
#ifdef SKIP_ASM
void drainMovieStream(void* movie)
{
    void* frame = STREAM_get(movie);
    if (frame) {
        do {
            STREAM_release(movie, frame);
            frame = STREAM_get(movie);
        } while (frame);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", uploadMovieFrame__FPCii);
#ifdef SKIP_ASM
// 88.1%: checked against the assembly; the same loop; the saved registers differ
void uploadMovieFrame(const int* size, int address)
{
    int width = size[0];
    int height = size[1];
    int columns = width >> 4;
    int step = (height >> 4) << 10;
    if (columns > 40) {
        columns = 40;
    }
    if (height > 480) {
        height = 480;
    }
    for (int i = 0; i < columns; i++) {
        D_002913B0.UploadImage(i << 4, 0, 0x10, height, address);
        SYNCTASK_run(0);
        address += step;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", feedMovieData);
#ifdef SKIP_ASM
// 99.8%: the last count is read into v1; ours into v0.
// The decoder's callback for the next piece of picture data: copies it behind the uncached address, padded to 16
// bytes, or MPEG's sequence end code when there is none left.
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
    func_0024A528(stream, gMovieFeedBuffer, total - 0x10);
    unsigned int end;
    EE_READ_COUNT(end);
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", playMovie__FPCc);
#ifdef SKIP_ASM
// 99.9%: the count after the decode is read into v1; ours into v0.
// Plays a movie with its sound until it ends or a button is pressed.
int playMovie(const char* name)
{
    void* memory = REAL__MEM_alloc(D_002B05E0, 0x152000, mb_default | 0x40);
    int picture = reinterpret_cast<int>(REAL__MEM_alloc(D_002C48F8, 0x12C000, mb_default | 0x40));
    void* streamBuffer = REAL__MEM_alloc(D_002B05F0, 0x12C000, mb_default | 0x40);
    char* feed = static_cast<char*>(REAL__MEM_alloc(D_002B0600, 0x32000, mb_default | 0x40));
    gMovieFeedBuffer = feed;
    gMovieFeedUncached = reinterpret_cast<char*>((reinterpret_cast<unsigned int>(feed) & 0xFFFFFFF) | 0x30000000);
    gMovieStream = STREAM_create(2, 2, 2, streamBuffer, 0x12C000);
    void* sound = STREAM_taphandle(gMovieStream, 2);
    STREAM_setfilter(gMovieStream, 1, 0xFFFF, 0x4353, 2);
    int file = STREAM_queuefile(gMovieStream, name, 0, 0);
    func_0024A290();
    SNDPLAYOPTS header;
    SNDREQUESTSTATUS status;
    int player[0x14];
    func_0024A2E0(player, memory, 0x152000);
    func_0024A740(player, 1, feedMovieData, 0);
    while (STREAM_gettable(gMovieStream) <= 0x63FFF && STREAM_state(gMovieStream) == 1) {
        SYNCTASK_run(0);
    }
    SNDplaysetdef(&header);
    int size = SNDSTRM_overheadtap(3, 0x1E);
    void* soundBuffer = REAL__MEM_alloc(D_002B0610, size, mb_default);
    int stream = SNDSTRM_createtap(reinterpret_cast<int>(sound), &header, 3, 0x1E, soundBuffer, size);
    int request;
    if (!STREAM_gettable(sound)) {
        request = -1;
    } else {
        request = SNDSTRM_queuerequestid(stream, 0, file);
    }
    gMovieStopped = 0;
    while (!func_0024A678(player) && !gMovieStopped) {
        unsigned int start;
        unsigned int end;
        EE_READ_COUNT(start); // timing left from the debug build, here and below; the counts are never used
        func_0024A560(player, picture, 0x4B0);
        EE_READ_COUNT(end);
        uploadMovieFrame(player, picture);
        if (request < 0) {
            drainMovieStream(sound);
        }
        EE_READ_COUNT(start);
        while (*reinterpret_cast<volatile long*>(0x12001000) & 0x2000) {
            SYNCTASK_run(0);
        }
        EE_READ_COUNT(start);
        func_001712C0(&D_002913B0, 1);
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
    func_0024A520(player);
    REAL__MEM_free(soundBuffer);
    REAL__MEM_free(gMovieFeedBuffer);
    REAL__MEM_free(streamBuffer);
    REAL__MEM_free(reinterpret_cast<void*>(picture));
    REAL__MEM_free(memory);
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_001712C0__FP15cPS2GraphicsMani);
#ifdef SKIP_ASM
void func_001712C0(cPS2GraphicsMan* state, int value)
{
    state->FlipDisplayBuffers(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", resetCheatProgress__Fv);
#ifdef SKIP_ASM
void resetCheatProgress()
{
    for (int i = 11; i >= 0; i--) {
        gCheatSequencePos[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", checkCheatCodes);
#ifdef SKIP_ASM
// 72.64%: checked against the assembly; how the code table is walked differs; agrees with retail when run (100 trials, 76% covered)
// Watches the pad for the button codes while the two shoulder pairs are held: gives back the code that was
// completed, 11 for none. Returns false without a controller.
extern "C" int checkCheatCodes(int* code)
{
    *code = 11;
    cPadDevice* pad = gPadCache.GetPad(0);
    if (!pad || !pad->Connected || (pad->Buttons & 0x3600) != 0x3600) {
        resetCheatProgress();
        return 0;
    }
    int pressed = pad->Buttons & ~pad->LastButtons;
    if (pressed & 0x87F) {
        int button;
        if (pressed & 0x10) {
            button = 0;
        } else if (pressed & 0x20) {
            button = 1;
        } else if (pressed & 0x40) {
            button = 2;
        } else if (pressed & 0x800) {
            button = 3;
        } else if (pressed & 8) {
            button = 4;
        } else if (pressed & 4) {
            button = 5;
        } else if (pressed & 1) {
            button = 6;
        } else if (pressed & 2) {
            button = 7;
        } else {
            button = 8;
        }
        ASSERT(button != 8);
        for (int i = 0; i < 12; i++) {
            if (D_002B0660[i].Buttons[gCheatSequencePos[i]] == button) {
                if (D_002B0660[i].Buttons[++gCheatSequencePos[i]] == 8) {
                    *code = D_002B0660[i].Code;
                    resetCheatProgress();
                    gpBXAudio->PlayFrontEndSelect();
                    return 1;
                }
            } else {
                gCheatSequencePos[i] = 0;
            }
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", toggleCheat__Fi);
#ifdef SKIP_ASM
void toggleCheat(int which)
{
    if (which == 11) {
        return;
    }
    switch (which) {
    case 0:
        gCheatUnlockAll ^= 1;
        break;
    case 3:
        D_002C4668 ^= 1;
        break;
    case 4:
        D_002C466C ^= 1;
        break;
    case 6:
        D_002C4670 ^= 1;
        break;
    case 5:
        gShowTrackTips ^= 1;
        break;
    case 7:
        D_002C4674 ^= 1;
        D_002C4670 ^= 1;
        break;
    case 10:
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", __18cFE3DCharSelScreenP11tFE3DModule);
#ifdef SKIP_ASM
// 89.2%: checked against the assembly; same stores and calls; code layout and registers differ
cFE3DCharSelScreen::cFE3DCharSelScreen(tFE3DModule* module)
    : cFE3DRiderScreen(module)
{
    UnknownBA0 = 0;
    UnknownBA4 = 0;
    UnknownB3C->Unknown40.setFileManagers(&UnknownB3C->Unknown10, &UnknownB3C->Unknown28);
    UnknownB38 = 4;
    UnknownB90 = 0;
    UnknownBA8 = D_002852F8.Unknown6DC;
    D_002C4910 = 0;
    UnknownBA4 = new ("CharSel", 0x80000010) cFE3DPopup17A710(UnknownB3C, this, 1, 1, 0, -0x28, 0xF);
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", _$_18cFE3DCharSelScreen);
#ifdef SKIP_ASM
cFE3DCharSelScreen::~cFE3DCharSelScreen()
{
    delete UnknownB90;
    delete UnknownBA4;
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", setPlayerRider__18cFE3DCharSelScreeniP16cFE3DBoardObject);
#ifdef SKIP_ASM
// 94.8%: checked against the assembly; register assignment differs
void cFE3DCharSelScreen::setPlayerRider(int player, cFE3DBoardObject* board)
{
    int id = getRiderForObject(getCursorId(player));
    if (id != UnknownB3C->getRiderId(player)) {
        gGameData.setupSlot(player, id);
        updateRanking();
        D_002C4910 = getEntryIndex(getCursorId(UnknownB3C->Unknown46C), UnknownB3C->Unknown46C);
        board->loadChoice();
        board->loadRiderModel();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", getRiderForObject__18cFE3DCharSelScreeni);
#ifdef SKIP_ASM
int cFE3DCharSelScreen::getRiderForObject(int id)
{
    unsigned int result = 0xFFFFFFFF;
    switch (id) {
    case 0x180:
        result = 3;
        break;
    case 0x17F:
        result = 4;
        break;
    case 0x17E:
        result = 7;
        break;
    case 0x17D:
        result = 5;
        break;
    case 0x17C:
        result = 0;
        break;
    case 0x17B:
        result = 6;
        break;
    case 0x17A:
        result = 1;
        break;
    case 0x179:
        result = 2;
        break;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", addScreenEntries__18cFE3DCharSelScreen);
#ifdef SKIP_ASM
// 93.6%: checked against the assembly; registers and two reloads
// Sets the screen up: the board object with the chosen rider, the locked riders hidden and the items of the
// riders' unlocks shown.
void cFE3DCharSelScreen::addScreenEntries()
{
    addObject(0x182, 8);
    addObject(0x181, 8);
    if (UnknownB3C->Unknown46C == 0) {
        addObject(0x12D, 8);
    } else {
        addObject(0x12C, 8);
    }
    addScreenObjects(1, 0xFF);
    int players = *reinterpret_cast<int*>(reinterpret_cast<char*>(&D_002852F8) + 0x10);
    if (players < 4 && players >= 0) {
        setEntries(D_00280F38, UnknownB3C->Unknown46C, -1);
    }
    UnknownB28 = 0;
    UnknownB2C = D_00281020;
    int player = UnknownB3C->Unknown46C;
    gGameData.setupSlot(player, getRiderForObject(getCursorId(player)));
    UnknownB90 = new ("3DCharObj", 0x10) cFE3DBoardObject(this, UnknownB3C->Unknown46C);
    addRankingObjects();
    setPlayerRider(UnknownB3C->Unknown46C, UnknownB90);
    addHiddenObject(0x178, 0xC);
    addHiddenObject(0x176, 0xC);
    addHiddenObject(0x177, 0xC);
    addHiddenObject(0x131, 0xC);
    for (unsigned int i = 0; i < 8; i++) {
        if (!gGameData.isRiderOpen(D_00280FA0[i].Rider)) {
            int object = -1;
            switch (D_00280FA0[i].Item) {
            case 0x179:
                object = 0x178;
                break;
            case 0x17B:
                object = 0x176;
                break;
            case 0x17C:
                object = 0x131;
                break;
            case 0x17D:
                object = 0x177;
                break;
            }
            if (object >= 0) {
                showObject(object);
                dimObject(D_00280FA0[i].Item);
                hideObject(D_00280FA0[i].Item);
            }
        }
    }
    showRanking(this);
    for (unsigned int j = 0; j < 8; j++) {
        if (*reinterpret_cast<int*>(reinterpret_cast<char*>(&gGameData) + 0xF8 + D_00280FE0[j].Id * 0xC4)) {
            addObject(D_00280FE0[j].Object, 9);
        } else {
            addHiddenObject(D_00280FE0[j].Object, 9);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", process__18cFE3DCharSelScreen);
#ifdef SKIP_ASM
// 92.58%: checked against the assembly; the behaviour is the same; registers and the loop over the riders
// The screen's input: choosing a rider waits for the board object's animations, then leaves; returns the menu's
// answer.
int cFE3DCharSelScreen::process()
{
    cFE3DScreen::process();
    cFE3DBoardObject* board = UnknownB90;
    if (board) {
        setPlayerRider(UnknownB3C->Unknown46C, board);
        board->updateBoardClip();
        int buttons = getInput(UnknownB3C->Unknown46C);
        if (UnknownBA0 == 1) {
            if (board->isClipFinished()) {
                board->playStateClip();
                UnknownBA0 = 2;
            }
            if (buttons & 0x880) {
                UnknownB3C->func_00168030();
                UnknownB3C->Unknown4F4 = 1;
                return 4;
            }
            return 0;
        }
        if (UnknownBA0 == 2) {
            if (board->isClipFinished() || (buttons & 0x880)) {
                UnknownB3C->func_00168030();
                UnknownB3C->Unknown4F4 = 1;
                return 4;
            }
            return 0;
        }
    }
    int buttons = inputMenu(UnknownB3C->Unknown46C);
    D_002C4910 = getEntryIndex(getCursorId(UnknownB3C->Unknown46C), UnknownB3C->Unknown46C);
    if (buttons & 0x880) {
        for (unsigned int i = 0; i < 8; i++) {
            if (getCursorId(UnknownB3C->Unknown46C) != D_00280FA0[i].Item) {
                continue;
            }
            if (gGameData.isRiderOpen(D_00280FA0[i].Rider)) {
                gpBXAudio->PlayFrontEndSelect();
                UnknownB30 = 1;
                sayEntry(UnknownB3C->Unknown46C);
                UnknownB34 = 1;
                int player = UnknownB3C->Unknown46C;
                ASSERT(player < 2);
                UnknownB3C->Unknown47C[player] = 1;
                int screen;
                int value;
                UnknownB3C->getNextScreen(&screen, &value);
                changeScreen(screen, value);
                if (!board || board->isRiderModelLoaded() != 1) {
                    UnknownB3C->Unknown4F4 = 1;
                    return 4;
                }
                UnknownBA0 = 1;
            } else {
                gpBXAudio->PlayValueLimit();
            }
        }
    } else if (buttons & 0x120) {
        gpBXAudio->PlayFrontEndSelect();
        int player = UnknownB3C->Unknown46C;
        ASSERT(player < 2);
        UnknownB3C->Unknown474[player] = 0;
        UnknownB3C->func_00168030();
        return 3;
    } else if (buttons & 0x10) {
        gpBXAudio->PlayFrontEndSelect();
        UnknownB3C->func_00168030();
        changeScreen(7, -1);
        UnknownB3C->Unknown4F4 = 1;
        return 4;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", update__18cFE3DCharSelScreen);
#ifdef SKIP_ASM
// Updates the screen; while the gallery's banks are loading, keeps the model views' poses going.
void cFE3DCharSelScreen::update()
{
    cFE3DScreen::update();
    if (gAnimBankMan.updateStreaming()) {
        cFE3DBoardObject* view = UnknownB90;
        if (view) {
            int i = 1;
            do {
                if (i == 2) {
                    view->Unknown2C0 = 1;
                } else {
                    view->Unknown2C0 = 0;
                }
                view->draw();
                view->Unknown2C0 = 0;
            } while (i++ < 2);
        }
    }
    UnknownBA4->update();
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", draw__18cFE3DCharSelScreenP5cFont);
#ifdef SKIP_ASM
void cFE3DCharSelScreen::draw(cFont* font)
{
    cFE3DRiderScreen::draw(font);
    UnknownB3C->func_001686C0(font);
    UnknownBA4->draw(font);
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", isChoiceLocked__18cFE3DCharSelScreen);
#ifdef SKIP_ASM
int cFE3DCharSelScreen::isChoiceLocked()
{
    int flags = getCursorObject(UnknownB3C->Unknown46C)->Flags & 8;
    return flags != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", animate__18cFE3DCharSelScreen);
#ifdef SKIP_ASM
void cFE3DCharSelScreen::animate()
{
    cFE3DScreen::animate();
    if (isInTweenWindow(0.0f, 4.0f, 0.0f)) {
        float value;
        float period;
        getTweenTime(&value, &period);
        shiftTweenTime(0.0f, 4.0f);
        float alpha = (UnknownC - 1.0f) * 0.5f * 5.5f + 0.5f;
        int selected = getRiderForObject(getCursorId(UnknownB3C->Unknown46C));
        for (unsigned int i = 0; i < 8; i++) {
            int object = D_00280FE0[i].Object;
            if (isObjectShown(object)) {
                resetObjectMatrix(object);
                if (selected == D_00280FE0[i].Id) {
                    scaleObject(object, UnknownC);
                }
                setObjectAlpha(object, alpha);
            }
        }
        restoreTweenTime(value, period);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", _GLOBAL_$I$setRGB__11tFE3DColourfff);

INCLUDE_ASM("_Unknown/tu_00170B68", isSecondPromptEnabled__18cFE3DCharSelScreen);
#ifdef SKIP_ASM
int cFE3DCharSelScreen::isSecondPromptEnabled()
{
    return UnknownBA0 == 0;
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
int D_00280F38[26] = {
    384, 853, -1, 383, 852, -1, 382, 848, -1, 378, 851, -1, 377, 847, -1, 379, 850, -1, 381, 849, -1, 380, 854, -1,
    -1, 0,
};

tFE3DRiderItem D_00280FA0[8] = {
    { 3, 384 }, { 4, 383 }, { 7, 382 }, { 5, 381 }, { 0, 380 }, { 6, 379 }, { 1, 378 }, { 2, 377 },
};

tFE3DSlot D_00280FE0[8] = {
    { 1, 282 }, { 4, 284 }, { 7, 283 }, { 3, 285 }, { 2, 281 }, { 6, 280 }, { 5, 279 }, { 0, 278 },
};

int D_00281020[49] = {
    -3, 378, 309, -999, -3, 383, 308, -999, -3, 382, 311, -999, -3, 384, 307, -999, -4, 377, 312, -999, -4, 379,
    314, -999, -4, 381, 316, -999, -4, 380, 318, -999, -6, 377, 317, -999, -6, 379, 313, -999, -6, 381, 315, -999,
    -6, 380, 310, -999, -999,
};
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int D_002C4910 = 0;
void* gMovieStream;
char* gMovieFeedBuffer;
char* gMovieFeedUncached;
int gMovieStopped;
int gMovieSavedDisplayMode;
// The button codes: the buttons to press in turn, ended by 8.
extern const tFE3DButtonCode D_002B0660[12] = {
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
