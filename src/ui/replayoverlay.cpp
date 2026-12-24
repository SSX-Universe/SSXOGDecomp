#include "common.h"
#ifdef SKIP_ASM
#include "render/unknown295e90.h"
#include "bxassert.h"
#include "input/padcache.h"
#include "bx/appman.h"
#include "main/game.h"
#include "main/memcard.h"
#include "replay/replay.h"
extern "C" {
}
#include "realmem.h"

// Placeholder classes: only the members these functions use. Descriptive names.
struct tUnknown1E64B0 {
    void func_001E64B0();
    void func_001E64C0();
    void func_001E6458();
    void func_001E6460();
    void func_001E6468();
    void func_001E6478();
    int func_001E64A0();
    void func_001E64A8();
    int func_001E64D0();
    int func_001E64D8();
    int func_001E64E0();
    int func_001E64E8();
    void func_001E6280(int value);
    tUnknown1E64B0* func_001E6288();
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
struct tUnknown1E2570 {
    void func_001E2570();
    void func_001E3C60(int value);
    char Unknown000[0xF0];
    float UnknownF0;
    float UnknownF4;
    float UnknownF8;
    char Unknown0FC[0x30C];
    float Unknown408;
    int Unknown40C;
    int Unknown410;
    int Unknown414;
    int Unknown418;
};
// The overlay itself (SSX Tricky's cReplayOverlay, unchecked): what these functions read (descriptive names).
struct tUnknownReplayOverlay {
    void func_001E2660(int arg);
    void func_001E25B0();
    void func_001E44F8();
    void func_001E5F10();
    void func_001E5F20();
    void func_001E6268();
    void func_001E6270();
    void func_001E6278();
    void func_001E53E0();
    void func_001E5A40();
    void func_001E5998(int port);
    void func_001E5608(int arg);
    void func_001E5AD8();
    void func_001E5CB8();
    void func_001E5D98();
    void func_001E5E30();
    int func_001E5E98(int arg);
    void func_001E5588();
    char Unknown000[0x44];
    bool Unknown044;
    char Unknown048[0xA8];
    float UnknownF0;
    float UnknownF4;
    float UnknownF8;
    char Unknown0FC[0x78];
    void* Menu; // 0x174
    char Unknown178[0x8];
    int State; // 0x180
    int Unknown184;
    int Unknown188;
    int Port; // 0x18C
    char Unknown190[0x288];
    int Target; // 0x418
    char Unknown41C[0x18];
    int Moving; // 0x434
};
struct tUnknownView {
    void func_001E61A0(float x, float y, float z);
    void func_001E61F8(float x, float y, float w, float h);
    cUnknown295E90::tView Views[4];
    int View;
};
struct tUnknownDtor { // the table pointer at 0x18
    char Unknown00[0x18];
    void* VTable;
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
};
extern tUnknownPad* D_002C5128;
extern void* D_002B7D20[];
extern void* D_002B6168[];
extern "C" {
void func_001B7158(void* object, int flags) asm("_$_16cBackdropOverlay");
void func_001B71E0(void* object, int flags) asm("_$_14cScreenOverlay");
void func_00131848(cUnknown295E90* manager);
void func_001C5358(cUnknown2913B0* state, float x, float y, float w, float h, float zNear, float zFar, float fov);
void func_001A9498(void* menu) asm("func_001A9498__14cScreenOverlay");
void func_001A94A0(void* menu) asm("func_001A94A0__14cScreenOverlay");
void func_001A94A8(void* menu) asm("func_001A94A8__14cScreenOverlay");
}
struct tUnknownColour {
    float R, G, B, A;
};
struct cUnknown337FE8 {
    void func_00177900(float r, float g, float b, float a);
    void func_001E6018(const tUnknownColour& colour);
};
struct tUnknownGameView { // the members of cGame two functions here set
    char Unknown000[0x294];
    int Unknown294;
    int Unknown298;
};
class cUnknownTextTable;
const unsigned short* func_00234E80(cUnknownTextTable* table, int id);
extern cPadCache D_00285290;
extern char D_0027A598[];
extern int D_00291648;
extern "C" {
void func_001D98F0(void* overlay);
void func_001A9810(void* menu);
void func_001D9DC8(void* overlay);
void func_001AA010(void* menu) asm("func_001AA010__16cBackdropOverlay");
void func_001AA568(void* menu, const unsigned short* title, const unsigned short** lines, int count, int selected, int arg);
int func_0023B924(const void* data, int size);
void func_001036F0(void* application);
void func_0015BBE0(void* object, int port);
}
void func_00188F68(cGame* game);
void func_0015F700(int a, int b);
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E14C0);

INCLUDE_ASM("ui/replayoverlay", func_001E15A8__FP12tUnknownDtori);
#ifdef SKIP_ASM
void func_001E15A8(tUnknownDtor* object, int flags)
{
    object->VTable = D_002B7D20;
    func_001B7158(object, flags);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E15C0);

INCLUDE_ASM("ui/replayoverlay", func_001E2420);

INCLUDE_ASM("ui/replayoverlay", func_001E2570__14tUnknown1E2570);
#ifdef SKIP_ASM
void tUnknown1E2570::func_001E2570()
{
    if (Unknown418 == 2) {
        UnknownF0 = UnknownF8;
    } else if (Unknown418 == 1) {
        UnknownF0 = UnknownF4;
    } else {
        UnknownF0 = 480.0f;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E25B0__21tUnknownReplayOverlay);
#ifdef SKIP_ASM
// Tricky's func_001EC728: slides the panel towards its target height.
void tUnknownReplayOverlay::func_001E25B0()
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

INCLUDE_ASM("ui/replayoverlay", func_001E2660__21tUnknownReplayOverlayi);
#ifdef SKIP_ASM
void tUnknownReplayOverlay::func_001E2660(int arg)
{
    if (!D_002852F8.getGame()->Unknown40->Loaded) {
        func_0015F700(0, arg);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E2688);

INCLUDE_ASM("ui/replayoverlay", func_001E2D58);

INCLUDE_ASM("ui/replayoverlay", func_001E3360);

INCLUDE_ASM("ui/replayoverlay", func_001E3C60__14tUnknown1E2570i);
#ifdef SKIP_ASM
void tUnknown1E2570::func_001E3C60(int value)
{
    Unknown408 = 1.0f;
    Unknown410 = value;
    Unknown40C = 60;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E3C80);

INCLUDE_ASM("ui/replayoverlay", func_001E4340);

INCLUDE_ASM("ui/replayoverlay", func_001E44F8__21tUnknownReplayOverlay);
#ifdef SKIP_ASM
void tUnknownReplayOverlay::func_001E44F8()
{
    func_00131848(&D_00295E90);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E4508);

INCLUDE_ASM("ui/replayoverlay", func_001E4B18);

INCLUDE_ASM("ui/replayoverlay", func_001E52A8);

INCLUDE_ASM("ui/replayoverlay", func_001E53E0__21tUnknownReplayOverlay);
#ifdef SKIP_ASM
// 93%: retail tests the flag with xori
void tUnknownReplayOverlay::func_001E53E0()
{
    switch (State) {
    case 0:
        func_001D98F0(this);
        if (Unknown044) {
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

INCLUDE_ASM("ui/replayoverlay", func_001E5480);

INCLUDE_ASM("ui/replayoverlay", func_001E5588__21tUnknownReplayOverlay);
#ifdef SKIP_ASM
// 69%: the same calls; retail keeps the high half of the application's address in s1 across them
void tUnknownReplayOverlay::func_001E5588()
{
    reinterpret_cast<cMCOverlayManager*>(this)->func_001D98B8();
    if (!reinterpret_cast<int*>(D_002852F8.Unknown730->Unknown40)[0x48 / 4]) {
        func_001036F0(&D_002852F8);
    }
    func_0015BBE0(reinterpret_cast<void**>(D_002852F8.Unknown730)[0xA0 / 4], Port);
    D_00291648 = 1;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E5608__21tUnknownReplayOverlayi);

INCLUDE_ASM("ui/replayoverlay", func_001E5998__21tUnknownReplayOverlayi);
#ifdef SKIP_ASM
// 78%: the pad test's branches and registers differ
void tUnknownReplayOverlay::func_001E5998(int port)
{
    if (State == 1) {
        ASSERT(D_00285290.GetPad(port));
        if (reinterpret_cast<tUnknownPad*>(D_002C5128)->Unknown04) {
            if (reinterpret_cast<tUnknownPad*>(D_00285290.GetPad(port)) != D_002C5128) {
                return;
            }
        }
        func_001A94A8(Menu);
        func_001E5608(2);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E5A40__21tUnknownReplayOverlay);
#ifdef SKIP_ASM
// 86%: the case bodies are laid out in another order
void tUnknownReplayOverlay::func_001E5A40()
{
    switch (State) {
    case 0:
        func_001A9810(Menu);
        func_001D9DC8(this);
        break;
    case 1:
        break;
    case 2:
        func_001E5D98();
        break;
    case 3:
        break;
    case 4:
        func_001A9810(Menu);
        func_001AA010(Menu);
        break;
    case 5:
        break;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E5AD8__21tUnknownReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001E5CB8__21tUnknownReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001E5D98__21tUnknownReplayOverlay);
#ifdef SKIP_ASM
void tUnknownReplayOverlay::func_001E5D98()
{
    D_00295E90.func_0011ED18(0x12);
    const unsigned short* lines[3];
    lines[0] = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0xB6);
    lines[1] = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0xBA);
    lines[2] = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x1D3);
    const unsigned short* title = func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0xB9);
    func_001AA568(Menu, title, lines, 3, Unknown184, 0x58);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E5E30__21tUnknownReplayOverlay);
#ifdef SKIP_ASM
// 84%: the same calls; the settings' address is made otherwise
void tUnknownReplayOverlay::func_001E5E30()
{
    char* settings = D_0027A598 + 0x1278;
    *reinterpret_cast<int*>(settings + 0x288) = 0;
    *reinterpret_cast<int*>(settings + 0x288) = func_0023B924(settings, 0x290);
    reinterpret_cast<cMCOverlayManager*>(this)->func_001DC0A8(reinterpret_cast<char*>(settings), 0x290);
    D_002852F8.getGame()->Unknown40->initSave();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E5E98__21tUnknownReplayOverlayi);
#ifdef SKIP_ASM
int tUnknownReplayOverlay::func_001E5E98(int arg)
{
    int size = arg;
    char* buffer = 0;
    if (D_002852F8.getGame()->Unknown40->getSaveData(&buffer, size)) {
        *reinterpret_cast<int*>(buffer) = 0;
        *reinterpret_cast<int*>(buffer) = func_0023B924(buffer, size);
        reinterpret_cast<cMCOverlayManager*>(this)->func_001DC0A8(reinterpret_cast<char*>(buffer), size);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E5F10__21tUnknownReplayOverlay);
#ifdef SKIP_ASM
void tUnknownReplayOverlay::func_001E5F10()
{
    D_002852F8.getGame()->Unknown40->func_00199660();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E5F20__21tUnknownReplayOverlay);
#ifdef SKIP_ASM
void tUnknownReplayOverlay::func_001E5F20()
{
    D_002852F8.getGame()->Unknown40->func_001996B0();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E5F30);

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

INCLUDE_ASM("ui/replayoverlay", func_001E61A0__12tUnknownViewfff);
#ifdef SKIP_ASM
void tUnknownView::func_001E61A0(float x, float y, float z)
{
    cUnknown295E90::tView& view = Views[View];
    view.Unknown00 = 0;
    view.Unknown14 = y;
    view.Unknown18 = z;
    *reinterpret_cast<float*>(view.Unknown1C) = x;
    func_001C5358(&D_002913B0, view.X, view.Y, view.W, view.H, y, z, x);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E61F8__12tUnknownViewffff);
#ifdef SKIP_ASM
// 46%: retail writes each member through a separate copy of the view's address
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

INCLUDE_ASM("ui/replayoverlay", func_001E6248__Fv);
#ifdef SKIP_ASM
// 84%: other registers for the pad
int func_001E6248()
{
    tUnknownPad* pad = D_002C5128;
    int held = pad->Held;
    int now = pad->Now;
    pad->Unknown28 = 0;
    return now & ~held;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6268__21tUnknownReplayOverlay);
#ifdef SKIP_ASM
void tUnknownReplayOverlay::func_001E6268()
{
    func_001A9498(Menu);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6270__21tUnknownReplayOverlay);
#ifdef SKIP_ASM
void tUnknownReplayOverlay::func_001E6270()
{
    func_001A94A0(Menu);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6278__21tUnknownReplayOverlay);
#ifdef SKIP_ASM
void tUnknownReplayOverlay::func_001E6278()
{
    func_001A94A8(Menu);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6280__14tUnknown1E64B0i);
#ifdef SKIP_ASM
void tUnknown1E64B0::func_001E6280(int value)
{
    Unknown188 = value;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6288__14tUnknown1E64B0);
#ifdef SKIP_ASM
tUnknown1E64B0* tUnknown1E64B0::func_001E6288()
{
    return this;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6290);

INCLUDE_ASM("ui/replayoverlay", func_001E6458__14tUnknown1E64B0);
#ifdef SKIP_ASM
void tUnknown1E64B0::func_001E6458()
{
    Unknown428 = 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6460__14tUnknown1E64B0);
#ifdef SKIP_ASM
void tUnknown1E64B0::func_001E6460()
{
    Unknown42C = 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6468__14tUnknown1E64B0);
#ifdef SKIP_ASM
void tUnknown1E64B0::func_001E6468()
{
    Unknown428 = 1;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6478__14tUnknown1E64B0);
#ifdef SKIP_ASM
void tUnknown1E64B0::func_001E6478()
{
    Unknown42C = 1;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001E6488__FP12tUnknownDtori);
#ifdef SKIP_ASM
void func_001E6488(tUnknownDtor* object, int flags)
{
    object->VTable = D_002B6168;
    func_001B71E0(object, flags);
}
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
