// The front end's 3D objects (fe/fe3dscreen.h: cFE3DObject, cFE3DModelView) and a cursor list. Evidence:
// "3DObj"/"objlink" allocations, vtables 0x2B0290/0x2B02F0. Role of SSX Tricky's fe/fe3danim and fe3dcharacter;
// only trivial accessors pair.
#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "fe/fe3dscreen.h"
#include "render/unknown295e90.h"
extern "C" void MEM_fill(void* dest, int value, int size);
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00168A48__14cUnknown337FE8fff);

INCLUDE_ASM("_Unknown/tu_00168A48", __11cFE3DObject);

INCLUDE_ASM("_Unknown/tu_00168A48", func_00168BD8__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_00168BD8()
{
    if (Unknown44) {
        func_0016A990();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00168C10);

INCLUDE_ASM("_Unknown/tu_00168A48", func_00168E08);

INCLUDE_ASM("_Unknown/tu_00168A48", func_00168E78__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_00168E78()
{
    Unknown18 = 0;
    Unknown40 = 0;
    Unknown44 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00168E88);

INCLUDE_ASM("_Unknown/tu_00168A48", func_00168F18);

INCLUDE_ASM("_Unknown/tu_00168A48", func_00168F68__11cFE3DObjectfff);

INCLUDE_ASM("_Unknown/tu_00168A48", func_001690F8);

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169348);

INCLUDE_ASM("_Unknown/tu_00168A48", func_001694D0__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_001694D0()
{
    int value = -1;
    for (int i = 19; i >= 0; i--) {
        Unknown154Entries[i].Unknown0 = value;
    }
    Unknown154 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169508);

INCLUDE_ASM("_Unknown/tu_00168A48", func_001695F0__11cFE3DObjecti);

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169718__11cFE3DObject);
#ifdef SKIP_ASM
// 89%: retail keeps the flag test in $v1, leaving $v0 for the result.
int cFE3DObject::func_00169718()
{
    int result = 0;
    if (Unknown140 & 1) {
        result = Unknown154 == 0;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169738__9cFE3DList);
#ifdef SKIP_ASM
int cFE3DList::func_00169738()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169740);

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169790__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_00169790()
{
    if (Unknown24C) {
        if (++Unknown278 >= Unknown24C) {
            Unknown278 = 0;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_001697C0__9cFE3DList);
#ifdef SKIP_ASM
void cFE3DList::func_001697C0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_001697C8__9cFE3DList);
#ifdef SKIP_ASM
void cFE3DList::func_001697C8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_001697D0__9cFE3DLink);
#ifdef SKIP_ASM
cFE3DLink* cFE3DLink::func_001697D0()
{
    Unknown4 = 0;
    Unknown8 = 1;
    Unknown0 = 0;
    UnknownC = 0;
    return this;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", _$_21cFE3DObjectUnknown118);

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169840);

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169B50__9cFE3DList);

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169BE8__9cFE3DList);

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169C98__9cFE3DList);
#ifdef SKIP_ASM
void cFE3DList::func_00169C98()
{
    Current = static_cast<int*>(Head);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169CA8__9cFE3DList);
#ifdef SKIP_ASM
void cFE3DList::func_00169CA8()
{
    Current = static_cast<int*>(Tail);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169CB8__9cFE3DList);
#ifdef SKIP_ASM
void cFE3DList::func_00169CB8()
{
    if (Current) {
        Current = reinterpret_cast<int*>(Current[2]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169CD8__9cFE3DList);
#ifdef SKIP_ASM
void cFE3DList::func_00169CD8()
{
    if (Current) {
        Current = reinterpret_cast<int*>(Current[1]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169CF8__9cFE3DList);
#ifdef SKIP_ASM
int cFE3DList::func_00169CF8()
{
    return Current == Tail;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169D10__9cFE3DList);
#ifdef SKIP_ASM
int cFE3DList::func_00169D10()
{
    return Current == Head;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169D28__9cFE3DListi);

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169D98);

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169E00__9cFE3DList);

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169E50);

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169EF8__9cFE3DList);

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169F70__9cFE3DList);

INCLUDE_ASM("_Unknown/tu_00168A48", __14cFE3DModelView);
#ifdef SKIP_ASM
cFE3DModelView::cFE3DModelView()
{
    Unknown2D0 = 0;
    func_0016A270();
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", _$_14cFE3DModelView);
#ifdef SKIP_ASM
cFE3DModelView::~cFE3DModelView()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A1F0__14cFE3DModelViewi);

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A238__14cFE3DModelViewi);
#ifdef SKIP_ASM
void cFE3DModelView::func_0016A238(int value)
{
    for (int i = 0; i < 16; i++) {
        if (Unknown290[i] == value) {
            int count = Unknown2D0;
            Unknown290[i] = 0;
            Unknown2D0 = count - 1;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A270__14cFE3DModelView);
#ifdef SKIP_ASM
void cFE3DModelView::func_0016A270()
{
    Unknown2D0 = 0;
    MEM_fill(Unknown290, 0, sizeof(Unknown290));
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A288);

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A2E8__14cFE3DModelView);
#ifdef SKIP_ASM
cFE3DObject* cFE3DModelView::func_0016A2E8()
{
    for (int i = 0; i < 16; i++) {
        cFE3DObject* object = reinterpret_cast<cFE3DObject*>(Unknown290[i]);
        if (object && object->Unknown18) {
            return object;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A328__14cFE3DModelView);
#ifdef SKIP_ASM
int cFE3DModelView::func_0016A328()
{
    for (int i = 0; i < 16; i++) {
        cFE3DObject* object = reinterpret_cast<cFE3DObject*>(Unknown290[i]);
        if (object && object->Unknown18) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A368__14cFE3DModelView);

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AA60__14cFE3DModelView);
#ifdef SKIP_ASM
int cFE3DModelView::func_0016AA60(int buttons)
{
    if (Unknown18) {
        func_0016A368();
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A420);

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A470);

INCLUDE_ASM("_Unknown/tu_00168A48", func_00168E78__14cFE3DModelView);
#ifdef SKIP_ASM
void cFE3DModelView::func_00168E78()
{
    cFE3DObject::func_00168E78();
    func_0016A270();
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A4F8__11cFE3DObjecti);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A4F8(int layer)
{
    D_002913B0.func_001C52E8(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A508);

INCLUDE_ASM("_Unknown/tu_00168A48", _$_14cUnknown1D7DF0);

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A578__14cFE3DModelView);
#ifdef SKIP_ASM
void cFE3DModelView::func_0016A578()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A580__14cFE3DModelView);
#ifdef SKIP_ASM
int cFE3DModelView::func_0016A580()
{
    return Unknown2D0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A588__14cFE3DModelViewi);
#ifdef SKIP_ASM
int cFE3DModelView::func_0016A588(int index)
{
    ASSERT(index < Unknown2D0);
    return Unknown290[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A5A0);

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A5C0__11cFE3DObjectf);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A5C0(float value)
{
    Unknown144 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A5C8__11cFE3DObject);
#ifdef SKIP_ASM
float cFE3DObject::func_0016A5C8()
{
    return Unknown150;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A5D0__11cFE3DObject);
#ifdef SKIP_ASM
float cFE3DObject::func_0016A5D0()
{
    return Unknown14C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A5D8__11cFE3DObject);
#ifdef SKIP_ASM
float cFE3DObject::func_0016A5D8()
{
    return Unknown144;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A5E0__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A5E0()
{
    return (Unknown140 & 1) ^ 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A5F0__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A5F0()
{
    Unknown140 = 0x28;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A600__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A600()
{
    Unknown140 = 0x14;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A610__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A610()
{
    Unknown140 = 8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A620__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A620()
{
    Unknown140 = 4;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A630__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A630()
{
    Unknown140 = 2;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A640__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A640()
{
    Unknown140 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A650__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A650()
{
    return Unknown140 & 0x40;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A660__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A660()
{
    return Unknown140 & 0x20;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A670__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A670()
{
    return Unknown140 & 0x10;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A680__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A680()
{
    return Unknown140 & 8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A690__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A690()
{
    return Unknown140 & 4;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6A0__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6A0()
{
    return Unknown140 & 2;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6B0__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6B0()
{
    return Unknown140 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6C0__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6C0()
{
    return 0x48;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6C8__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6C8()
{
    return 0x44;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6D0__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6D0()
{
    return 0x28;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6D8__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6D8()
{
    return 0x14;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6E0__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6E0()
{
    return 8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6E8__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6E8()
{
    return 4;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6F0__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6F0()
{
    return 2;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6F8__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6F8()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A700__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A700()
{
    return Unknown13C & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A710__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A710()
{
    Unknown13C &= ~1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A728__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A728()
{
    Unknown13C |= 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A738__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A738()
{
    UnknownB0 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A740);

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A7A8__11cFE3DObjectf);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A7A8(float value)
{
    Unknown9C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A7B0__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A7B0()
{
    return Unknown98 & 0x10;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A7C0__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A7C0()
{
    Unknown98 &= ~0x10;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A7D8__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A7D8()
{
    Unknown98 |= 0x10;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A7E8__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A7E8()
{
    return Unknown98 & 8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A7F8__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A7F8()
{
    Unknown98 &= ~8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A810__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A810()
{
    Unknown98 |= 8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A820__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A820()
{
    return Unknown98 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A830__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A830()
{
    Unknown98 &= ~1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A848__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A848()
{
    Unknown98 |= 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A858__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A858()
{
    return Unknown98;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A860__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A860()
{
    Unknown98 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A868);

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A8E8__11cFE3DObjectiif);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A8E8(int value, int value2, float time)
{
    Unknown108 = value;
    Unknown10C = value2;
    Unknown110 = time;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A8F8__11cFE3DObjectf);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A8F8(float scale)
{
    UnknownF8 = scale;
    UnknownF4 = scale;
    UnknownF0 = scale;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A908);

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A948__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A948()
{
    Unknown44 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A958__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A958()
{
    Unknown44 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A960__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A960()
{
    return Unknown44;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A968__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A968()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A970__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A970()
{
    Unknown40 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A980__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A980()
{
    Unknown40 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A988__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A988()
{
    return Unknown40;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A990__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A990()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A998__11cFE3DObjectRC6t4vect);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A998(const t4vect& value)
{
    Unknown30.copyQuad(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A9A8__11cFE3DObjectRC6t4vect);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A9A8(const t4vect& value)
{
    Unknown20.copyQuad(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A9B8__11cFE3DObjectR6t4vect);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A9B8(t4vect& value)
{
    value.copyQuad(Unknown30);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A9C8__11cFE3DObjectR6t4vect);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A9C8(t4vect& value)
{
    value.copyQuad(Unknown20);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A9D8);

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AA08);

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AA60);

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AAA0__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016AAA0()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AAA8__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AAA8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AAB0__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AAB0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AAB8);

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AB18);

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AB78__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016AB78()
{
    return Unknown18;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AB80__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AB80()
{
    Unknown18 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AB88__11cFE3DObjectii);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AB88(int a, int b)
{
    UnknownCallback10.Unknown0 = a;
    UnknownCallback10.Func = reinterpret_cast<tCallbackFunc>(b);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AB98__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AB98()
{
    tCallback* callback = &UnknownCallback10;
    if (callback->Unknown0 && callback->Func) {
        callback->Func(this, callback);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016ABD0__11cFE3DObjectii);
#ifdef SKIP_ASM
void cFE3DObject::func_0016ABD0(int a, int b)
{
    UnknownCallback8.Unknown0 = a;
    UnknownCallback8.Func = reinterpret_cast<tCallbackFunc>(b);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016ABE0__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016ABE0()
{
    tCallback* callback = &UnknownCallback8;
    if (callback->Unknown0 && callback->Func) {
        callback->Func(this, callback);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AC18__11cFE3DObjectii);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AC18(int a, int b)
{
    UnknownCallback0.Unknown0 = a;
    UnknownCallback0.Func = reinterpret_cast<tCallbackFunc>(b);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AC28__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AC28()
{
    if (UnknownCallback0.Unknown0 && UnknownCallback0.Func) {
        UnknownCallback0.Func(this, &UnknownCallback0);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AC58__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AC58()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", _$_11cFE3DObject);
#ifdef SKIP_ASM
cFE3DObject::~cFE3DObject()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016ACC0);
