#include "common.h"
#ifdef SKIP_ASM
#include "render/unknown295e90.h"
#include "bxassert.h"
#include "camera/camera.h"
#include "input/padcache.h"
#include "bx/appman.h"
#include "main/game.h"
#include "main/memcard.h"
#include "replay/replay.h"
#include "ui/overlays.h"
#include "ui/replayoverlay.h"
#include "ui/overlaytextcolours.h"
#include "render/font.h"
#include "sound/bxaudio.h"
#include "util/menu.h"
extern "C" {
}
#include "realmem.h"

// Placeholder classes: only the members these functions use. Descriptive names.
struct tUnknown1E64B0 {
    void restoreFlags();
    void saveFlags();
    int isPerView();
    void func_001E64A8();
    int getPopFinishOverlay();
    int getRaceResultsOverlay();
    int getPauseMenuOverlay();
    int getReplayOverlay();
    void func_001E6518();
    int Unknown00;
    int Unknown04;
    char Unknown08[0xC];
    int Unknown14;
    char Unknown18[0x170];
    int Unknown188;
    char Unknown18C[0x29C];
    int IsHidden;
    int Unknown42C;
};
struct tUnknownView {
    void ReplaySetViewportPerspective(float x, float y, float z);
    void ReplaySetViewportWindow(float x, float y, float w, float h);
    cUnknown295E90::tView Views[4];
    int View;
};
// This unit's copy of cBackdropOverlay's inline destructor (the table it stores is D_002B6168, that class's). A unit
// cannot give a destructor a second name, so the copy has a class of its own here.
class cUnknown1E6488 : public cScreenOverlay {
public:
    virtual ~cUnknown1E6488();
};
struct tUnknown1E64F0 {
    char Unknown00[0x18];
    virtual ~tUnknown1E64F0();
};
struct tUnknownPad { // what gOverlayInputPad points to
    int Unknown00;
    int Unknown04;
    int Held;
    int Now;
    char Unknown10[0x18];
    int Unknown28;

    int takePressed() // descriptive name (an inline of the original, inferred)
    {
        int held = Held;
        int now = Now;
        Unknown28 = 0;
        return now & ~held;
    }
};
extern void* D_002B7D20[];
extern "C" {
void PopViewport(cUnknown295E90* manager);
}
struct tUnknownColour {
    float R, G, B, A;
};
struct tUnknownGameView { // the members of cGame two functions here set
    char Unknown000[0x294];
    int Unknown294;
    int Unknown298;
};
class cUnknownTextTable;
const unsigned short* LOCALE_getstr(cUnknownTextTable* table, int id);
extern cPadCache gPadCache;
#include "main/gametable.h"
extern cGameData gGameData;
extern "C" {
void drawDialogue(void* menu, const unsigned short* title, const unsigned short** lines, int count, int selected, int arg);
int MEM_checksum(const void* data, int size);
}
void divideScreen(cGame* game);
void startReplayCamera(int on);
void getReplayCamera(float* a, float* b, float* c, float* d, int* rider);
extern char D_002C5388[];
extern char D_002C5390[];
// Descriptive name: the part of a picture's record this unit reads.
struct tUnknownPicture {
    char Unknown00[8];
    float Unknown08;
    float Unknown0C;
};
// Descriptive names: a picture of the full button list from the list's middle, and a text of it with the lines from it
// to its button.
struct tUnknown2967E0 {
    float X, Y;
    int Picture;
    float OffsetX, OffsetY;
    int Picture2;
    int Unknown18;
};
struct tUnknown296950 {
    float X, Y;
    int Text;
    int Align; // 0 centred, 1 from X, 2 up to X
    float Length, Drop;
    int Picture; // -1 for none
    int Unknown1C;
};
extern tUnknown2967E0 kReplayHelpPictures[13];
extern tUnknown296950 kReplayHelpTexts[18];
extern char D_002C5398[];
extern char D_002C53A0[];
extern "C" {
tUnknownPicture* getOverlayPicture(cScreenOverlay* overlay, int index);
void drawPicture(cScreenOverlay* overlay, int picture, float x, float y, int flags, float width, float height);
extern "C" void beginTimelineView(cReplayControlOverlay* overlay);
}
int getReplayCameraMode();
void moveReplayCamera(int a, float b);
void nextReplayCamera(int a);
// Views of a slot and of the frame it starts in (descriptive names).
struct tUnknownSlotFrame {
    char Unknown00[0x38];
    int Tick;
};
struct tUnknownSlot {
    tUnknownSlotFrame* Frame;
    int Length;
};
// Descriptive name: the pad of a player (cPlayer's input at 0x8A0 starts with it).
// Views of the AI manager's players (ai/aimanager.h's cAI, which can't be included here) and of the replay.
struct tAIPlayersView {
    char Unknown00[0x80];
    int NumPlayers;
    char Unknown84[8];
    int Unknown8C;
    const void* Players[4];
};
static inline void setViewIfLive(cReplay* replay, int view) // descriptive name (inferred)
{
    if (!replay->Loaded) {
        replay->Player = view;
    }
}
// Descriptive name: a text of the application's table.
static inline const unsigned short* appText(int id)
{
    return LOCALE_getstr(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), id);
}
static inline cPadDevice* padOf(const void* player)
{
    return **reinterpret_cast<cPadDevice** const*>(reinterpret_cast<const char*>(player) + 0x8A0);
}
unsigned short* copyText(unsigned short* dest, const unsigned short* src); // copies a 16-bit string
class cUnknown18A0E0 {
public:
    void func_0018A0E0();
};
#endif

INCLUDE_ASM("ui/replayoverlay", __21cReplayControlOverlay);
#ifdef SKIP_ASM
// 98%: the zero stores after the text's width are in another order
cReplayControlOverlay::cReplayControlOverlay()
{
    reinterpret_cast<cUnknown18A0E0*>(Unknown3A8)->func_0018A0E0();
    copyText(Title, LOCALE_getstr(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x9C));
    MessageFont = D_002852F8.getGame()->MenuFont;
    tRect rect;
    MessageFont->textExtent(Title, &rect, 1.0f);
    TitleWidth = rect.W;
    TitleHeight = MessageFont->MaxCharHeight;
    Moving = 0;
    Player = -1;
    PanelSize = 1;
    ViewStart = 0;
    Target = 1;
    RepeatFrames = 0;
    RepeatButton = 0;
    MarkStartTick = 0;
    FrameCount = 0;
    MessageAlpha = 0;
    MessageFrames = 0;
    MessageText = 0;
    FullControls = 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", _$_21cReplayControlOverlay);
#ifdef SKIP_ASM
cReplayControlOverlay::~cReplayControlOverlay()
{
}
#endif

INCLUDE_ASM("ui/replayoverlay", updateOverlay__21cReplayControlOverlay);
#ifdef SKIP_ASM
// 99.9%: two registers swapped in the second frame step's end-of-playback test.
// The update: the message's fade, the panel's buttons, and what the replay is told to do.
void cReplayControlOverlay::updateOverlay()
{
    if (!gOverlayInputPad) {
        return;
    }
    slidePanel();
    if (MessageAlpha > 0.0f) {
        if (MessageFrames > 0) {
            MessageFrames--;
        } else {
            MessageAlpha -= 0.016f;
            if (MessageAlpha < 0.0f) {
                MessageAlpha = 0.0f;
            }
        }
    }
    if (ScrollOffset) {
        if (ScrollOffset < 0) {
            ScrollOffset += 5;
            if (ScrollOffset > 0) {
                ScrollOffset = 0;
            }
        } else {
            ScrollOffset -= 5;
            if (ScrollOffset < 0) {
                ScrollOffset = 0;
            }
        }
    }
    if (IsDimmed) {
        return;
    }
    FrameCount++;
    if (FrameCount > 60) {
        FrameCount = 0;
    }
    if (D_002852F8.getGame()->Replay->isPlaybackStart()) {
        return;
    }
    if (D_002852F8.getGame()->Replay->isPlaybackInput()) {
        Marking = 0;
    }
    if (D_002852F8.getGame()->Replay->isInstantPlayback()) {
        return;
    }
    int command = kReplayCmd_None;
    int pressed = reinterpret_cast<tUnknownPad*>(gOverlayInputPad)->Now & ~reinterpret_cast<tUnknownPad*>(gOverlayInputPad)->Held;
    int held = reinterpret_cast<tUnknownPad*>(gOverlayInputPad)->Now;
    int repeat = RepeatFrames;
    RepeatFrames = 0;
    if (RepeatButton) {
        pressed &= RepeatButton | 0x1E00200;
        held &= RepeatButton | 0x1E00200;
    }
    if (!(held & RepeatButton)) {
        repeat = 0;
    }
    RepeatButton = 0;
    if (pressed & 1) {
        if (Target < PanelSize) {
            gpBXAudio->PlayReplayPanelMove();
            Moving = 1;
            Target++;
        }
    } else if (pressed & 2) {
        if (Target > 0) {
            gpBXAudio->PlayReplayPanelMove();
            Moving = 1;
            Target--;
        }
    }
    int frameStep = held & 0x200;
    if (frameStep) {
        if (pressed & 0x1000) {
            gpBXAudio->ClearAndPurge(0);
            D_002852F8.getGame()->Replay->setPlaylist(0);
            if (D_002852F8.getGame()->Replay->isPlaybackInput()) {
                if (D_002852F8.getGame()->Replay->PlaybackTick) {
                    playMoveSound();
                    command = kReplayCmd_FirstFrame;
                }
            } else {
                playMoveSound();
                command = kReplayCmd_Pause;
            }
        } else if (pressed & 0x2000) {
            gpBXAudio->ClearAndPurge(0);
            D_002852F8.getGame()->Replay->setPlaylist(0);
            if (D_002852F8.getGame()->Replay->isPlaybackInput()) {
                if (!D_002852F8.getGame()->Replay->isEndOfPlayback() &&
                    D_002852F8.getGame()->Replay->PlaybackTick != D_002852F8.getGame()->Replay->RecordTick) {
                    playMoveSound();
                    command = kReplayCmd_LastFrame;
                }
            } else {
                playMoveSound();
                command = kReplayCmd_Pause;
            }
        }
    }
    if (held & 0x200000) {
        if (getReplayCameraMode() == 8) {
            if (frameStep) {
                moveReplayCamera(6, 1.0f);
            } else {
                moveReplayCamera(2, 1.0f);
            }
        }
    } else if (held & 0x400000) {
        if (getReplayCameraMode() == 8) {
            if (frameStep) {
                moveReplayCamera(7, 1.0f);
            } else {
                moveReplayCamera(3, 1.0f);
            }
        }
    } else if (held & 0x1000000) {
        if (getReplayCameraMode() == 8) {
            if (frameStep) {
                moveReplayCamera(8, 1.0f);
            } else {
                moveReplayCamera(0, 1.0f);
            }
        }
    } else if (held & 0x800000) {
        if (getReplayCameraMode() == 8) {
            if (frameStep) {
                moveReplayCamera(9, 1.0f);
            } else {
                moveReplayCamera(1, 1.0f);
            }
        }
    }
    if (!(held & 0x1E00200) || (pressed & 0x400) || (held & 0x400)) {
        if ((pressed & 0x1000) || (held & 0x1000)) {
            RepeatButton = 0x1000;
            if (repeat && repeat < 15) {
                RepeatFrames = ++repeat;
            } else {
                repeat = 0;
            }
            if (!repeat) {
                if (D_002852F8.getGame()->Replay->isPlaybackInput()) {
                    if (D_002852F8.getGame()->Replay->PlaybackTick) {
                        gpBXAudio->ClearAndPurge(0);
                        if (pressed & 0x1000) {
                            playMoveSound();
                        }
                        command = kReplayCmd_PrevFrame;
                        RepeatFrames = 1;
                    }
                } else {
                    playMoveSound();
                    command = kReplayCmd_Pause;
                    RepeatButton = 0;
                }
            }
        } else if ((pressed & 0x2000) || (held & 0x2000)) {
            RepeatButton = 0x2000;
            if (repeat && repeat < 15) {
                RepeatFrames = ++repeat;
            } else {
                repeat = 0;
            }
            if (!repeat) {
                if (D_002852F8.getGame()->Replay->isPlaybackInput()) {
                    if (D_002852F8.getGame()->Replay->PlaybackTick != D_002852F8.getGame()->Replay->RecordTick) {
                        gpBXAudio->ClearAndPurge(0);
                        if (pressed & 0x2000) {
                            playMoveSound();
                        }
                        command = kReplayCmd_NextFrame;
                        RepeatFrames = 1;
                    }
                } else {
                    playMoveSound();
                    command = kReplayCmd_Pause;
                    RepeatButton = 0;
                }
            }
        } else if ((pressed & 0x400) || (held & 0x400)) {
            if (FullControls && !D_002852F8.getGame()->Replay->isEndOfPlayback()) {
                if (!repeat || repeat >= 15) {
                    if (pressed & 0x400) {
                        playMoveSound();
                    }
                    command = kReplayCmd_Step;
                }
                RepeatButton = 0x400;
                RepeatFrames = ++repeat;
            }
        } else if (pressed & 0x20) {
            if (FullControls) {
                D_002852F8.getGame()->Replay->setPlaylist(0);
                if (D_002852F8.getGame()->Replay->isPlaybackInput()) {
                    if (!D_002852F8.getGame()->Replay->PlaybackTick) {
                        playMoveSound();
                        showMessage(0xE1);
                    } else if (D_002852F8.getGame()->Replay->removeCameraCut(D_002852F8.getGame()->Replay->PlaybackTick)) {
                        playMoveSound();
                        showMessage(0xCA);
                    }
                } else {
                    playMoveSound();
                    command = kReplayCmd_Pause;
                }
            }
        } else if (pressed & 0x10) {
            if (FullControls) {
                D_002852F8.getGame()->Replay->setPlaylist(0);
                if (D_002852F8.getGame()->Replay->isPlaybackInput()) {
                    if (D_002852F8.getGame()->Replay->removeHighlight()) {
                        playMoveSound();
                        showMessage(0xCB);
                    }
                } else {
                    playMoveSound();
                    command = 7;
                }
            }
        } else if (pressed & 0x40) {
            if (FullControls) {
                D_002852F8.getGame()->Replay->setPlaylist(0);
                if (D_002852F8.getGame()->Replay->isPlaybackInput()) {
                    if (!D_002852F8.getGame()->Replay->isEndOfPlayback()) {
                        int result = D_002852F8.getGame()->Replay->canAddHighlight();
                        if (result == 1) {
                            playMoveSound();
                            Marking = result;
                            MarkStartTick = D_002852F8.getGame()->Replay->PlaybackTick;
                            command = 8;
                        } else if (!D_002852F8.getGame()->Replay->canAddHighlight()) {
                            playMoveSound();
                            showMessage(0xCC);
                        }
                    }
                } else {
                    playMoveSound();
                    command = kReplayCmd_Pause;
                }
            }
        } else if (pressed & 0x800) {
            if (D_002852F8.getGame()->Replay->isPlaybackInput()) {
                if (!D_002852F8.getGame()->Replay->isEndOfPlayback()) {
                    playMoveSound();
                    D_002852F8.getGame()->Replay->setPlaylist(0);
                    command = 6;
                }
            } else {
                playMoveSound();
                D_002852F8.getGame()->Replay->setPlaylist(0);
                command = 7;
            }
        } else if (pressed & 0x80) {
            // nothing
        } else if (pressed & 0x100) {
            playMoveSound();
            gpBXAudio->PlayReplayCameraChange();
            nextReplayCamera(1);
            if (!FullControls && getReplayCameraMode() == 8) {
                nextReplayCamera(1);
            }
            D_002852F8.getGame()->Replay->updateCameraCut(D_002852F8.getGame()->Replay->PlaybackTick);
        } else if (pressed & 0xC) {
            if (reinterpret_cast<tAIPlayersView*>(D_002852F8.getGame()->AI)->Unknown8C >= 2) {
                playMoveSound();
                D_002852F8.getGame()->Replay->applyCamera();
                if (pressed & 4) {
                    moveReplayCamera(4, 1.0f);
                } else {
                    moveReplayCamera(5, 1.0f);
                }
                D_002852F8.getGame()->Replay->updateCameraCut(D_002852F8.getGame()->Replay->PlaybackTick);
            }
        } else if (pressed & 0x100000) {
            if (FullControls) {
                if (D_002852F8.getGame()->Replay->isPlaybackInput()) {
                    reinterpret_cast<cUnknown18A0E0*>(Unknown3A8)->func_0018A0E0();
                    for (int i = 0; i < SaveInfo.SlotCount; i++) {
                        slots()->add(SaveInfo.Slots[i]);
                    }
                    if (slots()->count() > 0) {
                        if (slots()->seekPrev(D_002852F8.getGame()->Replay->PlaybackTick)) {
                            playMoveSound();
                            slots()->seekPrev(D_002852F8.getGame()->Replay->PlaybackTick);
                            D_002852F8.getGame()->Replay->setPlaylist(slots());
                            command = 10;
                        }
                    } else {
                        D_002852F8.getGame()->Replay->setPlaylist(0);
                    }
                } else {
                    playMoveSound();
                    D_002852F8.getGame()->Replay->setPlaylist(0);
                    command = 7;
                }
            }
        } else if (pressed & 0x80000) {
            if (FullControls) {
                if (D_002852F8.getGame()->Replay->isPlaybackInput()) {
                    reinterpret_cast<cUnknown18A0E0*>(Unknown3A8)->func_0018A0E0();
                    for (int i = 0; i < SaveInfo.SlotCount; i++) {
                        slots()->add(SaveInfo.Slots[i]);
                    }
                    if (slots()->count() > 0) {
                        if (slots()->seekNext(D_002852F8.getGame()->Replay->PlaybackTick)) {
                            playMoveSound();
                            D_002852F8.getGame()->Replay->setPlaylist(slots());
                            command = 9;
                        }
                    } else {
                        D_002852F8.getGame()->Replay->setPlaylist(0);
                    }
                } else {
                    playMoveSound();
                    D_002852F8.getGame()->Replay->setPlaylist(0);
                    command = 7;
                }
            }
        } else if (pressed & 0x20000) {
            if (FullControls) {
                if (D_002852F8.getGame()->Replay->isPlaybackInput()) {
                    reinterpret_cast<cUnknown18A0E0*>(Unknown3A8)->func_0018A0E0();
                    for (int i = 0; i < SaveInfo.SlotCount; i++) {
                        cHighlight* slot = SaveInfo.Slots[i];
                        int end = reinterpret_cast<tUnknownSlot*>(slot)->Frame->Tick + reinterpret_cast<tUnknownSlot*>(slot)->Length;
                        if (end >= static_cast<int>(D_002852F8.getGame()->Replay->PlaybackTick)) {
                            slots()->add(slot);
                        }
                    }
                    if (slots()->count() > 0) {
                        playMoveSound();
                        slots()->setCurrent(0);
                        D_002852F8.getGame()->Replay->setPlaylist(slots());
                        command = 6;
                    }
                } else {
                    playMoveSound();
                    D_002852F8.getGame()->Replay->setPlaylist(0);
                    command = 7;
                }
            }
        } else if (pressed & 0x40000) {
            if (FullControls && slots()->count() > 0) {
                D_002852F8.getGame()->Replay->setPlaylist(0);
                if (!D_002852F8.getGame()->Replay->isPlaybackInput()) {
                    playMoveSound();
                    command = kReplayCmd_Pause;
                }
            }
        } else if (pressed & 0x8000) {
            if (FullControls) {
                if (D_002852F8.getGame()->Replay->isPlaybackInput()) {
                    if (D_002852F8.getGame()->Replay->hasCameraRoom()) {
                        if (D_002852F8.getGame()->Replay->addCameraCut(D_002852F8.getGame()->Replay->PlaybackTick)) {
                            playMoveSound();
                            showMessage(0xCE);
                        }
                    } else {
                        playMoveSound();
                        showMessage(0xCD);
                    }
                } else {
                    command = kReplayCmd_Pause;
                }
            }
        }
    }
    if ((held & 0x1E00000) && FullControls && getReplayCameraMode() == 8) {
        D_002852F8.getGame()->Replay->updateCameraCut(D_002852F8.getGame()->Replay->PlaybackTick);
    }
    if (command == kReplayCmd_None) {
        if (D_002852F8.getGame()->Replay->isPlaybackInput()) {
            gpBXAudio->PauseAudio();
        }
    } else if (command == kReplayCmd_PlayPause) {
        gpBXAudio->ResumeAudio();
    } else {
        gpBXAudio->PauseAudio();
    }
    if (command) {
        D_002852F8.getGame()->Replay->Cmd = command;
    }
    D_002852F8.getGame()->Replay->fillSaveInfo(&SaveInfo);
    int length = SaveInfo.Length;
    if (length > 0 && length < 1800) {
        ViewTicks = length;
        ScrollTicks = 1;
    } else {
        ViewTicks = 1800;
        ScrollTicks = ViewTicks / 10;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", onShow__21cReplayControlOverlayi);
#ifdef SKIP_ASM
// 95%: the order of the float stores and of their constants differs
void cReplayControlOverlay::onShow(int arg)
{
    Player = 0;
    FullControls = gGameData.Unknown076C == 1;
    for (int i = 0; i < reinterpret_cast<tAIPlayersView*>(D_002852F8.getGame()->AI)->NumPlayers; i++) {
        if (padOf(reinterpret_cast<tAIPlayersView*>(D_002852F8.getGame()->AI)->Players[i]) == gOverlayInputPad) {
            Player = i;
            break;
        }
    }
    setViewIfLive(D_002852F8.getGame()->Replay, Player);
    Player = D_002852F8.getGame()->Replay->Player;
    D_002852F8.getGame()->Replay->fillSaveInfo(&SaveInfo);
    D_002852F8.getGame()->Replay->Cmd = kReplayCmd_FirstFrame;
    if (FullControls) {
        ControlsTop = 360.0f;
        FullTop = 80.0f;
        PanelSize = 2;
        Target = 1;
    } else {
        PanelSize = 1;
        ControlsTop = 360.0f;
        FullTop = 360.0f;
        Target = 0;
    }
    PanelLeft = 0.0f;
    IsDimmed = 0;
    IsHidden = 0;
    MarkStartTick = 0;
    ScrollOffset = 0;
    PanelRight = 640.0f;
    Unknown104 = 640.0f;
    PanelCentre = 320.0f;
    snapPanel();
}
#endif

INCLUDE_ASM("ui/replayoverlay", snapPanel__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::snapPanel()
{
    if (Target == 2) {
        PanelTop = FullTop;
    } else if (Target == 1) {
        PanelTop = ControlsTop;
    } else {
        PanelTop = 480.0f;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", slidePanel__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::slidePanel()
{
    float current = PanelTop;
    Moving = 0;
    float target;
    if (Target == 2) {
        target = FullTop;
    } else if (Target == 1) {
        target = ControlsTop;
    } else {
        target = 480.0f;
    }
    if (current != target) {
        current = target;
    }
    if (PanelTop != current) {
        if (PanelTop < current) {
            PanelTop += 6.0f;
            if (current < PanelTop) {
                PanelTop = current;
            }
        } else {
            PanelTop -= 6.0f;
            if (PanelTop < current) {
                PanelTop = current;
            }
        }
        Moving = 1;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", onHide__21cReplayControlOverlayi);
#ifdef SKIP_ASM
void cReplayControlOverlay::onHide(int arg)
{
    if (!D_002852F8.getGame()->Replay->Loaded) {
        startReplayCamera(0);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", renderBack__21cReplayControlOverlay);
#ifdef SKIP_ASM
// Draws the panel: its backdrop, the recording's indicator, the buttons' pictures and then the panel's contents.
void cReplayControlOverlay::renderBack()
{
    if (IsHidden) {
        return;
    }
    D_00295E90.SetBlendMode(GM_BLEND_ALPHA);
    D_00295E90.SetTextureClamp(1);
    D_00295E90.SetDepthMask(0);
    tARGB shadow(0.35f, 1.0f, 1.0f, 1.0f);
    tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB red(1.0f, 1.0f, 0.0f, 0.0f);
    tARGB green(1.0f, 0.0f, 1.0f, 0.0f);
    tARGB yellow(1.0f, 1.0f, 0.8784314f, 0.13725491f);
    if (IsDimmed) {
        shadow = tARGB(0.25f, 0.4f, 0.4f, 0.4f);
        white = tARGB(0.5f, 0.4f, 0.4f, 0.4f);
        red = tARGB(1.0f, 0.4f, 0.0f, 0.0f);
        green = tARGB(1.0f, 0.0f, 0.4f, 0.0f);
        yellow = tARGB(1.0f, 0.4f, 0.4f, 0.0f);
    }
    if (Moving || Target) {
        D_00295E90.SetDrawLayer(0xA);
        if (IsDimmed) {
            D_00295E90.BoarderRenderSetTexture(-1, 1);
            gShapeRenderer.setColour(0.8f, 0.1f, 0.1f, 0.1f);
            gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
        } else {
            D_00295E90.BoarderRenderSetTexture(-1, 1);
            gShapeRenderer.setColour(0.7f, 0.1f, 0.1f, 0.1f);
            gShapeRenderer.drawRect(PanelLeft, PanelTop, Unknown104, 480.0f - PanelTop);
        }
        D_00295E90.SetDrawLayer(0xB);
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        drawPicture(this, 0x4E, PanelLeft, PanelTop, 0, Unknown104, 480.0f - PanelTop);
        D_00295E90.SetDrawLayer(0xC);
        D_00295E90.BoarderRenderSetTexture(-1, 1);
        gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
        gShapeRenderer.drawRect(PanelLeft, PanelTop - 12.0f, Unknown104, 24.0f);
    }
    D_00295E90.SetDrawLayer(0xD);
    if (Marking) {
        gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
        drawPicture(this, 0x52, PanelLeft + Unknown104 - 100.0f, PanelTop - 32.0f, 0x20, 0.5f, 0.5f);
        if (FrameCount < 30) {
            gShapeRenderer.setColour(red);
            drawPicture(this, 0x6C, PanelLeft + Unknown104 - 99.0f, PanelTop - 32.0f, 0x20, 0.67f, 0.67f);
        }
    }
    if (!Moving && !(Target == PanelSize && FullControls)) {
        gShapeRenderer.setColour(white);
        drawPicture(this, 0x74, PanelLeft + 45.0f, PanelTop - 43.0f, 0x20, 1.0f, 1.0f);
        D_00295E90.SetDrawLayer(0xE);
        gShapeRenderer.setColour(shadow);
        drawPicture(this, 0x60, PanelLeft + 46.0f, PanelTop - 43.0f, 0x20, 1.0f, 1.0f);
        D_00295E90.SetDrawLayer(0xF);
        if (Target == PanelSize) {
            gShapeRenderer.setColour(yellow);
            drawPicture(this, 0x71, PanelLeft + 45.0f, PanelTop - 18.0f, 0x20, 1.0f, 1.0f);
            gShapeRenderer.setColour(white);
            drawPicture(this, 0x7B, PanelLeft + 46.0f, PanelTop - 33.0f, 0x20, 1.0f, 1.0f);
        } else {
            gShapeRenderer.setColour(yellow);
            drawPicture(this, 0x70, PanelLeft + 45.0f, PanelTop - 68.0f, 0x20, 1.0f, 1.0f);
            gShapeRenderer.setColour(white);
            drawPicture(this, 0x7A, PanelLeft + 45.0f, PanelTop - 52.0f, 0x20, 1.0f, 1.0f);
        }
    }
    D_00295E90.SetDrawLayer(0xD);
    if (FullControls) {
        drawTimeline();
        drawTimelineMarks();
        drawStateText();
        drawHelp();
    } else {
        drawStateText();
        drawShortHelp();
    }
    D_00295E90.SetDepthMask(1);
}
#endif

INCLUDE_ASM("ui/replayoverlay", drawStateText__21cReplayControlOverlay);
#ifdef SKIP_ASM
// 97.8%: checked against the assembly; registers, and the settings' rider name is addressed in one step; agrees with retail when run (200 trials, 93% covered).
// The panel's texts: the title, the camera's and the rider's names, the message and the prompts.
void cReplayControlOverlay::drawStateText()
{
    float alpha = 1.0f;
    if (IsDimmed) {
        alpha = 0.5f;
    }
    D_00295E90.SetBlendMode(GM_BLEND_ALPHA);
    tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB yellow(1.0f, 1.0f, 0.8784314f, 0.13725491f);
    if (IsDimmed) {
        white = tARGB(0.5f, 0.4f, 0.4f, 0.4f);
        yellow = tARGB(0.5f, 0.4f, 0.4f, 0.0f);
    }
    gShapeRenderer.setColour(yellow); // the title; the other texts are white
    MessageFont->textShadowed(1.2f, 20.0f, 20.0f, Title);
    if (Moving || Target) {
        int text;
        switch (getReplayCameraMode()) {
        case 1:
            text = 0xD8;
            break;
        case 2:
            text = 0xD9;
            break;
        case 8:
            text = 0xDA;
            break;
        case 5:
            text = 0xCF;
            break;
        case 6:
            text = 0xD0;
            break;
        case 3:
            text = 0xD1;
            break;
        case 7:
            text = 0xD2;
            break;
        case 10:
            text = -1;
            break;
        default:
            text = 0xD3;
            break;
        }
        gShapeRenderer.setColour(white);
        float x = PanelLeft + 20.0f;
        float y = PanelTop - 10.0f;
        if (text == -1) {
            MessageFont->textExtent(D_002C5388, 0, 1.0f);
            MessageFont->text(x, y, D_002C5388);
        } else {
            MessageFont->textExtent(appText(text), 0, 1.0f);
            MessageFont->text(x, y, appText(text));
        }
        float a;
        float b;
        float c;
        float d;
        int rider = 0;
        getReplayCamera(&a, &b, &c, &d, &rider);
        ASSERT(rider >= 0 && rider < reinterpret_cast<tAIPlayersView*>(D_002852F8.getGame()->AI)->Unknown8C);
        const char* name = reinterpret_cast<const char*>(&gGameData) + rider * 0x68 + 0x1280;
        float right = PanelRight - 36.0f;
        MessageFont->text(right - MessageFont->textExtent(name, 0, 1.0f), y, name);
    }
    if (Marking) {
        gShapeRenderer.setColour(1.0f, 1.0f, 0.0f, 0.0f);
        D_002852F8.getGame()->TitleFont->textShadowed(PanelLeft + Unknown104 - 80.0f, PanelTop - 38.0f, D_002C5390);
    }
    if (MessageAlpha > 0.0f) {
        gShapeRenderer.setColour(MessageAlpha, 1.0f, 0.0f, 0.0f);
        float width = MessageFont->textExtent(appText(MessageText), 0, 1.0f);
        float x = PanelLeft + (PanelRight - PanelLeft) * 0.5f - width * 0.5f;
        float y = PanelTop - 42.0f;
        MessageFont->text(x, y, appText(MessageText));
    }
    if (!Moving) {
        gShapeRenderer.setColour(white);
        if (Target == PanelSize) {
            if (!FullControls) {
                float x = PanelLeft + 70.0f;
                float y = PanelTop - 39.0f;
                MessageFont->textShadowed(x, y, appText(0xD5));
            }
        } else {
            float x = PanelLeft + 70.0f;
            float y = PanelTop - 39.0f;
            MessageFont->textShadowed(x, y, appText(0xD4));
        }
    }
    if (D_002852F8.getGame()->Replay->isEndOfPlayback()) {
        cFont* font = D_002852F8.getGame()->MenuFont;
        float width = font->textExtent(appText(0xE0), 0, 1.0f);
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        float x = 320.0f - width * 0.5f;
        font = D_002852F8.getGame()->MenuFont;
        float y = PanelTop - 60.0f;
        font->textShadowed(x, y, appText(0xE0));
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", drawTimelineMarks__21cReplayControlOverlay);
#ifdef SKIP_ASM
// 98.6%: checked against the assembly; registers and order around the colours' first stores and the marked part
// The panel's close view of the recording: the kept slots, the marked part, the camera cuts, the frames and where the
// replay is.
void cReplayControlOverlay::drawTimelineMarks()
{
    if (!Moving && !Target) {
        return;
    }
    beginTimelineView(this);
    int now = D_002852F8.getGame()->Replay->PlaybackTick;
    tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB red(0.7f, 1.0f, 0.0f, 0.0f);
    tARGB yellow(0.7f, 1.0f, 1.0f, 0.0f);
    tARGB green(0.5f, 0.0f, 1.0f, 0.0f);
    tARGB grey(1.0f, 0.2f, 0.2f, 0.2f);
    tARGB marked(0.5f, 1.0f, 0.0f, 0.0f);
    if (IsDimmed) {
        white = tARGB(1.0f, 0.4f, 0.4f, 0.4f);
        red = tARGB(0.7f, 0.4f, 0.0f, 0.0f);
        yellow = tARGB(0.7f, 0.4f, 0.4f, 0.0f);
        green = tARGB(0.1f, 0.0f, 0.4f, 0.0f);
        marked = tARGB(0.5f, 0.4f, 0.0f, 0.0f);
    }
    D_00295E90.SetBlendMode(GM_BLEND_ALPHA);
    D_00295E90.SetTextureClamp(1);
    if (ViewStart + ViewTicks < now) {
        ScrollOffset = 1 - ScrollTicks;
        ViewStart = now - (ViewTicks - ScrollTicks);
    } else if (now < ViewStart) {
        ViewStart = now - ScrollTicks;
        ScrollOffset = ScrollTicks - 1;
    }
    int last = SaveInfo.Length - ViewTicks;
    if (last < ViewStart) {
        ViewStart = last;
        ScrollOffset = 0;
    }
    if (ViewStart < 0) {
        ViewStart = 0;
        ScrollOffset = 0;
    }
    int first = ViewStart + ScrollOffset;
    int i;
    bool atSlot = false;
    float height = getOverlayPicture(this, 0x54)->Unknown0C * 0.85f;
    float y = PanelTop * (448.0f / 480.0f) + 68.92308f;
    float half = height * 0.5f - 1.0f;
    float left = PanelCentre * 0.8f + 15.0f - 179.2f;
    gShapeRenderer.setColour(white);
    drawBar(1, PanelCentre * 0.8f - 179.2f, y - height * 0.5f, 358.4f, height);
    D_00295E90.BoarderRenderSetTexture(-1, 1);
    gShapeRenderer.setColour(green);
    for (i = 0; i < SaveInfo.SlotCount; i++) {
        int start = reinterpret_cast<tUnknownSlot*>(SaveInfo.Slots[i])->Frame->Tick;
        int end = start + reinterpret_cast<tUnknownSlot*>(SaveInfo.Slots[i])->Length;
        int to = first + ViewTicks;
        if (first < end && start < to) {
            int from = first < start ? start : first;
            if (end < to) {
                to = end;
            }
            drawBar(1, left + static_cast<float>(from - first) / ViewTicks * 328.4f, y - height * 0.5f,
                          static_cast<float>(to - from) / ViewTicks * 328.4f, height);
        }
        if (reinterpret_cast<tUnknownSlot*>(SaveInfo.Slots[i])->Frame->Tick == now) {
            atSlot = true;
        }
    }
    if (FullControls && Marking) {
        gShapeRenderer.setColour(marked);
        int from = MarkStartTick;
        int to = first + ViewTicks;
        int tick = D_002852F8.getGame()->Replay->PlaybackTick;
        if (first > from) {
            from = first;
        }
        if (tick < to) {
            to = tick;
        }
        drawBar(1, left + static_cast<float>(from - first) / ViewTicks * 328.4f, y - height * 0.5f,
                      static_cast<float>(to - from) / ViewTicks * 328.4f, height);
    }
    if (FullControls) {
        D_00295E90.BoarderRenderSetTexture(-1, 1);
        for (i = 0; i < SaveInfo.CameraTrack->count(); i++) {
            int tick = SaveInfo.CameraTrack->getTick(i);
            if (first + ViewTicks < tick) {
                break;
            }
            if (tick >= first) {
                if (D_002852F8.getGame()->Replay->isPlaybackInput() &&
                    tick == static_cast<int>(D_002852F8.getGame()->Replay->PlaybackTick)) {
                    gShapeRenderer.setColour(yellow);
                } else {
                    gShapeRenderer.setColour(0.8f, 1.0f, 0.0f, 0.0f);
                }
                float x = static_cast<int>(left + static_cast<float>(tick - first) / ViewTicks * 328.4f);
                gShapeRenderer.drawLine(x, y - (half + 6.0f), x, y - half);
                gShapeRenderer.drawLine(x + 1.0f, y - (half + 6.0f), x + 1.0f, y - half);
                gShapeRenderer.drawRect(x - 1.0f, y - (half + 6.0f + 4.0f), 4.0f, 4.0f);
            }
        }
    }
    gShapeRenderer.setColour(grey);
    for (i = 0; i < SaveInfo.FrameCount; i++) {
        int tick = SaveInfo.FrameTicks[i];
        if (first + ViewTicks < tick) {
            break;
        }
        if (tick >= first) {
            float x = left + static_cast<float>(tick - first) / ViewTicks * 328.4f;
            gShapeRenderer.drawLine(x, y - half, x, y + half);
            gShapeRenderer.drawLine(x + 1.0f, y - half, x + 1.0f, y + half);
        }
    }
    gShapeRenderer.setColour(white);
    drawBar(2, PanelCentre * 0.8f - 179.2f, y - height * 0.5f, 358.4f, height);
    if (now >= first && !(first + ViewTicks < now)) {
        float x = left + (static_cast<float>(now) - static_cast<float>(first)) / ViewTicks * 328.4f;
        if (atSlot) {
            gShapeRenderer.setColour(yellow);
        } else {
            gShapeRenderer.setColour(red);
        }
        x -= 2.0f;
        y -= half + 2.0f;
        drawPicture(this, 0x54, x - 1.0f, y - 4.0f, 0, 7.0f, 1.2f);
    }
    endTimelineView();
}
#endif

INCLUDE_ASM("ui/replayoverlay", showMessage__21cReplayControlOverlayi);
#ifdef SKIP_ASM
void cReplayControlOverlay::showMessage(int value)
{
    MessageAlpha = 1.0f;
    MessageText = value;
    MessageFrames = 60;
}
#endif

INCLUDE_ASM("ui/replayoverlay", drawTimeline__21cReplayControlOverlay);
#ifdef SKIP_ASM
// 99.3%: checked against the assembly; the delay slot of the first drawLine
// The panel's view of the whole recording: the camera cuts, the kept slots, the marked part and where the replay is.
void cReplayControlOverlay::drawTimeline()
{
    if (!Moving && !Target) {
        return;
    }
    beginTimelineView(this);
    tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB yellow(0.7f, 1.0f, 1.0f, 0.0f);
    tARGB red(0.8f, 1.0f, 0.0f, 0.0f);
    tARGB marked(0.5f, 1.0f, 0.0f, 0.0f);
    tARGB green(0.5f, 0.0f, 1.0f, 0.0f);
    if (IsDimmed) {
        white = tARGB(1.0f, 0.4f, 0.4f, 0.4f);
        red = tARGB(1.0f, 0.4f, 0.0f, 0.0f);
        green = tARGB(0.1f, 0.0f, 0.4f, 0.0f);
        marked = tARGB(0.5f, 0.4f, 0.0f, 0.0f);
    }
    float now = static_cast<int>(D_002852F8.getGame()->Replay->PlaybackTick);
    float total = SaveInfo.Length;
    float left = PanelCentre * 0.8f - 204.8f;
    float y = PanelTop * (448.0f / 480.0f) + 26.046511f;
    float progress = now / total;
    D_00295E90.SetBlendMode(GM_BLEND_ALPHA);
    gShapeRenderer.setColour(white);
    drawBar(1, left, y, 409.6f, 9.0f);
    D_00295E90.BoarderRenderSetTexture(-1, 1);
    if (FullControls) {
        for (int i = 1; i < SaveInfo.CameraTrack->count(); i++) {
            int tick = SaveInfo.CameraTrack->getTick(i);
            if (D_002852F8.getGame()->Replay->isPlaybackInput() &&
                tick == static_cast<int>(D_002852F8.getGame()->Replay->PlaybackTick)) {
                gShapeRenderer.setColour(yellow);
            } else {
                gShapeRenderer.setColour(0.8f, 1.0f, 0.0f, 0.0f);
            }
            float x = left + tick / total * 409.6f;
            gShapeRenderer.drawLine(x, y - 6.0f, x, y);
            x += 1.0f;
            gShapeRenderer.drawLine(x, y - 6.0f, x, y);
        }
    }
    gShapeRenderer.setColour(green);
    bool atSlot = false;
    for (int i = 0; i < SaveInfo.SlotCount; i++) {
        float start = static_cast<unsigned int>(reinterpret_cast<tUnknownSlot*>(SaveInfo.Slots[i])->Frame->Tick);
        float length = static_cast<unsigned int>(reinterpret_cast<tUnknownSlot*>(SaveInfo.Slots[i])->Length);
        float end = start + length;
        float offset = start / total * 409.6f;
        if (SaveInfo.Length < end) {
            length = SaveInfo.Length - start;
        }
        drawBar(1, left + offset, y, length / total * 409.6f, 9.0f);
        if (static_cast<int>(reinterpret_cast<tUnknownSlot*>(SaveInfo.Slots[i])->Frame->Tick) == now) {
            atSlot = true;
        }
    }
    if (FullControls && Marking) {
        gShapeRenderer.setColour(marked);
        float width = static_cast<int>(D_002852F8.getGame()->Replay->PlaybackTick - MarkStartTick) / total * 409.6f;
        drawBar(1, left + MarkStartTick / total * 409.6f, y, width, 9.0f);
    }
    gShapeRenderer.setColour(white);
    drawBar(2, left, y, 409.6f, 9.0f);
    if (atSlot) {
        gShapeRenderer.setColour(yellow);
    } else {
        gShapeRenderer.setColour(red);
    }
    drawPicture(this, 0x54, left + progress * 409.6f - 2.0f, y - 4.0f, 0, 5.0f, 0.6f);
    endTimelineView();
}
#endif

INCLUDE_ASM("ui/replayoverlay", beginTimelineView);
#ifdef SKIP_ASM
// Descriptive name: a flat 512 by 448 view pushed over the current one, its matrix the identity (checked against the
// assembly).
extern "C" void beginTimelineView(cReplayControlOverlay* overlay)
{
    ASSERT(D_00295E90.mViewportStackIdx < 3);
    cUnknown295E90::tView* view = &D_00295E90.ViewportStack[D_00295E90.mViewportStackIdx];
    view[1] = view[0];
    D_00295E90.mViewportStackIdx++;
    D_00295E90.setOrtho(0.0f, 0.0f, 512.0f, 448.0f, 0.0f, 1000.0f);
    D_00295E90.CurrentView->identity();
    D_002913B0.setView(*D_00295E90.CurrentView);
}
#endif

INCLUDE_ASM("ui/replayoverlay", endTimelineView__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::endTimelineView()
{
    PopViewport(&D_00295E90);
}
#endif

INCLUDE_ASM("ui/replayoverlay", drawShortHelp__21cReplayControlOverlay);
#ifdef SKIP_ASM
// 98.8%: checked against the assembly; registers and the order of the first stores
// The short list of the buttons, without the replay's controls.
void cReplayControlOverlay::drawShortHelp()
{
    tARGB shadow(0.35f, 1.0f, 1.0f, 1.0f);
    tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB textColour(1.0f, 1.0f, 1.0f, 1.0f);
    if (IsDimmed) {
        shadow = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
        white = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
        textColour = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
    }
    float textX0 = 20.0f;
    float textX2 = 420.0f;
    float pictureX0 = 130.0f;
    float pictureX1 = 345.0f;
    float pictureX2 = 575.0f;
    D_00295E90.SetDrawLayer(0xD);
    D_00295E90.SetBlendMode(GM_BLEND_ALPHA);
    gShapeRenderer.setColour(white);
    float shift = MessageFont->MaxCharHeight * 0.5f;
    if (D_002852F8.Language == 1) {
        shift -= 1.0f;
        pictureX0 = 150.0f;
        textX2 = 450.0f;
        pictureX1 = 375.0f;
        pictureX2 = 570.0f;
    }
    float y0 = PanelTop + 40.0f;
    float y1 = PanelTop + 88.0f;
    drawPicture(this, 0x5A, pictureX0, y0, 0x20, 1.0f, 1.0f);
    drawPicture(this, 0x58, pictureX0, y0, 0x20, 1.0f, 1.0f);
    drawPicture(this, 0x72, pictureX0, y1, 0x20, 1.0f, 1.0f);
    drawPicture(this, 0x5E, pictureX0, y1, 0x20, 1.0f, 1.0f);
    drawPicture(this, 0x73, pictureX1, y0 - 1.0f, 0x20, 1.0f, 1.0f);
    drawPicture(this, 0x5D, pictureX1, y0 - 1.0f, 0x20, 1.0f, 1.0f);
    drawPicture(this, 0x76, pictureX2, y0, 0x20, 1.0f, 1.0f);
    drawPicture(this, 0x64, pictureX2, y0 + 1.0f, 0x20, 1.0f, 1.0f);
    y0 -= shift;
    drawPicture(this, 0x76, pictureX2, y1, 0x20, 1.0f, 1.0f);
    drawPicture(this, 0x62, pictureX2, y1 + 1.0f, 0x20, 1.0f, 1.0f);
    drawPicture(this, 0x6F, pictureX1 + 22.0f, y1 - 6.0f, 0, 1.0f, 1.0f);
    drawPicture(this, 0x6E, pictureX1 - 22.0f, y1 - 6.0f, 8, 1.0f, 1.0f);
    drawPicture(this, 0x74, pictureX1, y1, 0x20, 1.0f, 1.0f);
    gShapeRenderer.setColour(shadow);
    D_00295E90.SetDrawLayer(0xE);
    drawPicture(this, 0x60, pictureX1 + 1.0f, y1, 0x20, 1.0f, 1.0f);
    gShapeRenderer.setColour(white);
    D_00295E90.SetDrawLayer(0xF);
    drawPicture(this, 0x78, pictureX1 - 10.0f, y1, 0x20, 1.0f, 1.0f);
    drawPicture(this, 0x79, pictureX1 + 10.0f, y1, 0x20, 1.0f, 1.0f);
    y1 -= shift;
    D_00295E90.SetDrawLayer(0xD);
    MessageFont->textShadowed(textX0, y0, appText(0xC7));
    MessageFont->textShadowed(textX0, y1, appText(0xC0));
    MessageFont->textShadowed(190.0f, y0, appText(0xBF));
    MessageFont->textShadowed(190.0f, y1, appText(0xC3));
    MessageFont->textShadowed(textX2, y0, appText(0xBE));
    MessageFont->textShadowed(textX2, y1, appText(0xBD));
    const char* start = D_002C5398;
    const char* select = D_002C53A0;
    MessageFont->textShadowed(0.8f, pictureX0 - MessageFont->textExtent(start, 0, 0.8f) * 0.5f, y1 + 20.0f, start);
    MessageFont->textShadowed(0.8f, pictureX1 - MessageFont->textExtent(select, 0, 0.8f) * 0.5f, y0 + 20.0f, select);
}
#endif

INCLUDE_ASM("ui/replayoverlay", drawHelp__21cReplayControlOverlay);
#ifdef SKIP_ASM
// 95.5%: checked against the assembly; registers in the three loops
// The full list of the buttons: their pictures, their names, and the lines from the names to the buttons.
void cReplayControlOverlay::drawHelp()
{
    if (!Moving && Target != PanelSize) {
        return;
    }
    tARGB lineColour(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB textColour(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB pictureColour(1.0f, 1.0f, 1.0f, 1.0f);
    if (IsDimmed) {
        lineColour = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
        textColour = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
        pictureColour = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
    }
    D_00295E90.SetDrawLayer(0xD);
    D_00295E90.SetBlendMode(3);
    float centre = 320.0f;
    gShapeRenderer.setColour(pictureColour);
    float top = PanelTop + 96.0f;
    int i;
    for (i = 0; i < 13; i++) {
        D_00295E90.SetDrawLayer(0xD);
        drawPicture(this, kReplayHelpPictures[i].Picture2,
            centre + kReplayHelpPictures[i].X + kReplayHelpPictures[i].OffsetX,
            top + kReplayHelpPictures[i].Y + kReplayHelpPictures[i].OffsetY, 0x20, 1.0f, 1.0f);
        D_00295E90.SetDrawLayer(0xE);
        drawPicture(this, kReplayHelpPictures[i].Picture, centre + kReplayHelpPictures[i].X,
            top + kReplayHelpPictures[i].Y, 0x20, 1.0f, 1.0f);
    }
    D_00295E90.SetDrawLayer(0xD);
    D_00295E90.SetBlendMode(GM_BLEND_ALPHA);
    for (i = 0; i < 18; i++) {
        float offset = MessageFont->textExtent(appText(kReplayHelpTexts[i].Text), 0, 1.0f);
        if (kReplayHelpTexts[i].Align == 0) {
            offset *= 0.5f;
        } else if (kReplayHelpTexts[i].Align == 1) {
            offset = 0.0f;
        }
        gShapeRenderer.setColour(textColour);
        float x = centre + kReplayHelpTexts[i].X - offset;
        float y = top + kReplayHelpTexts[i].Y;
        MessageFont->textShadowed(x, y, appText(kReplayHelpTexts[i].Text));
    }
    D_00295E90.SetBlendMode(GM_BLEND_ALPHA);
    gShapeRenderer.setColour(lineColour);
    for (i = 0; i < 18; i++) {
        if (kReplayHelpTexts[i].Length > 0.0f) {
            float x;
            float y;
            float end;
            if (kReplayHelpTexts[i].Align == 0) {
                x = centre + kReplayHelpTexts[i].X;
                y = top + kReplayHelpTexts[i].Y + MessageFont->MaxCharHeight - 6.0f;
                end = x + kReplayHelpTexts[i].Length;
                drawPicture(this, 0x69, x, y, 0x10, kReplayHelpTexts[i].Length, 1.0f);
            } else if (kReplayHelpTexts[i].Align == 1) {
                x = centre + kReplayHelpTexts[i].X - 2.0f;
                y = top + kReplayHelpTexts[i].Y + MessageFont->MaxCharHeight * 0.3f;
                end = x - kReplayHelpTexts[i].Length;
                drawPicture(this, 0x69, x, y, 8, kReplayHelpTexts[i].Length, 1.0f);
                if (kReplayHelpTexts[i].Picture != -1) {
                    float width = MessageFont->textExtent(appText(kReplayHelpTexts[i].Text), 0, 1.0f);
                    tUnknownPicture* picture = getOverlayPicture(this, kReplayHelpTexts[i].Picture);
                    float pictureX;
                    float pictureY;
                    if (kReplayHelpTexts[i].Unknown1C == 0) {
                        pictureX = centre + kReplayHelpTexts[i].X + (width + 3.0f);
                        pictureY = top + kReplayHelpTexts[i].Y + 2.0f;
                    } else {
                        pictureX = centre + kReplayHelpTexts[i].X + (width + 3.0f);
                        pictureY = top + kReplayHelpTexts[i].Y + MessageFont->MaxCharHeight * 0.5f - picture->Unknown0C * 0.5f;
                    }
                    drawPicture(this, kReplayHelpTexts[i].Picture, pictureX, pictureY,
                        kReplayHelpTexts[i].Unknown1C, 0.4f, 0.4f);
                }
            } else {
                x = centre + kReplayHelpTexts[i].X + 4.0f;
                y = top + kReplayHelpTexts[i].Y + MessageFont->MaxCharHeight * 0.3f;
                end = x + kReplayHelpTexts[i].Length;
                drawPicture(this, 0x69, x, y, 0, kReplayHelpTexts[i].Length, 1.0f);
                if (kReplayHelpTexts[i].Picture != -1) {
                    float width = MessageFont->textExtent(appText(kReplayHelpTexts[i].Text), 0, 1.0f);
                    tUnknownPicture* picture = getOverlayPicture(this, kReplayHelpTexts[i].Picture);
                    float pictureX;
                    float pictureY;
                    if (kReplayHelpTexts[i].Unknown1C == 0) {
                        pictureX = centre + kReplayHelpTexts[i].X - (width + picture->Unknown08 * 0.4f + 3.0f);
                        pictureY = top + kReplayHelpTexts[i].Y + 4.0f;
                    } else {
                        pictureX = centre + kReplayHelpTexts[i].X - (width + picture->Unknown0C * 0.4f + 3.0f);
                        pictureY = top + kReplayHelpTexts[i].Y + MessageFont->MaxCharHeight * 0.5f - picture->Unknown0C * 0.5f;
                    }
                    drawPicture(this, kReplayHelpTexts[i].Picture, pictureX, pictureY,
                        kReplayHelpTexts[i].Unknown1C, 0.4f, 0.4f);
                }
            }
            if (kReplayHelpTexts[i].Drop != 0.0f) {
                float drop = __builtin_fabsf(kReplayHelpTexts[i].Drop);
                if (kReplayHelpTexts[i].Drop < 0.0f) {
                    y += kReplayHelpTexts[i].Drop;
                    if (kReplayHelpTexts[i].Align == 2) {
                        drawPicture(this, 0x69, end - 3.0f, y, 0x11, drop, 1.0f);
                    } else {
                        drawPicture(this, 0x69, end, y, 0x10, drop, 1.0f);
                    }
                } else {
                    drawPicture(this, 0x69, end, y, 0x10, drop, 1.0f);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", __14cReplayOverlayi);
#ifdef SKIP_ASM
cReplayOverlay::cReplayOverlay()
{
    State = 5;
    NextOverlay = -1;
    Player = -1;
    Port = 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", updateOverlay__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::updateOverlay()
{
    switch (State) {
    case 0:
        update();
        if (isUnknown44()) {
            setState(2);
        }
        break;
    case 1:
        break;
    case 2:
        updateMenu();
        break;
    case 3:
        break;
    case 4:
        updateQuitMessage();
        break;
    case 5:
        break;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", onShow__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::onShow(int arg)
{
    Player = 0;
    for (int i = 0; i < reinterpret_cast<tAIPlayersView*>(D_002852F8.getGame()->AI)->NumPlayers; i++) {
        if (padOf(reinterpret_cast<tAIPlayersView*>(D_002852F8.getGame()->AI)->Players[i]) == gOverlayInputPad) {
            Player = i;
            break;
        }
    }
    setViewIfLive(D_002852F8.getGame()->Replay, Player);
    Player = D_002852F8.getGame()->Replay->Player;
    D_002852F8.getGame()->Replay->func_00198A88();
    ManagerGainState();
    NextOverlay = -1;
    setSaveSize(0x110000);
    writeSetFileType(0);
    Port = reinterpret_cast<cBxCamera**>(D_002852F8.getGame())[0xA0 / 4]->getRider();
    D_002913B0.setMinFlipWait(2);
}
#endif

INCLUDE_ASM("ui/replayoverlay", onHide__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::onHide(int arg)
{
    ASSERT(Port);
    ManagerLoseState();
    if (!reinterpret_cast<int*>(D_002852F8.getGame()->Replay)[0x48 / 4]) {
        D_002852F8.getGame()->restoreViews();
    }
    setCameraRider(reinterpret_cast<cBxCamera**>(D_002852F8.getGame())[0xA0 / 4], Port);
    D_002913B0.MinFlipWait = 1;
}
#endif

INCLUDE_ASM("ui/replayoverlay", setState__14cReplayOverlayi);
#ifdef SKIP_ASM
void startFade();
extern cMenuSys gMenuSystem;
// Descriptive name: the camera the view at index follows (cGame's Views[index] at 0xA0).
static inline cBxCamera* replayViewCamera(cGame* game, int index)
{
    return *reinterpret_cast<cBxCamera**>(reinterpret_cast<char*>(game) + index * 0x80 + 0xA0);
}
// 97.0%: checked against the assembly; registers, and how the case tails are shared; agrees with retail when run (200 trials, 100% covered).
// Goes to another state: leaving the replay's screens, playing it again, or asking whether to quit (checked against
// the assembly).
void cReplayOverlay::setState(int state)
{
        switch (state) {
    case 3:
        SetUnknown04(false, false);
        static_cast<cReplayControlOverlay*>(D_002852F8.getGame()->OverlayMan->getReplayControlOverlay())->IsDimmed = 0;
        static_cast<cReplayControlOverlay*>(D_002852F8.getGame()->OverlayMan->getReplayControlOverlay())->IsHidden = 0;
        gpBXAudio->ResumeAudio();
        state = 1;
    done:
        startFade();
        State = state;
        return;
    case 1:
        cMCOverlayManager::Unknown04 = 1;
        SetUnknown04(false, false);
        startReplayCamera(1);
        stopScript(reinterpret_cast<cBxCamera**>(D_002852F8.getGame())[0xA0 / 4]);
        if (D_002852F8.getGame()->Replay->Loaded) {
            if (!gGameData.Unknown076C) {
                D_002852F8.getGame()->Replay->updateCameraCut(0);
            }
            D_002852F8.getGame()->Replay->applyCamera();
        } else {
            D_002852F8.getGame()->Replay->startReplay((int)gMenuSystem.getActivePad(), 0);
        }
        setCameraRider(reinterpret_cast<cBxCamera**>(D_002852F8.getGame())[0xA0 / 4],
                      replayViewCamera(D_002852F8.getGame(), Player)->getRider());
        if (!D_002852F8.getGame()->Replay->EndReplay) {
            D_002852F8.getGame()->useOneView();
        }
        D_002852F8.getGame()->OverlayMan->showOverlay(5, -1);
        gpBXAudio->STREAM_Purge(2);
        gpBXAudio->STREAM_Purge(0);
        gpBXAudio->BANKMONITOR_DestroyAll();
        gpBXAudio->StartEvent();
        goto pause; // retail has the one call for this case and the next
    case 0:
        SetUnknown04(false, true);
        static_cast<cReplayControlOverlay*>(D_002852F8.getGame()->OverlayMan->getReplayControlOverlay())->IsHidden = 1;
        ManagerStart();
        goto done;
    case 2:
        SetUnknown04(false, true);
        static_cast<cReplayControlOverlay*>(D_002852F8.getGame()->OverlayMan->getReplayControlOverlay())->IsHidden = 0;
        static_cast<cReplayControlOverlay*>(D_002852F8.getGame()->OverlayMan->getReplayControlOverlay())->IsDimmed = 1;
        SelectedLine = 1;
    pause:
        gpBXAudio->PauseAudio();
        goto done;
    case 5:
        SetUnknown04(false, true);
        if (!D_002852F8.getGame()->Replay->Loaded) {
            D_002852F8.getGame()->Replay->stopReplay();
        }
        D_002852F8.getGame()->OverlayMan->hideOverlay(9, -1);
        D_002852F8.getGame()->OverlayMan->hideOverlay(5, -1);
        if (NextOverlay != -1) {
            D_002852F8.getGame()->OverlayMan->showOverlay(NextOverlay, -1);
            gpBXAudio->STREAM_Purge(2);
            gpBXAudio->STREAM_Purge(0);
            gpBXAudio->BANKMONITOR_DestroyAll();
            gpBXAudio->ResumeAudio();
            gpBXAudio->MUSIC_Stop();
        } else {
            reinterpret_cast<int*>(D_002852F8.getGame())[0x44 / 4] = 1;
        }
        goto done;
    case 4:
        setMessage(LOCALE_getstr(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0xBA),
                      LOCALE_getstr(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0xB4),
                      LOCALE_getstr(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x77), 0,
                      LOCALE_getstr(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x78));
        State = state;
        return;
    default:
        State = state;
        return;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", onConfirmPad__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::onConfirmPad(int port)
{
    if (State == 1) {
        ASSERT(gOverlayInputPad);
        ASSERT(gPadCache.GetPad(port));
        if (!reinterpret_cast<tUnknownPad*>(gOverlayInputPad)->Unknown04
            || reinterpret_cast<tUnknownPad*>(gPadCache.GetPad(port)) == reinterpret_cast<tUnknownPad*>(gOverlayInputPad)) {
            playConfirmSound();
            setState(2);
        }
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", renderBack__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::renderBack()
{
    switch (State) {
    case 2:
        drawReplayMenu();
        break;
    case 0:
        drawBackdrop();
        drawManagerState();
        break;
    case 1:
        break;
    case 3:
        break;
    case 4:
        drawBackdrop();
        drawPromptMessage();
        break;
    case 5:
        break;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", updateMenu__14cReplayOverlay);
#ifdef SKIP_ASM
// Reads the buttons of the replay's menu.
void cReplayOverlay::updateMenu()
{
    int buttons = getInput();
    if (buttons & 0x80) {
        playBackSound();
        setState(3);
    } else if (buttons & 0x20) {
        playBackSound();
        setState(3);
    } else if (buttons & 0x800) {
        if (SelectedLine == REPLAY_MENU_SAVE) {
            playConfirmSound();
            setState(0);
            static_cast<cReplayControlOverlay*>(D_002852F8.getGame()->OverlayMan->getReplayControlOverlay())->IsHidden = 1;
            ManagerStart();
        } else if (SelectedLine == REPLAY_MENU_EXIT) {
            playConfirmSound();
            if (D_002852F8.getGame()->Replay->Loaded) {
                setState(4);
            } else {
                setState(5);
            }
        } else {
            playBackSound();
            setState(3);
        }
    } else if (buttons & 0x20001) {
        if (SelectedLine == REPLAY_MENU_CONTINUE) {
            playMoveSound();
            SelectedLine = REPLAY_MENU_EXIT;
        } else if (SelectedLine == REPLAY_MENU_EXIT) {
            playMoveSound();
            SelectedLine = REPLAY_MENU_SAVE;
        }
    } else if (buttons & 0x40002) {
        if (SelectedLine == REPLAY_MENU_SAVE) {
            playMoveSound();
            SelectedLine = REPLAY_MENU_EXIT;
        } else if (SelectedLine == REPLAY_MENU_EXIT) {
            playMoveSound();
            SelectedLine = REPLAY_MENU_CONTINUE;
        }
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", updateQuitMessage__14cReplayOverlay);
#ifdef SKIP_ASM
// Which pad's player answers the question.
void cReplayOverlay::updateQuitMessage()
{
    int found = 0;
    ASSERT(Player);
    for (int i = 0; i < gPadCache.NumPads; i++) {
        if (gPadCache.GetPad(i) == gOverlayInputPad) {
            found = i;
            break;
        }
    }
    int answer = getMessageAnswer(found);
    if (answer == 1) {
        setState(5);
    } else if (answer == 2) {
        setState(2);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", drawReplayMenu__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::drawReplayMenu()
{
    D_00295E90.SetDrawLayer(0x12);
    const unsigned short* lines[3];
    lines[0] = LOCALE_getstr(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0xB6);
    lines[1] = LOCALE_getstr(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0xBA);
    lines[2] = LOCALE_getstr(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x1D3);
    const unsigned short* title = LOCALE_getstr(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0xB9);
    drawDialogue(static_cast<cBackdropOverlay*>(this), title, lines, 3, SelectedLine, 0x58);
}
#endif

INCLUDE_ASM("ui/replayoverlay", callbackWriteStart__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::callbackWriteStart()
{
    char* settings = reinterpret_cast<char*>(gGameData.getRoster());
    *reinterpret_cast<int*>(settings + 0x288) = 0;
    *reinterpret_cast<int*>(settings + 0x288) = MEM_checksum(settings, 0x290);
    WriteData(reinterpret_cast<char*>(settings), 0x290);
    D_002852F8.getGame()->Replay->initSave();
}
#endif

INCLUDE_ASM("ui/replayoverlay", callbackWriteUpdate__14cReplayOverlayi);
#ifdef SKIP_ASM
int cReplayOverlay::callbackWriteUpdate(int remaining)
{
    int size = remaining;
    char* buffer = 0;
    if (D_002852F8.getGame()->Replay->getSaveData(&buffer, size)) {
        *reinterpret_cast<int*>(buffer) = 0;
        *reinterpret_cast<int*>(buffer) = MEM_checksum(buffer, size);
        WriteData(reinterpret_cast<char*>(buffer), size);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", callbackWriteFailed__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::callbackWriteFailed()
{
    D_002852F8.getGame()->Replay->freeSaveBuffers();
}
#endif

INCLUDE_ASM("ui/replayoverlay", callbackWriteEnd__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::callbackWriteEnd()
{
    D_002852F8.getGame()->Replay->finishSave();
}
#endif

INCLUDE_ASM("ui/replayoverlay", _GLOBAL_$I$__21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", replaySetColour__9c2DRenderRC14tUnknownColour);
#ifdef SKIP_ASM
void c2DRender::replaySetColour(const tUnknownColour& colour)
{
    setColourValues(colour.R, colour.G, colour.B, colour.A);
}
#endif

INCLUDE_ASM("ui/replayoverlay", replaySetTexture__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
// This file's copy of the inline that passes SetTexture on.
void replaySetTexture(cUnknown295E90*, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", replaySetTextureClamp__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void replaySetTextureClamp(cUnknown295E90*, int value)
{
    D_002913B0.SetTextureClamp(value, 1);
}
#endif

INCLUDE_ASM("ui/replayoverlay", replaySetDrawLayer__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void replaySetDrawLayer(cUnknown295E90*, int value)
{
    D_002913B0.SetDrawLayer(value);
}
#endif

INCLUDE_ASM("ui/replayoverlay", replaySetDepthMask__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void replaySetDepthMask(cUnknown295E90*, int value)
{
    D_002913B0.SetDepthMask(value, 1);
}
#endif

INCLUDE_ASM("ui/replayoverlay", replaySetBlendMode__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void replaySetBlendMode(cUnknown295E90*, int value)
{
    D_002913B0.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("ui/replayoverlay", replayPopViewport);
#ifdef SKIP_ASM
extern "C" void func_00131958(cUnknown295E90* graphics, float fov, float zNear, float zFar);
// Goes back to the view before the one in use and sets it up again.
extern "C" void replayPopViewport(cUnknown295E90* graphics)
{
    ASSERT(graphics);
    ASSERT(graphics->mViewportStackIdx > 0);
    graphics->mViewportStackIdx--;
    cUnknown295E90::tView& view = graphics->ViewportStack[graphics->mViewportStackIdx];
    graphics->SetViewportWindow(view.X, view.Y, view.W, view.H);
    if (view.IsOrthographic == 0) {
        func_00131958(graphics, view.Fov, view.ZNear, view.ZFar);
    } else {
        float left = view.Left;
        float top = view.Top;
        float right = view.Right;
        float bottom = view.Bottom;
        float zNear = view.ZNear;
        float zFar = view.ZFar;
        cUnknown295E90::tView& current = graphics->ViewportStack[graphics->mViewportStackIdx];
        current.IsOrthographic = 1;
        current.Left = left;
        current.Top = top;
        current.Right = right;
        current.Bottom = bottom;
        current.ZNear = zNear;
        current.ZFar = zFar;
        D_002913B0.SetViewportOrthographic(current.X, current.Y, current.W, current.H, current.ZNear, current.ZFar,
                                 current.Left, current.Top, current.Right, current.Bottom);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", ReplaySetViewportPerspective__12tUnknownViewfff);
#ifdef SKIP_ASM
void tUnknownView::ReplaySetViewportPerspective(float x, float y, float z)
{
    cUnknown295E90::tView& view = Views[View];
    view.IsOrthographic = 0;
    view.ZNear = y;
    view.ZFar = z;
    view.Fov = x;
    D_002913B0.SetViewportPerspective(view.X, view.Y, view.W, view.H, y, z, x);
}
#endif

INCLUDE_ASM("ui/replayoverlay", ReplaySetViewportWindow__12tUnknownViewffff);
#ifdef SKIP_ASM
void tUnknownView::ReplaySetViewportWindow(float x, float y, float w, float h)
{
    Views[View].X = x;
    Views[View].Y = y;
    Views[View].W = w;
    Views[View].H = h;
    D_002913B0.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("ui/replayoverlay", getInput__14cReplayOverlay);
#ifdef SKIP_ASM
// 83.6%: checked against the assembly; retail keeps the pad in $a0 where this uses $v1
int cReplayOverlay::getInput()
{
    return reinterpret_cast<tUnknownPad*>(gOverlayInputPad)->takePressed();
}
#endif

INCLUDE_ASM("ui/replayoverlay", onCursorMove__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::onCursorMove()
{
    playMoveSound();
}
#endif

INCLUDE_ASM("ui/replayoverlay", onCancel__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::onCancel()
{
    playBackSound();
}
#endif

INCLUDE_ASM("ui/replayoverlay", onAccept__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::onAccept()
{
    playConfirmSound();
}
#endif

INCLUDE_ASM("ui/replayoverlay", setNextOverlay__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::setNextOverlay(int value)
{
    NextOverlay = value;
}
#endif

INCLUDE_ASM("ui/replayoverlay", getReplayOverlay__14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", _$_14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", unhide__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::unhide()
{
    IsHidden = 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", undim__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::undim()
{
    IsDimmed = 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", hide__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::hide()
{
    IsHidden = 1;
}
#endif

INCLUDE_ASM("ui/replayoverlay", dim__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::dim()
{
    IsDimmed = 1;
}
#endif

INCLUDE_ASM("ui/replayoverlay", _$_14cUnknown1E6488);
#ifdef SKIP_ASM
cUnknown1E6488::~cUnknown1E6488() {}
#endif

INCLUDE_ASM("ui/replayoverlay", isPerView__14tUnknown1E64B0);
#ifdef SKIP_ASM
int tUnknown1E64B0::isPerView()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E64A8__14tUnknown1E64B0);
#ifdef SKIP_ASM
void tUnknown1E64B0::func_001E64A8()
{
}
#endif

INCLUDE_ASM("ui/replayoverlay", restoreFlags__14tUnknown1E64B0);
#ifdef SKIP_ASM
void tUnknown1E64B0::restoreFlags()
{
    Unknown00 = Unknown14;
}
#endif

INCLUDE_ASM("ui/replayoverlay", saveFlags__14tUnknown1E64B0);
#ifdef SKIP_ASM
void tUnknown1E64B0::saveFlags()
{
    Unknown14 = Unknown00;
}
#endif

INCLUDE_ASM("ui/replayoverlay", getPopFinishOverlay__14tUnknown1E64B0);
#ifdef SKIP_ASM
int tUnknown1E64B0::getPopFinishOverlay()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", getRaceResultsOverlay__14tUnknown1E64B0);
#ifdef SKIP_ASM
int tUnknown1E64B0::getRaceResultsOverlay()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", getPauseMenuOverlay__14tUnknown1E64B0);
#ifdef SKIP_ASM
int tUnknown1E64B0::getPauseMenuOverlay()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", getReplayOverlay__14tUnknown1E64B0);
#ifdef SKIP_ASM
int tUnknown1E64B0::getReplayOverlay()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", _$_14tUnknown1E64F0);
#ifdef SKIP_ASM
tUnknown1E64F0::~tUnknown1E64F0()
{
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6518__14tUnknown1E64B0);
#ifdef SKIP_ASM
void tUnknown1E64B0::func_001E6518()
{
    Unknown00 = 0;
    Unknown04 = 0;
    MEM_fill(Unknown08, 0, 0x40);
}
#endif

INCLUDE_ASM("ui/replayoverlay", restoreViewSplit__FP5cGame);
#ifdef SKIP_ASM
void restoreViewSplit(cGame* game)
{
    tUnknownGameView* view = reinterpret_cast<tUnknownGameView*>(game);
    view->Unknown298 = view->Unknown294;
    divideScreen(game);
}
#endif

INCLUDE_ASM("ui/replayoverlay", useSingleView__FP5cGame);
#ifdef SKIP_ASM
void useSingleView(cGame* game)
{
    reinterpret_cast<tUnknownGameView*>(game)->Unknown298 = 1;
    divideScreen(game);
}
#endif

INCLUDE_ASM("ui/replayoverlay", replayFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void replayFreeBlock(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
tUnknown2967E0 kReplayHelpPictures[13] = {
    { 18.0f, 155.0f, 94, 0.0f, 0.0f, 114, 0 }, { -18.0f, 155.0f, 93, 0.0f, -1.0f, 115, 0 },
    { 28.0f, 185.0f, 95, 0.0f, 0.0f, 119, 0 }, { -28.0f, 185.0f, 95, 0.0f, 0.0f, 119, 0 },
    { -68.0f, 155.0f, 96, -1.0f, 0.0f, 116, 0 }, { 56.0f, 155.0f, 89, 0.0f, 0.5f, 90, 0 },
    { 94.0f, 155.0f, 86, 0.0f, 0.5f, 90, 0 }, { 75.0f, 136.0f, 87, 0.0f, 0.0f, 90, 0 },
    { 75.0f, 175.0f, 88, 0.0f, 0.0f, 90, 0 }, { -64.0f, 42.0f, 98, 0.0f, -1.0f, 118, 0 },
    { -64.0f, 72.0f, 97, 0.0f, 0.0f, 117, 0 }, { 64.0f, 42.0f, 100, 0.0f, -1.0f, 118, 0 },
    { 64.0f, 72.0f, 99, 0.0f, 0.0f, 117, 0 },
};

tUnknown296950 kReplayHelpTexts[18] = {
    { -104.0f, 63.0f, 187, 2, 18.0f, 0.0f, -1, 0 }, { 104.0f, 63.0f, 188, 1, 2e+01f, 0.0f, -1, 0 },
    { -104.0f, 32.0f, 189, 2, 18.0f, 0.0f, -1, 0 }, { 104.0f, 32.0f, 190, 1, 2e+01f, 0.0f, -1, 0 },
    { -108.0f, 9e+01f, 191, 2, 85.0f, 48.0f, -1, 0 }, { 16.0f, 101.0f, 192, 0, 27.0f, 0.0f, -1, 0 },
    { -108.0f, 117.0f, 193, 2, 34.0f, 9.0f, -1, 0 }, { -108.0f, 173.0f, 194, 2, 37.0f, -5.0f, -1, 0 },
    { -108.0f, 146.0f, 195, 2, 13.0f, 0.0f, -1, 0 }, { -8e+01f, 2.2e+02f, 196, 2, 5e+01f, -22.0f, 104, 16 },
    { 118.0f, 192.0f, 197, 1, 62.0f, -31.0f, -1, 0 }, { 118.0f, 126.0f, 200, 1, 29.0f, 0.0f, -1, 0 },
    { 118.0f, 146.0f, 198, 1, 11.0f, 0.0f, -1, 0 }, { 118.0f, 166.0f, 199, 1, 29.0f, 0.0f, -1, 0 },
    { 6e+01f, 2.2e+02f, 215, 1, 32.0f, -22.0f, -1, 0 }, { -8e+01f, 195.0f, 220, 2, 2e+01f, 25.0f, 104, 0 },
    { 6e+01f, 2.4e+02f, 222, 1, 32.0f, -17.0f, 104, 16 }, { 6e+01f, 2.6e+02f, 223, 1, 32.0f, -18.0f, 104, 0 },
};
#endif
