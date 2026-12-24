#include "common.h"
#ifdef SKIP_ASM
#include "realmem.h"
#include "render/font.h"
#include "sound/bxaudio.h"
#include "ui/overlayman.h"
#include "util/menu.h"
#include "bx/bxutil.h"
#include "replay/replay.h"
#include "string.h"
#include "main/loadmodules.h"
#include "filesys.h"
#include "main/gamedata.h"
#include "render/ps2graphicsman.h"
#include "render/unknown337fe8.h"
#include "_Unknown/tu_00196128.h"
#include "stdio.h"
#include "ui/overlaycolours.h"
#include "ai/ai.h"
#include "ai/aiworld.h"
#include "main/game.h"
#include "main/lessonman.h"
#include "bx/bxobjnode.h"
#include "bxassert.h"

// Descriptive file name (the real one isn't known).
#ifdef SKIP_ASM
#pragma implementation "lessonman.h"
#endif

#ifdef SKIP_ASM

// The lesson manager's members as this game lays them out, as far as used here (src/main/lessonman.h is SSX
// Tricky's). Member names are descriptive.
struct tLessonManView {
    /* 0x000 */ char Unknown00[0xC];
    /* 0x00C */ int State;
    /* 0x010 */ int NextState;
    /* 0x014 */ int Unknown14;
    /* 0x018 */ char Unknown18[0x3C - 0x18];
    /* 0x03C */ int Unknown3C;
    /* 0x040 */ cBoarder* Rider;
    /* 0x044 */ int Unknown44;
    /* 0x048 */ int Unknown48;
    /* 0x04C */ int Unknown4C;
    /* 0x050 */ char Unknown50[0x2DC - 0x50];
    /* 0x2DC */ int Unknown2DC;
    /* 0x2E0 */ int Unknown2E0;
    /* 0x2E4 */ int Unknown2E4;
    /* 0x2E8 */ int NumChoices;
    /* 0x2EC */ int Choices[4];
};
static inline tLessonManView* view(cLessonMan* man) { return reinterpret_cast<tLessonManView*>(man); }
extern "C" {
void func_0012F620(void* object);
void func_0012F628(void* object);
void func_0014C020(void* player, float value);
void func_0014C0F0(void* player);
int func_0015DA60(void* camera);
void func_001014F0(cAI& ai, int arg);
void func_001011D8(cAI& ai, int arg);
void func_0015F258(void* camera);
}
int func_0019A998(int id);
class cUnknown151980 {
public:
    int func_00150F10();
};

// Four more colours the file makes (unused in the code here; descriptive names).
static tRGB LessonMagenta = tRGB(1.0f, 0.0f, 1.0f);
static tRGB LessonPurple = tRGB(0.5f, 0.0f, 0.5f);
static tRGB LessonBlue = tRGB(0.0f, 0.0f, 1.0f);
static tRGB LessonDarkBlue = tRGB(0.0f, 0.0f, 0.5f);


extern char D_0031DF38[];
extern char D_0031DF58[];
extern char D_0031DF70[];
extern cMenuSys D_00337E08;
// The inputs of the tricks: three tables for each value of a roster entry's Unknown5C, with rows of four values.
extern int D_00333098[][3][15][4];
extern float D_0031E068;
extern float D_0031E06C;
extern const char D_0036E3E0[];
struct tARGB;
void func_001A6D38(const char* text, float x, float y, float width, float scale, const tARGB& colour, int flags);

// The parts of an overlay the lesson states draw.
void func_00130860(cLessonMan* man, cScreenOverlay* overlay);
void func_00130868(cLessonMan* man, cScreenOverlay* overlay);
void func_0014C2D0(cLessonMan* man, cScreenOverlay* overlay);
void func_0014CFB0(cLessonMan* man, cScreenOverlay* overlay);
void func_0014D138(cLessonMan* man, cScreenOverlay* overlay);
void func_00130990(cLessonMan* man, cScreenOverlay* overlay);
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's __10cLessonManP13cAsyncBdrLoadi (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
// Loads the pictures of the trick pages and the rider's tutorial, and maps the pad as the button map file says.
cLessonMan::cLessonMan(cAsyncBdrLoad*, int bucket) : cBxObjNode(bucket)
{
    func_0012FDC8();
    UnknownA0 = 20.0f;
    UnknownA4 = 20.0f;
    TrickInfo.Font = D_00337C58->Unknown60;
    Unknown4E8 = 0;
    Unknown50C = 0;
    UnknownB0 = 0;
    UnknownB4 = 0;
    UnknownB8 = 0;
    TrickList = new ("LessonBuffer", 0) cLessonTrickList;
    TrickList->Current = 0;
    TrickList->Total = 0;
    cPlayer* player = D_00337C58->Unknown730->Unknown1C->Unknown8C[0];
    Unknown510 = player->Unknown464->Unknown38;
    const tAIUnknown331EA8* rider = &D_00331EA8[Unknown510];
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    int texture = 0;
    char path[0x100];
    for (int page = 0; page < 6; page++) {
        sprintf(path, D_0031DF70, rider->Prefix, page, ".ssh");
        void* file = REAL__loadfileadr_(path, 0x10);
        for (int i = 0; i < 5; i++) {
            char name[0x10];
            sprintf(name, "%02d", i + 1);
            Unknown470[texture++] = graphics->AddTexture(
                reinterpret_cast<const SHAPE*>(SHAPE_pointer(file, i)), name, GM_TEXTYPE_DYNAMIC);
        }
        REAL__MEM_free(file);
    }
    sprintf(path, D_0031DF58, rider->Prefix);
    UnknownA8 = 0;
    UnknownA8 = new ("inputbig", 0) cUnknown23BB70;
    UnknownA8->func_0023BC28(path, 0);
    cInput* input = player->Unknown870;
    input->func_0017A290(Controls.Values, Controls.Masks, Controls.Axes);
    int buttons[16] = {
        0x1000, 0x400, 0x2000, 0x200, 0x2400, 0x1200, 0x2200, 0x3000,
        0x600, 0x1400, 0x2600, 0x3400, 0x1600, 0x3200, 0x3600, 0
    };
    cInputParserUnknown parser;
    if (parser.func_00181950(0)) {
        int (*row)[4] = D_00333098[player->Unknown464->Unknown5C][player->Unknown464->Unknown44];
        for (int i = 0; buttons[i] != 0; i++) {
            input->func_00179818(row[i][0], parser.func_0017A128(i), parser.func_0017A138(i));
        }
        input->func_00179818(27, parser.func_0017A018(0), parser.func_0017A028(0));
        input->func_00179818(28, parser.func_0017A018(1), parser.func_0017A028(1));
        input->func_00179818(29, parser.func_0017A018(2), parser.func_0017A028(2));
        input->func_00179818(30, parser.func_0017A018(3), parser.func_0017A028(3));
        input->func_00179818(31, parser.func_0017A018(4), parser.func_0017A028(4));
        input->func_00179818(32, parser.func_0017A018(5), parser.func_0017A028(5));
        input->func_00179818(33, parser.func_0017A018(6), parser.func_0017A028(6));
        input->func_00179818(34, parser.func_0017A018(7), parser.func_0017A028(7));
        input->func_00179818(35, parser.func_0017A018(8), parser.func_0017A028(8));
        input->func_00179818(36, parser.func_0017A018(9), parser.func_0017A028(9));
        input->func_00179818(37, parser.func_0017A018(10), parser.func_0017A028(10));
        input->func_00179818(38, parser.func_0017A018(11), parser.func_0017A028(11));
        input->func_00179818(39, parser.func_0017A018(12), parser.func_0017A028(12));
        input->func_00179818(40, parser.func_0017A018(13), parser.func_0017A028(13));
        input->func_00179838(0, parser.func_0017A108(0), parser.func_0017A118(0));
        input->func_00179838(1, parser.func_0017A108(1), parser.func_0017A118(1));
        input->func_00179838(2, parser.func_0017A108(2), parser.func_0017A118(2));
        input->func_00179838(3, parser.func_0017A108(3), parser.func_0017A118(3));
        input->func_00179838(4, parser.func_0017A108(4), parser.func_0017A118(4));
        input->func_00179838(5, parser.func_0017A108(5), parser.func_0017A118(5));
        input->func_00179838(6, parser.func_0017A108(6), parser.func_0017A118(6));
        input->func_00179838(7, parser.func_0017A108(7), parser.func_0017A118(7));
        input->func_00179838(8, parser.func_0017A108(8), parser.func_0017A118(8));
        input->func_00179838(9, parser.func_0017A108(9), parser.func_0017A118(9));
        input->func_00179838(10, parser.func_0017A108(10), parser.func_0017A118(10));
        input->func_00179838(11, parser.func_0017A108(11), parser.func_0017A118(11));
        input->func_00179838(12, parser.func_0017A108(12), parser.func_0017A118(12));
        input->func_00179838(13, parser.func_0017A108(13), parser.func_0017A118(13));
        input->func_00179838(14, parser.func_0017A108(14), parser.func_0017A118(14));
        input->func_00179838(15, parser.func_0017A108(15), parser.func_0017A118(15));
    }
    input->func_0017A290(PreviewControls.Values, PreviewControls.Masks, PreviewControls.Axes);
    input->func_0017A2F8(Controls.Values, Controls.Masks, Controls.Axes);
}
#endif
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012F290);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012F298);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012F2A8);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012F428);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012F448);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012F460);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012F4B8);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012F528);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012F5F8);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012F620);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012F628);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012F698);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012F708);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012F748);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012F9E0);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012FA08);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012FA30);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012FA58);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012FBE0);

INCLUDE_ASM("_Unknown/tu_0012F290", _$_10cLessonMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
cLessonMan::~cLessonMan()
{
    if (TrickList) {
        delete TrickList;
    }
    if (UnknownA8) {
        UnknownA8->func_002192D8();
        delete UnknownA8;
        UnknownA8 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012FD90);

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012FDC8__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::func_0012FDC8()
{
    view(this)->Unknown14 = 0;
    view(this)->Unknown48 = 0;
    view(this)->State = 0;
    view(this)->NextState = 0;
    view(this)->Unknown44 = 0;
    func_0012F620(view(this)->Unknown50);
    view(this)->Unknown4C = -1;
    view(this)->Unknown2DC = 0;
    view(this)->Unknown2E4 = 0;
    view(this)->NumChoices = 0;
    MEM_fill(view(this)->Choices, 0, sizeof(view(this)->Choices));
    func_0012FF48(1);
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0014B638__10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
// Starts the current step again.
void cLessonMan::func_0014B638()
{
    func_00130D50();
    TrickList->Current = 0;
    D_00337C58->Unknown730->Unknown38->func_001A7860(10, -1);
    D_00337C58->Unknown730->Unknown38->func_001A7848(14, -1);
    D_00337C58->Unknown730->Unknown1C->setAIState(AIS_Countdown);
    switch (State) {
    case kLessonStatePracticeEnd:
        func_0012FF48(kLessonStatePractice);
        break;
    case kLessonStatePreviewEnd:
        func_0012FF48(kLessonStatePreview);
        break;
    case kLessonStateEnd:
        func_0012FF48(kLessonStatePerform);
        break;
    case kLessonStatePreview:
    case kLessonStatePerform:
    case kLessonStatePractice:
        func_0014B768();
        break;
    default:
        func_0012FF48(kLessonStatePreview);
        break;
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0014B768__10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonMan::func_0014B768()
{
    Unknown54 = 0;
    Unknown64 = 0;
    UnknownAC = 0;
    cPlayer* player = D_00337C58->Unknown730->Unknown1C->Unknown8C[0];
    if (Unknown50C == 5) {
        player->cBoarderState::Unknown1C = 1.0f;
        player->cBoarderState::Unknown24 = 20.0f;
    } else {
        player->cBoarderState::Unknown1C = 0.0f;
        player->cBoarderState::Unknown24 = 0.0f;
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0014B7C8__10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonMan::func_0014B7C8()
{
    if (func_0014EF28()) {
        cPlayer* player = D_00337C58->Unknown730->Unknown1C->Unknown8C[0];
        player->Unknown870->Pad->func_0017AA88(&Pose);
        tPadDeviceState pose = TrickList->Tricks[TrickList->Current].Pose;
        player->Unknown870->Pad->func_0017AA80(&pose);
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0014B8A8__10cLessonManP14tComputerInput (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonMan::func_0014B8A8(tComputerInput* input)
{
    if (func_0014EF28()) {
        if (TrickList->Current < TrickList->Total) {
            TrickList->Current++;
        }
        D_00337C58->Unknown730->Unknown1C->Unknown8C[0]->Unknown870->Pad->func_0017AA80(&Pose);
    }
    if (func_0014EF18()) {
        if (TrickList->Current < TrickList->Total) {
            TrickList->Current++;
        }
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0014B958__10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonMan::func_0014B958()
{
    if (func_0014EF28()) {
        D_00337C58->Unknown730->Unknown1C->Unknown8C[0]->Unknown870->Pad->func_0017AA80(&Pose);
    }
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012FE30);

INCLUDE_ASM("_Unknown/tu_0012F290", update__10cLessonMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cLessonMan::update()
{
    if (reinterpret_cast<cPauseMenuOverlay*>(D_00337C58->Unknown730->Unknown38->func_001A7C58())->Flags) {
        return;
    }
    if (D_00337E08.isActive()) {
        return;
    }
    Ticks++;
    if (NextState != 0) {
        func_0012FF98(NextState);
        NextState = 0;
    }
    if (PreviousState != State) {
        if (PreviousHandler != 0) {
            PreviousHandler->OnLoseState(*this);
        }
        Ticks = 0;
        CurrentHandler->OnGainState(*this);
        PreviousHandler = 0;
        PreviousState = State;
    }
    CurrentHandler->OnUpdate(*this);
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012FF48__10cLessonMani);
#ifdef SKIP_ASM
void cLessonMan::func_0012FF48(int state)
{
    if (state == 7) {
        D_002852F8.getGame()->Unknown38->func_001A32C8(0xA, -1);
    }
    view(this)->NextState = state;
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_0012FF98__10cLessonMani);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cLessonMan::func_0012FF98(int state)
{
    if (state == State) {
        return;
    }
    PreviousState = State;
    PreviousHandler = CurrentHandler;
    switch (state) {
    case kLessonStateInit:
        State = kLessonStateInit;
        CurrentHandler = &InitHandler;
        break;
    case kLessonStateIntro:
        State = kLessonStateIntro;
        CurrentHandler = &IntroHandler;
        break;
    case kLessonStateStart:
        State = kLessonStateStart;
        CurrentHandler = &StartHandler;
        break;
    case kLessonStateWait:
        State = kLessonStateWait;
        CurrentHandler = &WaitHandler;
        break;
    case kLessonStatePreview:
        State = kLessonStatePreview;
        CurrentHandler = &PreviewHandler;
        break;
    case kLessonStatePreviewEnd:
        State = kLessonStatePreviewEnd;
        CurrentHandler = &PreviewEndHandler;
        break;
    case kLessonStatePerform:
        State = kLessonStatePerform;
        CurrentHandler = &PerformHandler;
        break;
    case kLessonStatePractice:
        State = kLessonStatePractice;
        CurrentHandler = &PracticeHandler;
        break;
    case kLessonStatePracticeEnd:
        State = kLessonStatePracticeEnd;
        CurrentHandler = &PracticeEndHandler;
        break;
    case kLessonStateEnd:
        State = kLessonStateEnd;
        CurrentHandler = &EndHandler;
        break;
    case kLessonStateBase:
        State = kLessonStateBase;
        CurrentHandler = &ExitHandler;
        break;
    default:
        CurrentHandler = 0;
        State = kLessonStateNull;
        break;
    }
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0017DF00__10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonMan::func_0012B720()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    int saved = graphics->func_001E9448();
    graphics->PushViewport();
    graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    graphics->IdentityView();
    graphics->func_001E9418(0);
    D_00337FE8.Unknown10 = 0.15f;
    graphics->func_001E94E8(0);
    graphics->func_001E9478(2, 2, 0.08f);
    if (State == kLessonStatePreview || State == kLessonStatePerform) {
        func_0014BD98();
    }
    graphics->PopViewport();
    graphics->func_001E9478(1, 2, 0.08f);
    graphics->func_001E94E8(0);
    graphics->func_001E9458(saved);
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0014BD98__10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonMan::func_0014BD98()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9458(8);
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    func_0014EED0(func_001F9E50(D_00337C58->Unknown728, 0x60), UnknownA0, UnknownA4, 0, 1.0f, 1.0f);
    if (TrickList->Current <= 120) {
        return;
    }
    cPlayer* player = D_00337C58->Unknown730->Unknown1C->Unknown8C[0];
    graphics->func_001E9458(9);
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    tLessonTrick trick = TrickList->Tricks[TrickList->Current - 1];
    int buttons = 0;
    int i;
    for (i = 0; i < 14; i++) {
        if ((trick.Unknown04 >> i) & 1) {
            buttons |= player->Unknown870->Values[27 + i];
        }
    }
    for (i = 0; i < 26; i++) {
        if ((trick.Unknown08 >> i) & 1) {
            int mask = player->Unknown870->Values[i];
            if (mask != -1) {
                buttons |= mask;
            }
        }
    }
    buttons |= trick.Pose.Unknown04 & 0xF;
    int directions = buttons & player->Unknown870->Values[32];
    int first = -1;
    int count = 0;
    for (int i = 0; i < 32; i++) {
        if ((directions >> i) & 1) {
            count++;
            if (first == -1) {
                first = i;
            }
        }
    }
    if (count > 1 && first != -1) {
        buttons &= ~directions;
        buttons |= 1 << first;
    }
    for (int i = 0; i < 14; i++) {
        float x = UnknownA0 + D_0031DF88[i].X;
        float y = UnknownA4 + D_0031DF88[i].Y;
        if (buttons & D_0031DF88[i].Buttons) {
            func_0014EED0(func_001F9E50(D_00337C58->Unknown728, D_0031DF88[i].Picture), x, y, 0, 1.0f, 1.0f);
        }
    }
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_00130048);

INCLUDE_ASM("_Unknown/tu_0012F290", func_001304E8__10cLessonManP14cScreenOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Draws the lesson's part of an overlay.
void cLessonMan::func_001304E8(cScreenOverlay* overlay)
{
    if (reinterpret_cast<cPauseMenuOverlay*>(D_00337C58->Unknown730->Unknown38->func_001A7C58())->Flags) {
        return;
    }
    if (D_00337E08.isActive()) {
        return;
    }
    switch (State) {
    case kLessonStateIntro:
        func_00130860(this, overlay);
        break;
    case kLessonStateStart:
        func_00130868(this, overlay);
        break;
    case kLessonStateWait:
        func_0014C2D0(this, overlay);
        break;
    case kLessonStatePreview:
    case kLessonStatePerform:
        func_0014BD98();
        break;
    case kLessonStateEnd:
        func_00130990(this, overlay);
        break;
    case kLessonStatePreviewEnd:
        func_0014CFB0(this, overlay);
        break;
    case kLessonStatePracticeEnd:
        func_0014D138(this, overlay);
        break;
    case kLessonStatePractice:
    case kLessonStateBase:
        break;
    }
    if (static_cast<cBackdropOverlay*>(D_00337C58->Unknown730->Unknown38->func_001A7C48())->func_001BFF68()) {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        graphics->func_001E9458(8);
        graphics->func_001E9418(3);
        graphics->SetTexture(-1, 0);
        D_00337FE8.Colour.A = 0.8f;
        D_00337FE8.Colour.R = 0.1f;
        D_00337FE8.Colour.G = 0.1f;
        D_00337FE8.Colour.B = 0.1f;
        D_00337FE8.func_0019B108(0.0f, 0.0f, 640.0f, 480.0f);
        graphics->func_001E9458(9);
        static_cast<cBackdropOverlay*>(D_00337C58->Unknown730->Unknown38->func_001A7C48())->func_001AA268();
    }
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0014C2A8__10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonMan::func_0014C2A8()
{
    Unknown64 = 1;
}
#endif

void cLessonMan::func_0014C2B8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_00130688);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00130720);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00130728);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00130860__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void func_00130860(cLessonMan* man, cScreenOverlay* overlay)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_00130868__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void func_00130868(cLessonMan* man, cScreenOverlay* overlay)
{
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0014C2D0__FP10cLessonManP14cScreenOverlay (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
// Draws the trick menu: the page's five pictures with the chosen one framed, and the trick's name and buttons.
void func_0014C2D0(cLessonMan* man, cScreenOverlay* overlay)
{
    tAIUnknownTable& data = D_0032B390; // retail takes its address here, before the first call
    static_cast<cBackdropOverlay*>(overlay)->func_001A9BB8(man->Unknown53C, 4);
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9458(6);
    unsigned short title[0x38];
    func_0017CE38(title,
        func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xEA8),
        riderRecord(man->Unknown510).Unknown04);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    overlay->Unknown08->func_0019D770(1.04f, 320.0f, 65.0f, title);
    tAIUnknownSlotInfo* slot = reinterpret_cast<tAIUnknownSlotInfo*>(data.func_00163F18(data.func_00166580(0)));
    if (slot->func_00164060() >= man->Unknown50C) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    } else {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.5f, 0.5f, 0.5f));
    }
    unsigned short page[0x10];
    func_0017CE38(page,
        func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xE6A), man->Unknown50C + 1);
    float pageWidth = overlay->Unknown08->textExtent(page, 0, 1.12f);
    overlay->Unknown08->func_0019D568(1.12f, 212.0f, 110.0f, page);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    unsigned short number[0x20];
    func_0017CE38(number,
        func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xEA7), man->Unknown4E8 + 1);
    overlay->Unknown08->func_0019D770(0.61f, 318.0f, 155.0f, number);
    unsigned short progress[0x20]; // made but not drawn
    func_0017CE38(progress,
        func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xE6B),
        slot->func_00164178(man->Unknown50C), func_00164108(man->Unknown50C));
    if (D_0031E068 > 1.05f || D_0031E068 < 0.95f) {
        D_0031E06C = -D_0031E06C;
    }
    D_0031E068 += D_0031E06C;
    float centres[5] = {0.166f, 0.333f, 0.5f, 0.666f, 0.833f};
    float widths[5] = {90.0f, 90.0f, 90.0f, 90.0f, 90.0f};
    float heights[5] = {70.0f, 70.0f, 70.0f, 70.0f, 70.0f};
    float y = 215.0f;
    if (man->UnknownB0 == 1) {
        float scale = D_0031E068 * 0.97f;
        widths[man->UnknownB4] *= scale;
        heights[man->UnknownB4] *= scale;
        y += (1.0f - scale) * 45.0f;
    }
    for (int i = 0; i < 5; i++) {
        if (slot->func_00164258(man->UnknownB8 + i)) {
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        } else {
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.5f, 0.5f, 0.5f));
        }
        graphics->func_001E9458(6);
        graphics->SetTexture(man->Unknown470[man->UnknownB8 + i], 0);
        if (i == man->UnknownB4) {
            D_00337FE8.func_0019B108(centres[i] * 640.0f - widths[i] * 0.5f, y, widths[i], heights[i]);
        } else {
            D_00337FE8.func_0019B108(centres[i] * 640.0f - widths[i] * 0.5f, 215.0f, widths[i], heights[i]);
        }
    }
    graphics->SetTexture(-1, 0);
    float thickness = 4.0f;
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    float left = centres[man->UnknownB4] * 640.0f - widths[man->UnknownB4] * 0.5f;
    float right = centres[man->UnknownB4] * 640.0f + widths[man->UnknownB4] * 0.5f;
    float bottom = y + heights[man->UnknownB4];
    float half = thickness * 0.5f;
    if (man->UnknownB0) {
        D_00337FE8.func_0019B108(left - half, y - half, widths[man->UnknownB4] + thickness, thickness);
        D_00337FE8.func_0019B108(left - half, y - half, thickness, heights[man->UnknownB4] + thickness);
        D_00337FE8.func_0019B108(right - half, y - half, thickness, heights[man->UnknownB4] + thickness);
        D_00337FE8.func_0019B108(left - half, bottom - half, widths[man->UnknownB4] + thickness, thickness);
    }
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    float scale = D_0031E068 * 1.2f;
    if (man->UnknownB0 == 0) {
        if (man->Unknown50C > 0) {
            overlay->func_001C0068(0x2B, 192.0f, 126.0f, 0x60, scale, scale);
        }
        if (man->Unknown50C < 5) {
            overlay->func_001C0068(0x2C, pageWidth + 212.0f + 25.0f, 126.0f, 0x60, scale, scale);
        }
    } else if (man->UnknownB0 == 1) {
        if (man->UnknownB4 > 0) {
            overlay->func_001C0068(0x2B, 31.0f, 249.0f, 0x60, scale, scale);
        }
        if (man->UnknownB4 < 4) {
            overlay->func_001C0068(0x2C, 604.0f, 249.0f, 0x60, scale, scale);
        }
    }
    char name[0x100];
    gGenTrickName(name, &func_00154638(man->Unknown510, man->Unknown4E8)->Name);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    if (static_cast<unsigned int>(func_0025BCF8(name)) < 53) {
        overlay->Unknown04->func_0019D6E0(0.9f, 314.0f, 187.0f, name);
    } else {
        overlay->Unknown04->func_0019D6E0(0.765f, 314.0f, 189.0f, name);
    }
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.9804f, 0.7843f, 0.1686f));
    if (slot->func_00164258(man->Unknown4E8)) {
        overlay->Unknown04->func_0019D770(0.8f, 320.0f, 345.0f,
            func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xC93));
    }
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    man->func_0014CF38(320.0f, 307.19998f);
    if (man->UnknownB0 == 2) {
        man->func_0014D5E0(1);
    } else {
        man->func_0014D5E0(0);
    }
    if (man->UnknownB0) {
        float y = (man->Unknown53C + 480.0f) * 0.5f - 40.0f - 23.0f;
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        overlay->func_001C0068(0x73, 40.0f, y, 0, 1.0f, 1.0f);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        overlay->Unknown04->func_0019D568(0.73f, 64.0f, y + 4.0f,
            func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x1D7));
    }
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    if (man->UnknownB0 == 0) {
        overlay->Unknown04->func_0019D770(0.73f, 320.0f, 399.0f,
            func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xDD9));
    } else if (man->UnknownB0 == 1) {
        overlay->Unknown04->func_0019D770(0.73f, 320.0f, 399.0f,
            func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xDDA));
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0014CF38__10cLessonManff (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonMan::func_0014CF38(float arg0, float arg1)
{
    cPlayer* player = D_00337C58->Unknown730->Unknown1C->Unknown8C[0];
    TrickInfo.func_00154688(player->Unknown870, Unknown510, Unknown4E8);
    TrickInfo.func_00154B18(player->Unknown870, arg0, arg1);
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0014CFB0__FP10cLessonManP14cScreenOverlay (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
// Draws the end of the preview: the trick's number and name.
void func_0014CFB0(cLessonMan* man, cScreenOverlay* overlay)
{
    static_cast<cBackdropOverlay*>(overlay)->func_001A9BB8(man->Unknown53C, 4);
    char name[0x100];
    gGenTrickName(name, &func_00154638(man->Unknown510, man->Unknown4E8)->Name);
    unsigned short title[0x10];
    func_0017CE38(title, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xEA7), man->Unknown4E8 + 1);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    overlay->Unknown08->func_0019D770(1.0f, 320.0f, 155.0f, title);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    func_001A6D38(name, 320.0f, 200.0f, 480.0f, 0.85f, tARGB(1.0f, 1.0f, 1.0f, 1.0f), 1);
    man->func_0014D5E0(1);
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0014D138__FP10cLessonManP14cScreenOverlay (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void func_0014D138(cLessonMan* man, cScreenOverlay* overlay)
{
    static_cast<cBackdropOverlay*>(overlay)->func_001A9BB8(man->Unknown53C, 4);
    cAIUnknown5820* score = &D_00337C58->Unknown730->func_00181D40(0)->Unknown14->Unknown5820;
    char name[0x100];
    libc__strcpy_newlib_(name, score->func_00157978());
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    overlay->Unknown08->func_0019D770(0.8f, 320.0f, 165.0f,
                                      func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xEBB));
    if (libc__strcmp(name, D_0036E3E0)) {
        func_001A6D38(score->func_00157978(), 320.0f, 215.0f, 480.0f, 0.85f, tARGB(1.0f, 1.0f, 1.0f, 1.0f), 1);
    } else {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        const unsigned short* text = func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), man->UnknownAC);
        overlay->Unknown04->func_0019D770(0.9f, 320.0f, 215.0f, text);
    }
    man->func_0014D5E0(1);
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_00130870);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00130990__FP10cLessonManP14cScreenOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Draws the end of a lesson: the trick and whether it was passed.
void func_00130990(cLessonMan* man, cScreenOverlay* overlay)
{
    static_cast<cBackdropOverlay*>(overlay)->func_001A9BB8(man->Unknown53C, 4);
    cUnknown195FF0 text;
    text.func_00196028(overlay->Unknown04);
    text.func_00195EE8();
    text.Unknown3C = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
    text.func_001961F0(0.82f, 0.82f);
    text.Unknown20 = 1;
    text.Unknown24 = 0;
    text.func_00196070(130.0f, 235.0f, 360.0f, 150.0f);
    text.func_001961E8(text.Unknown14 + 3.0f);
    char name[0x100];
    gGenTrickName(name, &func_00154638(man->Unknown510, man->Unknown4E8)->Name);
    if (man->Unknown64) {
        text.func_00196088(func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x22F));
    } else {
        text.func_00196088(func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x22E));
    }
    unsigned short title[0x10];
    func_0017CE38(title, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xEA7), man->Unknown4E8 + 1);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    overlay->Unknown08->func_0019D770(1.0f, 320.0f, 135.0f, title);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    func_001A6D38(name, 320.0f, 180.0f, 480.0f, 0.85f, tARGB(1.0f, 1.0f, 1.0f, 1.0f), 1);
    text.func_00196218(0);
    text.func_001957D8(-1, 0);
    man->func_0014D5E0(1);
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0014D5E0__10cLessonMani (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
// Draws the menu under the overlay, unless the overlay asks a question of its own.
void cLessonMan::func_0014D5E0(int arg)
{
    if (static_cast<cBackdropOverlay*>(D_00337C58->Unknown730->Unknown38->func_001A7C48())->Unknown328[0]) {
        return;
    }
    D_00337C58->Unknown724->func_001E9458(0x10);
    float y = (Unknown53C + 480.0f) * 0.5f - 40.0f;
    static_cast<cBackdropOverlay*>(D_00337C58->Unknown730->Unknown38->func_001A7C48())->func_001AA630(3, 600.0f, y, 0, 0.73f, Choices, NumChoices, Selected, 0x74, 1, arg, Unknown84);
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_00130AB0);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00130C18__10cLessonMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
int cLessonMan::func_00130C18()
{
    int state = UnknownB0;
    cPadDevice* pad = D_00337C58->Unknown730->Unknown1C->Unknown8C[0]->Unknown870->Pad;
    int pressed = pad->Unknown10 & ~pad->Unknown0C;
    pad->Unknown0C |= pad->Unknown10 & pressed;
    if (state == 2) {
        if (pressed & 0x20001) {
            if (Selected > 0) {
                D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8648();
                Selected--;
            }
        } else if (pressed & 0x40002) {
            if (Selected < NumChoices - 1) {
                D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8648();
                Selected++;
            }
        }
    }
    return pressed;
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_00130D50__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::func_00130D50()
{
    gBucketMan.purgeBucket(3);
    gBucketMan.purgeBucket(0xD);
    gBucketMan.purgeBucket(4);
    func_00104020(D_002852F8.getGame()->Unknown14);
    D_002852F8.getGame()->LessonMan->func_00130DB8();
    func_0015F258(D_002852F8.getGame()->Views[0].Unknown10);
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_00130DB8__10cLessonMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cLessonMan::func_00130DB8()
{
    cPlayer* player = D_00337C58->Unknown730->Unknown1C->Unknown8C[0];
    cEventPath* first = D_00337FB8.func_00197EF0();
    cAIPath* second = D_00337FB8.func_00197EF8(0);
    player->func_00106578(first, second);
    player->func_0011FED0();
    player->func_00107C80();
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cLessonMan::func_0014D928(int)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_00130E40);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00130E50__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::func_00130E50()
{
    if (!view(this)->Unknown2DC) {
        view(this)->Unknown2E0 = 0;
        view(this)->Unknown2DC = 1;
    }
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0014D948__10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonMan::func_0014D948()
{
    Selected = 0;
    NumChoices = 4;
    MEM_fill(Choices, 0, sizeof(Choices));
    Choices[0] = func_001316F0(0x22C);
    Choices[1] = func_001316F0(0x195);
    Choices[2] = func_001316F0(0x191);
    Choices[3] = func_001316F0(0x18E);
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_00130E70__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::func_00130E70()
{
    view(this)->Unknown2E4 = 0;
    view(this)->NumChoices = 2;
    MEM_fill(view(this)->Choices, 0, sizeof(view(this)->Choices));
    view(this)->Choices[0] = func_001316F0(0x70);
    view(this)->Choices[1] = func_001316F0(0x72);
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_00130ED0__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::func_00130ED0()
{
    view(this)->Unknown2E4 = 0;
    view(this)->NumChoices = 1;
    MEM_fill(view(this)->Choices, 0, sizeof(view(this)->Choices));
    view(this)->Choices[0] = func_001316F0(0x70);
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0014DAA8__10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonMan::func_0014DAA8()
{
    switch (UnknownB0) {
    case 0:
        Selected = 0;
        NumChoices = 1;
        Choices[0] = func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x22D);
        break;
    case 1:
        Selected = 0;
        NumChoices = 1;
        Choices[0] = func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x22D);
        break;
    case 2:
        Selected = Unknown60;
        NumChoices = 4;
        MEM_fill(Choices, 0, sizeof(Choices));
        Choices[0] = func_001316F0(0x199);
        Choices[1] = func_001316F0(0x195);
        Choices[2] = func_001316F0(0x198);
        Choices[3] = func_001316F0(0x18E);
        break;
    }
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", OnGainState__18cLessonInitHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonInitHandler::OnGainState(cLessonMan& man)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_00130F28);

INCLUDE_ASM("_Unknown/tu_0012F290", OnGainState__19cLessonIntroHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonIntroHandler::OnGainState(cLessonMan& man)
{
    func_0014C020(view(&man)->Rider->Unknown6CF4, 1.0f);
    func_0014C0F0(view(&man)->Rider->Unknown6CF4);
    if (reinterpret_cast<cUnknown151980*>(view(&man)->Rider->Unknown6CF4)->func_00150F10()) {
        view(&man)->Unknown3C = 0;
        man.func_0012FF48(3);
    }
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's OnUpdate__19cLessonIntroHandlerR10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonIntroHandler::OnUpdate(cLessonMan& man)
{
    man.func_0012FF48(kLessonStateStart);
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's OnGainState__19cLessonStartHandlerR10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonStartHandler::OnGainState(cLessonMan& man)
{
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", OnUpdate__19cLessonStartHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonStartHandler::OnUpdate(cLessonMan& man)
{
    func_0012F628(view(&man)->Unknown50);
    view(&man)->Unknown4C = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", OnGainState__18cLessonWaitHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonWaitHandler::OnGainState(cLessonMan& man)
{
    if (!func_0015DA60(D_002852F8.getGame()->Views[0].Unknown10)) {
        man.func_0012FF48(4);
    }
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's OnUpdate__18cLessonWaitHandlerR10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
// Moves through the lesson menu: the page, the trick on it, then what to do with the trick.
void cLessonWaitHandler::OnUpdate(cLessonMan& man)
{
    if (static_cast<cBackdropOverlay*>(D_00337C58->Unknown730->Unknown38->func_001A7C48())->Unknown328[0]) {
        if (static_cast<cBackdropOverlay*>(D_00337C58->Unknown730->Unknown38->func_001A7C48())->func_001AAC08(-1) == 1) {
            D_00337C58->Unknown730->LessonMan->func_0012FF48(kLessonStateBase);
        }
        return;
    }
    int pressed = man.func_00130C18();
    switch (man.UnknownB0) {
    case 0:
        if (pressed & 0x100008) {
            if (man.Unknown50C > 0) {
                D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8648();
                man.Unknown50C--;
                int first = func_00164110(man.Unknown50C);
                man.UnknownB4 = 0;
                man.Unknown4E8 = first;
                man.UnknownB8 = first;
            }
        } else if (pressed & 0x80004) {
            if (man.Unknown50C < 5) {
                D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8648();
                man.Unknown50C++;
                int first = func_00164110(man.Unknown50C);
                man.UnknownB4 = 0;
                man.Unknown4E8 = first;
                man.UnknownB8 = first;
            }
        } else if (pressed & 0x800) {
            D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8648();
            man.UnknownB0 = 1;
            man.func_0014DAA8();
        }
        break;
    case 1:
        if (pressed & 0x100008) {
            if (func_00164110(man.Unknown50C) < man.Unknown4E8) {
                D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8648();
                man.Unknown4E8--;
                if (man.UnknownB4 > 0) {
                    man.UnknownB4--;
                } else {
                    man.UnknownB8--;
                }
            }
        } else if (pressed & 0x80004) {
            if (man.Unknown4E8 < func_00164110(man.Unknown50C + 1) - 1) {
                D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8648();
                man.Unknown4E8++;
                if (man.UnknownB4 < 4) {
                    man.UnknownB4++;
                } else {
                    man.UnknownB8++;
                }
            }
        } else if (pressed & 0x800) {
            D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8648();
            man.UnknownB0 = 2;
            man.func_0014DAA8();
        } else if (pressed & 0x20) {
            D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8658();
            man.UnknownB0 = 0;
            man.func_0014DAA8();
        }
        break;
    case 2:
        if (pressed & 0x20) {
            D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8658();
            man.UnknownB0 = 1;
            man.func_0014DAA8();
        } else if (pressed & 0x800) {
            if (man.Selected == 0) {
                char path[0x100];
                sprintf(path, D_0031DF38, riderRecord(man.Unknown510).Prefix, man.Unknown4E8 + 1);
                D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8668();
                man.func_0012FF48(kLessonStatePreview);
            } else if (man.Selected == 1) {
                D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8668();
                man.func_0012FF48(kLessonStatePerform);
            } else if (man.Selected == 2) {
                D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8668();
                man.func_0012FF48(kLessonStatePractice);
            } else if (man.Selected == 3) {
                D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8668();
                static_cast<cBackdropOverlay*>(D_00337C58->Unknown730->Unknown38->func_001A7C48())->func_001AA090(func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x146), 0, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x1D6), 0, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x188));
            }
            man.Unknown60 = man.Selected;
        }
        break;
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's OnGainState__21cLessonPreviewHandlerR10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonPreviewHandler::OnGainState(cLessonMan& man)
{
    char path[256];
    D_00337C58->Unknown730->Unknown1C->Unknown8C[0]->Unknown870->func_0017A2F8(
        man.PreviewControls.Values, man.PreviewControls.Masks, man.PreviewControls.Axes);
    man.func_0014B768();
    D_00343050->func_00228D10(0);
    D_00343050->func_00231398(1);
    D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8668();
    sprintf(path, D_0031DF38, riderRecord(man.Unknown510).Prefix, man.Unknown4E8 + 1);
    FILE_loadpackat(path, man.TrickList, 0x4D598);
    man.TrickList->Current = 0;
    D_00337C58->Unknown730->Unknown38->func_001A7860(10, -1);
    D_00337C58->Unknown730->Unknown38->func_001A7848(14, -1);
    D_00337C58->Unknown730->Unknown1C->setAIState(AIS_Countdown);
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's OnUpdate__21cLessonPreviewHandlerR10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonPreviewHandler::OnUpdate(cLessonMan& man)
{
    if (man.TrickList->Current >= man.TrickList->Total) {
        man.Unknown54 = 1;
    }
    if (man.Unknown54) {
        man.func_0012FF48(kLessonStatePreviewEnd);
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's OnLoseState__21cLessonPreviewHandlerR10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonPreviewHandler::OnLoseState(cLessonMan& man)
{
    D_00337C58->Unknown730->Unknown1C->Unknown8C[0]->Unknown870->func_0017A2F8(
        man.Controls.Values, man.Controls.Masks, man.Controls.Axes);
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131138);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131140);

INCLUDE_ASM("_Unknown/tu_0012F290", OnGainState__24cLessonPreviewEndHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPreviewEndHandler::OnGainState(cLessonMan& man)
{
    D_002852F8.getGame()->Unknown38->func_001A32C8(0xA, -1);
    D_002852F8.getGame()->Unknown38->func_001A32B0(0xE, -1);
    D_002852F8.getGame()->Unknown1C->setAIState(AIS_Countdown);
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's OnUpdate__24cLessonPreviewEndHandlerR10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonPreviewEndHandler::OnUpdate(cLessonMan& man)
{
    if (man.func_00130C18() & 0x800) {
        if (man.Selected == 0) {
            D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8668();
            man.func_00130D50();
            man.UnknownB0 = 1;
            D_00337C58->Unknown730->Unknown1C->setAIState(AIS_RestartLesson);
        } else if (man.Selected == 1) {
            D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8668();
            man.func_00130D50();
            man.TrickList->Current = 0;
            D_00337C58->Unknown730->Unknown38->func_001A7860(10, -1);
            D_00337C58->Unknown730->Unknown38->func_001A7848(14, -1);
            D_00337C58->Unknown730->Unknown1C->setAIState(AIS_Countdown);
            D_00337C58->Unknown730->LessonMan->func_0012FF48(kLessonStatePerform);
        } else if (man.Selected == 2) {
            D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8668();
            man.func_0014B638();
        } else if (man.Selected == 3) {
            D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8668();
            D_00337C58->Unknown730->LessonMan->func_0012FF48(kLessonStateBase);
        }
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's OnGainState__21cLessonPerformHandlerR10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonPerformHandler::OnGainState(cLessonMan& man)
{
    char path[256];
    man.func_0014B768();
    D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8668();
    D_00343050->func_00228D10(0);
    D_00343050->func_00231398(2);
    sprintf(path, D_0031DF38, riderRecord(man.Unknown510).Prefix, man.Unknown4E8 + 1);
    FILE_loadpackat(path, man.TrickList, 0x4D598);
    man.TrickList->Current = 0;
    D_00337C58->Unknown730->Unknown38->func_001A7860(10, -1);
    D_00337C58->Unknown730->Unknown38->func_001A7848(14, -1);
    D_00337C58->Unknown730->Unknown1C->setAIState(AIS_Countdown);
    cReplay* replay = D_00337C58->Unknown730->Unknown40;
    if (replay) {
        replay->reset();
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's OnUpdate__21cLessonPerformHandlerR10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonPerformHandler::OnUpdate(cLessonMan& man)
{
    if (man.Unknown54) {
        man.func_0012FF48(kLessonStateEnd);
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's OnLoseState__21cLessonPerformHandlerR10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonPerformHandler::OnLoseState(cLessonMan& man)
{
    if (man.Unknown64) {
        D_00343050->func_00231398(4);
    } else {
        D_00343050->func_00231398(5);
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's OnGainState__22cLessonPracticeHandlerR10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonPracticeHandler::OnGainState(cLessonMan& man)
{
    man.func_0014B768();
    int choices[] = {0x241, 0x243, 0x132};
    man.UnknownAC = choices[BXrand() % 3];
    D_00337C58->Unknown730->func_00181D40(0)->Unknown14->Unknown5820.Unknown250[0] = 0;
    D_00343050->func_00228D10(0);
    D_00337C58->Unknown730->Unknown38->func_001A7860(10, -1);
    D_00337C58->Unknown730->Unknown38->func_001A7848(14, -1);
    D_00337C58->Unknown730->Unknown1C->setAIState(AIS_Countdown);
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's OnUpdate__22cLessonPracticeHandlerR10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonPracticeHandler::OnUpdate(cLessonMan& man)
{
    if (man.Unknown54) {
        man.func_0012FF48(kLessonStatePracticeEnd);
        return;
    }
    if (func_0025BCF8(D_00337C58->Unknown730->func_00181D40(0)->Unknown14->Unknown5820.func_00157978())) {
        man.Unknown64 = 1;
    }
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131220);

INCLUDE_ASM("_Unknown/tu_0012F290", OnLoseState__22cLessonPracticeHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPracticeHandler::OnLoseState(cLessonMan& man)
{
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's OnGainState__25cLessonPracticeEndHandlerR10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonPracticeEndHandler::OnGainState(cLessonMan& man)
{
    D_00337C58->Unknown730->Unknown38->func_001A7848(10, -1);
    D_00337C58->Unknown730->Unknown38->func_001A7860(14, -1);
    D_00337C58->Unknown730->Unknown1C->func_001117F0();
    cPlayer* player = D_00337C58->Unknown730->Unknown1C->Unknown8C[0];
    player->Unknown870->Pad->Unknown2C = 0;
    player->func_0010A1B8();
    man.func_00130E70();
    man.Unknown53C = 240.0f;
    cReplay* replay = D_00337C58->Unknown730->Unknown40;
    if (replay) {
        replay->reset();
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's OnUpdate__25cLessonPracticeEndHandlerR10cLessonMan (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonPracticeEndHandler::OnUpdate(cLessonMan& man)
{
    if (man.func_00130C18() & 0x800) {
        if (man.Selected == 0) {
            D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8668();
            man.func_00130D50();
            man.UnknownB0 = 1;
            D_00337C58->Unknown730->Unknown1C->setAIState(AIS_RestartLesson);
        } else if (man.Selected == 1) {
            D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8668();
            man.func_0014B638();
        } else if (man.Selected == 2) {
            D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8668();
            D_00337C58->Unknown730->LessonMan->func_0012FF48(kLessonStateBase);
        }
    }
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", OnGainState__17cLessonEndHandlerR10cLessonMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cLessonEndHandler::OnGainState(cLessonMan& man)
{
    D_00337C58->Unknown730->Unknown38->func_001A7848(10, -1);
    D_00337C58->Unknown730->Unknown38->func_001A7860(14, -1);
    D_00337C58->Unknown730->Unknown1C->func_001117F0();
    cPlayer* player = D_00337C58->Unknown730->Unknown1C->Unknown8C[0];
    player->Unknown870->Pad->Unknown2C = 0;
    player->func_0010A1B8();
    man.func_00130ED0();
    man.Unknown53C = 330.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", OnUpdate__17cLessonEndHandlerR10cLessonMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cLessonEndHandler::OnUpdate(cLessonMan& man)
{
    if (man.func_00130C18() & 0x800) {
        if (man.Selected == 0) {
            D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8668();
            man.func_00130D50();
            man.UnknownB0 = 1;
            D_00337C58->Unknown730->Unknown1C->setAIState(AIS_RestartLesson);
        } else if (man.Selected == 1) {
            D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8668();
            man.func_0014B638();
        } else if (man.Selected == 2) {
            D_00337C58->Unknown730->Unknown38->func_001A7C48()->func_001A8668();
            D_00337C58->Unknown730->LessonMan->func_0012FF48(kLessonStateBase);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", OnGainState__18cLessonExitHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonExitHandler::OnGainState(cLessonMan& man)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", OnUpdate__18cLessonExitHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonExitHandler::OnUpdate(cLessonMan& man)
{
    D_002852F8.getGame()->Unknown54 = true;
    D_002852F8.getGame()->Unknown38->func_001A32C8(0xA, -1);
    D_002852F8.getGame()->Unknown38->func_001A32C8(0xE, -1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", OnGainState__21cRestartLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cRestartLessonHandler::OnGainState(cAI& ai)
{
    D_002852F8.getGame()->LessonMan->func_0012FF48(2);
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's OnUpdate__21cRestartLessonHandlerR3cAI (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cRestartLessonHandler::OnUpdate(cAI& ai)
{
    D_00337C58->Unknown730->Unknown1C->setAIState(AIS_SelectLesson);
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's OnGainState__18cLoadLessonHandlerR3cAI (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cLoadLessonHandler::OnGainState(cAI& ai)
{
    ai.Unknown4F8 = 1;
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_001315F0);

INCLUDE_ASM("_Unknown/tu_0012F290", OnUpdate__18cLoadLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cLoadLessonHandler::OnUpdate(cAI& ai)
{
    func_001014F0(ai, 0);
    if (*reinterpret_cast<int*>(reinterpret_cast<char*>(&ai) + 0x438) == 0) {
        D_002852F8.getGame()->LessonMan->func_00130DB8();
        D_002852F8.getGame()->LessonMan->func_0012FF48(2);
        func_001011D8(ai, 7);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", OnGainState__17cPreLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cPreLessonHandler::OnGainState(cAI& ai)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", OnUpdate__17cPreLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cPreLessonHandler::OnUpdate(cAI& ai)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", OnGainState__17cEndLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cEndLessonHandler::OnGainState(cAI& ai)
{
    char* player = *reinterpret_cast<char**>(reinterpret_cast<char*>(D_002852F8.getGame()->Unknown1C) + 0x90);
    char* input = *reinterpret_cast<char**>(player + 0x8A0);
    *reinterpret_cast<int*>(*reinterpret_cast<char**>(input) + 0x28) = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", OnUpdate__17cEndLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cEndLessonHandler::OnUpdate(cAI& ai)
{
    ai.Unknown08 += 1.0f / 60.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_001316F0__10cLessonMani);
#ifdef SKIP_ASM
int cLessonMan::func_001316F0(int id)
{
    return func_0019A998(id);
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0014EED0__FPvffiff (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
#include "ui/overlayrecord.h"

void func_0014EED0(void* record, float a, float b, int arg, float c, float d)
{
    tOverlayRecord* entry = static_cast<tOverlayRecord*>(record);
    func_001FC178(record, a, b, entry->ScaleX * c, entry->ScaleY * d, arg);
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0014EEE8__14cUnknown337FE8RC5tARGB (main/lessonman): no function of this game is paired with it
#ifdef SKIP_ASM
void cUnknown337FE8::func_0014EEE8(const tARGB& colour)
{
    func_0014F5F0(colour.A, colour.R, colour.G, colour.B);
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131710);

INCLUDE_ASM("_Unknown/tu_0012F290", func_001317F8);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131818);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131828);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131838);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131848);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131958);

INCLUDE_ASM("_Unknown/tu_0012F290", func_001319B0__14cUnknown295E90ffff);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131A00);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131A08);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131A18__10cLessonMan);
#ifdef SKIP_ASM
int cLessonMan::func_00131A18()
{
    return view(this)->State != 5;
}
#endif


INCLUDE_ASM("_Unknown/tu_0012F290", func_00131A28__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::func_00131A28()
{
}
#endif


INCLUDE_ASM("_Unknown/tu_0012F290", func_00131A30__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::func_00131A30()
{
}
#endif


#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0014EF68__10cLessonMan (main/lessonman): no function of this game is paired with it

#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's __tf10cLessonMan (main/lessonman): no function of this game is paired with it

#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131A38);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131A40);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131A48);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131AA0);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131AC0);

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131B00);

INCLUDE_ASM("_Unknown/tu_0012F290", OnUpdate__18cLessonInitHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonInitHandler::OnUpdate(cLessonMan& man)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", OnLoseState__19cLessonStateHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonStateHandler::OnLoseState(cLessonMan& man)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", OnLoseState__21cRestartLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cRestartLessonHandler::OnLoseState(cAI& ai)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", OnLoseState__17cPreLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cPreLessonHandler::OnLoseState(cAI& ai)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", OnLoseState__18cLoadLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cLoadLessonHandler::OnLoseState(cAI& ai)
{
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's __tf18cLoadLessonHandler (main/lessonman): no function of this game is paired with it
// The unit's .data, at the end of the file (doc/data_sections.md).
char D_0031DF38[] = "|data\\tutorial\\%s%02d.inp";
char D_0031DF58[] = "data/tutorial/%s.big";
char D_0031DF70[] = "data/textures/tb_%s%d%s";
tUnknown31DF88 D_0031DF88[14] = {
    { 29.0f, 9.0f, 127, 512 },
    { 192.0f, 9.0f, 129, 1024 },
    { 34.0f, 0.0f, 128, 4096 },
    { 185.0f, 0.0f, 130, 8192 },
    { 22.0f, 66.0f, 119, 8 },
    { 51.0f, 66.0f, 120, 4 },
    { 38.0f, 76.0f, 122, 2 },
    { 36.0f, 50.0f, 121, 1 },
    { 177.0f, 65.0f, 134, 16 },
    { 198.0f, 46.0f, 132, 32 },
    { 216.0f, 64.0f, 131, 64 },
    { 194.0f, 82.0f, 133, 2048 },
    { 94.0f, 62.0f, 123, 256 },
    { 142.0f, 62.0f, 124, 128 },
};
float D_0031E068 = 1.0f;
float D_0031E06C = 0.004f;
#endif

INCLUDE_ASM("_Unknown/tu_0012F290", func_00131B68__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void func_00131B68(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
