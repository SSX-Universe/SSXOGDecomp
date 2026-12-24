// Descriptive file name (the real one isn't known): the animation playback classes and the anim bank loading.
#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00145CC8.h"
#include "bxassert.h"
#include "memfill.h"
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00145CC8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146290);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146348);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146398);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001463F8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146418);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146438__12cUnknownPoolPv);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146440);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001464D8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146510);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146528);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146538);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146558__12cUnknownPoolPv);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146560);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146680);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001466B8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001466D0);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001466F8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146718);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146760);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001467B0);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001467E0);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146828);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001468D0);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146910);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001469B8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146AC8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146AF0);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146B60);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146BF0);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146C20);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146C50);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146D08__Fv);
#ifdef SKIP_ASM
void func_00146D08()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146D10);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146DF0);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146EC8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00146FB0);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147088);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147138__FPvi);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147438__FPv);
#ifdef SKIP_ASM
void func_00147438(void* self)
{
    func_00147138(self, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147440);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147610);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147658__14cUnknown147658ii);
#ifdef SKIP_ASM
void cUnknown147658::func_00147658(int index, int value)
{
    ASSERT(index < 8);
    Unknown0C[index] = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147670);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147828);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001478C8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001479A0);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147A28);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147B18);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147BF8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147CC8__14cUnknown149138);
#ifdef SKIP_ASM
void cUnknown149138::func_00147CC8()
{
    Unknown208 = static_cast<int>(Unknown224[0]->Unknown08->Count) - 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147CE8__FP14cUnknown149138);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147D58);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147E10);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00147F08);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001480E0);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148120);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001485B0);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148668);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001486C8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148760__14cUnknown148998f);
#ifdef SKIP_ASM
void cUnknown148998::func_00148760(float amount)
{
    for (cUnknown149138* state = Head; state != end(); state = state->Next) {
        ASSERT(state->Unknown28 != 0);
        state->Unknown14 += amount;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148798__14cUnknown148998i);
#ifdef SKIP_ASM
void cUnknown148998::func_00148798(int value)
{
    for (cUnknown149138* state = Head; state != end(); state = state->Next) {
        ASSERT(state->Unknown28 != 0);
        state->Unknown20C = value;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001487C8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148848);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148918);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148998__14cUnknown148998i);
#ifdef SKIP_ASM
cUnknown149138* cUnknown148998::func_00148998(int id)
{
    for (cUnknown149138* state = Head; state != end(); state = state->Next) {
        ASSERT(state->Unknown28 != 0);
        if (state->Unknown1DC == id) {
            return state;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001489D8__14cUnknown148998i);
#ifdef SKIP_ASM
cUnknown149138* cUnknown148998::func_001489D8(int id)
{
    for (cUnknown149138* state = Head; state != end(); state = state->Next) {
        ASSERT(state->Unknown28 != 0);
        if (state->Unknown1DC == id) {
            return state;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148A18);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148A38__14cUnknown148998);
#ifdef SKIP_ASM
void cUnknown148998::func_00148A38()
{
    for (cUnknown149138* state = Head; state != end(); state = state->Next) {
        ASSERT(state->Unknown28 != 0);
        state->Unknown208 = 1000;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148A70__14cUnknown148998i);
#ifdef SKIP_ASM
void cUnknown148998::func_00148A70(int value)
{
    for (cUnknown149138* state = Head; state != end(); state = state->Next) {
        ASSERT(state->Unknown28 != 0);
        if (state->Unknown1E0 == value) {
            state->Unknown208 = 1000;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148AA8__14cUnknown148998);
#ifdef SKIP_ASM
void cUnknown148998::func_00148AA8()
{
    for (cUnknown149138* state = Head; state != end(); state = state->Next) {
        ASSERT(state->Unknown28 != 0);
        state->Unknown210 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148AD8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148B68);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148B78);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148BD8__14cUnknown148BD8ii);
#ifdef SKIP_ASM
void cUnknown148BD8::func_00148BD8(int first, int second)
{
    Unknown3A8 = first;
    Unknown3AC = second;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148BE8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148CA8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148CF8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148D30__14cUnknown149138P15cUnknownHandler);
#ifdef SKIP_ASM
void cUnknown149138::func_00148D30(cUnknownHandler* handler)
{
    Unknown23C = handler;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148D38__14cUnknown149138P15cUnknownHandler);
#ifdef SKIP_ASM
void cUnknown149138::func_00148D38(cUnknownHandler* handler)
{
    Unknown238 = handler;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148D40__14cUnknown149138);
#ifdef SKIP_ASM
bool cUnknown149138::func_00148D40()
{
    return Unknown1E8[0] >= static_cast<float>(static_cast<int>(Unknown224[0]->Unknown08->Count) - 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148D88__14cUnknown149138);
#ifdef SKIP_ASM
bool cUnknown149138::func_00148D88()
{
    return Unknown1E8[0] == 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148DB0__14cUnknown149138i);
#ifdef SKIP_ASM
void cUnknown149138::func_00148DB0(int value)
{
    Unknown208 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148DB8__14cUnknown149138);
#ifdef SKIP_ASM
void cUnknown149138::func_00148DB8()
{
    Unknown208 = 1000;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148DC8__14cUnknown149138);
#ifdef SKIP_ASM
bool cUnknown149138::func_00148DC8()
{
    return Unknown208 < 1000;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148DD8__14cUnknown149138i);
#ifdef SKIP_ASM
void cUnknown149138::func_00148DD8(int value)
{
    Unknown204 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148DE0__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148DE0()
{
    return Unknown204;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148DE8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148DE8()
{
    return Unknown20C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148DF0__14cUnknown149138i);
#ifdef SKIP_ASM
void cUnknown149138::func_00148DF0(int value)
{
    Unknown20C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148DF8__14cUnknown149138);
#ifdef SKIP_ASM
void cUnknown149138::func_00148DF8()
{
    Unknown210 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E00__14cUnknown149138);
#ifdef SKIP_ASM
void cUnknown149138::func_00148E00()
{
    Unknown210 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E10__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E10()
{
    return Unknown210;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E18__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E18()
{
    return Unknown214 >> 14 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E28__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E28()
{
    return Unknown218 >> 14 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E38__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E38()
{
    return Unknown214 >> 13 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E48__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E48()
{
    return Unknown218 >> 13 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E58__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E58()
{
    return Unknown214 >> 12 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E68__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E68()
{
    return Unknown218 >> 12 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E78__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E78()
{
    return Unknown214 >> 11 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E88__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E88()
{
    return Unknown218 >> 11 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148E98__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148E98()
{
    return Unknown214 >> 10 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148EA8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148EA8()
{
    return Unknown218 >> 10 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148EB8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148EB8()
{
    return Unknown214 >> 9 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148EC8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148EC8()
{
    return Unknown218 >> 9 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148ED8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148ED8()
{
    return Unknown214 >> 8 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148EE8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148EE8()
{
    return Unknown218 >> 8 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148EF8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148EF8()
{
    return (Unknown214 & 0x80) != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F08__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F08()
{
    return (Unknown218 & 0x80) != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F18__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F18()
{
    return Unknown214 >> 6 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F28__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F28()
{
    return Unknown218 >> 6 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F38__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F38()
{
    return Unknown214 >> 5 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F48__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F48()
{
    return Unknown218 >> 5 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F58__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F58()
{
    return Unknown214 >> 4 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F68__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F68()
{
    return Unknown218 >> 4 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F78__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F78()
{
    return Unknown214 >> 3 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F88__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F88()
{
    return Unknown218 >> 3 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148F98__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148F98()
{
    return Unknown214 >> 2 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148FA8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148FA8()
{
    return Unknown218 >> 2 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148FB8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148FB8()
{
    return Unknown214 >> 1 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148FC8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148FC8()
{
    return Unknown218 >> 1 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148FD8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148FD8()
{
    return Unknown214 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148FE8__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00148FE8()
{
    return Unknown218 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00148FF8__14cUnknown149138i);
#ifdef SKIP_ASM
void cUnknown149138::func_00148FF8(int value)
{
    Unknown200 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149000__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00149000()
{
    return Unknown200;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149008__14cUnknown149138if);
#ifdef SKIP_ASM
void cUnknown149138::func_00149008(int index, float value)
{
    Unknown1F4[index] = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149018__14cUnknown149138i);
#ifdef SKIP_ASM
float cUnknown149138::func_00149018(int index)
{
    return Unknown1F4[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149028__14cUnknown149138if);
#ifdef SKIP_ASM
// 90.8%: the branch to the store is laid out with one more instruction before it
void cUnknown149138::func_00149028(int index, float value)
{
    float* slot = &Unknown1E8[index];
    if (value < 0.0f) {
        *slot = 0.0f;
    } else {
        *slot = value;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149058__14cUnknown149138i);
#ifdef SKIP_ASM
float cUnknown149138::func_00149058(int index)
{
    return Unknown1E8[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149068__14cUnknown149138i);
#ifdef SKIP_ASM
void cUnknown149138::func_00149068(int value)
{
    Unknown1E0 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149070__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00149070()
{
    return Unknown1E0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149078__14cUnknown149138i);
#ifdef SKIP_ASM
void cUnknown149138::func_00149078(int value)
{
    Unknown1DC = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149080__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00149080()
{
    return Unknown1DC;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149088__14cUnknown149138i);
#ifdef SKIP_ASM
void cUnknown149138::func_00149088(int value)
{
    Unknown1E4 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149090__14cUnknown149138);
#ifdef SKIP_ASM
int cUnknown149138::func_00149090()
{
    return Unknown1E4;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149098__14cUnknown149138iP12cUnknownClip);
#ifdef SKIP_ASM
void cUnknown149138::func_00149098(int index, cUnknownClip* clip)
{
    ASSERT(index < 3);
    Unknown224[index] = clip;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001490B0__14cUnknown149138i);
#ifdef SKIP_ASM
cUnknownClip* cUnknown149138::func_001490B0(int index)
{
    return Unknown224[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001490C0__14cUnknown149138i);
#ifdef SKIP_ASM
cUnknownClip* cUnknown149138::func_001490C0(int index)
{
    return Unknown224[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001490D0);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149128__14cUnknown149138);
#ifdef SKIP_ASM
cUnknownRider* cUnknown149138::func_00149128()
{
    return Unknown220;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149130__14cUnknown149138P13cUnknownRider);
#ifdef SKIP_ASM
void cUnknown149138::func_00149130(cUnknownRider* rider)
{
    Unknown220 = rider;
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149138);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001491B8__13cUnknownPoolsPv);
#ifdef SKIP_ASM
void cUnknownPools::func_001491B8(void* item)
{
    Unknown230.func_00146558(item);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001491C0__13cUnknownPoolsPv);
#ifdef SKIP_ASM
void cUnknownPools::func_001491C0(void* item)
{
    Unknown220.func_00146438(item);
}
#endif

INCLUDE_ASM("_Unknown/tu_00145CC8", func_001491C8);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149218);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149238);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149258);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149320);

INCLUDE_ASM("_Unknown/tu_00145CC8", func_00149388);
