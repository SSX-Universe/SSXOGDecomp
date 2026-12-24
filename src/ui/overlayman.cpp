// ---- from SSX Tricky's src/ui/overlayman.cpp ----
// Descriptive file name (the real one isn't known).
// Four more colours the file makes, as main/lessonman does (unused in the code here; descriptive names).
// ---- from SSX Tricky's src/ui/hudoverlay.cpp ----
// Descriptive file name (the real one isn't known).
#include "common.h"

#ifdef SKIP_ASM

#include "math/eamath.h"
#include <stdio.h>
#include <string.h>
#pragma implementation "overlayman.h"
#pragma implementation "backdropoverlay.h"
#pragma implementation "saveoverlay.h"
#pragma implementation "resultsoverlay.h"
#include "ai/ai.h"
#include "ai/player.h"
#include "camera/camera.h"
#include "main/lessonman.h"
#include "main/loadmodules.h"
#include "render/font.h"
#include "ui/overlayman.h"
#include "ui/backdropoverlay.h"
#include "ui/saveoverlay.h"
#include "fe/fe3dwidgets.h"
#include "ui/resultsoverlay.h"
#include "ui/replayoverlay.h"
#include "ui/hudoverlay.h"
#include "_Unknown/tu_001F8C98.h"
#include "ui/overlayman_callees.h"
#include "render/font.h"
#include "util/menu.h"
#include "sound/bxaudio.h"
#include "render/bxps2tex.h"
#include "render/ps2graphicsman.h"
#include "realmem.h"
#include "render/unknown337fe8.h"
#include "ui/overlayrecord.h"

#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

static tRGB OverlayMagenta(1.0f, 0.0f, 1.0f);
static tRGB OverlayPurple(0.5f, 0.0f, 0.5f);
static tRGB OverlayBlue(0.0f, 0.0f, 1.0f);
static tRGB OverlayDarkBlue(0.0f, 0.0f, 0.5f);

extern float D_00338220;

tARGB D_003381E8(1.0f, 0.0f, 0.0f, 1.0f);
tARGB D_003381F8(1.0f, 1.0f, 0.0f, 0.0f);
static float D_003CE788 = D_00338220 + 131.0f; // the x of the first column

#include "stdio.h"
#include "render/bxps2tex.h"
#include "ui/hudoverlay.h"

#include "ai/ai.h"
#include "ai/player.h"
#include "main/gamedata.h"
#include "main/lessonman.h"
#include "math/eamath.h"
#include "path/pathsys.h"
#include "render/font.h"
#include "render/ps2graphicsman.h"
#include "replay/replay.h"
#include "sound/bxaudio.h"
#include "ui/overlayman_callees.h"
#include "ui/overlayrecord.h"
#include "ui/replayoverlay.h"
#include "ui/resultsoverlay.h"
#include "ui/saveoverlay.h"

extern tHUDScale D_00338008[14];
extern int D_003381E4;
extern int D_0032DE98;
extern int D_0032CA10;
extern tHUDTable D_0033CA40[];
extern tHUDLetter D_00338198[6];
extern tScoreColour D_00338120[6];

void func_001A2650(int time, unsigned short* out);
void func_001A6C90(int time, unsigned short* out);
int func_0019E7A0(int points, tARGB* colour); // the colour for a score and its index
char* func_0017CCF8(char* dest, const unsigned short* src); // narrows a string
void func_001FC178(void* record, float a, float b, float c, float d, int arg);

inline tHUDEntry* cHUDOverlay::getEntry(int index)
{
    return &D_0033CA40[D_003381E4].Entries[index];
}

inline cFont* cHUDOverlay::getFont()
{
    return D_002852F8.func_0017C2E8();
}


#endif

INCLUDE_ASM("ui/overlayman", func_001A2650__FiPUs);
#ifdef SKIP_ASM
// Writes a time in hundredths of a second as text: a fixed text for 50000, another for a negative time.
void func_001A2650(int time, unsigned short* out)
{
    if (time == 50000) {
        func_0017CE38(out, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x15D));
    } else if (time < 0) {
        func_0017CE38(out, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x18C));
    } else if (time > 359999) {
        func_0019A830(out, "59:59.99");
    } else {
        int seconds = time / 100;
        time %= 100;
        int minutes = seconds / 60;
        seconds -= minutes * 60;
        func_0017CE70(out, "%d:%02d.%02d", minutes, seconds, time);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A2738__FPCcffffRC5tARGBi);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// 87.8%, see doc/problematic_functions.md
// Draws a text in lines of at most width, broken at the spaces and centred on x. Flag 1: a text that fits in one
// line is centred too; flag 2: y is the bottom of the text.
void func_001A2738(const char* text, float x, float y, float width, float scale, const tARGB& colour, int flags)
{
    cFont* font = D_00337C58->Unknown60;
    D_00337FE8.func_0014EEE8(colour);
    float textWidth = font->textExtent(text, 0, scale);
    if (textWidth <= width) {
        if (flags & 1) {
            x -= textWidth * 0.5f;
        }
        font->func_0019D3F0(scale, x, y, text);
        return;
    }
    char* ends[12];
    char buffer[112];
    libc__strcpy_newlib_(buffer, text);
    char* current = buffer;
    char* line = buffer;
    char* space = buffer;
    char** end = ends;
    float height = 0.0f;
    float lineHeight = font->MaxCharHeight * scale + 4.0f;
    while (true) {
        while (true) {
            if (*current == ' ' || *current == 0) {
                break;
            }
            current++;
        }
        float lineWidth;
        if (*current == 0) {
            lineWidth = font->textExtent(line, 0, scale);
        } else {
            *current = 0;
            lineWidth = font->textExtent(line, 0, scale);
            *current = ' ';
        }
        if (lineWidth > width) {
            height += lineHeight;
            *end = space;
            line = space + 1;
            end++;
        }
        if (*current == 0) {
            *end = current;
            if (flags & 2) {
                y -= height;
            }
            break;
        }
        space = current;
        current++;
    }
    line = buffer;
    end = ends;
    while (true) {
        **end = 0;
        float lineWidth = font->textExtent(line, 0, scale);
        font->func_0019D3F0(scale, x - lineWidth * 0.5f, y, line);
        if (*end == current) {
            break;
        }
        **end = ' ';
        y += lineHeight;
        line = *end + 1;
        end++;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __11cOverlayMani);
#ifdef SKIP_ASM
// Makes the 19 overlays and loads the race's textures; mode 6 has a file of its own.
cOverlayMan::cOverlayMan(int bucket)
    : cBxObjNode(bucket)
{
    Items[0] = new ("Overlays", 0) cHUDOverlay;
    Items[0]->func_001C0128(false, false);
    Items[1] = new ("Overlays", 0) cRaceResultsOverlay;
    Items[1]->func_001C0128(true, false);
    Items[2] = new ("Overlays", 0) cHiScoreRecordOverlay;
    Items[2]->func_001C0128(true, false);
    Items[3] = new ("Overlays", 0) cNextRaceOverlay;
    Items[3]->func_001C0128(false, false);
    Items[4] = new ("Overlays", 0) cCountdownOverlay;
    Items[4]->func_001C0128(false, false);
    Items[5] = new ("Overlays", 0) cReplayControlOverlay;
    Items[5]->func_001C0128(false, false);
    Items[6] = new ("Overlays", 0) cPauseMenuOverlay;
    Items[6]->func_001C0128(true, true);
    Items[7] = new ("Overlays", 0) cPopFinishOverlay;
    Items[7]->func_001C0128(false, false);
    Items[8] = new ("Overlays", 0) cPopAsyncLoadOverlay;
    Items[8]->func_001C0128(false, false);
    Items[9] = new ("Overlays", 0) cReplayOverlay;
    Items[9]->func_001C0128(false, true);
    Items[10] = new ("Overlays", 0) cLessonOverlay;
    Items[10]->func_001C0128(true, false);
    Items[11] = new ("Overlays", 0) cViewHiScoresOverlay;
    Items[11]->func_001C0128(true, false);
    Items[12] = new ("Overlays", 0) cBlackFadeOverlay;
    Items[12]->func_001C0128(false, false);
    Items[13] = new ("Overlays", 0) cUnlockedOverlay;
    Items[13]->func_001C0128(true, false);
    Items[14] = new ("Overlays", 0) cLessonControllerOverlay;
    Items[14]->func_001C0128(false, false);
    Items[15] = new ("Overlays", 0) cPointDistributionOverlay;
    Items[15]->func_001C0128(true, false);
    Items[16] = new ("Overlays", 0) cSelectNextVenueOverlay;
    Items[16]->func_001C0128(true, false);
    Items[17] = new ("Overlays", 0) cSelectNextEventOverlay;
    Items[17]->func_001C0128(true, false);
    Items[18] = new ("Overlays", 0) cHelpRaceOverlay;
    Items[18]->func_001C0128(false, false);
    D_00337C58->Unknown728->func_001F4440();
    if (D_0032B390.Roster.Unknown320 == 6) {
        D_00337C58->Unknown728->func_001F99F8(0x2CA, 0);
    } else {
        D_00337C58->Unknown728->func_001F99F8(0x2CB, 0);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", _$_11cOverlayMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
cOverlayMan::~cOverlayMan()
{
    for (int i = 0; i < 19; i++) {
        if (Items[i]) {
            Items[i]->func_001A3880(-1);
            delete Items[i];
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A31C0__11cOverlayMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cOverlayMan::func_001A31C0()
{
    for (int i = 0; i < 19; i++) {
        Items[i]->func_001A3880(-1);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3210__11cOverlayMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
bool cOverlayMan::func_001A3210()
{
    for (int i = 0; i < 19; i++) {
        if (Items[i]->func_001C0108()) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3260__11cOverlayMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
bool cOverlayMan::func_001A3260()
{
    for (int i = 0; i < 19; i++) {
        if (Items[i]->func_001C00E8()) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A32B0__11cOverlayManii);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cOverlayMan::func_001A32B0(int index, int arg)
{
    Items[index]->func_001A37C0(arg);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A32C8__11cOverlayManii);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cOverlayMan::func_001A32C8(int index, int arg)
{
    Items[index]->func_001A3880(arg);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A32E0__11cOverlayMani);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cOverlayMan::func_001A32E0(int pad)
{
    cPadDevice* device = D_00337C58->Pads->GetPad(pad);
    Unknown0C = pad;
    D_003381E0 = device;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3308);

INCLUDE_ASM("ui/overlayman", update__11cOverlayMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cOverlayMan::update()
{
    for (int i = 0; i < 19; i++) {
        if (Items[i]->Flags) {
            Items[i]->func_001B4168();
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3638__11cOverlayMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cOverlayMan::func_001A3638()
{
    for (int i = 0; i < 19; i++) {
        Items[i]->func_001B71B0();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3690__11cOverlayMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cOverlayMan::func_001A3690()
{
    for (int i = 0; i < 19; i++) {
        Items[i]->func_001B71A0();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A36E8__11cOverlayMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
cReplayOverlay* cOverlayMan::func_001A36E8()
{
    return Items[9]->func_001B71D8();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3718__11cOverlayMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
cPopFinishOverlay* cOverlayMan::func_001A3718()
{
    return Items[7]->func_001B71C0();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3748__11cOverlayMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
cScreenOverlay* cOverlayMan::func_001A3748()
{
    return Items[5];
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3750__11cOverlayMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
cScreenOverlay* cOverlayMan::func_001A3750()
{
    return Items[10];
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3758__11cOverlayMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
cScreenOverlay* cOverlayMan::func_001A3758()
{
    return Items[14];
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3760__11cOverlayMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
cNextRaceOverlay* cOverlayMan::func_001A3760()
{
    return Items[3]->func_001C01A8();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3790__11cOverlayMan);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
cSelectNextVenueOverlay* cOverlayMan::func_001A3790()
{
    return Items[16]->func_001C01B0();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A37C0__14cScreenOverlayi);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cScreenOverlay::func_001A37C0(int arg)
{
    unsigned int bit = arg < 0 ? 0xFFFFFFFF : 1 << arg;

    if (func_001B7170()) {
        if (!(bit & Flags)) {
            func_001B7188(arg);
        }
    } else if (Flags == 0) {
        func_001B7188(arg);
    }
    Flags |= bit;
    Unknown18 = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3880__14cScreenOverlayi);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cScreenOverlay::func_001A3880(int arg)
{
    unsigned int bit = arg < 0 ? 0xFFFFFFFF : 1 << arg;

    if (func_001B7170()) {
        if (bit & Flags) {
            func_001B7180(arg);
        }
        Flags &= ~bit;
    } else if (Flags != 0) {
        Flags &= ~bit;
        if (Flags == 0) {
            func_001B7180(arg);
        }
    }
    Unknown18 = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A3950);

INCLUDE_ASM("ui/overlayman", func_001A3B38);

INCLUDE_ASM("ui/overlayman", func_001A3D20);

INCLUDE_ASM("ui/overlayman", func_001A8DF8);

INCLUDE_ASM("ui/overlayman", func_001A8E10__FP14cScreenOverlayiiffff);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Draws a number and returns its width. Flags: 8 right-aligned, 4 above y, 0x20 centred on x, 0x40 centred on y;
// 0x80 draws the digits one by one in cells of the same width, each falling from its own height (drop 0: in place).
float func_001A8E10(cScreenOverlay* overlay, int value, int flags, float x, float y, float scale, float drop)
{
    float width = 0.0f;
    float height = 0.0f;
    float digitWidth = 0.0f;
    int count = 0;
    int digits[12];
    tRect extent;
    char text[16];
    char number[16];
    extent.W = 0;
    extent.H = 0;
    if (flags & 0x80) {
        do {
            int digit = value % 10;
            value /= 10;
            sprintf(text, "%d", digit);
            overlay->Unknown08->textExtent(text, &extent, scale);
            if (digitWidth < extent.W) {
                digitWidth = extent.W;
            }
            if (height < extent.H) {
                height = extent.H;
            }
            digits[count] = digit;
            count++;
        } while (value > 0);
        width = count * digitWidth;
    } else {
        sprintf(number, "%d", value);
        overlay->Unknown08->textExtent(number, &extent, scale);
        width = extent.W;
        height = extent.H;
    }
    if (flags & 0x60) {
        if (flags & 0x20) {
            x -= width * 0.5f;
        }
        if (flags & 0x40) {
            y -= height * 0.5f;
        }
    } else {
        if (flags & 8) {
            x -= width;
        }
        if (flags & 4) {
            y -= height;
        }
    }
    if (flags & 0x80) {
        for (int i = 0; i < count; i++) {
            int digit = digits[count - i - 1];
            float distance = (i ^ digit) + 2.0f;
            if (distance > 4.0f) {
                distance *= 0.5f;
            }
            float top = y + distance * 200.0f * drop;
            sprintf(text, "%d", digit);
            float textWidth = overlay->Unknown08->textExtent(text, 0, scale);
            overlay->Unknown08->func_0019D3F0(scale, x + (digitWidth - textWidth) * 0.5f, top, text);
            x += digitWidth;
        }
    } else {
        sprintf(text, "%d", value);
        overlay->Unknown08->func_0019D3F0(scale, x, y, text);
    }
    return width;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A90B8);

INCLUDE_ASM("ui/overlayman", func_001A9220);

INCLUDE_ASM("ui/overlayman", func_001A9490__14cScreenOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cScreenOverlay::func_001A9490()
{
    D_00343050->func_00213D60();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A9498__14cScreenOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cScreenOverlay::func_001A9498()
{
    D_00343050->func_00213F88();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A94A0__14cScreenOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cScreenOverlay::func_001A94A0()
{
    D_00343050->func_002138F0();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A94A8__14cScreenOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cScreenOverlay::func_001A94A8()
{
    D_00343050->func_002141D0();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A94B0__14cScreenOverlayi);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Reads the buttons newly pressed on a pad (the first one with a player when pad is negative).
int cScreenOverlay::func_001A94B0(int pad)
{
    if (pad < 0) {
        int i = 0;
        if (D_00337C58->Pads->NumPads > 0) {
            do {
                if (D_00337C58->Unknown730->Unknown1C->func_00110F28(i) && D_00337C58->Pads->func_0017A898(i)) {
                    pad = i;
                    break;
                }
                i++;
            } while (i < D_00337C58->Pads->NumPads);
        }
        if (pad < 0) {
            return 0;
        }
    }
    cPadDevice* device = D_00337C58->Pads->GetPad(pad);
    int pressed = device->Unknown10 & ~device->Unknown0C;
    if (pressed) {
        Unknown1C = 0;
        Unknown20 = 0;
    }
    device->Unknown0C |= device->Unknown10 & pressed;
    D_003381E0 = device;
    return pressed;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A95B0__14cScreenOverlayi);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Reads the buttons held on a pad, repeating them after a delay. When pad is negative it is the first one with a player
// who holds what was held last, or else the last one with a player who holds anything.
int cScreenOverlay::func_001A95B0(int pad)
{
    int buttons;
    if (pad < 0) {
        int i = 0;
        if (D_00337C58->Pads->NumPads > 0) {
            do {
                if (D_00337C58->Unknown730->Unknown1C->func_00110F28(i)) {
                    buttons = D_00337C58->Pads->GetPad(i)->Unknown10;
                    if (buttons != 0) {
                        pad = i;
                        if (buttons == Unknown20) {
                            break;
                        }
                    }
                }
                i++;
            } while (i < D_00337C58->Pads->NumPads);
        }
        if (pad < 0) {
            Unknown1C = 0;
            Unknown20 = 0;
            return 0;
        }
    }
    cPadDevice* device = D_00337C58->Pads->GetPad(pad);
    buttons = device->Unknown10;
    if (buttons != 0 && buttons == Unknown20) {
        Unknown1C = Unknown1C + 1;
        if (Unknown1C > 60) {
            if (Unknown1C & 1) {
                buttons = 0;
            }
        } else if (Unknown1C % 12) {
            buttons = 0;
        }
    } else {
        Unknown1C = 0;
        Unknown20 = buttons;
    }
    D_003381E0 = device;
    return buttons;
}

void cScreenOverlay::func_001B4168()
{
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A9700);

INCLUDE_ASM("ui/overlayman", func_001A9810);

INCLUDE_ASM("ui/overlayman", func_001A99C0);

INCLUDE_ASM("ui/overlayman", func_001A9AE0);

INCLUDE_ASM("ui/overlayman", func_001A9CA0__16cBackdropOverlayiffff);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Draws a box: its filling (bit 0) and its frame, a layer above (bit 1).
void cBackdropOverlay::func_001A9CA0(int flags, float x, float y, float width, float height)
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9418(3);
    tOverlayPicture* picture = static_cast<tOverlayPicture*>(func_001C0020(0x2A));
    if (flags & 1) {
        float scaleY = (height - 0.5f) / picture->Unknown08;
        float scaleX = width / picture->Unknown04;
        func_001C0068(0x2A, x, y, 0, scaleX, scaleY);
    }
    if (flags & 2) {
        int layer = graphics->func_001E9448();
        graphics->func_001E9458(layer + 1);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A9E20__16cBackdropOverlayPCUsT1T1T1T1);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Opens the dialogue and measures it.
void cBackdropOverlay::func_001A9E20(const unsigned short* line0, const unsigned short* line1, const unsigned short* prompt0,
                                     const unsigned short* prompt1, const unsigned short* prompt2)
{
    Unknown328[0] = line0;
    Unknown328[1] = line1;
    Unknown330 = prompt0;
    Unknown334 = prompt2;
    Unknown338 = prompt1;
    int width0 = line0 != 0 ? Unknown04->textExtent(line0, 0, 1.0f) : 0;
    int width1 = line1 != 0 ? Unknown04->textExtent(line1, 0, 1.0f) : 0;
    int prompts = prompt0 != 0 ? Unknown04->textExtent(prompt0, 0, 1.0f) + 40 : 0;
    prompts += prompt1 != 0 ? Unknown04->textExtent(prompt1, 0, 1.0f) + 40 : 0;
    int total = prompts + (prompt2 != 0 ? Unknown04->textExtent(prompt2, 0, 1.0f) + 40 : 0);
    int width = width1 < width0 ? width0 : width1;
    if (total >= width) {
        width = total;
    }
    Unknown33C = width + 0.0f + 0.0f;
    Unknown340 = 70.0f;
    if (line0 != 0) {
        Unknown340 = 100.0f;
    }
    if (line1 != 0) {
        Unknown340 += 30.0f;
    }
    Unknown344 = (Unknown33C - total) * 0.5f;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AA010__16cBackdropOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cBackdropOverlay::func_001AA010()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9418(3);
    graphics->func_001E9338(1, 0);
    int layer = graphics->func_001E9448();
    graphics->func_001E9458(0x12);
    float left = 320.0f - Unknown33C * 0.5f;
    float top = 240.0f - Unknown340 * 0.5f;
    func_001A9BB8(165.0f, 0x11);
    graphics->func_001E9458(0x13);
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    float y = top + 20.0f;
    for (int i = 0; i < 2; i++) {
        if (!Unknown328[i]) {
            break;
        }
        float width = Unknown04->textExtent(Unknown328[i], 0, 1.0f);
        Unknown04->func_0019D568(1.0f, left + (Unknown33C - width) * 0.5f, y, Unknown328[i]);
        y += 30.0f;
    }
    float x = left + Unknown344;
    if (Unknown330) {
        func_001C0068(0x74, x, y, 0, 1.0f, 1.0f);
        x += 23.0f;
        Unknown04->func_0019D568(1.0f, x, y + 2.0f, Unknown330);
        x += Unknown04->textExtent(Unknown330, 0, 1.0f) + 40.0f - 23.0f;
    }
    if (Unknown338) {
        func_001C0068(0x72, x, y, 0, 1.0f, 1.0f);
        x += 23.0f;
        Unknown04->func_0019D568(1.0f, x, y + 2.0f, Unknown338);
        x += Unknown04->textExtent(Unknown338, 0, 1.0f) + 40.0f - 23.0f;
    }
    if (Unknown334) {
        func_001C0068(0x73, x, y, 0, 1.0f, 1.0f);
        Unknown04->func_0019D568(1.0f, x + 23.0f, y + 2.0f, Unknown334);
        Unknown04->textExtent(Unknown334, 0, 1.0f);
    }
    graphics->func_001E9458(layer);
}

void cBackdropOverlay::func_001B7188(int arg)
{
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AA360);

INCLUDE_ASM("ui/overlayman", func_001AA568);

INCLUDE_ASM("ui/overlayman", func_001AA9D8);

INCLUDE_ASM("ui/overlayman", func_001AAD78__16cBackdropOverlayi);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Reads the buttons of the dialogue: 1-3 for the prompt that closed it, 0 while it is open.
int cBackdropOverlay::func_001AAD78(int pad)
{
    int buttons = func_001A94B0(-1);
    if (Unknown338 != 0 && (buttons & 0x40)) {
        func_001A9498();
        Unknown328[0] = 0;
        return 3;
    }
    if (Unknown334 != 0 && (buttons & 0x120)) {
        func_001A9498();
        Unknown328[0] = 0;
        return 2;
    }
    if (Unknown330 != 0 && (buttons & 0x800)) {
        func_001A94A0();
        Unknown328[0] = 0;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AAE20);

INCLUDE_ASM("ui/overlayman", func_001AAED0);

INCLUDE_ASM("ui/overlayman", func_001AB130);

INCLUDE_ASM("ui/overlayman", __15cResultsOverlayi);
#ifdef SKIP_ASM
cResultsOverlay::cResultsOverlay()
{
    D_003384C0[0] = appText(0xE1E);
    D_003384C0[1] = appText(0xE1F);
    D_003384C0[2] = appText(0xE1E);
    Unknown3C = 0;
    Unknown40 = 0;
    Unknown44 = 0;
    Unknown48 = 0;
    Unknown4C = 0;
    Unknown50 = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AB478__15cResultsOverlayff);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Lays out the 17 positions of D_00338550: the first from x, each next one a step further.
void cResultsOverlay::func_001AB478(float x, float spacing)
{
    D_003385BC = x;
    float width = cScreenOverlay::Unknown04->MaxCharHeight * 0.85f;
    D_00338550[0] = x + width + 12.0f;
    float step = width + spacing;
    int i = 1;
    do {
        D_00338550[i] = D_00338550[i - 1] + step;
        i++;
    } while (i <= 16);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AB4F8__15cResultsOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cResultsOverlay::func_001AB4F8()
{
    MEM_fill(D_0033C5C0, 0, sizeof D_0033C5C0);
    MEM_fill(D_003385C0, 0, sizeof D_003385C0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AB548);

INCLUDE_ASM("ui/overlayman", func_001AB870);

INCLUDE_ASM("ui/overlayman", func_001AB908__15cResultsOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cResultsOverlay::func_001B4168()
{
    cBackdropOverlay::func_001B4168();
    Unknown3C = 0;
    Unknown40++;
    if (Unknown40 < 36) {
        Unknown3C = 1;
    } else if (Unknown40 >= 55) {
        Unknown40 = 0;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AB960);

INCLUDE_ASM("ui/overlayman", __17cPauseMenuOverlayi);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
cPauseMenuOverlay::cPauseMenuOverlay()
{
    D_00338230[0] = appText(0x1D8);
    D_00338230[1] = appText(0x1DA);
    D_00338230[2] = appText(0x1D9);
    MEM_fill(Unknown438, 0, sizeof Unknown438);
    func_001AC678();
    func_001AD198();
    Unknown7E8 = -1;
    Unknown7F8.Font = reinterpret_cast<cFont*>(D_00337C58->Unknown60);
    D_0032B390.Unknown3704 = false;
    D_0032B390.Unknown3708 = 0;
    D_0032B390.Unknown370C = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AC170__17cPauseMenuOverlayi);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cPauseMenuOverlay::func_001B7188(int arg)
{
    cBackdropOverlay::func_001B7188(arg);
    func_001AC988(0);
    func_001A89B0(0x40, 0.0f);
    func_001A89B0(2, 0.88f);
    func_001A8AD8(2, 0.0f);
    func_001A8B70(2, 0.0f);
    Unknown7EC = 1;
    Unknown7F4 = reinterpret_cast<tAIUnknownSlotInfo*>(D_0032B390.func_00163F18(D_00337C58->Unknown730->Unknown38->Unknown0C))->func_001641F8();
    if (Unknown7F4 == -1 || Unknown7F4 >= 30) {
        Unknown7F4 = func_00164110(5);
    }
    tPauseMenuPage* page = &Unknown438[1];
    for (int i = 0; i < page->Unknown018; i++) {
        tPauseMenuEntry* entry = &page->Entries[i];
        switch (entry->Unknown00) {
        case 14:
            entry->Unknown08 = static_cast<int>(D_00343050->GetCurrSetVolume(0) * 50.0f);
            break;
        case 15:
            entry->Unknown08 = static_cast<int>(D_00343050->GetCurrSetVolume(1) * 50.0f);
            break;
        case 16:
            entry->Unknown08 = static_cast<int>(D_00343050->GetCurrSetVolume(2) * 50.0f);
            break;
        case 19:
            entry->Unknown08 = static_cast<int>(D_00343050->GetCurrSetVolume(4) * 50.0f);
            break;
        case 21:
            entry->Unknown08 = static_cast<int>(D_00343050->GetCurrSetVolume(3) * 50.0f);
            break;
        case 13:
            entry->Unknown08 = D_00343050->CurrentSong;
            break;
        case 8:
            entry->Unknown08 = static_cast<int>(D_00337C58->func_0017B970() * 50.0f);
            break;
        case 9:
            entry->Unknown08 = func_0017F158(D_00337C58->Unknown730);
            break;
        case 10:
            entry->Unknown08 = D_00337C58->Unknown730->func_0017F190();
            break;
        case 11:
            entry->Unknown08 = func_00181470(0)->func_00173E08();
            break;
        case 12:
            entry->Unknown08 = func_00181470(1)->func_00173E08();
            break;
        default:
            entry->Unknown08 = 0;
            break;
        }
    }
    Unknown7F0 = 0;
    Unknown430 = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AC310);

INCLUDE_ASM("ui/overlayman", func_001AC528__17cPauseMenuOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cPauseMenuOverlay::func_001B7190()
{
    if (Unknown328[0] == 0) {
        if (Unknown430 == 2) {
            func_001CF628();
        } else {
            tPauseMenuPage* page = Unknown7E0[Unknown7E8];
            if (page->Unknown120) {
                (this->*page->Unknown120)();
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AC5D8__17cPauseMenuOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cPauseMenuOverlay::func_001B4168()
{
    cBackdropOverlay::func_001B4168();
    if (Unknown430 == 2) {
        update();
        if (isManagerDone()) {
            if (isManagerSaved()) {
                D_0032B390.Unknown3704 = true;
                D_0032B390.func_00161A98();
                D_0032B390.func_00161840();
                D_0032B390.Unknown3260 = 2;
                D_00337C58->Unknown730->Unknown54 = 1;
            }
            Unknown430 = 0;
            ManagerLoseState();
            return;
        }
    } else if (Unknown328[0] != 0) {
        int result = func_001AAD78(-1);
        if (result == 0) {
            return;
        }
        if (result == 3 && Unknown430 != 1) {
            return;
        }
        if (result == 2) {
            Unknown430 = 0;
            return;
        }
        if (result == 1 && Unknown430 == 1) {
            Unknown430 = 2;
            for (int i = 0; i < 4; i++) {
                D_0032B390.func_00165400(D_0032B390.func_00166580(i));
            }
            Unknown434 = 0x1C4;
            ManagerGainState();
            writeSetSize(0x27D4);
            writeSetFileType(1);
            ManagerStart();
            return;
        }
        if (Unknown7EC != 0) {
            D_0032B390.Unknown3704 = true;
            D_0032B390.func_00161A98();
            D_0032B390.func_00161840();
            D_0032B390.Unknown3260 = 2;
            D_00337C58->Unknown730->Unknown54 = 1;
        } else {
            for (int i = 0; i < 4; i++) {
                D_0032B390.func_00165400(D_0032B390.func_00166580(i));
            }
            if (D_00337C58->Unknown730->LessonMan != 0) {
                D_00337C58->Unknown730->LessonMan->func_0014B638();
            } else {
                D_00337C58->Unknown730->func_00180A10();
            }
        }
        func_001ACB18();
        return;
    } else {
        tPauseMenuPage* page = Unknown7E0[Unknown7E8];
        if (page->Unknown110) {
            (this->*page->Unknown110)();
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AC838);

INCLUDE_ASM("ui/overlayman", func_001AC988__17cPauseMenuOverlayi);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cPauseMenuOverlay::func_001AC988(int index)
{
    if (Unknown7E8 >= 0) {
        tPauseMenuPage* page = Unknown7E0[Unknown7E8];
        if (page->Unknown130) {
            (this->*page->Unknown130)(0);
        }
    }
    Unknown7E8++;
    Unknown7E0[Unknown7E8] = &Unknown438[index];
    if (Unknown7E8 == 0) {
        D_00343050->PauseAudio();
        D_00343050->func_00215458();
    }
    tPauseMenuPage* page = Unknown7E0[Unknown7E8];
    page->Unknown014 = 0;
    if (page->Unknown128) {
        (this->*page->Unknown128)();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001ACB18__17cPauseMenuOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cPauseMenuOverlay::func_001ACB18()
{
    tPauseMenuPage* page = Unknown7E0[Unknown7E8];
    if (page->Unknown130) {
        (this->*page->Unknown130)(1);
    }
    Unknown7E8--;
    if (Unknown7E8 < 0) {
        D_00337C58->Unknown730->Unknown38->func_001A32C8(6, -1);
        if (D_00337C58->Unknown730->Unknown54 != 1) {
            D_00343050->ResumeAudio();
            return;
        }
    } else {
        D_00343050->func_00225240();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001ACC50);

INCLUDE_ASM("ui/overlayman", func_001ACE08);

INCLUDE_ASM("ui/overlayman", func_001ACE70__17cPauseMenuOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cPauseMenuOverlay::func_001ACE70()
{
    tPauseMenuPage* page = &Unknown438[0];
    int buttons = func_001A94B0(-1);
    if (buttons & 0x120) {
        func_001A9498();
        if (Unknown7F0) {
            Unknown7F0 = 0;
            return;
        }
        func_001ACB18();
        return;
    }
    if (Unknown7F0) {
        int level = reinterpret_cast<tAIUnknownSlotInfo*>(D_0032B390.func_00163F18(D_00337C58->Unknown730->Unknown38->Unknown0C))->func_00164060();
        if (level == 6) {
            level = 5;
        }
        if (buttons & 0x100008) {
            if (func_00164110(level) < Unknown7F4) {
                func_001A9490();
                Unknown7F4--;
            }
        } else if (buttons & 0x80004) {
            if (Unknown7F4 < func_00164110(level + 1) - 1) {
                func_001A9490();
                Unknown7F4++;
            }
        }
    } else if (buttons & 0x20001) {
        func_001A9490();
        page->Unknown014--;
        if (page->Unknown014 < 0) {
            page->Unknown014 = page->Unknown018 - 1;
        }
    } else if (buttons & 0x40002) {
        func_001A9490();
        page->Unknown014++;
        if (page->Unknown014 == page->Unknown018) {
            page->Unknown014 = 0;
        }
    } else if (buttons & 0x800) {
        func_001A94A0();
        switch (page->Entries[page->Unknown014].Unknown00) {
        case 1:
            func_001ACB18();
            break;
        case 4:
            Unknown7EC = 0;
            Unknown430 = 0;
            func_001A9E20(appText(0x146), 0, appText(0x1D6), 0, appText(0x188));
            break;
        case 5:
            func_001AC988(1);
            break;
        case 6:
            Unknown7F0 = 1;
            break;
        case 7:
            Unknown7EC = 1;
            if (D_0032B390.func_00161928()) {
                Unknown430 = 1;
                func_001A9E20(appText(0x1BC), 0, appText(0x1D6), appText(0x188), appText(0x154));
            } else {
                Unknown430 = 0;
                func_001A9E20(appText(0x146), 0, appText(0x1D6), 0, appText(0x188));
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AD040);

INCLUDE_ASM("ui/overlayman", func_001AD3F0);

INCLUDE_ASM("ui/overlayman", func_001AD7D0);

INCLUDE_ASM("ui/overlayman", func_001ADA48__17cPauseMenuOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// The options page: moves between its lines and changes the value of the chosen one.
void cPauseMenuOverlay::func_001ADA48()
{
    tPauseMenuPage* page = &Unknown438[1];
    int pressed = func_001A94B0(-1);
    int held = func_001A95B0(-1);
    if (pressed & 0x20) {
        func_001A9498();
        func_001ACB18();
        return;
    }
    if (pressed & 0x100) {
        func_001A9498();
        while (Unknown7E8 >= 0) {
            func_001ACB18();
        }
    } else if (held & 0x18000C) {
        tPauseMenuEntry* entry = &page->Entries[page->Unknown014];
        if (entry->Unknown0C > 0) {
            if (entry->Unknown10) {
                if (held & 0x80004) {
                    if (entry->Unknown08 < entry->Unknown0C - 1) {
                        entry->Unknown08++;
                    } else {
                        entry->Unknown08 = 0;
                    }
                } else if (entry->Unknown08 > 0) {
                    entry->Unknown08--;
                } else {
                    entry->Unknown08 = entry->Unknown0C - 1;
                }
            } else if (held & 0x80004) {
                if (entry->Unknown08 < entry->Unknown0C) {
                    entry->Unknown08++;
                }
            } else if (entry->Unknown08 > 0) {
                entry->Unknown08--;
            }
        }
        switch (entry->Unknown00) {
        case 14: {
            if (held & 0x80004) {
                D_00343050->IncCurrVolume(0);
            } else {
                D_00343050->DecCurrVolume(0);
            }
            int value = static_cast<int>(D_00343050->GetCurrSetVolume(0) * 50.0f);
            if (entry->Unknown08 != value) {
                D_00343050->func_00212E98(0);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1650 = D_00343050->GetCurrSetVolume(0);
            break;
        }
        case 15: {
            if (held & 0x80004) {
                D_00343050->IncCurrVolume(1);
            } else {
                D_00343050->DecCurrVolume(1);
            }
            int value = static_cast<int>(D_00343050->GetCurrSetVolume(1) * 50.0f);
            if (entry->Unknown08 != value) {
                D_00343050->func_00212E98(1);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1654 = D_00343050->GetCurrSetVolume(1);
            break;
        }
        case 16: {
            if (held & 0x80004) {
                D_00343050->IncCurrVolume(2);
            } else {
                D_00343050->DecCurrVolume(2);
            }
            int value = static_cast<int>(D_00343050->GetCurrSetVolume(2) * 50.0f);
            if (entry->Unknown08 != value) {
                D_00343050->func_00212E98(2);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1658 = D_00343050->GetCurrSetVolume(2);
            break;
        }
        case 19: {
            if (held & 0x80004) {
                D_00343050->IncCurrVolume(4);
            } else {
                D_00343050->DecCurrVolume(4);
            }
            int value = static_cast<int>(D_00343050->GetCurrSetVolume(4) * 50.0f);
            if (entry->Unknown08 != value) {
                D_00343050->func_00212E98(4);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1664 = D_00343050->GetCurrSetVolume(4);
            break;
        }
        case 21: {
            if (held & 0x80004) {
                D_00343050->IncCurrVolume(3);
            } else {
                D_00343050->DecCurrVolume(3);
            }
            int value = static_cast<int>(D_00343050->GetCurrSetVolume(3) * 50.0f);
            if (entry->Unknown08 != value) {
                D_00343050->func_00212E98(3);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1660 = D_00343050->GetCurrSetVolume(3);
            break;
        }
        case 13:
            D_00343050->func_00213D60();
            if (held & 0x80004) {
                D_00343050->func_00225660();
            } else {
                D_00343050->func_00225618();
            }
            D_00343050->func_00215220();
            break;
        case 8:
            D_00337C58->func_0017B980(entry->Unknown08 / 50.0f);
            func_001A94A0();
            break;
        case 9:
            D_00337C58->Unknown730->func_0017F168(entry->Unknown08);
            func_001A94A0();
            break;
        case 10:
            D_00337C58->Unknown730->func_0017F1A0(entry->Unknown08 != 0);
            func_001A94A0();
            break;
        case 11:
        case 12: {
            int view = 0;
            if (entry->Unknown00 == 12) {
                view = 1;
            }
            func_00181470(view)->func_00173E70(!(held & 0x80004));
            func_00181470(view)->func_00177078();
            entry->Unknown08 = func_00181470(view)->func_00173E08();
            if (entry->Unknown00 == 11) {
                D_0032B390.Options.Unknown16A0[0] = entry->Unknown08;
            } else if (entry->Unknown00 == 12) {
                D_0032B390.Options.Unknown16A0[1] = entry->Unknown08;
            }
            func_001A94A0();
            break;
        }
        default:
            func_001A94A0();
            break;
        }
    } else if (pressed & 0x20001) {
        func_001A9490();
        page->Unknown014--;
        if (page->Unknown014 < 0) {
            page->Unknown014 = page->Unknown018 - 1;
        }
    } else if (pressed & 0x40002) {
        func_001A9490();
        page->Unknown014++;
        if (page->Unknown014 == page->Unknown018) {
            page->Unknown014 = 0;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001ADEA0__17cCountdownOverlayi);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cCountdownOverlay::func_001B7188(int arg)
{
    Unknown2C = 90;
    float time = D_00337C58->Unknown730->Unknown1C->Unknown08 * (1.0f / 60.0f);
    int count = -static_cast<int>(time);
    Unknown30 = count + 1;
    Unknown34 = 1.0f - time - count;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001ADF00__17cCountdownOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cCountdownOverlay::func_001B4168()
{
    if (D_00337C58->Unknown730->Unknown38->func_001A3260()) {
        return;
    }
    cAI* ai = D_00337C58->Unknown730->Unknown1C;
    if (ai->CurrentAIState == AIS_Countdown) {
        float time = ai->Unknown08 * (1.0f / 60.0f);
        int count = -static_cast<int>(time);
        Unknown30 = count + 1;
        Unknown34 = 1.0f - time - count;
    } else {
        Unknown2C--;
        if (Unknown2C < 0) {
            D_00337C58->Unknown730->Unknown38->func_001A32C8(4, -1);
        } else {
            Unknown30 = 0;
            Unknown34 = 1.0f - Unknown2C / 90.0f;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001ADFF0__17cCountdownOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cCountdownOverlay::func_001B7198()
{
    if (D_00337C58->Unknown730->Unknown38->func_001A3260()) {
        return;
    }
    if (func_0017F158(D_00337C58->Unknown730) == 2) {
        return;
    }
    D_00337C58->Unknown724->func_001E9458(0x13);
    if (Unknown30 == 0) {
        float alpha = 1.0f;
        if (Unknown34 > 0.5f) {
            alpha = 2.0f - (Unknown34 + Unknown34);
        }
        D_00337FE8.Colour.A = alpha;
        D_00337FE8.Colour.R = 0.2f;
        D_00337FE8.Colour.G = 1.0f;
        D_00337FE8.Colour.B = 0.2f;
        float y = 215.0f - (Unknown34 - 1.0f) * 13.0f;
        float scale = Unknown34 * 3.5f;
        Unknown08->func_0019D770(scale, 320.0f, y, appText(0xEAF));
    } else {
        D_00337FE8.Colour.A = 1.0f;
        D_00337FE8.Colour.R = 0.2f;
        D_00337FE8.Colour.G = 1.0f;
        D_00337FE8.Colour.B = 0.2f;
        func_001A8E10(this, Unknown30, 0x60, 320.0f, 215.0f, Unknown34, 0.0f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AE128__20cPopAsyncLoadOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cPopAsyncLoadOverlay::func_001B4168()
{
    Unknown2C++;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AE138);

INCLUDE_ASM("ui/overlayman", func_001AE238);

INCLUDE_ASM("ui/overlayman", func_001AE280);

INCLUDE_ASM("ui/overlayman", func_001AE338);

INCLUDE_ASM("ui/overlayman", func_001AE3C8);

INCLUDE_ASM("ui/overlayman", func_001AE428__17cPopFinishOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cPopFinishOverlay::func_001B4168()
{
    if (D_00337C58->Unknown730->Unknown38->func_001A3260()) {
        return;
    }
    for (int i = 0; i < 2; i++) {
        if (Entries[i].Unknown08) {
            Entries[i].Unknown04--;
            if (Entries[i].Unknown04 == 0) {
                Entries[i].Unknown08 = false;
                Entries[i].Unknown00 = false;
                Entries[i].Unknown0C = false;
                Entries[i].Unknown16[0] = 0;
                switch (D_0032B390.Roster.Unknown320) {
                case 3:
                case 5: {
                    cBoarder* boarder = reinterpret_cast<cBoarder*>(D_00337C58->Unknown730->func_00181D40(i)->Unknown14);
                    int score = boarder->Unknown5820.Unknown74.Unknown7C;
                    if (!(static_cast<float>(boarder->Unknown418) <= 0.0f)) {
                        func_0017CE70(Entries[i].Unknown16, "%d", score);
                        const tAIUnknownRoster* roster = D_0032B390.getRoster();
                        if (roster->Count < 2) {
                            switch (func_0016BAA8(score, roster->Unknown31C)) {
                            case 0:
                                Entries[i].Unknown14[0] = '1';
                                Entries[i].Unknown10 = 0x29;
                                Entries[i].Unknown00 = true;
                                break;
                            case 1:
                                Entries[i].Unknown14[0] = '2';
                                Entries[i].Unknown10 = 0x28;
                                Entries[i].Unknown00 = true;
                                break;
                            case 2:
                                Entries[i].Unknown14[0] = '3';
                                Entries[i].Unknown10 = 0x27;
                                Entries[i].Unknown00 = true;
                                break;
                            default:
                                Entries[i].Unknown14[0] = 0;
                                Entries[i].Unknown10 = -1;
                                break;
                            }
                        }
                    }
                    break;
                }
                case 9: {
                    cBoarder* boarder = reinterpret_cast<cBoarder*>(D_00337C58->Unknown730->func_00181D40(i)->Unknown14);
                    Entries[i].Unknown00 = true;
                    func_001A2650(boarder->func_0011F2A0(), Entries[i].Unknown16);
                    break;
                }
                case 2:
                case 4: {
                    if (D_0032B390.Roster.Unknown320 == 2 || (D_0032B390.Roster.Unknown320 == 4 && D_0032B390.func_001635B0() == 2)) {
                        Entries[i].Unknown00 = true;
                    }
                    cBoarder* boarder = reinterpret_cast<cBoarder*>(D_00337C58->Unknown730->func_00181D40(i)->Unknown14);
                    int place = boarder->Unknown110;
                    int medal = func_0016BB58(place);
                    Entries[i].Unknown14[0] = place + '1';
                    switch (medal) {
                    case 0:
                        Entries[i].Unknown10 = 0x29;
                        break;
                    case 1:
                        Entries[i].Unknown10 = 0x28;
                        break;
                    case 2:
                        Entries[i].Unknown10 = 0x27;
                        break;
                    default:
                        Entries[i].Unknown10 = -1;
                        break;
                    }
                    func_001A2650(boarder->func_0011F2A0(), Entries[i].Unknown16);
                    break;
                }
                case 7:
                    Entries[i].Unknown00 = false;
                    Entries[i].Unknown0C = true;
                    break;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AE770);

INCLUDE_ASM("ui/overlayman", func_001AE918);

INCLUDE_ASM("ui/overlayman", func_001AEA08__17cBlackFadeOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Darkens or lightens the view while its rider asks for it, in a replay only for the riders the replay has.
void cBlackFadeOverlay::func_001B7198()
{
    cGame* game = D_00337C58->Unknown730;
    tGameView& view = game->Views[game->CurrentView];
    cBoarder* rider = reinterpret_cast<cBoarder*>(view.Unknown14);
    if (rider->Unknown44C > 0.0f) {
        cReplay* replay = game->Unknown40;
        if (!replay || !replay->isPlayback() || replay->func_00193CE0(rider)) {
            cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
            graphics->func_001E9458(0xB);
            graphics->SetTexture(-1, 0);
            graphics->func_001E9418(3);
            D_00337FE8.Colour.A = rider->Unknown44C;
            D_00337FE8.Colour.R = 1.0f;
            D_00337FE8.Colour.G = 1.0f;
            D_00337FE8.Colour.B = 1.0f;
            graphics->func_001E94E8(0);
            D_00337FE8.func_0019B108(0.0f, 0.0f, 640.0f, 480.0f);
            graphics->func_001E94E8(1);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __19cRaceResultsOverlayi);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
cRaceResultsOverlay::cRaceResultsOverlay()
{
    D_003384B0[0] = appText(0xE52);
    D_003384B0[1] = appText(0xE55);
    D_003384B0[2] = appText(0xE42);
    for (int i = 0; i < 4; i++) {
        MEM_fill(D_003382D0[i].Unknown08, 0, sizeof D_003382D0[i].Unknown08);
        D_003382D0[i].Unknown00 = i;
    }
    Unknown44 = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AED00__19cRaceResultsOverlayi);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cRaceResultsOverlay::func_001B7188(int arg)
{
    cSaveOverlay::func_001B7188(arg);
    func_001AB4F8();
    MEM_fill(Unknown20, 0, sizeof(Unknown20));
    UnknownE8 = 0;
    int i;
    for (i = 0; i < 4; i++) {
        MEM_fill(D_003382D0[i].Unknown08, 0, sizeof(D_003382D0[i].Unknown08));
        UnknownD0[i] = -1;
        D_003382D0[i].Unknown04 = 0;
    }
    int mode = D_0032B390.Roster.Unknown320;
    cResultsOverlay::Unknown38 = 0;
    cResultsOverlay::Unknown34 = 0;
    Unknown10 = 0;
    Unknown08 = 0;
    Unknown0C = 0;
    if (mode == 4) {
        Unknown08 = D_0032B390.func_001618C0();
    } else {
        Unknown0C = D_0032B390.func_001618E0();
    }
    Unknown1C = 3;
    UnknownC8 = false;
    UnknownC4 = 0;
    for (i = 0; i < 16; i++) {
        D_00338510[i] = kResultsColourNone;
    }
    for (i = 0; i < 8; i++) {
        D_003384F0[i] = kResultsColourNone;
    }
    switch (D_0032B390.Roster.Unknown320) {
    case 4:
        func_001AF950();
        break;
    case 2:
    case 9:
        func_001B0188();
        break;
    case 7:
        func_001B07F8();
        break;
    case 3:
    case 5:
        func_001AFC30();
        break;
    case 1:
        func_001B16F0();
        break;
    case 6:
        func_001B09B8();
        break;
    }
    Unknown10 = cResultsOverlay::Unknown34;
    Unknown430 = 0;
    D_00343050->func_00231C50();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AEEE8);

INCLUDE_ASM("ui/overlayman", func_001AF5F0);

INCLUDE_ASM("ui/overlayman", func_001AF8E8);

INCLUDE_ASM("ui/overlayman", func_001AFC30__19cRaceResultsOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// 85.1%, see doc/problematic_functions.md
void cRaceResultsOverlay::func_001AFC30()
{
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    cResultsOverlay::Unknown44 = 0;
    UnknownC8 = true;
    Unknown14 = 363.0f;
    Unknown18 = 320.0f;
    int i;
    for (i = 0; i < 16; i++) {
        D_00338510[i] = kResultsColourNone;
    }
    for (i = 0; i < 8; i++) {
        D_003384F0[i] = kResultsColourNone;
    }
    if (Unknown0C) {
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0x18D));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(1, appText(0x190));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(4, appText(0x193));
        cResultsOverlay::Unknown34++;
    } else if (roster->Unknown320 == 3) {
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0xDB5));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(2, appText(0x191));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(1, appText(0x190));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(4, appText(0x193));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(3, appText(0x18E));
        cResultsOverlay::Unknown34++;
    } else {
        if (D_0032B390.func_00164368(D_0032B390.func_00166580(0)) > 0) {
            cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0x18D));
            cResultsOverlay::Unknown34++;
        } else {
            cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0xDB5));
            cResultsOverlay::Unknown34++;
            cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(2, appText(0x191));
            cResultsOverlay::Unknown34++;
        }
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(1, appText(0x190));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(4, appText(0x193));
        cResultsOverlay::Unknown34++;
    }
    for (i = 0; i < roster->Count; i++) {
        const tAIUnknown3294& stats = D_0032B390.Unknown3264.Unknown30[roster->Entries[D_0032B390.func_00166598(i)].Index];
        gGenTrickName(D_003382D0[i].Unknown08, &stats.Unknown74);
    }
    cResultsOverlay::Unknown08 = roster->Count * 3;
    func_001BFB10(appText(0xE56));
    if (roster->Count == 1) {
        Unknown1C = func_0016BAA8(D_0032B390.Unknown3264.Unknown30[0].Unknown7C, roster->Unknown31C);
        if (roster->Unknown320 == 5) {
            func_001B0AA8();
        }
        func_001AB478(140.0f, 3.0f);
        func_001B6EE8(0, 191.0f);
    } else {
        int best = -1;
        func_001AB478(140.0f, 3.0f);
        func_001B6EE8(0, 20.0f);
        for (i = 0; i < roster->Count; i++) {
            const tAIUnknown3294& stats = D_0032B390.Unknown3264.Unknown30[roster->Entries[D_0032B390.func_00166598(i)].Index];
            if (stats.Unknown7C > best) {
                UnknownD0[0] = i;
                UnknownE8 = 1;
                best = stats.Unknown7C;
            } else if (stats.Unknown7C == best) {
                UnknownD0[UnknownE8] = i;
                UnknownE8++;
            }
        }
        if (UnknownE8 == roster->Count) {
            UnknownE8 = 0;
        } else {
            for (i = 0; i < UnknownE8; i++) {
                switch (UnknownD0[i]) {
                case 0:
                    D_003384F0[1] = kResultsColourYellow;
                    break;
                case 1:
                    D_003384F0[4] = kResultsColourYellow;
                    break;
                }
            }
        }
    }
    D_00338510[0] = kResultsColourYellow;
    D_003382D0[0].Unknown04 = 0;
    D_003382D0[1].Unknown04 = 3;
    cResultsOverlay::Unknown04 = func_001B0998(&D_003382D0[0]);
    if (D_0032B390.func_00164288() == 2) {
        func_001B0998(&D_003382D0[1]);
    }
    if (roster->Count == 1) {
        func_001B6EB8(0, 160.0f);
        func_001B6EB8(1, 90.0f);
        func_001B6EB8(2, 32.0f);
        func_001B6EB8(3, 160.0f);
        func_001B6EB8(4, 90.0f);
        func_001B6EB8(5, 32.0f);
        func_001B6EA0(0, kResultsAlignLeft);
        func_001B6EA0(1, kResultsAlignRight);
        func_001B6EA0(2, kResultsAlignRight);
        func_001B6EA0(3, kResultsAlignLeft);
        func_001B6EA0(4, kResultsAlignRight);
        func_001B6EA0(5, kResultsAlignRight);
    } else {
        func_001B6EB8(0, 140.0f);
        func_001B6EB8(1, 113.0f);
        func_001B6EB8(2, 32.0f);
        func_001B6EB8(3, 140.0f);
        func_001B6EB8(4, 113.0f);
        func_001B6EB8(5, 32.0f);
        func_001B6EA0(0, kResultsAlignLeft);
        func_001B6EA0(1, kResultsAlignRight);
        func_001B6EA0(2, kResultsAlignRight);
        func_001B6EA0(3, kResultsAlignLeft);
        func_001B6EA0(4, kResultsAlignRight);
        func_001B6EA0(5, kResultsAlignRight);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B0298);

INCLUDE_ASM("ui/overlayman", func_001B0688);

INCLUDE_ASM("ui/overlayman", func_001B09B8__19cRaceResultsOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cRaceResultsOverlay::func_001B09B8()
{
    Unknown44 = 0;
    func_001AB478(142.0f, 3.0f);
    func_001B6EE8(0, 131.0f);
    func_001B6EE8(1, 400.0f);
    func_001BFB10(appText(0xE47));
    cResultsOverlay::Unknown08 = 1;
    cResultsOverlay::Unknown04 = 0;
    cResultsOverlay::Unknown34 = 0;
    Entries[0].Set(2, appText(0x191));
    cResultsOverlay::Unknown34++;
    Entries[cResultsOverlay::Unknown34].Set(3, appText(0x18E));
    cResultsOverlay::Unknown34++;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B0AA8__19cRaceResultsOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Sets the text for the medal the rider has now against the one before the race (Unknown1C).
void cRaceResultsOverlay::func_001B0AA8()
{
    const unsigned short* better = appText(0x248);
    const unsigned short* worse = appText(0x246);
    const unsigned short* best = appText(0x247);
    const unsigned short* none = appText(0x249);
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    int place = D_0032B390.func_00163E28(roster->Unknown320, roster->Unknown31C);
    if (place == 3) {
        func_0019A7F8(Unknown20, none);
    } else if (place < Unknown1C) {
        func_0019A7F8(Unknown20, better);
    } else if (Unknown1C == 0) {
        func_0019A7F8(Unknown20, best);
    } else {
        func_0019A7F8(Unknown20, worse);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B0C08);

INCLUDE_ASM("ui/overlayman", func_001B0FD0__19cRaceResultsOverlayP13tResultsRideriffff);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cRaceResultsOverlay::func_001B0FD0(tResultsRider* rider, int align, float x, float y, float width, float height)
{
    cUnknown195FF0 text;
    const unsigned short* title = appText(0x1F9);
    text.func_00196028(cScreenOverlay::Unknown04);
    text.func_00195EE8();
    text.func_001961F0(0.83f, 0.83f);
    if (D_00337C58->Unknown58 == kLanguageGerman && cResultsOverlay::Unknown48) {
        text.func_001961F0(0.747f, 0.747f);
    }
    float left;
    float titleLeft;
    if (align != 0) {
        if (align != 1) {
            titleLeft = x + width - cScreenOverlay::Unknown08->textExtent(title, 0, 0.66f);
            left = x;
            text.setAlign(2);
        }
    } else {
        left = x;
        text.setAlign(0);
        titleLeft = left;
    }
    float top = y + cScreenOverlay::Unknown08->MaxCharHeight * 0.66f + 6.0f;
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
    if (UnknownC8 && D_0032B390.Roster.Count == 1) {
        cScreenOverlay::Unknown08->func_0019D568(0.66f, titleLeft - 25.0f, y, title);
    } else {
        cScreenOverlay::Unknown08->func_0019D568(0.66f, titleLeft, y, title);
    }
    text.func_00196070(left, top, width, height);
    text.func_00196128(rider->Unknown08);
    text.func_00196218(0);
    text.func_001957D8(-1, 0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B11D8);

INCLUDE_ASM("ui/overlayman", func_001B1408__19cRaceResultsOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cRaceResultsOverlay::func_001B4168()
{
    cResultsOverlay::func_001B4168();
    if (D_00337C58->Unknown730->Unknown1C->Unknown4F8) {
        cResultsOverlay::Unknown34 = 0;
    } else {
        cResultsOverlay::Unknown34 = Unknown10;
    }
    if (Unknown430 == 2) {
        update();
        if (isManagerDone()) {
            if (isManagerSaved()) {
                D_0032B390.func_00161A98();
                D_0032B390.func_00161840();
                D_0032B390.Unknown3260 = 2;
                D_00337C58->Unknown730->Unknown54 = 1;
            } else {
                Unknown430 = 0;
            }
            ManagerLoseState();
            return;
        }
    } else if (Unknown328[0] != 0) {
        int result = func_001AAD78(-1);
        if (result == 0 || (result == 3 && Unknown430 != 1)) {
            cResultsOverlay::Unknown38 = 0;
            return;
        }
        if (result == 2) {
            Unknown430 = 0;
            cResultsOverlay::Unknown38 = 0;
            return;
        }
        if (result == 1 && Unknown430 == 1) {
            Unknown430 = 2;
            Unknown434 = 0x1C4;
            ManagerGainState();
            writeSetSize(0x27D4);
            writeSetFileType(1);
            ManagerStart();
            return;
        }
        D_0032B390.func_00161A98();
        D_0032B390.func_00161840();
        D_0032B390.Unknown3260 = 2;
        D_00337C58->Unknown730->Unknown54 = 1;
    } else {
        int buttons = func_001A94B0(-1);
        if (buttons == 0 || cResultsOverlay::Unknown34 <= 0) {
            return;
        }
        if (buttons & 0x800) {
            func_001A94A0();
            switch (Entries[cResultsOverlay::Unknown38].Unknown00) {
            case 0:
                D_00337C58->Unknown730->Unknown38->func_001A32C8(1, -1);
                if (D_0032B390.Roster.Unknown320 == 1) {
                    D_0032B390.Unknown3818 = kGameMode1;
                    D_0032B390.Unknown381C = D_0032B390.func_00164288();
                    D_00337C58->Unknown730->Unknown38->func_001A3790()->func_001BDD88(true);
                    D_00337C58->Unknown730->Unknown38->func_001A32B0(0x10, -1);
                } else if (D_0032B390.Roster.Unknown320 == 5) {
                    if (D_0032B390.func_00164368(D_0032B390.func_00166580(0)) > 0) {
                        D_00337C58->Unknown730->Unknown38->func_001A7CE8()->func_001BDA30(false);
                        D_00337C58->Unknown730->Unknown38->func_001A3790()->func_001BDD88(false);
                        D_00337C58->Unknown730->Unknown38->func_001A32B0(0xF, -1);
                    } else {
                        D_00337C58->Unknown730->Unknown38->func_001A7CE8()->func_001BDA30(true);
                        D_00337C58->Unknown730->Unknown38->func_001A3790()->func_001BDD88(false);
                        D_00337C58->Unknown730->Unknown38->func_001A32B0(0x11, -1);
                    }
                } else if (D_0032B390.Roster.Unknown320 == 4) {
                    if (D_0032B390.func_001635B0() == 2) {
                        if (D_0032B390.func_00164368(D_0032B390.func_00166580(0)) > 0) {
                            D_00337C58->Unknown730->Unknown38->func_001A3790()->func_001BDD88(false);
                            D_00337C58->Unknown730->Unknown38->func_001A7CE8()->func_001BDA30(false);
                            D_00337C58->Unknown730->Unknown38->func_001A32B0(0xF, -1);
                        } else {
                            D_00337C58->Unknown730->Unknown38->func_001A7CE8()->func_001BDA30(true);
                            D_00337C58->Unknown730->Unknown38->func_001A3790()->func_001BDD88(false);
                            D_00337C58->Unknown730->Unknown38->func_001A32B0(0x11, -1);
                        }
                    } else {
                        D_00337C58->Unknown730->Unknown1C->func_00113BB0();
                    }
                } else {
                    D_00337C58->Unknown730->Unknown38->func_001A7CE8()->func_001BDA30(true);
                    D_00337C58->Unknown730->Unknown38->func_001A3790()->func_001BDD88(false);
                    D_00337C58->Unknown730->Unknown38->func_001A32B0(0x11, -1);
                }
                break;
            case 1:
                D_00337C58->Unknown730->Unknown1C->func_00113BE0();
                break;
            case 2:
                D_00337C58->Unknown730->Unknown1C->func_00113BC0();
                break;
            case 5:
                D_00337C58->Unknown730->Unknown1C->func_00113BD0();
                break;
            case 3:
                if (D_0032B390.func_00161928()) {
                    Unknown430 = 1;
                    cSaveOverlay::func_001A9E20(appText(0x1BC), 0, appText(0x1D6), appText(0x188), appText(0x154));
                } else {
                    Unknown430 = 0;
                    cSaveOverlay::func_001A9E20(appText(0x146), 0, appText(0x1D6), 0, appText(0x188));
                }
                break;
            case 4:
                D_00337C58->Unknown730->Unknown38->func_001A32C8(1, -1);
                D_00337C58->Unknown730->Unknown38->func_001A32B0(0xB, -1);
                break;
            }
        } else if (buttons & 0x20001) {
            func_001A9490();
            cResultsOverlay::Unknown38--;
            if (cResultsOverlay::Unknown38 < 0) {
                cResultsOverlay::Unknown38 = cResultsOverlay::Unknown34 - 1;
            }
        } else if (buttons & 0x40002) {
            func_001A9490();
            cResultsOverlay::Unknown38 = (cResultsOverlay::Unknown38 + 1) % cResultsOverlay::Unknown34;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B17A0__20cViewHiScoresOverlayi);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cViewHiScoresOverlay::func_001B7188(int arg)
{
    cBackdropOverlay::func_001B7188(arg);
    func_001AB4F8();
    cResultsOverlay::Unknown38 = 0;
    cResultsOverlay::Unknown34 = 0;
    func_001AB478(static_cast<tOverlayPicture*>(func_001C0020(0x37))->Unknown08 + 10.0f + 7.0f + 23.0f + 39.0f, 3.0f);
    D_00338598[0] = 131.0f;
    D_00338598[1] = 214.0f;
    D_00338598[2] = 342.0f;
    D_00338598[3] = 415.0f;
    D_00338598[4] = 505.0f;
    D_003384D0[0] = kResultsAlignLeft;
    D_003384D0[1] = kResultsAlignLeft;
    D_003384D0[2] = kResultsAlignLeft;
    D_003384D0[3] = kResultsAlignRight;
    for (int i = 0; i < 16; i++) {
        D_00338510[i] = kResultsColourNone;
    }
    for (int i = 0; i < 8; i++) {
        D_003384F0[i] = kResultsColourNone;
    }
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if (roster->Unknown320 != 7) {
        func_001BFAB0(0, appText(0xE5F));
        func_001BFAB0(1, appText(0xE5D));
        func_001BFAB0(2, appText(0x1CD));
        func_001BFAB0(3, appText(0xE61));
    }
    int mode = roster->Unknown320;
    cResultsOverlay::Unknown08 = 4;
    tAIUnknownCoursePart* part = 0;
    switch (mode) {
    case 3:
    case 5:
        part = D_0032B390.func_00163468(1, D_0032B390.Roster.Unknown31C);
        func_0017CE38(D_0033C9C0, D_003384C0[1], part->Count);
        break;
    case 2:
    case 4:
    case 9:
        part = D_0032B390.func_00163468(0, D_0032B390.Roster.Unknown31C);
        func_0017CE38(D_0033C9C0, D_003384C0[0], part->Count);
        break;
    }
    cResultsOverlay::Unknown04 = part->Count;
    if (part->Unknown6C) {
        func_001BFAB0(3, appText(0xE61));
    } else {
        func_001BFAB0(3, appText(0xE5E));
    }
    for (int i = 0; i < 8; i++) {
        D_003384F0[i] = kResultsColourNone;
    }
    for (int i = 0; i < part->Count; i++) {
        tAIUnknownCourseEntry* entry = &part->Entries[i];
        D_00338510[i] = kResultsColourNone;
        func_001BFA08(0, i, i + 1);
        func_001BFA50(1, i, entry->Unknown00);
        func_001BFA50(2, i, (D_00331EA8 + entry->Unknown0C)->Unknown04);
        if (part->Unknown6C) {
            func_001A2650(entry->Unknown10, func_001BFA70(3, i));
        } else {
            func_001BFA08(3, i, entry->Unknown10);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B1B50);

INCLUDE_ASM("ui/overlayman", func_001B1B58__20cViewHiScoresOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cViewHiScoresOverlay::func_001B4168()
{
    cResultsOverlay::func_001B4168();
    int buttons = func_001A94B0(-1);
    if (buttons != 0 && (buttons & 0x20) != 0) {
        func_001A94A0();
        D_00337C58->Unknown730->Unknown38->func_001A32C8(0xB, -1);
        D_00337C58->Unknown730->Unknown38->func_001A32B0(1, -1);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __16cNextRaceOverlayi);
#ifdef SKIP_ASM
cNextRaceOverlay::cNextRaceOverlay()
{
    D_00338290[0] = appText(0xE4B);
    D_00338290[1] = appText(0xE4C);
    D_00338290[2] = appText(0xE4A);
    Unknown1D8 = 0;
    for (int i = 0; i < 3; i++) {
        func_0019A830(Unknown118[i], "No points");
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B1E18__16cNextRaceOverlayi);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cNextRaceOverlay::func_001B7188(int arg)
{
    cBackdropOverlay::func_001B7188(arg);
    func_001AB4F8();
    cResultsOverlay::Unknown38 = 0;
    cResultsOverlay::Unknown34 = 0;
    Entries[0].Set(0, appText(0x18D));
    for (int i = 0; i < 16; i++) {
        D_00338510[i] = kResultsColourNone;
    }
    for (int i = 0; i < 8; i++) {
        D_003384F0[i] = kResultsColourNone;
    }
    Unknown1D8 = 0;
    switch (D_0032B390.Roster.Unknown320) {
    case 2:
    case 4:
    case 9:
        func_001B1F60();
        break;
    case 3:
    case 5:
        func_001B2100();
        break;
    case 7:
        func_001B4890();
        break;
    }
    D_00343050->func_00231FF8();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B1F60__16cNextRaceOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// 99.1%, see doc/problematic_functions.md
void cNextRaceOverlay::func_001B1F60()
{
    if (D_0032B390.func_00164288() == 1) {
        func_001AB478(137.0f, 23.0f);
        func_001B6EE8(0, 131.0f);
        func_001B6EE8(1, 259.0f);
        func_001B6EE8(2, 434.0f);
        func_001B6EA0(0, kResultsAlignLeft);
        func_001B6EA0(1, kResultsAlignLeft);
        Unknown08 = 2;
    } else {
        func_001AB478(142.0f, 29.0f);
        func_001B6EE8(0, 116.0f);
        func_001B6EE8(1, 244.0f);
        func_001B6EE8(2, 419.0f);
        func_001B6EE8(3, 594.0f);
        func_001B6EA0(0, kResultsAlignLeft);
        func_001B6EA0(1, kResultsAlignLeft);
        func_001B6EA0(2, kResultsAlignLeft);
        Unknown08 = 3;
    }
    Unknown054[0] = 0;
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if (roster->Unknown320 == 2 || roster->Unknown320 == 9) {
        func_001BFB10(appText(0x207));
        Unknown114 = appText(0x1C5);
    } else {
        int index = D_0032B390.func_001635B0();
        func_001BFB10(D_00338290[index]);
        Unknown114 = appText(D_00390838[index]);
    }
    int line = 0;
    Unknown04 = roster->Count - D_0032B390.func_00164288();
    for (int i = 0; i < roster->Count; i++) {
        if (roster->Entries[i].Unknown65 == -1) {
            func_001BFA50(0, line, roster->Entries[i].Name);
            D_00338510[line] = kResultsColourNone;
            line++;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B2100__16cNextRaceOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cNextRaceOverlay::func_001B2100()
{
    const char* points[3];
    char text[0x10];
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    func_001B6EE8(0, 131.0f);
    func_001B6EE8(1, 410.0f);
    Unknown08 = 1;
    Unknown04 = 0;
    tAIUnknownCourseEntry* entry = D_0032B390.func_00163468(1, roster->Unknown31C)->Entries;
    func_0017CE38(Unknown054, appText(0xE3F), entry->Unknown10);
    Unknown1D8 = 1;
    Unknown1DC = 50.0f;
    if (roster->Unknown320 == 3) {
        func_001BFB10(appText(0xE67));
        if (D_0032B390.Roster.Count == 1) {
            Unknown114 = appText(0x1C6);
        } else {
            Unknown114 = appText(0x1C7);
            Unknown1D8 = 0;
            Unknown1DC = 148.0f;
        }
    } else {
        func_001BFB10(appText(0xE6E));
        Unknown114 = appText(0x1D4);
    }
    tAIUnknownRoster* roster2 = D_0032B390.getRoster();
    int course = roster2->Unknown31C;
    const unsigned short* format = appText(0x185);
    if (roster2->Unknown320 == 3 && roster2->Unknown31C == 6) {
        sprintf(text, "%d", 800000);
        func_0017CE38(Unknown118[0], format, text);
        sprintf(text, "%d", 500000);
        func_0017CE38(Unknown118[1], format, text);
        sprintf(text, "%d", 250000);
        func_0017CE38(Unknown118[2], format, text);
    } else {
        if (course == 0) {
            points[0] = "55000";
            points[1] = "40000";
            points[2] = "25000";
        }
        if (course == 1) {
            points[0] = "95000";
            points[1] = "65000";
            points[2] = "35000";
        }
        if (course == 2) {
            points[0] = "225000";
            points[1] = "150000";
            points[2] = "75000";
        }
        if (course == 3) {
            points[0] = "225000";
            points[1] = "150000";
            points[2] = "75000";
        }
        if (course == 4) {
            points[0] = "275000";
            points[1] = "175000";
            points[2] = "125000";
        }
        if (course == 8) {
            points[0] = "350000";
            points[1] = "225000";
            points[2] = "100000";
        }
        if (course == 5) {
            points[0] = "175000";
            points[1] = "115000";
            points[2] = "75000";
        }
        if (course == 11) {
            points[0] = "500000";
            points[1] = "300000";
            points[2] = "150000";
        }
        for (int i = 0; i < 3; i++) {
            func_0017CE38(Unknown118[i], format, points[i]);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B2420);

INCLUDE_ASM("ui/overlayman", func_001B25C8);

INCLUDE_ASM("ui/overlayman", func_001B2848__16cNextRaceOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cNextRaceOverlay::func_001B4168()
{
    cResultsOverlay::func_001B4168();
    if (D_00337C58->Unknown730->Unknown1C->Unknown4F8 == 0) {
        Unknown34 = 1;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B2888);

INCLUDE_ASM("ui/overlayman", func_001B2B28);

INCLUDE_ASM("ui/overlayman", func_001B3170);

INCLUDE_ASM("ui/overlayman", func_001B3278);

INCLUDE_ASM("ui/overlayman", func_001B3710__16cUnlockedOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cUnlockedOverlay::func_001B4168()
{
    cResultsOverlay::func_001B4168();
    if (D_00337C58->Unknown730->Unknown1C->Unknown4F8 == 0) {
        Unknown34 = 1;
    }
    int buttons = func_001A94B0(-1);
    if (buttons != 0 && (buttons & 0x800) != 0) {
        func_001A94A0();
        if (Entries[Unknown38].Unknown00 == 0) {
            D_00337C58->Unknown730->Unknown38->func_001A32C8(0xD, -1);
            D_00337C58->Unknown730->Unknown38->func_001A32B0(1, -1);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __21cHiScoreRecordOverlayi);
#ifdef SKIP_ASM
// 71.8%, see doc/problematic_functions.md
cHiScoreRecordOverlay::cHiScoreRecordOverlay()
{
    MEM_fill(D_003382A0, 0, sizeof(D_003382A0));
    strncpy(D_003382A0[0], "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890 !()de", sizeof(D_003382A0));
    cResultsOverlay::Unknown44 = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B39D0__21cHiScoreRecordOverlayi);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// 99.6%, see doc/problematic_functions.md
void cHiScoreRecordOverlay::func_001B7188(int arg)
{
    cBackdropOverlay::func_001B7188(arg);
    func_001AB4F8();
    func_001AB478(static_cast<tOverlayPicture*>(func_001C0020(0x37))->Unknown08 + 10.0f + 7.0f + 23.0f + 39.0f, 3.0f);
    D_003384D0[0] = kResultsAlignLeft;
    D_00338598[0] = 131.0f;
    D_003384D0[1] = kResultsAlignLeft;
    D_00338598[1] = 214.0f;
    D_003384D0[2] = kResultsAlignLeft;
    D_00338598[2] = 342.0f;
    D_003384D0[3] = kResultsAlignRight;
    D_00338598[3] = 415.0f;
    D_00338598[4] = 505.0f;
    cResultsOverlay::Unknown08 = 4;
    Unknown114 = true;
    cResultsOverlay::Unknown38 = 0;
    cResultsOverlay::Unknown34 = 0;
    for (int i = 0; i < 16; i++) {
        D_00338510[i] = kResultsColourNone;
    }
    for (int i = 0; i < 8; i++) {
        D_003384F0[i] = kResultsColourNone;
    }
    MEM_fill(Unknown064, 0, 0xB);
    tAIUnknownCoursePart* part = 0;
    switch (D_0032B390.Roster.Unknown320) {
    case 3:
    case 5:
        part = D_0032B390.func_00163468(1, D_0032B390.Roster.Unknown31C);
        func_0017CE38(D_0033C9C0, D_003384C0[1], part->Count);
        break;
    case 2:
    case 4:
    case 9:
        part = D_0032B390.func_00163468(0, D_0032B390.Roster.Unknown31C);
        func_0017CE38(D_0033C9C0, D_003384C0[0], part->Count);
        break;
    case 7:
        part = D_0032B390.func_00163468(2, D_0032B390.Roster.Unknown31C);
        func_0019A7F8(D_0033C9C0, appText(0xEA1));
        break;
    }
    cResultsOverlay::Unknown04 = part->Count;
    if (D_0032B390.Roster.Unknown320 != 7) {
        func_001BFAB0(0, appText(0xE5F));
        func_001BFAB0(1, appText(0xE5D));
        func_001BFAB0(2, appText(0x1CD));
        func_001BFAB0(3, appText(0xE5E));
    }
    Unknown110 = 0;
    func_001B4580();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B3BF8);

INCLUDE_ASM("ui/overlayman", func_001B3E60);

INCLUDE_ASM("ui/overlayman", func_001B4168__21cHiScoreRecordOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cHiScoreRecordOverlay::func_001B4168()
{
    cResultsOverlay::func_001B4168();
    int buttons = func_001A94B0(D_00337C58->Unknown730->Unknown38->Unknown0C);
    if (buttons == 0) {
        return;
    }
    if (buttons & 0x20001) {
        func_001A9490();
        Unknown058--;
        if (Unknown058 < 0) {
            Unknown058 = 2;
        }
        while (D_003382A0[Unknown058][Unknown05C] == 0) {
            Unknown058--;
        }
    }
    if (buttons & 0x40002) {
        func_001A9490();
        Unknown058 = (Unknown058 + 1) % 3;
        while (D_003382A0[Unknown058][Unknown05C] == 0) {
            Unknown058 = (Unknown058 + 1) % 3;
        }
    }
    if (buttons & 0x100008) {
        func_001A9490();
        Unknown05C--;
        if (Unknown05C < 0) {
            Unknown05C = 13;
        }
        while (D_003382A0[Unknown058][Unknown05C] == 0) {
            Unknown05C--;
        }
    }
    if (buttons & 0x80004) {
        func_001A9490();
        Unknown05C = (Unknown05C + 1) % 14;
        while (D_003382A0[Unknown058][Unknown05C] == 0) {
            Unknown05C = (Unknown05C + 1) % 14;
        }
    }
    if (buttons & 0x800) {
        char character = D_003382A0[Unknown058][Unknown05C];
        func_001A94A0();
        if (character == 0x64) {
            func_001A9498();
            if (Unknown114) {
                Unknown114 = false;
            }
            if (Unknown060 > 0) {
                Unknown060--;
                Unknown064[Unknown060] = 0;
            }
        } else if (character == 0x65) {
            Unknown114 = true;
            if (func_001B4580() == 0) {
                int unlocked = 0;
                int count = D_003353F8;
                const tAIUnknown335400* entries = D_00335400;
                for (int i = 0; i < count; i++) {
                    if (entries[i].Unknown04 != 7) {
                        unlocked++;
                    }
                }
                D_00337C58->Unknown730->Unknown38->func_001A32C8(2, -1);
                if (unlocked != 0) {
                    D_00337C58->Unknown730->Unknown38->func_001A32B0(0xD, -1);
                } else {
                    D_00337C58->Unknown730->Unknown38->func_001A32B0(1, -1);
                }
            }
        } else {
            if (Unknown114) {
                Unknown114 = false;
                MEM_fill(Unknown064, 0, 0xB);
                Unknown060 = 0;
            }
            if (Unknown060 < 9) {
                Unknown064[Unknown060] = character;
                Unknown060++;
            } else {
                Unknown064[Unknown060 - 1] = character;
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B4580__21cHiScoreRecordOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// 90.4%, see doc/problematic_functions.md
int cHiScoreRecordOverlay::func_001B4580()
{
    tHiScoreRecord* record = &D_0032ECA0[Unknown110];
    tAIUnknownCoursePart* part = record->Unknown08;
    tAIUnknownTable* table = &D_0032B390;
    if (Unknown110 > 0) {
        const char* name = table->func_00164968(D_00337C58->Unknown730->Unknown38->Unknown0C, Unknown064);
        libc__strcpy_newlib_(Unknown064, name);
        libc__strcpy_newlib_(D_0032ECA0[Unknown110 - 1].Unknown0C->Unknown00, name);
    }
    int mode = table->Roster.Unknown320;
    if (record->Unknown00 < 0) {
        return 0;
    }
    MEM_fill(D_003385C0, 0, sizeof(D_003385C0));
    D_00337C58->Unknown730->Unknown38->func_001A32E0(record->Unknown00);
    for (int i = 0; i < record->Unknown08->Count; i++) {
        tAIUnknownCourseEntry* entry = &part->Entries[i];
        func_001BFA08(0, i, i + 1);
        if (entry == record->Unknown0C) {
            D_00338510[i] = kResultsColourWhite;
            Unknown054 = D_00338550[i];
            D_00343050->func_00232240(i);
            if (Unknown114) {
                libc__strcpy_newlib_(Unknown064, entry->Unknown00);
                func_0017CE38(Unknown070, appText(0x114), Unknown064);
            }
        } else {
            D_00338510[i] = kResultsColourNone;
            func_001BFA50(1, i, entry->Unknown00);
        }
        func_001BFA50(2, i, (D_00331EA8 + entry->Unknown0C)->Unknown04);
        if (record->Unknown08->Unknown6C) {
            func_001A2650(entry->Unknown10, D_003385C0[3][i]);
        } else {
            func_001BFA08(3, i, entry->Unknown10);
        }
        if (mode == 7) {
            func_001BFA50(0, i, "");
            func_001BFA50(1, i, "");
            func_001BFA50(2, i, "");
            func_001BFA50(3, i, "");
        }
    }
    if (record->Unknown08->Unknown6C) {
        func_001BFAB0(3, appText(0xE61));
    } else {
        func_001BFAB0(3, appText(0xE5E));
    }
    if (mode == 7) {
        func_001BFAC8(3, "");
    }
    Unknown058 = 2;
    Unknown05C = 0xD;
    Unknown060 = func_0025BCF8(Unknown064);
    Unknown110++;
    return 1;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B48B8);

INCLUDE_ASM("ui/overlayman", func_001B48D0__14cLessonOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cLessonOverlay::func_001B7198()
{
    D_00337C58->Unknown730->LessonMan->func_0014C098(this);
}

void cLessonControllerOverlay::func_001B7198()
{
}
#endif

INCLUDE_ASM("ui/overlayman", __12cSaveOverlayi);
#ifdef SKIP_ASM
cSaveOverlay::cSaveOverlay()
{
    Unknown434 = 0x1C2;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B49D0__12cSaveOverlayRC5tARGBffff);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cSaveOverlay::func_001B49D0(const tARGB& colour, float x, float y, float width, float height)
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9418(0);
    graphics->SetTexture(-1, 0);
    D_00337FE8.func_0014EEE8(colour);
    D_00337FE8.func_0019B108(x, y, width, height);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B4A78);

INCLUDE_ASM("ui/overlayman", func_001B4D90__12cSaveOverlay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cSaveOverlay::func_001B4D90()
{
    const unsigned short* message;
    if (mpMemCard->IsRemovable()) {
        message = func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x15E);
    } else {
        message = func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xDEB);
    }
    D_00337C58->Unknown724->func_001E9458(0x13);
    cUnknown195FF0 text;
    text.func_00196028(D_00337C58->Unknown60);
    text.setAlign(1);
    text.func_00196070(128.0f, 312.0f, 384.0f, 96.0f);
    text.func_00196088(message);
    text.Unknown3C = tVec4F(mFlash, 1.0f, 1.0f, 1.0f);
    text.func_001957D8(-1, 0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B4E90);

INCLUDE_ASM("ui/overlayman", func_001B5750__12cSaveOverlayPCUsT1T1i);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// 98.9%, see doc/problematic_functions.md
void cSaveOverlay::func_001B5750(const unsigned short* title, const unsigned short* yes, const unsigned short* no, int flag)
{
    func_001A9BB8(300.0f, 0x10);
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9458(0x12);
    cFont* font = D_00337C58->Unknown60;
    cUnknown195FF0 text;
    text.func_00196028(font);
    float textWidth = font->textExtent(title, 0, 1.0f);
    if (textWidth < 200.0f) {
        textWidth = 200.0f;
    } else if (textWidth > 384.0f) {
        if (textWidth > 512.0f) {
            textWidth = 384.0f;
        } else {
            textWidth = 320.0f;
        }
    }
    float width = 640.0f; // the text's width isn't used
    float centre = 320.0f;
    text.func_00196070(0.0f, 204.0f, width, 120.0f);
    if (title) {
        text.func_00196088(title);
        text.func_001961E8(text.Unknown14 + 4.0f);
    }
    text.setAlign(1);
    text.func_001964A0();
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    graphics->func_001E9458(0x13);
    graphics->func_001E9418(2);
    text.func_001957D8(-1, 0);
    int yesPicture;
    int noPicture;
    if (flag) {
        yesPicture = 0x74;
        noPicture = 0x73;
    } else {
        yesPicture = 0x73;
        noPicture = 0x74;
    }
    float y = 295.0f;
    float itemX;
    if (yes && no) {
        float noWidth = font->textExtent(no, 0, 1.0f);
        float right = width * 0.13f;
        float left = width * 0.27f;
        float x = centre - (centre + right + 24.0f + noWidth - (centre - left)) * 0.5f - (centre - left) + centre;
        itemX = x - left;
        func_001C0068(yesPicture, itemX, y, 0, 1.0f, 1.0f);
        D_00337FE8.Colour.A = 1.0f;
        D_00337FE8.Colour.R = 1.0f;
        D_00337FE8.Colour.G = 1.0f;
        D_00337FE8.Colour.B = 1.0f;
        font->func_0019D568(1.0f, itemX + 24.0f, 296.0f, yes);
        itemX = x + right;
        func_001C0068(noPicture, itemX, y, 0, 1.0f, 1.0f);
        D_00337FE8.Colour.A = 1.0f;
        D_00337FE8.Colour.R = 1.0f;
        D_00337FE8.Colour.G = 1.0f;
        D_00337FE8.Colour.B = 1.0f;
        font->func_0019D568(1.0f, itemX + 24.0f, 296.0f, no);
    } else if (yes || no) {
        const unsigned short* prompt = no;
        if (yes) {
            prompt = yes;
        }
        itemX = centre - (font->textExtent(prompt, 0, 1.0f) + 24.0f) * 0.5f;
        func_001C0068(yesPicture, itemX, y, 0, 1.0f, 1.0f);
        D_00337FE8.Colour.A = 1.0f;
        D_00337FE8.Colour.R = 1.0f;
        D_00337FE8.Colour.G = 1.0f;
        D_00337FE8.Colour.B = 1.0f;
        font->func_0019D568(1.0f, itemX + 24.0f, y + 1.0f, prompt);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B5BD8__12cSaveOverlayPCUs);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cSaveOverlay::func_001B5BD8(const unsigned short* message)
{
    float width = 0.0f;
    func_001A9BB8(300.0f, 0x10);
    D_00337C58->Unknown724->func_001E9458(0x12);
    cFont* font = D_00337C58->Unknown60;
    if (message) {
        width += font->textExtent(message, 0, 1.0f);
    }
    if (width < 200.0f) {
        width = 200.0f;
    } else if (width > 384.0f) {
        if (width > 512.0f) {
            width = 384.0f;
        } else {
            width = 320.0f;
        }
    }
    float height = font->MaxCharHeight;
    float boxWidth = width + 10.0f;
    float top = static_cast<int>(240.0f - height * 0.5f);
    float left = 320.0f - boxWidth * 0.5f;
    cUnknown195FF0 text;
    text.func_00196028(font);
    text.func_00196070(left, top, boxWidth, height);
    text.setAlign(1);
    if (message) {
        text.func_00196088(message);
        text.func_001961E8(text.Unknown14 + 4.0f);
    }
    text.func_001964A0();
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    text.func_001957D8(-1, 0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B5DE0);

INCLUDE_ASM("ui/overlayman", func_001B5EC8__14cUnknown337FE8RC5tARGB);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cUnknown337FE8::func_001B5EC8(const tARGB& colour)
{
    func_0014F5F0(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B5EE0);

INCLUDE_ASM("ui/overlayman", func_001B5F00);

INCLUDE_ASM("ui/overlayman", func_001B5F10);

INCLUDE_ASM("ui/overlayman", func_001B5F20);

INCLUDE_ASM("ui/overlayman", func_001B5F30);

INCLUDE_ASM("ui/overlayman", func_001B5F40);

INCLUDE_ASM("ui/overlayman", func_001B5F50);

INCLUDE_ASM("ui/overlayman", func_001B6060);

INCLUDE_ASM("ui/overlayman", func_001B60B8);

INCLUDE_ASM("ui/overlayman", _$_24cLessonControllerOverlay);

INCLUDE_ASM("ui/overlayman", __24cLessonControllerOverlay);

INCLUDE_ASM("ui/overlayman", _$_14cLessonOverlay);

INCLUDE_ASM("ui/overlayman", __14cLessonOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cBlackFadeOverlay);

INCLUDE_ASM("ui/overlayman", __17cBlackFadeOverlay);

INCLUDE_ASM("ui/overlayman", func_001B61D8__20cPopAsyncLoadOverlayi);

INCLUDE_ASM("ui/overlayman", _$_20cPopAsyncLoadOverlay);

INCLUDE_ASM("ui/overlayman", __20cPopAsyncLoadOverlay);

INCLUDE_ASM("ui/overlayman", func_001B6210__17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", func_001B6218__17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", __17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cCountdownOverlay);

INCLUDE_ASM("ui/overlayman", __17cCountdownOverlay);

INCLUDE_ASM("ui/overlayman", func_001B6280__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", callbackWriteEnd__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", callbackWriteUpdate__17cPauseMenuOverlayi);

INCLUDE_ASM("ui/overlayman", func_001B6298__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", func_001B62A0__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", _$_16cUnlockedOverlay);

INCLUDE_ASM("ui/overlayman", _$_16cHelpRaceOverlay);

INCLUDE_ASM("ui/overlayman", _$_16cNextRaceOverlay);

INCLUDE_ASM("ui/overlayman", _$_21cHiScoreRecordOverlay);

INCLUDE_ASM("ui/overlayman", _$_20cViewHiScoresOverlay);

INCLUDE_ASM("ui/overlayman", func_001B6C18__19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", callbackWriteEnd__19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", callbackWriteUpdate__19cRaceResultsOverlayi);

INCLUDE_ASM("ui/overlayman", func_001B6C30__19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", func_001B6C38__19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", _$_19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", func_001B6EA0__15cResultsOverlayi13tResultsAlign);

INCLUDE_ASM("ui/overlayman", func_001B6EB8__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", func_001B6EE8__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", func_001B6F00__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", _$_15cResultsOverlay);

INCLUDE_ASM("ui/overlayman", func_001B7028__12cSaveOverlay);

INCLUDE_ASM("ui/overlayman", func_001B7048__12cSaveOverlay);

INCLUDE_ASM("ui/overlayman", func_001B7058__12cSaveOverlayi);

INCLUDE_ASM("ui/overlayman", _$_12cSaveOverlay);
#ifdef SKIP_ASM
// Defined inline in saveoverlay.h.
#endif

INCLUDE_ASM("ui/overlayman", func_001B7158);

INCLUDE_ASM("ui/overlayman", func_001B7170__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B7178);

INCLUDE_ASM("ui/overlayman", func_001B7180__14cScreenOverlayi);

INCLUDE_ASM("ui/overlayman", func_001B7188__14cScreenOverlayi);

INCLUDE_ASM("ui/overlayman", func_001B7190__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B7198__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B71A0__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B71B0__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B71C0__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B71C8__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B71D0__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B71D8__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", _$_14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001B7208);

INCLUDE_ASM("ui/overlayman", func_001B7218__FPv);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// The same code as operator delete, once more.
void func_001B7218(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7280);
