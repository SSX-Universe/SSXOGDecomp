// The movie player ("mpegbuff", "streambuff") and the character select screen (cFE3DCharSelScreen, "CharSel",
// "3DCharObj", vtable 0x2B08B0). SSX Tricky's fe3dstates_character by role.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "render/unknown295e90.h"
#include "bxassert.h"
#include "fe/fe3dscreen.h"
extern "C" void* func_0023D388(void* movie);
extern "C" void func_0023D4A8(void* movie, void* frame);
extern int D_002C7F88[12];
#include "realmem.h"
#include "input/padcache.h"
#include "main/gametable.h"
#include "bx/appman.h"
#include "_Unknown/tu_00145CC8.h"
extern tAIUnknownTable D_0027A598;
#include "render/ps2graphicsman.h"
extern int D_002C5BA8; // the display mode the movie screen replaces
extern "C" void func_001C3160(cUnknown2913B0* graphics, int index);
static inline void setClearColour(tRGB colour)
{
    D_002913B0.Unknown12D4 = static_cast<unsigned int>(colour.B * 255.0f) << 16;
}
extern cPadCache D_00285290;
extern int D_002C5BA4;
extern int D_002C48B0;
extern int D_002C4664;
extern int D_002C4668;
extern int D_002C466C;
extern int D_002C4670;
extern int D_002C4674;
extern int D_002C58B0;
struct tFE3DSlot { // descriptive name
    int Id;
    int Object;
};
extern tFE3DSlot D_00280FE0[8];
extern "C" void func_0023E608(int mode);
class tUnknown1E9478 {
public:
    void func_001E9528(int a, int b);
};
void func_00165A98(float* value, float* period);
void func_00165AB0(float value, float period);
void func_00165AC0(float delta, float period);
bool func_00165A30(float x, float length, float rate);
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170B68__11tFE3DColourfff);
#ifdef SKIP_ASM
void tFE3DColour::func_00170B68(float r, float g, float b)
{
    ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
    A = 1.0f;
    R = r;
    G = g;
    B = b;
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170BB8__Fv);
#ifdef SKIP_ASM
// 48%: retail builds the black colour on the stack and converts it with fptoui; ours folds it away.
// Clears to black with the filter off, keeping the display mode the movie replaces.
void func_00170BB8()
{
    setClearColour(tRGB(0.0f, 0.0f, 0.0f));
    D_002913B0.Unknown228 = 0;
    D_002C5BA8 = *reinterpret_cast<int*>(reinterpret_cast<char*>(&D_002913B0) + 0x214);
    func_001C3160(&D_002913B0, 2);
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170C30__Fv);
#ifdef SKIP_ASM
// 27%: as above, the colour's conversion is folded away.
// The other way: black, the filter back on and the display mode restored.
void func_00170C30()
{
    setClearColour(tRGB(0.0f, 0.0f, 0.0f));
    D_002913B0.Unknown228 = 1;
    func_001C3160(&D_002913B0, D_002C5BA8);
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170CA0__Fv);
#ifdef SKIP_ASM
void func_00170CA0()
{
    while (D_00285290.GetInputs()) {
        if (D_00285290.GetPad(0)->Unknown0C & 0xFFF0) {
            D_002C5BA4 = 1;
        }
        if (D_00285290.GetPad(1)->Unknown0C & 0xFFF0) {
            D_002C5BA4 = 1;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170D28__FPv);
#ifdef SKIP_ASM
void func_00170D28(void* movie)
{
    void* frame = func_0023D388(movie);
    if (frame) {
        do {
            func_0023D4A8(movie, frame);
            frame = func_0023D388(movie);
        } while (frame);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170D70__FPCii);
#ifdef SKIP_ASM
// 87%: the same loop; the saved registers differ.
void func_00170D70(const int* size, int address)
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
        D_002913B0.func_001C4A18(i << 4, 0, 0x10, height, address);
        func_0023E608(0);
        address += step;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170E30);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170F50__FPCc);

INCLUDE_ASM("_Unknown/tu_00170B68", func_001712C0__FP14cUnknown2913B0i);
#ifdef SKIP_ASM
void func_001712C0(cUnknown2913B0* state, int value)
{
    state->func_001C3BF0(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_001712C8__Fv);
#ifdef SKIP_ASM
void func_001712C8()
{
    for (int i = 11; i >= 0; i--) {
        D_002C7F88[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171300);

INCLUDE_ASM("_Unknown/tu_00170B68", func_001714A0__Fi);
#ifdef SKIP_ASM
void func_001714A0(int which)
{
    if (which == 11) {
        return;
    }
    switch (which) {
    case 0:
        D_002C4664 ^= 1;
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
        D_002C58B0 ^= 1;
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
// 89%: the same calls; register assignment differs.
cFE3DCharSelScreen::cFE3DCharSelScreen(tFE3DModule* module)
    : cFE3DRiderScreen(module)
{
    UnknownBA0 = 0;
    UnknownBA4 = 0;
    reinterpret_cast<tUnknown1E9478*>(reinterpret_cast<char*>(module) + 0x40)
        ->func_001E9528(reinterpret_cast<int>(module) + 0x10, reinterpret_cast<int>(module) + 0x28);
    UnknownB38 = 4;
    UnknownB90 = 0;
    UnknownBA8 = D_002852F8.Unknown6DC;
    D_002C48B0 = 0;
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

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171688__18cFE3DCharSelScreeniP16cFE3DBoardObject);
#ifdef SKIP_ASM
// 94%: the same calls; register assignment differs.
void cFE3DCharSelScreen::func_00171688(int player, cFE3DBoardObject* board)
{
    int id = func_00171770(func_0016F348(player));
    if (id != UnknownB3C->func_00168268(player)) {
        D_0027A598.func_001540A8(player, id);
        func_0017C308();
        D_002C48B0 = func_0016F2D8(func_0016F348(UnknownB3C->Unknown46C), UnknownB3C->Unknown46C);
        board->func_0017BE90();
        board->func_0017AF68();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171770__18cFE3DCharSelScreeni);
#ifdef SKIP_ASM
// 91%: the same calls; register assignment differs.
int cFE3DCharSelScreen::func_00171770(int id)
{
    int result = -1;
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

INCLUDE_ASM("_Unknown/tu_00170B68", func_001717E8);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171AF8);

INCLUDE_ASM("_Unknown/tu_00170B68", func_00171DC0);
#ifdef SKIP_ASM
// Updates the screen; while the gallery's banks are loading, keeps the model views' poses going.
extern "C" void func_00171DC0(cFE3DCharSelScreen* screen)
{
    screen->cFE3DScreen::func_0016CF38();
    if (D_002795B8.func_00146C50()) {
        cFE3DModelView* view = *reinterpret_cast<cFE3DModelView**>(reinterpret_cast<char*>(screen) + 0xB90);
        if (view) {
            int i = 1;
            do {
                if (i == 2) {
                    *reinterpret_cast<int*>(reinterpret_cast<char*>(view) + 0x2C0) = 1;
                } else {
                    *reinterpret_cast<int*>(reinterpret_cast<char*>(view) + 0x2C0) = 0;
                }
                view->func_00168BD8();
                *reinterpret_cast<int*>(reinterpret_cast<char*>(view) + 0x2C0) = 0;
            } while (i++ < 2);
        }
    }
    screen->UnknownBA4->func_001748C0();
}
#endif
#ifdef SKIP_ASM
void cFE3DCharSelScreen::func_0016CF38()
{
    cFE3DRiderScreen::func_0016CF38();
    if (D_002795B8.func_00146C50()) {
        cFE3DBoardObject* board = UnknownB90;
        if (board) {
            for (int i = 1; i < 2; i++) {
                board->Unknown2C0 = i == 2;
                board->func_00168BD8();
                board->Unknown2C0 = 0;
            }
        }
    }
    UnknownBA4->func_001748C0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_0016CF98__18cFE3DCharSelScreeni);
#ifdef SKIP_ASM
void cFE3DCharSelScreen::func_0016CF98(int arg)
{
    func_0017C140(arg);
    UnknownB3C->func_001686C0(arg);
    UnknownBA4->func_001748C8(arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_00170AB0__18cFE3DCharSelScreen);
#ifdef SKIP_ASM
int cFE3DCharSelScreen::func_00170AB0()
{
    int flags = func_0016DE00(UnknownB3C->Unknown46C)->Unknown98 & 8;
    return flags != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", func_0016F8F8__18cFE3DCharSelScreen);
#ifdef SKIP_ASM
void cFE3DCharSelScreen::func_0016F8F8()
{
    cFE3DScreen::func_0016F8F8();
    if (func_00165A30(0.0f, 4.0f, 0.0f)) {
        float value;
        float period;
        func_00165A98(&value, &period);
        func_00165AC0(0.0f, 4.0f);
        float alpha = (UnknownC - 1.0f) * 0.5f * 5.5f + 0.5f;
        int selected = func_00171770(func_0016F348(UnknownB3C->Unknown46C));
        for (unsigned int i = 0; i < 8; i++) {
            int object = D_00280FE0[i].Object;
            if (func_0016EB38(object)) {
                func_0016E100(object);
                if (selected == D_00280FE0[i].Id) {
                    func_0016E340(object, UnknownC);
                }
                func_0016F770(object, alpha);
            }
        }
        func_00165AB0(value, period);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00170B68", _GLOBAL_$I$func_00170B68__11tFE3DColourfff);

INCLUDE_ASM("_Unknown/tu_00170B68", func_001720B0__FPCi);
#ifdef SKIP_ASM
bool func_001720B0(const int* object)
{
    return object[0xBA0 / 4] == 0;
}
#endif
