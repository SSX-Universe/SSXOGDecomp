#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "ui/overlaycolours.h"
#include "ui/overlaytextcolours.h"
#include "main/game.h"
#include "ai/ai.h"
#include "main/lessonman.h"
#include "replay/replay.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "realmem.h"
#include "render/graphicsman.h"
#include "render/2drender.h"
#include "render/font.h"
#include "render/ps2bezierman.h"
#include "object/counternode.h"
#include "ui/overlayman.h"
#include "util/menu.h"
#include "sound/asyncsys.h"
extern cMenuSys gMenuSystem;
// The parts of an instance's model that the fence mesh reads (descriptive names; object/railmannode's tUVScrollModel).
struct tFenceShort2 {
    tFenceShort2() {}
    tFenceShort2(short x, short y)
    {
        X = x;
        Y = y;
    }
    short X, Y;
};
struct tFenceShort3 {
    short X, Y, Z;
};
struct tFenceSourceMesh {
    char Unknown00[0x24];
    int Material;
    int Unknown28;
    int Unknown2C;
    char* Data;
};
struct tFenceSourceModel {
    int NumMeshes; // 1 for a fence
    char Unknown04[0xC];
    t3Vector Scale;
    char Unknown1C[8];
    tFenceSourceMesh* Meshes[1];
};
struct tFenceSourceEntry {
    tFenceSourceModel* Model;
    int Unknown04;
};
extern "C" void lessonManApplyView(cGraphicsMan* graphics);
extern "C" void lessonManSetViewportPerspective(cGraphicsMan* graphics, float fov, float zNear, float zFar);
extern c2DRender gShapeRenderer;

class cCourseData;
extern cCourseData gCourseData; // the course data
void listGroupsNear(cCourseData* course, const t4Vector& position, int count);
extern "C" void clipGroups(cCourseData* course, const t4Vector& position, float range);
void drawPatchesInView(cCourseData* course);
void drawCourseModels(cCourseData* course);
void drawCourseFlares(cCourseData* course);
extern "C" int sprintf(char* out, const char* format, ...); // sprintf
extern "C" void FILE_exists(const char* name);
extern "C" void* FILE_loadpack(const char* name, int flags); // loads a file
void clearLightMats(tLightMats* mats); // render/lightman

extern int kObjNodeDrawBuckets[13]; // the buckets to draw

// The model class of render/mdrmodel (name from its allocation string).
class cMdrModel {
public:
    cMdrModel();
    ~cMdrModel();
    void load(const char* name, int hasTextures, const char* textureName);
    void load(const void* data, int size);
    void unload();
    void drawModel(const tInstanceRecord* inst, const t4Matrix* matrix);

    /* 0x00 */ char* Block;
    /* 0x04 */ char* File;
    /* 0x08 */ void* Materials;
    /* 0x0C */ char Unknown0C[0x24];
};

// The sky: a model with a node of its own (descriptive name, after its allocation, "SkyNode").
class cSkyObjNode : public cMdrModel, public cBxObjNode {
public:
    cSkyObjNode(int bucket);
    virtual ~cSkyObjNode();
    virtual void render();
};

// A fence's or flag's mesh (object/railmannode's tFenceMesh). Size 0x60.
struct tFenceMesh : public cMdrModel {
    void init(tInstanceRecord* inst, t4Vector* top, t4Vector* base); // fills it from the instance's mesh
    tFenceMesh();
    virtual ~tFenceMesh();
    void* getColumns();
    void render(const tInstanceRecord* inst, const t4Matrix* matrix);

    /* 0x30 */ tBool Used;
    /* 0x34 */ int Unknown34;
    /* 0x38 */ int Unknown38;
    /* 0x3C */ int Unknown3C;
    /* 0x40 */ t4Vector Normal;
};

// The pool of those meshes (cGame::FlexPanelMan).
class cFlexPanelMan {
public:
    cFlexPanelMan(int count);
    ~cFlexPanelMan();
    tFenceMesh* allocMesh();
    void freeMesh(tFenceMesh* mesh);

    /* 0x00 */ int Count;
    /* 0x04 */ tFenceMesh* Meshes;
};

// Three node classes that add nothing (descriptive names, after their allocations: "LensFlares", "ModelsNode", "TerrainNode").
class cLensFlareObjNode : public cBxObjNode {
public:
    cLensFlareObjNode(int bucket);
    virtual ~cLensFlareObjNode();
    virtual void render();
};
class cModelsObjNode : public cBxObjNode {
public:
    cModelsObjNode(int bucket);
    virtual ~cModelsObjNode();
    virtual void render();
};
class cTerrainObjNode : public cBxObjNode {
public:
    cTerrainObjNode(int bucket);
    virtual ~cTerrainObjNode();
    virtual void render();
};
#endif

INCLUDE_ASM("object/objnodes", renderObjectBuckets);
#ifdef SKIP_ASM
// Draws the nodes of the view's thirteen buckets.
extern "C" void renderObjectBuckets(cGame* game)
{
    for (int i = 0; i < 13; i++) {
        gBucketMan.renderBucket(kObjNodeDrawBuckets[i]);
    }
}
#endif

INCLUDE_ASM("object/objnodes", renderGame__FP5cGame);
#ifdef SKIP_ASM
// Descriptive names, inferred: inlines of the original.
static inline float clamp(float value, float low, float high)
{
    return value < low ? low : (value > high ? high : value);
}
// Descriptive name: the matrix of the view being drawn.
static inline void setMatrix(cGraphicsMan* graphics, const tDrawMatrix& matrix)
{
    *graphics->CurrentView = matrix;
}
static inline float clampColour(float value, float max)
{
    if (value < 0.0f) {
        return 0.0f;
    }
    if (value > max) {
        return max;
    }
    return value;
}
// Descriptive name: how much of the picture is dark.
static inline void setFade(cPS2GraphicsMan* graphics, float fade)
{
    graphics->RGBAScale[3] = static_cast<unsigned int>((1.0f - clampColour(fade, 1.0f)) * 128.0f);
}
// Descriptive name: the states that are a race.
static inline bool isRacing(int state) { return state != 0 && state < 10; }

// Draws the frame: every view in turn, then the fade, the frame rate and the menu.
void renderGame(cGame* game)
{
    if (game->FrameRate < 0.0f) {
        game->FrameRate = 30.0f;
    }
    int now = gApplication.TimerTick;
    int ticks = now - game->LastDrawTick;
    game->LastDrawTick = now;
    if (ticks > 0) {
        game->FrameRate = game->FrameRate * (5.0f / 6.0f) + 60.0f / ticks * (1.0f / 6.0f);
    }

    if (!game->DynamicLOD) {
        game->RiderLODScale = 1.0f;
    } else {
        game->RiderLODScale *= (game->FrameRate - 30.0f) * (1.0f / 180.0f) + 1.0f;
        game->RiderLODScale = clamp(game->RiderLODScale, 0.4f, 4.0f);
    }

    float range = 30000.0f;
    if (gApplication.getGame()->Replay && isRacing(gApplication.getGame()->Replay->State)) {
        float limit = game->CourseConf->FarClip;
        if (!(limit < range)) {
            range = limit;
        }
    } else if (gApplication.getGame()->AI->CurrentAIState == AIS_PreRace) {
        float limit = game->CourseConf->FarClip;
        range = limit < 30000.0f ? 30000.0f : limit;
    } else if (cCourseConf* course = game->CourseConf) {
        if (game->NumViews >= 2) {
            range = course->SplitFarClip;
        } else {
            range = course->FarClip;
        }
    }

    float fade = 0.0f;
    gGraphicsMan.SetTextureClamp(0);
    gPS2GraphicsMan.ClearFlareQueues();
    for (int i = 0; i < game->NumViews; i++) {
        game->CurrentView = i;
        gGraphicsMan.SetViewportWindow(game->Views[i].Window);
        lessonManSetViewportPerspective(&gGraphicsMan, (game->Views + game->CurrentView)->View.HalfFieldOfView,
                      (game->Views + game->CurrentView)->View.NearPlane, range);
        setMatrix(&gGraphicsMan, *reinterpret_cast<tDrawMatrix*>(&game->Views[game->CurrentView].View.Matrix));
        gPS2GraphicsMan.setView(*gGraphicsMan.CurrentView);
        lessonManApplyView(&gGraphicsMan);
        gGraphicsMan.SetBlendMode(0);
        int layer = gGraphicsMan.getDrawLayer();
        gGraphicsMan.SetDrawLayer(3);
        renderObjectBuckets(game);
        gGraphicsMan.SetDrawLayer(layer);
        layer = gGraphicsMan.getDrawLayer();
        gGraphicsMan.SetDrawLayer(2);
        cApplication& app = gApplication;
        app.BezierMan->DrawPatches();
        gGraphicsMan.SetDrawLayer(layer);
        float amount = game->Views[game->CurrentView].View.LastPicture;
        if (fade < amount) {
            fade = amount;
        }
    }

    cOverlayMan* overlays = gApplication.getGame()->OverlayMan;
    if (overlays->isGamePaused()) {
        setFade(&gPS2GraphicsMan, 0.0f);
    } else {
        setFade(&gPS2GraphicsMan, clampColour(fade, 1.0f));
    }

    gGraphicsMan.SetViewportWindow(0.0f, 0.0f, gPS2GraphicsMan.FrameWidth, gPS2GraphicsMan.FrameHeight);
    gGraphicsMan.setOrtho(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);

    if (gApplication.Unknown784) {
        int layer = gGraphicsMan.getDrawLayer();
        gGraphicsMan.SetDrawLayer(0x13);
        gGraphicsMan.SetDepthMask(1);
        gGraphicsMan.SetPixelTest(2, 2, 0.08f);
        gShapeRenderer.setDepth(0.002f);
        gShapeRenderer.setColour(tRGB(1.0f, 1.0f, 0.0f));
        game->TitleFont->textShadowed(10.0f, 100.0f, "FPS=%4.2f", game->FrameRate);
        gGraphicsMan.SetPixelTest(1, 2, 0.08f);
        gGraphicsMan.SetDepthMask(0);
        gGraphicsMan.SetDrawLayer(layer);
    }

    if (gMenuSystem.isActive()) {
        gMenuSystem.render();
    }
    cLessonMan* node = game->LessonMan;
    if (node) {
        node->render();
    }
    gGraphicsMan.ModuleDrawFrame();
}
#endif

INCLUDE_ASM("object/objnodes", render__15cTerrainObjNode);
#ifdef SKIP_ASM
// Three small helpers, in line in retail; the names are descriptive.
static inline const t4Vector* currentViewPosition(cGame* game)
{
    return &game->Views[game->CurrentView].View.Position;
}

static inline cGame* checkedGame(cGame* game, const t4Vector* position)
{
    ASSERT(position);
    return game;
}

static inline cGame* gameOf(cApplication* app)
{
    ASSERT(app);
    return app->Game;
}

// Updates the course data for the current view. As in retail, a game skips the test of the course's settings.
void cTerrainObjNode::render()
{
    cApplication& app = gApplication;
    cGame* game = app.Game;
    ASSERT(&gApplication);
    const t4Vector* position = currentViewPosition(game);
    float range = 30000.0f;
    if (game || checkedGame(game, position)->CourseConf) {
        cGame* now = gameOf(&gApplication);
        __typeof__(now->CourseConf) conf = now->CourseConf;
        ASSERT(conf);
        range = now->NumViews >= 2 ? conf->SplitFarClip : conf->FarClip;
    }
    listGroupsNear(&gCourseData, *position, 4);
    clipGroups(&gCourseData, *position, range);
    drawPatchesInView(&gCourseData);
}
#endif

INCLUDE_ASM("object/objnodes", render__14cModelsObjNode);
#ifdef SKIP_ASM
// The course's models.
void cModelsObjNode::render() { drawCourseModels(&gCourseData); }
#endif

INCLUDE_ASM("object/objnodes", render__17cLensFlareObjNode);
#ifdef SKIP_ASM
// The lens flares.
void cLensFlareObjNode::render() { drawCourseFlares(&gCourseData); }
#endif

INCLUDE_ASM("object/objnodes", __11cSkyObjNodei);
#ifdef SKIP_ASM
// Descriptive name: a course's name from the application's list. The constructor below needs it as an inline to match.
template <class T> inline const char* courseName(T& app,
                                                 int course) { return getModelEntryName(&app.ModelNames, course); }
cSkyObjNode::cSkyObjNode(int bucket) : cBxObjNode(bucket)
{
    char path[0x100];
    sprintf(path, "|data/models/%s_sky", courseName(gApplication, gApplication.getGame()->CourseIndex));
    load(path, 1, 0);
}
#endif

INCLUDE_ASM("object/objnodes", _$_11cSkyObjNode);
#ifdef SKIP_ASM
cSkyObjNode::~cSkyObjNode()
{
    unload();
}
#endif

INCLUDE_ASM("object/objnodes", render__11cSkyObjNode);
#ifdef SKIP_ASM

// Draws the model around the current view.
void cSkyObjNode::render()
{
    t4Matrix matrix;
    matrix.Rows[0].x() = 1.0f;
    matrix.Rows[1].x() = 0.0f;
    matrix.Rows[2].x() = 0.0f;
    matrix.Rows[3].x() = 0.0f;
    matrix.Rows[0].y() = 0.0f;
    matrix.Rows[1].y() = 1.0f;
    matrix.Rows[2].y() = 0.0f;
    matrix.Rows[3].y() = 0.0f;
    matrix.Rows[0].z() = 0.0f;
    matrix.Rows[1].z() = 0.0f;
    matrix.Rows[2].z() = 1.0f;
    matrix.Rows[3].z() = 0.0f;
    matrix.Rows[0].w() = 0.0f;
    matrix.Rows[1].w() = 0.0f;
    matrix.Rows[2].w() = 0.0f;
    matrix.Rows[3].w() = 1.0f;
    cGame* game = gApplication.getGame();
    const float* position = reinterpret_cast<const float*>(&game->Views[game->CurrentView].View.Position);
    reinterpret_cast<float*>(&matrix.Rows[3])[0] = position[0];
    reinterpret_cast<float*>(&matrix.Rows[3])[1] = position[1];
    reinterpret_cast<float*>(&matrix.Rows[3])[2] = position[2];
    reinterpret_cast<float*>(&matrix.Rows[3])[3] = position[3];
    tLightMats lights;
    clearLightMats(&lights);
    int layer = gGraphicsMan.getDrawLayer();
    gGraphicsMan.SetDrawLayer(0);
    gGraphicsMan.SetTextureClamp(1);
    gGraphicsMan.SetDepthMask(1);
    gGraphicsMan.SetPixelTest(2, 0, 0.08f);
    drawModel(reinterpret_cast<const tInstanceRecord*>(&matrix), reinterpret_cast<const t4Matrix*>(&lights));
    gGraphicsMan.SetPixelTest(0, 2, 0.08f);
    gGraphicsMan.SetDepthMask(0);
    gGraphicsMan.SetTextureClamp(0);
    gGraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("object/objnodes", __13cFlexPanelMani);
#ifdef SKIP_ASM
// Makes the pool: every mesh is a copy of data/models/flex16.mdr.
cFlexPanelMan::cFlexPanelMan(int count)
{
    Count = count;
    FILE_exists("data/models/flex16.mdr");
    ASSERT(count >= 0);
    void* data = FILE_loadpack("data/models/flex16.mdr", 0x10);
    int size = MEM_size(data); // the file's size
    Meshes = new ("FlexPanels", 0) tFenceMesh[count];
    for (int i = 0; i < count; i++) {
        Meshes[i].load(data, size);
    }
    REAL__MEM_free(data);
}
#endif

INCLUDE_ASM("object/objnodes", _$_13cFlexPanelMan);
#ifdef SKIP_ASM
cFlexPanelMan::~cFlexPanelMan()
{
    delete[] Meshes;
}
#endif

INCLUDE_ASM("object/objnodes", allocMesh__13cFlexPanelMan);
#ifdef SKIP_ASM
// A mesh that is not in use, or 0.
tFenceMesh* cFlexPanelMan::allocMesh()
{
    tFenceMesh* mesh = Meshes;
    for (int i = 0; i < Count; i++, mesh++) {
        if (!mesh->Used) {
            mesh->Used = kTrue;
            return &Meshes[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("object/objnodes", freeMesh__13cFlexPanelManP10tFenceMesh);
#ifdef SKIP_ASM
// Gives a mesh back to the pool.
void cFlexPanelMan::freeMesh(tFenceMesh* mesh)
{
    tFenceMesh* m = Meshes;
    for (int i = 0; i < Count; i++, m++) {
        if (mesh == m) {
            m->Used = kFalse;
            return;
        }
    }
}
#endif

INCLUDE_ASM("object/objnodes", __10tFenceMesh);
#ifdef SKIP_ASM
tFenceMesh::tFenceMesh()
{
    Used = kFalse;
}
#endif

INCLUDE_ASM("object/objnodes", _$_10tFenceMesh);
#ifdef SKIP_ASM
tFenceMesh::~tFenceMesh()
{
    unload();
}
#endif

INCLUDE_ASM("object/objnodes", init__10tFenceMeshP15tInstanceRecordP8t4VectorT2);
#ifdef SKIP_ASM
// Takes the instance's mesh (a patch with four corners) apart: sixteen points along each of its two edges, and the
// texture coordinates and normals of seventeen columns in the fence's own packet data. The match needs mesh, uv,
// normals and n to be the same variables in both parts, and the last loops to count down.
void tFenceMesh::init(tInstanceRecord* inst, t4Vector* top, t4Vector* base)
{
    tFenceSourceModel* file = reinterpret_cast<tFenceSourceModel*>(File);
    // the course's table of models is at 0x299CE0
    tFenceSourceModel* model = (*reinterpret_cast<tFenceSourceEntry**>(reinterpret_cast<char*>(&gCourseData) + 0x18))
        [inst->ModelIndex].Model;
    ASSERT(model->NumMeshes == 1);
    tFenceSourceMesh* mesh = model->Meshes[0];
    file->Scale = model->Scale;
    Unknown34 = mesh->Material;
    Unknown38 = mesh->Unknown28;
    ASSERT(mesh->Unknown2C == 400);
    tFenceShort2* uv = reinterpret_cast<tFenceShort2*>(mesh->Data + 0xA0);
    int n;
    t2Vector uvB[16];
    t2Vector uvA[16];
    uvB[0] = t2Vector(uv[1].X, uv[1].Y);
    uvA[0] = t2Vector(uv[0].X, uv[0].Y);
    uvB[15] = t2Vector(uv[3].X, uv[3].Y);
    uvA[15] = t2Vector(uv[2].X, uv[2].Y);
    t2Vector stepB = (uvB[15] - uvB[0]) * (1.0f / 15.0f);
    t2Vector stepA = (uvA[15] - uvA[0]) * (1.0f / 15.0f);
    tFenceShort3* normals = reinterpret_cast<tFenceShort3*>(mesh->Data + 0xE0);
    const tFenceShort3* normalA = normals;
    const tFenceShort3* normalB = normals + 1;
    t4Vector first(normals[0].X, normals[0].Y, normals[0].Z, 1.0f);
    t4Vector second(normals[3].X, normals[3].Y, normals[3].Z, 1.0f);
    Normal = !(first + second); // of length 1 over all four parts, w (2) included

    const short* corners = reinterpret_cast<const short*>(mesh->Data + 0x110);
    top[0] = t4Vector(corners[3], corners[4], corners[5], 1.0f);
    base[0] = t4Vector(corners[0], corners[1], corners[2], 1.0f);
    top[15] = t4Vector(corners[9], corners[10], corners[11], 1.0f);
    base[15] = t4Vector(corners[6], corners[7], corners[8], 1.0f);
    t4Vector topStep = top[15] - top[0];
    t4Vector baseStep = base[15] - base[0];
    topStep *= 1.0f / 15.0f;
    baseStep *= 1.0f / 15.0f;
    for (int i = 0; i < 14; i++) {
        top[i + 1] = top[i] + topStep;
        base[i + 1] = base[i] + baseStep;
        uvB[i + 1] = uvB[i] + stepB;
        uvA[i + 1] = uvA[i] + stepA;
    }

    // The packet data of the fence's own copy: two strips, of 12 columns and of 5 that share one.
    int c;
    mesh = file->Meshes[0];
    uv = reinterpret_cast<tFenceShort2*>(mesh->Data + 0xA0);
    normals = reinterpret_cast<tFenceShort3*>(mesh->Data + 0x160);
    for (n = 11, c = 0; n >= 0; n--, c++) {
        uv[0] = tFenceShort2(static_cast<short>(uvA[c].Vector.X), static_cast<short>(uvA[c].Vector.Y));
        uv[1] = tFenceShort2(static_cast<short>(uvB[c].Vector.X), static_cast<short>(uvB[c].Vector.Y));
        uv += 2;
        *normals++ = *normalA;
        *normals++ = *normalB;
    }
    for (n = 4, c = 11; n >= 0; n--, c++) {
        uv[0] = tFenceShort2(static_cast<short>(uvA[c].Vector.X), static_cast<short>(uvA[c].Vector.Y));
        uv[1] = tFenceShort2(static_cast<short>(uvB[c].Vector.X), static_cast<short>(uvB[c].Vector.Y));
        uv += 2;
        *normals++ = *normalA;
        *normals++ = *normalB;
    }
}
#endif

INCLUDE_ASM("object/objnodes", getColumns__10tFenceMesh);
#ifdef SKIP_ASM
// The columns the node fills in, in the first mesh of the file.
void* tFenceMesh::getColumns()
{
    tFenceSourceMesh* mesh = reinterpret_cast<tFenceSourceModel*>(File)->Meshes[0];
    ASSERT(mesh->Unknown2C == 0x370);
    return mesh->Data + 0x240;
}
#endif

INCLUDE_ASM("object/objnodes", render__10tFenceMeshPC15tInstanceRecordPC8t4Matrix);
#ifdef SKIP_ASM
// Draws the bent mesh in the place of the instance's own, with its material.
void tFenceMesh::render(const tInstanceRecord* inst, const t4Matrix* matrix)
{
    tFenceSourceMesh* mesh = reinterpret_cast<tFenceSourceModel*>(File)->Meshes[0];
    void* materials = Materials;
    mesh->Material = Unknown34;
    Materials = *reinterpret_cast<void**>(reinterpret_cast<char*>(&gCourseData) + 0x20);
    mesh->Unknown28 = Unknown38;
    drawModel(inst, matrix);
    Materials = materials;
}
#endif

INCLUDE_ASM("object/objnodes", _GLOBAL_$I$renderObjectBuckets);

INCLUDE_ASM("object/objnodes", objNodeSetColour__FP9c2DRenderRC8t3Vector);
#ifdef SKIP_ASM
void objNodeSetColour(c2DRender* renderer, const t3Vector& colour)
{
    renderer->setColour(colour.Vector.X, colour.Vector.Y, colour.Vector.Z);
}
#endif

INCLUDE_ASM("object/objnodes", objNodesSetTextureClamp__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::objNodesSetTextureClamp(int value)
{
    gPS2GraphicsMan.SetTextureClamp(value, 1);
}
#endif

INCLUDE_ASM("object/objnodes", objNodesSetDrawLayer__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::objNodesSetDrawLayer(int layer)
{
    gPS2GraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("object/objnodes", objNodesSetPixelTest__12cGraphicsManiif);
#ifdef SKIP_ASM
void cGraphicsMan::objNodesSetPixelTest(int value, int value2, float f)
{
    gPS2GraphicsMan.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("object/objnodes", objNodesSetDepthMask__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::objNodesSetDepthMask(int value)
{
    gPS2GraphicsMan.SetDepthMask(value, 1);
}
#endif

INCLUDE_ASM("object/objnodes", objNodesSetBlendMode__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::objNodesSetBlendMode(int value)
{
    gPS2GraphicsMan.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("object/objnodes", ApplyView__12cGraphicsMan);
#ifdef SKIP_ASM
void cGraphicsMan::ApplyView()
{
    gPS2GraphicsMan.ApplyView();
}
#endif

INCLUDE_ASM("object/objnodes", setPerspective__12cGraphicsManfff);
#ifdef SKIP_ASM
// A perspective view of the current rectangle.
void cGraphicsMan::setPerspective(float fov, float zNear, float zFar)
{
    tView& view = ViewportStack[mViewportStackIdx];
    view.IsOrthographic = 0;
    view.ZNear = zNear;
    view.ZFar = zFar;
    view.Fov = fov;
    gPS2GraphicsMan.SetViewportPerspective(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("object/objnodes", objNodesSetViewportWindow__12cGraphicsManffff);
#ifdef SKIP_ASM
void cGraphicsMan::objNodesSetViewportWindow(float x, float y, float w, float h)
{
    ViewportStack[mViewportStackIdx].X = x;
    ViewportStack[mViewportStackIdx].Y = y;
    ViewportStack[mViewportStackIdx].W = w;
    ViewportStack[mViewportStackIdx].H = h;
    gPS2GraphicsMan.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("object/objnodes", objNodesDrawFrame__12cGraphicsMan);
#ifdef SKIP_ASM
void cGraphicsMan::objNodesDrawFrame()
{
    gPS2GraphicsMan.DrawFrame();
}
#endif

INCLUDE_ASM("object/objnodes", SetViewportWindow__12cGraphicsManRC5tRect);
#ifdef SKIP_ASM
void cGraphicsMan::SetViewportWindow(const tRect& rect)
{
    SetViewportWindow(rect.X, rect.Y, rect.W, rect.H);
}
#endif

INCLUDE_ASM("object/objnodes", getMatrixStack__12cGraphicsMan);
#ifdef SKIP_ASM
tDrawMatrix* cGraphicsMan::getMatrixStack()
{
    return reinterpret_cast<tDrawMatrix*>(reinterpret_cast<char*>(this) + 0x40);
}
#endif

INCLUDE_ASM("object/objnodes", _$_17cLensFlareObjNode);
#ifdef SKIP_ASM
cLensFlareObjNode::~cLensFlareObjNode()
{
}
#endif

INCLUDE_ASM("object/objnodes", __17cLensFlareObjNodei);
#ifdef SKIP_ASM
cLensFlareObjNode::cLensFlareObjNode(int bucket) : cBxObjNode(bucket)
{
}
#endif

INCLUDE_ASM("object/objnodes", _$_14cModelsObjNode);
#ifdef SKIP_ASM
cModelsObjNode::~cModelsObjNode()
{
}
#endif

INCLUDE_ASM("object/objnodes", __14cModelsObjNodei);
#ifdef SKIP_ASM
cModelsObjNode::cModelsObjNode(int bucket) : cBxObjNode(bucket)
{
}
#endif

INCLUDE_ASM("object/objnodes", _$_15cTerrainObjNode);
#ifdef SKIP_ASM
cTerrainObjNode::~cTerrainObjNode()
{
}
#endif

INCLUDE_ASM("object/objnodes", __15cTerrainObjNodei);
#ifdef SKIP_ASM
cTerrainObjNode::cTerrainObjNode(int bucket) : cBxObjNode(bucket)
{
}
#endif

INCLUDE_ASM("object/objnodes", _$_9cMdrModel);
#ifdef SKIP_ASM
cMdrModel::~cMdrModel()
{
}
#endif

INCLUDE_ASM("object/objnodes", objNodesFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void objNodesFreeBlock(void* block)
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

INCLUDE_ASM("object/objnodes", objNodesFreeArray__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void objNodesFreeArray(void* block)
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

INCLUDE_ASM("object/objnodes", setOpaqueColour__FPffff);
#ifdef SKIP_ASM
// A colour with an alpha of 1.
void setOpaqueColour(float* colour, float r, float g, float b)
{
    ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
    colour[0] = 1.0f;
    colour[1] = r;
    colour[2] = g;
    colour[3] = b;
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// The buckets to draw.
int kObjNodeDrawBuckets[13] = { 0, 1, 2, 3, 5, 7, 8, 4, 9, 10, 11, 6, 12 };
#endif
