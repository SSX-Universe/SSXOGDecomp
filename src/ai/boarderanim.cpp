// Descriptive file name (the real one isn't known): what drives the riders' animations.
#include "common.h"
#ifdef SKIP_ASM
#include "animation/animbank.h"
#include "ai/boarderanim.h"
#include "bx/bxobjnode.h"
#include "math/vector.h"
#include "bxassert.h"
#include "math/eamath.h"
#include "math/matrix3.h"
#include "sound/bxaudio.h"

extern cBXAudio* gpBXAudio; // the sound system object
#include "ui/overlaycolours.h"

// Per character: the animation of each of the states.
struct tUnknownStartRow {
    /* 0x00 */ int Unknown00[9];
};
extern tUnknownStartRow kCharacterStateAnims[];
extern tRiderSequenceInfo D_002AEC68; // what a hair sequence's description starts as

extern "C" void crossFadeClipState(cSkelSequenceList* list, cBoarderSequence* state, int frames);
extern "C" int getMinFramesLeft(cSkelSequenceList* list);
extern "C" int getClipStateFramesLeft(cBoarderSequence* state);
extern "C" void fadeInClipState(cBoarderSequence* state, int frames);
extern const int D_002AD6C0[];
extern const int D_002AD6D0[][3];
extern const int D_002AD6E8[][2];
extern const int D_002AD700[];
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
extern "C" void setStateClip(cBoarderSequence* state, int layer, int clip);
extern "C" void advanceClipState(cBoarderSequence* state, float weight);
extern "C" void writeClipStates(void* states, cBxReplayFrame* frame);
extern "C" void readClipStates(void* states, cBxReplayFrame* frame);
unsigned int _AIrand(); // a random number

extern tJointAngles gBlendJointAngles[];

// A clip as the pose blend reads it: its layers' frames follow the header pointer.
class tUnknownClipEntries : public cUnknownClip {
public:
    /* 0x0C */ cUnknownClip* Entries[1];
};

// The rider's model object (_Unknown/tu_001EC068): its two methods that bracket the posing.
class tUnknown1EE3E8 {
public:
    void resetPoses();
    void applyPoseBlends();

    struct tJoint {
        char Unknown000[0x250];
    };
    /* 0x0000 */ char Unknown0000[0x3E30];
    /* 0x3E30 */ tJoint Joints[17];
    /* 0x6580 */ char Unknown6580[0x65CC - 0x6580];
};

// One of the rider's values that eases towards a target (ai/boarderstate.h's tBoarderValue).
struct tRiderValue {
    /* 0x0 */ float X;
    /* 0x4 */ float Y; // the rate
    /* 0x8 */ float Z; // the target
    void clear()
    {
        Z = 0.0f;
        X = 0.0f;
        Y = 0.0f;
    }
};

// The members of the rider (cBoarder) that the animation code reads, named as ai/boarderstate.h names them.
class cUnknownRider {
public:
    /* 0x0000 */ char Unknown0000[0x144];
    /* 0x0144 */ int IsRidingFakie;
    /* 0x0148 */ char Unknown0148[0x16C - 0x148];
    /* 0x016C */ int RailslideMode;
    /* 0x0170 */ char Unknown0170[0x180 - 0x170];
    /* 0x0180 */ tRiderValue AirCycle;
    /* 0x018C */ tRiderValue Brake;
    /* 0x0198 */ tRiderValue Crouch;
    /* 0x01A4 */ tRiderValue Lean;
    /* 0x01B0 */ tRiderValue PrewindSpin;
    /* 0x01BC */ tRiderValue PrewindFlip;
    /* 0x01C8 */ tRiderValue GateRock;
    /* 0x01D4 */ char Unknown01D4[0x1E0 - 0x1D4];
    /* 0x01E0 */ tRiderValue BoostPulse;
    /* 0x01EC */ tRiderValue BoostPulseHold;
    /* 0x01F8 */ char Unknown01F8[0x344 - 0x1F8];
    /* 0x0344 */ int BoardKind;
    /* 0x0348 */ char Unknown0348[0x6CC - 0x348];
    /* 0x06CC */ tUnknown1EE3E8 Model;
    /* 0x6C98 */ int JointMap[(0x6CF4 - 0x6C98) / 4]; // descriptive name
    /* 0x6CF4 */ cRiderAnim* Anim;
};


extern "C" void addAnimToPose(void* joint, cBoarderSequence* state);

// What updateBoarderPose hands the pose blend: a state and its layers' clips.
struct tPoseBlend {
    /* 0x00 */ cBoarderSequence* State;
    /* 0x04 */ cBoarderSequence* Previous;
    /* 0x08 */ cBoarderSequence* Next;
    /* 0x0C */ int Count;
    /* 0x10 */ cUnknownClip* Entries[3];
};

extern "C" void sampleClipFrame(cUnknownClip* state, float time, char** frameOut, char** rootOut, char** extraOut);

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

INCLUDE_ASM("ai/boarderanim", initSequence__14cSequenceStartP16cBoarderSequenceP17cSkelSequenceListiiiPC18tRiderSequenceInfo);
#ifdef SKIP_ASM
// 88.3%: differing rows checked against the assembly; register use differs.
int cSequenceStart::initSequence(cBoarderSequence* state, cSkelSequenceList* list, int id, int offset, int start,
                                 const tRiderSequenceInfo* desc)
{
    state->HasExpireRule = 1;
    state->Id = id;
    state->Unknown28 = 1;
    state->Category = desc->AnimCategory;
    setStateClip(state, 0, desc->Anim);
    state->Count = 1;
    state->Variant = 0;
    if (desc->Flags & 1) {
        state->HasUpdateRule = 1;
    }
    if (desc->Flags & 8) {
        state->IsLooping = 1;
    }
    cAnimPlayer* player = state->Rider->Anim;
    state->IsFlipped = player->IsFlipped;
    state->HeadingOffset = player->HeadingOffset;
    state->GraftingMask = player->GraftingMask;
    int frame = 0;
    switch (start) {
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
    float first = static_cast<float>(frame + offset);
    if (first < 0.0f) {
        state->Frames[0] = 0.0f;
    } else {
        state->Frames[0] = first;
    }
    state->FrameRateFactor = player->FrameRateFactor;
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
    return id;
}
#endif

INCLUDE_ASM("ai/boarderanim", addSequence__14cSequenceStartP16cBoarderSequenceP17cSkelSequenceListiPC18tRiderSequenceInfoi);
#ifdef SKIP_ASM
int cSequenceStart::addSequence(cBoarderSequence* state, cSkelSequenceList* list, int id,
                                const tRiderSequenceInfo* desc, int one)
{
    int frames = 0;
    if (desc->AnimCategory == 6) {
        crossFadeClipState(list, state, 0);
        int left = getClipStateFramesLeft(state);
        state->Weight = 0.0f;
        fadeInClipState(state, left);
        return id;
    }
    switch (desc->Flags >> 7 & 3) {
    case 0:
        list->ring()->removeAll();
        break;
    case 2:
        list->clearAllExpired();
        frames = getClipStateFramesLeft(state);
        ASSERT(frames);
        state->Weight = 0.0f;
        break;
    case 1:
        if (getMinFramesLeft(list) < 0) {
            state->release();
            return 0x1A6;
        }
        list->clearAllExpired();
        frames = getClipStateFramesLeft(state);
        if (frames < 0) {
            list->ring()->removeAll();
            crossFadeClipState(list, state, 0);
            return id;
        }
        state->Weight = 0.0f;
        break;
    }
    if (one) {
        cBoarderSequence* previous = list->findState(state->Id);
        if (previous && desc->AnimCategory != 0xF) {
            list->fadeOutAll(3);
            fadeInClipState(previous, 3);
            state->release();
        } else {
            crossFadeClipState(list, state, frames);
        }
    }
    return id;
}
#endif

INCLUDE_ASM("ai/boarderanim", start__11cStartAnim0P16cBoarderSequenceP17cSkelSequenceListiiiPC18tRiderSequenceInfo);
#ifdef SKIP_ASM
int cStartAnim0::start(cBoarderSequence* state, cSkelSequenceList* list, int id, int offset, int start,
                       const tRiderSequenceInfo* desc)
{
    initSequence(state, list, id, offset, start, desc);
    return addSequence(state, list, id, desc, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", start__12cStartCruiseP16cBoarderSequenceP17cSkelSequenceListiiiPC18tRiderSequenceInfo);
#ifdef SKIP_ASM
int cStartCruise::start(cBoarderSequence* state, cSkelSequenceList* list, int id, int offset, int start,
                        const tRiderSequenceInfo* desc)
{
    initSequence(state, list, id, offset, start, desc);
    return addSequence(state, list, id, desc, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", start__15cStartFromFrameP16cBoarderSequenceP17cSkelSequenceListiiiPC18tRiderSequenceInfo);
#ifdef SKIP_ASM
int cStartFromFrame::start(cBoarderSequence* state, cSkelSequenceList* list, int id, int offset, int start,
                           const tRiderSequenceInfo* desc)
{
    float frame = 0.0f;
    cBoarderSequence* current = list->findState(0);
    if (current) {
        frame = current->Frames[0];
        list->ring()->removeNode(current->ring());
    }
    initSequence(state, list, id, offset, start, desc);
    setStateClip(state, 0, 0x3A);
    state->Count = 1;
    if (frame < 0.0f) {
        state->Frames[0] = 0.0f;
    } else {
        state->Frames[0] = frame;
    }
    return addSequence(state, list, id, desc, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", start__15cStartRandomOf3P16cBoarderSequenceP17cSkelSequenceListiiiPC18tRiderSequenceInfo);
#ifdef SKIP_ASM
int cStartRandomOf3::start(cBoarderSequence* state, cSkelSequenceList* list, int id, int offset, int start,
                           const tRiderSequenceInfo* desc)
{
    initSequence(state, list, id, offset, start, desc);
    int choice = _AIrand() % 3;
    state->Variant = choice;
    setStateClip(state, 0, D_002AD6C0[choice]);
    return addSequence(state, list, id, desc, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", start__16cStartRandom2By3P16cBoarderSequenceP17cSkelSequenceListiiiPC18tRiderSequenceInfo);
#ifdef SKIP_ASM
int cStartRandom2By3::start(cBoarderSequence* state, cSkelSequenceList* list, int id, int offset, int start,
                            const tRiderSequenceInfo* desc)
{
    initSequence(state, list, id, offset, start, desc);
    int choice = state->Variant = _AIrand() % 2;
    if (id == 0x3C) {
        setStateClip(state, 0, D_002AD6D0[choice][0]);
    } else if (id == 0x3D) {
        setStateClip(state, 0, D_002AD6D0[choice][1]);
    } else {
        setStateClip(state, 0, D_002AD6D0[choice][2]);
    }
    return addSequence(state, list, id, desc, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", start__16cStartRandom3By2P16cBoarderSequenceP17cSkelSequenceListiiiPC18tRiderSequenceInfo);
#ifdef SKIP_ASM
int cStartRandom3By2::start(cBoarderSequence* state, cSkelSequenceList* list, int id, int offset, int start,
                            const tRiderSequenceInfo* desc)
{
    initSequence(state, list, id, offset, start, desc);
    int choice = _AIrand() % 3;
    state->Variant = choice;
    if (id == 0x3A) {
        setStateClip(state, 0, D_002AD6E8[choice][0]);
    } else {
        setStateClip(state, 0, D_002AD6E8[choice][1]);
    }
    return addSequence(state, list, id, desc, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", start__15cStartRandomOf5P16cBoarderSequenceP17cSkelSequenceListiiiPC18tRiderSequenceInfo);
#ifdef SKIP_ASM
int cStartRandomOf5::start(cBoarderSequence* state, cSkelSequenceList* list, int id, int offset, int start,
                           const tRiderSequenceInfo* desc)
{
    initSequence(state, list, id, offset, start, desc);
    int choice = _AIrand() % 5;
    state->Variant = choice;
    setStateClip(state, 0, D_002AD700[choice]);
    return addSequence(state, list, id, desc, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", start__13cStartByBoardP16cBoarderSequenceP17cSkelSequenceListiiiPC18tRiderSequenceInfo);
#ifdef SKIP_ASM
int cStartByBoard::start(cBoarderSequence* state, cSkelSequenceList* list, int id, int offset, int start,
                         const tRiderSequenceInfo* desc)
{
    initSequence(state, list, id, offset, start, desc);
    if (state->Rider->BoardKind == 2) {
        setStateClip(state, 0, 0x95);
    } else {
        setStateClip(state, 0, 0x92);
    }
    return addSequence(state, list, id, desc, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", start__11cStartPlainP16cBoarderSequenceP17cSkelSequenceListiiiPC18tRiderSequenceInfo);
#ifdef SKIP_ASM
int cStartPlain::start(cBoarderSequence* state, cSkelSequenceList* list, int id, int offset, int start,
                       const tRiderSequenceInfo* desc)
{
    initSequence(state, list, id, offset, start, desc);
    return addSequence(state, list, id, desc, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", start__10cStartHairP16cBoarderSequenceP17cSkelSequenceListiiiPC18tRiderSequenceInfo);
#ifdef SKIP_ASM
int cStartHair::start(cBoarderSequence* state, cSkelSequenceList* list, int id, int offset, int start,
                      const tRiderSequenceInfo* desc)
{
    initSequence(state, list, id, offset, start, desc);
    return addSequence(state, list, id, desc, 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", update__15cUpdateAirCycleP16cBoarderSequence);
#ifdef SKIP_ASM
void cUpdateAirCycle::update(cBoarderSequence* state)
{
    float amount = state->Rider->AirCycle.X;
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

INCLUDE_ASM("ai/boarderanim", update__16cUpdateAirAdjustP16cBoarderSequence);
#ifdef SKIP_ASM
// 97.0%: differing rows checked against the assembly; the two absolute values are worked out in another order.
void cUpdateAirAdjust::update(cBoarderSequence* state)
{
    cUnknownRider* rider = state->Rider;
    float x = rider->BoostPulse.X;
    float y = rider->BoostPulseHold.X;
    float weight;
    float across;
    if (x == 0.0f && y == 0.0f) {
        weight = 1.0f;
        across = __builtin_fabsf(y);
    } else {
        across = __builtin_fabsf(y);
        ASSERT(this);
        weight = __builtin_fabsf(x) / (__builtin_fabsf(x) + across);
    }
    if (rider->IsRidingFakie != 0) {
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

INCLUDE_ASM("ai/boarderanim", update__13cUpdateSwitchP16cBoarderSequence);
#ifdef SKIP_ASM
void cUpdateSwitch::update(cBoarderSequence* state)
{
    float amount = state->Rider->Crouch.X;
    setStateClip(state, 0, 0x65);
    state->Count = 1;
    state->Weights[0] = 1.0f - amount;
    advanceClipState(state, 1.0f);
    setStateClip(state, 1, 0x8B);
    state->Weights[1] = amount;
    int count = state->Anims[1]->Unknown08->Count;
    float progress = getClipStateProgress(state);
    float frame = static_cast<float>(count - 1) * progress;
    if (frame < 0.0f) {
        state->Frames[1] = 0.0f;
    } else {
        state->Frames[1] = frame;
    }
    state->Count = 2;
}
#endif

INCLUDE_ASM("ai/boarderanim", update__11cUpdateTurnP16cBoarderSequence);
#ifdef SKIP_ASM
// 98.9%: differing rows checked against the assembly; the two absolute values and the blend are loaded in another
// order.
void cUpdateTurn::update(cBoarderSequence* state)
{
    cUnknownRider* rider = state->Rider;
    float x = rider->Lean.X;
    float y = rider->Brake.X;
    float across = __builtin_fabsf(x);
    float along = __builtin_fabsf(y);
    float blend = rider->Crouch.X;
    if (rider->IsRidingFakie != 0) {
        y = -y;
        x = -x;
    }
    float margin = -rider->Lean.Y * (1.0f / 60.0f);
    float target = rider->Lean.Z;
    float near;
    if (target + margin < x) {
        near = x - margin;
    } else if (x < target - margin) {
        near = x + margin;
    } else {
        near = target;
    }
    if (near * x < 0.0f) {
        state->Variant = _AIrand() % 3;
    }
    int choice = state->Variant;
    if (x == 0.0f && along == 0.0f) {
        state->Weights[0] = 1.0f - blend;
        state->Weights[1] = blend;
        state->Count = 2;
        setStateClip(state, 0, 0x6A);
        setStateClip(state, 1, 0x6B);
        state->IsLooping = 1;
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

INCLUDE_ASM("ai/boarderanim", update__17cUpdateTurnBoard2P16cBoarderSequence);
#ifdef SKIP_ASM
// 97.3%: differing rows checked against the assembly; load and store order differ.
void cUpdateTurnBoard2::update(cBoarderSequence* state)
{
    cUnknownRider* rider = state->Rider;
    float x = rider->Lean.X;
    float y = rider->Brake.X;
    float across = __builtin_fabsf(x);
    float along = __builtin_fabsf(y);
    float blend = rider->Crouch.X;
    if (rider->IsRidingFakie != 0) {
        y = -y;
        x = -x;
    }
    float margin = -rider->Lean.Y * (1.0f / 60.0f);
    float target = rider->Lean.Z;
    float near;
    if (target + margin < x) {
        near = x - margin;
    } else if (x < target - margin) {
        near = x + margin;
    } else {
        near = target;
    }
    if (near * x < 0.0f) {
        state->Variant = _AIrand() % 3;
    }
    int choice = state->Variant;
    if (x == 0.0f && along == 0.0f && (blend == 1.0f || blend == 0.0f)) {
        state->Weights[0] = 1.0f;
        if (blend == 0.0f) {
            setStateClip(state, 0, 0x6A);
        } else {
            setStateClip(state, 0, 0x6B);
        }
        state->IsLooping = 1;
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

INCLUDE_ASM("ai/boarderanim", update__17cUpdateNoneBoard2P16cBoarderSequence);
#ifdef SKIP_ASM
void cUpdateNoneBoard2::update(cBoarderSequence* state)
{
}
#endif

INCLUDE_ASM("ai/boarderanim", update__15cUpdateHoldMarkP16cBoarderSequence);
#ifdef SKIP_ASM
void cUpdateHoldMark::update(cBoarderSequence* state)
{
    advanceClipState(state, 1.0f);
    if (state->Anims[0]->Unknown08->Unknown10[1] < state->Frames[0]) {
        state->FrameRateFactor = 1.0f;
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", update__15cUpdateGateRockP16cBoarderSequence);
#ifdef SKIP_ASM
void cUpdateGateRock::update(cBoarderSequence* state)
{
    float frame = (1.0f - state->Rider->GateRock.X) *
                  static_cast<float>(state->Anims[0]->Unknown08->Unknown10[1] - 1);
    if (frame < 0.0f) {
        state->Frames[0] = 0.0f;
    } else {
        state->Frames[0] = frame;
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", update__13cUpdateCrouchP16cBoarderSequence);
#ifdef SKIP_ASM
void cUpdateCrouch::update(cBoarderSequence* state)
{
    float frame = state->Rider->Crouch.X *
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

INCLUDE_ASM("ai/boarderanim", update__14cUpdatePrewindP16cBoarderSequence);
#ifdef SKIP_ASM
// 91.0%: differing rows checked against the assembly; the frame slot is addressed from another base register and
// the counter steps a little later.
// Blends up to three of the clips for eight directions by the rider's stick.
void cUpdatePrewind::update(cBoarderSequence* state)
{
    cUnknownRider* rider = state->Rider;
    float x = rider->PrewindSpin.X;
    int surface = rider->RailslideMode;
    float blend = rider->Crouch.X;
    float y = rider->PrewindFlip.X;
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
    if (rider->IsRidingFakie != 0) {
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

INCLUDE_ASM("ai/boarderanim", update__11cUpdateRailP16cBoarderSequence);
#ifdef SKIP_ASM
// 97.5%: differing rows checked against the assembly; load and store order differ.
void cUpdateRail::update(cBoarderSequence* state)
{
    cUnknownRider* rider = state->Rider;
    int stance = rider->BoardKind;
    int surface = rider->RailslideMode;
    if (stance == 2 && surface == stance) {
        state->Weights[0] = 1.0f;
        setStateClip(state, 0, 0x95);
        state->Count = 1;
        state->IsLooping = 1;
        advanceClipState(state, 1.0f);
        return;
    }
    float x = rider->Lean.X;
    float across = __builtin_fabsf(x);
    state->Weights[0] = 1.0f - rider->Crouch.X;
    state->Weights[1] = rider->Crouch.X;
    state->Count = 2;
    if (across == 0.0f || surface == 1 || surface == 2) {
        setStateClip(state, 0, D_002AD858[4][surface]);
        setStateClip(state, 1, D_002AD858[5][surface]);
        state->IsLooping = 1;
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

INCLUDE_ASM("ai/boarderanim", update__11cUpdateNoneP16cBoarderSequence);
#ifdef SKIP_ASM
void cUpdateNone::update(cBoarderSequence* state)
{
}
#endif

INCLUDE_ASM("ai/boarderanim", update__14cUpdateTakeoffP16cBoarderSequence);
#ifdef SKIP_ASM
void cUpdateTakeoff::update(cBoarderSequence* state)
{
    float frame = (1.0f - state->Rider->Crouch.X) *
                  static_cast<float>(static_cast<int>(state->Anims[0]->Unknown08->Count) - 1);
    if (frame < 0.0f) {
        state->Frames[0] = 0.0f;
    } else {
        state->Frames[0] = frame;
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", expire__13cExpireInto37P16cBoarderSequenceP17cSkelSequenceListi);
#ifdef SKIP_ASM
int cExpireInto37::expire(cBoarderSequence* state, cSkelSequenceList* list, int id)
{
    list->ring()->removeNode(state->ring());
    return state->Rider->Anim->play(0x37, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", expire__13cExpireInto10P16cBoarderSequenceP17cSkelSequenceListi);
#ifdef SKIP_ASM
int cExpireInto10::expire(cBoarderSequence* state, cSkelSequenceList* list, int id)
{
    list->ring()->removeNode(state->ring());
    return state->Rider->Anim->play(0x10, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", expire__13cExpireInto05P16cBoarderSequenceP17cSkelSequenceListi);
#ifdef SKIP_ASM
int cExpireInto05::expire(cBoarderSequence* state, cSkelSequenceList* list, int id)
{
    list->ring()->removeNode(state->ring());
    return state->Rider->Anim->play(0x5, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", expire__13cExpireInto02P16cBoarderSequenceP17cSkelSequenceListi);
#ifdef SKIP_ASM
int cExpireInto02::expire(cBoarderSequence* state, cSkelSequenceList* list, int id)
{
    list->ring()->removeNode(state->ring());
    return state->Rider->Anim->play(0x2, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", expire__22cExpireIntoCruiseResetP16cBoarderSequenceP17cSkelSequenceListi);
#ifdef SKIP_ASM
int cExpireIntoCruiseReset::expire(cBoarderSequence* state, cSkelSequenceList* list, int id)
{
    list->ring()->removeNode(state->ring());
    cUnknownRider* rider = state->Rider;
    rider->Lean.clear();
    rider->Brake.clear();
    rider->Crouch.clear();
    return rider->Anim->play(0x34, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", expire__13cExpireInto50P16cBoarderSequenceP17cSkelSequenceListi);
#ifdef SKIP_ASM
int cExpireInto50::expire(cBoarderSequence* state, cSkelSequenceList* list, int id)
{
    list->ring()->removeNode(state->ring());
    return state->Rider->Anim->play(0x50, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", expire__20cExpireIntoSpinCycleP16cBoarderSequenceP17cSkelSequenceListi);
#ifdef SKIP_ASM
// 98.90%: checked against the assembly; the behaviour is the same; retail makes the two tests for 0xAE and 0xAF with
// branches and returns the last call's result through the id's register. The id is read before the list call.
static inline bool isState0xAE(int id) { return id == 0xAE; } // descriptive names
static inline bool isState0xAF(int id) { return id == 0xAF; }

int cExpireIntoSpinCycle::expire(cBoarderSequence* state, cSkelSequenceList* list, int current)
{
    int id = state->Id;
    list->ring()->removeNode(state->ring());
    if (id == 0x55) {
        return state->Rider->Anim->play(0x5D, 0, 5);
    } else if (id == 0x56) {
        return state->Rider->Anim->play(0x5E, 0, 5);
    } else if (id == 0x57) {
        return state->Rider->Anim->play(0x5F, 0, 5);
    } else if (id == 0x58) {
        return state->Rider->Anim->play(0x60, 0, 5);
    } else if (id == 0x59) {
        return state->Rider->Anim->play(0x61, 0, 5);
    } else if (id == 0x5A) {
        return state->Rider->Anim->play(0x62, 0, 5);
    } else if (id == 0x5B) {
        return state->Rider->Anim->play(0x63, 0, 5);
    } else if (id == 0x5C) {
        return state->Rider->Anim->play(0x64, 0, 5);
    } else if (id == 0xB1) {
        return state->Rider->Anim->play(0x63, 0, 5);
    } else if (id == 0xB0) {
        return state->Rider->Anim->play(0x64, 0, 5);
    } else if (id == 0xB2) {
        return state->Rider->Anim->play(0x5E, 0, 5);
    } else if (id == 0xB3) {
        return state->Rider->Anim->play(0x5D, 0, 5);
    } else if (id == 0xB5) {
        return state->Rider->Anim->play(0x63, 0, 5);
    } else if (id == 0xB4) {
        return state->Rider->Anim->play(0x64, 0, 5);
    } else if (id == 0xB6) {
        return state->Rider->Anim->play(0x5E, 0, 5);
    } else if (id == 0xB7) {
        return state->Rider->Anim->play(0x5D, 0, 5);
    } else if (id == 0xAE) {
        return state->Rider->Anim->play(0x52, 0, 5);
    } else if (id == 0xAF) {
        return state->Rider->Anim->play(0x52, 0, 5);
    }
    return id;
}
#endif

INCLUDE_ASM("ai/boarderanim", expire__14cExpireIntoAirP16cBoarderSequenceP17cSkelSequenceListi);
#ifdef SKIP_ASM
int cExpireIntoAir::expire(cBoarderSequence* state, cSkelSequenceList* list, int id)
{
    list->ring()->removeNode(state->ring());
    int result = state->Rider->Anim->play(0x52, 0, 5);
    ASSERT(result != 0x1A6);
    return result;
}
#endif

INCLUDE_ASM("ai/boarderanim", expire__11cExpireUberP16cBoarderSequenceP17cSkelSequenceListi);
#ifdef SKIP_ASM
int cExpireUber::expire(cBoarderSequence* state, cSkelSequenceList* list, int kind)
{
    cUnknownRider* rider = state->Rider;
    list->ring()->removeNode(state->ring());
    rider->Anim->FrameRateFactor = state->FrameRateFactor;
    switch (kind) {
    case 0xD2:
        return rider->Anim->play(0xB8, 0, 7);
    case 0xD3:
        return rider->Anim->play(0xB9, 0, 7);
    case 0xD4:
        return rider->Anim->play(0xBA, 0, 7);
    case 0xD5:
        return rider->Anim->play(0xBB, 0, 7);
    case 0xEB:
        return rider->Anim->play(0xD1, 0, 7);
    case 0xD6:
        return rider->Anim->play(0xBC, 0, 7);
    case 0xD7:
        return rider->Anim->play(0xBD, 0, 7);
    case 0xD8:
        return rider->Anim->play(0xBE, 0, 7);
    case 0xD9:
        return rider->Anim->play(0xBF, 0, 7);
    case 0xDA:
        return rider->Anim->play(0xC0, 0, 7);
    case 0xDB:
        return rider->Anim->play(0xC1, 0, 7);
    case 0xDC:
        return rider->Anim->play(0xC2, 0, 7);
    case 0xDD:
        return rider->Anim->play(0xC3, 0, 7);
    case 0xDE:
        return rider->Anim->play(0xC4, 0, 7);
    case 0xDF:
        return rider->Anim->play(0xC5, 0, 7);
    case 0xE0:
        return rider->Anim->play(0xC6, 0, 7);
    case 0xE1:
        return rider->Anim->play(0xC7, 0, 7);
    case 0xE2:
        return rider->Anim->play(0xC8, 0, 7);
    case 0xE3:
        return rider->Anim->play(0xC9, 0, 7);
    case 0xE4:
        return rider->Anim->play(0xCA, 0, 7);
    case 0xE5:
        return rider->Anim->play(0xCB, 0, 7);
    case 0xE8:
        return rider->Anim->play(0xCE, 0, 7);
    case 0xE6:
        return rider->Anim->play(0xCC, 0, 7);
    case 0xE7:
        return rider->Anim->play(0xCD, 0, 7);
    case 0xE9:
        return rider->Anim->play(0xCF, 0, 7);
    case 0xEA:
        return rider->Anim->play(0xD0, 0, 7);
    default:
        rider->Anim->FrameRateFactor = 1.0f;
        return 0x1A6;
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", expire__11cExpireFadeP16cBoarderSequenceP17cSkelSequenceListi);
#ifdef SKIP_ASM
int cExpireFade::expire(cBoarderSequence* state, cSkelSequenceList* list, int fallback)
{
    float amount = state->Weight;
    if (amount == 0.0f) {
        list->ring()->removeNode(state->ring());
        for (int i = 0; i < 10; i++) {
            cBoarderSequence* other = list->getNode(i);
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

INCLUDE_ASM("ai/boarderanim", expire__24cExpireIntoCruiseByBoardP16cBoarderSequenceP17cSkelSequenceListi);
#ifdef SKIP_ASM
int cExpireIntoCruiseByBoard::expire(cBoarderSequence* state, cSkelSequenceList* list, int id)
{
    cUnknownRider* rider = state->Rider;
    list->ring()->removeNode(state->ring());
    if (rider->BoardKind == 2) {
        return rider->Anim->play(0x37, 0, 5);
    }
    return rider->Anim->play(0x34, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", expire__13cExpireInto7CP16cBoarderSequenceP17cSkelSequenceListi);
#ifdef SKIP_ASM
int cExpireInto7C::expire(cBoarderSequence* state, cSkelSequenceList* list, int id)
{
    list->ring()->removeNode(state->ring());
    return state->Rider->Anim->play(0x7C, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", expire__13cExpireInto7BP16cBoarderSequenceP17cSkelSequenceListi);
#ifdef SKIP_ASM
int cExpireInto7B::expire(cBoarderSequence* state, cSkelSequenceList* list, int id)
{
    list->ring()->removeNode(state->ring());
    return state->Rider->Anim->play(0x7B, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", expire__10cExpireNopP16cBoarderSequenceP17cSkelSequenceListi);
#ifdef SKIP_ASM
int cExpireNop::expire(cBoarderSequence* state, cSkelSequenceList* list, int sound)
{
    int result = 0x1A6;
    if (sound != state->Id) {
        result = sound;
    }
    list->ring()->removeNode(state->ring());
    return result;
}
#endif

INCLUDE_ASM("ai/boarderanim", writeToReplayFrame__11cAnimPlayerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimPlayer::writeToReplayFrame(cBxReplayFrame* frame)
{
    StateMarker = 0xDEADBEF6;
    StateSize = 0x1C;
    frame->write(reinterpret_cast<const char*>(this), 0x1C);
    writeClipStates(&List, frame);
}
#endif

INCLUDE_ASM("ai/boarderanim", readFromReplayFrame__11cAnimPlayerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimPlayer::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(this), 0x1C);
    ASSERT(StateSize == 0x1C);
    List.ring()->removeAll();
    readClipStates(&List, frame);
}
#endif

INCLUDE_ASM("ai/boarderanim", newSequence__11cAnimPlayer);
#ifdef SKIP_ASM
cBoarderSequence* cAnimPlayer::newSequence()
{
    cUnknown146910* banks = &gAnimBankMan;
    cBoarderSequence* state = static_cast<cBoarderSequence*>(banks->PoolB.allocStateNode());
    state->Rider = Rider;
    return state;
}
#endif

INCLUDE_ASM("ai/boarderanim", updateAnimation__11cAnimPlayerf);
#ifdef SKIP_ASM
void cAnimPlayer::updateAnimation(float delta)
{
    cSkelSequenceList* list = &List;
    if (list->getCount()) {
        cBoarderSequence* end = List.end();
        for (cBoarderSequence* state = list->First.Next; state != end; state = state->Next) {
            if (state->HasUpdateRule) {
                cSequenceUpdate* handler = state->Update;
                if (handler) {
                    handler->update(state);
                }
            } else {
                advanceClipState(state, delta);
            }
            reinterpret_cast<tUnknown1EAAF0*>(state)->tUnknown1EAAF0::advanceBlend();
        }
        setupAnimation();
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", expireAnimation__11cAnimPlayer);
#ifdef SKIP_ASM
// 96.8%: checked against the assembly; the behaviour is the same; the constant 0x1A6 is hoisted out of the loop,
// which retail does not do.
void cAnimPlayer::expireAnimation()
{
    cSkelSequenceList* list = &List;
    if (list->getCount()) {
        cBoarderSequence* found[10];
        int count = 0;
        cBoarderSequence* end = List.end();
        for (cBoarderSequence* state = list->First.Next; state != end; state = state->Next) {
            if (state->HasExpired) {
                found[count++] = state;
            }
        }
        for (int i = 0; i < count; i++) {
            cBoarderSequence* state = found[i];
            if (state->HasExpireRule) {
                cSequenceExpire* handler = state->Expire;
                CurrentAnimID = handler ? handler->expire(state, &List, CurrentAnimID) : 0x1A6;
            } else {
                List.ring()->removeNode(state->ring());
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", blendBoarderPose);
#ifdef SKIP_ASM
// 86.80%: checked against the assembly; the behaviour is the same; registers and the vector temporaries.
// Blends the clips of a layered state into one pose (the joints' angles, the extra offsets and the root's position),
// turns the root by the heading and, for a mirrored state, swaps the pose's sides.
extern "C" void blendBoarderPose(tPoseBlend* blend)
{
    int count = blend->Entries[0]->Unknown08->JointCount;
    int bytes = count * 6;
    int mirrored = blend->State->IsFlipped;
    blend->State->JointCount = count;
    char* frame;
    char* root;
    char* extra;
    sampleClipFrame(blend->Entries[0], blend->State->Frames[0], &frame, &root, &extra);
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
            sampleClipFrame(blend->Entries[i], blend->State->Frames[i], &frame, &root, &extra);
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
    if (static_cast<int>(blend->Entries[0]->Unknown08->Unknown0C24) < 2) {
        float turns = blend->State->HeadingOffset * 2607.5945f + 0.5f;
        float whole = static_cast<float>(static_cast<int>(turns));
        if (turns < whole) {
            whole -= 1.0f;
        }
        gBlendJointAngles[0].Z += static_cast<int>(whole) & 0x3FFF;
    }
    t4Matrix matrix(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    t4Vector axis(0.0f, 0.0f, 1.0f, 0.0f);
    matrix.rotate(axis, blend->State->HeadingOffset);
    t3Matrix turn = rotationOf(matrix);
    blend->State->Position = turn * blend->State->Position;
    if (mirrored == 1 && static_cast<int>(blend->Entries[0]->Unknown08->Unknown0C24) < 2) {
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

INCLUDE_ASM("ai/boarderanim", setupAnimation__11cAnimPlayer);
#ifdef SKIP_ASM
// 72.1%: checked against the assembly; the behaviour is the same; registers and the set-up of the two loops (the
// clip count is stored after the loop).
// Poses the rider's model from the clips being played: each active clip state, layer by layer.
void cAnimPlayer::setupAnimation()
{
    cSkelSequenceList* list = &List;
    if (!list->getCount()) {
        return;
    }
    ASSERT(list->getCount());
    Rider->Model.resetPoses();
    cBoarderSequence* state;
    cBoarderSequence* next;
    for (state = List.First.Next; state != List.end(); state = next) {
        const tUnknownClipInfo* header = state->Anims[0]->Unknown08;
        next = state->Next;
        int layers = reinterpret_cast<const unsigned int*>(header)[3] >> 15 & 0xF;
        int clips = state->Count;
        if (0.0f < state->Weight && layers != 0) {
            for (int layer = 0; layer < layers; layer++) {
                ASSERT(layer < 8);
                state->HasExtras = 0;
                tPoseBlend blend;
                blend.State = state;
                blend.Previous = state->Previous;
                blend.Next = state->Next;
                blend.Count = 0;
    ASSERT(this);
                unsigned int part = static_cast<tUnknownClipEntries*>(state->Anims[0])
                                        ->Entries[layer]->Unknown08->Unknown0C24;
                ASSERT(part < 0x11);
                ASSERT(static_cast<int>(part) < 0x11);
                tUnknown1EE3E8* model = &Rider->Model;
                int index = Rider->JointMap[part];
                if (index >= 0) {
                    void* joint = &model->Joints[index];
                    for (int i = 0; i < clips; i++) {
                        ASSERT(i < 3);
                        blend.Entries[i] =
                            static_cast<tUnknownClipEntries*>(state->Anims[i])->Entries[layer];
                        blend.Count = i + 1;
                    }
                    blendBoarderPose(&blend);
                    addAnimToPose(joint, state);
                    blend.State->Previous = blend.Previous;
                    blend.State->Next = blend.Next;
                }
            }
        }
    }
    Rider->Model.applyPoseBlends();
}
#endif

#ifdef SKIP_ASM
// The clips' descriptions (gRiderSequenceInfo, at the end of the file) have one for each case of the switch below.
#endif

INCLUDE_ASM("ai/boarderanim", play__10cRiderAnimiii);
#ifdef SKIP_ASM
// Starts a clip on a player: one of the handlers per clip id, with that clip's description, then the voice's event.
int cRiderAnim::play(int clip, int arg, int priority)
{
    int result = 0x1A6;
    cBoarderSequence* state = newSequence();
    state->Id = clip;
    setHandlers(state);
    int sound = 0;
    switch (clip) {
    case 0x0:
        result = StartAnim0.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[0]);
        sound = 14;
        break;
    case 0x1:
        result = StartFromFrame.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[1]);
        sound = 14;
        break;
    case 0x2:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[2]);
        sound = 14;
        break;
    case 0x3:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[3]);
        sound = 14;
        break;
    case 0x4:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[4]);
        sound = 14;
        break;
    case 0x5:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[5]);
        sound = 14;
        break;
    case 0x6:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[6]);
        sound = 14;
        break;
    case 0x7:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[7]);
        sound = 14;
        break;
    case 0x8:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[8]);
        sound = 14;
        break;
    case 0x9:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[9]);
        sound = 14;
        break;
    case 0xA:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[10]);
        sound = 14;
        break;
    case 0xB:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[11]);
        sound = 14;
        break;
    case 0xC:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[12]);
        sound = 14;
        break;
    case 0xD:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[13]);
        sound = 14;
        break;
    case 0xE:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[14]);
        sound = 14;
        break;
    case 0xF:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[15]);
        sound = 14;
        break;
    case 0x10:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[16]);
        sound = 14;
        break;
    case 0x11:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[17]);
        sound = 14;
        break;
    case 0x12:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[18]);
        sound = 14;
        break;
    case 0x13:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[19]);
        sound = 14;
        break;
    case 0x14:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[20]);
        sound = 14;
        break;
    case 0x15:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[21]);
        sound = 14;
        break;
    case 0x16:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[22]);
        sound = 14;
        break;
    case 0x17:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[23]);
        sound = 14;
        break;
    case 0x18:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[24]);
        sound = 14;
        break;
    case 0x19:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[25]);
        sound = 14;
        break;
    case 0x1A:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[26]);
        sound = 14;
        break;
    case 0x1B:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[27]);
        sound = 14;
        break;
    case 0x1C:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[28]);
        sound = 14;
        break;
    case 0x1D:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[29]);
        sound = 14;
        break;
    case 0x1E:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[30]);
        sound = 14;
        break;
    case 0x1F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[31]);
        sound = 14;
        break;
    case 0x20:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[32]);
        sound = 14;
        break;
    case 0x21:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[33]);
        sound = 14;
        break;
    case 0x22:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[34]);
        sound = 14;
        break;
    case 0x23:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[35]);
        sound = 14;
        break;
    case 0x24:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[36]);
        sound = 14;
        break;
    case 0x25:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[37]);
        sound = 14;
        break;
    case 0x26:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[38]);
        sound = 14;
        break;
    case 0x27:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[39]);
        sound = 14;
        break;
    case 0x28:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[40]);
        sound = 14;
        break;
    case 0x29:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[41]);
        sound = 14;
        break;
    case 0x2A:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[42]);
        sound = 14;
        break;
    case 0x2B:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[43]);
        sound = 14;
        break;
    case 0x2C:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[44]);
        sound = 14;
        break;
    case 0x2D:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[45]);
        sound = 14;
        break;
    case 0x2E:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[46]);
        sound = 14;
        break;
    case 0x2F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[47]);
        sound = 14;
        break;
    case 0x30:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[48]);
        sound = 14;
        break;
    case 0x31:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[49]);
        sound = 14;
        break;
    case 0x32:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[50]);
        sound = 14;
        break;
    case 0x33:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[51]);
        sound = 14;
        break;
    case 0x34:
        result = StartCruise.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[52]);
        sound = 2;
        break;
    case 0x35:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[53]);
        sound = 2;
        break;
    case 0x36:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[54]);
        sound = 2;
        break;
    case 0x37:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[55]);
        sound = 2;
        break;
    case 0x38:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[56]);
        sound = 2;
        break;
    case 0x39:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[57]);
        sound = 2;
        break;
    case 0x3A:
        result = StartRandom3By2.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[58]);
        sound = 6;
        break;
    case 0x3B:
        result = StartRandom3By2.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[59]);
        sound = 6;
        break;
    case 0x3C:
        result = StartRandom2By3.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[60]);
        sound = 6;
        break;
    case 0x3D:
        result = StartRandom2By3.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[61]);
        sound = 6;
        break;
    case 0x3E:
        result = StartRandom2By3.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[62]);
        sound = 6;
        break;
    case 0x3F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[63]);
        sound = 6;
        break;
    case 0x40:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[64]);
        sound = 6;
        break;
    case 0x41:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[65]);
        sound = 6;
        break;
    case 0x42:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[66]);
        sound = 6;
        break;
    case 0x43:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[67]);
        sound = 6;
        break;
    case 0x44:
        result = StartRandomOf5.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[68]);
        sound = 6;
        break;
    case 0x45:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[69]);
        sound = 6;
        break;
    case 0x46:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[70]);
        sound = 7;
        break;
    case 0x47:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[71]);
        sound = 7;
        break;
    case 0x48:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[72]);
        sound = 7;
        break;
    case 0x49:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[73]);
        sound = 7;
        break;
    case 0x4A:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[74]);
        sound = 7;
        break;
    case 0x4B:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[75]);
        sound = 7;
        break;
    case 0x4C:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[76]);
        sound = 7;
        break;
    case 0x4D:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[77]);
        sound = 7;
        break;
    case 0x4E:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[78]);
        sound = 7;
        break;
    case 0x4F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[79]);
        sound = 7;
        break;
    case 0x50:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[80]);
        sound = 2;
        break;
    case 0x51:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[81]);
        sound = 0;
        break;
    case 0x52:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[82]);
        sound = 0;
        break;
    case 0x53:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[83]);
        sound = 0;
        break;
    case 0x54:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[84]);
        sound = 0;
        break;
    case 0x55:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[85]);
        sound = 12;
        break;
    case 0x56:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[86]);
        sound = 12;
        break;
    case 0x57:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[87]);
        sound = 12;
        break;
    case 0x58:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[88]);
        sound = 12;
        break;
    case 0x59:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[89]);
        sound = 12;
        break;
    case 0x5A:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[90]);
        sound = 12;
        break;
    case 0x5B:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[91]);
        sound = 12;
        break;
    case 0x5C:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[92]);
        sound = 12;
        break;
    case 0x5D:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[93]);
        sound = 13;
        break;
    case 0x5E:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[94]);
        sound = 13;
        break;
    case 0x5F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[95]);
        sound = 13;
        break;
    case 0x60:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[96]);
        sound = 13;
        break;
    case 0x61:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[97]);
        sound = 13;
        break;
    case 0x62:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[98]);
        sound = 13;
        break;
    case 0x63:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[99]);
        sound = 13;
        break;
    case 0x64:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[100]);
        sound = 13;
        break;
    case 0x65:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[101]);
        sound = 12;
        break;
    case 0x66:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[102]);
        sound = 12;
        break;
    case 0x67:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[103]);
        sound = 12;
        break;
    case 0x68:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[104]);
        sound = 12;
        break;
    case 0x69:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[105]);
        sound = 12;
        break;
    case 0x6A:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[106]);
        sound = 12;
        break;
    case 0x6B:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[107]);
        sound = 12;
        break;
    case 0x6C:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[108]);
        sound = 12;
        break;
    case 0x6D:
        result = StartRandomOf3.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[109]);
        sound = 8;
        break;
    case 0x6E:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[110]);
        sound = 8;
        break;
    case 0x6F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[111]);
        sound = 8;
        break;
    case 0x70:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[112]);
        sound = 8;
        break;
    case 0x71:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[113]);
        sound = 8;
        break;
    case 0x72:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[114]);
        sound = 8;
        break;
    case 0x73:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[115]);
        sound = 1;
        break;
    case 0x74:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[116]);
        sound = 1;
        break;
    case 0x75:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[117]);
        sound = 1;
        break;
    case 0x76:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[118]);
        sound = 1;
        break;
    case 0x77:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[119]);
        sound = 1;
        break;
    case 0x78:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[120]);
        sound = 1;
        break;
    case 0x79:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[121]);
        sound = 18;
        break;
    case 0x7A:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[122]);
        sound = 18;
        break;
    case 0x7B:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[123]);
        sound = 18;
        break;
    case 0x7C:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[124]);
        sound = 17;
        break;
    case 0x7D:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[125]);
        sound = 17;
        break;
    case 0x7E:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[126]);
        sound = 17;
        break;
    case 0x7F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[127]);
        sound = 17;
        break;
    case 0x80:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[128]);
        sound = 17;
        break;
    case 0x81:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[129]);
        sound = 17;
        break;
    case 0x82:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[130]);
        sound = 17;
        break;
    case 0x83:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[131]);
        sound = 17;
        break;
    case 0x84:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[132]);
        sound = 18;
        break;
    case 0x85:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[133]);
        sound = 18;
        break;
    case 0x86:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[134]);
        sound = 18;
        break;
    case 0x87:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[135]);
        sound = 18;
        break;
    case 0x88:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[136]);
        sound = 18;
        break;
    case 0x89:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[137]);
        sound = 18;
        break;
    case 0x8A:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[138]);
        sound = 5;
        break;
    case 0x8B:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[139]);
        sound = 5;
        break;
    case 0x8C:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[140]);
        sound = 5;
        break;
    case 0x8D:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[141]);
        sound = 5;
        break;
    case 0x8E:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[142]);
        sound = 5;
        break;
    case 0x8F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[143]);
        sound = 5;
        break;
    case 0x90:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[144]);
        sound = 5;
        break;
    case 0x91:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[145]);
        sound = 5;
        break;
    case 0x92:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[146]);
        sound = 5;
        break;
    case 0x93:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[147]);
        sound = 5;
        break;
    case 0x94:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[148]);
        sound = 10;
        break;
    case 0x95:
        result = StartByBoard.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[149]);
        sound = 10;
        break;
    case 0x96:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[150]);
        sound = 10;
        break;
    case 0x97:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[151]);
        sound = 10;
        break;
    case 0x98:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[152]);
        sound = 11;
        break;
    case 0x99:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[153]);
        sound = 11;
        break;
    case 0x9A:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[154]);
        sound = 11;
        break;
    case 0x9B:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[155]);
        sound = 11;
        break;
    case 0x9C:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[156]);
        sound = 11;
        break;
    case 0x9D:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[157]);
        sound = 11;
        break;
    case 0x9E:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[158]);
        sound = 11;
        break;
    case 0x9F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[159]);
        sound = 11;
        break;
    case 0xA0:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[160]);
        sound = 10;
        break;
    case 0xA1:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[161]);
        sound = 10;
        break;
    case 0xA2:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[162]);
        sound = 10;
        break;
    case 0xA3:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[163]);
        sound = 10;
        break;
    case 0xA4:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[164]);
        sound = 10;
        break;
    case 0xA5:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[165]);
        sound = 10;
        break;
    case 0xA6:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[166]);
        sound = 10;
        break;
    case 0xA7:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[167]);
        sound = 10;
        break;
    case 0xA8:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[168]);
        sound = 10;
        break;
    case 0xA9:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[169]);
        sound = 10;
        break;
    case 0xAA:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[170]);
        sound = 10;
        break;
    case 0xAB:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[171]);
        sound = 10;
        break;
    case 0xAC:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[172]);
        sound = 10;
        break;
    case 0xAD:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[173]);
        sound = 10;
        break;
    case 0xAE:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[174]);
        sound = 12;
        break;
    case 0xAF:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[175]);
        sound = 12;
        break;
    case 0xB0:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[176]);
        sound = 12;
        break;
    case 0xB1:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[177]);
        sound = 12;
        break;
    case 0xB2:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[178]);
        sound = 12;
        break;
    case 0xB3:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[179]);
        sound = 12;
        break;
    case 0xB4:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[180]);
        sound = 12;
        break;
    case 0xB5:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[181]);
        sound = 12;
        break;
    case 0xB6:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[182]);
        sound = 12;
        break;
    case 0xB7:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[183]);
        sound = 12;
        break;
    case 0xB8:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[184]);
        sound = 15;
        break;
    case 0xB9:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[185]);
        sound = 15;
        break;
    case 0xBA:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[186]);
        sound = 15;
        break;
    case 0xBB:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[187]);
        sound = 15;
        break;
    case 0xBC:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[188]);
        sound = 15;
        break;
    case 0xBD:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[189]);
        sound = 15;
        break;
    case 0xBE:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[190]);
        sound = 15;
        break;
    case 0xBF:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[191]);
        sound = 15;
        break;
    case 0xC0:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[192]);
        sound = 15;
        break;
    case 0xC1:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[193]);
        sound = 15;
        break;
    case 0xC2:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[194]);
        sound = 15;
        break;
    case 0xC3:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[195]);
        sound = 15;
        break;
    case 0xC4:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[196]);
        sound = 15;
        break;
    case 0xC5:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[197]);
        sound = 15;
        break;
    case 0xC6:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[198]);
        sound = 15;
        break;
    case 0xC7:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[199]);
        sound = 15;
        break;
    case 0xC8:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[200]);
        sound = 15;
        break;
    case 0xC9:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[201]);
        sound = 15;
        break;
    case 0xCA:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[202]);
        sound = 15;
        break;
    case 0xCB:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[203]);
        sound = 15;
        break;
    case 0xCC:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[204]);
        sound = 15;
        break;
    case 0xCD:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[205]);
        sound = 15;
        break;
    case 0xCE:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[206]);
        sound = 15;
        break;
    case 0xCF:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[207]);
        sound = 15;
        break;
    case 0xD0:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[208]);
        sound = 15;
        break;
    case 0xD1:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[209]);
        sound = 15;
        break;
    case 0xD2:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[210]);
        sound = 16;
        break;
    case 0xD3:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[211]);
        sound = 16;
        break;
    case 0xD4:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[212]);
        sound = 16;
        break;
    case 0xD5:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[213]);
        sound = 16;
        break;
    case 0xD6:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[214]);
        sound = 16;
        break;
    case 0xD7:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[215]);
        sound = 16;
        break;
    case 0xD8:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[216]);
        sound = 16;
        break;
    case 0xD9:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[217]);
        sound = 16;
        break;
    case 0xDA:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[218]);
        sound = 16;
        break;
    case 0xDB:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[219]);
        sound = 16;
        break;
    case 0xDC:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[220]);
        sound = 16;
        break;
    case 0xDD:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[221]);
        sound = 16;
        break;
    case 0xDE:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[222]);
        sound = 16;
        break;
    case 0xDF:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[223]);
        sound = 16;
        break;
    case 0xE0:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[224]);
        sound = 16;
        break;
    case 0xE1:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[225]);
        sound = 16;
        break;
    case 0xE2:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[226]);
        sound = 16;
        break;
    case 0xE3:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[227]);
        sound = 16;
        break;
    case 0xE4:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[228]);
        sound = 16;
        break;
    case 0xE5:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[229]);
        sound = 16;
        break;
    case 0xE6:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[230]);
        sound = 16;
        break;
    case 0xE7:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[231]);
        sound = 16;
        break;
    case 0xE8:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[232]);
        sound = 16;
        break;
    case 0xE9:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[233]);
        sound = 16;
        break;
    case 0xEA:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[234]);
        sound = 16;
        break;
    case 0xEB:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[235]);
        sound = 16;
        break;
    case 0xEC:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[236]);
        sound = 3;
        break;
    case 0xED:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[237]);
        sound = 3;
        break;
    case 0xEE:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[238]);
        sound = 3;
        break;
    case 0xEF:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[239]);
        sound = 3;
        break;
    case 0xF0:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[240]);
        sound = 3;
        break;
    case 0xF1:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[241]);
        sound = 3;
        break;
    case 0xF2:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[242]);
        sound = 3;
        break;
    case 0xF3:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[243]);
        sound = 3;
        break;
    case 0xF4:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[244]);
        sound = 3;
        break;
    case 0xF5:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[245]);
        sound = 3;
        break;
    case 0xF6:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[246]);
        sound = 3;
        break;
    case 0xF7:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[247]);
        sound = 3;
        break;
    case 0xF8:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[248]);
        sound = 3;
        break;
    case 0xF9:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[249]);
        sound = 3;
        break;
    case 0xFA:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[250]);
        sound = 3;
        break;
    case 0xFB:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[251]);
        sound = 3;
        break;
    case 0xFC:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[252]);
        sound = 3;
        break;
    case 0xFD:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[253]);
        sound = 3;
        break;
    case 0xFE:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[254]);
        sound = 3;
        break;
    case 0xFF:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[255]);
        sound = 3;
        break;
    case 0x100:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[256]);
        sound = 3;
        break;
    case 0x101:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[257]);
        sound = 3;
        break;
    case 0x102:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[258]);
        sound = 3;
        break;
    case 0x103:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[259]);
        sound = 3;
        break;
    case 0x104:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[260]);
        sound = 3;
        break;
    case 0x105:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[261]);
        sound = 3;
        break;
    case 0x106:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[262]);
        sound = 3;
        break;
    case 0x107:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[263]);
        sound = 3;
        break;
    case 0x108:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[264]);
        sound = 3;
        break;
    case 0x109:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[265]);
        sound = 3;
        break;
    case 0x10A:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[266]);
        sound = 3;
        break;
    case 0x10B:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[267]);
        sound = 3;
        break;
    case 0x10C:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[268]);
        sound = 3;
        break;
    case 0x10D:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[269]);
        sound = 3;
        break;
    case 0x10E:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[270]);
        sound = 3;
        break;
    case 0x10F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[271]);
        sound = 3;
        break;
    case 0x110:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[272]);
        sound = 3;
        break;
    case 0x111:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[273]);
        sound = 3;
        break;
    case 0x112:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[274]);
        sound = 3;
        break;
    case 0x113:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[275]);
        sound = 3;
        break;
    case 0x114:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[276]);
        sound = 3;
        break;
    case 0x115:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[277]);
        sound = 14;
        break;
    case 0x116:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[278]);
        sound = 14;
        break;
    case 0x117:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[279]);
        sound = 14;
        break;
    case 0x118:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[280]);
        sound = 14;
        break;
    case 0x119:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[281]);
        sound = 14;
        break;
    case 0x11A:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[282]);
        sound = 14;
        break;
    case 0x11B:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[283]);
        sound = 14;
        break;
    case 0x11C:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[284]);
        sound = 14;
        break;
    case 0x11D:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[285]);
        sound = 14;
        break;
    case 0x11E:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[286]);
        sound = 14;
        break;
    case 0x11F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[287]);
        sound = 14;
        break;
    case 0x120:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[288]);
        sound = 14;
        break;
    case 0x121:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[289]);
        sound = 14;
        break;
    case 0x122:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[290]);
        sound = 14;
        break;
    case 0x123:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[291]);
        sound = 14;
        break;
    case 0x124:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[292]);
        sound = 14;
        break;
    case 0x125:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[293]);
        sound = 14;
        break;
    case 0x126:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[294]);
        sound = 14;
        break;
    case 0x127:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[295]);
        sound = 14;
        break;
    case 0x128:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[296]);
        sound = 14;
        break;
    case 0x129:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[297]);
        sound = 14;
        break;
    case 0x12A:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[298]);
        sound = 14;
        break;
    case 0x12B:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[299]);
        sound = 14;
        break;
    case 0x12C:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[300]);
        sound = 14;
        break;
    case 0x12D:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[301]);
        sound = 14;
        break;
    case 0x12E:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[302]);
        sound = 14;
        break;
    case 0x12F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[303]);
        sound = 14;
        break;
    case 0x130:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[304]);
        sound = 14;
        break;
    case 0x131:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[305]);
        sound = 14;
        break;
    case 0x132:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[306]);
        sound = 14;
        break;
    case 0x133:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[307]);
        sound = 14;
        break;
    case 0x134:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[308]);
        sound = 14;
        break;
    case 0x135:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[309]);
        sound = 14;
        break;
    case 0x136:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[310]);
        sound = 14;
        break;
    case 0x137:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[311]);
        sound = 14;
        break;
    case 0x138:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[312]);
        sound = 14;
        break;
    case 0x139:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[313]);
        sound = 14;
        break;
    case 0x13A:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[314]);
        sound = 14;
        break;
    case 0x13B:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[315]);
        sound = 14;
        break;
    case 0x13C:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[316]);
        sound = 14;
        break;
    case 0x13D:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[317]);
        sound = 14;
        break;
    case 0x13E:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[318]);
        sound = 14;
        break;
    case 0x13F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[319]);
        sound = 14;
        break;
    case 0x140:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[320]);
        sound = 14;
        break;
    case 0x141:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[321]);
        sound = 14;
        break;
    case 0x142:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[322]);
        sound = 14;
        break;
    case 0x143:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[323]);
        sound = 14;
        break;
    case 0x144:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[324]);
        sound = 14;
        break;
    case 0x145:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[325]);
        sound = 14;
        break;
    case 0x146:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[326]);
        sound = 14;
        break;
    case 0x147:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[327]);
        sound = 14;
        break;
    case 0x148:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[328]);
        sound = 14;
        break;
    case 0x149:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[329]);
        sound = 14;
        break;
    case 0x14A:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[330]);
        sound = 14;
        break;
    case 0x14B:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[331]);
        sound = 14;
        break;
    case 0x14C:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[332]);
        sound = 14;
        break;
    case 0x14D:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[333]);
        sound = 14;
        break;
    case 0x14E:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[334]);
        sound = 14;
        break;
    case 0x14F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[335]);
        sound = 14;
        break;
    case 0x150:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[336]);
        sound = 14;
        break;
    case 0x151:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[337]);
        sound = 14;
        break;
    case 0x152:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[338]);
        sound = 14;
        break;
    case 0x153:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[339]);
        sound = 14;
        break;
    case 0x154:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[340]);
        sound = 14;
        break;
    case 0x155:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[341]);
        sound = 14;
        break;
    case 0x156:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[342]);
        sound = 14;
        break;
    case 0x157:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[343]);
        sound = 14;
        break;
    case 0x158:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[344]);
        sound = 14;
        break;
    case 0x159:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[345]);
        sound = 14;
        break;
    case 0x15A:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[346]);
        sound = 14;
        break;
    case 0x15B:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[347]);
        sound = 14;
        break;
    case 0x15C:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[348]);
        sound = 14;
        break;
    case 0x15D:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[349]);
        sound = 14;
        break;
    case 0x15E:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[350]);
        sound = 14;
        break;
    case 0x15F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[351]);
        sound = 14;
        break;
    case 0x160:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[352]);
        sound = 14;
        break;
    case 0x161:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[353]);
        sound = 14;
        break;
    case 0x162:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[354]);
        sound = 14;
        break;
    case 0x163:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[355]);
        sound = 14;
        break;
    case 0x164:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[356]);
        sound = 14;
        break;
    case 0x165:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[357]);
        sound = 14;
        break;
    case 0x166:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[358]);
        sound = 14;
        break;
    case 0x167:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[359]);
        sound = 14;
        break;
    case 0x168:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[360]);
        sound = 14;
        break;
    case 0x169:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[361]);
        sound = 14;
        break;
    case 0x16A:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[362]);
        sound = 14;
        break;
    case 0x16B:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[363]);
        sound = 14;
        break;
    case 0x16C:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[364]);
        sound = 14;
        break;
    case 0x16D:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[365]);
        sound = 14;
        break;
    case 0x16E:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[366]);
        sound = 14;
        break;
    case 0x16F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[367]);
        sound = 14;
        break;
    case 0x170:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[368]);
        sound = 14;
        break;
    case 0x171:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[369]);
        sound = 14;
        break;
    case 0x172:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[370]);
        sound = 14;
        break;
    case 0x173:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[371]);
        sound = 14;
        break;
    case 0x174:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[372]);
        sound = 14;
        break;
    case 0x175:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[373]);
        sound = 14;
        break;
    case 0x176:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[374]);
        sound = 14;
        break;
    case 0x177:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[375]);
        sound = 14;
        break;
    case 0x178:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[376]);
        sound = 14;
        break;
    case 0x179:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[377]);
        sound = 14;
        break;
    case 0x17A:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[378]);
        sound = 14;
        break;
    case 0x17B:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[379]);
        sound = 14;
        break;
    case 0x17C:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[380]);
        sound = 14;
        break;
    case 0x17D:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[381]);
        sound = 14;
        break;
    case 0x17E:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[382]);
        sound = 14;
        break;
    case 0x17F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[383]);
        sound = 14;
        break;
    case 0x180:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[384]);
        sound = 14;
        break;
    case 0x181:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[385]);
        sound = 14;
        break;
    case 0x182:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[386]);
        sound = 14;
        break;
    case 0x183:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[387]);
        sound = 14;
        break;
    case 0x184:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[388]);
        sound = 14;
        break;
    case 0x185:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[389]);
        sound = 14;
        break;
    case 0x186:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[390]);
        sound = 14;
        break;
    case 0x187:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[391]);
        sound = 14;
        break;
    case 0x188:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[392]);
        sound = 14;
        break;
    case 0x189:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[393]);
        sound = 14;
        break;
    case 0x18A:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[394]);
        sound = 14;
        break;
    case 0x18B:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[395]);
        sound = 14;
        break;
    case 0x18C:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[396]);
        sound = 14;
        break;
    case 0x18D:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[397]);
        sound = 14;
        break;
    case 0x18E:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[398]);
        sound = 14;
        break;
    case 0x18F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[399]);
        sound = 14;
        break;
    case 0x190:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[400]);
        sound = 14;
        break;
    case 0x191:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[401]);
        sound = 14;
        break;
    case 0x192:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[402]);
        sound = 14;
        break;
    case 0x193:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[403]);
        sound = 14;
        break;
    case 0x194:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[404]);
        sound = 14;
        break;
    case 0x195:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[405]);
        sound = 14;
        break;
    case 0x196:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[406]);
        sound = 14;
        break;
    case 0x197:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[407]);
        sound = 14;
        break;
    case 0x198:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[408]);
        sound = 14;
        break;
    case 0x199:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[409]);
        sound = 14;
        break;
    case 0x19A:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[410]);
        sound = 14;
        break;
    case 0x19B:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[411]);
        sound = 14;
        break;
    case 0x19C:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[412]);
        sound = 14;
        break;
    case 0x19D:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[413]);
        sound = 14;
        break;
    case 0x19E:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[414]);
        sound = 14;
        break;
    case 0x19F:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[415]);
        sound = 14;
        break;
    case 0x1A0:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[416]);
        sound = 14;
        break;
    case 0x1A1:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[417]);
        sound = 14;
        break;
    case 0x1A2:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[418]);
        sound = 14;
        break;
    case 0x1A3:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[419]);
        sound = 14;
        break;
    case 0x1A4:
        result = StartPlain.start(state, &List, clip, arg, priority, &gRiderSequenceInfo[420]);
        sound = 14;
        break;
    }
    if (result == 0x1A6) {
        return 0x1A6;
    }
    gpBXAudio->OnAnimStarted(sound);
    CurrentAnimID = result;
    return result;
}
#endif

INCLUDE_ASM("ai/boarderanim", setHandlers__10cRiderAnimP16cBoarderSequence);
#ifdef SKIP_ASM
// Gives a playing state its two handlers (objects inside the player), by its clip id.
void cRiderAnim::setHandlers(cBoarderSequence* state)
{
    switch (state->Id) {
    case 0x0:
        state->Update = &UpdateGateRock;
        state->Expire = &ExpireNop;
        break;
    case 0x1:
        state->Update = &UpdateHoldMark;
        state->Expire = &ExpireInto02;
        break;
    case 0x2:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x3:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x34:
        state->Update = getTurnUpdate();
        state->Expire = &ExpireNop;
        break;
    case 0x35:
        state->Update = &UpdateSwitch;
        state->Expire = &ExpireIntoCruiseByBoard;
        break;
    case 0x36:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x37:
        state->Update = getTurnUpdate2();
        state->Expire = &ExpireNop;
        break;
    case 0x38:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x39:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x3A:
        state->Update = &UpdateNone;
        state->Expire = &ExpireFade;
        break;
    case 0x3B:
        state->Update = &UpdateNone;
        state->Expire = &ExpireFade;
        break;
    case 0x3C:
        state->Update = &UpdateNone;
        state->Expire = &ExpireFade;
        break;
    case 0x3D:
        state->Update = &UpdateNone;
        state->Expire = &ExpireFade;
        break;
    case 0x3E:
        state->Update = &UpdateNone;
        state->Expire = &ExpireFade;
        break;
    case 0x3F:
        state->Update = &UpdateNone;
        state->Expire = &ExpireFade;
        break;
    case 0x40:
        state->Update = &UpdateNone;
        state->Expire = &ExpireFade;
        break;
    case 0x41:
        state->Update = &UpdateNone;
        state->Expire = &ExpireFade;
        break;
    case 0x42:
        state->Update = &UpdateNone;
        state->Expire = &ExpireFade;
        break;
    case 0x43:
        state->Update = &UpdateNone;
        state->Expire = &ExpireFade;
        break;
    case 0x44:
        state->Update = &UpdateNone;
        state->Expire = &ExpireFade;
        break;
    case 0x45:
        state->Update = &UpdateNone;
        state->Expire = &ExpireFade;
        break;
    case 0x46:
        state->Update = &UpdatePrewind;
        state->Expire = &ExpireNop;
        break;
    case 0x47:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0x48:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0x49:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0x4A:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0x4B:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0x4C:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0x4D:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0x4E:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0x4F:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0x50:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x51:
        state->Update = &UpdateAirAdjust;
        state->Expire = &ExpireNop;
        break;
    case 0x52:
        state->Update = &UpdateAirCycle;
        state->Expire = &ExpireNop;
        break;
    case 0x53:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0x54:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0x55:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoSpinCycle;
        break;
    case 0x56:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoSpinCycle;
        break;
    case 0x57:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoSpinCycle;
        break;
    case 0x58:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoSpinCycle;
        break;
    case 0x59:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoSpinCycle;
        break;
    case 0x5A:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoSpinCycle;
        break;
    case 0x5B:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoSpinCycle;
        break;
    case 0x5C:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoSpinCycle;
        break;
    case 0x6D:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x6E:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x6F:
        state->Update = &UpdateNone;
        state->Expire = &ExpireInto37;
        break;
    case 0x70:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x71:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x72:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x73:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x74:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x75:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x76:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x77:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x78:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x7D:
        state->Update = &UpdateNone;
        state->Expire = &ExpireInto7B;
        break;
    case 0x7E:
        state->Update = &UpdateNone;
        state->Expire = &ExpireInto7C;
        break;
    case 0x7F:
        state->Update = &UpdateNone;
        state->Expire = &ExpireInto7C;
        break;
    case 0x80:
        state->Update = &UpdateNone;
        state->Expire = &ExpireInto7C;
        break;
    case 0x81:
        state->Update = &UpdateNone;
        state->Expire = &ExpireInto7C;
        break;
    case 0x82:
        state->Update = &UpdateNone;
        state->Expire = &ExpireInto7C;
        break;
    case 0x83:
        state->Update = &UpdateNone;
        state->Expire = &ExpireInto7C;
        break;
    case 0x84:
        state->Update = &UpdateNone;
        state->Expire = &ExpireInto7C;
        break;
    case 0x85:
        state->Update = &UpdateNone;
        state->Expire = &ExpireInto7C;
        break;
    case 0x86:
        state->Update = &UpdateNone;
        state->Expire = &ExpireInto7C;
        break;
    case 0x87:
        state->Update = &UpdateNone;
        state->Expire = &ExpireInto7C;
        break;
    case 0x88:
        state->Update = &UpdateNone;
        state->Expire = &ExpireInto7C;
        break;
    case 0x89:
        state->Update = &UpdateNone;
        state->Expire = &ExpireInto7C;
        break;
    case 0x8A:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x8B:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x8C:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x8D:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x8E:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x8F:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x90:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x91:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoCruiseReset;
        break;
    case 0x92:
        state->Update = &UpdateNone;
        state->Expire = &ExpireInto37;
        break;
    case 0x93:
        state->Update = &UpdateNone;
        state->Expire = &ExpireInto37;
        break;
    case 0x94:
        state->Update = &UpdateRail;
        state->Expire = &ExpireNop;
        break;
    case 0x95:
        state->Update = &UpdateRail;
        state->Expire = &ExpireNop;
        break;
    case 0x96:
        state->Update = &UpdateRail;
        state->Expire = &ExpireNop;
        break;
    case 0x97:
        state->Update = &UpdateRail;
        state->Expire = &ExpireNop;
        break;
    case 0xA0:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0xA1:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0xA2:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0xA3:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0xA4:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0xA5:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0xA6:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0xA7:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0xA8:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0xA9:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0xAA:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0xAB:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0xAC:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0xAD:
        state->Update = &UpdateTakeoff;
        state->Expire = &ExpireNop;
        break;
    case 0xAE:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoSpinCycle;
        break;
    case 0xAF:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoSpinCycle;
        break;
    case 0xB0:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoSpinCycle;
        break;
    case 0xB1:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoSpinCycle;
        break;
    case 0xB2:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoSpinCycle;
        break;
    case 0xB3:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoSpinCycle;
        break;
    case 0xB4:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoSpinCycle;
        break;
    case 0xB5:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoSpinCycle;
        break;
    case 0xB6:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoSpinCycle;
        break;
    case 0xB7:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoSpinCycle;
        break;
    case 0xB8:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xB9:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xBA:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xBB:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xBC:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xBD:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xBE:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xBF:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xC0:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xC1:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xC2:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xC3:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xC4:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xC5:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xC6:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xC7:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xC8:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xC9:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xCA:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xCB:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xCC:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xCD:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xCE:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xCF:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xD0:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xD1:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xD2:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xD3:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xD4:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xD5:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xD6:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xD7:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xD8:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xD9:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xDA:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xDB:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xDC:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xDD:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xDE:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xDF:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xE0:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xE1:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xE2:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xE3:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xE4:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xE5:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xE6:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xE7:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xE8:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xE9:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xEA:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
        break;
    case 0xEB:
        state->Update = &UpdateNone;
        state->Expire = &ExpireIntoAir;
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
        state->Update = &UpdateNone;
        state->Expire = &ExpireNop;
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", getClipCode__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::getClipCode()
{
    return *(kPlayerClipCodes[gRiderSequenceInfo[CurrentAnimID].Anim] + Rider->BoardKind);
}
#endif

INCLUDE_ASM("ai/boarderanim", getClipState__11cAnimPlayeri);
#ifdef SKIP_ASM
cBoarderSequence* cAnimPlayer::getClipState(int id)
{
    return List.getState(id);
}
#endif

INCLUDE_ASM("ai/boarderanim", playRailDismount__10cRiderAnim);
#ifdef SKIP_ASM
void cRiderAnim::playRailDismount()
{
    switch (Rider->RailslideMode) {
    case 4:
        play(0xAF, 0, 5);
        break;
    case 3:
        play(0xAE, 0, 5);
        break;
    default:
        play(0x52, 0, 5);
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", playPrewind__10cRiderAnim);
#ifdef SKIP_ASM
// 97.5%: differing rows checked against the assembly; register use differs.
void cRiderAnim::playPrewind()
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
    cUnknownRider* rider = Rider;
    int surface = rider->RailslideMode;
    float along = rider->PrewindFlip.X;
    float across = rider->PrewindSpin.X;
    float angle;
    if (rider->IsRidingFakie != 0) {
        angle = EA::Math::fATan2(-along, -across);
    } else {
        angle = EA::Math::fATan2(along, across);
    }
    if (along == 0.0f && across == 0.0f) {
        play(clips[0][surface], 0, 5);
    } else if (__builtin_fabsf(angle) > 2.74889350f) {
        play(clips[1][surface], 0, 5);
    } else if (angle > 1.96349537f) {
        play(clips[2][surface], 0, 5);
    } else if (angle > 1.17809725f) {
        play(clips[3][surface], 0, 5);
    } else if (angle > 0.392699093f) {
        play(clips[4][surface], 0, 5);
    } else if (angle < -1.96349537f) {
        play(clips[5][surface], 0, 5);
    } else if (angle < -1.17809725f) {
        play(clips[6][surface], 0, 5);
    } else if (angle < -0.392699093f) {
        play(clips[7][surface], 0, 5);
    } else {
        play(clips[8][surface], 0, 5);
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", playPrewindRelease__10cRiderAnim);
#ifdef SKIP_ASM
void cRiderAnim::playPrewindRelease()
{
    switch (CurrentAnimID) {
    case 0x49:
        play(0x56, 0, 5);
        break;
    case 0x48:
        play(0x55, 0, 5);
        break;
    case 0x4A:
        play(0x57, 0, 5);
        break;
    case 0x4B:
        play(0x58, 0, 5);
        break;
    case 0x4C:
        play(0x59, 0, 5);
        break;
    case 0x4D:
        play(0x5A, 0, 5);
        break;
    case 0x4E:
        play(0x5B, 0, 5);
        break;
    case 0x4F:
        play(0x5C, 0, 5);
        break;
    case 0xA8:
        play(0xB0, 0, 5);
        break;
    case 0xA9:
        play(0xB1, 0, 5);
        break;
    case 0xA6:
        play(0xB2, 0, 5);
        break;
    case 0xA7:
        play(0xB3, 0, 5);
        break;
    case 0xAC:
        play(0xB4, 0, 5);
        break;
    case 0xAD:
        play(0xB5, 0, 5);
        break;
    case 0xAA:
        play(0xB6, 0, 5);
        break;
    case 0xAB:
        play(0xB7, 0, 5);
        break;
    case 0xA2:
        play(0x5C, 0, 5);
        break;
    case 0xA3:
        play(0x5B, 0, 5);
        break;
    case 0xA4:
        play(0x56, 0, 5);
        break;
    case 0xA5:
        play(0x55, 0, 5);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", playSpin__10cRiderAnim);
#ifdef SKIP_ASM
void cRiderAnim::playSpin()
{
    int id = CurrentAnimID;
    if (id == 0x56) {
        play(0x66, 0, 5);
    } else if (id == 0x55) {
        play(0x65, 0, 5);
    } else if (id == 0x57) {
        play(0x67, 0, 5);
    } else if (id == 0x58) {
        play(0x68, 0, 5);
    } else if (id == 0x59) {
        play(0x69, 0, 5);
    } else if (id == 0x5A) {
        play(0x6A, 0, 5);
    } else if (id == 0x5B) {
        play(0x6B, 0, 5);
    } else if (id == 0x5C) {
        play(0x6C, 0, 5);
    } else if (id == 0xB0) {
        play(0x6C, 0, 5);
    } else if (id == 0xB1) {
        play(0x6B, 0, 5);
    } else if (id == 0xB2) {
        play(0x66, 0, 5);
    } else if (id == 0xB3) {
        play(0x65, 0, 5);
    } else if (id == 0xB4) {
        play(0x6C, 0, 5);
    } else if (id == 0xB5) {
        play(0x6B, 0, 5);
    } else if (id == 0xB6) {
        play(0x66, 0, 5);
    } else if (id == 0xB7) {
        play(0x65, 0, 5);
    } else if (id == 0x5E) {
        play(0x66, 0, 5);
    } else if (id == 0x5D) {
        play(0x65, 0, 5);
    } else if (id == 0x5F) {
        play(0x67, 0, 5);
    } else if (id == 0x60) {
        play(0x68, 0, 5);
    } else if (id == 0x61) {
        play(0x69, 0, 5);
    } else if (id == 0x62) {
        play(0x6A, 0, 5);
    } else if (id == 0x63) {
        play(0x6B, 0, 5);
    } else if (id == 0x64) {
        play(0x6C, 0, 5);
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", playTweak__10cRiderAnim);
#ifdef SKIP_ASM
void cRiderAnim::playTweak()
{
    int id = CurrentAnimID;
    FrameRateFactor = List.findState(id)->FrameRateFactor;
    switch (id) {
    case 0xB8:
        play(0xD2, 0, 5);
        break;
    case 0xB9:
        play(0xD3, 0, 5);
        break;
    case 0xBA:
        play(0xD4, 0, 5);
        break;
    case 0xBB:
        play(0xD5, 0, 5);
        break;
    case 0xD1:
        play(0xEB, 0, 5);
        break;
    case 0xBC:
        play(0xD6, 0, 5);
        break;
    case 0xBD:
        play(0xD7, 0, 5);
        break;
    case 0xBE:
        play(0xD8, 0, 5);
        break;
    case 0xBF:
        play(0xD9, 0, 5);
        break;
    case 0xC0:
        play(0xDA, 0, 5);
        break;
    case 0xC1:
        play(0xDB, 0, 5);
        break;
    case 0xC2:
        play(0xDC, 0, 5);
        break;
    case 0xC3:
        play(0xDD, 0, 5);
        break;
    case 0xC4:
        play(0xDE, 0, 5);
        break;
    case 0xC5:
        play(0xDF, 0, 5);
        break;
    case 0xC6:
        play(0xE0, 0, 5);
        break;
    case 0xC7:
        play(0xE1, 0, 5);
        break;
    case 0xC8:
        play(0xE2, 0, 5);
        break;
    case 0xC9:
        play(0xE3, 0, 5);
        break;
    case 0xCA:
        play(0xE4, 0, 5);
        break;
    case 0xCB:
        play(0xE5, 0, 5);
        break;
    case 0xCE:
        play(0xE8, 0, 5);
        break;
    case 0xCC:
        play(0xE6, 0, 5);
        break;
    case 0xCD:
        play(0xE7, 0, 5);
        break;
    case 0xCF:
        play(0xE9, 0, 5);
        break;
    case 0xD0:
        play(0xEA, 0, 5);
        break;
    }
    FrameRateFactor = 1.0f;
}
#endif

INCLUDE_ASM("ai/boarderanim", reset__10cRiderAnim);
#ifdef SKIP_ASM
void cRiderAnim::reset()
{
    List.ring()->removeAll();
    CurrentAnimID = 0x1A6;
    FrameRateFactor = 1.0f;
    GraftingMask = 0xFFFFFFFF;
    IsFlipped = 0;
    HeadingOffset = 0.0f;
}
#endif

INCLUDE_ASM("ai/boarderanim", getClipProgress__11cAnimPlayer);
#ifdef SKIP_ASM
float cAnimPlayer::getClipProgress()
{
    return getClipStateProgress(List.findState(CurrentAnimID));
}
#endif

INCLUDE_ASM("ai/boarderanim", isAtClipStart__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isAtClipStart()
{
    return List.findState(CurrentAnimID)->Frames[0] == 0.0f;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimTweak__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimTweak()
{
    return List.findState(CurrentAnimID)->words()[1] >> 1 & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isClipFinished__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isClipFinished()
{
    cBoarderSequence* state = List.findState(CurrentAnimID);
    return state->Frames[0] >= static_cast<float>(static_cast<int>(state->Anims[0]->Unknown08->Count) - 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEventSet__11cAnimPlayeri);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEventSet(int kind)
{
    switch (kind) {
    case 1: {
        cBoarderSequence* state = List.findState(CurrentAnimID);
        if (!state) { // written out, unlike the cases below: the branch goes the other way
            return 1;
        }
        return (state->words()[1] >> 3) & 1;
    }
    case 2: {
        cBoarderSequence* state = List.findState(CurrentAnimID);
        return state ? (state->words()[1] >> 4) & 1 : 1;
    }
    case 3: {
        cBoarderSequence* state = List.findState(CurrentAnimID);
        return state ? (state->words()[1] >> 5) & 1 : 1;
    }
    case 4: {
        cBoarderSequence* state = List.findState(CurrentAnimID);
        return state ? (state->words()[1] >> 6) & 1 : 1;
    }
    case 7: {
        cBoarderSequence* state = List.findState(CurrentAnimID);
        return state ? (state->words()[1] >> 1) & 1 : 1;
    }
    case 5:
    case 6:
        return 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEventJustSet__11cAnimPlayeri);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEventJustSet(int kind)
{
    switch (kind) {
    case 1: {
        cBoarderSequence* state = List.findState(CurrentAnimID);
        if (!state) { // written out, unlike the cases below: the branch goes the other way
            return 1;
        }
        return (state->words()[0] >> 3) & 1;
    }
    case 2: {
        cBoarderSequence* state = List.findState(CurrentAnimID);
        return state ? (state->words()[0] >> 4) & 1 : 1;
    }
    case 3: {
        cBoarderSequence* state = List.findState(CurrentAnimID);
        return state ? (state->words()[0] >> 5) & 1 : 1;
    }
    case 4: {
        cBoarderSequence* state = List.findState(CurrentAnimID);
        return state ? (state->words()[0] >> 6) & 1 : 1;
    }
    case 7: {
        cBoarderSequence* state = List.findState(CurrentAnimID);
        return state ? (state->words()[0] >> 1) & 1 : 1;
    }
    case 5:
    case 6:
        return 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boarderanim", __9cHairAnimi);
#ifdef SKIP_ASM
// The hair's player: the character's row of kCharacterStateAnims.
cHairAnim::cHairAnim(int character)
{
    switch (character) {
    case 7:
    case 15:
        Style = 0;
        break;
    case 1:
    case 9:
        Style = 1;
        break;
    case 5:
    case 13:
        Style = 2;
        break;
    default:
        Style = -1;
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", setHandlers__9cHairAnimP16cBoarderSequence);
#ifdef SKIP_ASM
void cHairAnim::setHandlers(cBoarderSequence* state)
{
    state->Update = &Update;
    state->Expire = &Expire;
}
#endif

INCLUDE_ASM("ai/boarderanim", startIdle__9cHairAnim);
#ifdef SKIP_ASM
int cHairAnim::startIdle()
{
    cBoarderSequence* state = newSequence();
    state->Id = 0;
    setHandlers(state);
    tRiderSequenceInfo def;
    MEM_copy(&def, &D_002AEC68, sizeof(def));
    def.Anim = static_cast<tAIAnimClipID>(kCharacterStateAnims[Style].Unknown00[8]);
    return Start.start(state, &List, 0, 0, 0, &def);
}
#endif

INCLUDE_ASM("ai/boarderanim", startBackwardSlow__9cHairAnim);
#ifdef SKIP_ASM
int cHairAnim::startBackwardSlow()
{
    cBoarderSequence* state = newSequence();
    state->Id = 1;
    setHandlers(state);
    tRiderSequenceInfo def;
    MEM_copy(&def, &D_002AEC68, sizeof(def));
    def.Anim = static_cast<tAIAnimClipID>(kCharacterStateAnims[Style].Unknown00[0]);
    return Start.start(state, &List, 1, 0, 0, &def);
}
#endif

INCLUDE_ASM("ai/boarderanim", startForwardSlow__9cHairAnim);
#ifdef SKIP_ASM
int cHairAnim::startForwardSlow()
{
    cBoarderSequence* state = newSequence();
    state->Id = 4;
    setHandlers(state);
    tRiderSequenceInfo def;
    MEM_copy(&def, &D_002AEC68, sizeof(def));
    def.Anim = static_cast<tAIAnimClipID>(kCharacterStateAnims[Style].Unknown00[2]);
    return Start.start(state, &List, 4, 0, 0, &def);
}
#endif

INCLUDE_ASM("ai/boarderanim", startBackwardFast__9cHairAnim);
#ifdef SKIP_ASM
int cHairAnim::startBackwardFast()
{
    cBoarderSequence* state = newSequence();
    state->Id = 1;
    setHandlers(state);
    tRiderSequenceInfo def;
    MEM_copy(&def, &D_002AEC68, sizeof(def));
    def.Anim = static_cast<tAIAnimClipID>(kCharacterStateAnims[Style].Unknown00[1]);
    return Start.start(state, &List, 1, 0, 0, &def);
}
#endif

INCLUDE_ASM("ai/boarderanim", startForwardFast__9cHairAnim);
#ifdef SKIP_ASM
int cHairAnim::startForwardFast()
{
    cBoarderSequence* state = newSequence();
    state->Id = 4;
    setHandlers(state);
    tRiderSequenceInfo def;
    MEM_copy(&def, &D_002AEC68, sizeof(def));
    def.Anim = static_cast<tAIAnimClipID>(kCharacterStateAnims[Style].Unknown00[3]);
    return Start.start(state, &List, 4, 0, 0, &def);
}
#endif

INCLUDE_ASM("ai/boarderanim", startSideNegative__9cHairAnim);
#ifdef SKIP_ASM
int cHairAnim::startSideNegative()
{
    cBoarderSequence* state = newSequence();
    state->Id = 6;
    setHandlers(state);
    tRiderSequenceInfo def;
    MEM_copy(&def, &D_002AEC68, sizeof(def));
    def.Anim = static_cast<tAIAnimClipID>(kCharacterStateAnims[Style].Unknown00[4]);
    return Start.start(state, &List, 6, 0, 0, &def);
}
#endif

INCLUDE_ASM("ai/boarderanim", startSidePositive__9cHairAnim);
#ifdef SKIP_ASM
int cHairAnim::startSidePositive()
{
    cBoarderSequence* state = newSequence();
    state->Id = 7;
    setHandlers(state);
    tRiderSequenceInfo def;
    MEM_copy(&def, &D_002AEC68, sizeof(def));
    def.Anim = static_cast<tAIAnimClipID>(kCharacterStateAnims[Style].Unknown00[5]);
    return Start.start(state, &List, 7, 0, 0, &def);
}
#endif

INCLUDE_ASM("ai/boarderanim", startRising__9cHairAnim);
#ifdef SKIP_ASM
int cHairAnim::startRising()
{
    cBoarderSequence* state = newSequence();
    state->Id = 3;
    setHandlers(state);
    tRiderSequenceInfo def;
    MEM_copy(&def, &D_002AEC68, sizeof(def));
    def.Anim = static_cast<tAIAnimClipID>(kCharacterStateAnims[Style].Unknown00[7]);
    return Start.start(state, &List, 3, 0, 0, &def);
}
#endif

INCLUDE_ASM("ai/boarderanim", startFalling__9cHairAnim);
#ifdef SKIP_ASM
int cHairAnim::startFalling()
{
    cBoarderSequence* state = newSequence();
    state->Id = 8;
    setHandlers(state);
    tRiderSequenceInfo def;
    MEM_copy(&def, &D_002AEC68, sizeof(def));
    def.Anim = static_cast<tAIAnimClipID>(kCharacterStateAnims[Style].Unknown00[6]);
    return Start.start(state, &List, 8, 0, 0, &def);
}
#endif

INCLUDE_ASM("ai/boarderanim", _GLOBAL_$I$initSequence__14cSequenceStartP16cBoarderSequenceP17cSkelSequenceListiiiPC18tRiderSequenceInfo);

INCLUDE_ASM("ai/boarderanim", getUpdate__9cHairAnim);
#ifdef SKIP_ASM
cSequenceUpdate* cHairAnim::getUpdate()
{
    return &Update;
}
#endif

INCLUDE_ASM("ai/boarderanim", getUpdateTakeoff__10cRiderAnim);
#ifdef SKIP_ASM
cSequenceUpdate* cRiderAnim::getUpdateTakeoff()
{
    return &UpdateTakeoff;
}
#endif

INCLUDE_ASM("ai/boarderanim", getUpdateNone__10cRiderAnim);
#ifdef SKIP_ASM
cSequenceUpdate* cRiderAnim::getUpdateNone()
{
    return &UpdateNone;
}
#endif

INCLUDE_ASM("ai/boarderanim", getUpdateRail__10cRiderAnim);
#ifdef SKIP_ASM
cSequenceUpdate* cRiderAnim::getUpdateRail()
{
    return &UpdateRail;
}
#endif

INCLUDE_ASM("ai/boarderanim", getUpdatePrewind__10cRiderAnim);
#ifdef SKIP_ASM
cSequenceUpdate* cRiderAnim::getUpdatePrewind()
{
    return &UpdatePrewind;
}
#endif

INCLUDE_ASM("ai/boarderanim", getUpdateCrouch__10cRiderAnim);
#ifdef SKIP_ASM
cSequenceUpdate* cRiderAnim::getUpdateCrouch()
{
    return &UpdateCrouch;
}
#endif

INCLUDE_ASM("ai/boarderanim", getUpdateGateRock__10cRiderAnim);
#ifdef SKIP_ASM
cSequenceUpdate* cRiderAnim::getUpdateGateRock()
{
    return &UpdateGateRock;
}
#endif

INCLUDE_ASM("ai/boarderanim", getUpdateHoldMark__10cRiderAnim);
#ifdef SKIP_ASM
cSequenceUpdate* cRiderAnim::getUpdateHoldMark()
{
    return &UpdateHoldMark;
}
#endif

INCLUDE_ASM("ai/boarderanim", getUpdateSwitch__10cRiderAnim);
#ifdef SKIP_ASM
cSequenceUpdate* cRiderAnim::getUpdateSwitch()
{
    return &UpdateSwitch;
}
#endif

INCLUDE_ASM("ai/boarderanim", getUpdateAirAdjust__10cRiderAnim);
#ifdef SKIP_ASM
cSequenceUpdate* cRiderAnim::getUpdateAirAdjust()
{
    return &UpdateAirAdjust;
}
#endif

INCLUDE_ASM("ai/boarderanim", getUpdateAirCycle__10cRiderAnim);
#ifdef SKIP_ASM
cSequenceUpdate* cRiderAnim::getUpdateAirCycle()
{
    return &UpdateAirCycle;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEvent14JustSet__11cAnimPlayer);
#ifdef SKIP_ASM
int cAnimPlayer::isCurrentAnimEvent14JustSet()
{
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    cBoarderSequence* state = List.findState(CurrentAnimID);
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
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0x13;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory18__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory18()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0x12;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory17__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory17()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0x11;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory16__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory16()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0x10;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory15__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory15()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0xF;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory14__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory14()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0xE;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory13__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory13()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0xD;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory12__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory12()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0xC;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory11__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory11()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0xB;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory10__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory10()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0xA;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory9__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory9()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0x9;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory8__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory8()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0x8;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory7__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory7()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0x7;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory6__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory6()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0x6;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory5__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory5()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0x5;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory4__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory4()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0x4;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory3__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory3()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0x3;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory2__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory2()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0x2;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory1__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory1()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0x1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimCategory0__11cAnimPlayer);
#ifdef SKIP_ASM
bool cAnimPlayer::isCurrentAnimCategory0()
{
    return gRiderSequenceInfo[CurrentAnimID].AnimCategory == 0x0;
}
#endif

INCLUDE_ASM("ai/boarderanim", stopAll__11cAnimPlayer);
#ifdef SKIP_ASM
void cAnimPlayer::stopAll()
{
    List.ring()->removeAll();
    CurrentAnimID = 0x1A6;
    FrameRateFactor = 1.0f;
    GraftingMask = 0xFFFFFFFF;
    IsFlipped = 0;
    HeadingOffset = 0.0f;
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
tUnknownStartRow kCharacterStateAnims[3] = {
    { { 343, 344, 346, 347, 348, 349, 350, 345, 342 } }, { { 352, 353, 355, 356, 357, 358, 359, 354, 351 } },
    { { 361, 362, 364, 365, 366, 367, 368, 363, 360 } },
};

// What a hair sequence's description starts as.
tRiderSequenceInfo D_002AEC68 = RIDER_SEQUENCE(0, 19, 136);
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
    RIDER_SEQUENCE(58, 14, 0x81),
    RIDER_SEQUENCE(58, 14, 0x81),
    RIDER_SEQUENCE(57, 14, 0x80),
    RIDER_SEQUENCE(201, 14, 0x80),
    RIDER_SEQUENCE(203, 14, 0x60),
    RIDER_SEQUENCE(204, 14, 0x60),
    RIDER_SEQUENCE(205, 14, 0x60),
    RIDER_SEQUENCE(206, 14, 0x60),
    RIDER_SEQUENCE(207, 14, 0x60),
    RIDER_SEQUENCE(208, 14, 0x60),
    RIDER_SEQUENCE(209, 14, 0x60),
    RIDER_SEQUENCE(210, 14, 0x60),
    RIDER_SEQUENCE(211, 14, 0x60),
    RIDER_SEQUENCE(212, 14, 0x60),
    RIDER_SEQUENCE(202, 14, 0x68),
    RIDER_SEQUENCE(213, 14, 0x68),
    RIDER_SEQUENCE(214, 14, 0x60),
    RIDER_SEQUENCE(215, 14, 0x68),
    RIDER_SEQUENCE(216, 14, 0x68),
    RIDER_SEQUENCE(217, 14, 0x68),
    RIDER_SEQUENCE(218, 14, 0x68),
    RIDER_SEQUENCE(219, 14, 0x68),
    RIDER_SEQUENCE(220, 14, 0x68),
    RIDER_SEQUENCE(228, 14, 0x60),
    RIDER_SEQUENCE(229, 14, 0x60),
    RIDER_SEQUENCE(230, 14, 0x60),
    RIDER_SEQUENCE(231, 14, 0x60),
    RIDER_SEQUENCE(232, 14, 0x60),
    RIDER_SEQUENCE(233, 14, 0x60),
    RIDER_SEQUENCE(234, 14, 0x60),
    RIDER_SEQUENCE(235, 14, 0x60),
    RIDER_SEQUENCE(236, 14, 0x60),
    RIDER_SEQUENCE(237, 14, 0x60),
    RIDER_SEQUENCE(238, 14, 0x60),
    RIDER_SEQUENCE(239, 14, 0x60),
    RIDER_SEQUENCE(240, 14, 0x60),
    RIDER_SEQUENCE(241, 14, 0x60),
    RIDER_SEQUENCE(242, 14, 0x60),
    RIDER_SEQUENCE(243, 14, 0x60),
    RIDER_SEQUENCE(244, 14, 0x60),
    RIDER_SEQUENCE(245, 14, 0x60),
    RIDER_SEQUENCE(246, 14, 0x60),
    RIDER_SEQUENCE(247, 14, 0x60),
    RIDER_SEQUENCE(248, 14, 0x60),
    RIDER_SEQUENCE(249, 14, 0x60),
    RIDER_SEQUENCE(221, 14, 0x60),
    RIDER_SEQUENCE(222, 14, 0x60),
    RIDER_SEQUENCE(223, 14, 0x60),
    RIDER_SEQUENCE(224, 14, 0x60),
    RIDER_SEQUENCE(225, 14, 0x60),
    RIDER_SEQUENCE(226, 14, 0x60),
    RIDER_SEQUENCE(227, 14, 0x60),
    RIDER_SEQUENCE(106, 2, 0x101),
    RIDER_SEQUENCE(101, 2, 0x1),
    RIDER_SEQUENCE(102, 2, 0x0),
    RIDER_SEQUENCE(96, 2, 0x101),
    RIDER_SEQUENCE(103, 2, 0x0),
    RIDER_SEQUENCE(104, 2, 0x0),
    RIDER_SEQUENCE(108, 6, 0x100),
    RIDER_SEQUENCE(111, 6, 0x100),
    RIDER_SEQUENCE(117, 6, 0x100),
    RIDER_SEQUENCE(115, 6, 0x100),
    RIDER_SEQUENCE(114, 6, 0x100),
    RIDER_SEQUENCE(93, 6, 0x100),
    RIDER_SEQUENCE(95, 6, 0x100),
    RIDER_SEQUENCE(94, 6, 0x100),
    RIDER_SEQUENCE(119, 6, 0x100),
    RIDER_SEQUENCE(120, 6, 0x100),
    RIDER_SEQUENCE(121, 6, 0x100),
    RIDER_SEQUENCE(26, 6, 0x108),
    RIDER_SEQUENCE(68, 7, 0x81),
    RIDER_SEQUENCE(75, 7, 0x81),
    RIDER_SEQUENCE(76, 7, 0x81),
    RIDER_SEQUENCE(77, 7, 0x81),
    RIDER_SEQUENCE(78, 7, 0x81),
    RIDER_SEQUENCE(79, 7, 0x81),
    RIDER_SEQUENCE(80, 7, 0x81),
    RIDER_SEQUENCE(81, 7, 0x81),
    RIDER_SEQUENCE(83, 7, 0x81),
    RIDER_SEQUENCE(82, 7, 0x81),
    RIDER_SEQUENCE(84, 2, 0x80),
    RIDER_SEQUENCE(27, 0, 0x101),
    RIDER_SEQUENCE(66, 0, 0x101),
    RIDER_SEQUENCE(0, 0, 0x100),
    RIDER_SEQUENCE(25, 0, 0x0),
    RIDER_SEQUENCE(9, 12, 0x80),
    RIDER_SEQUENCE(10, 12, 0x80),
    RIDER_SEQUENCE(11, 12, 0x80),
    RIDER_SEQUENCE(12, 12, 0x80),
    RIDER_SEQUENCE(13, 12, 0x80),
    RIDER_SEQUENCE(14, 12, 0x80),
    RIDER_SEQUENCE(15, 12, 0x80),
    RIDER_SEQUENCE(16, 12, 0x80),
    RIDER_SEQUENCE(1, 13, 0x88),
    RIDER_SEQUENCE(2, 13, 0x88),
    RIDER_SEQUENCE(3, 13, 0x88),
    RIDER_SEQUENCE(4, 13, 0x88),
    RIDER_SEQUENCE(5, 13, 0x88),
    RIDER_SEQUENCE(6, 13, 0x88),
    RIDER_SEQUENCE(7, 13, 0x88),
    RIDER_SEQUENCE(8, 13, 0x88),
    RIDER_SEQUENCE(17, 12, 0xE0),
    RIDER_SEQUENCE(18, 12, 0xE0),
    RIDER_SEQUENCE(19, 12, 0xE0),
    RIDER_SEQUENCE(20, 12, 0xE0),
    RIDER_SEQUENCE(21, 12, 0xE0),
    RIDER_SEQUENCE(22, 12, 0xE0),
    RIDER_SEQUENCE(23, 12, 0xE0),
    RIDER_SEQUENCE(24, 12, 0xE0),
    RIDER_SEQUENCE(85, 8, 0x100),
    RIDER_SEQUENCE(88, 8, 0x100),
    RIDER_SEQUENCE(89, 8, 0x100),
    RIDER_SEQUENCE(90, 8, 0x100),
    RIDER_SEQUENCE(91, 8, 0x100),
    RIDER_SEQUENCE(92, 8, 0x100),
    RIDER_SEQUENCE(36, 1, 0x0),
    RIDER_SEQUENCE(35, 1, 0x0),
    RIDER_SEQUENCE(31, 1, 0x0),
    RIDER_SEQUENCE(32, 1, 0x0),
    RIDER_SEQUENCE(33, 1, 0x0),
    RIDER_SEQUENCE(34, 1, 0x0),
    RIDER_SEQUENCE(37, 18, 0x108),
    RIDER_SEQUENCE(39, 18, 0x108),
    RIDER_SEQUENCE(40, 18, 0x108),
    RIDER_SEQUENCE(38, 17, 0x108),
    RIDER_SEQUENCE(54, 17, 0x100),
    RIDER_SEQUENCE(41, 17, 0x100),
    RIDER_SEQUENCE(42, 17, 0x100),
    RIDER_SEQUENCE(43, 17, 0x100),
    RIDER_SEQUENCE(44, 17, 0x100),
    RIDER_SEQUENCE(45, 17, 0x100),
    RIDER_SEQUENCE(46, 17, 0x100),
    RIDER_SEQUENCE(47, 18, 0x100),
    RIDER_SEQUENCE(48, 18, 0x100),
    RIDER_SEQUENCE(49, 18, 0x100),
    RIDER_SEQUENCE(50, 18, 0x100),
    RIDER_SEQUENCE(51, 18, 0x100),
    RIDER_SEQUENCE(52, 18, 0x100),
    RIDER_SEQUENCE(53, 5, 0x0),
    RIDER_SEQUENCE(59, 5, 0x0),
    RIDER_SEQUENCE(60, 5, 0x0),
    RIDER_SEQUENCE(62, 5, 0x0),
    RIDER_SEQUENCE(63, 5, 0x0),
    RIDER_SEQUENCE(64, 5, 0x0),
    RIDER_SEQUENCE(55, 5, 0x100),
    RIDER_SEQUENCE(56, 5, 0x100),
    RIDER_SEQUENCE(61, 5, 0x0),
    RIDER_SEQUENCE(65, 5, 0x0),
    RIDER_SEQUENCE(146, 10, 0x9),
    RIDER_SEQUENCE(146, 10, 0x9),
    RIDER_SEQUENCE(143, 10, 0x1),
    RIDER_SEQUENCE(140, 10, 0x1),
    RIDER_SEQUENCE(193, 11, 0x60),
    RIDER_SEQUENCE(194, 11, 0x60),
    RIDER_SEQUENCE(195, 11, 0x60),
    RIDER_SEQUENCE(196, 11, 0x60),
    RIDER_SEQUENCE(197, 11, 0x60),
    RIDER_SEQUENCE(198, 11, 0x60),
    RIDER_SEQUENCE(199, 11, 0x60),
    RIDER_SEQUENCE(200, 11, 0x60),
    RIDER_SEQUENCE(178, 10, 0x81),
    RIDER_SEQUENCE(173, 10, 0x81),
    RIDER_SEQUENCE(161, 10, 0x81),
    RIDER_SEQUENCE(162, 10, 0x81),
    RIDER_SEQUENCE(163, 10, 0x81),
    RIDER_SEQUENCE(164, 10, 0x81),
    RIDER_SEQUENCE(174, 10, 0x81),
    RIDER_SEQUENCE(175, 10, 0x81),
    RIDER_SEQUENCE(176, 10, 0x81),
    RIDER_SEQUENCE(177, 10, 0x81),
    RIDER_SEQUENCE(179, 10, 0x81),
    RIDER_SEQUENCE(180, 10, 0x81),
    RIDER_SEQUENCE(181, 10, 0x81),
    RIDER_SEQUENCE(182, 10, 0x81),
    RIDER_SEQUENCE(192, 12, 0x80),
    RIDER_SEQUENCE(191, 12, 0x80),
    RIDER_SEQUENCE(183, 12, 0x80),
    RIDER_SEQUENCE(184, 12, 0x80),
    RIDER_SEQUENCE(185, 12, 0x80),
    RIDER_SEQUENCE(186, 12, 0x80),
    RIDER_SEQUENCE(187, 12, 0x80),
    RIDER_SEQUENCE(188, 12, 0x80),
    RIDER_SEQUENCE(189, 12, 0x80),
    RIDER_SEQUENCE(190, 12, 0x80),
    RIDER_SEQUENCE(290, 15, 0xF0),
    RIDER_SEQUENCE(291, 15, 0xF0),
    RIDER_SEQUENCE(292, 15, 0xF0),
    RIDER_SEQUENCE(293, 15, 0xF0),
    RIDER_SEQUENCE(294, 15, 0xF0),
    RIDER_SEQUENCE(295, 15, 0xF0),
    RIDER_SEQUENCE(296, 15, 0xF0),
    RIDER_SEQUENCE(297, 15, 0xF0),
    RIDER_SEQUENCE(298, 15, 0xF0),
    RIDER_SEQUENCE(299, 15, 0xF0),
    RIDER_SEQUENCE(300, 15, 0xF0),
    RIDER_SEQUENCE(302, 15, 0xF0),
    RIDER_SEQUENCE(303, 15, 0xF0),
    RIDER_SEQUENCE(301, 15, 0xF0),
    RIDER_SEQUENCE(304, 15, 0xF0),
    RIDER_SEQUENCE(305, 15, 0xF0),
    RIDER_SEQUENCE(306, 15, 0xF0),
    RIDER_SEQUENCE(307, 15, 0xF0),
    RIDER_SEQUENCE(308, 15, 0xF0),
    RIDER_SEQUENCE(309, 15, 0xF0),
    RIDER_SEQUENCE(310, 15, 0xF0),
    RIDER_SEQUENCE(311, 15, 0xF0),
    RIDER_SEQUENCE(312, 15, 0xF0),
    RIDER_SEQUENCE(313, 15, 0xF0),
    RIDER_SEQUENCE(314, 15, 0xF0),
    RIDER_SEQUENCE(315, 15, 0xF0),
    RIDER_SEQUENCE(316, 16, 0x70),
    RIDER_SEQUENCE(317, 16, 0x70),
    RIDER_SEQUENCE(318, 16, 0x70),
    RIDER_SEQUENCE(319, 16, 0x70),
    RIDER_SEQUENCE(320, 16, 0x70),
    RIDER_SEQUENCE(321, 16, 0x70),
    RIDER_SEQUENCE(322, 16, 0x70),
    RIDER_SEQUENCE(323, 16, 0x70),
    RIDER_SEQUENCE(324, 16, 0x70),
    RIDER_SEQUENCE(325, 16, 0x70),
    RIDER_SEQUENCE(326, 16, 0x70),
    RIDER_SEQUENCE(328, 16, 0x70),
    RIDER_SEQUENCE(329, 16, 0x70),
    RIDER_SEQUENCE(327, 16, 0x70),
    RIDER_SEQUENCE(330, 16, 0x70),
    RIDER_SEQUENCE(331, 16, 0x70),
    RIDER_SEQUENCE(332, 16, 0x70),
    RIDER_SEQUENCE(333, 16, 0x70),
    RIDER_SEQUENCE(334, 16, 0x70),
    RIDER_SEQUENCE(335, 16, 0x70),
    RIDER_SEQUENCE(336, 16, 0x70),
    RIDER_SEQUENCE(337, 16, 0x70),
    RIDER_SEQUENCE(338, 16, 0x70),
    RIDER_SEQUENCE(339, 16, 0x70),
    RIDER_SEQUENCE(340, 16, 0x70),
    RIDER_SEQUENCE(341, 16, 0x70),
    RIDER_SEQUENCE(126, 3, 0x100),
    RIDER_SEQUENCE(268, 3, 0x0),
    RIDER_SEQUENCE(269, 3, 0x8),
    RIDER_SEQUENCE(270, 3, 0x0),
    RIDER_SEQUENCE(271, 3, 0x8),
    RIDER_SEQUENCE(272, 3, 0x0),
    RIDER_SEQUENCE(273, 3, 0x8),
    RIDER_SEQUENCE(274, 3, 0x0),
    RIDER_SEQUENCE(275, 3, 0x8),
    RIDER_SEQUENCE(276, 3, 0x0),
    RIDER_SEQUENCE(277, 3, 0x8),
    RIDER_SEQUENCE(278, 3, 0x0),
    RIDER_SEQUENCE(279, 3, 0x8),
    RIDER_SEQUENCE(280, 3, 0x0),
    RIDER_SEQUENCE(281, 3, 0x8),
    RIDER_SEQUENCE(250, 3, 0x0),
    RIDER_SEQUENCE(251, 3, 0x8),
    RIDER_SEQUENCE(252, 3, 0x0),
    RIDER_SEQUENCE(253, 3, 0x8),
    RIDER_SEQUENCE(254, 3, 0x0),
    RIDER_SEQUENCE(255, 3, 0x8),
    RIDER_SEQUENCE(256, 3, 0x0),
    RIDER_SEQUENCE(257, 3, 0x8),
    RIDER_SEQUENCE(258, 3, 0x0),
    RIDER_SEQUENCE(259, 3, 0x8),
    RIDER_SEQUENCE(260, 3, 0x0),
    RIDER_SEQUENCE(261, 3, 0x8),
    RIDER_SEQUENCE(262, 3, 0x0),
    RIDER_SEQUENCE(263, 3, 0x8),
    RIDER_SEQUENCE(264, 3, 0x0),
    RIDER_SEQUENCE(265, 3, 0x8),
    RIDER_SEQUENCE(266, 3, 0x0),
    RIDER_SEQUENCE(267, 3, 0x8),
    RIDER_SEQUENCE(282, 3, 0x0),
    RIDER_SEQUENCE(283, 3, 0x8),
    RIDER_SEQUENCE(284, 3, 0x0),
    RIDER_SEQUENCE(285, 3, 0x8),
    RIDER_SEQUENCE(286, 3, 0x0),
    RIDER_SEQUENCE(287, 3, 0x8),
    RIDER_SEQUENCE(288, 3, 0x0),
    RIDER_SEQUENCE(289, 3, 0x8),
    RIDER_SEQUENCE(369, 14, 0x60),
    RIDER_SEQUENCE(370, 14, 0x60),
    RIDER_SEQUENCE(371, 14, 0x60),
    RIDER_SEQUENCE(372, 14, 0x68),
    RIDER_SEQUENCE(373, 14, 0x68),
    RIDER_SEQUENCE(374, 14, 0x68),
    RIDER_SEQUENCE(375, 14, 0x60),
    RIDER_SEQUENCE(376, 14, 0x60),
    RIDER_SEQUENCE(377, 14, 0x60),
    RIDER_SEQUENCE(378, 14, 0x60),
    RIDER_SEQUENCE(379, 14, 0x60),
    RIDER_SEQUENCE(380, 14, 0x60),
    RIDER_SEQUENCE(381, 14, 0x60),
    RIDER_SEQUENCE(382, 14, 0x60),
    RIDER_SEQUENCE(383, 14, 0x60),
    RIDER_SEQUENCE(384, 14, 0x60),
    RIDER_SEQUENCE(385, 14, 0x60),
    RIDER_SEQUENCE(387, 14, 0x60),
    RIDER_SEQUENCE(389, 14, 0x60),
    RIDER_SEQUENCE(386, 14, 0x68),
    RIDER_SEQUENCE(388, 14, 0x68),
    RIDER_SEQUENCE(390, 14, 0x68),
    RIDER_SEQUENCE(391, 14, 0x60),
    RIDER_SEQUENCE(392, 14, 0x60),
    RIDER_SEQUENCE(393, 14, 0x60),
    RIDER_SEQUENCE(394, 14, 0x60),
    RIDER_SEQUENCE(395, 14, 0x60),
    RIDER_SEQUENCE(396, 14, 0x60),
    RIDER_SEQUENCE(397, 14, 0x60),
    RIDER_SEQUENCE(398, 14, 0x60),
    RIDER_SEQUENCE(399, 14, 0x60),
    RIDER_SEQUENCE(400, 14, 0x60),
    RIDER_SEQUENCE(401, 14, 0x60),
    RIDER_SEQUENCE(402, 14, 0x60),
    RIDER_SEQUENCE(403, 14, 0x60),
    RIDER_SEQUENCE(404, 14, 0x68),
    RIDER_SEQUENCE(405, 14, 0x68),
    RIDER_SEQUENCE(406, 14, 0x68),
    RIDER_SEQUENCE(407, 14, 0x60),
    RIDER_SEQUENCE(408, 14, 0x60),
    RIDER_SEQUENCE(409, 14, 0x60),
    RIDER_SEQUENCE(410, 14, 0x60),
    RIDER_SEQUENCE(411, 14, 0x60),
    RIDER_SEQUENCE(412, 14, 0x60),
    RIDER_SEQUENCE(413, 14, 0x60),
    RIDER_SEQUENCE(414, 14, 0x60),
    RIDER_SEQUENCE(415, 14, 0x60),
    RIDER_SEQUENCE(416, 14, 0x60),
    RIDER_SEQUENCE(417, 14, 0x60),
    RIDER_SEQUENCE(418, 14, 0x60),
    RIDER_SEQUENCE(419, 14, 0x60),
    RIDER_SEQUENCE(420, 14, 0x68),
    RIDER_SEQUENCE(421, 14, 0x60),
    RIDER_SEQUENCE(422, 14, 0x60),
    RIDER_SEQUENCE(423, 14, 0x60),
    RIDER_SEQUENCE(424, 14, 0x60),
    RIDER_SEQUENCE(425, 14, 0x60),
    RIDER_SEQUENCE(426, 14, 0x60),
    RIDER_SEQUENCE(427, 14, 0x60),
    RIDER_SEQUENCE(428, 14, 0x60),
    RIDER_SEQUENCE(429, 14, 0x60),
    RIDER_SEQUENCE(430, 14, 0x60),
    RIDER_SEQUENCE(431, 14, 0x60),
    RIDER_SEQUENCE(432, 14, 0x60),
    RIDER_SEQUENCE(433, 14, 0x60),
    RIDER_SEQUENCE(434, 14, 0x68),
    RIDER_SEQUENCE(435, 14, 0x68),
    RIDER_SEQUENCE(436, 14, 0x68),
    RIDER_SEQUENCE(437, 14, 0x60),
    RIDER_SEQUENCE(438, 14, 0x60),
    RIDER_SEQUENCE(439, 14, 0x60),
    RIDER_SEQUENCE(440, 14, 0x60),
    RIDER_SEQUENCE(441, 14, 0x60),
    RIDER_SEQUENCE(442, 14, 0x60),
    RIDER_SEQUENCE(443, 14, 0x60),
    RIDER_SEQUENCE(444, 14, 0x60),
    RIDER_SEQUENCE(445, 14, 0x60),
    RIDER_SEQUENCE(446, 14, 0x60),
    RIDER_SEQUENCE(447, 14, 0x60),
    RIDER_SEQUENCE(448, 14, 0x60),
    RIDER_SEQUENCE(449, 14, 0x60),
    RIDER_SEQUENCE(450, 14, 0x68),
    RIDER_SEQUENCE(451, 14, 0x60),
    RIDER_SEQUENCE(452, 14, 0x60),
    RIDER_SEQUENCE(453, 14, 0x60),
    RIDER_SEQUENCE(454, 14, 0x60),
    RIDER_SEQUENCE(455, 14, 0x60),
    RIDER_SEQUENCE(456, 14, 0x60),
    RIDER_SEQUENCE(457, 14, 0x60),
    RIDER_SEQUENCE(458, 14, 0x60),
    RIDER_SEQUENCE(459, 14, 0x60),
    RIDER_SEQUENCE(460, 14, 0x60),
    RIDER_SEQUENCE(461, 14, 0x60),
    RIDER_SEQUENCE(462, 14, 0x60),
    RIDER_SEQUENCE(463, 14, 0x60),
    RIDER_SEQUENCE(464, 14, 0x68),
    RIDER_SEQUENCE(465, 14, 0x68),
    RIDER_SEQUENCE(466, 14, 0x68),
    RIDER_SEQUENCE(467, 14, 0x60),
    RIDER_SEQUENCE(468, 14, 0x60),
    RIDER_SEQUENCE(469, 14, 0x60),
    RIDER_SEQUENCE(470, 14, 0x60),
    RIDER_SEQUENCE(471, 14, 0x60),
    RIDER_SEQUENCE(472, 14, 0x60),
    RIDER_SEQUENCE(473, 14, 0x60),
    RIDER_SEQUENCE(474, 14, 0x60),
    RIDER_SEQUENCE(475, 14, 0x60),
    RIDER_SEQUENCE(476, 14, 0x60),
    RIDER_SEQUENCE(477, 14, 0x60),
    RIDER_SEQUENCE(478, 14, 0x60),
    RIDER_SEQUENCE(479, 14, 0x60),
    RIDER_SEQUENCE(480, 14, 0x68),
    RIDER_SEQUENCE(481, 14, 0x68),
    RIDER_SEQUENCE(482, 14, 0x68),
    RIDER_SEQUENCE(483, 14, 0x60),
    RIDER_SEQUENCE(484, 14, 0x60),
    RIDER_SEQUENCE(485, 14, 0x60),
    RIDER_SEQUENCE(486, 14, 0x60),
    RIDER_SEQUENCE(487, 14, 0x60),
    RIDER_SEQUENCE(488, 14, 0x60),
    RIDER_SEQUENCE(489, 14, 0x60),
    RIDER_SEQUENCE(490, 14, 0x60),
    RIDER_SEQUENCE(491, 14, 0x60),
    RIDER_SEQUENCE(492, 14, 0x60),
    RIDER_SEQUENCE(493, 14, 0x0),
    RIDER_SEQUENCE(494, 14, 0x0),
    RIDER_SEQUENCE(495, 14, 0x0),
    RIDER_SEQUENCE(496, 14, 0x0),
    RIDER_SEQUENCE(497, 14, 0x0),
    RIDER_SEQUENCE(498, 14, 0x0),
    RIDER_SEQUENCE(499, 14, 0x0),
    RIDER_SEQUENCE(500, 14, 0x0),
    RIDER_SEQUENCE(501, 14, 0x0),
    RIDER_SEQUENCE(502, 14, 0x0),
    RIDER_SEQUENCE(503, 14, 0x0),
    RIDER_SEQUENCE(504, 14, 0x0),
    RIDER_SEQUENCE(505, 14, 0x0),
    RIDER_SEQUENCE(506, 14, 0x0),
    RIDER_SEQUENCE(507, 14, 0x0),
    RIDER_SEQUENCE(508, 14, 0x0),
    RIDER_SEQUENCE(509, 14, 0x0),
    RIDER_SEQUENCE(510, 14, 0x0),
    RIDER_SEQUENCE(511, 14, 0x0),
    RIDER_SEQUENCE(512, 14, 0x0),
};
#endif
