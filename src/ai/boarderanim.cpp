// Descriptive file name (the real one isn't known): what drives the riders' animations.
#include "common.h"
#ifdef SKIP_ASM
#include "animation/animbank.h"
#include "ai/ridersequenceinfo.h"
#include "bx/bxobjnode.h"
#include "math/vector.h"
#include "bxassert.h"
#include "math/eamath.h"
#include "math/matrix3.h"
#include "sound/bxaudio.h"

extern cBXAudio* gpBXAudio; // the sound system object
#include "ui/overlaycolours.h"

class cUnknown1EAC20Base;

// What a state's two handlers are (descriptive names).
class tUnknownStateHandler {
public:
    virtual void update(cBoarderSequence* state);
};
class tUnknownStateEnd {
public:
    virtual int next(cBoarderSequence* state, cSkelSequenceList* list, int clip);
};

class tUnknown1EAC20 {
public:
    bool getCount();
    cBoarderSequence* getNode(int index);
    void func_001EACB0(tUnknown1EAC20* other);
    void removeAll();
    void initList();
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
    static tUnknownRiderFloats* get(cBoarderSequence* state)
    {
        return reinterpret_cast<tUnknownRiderFloats*>(state->Rider);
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
class cAnimPlayer {
public:
    int isCurrentAnimEvent14JustSet();
    int isCurrentAnimEvent14Set();
    int isCurrentAnimEvent13JustSet();
    int isCurrentAnimEvent13Set();
    int isCurrentAnimEvent12JustSet();
    int isCurrentAnimEvent12Set();
    int isCurrentAnimEvent11JustSet();
    int isCurrentAnimEvent11Set();
    int isCurrentAnimEvent10JustSet();
    int isCurrentAnimEvent10Set();
    int isCurrentAnimEvent9JustSet();
    int isCurrentAnimEvent9Set();
    int isCurrentAnimEvent8JustSet();
    int isCurrentAnimEvent8Set();
    int isCurrentAnimEvent7JustSet();
    int isCurrentAnimEvent7Set();
    int isCurrentAnimEvent6JustSet();
    int isCurrentAnimEvent6Set();
    int isCurrentAnimEvent5JustSet();
    int isCurrentAnimEvent5Set();
    int isCurrentAnimEvent4JustSet();
    int isCurrentAnimEvent4Set();
    int isCurrentAnimEvent3JustSet();
    int isCurrentAnimEvent3Set();
    int isCurrentAnimEvent2JustSet();
    int isCurrentAnimEvent2Set();
    int isCurrentAnimEvent1JustSet();
    int isCurrentAnimEvent1Set();
    int isCurrentAnimEvent0JustSet();
    int isCurrentAnimEvent0Set();
    bool isCurrentAnimCategory19();
    bool isCurrentAnimCategory18();
    bool isCurrentAnimCategory17();
    bool isCurrentAnimCategory16();
    bool isCurrentAnimCategory15();
    bool isCurrentAnimCategory14();
    bool isCurrentAnimCategory13();
    bool isCurrentAnimCategory12();
    bool isCurrentAnimCategory11();
    bool isCurrentAnimCategory10();
    bool isCurrentAnimCategory9();
    bool isCurrentAnimCategory8();
    bool isCurrentAnimCategory7();
    bool isCurrentAnimCategory6();
    bool isCurrentAnimCategory5();
    bool isCurrentAnimCategory4();
    bool isCurrentAnimCategory3();
    bool isCurrentAnimCategory2();
    bool isCurrentAnimCategory1();
    bool isCurrentAnimCategory0();
    float getClipProgress();
    void reset();
    void func_00152330();
    int isAtClipStart();
    int func_00150EE0();
    int isClipFinished();

    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08; // the clip's id, and an index into gRiderSequenceInfo
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ unsigned int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ char* Unknown1C;
    /* 0x20 */ cSkelSequenceList Unknown20;
};

int playBoarderClip(int player, int clip, int arg, int priority);
float getClipStateProgress(cBoarderSequence* state);
int initClipState(int a, int b, int c, int d, int e, int f, int g);
int startClipState(int a, int b, int c, int d, int g, int one);
// The animation player again, as the class that starts a clip (SSX Tricky's cBoarderAnim; src/ai/ai.h still
// has Tricky's layout of it, which this file does not include): the first virtual prepares a new state.
class cUnknownAnimStarter : public cAnimPlayer {
public:
    /* ..... */ char UnknownPad[0x3D4 - sizeof(cAnimPlayer)];
    virtual void func_00(cBoarderSequence* state);
    virtual void unknownSlot2();
    virtual int handlerA();
    virtual int handlerB();
};
class cBoarderAnim : public cUnknownAnimStarter {
public:
    int func_001514E0(int id, int arg, int frames);
    int func_001512F0(int layer);

    /* 0x3D8 */ int Unknown3D8; // which row of kCharacterStateAnims
    /* 0x3DC */ int Unknown3DC;
};

// Per character: the animation of each of the states.
struct tUnknownStartRow {
    /* 0x00 */ int Unknown00[9];
};
extern tUnknownStartRow kCharacterStateAnims[];
extern int D_002AEC68[3]; // what a clip's description starts as

// The part of a played clip that its virtual (vtable at 0x1D0) frees it through.
class cUnknownStateNode {
public:
    /* 0x000 */ char Unknown000[0x1D0];
    virtual void unknownSlot1();
};
extern "C" void crossFadeClipState(cSkelSequenceList* list, cBoarderSequence* state, int frames);
extern "C" int getMinFramesLeft(cSkelSequenceList* list);
extern "C" int getClipStateFramesLeft(cBoarderSequence* state);
extern "C" void fadeInClipState(cBoarderSequence* state, int frames);
extern const int D_002AD6C0[];
extern const int D_002AD6D0[][3];
extern const int D_002AD6E8[][2];
extern const int D_002AD700[];
// The animation player of the clip's rider.
static inline cAnimPlayer* riderPlayer(cBoarderSequence* state)
{
    return *reinterpret_cast<cAnimPlayer**>(reinterpret_cast<char*>(state->Rider) + 0x6CF4);
}
extern int D_002AD718[][4];
extern const int D_002AD748[][6];
extern const int D_002AD858[6][5];
extern const int D_002AD790[10][5];
float fCos(float angle); // the cosine

// Puts a layer's clip the given part of the way through.
static inline void setClipPosition(cBoarderSequence* state, int layer, float part)
{
    float frame = part * static_cast<float>(static_cast<int>(state->Anims[layer]->Unknown08->Count) - 1);
    if (frame < 0.0f) {
        state->Frames[layer] = 0.0f;
    } else {
        state->Frames[layer] = frame;
    }
}

extern "C" void MEM_copy(void* dest, const void* src, unsigned int size);
extern "C" cBoarderSequence* newBoarderClipState(cAnimPlayer* self);
extern "C" void setStateClip(cBoarderSequence* state, int layer, int clip);
extern "C" void advanceClipState(cBoarderSequence* state, float weight);
extern "C" void writeClipStates(void* states, cBxReplayFrame* frame);
extern "C" void readClipStates(void* states, cBxReplayFrame* frame);
int func_00149E40(int a, int b, int c, int d, int e, int f, int g);
unsigned int _AIrand(); // a random number
extern "C" void updateBoarderPose(cAnimPlayer* self);

// One joint's three angles, as a clip's frames hold them (descriptive names).
struct tJointAngles {
    short X;
    short Y;
    short Z;
};
extern tJointAngles gBlendJointAngles[];

// The members of a clip state (cBoarderSequence) that the pose blend reads and writes (descriptive names).
struct tPoseState {
    /* 0x000 */ char Unknown000[0x14];
    /* 0x014 */ float Heading;
    /* 0x018 */ char Unknown018[0x4];
    /* 0x01C */ char JointCount;
    /* 0x020 */ char Unknown020[0xC];
    /* 0x02C */ int HasExtras;
    /* 0x030 */ cBoarderSequence* Unknown30;
    /* 0x034 */ cBoarderSequence* Next;
    /* 0x038 */ tJointAngles Joints[22];
    /* 0x0BC */ t3Vector Extras[22];
    /* 0x1C4 */ t3Vector Position;
    /* 0x1D0 */ char Unknown1D0[0x18];
    /* 0x1E8 */ float Times[3];
    /* 0x1F4 */ float Weights[3];
    /* 0x200 */ char Unknown200[0xC];
    /* 0x20C */ int Mirrored;
};

// A clip as the pose blend reads it: its layers' frames follow the header pointer.
class tUnknownClipEntries : public cUnknownClip {
public:
    /* 0x0C */ cUnknown147658* Entries[1];
};

// The rider's model object (_Unknown/tu_001EC068): its two methods that bracket the posing.
class tUnknown1EE3E8 {
public:
    void func_001EE548();
    void func_001EE588();
};
extern "C" void addAnimToPose(void* joint, cBoarderSequence* state);

// What updateBoarderPose hands the pose blend: a state and its layers' clips.
struct tPoseBlend {
    /* 0x00 */ tPoseState* State;
    /* 0x04 */ cBoarderSequence* Unknown04;
    /* 0x08 */ cBoarderSequence* Unknown08;
    /* 0x0C */ int Count;
    /* 0x10 */ cUnknown147658* Entries[3];
};

extern "C" void sampleClipFrame(cUnknown147658* state, float time, char** frameOut, char** rootOut, char** extraOut);

static inline t3Vector blendVectors(const t3Vector& a, float aWeight, const t3Vector& b, float bWeight)
{
    return a * aWeight + b * bWeight;
}

// The rotation part of a matrix.
static inline t3Matrix rotationOf(const t4Matrix& m)
{
    return t3Matrix(m.Rows[0].Vector.X, m.Rows[1].Vector.X, m.Rows[2].Vector.X, m.Rows[0].Vector.Y,
                    m.Rows[1].Vector.Y, m.Rows[2].Vector.Y, m.Rows[0].Vector.Z, m.Rows[1].Vector.Z,
                    m.Rows[2].Vector.Z);
}

#endif

INCLUDE_ASM("ai/boarderanim", initClipState__Fiiiiiii);
#ifdef SKIP_ASM
// 88.3%: differing rows checked against the assembly; register use differs.
int initClipState(int a, int b, int c, int d, int e, int f, int g)
{
    cBoarderSequence* state = reinterpret_cast<cBoarderSequence*>(b);
    const tRiderSequenceInfo* desc = reinterpret_cast<const tRiderSequenceInfo*>(g);
    state->Expired = 1;
    state->Id = d;
    state->Unknown28 = 1;
    state->Unknown1E0 = desc->AnimCategory;
    setStateClip(state, 0, desc->Anim);
    state->Count = 1;
    state->Unknown21C = 0;
    if (desc->Flags & 1) {
        state->Unknown200 = 1;
    }
    if (desc->Flags & 8) {
        state->Unknown20 = 1;
    }
    cAnimPlayer* player = *reinterpret_cast<cAnimPlayer**>(
        reinterpret_cast<char*>(state->Rider) + 0x6CF4);
    state->Unknown20C = player->Unknown0C;
    state->Unknown14 = *reinterpret_cast<float*>(&player->Unknown18);
    state->Unknown18 = player->Unknown14;
    int frame = 0;
    switch (f) {
    case 1:
        frame = state->Anims[0]->Unknown08->Unknown10[3];
        break;
    case 2:
        frame = state->Anims[0]->Unknown08->Unknown10[4];
        break;
    case 3:
        frame = state->Anims[0]->Unknown08->Unknown10[5];
        break;
    case 4:
        frame = state->Anims[0]->Unknown08->Unknown10[6];
        break;
    case 5:
        break;
    case 6:
        frame = static_cast<int>(state->Anims[0]->Unknown08->Count) - 1;
        break;
    case 7:
        frame = state->Anims[0]->Unknown08->Unknown10[1];
        break;
    }
    float start = static_cast<float>(frame + e);
    if (start < 0.0f) {
        state->Frames[0] = 0.0f;
    } else {
        state->Frames[0] = start;
    }
    state->Unknown10 = player->Unknown10;
    switch (desc->Flags >> 4 & 7) {
    case 1:
        state->HoldFrame = state->Anims[0]->Unknown08->Unknown10[3];
        break;
    case 2:
        state->HoldFrame = state->Anims[0]->Unknown08->Unknown10[4];
        break;
    case 3:
        state->HoldFrame = state->Anims[0]->Unknown08->Unknown10[5];
        break;
    case 4:
        state->HoldFrame = state->Anims[0]->Unknown08->Unknown10[6];
        break;
    case 5:
        state->HoldFrame = 0;
        break;
    case 6:
        state->HoldFrame = static_cast<int>(state->Anims[0]->Unknown08->Count) - 1;
        break;
    case 7:
        state->HoldFrame = state->Anims[0]->Unknown08->Unknown10[1];
        break;
    }
    return d;
}
#endif

INCLUDE_ASM("ai/boarderanim", startClipState__Fiiiiii);
#ifdef SKIP_ASM
// 99.6%: differing rows checked against the assembly; the description pointer and the frame count are in each
// other's registers.
int startClipState(int a, int b, int c, int d, int g, int one)
{
    cBoarderSequence* state = reinterpret_cast<cBoarderSequence*>(b);
    cSkelSequenceList* list = reinterpret_cast<cSkelSequenceList*>(c);
    const tRiderSequenceInfo* desc = reinterpret_cast<const tRiderSequenceInfo*>(g);
    int frames = 0;
    if (desc->AnimCategory == 6) {
        crossFadeClipState(list, state, 0);
        int left = getClipStateFramesLeft(state);
        state->Unknown08 = 0.0f;
        fadeInClipState(state, left);
        return d;
    }
    switch (desc->Flags >> 7 & 3) {
    case 0:
        reinterpret_cast<tUnknown1EAC20*>(list)->removeAll();
        break;
    case 2:
        list->clearAllExpired();
        frames = getClipStateFramesLeft(state);
        state->Unknown08 = 0.0f;
        break;
    case 1:
        if (getMinFramesLeft(list) < 0) {
            reinterpret_cast<cUnknownStateNode*>(state)->unknownSlot1();
            return 0x1A6;
        }
        list->clearAllExpired();
        frames = getClipStateFramesLeft(state);
        if (frames < 0) {
            reinterpret_cast<tUnknown1EAC20*>(list)->removeAll();
            crossFadeClipState(list, state, 0);
            return d;
        }
        state->Unknown08 = 0.0f;
        break;
    }
    if (one) {
        cBoarderSequence* previous = list->findState(state->Id);
        if (previous && desc->AnimCategory != 0xF) {
            list->fadeOutAll(3);
            fadeInClipState(previous, 3);
            reinterpret_cast<cUnknownStateNode*>(state)->unknownSlot1();
        } else {
            crossFadeClipState(list, state, frames);
        }
    }
    return d;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_001497F8__Fiiiiiii);
#ifdef SKIP_ASM
int func_001497F8(int a, int b, int c, int d, int e, int f, int g)
{
    initClipState(a, b, c, d, e, f, g);
    return startClipState(a, b, c, d, g, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00149868__Fiiiiiii);
#ifdef SKIP_ASM
int func_00149868(int a, int b, int c, int d, int e, int f, int g)
{
    initClipState(a, b, c, d, e, f, g);
    return startClipState(a, b, c, d, g, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_001498D8);
#ifdef SKIP_ASM
extern "C" int func_001498D8(int a, cBoarderSequence* state, cSkelSequenceList* list, int d, int e, int f, int g)
{
    float frame = 0.0f;
    cBoarderSequence* current = list->findState(0);
    if (current) {
        frame = current->Frames[0];
        reinterpret_cast<tUnknown1EAC20*>(list)->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(current));
    }
    initClipState(a, reinterpret_cast<int>(state), reinterpret_cast<int>(list), d, e, f, g);
    setStateClip(state, 0, 0x3A);
    state->Count = 1;
    if (frame < 0.0f) {
        state->Frames[0] = 0.0f;
    } else {
        state->Frames[0] = frame;
    }
    return startClipState(a, reinterpret_cast<int>(state), reinterpret_cast<int>(list), d, g, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_001499E0);
#ifdef SKIP_ASM
// 90.9%: differing rows checked against the assembly; the choice is stored a little earlier, before the table's
// address is complete.
extern "C" int func_001499E0(int a, cBoarderSequence* state, int c, int d, int e, int f, int g)
{
    initClipState(a, reinterpret_cast<int>(state), c, d, e, f, g);
    int choice = _AIrand() % 3;
    state->Unknown21C = choice;
    setStateClip(state, 0, D_002AD6C0[choice]);
    return startClipState(a, reinterpret_cast<int>(state), c, d, g, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00149A90);
#ifdef SKIP_ASM
extern "C" int func_00149A90(int a, cBoarderSequence* state, int c, int d, int e, int f, int g)
{
    initClipState(a, reinterpret_cast<int>(state), c, d, e, f, g);
    int choice = state->Unknown21C = _AIrand() % 2;
    if (d == 0x3C) {
        setStateClip(state, 0, D_002AD6D0[choice][0]);
    } else if (d == 0x3D) {
        setStateClip(state, 0, D_002AD6D0[choice][1]);
    } else {
        setStateClip(state, 0, D_002AD6D0[choice][2]);
    }
    return startClipState(a, reinterpret_cast<int>(state), c, d, g, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00149B98);
#ifdef SKIP_ASM
extern "C" int func_00149B98(int a, cBoarderSequence* state, int c, int d, int e, int f, int g)
{
    initClipState(a, reinterpret_cast<int>(state), c, d, e, f, g);
    int choice = _AIrand() % 3;
    state->Unknown21C = choice;
    if (d == 0x3A) {
        setStateClip(state, 0, D_002AD6E8[choice][0]);
    } else {
        setStateClip(state, 0, D_002AD6E8[choice][1]);
    }
    return startClipState(a, reinterpret_cast<int>(state), c, d, g, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00149C78);
#ifdef SKIP_ASM
// 90.9%: differing rows checked against the assembly; as func_001499E0.
extern "C" int func_00149C78(int a, cBoarderSequence* state, int c, int d, int e, int f, int g)
{
    initClipState(a, reinterpret_cast<int>(state), c, d, e, f, g);
    int choice = _AIrand() % 5;
    state->Unknown21C = choice;
    setStateClip(state, 0, D_002AD700[choice]);
    return startClipState(a, reinterpret_cast<int>(state), c, d, g, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00149D28);
#ifdef SKIP_ASM
// 97.14%: register choice only
extern "C" int func_00149D28(int a, cBoarderSequence* state, int c, int d, int e, int f, int g)
{
    initClipState(a, reinterpret_cast<int>(state), c, d, e, f, g);
    if (*reinterpret_cast<int*>(reinterpret_cast<char*>(state->Rider) + 0x344) == 2) {
        setStateClip(state, 0, 0x95);
    } else {
        setStateClip(state, 0, 0x92);
    }
    return startClipState(a, reinterpret_cast<int>(state), c, d, g, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00149DD0__Fiiiiiii);
#ifdef SKIP_ASM
int func_00149DD0(int a, int b, int c, int d, int e, int f, int g)
{
    initClipState(a, b, c, d, e, f, g);
    return startClipState(a, b, c, d, g, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00149E40__Fiiiiiii);
#ifdef SKIP_ASM
int func_00149E40(int a, int b, int c, int d, int e, int f, int g)
{
    initClipState(a, b, c, d, e, f, g);
    return startClipState(a, b, c, d, g, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00149EB0);
#ifdef SKIP_ASM
extern "C" void func_00149EB0(void* self, cBoarderSequence* state)
{
    float amount = *reinterpret_cast<float*>(reinterpret_cast<char*>(state->Rider) + 0x180);
    setStateClip(state, 0, 0x42);
    float frame = static_cast<float>(static_cast<int>(state->Anims[0]->Unknown08->Count) - 1) * amount;
    if (frame < 0.0f) {
        state->Frames[0] = 0.0f;
    } else {
        state->Frames[0] = frame;
    }
    state->Count = 1;
    state->Weights[0] = 1.0f;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00149F48);
#ifdef SKIP_ASM
// 94.5%: differing rows checked against the assembly; the two absolute values are worked out in another order.
extern "C" void func_00149F48(void* self, cBoarderSequence* state)
{
    char* rider = reinterpret_cast<char*>(state->Rider);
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
        setStateClip(state, 0, 0x1D);
    } else {
        setStateClip(state, 0, 0x1E);
    }
    if (y < 0.0f) {
        setStateClip(state, 1, 0x1B);
    } else {
        setStateClip(state, 1, 0x1C);
    }
    float frame = __builtin_fabsf(x) * static_cast<float>(static_cast<int>(state->Anims[0]->Unknown08->Count) - 1);
    if (frame < 0.0f) {
        state->Frames[0] = 0.0f;
    } else {
        state->Frames[0] = frame;
    }
    frame = across * static_cast<float>(static_cast<int>(state->Anims[1]->Unknown08->Count) - 1);
    if (frame < 0.0f) {
        state->Frames[1] = 0.0f;
    } else {
        state->Frames[1] = frame;
    }
    state->Weights[0] = weight;
    state->Weights[1] = 1.0f - weight;
    state->Count = 2;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014A0F8);
#ifdef SKIP_ASM
// 92.3%: differing rows checked against the assembly; the call is made before the frame count is taken from the
// clip.
extern "C" void func_0014A0F8(void* self, cBoarderSequence* state)
{
    float amount = tUnknownRiderFloats::get(state)->Unknown198;
    setStateClip(state, 0, 0x65);
    state->Count = 1;
    state->Weights[0] = 1.0f - amount;
    advanceClipState(state, 1.0f);
    setStateClip(state, 1, 0x8B);
    state->Weights[1] = amount;
    int count = static_cast<int>(state->Anims[1]->Unknown08->Count) - 1;
    float frame = static_cast<float>(count) * getClipStateProgress(state);
    if (frame < 0.0f) {
        state->Frames[1] = 0.0f;
    } else {
        state->Frames[1] = frame;
    }
    state->Count = 2;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014A1C8);
#ifdef SKIP_ASM
// 98.9%: differing rows checked against the assembly; the two absolute values and the blend are loaded in another
// order.
extern "C" void func_0014A1C8(void* self, cBoarderSequence* state)
{
    char* rider = reinterpret_cast<char*>(state->Rider);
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
        state->Unknown21C = _AIrand() % 3;
    }
    int choice = state->Unknown21C;
    if (x == 0.0f && along == 0.0f) {
        state->Weights[0] = 1.0f - blend;
        state->Weights[1] = blend;
        state->Count = 2;
        setStateClip(state, 0, 0x6A);
        setStateClip(state, 1, 0x6B);
        state->Unknown20 = 1;
        advanceClipState(state, 1.0f);
        return;
    }
    if (along == 0.0f) {
        state->Weights[0] = 1.0f - blend;
        state->Weights[1] = blend;
        state->Count = 2;
        if (0.0f < x) {
            setStateClip(state, 0, D_002AD718[choice][1]);
            setStateClip(state, 1, D_002AD718[choice][3]);
        } else {
            setStateClip(state, 0, D_002AD718[choice][0]);
            setStateClip(state, 1, D_002AD718[choice][2]);
        }
        setClipPosition(state, 0, across);
        setClipPosition(state, 1, across);
    } else {
        ASSERT(blend == 0.0f);
        state->Weights[0] = 1.0f - along;
        state->Weights[1] = along;
        state->Count = 2;
        if (0.0f < x) {
            setStateClip(state, 0, D_002AD718[choice][1]);
        } else {
            setStateClip(state, 0, D_002AD718[choice][0]);
        }
        if (0.0f < y) {
            setStateClip(state, 1, 0x64);
        } else {
            setStateClip(state, 1, 0x63);
        }
        setClipPosition(state, 0, across);
        setClipPosition(state, 1, along);
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014A5C0);
#ifdef SKIP_ASM
// 97.3%: differing rows checked against the assembly; load and store order differ.
extern "C" void func_0014A5C0(void* self, cBoarderSequence* state)
{
    char* rider = reinterpret_cast<char*>(state->Rider);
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
        state->Unknown21C = _AIrand() % 3;
    }
    int choice = state->Unknown21C;
    if (x == 0.0f && along == 0.0f && (blend == 1.0f || blend == 0.0f)) {
        state->Weights[0] = 1.0f;
        if (blend == 0.0f) {
            setStateClip(state, 0, 0x6A);
        } else {
            setStateClip(state, 0, 0x6B);
        }
        state->Unknown20 = 1;
        state->Count = 1;
        advanceClipState(state, 1.0f);
        return;
    }
    if (along == 0.0f) {
        if (blend < 0.5f) {
            float amount = blend + blend;
            state->Weights[0] = 1.0f - amount;
            state->Weights[1] = amount;
            if (0.0f < x) {
                setStateClip(state, 0, D_002AD748[choice][1]);
                setStateClip(state, 1, D_002AD748[choice][5]);
            } else {
                setStateClip(state, 0, D_002AD748[choice][0]);
                setStateClip(state, 1, D_002AD748[choice][4]);
            }
        } else {
            float amount = blend + blend;
            state->Weights[0] = 2.0f - amount;
            state->Weights[1] = amount - 1.0f;
            if (0.0f < x) {
                setStateClip(state, 0, D_002AD748[choice][5]);
                setStateClip(state, 1, D_002AD748[choice][3]);
            } else {
                setStateClip(state, 0, D_002AD748[choice][4]);
                setStateClip(state, 1, D_002AD748[choice][2]);
            }
        }
        state->Count = 2;
        setClipPosition(state, 0, across);
        setClipPosition(state, 1, across);
    } else {
        ASSERT(blend == 0.0f);
        state->Weights[0] = 1.0f - along;
        state->Weights[1] = along;
        state->Count = 2;
        if (0.0f < x) {
            setStateClip(state, 0, D_002AD748[choice][1]);
        } else {
            setStateClip(state, 0, D_002AD748[choice][0]);
        }
        if (0.0f < y) {
            setStateClip(state, 1, 0x64);
        } else {
            setStateClip(state, 1, 0x63);
        }
        setClipPosition(state, 0, across);
        setClipPosition(state, 1, along);
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014AAA8__Fv);
#ifdef SKIP_ASM
void func_0014AAA8()
{
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014AAB0);
#ifdef SKIP_ASM
extern "C" void func_0014AAB0(void* self, cBoarderSequence* state)
{
    advanceClipState(state, 1.0f);
    if (state->Anims[0]->Unknown08->Unknown10[1] < state->Frames[0]) {
        state->Unknown10 = 1.0f;
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014AB18__FPvP16cBoarderSequence);
#ifdef SKIP_ASM
void func_0014AB18(void* self, cBoarderSequence* state)
{
    float frame = (1.0f - tUnknownRiderFloats::get(state)->Unknown1C8) *
                  static_cast<float>(state->Anims[0]->Unknown08->Unknown10[1] - 1);
    if (frame < 0.0f) {
        state->Frames[0] = 0.0f;
    } else {
        state->Frames[0] = frame;
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014AB70__FPvP16cBoarderSequence);
#ifdef SKIP_ASM
void func_0014AB70(void* self, cBoarderSequence* state)
{
    float frame = tUnknownRiderFloats::get(state)->Unknown198 *
                  static_cast<float>(static_cast<int>(state->Anims[0]->Unknown08->Count) - 1);
    if (frame < 0.0f) {
        state->Frames[0] = 0.0f;
    } else {
        state->Frames[0] = frame;
    }
}
#endif

#ifdef SKIP_ASM
// Adds one direction's clip to the blend: its share falls off over an eighth of a turn.
#define ADD_BLEND_LAYER(clip, offset)                                                                              \
    setStateClip(state, layer, clip);                                                                             \
    setClipPosition(state, layer, weight);                                                                         \
    state->Weights[layer++] = (0.785398185f - __builtin_fabsf(offset)) / 0.785398185f;
#endif

INCLUDE_ASM("ai/boarderanim", func_0014ABC8);
#ifdef SKIP_ASM
// 91.0%: differing rows checked against the assembly; the frame slot is addressed from another base register and
// the counter steps a little later.
// Blends up to three of the clips for eight directions by the rider's stick.
extern "C" void func_0014ABC8(void* self, cBoarderSequence* state)
{
    char* rider = reinterpret_cast<char*>(state->Rider);
    float x = *reinterpret_cast<float*>(rider + 0x1B0);
    int surface = *reinterpret_cast<int*>(rider + 0x16C);
    float blend = *reinterpret_cast<float*>(rider + 0x198);
    float y = *reinterpret_cast<float*>(rider + 0x1BC);
    if (x == 0.0f && y == 0.0f) {
        setStateClip(state, 0, D_002AD790[0][surface]);
        state->Weights[0] = 1.0f - blend;
        setStateClip(state, 1, D_002AD790[1][surface]);
        state->Weights[1] = blend;
        setClipPosition(state, 1, blend);
        state->Count = 2;
        return;
    }
    float angle;
    if (*reinterpret_cast<int*>(rider + 0x144) != 0) {
        angle = EA::Math::fATan2(-y, -x);
    } else {
        angle = EA::Math::fATan2(y, x);
    }
    float folded = EA::Math::fATan2(__builtin_fabsf(y), __builtin_fabsf(x));
    float scale;
    if (folded > 0.785398185f) {
        scale = fCos(1.57079637f - folded);
    } else {
        scale = fCos(folded);
    }
    float weight = 0.0f;
    if (scale > 0.0f) {
        weight = EA::Math::fSqrt(y * y + x * x) * scale;
    }
    int layer = 0;
    if (angle > 2.35619450f) {
        ADD_BLEND_LAYER(D_002AD790[2][surface], angle - 3.14159274f)
    }
    if (angle < -2.35619450f) {
        ADD_BLEND_LAYER(D_002AD790[2][surface], angle + 3.14159274f)
    }
    if (angle > 1.57079637f && angle < 3.14159274f) {
        ADD_BLEND_LAYER(D_002AD790[3][surface], angle - 2.35619450f)
    }
    if (angle > 0.785398185f && angle < 2.35619450f) {
        ADD_BLEND_LAYER(D_002AD790[4][surface], angle - 1.57079637f)
    }
    if (angle > 0.0f && angle < 1.57079637f) {
        ADD_BLEND_LAYER(D_002AD790[5][surface], angle - 0.785398185f)
    }
    if (angle > -0.785398185f && angle < 0.785398185f) {
        ADD_BLEND_LAYER(D_002AD790[6][surface], angle)
    }
    if (angle > -1.57079637f && angle < 0.0f) {
        ADD_BLEND_LAYER(D_002AD790[7][surface], angle + 0.785398185f)
    }
    if (angle > -2.35619450f && angle < -0.785398185f) {
        ADD_BLEND_LAYER(D_002AD790[8][surface], angle + 1.57079637f)
    }
    if (angle > -3.14159274f && angle < -1.57079637f) {
        ADD_BLEND_LAYER(D_002AD790[9][surface], angle + 2.35619450f)
    }
    ASSERT(layer < 4);
    state->Count = layer;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014B550);
#ifdef SKIP_ASM
// 94.9%: differing rows checked against the assembly; load and store order differ.
extern "C" void func_0014B550(void* self, cBoarderSequence* state)
{
    char* rider = reinterpret_cast<char*>(state->Rider);
    int stance = *reinterpret_cast<int*>(rider + 0x344);
    int surface = *reinterpret_cast<int*>(rider + 0x16C);
    if (stance == 2 && surface == stance) {
        state->Weights[0] = 1.0f;
        setStateClip(state, 0, 0x95);
        state->Unknown20 = 1;
        state->Count = 1;
        advanceClipState(state, 1.0f);
        return;
    }
    float blend = *reinterpret_cast<float*>(rider + 0x198);
    float x = *reinterpret_cast<float*>(rider + 0x1A4);
    float across = __builtin_fabsf(x);
    state->Weights[0] = 1.0f - blend;
    state->Weights[1] = blend;
    state->Count = 2;
    if (across == 0.0f || surface == 1 || surface == 2) {
        setStateClip(state, 0, D_002AD858[4][surface]);
        setStateClip(state, 1, D_002AD858[5][surface]);
        state->Unknown20 = 1;
        advanceClipState(state, 1.0f);
    } else {
        if (0.0f < x) {
            setStateClip(state, 0, D_002AD858[0][surface]);
            setStateClip(state, 1, D_002AD858[1][surface]);
        } else {
            setStateClip(state, 0, D_002AD858[2][surface]);
            setStateClip(state, 1, D_002AD858[3][surface]);
        }
        setClipPosition(state, 0, across);
        setClipPosition(state, 1, across);
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014B788__Fv);
#ifdef SKIP_ASM
void func_0014B788()
{
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014B790__FPvP16cBoarderSequence);
#ifdef SKIP_ASM
void func_0014B790(void* self, cBoarderSequence* state)
{
    float frame = (1.0f - tUnknownRiderFloats::get(state)->Unknown198) *
                  static_cast<float>(static_cast<int>(state->Anims[0]->Unknown08->Count) - 1);
    if (frame < 0.0f) {
        state->Frames[0] = 0.0f;
    } else {
        state->Frames[0] = frame;
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014B7F0__FPvP16cBoarderSequenceP14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014B7F0(void* self, cBoarderSequence* state, tUnknown1EAC20* from)
{
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    return playBoarderClip(reinterpret_cast<tUnknownRiderView*>(state->Rider)->Voice, 0x37, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014B830__FPvP16cBoarderSequenceP14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014B830(void* self, cBoarderSequence* state, tUnknown1EAC20* from)
{
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    return playBoarderClip(reinterpret_cast<tUnknownRiderView*>(state->Rider)->Voice, 0x10, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014B870__FPvP16cBoarderSequenceP14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014B870(void* self, cBoarderSequence* state, tUnknown1EAC20* from)
{
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    return playBoarderClip(reinterpret_cast<tUnknownRiderView*>(state->Rider)->Voice, 0x5, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014B8B0__FPvP16cBoarderSequenceP14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014B8B0(void* self, cBoarderSequence* state, tUnknown1EAC20* from)
{
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    return playBoarderClip(reinterpret_cast<tUnknownRiderView*>(state->Rider)->Voice, 0x2, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014B8F0);
#ifdef SKIP_ASM
extern "C" int func_0014B8F0(void* self, cBoarderSequence* state, tUnknown1EAC20* states)
{
    states->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    char* rider = reinterpret_cast<char*>(state->Rider);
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
    return playBoarderClip(*reinterpret_cast<int*>(rider + 0x6CF4), 0x34, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014B960__FPvP16cBoarderSequenceP14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014B960(void* self, cBoarderSequence* state, tUnknown1EAC20* from)
{
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    return playBoarderClip(reinterpret_cast<tUnknownRiderView*>(state->Rider)->Voice, 0x50, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014B9A0);
#ifdef SKIP_ASM
// 96.6%: checked against the assembly; the behaviour is the same; retail makes the two tests for 0xAE and 0xAF with
// branches and returns the last call's result through the id's register. The id is read before the list call.
static inline bool isState0xAE(int id) { return id == 0xAE; } // descriptive names
static inline bool isState0xAF(int id) { return id == 0xAF; }

extern "C" int func_0014B9A0(void* self, cBoarderSequence* state, tUnknown1EAC20* list)
{
    int id = state->Id;
    list->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    if (id == 0x55) {
        return playBoarderClip(reinterpret_cast<int>(riderPlayer(state)), 0x5D, 0, 5);
    } else if (id == 0x56) {
        return playBoarderClip(reinterpret_cast<int>(riderPlayer(state)), 0x5E, 0, 5);
    } else if (id == 0x57) {
        return playBoarderClip(reinterpret_cast<int>(riderPlayer(state)), 0x5F, 0, 5);
    } else if (id == 0x58) {
        return playBoarderClip(reinterpret_cast<int>(riderPlayer(state)), 0x60, 0, 5);
    } else if (id == 0x59) {
        return playBoarderClip(reinterpret_cast<int>(riderPlayer(state)), 0x61, 0, 5);
    } else if (id == 0x5A) {
        return playBoarderClip(reinterpret_cast<int>(riderPlayer(state)), 0x62, 0, 5);
    } else if (id == 0x5B) {
        return playBoarderClip(reinterpret_cast<int>(riderPlayer(state)), 0x63, 0, 5);
    } else if (id == 0x5C) {
        return playBoarderClip(reinterpret_cast<int>(riderPlayer(state)), 0x64, 0, 5);
    } else if (id == 0xB1) {
        return playBoarderClip(reinterpret_cast<int>(riderPlayer(state)), 0x63, 0, 5);
    } else if (id == 0xB0) {
        return playBoarderClip(reinterpret_cast<int>(riderPlayer(state)), 0x64, 0, 5);
    } else if (id == 0xB2) {
        return playBoarderClip(reinterpret_cast<int>(riderPlayer(state)), 0x5E, 0, 5);
    } else if (id == 0xB3) {
        return playBoarderClip(reinterpret_cast<int>(riderPlayer(state)), 0x5D, 0, 5);
    } else if (id == 0xB5) {
        return playBoarderClip(reinterpret_cast<int>(riderPlayer(state)), 0x63, 0, 5);
    } else if (id == 0xB4) {
        return playBoarderClip(reinterpret_cast<int>(riderPlayer(state)), 0x64, 0, 5);
    } else if (id == 0xB6) {
        return playBoarderClip(reinterpret_cast<int>(riderPlayer(state)), 0x5E, 0, 5);
    } else if (id == 0xB7) {
        return playBoarderClip(reinterpret_cast<int>(riderPlayer(state)), 0x5D, 0, 5);
    } else if (isState0xAE(id) || isState0xAF(id)) {
        return playBoarderClip(reinterpret_cast<int>(riderPlayer(state)), 0x52, 0, 5);
    }
    return id;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014BB48__FPvP16cBoarderSequenceP14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014BB48(void* self, cBoarderSequence* state, tUnknown1EAC20* from)
{
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    int result = playBoarderClip(reinterpret_cast<tUnknownRiderView*>(state->Rider)->Voice, 0x52, 0, 5);
    ASSERT(result != 0x1A6);
    return result;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014BB98);
#ifdef SKIP_ASM
static inline cAnimPlayer* playerOf(char* rider) // descriptive name
{
    return *reinterpret_cast<cAnimPlayer**>(rider + 0x6CF4);
}

extern "C" int func_0014BB98(void* self, cBoarderSequence* state, tUnknown1EAC20* list, int kind)
{
    char* rider = reinterpret_cast<char*>(state->Rider);
    list->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    playerOf(rider)->Unknown10 = state->Unknown10;
    switch (kind) {
    case 0xD2:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xB8, 0, 7);
    case 0xD3:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xB9, 0, 7);
    case 0xD4:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xBA, 0, 7);
    case 0xD5:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xBB, 0, 7);
    case 0xEB:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xD1, 0, 7);
    case 0xD6:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xBC, 0, 7);
    case 0xD7:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xBD, 0, 7);
    case 0xD8:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xBE, 0, 7);
    case 0xD9:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xBF, 0, 7);
    case 0xDA:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xC0, 0, 7);
    case 0xDB:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xC1, 0, 7);
    case 0xDC:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xC2, 0, 7);
    case 0xDD:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xC3, 0, 7);
    case 0xDE:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xC4, 0, 7);
    case 0xDF:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xC5, 0, 7);
    case 0xE0:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xC6, 0, 7);
    case 0xE1:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xC7, 0, 7);
    case 0xE2:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xC8, 0, 7);
    case 0xE3:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xC9, 0, 7);
    case 0xE4:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xCA, 0, 7);
    case 0xE5:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xCB, 0, 7);
    case 0xE8:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xCE, 0, 7);
    case 0xE6:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xCC, 0, 7);
    case 0xE7:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xCD, 0, 7);
    case 0xE9:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xCF, 0, 7);
    case 0xEA:
        return playBoarderClip(reinterpret_cast<int>(playerOf(rider)), 0xD0, 0, 7);
    default:
        playerOf(rider)->Unknown10 = 1.0f;
        return 0x1A6;
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014BD68);
#ifdef SKIP_ASM
extern "C" int func_0014BD68(void* self, cBoarderSequence* state, tUnknown1EAC20* states, int fallback)
{
    float amount = *reinterpret_cast<float*>(reinterpret_cast<char*>(state) + 0x8);
    if (amount == 0.0f) {
        states->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
        for (int i = 0; i < 10; i++) {
            cBoarderSequence* other = states->getNode(i);
            if (other) {
                return other->Id;
            }
        }
    }
    if (amount == 1.0f) {
        state->fadeOut(10);
    }
    return fallback;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014BE28__FPvP16cBoarderSequenceP14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014BE28(void* self, cBoarderSequence* state, tUnknown1EAC20* from)
{
    tUnknownRiderView* rider = reinterpret_cast<tUnknownRiderView*>(state->Rider);
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    if (*reinterpret_cast<int*>(reinterpret_cast<char*>(rider) + 0x344) == 2) {
        return playBoarderClip(rider->Voice, 0x37, 0, 5);
    }
    return playBoarderClip(rider->Voice, 0x34, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014BE78__FPvP16cBoarderSequenceP14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014BE78(void* self, cBoarderSequence* state, tUnknown1EAC20* from)
{
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    return playBoarderClip(reinterpret_cast<tUnknownRiderView*>(state->Rider)->Voice, 0x7C, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014BEB8__FPvP16cBoarderSequenceP14tUnknown1EAC20);
#ifdef SKIP_ASM
int func_0014BEB8(void* self, cBoarderSequence* state, tUnknown1EAC20* from)
{
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    return playBoarderClip(reinterpret_cast<tUnknownRiderView*>(state->Rider)->Voice, 0x7B, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014BEF8__FPvP16cBoarderSequenceP14tUnknown1EAC20i);
#ifdef SKIP_ASM
int func_0014BEF8(void* self, cBoarderSequence* state, tUnknown1EAC20* from, int sound)
{
    int result = 0x1A6;
    if (sound != state->Id) {
        result = sound;
    }
    from->func_001EACB0(reinterpret_cast<tUnknown1EAC20*>(state));
    return result;
}
#endif

INCLUDE_ASM("ai/boarderanim", writeBoarderAnimStates);
#ifdef SKIP_ASM
// A state list's replay record: its own 0x1C bytes, then the states.
struct tUnknownStateRecord {
    /* 0x00 */ int Size;
    /* 0x04 */ unsigned int Marker;
    /* 0x08 */ char Unknown08[0x18];
    /* 0x20 */ tUnknown1EAC20 States;
};

extern "C" void writeBoarderAnimStates(tUnknownStateRecord* self, cBxReplayFrame* frame)
{
    self->Marker = 0xDEADBEF6;
    self->Size = 0x1C;
    frame->write(reinterpret_cast<const char*>(self), 0x1C);
    writeClipStates(&self->States, frame);
}
#endif

INCLUDE_ASM("ai/boarderanim", readBoarderAnimStates);
#ifdef SKIP_ASM
extern "C" void readBoarderAnimStates(tUnknownStateRecord* self, cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(self), 0x1C);
    ASSERT(self->Size == 0x1C);
    self->States.removeAll();
    readClipStates(&self->States, frame);
}
#endif

INCLUDE_ASM("ai/boarderanim", newBoarderClipState);
#ifdef SKIP_ASM
extern "C" cBoarderSequence* newBoarderClipState(cAnimPlayer* self)
{
    cUnknown146910* banks = &gAnimBankMan;
    cBoarderSequence* state = static_cast<cBoarderSequence*>(banks->PoolB.allocStateNode());
    state->Rider = reinterpret_cast<cUnknownRider*>(self->Unknown1C);
    return state;
}
#endif

INCLUDE_ASM("ai/boarderanim", updateBoarderAnim);
#ifdef SKIP_ASM
extern "C" void updateBoarderAnim(cAnimPlayer* self, float delta)
{
    cSkelSequenceList* list = &self->Unknown20;
    if (reinterpret_cast<tUnknown1EAC20*>(list)->getCount()) {
        cBoarderSequence* end = self->Unknown20.end();
        for (cBoarderSequence* state = list->Head; state != end; state = state->Next) {
            if (state->Unknown200) {
                tUnknownStateHandler* handler = reinterpret_cast<tUnknownStateHandler*>(state->Unknown238);
                if (handler) {
                    handler->update(state);
                }
            } else {
                advanceClipState(state, delta);
            }
            reinterpret_cast<tUnknown1EAAF0*>(state)->tUnknown1EAAF0::advanceBlend();
        }
        updateBoarderPose(self);
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0014C0F0);
#ifdef SKIP_ASM
// 84.3%: checked against the assembly; the behaviour is the same; the constant 0x1A6 is hoisted out of the loop,
// which retail does not do.
extern "C" void func_0014C0F0(cAnimPlayer* self)
{
    cSkelSequenceList* list = &self->Unknown20;
    if (reinterpret_cast<tUnknown1EAC20*>(list)->getCount()) {
        cBoarderSequence* found[10];
        int count = 0;
        cBoarderSequence* end = self->Unknown20.end();
        for (cBoarderSequence* state = list->Head; state != end; state = state->Next) {
            if (*reinterpret_cast<int*>(reinterpret_cast<char*>(state) + 0x24)) {
                found[count++] = state;
            }
        }
        for (int i = 0; i < count; i++) {
            cBoarderSequence* state = found[i];
            if (state->Expired) {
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

INCLUDE_ASM("ai/boarderanim", blendBoarderPose);
#ifdef SKIP_ASM
// 79.0%: checked against the assembly; the behaviour is the same; registers and the vector temporaries.
// Blends the clips of a layered state into one pose (the joints' angles, the extra offsets and the root's position),
// turns the root by the heading and, for a mirrored state, swaps the pose's sides.
extern "C" void blendBoarderPose(tPoseBlend* blend)
{
    int count = blend->Entries[0]->Unknown08->Unknown0C >> 19 & 0x1F;
    int bytes = count * 6;
    int mirrored = blend->State->Mirrored;
    blend->State->JointCount = count;
    char* frame;
    char* root;
    char* extra;
    sampleClipFrame(blend->Entries[0], blend->State->Times[0], &frame, &root, &extra);
    blend->State->Position = *reinterpret_cast<t3Vector*>(frame);
    if (extra) {
        MEM_copy(blend->State->Extras, extra, count * sizeof(t3Vector));
        blend->State->HasExtras = 1;
    }
    MEM_copy(gBlendJointAngles, root, bytes);
    float total = blend->State->Weights[0];
    for (int i = 1; i < blend->Count; i++) {
        float weight = blend->State->Weights[i];
        if (weight != 0.0f) {
            sampleClipFrame(blend->Entries[i], blend->State->Times[i], &frame, &root, &extra);
            float sum = weight + total;
            float inverse = 1.0f / sum;
            float kept = total * inverse;
            float added = weight * inverse;
            total = sum;
            if (extra) {
                const t3Vector* offsets = reinterpret_cast<const t3Vector*>(extra);
                for (int j = 0; j < count; j++) {
                    blend->State->Extras[j] = blendVectors(offsets[j], added, blend->State->Extras[j], kept);
                }
                blend->State->HasExtras = 1;
            }
            blendAngleList(gBlendJointAngles, root, count, added);
            blend->State->Position = blendVectors(*reinterpret_cast<t3Vector*>(frame), added, blend->State->Position, kept);
            if (weight == 1.0f) {
                break;
            }
        }
    }
    if (static_cast<int>(blend->Entries[0]->Unknown08->Unknown0C >> 24 & 0x1F) < 2) {
        float turns = blend->State->Heading * 2607.5945f + 0.5f;
        float whole = static_cast<float>(static_cast<int>(turns));
        if (turns < whole) {
            whole -= 1.0f;
        }
        gBlendJointAngles[0].Z += static_cast<int>(whole) & 0x3FFF;
    }
    t4Matrix matrix(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    t4Vector axis(0.0f, 0.0f, 1.0f, 0.0f);
    matrix.rotate(axis, blend->State->Heading);
    t3Matrix turn = rotationOf(matrix);
    blend->State->Position = turn * blend->State->Position;
    if (mirrored == 1 && static_cast<int>(blend->Entries[0]->Unknown08->Unknown0C >> 24 & 0x1F) < 2) {
        tJointAngles* joints = blend->State->Joints;
        tJointAngles* source = gBlendJointAngles;
        joints[0].X = source[0].X;
        blend->State->Position.Vector.Y = -blend->State->Position.Vector.Y;
        joints[0].Y = -source[0].Y;
        joints[0].Z = -0x2000 - source[0].Z;
        if (count != 1) {
            {
                tJointAngles& to = joints[1];
                to.X = -0x2000 - source[1].X;
                to.Y = source[1].Y;
                to.Z = -0x2000 - source[1].Z;
            }
            {
                tJointAngles& to = joints[2];
                to.X = -source[2].X;
                to.Y = -source[2].Y;
                to.Z = source[2].Z;
            }
            {
                tJointAngles& to = joints[3];
                to.X = -source[3].X;
                to.Y = -source[3].Y;
                to.Z = source[3].Z;
            }
            {
                tJointAngles& to = joints[4];
                to.X = -source[4].X;
                to.Y = -source[4].Y;
                to.Z = source[4].Z;
            }
            {
                tJointAngles& to = joints[5];
                to.X = -0x2000 - source[9].X;
                to.Y = -source[9].Y;
                to.Z = source[9].Z;
            }
            {
                tJointAngles& to = joints[6];
                to.X = 0x2000 - source[10].X;
                to.Y = source[10].Y;
                to.Z = -source[10].Z;
            }
            {
                tJointAngles& to = joints[7];
                to.X = -source[11].X;
                to.Y = -source[11].Y;
                to.Z = source[11].Z;
            }
            {
                tJointAngles& to = joints[8];
                to.X = -source[12].X;
                to.Y = -source[12].Y;
                to.Z = source[12].Z;
            }
            {
                tJointAngles& to = joints[9];
                to.X = -0x2000 - source[5].X;
                to.Y = -source[5].Y;
                to.Z = source[5].Z;
            }
            {
                tJointAngles& to = joints[10];
                to.X = 0x2000 - source[6].X;
                to.Y = source[6].Y;
                to.Z = -source[6].Z;
            }
            {
                tJointAngles& to = joints[11];
                to.X = -source[7].X;
                to.Y = -source[7].Y;
                to.Z = source[7].Z;
            }
            {
                tJointAngles& to = joints[12];
                to.X = -source[8].X;
                to.Y = -source[8].Y;
                to.Z = source[8].Z;
            }
            {
                tJointAngles& to = joints[13];
                to.X = 0x2000 - source[16].X;
                to.Y = source[16].Y;
                to.Z = 0x2000 - source[16].Z;
            }
            {
                tJointAngles& to = joints[14];
                to.X = -source[17].X;
                to.Y = -source[17].Y;
                to.Z = source[17].Z;
            }
            {
                tJointAngles& to = joints[15];
                to.X = -source[18].X;
                to.Y = -source[18].Y;
                to.Z = source[18].Z;
            }
            {
                tJointAngles& to = joints[16];
                to.X = 0x2000 - source[13].X;
                to.Y = source[13].Y;
                to.Z = 0x2000 - source[13].Z;
            }
            {
                tJointAngles& to = joints[17];
                to.X = -source[14].X;
                to.Y = -source[14].Y;
                to.Z = source[14].Z;
            }
            {
                tJointAngles& to = joints[18];
                to.X = -source[15].X;
                to.Y = -source[15].Y;
                to.Z = source[15].Z;
            }
        }
    } else {
        MEM_copy(blend->State->Joints, gBlendJointAngles, bytes);
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", updateBoarderPose);
#ifdef SKIP_ASM
// 69.7%: checked against the assembly; the behaviour is the same; registers and the set-up of the two loops (the
// clip count is stored after the loop).
// Poses the rider's model from the clips being played: each active clip state, layer by layer.
extern "C" void updateBoarderPose(cAnimPlayer* self)
{
    tUnknown1EAC20* list = reinterpret_cast<tUnknown1EAC20*>(&self->Unknown20);
    if (!list->getCount()) {
        return;
    }
    ASSERT(list->getCount());
    reinterpret_cast<tUnknown1EE3E8*>(self->Unknown1C + 0x6CC)->func_001EE548();
    cBoarderSequence* state;
    cBoarderSequence* next;
    for (state = self->Unknown20.Head; state != self->Unknown20.end(); state = next) {
        const tUnknownClipHeader* header = state->Anims[0]->Unknown08;
        next = state->Next;
        int layers = reinterpret_cast<const unsigned int*>(header)[3] >> 15 & 0xF;
        int clips = state->Count;
        if (0.0f < *reinterpret_cast<const float*>(reinterpret_cast<const char*>(state) + 8) && layers != 0) {
            for (int layer = 0; layer < layers; layer++) {
                ASSERT(layer < 8);
                state->Unknown2C = 0;
                tPoseBlend blend;
                blend.State = reinterpret_cast<tPoseState*>(state);
                blend.Unknown04 = state->Unknown30;
                blend.Unknown08 = state->Next;
                blend.Count = 0;
                unsigned int part = static_cast<tUnknownClipEntries*>(state->Anims[0])
                                        ->Entries[layer]->Unknown08->Unknown0C >> 24 & 0x1F;
                ASSERT(part < 0x11);
                ASSERT(static_cast<int>(part) < 0x11);
                char* model = self->Unknown1C + 0x6CC;
                int index = reinterpret_cast<const int*>(self->Unknown1C + 0x6C98)[part];
                if (index >= 0) {
                    void* joint = model + 0x3E30 + index * 0x250;
                    for (int i = 0; i < clips; i++) {
                        ASSERT(i < 3);
                        blend.Entries[i] =
                            static_cast<tUnknownClipEntries*>(state->Anims[i])->Entries[layer];
                        blend.Count = i + 1;
                    }
                    blendBoarderPose(&blend);
                    addAnimToPose(joint, state);
                    blend.State->Unknown30 = blend.Unknown04;
                    blend.State->Next = blend.Unknown08;
                }
            }
        }
    }
    reinterpret_cast<tUnknown1EE3E8*>(self->Unknown1C + 0x6CC)->func_001EE588();
}
#endif

#ifdef SKIP_ASM
// The clips' descriptions (gRiderSequenceInfo, at the end of the file) have one for each case of the switch below.
#endif

INCLUDE_ASM("ai/boarderanim", playBoarderClip__Fiiii);
#ifdef SKIP_ASM
// Starts a clip on a player: one of the handlers per clip id, with that clip's description, then the voice's event.
int playBoarderClip(int self, int clip, int arg, int priority)
{
    cAnimPlayer* player = reinterpret_cast<cAnimPlayer*>(self);
    int result = 0x1A6;
    cBoarderSequence* state = newBoarderClipState(player);
    state->Id = clip;
    reinterpret_cast<cUnknownAnimStarter*>(player)->func_00(state);
    int stateArg = reinterpret_cast<int>(state);
    int sound = 0;
    switch (clip) {
    case 0x0:
        result = func_001497F8(self + 0x3D8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo));
        sound = 14;
        break;
    case 0x1:
        result = func_001498D8(self + 0x3E0, state, &player->Unknown20, clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[1]));
        sound = 14;
        break;
    case 0x2:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[2]));
        sound = 14;
        break;
    case 0x3:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[3]));
        sound = 14;
        break;
    case 0x4:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[4]));
        sound = 14;
        break;
    case 0x5:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[5]));
        sound = 14;
        break;
    case 0x6:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[6]));
        sound = 14;
        break;
    case 0x7:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[7]));
        sound = 14;
        break;
    case 0x8:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[8]));
        sound = 14;
        break;
    case 0x9:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[9]));
        sound = 14;
        break;
    case 0xA:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[10]));
        sound = 14;
        break;
    case 0xB:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[11]));
        sound = 14;
        break;
    case 0xC:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[12]));
        sound = 14;
        break;
    case 0xD:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[13]));
        sound = 14;
        break;
    case 0xE:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[14]));
        sound = 14;
        break;
    case 0xF:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[15]));
        sound = 14;
        break;
    case 0x10:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[16]));
        sound = 14;
        break;
    case 0x11:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[17]));
        sound = 14;
        break;
    case 0x12:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[18]));
        sound = 14;
        break;
    case 0x13:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[19]));
        sound = 14;
        break;
    case 0x14:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[20]));
        sound = 14;
        break;
    case 0x15:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[21]));
        sound = 14;
        break;
    case 0x16:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[22]));
        sound = 14;
        break;
    case 0x17:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[23]));
        sound = 14;
        break;
    case 0x18:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[24]));
        sound = 14;
        break;
    case 0x19:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[25]));
        sound = 14;
        break;
    case 0x1A:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[26]));
        sound = 14;
        break;
    case 0x1B:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[27]));
        sound = 14;
        break;
    case 0x1C:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[28]));
        sound = 14;
        break;
    case 0x1D:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[29]));
        sound = 14;
        break;
    case 0x1E:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[30]));
        sound = 14;
        break;
    case 0x1F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[31]));
        sound = 14;
        break;
    case 0x20:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[32]));
        sound = 14;
        break;
    case 0x21:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[33]));
        sound = 14;
        break;
    case 0x22:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[34]));
        sound = 14;
        break;
    case 0x23:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[35]));
        sound = 14;
        break;
    case 0x24:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[36]));
        sound = 14;
        break;
    case 0x25:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[37]));
        sound = 14;
        break;
    case 0x26:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[38]));
        sound = 14;
        break;
    case 0x27:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[39]));
        sound = 14;
        break;
    case 0x28:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[40]));
        sound = 14;
        break;
    case 0x29:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[41]));
        sound = 14;
        break;
    case 0x2A:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[42]));
        sound = 14;
        break;
    case 0x2B:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[43]));
        sound = 14;
        break;
    case 0x2C:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[44]));
        sound = 14;
        break;
    case 0x2D:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[45]));
        sound = 14;
        break;
    case 0x2E:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[46]));
        sound = 14;
        break;
    case 0x2F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[47]));
        sound = 14;
        break;
    case 0x30:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[48]));
        sound = 14;
        break;
    case 0x31:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[49]));
        sound = 14;
        break;
    case 0x32:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[50]));
        sound = 14;
        break;
    case 0x33:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[51]));
        sound = 14;
        break;
    case 0x34:
        result = func_00149868(self + 0x3DC, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[52]));
        sound = 2;
        break;
    case 0x35:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[53]));
        sound = 2;
        break;
    case 0x36:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[54]));
        sound = 2;
        break;
    case 0x37:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[55]));
        sound = 2;
        break;
    case 0x38:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[56]));
        sound = 2;
        break;
    case 0x39:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[57]));
        sound = 2;
        break;
    case 0x3A:
        result = func_00149B98(self + 0x3E8, state, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[58]));
        sound = 6;
        break;
    case 0x3B:
        result = func_00149B98(self + 0x3E8, state, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[59]));
        sound = 6;
        break;
    case 0x3C:
        result = func_00149A90(self + 0x3EC, state, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[60]));
        sound = 6;
        break;
    case 0x3D:
        result = func_00149A90(self + 0x3EC, state, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[61]));
        sound = 6;
        break;
    case 0x3E:
        result = func_00149A90(self + 0x3EC, state, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[62]));
        sound = 6;
        break;
    case 0x3F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[63]));
        sound = 6;
        break;
    case 0x40:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[64]));
        sound = 6;
        break;
    case 0x41:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[65]));
        sound = 6;
        break;
    case 0x42:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[66]));
        sound = 6;
        break;
    case 0x43:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[67]));
        sound = 6;
        break;
    case 0x44:
        result = func_00149C78(self + 0x3F0, state, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[68]));
        sound = 6;
        break;
    case 0x45:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[69]));
        sound = 6;
        break;
    case 0x46:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[70]));
        sound = 7;
        break;
    case 0x47:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[71]));
        sound = 7;
        break;
    case 0x48:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[72]));
        sound = 7;
        break;
    case 0x49:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[73]));
        sound = 7;
        break;
    case 0x4A:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[74]));
        sound = 7;
        break;
    case 0x4B:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[75]));
        sound = 7;
        break;
    case 0x4C:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[76]));
        sound = 7;
        break;
    case 0x4D:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[77]));
        sound = 7;
        break;
    case 0x4E:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[78]));
        sound = 7;
        break;
    case 0x4F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[79]));
        sound = 7;
        break;
    case 0x50:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[80]));
        sound = 2;
        break;
    case 0x51:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[81]));
        sound = 0;
        break;
    case 0x52:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[82]));
        sound = 0;
        break;
    case 0x53:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[83]));
        sound = 0;
        break;
    case 0x54:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[84]));
        sound = 0;
        break;
    case 0x55:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[85]));
        sound = 12;
        break;
    case 0x56:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[86]));
        sound = 12;
        break;
    case 0x57:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[87]));
        sound = 12;
        break;
    case 0x58:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[88]));
        sound = 12;
        break;
    case 0x59:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[89]));
        sound = 12;
        break;
    case 0x5A:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[90]));
        sound = 12;
        break;
    case 0x5B:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[91]));
        sound = 12;
        break;
    case 0x5C:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[92]));
        sound = 12;
        break;
    case 0x5D:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[93]));
        sound = 13;
        break;
    case 0x5E:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[94]));
        sound = 13;
        break;
    case 0x5F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[95]));
        sound = 13;
        break;
    case 0x60:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[96]));
        sound = 13;
        break;
    case 0x61:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[97]));
        sound = 13;
        break;
    case 0x62:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[98]));
        sound = 13;
        break;
    case 0x63:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[99]));
        sound = 13;
        break;
    case 0x64:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[100]));
        sound = 13;
        break;
    case 0x65:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[101]));
        sound = 12;
        break;
    case 0x66:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[102]));
        sound = 12;
        break;
    case 0x67:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[103]));
        sound = 12;
        break;
    case 0x68:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[104]));
        sound = 12;
        break;
    case 0x69:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[105]));
        sound = 12;
        break;
    case 0x6A:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[106]));
        sound = 12;
        break;
    case 0x6B:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[107]));
        sound = 12;
        break;
    case 0x6C:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[108]));
        sound = 12;
        break;
    case 0x6D:
        result = func_001499E0(self + 0x3E4, state, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[109]));
        sound = 8;
        break;
    case 0x6E:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[110]));
        sound = 8;
        break;
    case 0x6F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[111]));
        sound = 8;
        break;
    case 0x70:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[112]));
        sound = 8;
        break;
    case 0x71:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[113]));
        sound = 8;
        break;
    case 0x72:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[114]));
        sound = 8;
        break;
    case 0x73:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[115]));
        sound = 1;
        break;
    case 0x74:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[116]));
        sound = 1;
        break;
    case 0x75:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[117]));
        sound = 1;
        break;
    case 0x76:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[118]));
        sound = 1;
        break;
    case 0x77:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[119]));
        sound = 1;
        break;
    case 0x78:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[120]));
        sound = 1;
        break;
    case 0x79:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[121]));
        sound = 18;
        break;
    case 0x7A:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[122]));
        sound = 18;
        break;
    case 0x7B:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[123]));
        sound = 18;
        break;
    case 0x7C:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[124]));
        sound = 17;
        break;
    case 0x7D:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[125]));
        sound = 17;
        break;
    case 0x7E:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[126]));
        sound = 17;
        break;
    case 0x7F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[127]));
        sound = 17;
        break;
    case 0x80:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[128]));
        sound = 17;
        break;
    case 0x81:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[129]));
        sound = 17;
        break;
    case 0x82:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[130]));
        sound = 17;
        break;
    case 0x83:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[131]));
        sound = 17;
        break;
    case 0x84:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[132]));
        sound = 18;
        break;
    case 0x85:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[133]));
        sound = 18;
        break;
    case 0x86:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[134]));
        sound = 18;
        break;
    case 0x87:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[135]));
        sound = 18;
        break;
    case 0x88:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[136]));
        sound = 18;
        break;
    case 0x89:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[137]));
        sound = 18;
        break;
    case 0x8A:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[138]));
        sound = 5;
        break;
    case 0x8B:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[139]));
        sound = 5;
        break;
    case 0x8C:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[140]));
        sound = 5;
        break;
    case 0x8D:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[141]));
        sound = 5;
        break;
    case 0x8E:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[142]));
        sound = 5;
        break;
    case 0x8F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[143]));
        sound = 5;
        break;
    case 0x90:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[144]));
        sound = 5;
        break;
    case 0x91:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[145]));
        sound = 5;
        break;
    case 0x92:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[146]));
        sound = 5;
        break;
    case 0x93:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[147]));
        sound = 5;
        break;
    case 0x94:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[148]));
        sound = 10;
        break;
    case 0x95:
        result = func_00149D28(self + 0x3F4, state, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[149]));
        sound = 10;
        break;
    case 0x96:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[150]));
        sound = 10;
        break;
    case 0x97:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[151]));
        sound = 10;
        break;
    case 0x98:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[152]));
        sound = 11;
        break;
    case 0x99:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[153]));
        sound = 11;
        break;
    case 0x9A:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[154]));
        sound = 11;
        break;
    case 0x9B:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[155]));
        sound = 11;
        break;
    case 0x9C:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[156]));
        sound = 11;
        break;
    case 0x9D:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[157]));
        sound = 11;
        break;
    case 0x9E:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[158]));
        sound = 11;
        break;
    case 0x9F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[159]));
        sound = 11;
        break;
    case 0xA0:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[160]));
        sound = 10;
        break;
    case 0xA1:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[161]));
        sound = 10;
        break;
    case 0xA2:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[162]));
        sound = 10;
        break;
    case 0xA3:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[163]));
        sound = 10;
        break;
    case 0xA4:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[164]));
        sound = 10;
        break;
    case 0xA5:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[165]));
        sound = 10;
        break;
    case 0xA6:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[166]));
        sound = 10;
        break;
    case 0xA7:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[167]));
        sound = 10;
        break;
    case 0xA8:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[168]));
        sound = 10;
        break;
    case 0xA9:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[169]));
        sound = 10;
        break;
    case 0xAA:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[170]));
        sound = 10;
        break;
    case 0xAB:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[171]));
        sound = 10;
        break;
    case 0xAC:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[172]));
        sound = 10;
        break;
    case 0xAD:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[173]));
        sound = 10;
        break;
    case 0xAE:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[174]));
        sound = 12;
        break;
    case 0xAF:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[175]));
        sound = 12;
        break;
    case 0xB0:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[176]));
        sound = 12;
        break;
    case 0xB1:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[177]));
        sound = 12;
        break;
    case 0xB2:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[178]));
        sound = 12;
        break;
    case 0xB3:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[179]));
        sound = 12;
        break;
    case 0xB4:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[180]));
        sound = 12;
        break;
    case 0xB5:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[181]));
        sound = 12;
        break;
    case 0xB6:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[182]));
        sound = 12;
        break;
    case 0xB7:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[183]));
        sound = 12;
        break;
    case 0xB8:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[184]));
        sound = 15;
        break;
    case 0xB9:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[185]));
        sound = 15;
        break;
    case 0xBA:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[186]));
        sound = 15;
        break;
    case 0xBB:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[187]));
        sound = 15;
        break;
    case 0xBC:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[188]));
        sound = 15;
        break;
    case 0xBD:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[189]));
        sound = 15;
        break;
    case 0xBE:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[190]));
        sound = 15;
        break;
    case 0xBF:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[191]));
        sound = 15;
        break;
    case 0xC0:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[192]));
        sound = 15;
        break;
    case 0xC1:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[193]));
        sound = 15;
        break;
    case 0xC2:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[194]));
        sound = 15;
        break;
    case 0xC3:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[195]));
        sound = 15;
        break;
    case 0xC4:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[196]));
        sound = 15;
        break;
    case 0xC5:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[197]));
        sound = 15;
        break;
    case 0xC6:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[198]));
        sound = 15;
        break;
    case 0xC7:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[199]));
        sound = 15;
        break;
    case 0xC8:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[200]));
        sound = 15;
        break;
    case 0xC9:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[201]));
        sound = 15;
        break;
    case 0xCA:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[202]));
        sound = 15;
        break;
    case 0xCB:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[203]));
        sound = 15;
        break;
    case 0xCC:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[204]));
        sound = 15;
        break;
    case 0xCD:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[205]));
        sound = 15;
        break;
    case 0xCE:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[206]));
        sound = 15;
        break;
    case 0xCF:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[207]));
        sound = 15;
        break;
    case 0xD0:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[208]));
        sound = 15;
        break;
    case 0xD1:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[209]));
        sound = 15;
        break;
    case 0xD2:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[210]));
        sound = 16;
        break;
    case 0xD3:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[211]));
        sound = 16;
        break;
    case 0xD4:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[212]));
        sound = 16;
        break;
    case 0xD5:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[213]));
        sound = 16;
        break;
    case 0xD6:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[214]));
        sound = 16;
        break;
    case 0xD7:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[215]));
        sound = 16;
        break;
    case 0xD8:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[216]));
        sound = 16;
        break;
    case 0xD9:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[217]));
        sound = 16;
        break;
    case 0xDA:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[218]));
        sound = 16;
        break;
    case 0xDB:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[219]));
        sound = 16;
        break;
    case 0xDC:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[220]));
        sound = 16;
        break;
    case 0xDD:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[221]));
        sound = 16;
        break;
    case 0xDE:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[222]));
        sound = 16;
        break;
    case 0xDF:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[223]));
        sound = 16;
        break;
    case 0xE0:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[224]));
        sound = 16;
        break;
    case 0xE1:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[225]));
        sound = 16;
        break;
    case 0xE2:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[226]));
        sound = 16;
        break;
    case 0xE3:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[227]));
        sound = 16;
        break;
    case 0xE4:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[228]));
        sound = 16;
        break;
    case 0xE5:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[229]));
        sound = 16;
        break;
    case 0xE6:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[230]));
        sound = 16;
        break;
    case 0xE7:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[231]));
        sound = 16;
        break;
    case 0xE8:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[232]));
        sound = 16;
        break;
    case 0xE9:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[233]));
        sound = 16;
        break;
    case 0xEA:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[234]));
        sound = 16;
        break;
    case 0xEB:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[235]));
        sound = 16;
        break;
    case 0xEC:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[236]));
        sound = 3;
        break;
    case 0xED:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[237]));
        sound = 3;
        break;
    case 0xEE:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[238]));
        sound = 3;
        break;
    case 0xEF:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[239]));
        sound = 3;
        break;
    case 0xF0:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[240]));
        sound = 3;
        break;
    case 0xF1:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[241]));
        sound = 3;
        break;
    case 0xF2:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[242]));
        sound = 3;
        break;
    case 0xF3:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[243]));
        sound = 3;
        break;
    case 0xF4:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[244]));
        sound = 3;
        break;
    case 0xF5:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[245]));
        sound = 3;
        break;
    case 0xF6:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[246]));
        sound = 3;
        break;
    case 0xF7:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[247]));
        sound = 3;
        break;
    case 0xF8:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[248]));
        sound = 3;
        break;
    case 0xF9:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[249]));
        sound = 3;
        break;
    case 0xFA:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[250]));
        sound = 3;
        break;
    case 0xFB:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[251]));
        sound = 3;
        break;
    case 0xFC:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[252]));
        sound = 3;
        break;
    case 0xFD:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[253]));
        sound = 3;
        break;
    case 0xFE:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[254]));
        sound = 3;
        break;
    case 0xFF:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[255]));
        sound = 3;
        break;
    case 0x100:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[256]));
        sound = 3;
        break;
    case 0x101:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[257]));
        sound = 3;
        break;
    case 0x102:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[258]));
        sound = 3;
        break;
    case 0x103:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[259]));
        sound = 3;
        break;
    case 0x104:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[260]));
        sound = 3;
        break;
    case 0x105:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[261]));
        sound = 3;
        break;
    case 0x106:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[262]));
        sound = 3;
        break;
    case 0x107:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[263]));
        sound = 3;
        break;
    case 0x108:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[264]));
        sound = 3;
        break;
    case 0x109:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[265]));
        sound = 3;
        break;
    case 0x10A:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[266]));
        sound = 3;
        break;
    case 0x10B:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[267]));
        sound = 3;
        break;
    case 0x10C:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[268]));
        sound = 3;
        break;
    case 0x10D:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[269]));
        sound = 3;
        break;
    case 0x10E:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[270]));
        sound = 3;
        break;
    case 0x10F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[271]));
        sound = 3;
        break;
    case 0x110:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[272]));
        sound = 3;
        break;
    case 0x111:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[273]));
        sound = 3;
        break;
    case 0x112:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[274]));
        sound = 3;
        break;
    case 0x113:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[275]));
        sound = 3;
        break;
    case 0x114:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[276]));
        sound = 3;
        break;
    case 0x115:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[277]));
        sound = 14;
        break;
    case 0x116:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[278]));
        sound = 14;
        break;
    case 0x117:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[279]));
        sound = 14;
        break;
    case 0x118:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[280]));
        sound = 14;
        break;
    case 0x119:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[281]));
        sound = 14;
        break;
    case 0x11A:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[282]));
        sound = 14;
        break;
    case 0x11B:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[283]));
        sound = 14;
        break;
    case 0x11C:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[284]));
        sound = 14;
        break;
    case 0x11D:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[285]));
        sound = 14;
        break;
    case 0x11E:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[286]));
        sound = 14;
        break;
    case 0x11F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[287]));
        sound = 14;
        break;
    case 0x120:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[288]));
        sound = 14;
        break;
    case 0x121:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[289]));
        sound = 14;
        break;
    case 0x122:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[290]));
        sound = 14;
        break;
    case 0x123:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[291]));
        sound = 14;
        break;
    case 0x124:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[292]));
        sound = 14;
        break;
    case 0x125:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[293]));
        sound = 14;
        break;
    case 0x126:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[294]));
        sound = 14;
        break;
    case 0x127:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[295]));
        sound = 14;
        break;
    case 0x128:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[296]));
        sound = 14;
        break;
    case 0x129:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[297]));
        sound = 14;
        break;
    case 0x12A:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[298]));
        sound = 14;
        break;
    case 0x12B:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[299]));
        sound = 14;
        break;
    case 0x12C:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[300]));
        sound = 14;
        break;
    case 0x12D:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[301]));
        sound = 14;
        break;
    case 0x12E:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[302]));
        sound = 14;
        break;
    case 0x12F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[303]));
        sound = 14;
        break;
    case 0x130:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[304]));
        sound = 14;
        break;
    case 0x131:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[305]));
        sound = 14;
        break;
    case 0x132:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[306]));
        sound = 14;
        break;
    case 0x133:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[307]));
        sound = 14;
        break;
    case 0x134:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[308]));
        sound = 14;
        break;
    case 0x135:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[309]));
        sound = 14;
        break;
    case 0x136:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[310]));
        sound = 14;
        break;
    case 0x137:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[311]));
        sound = 14;
        break;
    case 0x138:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[312]));
        sound = 14;
        break;
    case 0x139:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[313]));
        sound = 14;
        break;
    case 0x13A:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[314]));
        sound = 14;
        break;
    case 0x13B:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[315]));
        sound = 14;
        break;
    case 0x13C:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[316]));
        sound = 14;
        break;
    case 0x13D:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[317]));
        sound = 14;
        break;
    case 0x13E:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[318]));
        sound = 14;
        break;
    case 0x13F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[319]));
        sound = 14;
        break;
    case 0x140:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[320]));
        sound = 14;
        break;
    case 0x141:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[321]));
        sound = 14;
        break;
    case 0x142:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[322]));
        sound = 14;
        break;
    case 0x143:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[323]));
        sound = 14;
        break;
    case 0x144:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[324]));
        sound = 14;
        break;
    case 0x145:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[325]));
        sound = 14;
        break;
    case 0x146:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[326]));
        sound = 14;
        break;
    case 0x147:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[327]));
        sound = 14;
        break;
    case 0x148:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[328]));
        sound = 14;
        break;
    case 0x149:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[329]));
        sound = 14;
        break;
    case 0x14A:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[330]));
        sound = 14;
        break;
    case 0x14B:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[331]));
        sound = 14;
        break;
    case 0x14C:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[332]));
        sound = 14;
        break;
    case 0x14D:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[333]));
        sound = 14;
        break;
    case 0x14E:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[334]));
        sound = 14;
        break;
    case 0x14F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[335]));
        sound = 14;
        break;
    case 0x150:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[336]));
        sound = 14;
        break;
    case 0x151:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[337]));
        sound = 14;
        break;
    case 0x152:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[338]));
        sound = 14;
        break;
    case 0x153:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[339]));
        sound = 14;
        break;
    case 0x154:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[340]));
        sound = 14;
        break;
    case 0x155:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[341]));
        sound = 14;
        break;
    case 0x156:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[342]));
        sound = 14;
        break;
    case 0x157:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[343]));
        sound = 14;
        break;
    case 0x158:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[344]));
        sound = 14;
        break;
    case 0x159:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[345]));
        sound = 14;
        break;
    case 0x15A:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[346]));
        sound = 14;
        break;
    case 0x15B:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[347]));
        sound = 14;
        break;
    case 0x15C:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[348]));
        sound = 14;
        break;
    case 0x15D:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[349]));
        sound = 14;
        break;
    case 0x15E:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[350]));
        sound = 14;
        break;
    case 0x15F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[351]));
        sound = 14;
        break;
    case 0x160:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[352]));
        sound = 14;
        break;
    case 0x161:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[353]));
        sound = 14;
        break;
    case 0x162:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[354]));
        sound = 14;
        break;
    case 0x163:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[355]));
        sound = 14;
        break;
    case 0x164:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[356]));
        sound = 14;
        break;
    case 0x165:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[357]));
        sound = 14;
        break;
    case 0x166:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[358]));
        sound = 14;
        break;
    case 0x167:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[359]));
        sound = 14;
        break;
    case 0x168:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[360]));
        sound = 14;
        break;
    case 0x169:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[361]));
        sound = 14;
        break;
    case 0x16A:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[362]));
        sound = 14;
        break;
    case 0x16B:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[363]));
        sound = 14;
        break;
    case 0x16C:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[364]));
        sound = 14;
        break;
    case 0x16D:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[365]));
        sound = 14;
        break;
    case 0x16E:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[366]));
        sound = 14;
        break;
    case 0x16F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[367]));
        sound = 14;
        break;
    case 0x170:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[368]));
        sound = 14;
        break;
    case 0x171:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[369]));
        sound = 14;
        break;
    case 0x172:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[370]));
        sound = 14;
        break;
    case 0x173:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[371]));
        sound = 14;
        break;
    case 0x174:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[372]));
        sound = 14;
        break;
    case 0x175:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[373]));
        sound = 14;
        break;
    case 0x176:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[374]));
        sound = 14;
        break;
    case 0x177:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[375]));
        sound = 14;
        break;
    case 0x178:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[376]));
        sound = 14;
        break;
    case 0x179:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[377]));
        sound = 14;
        break;
    case 0x17A:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[378]));
        sound = 14;
        break;
    case 0x17B:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[379]));
        sound = 14;
        break;
    case 0x17C:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[380]));
        sound = 14;
        break;
    case 0x17D:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[381]));
        sound = 14;
        break;
    case 0x17E:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[382]));
        sound = 14;
        break;
    case 0x17F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[383]));
        sound = 14;
        break;
    case 0x180:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[384]));
        sound = 14;
        break;
    case 0x181:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[385]));
        sound = 14;
        break;
    case 0x182:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[386]));
        sound = 14;
        break;
    case 0x183:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[387]));
        sound = 14;
        break;
    case 0x184:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[388]));
        sound = 14;
        break;
    case 0x185:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[389]));
        sound = 14;
        break;
    case 0x186:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[390]));
        sound = 14;
        break;
    case 0x187:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[391]));
        sound = 14;
        break;
    case 0x188:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[392]));
        sound = 14;
        break;
    case 0x189:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[393]));
        sound = 14;
        break;
    case 0x18A:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[394]));
        sound = 14;
        break;
    case 0x18B:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[395]));
        sound = 14;
        break;
    case 0x18C:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[396]));
        sound = 14;
        break;
    case 0x18D:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[397]));
        sound = 14;
        break;
    case 0x18E:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[398]));
        sound = 14;
        break;
    case 0x18F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[399]));
        sound = 14;
        break;
    case 0x190:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[400]));
        sound = 14;
        break;
    case 0x191:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[401]));
        sound = 14;
        break;
    case 0x192:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[402]));
        sound = 14;
        break;
    case 0x193:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[403]));
        sound = 14;
        break;
    case 0x194:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[404]));
        sound = 14;
        break;
    case 0x195:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[405]));
        sound = 14;
        break;
    case 0x196:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[406]));
        sound = 14;
        break;
    case 0x197:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[407]));
        sound = 14;
        break;
    case 0x198:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[408]));
        sound = 14;
        break;
    case 0x199:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[409]));
        sound = 14;
        break;
    case 0x19A:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[410]));
        sound = 14;
        break;
    case 0x19B:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[411]));
        sound = 14;
        break;
    case 0x19C:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[412]));
        sound = 14;
        break;
    case 0x19D:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[413]));
        sound = 14;
        break;
    case 0x19E:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[414]));
        sound = 14;
        break;
    case 0x19F:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[415]));
        sound = 14;
        break;
    case 0x1A0:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[416]));
        sound = 14;
        break;
    case 0x1A1:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[417]));
        sound = 14;
        break;
    case 0x1A2:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[418]));
        sound = 14;
        break;
    case 0x1A3:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[419]));
        sound = 14;
        break;
    case 0x1A4:
        result = func_00149DD0(self + 0x3F8, stateArg, reinterpret_cast<int>(&player->Unknown20), clip, arg, priority, reinterpret_cast<int>(&gRiderSequenceInfo[420]));
        sound = 14;
        break;
    }
    if (result == 0x1A6) {
        return 0x1A6;
    }
    gpBXAudio->OnAnimStarted(sound);
    player->Unknown08 = result;
    return result;
}
#endif

INCLUDE_ASM("ai/boarderanim", setClipHandlers);
#ifdef SKIP_ASM
// Gives a playing state its two handlers (objects inside the player), by its clip id.
extern "C" void setClipHandlers(cAnimPlayer* self, cBoarderSequence* state)
{
    char* base = reinterpret_cast<char*>(self);
    cUnknownAnimStarter* starter = reinterpret_cast<cUnknownAnimStarter*>(self);
    switch (state->Id) {
    case 0x0:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x40C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0x1:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x408);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x430);
        break;
    case 0x2:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x3:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x34:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(starter->handlerA());
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0x35:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x404);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x44C);
        break;
    case 0x36:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x37:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(starter->handlerB());
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0x38:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x39:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x3A:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x448);
        break;
    case 0x3B:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x448);
        break;
    case 0x3C:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x448);
        break;
    case 0x3D:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x448);
        break;
    case 0x3E:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x448);
        break;
    case 0x3F:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x448);
        break;
    case 0x40:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x448);
        break;
    case 0x41:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x448);
        break;
    case 0x42:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x448);
        break;
    case 0x43:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x448);
        break;
    case 0x44:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x448);
        break;
    case 0x45:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x448);
        break;
    case 0x46:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x414);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0x47:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0x48:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0x49:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0x4A:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0x4B:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0x4C:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0x4D:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0x4E:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0x4F:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0x50:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x51:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x400);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0x52:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x3FC);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0x53:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0x54:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0x55:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x43C);
        break;
    case 0x56:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x43C);
        break;
    case 0x57:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x43C);
        break;
    case 0x58:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x43C);
        break;
    case 0x59:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x43C);
        break;
    case 0x5A:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x43C);
        break;
    case 0x5B:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x43C);
        break;
    case 0x5C:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x43C);
        break;
    case 0x6D:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x6E:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x6F:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x424);
        break;
    case 0x70:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x71:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x72:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x73:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x74:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x75:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x76:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x77:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x78:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x7D:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x454);
        break;
    case 0x7E:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x450);
        break;
    case 0x7F:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x450);
        break;
    case 0x80:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x450);
        break;
    case 0x81:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x450);
        break;
    case 0x82:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x450);
        break;
    case 0x83:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x450);
        break;
    case 0x84:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x450);
        break;
    case 0x85:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x450);
        break;
    case 0x86:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x450);
        break;
    case 0x87:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x450);
        break;
    case 0x88:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x450);
        break;
    case 0x89:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x450);
        break;
    case 0x8A:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x8B:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x8C:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x8D:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x8E:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x8F:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x90:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x91:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x434);
        break;
    case 0x92:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x424);
        break;
    case 0x93:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x424);
        break;
    case 0x94:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x418);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0x95:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x418);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0x96:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x418);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0x97:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x418);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0xA0:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0xA1:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0xA2:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0xA3:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0xA4:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0xA5:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0xA6:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0xA7:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0xA8:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0xA9:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0xAA:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0xAB:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0xAC:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0xAD:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x420);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    case 0xAE:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x43C);
        break;
    case 0xAF:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x43C);
        break;
    case 0xB0:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x43C);
        break;
    case 0xB1:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x43C);
        break;
    case 0xB2:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x43C);
        break;
    case 0xB3:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x43C);
        break;
    case 0xB4:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x43C);
        break;
    case 0xB5:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x43C);
        break;
    case 0xB6:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x43C);
        break;
    case 0xB7:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x43C);
        break;
    case 0xB8:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xB9:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xBA:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xBB:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xBC:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xBD:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xBE:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xBF:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xC0:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xC1:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xC2:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xC3:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xC4:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xC5:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xC6:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xC7:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xC8:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xC9:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xCA:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xCB:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xCC:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xCD:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xCE:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xCF:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xD0:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xD1:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xD2:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xD3:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xD4:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xD5:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xD6:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xD7:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xD8:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xD9:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xDA:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xDB:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xDC:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xDD:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xDE:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xDF:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xE0:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xE1:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xE2:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xE3:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xE4:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xE5:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xE6:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xE7:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xE8:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xE9:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xEA:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0xEB:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x440);
        break;
    case 0x4:
    case 0x5:
    case 0x6:
    case 0x7:
    case 0x8:
    case 0x9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x5D:
    case 0x5E:
    case 0x5F:
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
    case 0x6B:
    case 0x6C:
    case 0x79:
    case 0x7A:
    case 0x7B:
    case 0x7C:
    case 0x98:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9C:
    case 0x9D:
    case 0x9E:
    case 0x9F:
    case 0xEC:
    case 0xED:
    case 0xEE:
    case 0xEF:
    case 0xF0:
    case 0xF1:
    case 0xF2:
    case 0xF3:
    case 0xF4:
    case 0xF5:
    case 0xF6:
    case 0xF7:
    case 0xF8:
    case 0xF9:
    case 0xFA:
    case 0xFB:
    case 0xFC:
    case 0xFD:
    case 0xFE:
    case 0xFF:
    case 0x100:
    case 0x101:
    case 0x102:
    case 0x103:
    case 0x104:
    case 0x105:
    case 0x106:
    case 0x107:
    case 0x108:
    case 0x109:
    case 0x10A:
    case 0x10B:
    case 0x10C:
    case 0x10D:
    case 0x10E:
    case 0x10F:
    case 0x110:
    case 0x111:
    case 0x112:
    case 0x113:
    case 0x114:
    case 0x115:
    case 0x116:
    case 0x117:
    case 0x118:
    case 0x119:
    case 0x11A:
    case 0x11B:
    case 0x11C:
    case 0x11D:
    case 0x11E:
    case 0x11F:
    case 0x120:
    case 0x121:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x125:
    case 0x126:
    case 0x127:
    case 0x128:
    case 0x129:
    case 0x12A:
    case 0x12B:
    case 0x12C:
    case 0x12D:
    case 0x12E:
    case 0x12F:
    case 0x130:
    case 0x131:
    case 0x132:
    case 0x133:
    case 0x134:
    case 0x135:
    case 0x136:
    case 0x137:
    case 0x138:
    case 0x139:
    case 0x13A:
    case 0x13B:
    case 0x13C:
    case 0x13D:
    case 0x13E:
    case 0x13F:
    case 0x140:
    case 0x141:
    case 0x142:
    case 0x143:
    case 0x144:
    case 0x145:
    case 0x146:
    case 0x147:
    case 0x148:
    case 0x149:
    case 0x14A:
    case 0x14B:
    case 0x14C:
    case 0x14D:
    case 0x14E:
    case 0x14F:
    case 0x150:
    case 0x151:
    case 0x152:
    case 0x153:
    case 0x154:
    case 0x155:
    case 0x156:
    case 0x157:
    case 0x158:
    case 0x159:
    case 0x15A:
    case 0x15B:
    case 0x15C:
    case 0x15D:
    case 0x15E:
    case 0x15F:
    case 0x160:
    case 0x161:
    case 0x162:
    case 0x163:
    case 0x164:
    case 0x165:
    case 0x166:
    case 0x167:
    case 0x168:
    case 0x169:
    case 0x16A:
    case 0x16B:
    case 0x16C:
    case 0x16D:
    case 0x16E:
    case 0x16F:
    case 0x170:
    case 0x171:
    case 0x172:
    case 0x173:
    case 0x174:
    case 0x175:
    case 0x176:
    case 0x177:
    case 0x178:
    case 0x179:
    case 0x17A:
    case 0x17B:
    case 0x17C:
    case 0x17D:
    case 0x17E:
    case 0x17F:
    case 0x180:
    case 0x181:
    case 0x182:
    case 0x183:
    case 0x184:
    case 0x185:
    case 0x186:
    case 0x187:
    case 0x188:
    case 0x189:
    case 0x18A:
    case 0x18B:
    case 0x18C:
    case 0x18D:
    case 0x18E:
    case 0x18F:
    case 0x190:
    case 0x191:
    case 0x192:
    case 0x193:
    case 0x194:
    case 0x195:
    case 0x196:
    case 0x197:
    case 0x198:
    case 0x199:
    case 0x19A:
    case 0x19B:
    case 0x19C:
    case 0x19D:
    case 0x19E:
    case 0x19F:
    case 0x1A0:
    case 0x1A1:
    case 0x1A2:
    case 0x1A3:
    case 0x1A4:
        state->Unknown238 = reinterpret_cast<cUnknownHandler*>(base + 0x41C);
        state->Unknown23C = reinterpret_cast<cUnknownHandler*>(base + 0x458);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", func_001503F8);
#ifdef SKIP_ASM
// 97.2%: differing rows checked against the assembly; register choice only.
extern "C" int func_001503F8(cAnimPlayer* self)
{
    return kPlayerClipCodes[gRiderSequenceInfo[self->Unknown08].Anim]
                     [*reinterpret_cast<int*>(self->Unknown1C + 0x344)];
}
#endif

INCLUDE_ASM("ai/boarderanim", getClipState__FP11cAnimPlayeri);
#ifdef SKIP_ASM
cBoarderSequence* getClipState(cAnimPlayer* self, int id)
{
    return self->Unknown20.getState(id);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00150460__FP11cAnimPlayer);
#ifdef SKIP_ASM
void func_00150460(cAnimPlayer* self)
{
    switch (*reinterpret_cast<int*>(self->Unknown1C + 0x16C)) {
    case 4:
        playBoarderClip(reinterpret_cast<int>(self), 0xAF, 0, 5);
        break;
    case 3:
        playBoarderClip(reinterpret_cast<int>(self), 0xAE, 0, 5);
        break;
    default:
        playBoarderClip(reinterpret_cast<int>(self), 0x52, 0, 5);
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", func_001504A8);
#ifdef SKIP_ASM
// 97.5%: differing rows checked against the assembly; register use differs.
extern "C" void func_001504A8(cAnimPlayer* player)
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
        playBoarderClip(reinterpret_cast<int>(player), clips[0][surface], 0, 5);
    } else if (__builtin_fabsf(angle) > 2.74889350f) {
        playBoarderClip(reinterpret_cast<int>(player), clips[1][surface], 0, 5);
    } else if (angle > 1.96349537f) {
        playBoarderClip(reinterpret_cast<int>(player), clips[2][surface], 0, 5);
    } else if (angle > 1.17809725f) {
        playBoarderClip(reinterpret_cast<int>(player), clips[3][surface], 0, 5);
    } else if (angle > 0.392699093f) {
        playBoarderClip(reinterpret_cast<int>(player), clips[4][surface], 0, 5);
    } else if (angle < -1.96349537f) {
        playBoarderClip(reinterpret_cast<int>(player), clips[5][surface], 0, 5);
    } else if (angle < -1.17809725f) {
        playBoarderClip(reinterpret_cast<int>(player), clips[6][surface], 0, 5);
    } else if (angle < -0.392699093f) {
        playBoarderClip(reinterpret_cast<int>(player), clips[7][surface], 0, 5);
    } else {
        playBoarderClip(reinterpret_cast<int>(player), clips[8][surface], 0, 5);
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00150848);
#ifdef SKIP_ASM
extern "C" void func_00150848(cAnimPlayer* player)
{
    switch (player->Unknown08) {
    case 0x49:
        playBoarderClip(reinterpret_cast<int>(player), 0x56, 0, 5);
        break;
    case 0x48:
        playBoarderClip(reinterpret_cast<int>(player), 0x55, 0, 5);
        break;
    case 0x4A:
        playBoarderClip(reinterpret_cast<int>(player), 0x57, 0, 5);
        break;
    case 0x4B:
        playBoarderClip(reinterpret_cast<int>(player), 0x58, 0, 5);
        break;
    case 0x4C:
        playBoarderClip(reinterpret_cast<int>(player), 0x59, 0, 5);
        break;
    case 0x4D:
        playBoarderClip(reinterpret_cast<int>(player), 0x5A, 0, 5);
        break;
    case 0x4E:
        playBoarderClip(reinterpret_cast<int>(player), 0x5B, 0, 5);
        break;
    case 0x4F:
        playBoarderClip(reinterpret_cast<int>(player), 0x5C, 0, 5);
        break;
    case 0xA8:
        playBoarderClip(reinterpret_cast<int>(player), 0xB0, 0, 5);
        break;
    case 0xA9:
        playBoarderClip(reinterpret_cast<int>(player), 0xB1, 0, 5);
        break;
    case 0xA6:
        playBoarderClip(reinterpret_cast<int>(player), 0xB2, 0, 5);
        break;
    case 0xA7:
        playBoarderClip(reinterpret_cast<int>(player), 0xB3, 0, 5);
        break;
    case 0xAC:
        playBoarderClip(reinterpret_cast<int>(player), 0xB4, 0, 5);
        break;
    case 0xAD:
        playBoarderClip(reinterpret_cast<int>(player), 0xB5, 0, 5);
        break;
    case 0xAA:
        playBoarderClip(reinterpret_cast<int>(player), 0xB6, 0, 5);
        break;
    case 0xAB:
        playBoarderClip(reinterpret_cast<int>(player), 0xB7, 0, 5);
        break;
    case 0xA2:
        playBoarderClip(reinterpret_cast<int>(player), 0x5C, 0, 5);
        break;
    case 0xA3:
        playBoarderClip(reinterpret_cast<int>(player), 0x5B, 0, 5);
        break;
    case 0xA4:
        playBoarderClip(reinterpret_cast<int>(player), 0x56, 0, 5);
        break;
    case 0xA5:
        playBoarderClip(reinterpret_cast<int>(player), 0x55, 0, 5);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00150A10);
#ifdef SKIP_ASM
extern "C" void func_00150A10(cAnimPlayer* player)
{
    int id = player->Unknown08;
    if (id == 0x56) {
        playBoarderClip(reinterpret_cast<int>(player), 0x66, 0, 5);
    } else if (id == 0x55) {
        playBoarderClip(reinterpret_cast<int>(player), 0x65, 0, 5);
    } else if (id == 0x57) {
        playBoarderClip(reinterpret_cast<int>(player), 0x67, 0, 5);
    } else if (id == 0x58) {
        playBoarderClip(reinterpret_cast<int>(player), 0x68, 0, 5);
    } else if (id == 0x59) {
        playBoarderClip(reinterpret_cast<int>(player), 0x69, 0, 5);
    } else if (id == 0x5A) {
        playBoarderClip(reinterpret_cast<int>(player), 0x6A, 0, 5);
    } else if (id == 0x5B) {
        playBoarderClip(reinterpret_cast<int>(player), 0x6B, 0, 5);
    } else if (id == 0x5C) {
        playBoarderClip(reinterpret_cast<int>(player), 0x6C, 0, 5);
    } else if (id == 0xB0) {
        playBoarderClip(reinterpret_cast<int>(player), 0x6C, 0, 5);
    } else if (id == 0xB1) {
        playBoarderClip(reinterpret_cast<int>(player), 0x6B, 0, 5);
    } else if (id == 0xB2) {
        playBoarderClip(reinterpret_cast<int>(player), 0x66, 0, 5);
    } else if (id == 0xB3) {
        playBoarderClip(reinterpret_cast<int>(player), 0x65, 0, 5);
    } else if (id == 0xB4) {
        playBoarderClip(reinterpret_cast<int>(player), 0x6C, 0, 5);
    } else if (id == 0xB5) {
        playBoarderClip(reinterpret_cast<int>(player), 0x6B, 0, 5);
    } else if (id == 0xB6) {
        playBoarderClip(reinterpret_cast<int>(player), 0x66, 0, 5);
    } else if (id == 0xB7) {
        playBoarderClip(reinterpret_cast<int>(player), 0x65, 0, 5);
    } else if (id == 0x5E) {
        playBoarderClip(reinterpret_cast<int>(player), 0x66, 0, 5);
    } else if (id == 0x5D) {
        playBoarderClip(reinterpret_cast<int>(player), 0x65, 0, 5);
    } else if (id == 0x5F) {
        playBoarderClip(reinterpret_cast<int>(player), 0x67, 0, 5);
    } else if (id == 0x60) {
        playBoarderClip(reinterpret_cast<int>(player), 0x68, 0, 5);
    } else if (id == 0x61) {
        playBoarderClip(reinterpret_cast<int>(player), 0x69, 0, 5);
    } else if (id == 0x62) {
        playBoarderClip(reinterpret_cast<int>(player), 0x6A, 0, 5);
    } else if (id == 0x63) {
        playBoarderClip(reinterpret_cast<int>(player), 0x6B, 0, 5);
    } else if (id == 0x64) {
        playBoarderClip(reinterpret_cast<int>(player), 0x6C, 0, 5);
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00150C60);
#ifdef SKIP_ASM
extern "C" void func_00150C60(cAnimPlayer* player)
{
    int id = player->Unknown08;
    player->Unknown10 = player->Unknown20.findState(id)->Unknown10;
    switch (id) {
    case 0xB8:
        playBoarderClip(reinterpret_cast<int>(player), 0xD2, 0, 5);
        break;
    case 0xB9:
        playBoarderClip(reinterpret_cast<int>(player), 0xD3, 0, 5);
        break;
    case 0xBA:
        playBoarderClip(reinterpret_cast<int>(player), 0xD4, 0, 5);
        break;
    case 0xBB:
        playBoarderClip(reinterpret_cast<int>(player), 0xD5, 0, 5);
        break;
    case 0xD1:
        playBoarderClip(reinterpret_cast<int>(player), 0xEB, 0, 5);
        break;
    case 0xBC:
        playBoarderClip(reinterpret_cast<int>(player), 0xD6, 0, 5);
        break;
    case 0xBD:
        playBoarderClip(reinterpret_cast<int>(player), 0xD7, 0, 5);
        break;
    case 0xBE:
        playBoarderClip(reinterpret_cast<int>(player), 0xD8, 0, 5);
        break;
    case 0xBF:
        playBoarderClip(reinterpret_cast<int>(player), 0xD9, 0, 5);
        break;
    case 0xC0:
        playBoarderClip(reinterpret_cast<int>(player), 0xDA, 0, 5);
        break;
    case 0xC1:
        playBoarderClip(reinterpret_cast<int>(player), 0xDB, 0, 5);
        break;
    case 0xC2:
        playBoarderClip(reinterpret_cast<int>(player), 0xDC, 0, 5);
        break;
    case 0xC3:
        playBoarderClip(reinterpret_cast<int>(player), 0xDD, 0, 5);
        break;
    case 0xC4:
        playBoarderClip(reinterpret_cast<int>(player), 0xDE, 0, 5);
        break;
    case 0xC5:
        playBoarderClip(reinterpret_cast<int>(player), 0xDF, 0, 5);
        break;
    case 0xC6:
        playBoarderClip(reinterpret_cast<int>(player), 0xE0, 0, 5);
        break;
    case 0xC7:
        playBoarderClip(reinterpret_cast<int>(player), 0xE1, 0, 5);
        break;
    case 0xC8:
        playBoarderClip(reinterpret_cast<int>(player), 0xE2, 0, 5);
        break;
    case 0xC9:
        playBoarderClip(reinterpret_cast<int>(player), 0xE3, 0, 5);
        break;
    case 0xCA:
        playBoarderClip(reinterpret_cast<int>(player), 0xE4, 0, 5);
        break;
    case 0xCB:
        playBoarderClip(reinterpret_cast<int>(player), 0xE5, 0, 5);
        break;
    case 0xCE:
        playBoarderClip(reinterpret_cast<int>(player), 0xE8, 0, 5);
        break;
    case 0xCC:
        playBoarderClip(reinterpret_cast<int>(player), 0xE6, 0, 5);
        break;
    case 0xCD:
        playBoarderClip(reinterpret_cast<int>(player), 0xE7, 0, 5);
        break;
    case 0xCF:
        playBoarderClip(reinterpret_cast<int>(player), 0xE9, 0, 5);
        break;
    case 0xD0:
        playBoarderClip(reinterpret_cast<int>(player), 0xEA, 0, 5);
        break;
    }
    player->Unknown10 = 1.0f;
}
#endif

INCLUDE_ASM("ai/boarderanim", reset__11cAnimPlayer);
#ifdef SKIP_ASM
void cAnimPlayer::reset()
{
    reinterpret_cast<tUnknown1EAC20*>(&Unknown20)->removeAll();
    Unknown08 = 0x1A6;
    Unknown10 = 1.0f;
    *reinterpret_cast<unsigned int*>(&Unknown14) = 0xFFFFFFFFU;
    Unknown0C = 0;
    Unknown18 = 0;
}
#endif

INCLUDE_ASM("ai/boarderanim", getClipProgress__11cAnimPlayer);
#ifdef SKIP_ASM
float cAnimPlayer::getClipProgress()
{
    return getClipStateProgress(Unknown20.findState(Unknown08));
}
#endif

INCLUDE_ASM("ai/boarderanim", isAtClipStart__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isAtClipStart()
{
    return Unknown20.findState(Unknown08)->Frames[0] == 0.0f;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00150EE0__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::func_00150EE0()
{
    return Unknown20.findState(Unknown08)->words()[1] >> 1 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isClipFinished__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isClipFinished()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    return state->Frames[0] >= static_cast<float>(static_cast<int>(state->Anims[0]->Unknown08->Count) - 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00150F70);
#ifdef SKIP_ASM
// 92.7%: differing rows checked against the assembly; only the first case's branch is laid out the other way round.
extern "C" int func_00150F70(cAnimPlayer* self, int kind)
{
    switch (kind) {
    case 1: {
        cBoarderSequence* state = self->Unknown20.findState(self->Unknown08);
        return state ? (state->words()[1] >> 3) & 1 : 1;
    }
    case 2: {
        cBoarderSequence* state = self->Unknown20.findState(self->Unknown08);
        return state ? (state->words()[1] >> 4) & 1 : 1;
    }
    case 3: {
        cBoarderSequence* state = self->Unknown20.findState(self->Unknown08);
        return state ? (state->words()[1] >> 5) & 1 : 1;
    }
    case 4: {
        cBoarderSequence* state = self->Unknown20.findState(self->Unknown08);
        return state ? (state->words()[1] >> 6) & 1 : 1;
    }
    case 7: {
        cBoarderSequence* state = self->Unknown20.findState(self->Unknown08);
        return state ? (state->words()[1] >> 1) & 1 : 1;
    }
    case 5:
    case 6:
        return 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00151070);
#ifdef SKIP_ASM
// 92.7%: differing rows checked against the assembly; as func_00150F70.
extern "C" int func_00151070(cAnimPlayer* self, int kind)
{
    switch (kind) {
    case 1: {
        cBoarderSequence* state = self->Unknown20.findState(self->Unknown08);
        return state ? (state->words()[0] >> 3) & 1 : 1;
    }
    case 2: {
        cBoarderSequence* state = self->Unknown20.findState(self->Unknown08);
        return state ? (state->words()[0] >> 4) & 1 : 1;
    }
    case 3: {
        cBoarderSequence* state = self->Unknown20.findState(self->Unknown08);
        return state ? (state->words()[0] >> 5) & 1 : 1;
    }
    case 4: {
        cBoarderSequence* state = self->Unknown20.findState(self->Unknown08);
        return state ? (state->words()[0] >> 6) & 1 : 1;
    }
    case 7: {
        cBoarderSequence* state = self->Unknown20.findState(self->Unknown08);
        return state ? (state->words()[0] >> 1) & 1 : 1;
    }
    case 5:
    case 6:
        return 0;
    }
    return 0;
}
#endif

#ifdef SKIP_ASM
struct tUnknown10E0F8 {
    void func_0010E0F8();
};
extern int D_002A8700[], D_002BBD98[] asm("_vt$14tUnknown1EAAF0"), D_002AE9C0[], D_002AEBC8[], D_002AEB08[], D_002AEA18[];
extern char D_002AC220[];
#endif

INCLUDE_ASM("ai/boarderanim", func_00151170);
#ifdef SKIP_ASM
// 94.3%: differing rows checked against the assembly; the order of the cases' code and one instruction in the
// vtables' set-up; agrees with retail when run (600 trials, 100% covered).
// The animation player's constructor (cAnimPlayer, cBoarderAnim in src/ai): the two clip lists, the reset, the
// vtables and the character's row.
extern "C" void* func_00151170(char* self, int character)
{
    *reinterpret_cast<int**>(self + 0x3D4) = D_002A8700;
    char* first = self + 0x20;
    *reinterpret_cast<int**>(first + 0x1D0) = D_002BBD98;
    for (int i = 0x15; i != -1; i--) {
    }
    reinterpret_cast<tUnknown1EAAF0*>(first)->tUnknown1EAAF0::func_001EADD0();
    char* second = first + 0x1D4;
    *reinterpret_cast<int**>(second + 0x1D0) = D_002BBD98;
    for (int j = 0x15; j != -1; j--) {
    }
    reinterpret_cast<tUnknown1EAAF0*>(second)->tUnknown1EAAF0::func_001EADD0();
    reinterpret_cast<tUnknown1EAC20*>(first)->initList();
    int* state = reinterpret_cast<int*>(first);
    state[0x3AC / 4] = 0;
    state[0x3A8 / 4] = 0;
    state[0x3B0 / 4] = reinterpret_cast<int>(D_002AC220);
    reinterpret_cast<tUnknown10E0F8*>(self)->func_0010E0F8();
    *reinterpret_cast<int**>(self + 0x3D4) = D_002AE9C0;
    *reinterpret_cast<int**>(self + 0x3DC) = D_002AEBC8;
    *reinterpret_cast<int**>(self + 0x3E0) = D_002AEB08;
    *reinterpret_cast<int**>(self + 0x3E4) = D_002AEA18;
    switch (character) {
    case 1:
    case 9:
        *reinterpret_cast<int*>(self + 0x3D8) = 1;
        break;
    case 5:
    case 13:
        *reinterpret_cast<int*>(self + 0x3D8) = 2;
        break;
    case 7:
    case 15:
        *reinterpret_cast<int*>(self + 0x3D8) = 0;
        break;
    default:
        *reinterpret_cast<int*>(self + 0x3D8) = -1;
        break;
    }
    return self;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_001512D8__14cUnknown151928P16tUnknownPointers);
#ifdef SKIP_ASM
void cUnknown151928::func_001512D8(tUnknownPointers* to)
{
    to->Unknown238 = &Unknown3E0;
    to->Unknown23C = &Unknown3E4;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_001512F0__FPv);
#ifdef SKIP_ASM
// Its callers pass only the player (an animation player, cBoarderAnim).
int func_001512F0(void* object)
{
    cBoarderAnim* player = static_cast<cBoarderAnim*>(object);
    cBoarderSequence* state = newBoarderClipState(player);
    state->Id = 0;
    player->func_00(state);
    int def[3];
    MEM_copy(def, D_002AEC68, sizeof(def));
    def[0] = kCharacterStateAnims[player->Unknown3D8].Unknown00[8];
    return func_00149E40(reinterpret_cast<int>(&player->Unknown3DC), reinterpret_cast<int>(state),
                         reinterpret_cast<int>(&player->Unknown20), 0, 0, 0, reinterpret_cast<int>(def));
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00151390);
#ifdef SKIP_ASM
extern "C" int func_00151390(cBoarderAnim* self)
{
    cBoarderSequence* state = newBoarderClipState(self);
    state->Id = 1;
    self->func_00(state);
    int def[3];
    MEM_copy(def, D_002AEC68, sizeof(def));
    def[0] = kCharacterStateAnims[self->Unknown3D8].Unknown00[0];
    return func_00149E40(reinterpret_cast<int>(&self->Unknown3DC), reinterpret_cast<int>(state),
                         reinterpret_cast<int>(&self->Unknown20), 1, 0, 0, reinterpret_cast<int>(def));
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00151438);
#ifdef SKIP_ASM
extern "C" int func_00151438(cBoarderAnim* self)
{
    cBoarderSequence* state = newBoarderClipState(self);
    state->Id = 4;
    self->func_00(state);
    int def[3];
    MEM_copy(def, D_002AEC68, sizeof(def));
    def[0] = kCharacterStateAnims[self->Unknown3D8].Unknown00[2];
    return func_00149E40(reinterpret_cast<int>(&self->Unknown3DC), reinterpret_cast<int>(state),
                         reinterpret_cast<int>(&self->Unknown20), 4, 0, 0, reinterpret_cast<int>(def));
}
#endif

INCLUDE_ASM("ai/boarderanim", func_001514E0__FPv);
#ifdef SKIP_ASM
// Its callers pass only the player (an animation player, cBoarderAnim).
int func_001514E0(void* object)
{
    cBoarderAnim* player = static_cast<cBoarderAnim*>(object);
    cBoarderSequence* state = newBoarderClipState(player);
    state->Id = 1;
    player->func_00(state);
    int def[3];
    MEM_copy(def, D_002AEC68, sizeof(def));
    def[0] = kCharacterStateAnims[player->Unknown3D8].Unknown00[1];
    return func_00149E40(reinterpret_cast<int>(&player->Unknown3DC), reinterpret_cast<int>(state),
                         reinterpret_cast<int>(&player->Unknown20), 1, 0, 0, reinterpret_cast<int>(def));
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00151588);
#ifdef SKIP_ASM
extern "C" int func_00151588(cBoarderAnim* self)
{
    cBoarderSequence* state = newBoarderClipState(self);
    state->Id = 4;
    self->func_00(state);
    int def[3];
    MEM_copy(def, D_002AEC68, sizeof(def));
    def[0] = kCharacterStateAnims[self->Unknown3D8].Unknown00[3];
    return func_00149E40(reinterpret_cast<int>(&self->Unknown3DC), reinterpret_cast<int>(state),
                         reinterpret_cast<int>(&self->Unknown20), 4, 0, 0, reinterpret_cast<int>(def));
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00151630);
#ifdef SKIP_ASM
extern "C" int func_00151630(cBoarderAnim* self)
{
    cBoarderSequence* state = newBoarderClipState(self);
    state->Id = 6;
    self->func_00(state);
    int def[3];
    MEM_copy(def, D_002AEC68, sizeof(def));
    def[0] = kCharacterStateAnims[self->Unknown3D8].Unknown00[4];
    return func_00149E40(reinterpret_cast<int>(&self->Unknown3DC), reinterpret_cast<int>(state),
                         reinterpret_cast<int>(&self->Unknown20), 6, 0, 0, reinterpret_cast<int>(def));
}
#endif

INCLUDE_ASM("ai/boarderanim", func_001516D8);
#ifdef SKIP_ASM
extern "C" int func_001516D8(cBoarderAnim* self)
{
    cBoarderSequence* state = newBoarderClipState(self);
    state->Id = 7;
    self->func_00(state);
    int def[3];
    MEM_copy(def, D_002AEC68, sizeof(def));
    def[0] = kCharacterStateAnims[self->Unknown3D8].Unknown00[5];
    return func_00149E40(reinterpret_cast<int>(&self->Unknown3DC), reinterpret_cast<int>(state),
                         reinterpret_cast<int>(&self->Unknown20), 7, 0, 0, reinterpret_cast<int>(def));
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00151780);
#ifdef SKIP_ASM
extern "C" int func_00151780(cBoarderAnim* self)
{
    cBoarderSequence* state = newBoarderClipState(self);
    state->Id = 3;
    self->func_00(state);
    int def[3];
    MEM_copy(def, D_002AEC68, sizeof(def));
    def[0] = kCharacterStateAnims[self->Unknown3D8].Unknown00[7];
    return func_00149E40(reinterpret_cast<int>(&self->Unknown3DC), reinterpret_cast<int>(state),
                         reinterpret_cast<int>(&self->Unknown20), 3, 0, 0, reinterpret_cast<int>(def));
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00151828);
#ifdef SKIP_ASM
extern "C" int func_00151828(cBoarderAnim* self)
{
    cBoarderSequence* state = newBoarderClipState(self);
    state->Id = 8;
    self->func_00(state);
    int def[3];
    MEM_copy(def, D_002AEC68, sizeof(def));
    def[0] = kCharacterStateAnims[self->Unknown3D8].Unknown00[6];
    return func_00149E40(reinterpret_cast<int>(&self->Unknown3DC), reinterpret_cast<int>(state),
                         reinterpret_cast<int>(&self->Unknown20), 8, 0, 0, reinterpret_cast<int>(def));
}
#endif

INCLUDE_ASM("ai/boarderanim", _GLOBAL_$I$initClipState__Fiiiiiii);

INCLUDE_ASM("ai/boarderanim", func_00151928__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151928()
{
    return &Unknown3E0;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00151930__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151930()
{
    return &Unknown420;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00151938__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151938()
{
    return &Unknown41C;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00151940__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151940()
{
    return &Unknown418;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00151948__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151948()
{
    return &Unknown414;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00151950__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151950()
{
    return &Unknown410;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00151958__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151958()
{
    return &Unknown40C;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00151960__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151960()
{
    return &Unknown408;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00151968__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151968()
{
    return &Unknown404;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00151970__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151970()
{
    return &Unknown400;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00151978__14cUnknown151928);
#ifdef SKIP_ASM
int* cUnknown151928::func_00151978()
{
    return &Unknown3FC;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent14JustSet__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent14JustSet()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[0] >> 14 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent14Set__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent14Set()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[1] >> 14 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent13JustSet__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent13JustSet()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[0] >> 13 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent13Set__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent13Set()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[1] >> 13 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent12JustSet__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent12JustSet()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[0] >> 12 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent12Set__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent12Set()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[1] >> 12 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent11JustSet__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent11JustSet()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[0] >> 11 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent11Set__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent11Set()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[1] >> 11 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent10JustSet__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent10JustSet()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[0] >> 10 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent10Set__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent10Set()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[1] >> 10 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent9JustSet__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent9JustSet()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[0] >> 9 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent9Set__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent9Set()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[1] >> 9 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent8JustSet__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent8JustSet()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[0] >> 8 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent8Set__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent8Set()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[1] >> 8 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent7JustSet__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent7JustSet()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return (state->words()[0] & 0x80) != 0;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent7Set__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent7Set()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return (state->words()[1] & 0x80) != 0;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent6JustSet__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent6JustSet()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[0] >> 6 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent6Set__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent6Set()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[1] >> 6 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent5JustSet__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent5JustSet()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[0] >> 5 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent5Set__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent5Set()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[1] >> 5 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent4JustSet__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent4JustSet()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[0] >> 4 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent4Set__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent4Set()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[1] >> 4 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent3JustSet__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent3JustSet()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[0] >> 3 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent3Set__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent3Set()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[1] >> 3 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent2JustSet__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent2JustSet()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[0] >> 2 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent2Set__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent2Set()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[1] >> 2 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent1JustSet__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent1JustSet()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[0] >> 1 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent1Set__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent1Set()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[1] >> 1 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent0JustSet__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent0JustSet()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[0] & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent0Set__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent0Set()
{
    cBoarderSequence* state = Unknown20.findState(Unknown08);
    if (state == 0) {
        return 1;
    }
    return state->words()[1] & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory19__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory19()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0x13;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory18__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory18()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0x12;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory17__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory17()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0x11;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory16__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory16()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0x10;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory15__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory15()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0xF;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory14__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory14()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0xE;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory13__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory13()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0xD;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory12__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory12()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0xC;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory11__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory11()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0xB;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory10__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory10()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0xA;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory9__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory9()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0x9;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory8__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory8()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0x8;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory7__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory7()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0x7;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory6__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory6()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0x6;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory5__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory5()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0x5;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory4__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory4()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0x4;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory3__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory3()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0x3;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory2__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory2()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0x2;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory1__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory1()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0x1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory0__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory0()
{
    return gRiderSequenceInfo[Unknown08].AnimCategory == 0x0;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00152330__11cAnimPlayer);
#ifdef SKIP_ASM
void cAnimPlayer::func_00152330()
{
    reinterpret_cast<tUnknown1EAC20*>(&Unknown20)->removeAll();
    Unknown08 = 0x1A6;
    Unknown10 = 1.0f;
    Unknown14 = 0xFFFFFFFF;
    Unknown0C = 0;
    Unknown18 = 0;
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
tUnknownStartRow kCharacterStateAnims[3] = {
    { { 343, 344, 346, 347, 348, 349, 350, 345, 342 } }, { { 352, 353, 355, 356, 357, 358, 359, 354, 351 } },
    { { 361, 362, 364, 365, 366, 367, 368, 363, 360 } },
};

// What a clip's description starts as.
int D_002AEC68[3] = { 0, 19, 136 };
#endif

#ifdef SKIP_ASM
// Animation numbers, one row for each choice.
// The clips a choice picks from.
extern const int D_002AD6C0[3] = { 85, 86, 87 };
extern const int D_002AD6D0[2][3] = { { 117, 115, 114 }, { 118, 116, 114 } };
extern const int D_002AD6E8[3][2] = { { 108, 111 }, { 109, 112 }, { 110, 113 } };
extern const int D_002AD700[5] = { 121, 122, 123, 124, 125 };
extern const int D_002AD748[3][6] = {
    { 128, 127, 130, 129, 97, 98 },
    { 132, 131, 134, 133, 97, 98 },
    { 136, 135, 138, 137, 97, 98 },
};
#endif

#ifdef SKIP_ASM
// Animation numbers by surface.
extern const int D_002AD790[10][5] = {
    { 128, 128, 128, 143, 140 },
    { 105, 105, 105, 143, 140 },
    { 73, 73, 73, 168, 172 },
    { 70, 70, 70, 168, 172 },
    { 68, 68, 68, 165, 170 },
    { 69, 69, 69, 167, 171 },
    { 74, 74, 74, 167, 171 },
    { 71, 71, 71, 167, 171 },
    { 67, 67, 67, 166, 169 },
    { 72, 72, 72, 168, 172 },
};
#endif

#ifdef SKIP_ASM
// Animation numbers by surface.
extern const int D_002AD858[6][5] = {
    { 127, 146, 146, 145, 142 },
    { 129, 154, 154, 153, 151 },
    { 128, 146, 146, 144, 141 },
    { 130, 154, 154, 152, 150 },
    { 128, 146, 146, 148, 147 },
    { 130, 154, 154, 156, 155 },
};
#endif

#ifdef SKIP_ASM
// One description for each clip: {Anim, AnimCategory, Flags}.
const tRiderSequenceInfo gRiderSequenceInfo[421] = {
    { 58, 14, 0x81 },
    { 58, 14, 0x81 },
    { 57, 14, 0x80 },
    { 201, 14, 0x80 },
    { 203, 14, 0x60 },
    { 204, 14, 0x60 },
    { 205, 14, 0x60 },
    { 206, 14, 0x60 },
    { 207, 14, 0x60 },
    { 208, 14, 0x60 },
    { 209, 14, 0x60 },
    { 210, 14, 0x60 },
    { 211, 14, 0x60 },
    { 212, 14, 0x60 },
    { 202, 14, 0x68 },
    { 213, 14, 0x68 },
    { 214, 14, 0x60 },
    { 215, 14, 0x68 },
    { 216, 14, 0x68 },
    { 217, 14, 0x68 },
    { 218, 14, 0x68 },
    { 219, 14, 0x68 },
    { 220, 14, 0x68 },
    { 228, 14, 0x60 },
    { 229, 14, 0x60 },
    { 230, 14, 0x60 },
    { 231, 14, 0x60 },
    { 232, 14, 0x60 },
    { 233, 14, 0x60 },
    { 234, 14, 0x60 },
    { 235, 14, 0x60 },
    { 236, 14, 0x60 },
    { 237, 14, 0x60 },
    { 238, 14, 0x60 },
    { 239, 14, 0x60 },
    { 240, 14, 0x60 },
    { 241, 14, 0x60 },
    { 242, 14, 0x60 },
    { 243, 14, 0x60 },
    { 244, 14, 0x60 },
    { 245, 14, 0x60 },
    { 246, 14, 0x60 },
    { 247, 14, 0x60 },
    { 248, 14, 0x60 },
    { 249, 14, 0x60 },
    { 221, 14, 0x60 },
    { 222, 14, 0x60 },
    { 223, 14, 0x60 },
    { 224, 14, 0x60 },
    { 225, 14, 0x60 },
    { 226, 14, 0x60 },
    { 227, 14, 0x60 },
    { 106, 2, 0x101 },
    { 101, 2, 0x1 },
    { 102, 2, 0x0 },
    { 96, 2, 0x101 },
    { 103, 2, 0x0 },
    { 104, 2, 0x0 },
    { 108, 6, 0x100 },
    { 111, 6, 0x100 },
    { 117, 6, 0x100 },
    { 115, 6, 0x100 },
    { 114, 6, 0x100 },
    { 93, 6, 0x100 },
    { 95, 6, 0x100 },
    { 94, 6, 0x100 },
    { 119, 6, 0x100 },
    { 120, 6, 0x100 },
    { 121, 6, 0x100 },
    { 26, 6, 0x108 },
    { 68, 7, 0x81 },
    { 75, 7, 0x81 },
    { 76, 7, 0x81 },
    { 77, 7, 0x81 },
    { 78, 7, 0x81 },
    { 79, 7, 0x81 },
    { 80, 7, 0x81 },
    { 81, 7, 0x81 },
    { 83, 7, 0x81 },
    { 82, 7, 0x81 },
    { 84, 2, 0x80 },
    { 27, 0, 0x101 },
    { 66, 0, 0x101 },
    { 0, 0, 0x100 },
    { 25, 0, 0x0 },
    { 9, 12, 0x80 },
    { 10, 12, 0x80 },
    { 11, 12, 0x80 },
    { 12, 12, 0x80 },
    { 13, 12, 0x80 },
    { 14, 12, 0x80 },
    { 15, 12, 0x80 },
    { 16, 12, 0x80 },
    { 1, 13, 0x88 },
    { 2, 13, 0x88 },
    { 3, 13, 0x88 },
    { 4, 13, 0x88 },
    { 5, 13, 0x88 },
    { 6, 13, 0x88 },
    { 7, 13, 0x88 },
    { 8, 13, 0x88 },
    { 17, 12, 0xE0 },
    { 18, 12, 0xE0 },
    { 19, 12, 0xE0 },
    { 20, 12, 0xE0 },
    { 21, 12, 0xE0 },
    { 22, 12, 0xE0 },
    { 23, 12, 0xE0 },
    { 24, 12, 0xE0 },
    { 85, 8, 0x100 },
    { 88, 8, 0x100 },
    { 89, 8, 0x100 },
    { 90, 8, 0x100 },
    { 91, 8, 0x100 },
    { 92, 8, 0x100 },
    { 36, 1, 0x0 },
    { 35, 1, 0x0 },
    { 31, 1, 0x0 },
    { 32, 1, 0x0 },
    { 33, 1, 0x0 },
    { 34, 1, 0x0 },
    { 37, 18, 0x108 },
    { 39, 18, 0x108 },
    { 40, 18, 0x108 },
    { 38, 17, 0x108 },
    { 54, 17, 0x100 },
    { 41, 17, 0x100 },
    { 42, 17, 0x100 },
    { 43, 17, 0x100 },
    { 44, 17, 0x100 },
    { 45, 17, 0x100 },
    { 46, 17, 0x100 },
    { 47, 18, 0x100 },
    { 48, 18, 0x100 },
    { 49, 18, 0x100 },
    { 50, 18, 0x100 },
    { 51, 18, 0x100 },
    { 52, 18, 0x100 },
    { 53, 5, 0x0 },
    { 59, 5, 0x0 },
    { 60, 5, 0x0 },
    { 62, 5, 0x0 },
    { 63, 5, 0x0 },
    { 64, 5, 0x0 },
    { 55, 5, 0x100 },
    { 56, 5, 0x100 },
    { 61, 5, 0x0 },
    { 65, 5, 0x0 },
    { 146, 10, 0x9 },
    { 146, 10, 0x9 },
    { 143, 10, 0x1 },
    { 140, 10, 0x1 },
    { 193, 11, 0x60 },
    { 194, 11, 0x60 },
    { 195, 11, 0x60 },
    { 196, 11, 0x60 },
    { 197, 11, 0x60 },
    { 198, 11, 0x60 },
    { 199, 11, 0x60 },
    { 200, 11, 0x60 },
    { 178, 10, 0x81 },
    { 173, 10, 0x81 },
    { 161, 10, 0x81 },
    { 162, 10, 0x81 },
    { 163, 10, 0x81 },
    { 164, 10, 0x81 },
    { 174, 10, 0x81 },
    { 175, 10, 0x81 },
    { 176, 10, 0x81 },
    { 177, 10, 0x81 },
    { 179, 10, 0x81 },
    { 180, 10, 0x81 },
    { 181, 10, 0x81 },
    { 182, 10, 0x81 },
    { 192, 12, 0x80 },
    { 191, 12, 0x80 },
    { 183, 12, 0x80 },
    { 184, 12, 0x80 },
    { 185, 12, 0x80 },
    { 186, 12, 0x80 },
    { 187, 12, 0x80 },
    { 188, 12, 0x80 },
    { 189, 12, 0x80 },
    { 190, 12, 0x80 },
    { 290, 15, 0xF0 },
    { 291, 15, 0xF0 },
    { 292, 15, 0xF0 },
    { 293, 15, 0xF0 },
    { 294, 15, 0xF0 },
    { 295, 15, 0xF0 },
    { 296, 15, 0xF0 },
    { 297, 15, 0xF0 },
    { 298, 15, 0xF0 },
    { 299, 15, 0xF0 },
    { 300, 15, 0xF0 },
    { 302, 15, 0xF0 },
    { 303, 15, 0xF0 },
    { 301, 15, 0xF0 },
    { 304, 15, 0xF0 },
    { 305, 15, 0xF0 },
    { 306, 15, 0xF0 },
    { 307, 15, 0xF0 },
    { 308, 15, 0xF0 },
    { 309, 15, 0xF0 },
    { 310, 15, 0xF0 },
    { 311, 15, 0xF0 },
    { 312, 15, 0xF0 },
    { 313, 15, 0xF0 },
    { 314, 15, 0xF0 },
    { 315, 15, 0xF0 },
    { 316, 16, 0x70 },
    { 317, 16, 0x70 },
    { 318, 16, 0x70 },
    { 319, 16, 0x70 },
    { 320, 16, 0x70 },
    { 321, 16, 0x70 },
    { 322, 16, 0x70 },
    { 323, 16, 0x70 },
    { 324, 16, 0x70 },
    { 325, 16, 0x70 },
    { 326, 16, 0x70 },
    { 328, 16, 0x70 },
    { 329, 16, 0x70 },
    { 327, 16, 0x70 },
    { 330, 16, 0x70 },
    { 331, 16, 0x70 },
    { 332, 16, 0x70 },
    { 333, 16, 0x70 },
    { 334, 16, 0x70 },
    { 335, 16, 0x70 },
    { 336, 16, 0x70 },
    { 337, 16, 0x70 },
    { 338, 16, 0x70 },
    { 339, 16, 0x70 },
    { 340, 16, 0x70 },
    { 341, 16, 0x70 },
    { 126, 3, 0x100 },
    { 268, 3, 0x0 },
    { 269, 3, 0x8 },
    { 270, 3, 0x0 },
    { 271, 3, 0x8 },
    { 272, 3, 0x0 },
    { 273, 3, 0x8 },
    { 274, 3, 0x0 },
    { 275, 3, 0x8 },
    { 276, 3, 0x0 },
    { 277, 3, 0x8 },
    { 278, 3, 0x0 },
    { 279, 3, 0x8 },
    { 280, 3, 0x0 },
    { 281, 3, 0x8 },
    { 250, 3, 0x0 },
    { 251, 3, 0x8 },
    { 252, 3, 0x0 },
    { 253, 3, 0x8 },
    { 254, 3, 0x0 },
    { 255, 3, 0x8 },
    { 256, 3, 0x0 },
    { 257, 3, 0x8 },
    { 258, 3, 0x0 },
    { 259, 3, 0x8 },
    { 260, 3, 0x0 },
    { 261, 3, 0x8 },
    { 262, 3, 0x0 },
    { 263, 3, 0x8 },
    { 264, 3, 0x0 },
    { 265, 3, 0x8 },
    { 266, 3, 0x0 },
    { 267, 3, 0x8 },
    { 282, 3, 0x0 },
    { 283, 3, 0x8 },
    { 284, 3, 0x0 },
    { 285, 3, 0x8 },
    { 286, 3, 0x0 },
    { 287, 3, 0x8 },
    { 288, 3, 0x0 },
    { 289, 3, 0x8 },
    { 369, 14, 0x60 },
    { 370, 14, 0x60 },
    { 371, 14, 0x60 },
    { 372, 14, 0x68 },
    { 373, 14, 0x68 },
    { 374, 14, 0x68 },
    { 375, 14, 0x60 },
    { 376, 14, 0x60 },
    { 377, 14, 0x60 },
    { 378, 14, 0x60 },
    { 379, 14, 0x60 },
    { 380, 14, 0x60 },
    { 381, 14, 0x60 },
    { 382, 14, 0x60 },
    { 383, 14, 0x60 },
    { 384, 14, 0x60 },
    { 385, 14, 0x60 },
    { 387, 14, 0x60 },
    { 389, 14, 0x60 },
    { 386, 14, 0x68 },
    { 388, 14, 0x68 },
    { 390, 14, 0x68 },
    { 391, 14, 0x60 },
    { 392, 14, 0x60 },
    { 393, 14, 0x60 },
    { 394, 14, 0x60 },
    { 395, 14, 0x60 },
    { 396, 14, 0x60 },
    { 397, 14, 0x60 },
    { 398, 14, 0x60 },
    { 399, 14, 0x60 },
    { 400, 14, 0x60 },
    { 401, 14, 0x60 },
    { 402, 14, 0x60 },
    { 403, 14, 0x60 },
    { 404, 14, 0x68 },
    { 405, 14, 0x68 },
    { 406, 14, 0x68 },
    { 407, 14, 0x60 },
    { 408, 14, 0x60 },
    { 409, 14, 0x60 },
    { 410, 14, 0x60 },
    { 411, 14, 0x60 },
    { 412, 14, 0x60 },
    { 413, 14, 0x60 },
    { 414, 14, 0x60 },
    { 415, 14, 0x60 },
    { 416, 14, 0x60 },
    { 417, 14, 0x60 },
    { 418, 14, 0x60 },
    { 419, 14, 0x60 },
    { 420, 14, 0x68 },
    { 421, 14, 0x60 },
    { 422, 14, 0x60 },
    { 423, 14, 0x60 },
    { 424, 14, 0x60 },
    { 425, 14, 0x60 },
    { 426, 14, 0x60 },
    { 427, 14, 0x60 },
    { 428, 14, 0x60 },
    { 429, 14, 0x60 },
    { 430, 14, 0x60 },
    { 431, 14, 0x60 },
    { 432, 14, 0x60 },
    { 433, 14, 0x60 },
    { 434, 14, 0x68 },
    { 435, 14, 0x68 },
    { 436, 14, 0x68 },
    { 437, 14, 0x60 },
    { 438, 14, 0x60 },
    { 439, 14, 0x60 },
    { 440, 14, 0x60 },
    { 441, 14, 0x60 },
    { 442, 14, 0x60 },
    { 443, 14, 0x60 },
    { 444, 14, 0x60 },
    { 445, 14, 0x60 },
    { 446, 14, 0x60 },
    { 447, 14, 0x60 },
    { 448, 14, 0x60 },
    { 449, 14, 0x60 },
    { 450, 14, 0x68 },
    { 451, 14, 0x60 },
    { 452, 14, 0x60 },
    { 453, 14, 0x60 },
    { 454, 14, 0x60 },
    { 455, 14, 0x60 },
    { 456, 14, 0x60 },
    { 457, 14, 0x60 },
    { 458, 14, 0x60 },
    { 459, 14, 0x60 },
    { 460, 14, 0x60 },
    { 461, 14, 0x60 },
    { 462, 14, 0x60 },
    { 463, 14, 0x60 },
    { 464, 14, 0x68 },
    { 465, 14, 0x68 },
    { 466, 14, 0x68 },
    { 467, 14, 0x60 },
    { 468, 14, 0x60 },
    { 469, 14, 0x60 },
    { 470, 14, 0x60 },
    { 471, 14, 0x60 },
    { 472, 14, 0x60 },
    { 473, 14, 0x60 },
    { 474, 14, 0x60 },
    { 475, 14, 0x60 },
    { 476, 14, 0x60 },
    { 477, 14, 0x60 },
    { 478, 14, 0x60 },
    { 479, 14, 0x60 },
    { 480, 14, 0x68 },
    { 481, 14, 0x68 },
    { 482, 14, 0x68 },
    { 483, 14, 0x60 },
    { 484, 14, 0x60 },
    { 485, 14, 0x60 },
    { 486, 14, 0x60 },
    { 487, 14, 0x60 },
    { 488, 14, 0x60 },
    { 489, 14, 0x60 },
    { 490, 14, 0x60 },
    { 491, 14, 0x60 },
    { 492, 14, 0x60 },
    { 493, 14, 0x0 },
    { 494, 14, 0x0 },
    { 495, 14, 0x0 },
    { 496, 14, 0x0 },
    { 497, 14, 0x0 },
    { 498, 14, 0x0 },
    { 499, 14, 0x0 },
    { 500, 14, 0x0 },
    { 501, 14, 0x0 },
    { 502, 14, 0x0 },
    { 503, 14, 0x0 },
    { 504, 14, 0x0 },
    { 505, 14, 0x0 },
    { 506, 14, 0x0 },
    { 507, 14, 0x0 },
    { 508, 14, 0x0 },
    { 509, 14, 0x0 },
    { 510, 14, 0x0 },
    { 511, 14, 0x0 },
    { 512, 14, 0x0 },
};
#endif
