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
    void func_001E64B0();
    void func_001E64C0();
    int func_001E64A0();
    void func_001E64A8();
    int func_001E64D0();
    int func_001E64D8();
    int func_001E64E0();
    int func_001E64E8();
    void func_001E6518();
    int Unknown00;
    int Unknown04;
    char Unknown08[0xC];
    int Unknown14;
    char Unknown18[0x170];
    int Unknown188;
    char Unknown18C[0x29C];
    int Unknown428;
    int Unknown42C;
};
struct tUnknownView {
    void func_001E61A0(float x, float y, float z);
    void func_001E61F8(float x, float y, float w, float h);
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
struct tUnknownPad { // what D_002C5128 points to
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
void func_00131848(cUnknown295E90* manager);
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
const unsigned short* func_00234E80(cUnknownTextTable* table, int id);
extern cPadCache D_00285290;
#include "main/gametable.h"
extern tAIUnknownTable D_0027A598;
extern int D_00291648[];
extern "C" {
void func_001AA568(void* menu, const unsigned short* title, const unsigned short** lines, int count, int selected, int arg);
int func_0023B924(const void* data, int size);
}
void func_00188F68(cGame* game);
void func_0015F700(int a, int b);
void func_0015FAE0(float* a, float* b, float* c, float* d, int* rider);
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
extern tUnknown2967E0 D_002967E0[13];
extern tUnknown296950 D_00296950[18];
extern char D_002C5398[];
extern char D_002C53A0[];
extern "C" {
tUnknownPicture* func_001A8DF8(cScreenOverlay* overlay, int index);
void func_001A90B8(cScreenOverlay* overlay, int picture, int flags, float x, float y, float width, float height);
void func_001E4340();
}
int func_0015F828();
void func_0015FD58(int a, float b);
void func_0015F7F0(int a);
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
        replay->Unknown1C = view;
    }
}
// Descriptive name: a text of the application's table.
static inline const unsigned short* appText(int id)
{
    return func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), id);
}
static inline cPadDevice* padOf(const void* player)
{
    return **reinterpret_cast<cPadDevice** const*>(reinterpret_cast<const char*>(player) + 0x8A0);
}
unsigned short* func_0019A7F8(unsigned short* dest, const unsigned short* src); // copies a 16-bit string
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
    func_0019A7F8(Unknown368, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x9C));
    Unknown0EC = D_002852F8.getGame()->MenuFont;
    tRect rect;
    Unknown0EC->textExtent(Unknown368, &rect, 1.0f);
    Unknown110 = rect.W;
    Unknown114 = Unknown0EC->MaxCharHeight;
    Moving = 0;
    Unknown414 = -1;
    Unknown41C = 1;
    Unknown3F4 = 0;
    Target = 1;
    Unknown420 = 0;
    Unknown424 = 0;
    Unknown3FC = 0;
    Unknown400 = 0;
    Unknown408 = 0;
    Unknown40C = 0;
    Unknown410 = 0;
    Unknown438 = 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", _$_21cReplayControlOverlay);
#ifdef SKIP_ASM
cReplayControlOverlay::~cReplayControlOverlay()
{
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001B7188__21cReplayControlOverlay);
#ifdef SKIP_ASM
// 99.9%: two registers swapped in the second frame step's end-of-playback test.
// The update: the message's fade, the panel's buttons, and what the replay is told to do.
void cReplayControlOverlay::func_001B7188()
{
    if (!D_002C5128) {
        return;
    }
    func_001E25B0();
    if (Unknown408 > 0.0f) {
        if (Unknown40C > 0) {
            Unknown40C--;
        } else {
            Unknown408 -= 0.016f;
            if (Unknown408 < 0.0f) {
                Unknown408 = 0.0f;
            }
        }
    }
    if (Unknown404) {
        if (Unknown404 < 0) {
            Unknown404 += 5;
            if (Unknown404 > 0) {
                Unknown404 = 0;
            }
        } else {
            Unknown404 -= 5;
            if (Unknown404 < 0) {
                Unknown404 = 0;
            }
        }
    }
    if (Unknown42C) {
        return;
    }
    Unknown400++;
    if (Unknown400 > 60) {
        Unknown400 = 0;
    }
    if (D_002852F8.getGame()->Unknown38->isPlaybackStart()) {
        return;
    }
    if (D_002852F8.getGame()->Unknown38->isPlaybackInput()) {
        Unknown430 = 0;
    }
    if (D_002852F8.getGame()->Unknown38->isInstantPlayback()) {
        return;
    }
    int command = 0;
    int pressed = reinterpret_cast<tUnknownPad*>(D_002C5128)->Now & ~reinterpret_cast<tUnknownPad*>(D_002C5128)->Held;
    int held = reinterpret_cast<tUnknownPad*>(D_002C5128)->Now;
    int repeat = Unknown420;
    Unknown420 = 0;
    if (Unknown424) {
        pressed &= Unknown424 | 0x1E00200;
        held &= Unknown424 | 0x1E00200;
    }
    if (!(held & Unknown424)) {
        repeat = 0;
    }
    Unknown424 = 0;
    if (pressed & 1) {
        if (Target < Unknown41C) {
            D_002C56E8->func_001FC2C0();
            Moving = 1;
            Target++;
        }
    } else if (pressed & 2) {
        if (Target > 0) {
            D_002C56E8->func_001FC2C0();
            Moving = 1;
            Target--;
        }
    }
    int frameStep = held & 0x200;
    if (frameStep) {
        if (pressed & 0x1000) {
            D_002C56E8->func_00209730(0);
            D_002852F8.getGame()->Unknown38->func_00195F20(0);
            if (D_002852F8.getGame()->Unknown38->isPlaybackInput()) {
                if (D_002852F8.getGame()->Unknown38->Unknown2C) {
                    func_001A9498();
                    command = 1;
                }
            } else {
                func_001A9498();
                command = 7;
            }
        } else if (pressed & 0x2000) {
            D_002C56E8->func_00209730(0);
            D_002852F8.getGame()->Unknown38->func_00195F20(0);
            if (D_002852F8.getGame()->Unknown38->isPlaybackInput()) {
                if (!D_002852F8.getGame()->Unknown38->isEndOfPlayback() &&
                    D_002852F8.getGame()->Unknown38->Unknown2C != D_002852F8.getGame()->Unknown38->Unknown24) {
                    func_001A9498();
                    command = 2;
                }
            } else {
                func_001A9498();
                command = 7;
            }
        }
    }
    if (held & 0x200000) {
        if (func_0015F828() == 8) {
            if (frameStep) {
                func_0015FD58(6, 1.0f);
            } else {
                func_0015FD58(2, 1.0f);
            }
        }
    } else if (held & 0x400000) {
        if (func_0015F828() == 8) {
            if (frameStep) {
                func_0015FD58(7, 1.0f);
            } else {
                func_0015FD58(3, 1.0f);
            }
        }
    } else if (held & 0x1000000) {
        if (func_0015F828() == 8) {
            if (frameStep) {
                func_0015FD58(8, 1.0f);
            } else {
                func_0015FD58(0, 1.0f);
            }
        }
    } else if (held & 0x800000) {
        if (func_0015F828() == 8) {
            if (frameStep) {
                func_0015FD58(9, 1.0f);
            } else {
                func_0015FD58(1, 1.0f);
            }
        }
    }
    if (!(held & 0x1E00200) || (pressed & 0x400) || (held & 0x400)) {
        if ((pressed & 0x1000) || (held & 0x1000)) {
            Unknown424 = 0x1000;
            if (repeat && repeat < 15) {
                Unknown420 = ++repeat;
            } else {
                repeat = 0;
            }
            if (!repeat) {
                if (D_002852F8.getGame()->Unknown38->isPlaybackInput()) {
                    if (D_002852F8.getGame()->Unknown38->Unknown2C) {
                        D_002C56E8->func_00209730(0);
                        if (pressed & 0x1000) {
                            func_001A9498();
                        }
                        command = 3;
                        Unknown420 = 1;
                    }
                } else {
                    func_001A9498();
                    command = 7;
                    Unknown424 = 0;
                }
            }
        } else if ((pressed & 0x2000) || (held & 0x2000)) {
            Unknown424 = 0x2000;
            if (repeat && repeat < 15) {
                Unknown420 = ++repeat;
            } else {
                repeat = 0;
            }
            if (!repeat) {
                if (D_002852F8.getGame()->Unknown38->isPlaybackInput()) {
                    if (D_002852F8.getGame()->Unknown38->Unknown2C != D_002852F8.getGame()->Unknown38->Unknown24) {
                        D_002C56E8->func_00209730(0);
                        if (pressed & 0x2000) {
                            func_001A9498();
                        }
                        command = 4;
                        Unknown420 = 1;
                    }
                } else {
                    func_001A9498();
                    command = 7;
                    Unknown424 = 0;
                }
            }
        } else if ((pressed & 0x400) || (held & 0x400)) {
            if (Unknown438 && !D_002852F8.getGame()->Unknown38->isEndOfPlayback()) {
                if (!repeat || repeat >= 15) {
                    if (pressed & 0x400) {
                        func_001A9498();
                    }
                    command = 5;
                }
                Unknown424 = 0x400;
                Unknown420 = ++repeat;
            }
        } else if (pressed & 0x20) {
            if (Unknown438) {
                D_002852F8.getGame()->Unknown38->func_00195F20(0);
                if (D_002852F8.getGame()->Unknown38->isPlaybackInput()) {
                    if (!D_002852F8.getGame()->Unknown38->Unknown2C) {
                        func_001A9498();
                        func_001E3C60(0xE1);
                    } else if (D_002852F8.getGame()->Unknown38->func_00195238(D_002852F8.getGame()->Unknown38->Unknown2C)) {
                        func_001A9498();
                        func_001E3C60(0xCA);
                    }
                } else {
                    func_001A9498();
                    command = 7;
                }
            }
        } else if (pressed & 0x10) {
            if (Unknown438) {
                D_002852F8.getGame()->Unknown38->func_00195F20(0);
                if (D_002852F8.getGame()->Unknown38->isPlaybackInput()) {
                    if (D_002852F8.getGame()->Unknown38->func_001968C0()) {
                        func_001A9498();
                        func_001E3C60(0xCB);
                    }
                } else {
                    func_001A9498();
                    command = 7;
                }
            }
        } else if (pressed & 0x40) {
            if (Unknown438) {
                D_002852F8.getGame()->Unknown38->func_00195F20(0);
                if (D_002852F8.getGame()->Unknown38->isPlaybackInput()) {
                    if (!D_002852F8.getGame()->Unknown38->isEndOfPlayback()) {
                        int result = D_002852F8.getGame()->Unknown38->func_00196500();
                        if (result == 1) {
                            func_001A9498();
                            Unknown430 = result;
                            Unknown3FC = D_002852F8.getGame()->Unknown38->Unknown2C;
                            command = 8;
                        } else if (!D_002852F8.getGame()->Unknown38->func_00196500()) {
                            func_001A9498();
                            func_001E3C60(0xCC);
                        }
                    }
                } else {
                    func_001A9498();
                    command = 7;
                }
            }
        } else if (pressed & 0x800) {
            if (D_002852F8.getGame()->Unknown38->isPlaybackInput()) {
                if (!D_002852F8.getGame()->Unknown38->isEndOfPlayback()) {
                    func_001A9498();
                    D_002852F8.getGame()->Unknown38->func_00195F20(0);
                    command = 6;
                }
            } else {
                func_001A9498();
                D_002852F8.getGame()->Unknown38->func_00195F20(0);
                command = 7;
            }
        } else if (pressed & 0x80) {
            // nothing
        } else if (pressed & 0x100) {
            func_001A9498();
            D_002C56E8->func_001FC4C0();
            func_0015F7F0(1);
            if (!Unknown438 && func_0015F828() == 8) {
                func_0015F7F0(1);
            }
            D_002852F8.getGame()->Unknown38->func_001951E0(D_002852F8.getGame()->Unknown38->Unknown2C);
        } else if (pressed & 0xC) {
            if (reinterpret_cast<tAIPlayersView*>(D_002852F8.getGame()->Unknown14)->Unknown8C >= 2) {
                func_001A9498();
                D_002852F8.getGame()->Unknown38->func_00195188();
                if (pressed & 4) {
                    func_0015FD58(4, 1.0f);
                } else {
                    func_0015FD58(5, 1.0f);
                }
                D_002852F8.getGame()->Unknown38->func_001951E0(D_002852F8.getGame()->Unknown38->Unknown2C);
            }
        } else if (pressed & 0x100000) {
            if (Unknown438) {
                if (D_002852F8.getGame()->Unknown38->isPlaybackInput()) {
                    reinterpret_cast<cUnknown18A0E0*>(Unknown3A8)->func_0018A0E0();
                    for (int i = 0; i < Unknown118.SlotCount; i++) {
                        slots()->func_0019A558(Unknown118.Slots[i]);
                    }
                    if (slots()->count() > 0) {
                        if (slots()->func_0019A4B8(D_002852F8.getGame()->Unknown38->Unknown2C)) {
                            func_001A9498();
                            slots()->func_0019A4B8(D_002852F8.getGame()->Unknown38->Unknown2C);
                            D_002852F8.getGame()->Unknown38->func_00195F20(slots());
                            command = 10;
                        }
                    } else {
                        D_002852F8.getGame()->Unknown38->func_00195F20(0);
                    }
                } else {
                    func_001A9498();
                    D_002852F8.getGame()->Unknown38->func_00195F20(0);
                    command = 7;
                }
            }
        } else if (pressed & 0x80000) {
            if (Unknown438) {
                if (D_002852F8.getGame()->Unknown38->isPlaybackInput()) {
                    reinterpret_cast<cUnknown18A0E0*>(Unknown3A8)->func_0018A0E0();
                    for (int i = 0; i < Unknown118.SlotCount; i++) {
                        slots()->func_0019A558(Unknown118.Slots[i]);
                    }
                    if (slots()->count() > 0) {
                        if (slots()->func_0019A468(D_002852F8.getGame()->Unknown38->Unknown2C)) {
                            func_001A9498();
                            D_002852F8.getGame()->Unknown38->func_00195F20(slots());
                            command = 9;
                        }
                    } else {
                        D_002852F8.getGame()->Unknown38->func_00195F20(0);
                    }
                } else {
                    func_001A9498();
                    D_002852F8.getGame()->Unknown38->func_00195F20(0);
                    command = 7;
                }
            }
        } else if (pressed & 0x20000) {
            if (Unknown438) {
                if (D_002852F8.getGame()->Unknown38->isPlaybackInput()) {
                    reinterpret_cast<cUnknown18A0E0*>(Unknown3A8)->func_0018A0E0();
                    for (int i = 0; i < Unknown118.SlotCount; i++) {
                        cUnknown193A78* slot = Unknown118.Slots[i];
                        int end = reinterpret_cast<tUnknownSlot*>(slot)->Frame->Tick + reinterpret_cast<tUnknownSlot*>(slot)->Length;
                        if (end >= static_cast<int>(D_002852F8.getGame()->Unknown38->Unknown2C)) {
                            slots()->func_0019A558(slot);
                        }
                    }
                    if (slots()->count() > 0) {
                        func_001A9498();
                        slots()->func_0019A580(0);
                        D_002852F8.getGame()->Unknown38->func_00195F20(slots());
                        command = 6;
                    }
                } else {
                    func_001A9498();
                    D_002852F8.getGame()->Unknown38->func_00195F20(0);
                    command = 7;
                }
            }
        } else if (pressed & 0x40000) {
            if (Unknown438 && slots()->count() > 0) {
                D_002852F8.getGame()->Unknown38->func_00195F20(0);
                if (!D_002852F8.getGame()->Unknown38->isPlaybackInput()) {
                    func_001A9498();
                    command = 7;
                }
            }
        } else if (pressed & 0x8000) {
            if (Unknown438) {
                if (D_002852F8.getGame()->Unknown38->isPlaybackInput()) {
                    if (D_002852F8.getGame()->Unknown38->func_00195200()) {
                        if (D_002852F8.getGame()->Unknown38->func_001951A8(D_002852F8.getGame()->Unknown38->Unknown2C)) {
                            func_001A9498();
                            func_001E3C60(0xCE);
                        }
                    } else {
                        func_001A9498();
                        func_001E3C60(0xCD);
                    }
                } else {
                    command = 7;
                }
            }
        }
    }
    if ((held & 0x1E00000) && Unknown438 && func_0015F828() == 8) {
        D_002852F8.getGame()->Unknown38->func_001951E0(D_002852F8.getGame()->Unknown38->Unknown2C);
    }
    if (command == 0) {
        if (D_002852F8.getGame()->Unknown38->isPlaybackInput()) {
            D_002C56E8->PauseAudio();
        }
    } else if (command == 6) {
        D_002C56E8->ResumeAudio();
    } else {
        D_002C56E8->PauseAudio();
    }
    if (command) {
        D_002852F8.getGame()->Unknown38->Unknown20 = command;
    }
    D_002852F8.getGame()->Unknown38->func_00196198(&Unknown118);
    int length = Unknown118.Unknown04;
    if (length > 0 && length < 1800) {
        Unknown3F0 = length;
        Unknown3F8 = 1;
    } else {
        Unknown3F0 = 1800;
        Unknown3F8 = Unknown3F0 / 10;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001B7180__21cReplayControlOverlayi);
#ifdef SKIP_ASM
// 95.7%: checked against the assembly; the order of the float stores and of their constants differs
void cReplayControlOverlay::func_001B7180(int arg)
{
    Unknown414 = 0;
    Unknown438 = D_0027A598.Unknown076C == 1;
    for (int i = 0; i < reinterpret_cast<tAIPlayersView*>(D_002852F8.getGame()->Unknown14)->NumPlayers; i++) {
        if (padOf(reinterpret_cast<tAIPlayersView*>(D_002852F8.getGame()->Unknown14)->Players[i]) == D_002C5128) {
            Unknown414 = i;
            break;
        }
    }
    setViewIfLive(D_002852F8.getGame()->Unknown38, Unknown414);
    Unknown414 = D_002852F8.getGame()->Unknown38->Unknown1C;
    D_002852F8.getGame()->Unknown38->func_00196198(&Unknown118);
    D_002852F8.getGame()->Unknown38->Unknown20 = 1;
    if (Unknown438) {
        UnknownF4 = 360.0f;
        UnknownF8 = 80.0f;
        Unknown41C = 2;
        Target = 1;
    } else {
        Unknown41C = 1;
        UnknownF4 = 360.0f;
        UnknownF8 = 360.0f;
        Target = 0;
    }
    Unknown0FC = 0.0f;
    Unknown42C = 0;
    Unknown428 = 0;
    Unknown3FC = 0;
    Unknown404 = 0;
    Unknown100 = 640.0f;
    Unknown104 = 640.0f;
    Unknown10C = 320.0f;
    func_001E2570();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E2570__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001E2570()
{
    if (Target == 2) {
        UnknownF0 = UnknownF8;
    } else if (Target == 1) {
        UnknownF0 = UnknownF4;
    } else {
        UnknownF0 = 480.0f;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E25B0__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001E25B0()
{
    float current = UnknownF0;
    Moving = 0;
    float target;
    if (Target == 2) {
        target = UnknownF8;
    } else if (Target == 1) {
        target = UnknownF4;
    } else {
        target = 480.0f;
    }
    if (current != target) {
        current = target;
    }
    if (UnknownF0 != current) {
        if (UnknownF0 < current) {
            UnknownF0 += 6.0f;
            if (current < UnknownF0) {
                UnknownF0 = current;
            }
        } else {
            UnknownF0 -= 6.0f;
            if (UnknownF0 < current) {
                UnknownF0 = current;
            }
        }
        Moving = 1;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001B7178__21cReplayControlOverlayi);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001B7178(int arg)
{
    if (!D_002852F8.getGame()->Unknown38->Loaded) {
        func_0015F700(0, arg);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001B7198__21cReplayControlOverlay);
#ifdef SKIP_ASM
// 99.7%: an alignment nop.
// Draws the panel: its backdrop, the recording's indicator, the buttons' pictures and then the panel's contents.
void cReplayControlOverlay::func_001B7198()
{
    if (Unknown428) {
        return;
    }
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ECF8(1);
    D_00295E90.func_0011ED38(0);
    tARGB shadow(0.35f, 1.0f, 1.0f, 1.0f);
    tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB red(1.0f, 1.0f, 0.0f, 0.0f);
    tARGB green(1.0f, 0.0f, 1.0f, 0.0f);
    tARGB yellow(1.0f, 1.0f, 0.8784314f, 0.13725491f);
    if (Unknown42C) {
        shadow = tARGB(0.25f, 0.4f, 0.4f, 0.4f);
        white = tARGB(0.5f, 0.4f, 0.4f, 0.4f);
        red = tARGB(1.0f, 0.4f, 0.0f, 0.0f);
        green = tARGB(1.0f, 0.0f, 0.4f, 0.0f);
        yellow = tARGB(1.0f, 0.4f, 0.4f, 0.0f);
    }
    if (Moving || Target) {
        D_00295E90.func_0011ED18(0xA);
        if (Unknown42C) {
            D_00295E90.func_0011ECD8(-1, 1);
            D_0028AD30.setColour(0.8f, 0.1f, 0.1f, 0.1f);
            D_0028AD30.func_0019F6D8(0.0f, 0.0f, 640.0f, 480.0f);
        } else {
            D_00295E90.func_0011ECD8(-1, 1);
            D_0028AD30.setColour(0.7f, 0.1f, 0.1f, 0.1f);
            D_0028AD30.func_0019F6D8(Unknown0FC, UnknownF0, Unknown104, 480.0f - UnknownF0);
        }
        D_00295E90.func_0011ED18(0xB);
        D_0028AD30.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        func_001A90B8(this, 0x4E, 0, Unknown0FC, UnknownF0, Unknown104, 480.0f - UnknownF0);
        D_00295E90.func_0011ED18(0xC);
        D_00295E90.func_0011ECD8(-1, 1);
        D_0028AD30.setColour(1.0f, 0.0f, 0.0f, 0.0f);
        D_0028AD30.func_0019F6D8(Unknown0FC, UnknownF0 - 12.0f, Unknown104, 24.0f);
    }
    D_00295E90.func_0011ED18(0xD);
    if (Unknown430) {
        D_0028AD30.setColour(1.0f, 0.0f, 0.0f, 0.0f);
        func_001A90B8(this, 0x52, 0x20, Unknown0FC + Unknown104 - 100.0f, UnknownF0 - 32.0f, 0.5f, 0.5f);
        if (Unknown400 < 30) {
            D_0028AD30.func_00176E38(red);
            func_001A90B8(this, 0x6C, 0x20, Unknown0FC + Unknown104 - 99.0f, UnknownF0 - 32.0f, 0.67f, 0.67f);
        }
    }
    if (!Moving && !(Target == Unknown41C && Unknown438)) {
        D_0028AD30.func_00176E38(white);
        func_001A90B8(this, 0x74, 0x20, Unknown0FC + 45.0f, UnknownF0 - 43.0f, 1.0f, 1.0f);
        D_00295E90.func_0011ED18(0xE);
        D_0028AD30.func_00176E38(shadow);
        func_001A90B8(this, 0x60, 0x20, Unknown0FC + 46.0f, UnknownF0 - 43.0f, 1.0f, 1.0f);
        D_00295E90.func_0011ED18(0xF);
        if (Target == Unknown41C) {
            D_0028AD30.func_00176E38(yellow);
            func_001A90B8(this, 0x71, 0x20, Unknown0FC + 45.0f, UnknownF0 - 18.0f, 1.0f, 1.0f);
            D_0028AD30.func_00176E38(white);
            func_001A90B8(this, 0x7B, 0x20, Unknown0FC + 46.0f, UnknownF0 - 33.0f, 1.0f, 1.0f);
        } else {
            D_0028AD30.func_00176E38(yellow);
            func_001A90B8(this, 0x70, 0x20, Unknown0FC + 45.0f, UnknownF0 - 68.0f, 1.0f, 1.0f);
            D_0028AD30.func_00176E38(white);
            func_001A90B8(this, 0x7A, 0x20, Unknown0FC + 45.0f, UnknownF0 - 52.0f, 1.0f, 1.0f);
        }
    }
    D_00295E90.func_0011ED18(0xD);
    if (Unknown438) {
        func_001E3C80();
        func_001E3360();
        func_001E2D58();
        func_001E4B18();
    } else {
        func_001E2D58();
        func_001E4508();
    }
    D_00295E90.func_0011ED38(1);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E2D58__21cReplayControlOverlay);
#ifdef SKIP_ASM
// 92.4%: checked against the assembly; registers, and the settings' rider name is addressed in one step
// The panel's texts: the title, the camera's and the rider's names, the message and the prompts.
void cReplayControlOverlay::func_001E2D58()
{
    float alpha = 1.0f;
    if (Unknown42C) {
        alpha = 0.5f;
    }
    D_00295E90.func_0011ED48(3);
    tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB yellow(1.0f, 1.0f, 0.8784314f, 0.13725491f);
    if (Unknown42C) {
        white = tARGB(0.5f, 0.4f, 0.4f, 0.4f);
        yellow = tARGB(0.5f, 0.4f, 0.4f, 0.0f);
    }
    D_0028AD30.func_00176E38(white);
    Unknown0EC->func_001A1578(1.2f, 20.0f, 20.0f, Unknown368);
    if (Moving || Target) {
        int text;
        switch (func_0015F828()) {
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
        D_0028AD30.func_00176E38(white);
        float x = Unknown0FC + 20.0f;
        float y = UnknownF0 - 10.0f;
        if (text == -1) {
            Unknown0EC->textExtent(D_002C5388, 0, 1.0f);
            Unknown0EC->text(x, y, D_002C5388);
        } else {
            Unknown0EC->textExtent(appText(text), 0, 1.0f);
            Unknown0EC->text(x, y, appText(text));
        }
        float a;
        float b;
        float c;
        float d;
        int rider = 0;
        func_0015FAE0(&a, &b, &c, &d, &rider);
        ASSERT(rider >= 0 && rider < reinterpret_cast<tAIPlayersView*>(D_002852F8.getGame()->Unknown14)->Unknown8C);
        const char* name = reinterpret_cast<const char*>(&D_0027A598) + rider * 0x68 + 0x1280;
        float right = Unknown100 - 36.0f;
        Unknown0EC->text(right - Unknown0EC->textExtent(name, 0, 1.0f), y, name);
    }
    if (Unknown430) {
        D_0028AD30.setColour(1.0f, 1.0f, 0.0f, 0.0f);
        D_002852F8.getGame()->TitleFont->func_001A1260(Unknown0FC + Unknown104 - 80.0f, UnknownF0 - 38.0f, D_002C5390);
    }
    if (Unknown408 > 0.0f) {
        D_0028AD30.setColour(Unknown408, 1.0f, 0.0f, 0.0f);
        float width = Unknown0EC->textExtent(appText(Unknown410), 0, 1.0f);
        float x = Unknown0FC + (Unknown100 - Unknown0FC) * 0.5f - width * 0.5f;
        float y = UnknownF0 - 42.0f;
        Unknown0EC->text(x, y, appText(Unknown410));
    }
    if (!Moving) {
        D_0028AD30.func_00176E38(white);
        if (Target == Unknown41C) {
            if (!Unknown438) {
                float x = Unknown0FC + 70.0f;
                float y = UnknownF0 - 39.0f;
                Unknown0EC->func_001A1368(x, y, appText(0xD5));
            }
        } else {
            float x = Unknown0FC + 70.0f;
            float y = UnknownF0 - 39.0f;
            Unknown0EC->func_001A1368(x, y, appText(0xD4));
        }
    }
    if (D_002852F8.getGame()->Unknown38->isEndOfPlayback()) {
        cFont* font = D_002852F8.getGame()->MenuFont;
        float width = font->textExtent(appText(0xE0), 0, 1.0f);
        D_0028AD30.setColour(alpha, 1.0f, 1.0f, 1.0f);
        float x = 320.0f - width * 0.5f;
        float y = UnknownF0 - 60.0f;
        font = D_002852F8.getGame()->MenuFont;
        font->func_001A1368(x, y, appText(0xE0));
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E3360__21cReplayControlOverlay);
#ifdef SKIP_ASM
// 93.5%: checked against the assembly; registers and order around the colours' first stores and the marked part
// The panel's close view of the recording: the kept slots, the marked part, the camera cuts, the frames and where the
// replay is.
void cReplayControlOverlay::func_001E3360()
{
    if (!Moving && !Target) {
        return;
    }
    func_001E4340();
    tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
    int now = D_002852F8.getGame()->Unknown38->Unknown2C;
    tARGB red(0.7f, 1.0f, 0.0f, 0.0f);
    tARGB yellow(0.7f, 1.0f, 1.0f, 0.0f);
    tARGB green(0.5f, 0.0f, 1.0f, 0.0f);
    tARGB grey(1.0f, 0.2f, 0.2f, 0.2f);
    tARGB marked(0.5f, 1.0f, 0.0f, 0.0f);
    if (Unknown42C) {
        white = tARGB(1.0f, 0.4f, 0.4f, 0.4f);
        red = tARGB(0.7f, 0.4f, 0.0f, 0.0f);
        yellow = tARGB(0.7f, 0.4f, 0.4f, 0.0f);
        green = tARGB(0.1f, 0.0f, 0.4f, 0.0f);
        marked = tARGB(0.5f, 0.4f, 0.0f, 0.0f);
    }
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ECF8(1);
    if (Unknown3F4 + Unknown3F0 < now) {
        Unknown404 = 1 - Unknown3F8;
        Unknown3F4 = now - (Unknown3F0 - Unknown3F8);
    } else if (now < Unknown3F4) {
        Unknown3F4 = now - Unknown3F8;
        Unknown404 = Unknown3F8 - 1;
    }
    int last = Unknown118.Unknown04 - Unknown3F0;
    if (last < Unknown3F4) {
        Unknown3F4 = last;
        Unknown404 = 0;
    }
    if (Unknown3F4 < 0) {
        Unknown3F4 = 0;
        Unknown404 = 0;
    }
    int first = Unknown3F4 + Unknown404;
    int i;
    bool atSlot = false;
    float height = func_001A8DF8(this, 0x54)->Unknown0C * 0.85f;
    float y = UnknownF0 * (448.0f / 480.0f) + 68.92308f;
    float half = height * 0.5f - 1.0f;
    float left = Unknown10C * 0.8f + 15.0f - 179.2f;
    D_0028AD30.func_00176E38(white);
    func_001A9CA0(1, Unknown10C * 0.8f - 179.2f, y - height * 0.5f, 358.4f, height);
    D_00295E90.func_0011ECD8(-1, 1);
    D_0028AD30.func_00176E38(green);
    for (i = 0; i < Unknown118.SlotCount; i++) {
        int start = reinterpret_cast<tUnknownSlot*>(Unknown118.Slots[i])->Frame->Tick;
        int end = start + reinterpret_cast<tUnknownSlot*>(Unknown118.Slots[i])->Length;
        int to = first + Unknown3F0;
        if (first < end && start < to) {
            int from = first < start ? start : first;
            if (end < to) {
                to = end;
            }
            func_001A9CA0(1, left + static_cast<float>(from - first) / Unknown3F0 * 328.4f, y - height * 0.5f,
                          static_cast<float>(to - from) / Unknown3F0 * 328.4f, height);
        }
        if (reinterpret_cast<tUnknownSlot*>(Unknown118.Slots[i])->Frame->Tick == now) {
            atSlot = true;
        }
    }
    if (Unknown438 && Unknown430) {
        D_0028AD30.func_00176E38(marked);
        int to = first + Unknown3F0;
        int from = first < Unknown3FC ? Unknown3FC : first;
        int tick = D_002852F8.getGame()->Unknown38->Unknown2C;
        if (tick < to) {
            to = tick;
        }
        func_001A9CA0(1, left + static_cast<float>(from - first) / Unknown3F0 * 328.4f, y - height * 0.5f,
                      static_cast<float>(to - from) / Unknown3F0 * 328.4f, height);
    }
    if (Unknown438) {
        D_00295E90.func_0011ECD8(-1, 1);
        for (i = 0; i < Unknown118.Unknown74->count(); i++) {
            int tick = Unknown118.Unknown74->func_0019A310(i);
            if (first + Unknown3F0 < tick) {
                break;
            }
            if (tick >= first) {
                if (D_002852F8.getGame()->Unknown38->isPlaybackInput() &&
                    tick == static_cast<int>(D_002852F8.getGame()->Unknown38->Unknown2C)) {
                    D_0028AD30.func_00176E38(yellow);
                } else {
                    D_0028AD30.setColour(0.8f, 1.0f, 0.0f, 0.0f);
                }
                float x = static_cast<int>(left + static_cast<float>(tick - first) / Unknown3F0 * 328.4f);
                D_0028AD30.func_0019FE18(x, y - (half + 6.0f), x, y - half);
                D_0028AD30.func_0019FE18(x + 1.0f, y - (half + 6.0f), x + 1.0f, y - half);
                D_0028AD30.func_0019F6D8(x - 1.0f, y - (half + 6.0f + 4.0f), 4.0f, 4.0f);
            }
        }
    }
    D_0028AD30.func_00176E38(grey);
    for (i = 0; i < Unknown118.FrameCount; i++) {
        int tick = Unknown118.FrameTicks[i];
        if (first + Unknown3F0 < tick) {
            break;
        }
        if (tick >= first) {
            float x = left + static_cast<float>(tick - first) / Unknown3F0 * 328.4f;
            D_0028AD30.func_0019FE18(x, y - half, x, y + half);
            D_0028AD30.func_0019FE18(x + 1.0f, y - half, x + 1.0f, y + half);
        }
    }
    D_0028AD30.func_00176E38(white);
    func_001A9CA0(2, Unknown10C * 0.8f - 179.2f, y - height * 0.5f, 358.4f, height);
    if (now >= first && !(first + Unknown3F0 < now)) {
        float x = left + (static_cast<float>(now) - static_cast<float>(first)) / Unknown3F0 * 328.4f;
        if (atSlot) {
            D_0028AD30.func_00176E38(yellow);
        } else {
            D_0028AD30.func_00176E38(red);
        }
        x -= 2.0f;
        y -= half + 2.0f;
        func_001A90B8(this, 0x54, 0, x - 1.0f, y - 4.0f, 7.0f, 1.2f);
    }
    func_001E44F8();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E3C60__21cReplayControlOverlayi);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001E3C60(int value)
{
    Unknown408 = 1.0f;
    Unknown410 = value;
    Unknown40C = 60;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E3C80__21cReplayControlOverlay);
#ifdef SKIP_ASM
// 94.1%: checked against the assembly; registers and the order of the first stores
// The panel's view of the whole recording: the camera cuts, the kept slots, the marked part and where the replay is.
void cReplayControlOverlay::func_001E3C80()
{
    if (!Moving && !Target) {
        return;
    }
    func_001E4340();
    tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB yellow(0.7f, 1.0f, 1.0f, 0.0f);
    tARGB red(0.8f, 1.0f, 0.0f, 0.0f);
    tARGB marked(0.5f, 1.0f, 0.0f, 0.0f);
    tARGB green(0.5f, 0.0f, 1.0f, 0.0f);
    if (Unknown42C) {
        white = tARGB(1.0f, 0.4f, 0.4f, 0.4f);
        red = tARGB(1.0f, 0.4f, 0.0f, 0.0f);
        green = tARGB(0.1f, 0.0f, 0.4f, 0.0f);
        marked = tARGB(0.5f, 0.4f, 0.0f, 0.0f);
    }
    float now = static_cast<int>(D_002852F8.getGame()->Unknown38->Unknown2C);
    float total = Unknown118.Unknown04;
    float left = Unknown10C * 0.8f - 204.8f;
    float y = UnknownF0 * (448.0f / 480.0f) + 26.046511f;
    float progress = now / total;
    D_00295E90.func_0011ED48(3);
    D_0028AD30.func_00176E38(white);
    func_001A9CA0(1, left, y, 409.6f, 9.0f);
    D_00295E90.func_0011ECD8(-1, 1);
    if (Unknown438) {
        for (int i = 1; i < Unknown118.Unknown74->count(); i++) {
            int tick = Unknown118.Unknown74->func_0019A310(i);
            if (D_002852F8.getGame()->Unknown38->isPlaybackInput() &&
                tick == static_cast<int>(D_002852F8.getGame()->Unknown38->Unknown2C)) {
                D_0028AD30.func_00176E38(yellow);
            } else {
                D_0028AD30.setColour(0.8f, 1.0f, 0.0f, 0.0f);
            }
            float x = left + tick / total * 409.6f;
            D_0028AD30.func_0019FE18(x, y - 6.0f, x, y);
            x += 1.0f;
            D_0028AD30.func_0019FE18(x, y - 6.0f, x, y);
        }
    }
    D_0028AD30.func_00176E38(green);
    bool atSlot = false;
    for (int i = 0; i < Unknown118.SlotCount; i++) {
        float start = static_cast<unsigned int>(reinterpret_cast<tUnknownSlot*>(Unknown118.Slots[i])->Frame->Tick);
        float length = static_cast<unsigned int>(reinterpret_cast<tUnknownSlot*>(Unknown118.Slots[i])->Length);
        float offset = start / total * 409.6f;
        if (Unknown118.Unknown04 < start + length) {
            length = Unknown118.Unknown04 - start;
        }
        func_001A9CA0(1, left + offset, y, length / total * 409.6f, 9.0f);
        if (static_cast<int>(reinterpret_cast<tUnknownSlot*>(Unknown118.Slots[i])->Frame->Tick) == now) {
            atSlot = true;
        }
    }
    if (Unknown438 && Unknown430) {
        D_0028AD30.func_00176E38(marked);
        func_001A9CA0(1, left + Unknown3FC / total * 409.6f, y,
                      static_cast<int>(D_002852F8.getGame()->Unknown38->Unknown2C - Unknown3FC) / total * 409.6f, 9.0f);
    }
    D_0028AD30.func_00176E38(white);
    func_001A9CA0(2, left, y, 409.6f, 9.0f);
    if (atSlot) {
        D_0028AD30.func_00176E38(yellow);
    } else {
        D_0028AD30.func_00176E38(red);
    }
    func_001A90B8(this, 0x54, 0, left + progress * 409.6f - 2.0f, y - 4.0f, 5.0f, 0.6f);
    func_001E44F8();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E4340);
#ifdef SKIP_ASM
// 98.7%: one instruction longer
// Descriptive name: a flat 512 by 448 view pushed over the current one, its matrix the identity (checked against the
// assembly).
extern "C" void func_001E4340()
{
    ASSERT(D_00295E90.View < 3);
    cUnknown295E90::tView* view = &D_00295E90.Views[D_00295E90.View];
    view[1] = view[0];
    D_00295E90.View++;
    D_00295E90.setOrtho(0.0f, 0.0f, 512.0f, 448.0f, 0.0f, 1000.0f);
    D_00295E90.Unknown3D4->identity();
    D_002913B0.Unknown12E0 = *D_00295E90.Unknown3D4;
    D_002913B0.Unknown13C0 = 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E44F8__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001E44F8()
{
    func_00131848(&D_00295E90);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E4508__21cReplayControlOverlay);
#ifdef SKIP_ASM
// 96.7%: checked against the assembly; registers and the order of the first stores
// The short list of the buttons, without the replay's controls.
void cReplayControlOverlay::func_001E4508()
{
    tARGB shadow(0.35f, 1.0f, 1.0f, 1.0f);
    tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB textColour(1.0f, 1.0f, 1.0f, 1.0f);
    if (Unknown42C) {
        shadow = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
        white = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
        textColour = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
    }
    float textX0 = 20.0f;
    float pictureX0 = 130.0f;
    float pictureX1 = 345.0f;
    float textX2 = 420.0f;
    float pictureX2 = 575.0f;
    D_00295E90.func_0011ED18(0xD);
    D_00295E90.func_0011ED48(3);
    D_0028AD30.func_00176E38(white);
    float shift = Unknown0EC->MaxCharHeight * 0.5f;
    if (D_002852F8.Unknown58 == 1) {
        shift -= 1.0f;
        pictureX0 = 150.0f;
        textX2 = 450.0f;
        pictureX1 = 375.0f;
        pictureX2 = 570.0f;
    }
    float y0 = UnknownF0 + 40.0f;
    float y1 = UnknownF0 + 88.0f;
    func_001A90B8(this, 0x5A, 0x20, pictureX0, y0, 1.0f, 1.0f);
    func_001A90B8(this, 0x58, 0x20, pictureX0, y0, 1.0f, 1.0f);
    func_001A90B8(this, 0x72, 0x20, pictureX0, y1, 1.0f, 1.0f);
    func_001A90B8(this, 0x5E, 0x20, pictureX0, y1, 1.0f, 1.0f);
    func_001A90B8(this, 0x73, 0x20, pictureX1, y0 - 1.0f, 1.0f, 1.0f);
    func_001A90B8(this, 0x5D, 0x20, pictureX1, y0 - 1.0f, 1.0f, 1.0f);
    func_001A90B8(this, 0x76, 0x20, pictureX2, y0, 1.0f, 1.0f);
    func_001A90B8(this, 0x64, 0x20, pictureX2, y0 + 1.0f, 1.0f, 1.0f);
    y0 -= shift;
    func_001A90B8(this, 0x76, 0x20, pictureX2, y1, 1.0f, 1.0f);
    func_001A90B8(this, 0x62, 0x20, pictureX2, y1 + 1.0f, 1.0f, 1.0f);
    func_001A90B8(this, 0x6F, 0, pictureX1 + 22.0f, y1 - 6.0f, 1.0f, 1.0f);
    func_001A90B8(this, 0x6E, 8, pictureX1 - 22.0f, y1 - 6.0f, 1.0f, 1.0f);
    func_001A90B8(this, 0x74, 0x20, pictureX1, y1, 1.0f, 1.0f);
    D_0028AD30.func_00176E38(shadow);
    D_00295E90.func_0011ED18(0xE);
    func_001A90B8(this, 0x60, 0x20, pictureX1 + 1.0f, y1, 1.0f, 1.0f);
    D_0028AD30.func_00176E38(white);
    D_00295E90.func_0011ED18(0xF);
    func_001A90B8(this, 0x78, 0x20, pictureX1 - 10.0f, y1, 1.0f, 1.0f);
    func_001A90B8(this, 0x79, 0x20, pictureX1 + 10.0f, y1, 1.0f, 1.0f);
    y1 -= shift;
    D_00295E90.func_0011ED18(0xD);
    Unknown0EC->func_001A1368(textX0, y0, appText(0xC7));
    Unknown0EC->func_001A1368(textX0, y1, appText(0xC0));
    Unknown0EC->func_001A1368(190.0f, y0, appText(0xBF));
    Unknown0EC->func_001A1368(190.0f, y1, appText(0xC3));
    Unknown0EC->func_001A1368(textX2, y0, appText(0xBE));
    Unknown0EC->func_001A1368(textX2, y1, appText(0xBD));
    const char* start = D_002C5398;
    const char* select = D_002C53A0;
    Unknown0EC->func_001A1470(0.8f, pictureX0 - Unknown0EC->textExtent(start, 0, 0.8f) * 0.5f, y1 + 20.0f, start);
    Unknown0EC->func_001A1470(0.8f, pictureX1 - Unknown0EC->textExtent(select, 0, 0.8f) * 0.5f, y0 + 20.0f, select);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E4B18__21cReplayControlOverlay);
#ifdef SKIP_ASM
// 95.5%: checked against the assembly; registers in the three loops
// The full list of the buttons: their pictures, their names, and the lines from the names to the buttons.
void cReplayControlOverlay::func_001E4B18()
{
    if (!Moving && Target != Unknown41C) {
        return;
    }
    tARGB lineColour(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB textColour(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB pictureColour(1.0f, 1.0f, 1.0f, 1.0f);
    if (Unknown42C) {
        lineColour = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
        textColour = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
        pictureColour = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
    }
    D_00295E90.func_0011ED18(0xD);
    D_00295E90.func_0011ED48(3);
    float centre = 320.0f;
    D_0028AD30.func_00176E38(pictureColour);
    float top = UnknownF0 + 96.0f;
    int i;
    for (i = 0; i < 13; i++) {
        D_00295E90.func_0011ED18(0xD);
        func_001A90B8(this, D_002967E0[i].Picture2, 0x20, centre + D_002967E0[i].X + D_002967E0[i].OffsetX,
                      top + D_002967E0[i].Y + D_002967E0[i].OffsetY, 1.0f, 1.0f);
        D_00295E90.func_0011ED18(0xE);
        func_001A90B8(this, D_002967E0[i].Picture, 0x20, centre + D_002967E0[i].X, top + D_002967E0[i].Y, 1.0f, 1.0f);
    }
    D_00295E90.func_0011ED18(0xD);
    D_00295E90.func_0011ED48(3);
    for (i = 0; i < 18; i++) {
        float offset = Unknown0EC->textExtent(appText(D_00296950[i].Text), 0, 1.0f);
        if (D_00296950[i].Align == 0) {
            offset *= 0.5f;
        } else if (D_00296950[i].Align == 1) {
            offset = 0.0f;
        }
        D_0028AD30.func_00176E38(textColour);
        float x = centre + D_00296950[i].X - offset;
        float y = top + D_00296950[i].Y;
        Unknown0EC->func_001A1368(x, y, appText(D_00296950[i].Text));
    }
    D_00295E90.func_0011ED48(3);
    D_0028AD30.func_00176E38(lineColour);
    for (i = 0; i < 18; i++) {
        if (D_00296950[i].Length > 0.0f) {
            float x;
            float y;
            float end;
            if (D_00296950[i].Align == 0) {
                x = centre + D_00296950[i].X;
                y = top + D_00296950[i].Y + Unknown0EC->MaxCharHeight - 6.0f;
                end = x + D_00296950[i].Length;
                func_001A90B8(this, 0x69, 0x10, x, y, D_00296950[i].Length, 1.0f);
            } else if (D_00296950[i].Align == 1) {
                x = centre + D_00296950[i].X - 2.0f;
                y = top + D_00296950[i].Y + Unknown0EC->MaxCharHeight * 0.3f;
                end = x - D_00296950[i].Length;
                func_001A90B8(this, 0x69, 8, x, y, D_00296950[i].Length, 1.0f);
                if (D_00296950[i].Picture != -1) {
                    float width = Unknown0EC->textExtent(appText(D_00296950[i].Text), 0, 1.0f);
                    tUnknownPicture* picture = func_001A8DF8(this, D_00296950[i].Picture);
                    float pictureX;
                    float pictureY;
                    if (D_00296950[i].Unknown1C == 0) {
                        pictureX = centre + D_00296950[i].X + (width + 3.0f);
                        pictureY = top + D_00296950[i].Y + 2.0f;
                    } else {
                        pictureX = centre + D_00296950[i].X + (width + 3.0f);
                        pictureY = top + D_00296950[i].Y + Unknown0EC->MaxCharHeight * 0.5f - picture->Unknown0C * 0.5f;
                    }
                    func_001A90B8(this, D_00296950[i].Picture, D_00296950[i].Unknown1C, pictureX, pictureY, 0.4f, 0.4f);
                }
            } else {
                x = centre + D_00296950[i].X + 4.0f;
                y = top + D_00296950[i].Y + Unknown0EC->MaxCharHeight * 0.3f;
                end = x + D_00296950[i].Length;
                func_001A90B8(this, 0x69, 0, x, y, D_00296950[i].Length, 1.0f);
                if (D_00296950[i].Picture != -1) {
                    float width = Unknown0EC->textExtent(appText(D_00296950[i].Text), 0, 1.0f);
                    tUnknownPicture* picture = func_001A8DF8(this, D_00296950[i].Picture);
                    float pictureX;
                    float pictureY;
                    if (D_00296950[i].Unknown1C == 0) {
                        pictureX = centre + D_00296950[i].X - (width + picture->Unknown08 * 0.4f + 3.0f);
                        pictureY = top + D_00296950[i].Y + 4.0f;
                    } else {
                        pictureX = centre + D_00296950[i].X - (width + picture->Unknown0C * 0.4f + 3.0f);
                        pictureY = top + D_00296950[i].Y + Unknown0EC->MaxCharHeight * 0.5f - picture->Unknown0C * 0.5f;
                    }
                    func_001A90B8(this, D_00296950[i].Picture, D_00296950[i].Unknown1C, pictureX, pictureY, 0.4f, 0.4f);
                }
            }
            if (D_00296950[i].Drop != 0.0f) {
                float drop = __builtin_fabsf(D_00296950[i].Drop);
                if (D_00296950[i].Drop < 0.0f) {
                    y += D_00296950[i].Drop;
                    if (D_00296950[i].Align == 2) {
                        func_001A90B8(this, 0x69, 0x11, end - 3.0f, y, drop, 1.0f);
                    } else {
                        func_001A90B8(this, 0x69, 0x10, end, y, drop, 1.0f);
                    }
                } else {
                    func_001A90B8(this, 0x69, 0x10, end, y, drop, 1.0f);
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
    Unknown188 = -1;
    Unknown190 = -1;
    Port = 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001B7188__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001B7188()
{
    switch (State) {
    case 0:
        func_001D98F0();
        if (isUnknown44()) {
            func_001E5608(2);
        }
        break;
    case 1:
        break;
    case 2:
        func_001E5AD8();
        break;
    case 3:
        break;
    case 4:
        func_001E5CB8();
        break;
    case 5:
        break;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001B7180__14cReplayOverlayi);
#ifdef SKIP_ASM
// 96.2%: checked against the assembly; the two constants and the draw state's address use other registers
void cReplayOverlay::func_001B7180(int arg)
{
    Unknown190 = 0;
    for (int i = 0; i < reinterpret_cast<tAIPlayersView*>(D_002852F8.getGame()->Unknown14)->NumPlayers; i++) {
        if (padOf(reinterpret_cast<tAIPlayersView*>(D_002852F8.getGame()->Unknown14)->Players[i]) == D_002C5128) {
            Unknown190 = i;
            break;
        }
    }
    setViewIfLive(D_002852F8.getGame()->Unknown38, Unknown190);
    Unknown190 = D_002852F8.getGame()->Unknown38->Unknown1C;
    D_002852F8.getGame()->Unknown38->func_00198A88();
    func_001D9840();
    Unknown188 = -1;
    reinterpret_cast<int*>(Unknown16C)[0x24 / 4] = 0x110000;
    Unknown28 = 0x12FB88;
    func_001D87A8(0);
    Port = reinterpret_cast<int>(
        reinterpret_cast<cBxCamera**>(D_002852F8.getGame())[0xA0 / 4]->func_0015BD28());
    D_002913B0.Unknown298 = 2;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001B7178__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::func_001B7178(int arg)
{
    ASSERT(Port);
    func_001D98B8();
    if (!reinterpret_cast<int*>(D_002852F8.getGame()->Unknown38)[0x48 / 4]) {
        D_002852F8.getGame()->func_001036F0();
    }
    func_0015BBE0(reinterpret_cast<cBxCamera**>(D_002852F8.getGame())[0xA0 / 4], reinterpret_cast<cBoarder*>(Port));
    D_00291648[0] = 1;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E5608__14cReplayOverlayi);
#ifdef SKIP_ASM
void func_0015C970();
extern cMenuSys D_0028ABE0;
// Descriptive name: the camera the view at index follows (cGame's Views[index] at 0xA0).
static inline cBxCamera* replayViewCamera(cGame* game, int index)
{
    return *reinterpret_cast<cBxCamera**>(reinterpret_cast<char*>(game) + index * 0x80 + 0xA0);
}
// 87.2%: checked against the assembly; registers, and how the case tails are shared
// Goes to another state: leaving the replay's screens, playing it again, or asking whether to quit (checked against
// the assembly).
void cReplayOverlay::func_001E5608(int state)
{
    cBackdropOverlay& backdrop = *this;
    switch (state) {
    case 3:
        backdrop.SetUnknown04(false, false);
        static_cast<cReplayControlOverlay*>(D_002852F8.getGame()->Unknown30->func_001A3748())->Unknown42C = 0;
        static_cast<cReplayControlOverlay*>(D_002852F8.getGame()->Unknown30->func_001A3748())->Unknown428 = 0;
        D_002C56E8->ResumeAudio();
        state = 1;
        break;
    case 1:
        cMCOverlayManager::Unknown04 = 1;
        backdrop.SetUnknown04(false, false);
        func_0015F700(1, 0);
        func_0015DAC8(reinterpret_cast<cBxCamera**>(D_002852F8.getGame())[0xA0 / 4]);
        if (D_002852F8.getGame()->Unknown38->Loaded) {
            if (!D_0027A598.Unknown076C) {
                D_002852F8.getGame()->Unknown38->func_001951E0(0);
            }
            D_002852F8.getGame()->Unknown38->func_00195188();
        } else {
            D_002852F8.getGame()->Unknown38->func_00195F68((int)D_0028ABE0.func_0018EA20(), 0);
        }
        func_0015BBE0(reinterpret_cast<cBxCamera**>(D_002852F8.getGame())[0xA0 / 4],
                      replayViewCamera(D_002852F8.getGame(), Unknown190)->func_0015BD28());
        if (!D_002852F8.getGame()->Unknown38->EndReplay) {
            D_002852F8.getGame()->func_00103700();
        }
        D_002852F8.getGame()->Unknown30->func_001A32B0(5, -1);
        D_002C56E8->STREAM_Purge(2);
        D_002C56E8->STREAM_Purge(0);
        D_002C56E8->BANKMONITOR_DestroyAll();
        D_002C56E8->func_001FCDF0();
        goto pause; // retail has the one call for this case and the next
    case 0:
        backdrop.SetUnknown04(false, true);
        static_cast<cReplayControlOverlay*>(D_002852F8.getGame()->Unknown30->func_001A3748())->Unknown428 = 1;
        func_001DC3C8();
        break;
    case 2:
        backdrop.SetUnknown04(false, true);
        static_cast<cReplayControlOverlay*>(D_002852F8.getGame()->Unknown30->func_001A3748())->Unknown428 = 0;
        Unknown184 = 1;
        static_cast<cReplayControlOverlay*>(D_002852F8.getGame()->Unknown30->func_001A3748())->Unknown42C = 1;
    pause:
        D_002C56E8->PauseAudio();
        break;
    case 5:
        backdrop.SetUnknown04(false, true);
        if (!D_002852F8.getGame()->Unknown38->Loaded) {
            D_002852F8.getGame()->Unknown38->func_00195FF0();
        }
        D_002852F8.getGame()->Unknown30->func_001A32C8(9, -1);
        D_002852F8.getGame()->Unknown30->func_001A32C8(5, -1);
        if (Unknown188 != -1) {
            D_002852F8.getGame()->Unknown30->func_001A32B0(Unknown188, -1);
            D_002C56E8->STREAM_Purge(2);
            D_002C56E8->STREAM_Purge(0);
            D_002C56E8->BANKMONITOR_DestroyAll();
            D_002C56E8->ResumeAudio();
            D_002C56E8->MUSIC_Stop();
        } else {
            reinterpret_cast<int*>(D_002852F8.getGame())[0x44 / 4] = 1;
        }
        break;
    case 4:
        func_001A9E20(func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0xBA),
                      func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0xB4),
                      func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x77), 0,
                      func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x78));
        State = state;
        return;
    }
    func_0015C970();
    State = state;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E5998__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::func_001E5998(int port)
{
    if (State == 1) {
        ASSERT(D_002C5128);
        ASSERT(D_00285290.GetPad(port));
        if (!reinterpret_cast<tUnknownPad*>(D_002C5128)->Unknown04
            || reinterpret_cast<tUnknownPad*>(D_00285290.GetPad(port)) == reinterpret_cast<tUnknownPad*>(D_002C5128)) {
            func_001A94A8();
            func_001E5608(2);
        }
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001B7198__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001B7198()
{
    switch (State) {
    case 2:
        func_001E5D98();
        break;
    case 0:
        func_001A9810();
        func_001D9DC8();
        break;
    case 1:
        break;
    case 3:
        break;
    case 4:
        func_001A9810();
        func_001AA010();
        break;
    case 5:
        break;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E5AD8__14cReplayOverlay);
#ifdef SKIP_ASM
// Reads the buttons of the replay's menu.
void cReplayOverlay::func_001E5AD8()
{
    int buttons = func_001DC460();
    if (buttons & 0x80) {
        func_001A94A0();
        func_001E5608(3);
    } else if (buttons & 0x20) {
        func_001A94A0();
        func_001E5608(3);
    } else if (buttons & 0x800) {
        if (Unknown184 == 0) {
            func_001A94A8();
            func_001E5608(0);
            static_cast<cReplayControlOverlay*>(D_002852F8.getGame()->Unknown30->func_001A3748())->Unknown428 = 1;
            func_001DC3C8();
        } else if (Unknown184 == 1) {
            func_001A94A8();
            if (D_002852F8.getGame()->Unknown38->Loaded) {
                func_001E5608(4);
            } else {
                func_001E5608(5);
            }
        } else {
            func_001A94A0();
            func_001E5608(3);
        }
    } else if (buttons & 0x20001) {
        if (Unknown184 == 2) {
            func_001A9498();
            Unknown184 = 1;
        } else if (Unknown184 == 1) {
            func_001A9498();
            Unknown184 = 0;
        }
    } else if (buttons & 0x40002) {
        if (Unknown184 == 0) {
            func_001A9498();
            Unknown184 = 1;
        } else if (Unknown184 == 1) {
            func_001A9498();
            Unknown184 = 2;
        }
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E5CB8__14cReplayOverlay);
#ifdef SKIP_ASM
// Which pad's player answers the question.
void cReplayOverlay::func_001E5CB8()
{
    int found = 0;
    ASSERT(Unknown190);
    for (int i = 0; i < D_00285290.NumPads; i++) {
        if (D_00285290.GetPad(i) == D_002C5128) {
            found = i;
            break;
        }
    }
    int answer = func_001AAD78(found);
    if (answer == 1) {
        func_001E5608(5);
    } else if (answer == 2) {
        func_001E5608(2);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E5D98__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001E5D98()
{
    D_00295E90.func_0011ED18(0x12);
    const unsigned short* lines[3];
    lines[0] = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0xB6);
    lines[1] = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0xBA);
    lines[2] = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x1D3);
    const unsigned short* title = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0xB9);
    func_001AA568(static_cast<cBackdropOverlay*>(this), title, lines, 3, Unknown184, 0x58);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001DC4C0__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001DC4C0()
{
    char* settings = reinterpret_cast<char*>(D_0027A598.getRoster());
    *reinterpret_cast<int*>(settings + 0x288) = 0;
    *reinterpret_cast<int*>(settings + 0x288) = func_0023B924(settings, 0x290);
    func_001DC0A8(reinterpret_cast<char*>(settings), 0x290);
    D_002852F8.getGame()->Unknown38->initSave();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001DC4B8__14cReplayOverlayi);
#ifdef SKIP_ASM
int cReplayOverlay::func_001DC4B8(int remaining)
{
    int size = remaining;
    char* buffer = 0;
    if (D_002852F8.getGame()->Unknown38->getSaveData(&buffer, size)) {
        *reinterpret_cast<int*>(buffer) = 0;
        *reinterpret_cast<int*>(buffer) = func_0023B924(buffer, size);
        func_001DC0A8(reinterpret_cast<char*>(buffer), size);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001DC4A8__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001DC4A8()
{
    D_002852F8.getGame()->Unknown38->func_00199660();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001DC4B0__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001DC4B0()
{
    D_002852F8.getGame()->Unknown38->func_001996B0();
}
#endif

INCLUDE_ASM("ui/replayoverlay", _GLOBAL_$I$__21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001E6018__14cUnknown337FE8RC14tUnknownColour);
#ifdef SKIP_ASM
void cUnknown337FE8::func_001E6018(const tUnknownColour& colour)
{
    func_00177900(colour.R, colour.G, colour.B, colour.A);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6030__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
// This file's copy of the inline that passes SetTexture on.
void func_001E6030(cUnknown295E90*, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6050__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001E6050(cUnknown295E90*, int value)
{
    D_002913B0.func_001C5198(value, 1);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6060__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001E6060(cUnknown295E90*, int value)
{
    D_002913B0.func_001C52E8(value);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6070__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001E6070(cUnknown295E90*, int value)
{
    D_002913B0.func_001C51E8(value, 1);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6080__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001E6080(cUnknown295E90*, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6090);
#ifdef SKIP_ASM
extern "C" void func_00131958(cUnknown295E90* graphics, float fov, float zNear, float zFar);
// 77.4%: checked against the assembly; registers and the order of the copies in the flat view
// Goes back to the view before the one in use and sets it up again.
extern "C" void func_001E6090(cUnknown295E90* graphics)
{
    graphics->View--;
    cUnknown295E90::tView& view = graphics->Views[graphics->View];
    graphics->func_001319B0(view.X, view.Y, view.W, view.H);
    if (view.Unknown00 == 0) {
        func_00131958(graphics, view.Unknown1C, view.Unknown14, view.Unknown18);
    } else {
        graphics->setOrtho(view.Unknown20, view.Unknown24, view.Unknown28, view.Unknown2C, view.Unknown14,
                           view.Unknown18);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E61A0__12tUnknownViewfff);
#ifdef SKIP_ASM
void tUnknownView::func_001E61A0(float x, float y, float z)
{
    cUnknown295E90::tView& view = Views[View];
    view.Unknown00 = 0;
    view.Unknown14 = y;
    view.Unknown18 = z;
    view.Unknown1C = x;
    D_002913B0.func_001C5358(view.X, view.Y, view.W, view.H, y, z, x);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E61F8__12tUnknownViewffff);
#ifdef SKIP_ASM
// 45.5%: checked against the assembly; retail writes each member through a separate copy of the view's address
void tUnknownView::func_001E61F8(float x, float y, float w, float h)
{
    cUnknown295E90::tView& view = Views[View];
    view.X = x;
    view.Y = y;
    view.W = w;
    view.H = h;
    D_002913B0.func_001C5860(x, y, w, h);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001DC460__14cReplayOverlay);
#ifdef SKIP_ASM
// 83.6%: checked against the assembly; retail keeps the pad in $a0 where this uses $v1
int cReplayOverlay::func_001DC460()
{
    return reinterpret_cast<tUnknownPad*>(D_002C5128)->takePressed();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001DC440__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001DC440()
{
    func_001A9498();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001DC448__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001DC448()
{
    func_001A94A0();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001DC450__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001DC450()
{
    func_001A94A8();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6280__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::func_001E6280(int value)
{
    Unknown188 = value;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001B71D8__14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", _$_14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001E6458__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001E6458()
{
    Unknown428 = 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6460__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001E6460()
{
    Unknown42C = 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6468__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001E6468()
{
    Unknown428 = 1;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6478__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001E6478()
{
    Unknown42C = 1;
}
#endif

INCLUDE_ASM("ui/replayoverlay", _$_14cUnknown1E6488);
#ifdef SKIP_ASM
cUnknown1E6488::~cUnknown1E6488() {}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E64A0__14tUnknown1E64B0);
#ifdef SKIP_ASM
int tUnknown1E64B0::func_001E64A0()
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

INCLUDE_ASM("ui/replayoverlay", func_001E64B0__14tUnknown1E64B0);
#ifdef SKIP_ASM
void tUnknown1E64B0::func_001E64B0()
{
    Unknown00 = Unknown14;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E64C0__14tUnknown1E64B0);
#ifdef SKIP_ASM
void tUnknown1E64B0::func_001E64C0()
{
    Unknown14 = Unknown00;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E64D0__14tUnknown1E64B0);
#ifdef SKIP_ASM
int tUnknown1E64B0::func_001E64D0()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E64D8__14tUnknown1E64B0);
#ifdef SKIP_ASM
int tUnknown1E64B0::func_001E64D8()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E64E0__14tUnknown1E64B0);
#ifdef SKIP_ASM
int tUnknown1E64B0::func_001E64E0()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E64E8__14tUnknown1E64B0);
#ifdef SKIP_ASM
int tUnknown1E64B0::func_001E64E8()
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

INCLUDE_ASM("ui/replayoverlay", func_001E6538__FP5cGame);
#ifdef SKIP_ASM
void func_001E6538(cGame* game)
{
    tUnknownGameView* view = reinterpret_cast<tUnknownGameView*>(game);
    view->Unknown298 = view->Unknown294;
    func_00188F68(game);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6548__FP5cGame);
#ifdef SKIP_ASM
void func_001E6548(cGame* game)
{
    reinterpret_cast<tUnknownGameView*>(game)->Unknown298 = 1;
    func_00188F68(game);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6558__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001E6558(void* block)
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
