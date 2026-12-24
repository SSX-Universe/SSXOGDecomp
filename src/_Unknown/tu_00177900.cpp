// The start, track select (cFE3DTrackSelectScreen) and character screens ("RANKING", "BOARDNAME", "CharCust").
// SSX Tricky's fe3dstates_title and fe3dstates_character by role.
#include "common.h"
#ifdef SKIP_ASM
#include "fe/fe3dscreen.h"
#include "render/unknown295e90.h"
#include "render/unknown337fe8.h"
#include "bx/appman.h"
#include "bxassert.h"
extern int D_002C4A00;
extern char D_002C4B00[];
extern unsigned short D_002C4A28[];
inline cFE3DWidget::cFE3DWidget(const char* label)
{
    Unknown0 = label;
    Unknown4 = 0;
    Unknown8 = 1;
    UnknownC = 0;
    Unknown10 = 1;
    Unknown14 = 0;
    Unknown18 = 1;
    Unknown1C = 1;
    Unknown20 = 0;
    func_00177718();
}
inline cFE3DTextWidget::cFE3DTextWidget(const char* label, const unsigned short* text, int* value)
    : cFE3DWidget(label)
{
    Unknown30 = reinterpret_cast<int>(text);
    Unknown28 = 0;
    Unknown2C = value;
    Unknown34 = 0;
}
#include "realmem.h"
#include "main/gametable.h"
#include "sound/bxaudio.h"
extern tAIUnknownTable D_0027A598;
extern cBXAudio* D_002C56E8;
extern int D_00283768[];
extern int D_00283E60[];
void func_001EF940(int unused, int channel);
void func_001EF950(int unused, int channel);
class cUnknown151980 {
public:
    int func_00150F10();
};
struct tFE3DRider { // only what the board object reads; descriptive name
    char Unknown0[0x6C4C];
    int Unknown6C4C;
    char Unknown6C50[0xA4];
    cUnknown151980* Unknown6CF4;
};
class tUnknown1E8970 {
public:
    void func_001E9538(int index);
};
class cBoarder { // ai/boarder.h
public:
    void func_00104FA8();
};
struct tUnknown17E980 {
    char Unknown0[0x8];
    char Unknown8[0x84];
    char Unknown8C[0x1A4];
    char Unknown230[0xC];
};
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00177900__14cUnknown337FE8ffff);
#ifdef SKIP_ASM
void cUnknown337FE8::func_00177900(float a, float r, float g, float b)
{
    ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
    Colour.A = a;
    Colour.R = r;
    Colour.G = g;
    Colour.B = b;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __16cFE3DStartScreenP11tFE3DModule);
#ifdef SKIP_ASM
cFE3DStartScreen::cFE3DStartScreen(tFE3DModule* module)
    : cFE3DScreen(module)
{
    UnknownB3C = module;
    UnknownB38 = 0;
    UnknownB50 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_16cFE3DStartScreen);
#ifdef SKIP_ASM
cFE3DStartScreen::~cFE3DStartScreen()
{
    delete UnknownB50;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_001779F0);
#ifdef SKIP_ASM
void cFE3DStartScreen::func_00170A90()
{
    func_0016FF58();
    func_0016EB08(0x35A);
    func_0016EB08(0x35B);
    func_0016EB08(0x358);
    func_0016EB08(0x359);
    func_0016E858(0x103, 4);
    func_0016E858(0x102, 4);
    func_0016E858(0x346, 4);
    func_0016E858(0x347, 4);
    func_0016ECA0(D_00283768, 0, -1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00177AA0);

INCLUDE_ASM("_Unknown/tu_00177900", func_00177CD8);

INCLUDE_ASM("_Unknown/tu_00177900", func_00177E20__16cFE3DStartScreen);
#ifdef SKIP_ASM
void cFE3DStartScreen::func_00177E20()
{
    if (UnknownB50) {
        UnknownB50->func_0016AF90();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00177E40);
#ifdef SKIP_ASM
void cFE3DStartScreen::func_0016CF98(int arg)
{
    cFE3DScreen::func_0016CF98(arg);
    if (UnknownB50) {
        UnknownB50->func_0016AF98(arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00177E90);

INCLUDE_ASM("_Unknown/tu_00177900", _$_22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
cFE3DTrackSelectScreen::~cFE3DTrackSelectScreen()
{
    for (int i = 0; i < 4; i++) {
        delete UnknownB78[i];
        UnknownB78[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00178190);

INCLUDE_ASM("_Unknown/tu_00177900", func_001783C8__FP11cFE3DScreeni);
#ifdef SKIP_ASM
void func_001783C8(cFE3DScreen* screen, int mode)
{
    D_002C4A00 = mode;
    switch (mode) {
    case 0:
        func_001EF950(reinterpret_cast<int>(D_002C56E8), 0);
        break;
    case 1:
        func_001EF940(reinterpret_cast<int>(D_002C56E8), 0);
        break;
    case 2:
        D_002C56E8->func_001EF8F0(screen->func_0016F160(), 0);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00178458);

INCLUDE_ASM("_Unknown/tu_00177900", func_001786E8);

INCLUDE_ASM("_Unknown/tu_00177900", func_001787F0__22cFE3DTrackSelectScreen);

INCLUDE_ASM("_Unknown/tu_00177900", func_001789B8);

INCLUDE_ASM("_Unknown/tu_00177900", func_00178BD0);

INCLUDE_ASM("_Unknown/tu_00177900", func_00178D10);

INCLUDE_ASM("_Unknown/tu_00177900", func_00178E70);

INCLUDE_ASM("_Unknown/tu_00177900", func_00179618__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
void cFE3DTrackSelectScreen::func_00179618()
{
    cFE3DScreen::func_0016F8F8();
    func_001787F0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00179640);

INCLUDE_ASM("_Unknown/tu_00177900", func_001798B8);

INCLUDE_ASM("_Unknown/tu_00177900", func_00179998__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
int cFE3DTrackSelectScreen::func_00179998()
{
    if (D_002C4A00 == 2 && (func_0016DE00(UnknownB50->Unknown46C)->Unknown98 & 8)) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00170AA0__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
void cFE3DTrackSelectScreen::func_00170AA0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_001799E0);

INCLUDE_ASM("_Unknown/tu_00177900", func_00179C30);

INCLUDE_ASM("_Unknown/tu_00177900", func_00179D30);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017A0A0);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017A1A8);

INCLUDE_ASM("_Unknown/tu_00177900", _$_15cFE3DPopup17A710);
#ifdef SKIP_ASM
cFE3DPopup17A710::~cFE3DPopup17A710()
{
    for (int i = 0; i < 4; i++) {
        delete Unknown68[i];
        Unknown68[i] = 0;
    }
    delete Unknown78;
    Unknown78 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017A7C0);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017A9D0__16cFE3DPopup17A710);
#ifdef SKIP_ASM
void cFE3DPopup17A710::func_0017A9D0()
{
    float value = D_0027A598.func_00154C98(Unknown7C->Unknown46C);
    Unknown64 = value;
    Unknown78->Unknown40 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017AA20);

INCLUDE_ASM("_Unknown/tu_00177900", _$_16cFE3DBoardObject);
#ifdef SKIP_ASM
cFE3DBoardObject::~cFE3DBoardObject()
{
    func_0017B100();
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017AB70__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::func_0017AB70()
{
    return Unknown334->UnknownB3C->Unknown364[Unknown298]->Unknown6CF4->func_00150F10();
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017ABA8__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::func_0017ABA8()
{
    return Unknown334->UnknownB3C->Unknown364[Unknown298]->Unknown6C4C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017ABC8);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017ADA8);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017AF68__16cFE3DBoardObject);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017B100__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017B100()
{
    tFE3DRider* rider = Unknown334->UnknownB3C->Unknown364[Unknown298];
    if (rider) {
        reinterpret_cast<cBoarder*>(rider)->func_00104FA8();
    }
    if (Unknown2A0 >= 0) {
        reinterpret_cast<tUnknown1E8970*>(reinterpret_cast<char*>(Unknown334->UnknownB3C) + 0x40)
            ->func_001E9538(Unknown2A0);
        Unknown2A0 = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017B170);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017BD48);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017BE40__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017BE40()
{
    D_0027A598.func_00155B68(Unknown298, Unknown338);
    D_0027A598.func_00155AE8(Unknown298, Unknown33C);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017BE90__16cFE3DBoardObject);

INCLUDE_ASM("_Unknown/tu_00177900", __16cFE3DRiderScreenP11tFE3DModule);
#ifdef SKIP_ASM
// 58%: the text widget's members are stored in another order.
cFE3DRiderScreen::cFE3DRiderScreen(tFE3DModule* module)
    : cFE3DScreen(module),
      UnknownB54(D_002C4B00, D_002C4A28, &module->Unknown400)
{
    UnknownB50 = 1;
    UnknownB8C = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C0E0__16cFE3DRiderScreen);
#ifdef SKIP_ASM
// 99%: the same instructions; check_func pairs one data reference differently.
void cFE3DRiderScreen::func_0017C0E0()
{
    for (int i = 0; i < 10; i++) {
        func_0016E858(D_00283E60[i], 9);
    }
    func_0017C308();
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C140__16cFE3DRiderScreeni);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C248__FP16cFE3DRiderScreen);
#ifdef SKIP_ASM
void func_0017C248(cFE3DRiderScreen* screen)
{
    screen->UnknownB50 = 1;
    for (int i = 0; i < 10; i++) {
        screen->func_0016EB08(D_00283E60[i]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C2A8__FP16cFE3DRiderScreen);
#ifdef SKIP_ASM
void func_0017C2A8(cFE3DRiderScreen* screen)
{
    screen->UnknownB50 = 0;
    for (int i = 0; i < 10; i++) {
        screen->func_0016EAE0(D_00283E60[i]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C308__16cFE3DRiderScreen);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C4B8);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C8E0);

INCLUDE_ASM("_Unknown/tu_00177900", _$_19cFE3DCharCustScreen);
#ifdef SKIP_ASM
cFE3DCharCustScreen::~cFE3DCharCustScreen()
{
    delete UnknownB90;
    delete UnknownBCC;
    delete UnknownBC8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017CA88);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017CC58);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017D480);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017D6A8);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017DDA0);
#ifdef SKIP_ASM
void cFE3DRiderScreen::func_0017E8C0(int a, int b)
{
    func_0017C4B8(a, b, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017DDD0);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017DEE0);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E088);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E3C0);
#ifdef SKIP_ASM
int cFE3DCharCustScreen::func_00170AB8()
{
    if (UnknownBD0 == 3) {
        return 0x63;
    } else if (UnknownBC4) {
        return *reinterpret_cast<int*>(&UnknownBA0[0xC]);
    } else if (*reinterpret_cast<int*>(&UnknownBA0[0x10])) {
        switch (func_0016F348(UnknownB3C->Unknown46C)) {
        case 0x174:
            return UnknownB90->Unknown338;
        case 0x175:
            return UnknownB90->Unknown33C;
        }
        return -1;
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E450);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E590);

INCLUDE_ASM("_Unknown/tu_00177900", _$_15cFE3DPopup17E6A8);
#ifdef SKIP_ASM
cFE3DPopup17E6A8::~cFE3DPopup17E6A8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_15cFE3DPopup17E728);
#ifdef SKIP_ASM
cFE3DPopup17E728::~cFE3DPopup17E728()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E798__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_0017E798(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E7B8__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_0017E7B8(cUnknown295E90* graphics, int layer)
{
    D_002913B0.func_001C52E8(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E7C8__FP14cUnknown295E90iif);
#ifdef SKIP_ASM
void func_0017E7C8(cUnknown295E90* graphics, int value, int value2, float f)
{
    D_002913B0.func_001C5238(value, value2, f, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E7D8__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_0017E7D8(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C51E8(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E7E8__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_0017E7E8(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E7F8__FP14cUnknown295E90);
#ifdef SKIP_ASM
void func_0017E7F8(cUnknown295E90* graphics)
{
    D_002913B0.func_001C5918();
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E808__14cUnknown295E90fff);
#ifdef SKIP_ASM
void cUnknown295E90::func_0017E808(float fov, float zNear, float zFar)
{
    tView& view = Views[View];
    view.Unknown00 = 0;
    view.Unknown14 = zNear;
    view.Unknown18 = zFar;
    view.Unknown1C = fov;
    D_002913B0.func_001C5358(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E860__14cUnknown337FE8RC5tARGB);
#ifdef SKIP_ASM
void cUnknown337FE8::func_0017E860(const tARGB& colour)
{
    func_00177900(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E878__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
void cFE3DCharCustScreen::func_0017E878()
{
    UnknownBB4 = 0;
    UnknownBB8 = D_002852F8.Unknown6DC + 0x18;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E890__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
void cFE3DCharCustScreen::func_0017E890()
{
    UnknownBB8 = 0;
    UnknownBB4 = D_002852F8.Unknown6DC + 0x18;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00170AC8__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
int cFE3DCharCustScreen::func_00170AC8()
{
    return UnknownBC4 ^ 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E8B8__16cFE3DRiderScreen);
#ifdef SKIP_ASM
int cFE3DRiderScreen::func_0017E8B8()
{
    return UnknownB50;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E8C0__16cFE3DRiderScreen);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E8C8__16cFE3DRiderScreen);
#ifdef SKIP_ASM
cFE3DBoardObject* cFE3DRiderScreen::func_0017E8C8()
{
    return UnknownB90;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_16cFE3DRiderScreen);
#ifdef SKIP_ASM
cFE3DRiderScreen::~cFE3DRiderScreen()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E920__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::func_0017E920()
{
    return Unknown340;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E928__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017E928()
{
    Unknown340 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E938__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017E938()
{
    Unknown340 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E940__16cFE3DBoardObjecti);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017E940(int value)
{
    Unknown33C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E948__16cFE3DBoardObjecti);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017E948(int value)
{
    Unknown338 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E950__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::func_0017E950()
{
    return Unknown33C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E958__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::func_0017E958()
{
    return Unknown338;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E960__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017E960()
{
    Unknown2C8 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E970__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017E970()
{
    Unknown2C8 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E978__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::func_0017E978()
{
    return Unknown2C8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E980__FP14tUnknown17E980);
#ifdef SKIP_ASM
void func_0017E980(tUnknown17E980* object)
{
    MEM_fill(object->Unknown8, 0, sizeof(object->Unknown8));
    MEM_fill(object->Unknown230, 0, sizeof(object->Unknown230));
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E9C0__14cUnknown337FE8ffff);
#ifdef SKIP_ASM
void cUnknown337FE8::func_0017E9C0(float a, float r, float g, float b)
{
    ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
    Colour.A = a;
    Colour.R = r;
    Colour.G = g;
    Colour.B = b;
}
#endif
