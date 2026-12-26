#include "common.h"
#ifdef SKIP_ASM
#include "world/coursedata.h" // first: see its own comment
#include "ui/overlaycolours.h"
#include "render/lightman.h"
#include "render/graphicsman.h"
#include "bx/appman.h"
#include "main/game.h"
#include "main/gametable.h"
#include "object/counternode.h"
extern "C" {
void SetDepthMask(cPS2GraphicsMan*, int value, int one);
}
class tUVScrollModel;
class tWorldMaterial;
// The model of an instance as these two draws read it (descriptive names).
struct tCourseModelMesh {
    char Unknown00[0x1C];
    int HasTransform; // whether it has its own transform
};
struct tCourseModel {
    int NumMeshes;
    int Flags;
    char Unknown08[4];
    float AnimLength; // 0 for a model that does not move
    char Unknown10[0x14];
    tCourseModelMesh* Meshes[1];
};
struct tCourseModelEntry {
    tCourseModel* Model;
    int Unknown04;
};
static inline tCourseModelEntry* courseModels(cCourseData* course)
{
    return *reinterpret_cast<tCourseModelEntry**>(&course->Unknown018);
}
struct tMdrModelFile;
struct tMdrMeshData;
tMdrMeshData* getMeshData(tMdrModelFile* file, int index);
extern tRaceRoster gRoster;
#endif

INCLUDE_ASM("_Unknown/tu_001E8018", drawCourseModels__FP11cCourseData);
#ifdef SKIP_ASM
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
    // The loop counters are declared here: their order gives the stack slots retail uses.
    int i;
    int n;
    int j;
    gPS2GraphicsMan.SetVu1Program(5, 0);
    gGraphicsMan.SetPixelTest(0, 2, 0.01f);
    for (i = 0; i < 0xA2; i++) {
        tPS2TGroup* group = course->Unknown050.getGroup(i);
        if (!group) {
            break;
        }
        if (!group->InView) {
            continue;
        }
        for (n = 0; n < course->getNumNodes(); n++) {
            tPS2INode* node = &group->Nodes[n];
            int mode = gRoster.Mode;
            int count = (mode == kGameModePracticeShowoff || mode == kGameModeCircuitShowoff) ? node->NumModelsAndGems
                                                                                             : node->NumModels;
            if (!count || !nodeBit(group, n)) {
                continue;
            }
            tGroupRef* refs = group->Refs + node->FirstModel;
            for (j = 0; j < count; j++) {
                tInstanceRecord* inst = &group->Instances[refs[j].Index];
                tCourseModel* model = courseModels(course)[inst->ModelIndex].Model;
                if ((inst->m_iFlags & 3) != 3) {
                    continue;
                }
                t4Vector min(inst->m_fvMin, 1.0f);
                t4Vector max(inst->m_fvMax, 1.0f);
                if (gPS2GraphicsMan.ClipBoxToView(min, max) == 1) {
                    continue;
                }
                ASSERT((reinterpret_cast<unsigned int>(inst) & 0xF) == 0);
                const t4Matrix* lights = &inst->LightMats;
                if (model->AnimLength != 0.0f) {
                    tCourseModelMesh** meshes = model->Meshes;
                    tStackMatrix matrices[64];
                    ASSERT(model->NumMeshes <= 64);
                    int frame = 0;
                    for (int k = 0; k < model->NumMeshes; k++) {
                        if (meshes[k]->HasTransform) {
                            tModelMatrix* data = reinterpret_cast<tModelMatrix*>(
                                getMeshData(reinterpret_cast<tMdrModelFile*>(model), frame++));
                            ASSERT((reinterpret_cast<unsigned int>(data) & 0xF) == 0);
                            *reinterpret_cast<tModelMatrix*>(&matrices[k]) = *data;
                        } else {
                            matrices[k].identity();
                        }
                    }
                    gGraphicsMan.RenderModel(reinterpret_cast<tUVScrollModel*>(model),
                                             reinterpret_cast<tWorldMaterial*>(gCourseData.Materials), inst, lights,
                                             reinterpret_cast<int>(matrices), 0);
                } else {
                    gGraphicsMan.RenderModel(reinterpret_cast<tUVScrollModel*>(model),
                                             reinterpret_cast<tWorldMaterial*>(gCourseData.Materials), inst, lights, 0,
                                             0);
                }
            }
        }
    }
    gPS2GraphicsMan.SetVu1Program(0, 0);
    gGraphicsMan.SetPixelTest(0, 2, 0.08f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8018", drawRecordInstance__FP11cCourseDataP15tInstanceRecordPC8t4MatrixP10tLightMats);
#ifdef SKIP_ASM
// Draws the model of the instance the record names, unless it is hidden.
void drawRecordInstance(cCourseData* course, tInstanceRecord* record, const t4Matrix* matrix, tLightMats* lights)
{
    tInstanceRecord* instance = findCourseInstance(course, *reinterpret_cast<tInstanceId*>(record));
    tCourseModel* model = courseModels(course)[instance->ModelIndex].Model;
    if ((model->Flags & 1) == 0) {
        gPS2GraphicsMan.SetVu1Program(5, 0);
        gGraphicsMan.RenderModel(reinterpret_cast<tUVScrollModel*>(model),
                                 reinterpret_cast<tWorldMaterial*>(gCourseData.Materials),
                                 reinterpret_cast<const tInstanceRecord*>(matrix),
                                 reinterpret_cast<const t4Matrix*>(lights), 0, 0);
        gPS2GraphicsMan.SetVu1Program(0, 0);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8018", drawCourseFlares__FP11cCourseData);
#ifdef SKIP_ASM
// Queues the lights of the nodes in view that are on the screen, then has the queue drawn.
void drawCourseFlares(cCourseData* course)
{
    cGame* game = gApplication.Game;
    if (game) {
        char* view = *reinterpret_cast<char**>(reinterpret_cast<char*>(game) + 0x24);
        gPS2GraphicsMan.SetFlareView(*reinterpret_cast<int*>(reinterpret_cast<char*>(game) + 0x290));
        for (int i = 0; i < 0xA2; i++) {
            tPS2TGroup* group = course->Unknown050.getGroup(i);
            if (!group) {
                break;
            }
            if (group->InView) {
                for (int n = 0; n < course->getNumNodes(); n++) {
                    tPS2INode* node = &group->Nodes[n];
                    int count = node->Unknown06;
                    if (count == 0) {
                        continue;
                    }
                    int mask = 1 << n;
                    if (!(group->NodesInView & mask)) {
                        continue;
                    }
                    tGroupRef* refs = group->Refs + *reinterpret_cast<short*>(node->Unknown12);
                    for (int j = 0; j < count; j++) {
                        tLightRecord* item = &reinterpret_cast<tLightRecord*>(group->Unknown14)[refs[j].Index];
                        ASSERT(item->FlareSize >= 0);
                        {
                            t4Vector position(item->m_fvWorldPos, 1.0f);
                            if (gPS2GraphicsMan.pointOutCode(position)) {
                                continue;
                            }
                        }
                        t4Vector position = gPS2GraphicsMan.ProjectToClip(t4Vector(item->m_fvWorldPos, 1.0f));
                        float depth = position.w();
                        if (0.0f < depth && depth < *reinterpret_cast<float*>(view + 0x5C)) {
                            gPS2GraphicsMan.QueueFlare(item, depth);
                        }
                    }
                }
            }
        }
        gPS2GraphicsMan.SetUpFlares();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8018", _GLOBAL_$I$drawCourseModels__FP11cCourseData);

INCLUDE_ASM("_Unknown/tu_001E8018", flareSetPixelTest__FP12cGraphicsManiif);
#ifdef SKIP_ASM
void flareSetPixelTest(cGraphicsMan*, int value, int value2, float f)
{
    gPS2GraphicsMan.SetPixelTest(value, value2, f, 1);
}
#endif
