// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "splinepathnode.h"
#endif
#include "bxassert.h"
#include "object/splinepathnode.h"
#include "object/nodereplay.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "main/game.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "render/ps2graphicsman.h"
#include "render/unknown295e90.h"
#include "_Unknown/tu_0019CC48.h"
#include "_Unknown/tu_00218710.h"
#include "realmem.h"
#include "ui/overlaycolours.h"

// Descriptive names. The alignment test survives from an assertion on a matrix operand.
static inline const t4Matrix& checkAligned(const t4Matrix& m)
{
    ASSERT((reinterpret_cast<int>(&m) & 0xF) == 0);
    return m;
}
static inline t4Vector getRowPosition(const t4Matrix& m)
{
    return t4Vector(m.Rows[3].x(), m.Rows[3].y(), m.Rows[3].z(), m.Rows[3].w());
}

// A rider as func_001E7538 reads it (descriptive names; src/ai/boarder.h is still Tricky's layout).
struct tPathModelEntry { // the course's table of models
    tUVScrollModel* Model;
    int Unknown04;
};
cAnimObjectNode& func_00186198(cControllerNode& node);
void func_001BD9C0(tLightMats* lights);
struct tPathBoarder {
    char Unknown00[0x9C];
    int Unknown9C;
    char UnknownA0[0x20];
    t4Vector Position;
};
struct tPathRider {
    tPathBoarder* Boarder;
};
// The AI manager as func_001E7538 reads it (descriptive names).
struct tPathRiders {
    int getNumPlayers() const { return NumPlayers; }
    char Unknown00[0x80];
    int NumPlayers;
    char Unknown84[0xC];
    tPathRider* Riders[1];
};
#endif

INCLUDE_ASM("object/splinepathnode", __15cSplinePathNodeiP15tInstanceRecordPC15tSplinePathData);
#ifdef SKIP_ASM
cSplinePathNode::cSplinePathNode(int bucket, tInstanceRecord* inst, const tSplinePathData* data)
    : cBxSortObjNode(bucket, 0x18)
{
    Instance = inst;
    NumPoses = data->NumPoses;
    Unknown34 = data->Unknown10;
    Unknown38 = data->Unknown14;
    Unknown44 = data->Unknown20;
    Unknown3C = data->Unknown24 != 0;
    Poses = new ("SplinePathModelPoses", 0x40000000) tSplinePathPose[NumPoses];
    Path.func_00218840(data->Path.Index);
    Unknown40 = 0;
    Speed = data->Speed * 100.0f / 60.0f;
    Spacing = Path.getLength() / NumPoses;
    Distance = 0.0f;
    Unknown54 = tUnknown1FA108(data->Unknown28, data->Unknown2C, data->Unknown30, data->Unknown34);
    for (int i = 0; i < NumPoses; i++) {
        Poses[i].Position = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
        Poses[i].Rotation = t3Vector(0.0f, 0.0f, 0.0f);
    }
    Unknown80 = t4Vector(Instance->m_fvMin, 1.0f)
                - getRowPosition(checkAligned(Instance->m_fmTransform));
    Unknown90 = t4Vector(Instance->m_fvMax, 1.0f)
                - getRowPosition(checkAligned(Instance->m_fmTransform));
    Unknown90.w() = 1.0f;
    Unknown80.w() = 1.0f;
    if (NumPoses == 1 && Instance->m_pActiveNode && (Instance->m_iFlags & 0x80)) {
        Instance->m_pActiveNode->func_00122C30();
    }
    Instance->m_iFlags &= ~6u;
}
#endif

INCLUDE_ASM("object/splinepathnode", __15cSplinePathNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// 95.45%: checked against the assembly; the behaviour is the same; the order of a vector copy differs.
cSplinePathNode::cSplinePathNode(int bucket, cBxReplayFrame* data)
    : cBxSortObjNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cSplinePathNodeState*>(this)), sizeof(cSplinePathNodeState));
    ASSERT(cSplinePathNodeState::StateSize == sizeof(cSplinePathNodeState));
    Instance = reinterpret_cast<tInstanceRecord*>(func_00197C30(data, data));
    Unknown80 = t4Vector(Instance->m_fvMin, 1.0f)
                - getRowPosition(checkAligned(Instance->m_fmTransform));
    Unknown90 = t4Vector(Instance->m_fvMax, 1.0f)
                - getRowPosition(checkAligned(Instance->m_fmTransform));
    Unknown90.w() = 1.0f;
    Unknown80.w() = 1.0f;
    Poses = new ("SplinePathModelPoses", 0x40000000) tSplinePathPose[NumPoses];
    data->read(reinterpret_cast<char*>(Poses), NumPoses * sizeof(tSplinePathPose));
    Path.func_00218E78(data);
}
#endif

INCLUDE_ASM("object/splinepathnode", _$_15cSplinePathNode);
#ifdef SKIP_ASM
cSplinePathNode::~cSplinePathNode()
{
    delete[] Poses;
}
#endif

INCLUDE_ASM("object/splinepathnode", update__15cSplinePathNode);
#ifdef SKIP_ASM
// 94.23%: checked against the assembly; the behaviour is the same; the order of three stores of zero differs.
void cSplinePathNode::update()
{
    if (D_002852F8.getGame()->func_00187CE8()) {
        return;
    }
    if (Unknown40) {
        return;
    }
    tInstanceRecord* inst = Instance;
    t4Vector direction(0.0f, 0.0f, 0.0f, 0.0f);
    if (inst->m_iFlags & 0x80) {
        func_001E72D0(&direction);
    }
    Distance += Speed;
    if (Distance < 0.0f) {
        Distance = 0.0f;
        if (Unknown34 == 2) {
            Speed = -Speed;
        }
    }
    if (Distance >= Path.getLength()) {
        if (Unknown34 == 0) {
            Unknown40 = 1;
        } else if (Unknown34 == 3) {
            Speed = 0.0f;
        } else if (Unknown34 == 2) {
            Speed = -Speed;
        } else {
            Distance -= Path.getLength();
        }
    } else if ((Instance->m_iFlags & 0x80) && Unknown34 == 3) {
        func_001E7538(&direction);
    }
    if (NumPoses == 1 && Instance->m_pActiveNode && (Instance->m_iFlags & 0x80)) {
        Instance->m_pActiveNode->func_00122C28(Poses[0].Position, Poses[0].Rotation);
    }
    if (!Instance->m_pActiveNode) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/splinepathnode", func_001E72D0__15cSplinePathNodeP8t4Vector);
#ifdef SKIP_ASM
void cSplinePathNode::func_001E72D0(t4Vector* direction)
{
    float distance = Distance;

    for (int i = 0; i < NumPoses; i++) {
        func_001E7370(i, direction, distance);
        distance += Spacing;
        if (distance >= Path.getLength()) {
            distance -= Path.getLength();
        }
    }
}
#endif

INCLUDE_ASM("object/splinepathnode", func_001E7370__15cSplinePathNodeiP8t4Vectorf);
#ifdef SKIP_ASM
// 96.33%: checked against the assembly; the behaviour is the same; ours saves one float register fewer.
void cSplinePathNode::func_001E7370(int index, t4Vector* direction, float distance)
{
    float level = 0.0f;
    float pitch = level;

    Path.func_00218A00(&Poses[index].Position, direction, distance);
    float heading = Unknown44 + EA::Math::kPi / 2.0f;
    if (Unknown34 == 2 && Speed < 0.0f) {
        heading += EA::Math::kPi;
    }
    if (Unknown38 != 2 && Unknown38 != 3) {
        heading -= EA::Math::fATan2(direction->Vector.Y, direction->Vector.X);
    }
    if (Unknown38 != 1 && Unknown38 != 3) {
        if (Speed < 0.0f) {
            pitch = level + direction->Vector.Z;
        } else {
            pitch = level - direction->Vector.Z;
        }
    }
    Poses[index].Rotation = t3Vector(pitch, 0.0f, heading);
}
#endif

INCLUDE_ASM("object/splinepathnode", func_001E7538__15cSplinePathNodeP8t4Vector);
#ifdef SKIP_ASM
// 96.32%: checked against the assembly; the behaviour is the same; registers differ.

void cSplinePathNode::func_001E7538(t4Vector* direction)
{
    ASSERT(NumPoses == 1);
    tPathRider* last = reinterpret_cast<tPathRiders*>(D_002852F8.getGame()->Unknown14)->Riders[0];
    for (int i = 1; i < reinterpret_cast<tPathRiders*>(D_002852F8.getGame()->Unknown14)->getNumPlayers(); i++) {
        tPathRider* rider = reinterpret_cast<tPathRiders*>(D_002852F8.getGame()->Unknown14)->Riders[i];
        if (rider->Boarder->Unknown9C < last->Boarder->Unknown9C) {
            ASSERT(i >= 0);
            last = rider;
        }
    }
    Speed = (Poses[0].Position * *direction - (last->Boarder->Position * *direction + 6000.0f)) / -10.0f;
}
#endif

INCLUDE_ASM("object/splinepathnode", func_00186DC8__15cSplinePathNode);
#ifdef SKIP_ASM
// 66.22%: checked against the assembly; the behaviour is the same; registers, the stack layout and the order of the
// stores building the matrices differ.
// Draws the instance's model at each position that is in view. A node that isn't a script's (flag 0x80) is also
// moved here to where the path is, when the path's box is in view.
void cSplinePathNode::func_00186DC8()
{
    if (!(Instance->m_iFlags & 0x80) && Path.func_00218AD0()) {
        t4Vector direction;
        func_001E72D0(&direction);
        if (Unknown34 == 3) {
            func_001E7538(&direction);
        }
    }
    if (Unknown3C) {
        Path.func_00218B58(&Unknown54);
    }
    char* course = reinterpret_cast<char*>(&D_00299CC8);
    tPathModelEntry* models = *reinterpret_cast<tPathModelEntry**>(course + 0x18);
    tUVScrollModel* model =
        models[*reinterpret_cast<const int*>(reinterpret_cast<const char*>(Instance) + 0xCC)].Model;
    for (int i = 0; i < NumPoses; i++) {
        t4Vector min = Unknown80 + Poses[i].Position;
        t4Vector max = Unknown90 + Poses[i].Position;
        if (D_00295E90.func_001BE110(min, max) == 1) {
            continue;
        }
        t4Matrix transform;
        reinterpret_cast<tDrawMatrix*>(&transform)->identity();
        transform.rotate(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), Poses[i].Rotation.Vector.Z);
        transform.rotate(t4Vector(0.0f, 1.0f, 0.0f, 0.0f), Poses[i].Rotation.Vector.Y);
        transform.rotate(t4Vector(1.0f, 0.0f, 0.0f, 0.0f), Poses[i].Rotation.Vector.X);
        t4Matrix upright(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                         1.0f);
        transform *= upright;
        transform.Rows[3] = Poses[i].Position;
        cControllerNode* node = Instance->m_pActiveNode;
        if (node && node->func_00186CA0()) {
            func_00186198(*node).func_0019D688(&transform, 0);
        } else {
            tLightMats lights;
            func_001BD9C0(&lights);
            D_002913B0.func_001CB238(5, 0);
            D_00295E90.func_001BE6D8(model, *reinterpret_cast<tWorldMaterial**>(course + 0x20),
                                     reinterpret_cast<const tInstanceRecord*>(&transform),
                                     reinterpret_cast<const t4Matrix*>(&lights), 0, 0);
            D_002913B0.func_001CB238(0, 0);
        }
    }
}
#endif

INCLUDE_ASM("object/splinepathnode", writeToReplayFrame__15cSplinePathNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSplinePathNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxSortObjNode::writeToReplayFrame(data);
    cSplinePathNodeState* state = this;
    state->StateSize = sizeof(cSplinePathNodeState);
    state->StateMarker = 0xDEADBF1D;
    data->write(reinterpret_cast<const char*>(state), sizeof(cSplinePathNodeState));
    func_00197DB8(data, reinterpret_cast<cAIUnknownRefItem*>(Instance), data);
    data->write(reinterpret_cast<const char*>(Poses), NumPoses * sizeof(tSplinePathPose));
    Path.func_00218E00(data);
}
#endif

INCLUDE_ASM("object/splinepathnode", _GLOBAL_$I$__15cSplinePathNodeiP15tInstanceRecordPC15tSplinePathData);

INCLUDE_ASM("object/splinepathnode", func_001E7EC0__15cSplinePathNodeRC4tRGB);
#ifdef SKIP_ASM
void cSplinePathNode::func_001E7EC0(const tRGB& colour)
{
    Unknown54 = tUnknown1FA108(1.0f, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("object/splinepathnode", func_001E7F10__15cSplinePathNodef);
#ifdef SKIP_ASM
void cSplinePathNode::func_001E7F10(float speed)
{
    Speed = speed / 60.0f;
}
#endif

INCLUDE_ASM("object/splinepathnode", _$_14cUnknown2514C0);
#ifdef SKIP_ASM
cUnknown2514C0::~cUnknown2514C0()
{
}
#endif

INCLUDE_ASM("object/splinepathnode", func_001E7F48__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001E7F48(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("object/splinepathnode", func_001E7FB0__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete[]).
void func_001E7FB0(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
