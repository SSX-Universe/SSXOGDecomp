#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "animobject.h"
#endif
#include "bxassert.h"
#ifdef SKIP_ASM
// ai/ai.h isn't included: retail's name strings of this unit have none of the rider's motions, controls and states.
#include "object/animobject.h"
#include "object/railmannode.h"
#include "object/scriptnode.h"
#include "bx/appman.h"
#include "main/game.h"
#include "realmem.h"
#include "render/ps2graphicsman.h"
#include "bx/bxutil.h"
#include "math/eamath.h"
#include "ui/overlaycolours.h"

// The course's light at a point: an ambient colour, three colours and three directions.
void turnLightMats(tLightMats* lights, const t4Matrix* transform); // turns the directions into the model's space
void getCourseLight(cCourseData* table, const t4vect* position, tBoarderRenderVector* ambient,
                   tBoarderRenderVector* colours, tBoarderRenderVector* directions);

// Here because the constructors have it in line.
inline void cAnimObjectNode::createFrames()
{
    ASSERT(Instance);
    tAnimModel* model = getModel(Instance->ModelIndex);
    NumFrames = 0;
    tAnimMesh** mesh = model->Meshes;
    for (int i = 0; i < model->NumMeshes; i++, mesh++) {
        if ((*mesh)->Anim) {
            NumFrames++;
        }
    }
    if (NumFrames) {
        Frames = new ("AnimFrames", 0x50000000) cMeshAnimFrame[NumFrames];
    } else {
        Frames = 0;
    }
}
#endif

#ifdef SKIP_ASM
// Descriptive: the alignment assertion on a matrix that goes to VU0, giving the pointer back.
static inline t4Matrix* alignedMatrix(t4Matrix* matrix)
{
    ASSERT((reinterpret_cast<int>(matrix) & 0xF) == 0);
    return matrix;
}
#endif

INCLUDE_ASM("object/animobject", __15cAnimObjectNodeiiP15tInstanceRecordP15tAnimObjectDataii);
#ifdef SKIP_ASM
// Starts one for an instance, from the script's data.
cAnimObjectNode::cAnimObjectNode(int bucket, int type, tInstanceRecord* instance, tAnimObjectData* data, int start,
                                 int flag)
    : cControllerNode(bucket, type, instance)
{
    tAnimModel* model = getModel(instance->ModelIndex);
    Bounds = 0;
    AnimType = data->Type;
    FromTime = data->FromTime < 0.0f ? 1.0f : data->FromTime;
    ToTime = data->ToTime < 0.0f ? model->AnimLength : data->ToTime;
    ScriptInterval = EA::Math::floatToInt(data->ScriptInterval * 60.0f);
    float time = FromTime;
    if (data->RandomStart) {
        time = AIfrand(FromTime, ToTime);
    }
    CurrTime = time;
    if (data->SpeedRange != 0.0f) {
        AnimSpeed = AIrangernd(data->Speed, data->SpeedRange) * (1.0f / 60.0f) * 30.0f;
    } else {
        AnimSpeed = data->Speed * (1.0f / 60.0f) * 30.0f;
    }
    if (data->Dir == kAnimDir_Backwards) {
        AnimSpeed = -AnimSpeed;
    }
    Instance->m_iFlags = (Instance->m_iFlags & ~INST_DRAWN_BY_COURSE) | INST_DRAWN_BY_NODE;
    ASSERT(this);
    createFrames();
    if (flag) {
        cAnimObjectNode::cacheFrame();
    }
    Delay = 0;
    AnimActive = 1;
    AnimComplete = 0;
    if (start) {
        ScriptDelay = ScriptInterval;
    } else {
        ScriptDelay = 0;
    }
}
#endif

INCLUDE_ASM("object/animobject", __15cAnimObjectNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// The node as a replay frame has it.
cAnimObjectNode::cAnimObjectNode(int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cAnimObjectNodeState*>(this)), sizeof(cAnimObjectNodeState));
    ASSERT(cAnimObjectNodeState::StateSize == sizeof(cAnimObjectNodeState));
    Bounds = 0;
    int hasBounds;
    data->read(reinterpret_cast<char*>(&hasBounds), sizeof(hasBounds));
    if (hasBounds) {
        cAnimObjectNode::makeBounds();
        data->read(reinterpret_cast<char*>(&Bounds->Center), sizeof(t4Vector));
        data->read(reinterpret_cast<char*>(&Bounds->Rotation), sizeof(t3Vector));
    }
    createFrames();
    if (NumFrames) {
        for (int i = 0; i < NumFrames; i++) {
            Frames[i].readFromReplayFrame(data);
        }
    }
    cAnimObjectNode::cacheFrame();
}
#endif

INCLUDE_ASM("object/animobject", _$_15cAnimObjectNode);
#ifdef SKIP_ASM
// Frees the frames, and takes its box out of the broad phase.
cAnimObjectNode::~cAnimObjectNode()
{
    if (Bounds) {
        gApplication.getGame()->getBroadPhase()->removeBox(&Bounds->Box);
        delete Bounds;
    }
    if (Frames) {
        delete[] Frames;
    }
}
#endif

INCLUDE_ASM("object/animobject", onCollide__15cAnimObjectNodePC11tScriptPoseT1P12tScriptRider);
#ifdef SKIP_ASM
// Runs the instance's script, unless it ran less than ScriptInterval ticks ago. This game hands the script the rider
// alone where Tricky hands it all three.
void cAnimObjectNode::onCollide(const tScriptPose* start, const tScriptPose* end, tScriptRider* rider)
{
    if (ScriptDelay == 0) {
        int script = getWScriptHeaderId(&gCourseData, Instance, kInstanceScript_OnCollide);
        ScriptDelay = ScriptInterval;
        if (script != -1) {
            new ("Script", 0x40000000) cScriptNode(kBucket_Objects, script, Instance, rider, 0, 0);
        }
    }
}
#endif

INCLUDE_ASM("object/animobject", updateBounds__15cAnimObjectNode);
#ifdef SKIP_ASM
// Moves the bounds to where the object is.
void cAnimObjectNode::updateBounds()
{
    Bounds->Min = Bounds->Center - Bounds->Extent;
    Bounds->Max = Bounds->Center + Bounds->Extent;
    gApplication.getGame()->getBroadPhase()->updateBox(&Bounds->Box);
}
#endif

INCLUDE_ASM("object/animobject", update__15cAnimObjectNode);
#ifdef SKIP_ASM
// Moves the animation on and, at its end, does what AnimType says.
void cAnimObjectNode::update()
{
    if (gApplication.getGame()->isPaused()) {
        return;
    }
    if (Bounds) {
        updateBounds();
    }
    if (AnimComplete) {
        return;
    }
    tickScriptDelay();
    if (AnimActive) {
        if (Delay <= 0.0f) {
            CurrTime += AnimSpeed;
            if (AnimSpeed >= 0.0f) {
                if (CurrTime >= ToTime) {
                    if (AnimType == kAnimObject_BackAndForth) {
                        AnimSpeed = -AnimSpeed;
                        CurrTime = ToTime - (CurrTime - ToTime);
                    } else if (AnimType == kAnimObject_Again) {
                        CurrTime = FromTime + (CurrTime - ToTime);
                    } else {
                        CurrTime = ToTime;
                    }
                    if (AnimType == kAnimObject_Once) {
                        AnimComplete = 1;
                    }
                }
            } else if (CurrTime <= FromTime) {
                if (AnimType == kAnimObject_BackAndForth) {
                    AnimSpeed = -AnimSpeed;
                    CurrTime = FromTime + (FromTime - CurrTime);
                } else if (AnimType == kAnimObject_Again) {
                    CurrTime = ToTime - (FromTime - CurrTime);
                } else {
                    CurrTime = FromTime;
                }
                if (AnimType == kAnimObject_Once) {
                    AnimComplete = 1;
                }
            }
        }
        if (Delay > 0.0f) {
            Delay--;
        }
    }
    cacheFrame();
    if (AnimComplete) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/animobject", loseFocus__15cAnimObjectNode);
#ifdef SKIP_ASM
// No rider is near: the instance is as it started, and the node goes.
void cAnimObjectNode::loseFocus()
{
    int flags = Instance->m_iFlags & INST_START_FLAGS;
    Instance->m_iFlags = flags | (flags >> INST_START_SHIFT) | INST_DRAWN_BY_COURSE;
    delete this;
}
#endif

INCLUDE_ASM("object/animobject", cacheFrame__15cAnimObjectNode);
#ifdef SKIP_ASM
// Moves each animated mesh's frame to the current time.
void cAnimObjectNode::cacheFrame()
{
    if (Frames) {
        int frame = 0;
        tAnimModel* model = getModel(Instance->ModelIndex);
        tAnimMesh** mesh = model->Meshes;
        for (int i = 0; i < model->NumMeshes; i++, mesh++) {
            if ((*mesh)->Anim) {
                Frames[frame].evaluate((*mesh)->Anim, CurrTime);
                frame++;
            }
        }
        ASSERT(frame == NumFrames);
    }
}
#endif

INCLUDE_ASM("object/animobject", render__15cAnimObjectNode);
#ifdef SKIP_ASM
// Draws the instance, unless the course does.
void cAnimObjectNode::render()
{
    if (Instance->m_iFlags & INST_DRAWN_BY_NODE) {
        drawInstance(alignedMatrix(&Instance->m_fmTransform), 1);
    }
}
#endif

#ifdef SKIP_ASM
// The identity matrix, written out column by column.
static inline void setIdentity(t4Matrix& matrix)
{
    float* m = reinterpret_cast<float*>(&matrix);
    m[0] = 1.0f;
    m[4] = 0.0f;
    m[8] = 0.0f;
    m[12] = 0.0f;
    m[1] = 0.0f;
    m[5] = 1.0f;
    m[9] = 0.0f;
    m[13] = 0.0f;
    m[2] = 0.0f;
    m[6] = 0.0f;
    m[10] = 1.0f;
    m[14] = 0.0f;
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[15] = 1.0f;
}
#endif

INCLUDE_ASM("object/animobject", drawInstance__15cAnimObjectNodePC8t4Matrixi);
#ifdef SKIP_ASM
// Draws an instance with the node's frames as its meshes' matrices, when it is in view (or always when flag is 0).
void cAnimObjectNode::drawInstance(const t4Matrix* transform, int flag)
{
    if (flag && !isInView()) {
        return;
    }
    tAnimModel* model = getModel(Instance->ModelIndex);
    tAnimMesh** meshes = model->Meshes;
    t4Matrix matrices[64];
    ASSERT(model->NumMeshes <= 64);
    int frame = 0;
    for (int i = 0; i < model->NumMeshes; i++) {
        if (meshes[i]->Anim) {
            *reinterpret_cast<tFrameMatrix*>(&matrices[i]) = *getFrameMatrix(frame++);
        } else {
            setIdentity(matrices[i]);
        }
    }
    if (!hasBounds()) {
        gPS2GraphicsMan.SetVu1Program(5, 0);
        gGraphicsMan.SetPixelTest(0, 2, 0.01f);
        gGraphicsMan.RenderModel(reinterpret_cast<tUVScrollModel*>(model), getWorldMaterials(),
                                 reinterpret_cast<const tInstanceRecord*>(transform),
                                 reinterpret_cast<const t4Matrix*>(&Instance->LightMats),
                                 reinterpret_cast<int>(matrices), 0);
        gPS2GraphicsMan.SetVu1Program(0, 0);
        gGraphicsMan.SetPixelTest(0, 2, 0.08f);
    } else {
        tLightMats lights;
        t4Vector colours[3];
        t4Vector directions[3];
        t4Vector ambient;
        t4Vector position = getMatrixPosition(*transform);
        getCourseLight(&gCourseData, &position, reinterpret_cast<tBoarderRenderVector*>(&ambient),
                      reinterpret_cast<tBoarderRenderVector*>(colours),
                      reinterpret_cast<tBoarderRenderVector*>(directions));
        setLightMats(&lights, ambient, directions[0], colours[0], directions[1], colours[1], directions[2],
                      colours[2]);
        turnLightMats(&lights, transform);
        gPS2GraphicsMan.SetVu1Program(5, 0);
        gGraphicsMan.SetPixelTest(0, 2, 0.01f);
        gGraphicsMan.RenderModel(reinterpret_cast<tUVScrollModel*>(model), getWorldMaterials(),
                                 reinterpret_cast<const tInstanceRecord*>(transform), &lights.Matrix0,
                                 reinterpret_cast<int>(matrices), 0);
        gPS2GraphicsMan.SetVu1Program(0, 0);
        gGraphicsMan.SetPixelTest(0, 2, 0.08f);
    }
}
#endif

INCLUDE_ASM("object/animobject", getTransform__15cAnimObjectNodeP8t4Matrix);
#ifdef SKIP_ASM
// The node's transform: turned by the bounds' three angles, stood upright and moved to the bounds' centre.
void cAnimObjectNode::getTransform(t4Matrix* out)
{
    ASSERT(hasBounds());
    ASSERT(Bounds);
    reinterpret_cast<tDrawMatrix*>(out)->identity();
    out->rotate(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), Bounds->Rotation.Vector.Z);
    out->rotate(t4Vector(0.0f, 1.0f, 0.0f, 0.0f), Bounds->Rotation.Vector.Y);
    out->rotate(t4Vector(1.0f, 0.0f, 0.0f, 0.0f), Bounds->Rotation.Vector.X);
    t4Matrix upright(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    *out *= upright;
    const t4Vector& at = Bounds->Center;
    out->Rows[3].Vector.X = at.Vector.X;
    out->Rows[3].Vector.Y = at.Vector.Y;
    out->Rows[3].Vector.Z = at.Vector.Z;
    out->Rows[3].Vector.W = at.Vector.W;
}

#endif

INCLUDE_ASM("object/animobject", signal__15cAnimObjectNodeif);
#ifdef SKIP_ASM
// A script's signal: a delay or a time for the animation, or one for every node.
void cAnimObjectNode::signal(int signal, float arg)
{
    if (signal == kAnimSignal_Delay) {
        Delay = EA::Math::floatToInt(arg * 60.0f);
    } else if (signal == kAnimSignal_SetTime) {
        if (arg >= FromTime && arg <= ToTime) {
            CurrTime = arg;
        }
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/animobject", getFrameMatrix__15cAnimObjectNodei);
#ifdef SKIP_ASM
// A mesh's matrix, or 0 if the instance has no frames.
tFrameMatrix* cAnimObjectNode::getFrameMatrix(int index)
{
    if (!Frames) {
        return 0;
    }
    ASSERT(index < NumFrames);
    return &Frames[index].FrameMatrix;
}
#endif

INCLUDE_ASM("object/animobject", writeToReplayFrame__15cAnimObjectNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Saves the state.
void cAnimObjectNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cAnimObjectNodeState* state = this;
    state->StateSize = sizeof(cAnimObjectNodeState);
    state->StateMarker = kStateMarker_AnimObjectNode;
    data->write(reinterpret_cast<const char*>(state), sizeof(cAnimObjectNodeState));
    int hasBounds = Bounds != 0;
    data->write(reinterpret_cast<const char*>(&hasBounds), sizeof(hasBounds));
    if (hasBounds) {
        data->write(reinterpret_cast<const char*>(&Bounds->Center), sizeof(t4Vector));
        data->write(reinterpret_cast<const char*>(&Bounds->Rotation), sizeof(t3Vector));
    }
    if (NumFrames > 0) {
        for (int i = 0; i < NumFrames; i++) {
            Frames[i].writeToReplayFrame(data);
        }
    }
}
#endif

INCLUDE_ASM("object/animobject", makeBounds__15cAnimObjectNode);
#ifdef SKIP_ASM
// Descriptive: the instance's position, built member by member after the alignment assertion.
static inline t4Vector instancePosition(tInstanceRecord* inst)
{
    ASSERT((reinterpret_cast<int>(inst) & 0xF) == 0);
    return t4Vector(inst->m_fmTransform.Rows[3].Vector.X, inst->m_fmTransform.Rows[3].Vector.Y,
                    inst->m_fmTransform.Rows[3].Vector.Z, inst->m_fmTransform.Rows[3].Vector.W);
}
// Makes the bounds: a cube around the instance that holds it whichever way it is turned.
void cAnimObjectNode::makeBounds()
{
    ASSERT(Bounds == 0);
    Bounds = new ("AnimOverlapInfo", 0x40000000) tAnimObjectBounds;
    t4Vector min = t4Vector(Instance->m_fvMin, 1.0f) - instancePosition(Instance);
    t4Vector max = t4Vector(Instance->m_fvMax, 1.0f) - instancePosition(Instance);
    float extent = 1e-10f;
    if (extent < EA::Math::fAbs(min.Vector.X)) {
        extent = EA::Math::fAbs(min.Vector.X);
    }
    if (extent < EA::Math::fAbs(max.Vector.X)) {
        extent = EA::Math::fAbs(max.Vector.X);
    }
    if (extent < EA::Math::fAbs(min.Vector.Y)) {
        extent = EA::Math::fAbs(min.Vector.Y);
    }
    if (extent < EA::Math::fAbs(max.Vector.Y)) {
        extent = EA::Math::fAbs(max.Vector.Y);
    }
    if (extent < EA::Math::fAbs(min.Vector.Z)) {
        extent = EA::Math::fAbs(min.Vector.Z);
    }
    if (extent < EA::Math::fAbs(max.Vector.Z)) {
        extent = EA::Math::fAbs(max.Vector.Z);
    }
    Bounds->Center = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    Bounds->Rotation = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    Bounds->Extent = t4Vector(extent, extent, extent, 0.0f);
    Bounds->Min = instancePosition(Instance) + t4Vector(-extent, -extent, -extent, 0.0f);
    Bounds->Max = instancePosition(Instance) + t4Vector(extent, extent, extent, 0.0f);
    Bounds->Box.setOwner(this);
    Bounds->Box.setBounds(&Bounds->Min, &Bounds->Max);
    gApplication.getGame()->getBroadPhase()->addBox(&Bounds->Box);
    Instance->m_iFlags &= ~(INST_CAN_BE_HIT | INST_HIT_BY_NODE);
}
#endif

INCLUDE_ASM("object/animobject", setBoundsPose__15cAnimObjectNodeRC8t4VectorRC8t3Vector);
#ifdef SKIP_ASM
// Moves the box that riders hit.
void cAnimObjectNode::setBoundsPose(const t4Vector& center, const t3Vector& value)
{
    if (Bounds) {
        Bounds->Center = center;
        Bounds->Rotation = value;
    }
}
#endif

INCLUDE_ASM("object/animobject", getBounds__15cAnimObjectNode);
#ifdef SKIP_ASM
// The box that riders hit, or 0.
tAnimObjectBounds* cAnimObjectNode::getBounds()
{
    return Bounds;
}
#endif

INCLUDE_ASM("object/animobject", __14cAnimDeltaNodeiP15tInstanceRecordP15tAnimObjectDatai);
#ifdef SKIP_ASM
// Starts one for an instance, from the script's data.
cAnimDeltaNode::cAnimDeltaNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start)
    : cAnimObjectNode(bucket, ATYPE_ANIMDELTA, instance, data, start, 1)
{
    Delta = 0.0f;
    AnimActive = 0;
}
#endif

INCLUDE_ASM("object/animobject", __14cAnimDeltaNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// The node as a replay frame has it.
cAnimDeltaNode::cAnimDeltaNode(int bucket, cBxReplayFrame* data) : cAnimObjectNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(&Delta), sizeof(Delta));
}
#endif

INCLUDE_ASM("object/animobject", update__14cAnimDeltaNode);
#ifdef SKIP_ASM
// Plays the frames that the signals gave it, then waits for more.
void cAnimDeltaNode::update()
{
    if (gApplication.getGame()->isPaused()) {
        return;
    }
    tickScriptDelay();
    if (AnimComplete) {
        return;
    }
    if (Delta >= 0.0f) {
        if (Delta > 0.0f) {
            Delta -= fabsf(AnimSpeed);
            if (Delta < 0.0f) {
                Delta = 0.0f;
            }
        }
        cAnimObjectNode::update();
        if (Delta > 0.0f) {
            AnimActive = 1;
        } else {
            AnimActive = 0;
        }
    } else {
        if (Delay > 0) {
            Delay--;
        }
    }
}
#endif

INCLUDE_ASM("object/animobject", signal__14cAnimDeltaNodeif);
#ifdef SKIP_ASM
// A script's signal: some more frames to play, or one for every animated node.
void cAnimDeltaNode::signal(int signal, float arg)
{
    if (signal == kAnimSignal_Advance) {
        Delta += arg;
    } else {
        cAnimObjectNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/animobject", writeToReplayFrame__14cAnimDeltaNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Saves the state.
void cAnimDeltaNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cAnimObjectNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(&Delta), sizeof(Delta));
}
#endif

INCLUDE_ASM("object/animobject", __14cAnimComboNodeiP15tInstanceRecordP15tAnimObjectDatai);
#ifdef SKIP_ASM
// Starts one for an instance, from the script's data.
cAnimComboNode::cAnimComboNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start)
    : cAnimObjectNode(bucket, ATYPE_ANIMCOMBO, instance, data, start, 0)
{
    tAnimModel* model = getModel(instance->ModelIndex);
    tAnimComboData* combo = static_cast<tAnimComboData*>(data);
    FromTime2 = combo->StartTime < 0.0f ? data->ToTime : combo->StartTime;
    ToTime2 = combo->EndTime < 0.0f ? model->AnimLength : combo->EndTime;
    AnimSpeed2 = combo->ComboSpeed * (1.0f / 60.0f) * 30.0f;
    Stop = combo->StopAtEnd != 0;
    StopInPlace = combo->StopAtEnd < 0;
    ComboXform = new ("ComboXform", 0x40000000) tFrameMatrix[NumFrames];
    AnimActive2 = 0;
    AnimComplete2 = 0;
    CurrTime2 = 0.0f;
    cAnimComboNode::cacheFrame();
}
#endif

INCLUDE_ASM("object/animobject", __14cAnimComboNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// The node as a replay frame has it.
cAnimComboNode::cAnimComboNode(int bucket, cBxReplayFrame* data) : cAnimObjectNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cAnimComboNodeState*>(this)), sizeof(cAnimComboNodeState));
    ASSERT(cAnimComboNodeState::StateSize == sizeof(cAnimComboNodeState));
    ComboXform = new ("ComboXform", 0x40000000) tFrameMatrix[NumFrames];
    data->read(reinterpret_cast<char*>(ComboXform), NumFrames * sizeof(t4Matrix));
}
#endif

INCLUDE_ASM("object/animobject", _$_14cAnimComboNode);
#ifdef SKIP_ASM
// Frees the matrices of the second animation.
cAnimComboNode::~cAnimComboNode()
{
    if (ComboXform) {
        delete[] ComboXform;
    }
}
#endif

INCLUDE_ASM("object/animobject", update__14cAnimComboNode);
#ifdef SKIP_ASM
// Plays the first animation until the signal, then the second to its end.
void cAnimComboNode::update()
{
    if (gApplication.getGame()->isPaused()) {
        return;
    }
    // cAnimObjectNode::tickScriptDelay(), written out: retail reaches the members straight from this object.
    if (ScriptInterval >= 0 && ScriptDelay > 0) {
        ScriptDelay--;
    }
    if (AnimComplete2) {
        return;
    }
    if (AnimActive2) {
        CurrTime2 += AnimSpeed2;
        if (CurrTime2 >= ToTime2) {
            CurrTime2 = ToTime2;
            if (Stop) {
                AnimComplete2 = 1;
            }
            AnimActive2 = 0;
        }
        cacheFrame();
    } else {
        cAnimObjectNode::update();
    }
}
#endif

INCLUDE_ASM("object/animobject", signal__14cAnimComboNodeif);
#ifdef SKIP_ASM
// A script's signal: goes over to the second animation, or one for every animated node.
void cAnimComboNode::signal(int signal, float arg)
{
    if (signal == kAnimSignal_Combo) {
        if (!AnimActive2 && !AnimComplete2) {
            if (NumFrames > 0) {
                int frame = 0;
                ASSERT(this);
                tAnimModel* model = getModel(Instance->ModelIndex);
                tAnimMesh** mesh = model->Meshes;
                for (int i = 0; i < model->NumMeshes; i++, mesh++) {
                    if ((*mesh)->Anim) {
                        ComboXform[frame] = Frames[frame].FrameMatrix;
                        frame++;
                    }
                }
            }
            AnimActive2 = 1;
            CurrTime2 = FromTime2;
        }
    } else {
        cAnimObjectNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/animobject", loseFocus__14cAnimComboNode);
#ifdef SKIP_ASM
// No rider is near: a node whose second animation is over stays, as it can't be started again.
void cAnimComboNode::loseFocus()
{
    if (AnimComplete2) {
        goIdle();
    } else {
        int flags = Instance->m_iFlags & INST_START_FLAGS;
        Instance->m_iFlags = flags | (flags >> INST_START_SHIFT) | INST_DRAWN_BY_COURSE;
        delete this;
    }
}
#endif

INCLUDE_ASM("object/animobject", writeToReplayFrame__14cAnimComboNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Saves the state.
void cAnimComboNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cAnimObjectNode::writeToReplayFrame(data);
    cAnimComboNodeState* state = this;
    state->StateSize = sizeof(cAnimComboNodeState);
    state->StateMarker = kStateMarker_AnimComboNode;
    data->write(reinterpret_cast<const char*>(state), sizeof(cAnimComboNodeState));
    data->write(reinterpret_cast<const char*>(ComboXform), NumFrames * sizeof(t4Matrix));
}
#endif

INCLUDE_ASM("object/animobject", cacheFrame__14cAnimComboNode);
#ifdef SKIP_ASM
// Moves each animated mesh's frame to the combo's time and applies the transform kept for it, while the combo
// plays (or has stopped in place); otherwise as the base.
void cAnimComboNode::cacheFrame()
{
    if (!Frames) {
        return;
    }
    if (AnimActive2 || (StopInPlace && AnimComplete2)) {
        int frame = 0;
        tAnimModel* model = getModel(Instance->ModelIndex);
        tAnimMesh** mesh = model->Meshes;
        for (int i = 0; i < model->NumMeshes; i++, mesh++) {
            if ((*mesh)->Anim) {
                Frames[frame].evaluate((*mesh)->Anim, CurrTime2);
                Frames[frame].transform(&ComboXform[frame]);
                frame++;
            }
        }
        ASSERT(frame == NumFrames);
    } else {
        cAnimObjectNode::cacheFrame();
    }
}
#endif

INCLUDE_ASM("object/animobject", __16cAnimTexFlipNodeiP15tInstanceRecordP15tAnimObjectDatai);
#ifdef SKIP_ASM
// Starts one for an instance, from the script's data.
cAnimTexFlipNode::cAnimTexFlipNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start)
    : cAnimObjectNode(bucket, ATYPE_ANIMTEXFLIP, instance, data, start, 1)
{
    tAnimTexFlipData* flipData = static_cast<tAnimTexFlipData*>(data);
    float step = flipData->FlipSpeed * (1.0f / 60.0f);
    float texture = flipData->StartTexture;
    FlipTime = 0.0f;
    FlipStep = step;
    float first = FlipTime;
    if (texture < first) {
        ASSERT(first);
        Texture = EA::Math::floatToInt(EA::Math::fCeil(frand(7.0f) + first));
    } else {
        Texture = flipData->StartTexture;
    }
    if (flipData->StartTexture == -2.0f) {
        RandomTexture = 1;
    } else {
        RandomTexture = 0;
    }
    ASSERT(Texture >= 0 && Texture < 8);
    Flip.init(Instance, Texture);
}
#endif

INCLUDE_ASM("object/animobject", __16cAnimTexFlipNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// The node as a replay frame has it.
cAnimTexFlipNode::cAnimTexFlipNode(int bucket, cBxReplayFrame* data) : cAnimObjectNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cAnimTexFlipNodeState*>(this)), sizeof(cAnimTexFlipNodeState));
    ASSERT(cAnimTexFlipNodeState::StateSize == sizeof(cAnimTexFlipNodeState));
    Flip.init(Instance, Texture);
}
#endif

INCLUDE_ASM("object/animobject", update__16cAnimTexFlipNode);
#ifdef SKIP_ASM
// Changes the texture when it is time, and moves the animation on.
void cAnimTexFlipNode::update()
{
    if (FlipStep > 0.0f) {
        FlipTime += FlipStep;
        if (FlipTime >= 1.0f) {
            FlipTime -= 1.0f;
            if (RandomTexture && Flip.getNumTextures() >= 2) {
                Texture = EA::Math::floatToInt(
                    EA::Math::fCeil(frand(0.0f, static_cast<float>(Flip.getNumTextures() - 1))));
            } else {
                Texture++;
                if (Texture >= Flip.getNumTextures()) {
                    Texture = 0;
                }
            }
            Flip.setTexIndex(Texture);
        }
    }
    cAnimObjectNode::update();
}
#endif

INCLUDE_ASM("object/animobject", render__16cAnimTexFlipNode);
#ifdef SKIP_ASM
// Draws the instance, unless the course does.
void cAnimTexFlipNode::render()
{
    if (Instance->m_iFlags & INST_DRAWN_BY_NODE) {
        drawInstance(alignedMatrix(&Instance->m_fmTransform), 1);
    }
}
#endif

INCLUDE_ASM("object/animobject", drawInstance__16cAnimTexFlipNodePC8t4Matrixi);
#ifdef SKIP_ASM
// Draws with the flip's texture in the materials, and puts back what they had.
void cAnimTexFlipNode::drawInstance(const t4Matrix* transform, int flag)
{
    int saved[4];
    Flip.applyTextures(saved);
    cAnimObjectNode::drawInstance(transform, flag);
    Flip.restoreTextures(saved);
}
#endif

INCLUDE_ASM("object/animobject", writeToReplayFrame__16cAnimTexFlipNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Saves the state.
void cAnimTexFlipNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cAnimObjectNode::writeToReplayFrame(data);
    cAnimTexFlipNodeState* state = this;
    state->StateSize = sizeof(cAnimTexFlipNodeState);
    state->StateMarker = kStateMarker_AnimTexFlipNode;
    data->write(reinterpret_cast<const char*>(state), sizeof(cAnimTexFlipNodeState));
}
#endif

INCLUDE_ASM("object/animobject", _GLOBAL_$I$__15cAnimObjectNodeiiP15tInstanceRecordP15tAnimObjectDataii);

// The copy of the header's inline.
INCLUDE_ASM("object/animobject", isInView__15cAnimObjectNode);

// The copy of the inline defined above.
INCLUDE_ASM("object/animobject", createFrames__15cAnimObjectNode);

// This file's copy of the frame class's empty inline destructor (calls go to 0x0016A558).
INCLUDE_ASM("object/animobject", animObjectDeleteFrame);
#ifdef SKIP_ASM
// Written as a plain function: the class has another name at another address.
extern "C" void animObjectDeleteFrame(void* self, int flags)
{
    if (flags & 1) {
        ::operator delete(self);
    }
}
#endif

INCLUDE_ASM("object/animobject", _$_16cAnimTexFlipNode);
#ifdef SKIP_ASM
// Empty; the base classes have theirs.
cAnimTexFlipNode::~cAnimTexFlipNode()
{}
#endif

INCLUDE_ASM("object/animobject", _$_14cAnimDeltaNode);
#ifdef SKIP_ASM
// Empty; the base classes have theirs.
cAnimDeltaNode::~cAnimDeltaNode()
{}
#endif

INCLUDE_ASM("object/animobject", setPosition__15cAnimObjectNodeRC8t4VectorRC8t3Vector);
#ifdef SKIP_ASM
// The same as setBoundsPose.
void cAnimObjectNode::setPosition(const t4Vector& center, const t3Vector& value)
{
    setBoundsPose(center, value);
}
#endif

INCLUDE_ASM("object/animobject", hasBounds__15cAnimObjectNode);
#ifdef SKIP_ASM
// Whether riders can hit its box.
int cAnimObjectNode::hasBounds()
{
    return Bounds != 0;
}
#endif

// This file's copy of cTexFlip's inline destructor (calls go to _$_8cTexFlip).
INCLUDE_ASM("object/animobject", animObjectDeleteTexFlip);
#ifdef SKIP_ASM
// The vtable has to be named by its address here (the compiler's own name for it can't be declared).
extern int texFlipVtable[] asm("_vt$8cTexFlip");
extern "C" void animObjectDeleteTexFlip(void* self, int flags)
{
    *reinterpret_cast<int**>(static_cast<char*>(self) + 0x2C) = texFlipVtable;
    if (flags & 1) {
        ::operator delete(self);
    }
}
#endif

// This file's copy of the graphics manager's inline that forwards to the object behind it (util/menu.cpp has
// another, menuSetPixelTest); nothing calls it.
INCLUDE_ASM("object/animobject", animObjectSetPixelTest__12cGraphicsManiif);
#ifdef SKIP_ASM
void cGraphicsMan::animObjectSetPixelTest(int value, int value2, float f)
{
    gPS2GraphicsMan.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("object/animobject", animObjectFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void animObjectFreeBlock(void* block)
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

INCLUDE_ASM("object/animobject", animObjectFreeArray__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete[]).
void animObjectFreeArray(void* block)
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
