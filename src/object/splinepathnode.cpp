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
#include "render/graphicsman.h"
#include "object/animobject.h"
#include "object/spline3d.h"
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

// A rider as updateSpeed reads it (descriptive names; src/ai/boarder.h is still Tricky's layout).
struct tPathModelEntry { // the course's table of models
    tUVScrollModel* Model;
    int Unknown04;
};
cAnimObjectNode& asAnimObject(cControllerNode& node);
void clearLightMats(tLightMats* lights);
struct tPathBoarder {
    char Unknown00[0x9C];
    int RaceRanking;
    char UnknownA0[0x20];
    t4Vector Position;
};
struct tPathRider {
    tPathBoarder* Boarder;
};
// The AI manager as updateSpeed reads it (descriptive names).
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
// Starts an instance, or copies of it with the same distance between them, along a spline path.
cSplinePathNode::cSplinePathNode(int bucket, tInstanceRecord* inst, const tSplinePathData* data)
    : cBxSortObjNode(bucket, ATYPE_SPLINEPATH)
{
    Instance = inst;
    NumPoses = data->NumPoses;
    EndMode = data->EndMode;
    TurnMode = data->TurnMode;
    HeadingOffset = data->HeadingOffset;
    ShowsPath = data->ShowPath != 0;
    Poses = new ("SplinePathModelPoses", 0x40000000) tSplinePathPose[NumPoses];
    Path.init(data->Path.Index);
    IsDone = 0;
    Speed = data->Speed * 100.0f / 60.0f;
    Spacing = Path.getLength() / NumPoses;
    Distance = 0.0f;
    PathColour = tARGB(data->PathAlpha, data->PathRed, data->PathGreen, data->PathBlue);
    for (int i = 0; i < NumPoses; i++) {
        Poses[i].Position = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
        Poses[i].Rotation = t3Vector(0.0f, 0.0f, 0.0f);
    }
    BoxMin = t4Vector(Instance->m_fvMin, 1.0f)
                - getRowPosition(checkAligned(Instance->m_fmTransform));
    BoxMax = t4Vector(Instance->m_fvMax, 1.0f)
                - getRowPosition(checkAligned(Instance->m_fmTransform));
    BoxMax.w() = 1.0f;
    BoxMin.w() = 1.0f;
    if (NumPoses == 1 && Instance->m_pActiveNode && (Instance->m_iFlags & INST_SOLID)) {
        Instance->m_pActiveNode->makeBounds();
    }
    Instance->m_iFlags &= ~(INST_DRAWN_BY_COURSE | INST_DRAWN_BY_NODE);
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
    Instance = reinterpret_cast<tInstanceRecord*>(readReplayInstance(data, data));
    BoxMin = t4Vector(Instance->m_fvMin, 1.0f)
                - getRowPosition(checkAligned(Instance->m_fmTransform));
    BoxMax = t4Vector(Instance->m_fvMax, 1.0f)
                - getRowPosition(checkAligned(Instance->m_fmTransform));
    BoxMax.w() = 1.0f;
    BoxMin.w() = 1.0f;
    Poses = new ("SplinePathModelPoses", 0x40000000) tSplinePathPose[NumPoses];
    data->read(reinterpret_cast<char*>(Poses), NumPoses * sizeof(tSplinePathPose));
    Path.readFromReplayFrame(data);
}
#endif

INCLUDE_ASM("object/splinepathnode", _$_15cSplinePathNode);
#ifdef SKIP_ASM
// Frees the poses.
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
    if (gApplication.getGame()->isPaused()) {
        return;
    }
    if (IsDone) {
        return;
    }
    tInstanceRecord* inst = Instance;
    t4Vector direction(0.0f, 0.0f, 0.0f, 0.0f);
    if (inst->m_iFlags & INST_SOLID) {
        updatePoses(&direction);
    }
    Distance += Speed;
    if (Distance < 0.0f) {
        Distance = 0.0f;
        if (EndMode == kSplinePathEnd_TurnBack) {
            Speed = -Speed;
        }
    }
    if (Distance >= Path.getLength()) {
        if (EndMode == kSplinePathEnd_Done) {
            IsDone = 1;
        } else if (EndMode == kSplinePathEnd_Stop) {
            Speed = 0.0f;
        } else if (EndMode == kSplinePathEnd_TurnBack) {
            Speed = -Speed;
        } else {
            Distance -= Path.getLength();
        }
    } else if ((Instance->m_iFlags & INST_SOLID) && EndMode == kSplinePathEnd_Stop) {
        updateSpeed(&direction);
    }
    if (NumPoses == 1 && Instance->m_pActiveNode && (Instance->m_iFlags & INST_SOLID)) {
        Instance->m_pActiveNode->setPosition(Poses[0].Position, Poses[0].Rotation);
    }
    if (!Instance->m_pActiveNode) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/splinepathnode", updatePoses__15cSplinePathNodeP8t4Vector);
#ifdef SKIP_ASM
// Puts each copy at its place on the path.
void cSplinePathNode::updatePoses(t4Vector* direction)
{
    float distance = Distance;

    for (int i = 0; i < NumPoses; i++) {
        updatePose(i, direction, distance);
        distance += Spacing;
        if (distance >= Path.getLength()) {
            distance -= Path.getLength();
        }
    }
}
#endif

INCLUDE_ASM("object/splinepathnode", updatePose__15cSplinePathNodeiP8t4Vectorf);
#ifdef SKIP_ASM
// Puts one copy at a distance along the path, turned the way TurnMode says.
void cSplinePathNode::updatePose(int index, t4Vector* direction, float distance)
{
    float level = 0.0f;
    float pitch = 0.0f;

    Path.getPos(&Poses[index].Position, direction, distance);
    float heading = HeadingOffset + EA::Math::kPi / 2.0f;
    if (EndMode == kSplinePathEnd_TurnBack && Speed < 0.0f) {
        heading += EA::Math::kPi;
    }
    if (TurnMode != kSplinePathTurn_Pitch && TurnMode != kSplinePathTurn_None) {
        heading -= EA::Math::fATan2(direction->Vector.Y, direction->Vector.X);
    }
    if (TurnMode != kSplinePathTurn_Heading && TurnMode != kSplinePathTurn_None) {
        if (Speed < 0.0f) {
            pitch += direction->Vector.Z;
        } else {
            pitch -= direction->Vector.Z;
        }
    }
    Poses[index].Rotation = t3Vector(pitch, level, heading);
}
#endif

INCLUDE_ASM("object/splinepathnode", updateSpeed__15cSplinePathNodeP8t4Vector);
#ifdef SKIP_ASM
// Sets the speed so that it stays some 60 metres in front of the player who leads the race.

void cSplinePathNode::updateSpeed(t4Vector* direction)
{
    ASSERT(NumPoses == 1);
    tPathRider* last = reinterpret_cast<tPathRiders*>(gApplication.getGame()->AI)->Riders[0];
    for (int i = 1; i < reinterpret_cast<tPathRiders*>(gApplication.getGame()->AI)->getNumPlayers(); i++) {
        ASSERT(last);
        if (reinterpret_cast<tPathRiders*>(gApplication.getGame()->AI)->Riders[i]->Boarder->RaceRanking <
            last->Boarder->RaceRanking) {
            ASSERT(i >= 0);
            last = reinterpret_cast<tPathRiders*>(gApplication.getGame()->AI)->Riders[i];
        }
    }
    Speed = (Poses[0].Position * *direction - (last->Boarder->Position * *direction + 6000.0f)) / -10.0f;
}
#endif

#ifdef SKIP_ASM
// Descriptive names: the course's models and materials.
static inline tUVScrollModel* courseModel(void* course, int index)
{
    return (*reinterpret_cast<tPathModelEntry**>(reinterpret_cast<char*>(course) + 0x18))[index].Model;
}
static inline tUVScrollModel* courseModel2(void* course, int index)
{
    ASSERT(index >= 0);
    return (*reinterpret_cast<tPathModelEntry**>(reinterpret_cast<char*>(course) + 0x18))[index].Model;
}
static inline tUVScrollModel* instanceModel(void* course, const void* instance)
{
    ASSERT(course);
    return (*reinterpret_cast<tPathModelEntry**>(reinterpret_cast<char*>(course) +
                                                 0x18))[*reinterpret_cast<const int*>(reinterpret_cast<const char*>(instance) + 0xCC)].Model;
}
static inline tWorldMaterial* courseMaterials(void* course)
{
    return *reinterpret_cast<tWorldMaterial**>(reinterpret_cast<char*>(course) + 0x20);
}
// Descriptive name: the translation set from a vector, element by element.
static inline void putPosition(t4Matrix& m, const t4Vector& v)
{
    m.Rows[3].Vector.X = v.Vector.X;
    m.Rows[3].Vector.Y = v.Vector.Y;
    m.Rows[3].Vector.Z = v.Vector.Z;
    m.Rows[3].Vector.W = v.Vector.W;
}
#endif
INCLUDE_ASM("object/splinepathnode", render__15cSplinePathNode);
#ifdef SKIP_ASM
// Draws the instance's model at each position that is in view. A node that isn't a script's (flag 0x80) is also
// moved here to where the path is, when the path's box is in view.
void cSplinePathNode::render()
{
    if (!(Instance->m_iFlags & INST_SOLID) && Path.isVisible()) {
        t4Vector direction;
        updatePoses(&direction);
        if (EndMode == kSplinePathEnd_Stop) {
            updateSpeed(&direction);
        }
    }
    if (ShowsPath) {
        Path.draw(&PathColour);
    }
    int index = *reinterpret_cast<const int*>(reinterpret_cast<const char*>(Instance) + 0xCC);
    tUVScrollModel* model = courseModel(&gCourseData, index);
    for (int i = 0; i < NumPoses; i++) {
        t4Vector min = BoxMin + Poses[i].Position;
        t4Vector max = BoxMax + Poses[i].Position;
        if (gGraphicsMan.ClipBoxToView(min, max) == 1) {
            continue;
        }
        t4Matrix transform;
        reinterpret_cast<tDrawMatrix*>(&transform)->identity();
        transform.rotate(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), Poses[i].Rotation.Vector.Z);
        transform.rotate(t4Vector(0.0f, 1.0f, 0.0f, 0.0f), Poses[i].Rotation.Vector.Y);
        transform.rotate(t4Vector(1.0f, 0.0f, 0.0f, 0.0f), Poses[i].Rotation.Vector.X);
        t4Matrix upright(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                         1.0f);
        cControllerNode* node = Instance->m_pActiveNode;
        transform *= upright;
        putPosition(transform, Poses[i].Position);
        if (node && node->isAnimObject()) {
            asAnimObject(*node).drawInstance(&transform, 0);
        } else {
            tLightMats lights;
            clearLightMats(&lights);
            gPS2GraphicsMan.SetVu1Program(5, 0);
            gGraphicsMan.RenderModel(model, courseMaterials(&gCourseData),
                                     reinterpret_cast<const tInstanceRecord*>(&transform),
                                     reinterpret_cast<const t4Matrix*>(&lights), 0, 0);
            gPS2GraphicsMan.SetVu1Program(0, 0);
        }
    }
}
#endif

INCLUDE_ASM("object/splinepathnode", writeToReplayFrame__15cSplinePathNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Saves the state.
void cSplinePathNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxSortObjNode::writeToReplayFrame(data);
    cSplinePathNodeState* state = this;
    state->StateSize = sizeof(cSplinePathNodeState);
    state->StateMarker = kStateMarker_SplinePathNode;
    data->write(reinterpret_cast<const char*>(state), sizeof(cSplinePathNodeState));
    writeReplayInstance(data, reinterpret_cast<cAIUnknownRefItem*>(Instance), data);
    data->write(reinterpret_cast<const char*>(Poses), NumPoses * sizeof(tSplinePathPose));
    Path.writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/splinepathnode", _GLOBAL_$I$__15cSplinePathNodeiP15tInstanceRecordPC15tSplinePathData);

INCLUDE_ASM("object/splinepathnode", setColour__15cSplinePathNodeRC4tRGB);
#ifdef SKIP_ASM
// The path's colour, for when it is drawn.
void cSplinePathNode::setColour(const tRGB& colour)
{
    PathColour = tARGB(1.0f, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("object/splinepathnode", setSpeed__15cSplinePathNodef);
#ifdef SKIP_ASM
// The speed, from units a second.
void cSplinePathNode::setSpeed(float speed)
{
    Speed = speed / 60.0f;
}
#endif

INCLUDE_ASM("object/splinepathnode", _$_13cSplineCursor);
#ifdef SKIP_ASM
// Empty.
cSplineCursor::~cSplineCursor()
{
}
#endif

INCLUDE_ASM("object/splinepathnode", splinePathNodeFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void splinePathNodeFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("object/splinepathnode", splinePathNodeFreeArray__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete[]).
void splinePathNodeFreeArray(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
