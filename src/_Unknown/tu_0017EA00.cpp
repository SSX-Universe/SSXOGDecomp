// The load screen ("Loading...") and the flipbook screen (trick book, "%2d OF 50 TRICKS COMPLETED"). SSX
// Tricky's cFE3DStateTrickBook by role.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "render/unknown295e90.h"
#include "fe/fe3dscreen.h"
#include "main/gametable.h"
extern cGameData gGameData;
#include "bxassert.h"
#include "realmem.h"
#include "main/loadmodules.h"
#include "render/unknown337fe8.h"
extern cUnknown295E90 D_00295E90;
extern c2DRender gShapeRenderer;
extern int D_00284118[];
extern int D_00284DF0[];
extern int D_00284E18[];
extern int D_00285048[];
#include "sound/bxaudio.h"
#include "render/font.h"
#include "render/ps2graphicsman.h"
#include "_Unknown/tu_0019AA08.h"
#include "bx/appman.h"
#include "stdio.h"
struct tFE3DTrickMark { // a character of a trick's name that is drawn as a model (descriptive name)
    char Key;
    float Scale;
    int OffsetX;
    int OffsetY;
    int Width;
    int Used;
    int Object;
    int Second;
};
struct tFE3DTrickName { // descriptive name
    const char* Name;
    int Kind;
};
class cCourseData;
extern cCourseData gCourseData;
extern cBXAudio* gpBXAudio;
extern tFE3DTrickMark D_00284EA8[13];
extern tFE3DTrickName D_00284128[];
extern int D_00284DA8[];
extern int D_00284DC8[];
extern int D_00284E38[];
extern const char* kTrickBookPictures[];
extern int D_00284E78[];
extern int D_00284E98[];
extern char D_00285070[];
extern char D_002C4CE8[];
int ASYNCFILE_load(const char* name, int flags);
int ASYNCFILE_release(int handle, void** out, int* size);
int ASYNCFILE_getstatus(int handle);
bool func_00165A30(float x, float length, float rate);
void func_00165A98(float* value, float* period);
void func_00165AB0(float value, float period);
void func_00165AC0(float delta, float period);
float func_00165B08(float from, float to);
float fSin(float angle);
float fCos(float angle);
unsigned short* func_0019A998(int id);
extern "C" {
void USTR_copy(unsigned short* to, const unsigned short* from);
int USTR_length(const unsigned short* text);
void func_001A1260__5cFontffPCce(cFont* font, float x, float y, const char* format, ...);
void func_0017EE28(cFE3DScreen* screen, int from, int to);
void func_001808C8(cFE3DCharFlipbookScreen* screen);
void PopViewport(cUnknown295E90* manager);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", __15cFE3DLoadScreenP11tFE3DModule);
#ifdef SKIP_ASM
cFE3DLoadScreen::cFE3DLoadScreen(tFE3DModule* module)
    : cFE3DScreen(module)
{
    UnknownB38 = 8;
    UnknownB3C = module;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", _$_15cFE3DLoadScreen);
#ifdef SKIP_ASM
cFE3DLoadScreen::~cFE3DLoadScreen()
{
    if (gGameData.Unknown073C) {
        D_002913B0.Unknown13C4 = 1;
    } else {
        D_002913B0.Unknown13C4 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00170A90__15cFE3DLoadScreen);
#ifdef SKIP_ASM
// 88.46%: checked against the assembly; the behaviour is the same; retail sets $a1 to 0 before the first call,
// whose callee ignores it
void cFE3DLoadScreen::func_00170A90()
{
    func_0016FF58();
    for (int i = 0; i < 2; i++) {
        func_0016EB08((i << 24) | 0x1B0);
        func_0016EB08((i << 24) | 0x364);
        func_0016EB08((i << 24) | 0x1B1);
        func_0016EB08((i << 24) | 0x365);
    }
    func_0016EB08(0x35A);
    func_0016EB08(0x35B);
    func_0016EB08(0x358);
    func_0016EB08(0x359);
    func_0016ECA0(D_00284118, 0, -1);
    func_0016EB08(0x16C);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0016DC60__15cFE3DLoadScreen);
#ifdef SKIP_ASM
int cFE3DLoadScreen::func_0016DC60()
{
    if (gpBXAudio->isNarratorDone()) {
        UnknownB3C->func_00168290();
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0016CF38__15cFE3DLoadScreen);
#ifdef SKIP_ASM
void cFE3DLoadScreen::func_0016CF38()
{
    cFE3DScreen::func_0016CF38();
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0016CF98__15cFE3DLoadScreeni);
#ifdef SKIP_ASM
void cFE3DLoadScreen::func_0016CF98(int arg)
{
    cFE3DScreen::func_0016CF98(arg);
    if (UnknownB3C->Unknown4EC == 2) {
        D_00295E90.func_0011ECD8(-1, 1);
        D_00295E90.func_0011ED48(3);
        gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
        gShapeRenderer.drawRect(-400.0f, -300.0f, 800.0f, 600.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EC58__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_0017EC58(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EC78__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_0017EC78(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", __23cFE3DCharFlipbookScreenP11tFE3DModulei);
#ifdef SKIP_ASM
// 70.6%: checked against the assembly; the same steps; register use in the loop differs
cFE3DCharFlipbookScreen::cFE3DCharFlipbookScreen(tFE3DModule* module, int player)
    : cFE3DRiderScreen(module)
{
    UnknownB38 = 6;
    UnknownBA0 = D_00284E18[gGameData.getRiderId(player)];
    ASSERT(UnknownBA0 < 8);
    UnknownBA4 = 0;
    UnknownBAC = 0;
    UnknownBB0 = 0;
    UnknownC80 = reinterpret_cast<tFE3DTrickBits*>(gGameData.getTrickBook(player));
    UnknownBB4 = 0;
    UnknownC88 = 0;
    UnknownC8C = 0;
    for (int i = 0; i < 50; i++) {
        int trick = UnknownBAC + i;
        if (UnknownC80->isDone(trick) || UnknownC80->isNew(trick)) {
            UnknownBB4++;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", _$_23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
// 96.87%: checked against the assembly; the behaviour is the same; retail has a lone li $v1,1 before the release
// call
cFE3DCharFlipbookScreen::~cFE3DCharFlipbookScreen()
{
    if (UnknownC94) {
        ASYNCFILE_cancel(UnknownC90);
        void* data = 0;
        int size = 0;
        ASSERT(ASYNCFILE_release(UnknownC90, &data, &size));
    } else {
        REAL__MEM_free(UnknownC84);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EE28);
#ifdef SKIP_ASM
// 0.0%: checked against the assembly; the same loads and the same store; retail copies the pairs through the stack
// Gives one object the texture of another's model.
extern "C" void func_0017EE28(cFE3DScreen* screen, int from, int to)
{
    char* objects[2];
    objects[0] = reinterpret_cast<char*>(screen->func_0016DD88(from));
    objects[1] = reinterpret_cast<char*>(screen->func_0016DD88(to));
    char* materials[2];
    for (int i = 0; i < 2; i++) {
        int index = *reinterpret_cast<int*>(*reinterpret_cast<char**>(objects[i] + 0x4C) + 0xCC);
        char* entry = *reinterpret_cast<char**>(*reinterpret_cast<char**>(reinterpret_cast<char*>(&gCourseData) + 0x18)
                                                + index * 8);
        materials[i] = *reinterpret_cast<char**>(entry + 0x24);
    }
    *reinterpret_cast<int*>(materials[1] + 0x24) = *reinterpret_cast<int*>(materials[0] + 0x24);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EF40__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
// 87.3%: checked against the assembly; the same steps; register use in the loop differs
void cFE3DCharFlipbookScreen::func_0017EF40()
{
    if (!UnknownC94) {
        for (int i = 0; i < 10; i++) {
            D_00295E90.func_001BE3C0(static_cast<SHAPE*>(SHAPE_pointer(UnknownC84, UnknownBAC + i)), D_00285048[i]);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017EFC8__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
// 64.6%: checked against the assembly; the same steps; register use in the loop differs
void cFE3DCharFlipbookScreen::func_0017EFC8()
{
    for (int i = 0; i < 50; i++) {
        if (!UnknownC80->isDone(i) && !UnknownC80->isNew(i)) {
            unsigned int* shape = reinterpret_cast<unsigned int*>(SHAPE_pointer(UnknownC84, i));
            unsigned char* palette = 0;
            if (*shape & 0xFFFFFF00) {
                palette = reinterpret_cast<unsigned char*>(shape) + (static_cast<int>(*shape) >> 8);
            }
            int parts = 3;
            unsigned char* colour = palette + 0x10;
            for (int j = 0; j < *reinterpret_cast<short*>(palette + 4); j++) {
                int grey = (colour[0] + colour[1] + colour[2]) / parts;
                colour[2] = grey;
                colour[0] = grey;
                colour[1] = grey;
                colour += 4;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017F0F0__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
// 60.2%: checked against the assembly; the same steps; register use in the loop differs
void cFE3DCharFlipbookScreen::func_0017F0F0()
{
    for (int i = 0; i < 10; i++) {
        int trick = UnknownBAC + i;
        if (UnknownC80->UnknownC[trick >= 31] & (1 << (trick >= 31 ? trick - 30 : trick))) {
            func_0016EAE0(D_00284DF0[i]);
        } else {
            func_0016EB08(D_00284DF0[i]);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00170A90__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
// 93.5%: checked against the assembly; register choice and the loops over the pages (retail also passes 1 to func_0016FF58, which ignores it)
// Sets the flipbook up: the ten tricks shown, the file of the pages' pictures being read, and every other object of
// the screen put away.
void cFE3DCharFlipbookScreen::func_00170A90()
{
    func_0016FF58();
    func_0016E858(0x362, 0xE);
    func_0016E858(0x363, 0xE);
    func_0016ECA0(D_00284E98, UnknownB3C->Unknown46C, -1);
    func_0016EB08(0x31A);
    int rider = UnknownBA0;
    UnknownB2C = reinterpret_cast<int>(D_00284E78);
    UnknownB28 = 0;
    func_0016E858(D_00284E38[rider], 8);
    func_0016E858(0x326, 8);
    for (int i = 9; i >= 0; i--) {
        func_0016E858(D_00284DC8[i], 9);
        func_0016EB08(D_00284DC8[i]);
        func_0016E858(D_00284DF0[i], 9);
        func_0016EB08(D_00284DF0[i]);
    }
    UnknownC84 = 0;
    int* pages = reinterpret_cast<int*>(UnknownBB8);
    UnknownC90 = ASYNCFILE_load(kTrickBookPictures[UnknownBA0], 0);
    UnknownC94 = 1;
    *reinterpret_cast<float*>(UnknownC98) = 0.0f;
    for (int j = 0; j < 10; j++) {
        cFE3DObject* object = func_0016DD88(D_00284DC8[j]);
        int index = *reinterpret_cast<int*>(*reinterpret_cast<char**>(reinterpret_cast<char*>(object) + 0x4C) + 0xCC);
        char* data = reinterpret_cast<char*>(&gCourseData);
        char* entry = *reinterpret_cast<char**>(*reinterpret_cast<char**>(data + 0x18) + index * 8);
        char* material = *reinterpret_cast<char**>(entry + 0x24);
        int texture = *reinterpret_cast<int*>(material + 0x24);
        D_00285048[j] = *reinterpret_cast<short*>(*reinterpret_cast<char**>(data + 0x20) + texture * 0xC + 4);
    }
    for (int k = 0; k < 50; k++) {
        pages[k] = k % 10;
    }
    func_0017EF40();
    func_0016E858(0x156, 9);
    func_0016EB08(0x156);
    func_0016E858(0x10C, 0xF);
    func_0016E858(0x10B, 0xF);
    func_0016E858(0x10A, 0xF);
    func_0016E858(0x109, 0xF);
    func_0016E858(0x137, 0xF);
    func_0016E858(0x126, 0xF);
    func_0016E858(0x138, 0xF);
    func_0016E858(0x125, 0xF);
    func_0016E858(0x13D, 0xF);
    func_0016E858(0x128, 0xF);
    func_0016E858(0x13C, 0xF);
    func_0016E858(0x127, 0xF);
    func_0016E858(0x112, 0xF);
    func_0016E858(0x113, 0xF);
    func_0016E858(0x114, 0xF);
    func_0016E858(0x115, 0xF);
    func_0016E858(0x101, 0xF);
    func_0016E858(0x10D, 0xF);
    func_0016E858(0x139, 0xF);
    func_0016E858(0x13A, 0xF);
    func_0016E858(0x13B, 0xF);
    func_0016E858(0x12A, 0xF);
    func_0016E858(0x129, 0xF);
    func_0016E858(0x31E, 0xF);
    func_0016E858(0x31F, 0xF);
    func_0016E858(0x320, 0xF);
    func_0016E858(0x321, 0xF);
    func_0016E858(0x31B, 0xF);
    func_0016E858(0x31C, 0xF);
    func_0016E858(0x31D, 0xF);
    func_0016E858(0x11E, 0xF);
    func_0016E858(0x11F, 0xF);
    func_0016E858(0x120, 0xF);
    func_0016EB08(0x11F);
    func_0016EB08(0x31C);
    func_0016EB08(0x31B);
    func_0016EB08(0x31D);
    func_0016EB08(0x11E);
    func_0016EB08(0x120);
    func_0016EB08(0x31E);
    func_0016EB08(0x320);
    func_0016EB08(0x31F);
    func_0016EB08(0x321);
    func_0016EB08(0x13A);
    func_0016EB08(0x139);
    func_0016EB08(0x13B);
    func_0016EB08(0x12A);
    func_0016EB08(0x129);
    func_0016EB08(0x10C);
    func_0016EB08(0x10B);
    func_0016EB08(0x109);
    func_0016EB08(0x10A);
    func_0016EB08(0x13D);
    func_0016EB08(0x128);
    func_0016EB08(0x137);
    func_0016EB08(0x126);
    func_0016EB08(0x13D);
    func_0016EB08(0x128);
    func_0016EB08(0x13C);
    func_0016EB08(0x127);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017F748__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
void cFE3DCharFlipbookScreen::func_0017F748()
{
    switch (UnknownBAC) {
    case 0:
    case 5:
    case 10:
        func_0016EAE0(0x11F);
        func_0016EAE0(0x31C);
        break;
    case 15:
        func_0016EAE0(0x11F);
        func_0016EAE0(0x31B);
        break;
    case 20:
    case 25:
    case 30:
        func_0016EAE0(0x11E);
        func_0016EAE0(0x31B);
        break;
    case 35:
        func_0016EAE0(0x11E);
        func_0016EAE0(0x31D);
        break;
    case 40:
        func_0016EAE0(0x120);
        func_0016EAE0(0x31D);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_001709F8__23cFE3DCharFlipbookScreeni);
#ifdef SKIP_ASM
// 95.56%: checked against the assembly; the behaviour is the same; retail shares other tails; a few registers
// The flipbook's input: opening and closing a trick's page, and moving the cursor over the fifty tricks, which are
// shown five to a row, two rows at a time.
int cFE3DCharFlipbookScreen::func_001709F8(int arg)
{
    const int rows[4] = {798, 799, 800, 801};
    const int details[11] = {314, 313, 315, 298, 297, 795, 797, 286, 288, 796, 287};
    int moved = 0;
    int buttons = func_001703B8(-1);
    if (UnknownBB0) {
        buttons &= 0xFFE1FFF0;
    }
    if ((buttons & 0x120) && !UnknownBB0) {
        gpBXAudio->PlayFrontEndSelect();
        UnknownB3C->func_00168030();
        return 3;
    }
    if (UnknownC94) {
        return 0;
    }
    if ((buttons & 0x880) || ((buttons & 0x120) && UnknownBB0)) {
        UnknownBB0 ^= 1;
        if (UnknownBB0) {
            gpBXAudio->func_00201138();
            func_0017EE28(this, D_00284DC8[UnknownBA4 - UnknownBAC], 0x156);
            func_0016EAE0(0x156);
            for (int i = 0; i < 10; i++) {
                func_0016EB08(D_00284DC8[i]);
                func_0016EB08(D_00284DF0[i]);
            }
            for (int j = 0; j < 4; j++) {
                func_0016EB08(rows[j]);
            }
            for (int k = 0; k < 11; k++) {
                func_0016EB08(details[k]);
            }
            int trick = UnknownBA4;
            tFE3DTrickBits* bits = UnknownC80;
            UnknownC8C = 0;
            UnknownC88 = 0;
            int word = trick >= 31;
            int bit = word ? trick - 30 : trick;
            if (bits->UnknownC[word] >> bit & 1) {
                bits->UnknownC[word] &= ~(1 << bit);
                bits->Unknown4[word] |= 1 << bit;
            }
        } else {
            func_0016EB08(0x156);
            for (int i = 0; i < 10; i++) {
                func_0016EAE0(D_00284DC8[i]);
            }
            func_0017F0F0();
            func_0017F748();
            if (UnknownBA4 >= 5) {
                func_0016EAE0(0x31E);
            }
            if (UnknownBA4 < 0x2D) {
                func_0016EAE0(0x320);
            }
        }
    }
    int before = UnknownBA4;
    if (buttons & 0x80004) {
        int next = UnknownBA4 + 1;
        if (next < 50) {
            UnknownBA4 = next;
            if (next % 5 != 0 || UnknownBA8 > 0) {
                moved = 1;
            } else {
                UnknownBA8++;
                if (next < 0x2D) {
                    func_0016EAE0(0x320);
                    if (UnknownBA4 < 0xA) {
                        func_0016EAE0(0x31E);
                    }
                } else {
                    UnknownC8C = 0;
                    func_0016EB08(0x320);
                    func_0016EB08(0x321);
                }
                moved = 1;
            }
        } else {
            gpBXAudio->func_001FAFA8();
        }
    }
    if (buttons & 0x100008) {
        if (UnknownBA4 > 0) {
            int previous = UnknownBA4 - 1;
            UnknownBA4 = previous;
            if (previous % 5 == 4 && UnknownBA8 > 0) {
                UnknownBA8--;
                if (previous >= 5) {
                    func_0016EAE0(0x31E);
                    if (UnknownBA4 < 0x28) {
                        func_0016EAE0(0x320);
                    }
                } else {
                    UnknownC88 = 0;
                    func_0016EB08(0x31E);
                    func_0016EB08(0x31F);
                }
            }
            moved++;
        } else {
            gpBXAudio->func_001FAFA8();
        }
    }
    if (buttons & 0x20001) {
        if (UnknownBA4 >= 5) {
            int previous = UnknownBA4 - 5;
            if (UnknownBA8 > 0) {
                UnknownBA4 = previous;
                UnknownBA8--;
            } else {
                UnknownBA4 = previous;
            }
            moved++;
            if (UnknownBA4 >= 5) {
                UnknownC88 = 0x1E;
                func_0016EB08(0x31E);
                func_0016EAE0(0x31F);
                if (UnknownBA4 < 0x28) {
                    func_0016EAE0(0x320);
                }
            } else {
                UnknownC88 = 0;
                func_0016EB08(0x31E);
                func_0016EB08(0x31F);
            }
        } else {
            gpBXAudio->func_001FAFA8();
        }
    }
    if (buttons & 0x40002) {
        int next = UnknownBA4 + 5;
        if (next < 50) {
            UnknownBA4 = next;
            if (UnknownBA8 <= 0) {
                UnknownBA8++;
            }
            moved++;
            if (UnknownBA4 < 0x2D) {
                UnknownC8C = 0x1E;
                func_0016EB08(0x320);
                func_0016EAE0(0x321);
                if (UnknownBA4 < 0xA) {
                    func_0016EAE0(0x31E);
                }
            } else {
                UnknownC8C = 0;
                func_0016EB08(0x320);
                func_0016EB08(0x321);
            }
        } else {
            gpBXAudio->func_001FAFA8();
        }
    }
    if (before != UnknownBA4) {
        func_0016E100(D_00284DC8[before - UnknownBAC]);
        func_0016E100(D_00284DF0[before - UnknownBAC]);
    }
    UnknownBAC = UnknownBA4 / 5 * 5 - UnknownBA8 * 5;
    if (moved) {
        gpBXAudio->PlayFrontEndSelect();
        func_0017EF40();
        func_0017F0F0();
        for (int i = 0; i < 11; i++) {
            func_0016EB08(details[i]);
        }
        func_0017F748();
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0016DC60__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
// 99.3%: register choice
// The flipbook's frame: the pulse of the chosen trick, the blinking of the arrows, and the pages' pictures once
// they have been read; then the input.
int cFE3DCharFlipbookScreen::func_0016DC60()
{
    func_00165A10(D_002852F8.Unknown6DC / 60.0f);
    if (func_00165A30(0.0f, 5.0f, 0.0f)) {
        float value;
        float period;
        func_00165A98(&value, &period);
        func_00165AC0(0.0f, 5.0f);
        float wave = fSin(func_00165B08(0.0f, 6.2831855f) * 4.0f);
        float pulse = (wave + 1.0f) / 11.0f + 1.01f;
        func_0016E100(D_00284DC8[UnknownBA4 - UnknownBAC]);
        func_0016E340(-1, pulse);
        func_0016E100(D_00284DF0[UnknownBA4 - UnknownBAC]);
        func_0016E340(-1, pulse);
        func_00165AB0(value, period);
    }
    if (--UnknownC88 == 1) {
        func_0016EAE0(0x31E);
        func_0016EB08(0x31F);
    }
    if (--UnknownC8C == 1) {
        func_0016EAE0(0x320);
        func_0016EB08(0x321);
    }
    if (UnknownC94 && ASYNCFILE_getstatus(UnknownC90) == 1) {
        int size = 0;
        ASYNCFILE_release(UnknownC90, reinterpret_cast<void**>(&UnknownC84), &size);
        UnknownC94 = 0;
        func_0017EFC8();
        func_0017EF40();
        for (int i = 0; i < 10; i++) {
            func_0016EAE0(D_00284DC8[i]);
        }
        func_0016EAE0(0x320);
        func_0016EAE0(0x11F);
        func_0016EAE0(0x31C);
        func_0017F0F0();
    }
    return func_001709F8(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0017E8C0__23cFE3DCharFlipbookScreenii);
#ifdef SKIP_ASM
void cFE3DCharFlipbookScreen::func_0017E8C0(int a, int b)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0016CF38__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
void cFE3DCharFlipbookScreen::func_0016CF38()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_0016CF98__23cFE3DCharFlipbookScreeni);
#ifdef SKIP_ASM
// 68%: checked against the assembly; registers, and the two loops over the name are laid out otherwise
// Draws the flipbook: the chosen trick's name with its buttons as models, its description, and how many tricks
// are completed.
void cFE3DCharFlipbookScreen::func_0016CF98(int arg)
{
    cUnknown19AA08 title;
    cUnknown19AA08 count;
    cFE3DScreen::func_0016CF98(arg);
    UnknownB3C->func_001686C0(arg);
    D_00295E90.SetDrawLayer(0xF);
    for (int i = 0; i < 13; i++) {
        func_0016EB08(D_00284EA8[i].Object);
        if (D_00284EA8[i].Second != -1) {
            func_0016EB08(D_00284EA8[i].Second);
        }
        D_00284EA8[i].Used = 0;
    }
    cFont* font = reinterpret_cast<cFont*>(reinterpret_cast<char*>(UnknownB3C) + 0x434);
    float* size = reinterpret_cast<float*>(reinterpret_cast<char*>(font) + 0x18);
    if (!UnknownC94) {
        const char* name = D_00284128[UnknownBA0 * 50 + UnknownBA4].Name;
        float fontWidth = size[0];
        float fontHeight = size[1];
        size[0] = fontWidth * 0.8f;
        size[1] = fontHeight * 0.8f;
        float width = 0.0f;
        for (const char* s = name; *s; s++) {
            char c = *s;
            int mark;
            for (mark = 0; mark < 13; mark++) {
                if (c == D_00284EA8[mark].Key) {
                    width += D_00284EA8[mark].Width * 0.8f;
                    break;
                }
            }
            if (mark == 13) {
                width += size[0] * font->charAdvance(c) * 1.6f * 0.8f;
            }
        }
        size[1] = fontHeight;
        size[0] = fontWidth;
        float x = -width * 0.5f;
        for (const char* t = name; *t; t++) {
            char c = *t;
            int mark;
            for (mark = 0; mark < 13; mark++) {
                if (c == D_00284EA8[mark].Key) {
                    break;
                }
            }
            if (mark == 13) {
                float tall = 0.8f;
                float drop = 0.0f;
                if (static_cast<unsigned int>(c - '(') < 2) {
                    tall = 1.4399999f;
                    drop = -4.0f;
                }
                char text[2];
                text[0] = c;
                text[1] = 0;
                float height = size[1];
                float wide = size[0];
                size[0] = wide * 0.8f;
                size[1] = height * tall * 0.8f;
                func_001A1260__5cFontffPCce(font, x / 1.6f, drop + 117.5f, text);
                float advance = size[0] * font->charAdvance(*t);
                size[1] = height;
                size[0] = wide;
                x += advance * 1.6f;
            } else {
                tFE3DTrickMark* entry = &D_00284EA8[mark];
                int object = entry->Used == 0 ? entry->Object : entry->Second;
                entry->Used++;
                func_0016EAE0(object);
                func_0016E100(object);
                func_0016E340(object, entry->Scale * 0.8f);
                func_0016DFF8(object, static_cast<int>(-x + entry->OffsetX * 0.8f),
                              static_cast<int>(entry->OffsetY * 1.25f + 188.0f));
                x += entry->Width * 0.8f;
            }
        }
    }
    title.func_0019AE30();
    title.Unknown1420 = 1;
    title.func_0019AF18(font);
    title.Unknown1424 = 0;
    title.func_0019AF40(-200.0f, -129.0f, 400.0f, 30.0f);
    if (!UnknownC94) {
        unsigned short text[0x200];
        ASSERT(UnknownBA0 < 8);
        USTR_copy(text, func_0019A998(D_00284DA8[UnknownBA0] + UnknownBA4));
        unsigned short* end = text + USTR_length(text);
        while (end > text && end[-1] == ' ') {
            end--;
        }
        *end = 0;
        title.func_0019B000(D_002C4CE8);
        title.func_0019AF58(text);
        title.func_0019AA58();
        int right = title.Unknown1440;
        int bottom = title.Unknown1444;
        right = -(right << 4) / 10;
        bottom -= 30;
        func_0016DFF8(0x13A, right - 50, bottom);
        func_0016DFF8(0x139, right - 50, bottom);
        func_0016DFF8(0x13B, right - 50, bottom);
        func_0016DFF8(0x12A, right - 30, bottom);
        func_0016DFF8(0x129, right - 10, bottom);
        switch (D_00284128[UnknownBA0 * 50 + UnknownBA4].Kind) {
        case 0:
            func_0016EAE0(0x13A);
            break;
        case 1:
            func_0016EAE0(0x139);
            break;
        case 4:
            func_0016EAE0(0x129);
        case 3:
            func_0016EAE0(0x12A);
        case 2:
            func_0016EAE0(0x13B);
            break;
        }
    }
    count.func_0019AE30();
    count.Unknown1420 = 1;
    count.func_0019AF18(font);
    count.Unknown1424 = 0;
    count.func_0019AF40(-200.0f, 164.0f, 400.0f, 30.0f);
    sprintf(D_00285070, "\\%2d OF 50 TRICKS COMPLETED", UnknownBB4);
    count.func_0019B000(D_00285070);
    count.func_0019AA58();
    if (UnknownC94) {
        *reinterpret_cast<float*>(UnknownC98) += 1.0f / 60.0f;
        func_001808C8(this);
    }
    D_00295E90.SetDrawLayer(0xC);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_001808C8);
#ifdef SKIP_ASM
// 91.51%: checked against the assembly; the behaviour is the same; the frame and the matrix copy
// Draws the loading notice with its turning disc while the pages' pictures are read.
extern "C" void func_001808C8(cFE3DCharFlipbookScreen* screen)
{
    ASSERT(D_00295E90.View < 3);
    D_00295E90.Views[D_00295E90.View + 1] = D_00295E90.Views[D_00295E90.View];
    float width = D_002913B0.Unknown240;
    float height = D_002913B0.Unknown244;
    D_00295E90.View++;
    D_00295E90.SetViewportWindow(0.0f, 0.0f, width, height);
    D_00295E90.setOrtho(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    cFont* font = reinterpret_cast<cFont*>(reinterpret_cast<char*>(screen->UnknownB3C) + 0x400);
    func_001A1260__5cFontffPCce(font, 560.0f, 367.0f, "Loading...");
    float turn = fCos(*reinterpret_cast<float*>(screen->UnknownC98) * 1.5707964f) * 40.5f;
    float x = 540.0f - turn * 0.5f;
    D_00295E90.func_0011ECD8(*reinterpret_cast<int*>(reinterpret_cast<char*>(screen->UnknownB3C) + 0x468), 1);
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    gShapeRenderer.func_0019FB08(x + 2.0f, 356.5f, turn, 45.0f, 0.44313726f, 0.36862746f, 0.68235296f, 0.8f);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    gShapeRenderer.func_0019FB08(x, 354.5f, turn, 45.0f, 0.44313726f, 0.36862746f, 0.68235296f, 0.8f);
    PopViewport(&D_00295E90);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00170AB8__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
int cFE3DCharFlipbookScreen::func_00170AB8()
{
    return -0x1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00170AB0__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
int cFE3DCharFlipbookScreen::func_00170AB0()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", _GLOBAL_$I$__15cFE3DLoadScreenP11tFE3DModule);

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00180C08__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_00180C08(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00180C28__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_00180C28(cUnknown295E90* graphics, int layer)
{
    D_002913B0.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00180C38__14cUnknown295E90);
#ifdef SKIP_ASM
// 30.4%: checked against the assembly; the same calls; the view is reloaded differently between them
void cUnknown295E90::func_00180C38()
{
    View--;
    SetViewportWindow(Views[View].X, Views[View].Y, Views[View].W, Views[View].H);
    if (Views[View].Unknown00 == 0) {
        func_00131958(Views[View].Unknown1C, Views[View].Unknown14, Views[View].Unknown18);
    } else {
        setOrtho(Views[View].Unknown20, Views[View].Unknown24, Views[View].Unknown28, Views[View].Unknown2C,
                 Views[View].Unknown14, Views[View].Unknown18);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00180D48__14cUnknown295E90fff);
#ifdef SKIP_ASM
void cUnknown295E90::func_00180D48(float fov, float zNear, float zFar)
{
    tView& view = Views[View];
    view.Unknown00 = 0;
    view.Unknown14 = zNear;
    view.Unknown18 = zFar;
    view.Unknown1C = fov;
    D_002913B0.SetViewportPerspective(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", func_00180DA0__14cUnknown295E90ffff);
#ifdef SKIP_ASM
void cUnknown295E90::func_00180DA0(float x, float y, float w, float h)
{
    Views[View].X = x;
    Views[View].Y = y;
    Views[View].W = w;
    Views[View].H = h;
    D_002913B0.SetViewportWindow(x, y, w, h);
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
int D_00284118[3] = { 364, -1, -1 };

int D_00284DA8[8] = { 560, 610, 660, 710, 760, 810, 860, 910 };

int D_00284DC8[10] = { 352, 351, 350, 349, 348, 816, 815, 814, 813, 812 };

int D_00284DF0[10] = { 347, 346, 345, 344, 343, 811, 810, 809, 808, 807 };

// Per rider: which run of 50 entries of D_00284128 is theirs.
int D_00284E18[8] = { 2, 3, 7, 0, 1, 6, 5, 4 };

int D_00284E38[8] = { 341, 340, 334, 339, 336, 338, 337, 335 };

// Each rider's trick book picture.
const char* kTrickBookPictures[8] = {
    "data/textures/tb_mac.ssh", "data/textures/tb_moby.ssh", "data/textures/tb_hiro.ssh",
    "data/textures/tb_kaori.ssh", "data/textures/tb_elise.ssh", "data/textures/tb_jp.ssh",
    "data/textures/tb_zoe.ssh", "data/textures/tb_jurg.ssh",
};

int D_00284E78[8] = { -3, 371, -11, 0, 484, 560, -999, -999 };

int D_00284E98[3] = { 794, -1, -1 };

int D_00285048[10] = { 0 };

char D_00285070[32] = { 0 };

// The characters of a trick's name that are drawn as models.
tFE3DTrickMark D_00284EA8[13] = {
    { 37, 1.6f, -70, -16, 60, 0, 311, 294 }, { 38, 1.6f, -70, -16, 60, 0, 312, 293 },
    { 42, 1.6f, -70, -16, 60, 0, 316, 295 }, { 39, 1.6f, -70, -16, 60, 0, 317, 296 },
    { 64, 1.5f, -60, -16, 38, 0, 257, 269 }, { 97, 1.0f, -54, -16, 30, 0, 265, -1 },
    { 100, 1.0f, -56, -16, 30, 0, 266, -1 }, { 119, 1.0f, -56, -16, 30, 0, 267, -1 },
    { 120, 1.0f, -56, -16, 30, 0, 268, -1 }, { 113, 1.0f, -56, -16, 30, 0, 276, -1 },
    { 101, 1.0f, -56, -16, 30, 0, 275, -1 }, { 122, 1.0f, -56, -16, 30, 0, 277, -1 },
    { 99, 1.0f, -56, -16, 30, 0, 274, -1 },
};

tFE3DTrickName D_00284128[400] = {
    { "%'", 0 }, { "'&", 0 }, { "'*&", 0 }, { "%&'*", 0 }, { "%&@", 0 }, { "%'*@", 0 }, { "'*", 0 }, { "%*", 0 },
    { "%'*", 0 }, { "&*%@", 0 }, { "(aORd360) &*", 0 }, { "'* TO %'", 0 }, { "%* TO &'", 0 }, { "%&' TO '*", 0 },
    { "'*% TO %&*", 0 }, { "'*& TO %&'*", 0 }, { "(aORd360) %", 0 }, { "(aORd360) %*", 0 }, { "(aORd180) %&", 0 },
    { "'*& TO &* ", 0 }, { "w360 %* TO '&@", 1 }, { "(aORd540+w360) ", 1 }, { "(aORd720) '*@", 1 },
    { "(aORd360+x360) '&@", 1 }, { "w360 '*", 1 }, { "(aORd180+w360) &'*", 1 }, { "(aORd180+w360) '%@", 1 },
    { "(aORd720) %*@", 1 }, { "(aORd900) %'@", 1 }, { "x360 %&'@", 1 }, { "(aORd360+w360) %'&@ TO %'*", 1 },
    { "(aORd360+x360) %&'*@ TO &*'", 1 }, { "(aORd720+w360) %&'*", 1 }, { "(aORd900) '*@ TO %&@", 1 },
    { "(aORd360+w360) &@ TO &*%@", 1 }, { "(aORd1260) '@", 1 }, { "(aORd720+w360) %&*", 1 },
    { "(aORd540+x360)", 1 }, { "(aORd540+w360) '*", 1 }, { "(aORd1080) %*", 1 }, { "(aORd720+x360) %& TO %'@", 2 },
    { "(aORd720+w360) %&'* TO %*@", 2 }, { "(aORd720+x720) &*@ TO '", 2 }, { "(aORd1080+x720) &*%@", 2 },
    { "(aORd540+x360) '% TO *&", 2 }, { "(aORd900+x360) '@ TO &", 2 }, { "(aORd1440+x360)", 2 },
    { "(aORd1080+w360)", 2 }, { "(aORd1260+w360) '* TO %&", 2 }, { "(aORd1080+w720) %*", 2 }, { "%'", 0 },
    { "&*", 0 }, { "%'*", 0 }, { "%'&", 0 }, { "&*'", 0 }, { "&*%", 0 }, { "%*@", 0 }, { "%'@", 0 }, { "%'*@", 0 },
    { "(aORd360)", 0 }, { "%&'*@", 0 }, { "x360", 0 }, { "(aORd540) %*'", 0 }, { "(aORd540) '", 0 },
    { "(aORd180) %& TO '*", 0 }, { "w360", 0 }, { "(aORd720)", 0 }, { "x360 *", 0 }, { "(aORd360) %", 0 },
    { "(aORd360) &*@", 0 }, { "(aORd540) %'*@", 1 }, { "(aORd540+w360)", 1 }, { "(aORd900) %&@", 1 },
    { "(aORd720) '*@", 1 }, { "x360 %@", 1 }, { "w360 &'*@", 1 }, { "(aORd720) %'@", 1 },
    { "(aORd540) '& TO %*", 1 }, { "w360 %&*@", 1 }, { "(aORd900) %&'@", 1 }, { "(aORd540+x360)", 1 },
    { "(aORd900) '&", 1 }, { "(aORd900) &*@", 1 }, { "(aORd540+x360) *@", 1 }, { "(aORd360+w360) %'@", 1 },
    { "(aORd1260) '&", 1 }, { "(aORd1080) '@", 1 }, { "x720 &@", 1 }, { "(aORd540+w360) %&@", 1 },
    { "(aORd540+x360) &*@", 1 }, { "(aORd360+x360) '&@", 2 }, { "(aORd360+w360) &@ TO &*%@", 2 },
    { "(aORd720+w360) %&'*", 2 }, { "(aORd900) %*@", 2 }, { "(aORd360+x360) * TO ' TO * TO % TO &", 2 },
    { "x720 &* TO '@", 2 }, { "(aORd900+w720) *", 2 }, { "(aORd720+w360) %&'* TO %*@", 2 },
    { "(aORd1080+x720) %* TO *@", 2 }, { "(aORd900) '*@ TO %&@", 2 }, { "&", 0 }, { "%&", 0 }, { "%*", 0 },
    { "&*%", 0 }, { "%&'*", 0 }, { "'@", 0 }, { "'&@", 0 }, { "%&'@", 0 }, { "%&'*@", 0 }, { "(aORd360)", 0 },
    { "(aORd360) '@", 0 }, { "(aORd360) '*%&", 0 }, { "(aORd180) &*@", 0 }, { "(aORd180) * TO %", 0 },
    { "w360 '", 0 }, { "(aORd360) '%", 0 }, { "(aORd360) %&'@", 0 }, { "(aORd360) %&'*@", 0 }, { "x360", 0 },
    { "w360", 0 }, { "x360 *&@", 1 }, { "(aORd540) %*", 1 }, { "(aORd720) %* TO '&@", 1 },
    { "(aORd360+x360) '*@ TO &", 1 }, { "w360 '&", 1 }, { "(aORd360+x360)", 1 }, { "(aORd1080)", 1 },
    { "(aORd360) %*@", 1 }, { "(aORd720) *", 1 }, { "'*@ TO %&@", 1 }, { "(aORd360+x360) %'", 1 },
    { "(aORd360+w360) '* TO %'*@", 1 }, { "(aORd360+w360) %'TO %'*@", 1 }, { "(aORd720) %'* TO %&'@", 1 },
    { "(aORd360+w360) &@ ", 1 }, { "(aORd540+w360)", 1 }, { "(aORd540+x360)", 1 }, { "(aORd720+x360)", 1 },
    { "w360 %&'*@", 1 }, { "x720 %&*", 1 }, { "w720 %&'*@", 2 }, { "(aORd900) '*@ TO %&@", 2 },
    { "(aORd720+w720) %&'* TO %'@", 2 }, { "x1080", 2 }, { "(aORd540+x360) '*@", 2 }, { "x360 %&@ TO '*@", 2 },
    { "(aORd360+w720) &@", 2 }, { "x720 %&'* TO %*@", 2 }, { "(aORd720+w720) '@ TO %&'*", 2 },
    { "(aORd1080+x720)", 2 }, { "&*", 0 }, { "*", 0 }, { "%'", 0 }, { "%*", 0 }, { "%'&", 0 }, { "&*'", 0 },
    { "%'*@", 0 }, { "%&*@", 0 }, { "&'@", 0 }, { "%&'@", 0 }, { "(aORd360) %*@", 0 }, { "(aORd540) '@", 0 },
    { "%&'* TO %'*", 0 }, { "(aORd360) &*", 0 }, { "x360", 0 }, { "(aORd360) '*", 0 }, { "w360", 0 },
    { "x360 %", 0 }, { "(aORd360) %'*", 0 }, { "%'* TO &'*", 0 }, { "w360 %*", 1 }, { "(aORd720) &*", 1 },
    { "(aORd720) &'", 1 }, { "(aORd360+w360)", 1 }, { "x360 '", 1 }, { "w360 &'*", 1 }, { "(aORd720) %'", 1 },
    { "(aORd540) %&'*@", 1 }, { "(aORd540) %&*", 1 }, { "(aORd720) %'*", 1 }, { "(aORd360+x360) %&", 1 },
    { "(aORd900) '& TO %*", 1 }, { "(aORd900) %&@", 1 }, { "x360 '*%&@", 1 }, { "(aORd900) %'*@", 1 },
    { "(aORd900) %' TO &*", 1 }, { "(aORd540+x360)", 1 }, { "w360 '*", 1 }, { "(aORd900) %'", 1 },
    { "(aORd360+x360) &'@", 1 }, { "(aORd540+w360) '*%@", 2 }, { "(aORd540+w360) '*% TO &'*", 2 },
    { "(aORd540+x360) '* TO % &@", 2 }, { "(aORd540+w360) '*& TO ' TO &*", 2 },
    { "(aORd540+w360) %'&*@ TO '&", 2 }, { "(aORd900) '*%&@ TO &'*@", 2 }, { "(aORd720+w720) %&'*", 2 },
    { "(aORd540+x360) &' TO  %*", 2 }, { "(aORd1080+w720) &'", 2 }, { "(aORd1080+x720) %'* TO  &'*", 2 },
    { "%&", 0 }, { "%'", 0 }, { "'&", 0 }, { "%'*", 0 }, { "&*'", 0 }, { "%&'*", 0 }, { "&@", 0 }, { "%&@", 0 },
    { "%'*@", 0 }, { "%'&@", 0 }, { "(aORd360) &*@", 0 }, { "(aORd360) '* TO %&", 0 }, { "(aORd720) %&", 0 },
    { "x360 % TO &", 0 }, { "(aORd360) %&*@", 0 }, { "(aORd540)", 0 }, { "(aORd360) &'*@", 0 },
    { "(aORd360+x360)", 0 }, { "(aORd360+w360)", 0 }, { "(aORd360) %", 0 }, { "(aORd720) % TO *", 1 },
    { "(aORd540+w360)", 1 }, { "(aORd540+x360)", 1 }, { "(aORd360+x360) '@", 1 }, { "(aORd900) '%", 1 },
    { "(aORd540+w360) %&", 1 }, { "(aORd360+x360) % TO &", 1 }, { "(aORd720) &'", 1 }, { "x360 &'*", 1 },
    { "(aORd180+w360) &*", 1 }, { "w720 *@", 1 }, { "(aORd900) ' TO * TO &", 1 }, { "(aORd540+w360) %*", 1 },
    { "(aORd900) %&'*", 1 }, { "(aORd540+x360) %&", 1 }, { "(aORd360+w360) &' TO *%", 1 },
    { "(aORd540+w360) *", 1 }, { "(aORd900) &", 1 }, { "(aORd360+x360) * TO &", 1 }, { "(aORd360+x360) '*", 1 },
    { "(aORd1080) *@ TO &@", 2 }, { "(aORd900+w720)", 2 }, { "(aORd1080) %&'*@", 2 },
    { "(aORd1080+x720) %&'*", 2 }, { "(aORd1080+w720) ' TO &", 2 }, { "(aORd1080) %&'", 2 },
    { "(aORd900+w360)", 2 }, { "x720 %&'*", 2 }, { "(aORd720+w360)  %'*@", 2 }, { "(aORd1080+w360)", 2 },
    { "*", 0 }, { "%", 0 }, { "%*", 0 }, { "&'*", 0 }, { "'%&", 0 }, { "*%&", 0 }, { "'*@", 0 }, { "%*@", 0 },
    { "&'*@", 0 }, { "(aORd180) &", 0 }, { "(aORd540) '*", 0 }, { "(aORd540) ", 0 }, { "(aORd360) '", 0 },
    { "(aORd180) %&", 0 }, { "(aORd360) %*", 0 }, { "(aORd180) &'", 0 }, { "(aORd540) %'*", 0 }, { "x360", 0 },
    { "%& TO '*@", 0 }, { "(aORd720)", 0 }, { "(aORd900)", 1 }, { "(aORd360+x360)", 1 }, { "w360 %* TO '*", 1 },
    { "(aORd720) &*", 1 }, { "w360 '", 1 }, { "(aORd720) %&", 1 }, { "(aORd360+w360) &*", 1 },
    { "(aORd720+w360)", 1 }, { "x360 %'", 1 }, { "(aORd720) %'*", 1 }, { "(aORd540+w360)", 1 },
    { "(aORd900) '%&", 1 }, { "(aORd360+w360) &' TO *", 1 }, { "(aORd540+x360)", 1 }, { "(aORd900) %*@", 1 },
    { "(aORd180+x360) %&'* TO %'*", 1 }, { "(aORd900) &* TO %'", 1 }, { "(aORd360+x360) %& TO  %", 1 },
    { "(aORd540+x360) &'", 1 }, { "(aORd360+w360) %&@", 1 }, { "(aORd1260+w360)", 2 }, { "(aORd1080+x720) %", 2 },
    { "(aORd720+w360) %&'*", 2 }, { "(aORd1260+x720)", 2 }, { "(aORd540+x360) %* TO &'", 2 },
    { "(aORd360+w360) %&'*@ TO %&*'", 2 }, { "(aORd360+w360) %&'* TO '*", 2 }, { "(aORd1080+w360) &'*", 2 },
    { "(aORd720+x360) %& TO %'@", 2 }, { "w1080 &", 2 }, { "'", 0 }, { "*", 0 }, { "'*", 0 }, { "%'", 0 },
    { "&*", 0 }, { "'&", 0 }, { "%'&", 0 }, { "%&'*", 0 }, { "'*@", 0 }, { "%'*@", 0 }, { "x360 ", 0 },
    { "(aORd540) &%'", 0 }, { "(aORd720)", 0 }, { "(aORd540) '", 0 }, { "x360 &%'", 0 }, { "(aORd540) %'", 0 },
    { "w360 %'*", 0 }, { "w360", 0 }, { "(aORd540) &%'*", 0 }, { "(aORd180) &*%", 0 }, { "(aORd360+x360) %'*", 1 },
    { "(aORd720) &'@", 1 }, { "(aORd180+w360) '@", 1 }, { "(aORd1080)", 1 }, { "(aORd900) &*%", 1 },
    { "w360 '*", 1 }, { "(aORd360+w360) &*", 1 }, { "(aORd900) '*@", 1 }, { "(aORd180+x360) %*", 1 },
    { "x360 %&'*@", 1 }, { "(aORd900) '%", 1 }, { "(aORd540+w360)", 1 }, { "(aORd900) &*@", 1 },
    { "(aORd360+x360) %&@", 1 }, { "(aORd720) %'*@", 1 }, { "(aORd540+x360)", 1 }, { "(aORd540+x360) %'@", 1 },
    { "(aORd900) %*@", 1 }, { "(aORd540+w360) '*", 1 }, { "(aORd360+w360) ' TO %", 1 },
    { "(aORd180+x360) '* TO %&@", 2 }, { "(aORd1080) '*@ TO %&@", 2 }, { "(aORd360+w360) &@ TO &'%@", 2 },
    { "x720 &*@ TO '", 2 }, { "w720 %'@ TO *", 2 }, { "(aORd900+x360) %&'* TO  %'@", 2 },
    { "(aORd900+x720) '*", 2 }, { "(aORd900+w720) %&'@", 2 }, { "(aORd720+w360) &*% TO &'@", 2 },
    { "(aORd720+x360) %& TO %'&@", 2 }, { "%", 0 }, { "'*", 0 }, { "%'", 0 }, { "&*", 0 }, { "%'*", 0 },
    { "%'&", 0 }, { "&*%", 0 }, { "&@", 0 }, { "%@", 0 }, { "&*@", 0 }, { "(aORd540) %'*", 0 }, { "%&'*@", 0 },
    { "(aORd360) %*", 0 }, { "(aORd180) %&*@", 0 }, { "x360", 0 }, { "(aORd540) *", 0 },
    { "(aORd180) '& TO %*", 0 }, { "(aORd360) %'", 0 }, { "(aORd360) '*@", 0 }, { "w360", 0 },
    { "(aORd720) '*%&", 1 }, { "(aORd720) %'@", 1 }, { "(aORd900) &@", 1 }, { "x360 %@", 1 }, { "w360 '*&@", 1 },
    { "(aORd900) *&", 1 }, { "(aORd720) %&'", 1 }, { "w360 '&", 1 }, { "x360 %&*", 1 }, { "(aORd1080)", 1 },
    { "(aORd900) '*@", 1 }, { "(aORd540+w360)", 1 }, { "(aORd540+x360)", 1 }, { "(aORd540+w360) %*@", 1 },
    { "(aORd360+w360) %&'* TO  %&'", 1 }, { "(aORd540+x360) %'*@", 1 }, { "(aORd540+x360) %@", 1 },
    { "(aORd360+w360) %&*@", 1 }, { "(aORd540+w360) %'*@", 1 }, { "(aORd540+x360) %&'*@", 1 },
    { "(aORd360+w360) %* TO '&", 2 }, { "(aORd360+x360) %*@ TO '&@", 2 }, { "(aORd720+w360) %'@", 2 },
    { "(aORd540+w360) &* TO %'@", 2 }, { "(aORd540+w360) &*@ TO %&'*@", 2 }, { "(aORd900+w720) % TO %'", 2 },
    { "(aORd900+x720) %' TO %'*", 2 }, { "(aORd1080+x720) %&@", 2 }, { "(aORd900) &*@", 2 },
    { "(aORd1080+x720) *@", 2 },
};
#endif
