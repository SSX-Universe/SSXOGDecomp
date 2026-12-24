// Descriptive file name (the real one isn't known): what drives the riders' animations.
#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00145CC8.h"
#include "bxassert.h"

class cUnknown1EAC20Base;

// The member of tUnknown1EAC20 the state changes call (defined in an unsplit unit).
class tUnknown1EAC20 {
public:
    void func_001EACB0(tUnknown1EAC20* other);
    void func_001EACF8();
};

// What the clip's rider has at 0x6CF4: its voice.
struct tUnknownRiderView {
    /* 0x0000 */ char Unknown0000[0x6CF4];
    /* 0x6CF4 */ int Voice;
};

// The members of the clip's rider these read.
struct tUnknownRiderFloats {
    /* 0x000 */ char Unknown000[0x198];
    /* 0x198 */ float Unknown198;
    /* 0x19C */ char Unknown19C[0x2C];
    /* 0x1C8 */ float Unknown1C8;
    static tUnknownRiderFloats* get(cUnknown149138* state)
    {
        return reinterpret_cast<tUnknownRiderFloats*>(state->Unknown220);
    }
};

// The object whose members' addresses the getters at 0x151928 give out (only they are known).
class cUnknown151928 {
public:
    int* func_00151928();
    int* func_00151930();
    int* func_00151938();
    int* func_00151940();
    int* func_00151948();
    int* func_00151950();
    int* func_00151958();
    int* func_00151960();
    int* func_00151968();
    int* func_00151970();
    int* func_00151978();
    void func_001512D8(struct tUnknownPointers* to);

    /* 0x000 */ char Unknown000[0x3E0];
    /* 0x3E0 */ int Unknown3E0;
    /* 0x3E4 */ int Unknown3E4;
    /* 0x3E8 */ char Unknown3E8[0x14];
    /* 0x3FC */ int Unknown3FC;
    /* 0x400 */ int Unknown400;
    /* 0x404 */ int Unknown404;
    /* 0x408 */ int Unknown408;
    /* 0x40C */ int Unknown40C;
    /* 0x410 */ int Unknown410;
    /* 0x414 */ int Unknown414;
    /* 0x418 */ int Unknown418;
    /* 0x41C */ int Unknown41C;
    /* 0x420 */ int Unknown420;
};

struct tUnknownPointers {
    /* 0x000 */ char Unknown000[0x238];
    /* 0x238 */ int* Unknown238;
    /* 0x23C */ int* Unknown23C;
};

// A state a rider's animation is in: the clip it plays is found by its id in the list at 0x20.
class cUnknown151980 {
public:
    int func_00151980();
    int func_001519B8();
    int func_001519F0();
    int func_00151A28();
    int func_00151A60();
    int func_00151A98();
    int func_00151AD0();
    int func_00151B08();
    int func_00151B40();
    int func_00151B78();
    int func_00151BB0();
    int func_00151BE8();
    int func_00151C20();
    int func_00151C58();
    int func_00151C90();
    int func_00151CC8();
    int func_00151D00();
    int func_00151D38();
    int func_00151D70();
    int func_00151DA8();
    int func_00151DE0();
    int func_00151E18();
    int func_00151E50();
    int func_00151E88();
    int func_00151EC0();
    int func_00151EF8();
    int func_00151F30();
    int func_00151F68();
    int func_00151FA0();
    int func_00151FD8();
    bool func_00152010();
    bool func_00152038();
    bool func_00152060();
    bool func_00152088();
    bool func_001520B0();
    bool func_001520D8();
    bool func_00152100();
    bool func_00152128();
    bool func_00152150();
    bool func_00152178();
    bool func_001521A0();
    bool func_001521C8();
    bool func_001521F0();
    bool func_00152218();
    bool func_00152240();
    bool func_00152268();
    bool func_00152290();
    bool func_001522B8();
    bool func_001522E0();
    bool func_00152308();
    float func_00150E78();
    void func_00150E28();
    void func_00152330();
    int func_00150EA0();
    int func_00150EE0();
    int func_00150F10();

    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08; // the clip's id, and an index into D_002AC2C0
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ char* Unknown1C;
    /* 0x20 */ cUnknown148998 Unknown20;
};

struct tUnknownAnimDef {
    /* 0x0 */ int Unknown00;
    /* 0x4 */ int Unknown04;
    /* 0x8 */ int Unknown08;
};

extern tUnknownAnimDef D_002AC2C0[];

int func_0014CD18(int voice, int sound, int unknown, int priority);
float func_00147CE8(cUnknown149138* state);
void func_001493F0(int a, int b, int c, int d, int e, int f, int g);
int func_00149630(int a, int b, int c, int d, int g, int one);
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001493F0__Fiiiiiii);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00149630__Fiiiiii);

INCLUDE_ASM("_Unknown/tu_001493F0", func_001497F8__Fiiiiiii);
#ifdef SKIP_ASM
int func_001497F8(int a, int b, int c, int d, int e, int f, int g)
{
    func_001493F0(a, b, c, d, e, f, g);
    return func_00149630(a, b, c, d, g, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00149868__Fiiiiiii);
#ifdef SKIP_ASM
int func_00149868(int a, int b, int c, int d, int e, int f, int g)
{
    func_001493F0(a, b, c, d, e, f, g);
    return func_00149630(a, b, c, d, g, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001498D8);

INCLUDE_ASM("_Unknown/tu_001493F0", func_001499E0);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00149A90);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00149B98);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00149C78);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00149D28);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00149DD0__Fiiiiiii);
#ifdef SKIP_ASM
int func_00149DD0(int a, int b, int c, int d, int e, int f, int g)
{
    func_001493F0(a, b, c, d, e, f, g);
    return func_00149630(a, b, c, d, g, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00149E40__Fiiiiiii);
#ifdef SKIP_ASM
int func_00149E40(int a, int b, int c, int d, int e, int f, int g)
{
    func_001493F0(a, b, c, d, e, f, g);
    return func_00149630(a, b, c, d, g, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00149EB0);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00149F48);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014A0F8);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014A1C8);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014A5C0);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014AAA8__Fv);
#ifdef SKIP_ASM
void func_0014AAA8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014AAB0);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014AB18__FPvP14cUnknown149138);
#ifdef SKIP_ASM
void func_0014AB18(void* self, cUnknown149138* state)
{
    float frame = (1.0f - tUnknownRiderFloats::get(state)->Unknown1C8) *
                  static_cast<float>(state->Unknown224[0]->Unknown08->Unknown11 - 1);
    if (frame < 0.0f) {
        state->Unknown1E8[0] = 0.0f;
    } else {
        state->Unknown1E8[0] = frame;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014AB70__FPvP14cUnknown149138);
#ifdef SKIP_ASM
void func_0014AB70(void* self, cUnknown149138* state)
{
    float frame = tUnknownRiderFloats::get(state)->Unknown198 *
                  static_cast<float>(static_cast<int>(state->Unknown224[0]->Unknown08->Count) - 1);
    if (frame < 0.0f) {
        state->Unknown1E8[0] = 0.0f;
    } else {
        state->Unknown1E8[0] = frame;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014ABC8);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014B550);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014B788__Fv);
#ifdef SKIP_ASM
void func_0014B788()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014B790__FPvP14cUnknown149138);
#ifdef SKIP_ASM
void func_0014B790(void* self, cUnknown149138* state)
{
    float frame = (1.0f - tUnknownRiderFloats::get(state)->Unknown198) *
                  static_cast<float>(static_cast<int>(state->Unknown224[0]->Unknown08->Count) - 1);
    if (frame < 0.0f) {
        state->Unknown1E8[0] = 0.0f;
    } else {
        state->Unknown1E8[0] = frame;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014B7F0__FPvP14cUnknown149138P14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014B7F0(void* self, cUnknown149138* state, tUnknown1EAC20* from)
{
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    return func_0014CD18(reinterpret_cast<tUnknownRiderView*>(state->Unknown220)->Voice, 0x37, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014B830__FPvP14cUnknown149138P14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014B830(void* self, cUnknown149138* state, tUnknown1EAC20* from)
{
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    return func_0014CD18(reinterpret_cast<tUnknownRiderView*>(state->Unknown220)->Voice, 0x10, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014B870__FPvP14cUnknown149138P14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014B870(void* self, cUnknown149138* state, tUnknown1EAC20* from)
{
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    return func_0014CD18(reinterpret_cast<tUnknownRiderView*>(state->Unknown220)->Voice, 0x5, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014B8B0__FPvP14cUnknown149138P14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014B8B0(void* self, cUnknown149138* state, tUnknown1EAC20* from)
{
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    return func_0014CD18(reinterpret_cast<tUnknownRiderView*>(state->Unknown220)->Voice, 0x2, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014B8F0);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014B960__FPvP14cUnknown149138P14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014B960(void* self, cUnknown149138* state, tUnknown1EAC20* from)
{
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    return func_0014CD18(reinterpret_cast<tUnknownRiderView*>(state->Unknown220)->Voice, 0x50, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014B9A0);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014BB48__FPvP14cUnknown149138P14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014BB48(void* self, cUnknown149138* state, tUnknown1EAC20* from)
{
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    int result = func_0014CD18(reinterpret_cast<tUnknownRiderView*>(state->Unknown220)->Voice, 0x52, 0, 5);
    ASSERT(result != 0x1A6);
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014BB98);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014BD68);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014BE28__FPvP14cUnknown149138P14tUnknown1EAC20);
#ifdef SKIP_ASM
// 68.7%: retail branches to choose the sound and keeps the state in $a1; ours uses a conditional move
int func_0014BE28(void* self, cUnknown149138* state, tUnknown1EAC20* from)
{
    tUnknownRiderView* rider = reinterpret_cast<tUnknownRiderView*>(state->Unknown220);
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    int sound = *reinterpret_cast<int*>(reinterpret_cast<char*>(rider) + 0x344) == 2 ? 0x37 : 0x34;
    return func_0014CD18(rider->Voice, sound, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014BE78__FPvP14cUnknown149138P14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014BE78(void* self, cUnknown149138* state, tUnknown1EAC20* from)
{
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    return func_0014CD18(reinterpret_cast<tUnknownRiderView*>(state->Unknown220)->Voice, 0x7C, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014BEB8__FPvP14cUnknown149138P14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014BEB8(void* self, cUnknown149138* state, tUnknown1EAC20* from)
{
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    return func_0014CD18(reinterpret_cast<tUnknownRiderView*>(state->Unknown220)->Voice, 0x7B, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014BEF8__FPvP14cUnknown149138P14tUnknown1EAC20i);
#ifdef SKIP_ASM
int func_0014BEF8(void* self, cUnknown149138* state, tUnknown1EAC20* from, int sound)
{
    int result = 0x1A6;
    if (sound != state->Unknown1DC) {
        result = sound;
    }
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014BF30);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014BF88);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014BFE0);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014C020);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014C0F0);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014C1D0);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014CB38);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014CD18__Fiiii);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014FDE8);

INCLUDE_ASM("_Unknown/tu_001493F0", func_001503F8);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00150440__FP14cUnknown151980i);
#ifdef SKIP_ASM
cUnknown149138* func_00150440(cUnknown151980* self, int id)
{
    return self->Unknown20.func_001489D8(id);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00150460__FP14cUnknown151980);
#ifdef SKIP_ASM
int func_00150460(cUnknown151980* self)
{
    switch (*reinterpret_cast<int*>(self->Unknown1C + 0x16C)) {
    case 3:
        return func_0014CD18(reinterpret_cast<int>(self), 0xAE, 0, 5);
    case 4:
        return func_0014CD18(reinterpret_cast<int>(self), 0xAF, 0, 5);
    default:
        return func_0014CD18(reinterpret_cast<int>(self), 0x52, 0, 5);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001504A8);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00150848);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00150A10);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00150C60);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00150E28__14cUnknown151980);
#ifdef SKIP_ASM
void cUnknown151980::func_00150E28()
{
    reinterpret_cast<tUnknown1EAC20*>(&Unknown20)->func_001EACF8();
    Unknown08 = 0x1A6;
    Unknown10 = 1.0f;
    Unknown14 = -1;
    Unknown18 = 0;
    Unknown0C = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00150E78__14cUnknown151980);
#ifdef SKIP_ASM
float cUnknown151980::func_00150E78()
{
    return func_00147CE8(Unknown20.func_00148998(Unknown08));
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00150EA0__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00150EA0()
{
    return Unknown20.func_00148998(Unknown08)->Unknown1E8[0] == 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00150EE0__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00150EE0()
{
    return Unknown20.func_00148998(Unknown08)->Unknown218 >> 1 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00150F10__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00150F10()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    return state->Unknown1E8[0] >= static_cast<float>(static_cast<int>(state->Unknown224[0]->Unknown08->Count) - 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00150F70);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151070);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151170);

INCLUDE_ASM("_Unknown/tu_001493F0", func_001512D8__14cUnknown151928P16tUnknownPointers);
#ifdef SKIP_ASM
void cUnknown151928::func_001512D8(tUnknownPointers* to)
{
    to->Unknown238 = &Unknown3E0;
    to->Unknown23C = &Unknown3E4;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001512F0__14cAIUnknown46C0i);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151390);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151438);

INCLUDE_ASM("_Unknown/tu_001493F0", func_001514E0__14cAIUnknown46C0iii);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151588);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151630);

INCLUDE_ASM("_Unknown/tu_001493F0", func_001516D8);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151780);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151828);

INCLUDE_ASM("_Unknown/tu_001493F0", func_001518D0);

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151928__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151928()
{
    return &Unknown3E0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151930__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151930()
{
    return &Unknown420;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151938__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151938()
{
    return &Unknown41C;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151940__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151940()
{
    return &Unknown418;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151948__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151948()
{
    return &Unknown414;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151950__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151950()
{
    return &Unknown410;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151958__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151958()
{
    return &Unknown40C;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151960__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151960()
{
    return &Unknown408;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151968__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151968()
{
    return &Unknown404;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151970__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151970()
{
    return &Unknown400;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151978__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151978()
{
    return &Unknown3FC;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151980__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151980()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown214 >> 14 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001519B8__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_001519B8()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown218 >> 14 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001519F0__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_001519F0()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown214 >> 13 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151A28__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151A28()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown218 >> 13 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151A60__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151A60()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown214 >> 12 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151A98__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151A98()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown218 >> 12 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151AD0__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151AD0()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown214 >> 11 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151B08__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151B08()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown218 >> 11 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151B40__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151B40()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown214 >> 10 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151B78__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151B78()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown218 >> 10 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151BB0__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151BB0()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown214 >> 9 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151BE8__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151BE8()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown218 >> 9 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151C20__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151C20()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown214 >> 8 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151C58__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151C58()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown218 >> 8 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151C90__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151C90()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return (state->Unknown214 & 0x80) != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151CC8__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151CC8()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return (state->Unknown218 & 0x80) != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151D00__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151D00()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown214 >> 6 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151D38__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151D38()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown218 >> 6 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151D70__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151D70()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown214 >> 5 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151DA8__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151DA8()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown218 >> 5 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151DE0__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151DE0()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown214 >> 4 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151E18__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151E18()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown218 >> 4 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151E50__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151E50()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown214 >> 3 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151E88__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151E88()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown218 >> 3 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151EC0__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151EC0()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown214 >> 2 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151EF8__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151EF8()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown218 >> 2 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151F30__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151F30()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown214 >> 1 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151F68__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151F68()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown218 >> 1 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151FA0__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151FA0()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown214 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151FD8__14cUnknown151980);
#ifdef SKIP_ASM
int cUnknown151980::func_00151FD8()
{
    cUnknown149138* state = Unknown20.func_00148998(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->Unknown218 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00152010__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_00152010()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0x13;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00152038__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_00152038()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0x12;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00152060__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_00152060()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0x11;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00152088__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_00152088()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0x10;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001520B0__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_001520B0()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0xF;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001520D8__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_001520D8()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0xE;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00152100__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_00152100()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0xD;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00152128__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_00152128()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0xC;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00152150__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_00152150()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0xB;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00152178__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_00152178()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0xA;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001521A0__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_001521A0()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0x9;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001521C8__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_001521C8()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0x8;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001521F0__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_001521F0()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0x7;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00152218__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_00152218()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0x6;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00152240__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_00152240()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0x5;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00152268__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_00152268()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0x4;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00152290__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_00152290()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0x3;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001522B8__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_001522B8()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0x2;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001522E0__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_001522E0()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0x1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00152308__14cUnknown151980);
#ifdef SKIP_ASM
bool cUnknown151980::func_00152308()
{
    return D_002AC2C0[Unknown08].Unknown04 == 0x0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00152330__14cUnknown151980);
#ifdef SKIP_ASM
void cUnknown151980::func_00152330()
{
    reinterpret_cast<tUnknown1EAC20*>(&Unknown20)->func_001EACF8();
    Unknown08 = 0x1A6;
    Unknown10 = 1.0f;
    Unknown14 = -1;
    Unknown18 = 0;
    Unknown0C = 0;
}
#endif
