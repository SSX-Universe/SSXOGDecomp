#include "common.h"
#ifdef SKIP_ASM
#include "world/coursedata.h" // first: see its own comment
#include "ui/overlaycolours.h"
#include "render/lightman.h"
#include "render/unknown295e90.h"
#include "bx/appman.h"
#include "main/game.h"
#include "object/counternode.h"
extern "C" {
void SetDepthMask(cPS2GraphicsMan*, int value, int one);
}
class tUVScrollModel;
class tWorldMaterial;
// The model of an instance as these two draws read it (descriptive names).
struct tUnknown1E8420Mesh {
    char Unknown00[0x1C];
    int Unknown1C; // whether it has its own transform
};
struct tUnknown1E8420Model {
    int NumMeshes;
    int Flags;
    char Unknown08[4];
    float Unknown0C;
    char Unknown10[0x14];
    tUnknown1E8420Mesh* Meshes[1];
};
struct tUnknown1E8420Entry {
    tUnknown1E8420Model* Model;
    int Unknown04;
};
static inline tUnknown1E8420Entry* courseModels(cCourseData* course)
{
    return *reinterpret_cast<tUnknown1E8420Entry**>(&course->Unknown018);
}
struct tMdrModelFile;
struct tMdrMeshData;
tMdrMeshData* getMeshData(tMdrModelFile* file, int index);
extern char D_0027B810[];
#endif

INCLUDE_ASM("_Unknown/tu_001E8018", drawCourseModels__FP11cCourseData);
#ifdef SKIP_ASM
// 99.96%: two of the spilled loop variables are in each other's stack slots.
// Draws the models in the nodes in view, each with its meshes' own transforms where the model has a time.
static inline int nodeBit(tPS2TGroup* group, int n)
{
    return group->NodesInView & (1 << n);
}
struct __attribute__((aligned(8))) tModelMatrix {
    long Words[8];
};
void drawCourseModels(cCourseData* course)
{
    D_002913B0.SetVu1Program(5, 0);
    D_00295E90.SetPixelTest(0, 2, 0.01f);
    for (int i = 0; i < 0xA2; i++) {
        tPS2TGroup* group = course->Unknown050.getGroup(i);
        if (!group) {
            break;
        }
        if (!group->InView) {
            continue;
        }
        for (int n = 0; n < course->getNumNodes(); n++) {
            tPS2INode* node = &group->Nodes[n];
            int mode = *reinterpret_cast<int*>(D_0027B810 + 0x278);
            int count = (mode == 3 || mode == 5) ? node->NumModelsAndGems : node->NumModels;
            if (!count || !nodeBit(group, n)) {
                continue;
            }
            tGroupRef* refs = group->Refs + node->FirstModel;
            for (int j = 0; j < count; j++) {
                tInstanceRecord* inst = &group->Instances[refs[j].Index];
                tUnknown1E8420Model* model = courseModels(course)[inst->UnknownCC].Model;
                if ((inst->m_iFlags & 3) != 3) {
                    continue;
                }
                t4Vector min(inst->m_fvMin, 1.0f);
                t4Vector max(inst->m_fvMax, 1.0f);
                if (D_002913B0.ClipBoxToView(min, max) == 1) {
                    continue;
                }
                ASSERT((reinterpret_cast<unsigned int>(inst) & 0xF) == 0);
                const t4Matrix* lights = &inst->LightMats;
                if (model->Unknown0C != 0.0f) {
                    tUnknown1E8420Mesh** meshes = model->Meshes;
                    tStackMatrix matrices[64];
                    ASSERT(model->NumMeshes <= 64);
                    int frame = 0;
                    for (int k = 0; k < model->NumMeshes; k++) {
                        if (meshes[k]->Unknown1C) {
                            tModelMatrix* data = reinterpret_cast<tModelMatrix*>(
                                getMeshData(reinterpret_cast<tMdrModelFile*>(model), frame++));
                            ASSERT((reinterpret_cast<unsigned int>(data) & 0xF) == 0);
                            *reinterpret_cast<tModelMatrix*>(&matrices[k]) = *data;
                        } else {
                            matrices[k].identity();
                        }
                    }
                    D_00295E90.RenderModel(reinterpret_cast<tUVScrollModel*>(model),
                                             reinterpret_cast<tWorldMaterial*>(gCourseData.Materials), inst, lights,
                                             reinterpret_cast<int>(matrices), 0);
                } else {
                    D_00295E90.RenderModel(reinterpret_cast<tUVScrollModel*>(model),
                                             reinterpret_cast<tWorldMaterial*>(gCourseData.Materials), inst, lights, 0,
                                             0);
                }
            }
        }
    }
    D_002913B0.SetVu1Program(0, 0);
    D_00295E90.SetPixelTest(0, 2, 0.08f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8018", drawRecordInstance__FP11cCourseDataP15tInstanceRecordPC8t4MatrixP10tLightMats);
#ifdef SKIP_ASM
// against xori and beqz).
// Draws the model of the instance the record names, unless it is hidden.
void drawRecordInstance(cCourseData* course, tInstanceRecord* record, const t4Matrix* matrix, tLightMats* lights)
{
    tInstanceRecord* instance = findCourseInstance(course, *reinterpret_cast<tInstanceId*>(record));
    tUnknown1E8420Model* model = courseModels(course)[instance->UnknownCC].Model;
    if ((model->Flags & 1) == 0) {
        D_002913B0.SetVu1Program(5, 0);
        D_00295E90.RenderModel(reinterpret_cast<tUVScrollModel*>(model), reinterpret_cast<tWorldMaterial*>(gCourseData.Materials),
                                 reinterpret_cast<const tInstanceRecord*>(matrix),
                                 reinterpret_cast<const t4Matrix*>(lights), 0, 0);
        D_002913B0.SetVu1Program(0, 0);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8018", func_001E84F8__FP11cCourseData);
#ifdef SKIP_ASM
// 79.0%: checked against the assembly; the behaviour is the same; registers and the induction variables of the loop
// differ.
// Queues the lights of the nodes in view that are on the screen, then has the queue drawn.
void func_001E84F8(cCourseData* course)
{
    cGame* game = D_002852F8.getGame();
    if (!game) {
        return;
    }
    char* view = *reinterpret_cast<char**>(reinterpret_cast<char*>(game) + 0x24);
    D_002913B0.SetFlareView(*reinterpret_cast<int*>(reinterpret_cast<char*>(game) + 0x290));
    for (int i = 0; i < 0xA2; i++) {
        tPS2TGroup* group = course->Unknown050.getGroup(i);
        if (!group) {
            break;
        }
        if (!group->InView) {
            continue;
        }
        for (short n = 0; n < course->getNumNodes(); n++) {
            tPS2INode* node = &group->Nodes[n];
            int count = node->Unknown06;
            if (!count || !(group->NodesInView & (1 << n))) {
                continue;
            }
            tGroupRef* refs = group->Refs + *reinterpret_cast<short*>(node->Unknown12);
            for (int j = 0; j < count; j++) {
                tLightRecord* item =
                    &reinterpret_cast<tLightRecord*>(group->Unknown14)[refs[j].Index];
                t4Vector position(item->m_fvWorldPos, 1.0f);
                D_002913B0.computeNetMatrix();
                t4Vector projected = D_002913B0.ScreenNetMatrix.matrix() * position;
                float inverseW = 1.0f / projected.w();
                projected.x() *= inverseW;
                projected.y() *= inverseW;
                projected.w() = inverseW;
                const float* high = D_002913B0.ScreenBounds;
                const float* low = high + 4;
                int outside = 0;
                if (projected.x() < high[0]) {
                    outside = 2;
                }
                if (low[0] < projected.x()) {
                    outside |= 1;
                }
                if (projected.y() < high[1]) {
                    outside |= 8;
                }
                if (low[1] < projected.y()) {
                    outside |= 4;
                }
                if (projected.w() < 0.0f) {
                    outside ^= 0x2F;
                } else {
                    if (high[2] < projected.z()) {
                        outside |= 0x20;
                    }
                    if (projected.z() < low[2]) {
                        outside |= 0x10;
                    }
                }
                if (outside) {
                    continue;
                }
                t4Vector point(item->m_fvWorldPos, 1.0f);
                position = D_002913B0.ProjectToClip(point);
                float depth = position.w();
                if (0.0f < depth && depth < *reinterpret_cast<float*>(view + 0x5C)) {
                    D_002913B0.QueueFlare(item, depth);
                }
            }
        }
    }
    D_002913B0.SetUpFlares();
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8018", _GLOBAL_$I$drawCourseModels__FP11cCourseData);

INCLUDE_ASM("_Unknown/tu_001E8018", func_001E8960__FP14cUnknown295E90iif);
#ifdef SKIP_ASM
void func_001E8960(cUnknown295E90*, int value, int value2, float f)
{
    D_002913B0.SetPixelTest(value, value2, f, 1);
}
#endif
