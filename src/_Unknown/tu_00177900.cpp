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

INCLUDE_ASM("_Unknown/tu_00177900", func_00177940);

INCLUDE_ASM("_Unknown/tu_00177900", func_00177990);

INCLUDE_ASM("_Unknown/tu_00177900", func_001779F0);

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

INCLUDE_ASM("_Unknown/tu_00177900", func_00177E90);

INCLUDE_ASM("_Unknown/tu_00177900", func_00178100);

INCLUDE_ASM("_Unknown/tu_00177900", func_00178190);

INCLUDE_ASM("_Unknown/tu_00177900", func_001783C8);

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

INCLUDE_ASM("_Unknown/tu_00177900", func_0017A710);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017A7C0);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017A9D0);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017AA20);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017AB28);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017AB70);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017ABA8);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017ABC8);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017ADA8);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017AF68);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017B100);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017B170);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017BD48);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017BE40);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017BE90);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C018);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C0E0);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C140__16cFE3DRiderScreeni);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C248);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C2A8);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C308);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C4B8);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C8E0);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C9D8);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017CA88);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017CC58);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017D480);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017D6A8);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017DDA0);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017DDD0);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017DEE0);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E088);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E3C0);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E450);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E590);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E6A8);

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E728);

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

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E808);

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
#ifdef SKIP_ASM
void cFE3DRiderScreen::func_0017E8C0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E8C8__16cFE3DRiderScreen);
#ifdef SKIP_ASM
int cFE3DRiderScreen::func_0017E8C8()
{
    return UnknownB90;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E8D0);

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

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E980);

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
