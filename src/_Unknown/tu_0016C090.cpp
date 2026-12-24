// The base of the menu screens (fe/fe3dscreen.h: cFE3DScreen, vtable 0x2B0528, 0xB50 bytes; every screen
// constructor calls 0x16C3D0). Role of SSX Tricky's fe/fe3dstate (cFE3DState); only trivial functions pair.
#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "fe/fe3dscreen.h"
#include "render/unknown295e90.h"
#include "bxassert.h"
#include "render/unknown337fe8.h"
extern int D_00280EC8[];
extern float D_00280F28[];
float func_00165B00();
#include "main/memcard.h"
#include "bx/appman.h"
#include "sound/bxaudio.h"
extern cBXAudio* D_002C56E8;
static inline const t4Matrix& checkAligned(const t4Matrix* m)
{
    ASSERT((reinterpret_cast<int>(m) & 0xF) == 0);
    return *m;
}
extern char D_002B0468[];
extern cApplication D_002852F8;
class cUnknownTextTable;
const unsigned short* func_00234E80(cUnknownTextTable* table, int id);
int func_0019A7C0(const unsigned short* text);
void func_00170BB8();
void func_00170F50(const char* name);
void func_00170C30();
float func_00218328(float angle);
float func_00218240(float angle);
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016C090);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016C210);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016C390__Fii);
#ifdef SKIP_ASM
int func_0016C390(int number, int bits)
{
    if (bits) {
        int* entry = D_00280EC8;
        do {
            if (bits & 1) {
                if (--number < 0) {
                    return *entry;
                }
            }
            bits >>= 1;
            entry++;
        } while (bits);
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", __11cFE3DScreenP11tFE3DModule);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016C598__11cFE3DScreeni);
#ifdef SKIP_ASM
// 49%: the same stores, but retail walks one pointer for the three arrays.
void cFE3DScreen::func_0016C598(int value)
{
    ASSERT(Unknown544 != value);
    Unknown544 = value;
    for (int i = 0; i < 3; i++) {
        Unknown520[0][i] = 0;
        Unknown520[1][i] = 0;
        Unknown520[2][i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", _$_11cFE3DScreen);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016C668);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016C6F0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CB78__11cFE3DScreen);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CC30);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CC80__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016CC80()
{
    if (Unknown518) {
        func_0016EB08(0x2000348);
    }
    Unknown518 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CCC0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CD30);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CDA0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CE58);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CF10__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016CF10(int index, int value)
{
    ASSERT(index < 2);
    Unknown550[index].func_0016A1F0(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CF38__11cFE3DScreen);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016CF98__11cFE3DScreeni);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016D5D0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016D9A8);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DC58__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DC58()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DC60__11cFE3DScreen);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DD50__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DD50()
{
    UnknownB3C->Unknown4C8.func_00169BE8();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DD60__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016DD60(int id)
{
    return UnknownB3C->Unknown4C8.func_00169D28(id) != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DD88__11cFE3DScreeni);
#ifdef SKIP_ASM
cFE3DObject* cFE3DScreen::func_0016DD88(int id)
{
    if (id == -1) {
        return reinterpret_cast<cFE3DObject*>(func_0016DDF0());
    }
    int* node = reinterpret_cast<int*>(UnknownB3C->Unknown4C8.func_00169D28(id));
    if (node) {
        return reinterpret_cast<cFE3DObject*>(*node);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DDD0__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016DDD0(int id)
{
    return UnknownB3C->Unknown4C8.func_00169D28(id);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DDF0__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016DDF0()
{
    return *UnknownB3C->Unknown4C8.Current;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DE00__11cFE3DScreeni);
#ifdef SKIP_ASM
cFE3DObject* cFE3DScreen::func_0016DE00(int index)
{
    return *reinterpret_cast<cFE3DObject**>(UnknownB3C->Unknown4C8.Unknown14[index]);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DE18__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DE18()
{
    cFE3DScreen* screen = UnknownB3C->UnknownScreen488;
    UnknownB3C->Unknown4EC = 0;
    screen->UnknownB48 = func_00165B00();
    UnknownB3C->Unknown4C8.func_00169BE8();
    func_00170A90();
    func_00170590(0, 0, 1);
    UnknownB24 = 0;
    func_0016F8F8();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DEA0__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DEA0(int frames)
{
    if (UnknownB24 >= frames) {
        D_002C56E8->func_001F87F8();
        func_00170BB8();
        func_00170F50(D_002B0468);
        func_00170C30();
        D_002C56E8->func_001F86C8();
        UnknownB24 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DF00__11cFE3DScreeniPiT2);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DF00(int id, int* x, int* y)
{
    cFE3DObject* object = func_0016DD88(id);
    *x = static_cast<int>(object->Unknown50.M[3][2]);
    *y = static_cast<int>(object->Unknown50.M[3][1]);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DF48__11cFE3DScreeniPiT2T2);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DF48(int id, int* x, int* y, int* z)
{
    cFE3DObject* object = func_0016DD88(id);
    *x = static_cast<int>(object->Unknown50.M[3][2]);
    *y = static_cast<int>(object->Unknown50.M[3][1]);
    *z = static_cast<int>(object->Unknown50.M[3][0]);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DFA8__11cFE3DScreeniR6t4vect);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DFA8(int id, t4vect& out)
{
    tDrawMatrix& m = func_0016DD88(id)->Unknown50;
    out = t4Vector(m.M[3][0], m.M[3][1], m.M[3][2], m.M[3][3]);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016DFF8__11cFE3DScreeniii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016DFF8(int id, int x, int y)
{
    cFE3DObject* object = func_0016DD88(id);
    object->Unknown50.M[3][2] = static_cast<float>(x);
    object->Unknown50.M[3][1] = static_cast<float>(y);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E048__11cFE3DScreeniiii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E048(int id, int x, int y, int z)
{
    cFE3DObject* object = func_0016DD88(id);
    object->Unknown50.M[3][2] = static_cast<float>(x);
    object->Unknown50.M[3][1] = static_cast<float>(y);
    object->Unknown50.M[3][0] = static_cast<float>(z);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E0B8__11cFE3DScreeniRC6t4vect);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E0B8(int id, const t4vect& v)
{
    tDrawMatrix& m = func_0016DD88(id)->Unknown50;
    m.M[3][0] = v.x();
    m.M[3][1] = v.y();
    m.M[3][2] = v.z();
    m.M[3][3] = v.w();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E100__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E100(int id)
{
    cFE3DObject* object = func_0016DD88(id);
    object->Unknown50 = *reinterpret_cast<const tDrawMatrix*>(&checkAligned(object->Unknown4C));
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E168__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E168(int id)
{
    func_0016DD88(id)->Unknown50.identity();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E1D0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E2F8__11cFE3DScreeniRC6t4vect);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E2F8(int id, const t4vect& v)
{
    tDrawMatrix& m = func_0016DD88(id)->Unknown50;
    m.M[3][0] = v.x();
    m.M[3][1] = v.y();
    m.M[3][2] = v.z();
    m.M[3][3] = v.w();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E340);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E420);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E5B0__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E5B0(int id, int value)
{
    func_0016DD88(id)->func_001695F0(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E5E0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E7E0__11cFE3DScreenPfT1f);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E7E0(float* x, float* y, float angle)
{
    float c = func_00218328(angle);
    float s = func_00218240(angle);
    float x0 = *x;
    float y0 = *y;
    *x = x0 * c + y0 * s;
    *y = y0 * c - x0 * s;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E858__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E858(int id, int value)
{
    UnknownB3C->Unknown4C8.func_00169B50();
    reinterpret_cast<int*>(func_0016DDD0(id))[3] = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E8B0__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E8B0(int id, int value)
{
    func_0016E858(id, value);
    func_0016DD88(id)->Unknown140 = 4;
    func_0016DD88(id)->func_00168F68(1.0f, -1.0f, 4.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E920__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E920(int id, int value)
{
    func_0016E858(id, value);
    func_0016DD88(id)->Unknown140 = 0x14;
    func_0016DD88(id)->func_00168F68(1.0f, -1.0f, 4.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E990__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016E990(int id, int value)
{
    func_0016E858(id, value);
    func_0016EB08(-1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016E9C0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EA88__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016EA88(int id)
{
    func_0016DD88(id)->Unknown98 &= ~0x10;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EAB8__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016EAB8(int id)
{
    func_0016DD88(id)->Unknown98 |= 0x10;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EAE0__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016EAE0(int id)
{
    func_0016DD88(id)->Unknown98 |= 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EB08__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016EB08(int id)
{
    func_0016DD88(id)->Unknown98 &= ~1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EB38__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016EB38(int id)
{
    if (func_0016DD88(id)) {
        return func_0016DD88(id)->Unknown98 & 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EB88__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016EB88(int id)
{
    func_0016DD88(id)->Unknown98 &= ~8;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EBB8__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016EBB8(int id)
{
    func_0016DD88(id)->Unknown98 |= 8;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EBE0__11cFE3DScreenPi);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016EBE0(int* ids)
{
    while (*ids != -1) {
        func_0016EAE0(*ids++);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EC40__11cFE3DScreenPi);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016EC40(int* ids)
{
    while (*ids != -1) {
        func_0016EB08(*ids++);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016ECA0__11cFE3DScreenPiii);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EEC0__11cFE3DScreenii);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016EF88);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F018__11cFE3DScreenii);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F0F8__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016F0F8(int list)
{
    int last = -1;
    int* entry = UnknownB14[list];
    while (*entry != -1) {
        last = *entry;
        while (*entry != -1) {
            entry++;
        }
        entry++;
    }
    return last;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F160__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016F160()
{
    switch (UnknownB38) {
    case 0:
        return 1;
    case 2:
        return 2;
    case 9:
        return 8;
    case 4:
        return 0x10;
    case 5:
        return 0x40;
    case 3:
        return 0x400;
    case 7:
        return 4;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F1C8__11cFE3DScreeni);
#ifdef SKIP_ASM
int* cFE3DScreen::func_0016F1C8(int index, int list)
{
    int* entry = UnknownB14[list];
    for (int i = 0; i < index && *entry != -1; i++) {
        while (*entry != -1) {
            entry++;
        }
        entry++;
    }
    return entry;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F230__11cFE3DScreenii);
#ifdef SKIP_ASM
int* cFE3DScreen::func_0016F230(int id, int list)
{
    int* entry = UnknownB14[list];
    while (*entry != -1) {
        if (*entry == id) {
            return entry + 1;
        }
        while (*entry != -1) {
            entry++;
        }
        entry++;
    }
    return entry;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F2A8__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016F2A8(int index, int list)
{
    if (index >= 0) {
        return *func_0016F1C8(index, list);
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F2D8__11cFE3DScreenii);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016F2D8(int value, int list)
{
    int* entry = UnknownB14[list];
    if (!entry) {
        entry = UnknownB14[0];
    }
    int i;
    for (i = 0; *entry != value && *entry != -1; i++) {
        while (*entry != -1) {
            entry++;
        }
        entry++;
    }
    return i;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F348__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016F348(int index)
{
    return func_0016DE00(index)->Unknown48;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F368);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F448);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F538);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F5D8);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F668);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F770__11cFE3DScreenif);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016F770(int id, float value)
{
    cFE3DObject* object = func_0016DD88(id);
    if (object) {
        object->Unknown9C = value;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F7A0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F830__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016F830(int id)
{
    cFE3DObject* object = func_0016DD88(id);
    if (object) {
        object->UnknownB0 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F858);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016F8F8__11cFE3DScreen);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FD88__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016FD88()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FD90__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016FD90(int id, int list)
{
    func_0016F018(func_0016F348(list), list);
    func_0016FEB8(id, list);
    func_0016EEC0(func_0016F348(list), list);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FE18);

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FEB8__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_0016FEB8(int id, int list)
{
    UnknownB3C->Unknown4C8.func_00169E00();
    Unknown8 = D_002852F8.Unknown6DC / 60.0f - Unknown0;
    UnknownC = 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FF18__11cFE3DScreenii);
#ifdef SKIP_ASM
int cFE3DScreen::func_0016FF18(int number, int bits)
{
    int index = -1;
    while (number) {
        index++;
        number -= bits & 1;
        bits >>= 1;
    }
    return D_00280EC8[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_0016FF58);

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170030__11cFE3DScreenii);

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170138__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_00170138(int bits)
{
    int count = 0;
    while (bits) {
        count += bits & 1;
        bits >>= 1;
    }
    return count;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170168__11cFE3DScreenii);
#ifdef SKIP_ASM
int cFE3DScreen::func_00170168(int buttons, int held)
{
    if (func_00170138(held & 0x1E000F) >= 2) {
        buttons &= 0xFFE1FFF0;
    }
    if (func_00170138(held & 0x9F0) >= 2) {
        buttons &= 0xFFFFF60F;
    }
    return buttons;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_001701F0);

INCLUDE_ASM("_Unknown/tu_0016C090", func_001703B8__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_001703B8(int index)
{
    return Unknown520[2][index + 1];
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_001703D0__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_001703D0(int player)
{
    int buttons = func_001703B8(player);
    if (buttons) {
        UnknownB24 = 0;
    }
    UnknownB24++;
    if (!UnknownB38) {
        func_0016DEA0(0x708);
    }
    if (!UnknownB3C->Unknown4C8.Unknown8) {
        if (player == -1) {
            func_00170590(buttons, 0, 0);
        } else {
            func_00170590(buttons, player, 0);
        }
    }
    return buttons;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170480__11cFE3DScreeni);

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170590__11cFE3DScreeniii);

INCLUDE_ASM("_Unknown/tu_0016C090", func_001707A8__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_001707A8(int screen, int value)
{
    if (screen == 7) {
        value = 0;
    }
    if (value < 0) {
        value = UnknownB3C->Unknown46C;
    }
    UnknownB3C->func_00168470(screen, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_001707C8__11cFE3DScreeni);
#ifdef SKIP_ASM
unsigned short* cFE3DScreen::func_001707C8(int id)
{
    unsigned short* text = const_cast<unsigned short*>(
        func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), id));
    if (*text == '"') {
        text++;
    }
    int length = func_0019A7C0(text);
    if (length && text[length - 1] == '"') {
        text[length - 1] = 0;
    }
    return text;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170838__Fv);
#ifdef SKIP_ASM
void func_00170838()
{
    D_00280F28[0] = 1.0f;
    D_00280F28[1] = 1.0f;
    D_00280F28[2] = 0.3f;
    D_00280F28[3] = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170860__14cUnknown337FE8RC4tRGB);
#ifdef SKIP_ASM
void cUnknown337FE8::func_00170860(const tRGB& colour)
{
    func_00168A48(colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170870__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_00170870(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170890__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_00170890(cUnknown295E90* graphics, int layer)
{
    D_002913B0.func_001C52E8(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_001708A0__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001708A0(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_001708B0__14cUnknown295E90ffff);
#ifdef SKIP_ASM
void cUnknown295E90::func_001708B0(float x, float y, float w, float h)
{
    Views[View].X = x;
    Views[View].Y = y;
    Views[View].W = w;
    Views[View].H = h;
    D_002913B0.func_001C5860(x, y, w, h);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170900__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170900()
{
    UnknownB24 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170908__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170908(int frames)
{
    UnknownB24 += frames;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170918__11cFE3DScreenii);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170918(int a, int b)
{
    UnknownB28 = a;
    UnknownB2C = b;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170928__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170928()
{
    if (UnknownB30) {
        float time = D_002852F8.Unknown6DC / 60.0f;
        UnknownB30 = 0;
        Unknown8 = time - Unknown0 - 0.25f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170970__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170970()
{
    UnknownB30 = 1;
    UnknownB34 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170980__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170980()
{
    UnknownB30 = 1;
    UnknownB34 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170990__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170990()
{
    UnknownB48 = func_00165B00();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_001709B8__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_001709B8(int arg)
{
    if (UnknownB10) {
        return func_001709F8(arg);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_001709F8__11cFE3DScreeni);
#ifdef SKIP_ASM
int cFE3DScreen::func_001709F8(int arg)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170A00__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170A00()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170A08__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170A08()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170A10__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170A10()
{
    ASSERT(UnknownB10);
    UnknownB10 = 0;
    func_00170A00();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170A48__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170A48()
{
    ASSERT(!UnknownB10);
    UnknownB10 = 1;
    func_00170A08();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170A80__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::func_00170A80()
{
    return UnknownB10;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170A88__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170A88()
{
    UnknownB10 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170A90__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170A90()
{
    func_00170030(1, 0xFF);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170AA0__11cFE3DScreen);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170AA0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170AA8__11cFE3DScreen);
#ifdef SKIP_ASM
float cFE3DScreen::func_00170AA8()
{
    return UnknownC;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170AB0__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::func_00170AB0()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170AB8__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::func_00170AB8()
{
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170AC0__11cFE3DScreeni);
#ifdef SKIP_ASM
void cFE3DScreen::func_00170AC0(int value)
{
    Unknown14 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170AC8__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::func_00170AC8()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170AD0__11cFE3DScreen);
#ifdef SKIP_ASM
int cFE3DScreen::func_00170AD0()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", _$_13cFE3DListBase);
#ifdef SKIP_ASM
cFE3DListBase::~cFE3DListBase()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016C090", func_00170B00);
