// The memory card screen: a 26-slot vtable (0x2B0358) over cMCOverlayManager, allocated as "FEMCOverlay". SSX
// Tricky's fe/fe3dstatemcoverlay (cFEStateMCOverlay) by role and slot order.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "render/unknown295e90.h"
#include "sound/bxaudio.h"
#include "main/memcard.h"
#include "fe/fe3dscreen.h"
#include "main/gametable.h"
extern cGameData gGameData;
#include "bxassert.h"
#include "util/bxps2memcard.h"
#include "_Unknown/tu_0019AA08.h"
#include "render/unknown337fe8.h"
#include "bx/appman.h"
class cUnknownTextTable;
const unsigned short* func_00234E80(cUnknownTextTable* table, int id);
extern c2DRender gShapeRenderer;
extern "C" {
void func_0016B110(cFE3DMCOverlay* overlay, const unsigned short* text, float x, float y, float w, float h, int a,
                   int b, int c, float scale, float height);
void func_0016B3D8(cFE3DMCOverlay* overlay, int flags, const unsigned short* a, const unsigned short* b, int c,
                   const unsigned short* d);
void func_0016B800(cFE3DMCOverlay* overlay, unsigned short** titles, int count, int selected);
void func_0016B2D8(cFE3DMCOverlay* overlay);
void func_0016B6D0(int x, int y, int width, int height);
}
int textLength(const unsigned short* text);
extern float D_00280F28[];
extern "C" int MEM_checksum(const void* data, int size);
extern char* D_0027BEF4[];
static inline bool stateIs(int state, int value) { return state == value; }
void func_0016C040(cPS2MemCard* card, unsigned short* out);
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", __14cFE3DMCOverlayP11tFE3DModuleP11cFE3DScreenii);
#ifdef SKIP_ASM
// 76.74%: checked against the assembly; the behaviour is the same; the saved registers and how the two switches'
// cases are laid out
cFE3DMCOverlay::cFE3DMCOverlay(tFE3DModule* module, cFE3DScreen* screen, int mode, int saving)
{
    Unknown174 = module;
    Unknown178 = screen;
    Unknown184 = 0;
    Unknown180 = 0;
    Unknown190 = mode;
    Unknown188 = 0;
    Unknown4198 = 0;
    Unknown17C = &module->Unknown400;
    Unknown18C = screen->func_0016C598(0);
    ManagerGainState();
    if (saving) {
        switch (mode) {
        case 1:
            Unknown16C->SaveDataSize = 0x1274;
            Unknown28 = 0x20DFC;
            Unknown194 = 0xB1;
            break;
        }
        writeSetFileType(mode);
    } else {
        switch (mode) {
        case 0:
            Unknown16C->SaveDataSize = 0x110000;
            Unknown28 = 0x12FB88;
            Unknown194 = 0xB2;
            break;
        case 1:
            Unknown16C->SaveDataSize = 0x1274;
            Unknown28 = 0x20DFC;
            Unknown194 = 0xB0;
            break;
        }
        Unknown00 = mode;
        Unknown16C->func_00210ED8(mode);
        Unknown04 = 0;
    }
    update();
    ManagerStart();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", _$_14cFE3DMCOverlay);
#ifdef SKIP_ASM
cFE3DMCOverlay::~cFE3DMCOverlay()
{
    ManagerLoseState();
    Unknown178->func_0016C598(Unknown18C);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", getInput__14cFE3DMCOverlay);
#ifdef SKIP_ASM
int cFE3DMCOverlay::getInput()
{
    return Unknown178->func_001703B8(-1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AEF0__FPCi);
#ifdef SKIP_ASM
int func_0016AEF0(const int* object)
{
    return object[0x184 / 4];
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", UpdateLoadDone__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::UpdateLoadDone()
{
    if (Unknown190 == 1) {
        cMCOverlayManager::UpdateLoadDone();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AF18__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::func_0016AF18()
{
    ASSERT(Unknown2C < 0 || Unknown2C < Unknown16C->MaxFiles);
    update();
    if (stateIs(Unknown44, 1)) {
        Unknown180 = 1;
    } else if (stateIs(Unknown44, 0x1F) && Unknown190 != 1) {
        Unknown184 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AF90__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::func_0016AF90()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AF98__14cFE3DMCOverlayi);
#ifdef SKIP_ASM
// 65.68%: checked against the assembly; the behaviour is the same; retail keeps the screen's address in a saved
// register, so its frame is larger
void cFE3DMCOverlay::func_0016AF98(int arg)
{
    int layer = D_002913B0.Unknown14;
    drawManagerState();
    D_00295E90.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", drawLoadScreen__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// 98.26%: checked against the assembly; the behaviour is the same; register choice
// Draws the list of saved files to choose from, and what can be pressed.
void cFE3DMCOverlay::drawLoadScreen()
{
    func_0016B2D8(this);
    ASSERT(Unknown16C->MaxFiles < 9);
    unsigned short names[8][0x40];
    for (int i = 0; i < Unknown16C->MaxFiles; i++) {
        getSlotText(i, names[i]);
    }
    unsigned short* titles[8];
    for (int j = 7; j >= 0; j--) {
        titles[j] = names[j];
    }
    func_0016B800(this, titles, Unknown16C->MaxFiles, Unknown2C);
    int flags = mCanSaveTo == 0;
    if (!mCanDelete) {
        flags |= 2;
    }
    if (!mCanLoadFrom) {
        flags |= 8;
    }
    const unsigned short* a = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x7B);
    const unsigned short* b = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0xB3);
    const unsigned short* d = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x79);
    func_0016B3D8(this, flags, a, b, 0, d);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016B110);
#ifdef SKIP_ASM
// 96.58%: checked against the assembly; the behaviour is the same; registers and the order of the vector stores
// Draws a line of the memory card screen: white, dimmed or in the highlight's colour.
extern "C" void func_0016B110(cFE3DMCOverlay* overlay, const unsigned short* text, float x, float y, float w, float h,
                              int right, int dim, int highlight, float scale, float height)
{
    D_00295E90.SetDrawLayer(0xC);
    cUnknown19AA08 box;
    box.func_0019AE30();
    box.func_0019AF18(reinterpret_cast<cFont*>(&overlay->Unknown174->Unknown400));
    box.func_0019AF40(x, y, w, h);
    box.func_0019B0B8(scale, height);
    box.func_0019AF58(text);
    if (right) {
        box.Unknown1420 = 0;
        box.Unknown1424 = 1;
    }
    box.func_0019B0E0();
    if (highlight) {
        tARGB colour = *reinterpret_cast<const tARGB*>(D_00280F28);
        box.Unknown1430 = colour;
    } else if (dim) {
        tARGB colour;
        colour.A = 0.3f;
        colour.R = 1.0f;
        colour.G = 1.0f;
        colour.B = 1.0f;
        box.Unknown1430 = colour;
    }
    box.func_0019AC28();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016B2D8);
#ifdef SKIP_ASM
// 71.68%: checked against the assembly; the behaviour is the same; retail leaves the card's device in a1 for the
// status call, which does not use it, and the order the arguments are set up
// Draws the screen's title when the card asks for it, and the card's status.
extern "C" void func_0016B2D8(cFE3DMCOverlay* overlay)
{
    D_00295E90.func_0011ED48(0);
    const unsigned short* title = 0;
    if (overlay->Unknown16C->func_00211DA0() == 2) {
        title = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x7A);
    }
    if (title) {
        func_0016B110(overlay, title, -111.0f, -80.0f, 222.0f, 20.0f, 0, 0, 0, 1.0f, 1.0f);
    }
    unsigned short status[0x40];
    func_0016C040(overlay->Unknown16C, status);
    func_0016B110(overlay, status, -136.0f, -60.0f, 272.0f, 20.0f, 0, 0, 0, 0.8f, 1.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016B3D8);
#ifdef SKIP_ASM
// 94.52%: checked against the assembly; the behaviour is the same; register choice and argument order
// Draws the button legend: up to four lines, each dimmed by its bit of `flags`, with its button's model.
extern "C" void func_0016B3D8(cFE3DMCOverlay* overlay, int flags, const unsigned short* a, const unsigned short* b,
                              int c, const unsigned short* d)
{
    float y = -25.0f;
    if (b) {
        overlay->Unknown178->func_0016EAE0(0x359);
        overlay->Unknown178->func_0016E100(-1);
        overlay->Unknown178->func_0016F538(-1, t4Vector(0.0f, -256.0f, 70.0f, 0.0f));
        func_0016B110(overlay, b, 0.0f, y, 182.0f, 25.0f, 1, flags & 1, 0, 1.0f, 1.0f);
        y = -8.0f;
    } else {
        overlay->Unknown178->func_0016EB08(0x359);
    }
    flags >>= 1;
    if (d) {
        overlay->Unknown178->func_0016EAE0(0x358);
        overlay->Unknown178->func_0016E100(-1);
        overlay->Unknown178->func_0016F538(-1, t4Vector(0.0f, -255.0f, 70.0f, 0.0f));
        func_0016B110(overlay, d, 0.0f, y, 182.0f, 25.0f, 1, flags & 1, 0, 1.0f, 1.0f);
        y += 17.0f;
    } else {
        overlay->Unknown178->func_0016EB08(0x358);
    }
    flags >>= 1;
    if (c) {
        overlay->Unknown178->func_0016EAE0(0x35B);
        overlay->Unknown178->func_0016E100(-1);
        overlay->Unknown178->func_0016F538(-1, t4Vector(0.0f, -257.0f, 70.0f, 0.0f));
        func_0016B110(overlay, reinterpret_cast<const unsigned short*>(c), 0.0f, y, 182.0f, 25.0f, 1, flags & 1, 0,
                      1.0f, 1.0f);
        y += 17.0f;
    } else {
        overlay->Unknown178->func_0016EB08(0x35B);
    }
    flags >>= 1;
    if (a) {
        overlay->Unknown178->func_0016EAE0(0x35A);
        overlay->Unknown178->func_0016E100(-1);
        overlay->Unknown178->func_0016F538(-1, t4Vector(0.0f, -180.0f, 70.0f, 0.0f));
        func_0016B110(overlay, a, 0.0f, y, 182.0f, 25.0f, 1, flags & 1, 0, 1.0f, 1.0f);
    } else {
        overlay->Unknown178->func_0016EB08(0x35A);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016B6D0);
#ifdef SKIP_ASM
// 88.84%: checked against the assembly; the behaviour is the same; registers, and which constants stay in saved
// registers
// Draws the bar behind the chosen line: one pixel rows that get more opaque downwards.
extern "C" void func_0016B6D0(int x, int y, int width, int height)
{
    for (int i = 0; i <= height; i++) {
        gShapeRenderer.Colour.A = i / static_cast<float>(height) * 0.35f + 0.35f;
        gShapeRenderer.Colour.R = 40.0f / 255.0f;
        gShapeRenderer.Colour.G = 75.0f / 255.0f;
        gShapeRenderer.Colour.B = 200.0f / 255.0f;
        gShapeRenderer.drawRect(x, y + i, width, 1.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016B800);
#ifdef SKIP_ASM
// 90.22%: checked against the assembly; the behaviour is the same; register choice and order
// Draws the titles of the saved files, the chosen one on its bar.
extern "C" void func_0016B800(cFE3DMCOverlay* overlay, unsigned short** titles, int count, int selected)
{
    float y = -40.0f;
    if (count == 1) {
        y = -10.0f;
    }
    for (int i = 0; i < count; i++) {
        if (i == selected) {
            D_00295E90.SetDrawLayer(0xB);
            D_00295E90.func_0011ECD8(-1, 1);
            D_00295E90.func_0011ED48(3);
            if (textLength(titles[i])) {
                func_0016B6D0(-130, static_cast<int>(y - 1.0f), 230, 21);
            }
            D_00295E90.func_0011ED48(0);
            D_00295E90.SetDrawLayer(0xC);
            func_0016B110(overlay, titles[i], -130.0f, y, 230.0f, 20.0f, 0, 0, 1, 1.0f, 1.0f);
        } else {
            func_0016B110(overlay, titles[i], -130.0f, y, 230.0f, 20.0f, 0, 0, 0, 1.0f, 1.0f);
        }
        y += 20.0f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", drawSaveScreen__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// 97.27%: checked against the assembly; the behaviour is the same; the conditional move keeps the other value
// Draws the list of save slots' titles and what can be pressed.
void cFE3DMCOverlay::drawSaveScreen()
{
    func_0016B2D8(this);
    unsigned short title[0x40];
    for (int i = 0; i < Unknown16C->MaxFiles; i++) {
        getSlotText(i, title);
    }
    unsigned short* titles[1];
    titles[0] = title;
    func_0016B800(this, titles, 1, 0);
    int flags = Unknown0C == 0;
    if (!mCanDelete) {
        flags |= 2;
    }
    if (!mCanLoadFrom) {
        flags |= 8;
    }
    cUnknownTextTable* table = static_cast<cUnknownTextTable*>(D_002852F8.TextTable);
    const unsigned short* a = func_00234E80(table, 0x7B);
    const unsigned short* b = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x7C);
    const unsigned short* c = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x79);
    func_0016B3D8(this, flags, a, b, 0, c);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", drawCardWarning__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// Draws the line of help (text 0xAC) in the middle, faded in by Unknown3C.
void cFE3DMCOverlay::drawCardWarning()
{
    cUnknown19AA08 box;
    box.func_0019AE30();
    box.func_0019AF18(reinterpret_cast<cFont*>(&Unknown174->Unknown400));
    box.Unknown1430 = tARGB(*reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x3C), 1.0f,
                            1.0f, 1.0f);
    box.Unknown1420 = 1;
    box.Unknown1424 = 0;
    box.func_0019AF40(-180.0f, 115.0f, 360.0f, 25.0f);
    box.Unknown1420 = 1;
    box.Unknown1424 = 0;
    box.func_0019B0B8(0.95f, 0.75f);
    box.func_0019AF58(func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0xAC));
    box.func_0019AC28();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", drawMessage__14cFE3DMCOverlayPCUs);
#ifdef SKIP_ASM
// Draws the text given in the box over the screen.
void cFE3DMCOverlay::drawMessage(const unsigned short* text)
{
    D_00295E90.SetDrawLayer(0x12);
    cUnknown19AA08 box;
    box.func_0019AE30();
    box.func_0019AF18(reinterpret_cast<cFont*>(&Unknown174->Unknown400));
    box.Unknown1420 = 1;
    box.Unknown1424 = 0;
    box.func_0019AF40(-211.0f, 170.0f, 344.0f, 40.0f);
    box.func_0019AF58(text);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    box.func_0019AA58();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_001DC3E8__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::func_001DC3E8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", drawQuestion__14cFE3DMCOverlayPCUsT1T1i);
#ifdef SKIP_ASM
void cFE3DMCOverlay::drawQuestion(const unsigned short* a, const unsigned short* b, const unsigned short* c, int d)
{
    Unknown178->func_0016C6F0(reinterpret_cast<cFont*>(&Unknown174->Unknown400), a, b, c, d);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_001DC3E0__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::func_001DC3E0()
{
    Unknown178->func_0016CB78();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", callbackLoadStart__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// 54.38%: retail loads 1 into v0 when Unknown190 is set, and lays the tail call out after it
void cFE3DMCOverlay::callbackLoadStart()
{
    switch (Unknown190) {
    case 0:
        gGameData.allocReplayFile();
        break;
    case 1:
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", callbackReadStart__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::callbackReadStart()
{
    switch (Unknown190) {
    case 1:
        MEM_fill(Unknown419C, 0, 0x1274);
        ReadData(Unknown419C, 0x1274);
        break;
    case 0:
        Unknown4198 = D_0027BEF4[0];
        Unknown188 = 1;
        ReadData(Unknown4198, 0x290);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", callbackReadUpdate__14cFE3DMCOverlayi);
#ifdef SKIP_ASM
// 91.29%: checked against the assembly; the behaviour is the same; registers and the order of the blocks
int cFE3DMCOverlay::callbackReadUpdate(int size)
{
    if (Unknown190 == 0) {
        if (Unknown188) {
            char* header = Unknown4198;
            Unknown188 = 0;
            int checksum = *reinterpret_cast<int*>(header + 0x288);
            *reinterpret_cast<int*>(header + 0x288) = 0;
            int sum = MEM_checksum(header, 0x290);
            Unknown4198 += 0x290; // whether or not the header checks out
            if (sum != checksum) {
                return 0;
            }
        } else {
            int checksum = Unknown198;
            Unknown198 = 0;
            if (MEM_checksum(&Unknown198, 0x4000) != checksum) {
                return 0;
            }
            MEM_copy(Unknown4198, Unknown1A0, Unknown19C);
            Unknown4198 += Unknown19C;
        }
        if (size > 0) {
            ReadData(reinterpret_cast<char*>(&Unknown198), size < 0x4001 ? size : 0x4000);
        }
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", callbackReadEnd__14cFE3DMCOverlay);
#ifdef SKIP_ASM
int cFE3DMCOverlay::callbackReadEnd()
{
    switch (Unknown190) {
    case 1: {
        int checksum = Unknown5408;
        Unknown5408 = 0;
        if (MEM_checksum(Unknown419C, 0x1274) != checksum) {
            return 0;
        }
        ASSERT(Unknown540C == 0x12300003);
        cGameData& table = gGameData;
        MEM_copy(reinterpret_cast<char*>(&table) + 4, Unknown419C, 0x1274);
        table.applyOptions();
        break;
    }
    case 0:
        gGameData.loadReplayRoster();
        break;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", callbackReadFailed__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// 54.38%: retail loads 1 into v0 when Unknown190 is set, and lays the tail call out after it
void cFE3DMCOverlay::callbackReadFailed()
{
    switch (Unknown190) {
    case 0:
        gGameData.freeReplayFile();
        break;
    case 1:
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", callbackWriteStart__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::callbackWriteStart()
{
    switch (Unknown190) {
    case 0:
        break;
    case 1:
        SettingsWriteStart();
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", callbackWriteUpdate__14cFE3DMCOverlayi);
#ifdef SKIP_ASM
int cFE3DMCOverlay::callbackWriteUpdate(int)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", callbackWriteFailed__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// 33.33%: retail compares Unknown190 and loads 1 (the slot returns nothing); our empty switch is dropped
void cFE3DMCOverlay::callbackWriteFailed()
{
    switch (Unknown190) {
    case 0:
        break;
    case 1:
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", callbackWriteEnd__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::callbackWriteEnd()
{
    switch (Unknown190) {
    case 0:
        break;
    case 1:
        gGameData.applyOptions();
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", onAccept__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::onAccept()
{
    gpBXAudio->PlayFrontEndSelect();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", onCancel__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::onCancel()
{
    gpBXAudio->PlayFrontEndSelect();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_001DC440__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::func_001DC440()
{
    gpBXAudio->func_001FAFE0();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_001DC3F0__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::func_001DC3F0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", _GLOBAL_$I$__14cFE3DMCOverlayP11tFE3DModuleP11cFE3DScreenii);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_001DC418__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::func_001DC418()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", drawSaving__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::drawSaving()
{
    cMCOverlayManager::drawSaving();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", drawLoading__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::drawLoading()
{
    cMCOverlayManager::drawLoading();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C038__FPCi);
#ifdef SKIP_ASM
int func_0016C038(const int* object)
{
    return object[0x180 / 4];
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C040__FP11cPS2MemCardPUs);
#ifdef SKIP_ASM
void func_0016C040(cPS2MemCard* card, unsigned short* out)
{
    card->GetStatus(card->Device, out);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C050__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_0016C050(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C070__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_0016C070(cUnknown295E90* graphics, int layer)
{
    D_002913B0.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C080__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_0016C080(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif
