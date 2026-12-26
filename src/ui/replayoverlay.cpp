#include "common.h"
#ifdef SKIP_ASM
#include "render/graphicsman.h"
#include "bxassert.h"
#include "camera/camera.h"
#include "input/padcache.h"
#include "bx/appman.h"
#include "main/game.h"
#include "main/memcard.h"
#include "replay/replay.h"
#include "ui/overlays.h"
#include "ui/replayoverlay.h"
#include "ui/overlaypictures.h"
#include "main/textids.h"
#include "ui/overlayman.h"
#include "ui/overlaytextcolours.h"
#include "render/font.h"
#include "sound/bxaudio.h"
#include "util/menu.h"
extern "C" {
}
#include "realmem.h"

// This file's copies of cScreenOverlay's inline functions, which the overlays without their own have in their tables.
// Descriptive names for this class and the three below.
struct cReplayScreenInlines {
    void restoreFlags();
    void saveFlags();
    int isPerView();
    void renderFront();
    int getPopFinishOverlay();
    int getRaceResultsOverlay();
    int getPauseMenuOverlay();
    int getReplayOverlay();

    /* 0x00 */ int Flags;
    /* 0x04 */ char Unknown04[0x10];
    /* 0x14 */ int SavedFlags;
};
// This unit's copy of cBackdropOverlay's inline destructor (the table it stores is 0x002B6168, that class's). A unit
// cannot give a destructor a second name, so the copy has a class of its own here.
class cReplayBackdropCopy : public cScreenOverlay {
public:
    virtual ~cReplayBackdropCopy();
};
struct tReplayScreenCopy {
    char Unknown00[0x18];
    virtual ~tReplayScreenCopy();
};
extern "C" {
void PopViewport(cGraphicsMan* manager);
}
class cTextTable;
const unsigned short* LOCALE_getstr(cTextTable* table, int id);
extern cPadCache gPadCache;
// Descriptive name: the right stick's four ways.
enum { kStickButtons = PAD_RJOY_UP | PAD_RJOY_DOWN | PAD_RJOY_LEFT | PAD_RJOY_RIGHT };
#include "main/gametable.h"
extern cGameData gGameData;
extern "C" {
void drawDialogue(void* menu, const unsigned short* title, const unsigned short** lines, int count, int selected,
                  int arg);
int MEM_checksum(const void* data, int size);
}
void divideScreen(cGame* game);
void startReplayCamera(int on);
void getReplayCamera(float* yaw, float* pitch, float* distance, float* fieldOfView, int* rider);
// Descriptive name: the part of a picture's record this unit reads.
struct tPictureSize {
    char Unknown00[8];
    float Width;
    float Height;
};
// Descriptive names: a picture of the full button list from the list's middle, and a text of it with the lines from it
// to its button.
struct tHelpPicture {
    float X, Y;
    int Picture;
    float OffsetX, OffsetY;
    int BackPicture; // drawn first, moved by the offset
    int Unknown18; // 0 for all
};
struct tHelpText {
    float X, Y;
    int Text;
    int Align; // 0 centred, 1 from X, 2 up to X
    float Length, Drop;
    int Picture; // beside the text, -1 for none
    int PictureFlags; // for drawPicture
};
extern tHelpPicture kReplayHelpPictures[13];
extern tHelpText kReplayHelpTexts[18];
extern "C" {
tPictureSize* getOverlayPicture(cScreenOverlay* overlay, int index);
void drawPicture(cScreenOverlay* overlay, int picture, float x, float y, int flags, float width, float height);
extern "C" void beginTimelineView(cReplayControlOverlay* overlay);
}
int getReplayCameraMode();
void moveReplayCamera(int a, float b);
void nextReplayCamera(int a);
// Descriptive name: the pad of a player (cPlayer's input at 0x8A0 starts with it).
// Views of the AI manager's players (ai/aimanager.h's cAI, which can't be included here) and of the replay.
struct tAIPlayersView {
    char Unknown00[0x80];
    int NumPlayers;
    char Unknown84[8];
    int NumRiders;
    const void* Players[4];
};
// Descriptive name: the buttons just pressed (an inline of the original, inferred); the key is used up.
static inline int takePressed(cPadDevice* pad)
{
    int held = pad->LastButtons;
    int now = pad->Buttons;
    pad->Key = 0;
    return now & ~held;
}
static inline void setViewIfLive(cReplay* replay, int view) // descriptive name (inferred)
{
    if (!replay->Loaded) {
        replay->Player = view;
    }
}
// Descriptive name: a text of the application's table.
static inline const unsigned short* appText(int id)
{
    return LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), id);
}
static inline cPadDevice* padOf(const void* player)
{
    return **reinterpret_cast<cPadDevice** const*>(reinterpret_cast<const char*>(player) + 0x8A0);
}
unsigned short* copyText(unsigned short* dest, const unsigned short* src); // copies a 16-bit string
#endif

INCLUDE_ASM("ui/replayoverlay", __21cReplayControlOverlay);
#ifdef SKIP_ASM
// The panel, with its title measured.
cReplayControlOverlay::cReplayControlOverlay()
{
    slots()->gameClear();
    copyText(Title, LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVSSXReplay));
    MessageFont = gApplication.getGame()->MenuFont;
    tRect rect;
    MessageFont->textExtent(Title, &rect, 1.0f);
    TitleWidth = rect.W;
    TitleHeight = MessageFont->MaxCharHeight;
    Moving = false;
    Player = -1;
    ViewStart = 0;
    Target = 1;
    PanelSize = 1;
    RepeatFrames = 0;
    RepeatButton = 0;
    MarkStartTick = 0;
    TimerTick = 0;
    MessageAlpha = 0.0f;
    MessageFrames = 0;
    MessageText = 0;
    FullControls = false;
}
#endif

INCLUDE_ASM("ui/replayoverlay", _$_21cReplayControlOverlay);
#ifdef SKIP_ASM
// Nothing to free.
cReplayControlOverlay::~cReplayControlOverlay()
{
}
#endif

INCLUDE_ASM("ui/replayoverlay", updateOverlay__21cReplayControlOverlay);
#ifdef SKIP_ASM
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
    TimerTick++;
    if (TimerTick > 60) {
        TimerTick = 0;
    }
    if (gApplication.getGame()->Replay->isPlaybackStart()) {
        return;
    }
    if (gApplication.getGame()->Replay->isPlaybackInput()) {
        Marking = 0;
    }
    if (gApplication.getGame()->Replay->isInstantPlayback()) {
        return;
    }
    int command = kReplayCmd_None;
    int pressed = gOverlayInputPad->Buttons & ~gOverlayInputPad->LastButtons;
    int held = gOverlayInputPad->Buttons;
    int repeat = RepeatFrames;
    RepeatFrames = 0;
    if (RepeatButton) {
        pressed &= RepeatButton | (kStickButtons | PAD_LSHIFT);
        held &= RepeatButton | (kStickButtons | PAD_LSHIFT);
    }
    if (!(held & RepeatButton)) {
        repeat = 0;
    }
    RepeatButton = 0;
    if (pressed & PAD_DPAD_UP) {
        if (Target < PanelSize) {
            gpBXAudio->PlayReplayPanelMove();
            Moving = 1;
            Target++;
        }
    } else if (pressed & PAD_DPAD_DOWN) {
        if (Target > 0) {
            gpBXAudio->PlayReplayPanelMove();
            Moving = 1;
            Target--;
        }
    }
    int shifted = held & PAD_LSHIFT;
    if (shifted) {
        if (pressed & PAD_LSHIFT2) {
            gpBXAudio->ClearAndPurge(0);
            gApplication.getGame()->Replay->setPlaylist(0);
            if (gApplication.getGame()->Replay->isPlaybackInput()) {
                if (gApplication.getGame()->Replay->PlaybackTick) {
                    playMoveSound();
                    command = kReplayCmd_FirstFrame;
                }
            } else {
                playMoveSound();
                command = kReplayCmd_Pause;
            }
        } else if (pressed & PAD_RSHIFT2) {
            gpBXAudio->ClearAndPurge(0);
            gApplication.getGame()->Replay->setPlaylist(0);
            if (gApplication.Game->Replay->isPlaybackInput()) {
                if (!gApplication.getGame()->Replay->isEndOfPlayback() &&
                    gApplication.getGame()->Replay->PlaybackTick != gApplication.getGame()->Replay->RecordTick) {
                    playMoveSound();
                    command = kReplayCmd_LastFrame;
                }
            } else {
                playMoveSound();
                command = kReplayCmd_Pause;
            }
        }
    }
    if (held & PAD_RJOY_UP) {
        if (getReplayCameraMode() == kReplayCamera_Manual) {
            if (shifted) {
                moveReplayCamera(kReplayMove_ZoomIn, 1.0f);
            } else {
                moveReplayCamera(kReplayMove_PitchLess, 1.0f);
            }
        }
    } else if (held & PAD_RJOY_DOWN) {
        if (getReplayCameraMode() == kReplayCamera_Manual) {
            if (shifted) {
                moveReplayCamera(kReplayMove_ZoomOut, 1.0f);
            } else {
                moveReplayCamera(kReplayMove_PitchMore, 1.0f);
            }
        }
    } else if (held & PAD_RJOY_LEFT) {
        if (getReplayCameraMode() == kReplayCamera_Manual) {
            if (shifted) {
                moveReplayCamera(kReplayMove_Closer, 1.0f);
            } else {
                moveReplayCamera(kReplayMove_YawLess, 1.0f);
            }
        }
    } else if (held & PAD_RJOY_RIGHT) {
        if (getReplayCameraMode() == kReplayCamera_Manual) {
            if (shifted) {
                moveReplayCamera(kReplayMove_Farther, 1.0f);
            } else {
                moveReplayCamera(kReplayMove_YawMore, 1.0f);
            }
        }
    }
    if (!(held & (kStickButtons | PAD_LSHIFT)) || (pressed & PAD_RSHIFT) || (held & PAD_RSHIFT)) {
        if ((pressed & PAD_LSHIFT2) || (held & PAD_LSHIFT2)) {
            RepeatButton = PAD_LSHIFT2;
            if (repeat && repeat < 15) {
                RepeatFrames = ++repeat;
            } else {
                repeat = 0;
            }
            if (!repeat) {
                if (gApplication.getGame()->Replay->isPlaybackInput()) {
                    if (gApplication.getGame()->Replay->PlaybackTick) {
                        gpBXAudio->ClearAndPurge(0);
                        if (pressed & PAD_LSHIFT2) {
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
        } else if ((pressed & PAD_RSHIFT2) || (held & PAD_RSHIFT2)) {
            RepeatButton = PAD_RSHIFT2;
            if (repeat && repeat < 15) {
                RepeatFrames = ++repeat;
            } else {
                repeat = 0;
            }
            if (!repeat) {
                if (gApplication.getGame()->Replay->isPlaybackInput()) {
                    if (gApplication.getGame()->Replay->PlaybackTick != gApplication.getGame()->Replay->RecordTick) {
                        gpBXAudio->ClearAndPurge(0);
                        if (pressed & PAD_RSHIFT2) {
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
        } else if ((pressed & PAD_RSHIFT) || (held & PAD_RSHIFT)) {
            if (FullControls && !gApplication.getGame()->Replay->isEndOfPlayback()) {
                if (!repeat || repeat >= 15) {
                    if (pressed & PAD_RSHIFT) {
                        playMoveSound();
                    }
                    command = kReplayCmd_Step;
                }
                RepeatButton = PAD_RSHIFT;
                RepeatFrames = ++repeat;
            }
        } else if (pressed & PAD_TRIANGLE) {
            if (FullControls) {
                gApplication.getGame()->Replay->setPlaylist(0);
                if (gApplication.getGame()->Replay->isPlaybackInput()) {
                    if (!gApplication.getGame()->Replay->PlaybackTick) {
                        playMoveSound();
                        showMessage(kReplayText_DeleteNotAllowed);
                    } else if (gApplication.getGame()->Replay->removeCameraCut(gApplication.getGame()->Replay->PlaybackTick)) {
                        playMoveSound();
                        showMessage(kReplayText_CameraDeleted);
                    }
                } else {
                    playMoveSound();
                    command = kReplayCmd_Pause;
                }
            }
        } else if (pressed & PAD_SQUARE) {
            if (FullControls) {
                gApplication.getGame()->Replay->setPlaylist(0);
                if (gApplication.getGame()->Replay->isPlaybackInput()) {
                    if (gApplication.getGame()->Replay->removeHighlight()) {
                        playMoveSound();
                        showMessage(kReplayText_HighlightDeleted);
                    }
                } else {
                    playMoveSound();
                    command = kReplayCmd_Pause;
                }
            }
        } else if (pressed & PAD_CIRCLE) {
            if (FullControls) {
                gApplication.getGame()->Replay->setPlaylist(0);
                if (gApplication.getGame()->Replay->isPlaybackInput()) {
                    if (!gApplication.getGame()->Replay->isEndOfPlayback()) {
                        int result = gApplication.getGame()->Replay->canAddHighlight();
                        if (result == 1) {
                            playMoveSound();
                            Marking = result;
                            MarkStartTick = gApplication.getGame()->Replay->PlaybackTick;
                            command = kReplayCmd_RecordHighlight;
                        } else if (!gApplication.getGame()->Replay->canAddHighlight()) {
                            playMoveSound();
                            showMessage(kReplayText_HighlightsFull);
                        }
                    }
                } else {
                    playMoveSound();
                    command = kReplayCmd_Pause;
                }
            }
        } else if (pressed & PAD_X) {
            if (gApplication.getGame()->Replay->isPlaybackInput()) {
                if (!gApplication.getGame()->Replay->isEndOfPlayback()) {
                    playMoveSound();
                    gApplication.getGame()->Replay->setPlaylist(0);
                    command = kReplayCmd_PlayPause;
                }
            } else {
                playMoveSound();
                gApplication.getGame()->Replay->setPlaylist(0);
                command = kReplayCmd_Pause;
            }
        } else if (pressed & PAD_START) {
            // nothing
        } else if (pressed & PAD_SELECT) {
            playMoveSound();
            gpBXAudio->PlayReplayCameraChange();
            nextReplayCamera(1);
            if (!FullControls && getReplayCameraMode() == kReplayCamera_Manual) {
                nextReplayCamera(1);
            }
            gApplication.getGame()->Replay->updateCameraCut(gApplication.getGame()->Replay->PlaybackTick);
        } else if (pressed & (PAD_DPAD_RIGHT | PAD_DPAD_LEFT)) {
            if (reinterpret_cast<tAIPlayersView*>(gApplication.getGame()->AI)->NumRiders >= 2) {
                playMoveSound();
                gApplication.getGame()->Replay->applyCamera();
                if (pressed & PAD_DPAD_RIGHT) {
                    moveReplayCamera(kReplayMove_NextRider, 1.0f);
                } else {
                    moveReplayCamera(kReplayMove_PreviousRider, 1.0f);
                }
                gApplication.getGame()->Replay->updateCameraCut(gApplication.getGame()->Replay->PlaybackTick);
            }
        } else if (pressed & PAD_LJOY_LEFT) {
            if (FullControls) {
                if (gApplication.getGame()->Replay->isPlaybackInput()) {
                    slots()->gameClear();
                    for (int i = 0; i < SaveInfo.SlotCount; i++) {
                        slots()->add(SaveInfo.Slots[i]);
                    }
                    if (slots()->count() > 0) {
                        if (slots()->seekPrev(gApplication.getGame()->Replay->PlaybackTick)) {
                            playMoveSound();
                            slots()->seekPrev(gApplication.getGame()->Replay->PlaybackTick);
                            gApplication.getGame()->Replay->setPlaylist(slots());
                            command = kReplayCmd_PrevHighlight;
                        }
                    } else {
                        gApplication.getGame()->Replay->setPlaylist(0);
                    }
                } else {
                    playMoveSound();
                    gApplication.getGame()->Replay->setPlaylist(0);
                    command = kReplayCmd_Pause;
                }
            }
        } else if (pressed & PAD_LJOY_RIGHT) {
            if (FullControls) {
                if (gApplication.getGame()->Replay->isPlaybackInput()) {
                    slots()->gameClear();
                    for (int i = 0; i < SaveInfo.SlotCount; i++) {
                        slots()->add(SaveInfo.Slots[i]);
                    }
                    if (slots()->count() > 0) {
                        if (slots()->seekNext(gApplication.getGame()->Replay->PlaybackTick)) {
                            playMoveSound();
                            gApplication.getGame()->Replay->setPlaylist(slots());
                            command = kReplayCmd_NextHighlight;
                        }
                    } else {
                        gApplication.getGame()->Replay->setPlaylist(0);
                    }
                } else {
                    playMoveSound();
                    gApplication.getGame()->Replay->setPlaylist(0);
                    command = kReplayCmd_Pause;
                }
            }
        } else if (pressed & PAD_LJOY_UP) {
            if (FullControls) {
                if (gApplication.getGame()->Replay->isPlaybackInput()) {
                    slots()->gameClear();
                    for (int i = 0; i < SaveInfo.SlotCount; i++) {
                        cHighlight* slot = SaveInfo.Slots[i];
                        int end = slot->Frame->FrameStartTick + slot->Duration;
                        if (end >= static_cast<int>(gApplication.getGame()->Replay->PlaybackTick)) {
                            slots()->add(slot);
                        }
                    }
                    if (slots()->count() > 0) {
                        playMoveSound();
                        slots()->setCurrent(0);
                        gApplication.getGame()->Replay->setPlaylist(slots());
                        command = kReplayCmd_PlayPause;
                    }
                } else {
                    playMoveSound();
                    gApplication.getGame()->Replay->setPlaylist(0);
                    command = kReplayCmd_Pause;
                }
            }
        } else if (pressed & PAD_LJOY_DOWN) {
            if (FullControls && slots()->count() > 0) {
                gApplication.getGame()->Replay->setPlaylist(0);
                if (!gApplication.getGame()->Replay->isPlaybackInput()) {
                    playMoveSound();
                    command = kReplayCmd_Pause;
                }
            }
        } else if (pressed & PAD_RJOY) {
            if (FullControls) {
                if (gApplication.getGame()->Replay->isPlaybackInput()) {
                    if (gApplication.getGame()->Replay->hasCameraRoom()) {
                        if (gApplication.getGame()->Replay->addCameraCut(gApplication.getGame()->Replay->PlaybackTick)) {
                            playMoveSound();
                            showMessage(kReplayText_CameraAdded);
                        }
                    } else {
                        playMoveSound();
                        showMessage(kReplayText_CamerasFull);
                    }
                } else {
                    command = kReplayCmd_Pause;
                }
            }
        }
    }
    if ((held & kStickButtons) && FullControls && getReplayCameraMode() == kReplayCamera_Manual) {
        gApplication.getGame()->Replay->updateCameraCut(gApplication.getGame()->Replay->PlaybackTick);
    }
    if (command == kReplayCmd_None) {
        if (gApplication.getGame()->Replay->isPlaybackInput()) {
            gpBXAudio->PauseAudio();
        }
    } else if (command == kReplayCmd_PlayPause) {
        gpBXAudio->ResumeAudio();
    } else {
        gpBXAudio->PauseAudio();
    }
    if (command) {
        gApplication.getGame()->Replay->Cmd = static_cast<tReplayCommand>(command);
    }
    gApplication.getGame()->Replay->fillSaveInfo(&SaveInfo);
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
// Opens for the player whose pad asked. The full controls come with the advanced replay.
void cReplayControlOverlay::onShow(int arg)
{
    Player = 0;
    FullControls = gGameData.AdvancedReplay == 1;
    for (int i = 0; i < reinterpret_cast<tAIPlayersView*>(gApplication.getGame()->AI)->NumPlayers; i++) {
        if (padOf(reinterpret_cast<tAIPlayersView*>(gApplication.getGame()->AI)->Players[i]) == gOverlayInputPad) {
            Player = i;
            break;
        }
    }
    setViewIfLive(gApplication.getGame()->Replay, Player);
    Player = gApplication.getGame()->Replay->Player;
    gApplication.getGame()->Replay->fillSaveInfo(&SaveInfo);
    gApplication.getGame()->Replay->Cmd = kReplayCmd_FirstFrame;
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
    PanelWidth = 640.0f;
    PanelCentre = 320.0f;
    snapPanel();
}
#endif

INCLUDE_ASM("ui/replayoverlay", snapPanel__21cReplayControlOverlay);
#ifdef SKIP_ASM
// Puts the panel at its height at once.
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
// Moves it there, six points a frame. Target: 0 closed, 1 the controls, 2 the help too.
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
// Gives the screen back to the views' own cameras, except in a saved replay.
void cReplayControlOverlay::onHide(int arg)
{
    if (!gApplication.getGame()->Replay->Loaded) {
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
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gGraphicsMan.SetTextureClamp(1);
    gGraphicsMan.SetDepthMask(0);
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
        gGraphicsMan.SetDrawLayer(0xA);
        if (IsDimmed) {
            gGraphicsMan.BoarderRenderSetTexture(-1, 1);
            gShapeRenderer.setColour(0.8f, 0.1f, 0.1f, 0.1f);
            gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
        } else {
            gGraphicsMan.BoarderRenderSetTexture(-1, 1);
            gShapeRenderer.setColour(0.7f, 0.1f, 0.1f, 0.1f);
            gShapeRenderer.drawRect(PanelLeft, PanelTop, PanelWidth, 480.0f - PanelTop);
        }
        gGraphicsMan.SetDrawLayer(0xB);
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        drawPicture(this, PICTURE_PLAIN, PanelLeft, PanelTop, 0, PanelWidth, 480.0f - PanelTop);
        gGraphicsMan.SetDrawLayer(0xC);
        gGraphicsMan.BoarderRenderSetTexture(-1, 1);
        gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
        gShapeRenderer.drawRect(PanelLeft, PanelTop - 12.0f, PanelWidth, 24.0f);
    }
    gGraphicsMan.SetDrawLayer(0xD);
    if (Marking) {
        gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
        drawPicture(this, PICTURE_RECORD_LIGHT, PanelLeft + PanelWidth - 100.0f, PanelTop - 32.0f, PICTURE_CENTRED,
                    0.5f, 0.5f);
        if (TimerTick < 30) {
            gShapeRenderer.setColour(red);
            drawPicture(this, PICTURE_DISC, PanelLeft + PanelWidth - 99.0f, PanelTop - 32.0f, PICTURE_CENTRED, 0.67f,
                        0.67f);
        }
    }
    if (!Moving && !(Target == PanelSize && FullControls)) {
        gShapeRenderer.setColour(white);
        drawPicture(this, PICTURE_DPAD_BACK, PanelLeft + 45.0f, PanelTop - 43.0f, PICTURE_CENTRED, 1.0f, 1.0f);
        gGraphicsMan.SetDrawLayer(0xE);
        gShapeRenderer.setColour(shadow);
        drawPicture(this, PICTURE_DPAD, PanelLeft + 46.0f, PanelTop - 43.0f, PICTURE_CENTRED, 1.0f, 1.0f);
        gGraphicsMan.SetDrawLayer(0xF);
        if (Target == PanelSize) {
            gShapeRenderer.setColour(yellow);
            drawPicture(this, PICTURE_ARROW_DOWN, PanelLeft + 45.0f, PanelTop - 18.0f, PICTURE_CENTRED, 1.0f, 1.0f);
            gShapeRenderer.setColour(white);
            drawPicture(this, PICTURE_DPAD_DOWN, PanelLeft + 46.0f, PanelTop - 33.0f, PICTURE_CENTRED, 1.0f, 1.0f);
        } else {
            gShapeRenderer.setColour(yellow);
            drawPicture(this, PICTURE_ARROW_UP, PanelLeft + 45.0f, PanelTop - 68.0f, PICTURE_CENTRED, 1.0f, 1.0f);
            gShapeRenderer.setColour(white);
            drawPicture(this, PICTURE_DPAD_UP, PanelLeft + 45.0f, PanelTop - 52.0f, PICTURE_CENTRED, 1.0f, 1.0f);
        }
    }
    gGraphicsMan.SetDrawLayer(0xD);
    if (FullControls) {
        drawTimeline();
        drawTimelineMarks();
        drawStateText();
        drawHelp();
    } else {
        drawStateText();
        drawShortHelp();
    }
    gGraphicsMan.SetDepthMask(1);
}
#endif

INCLUDE_ASM("ui/replayoverlay", drawStateText__21cReplayControlOverlay);
#ifdef SKIP_ASM
// The panel's texts: the title, the camera's and the rider's names, the message and the prompts.
void cReplayControlOverlay::drawStateText()
{
    float alpha = 1.0f;
    if (IsDimmed) {
        alpha = 0.5f;
    }
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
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
        case kReplayCamera_Reverse:
            text = kReplayText_ReverseCamera;
            break;
        case kReplayCamera_Near:
            text = kReplayText_NearCamera;
            break;
        case kReplayCamera_Manual:
            text = kReplayText_ManualCamera;
            break;
        case kReplayCamera_Far:
            text = kReplayText_FarCamera;
            break;
        case kReplayCamera_Overhead:
            text = kReplayText_OverheadCamera;
            break;
        case kReplayCamera_Eyeball:
            text = kReplayText_EyeballCamera;
            break;
        case kReplayCamera_TV:
            text = kReplayText_TVCamera;
            break;
        case kReplayCamera_Artist:
            text = -1;
            break;
        default:
            text = kReplayText_MediumCamera;
            break;
        }
        gShapeRenderer.setColour(white);
        float x = PanelLeft + 20.0f;
        float y = PanelTop - 10.0f;
        if (text == -1) {
            MessageFont->textExtent("Artist", 0, 1.0f);
            MessageFont->text(x, y, "Artist");
        } else {
            MessageFont->textExtent(appText(text), 0, 1.0f);
            MessageFont->text(x, y, appText(text));
        }
        float yaw;
        float pitch;
        float distance;
        float fieldOfView;
        int rider = 0;
        getReplayCamera(&yaw, &pitch, &distance, &fieldOfView, &rider);
        ASSERT(rider >= 0 && rider < reinterpret_cast<tAIPlayersView*>(gApplication.getGame()->AI)->NumRiders);
        const char* name = gGameData.getRoster()->Players[rider].Name;
        x = PanelRight - 36.0f;
        MessageFont->text(x - MessageFont->textExtent(name, 0, 1.0f), y, name);
    }
    if (Marking) {
        const char* text = "REC";
        gShapeRenderer.setColour(1.0f, 1.0f, 0.0f, 0.0f);
        cGame* game = gApplication.getGame();
        game->TitleFont->textShadowed(PanelLeft + PanelWidth - 80.0f, PanelTop - 38.0f, text);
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
                MessageFont->textShadowed(x, y, appText(kReplayText_HideHelp));
            }
        } else {
            float x = PanelLeft + 70.0f;
            float y = PanelTop - 39.0f;
            MessageFont->textShadowed(x, y, appText(kReplayText_ShowHelp));
        }
    }
    if (gApplication.getGame()->Replay->isEndOfPlayback()) {
        cFont* font = gApplication.getGame()->MenuFont;
        float width = font->textExtent(appText(kReplayText_End), 0, 1.0f);
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        float x = 320.0f - width * 0.5f;
        font = gApplication.getGame()->MenuFont;
        float y = PanelTop - 60.0f;
        font->textShadowed(x, y, appText(kReplayText_End));
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", drawTimelineMarks__21cReplayControlOverlay);
#ifdef SKIP_ASM
// Descriptive name: raises a value to a lower limit.
static inline void raiseTo(int& value, int limit)
{
    value = limit < value ? value : limit;
}

// The panel's close view of the recording: the kept slots, the marked part, the camera cuts, the frames and where the
// replay is.
void cReplayControlOverlay::drawTimelineMarks()
{
    if (!Moving && !Target) {
        return;
    }
    beginTimelineView(this);
    int now = gApplication.getGame()->Replay->PlaybackTick;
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
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gGraphicsMan.SetTextureClamp(1);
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
    float height = getOverlayPicture(this, PICTURE_BAR)->Height * 0.85f;
    float y = PanelTop * (448.0f / 480.0f) + 68.92308f;
    float half = height * 0.5f - 1.0f;
    float left = PanelCentre * 0.8f + 15.0f - 179.2f;
    gShapeRenderer.setColour(white);
    drawBar(1, PanelCentre * 0.8f - 179.2f, y - height * 0.5f, 358.4f, height);
    gGraphicsMan.BoarderRenderSetTexture(-1, 1);
    gShapeRenderer.setColour(green);
    for (i = 0; i < SaveInfo.SlotCount; i++) {
        int start = SaveInfo.Slots[i]->Frame->FrameStartTick;
        int end = start + SaveInfo.Slots[i]->Duration;
        int to = first + ViewTicks;
        if (first < end && start < to) {
            int from = first < start ? start : first;
            if (end < to) {
                to = end;
            }
            drawBar(1, left + static_cast<float>(from - first) / ViewTicks * 328.4f, y - height * 0.5f,
                          static_cast<float>(to - from) / ViewTicks * 328.4f, height);
        }
        if (static_cast<int>(SaveInfo.Slots[i]->Frame->FrameStartTick) == now) {
            atSlot = true;
        }
    }
    if (FullControls && Marking) {
        gShapeRenderer.setColour(marked);
        int from = MarkStartTick;
        int to = first + ViewTicks;
        int tick = gApplication.getGame()->Replay->PlaybackTick;
        raiseTo(from, first);
        if (tick < to) {
            to = tick;
        }
        drawBar(1, left + static_cast<float>(from - first) / ViewTicks * 328.4f, y - height * 0.5f,
                      static_cast<float>(to - from) / ViewTicks * 328.4f, height);
    }
    if (FullControls) {
        gGraphicsMan.BoarderRenderSetTexture(-1, 1);
        for (i = 0; i < SaveInfo.CameraTrack->count(); i++) {
            int tick = SaveInfo.CameraTrack->getTick(i);
            if (first + ViewTicks < tick) {
                break;
            }
            if (tick >= first) {
                if (gApplication.getGame()->Replay->isPlaybackInput() &&
                    tick == static_cast<int>(gApplication.getGame()->Replay->PlaybackTick)) {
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
    for (i = 0; i < SaveInfo.NumFrames; i++) {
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
        drawPicture(this, PICTURE_BAR, x - 1.0f, y - 4.0f, 0, 7.0f, 1.2f);
    }
    endTimelineView();
}
#endif

INCLUDE_ASM("ui/replayoverlay", showMessage__21cReplayControlOverlayi);
#ifdef SKIP_ASM
// Shows a text for a second, before it fades out.
void cReplayControlOverlay::showMessage(int value)
{
    MessageAlpha = 1.0f;
    MessageText = value;
    MessageFrames = 60;
}
#endif

INCLUDE_ASM("ui/replayoverlay", drawTimeline__21cReplayControlOverlay);
#ifdef SKIP_ASM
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
    float now = static_cast<int>(gApplication.getGame()->Replay->PlaybackTick);
    float total = SaveInfo.Length;
    float left = PanelCentre * 0.8f - 204.8f;
    float y = PanelTop * (448.0f / 480.0f) + 26.046511f;
    float progress = now / total;
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gShapeRenderer.setColour(white);
    drawBar(1, left, y, 409.6f, 9.0f);
    gGraphicsMan.BoarderRenderSetTexture(-1, 1);
    if (FullControls) {
        for (int i = 1; i < SaveInfo.CameraTrack->count(); i++) {
            int tick = SaveInfo.CameraTrack->getTick(i);
            if (gApplication.getGame()->Replay->isPlaybackInput() &&
                tick == static_cast<int>(gApplication.getGame()->Replay->PlaybackTick)) {
                gShapeRenderer.setColour(yellow);
            } else {
                gShapeRenderer.setColour(0.8f, 1.0f, 0.0f, 0.0f);
            }
            float x = left + tick / total * 409.6f;
            gShapeRenderer.drawLine(x, y - 6.0f, x, y);
            gShapeRenderer.drawLine(x + 1.0f, y - 6.0f, x + 1.0f, y);
        }
    }
    gShapeRenderer.setColour(green);
    bool atSlot = false;
    for (int i = 0; i < SaveInfo.SlotCount; i++) {
        float start = static_cast<unsigned int>(SaveInfo.Slots[i]->Frame->FrameStartTick);
        float length = static_cast<unsigned int>(SaveInfo.Slots[i]->Duration);
        float end = start + length;
        float offset = start / total * 409.6f;
        if (SaveInfo.Length < end) {
            length = SaveInfo.Length - start;
        }
        drawBar(1, left + offset, y, length / total * 409.6f, 9.0f);
        if (static_cast<int>(SaveInfo.Slots[i]->Frame->FrameStartTick) == now) {
            atSlot = true;
        }
    }
    if (FullControls && Marking) {
        gShapeRenderer.setColour(marked);
        float width = static_cast<int>(gApplication.getGame()->Replay->PlaybackTick - MarkStartTick) / total * 409.6f;
        drawBar(1, left + MarkStartTick / total * 409.6f, y, width, 9.0f);
    }
    gShapeRenderer.setColour(white);
    drawBar(2, left, y, 409.6f, 9.0f);
    if (atSlot) {
        gShapeRenderer.setColour(yellow);
    } else {
        gShapeRenderer.setColour(red);
    }
    drawPicture(this, PICTURE_BAR, left + progress * 409.6f - 2.0f, y - 4.0f, 0, 5.0f, 0.6f);
    endTimelineView();
}
#endif

INCLUDE_ASM("ui/replayoverlay", beginTimelineView);
#ifdef SKIP_ASM
// Descriptive name: a flat 512 by 448 view pushed over the current one, its matrix the identity (checked against the
// assembly).
extern "C" void beginTimelineView(cReplayControlOverlay* overlay)
{
    ASSERT(gGraphicsMan.mViewportStackIdx < 3);
    cGraphicsMan::tView* view = &gGraphicsMan.ViewportStack[gGraphicsMan.mViewportStackIdx];
    view[1] = view[0];
    gGraphicsMan.mViewportStackIdx++;
    gGraphicsMan.setOrtho(0.0f, 0.0f, 512.0f, 448.0f, 0.0f, 1000.0f);
    gGraphicsMan.CurrentView->identity();
    gPS2GraphicsMan.setView(*gGraphicsMan.CurrentView);
}
#endif

INCLUDE_ASM("ui/replayoverlay", endTimelineView__21cReplayControlOverlay);
#ifdef SKIP_ASM
// Goes back to the view before beginTimelineView.
void cReplayControlOverlay::endTimelineView()
{
    PopViewport(&gGraphicsMan);
}
#endif

INCLUDE_ASM("ui/replayoverlay", drawShortHelp__21cReplayControlOverlay);
#ifdef SKIP_ASM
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
    float textX1 = 190.0f;
    float textX2 = 420.0f;
    float pictureX0 = 130.0f;
    float pictureX1 = 345.0f;
    float pictureX2 = 575.0f;
    gGraphicsMan.SetDrawLayer(0xD);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gShapeRenderer.setColour(white);
    float shift = MessageFont->MaxCharHeight * 0.5f;
    if (gApplication.Language == kLanguageBritish) {
        shift -= 1.0f;
        pictureX0 = 150.0f;
        textX2 = 450.0f;
        pictureX1 = 375.0f;
        pictureX2 = 570.0f;
    }
    float y0 = PanelTop + 40.0f;
    float y1 = PanelTop + 88.0f;
    drawPicture(this, PICTURE_BUTTON_BACK, pictureX0, y0, PICTURE_CENTRED, 1.0f, 1.0f);
    drawPicture(this, PICTURE_X, pictureX0, y0, PICTURE_CENTRED, 1.0f, 1.0f);
    drawPicture(this, PICTURE_START_BACK, pictureX0, y1, PICTURE_CENTRED, 1.0f, 1.0f);
    drawPicture(this, PICTURE_START, pictureX0, y1, PICTURE_CENTRED, 1.0f, 1.0f);
    drawPicture(this, PICTURE_SELECT_BACK, pictureX1, y0 - 1.0f, PICTURE_CENTRED, 1.0f, 1.0f);
    drawPicture(this, PICTURE_SELECT, pictureX1, y0 - 1.0f, PICTURE_CENTRED, 1.0f, 1.0f);
    drawPicture(this, PICTURE_SHIFT2_BACK, pictureX2, y0, PICTURE_CENTRED, 1.0f, 1.0f);
    drawPicture(this, PICTURE_RSHIFT2, pictureX2, y0 + 1.0f, PICTURE_CENTRED, 1.0f, 1.0f);
    y0 -= shift;
    drawPicture(this, PICTURE_SHIFT2_BACK, pictureX2, y1, PICTURE_CENTRED, 1.0f, 1.0f);
    drawPicture(this, PICTURE_LSHIFT2, pictureX2, y1 + 1.0f, PICTURE_CENTRED, 1.0f, 1.0f);
    drawPicture(this, PICTURE_ARROW_RIGHT, pictureX1 + 22.0f, y1 - 6.0f, 0, 1.0f, 1.0f);
    drawPicture(this, PICTURE_ARROW_LEFT, pictureX1 - 22.0f, y1 - 6.0f, PICTURE_FROM_RIGHT, 1.0f, 1.0f);
    drawPicture(this, PICTURE_DPAD_BACK, pictureX1, y1, PICTURE_CENTRED, 1.0f, 1.0f);
    gShapeRenderer.setColour(shadow);
    gGraphicsMan.SetDrawLayer(0xE);
    drawPicture(this, PICTURE_DPAD, pictureX1 + 1.0f, y1, PICTURE_CENTRED, 1.0f, 1.0f);
    gShapeRenderer.setColour(white);
    gGraphicsMan.SetDrawLayer(0xF);
    drawPicture(this, PICTURE_DPAD_LEFT, pictureX1 - 10.0f, y1, PICTURE_CENTRED, 1.0f, 1.0f);
    drawPicture(this, PICTURE_DPAD_RIGHT, pictureX1 + 10.0f, y1, PICTURE_CENTRED, 1.0f, 1.0f);
    y1 -= shift;
    gGraphicsMan.SetDrawLayer(0xD);
    MessageFont->textShadowed(textX0, y0, appText(kReplayText_PlayPause));
    MessageFont->textShadowed(textX0, y1, appText(kReplayText_Exit));
    MessageFont->textShadowed(textX1, y0, appText(kReplayText_ChangeCamera));
    MessageFont->textShadowed(textX1, y1, appText(kReplayText_ToggleSubject));
    MessageFont->textShadowed(textX2, y0, appText(kReplayText_SkipForward));
    MessageFont->textShadowed(textX2, y1, appText(kReplayText_SkipBackward));
    const char* start = "START";
    const char* select = "SELECT";
    MessageFont->textShadowed(0.8f, pictureX0 - MessageFont->textExtent(start, 0, 0.8f) * 0.5f, y1 + 20.0f, start);
    MessageFont->textShadowed(0.8f, pictureX1 - MessageFont->textExtent(select, 0, 0.8f) * 0.5f, y0 + 20.0f, select);
}
#endif

INCLUDE_ASM("ui/replayoverlay", drawHelp__21cReplayControlOverlay);
#ifdef SKIP_ASM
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
    gGraphicsMan.SetDrawLayer(0xD);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    float centre = 320.0f;
    gShapeRenderer.setColour(pictureColour);
    float top = PanelTop + 96.0f;
    int i;
    for (i = 0; i < 13; i++) {
        gGraphicsMan.SetDrawLayer(0xD);
        drawPicture(this, kReplayHelpPictures[i].BackPicture,
            centre + kReplayHelpPictures[i].X + kReplayHelpPictures[i].OffsetX,
            top + kReplayHelpPictures[i].Y + kReplayHelpPictures[i].OffsetY, PICTURE_CENTRED, 1.0f, 1.0f);
        gGraphicsMan.SetDrawLayer(0xE);
        drawPicture(this, kReplayHelpPictures[i].Picture, centre + kReplayHelpPictures[i].X,
            top + kReplayHelpPictures[i].Y, PICTURE_CENTRED, 1.0f, 1.0f);
    }
    gGraphicsMan.SetDrawLayer(0xD);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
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
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gShapeRenderer.setColour(lineColour);
    for (i = 0; i < 18; i++) {
        if (kReplayHelpTexts[i].Length > 0.0f) {
            float x;
            float y;
            float end;
            if (kReplayHelpTexts[i].Align == 0) {
                x = centre + kReplayHelpTexts[i].X;
                float height = MessageFont->MaxCharHeight;
                y = top + kReplayHelpTexts[i].Y + height - 6.0f;
                end = x + kReplayHelpTexts[i].Length;
                drawPicture(this, PICTURE_HELP_LINE, x, y, PICTURE_ON_SIDE, kReplayHelpTexts[i].Length, 1.0f);
            } else if (kReplayHelpTexts[i].Align == 1) {
                x = centre + kReplayHelpTexts[i].X - 2.0f;
                y = top + kReplayHelpTexts[i].Y + MessageFont->MaxCharHeight * 0.3f;
                end = x - kReplayHelpTexts[i].Length;
                drawPicture(this, PICTURE_HELP_LINE, x, y, PICTURE_FROM_RIGHT, kReplayHelpTexts[i].Length, 1.0f);
                if (kReplayHelpTexts[i].Picture != -1) {
                    float width = MessageFont->textExtent(appText(kReplayHelpTexts[i].Text), 0, 1.0f);
                    tPictureSize* picture = getOverlayPicture(this, kReplayHelpTexts[i].Picture);
                    float pictureX;
                    float pictureY;
                    if (kReplayHelpTexts[i].PictureFlags == 0) {
                        pictureX = centre + kReplayHelpTexts[i].X + (width + 3.0f);
                        pictureY = top + kReplayHelpTexts[i].Y + 2.0f;
                    } else {
                        pictureX = centre + kReplayHelpTexts[i].X + (width + 3.0f);
                        pictureY = top + kReplayHelpTexts[i].Y +
                            MessageFont->MaxCharHeight * 0.5f - picture->Height * 0.5f;
                    }
                    drawPicture(this, kReplayHelpTexts[i].Picture, pictureX, pictureY,
                        kReplayHelpTexts[i].PictureFlags, 0.4f, 0.4f);
                }
            } else {
                x = centre + kReplayHelpTexts[i].X + 4.0f;
                y = top + kReplayHelpTexts[i].Y + MessageFont->MaxCharHeight * 0.3f;
                end = x + kReplayHelpTexts[i].Length;
                drawPicture(this, PICTURE_HELP_LINE, x, y, 0, kReplayHelpTexts[i].Length, 1.0f);
                if (kReplayHelpTexts[i].Picture != -1) {
                    float width = MessageFont->textExtent(appText(kReplayHelpTexts[i].Text), 0, 1.0f);
                    tPictureSize* picture = getOverlayPicture(this, kReplayHelpTexts[i].Picture);
                    float pictureX;
                    float pictureY;
                    if (kReplayHelpTexts[i].PictureFlags == 0) {
                        pictureX = centre + kReplayHelpTexts[i].X - (width + picture->Width * 0.4f + 3.0f);
                        pictureY = top + kReplayHelpTexts[i].Y + 4.0f;
                    } else {
                        pictureX = centre + kReplayHelpTexts[i].X - (width + picture->Height * 0.4f + 3.0f);
                        pictureY = top + kReplayHelpTexts[i].Y +
                            MessageFont->MaxCharHeight * 0.5f - picture->Height * 0.5f;
                    }
                    drawPicture(this, kReplayHelpTexts[i].Picture, pictureX, pictureY,
                        kReplayHelpTexts[i].PictureFlags, 0.4f, 0.4f);
                }
            }
            if (kReplayHelpTexts[i].Drop != 0.0f) {
                float drop = EA::Math::fAbs(kReplayHelpTexts[i].Drop);
                if (kReplayHelpTexts[i].Drop < 0.0f) {
                    y += kReplayHelpTexts[i].Drop;
                    if (kReplayHelpTexts[i].Align == 2) {
                        drawPicture(this, PICTURE_HELP_LINE, end - 3.0f, y, PICTURE_ON_SIDE | PICTURE_MIRRORED, drop,
                                    1.0f);
                    } else {
                        drawPicture(this, PICTURE_HELP_LINE, end, y, PICTURE_ON_SIDE, drop, 1.0f);
                    }
                } else {
                    drawPicture(this, PICTURE_HELP_LINE, end, y, PICTURE_ON_SIDE, drop, 1.0f);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", __14cReplayOverlayi);
#ifdef SKIP_ASM
// Closed.
cReplayOverlay::cReplayOverlay()
{
    State = kReplayScreen_Leave;
    NextOverlay = -1;
    Player = -1;
    KeptRider = 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", updateOverlay__14cReplayOverlay);
#ifdef SKIP_ASM
// What the state does each frame.
void cReplayOverlay::updateOverlay()
{
    switch (State) {
    case kReplayScreen_Save:
        update();
        if (isDone()) {
            setState(kReplayScreen_Menu);
        }
        break;
    case kReplayScreen_Watch:
        break;
    case kReplayScreen_Menu:
        updateMenu();
        break;
    case kReplayScreen_Resume:
        break;
    case kReplayScreen_AskQuit:
        updateQuitMessage();
        break;
    case kReplayScreen_Leave:
        break;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", onShow__14cReplayOverlayi);
#ifdef SKIP_ASM
// Opens for the player whose pad asked, and keeps the race to come back to.
void cReplayOverlay::onShow(int arg)
{
    Player = 0;
    for (int i = 0; i < reinterpret_cast<tAIPlayersView*>(gApplication.getGame()->AI)->NumPlayers; i++) {
        if (padOf(reinterpret_cast<tAIPlayersView*>(gApplication.getGame()->AI)->Players[i]) == gOverlayInputPad) {
            Player = i;
            break;
        }
    }
    setViewIfLive(gApplication.getGame()->Replay, Player);
    Player = gApplication.getGame()->Replay->Player;
    gApplication.getGame()->Replay->holdForPlayback();
    ManagerGainState();
    NextOverlay = -1;
    setSaveSize(kReplaySaveSize);
    writeSetFileType(kMCFileType_Replay);
    KeptRider = gApplication.getGame()->Views[0].Camera->getRider();
    gPS2GraphicsMan.setMinFlipWait(2);
}
#endif

INCLUDE_ASM("ui/replayoverlay", onHide__14cReplayOverlayi);
#ifdef SKIP_ASM
// Puts the views and the first camera back.
void cReplayOverlay::onHide(int arg)
{
    ASSERT(KeptRider);
    ManagerLoseState();
    if (!gApplication.getGame()->Replay->EndReplay) {
        gApplication.getGame()->restoreViews();
    }
    setCameraRider(gApplication.getGame()->Views[0].Camera, KeptRider);
    gPS2GraphicsMan.MinFlipWait = 1;
}
#endif

INCLUDE_ASM("ui/replayoverlay", setState__14cReplayOverlayi);
#ifdef SKIP_ASM
// Changes the state (checked against the assembly). Leaving the replay, playing it, its menu, saving, or asking
// whether to quit.
void startFade();
extern cMenuSys gMenuSystem;
// Descriptive name: the camera the view at index follows (cGame's Views[index] at 0xA0).
static inline cBxCamera* replayViewCamera(cGame* game, int index)
{
    return game->getView(index)->Camera;
}
void cReplayOverlay::setState(int state)
{
        switch (state) {
    case kReplayScreen_Resume:
        setBlocking(false, false);
        static_cast<cReplayControlOverlay*>(gApplication.getGame()->OverlayMan->getReplayControlOverlay())->IsDimmed =
            false;
        static_cast<cReplayControlOverlay*>(gApplication.getGame()->OverlayMan->getReplayControlOverlay())->IsHidden =
            false;
        gpBXAudio->ResumeAudio();
        startFade();
        state = kReplayScreen_Watch;
        break;
    case kReplayScreen_Watch:
        cMCOverlayManager::mSave = 1;
        setBlocking(false, false);
        startReplayCamera(1);
        stopScript(gApplication.getGame()->Views[0].Camera);
        if (gApplication.getGame()->Replay->Loaded) {
            if (!gGameData.AdvancedReplay) {
                gApplication.getGame()->Replay->updateCameraCut(0);
            }
            gApplication.getGame()->Replay->applyCamera();
        } else {
            gApplication.getGame()->Replay->startReplay((int)gMenuSystem.getActivePad(), 0);
        }
        {
        cBoarder* rider = replayViewCamera(gApplication.getGame(), Player)->getRider();
        setCameraRider(gApplication.getGame()->Views[0].Camera, rider);
        }
        if (!gApplication.getGame()->Replay->EndReplay) {
            gApplication.getGame()->useOneView();
        }
        gApplication.getGame()->OverlayMan->showOverlay(kOverlayReplayControl, -1);
        gpBXAudio->STREAM_Purge(2);
        gpBXAudio->STREAM_Purge(0);
        gpBXAudio->BANKMONITOR_DestroyAll();
        gpBXAudio->StartEvent();
        gpBXAudio->PauseAudio();
        startFade();
        break;
    case kReplayScreen_Save:
        setBlocking(false, true);
        static_cast<cReplayControlOverlay*>(gApplication.getGame()->OverlayMan->getReplayControlOverlay())->IsHidden =
            true;
        ManagerStart();
        startFade();
        break;
    case kReplayScreen_Menu:
        setBlocking(false, true);
        static_cast<cReplayControlOverlay*>(gApplication.getGame()->OverlayMan->getReplayControlOverlay())->IsHidden =
            false;
        static_cast<cReplayControlOverlay*>(gApplication.getGame()->OverlayMan->getReplayControlOverlay())->IsDimmed =
            true;
        SelectedLine = REPLAY_MENU_EXIT;
        gpBXAudio->PauseAudio();
        startFade();
        break;
    case kReplayScreen_Leave:
        setBlocking(false, true);
        if (!gApplication.getGame()->Replay->Loaded) {
            gApplication.getGame()->Replay->stopReplay();
        }
        gApplication.getGame()->OverlayMan->hideOverlay(kOverlayReplay, -1);
        gApplication.getGame()->OverlayMan->hideOverlay(kOverlayReplayControl, -1);
        if (NextOverlay != -1) {
            gApplication.getGame()->OverlayMan->showOverlay(NextOverlay, -1);
            gpBXAudio->STREAM_Purge(2);
            gpBXAudio->STREAM_Purge(0);
            gpBXAudio->BANKMONITOR_DestroyAll();
            gpBXAudio->ResumeAudio();
            gpBXAudio->MUSIC_Stop();
        } else {
            gApplication.getGame()->IsLeaving = true;
        }
        startFade();
        break;
    case kReplayScreen_AskQuit:
        setMessage(LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVExitReplay),
                      LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVAreYouSure),
                      LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVYes), 0,
                      LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVNo));
        break;
    }
    State = state;
}
#endif

INCLUDE_ASM("ui/replayoverlay", onConfirmPad__14cReplayOverlayi);
#ifdef SKIP_ASM
// Opens the menu, for the same pad only, or for another once that one is unplugged.
void cReplayOverlay::onConfirmPad(int port)
{
    if (State == kReplayScreen_Watch) {
        ASSERT(gOverlayInputPad);
        ASSERT(gPadCache.GetPad(port));
        if (!gOverlayInputPad->Connected
            || gPadCache.GetPad(port) == gOverlayInputPad) {
            playConfirmSound();
            setState(kReplayScreen_Menu);
        }
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", renderBack__14cReplayOverlay);
#ifdef SKIP_ASM
// Draws the state's screen.
void cReplayOverlay::renderBack()
{
    switch (State) {
    case kReplayScreen_Menu:
        drawReplayMenu();
        break;
    case kReplayScreen_Save:
        drawBackdrop();
        drawManagerState();
        break;
    case kReplayScreen_Watch:
        break;
    case kReplayScreen_Resume:
        break;
    case kReplayScreen_AskQuit:
        drawBackdrop();
        drawPromptMessage();
        break;
    case kReplayScreen_Leave:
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
    if (buttons & PAD_START) {
        playBackSound();
        setState(kReplayScreen_Resume);
    } else if (buttons & PAD_TRIANGLE) {
        playBackSound();
        setState(kReplayScreen_Resume);
    } else if (buttons & PAD_X) {
        if (SelectedLine == REPLAY_MENU_SAVE) {
            playConfirmSound();
            setState(kReplayScreen_Save);
            static_cast<cReplayControlOverlay*>(gApplication.getGame()->OverlayMan->getReplayControlOverlay())->IsHidden = true;
            ManagerStart();
        } else if (SelectedLine == REPLAY_MENU_EXIT) {
            playConfirmSound();
            if (gApplication.getGame()->Replay->Loaded) {
                setState(kReplayScreen_AskQuit);
            } else {
                setState(kReplayScreen_Leave);
            }
        } else {
            playBackSound();
            setState(kReplayScreen_Resume);
        }
    } else if (buttons & (PAD_DPAD_UP | PAD_LJOY_UP)) {
        if (SelectedLine == REPLAY_MENU_CONTINUE) {
            playMoveSound();
            SelectedLine = REPLAY_MENU_EXIT;
        } else if (SelectedLine == REPLAY_MENU_EXIT) {
            playMoveSound();
            SelectedLine = REPLAY_MENU_SAVE;
        }
    } else if (buttons & (PAD_DPAD_DOWN | PAD_LJOY_DOWN)) {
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
    if (answer == ANSWER_ACCEPT) {
        setState(kReplayScreen_Leave);
    } else if (answer == ANSWER_CANCEL) {
        setState(kReplayScreen_Menu);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", drawReplayMenu__14cReplayOverlay);
#ifdef SKIP_ASM
// The menu's three lines.
void cReplayOverlay::drawReplayMenu()
{
    gGraphicsMan.SetDrawLayer(0x12);
    const unsigned short* lines[3];
    lines[0] = LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVMenuSaveReplay);
    lines[1] = LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVExitReplay);
    lines[2] = LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kPauseMainContinue);
    const unsigned short* title = LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVReplayMenu);
    drawDialogue(static_cast<cBackdropOverlay*>(this), title, lines, 3, SelectedLine, 0x58);
}
#endif

INCLUDE_ASM("ui/replayoverlay", callbackWriteStart__14cReplayOverlay);
#ifdef SKIP_ASM
// A save starts with how the race was set up.
void cReplayOverlay::callbackWriteStart()
{
    tRaceRoster* roster = gGameData.getRoster();
    roster->CheckSum = 0;
    roster->CheckSum = MEM_checksum(roster, sizeof(tRaceRoster));
    WriteData(reinterpret_cast<char*>(roster), sizeof(tRaceRoster));
    gApplication.getGame()->Replay->initSave();
}
#endif

INCLUDE_ASM("ui/replayoverlay", callbackWriteUpdate__14cReplayOverlayi);
#ifdef SKIP_ASM
// The next block, with its checksum; 0 after the last.
int cReplayOverlay::callbackWriteUpdate(int remaining)
{
    int size = remaining;
    char* buffer = 0;
    if (gApplication.getGame()->Replay->getSaveData(&buffer, size)) {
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
// Frees the buffers.
void cReplayOverlay::callbackWriteFailed()
{
    gApplication.getGame()->Replay->freeSaveBuffers();
}
#endif

INCLUDE_ASM("ui/replayoverlay", callbackWriteEnd__14cReplayOverlay);
#ifdef SKIP_ASM
// The same.
void cReplayOverlay::callbackWriteEnd()
{
    gApplication.getGame()->Replay->finishSave();
}
#endif

INCLUDE_ASM("ui/replayoverlay", _GLOBAL_$I$__21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", replaySetColour__9c2DRenderRC5tARGB);
#ifdef SKIP_ASM
// This file's copies of the inline functions of the drawing objects start here.
void c2DRender::replaySetColour(const tARGB& colour)
{
    setColourValues(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("ui/replayoverlay", replaySetTexture__FP12cGraphicsManii);
#ifdef SKIP_ASM
// This file's copy of the inline that passes SetTexture on.
void replaySetTexture(cGraphicsMan*, int textureId, int context)
{
    if (textureId < 0) {
        gPS2GraphicsMan.SetTexture(-1, context);
    } else {
        gPS2GraphicsMan.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", replaySetTextureClamp__FP12cGraphicsMani);
#ifdef SKIP_ASM
// As above.
void replaySetTextureClamp(cGraphicsMan*, int value)
{
    gPS2GraphicsMan.SetTextureClamp(value, 1);
}
#endif

INCLUDE_ASM("ui/replayoverlay", replaySetDrawLayer__FP12cGraphicsMani);
#ifdef SKIP_ASM
// As above.
void replaySetDrawLayer(cGraphicsMan*, int value)
{
    gPS2GraphicsMan.SetDrawLayer(value);
}
#endif

INCLUDE_ASM("ui/replayoverlay", replaySetDepthMask__FP12cGraphicsMani);
#ifdef SKIP_ASM
// As above.
void replaySetDepthMask(cGraphicsMan*, int value)
{
    gPS2GraphicsMan.SetDepthMask(value, 1);
}
#endif

INCLUDE_ASM("ui/replayoverlay", replaySetBlendMode__FP12cGraphicsMani);
#ifdef SKIP_ASM
// As above.
void replaySetBlendMode(cGraphicsMan*, int value)
{
    gPS2GraphicsMan.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("ui/replayoverlay", replayPopViewport);
#ifdef SKIP_ASM
extern "C" void lessonManSetViewportPerspective(cGraphicsMan* graphics, float fov, float zNear, float zFar);
// Goes back to the view before the one in use and sets it up again.
extern "C" void replayPopViewport(cGraphicsMan* graphics)
{
    ASSERT(graphics);
    ASSERT(graphics->mViewportStackIdx > 0);
    graphics->mViewportStackIdx--;
    cGraphicsMan::tView& view = graphics->ViewportStack[graphics->mViewportStackIdx];
    graphics->SetViewportWindow(view.X, view.Y, view.W, view.H);
    if (view.IsOrthographic == 0) {
        lessonManSetViewportPerspective(graphics, view.Fov, view.ZNear, view.ZFar);
    } else {
        float left = view.Left;
        float top = view.Top;
        float right = view.Right;
        float bottom = view.Bottom;
        float zNear = view.ZNear;
        float zFar = view.ZFar;
        cGraphicsMan::tView& current = graphics->ViewportStack[graphics->mViewportStackIdx];
        current.IsOrthographic = 1;
        current.Left = left;
        current.Top = top;
        current.Right = right;
        current.Bottom = bottom;
        current.ZNear = zNear;
        current.ZFar = zFar;
        gPS2GraphicsMan.SetViewportOrthographic(current.X, current.Y, current.W, current.H, current.ZNear, current.ZFar,
                                 current.Left, current.Top, current.Right, current.Bottom);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", replaySetViewportPerspective__12cGraphicsManfff);
#ifdef SKIP_ASM
// As above.
void cGraphicsMan::replaySetViewportPerspective(float fov, float zNear, float zFar)
{
    tView& view = ViewportStack[mViewportStackIdx];
    view.IsOrthographic = 0;
    view.ZNear = zNear;
    view.ZFar = zFar;
    view.Fov = fov;
    gPS2GraphicsMan.SetViewportPerspective(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("ui/replayoverlay", replaySetViewportWindow__12cGraphicsManffff);
#ifdef SKIP_ASM
// As above.
void cGraphicsMan::replaySetViewportWindow(float x, float y, float w, float h)
{
    ViewportStack[mViewportStackIdx].X = x;
    ViewportStack[mViewportStackIdx].Y = y;
    ViewportStack[mViewportStackIdx].W = w;
    ViewportStack[mViewportStackIdx].H = h;
    gPS2GraphicsMan.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("ui/replayoverlay", getInput__14cReplayOverlay);
#ifdef SKIP_ASM
// The buttons just pressed on the pad that opened the replay.
int cReplayOverlay::getInput()
{
    ASSERT(gOverlayInputPad);
    return takePressed(gOverlayInputPad);
}
#endif

INCLUDE_ASM("ui/replayoverlay", onCursorMove__14cReplayOverlay);
#ifdef SKIP_ASM
// A sound for the memory card's questions, these three.
void cReplayOverlay::onCursorMove()
{
    playMoveSound();
}
#endif

INCLUDE_ASM("ui/replayoverlay", onCancel__14cReplayOverlay);
#ifdef SKIP_ASM
// As above.
void cReplayOverlay::onCancel()
{
    playBackSound();
}
#endif

INCLUDE_ASM("ui/replayoverlay", onAccept__14cReplayOverlay);
#ifdef SKIP_ASM
// As above.
void cReplayOverlay::onAccept()
{
    playConfirmSound();
}
#endif

INCLUDE_ASM("ui/replayoverlay", setNextOverlay__14cReplayOverlayi);
#ifdef SKIP_ASM
// What opens when the replay closes; -1 leaves the race.
void cReplayOverlay::setNextOverlay(int value)
{
    NextOverlay = value;
}
#endif

INCLUDE_ASM("ui/replayoverlay", getReplayOverlay__14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", _$_14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", unhide__21cReplayControlOverlay);
#ifdef SKIP_ASM
// Shows the panel.
void cReplayControlOverlay::unhide()
{
    IsHidden = false;
}
#endif

INCLUDE_ASM("ui/replayoverlay", undim__21cReplayControlOverlay);
#ifdef SKIP_ASM
// Draws it bright.
void cReplayControlOverlay::undim()
{
    IsDimmed = false;
}
#endif

INCLUDE_ASM("ui/replayoverlay", hide__21cReplayControlOverlay);
#ifdef SKIP_ASM
// Doesn't draw it.
void cReplayControlOverlay::hide()
{
    IsHidden = true;
}
#endif

INCLUDE_ASM("ui/replayoverlay", dim__21cReplayControlOverlay);
#ifdef SKIP_ASM
// Draws it dark, and it doesn't read the buttons.
void cReplayControlOverlay::dim()
{
    IsDimmed = true;
}
#endif

INCLUDE_ASM("ui/replayoverlay", _$_19cReplayBackdropCopy);
#ifdef SKIP_ASM
// Empty.
cReplayBackdropCopy::~cReplayBackdropCopy() {}
#endif

INCLUDE_ASM("ui/replayoverlay", isPerView__20cReplayScreenInlines);
#ifdef SKIP_ASM
// As the comment at cReplayScreenInlines says, from here on.
int cReplayScreenInlines::isPerView()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", renderFront__20cReplayScreenInlines);
#ifdef SKIP_ASM
// As above.
void cReplayScreenInlines::renderFront()
{
}
#endif

INCLUDE_ASM("ui/replayoverlay", restoreFlags__20cReplayScreenInlines);
#ifdef SKIP_ASM
// As above.
void cReplayScreenInlines::restoreFlags()
{
    Flags = SavedFlags;
}
#endif

INCLUDE_ASM("ui/replayoverlay", saveFlags__20cReplayScreenInlines);
#ifdef SKIP_ASM
// As above.
void cReplayScreenInlines::saveFlags()
{
    SavedFlags = Flags;
}
#endif

INCLUDE_ASM("ui/replayoverlay", getPopFinishOverlay__20cReplayScreenInlines);
#ifdef SKIP_ASM
// As above.
int cReplayScreenInlines::getPopFinishOverlay()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", getRaceResultsOverlay__20cReplayScreenInlines);
#ifdef SKIP_ASM
// As above.
int cReplayScreenInlines::getRaceResultsOverlay()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", getPauseMenuOverlay__20cReplayScreenInlines);
#ifdef SKIP_ASM
// As above.
int cReplayScreenInlines::getPauseMenuOverlay()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", getReplayOverlay__20cReplayScreenInlines);
#ifdef SKIP_ASM
// As above.
int cReplayScreenInlines::getReplayOverlay()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", _$_17tReplayScreenCopy);
#ifdef SKIP_ASM
// As above: cScreenOverlay's destructor.
tReplayScreenCopy::~tReplayScreenCopy()
{
}
#endif

INCLUDE_ASM("ui/replayoverlay", replayClear__18cHighlightPlaylist);
#ifdef SKIP_ASM
// This file's copy of the inline that empties a playlist.
void cHighlightPlaylist::replayClear()
{
    Count = 0;
    Current = 0;
    MEM_fill(Slots, 0, sizeof(Slots));
}
#endif

INCLUDE_ASM("ui/replayoverlay", restoreViewSplit__FP5cGame);
#ifdef SKIP_ASM
// This file's copies of two inline functions of cGame: restoreViews and useOneView.
void restoreViewSplit(cGame* game)
{
    game->NumViews = game->UsualNumViews;
    divideScreen(game);
}
#endif

INCLUDE_ASM("ui/replayoverlay", useSingleView__FP5cGame);
#ifdef SKIP_ASM
// As above.
void useSingleView(cGame* game)
{
    game->NumViews = 1;
    divideScreen(game);
}
#endif

INCLUDE_ASM("ui/replayoverlay", replayFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void replayFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
tHelpPicture kReplayHelpPictures[13] = {
    { 18.0f, 155.0f, PICTURE_START, 0.0f, 0.0f, PICTURE_START_BACK, 0 },
    { -18.0f, 155.0f, PICTURE_SELECT, 0.0f, -1.0f, PICTURE_SELECT_BACK, 0 },
    { 28.0f, 185.0f, PICTURE_STICK, 0.0f, 0.0f, PICTURE_STICK_BACK, 0 },
    { -28.0f, 185.0f, PICTURE_STICK, 0.0f, 0.0f, PICTURE_STICK_BACK, 0 },
    { -68.0f, 155.0f, PICTURE_DPAD, -1.0f, 0.0f, PICTURE_DPAD_BACK, 0 },
    { 56.0f, 155.0f, PICTURE_SQUARE, 0.0f, 0.5f, PICTURE_BUTTON_BACK, 0 },
    { 94.0f, 155.0f, PICTURE_CIRCLE, 0.0f, 0.5f, PICTURE_BUTTON_BACK, 0 },
    { 75.0f, 136.0f, PICTURE_TRIANGLE, 0.0f, 0.0f, PICTURE_BUTTON_BACK, 0 },
    { 75.0f, 175.0f, PICTURE_X, 0.0f, 0.0f, PICTURE_BUTTON_BACK, 0 },
    { -64.0f, 42.0f, PICTURE_LSHIFT2, 0.0f, -1.0f, PICTURE_SHIFT2_BACK, 0 },
    { -64.0f, 72.0f, PICTURE_LSHIFT, 0.0f, 0.0f, PICTURE_SHIFT_BACK, 0 },
    { 64.0f, 42.0f, PICTURE_RSHIFT2, 0.0f, -1.0f, PICTURE_SHIFT2_BACK, 0 },
    { 64.0f, 72.0f, PICTURE_RSHIFT, 0.0f, 0.0f, PICTURE_SHIFT_BACK, 0 },
};

tHelpText kReplayHelpTexts[18] = {
    { -104.0f, 63.0f, kReplayText_Shift, 2, 18.0f, 0.0f, -1, 0 },
    { 104.0f, 63.0f, kReplayText_FrameForward, 1, 2e+01f, 0.0f, -1, 0 },
    { -104.0f, 32.0f, kReplayText_SkipBackward, 2, 18.0f, 0.0f, -1, 0 },
    { 104.0f, 32.0f, kReplayText_SkipForward, 1, 2e+01f, 0.0f, -1, 0 },
    { -108.0f, 9e+01f, kReplayText_ChangeCamera, 2, 85.0f, 48.0f, -1, 0 },
    { 16.0f, 101.0f, kReplayText_Exit, 0, 27.0f, 0.0f, -1, 0 },
    { -108.0f, 117.0f, 193, 2, 34.0f, 9.0f, -1, 0 },
    { -108.0f, 173.0f, 194, 2, 37.0f, -5.0f, -1, 0 },
    { -108.0f, 146.0f, kReplayText_ToggleSubject, 2, 13.0f, 0.0f, -1, 0 },
    { -8e+01f, 2.2e+02f, kReplayText_PlayHighlights, 2, 5e+01f, -22.0f, 104, PICTURE_ON_SIDE },
    { 118.0f, 192.0f, kReplayText_DeleteHighlight, 1, 62.0f, -31.0f, -1, 0 },
    { 118.0f, 126.0f, kReplayText_DeleteCamera, 1, 29.0f, 0.0f, -1, 0 },
    { 118.0f, 146.0f, kReplayText_RecordHighlight, 1, 11.0f, 0.0f, -1, 0 },
    { 118.0f, 166.0f, kReplayText_PlayPause, 1, 29.0f, 0.0f, -1, 0 },
    { 6e+01f, 2.2e+02f, kReplayText_CameraRotation, 1, 32.0f, -22.0f, -1, 0 },
    { -8e+01f, 195.0f, kReplayText_SelectHighlight, 2, 2e+01f, 25.0f, 104, 0 },
    { 6e+01f, 2.4e+02f, kReplayText_Zoom, 1, 32.0f, -17.0f, 104, PICTURE_ON_SIDE },
    { 6e+01f, 2.6e+02f, 223, 1, 32.0f, -18.0f, 104, 0 },
};
#endif
