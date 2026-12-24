// Descriptive file name (the real one isn't known): what drives the riders' animations.
#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00145CC8.h"
#include "bx/bxobjnode.h"
#include "math/vector.h"
#include "bxassert.h"
#include "math/eamath.h"
#include "ui/overlaycolours.h"

class cUnknown1EAC20Base;

// The member of tUnknown1EAC20 the state changes call (defined in an unsplit unit).
class tUnknown1EAAF0 {
public:
    void func_001EAAF0();
};

// What a state's two handlers are (descriptive names).
class tUnknownStateHandler {
public:
    virtual void update(cUnknown149138* state);
};
class tUnknownStateEnd {
public:
    virtual int next(cUnknown149138* state, cUnknown148998* list, int clip);
};

class tUnknown1EAC20 {
public:
    bool func_001EAC78();
    cUnknown149138* func_001EAC38(int index);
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

int func_0014CD18(int player, int clip, int arg, int priority);
float func_00147CE8(cUnknown149138* state);
int func_001493F0(int a, int b, int c, int d, int e, int f, int g);
int func_00149630(int a, int b, int c, int d, int g, int one);
// The animation player again, as the class that starts a clip (SSX Tricky's cAIUnknown46C0; src/ai/ai.h still
// has Tricky's layout of it, which this file does not include): the first virtual prepares a new state.
class cUnknownAnimStarter : public cUnknown151980 {
public:
    /* ..... */ char UnknownPad[0x3D4 - sizeof(cUnknown151980)];
    virtual void func_00(cUnknown149138* state);
};
class cAIUnknown46C0 : public cUnknownAnimStarter {
public:
    int func_001514E0(int id, int arg, int frames);
    int func_001512F0(int layer);

    /* 0x3D8 */ int Unknown3D8; // which row of D_0027A528
    /* 0x3DC */ int Unknown3DC;
};

// Per character: the animation of each of the states.
struct tUnknownStartRow {
    /* 0x00 */ int Unknown00[9];
};
extern tUnknownStartRow D_0027A528[];
extern int D_002AEC68[3]; // what a clip's description starts as

// A clip's description: the clip, what kind of state plays it, and its flags.
struct tUnknownClipDesc {
    /* 0x0 */ int Clip;
    /* 0x4 */ int Kind;
    /* 0x8 */ unsigned int Flags;
};
// The part of a played clip that its virtual (vtable at 0x1D0) frees it through.
class cUnknownStateNode {
public:
    /* 0x000 */ char Unknown000[0x1D0];
    virtual void unknownSlot1();
};
extern "C" void func_00148918(cUnknown148998* list, cUnknown149138* state, int frames);
extern "C" int func_001485B0(cUnknown148998* list);
extern "C" int func_00147B18(cUnknown149138* state);
extern "C" void func_00147A28(cUnknown149138* state, int frames);
extern int D_002AD6C0[];
extern int D_002AD6D0[][3];
extern int D_002AD6E8[][2];
extern int D_002AD700[];
// The animation player of the clip's rider.
static inline cUnknown151980* riderPlayer(cUnknown149138* state)
{
    return *reinterpret_cast<cUnknown151980**>(reinterpret_cast<char*>(state->Unknown220) + 0x6CF4);
}
extern int D_002AD718[][4];
extern int D_002AD748[][6];
extern int D_002AD858[6][5];

// Puts a layer's clip the given part of the way through.
static inline void setClipPosition(cUnknown149138* state, int layer, float part)
{
    float frame = part * static_cast<float>(static_cast<int>(state->Unknown224[layer]->Unknown08->Count) - 1);
    if (frame < 0.0f) {
        state->Unknown1E8[layer] = 0.0f;
    } else {
        state->Unknown1E8[layer] = frame;
    }
}
extern "C" void MEM_copy(void* dest, const void* src, unsigned int size);
extern "C" cUnknown149138* func_0014BFE0(cUnknown151980* self);
extern "C" void func_001478C8(cUnknown149138* state, int layer, int clip);
extern "C" void func_00148120(cUnknown149138* state, float weight);
extern "C" void func_001487C8(void* states, cBxReplayFrame* frame);
extern "C" void func_00148848(void* states, cBxReplayFrame* frame);
int func_00149E40(int a, int b, int c, int d, int e, int f, int g);
unsigned int func_002109E0(); // a random number
extern "C" void func_0014CB38(cUnknown151980* self);
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001493F0__Fiiiiiii);
#ifdef SKIP_ASM
// 88%: register use differs
int func_001493F0(int a, int b, int c, int d, int e, int f, int g)
{
    cUnknown149138* state = reinterpret_cast<cUnknown149138*>(b);
    const tUnknownClipDesc* desc = reinterpret_cast<const tUnknownClipDesc*>(g);
    state->Unknown210 = 1;
    state->Unknown1DC = d;
    state->Unknown28 = 1;
    state->Unknown1E0 = desc->Kind;
    func_001478C8(state, 0, desc->Clip);
    state->Unknown1E4 = 1;
    state->Unknown21C = 0;
    if (desc->Flags & 1) {
        state->Unknown200 = 1;
    }
    if (desc->Flags & 8) {
        state->Unknown20 = 1;
    }
    cUnknown151980* player = *reinterpret_cast<cUnknown151980**>(
        reinterpret_cast<char*>(state->Unknown220) + 0x6CF4);
    state->Unknown20C = player->Unknown0C;
    state->Unknown14 = *reinterpret_cast<float*>(&player->Unknown18);
    state->Unknown18 = player->Unknown14;
    int frame = 0;
    switch (f) {
    case 1:
        frame = state->Unknown224[0]->Unknown08->Unknown10[3];
        break;
    case 2:
        frame = state->Unknown224[0]->Unknown08->Unknown10[4];
        break;
    case 3:
        frame = state->Unknown224[0]->Unknown08->Unknown10[5];
        break;
    case 4:
        frame = state->Unknown224[0]->Unknown08->Unknown10[6];
        break;
    case 5:
        break;
    case 6:
        frame = static_cast<int>(state->Unknown224[0]->Unknown08->Count) - 1;
        break;
    case 7:
        frame = state->Unknown224[0]->Unknown08->Unknown10[1];
        break;
    }
    float start = static_cast<float>(frame + e);
    if (start < 0.0f) {
        state->Unknown1E8[0] = 0.0f;
    } else {
        state->Unknown1E8[0] = start;
    }
    state->Unknown10 = player->Unknown10;
    switch (desc->Flags >> 4 & 7) {
    case 1:
        state->Unknown208 = state->Unknown224[0]->Unknown08->Unknown10[3];
        break;
    case 2:
        state->Unknown208 = state->Unknown224[0]->Unknown08->Unknown10[4];
        break;
    case 3:
        state->Unknown208 = state->Unknown224[0]->Unknown08->Unknown10[5];
        break;
    case 4:
        state->Unknown208 = state->Unknown224[0]->Unknown08->Unknown10[6];
        break;
    case 5:
        state->Unknown208 = 0;
        break;
    case 6:
        state->Unknown208 = static_cast<int>(state->Unknown224[0]->Unknown08->Count) - 1;
        break;
    case 7:
        state->Unknown208 = state->Unknown224[0]->Unknown08->Unknown10[1];
        break;
    }
    return d;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00149630__Fiiiiii);
#ifdef SKIP_ASM
// 99.6%: the description pointer and the frame count are in each other's registers
int func_00149630(int a, int b, int c, int d, int g, int one)
{
    cUnknown149138* state = reinterpret_cast<cUnknown149138*>(b);
    cUnknown148998* list = reinterpret_cast<cUnknown148998*>(c);
    const tUnknownClipDesc* desc = reinterpret_cast<const tUnknownClipDesc*>(g);
    int frames = 0;
    if (desc->Kind == 6) {
        func_00148918(list, state, 0);
        int left = func_00147B18(state);
        state->Unknown08 = 0.0f;
        func_00147A28(state, left);
        return d;
    }
    switch (desc->Flags >> 7 & 3) {
    case 0:
        reinterpret_cast<tUnknown1EAC20*>(list)->func_001EACF8();
        break;
    case 2:
        list->func_00148AA8();
        frames = func_00147B18(state);
        state->Unknown08 = 0.0f;
        break;
    case 1:
        if (func_001485B0(list) < 0) {
            reinterpret_cast<cUnknownStateNode*>(state)->unknownSlot1();
            return 0x1A6;
        }
        list->func_00148AA8();
        frames = func_00147B18(state);
        if (frames < 0) {
            reinterpret_cast<tUnknown1EAC20*>(list)->func_001EACF8();
            func_00148918(list, state, 0);
            return d;
        }
        state->Unknown08 = 0.0f;
        break;
    }
    if (one) {
        cUnknown149138* previous = list->func_00148998(state->Unknown1DC);
        if (previous && desc->Kind != 0xF) {
            list->func_00148668(3);
            func_00147A28(previous, 3);
            reinterpret_cast<cUnknownStateNode*>(state)->unknownSlot1();
        } else {
            func_00148918(list, state, frames);
        }
    }
    return d;
}
#endif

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
#ifdef SKIP_ASM
extern "C" int func_001498D8(int a, cUnknown149138* state, cUnknown148998* list, int d, int e, int f, int g)
{
    float frame = 0.0f;
    cUnknown149138* current = list->func_00148998(0);
    if (current) {
        frame = current->Unknown1E8[0];
        reinterpret_cast<tUnknown1EAC20*>(list)->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(current));
    }
    func_001493F0(a, reinterpret_cast<int>(state), reinterpret_cast<int>(list), d, e, f, g);
    func_001478C8(state, 0, 0x3A);
    state->Unknown1E4 = 1;
    if (frame < 0.0f) {
        state->Unknown1E8[0] = 0.0f;
    } else {
        state->Unknown1E8[0] = frame;
    }
    return func_00149630(a, reinterpret_cast<int>(state), reinterpret_cast<int>(list), d, g, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001499E0);
#ifdef SKIP_ASM
// 90.91%: the choice is stored a little earlier, before the table's address is complete
extern "C" int func_001499E0(int a, cUnknown149138* state, int c, int d, int e, int f, int g)
{
    func_001493F0(a, reinterpret_cast<int>(state), c, d, e, f, g);
    int choice = func_002109E0() % 3;
    state->Unknown21C = choice;
    func_001478C8(state, 0, D_002AD6C0[choice]);
    return func_00149630(a, reinterpret_cast<int>(state), c, d, g, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00149A90);
#ifdef SKIP_ASM
// 98.41%: register choice only
extern "C" int func_00149A90(int a, cUnknown149138* state, int c, int d, int e, int f, int g)
{
    func_001493F0(a, reinterpret_cast<int>(state), c, d, e, f, g);
    int choice = func_002109E0() % 2;
    state->Unknown21C = choice;
    if (d == 0x3C) {
        func_001478C8(state, 0, D_002AD6D0[choice][0]);
    } else if (d == 0x3D) {
        func_001478C8(state, 0, D_002AD6D0[choice][1]);
    } else {
        func_001478C8(state, 0, D_002AD6D0[choice][2]);
    }
    return func_00149630(a, reinterpret_cast<int>(state), c, d, g, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00149B98);
#ifdef SKIP_ASM
extern "C" int func_00149B98(int a, cUnknown149138* state, int c, int d, int e, int f, int g)
{
    func_001493F0(a, reinterpret_cast<int>(state), c, d, e, f, g);
    int choice = func_002109E0() % 3;
    state->Unknown21C = choice;
    if (d == 0x3A) {
        func_001478C8(state, 0, D_002AD6E8[choice][0]);
    } else {
        func_001478C8(state, 0, D_002AD6E8[choice][1]);
    }
    return func_00149630(a, reinterpret_cast<int>(state), c, d, g, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00149C78);
#ifdef SKIP_ASM
// 90.91%: as func_001499E0
extern "C" int func_00149C78(int a, cUnknown149138* state, int c, int d, int e, int f, int g)
{
    func_001493F0(a, reinterpret_cast<int>(state), c, d, e, f, g);
    int choice = func_002109E0() % 5;
    state->Unknown21C = choice;
    func_001478C8(state, 0, D_002AD700[choice]);
    return func_00149630(a, reinterpret_cast<int>(state), c, d, g, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00149D28);
#ifdef SKIP_ASM
// 97.14%: register choice only
extern "C" int func_00149D28(int a, cUnknown149138* state, int c, int d, int e, int f, int g)
{
    func_001493F0(a, reinterpret_cast<int>(state), c, d, e, f, g);
    if (*reinterpret_cast<int*>(reinterpret_cast<char*>(state->Unknown220) + 0x344) == 2) {
        func_001478C8(state, 0, 0x95);
    } else {
        func_001478C8(state, 0, 0x92);
    }
    return func_00149630(a, reinterpret_cast<int>(state), c, d, g, 1);
}
#endif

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
#ifdef SKIP_ASM
extern "C" void func_00149EB0(void* self, cUnknown149138* state)
{
    float amount = *reinterpret_cast<float*>(reinterpret_cast<char*>(state->Unknown220) + 0x180);
    func_001478C8(state, 0, 0x42);
    float frame = static_cast<float>(static_cast<int>(state->Unknown224[0]->Unknown08->Count) - 1) * amount;
    if (frame < 0.0f) {
        state->Unknown1E8[0] = 0.0f;
    } else {
        state->Unknown1E8[0] = frame;
    }
    state->Unknown1E4 = 1;
    state->Unknown1F4[0] = 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00149F48);
#ifdef SKIP_ASM
// 94%: the two absolute values are worked out in another order
extern "C" void func_00149F48(void* self, cUnknown149138* state)
{
    char* rider = reinterpret_cast<char*>(state->Unknown220);
    float x = *reinterpret_cast<float*>(rider + 0x1E0);
    float y = *reinterpret_cast<float*>(rider + 0x1EC);
    float weight;
    float across;
    if (x == 0.0f && y == 0.0f) {
        weight = 1.0f;
        across = __builtin_fabsf(y);
    } else {
        across = __builtin_fabsf(y);
        weight = __builtin_fabsf(x) / (__builtin_fabsf(x) + across);
    }
    if (*reinterpret_cast<int*>(rider + 0x144) != 0) {
        x = -x;
    }
    if (x < 0.0f) {
        func_001478C8(state, 0, 0x1D);
    } else {
        func_001478C8(state, 0, 0x1E);
    }
    if (y < 0.0f) {
        func_001478C8(state, 1, 0x1B);
    } else {
        func_001478C8(state, 1, 0x1C);
    }
    float frame = __builtin_fabsf(x) * static_cast<float>(static_cast<int>(state->Unknown224[0]->Unknown08->Count) - 1);
    if (frame < 0.0f) {
        state->Unknown1E8[0] = 0.0f;
    } else {
        state->Unknown1E8[0] = frame;
    }
    frame = across * static_cast<float>(static_cast<int>(state->Unknown224[1]->Unknown08->Count) - 1);
    if (frame < 0.0f) {
        state->Unknown1E8[1] = 0.0f;
    } else {
        state->Unknown1E8[1] = frame;
    }
    state->Unknown1F4[0] = weight;
    state->Unknown1F4[1] = 1.0f - weight;
    state->Unknown1E4 = 2;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014A0F8);
#ifdef SKIP_ASM
// 92.31%: the call is made before the frame count is taken from the clip
extern "C" void func_0014A0F8(void* self, cUnknown149138* state)
{
    float amount = tUnknownRiderFloats::get(state)->Unknown198;
    func_001478C8(state, 0, 0x65);
    state->Unknown1E4 = 1;
    state->Unknown1F4[0] = 1.0f - amount;
    func_00148120(state, 1.0f);
    func_001478C8(state, 1, 0x8B);
    state->Unknown1F4[1] = amount;
    int count = static_cast<int>(state->Unknown224[1]->Unknown08->Count) - 1;
    float frame = static_cast<float>(count) * func_00147CE8(state);
    if (frame < 0.0f) {
        state->Unknown1E8[1] = 0.0f;
    } else {
        state->Unknown1E8[1] = frame;
    }
    state->Unknown1E4 = 2;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014A1C8);
#ifdef SKIP_ASM
// 97.7%: the rider's values are loaded in another order
extern "C" void func_0014A1C8(void* self, cUnknown149138* state)
{
    char* rider = reinterpret_cast<char*>(state->Unknown220);
    float x = *reinterpret_cast<float*>(rider + 0x1A4);
    float y = *reinterpret_cast<float*>(rider + 0x18C);
    float across = __builtin_fabsf(x);
    float along = __builtin_fabsf(y);
    float blend = *reinterpret_cast<float*>(rider + 0x198);
    if (*reinterpret_cast<int*>(rider + 0x144) != 0) {
        y = -y;
        x = -x;
    }
    float margin = -*reinterpret_cast<float*>(rider + 0x1A8) * (1.0f / 60.0f);
    float target = *reinterpret_cast<float*>(rider + 0x1AC);
    float near;
    if (target + margin < x) {
        near = x - margin;
    } else if (x < target - margin) {
        near = x + margin;
    } else {
        near = target;
    }
    if (near * x < 0.0f) {
        state->Unknown21C = func_002109E0() % 3;
    }
    if (x == 0.0f && along == 0.0f) {
        state->Unknown1F4[0] = 1.0f - blend;
        state->Unknown1F4[1] = blend;
        state->Unknown1E4 = 2;
        func_001478C8(state, 0, 0x6A);
        func_001478C8(state, 1, 0x6B);
        state->Unknown20 = 1;
        func_00148120(state, 1.0f);
        return;
    }
    int choice = state->Unknown21C;
    if (along == 0.0f) {
        state->Unknown1F4[0] = 1.0f - blend;
        state->Unknown1F4[1] = blend;
        state->Unknown1E4 = 2;
        if (0.0f < x) {
            func_001478C8(state, 0, D_002AD718[choice][1]);
            func_001478C8(state, 1, D_002AD718[choice][3]);
        } else {
            func_001478C8(state, 0, D_002AD718[choice][0]);
            func_001478C8(state, 1, D_002AD718[choice][2]);
        }
        setClipPosition(state, 0, across);
        setClipPosition(state, 1, across);
    } else {
        ASSERT(blend == 0.0f);
        state->Unknown1F4[0] = 1.0f - along;
        state->Unknown1F4[1] = along;
        state->Unknown1E4 = 2;
        if (0.0f < x) {
            func_001478C8(state, 0, D_002AD718[choice][1]);
        } else {
            func_001478C8(state, 0, D_002AD718[choice][0]);
        }
        if (0.0f < y) {
            func_001478C8(state, 1, 0x64);
        } else {
            func_001478C8(state, 1, 0x63);
        }
        setClipPosition(state, 0, across);
        setClipPosition(state, 1, along);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014A5C0);
#ifdef SKIP_ASM
// 97.3%: load and store order differ
extern "C" void func_0014A5C0(void* self, cUnknown149138* state)
{
    char* rider = reinterpret_cast<char*>(state->Unknown220);
    float x = *reinterpret_cast<float*>(rider + 0x1A4);
    float y = *reinterpret_cast<float*>(rider + 0x18C);
    float across = __builtin_fabsf(x);
    float along = __builtin_fabsf(y);
    float blend = *reinterpret_cast<float*>(rider + 0x198);
    if (*reinterpret_cast<int*>(rider + 0x144) != 0) {
        y = -y;
        x = -x;
    }
    float margin = -*reinterpret_cast<float*>(rider + 0x1A8) * (1.0f / 60.0f);
    float target = *reinterpret_cast<float*>(rider + 0x1AC);
    float near;
    if (target + margin < x) {
        near = x - margin;
    } else if (x < target - margin) {
        near = x + margin;
    } else {
        near = target;
    }
    if (near * x < 0.0f) {
        state->Unknown21C = func_002109E0() % 3;
    }
    int choice = state->Unknown21C;
    if (x == 0.0f && along == 0.0f && (blend == 1.0f || blend == 0.0f)) {
        state->Unknown1F4[0] = 1.0f;
        if (blend == 0.0f) {
            func_001478C8(state, 0, 0x6A);
        } else {
            func_001478C8(state, 0, 0x6B);
        }
        state->Unknown20 = 1;
        state->Unknown1E4 = 1;
        func_00148120(state, 1.0f);
        return;
    }
    if (along == 0.0f) {
        if (blend < 0.5f) {
            float amount = blend + blend;
            state->Unknown1F4[0] = 1.0f - amount;
            state->Unknown1F4[1] = amount;
            if (0.0f < x) {
                func_001478C8(state, 0, D_002AD748[choice][1]);
                func_001478C8(state, 1, D_002AD748[choice][5]);
            } else {
                func_001478C8(state, 0, D_002AD748[choice][0]);
                func_001478C8(state, 1, D_002AD748[choice][4]);
            }
        } else {
            float amount = blend + blend;
            state->Unknown1F4[0] = 2.0f - amount;
            state->Unknown1F4[1] = amount - 1.0f;
            if (0.0f < x) {
                func_001478C8(state, 0, D_002AD748[choice][5]);
                func_001478C8(state, 1, D_002AD748[choice][3]);
            } else {
                func_001478C8(state, 0, D_002AD748[choice][4]);
                func_001478C8(state, 1, D_002AD748[choice][2]);
            }
        }
        state->Unknown1E4 = 2;
        setClipPosition(state, 0, across);
        setClipPosition(state, 1, across);
    } else {
        ASSERT(blend == 0.0f);
        state->Unknown1F4[0] = 1.0f - along;
        state->Unknown1F4[1] = along;
        state->Unknown1E4 = 2;
        if (0.0f < x) {
            func_001478C8(state, 0, D_002AD748[choice][1]);
        } else {
            func_001478C8(state, 0, D_002AD748[choice][0]);
        }
        if (0.0f < y) {
            func_001478C8(state, 1, 0x64);
        } else {
            func_001478C8(state, 1, 0x63);
        }
        setClipPosition(state, 0, across);
        setClipPosition(state, 1, along);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014AAA8__Fv);
#ifdef SKIP_ASM
void func_0014AAA8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014AAB0);
#ifdef SKIP_ASM
extern "C" void func_0014AAB0(void* self, cUnknown149138* state)
{
    func_00148120(state, 1.0f);
    if (state->Unknown224[0]->Unknown08->Unknown10[1] < state->Unknown1E8[0]) {
        state->Unknown10 = 1.0f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014AB18__FPvP14cUnknown149138);
#ifdef SKIP_ASM
void func_0014AB18(void* self, cUnknown149138* state)
{
    float frame = (1.0f - tUnknownRiderFloats::get(state)->Unknown1C8) *
                  static_cast<float>(state->Unknown224[0]->Unknown08->Unknown10[1] - 1);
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
#ifdef SKIP_ASM
// 95%: load and store order differ
extern "C" void func_0014B550(void* self, cUnknown149138* state)
{
    char* rider = reinterpret_cast<char*>(state->Unknown220);
    int stance = *reinterpret_cast<int*>(rider + 0x344);
    int surface = *reinterpret_cast<int*>(rider + 0x16C);
    if (stance == 2 && surface == stance) {
        state->Unknown1F4[0] = 1.0f;
        func_001478C8(state, 0, 0x95);
        state->Unknown20 = 1;
        state->Unknown1E4 = 1;
        func_00148120(state, 1.0f);
        return;
    }
    float blend = *reinterpret_cast<float*>(rider + 0x198);
    float x = *reinterpret_cast<float*>(rider + 0x1A4);
    float across = __builtin_fabsf(x);
    state->Unknown1F4[0] = 1.0f - blend;
    state->Unknown1F4[1] = blend;
    state->Unknown1E4 = 2;
    if (across == 0.0f || surface == 1 || surface == 2) {
        func_001478C8(state, 0, D_002AD858[4][surface]);
        func_001478C8(state, 1, D_002AD858[5][surface]);
        state->Unknown20 = 1;
        func_00148120(state, 1.0f);
    } else {
        if (0.0f < x) {
            func_001478C8(state, 0, D_002AD858[0][surface]);
            func_001478C8(state, 1, D_002AD858[1][surface]);
        } else {
            func_001478C8(state, 0, D_002AD858[2][surface]);
            func_001478C8(state, 1, D_002AD858[3][surface]);
        }
        setClipPosition(state, 0, across);
        setClipPosition(state, 1, across);
    }
}
#endif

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
#ifdef SKIP_ASM
extern "C" int func_0014B8F0(void* self, cUnknown149138* state, tUnknown1EAC20* states)
{
    states->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    char* rider = reinterpret_cast<char*>(state->Unknown220);
    float* first = reinterpret_cast<float*>(rider + 0x1A4);
    float* second = reinterpret_cast<float*>(rider + 0x18C);
    float* third = reinterpret_cast<float*>(rider + 0x198);
    first[2] = 0.0f;
    first[0] = 0.0f;
    first[1] = 0.0f;
    second[2] = 0.0f;
    second[0] = 0.0f;
    second[1] = 0.0f;
    third[2] = 0.0f;
    third[0] = 0.0f;
    third[1] = 0.0f;
    return func_0014CD18(*reinterpret_cast<int*>(rider + 0x6CF4), 0x34, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014B960__FPvP14cUnknown149138P14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014B960(void* self, cUnknown149138* state, tUnknown1EAC20* from)
{
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    return func_0014CD18(reinterpret_cast<tUnknownRiderView*>(state->Unknown220)->Voice, 0x50, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014B9A0);
#ifdef SKIP_ASM
// 88%: retail keeps the id in the saved register the result goes through
extern "C" int func_0014B9A0(void* self, cUnknown149138* state, tUnknown1EAC20* list)
{
    list->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    int id = state->Unknown1DC;
    if (id == 0x55) {
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0x5D, 0, 5);
    } else if (id == 0x56) {
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0x5E, 0, 5);
    } else if (id == 0x57) {
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0x5F, 0, 5);
    } else if (id == 0x58) {
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0x60, 0, 5);
    } else if (id == 0x59) {
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0x61, 0, 5);
    } else if (id == 0x5A) {
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0x62, 0, 5);
    } else if (id == 0x5B) {
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0x63, 0, 5);
    } else if (id == 0x5C) {
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0x64, 0, 5);
    } else if (id == 0xB1) {
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0x63, 0, 5);
    } else if (id == 0xB0) {
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0x64, 0, 5);
    } else if (id == 0xB2) {
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0x5E, 0, 5);
    } else if (id == 0xB3) {
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0x5D, 0, 5);
    } else if (id == 0xB5) {
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0x63, 0, 5);
    } else if (id == 0xB4) {
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0x64, 0, 5);
    } else if (id == 0xB6) {
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0x5E, 0, 5);
    } else if (id == 0xB7) {
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0x5D, 0, 5);
    } else if (id == 0xAE || id == 0xAF) {
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0x52, 0, 5);
    }
    return id;
}
#endif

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
#ifdef SKIP_ASM
// 91%: retail keeps the rider in a saved register
extern "C" int func_0014BB98(void* self, cUnknown149138* state, tUnknown1EAC20* list, int kind)
{
    list->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    riderPlayer(state)->Unknown10 = state->Unknown10;
    switch (kind) {
    case 0xD2:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xB8, 0, 7);
    case 0xD3:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xB9, 0, 7);
    case 0xD4:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xBA, 0, 7);
    case 0xD5:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xBB, 0, 7);
    case 0xEB:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xD1, 0, 7);
    case 0xD6:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xBC, 0, 7);
    case 0xD7:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xBD, 0, 7);
    case 0xD8:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xBE, 0, 7);
    case 0xD9:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xBF, 0, 7);
    case 0xDA:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xC0, 0, 7);
    case 0xDB:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xC1, 0, 7);
    case 0xDC:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xC2, 0, 7);
    case 0xDD:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xC3, 0, 7);
    case 0xDE:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xC4, 0, 7);
    case 0xDF:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xC5, 0, 7);
    case 0xE0:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xC6, 0, 7);
    case 0xE1:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xC7, 0, 7);
    case 0xE2:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xC8, 0, 7);
    case 0xE3:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xC9, 0, 7);
    case 0xE4:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xCA, 0, 7);
    case 0xE5:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xCB, 0, 7);
    case 0xE8:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xCE, 0, 7);
    case 0xE6:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xCC, 0, 7);
    case 0xE7:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xCD, 0, 7);
    case 0xE9:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xCF, 0, 7);
    case 0xEA:
        return func_0014CD18(reinterpret_cast<int>(riderPlayer(state)), 0xD0, 0, 7);
    default:
        riderPlayer(state)->Unknown10 = 1.0f;
        return 0x1A6;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014BD68);
#ifdef SKIP_ASM
extern "C" int func_0014BD68(void* self, cUnknown149138* state, tUnknown1EAC20* states, int fallback)
{
    float amount = *reinterpret_cast<float*>(reinterpret_cast<char*>(state) + 0x8);
    if (amount == 0.0f) {
        states->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
        for (int i = 0; i < 10; i++) {
            cUnknown149138* other = states->func_001EAC38(i);
            if (other) {
                return other->Unknown1DC;
            }
        }
    }
    if (amount == 1.0f) {
        state->func_001479A0(10);
    }
    return fallback;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014BE28__FPvP14cUnknown149138P14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014BE28(void* self, cUnknown149138* state, tUnknown1EAC20* from)
{
    tUnknownRiderView* rider = reinterpret_cast<tUnknownRiderView*>(state->Unknown220);
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    if (*reinterpret_cast<int*>(reinterpret_cast<char*>(rider) + 0x344) == 2) {
        return func_0014CD18(rider->Voice, 0x37, 0, 5);
    }
    return func_0014CD18(rider->Voice, 0x34, 0, 5);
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
#ifdef SKIP_ASM
// A state list's replay record: its own 0x1C bytes, then the states.
struct tUnknownStateRecord {
    /* 0x00 */ int Size;
    /* 0x04 */ unsigned int Marker;
    /* 0x08 */ char Unknown08[0x18];
    /* 0x20 */ tUnknown1EAC20 States;
};

extern "C" void func_0014BF30(tUnknownStateRecord* self, cBxReplayFrame* frame)
{
    self->Marker = 0xDEADBEF6;
    self->Size = 0x1C;
    frame->write(reinterpret_cast<const char*>(self), 0x1C);
    func_001487C8(&self->States, frame);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014BF88);
#ifdef SKIP_ASM
extern "C" void func_0014BF88(tUnknownStateRecord* self, cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(self), 0x1C);
    ASSERT(self->Size == 0x1C);
    self->States.func_001EACF8();
    func_00148848(&self->States, frame);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014BFE0);
#ifdef SKIP_ASM
extern "C" cUnknown149138* func_0014BFE0(cUnknown151980* self)
{
    cUnknown146910* banks = &D_002795B8;
    cUnknown149138* state = static_cast<cUnknown149138*>(banks->PoolB.func_00146538());
    state->Unknown220 = reinterpret_cast<cUnknownRider*>(self->Unknown1C);
    return state;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014C020);
#ifdef SKIP_ASM
extern "C" void func_0014C020(cUnknown151980* self, float delta)
{
    cUnknown148998* list = &self->Unknown20;
    if (reinterpret_cast<tUnknown1EAC20*>(list)->func_001EAC78()) {
        cUnknown149138* end = self->Unknown20.end();
        for (cUnknown149138* state = list->Head; state != end; state = state->Next) {
            if (state->Unknown200) {
                tUnknownStateHandler* handler = reinterpret_cast<tUnknownStateHandler*>(state->Unknown238);
                if (handler) {
                    handler->update(state);
                }
            } else {
                func_00148120(state, delta);
            }
            reinterpret_cast<tUnknown1EAAF0*>(state)->func_001EAAF0();
        }
        func_0014CB38(self);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014C0F0);
#ifdef SKIP_ASM
// 84.29%: the constant 0x1A6 is hoisted out of the loop, which retail does not do
extern "C" void func_0014C0F0(cUnknown151980* self)
{
    cUnknown148998* list = &self->Unknown20;
    if (reinterpret_cast<tUnknown1EAC20*>(list)->func_001EAC78()) {
        cUnknown149138* found[10];
        int count = 0;
        cUnknown149138* end = self->Unknown20.end();
        for (cUnknown149138* state = list->Head; state != end; state = state->Next) {
            if (*reinterpret_cast<int*>(reinterpret_cast<char*>(state) + 0x24)) {
                found[count++] = state;
            }
        }
        for (int i = 0; i < count; i++) {
            cUnknown149138* state = found[i];
            if (state->Unknown210) {
                tUnknownStateEnd* handler = reinterpret_cast<tUnknownStateEnd*>(state->Unknown23C);
                if (handler) {
                    self->Unknown08 = handler->next(state, &self->Unknown20, self->Unknown08);
                } else {
                    self->Unknown08 = 0x1A6;
                }
            } else {
                reinterpret_cast<tUnknown1EAC20*>(&self->Unknown20)
                    ->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014C1D0);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014CB38);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014CD18__Fiiii);

INCLUDE_ASM("_Unknown/tu_001493F0", func_0014FDE8);

INCLUDE_ASM("_Unknown/tu_001493F0", func_001503F8);
#ifdef SKIP_ASM
// 97.22%: register choice only
extern "C" int func_001503F8(cUnknown151980* self)
{
    return D_00279920[D_002AC2C0[self->Unknown08].Unknown00]
                     [*reinterpret_cast<int*>(self->Unknown1C + 0x344)];
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00150440__FP14cUnknown151980i);
#ifdef SKIP_ASM
cUnknown149138* func_00150440(cUnknown151980* self, int id)
{
    return self->Unknown20.func_001489D8(id);
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00150460__FP14cUnknown151980);
#ifdef SKIP_ASM
void func_00150460(cUnknown151980* self)
{
    switch (*reinterpret_cast<int*>(self->Unknown1C + 0x16C)) {
    case 4:
        func_0014CD18(reinterpret_cast<int>(self), 0xAF, 0, 5);
        break;
    case 3:
        func_0014CD18(reinterpret_cast<int>(self), 0xAE, 0, 5);
        break;
    default:
        func_0014CD18(reinterpret_cast<int>(self), 0x52, 0, 5);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001504A8);
#ifdef SKIP_ASM
// 97.5%: register use differs
extern "C" void func_001504A8(cUnknown151980* player)
{
    int clips[9][5] = {
        { 0x47, 0x47, 0x47, 0xA1, 0xA0 },
        { 0x4F, 0xA2, 0xA2, 0xA8, 0xAC },
        { 0x4B, 0x4B, 0x4B, 0xA8, 0xAC },
        { 0x49, 0xA4, 0xA4, 0xA6, 0xAB },
        { 0x4A, 0x4A, 0x4A, 0xA9, 0xAD },
        { 0x4D, 0x4D, 0x4D, 0xA8, 0xAC },
        { 0x48, 0xA5, 0xA5, 0xA7, 0xAA },
        { 0x4C, 0x4C, 0x4C, 0xA9, 0xAD },
        { 0x4E, 0xA3, 0xA3, 0xA9, 0xAD },
    };
    char* rider = player->Unknown1C;
    int surface = *reinterpret_cast<int*>(rider + 0x16C);
    float along = *reinterpret_cast<float*>(rider + 0x1BC);
    float across = *reinterpret_cast<float*>(rider + 0x1B0);
    float angle;
    if (*reinterpret_cast<int*>(rider + 0x144) != 0) {
        angle = EA::Math::fATan2(-along, -across);
    } else {
        angle = EA::Math::fATan2(along, across);
    }
    if (along == 0.0f && across == 0.0f) {
        func_0014CD18(reinterpret_cast<int>(player), clips[0][surface], 0, 5);
    } else if (__builtin_fabsf(angle) > 2.74889350f) {
        func_0014CD18(reinterpret_cast<int>(player), clips[1][surface], 0, 5);
    } else if (angle > 1.96349537f) {
        func_0014CD18(reinterpret_cast<int>(player), clips[2][surface], 0, 5);
    } else if (angle > 1.17809725f) {
        func_0014CD18(reinterpret_cast<int>(player), clips[3][surface], 0, 5);
    } else if (angle > 0.392699093f) {
        func_0014CD18(reinterpret_cast<int>(player), clips[4][surface], 0, 5);
    } else if (angle < -1.96349537f) {
        func_0014CD18(reinterpret_cast<int>(player), clips[5][surface], 0, 5);
    } else if (angle < -1.17809725f) {
        func_0014CD18(reinterpret_cast<int>(player), clips[6][surface], 0, 5);
    } else if (angle < -0.392699093f) {
        func_0014CD18(reinterpret_cast<int>(player), clips[7][surface], 0, 5);
    } else {
        func_0014CD18(reinterpret_cast<int>(player), clips[8][surface], 0, 5);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00150848);
#ifdef SKIP_ASM
extern "C" void func_00150848(cUnknown151980* player)
{
    switch (player->Unknown08) {
    case 0x49:
        func_0014CD18(reinterpret_cast<int>(player), 0x56, 0, 5);
        break;
    case 0x48:
        func_0014CD18(reinterpret_cast<int>(player), 0x55, 0, 5);
        break;
    case 0x4A:
        func_0014CD18(reinterpret_cast<int>(player), 0x57, 0, 5);
        break;
    case 0x4B:
        func_0014CD18(reinterpret_cast<int>(player), 0x58, 0, 5);
        break;
    case 0x4C:
        func_0014CD18(reinterpret_cast<int>(player), 0x59, 0, 5);
        break;
    case 0x4D:
        func_0014CD18(reinterpret_cast<int>(player), 0x5A, 0, 5);
        break;
    case 0x4E:
        func_0014CD18(reinterpret_cast<int>(player), 0x5B, 0, 5);
        break;
    case 0x4F:
        func_0014CD18(reinterpret_cast<int>(player), 0x5C, 0, 5);
        break;
    case 0xA8:
        func_0014CD18(reinterpret_cast<int>(player), 0xB0, 0, 5);
        break;
    case 0xA9:
        func_0014CD18(reinterpret_cast<int>(player), 0xB1, 0, 5);
        break;
    case 0xA6:
        func_0014CD18(reinterpret_cast<int>(player), 0xB2, 0, 5);
        break;
    case 0xA7:
        func_0014CD18(reinterpret_cast<int>(player), 0xB3, 0, 5);
        break;
    case 0xAC:
        func_0014CD18(reinterpret_cast<int>(player), 0xB4, 0, 5);
        break;
    case 0xAD:
        func_0014CD18(reinterpret_cast<int>(player), 0xB5, 0, 5);
        break;
    case 0xAA:
        func_0014CD18(reinterpret_cast<int>(player), 0xB6, 0, 5);
        break;
    case 0xAB:
        func_0014CD18(reinterpret_cast<int>(player), 0xB7, 0, 5);
        break;
    case 0xA2:
        func_0014CD18(reinterpret_cast<int>(player), 0x5C, 0, 5);
        break;
    case 0xA3:
        func_0014CD18(reinterpret_cast<int>(player), 0x5B, 0, 5);
        break;
    case 0xA4:
        func_0014CD18(reinterpret_cast<int>(player), 0x56, 0, 5);
        break;
    case 0xA5:
        func_0014CD18(reinterpret_cast<int>(player), 0x55, 0, 5);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00150A10);
#ifdef SKIP_ASM
extern "C" void func_00150A10(cUnknown151980* player)
{
    int id = player->Unknown08;
    if (id == 0x56) {
        func_0014CD18(reinterpret_cast<int>(player), 0x66, 0, 5);
    } else if (id == 0x55) {
        func_0014CD18(reinterpret_cast<int>(player), 0x65, 0, 5);
    } else if (id == 0x57) {
        func_0014CD18(reinterpret_cast<int>(player), 0x67, 0, 5);
    } else if (id == 0x58) {
        func_0014CD18(reinterpret_cast<int>(player), 0x68, 0, 5);
    } else if (id == 0x59) {
        func_0014CD18(reinterpret_cast<int>(player), 0x69, 0, 5);
    } else if (id == 0x5A) {
        func_0014CD18(reinterpret_cast<int>(player), 0x6A, 0, 5);
    } else if (id == 0x5B) {
        func_0014CD18(reinterpret_cast<int>(player), 0x6B, 0, 5);
    } else if (id == 0x5C) {
        func_0014CD18(reinterpret_cast<int>(player), 0x6C, 0, 5);
    } else if (id == 0xB0) {
        func_0014CD18(reinterpret_cast<int>(player), 0x6C, 0, 5);
    } else if (id == 0xB1) {
        func_0014CD18(reinterpret_cast<int>(player), 0x6B, 0, 5);
    } else if (id == 0xB2) {
        func_0014CD18(reinterpret_cast<int>(player), 0x66, 0, 5);
    } else if (id == 0xB3) {
        func_0014CD18(reinterpret_cast<int>(player), 0x65, 0, 5);
    } else if (id == 0xB4) {
        func_0014CD18(reinterpret_cast<int>(player), 0x6C, 0, 5);
    } else if (id == 0xB5) {
        func_0014CD18(reinterpret_cast<int>(player), 0x6B, 0, 5);
    } else if (id == 0xB6) {
        func_0014CD18(reinterpret_cast<int>(player), 0x66, 0, 5);
    } else if (id == 0xB7) {
        func_0014CD18(reinterpret_cast<int>(player), 0x65, 0, 5);
    } else if (id == 0x5E) {
        func_0014CD18(reinterpret_cast<int>(player), 0x66, 0, 5);
    } else if (id == 0x5D) {
        func_0014CD18(reinterpret_cast<int>(player), 0x65, 0, 5);
    } else if (id == 0x5F) {
        func_0014CD18(reinterpret_cast<int>(player), 0x67, 0, 5);
    } else if (id == 0x60) {
        func_0014CD18(reinterpret_cast<int>(player), 0x68, 0, 5);
    } else if (id == 0x61) {
        func_0014CD18(reinterpret_cast<int>(player), 0x69, 0, 5);
    } else if (id == 0x62) {
        func_0014CD18(reinterpret_cast<int>(player), 0x6A, 0, 5);
    } else if (id == 0x63) {
        func_0014CD18(reinterpret_cast<int>(player), 0x6B, 0, 5);
    } else if (id == 0x64) {
        func_0014CD18(reinterpret_cast<int>(player), 0x6C, 0, 5);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00150C60);
#ifdef SKIP_ASM
extern "C" void func_00150C60(cUnknown151980* player)
{
    int id = player->Unknown08;
    player->Unknown10 = player->Unknown20.func_00148998(id)->Unknown10;
    switch (id) {
    case 0xB8:
        func_0014CD18(reinterpret_cast<int>(player), 0xD2, 0, 5);
        break;
    case 0xB9:
        func_0014CD18(reinterpret_cast<int>(player), 0xD3, 0, 5);
        break;
    case 0xBA:
        func_0014CD18(reinterpret_cast<int>(player), 0xD4, 0, 5);
        break;
    case 0xBB:
        func_0014CD18(reinterpret_cast<int>(player), 0xD5, 0, 5);
        break;
    case 0xD1:
        func_0014CD18(reinterpret_cast<int>(player), 0xEB, 0, 5);
        break;
    case 0xBC:
        func_0014CD18(reinterpret_cast<int>(player), 0xD6, 0, 5);
        break;
    case 0xBD:
        func_0014CD18(reinterpret_cast<int>(player), 0xD7, 0, 5);
        break;
    case 0xBE:
        func_0014CD18(reinterpret_cast<int>(player), 0xD8, 0, 5);
        break;
    case 0xBF:
        func_0014CD18(reinterpret_cast<int>(player), 0xD9, 0, 5);
        break;
    case 0xC0:
        func_0014CD18(reinterpret_cast<int>(player), 0xDA, 0, 5);
        break;
    case 0xC1:
        func_0014CD18(reinterpret_cast<int>(player), 0xDB, 0, 5);
        break;
    case 0xC2:
        func_0014CD18(reinterpret_cast<int>(player), 0xDC, 0, 5);
        break;
    case 0xC3:
        func_0014CD18(reinterpret_cast<int>(player), 0xDD, 0, 5);
        break;
    case 0xC4:
        func_0014CD18(reinterpret_cast<int>(player), 0xDE, 0, 5);
        break;
    case 0xC5:
        func_0014CD18(reinterpret_cast<int>(player), 0xDF, 0, 5);
        break;
    case 0xC6:
        func_0014CD18(reinterpret_cast<int>(player), 0xE0, 0, 5);
        break;
    case 0xC7:
        func_0014CD18(reinterpret_cast<int>(player), 0xE1, 0, 5);
        break;
    case 0xC8:
        func_0014CD18(reinterpret_cast<int>(player), 0xE2, 0, 5);
        break;
    case 0xC9:
        func_0014CD18(reinterpret_cast<int>(player), 0xE3, 0, 5);
        break;
    case 0xCA:
        func_0014CD18(reinterpret_cast<int>(player), 0xE4, 0, 5);
        break;
    case 0xCB:
        func_0014CD18(reinterpret_cast<int>(player), 0xE5, 0, 5);
        break;
    case 0xCE:
        func_0014CD18(reinterpret_cast<int>(player), 0xE8, 0, 5);
        break;
    case 0xCC:
        func_0014CD18(reinterpret_cast<int>(player), 0xE6, 0, 5);
        break;
    case 0xCD:
        func_0014CD18(reinterpret_cast<int>(player), 0xE7, 0, 5);
        break;
    case 0xCF:
        func_0014CD18(reinterpret_cast<int>(player), 0xE9, 0, 5);
        break;
    case 0xD0:
        func_0014CD18(reinterpret_cast<int>(player), 0xEA, 0, 5);
        break;
    }
    player->Unknown10 = 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00150E28__14cUnknown151980);
#ifdef SKIP_ASM
// 91.25%: the last two zero stores are in the other order
void cUnknown151980::func_00150E28()
{
    reinterpret_cast<tUnknown1EAC20*>(&Unknown20)->func_001EACF8();
    Unknown08 = 0x1A6;
    Unknown10 = 1.0f;
    Unknown14 = -1;
    Unknown0C = 0;
    Unknown18 = 0;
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
    return Unknown20.func_00148998(Unknown08)->words()[1] >> 1 & 1;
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
#ifdef SKIP_ASM
// 92.66%: only the first case's branch is laid out the other way round
extern "C" int func_00150F70(cUnknown151980* self, int kind)
{
    switch (kind) {
    case 1: {
        cUnknown149138* state = self->Unknown20.func_00148998(self->Unknown08);
        return state ? (state->words()[1] >> 3) & 1 : 1;
    }
    case 2: {
        cUnknown149138* state = self->Unknown20.func_00148998(self->Unknown08);
        return state ? (state->words()[1] >> 4) & 1 : 1;
    }
    case 3: {
        cUnknown149138* state = self->Unknown20.func_00148998(self->Unknown08);
        return state ? (state->words()[1] >> 5) & 1 : 1;
    }
    case 4: {
        cUnknown149138* state = self->Unknown20.func_00148998(self->Unknown08);
        return state ? (state->words()[1] >> 6) & 1 : 1;
    }
    case 7: {
        cUnknown149138* state = self->Unknown20.func_00148998(self->Unknown08);
        return state ? (state->words()[1] >> 1) & 1 : 1;
    }
    case 5:
    case 6:
        return 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151070);
#ifdef SKIP_ASM
// 92.66%: as func_00150F70
extern "C" int func_00151070(cUnknown151980* self, int kind)
{
    switch (kind) {
    case 1: {
        cUnknown149138* state = self->Unknown20.func_00148998(self->Unknown08);
        return state ? (state->words()[0] >> 3) & 1 : 1;
    }
    case 2: {
        cUnknown149138* state = self->Unknown20.func_00148998(self->Unknown08);
        return state ? (state->words()[0] >> 4) & 1 : 1;
    }
    case 3: {
        cUnknown149138* state = self->Unknown20.func_00148998(self->Unknown08);
        return state ? (state->words()[0] >> 5) & 1 : 1;
    }
    case 4: {
        cUnknown149138* state = self->Unknown20.func_00148998(self->Unknown08);
        return state ? (state->words()[0] >> 6) & 1 : 1;
    }
    case 7: {
        cUnknown149138* state = self->Unknown20.func_00148998(self->Unknown08);
        return state ? (state->words()[0] >> 1) & 1 : 1;
    }
    case 5:
    case 6:
        return 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151170);

INCLUDE_ASM("_Unknown/tu_001493F0", func_001512D8__14cUnknown151928P16tUnknownPointers);
#ifdef SKIP_ASM
void cUnknown151928::func_001512D8(tUnknownPointers* to)
{
    to->Unknown238 = &Unknown3E0;
    to->Unknown23C = &Unknown3E4;
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001512F0__FPv);
#ifdef SKIP_ASM
// Its callers pass only the player (an animation player, cAIUnknown46C0).
int func_001512F0(void* object)
{
    cAIUnknown46C0* player = static_cast<cAIUnknown46C0*>(object);
    cUnknown149138* state = func_0014BFE0(player);
    state->Unknown1DC = 0;
    player->func_00(state);
    int def[3];
    MEM_copy(def, D_002AEC68, sizeof(def));
    def[0] = D_0027A528[player->Unknown3D8].Unknown00[8];
    return func_00149E40(reinterpret_cast<int>(&player->Unknown3DC), reinterpret_cast<int>(state),
                         reinterpret_cast<int>(&player->Unknown20), 0, 0, 0, reinterpret_cast<int>(def));
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151390);
#ifdef SKIP_ASM
extern "C" int func_00151390(cAIUnknown46C0* self)
{
    cUnknown149138* state = func_0014BFE0(self);
    state->Unknown1DC = 1;
    self->func_00(state);
    int def[3];
    MEM_copy(def, D_002AEC68, sizeof(def));
    def[0] = D_0027A528[self->Unknown3D8].Unknown00[0];
    return func_00149E40(reinterpret_cast<int>(&self->Unknown3DC), reinterpret_cast<int>(state),
                         reinterpret_cast<int>(&self->Unknown20), 1, 0, 0, reinterpret_cast<int>(def));
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151438);
#ifdef SKIP_ASM
extern "C" int func_00151438(cAIUnknown46C0* self)
{
    cUnknown149138* state = func_0014BFE0(self);
    state->Unknown1DC = 4;
    self->func_00(state);
    int def[3];
    MEM_copy(def, D_002AEC68, sizeof(def));
    def[0] = D_0027A528[self->Unknown3D8].Unknown00[2];
    return func_00149E40(reinterpret_cast<int>(&self->Unknown3DC), reinterpret_cast<int>(state),
                         reinterpret_cast<int>(&self->Unknown20), 4, 0, 0, reinterpret_cast<int>(def));
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001514E0__FPv);
#ifdef SKIP_ASM
// Its callers pass only the player (an animation player, cAIUnknown46C0).
int func_001514E0(void* object)
{
    cAIUnknown46C0* player = static_cast<cAIUnknown46C0*>(object);
    cUnknown149138* state = func_0014BFE0(player);
    state->Unknown1DC = 1;
    player->func_00(state);
    int def[3];
    MEM_copy(def, D_002AEC68, sizeof(def));
    def[0] = D_0027A528[player->Unknown3D8].Unknown00[1];
    return func_00149E40(reinterpret_cast<int>(&player->Unknown3DC), reinterpret_cast<int>(state),
                         reinterpret_cast<int>(&player->Unknown20), 1, 0, 0, reinterpret_cast<int>(def));
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151588);
#ifdef SKIP_ASM
extern "C" int func_00151588(cAIUnknown46C0* self)
{
    cUnknown149138* state = func_0014BFE0(self);
    state->Unknown1DC = 4;
    self->func_00(state);
    int def[3];
    MEM_copy(def, D_002AEC68, sizeof(def));
    def[0] = D_0027A528[self->Unknown3D8].Unknown00[3];
    return func_00149E40(reinterpret_cast<int>(&self->Unknown3DC), reinterpret_cast<int>(state),
                         reinterpret_cast<int>(&self->Unknown20), 4, 0, 0, reinterpret_cast<int>(def));
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151630);
#ifdef SKIP_ASM
extern "C" int func_00151630(cAIUnknown46C0* self)
{
    cUnknown149138* state = func_0014BFE0(self);
    state->Unknown1DC = 6;
    self->func_00(state);
    int def[3];
    MEM_copy(def, D_002AEC68, sizeof(def));
    def[0] = D_0027A528[self->Unknown3D8].Unknown00[4];
    return func_00149E40(reinterpret_cast<int>(&self->Unknown3DC), reinterpret_cast<int>(state),
                         reinterpret_cast<int>(&self->Unknown20), 6, 0, 0, reinterpret_cast<int>(def));
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_001516D8);
#ifdef SKIP_ASM
extern "C" int func_001516D8(cAIUnknown46C0* self)
{
    cUnknown149138* state = func_0014BFE0(self);
    state->Unknown1DC = 7;
    self->func_00(state);
    int def[3];
    MEM_copy(def, D_002AEC68, sizeof(def));
    def[0] = D_0027A528[self->Unknown3D8].Unknown00[5];
    return func_00149E40(reinterpret_cast<int>(&self->Unknown3DC), reinterpret_cast<int>(state),
                         reinterpret_cast<int>(&self->Unknown20), 7, 0, 0, reinterpret_cast<int>(def));
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151780);
#ifdef SKIP_ASM
extern "C" int func_00151780(cAIUnknown46C0* self)
{
    cUnknown149138* state = func_0014BFE0(self);
    state->Unknown1DC = 3;
    self->func_00(state);
    int def[3];
    MEM_copy(def, D_002AEC68, sizeof(def));
    def[0] = D_0027A528[self->Unknown3D8].Unknown00[7];
    return func_00149E40(reinterpret_cast<int>(&self->Unknown3DC), reinterpret_cast<int>(state),
                         reinterpret_cast<int>(&self->Unknown20), 3, 0, 0, reinterpret_cast<int>(def));
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", func_00151828);
#ifdef SKIP_ASM
extern "C" int func_00151828(cAIUnknown46C0* self)
{
    cUnknown149138* state = func_0014BFE0(self);
    state->Unknown1DC = 8;
    self->func_00(state);
    int def[3];
    MEM_copy(def, D_002AEC68, sizeof(def));
    def[0] = D_0027A528[self->Unknown3D8].Unknown00[6];
    return func_00149E40(reinterpret_cast<int>(&self->Unknown3DC), reinterpret_cast<int>(state),
                         reinterpret_cast<int>(&self->Unknown20), 8, 0, 0, reinterpret_cast<int>(def));
}
#endif

INCLUDE_ASM("_Unknown/tu_001493F0", _GLOBAL_$I$func_001493F0__Fiiiiiii);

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
    return state->words()[0] >> 14 & 1;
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
    return state->words()[1] >> 14 & 1;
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
    return state->words()[0] >> 13 & 1;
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
    return state->words()[1] >> 13 & 1;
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
    return state->words()[0] >> 12 & 1;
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
    return state->words()[1] >> 12 & 1;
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
    return state->words()[0] >> 11 & 1;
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
    return state->words()[1] >> 11 & 1;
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
    return state->words()[0] >> 10 & 1;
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
    return state->words()[1] >> 10 & 1;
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
    return state->words()[0] >> 9 & 1;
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
    return state->words()[1] >> 9 & 1;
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
    return state->words()[0] >> 8 & 1;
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
    return state->words()[1] >> 8 & 1;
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
    return (state->words()[0] & 0x80) != 0;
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
    return (state->words()[1] & 0x80) != 0;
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
    return state->words()[0] >> 6 & 1;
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
    return state->words()[1] >> 6 & 1;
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
    return state->words()[0] >> 5 & 1;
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
    return state->words()[1] >> 5 & 1;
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
    return state->words()[0] >> 4 & 1;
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
    return state->words()[1] >> 4 & 1;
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
    return state->words()[0] >> 3 & 1;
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
    return state->words()[1] >> 3 & 1;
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
    return state->words()[0] >> 2 & 1;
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
    return state->words()[1] >> 2 & 1;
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
    return state->words()[0] >> 1 & 1;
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
    return state->words()[1] >> 1 & 1;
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
    return state->words()[0] & 1;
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
    return state->words()[1] & 1;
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
// 91.15%: as func_00150E28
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
