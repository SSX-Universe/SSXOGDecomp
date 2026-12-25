#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "ui/overlaycolours.h"
#include "ui/overlaytextcolours.h"
#include "main/game.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "realmem.h"
#include "render/unknown295e90.h"
#include "render/unknown337fe8.h"
#include "render/font.h"
#include "render/ps2bezierman.h"
#include "object/counternode.h"
#include "ui/overlayman.h"
#include "util/menu.h"
extern "C" unsigned int fptoui(float value);
extern cMenuSys gMenuSystem;
// The parts of an instance's model that the fence mesh reads (descriptive names; object/railmannode's tUVScrollModel).
struct tFenceShort2 {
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
    char Unknown00[0x10];
    float Scale[3];
    char Unknown1C[8];
    tFenceSourceMesh* Meshes[1];
};
struct tFenceSourceEntry {
    tFenceSourceModel* Model;
    int Unknown04;
};
extern "C" void func_00131838(cUnknown295E90* graphics);
extern "C" void func_00131958(cUnknown295E90* graphics, float fov, float zNear, float zFar);
extern c2DRender gShapeRenderer;

class cCourseData;
extern cCourseData gCourseData; // the course data
void listGroupsNear(cCourseData* course, const t4Vector* position, int count);
extern "C" void clipGroups(cCourseData* course, const t4Vector* position, float range);
void drawPatchesInView(cCourseData* course);
void drawCourseModels(cCourseData* course);
void func_001E84F8(cCourseData* course);
extern "C" int sprintf(char* out, const char* format, ...); // sprintf
extern "C" void FILE_exists(const char* name);
extern "C" void* FILE_loadpack(const char* name, int flags); // loads a file
void clearLightMats(tLightMats* mats); // render/lightman

extern int kObjNodeDrawBuckets[13]; // the buckets to draw
extern const char D_002B6D10[];
extern const char D_002B6D28[];
extern const char D_002B6D40[];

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

// A model with a node of its own (unnamed; vtable 0x002B6DB0). The sky, by the file it loads.
class cUnknown2B6DB0 : public cMdrModel, public cBxObjNode {
public:
    cUnknown2B6DB0(int bucket);
    virtual ~cUnknown2B6DB0();
    virtual void render();
};

// A fence's or flag's mesh (object/railmannode's tFenceMesh). Size 0x60.
struct tFenceMesh : public cMdrModel {
    void init(tInstanceRecord* inst, t4Vector* top, t4Vector* base); // fills it from the instance's mesh
    tFenceMesh();
    virtual ~tFenceMesh();
    void* getColumns();
    void render(const tInstanceRecord* inst, const t4Matrix* matrix);

    /* 0x30 */ int Used;
    /* 0x34 */ int Unknown34;
    /* 0x38 */ int Unknown38;
    /* 0x3C */ int Unknown3C;
    /* 0x40 */ t4Vector Unknown40;
};

// The object at 0x34 of the game that owns the meshes (unnamed).
class cUnknownGame34 {
public:
    cUnknownGame34(int count);
    ~cUnknownGame34();
    tFenceMesh* allocMesh();
    void freeMesh(tFenceMesh* mesh);

    /* 0x00 */ int Count;
    /* 0x04 */ tFenceMesh* Meshes;
};

// Three node classes that add nothing (their vtables are at 0x002B6D60, 0x002B6E00 and 0x002B6E50).
class cUnknown2B6D60 : public cBxObjNode {
public:
    cUnknown2B6D60(int bucket);
    virtual ~cUnknown2B6D60();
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
extern "C" void renderObjectBuckets(cGame* game)
{
    for (int i = 0; i < 13; i++) {
        gBucketMan.renderBucket(kObjNodeDrawBuckets[i]);
    }
}
#endif

INCLUDE_ASM("object/objnodes", renderGame__FP5cGame);
#ifdef SKIP_ASM
// Descriptive name: the states that are a race.
static inline bool isRacing(int state) { return state != 0 && state < 10; }

// 88.43%: checked against the assembly; the behaviour is the same; registers, the address of D_002852F8 and layout
// differ.
// Draws the frame: every view in turn, then the fade, the frame rate and the menu.
void renderGame(cGame* game)
{
    char* members = reinterpret_cast<char*>(game);
    if (*reinterpret_cast<float*>(members + 0x64) < 0.0f) {
        *reinterpret_cast<float*>(members + 0x64) = 30.0f;
    }
    int now = *reinterpret_cast<int*>(reinterpret_cast<char*>(&D_002852F8) + 0x6DC);
    int ticks = now - *reinterpret_cast<int*>(members + 0x60);
    *reinterpret_cast<int*>(members + 0x60) = now;
    if (ticks > 0) {
        *reinterpret_cast<float*>(members + 0x64) =
            *reinterpret_cast<float*>(members + 0x64) * (5.0f / 6.0f) + 60.0f / ticks * (1.0f / 6.0f);
    }

    if (*reinterpret_cast<int*>(members + 0x68) == 0) {
        *reinterpret_cast<float*>(members + 0x6C) = 1.0f;
    } else {
        float value = *reinterpret_cast<float*>(members + 0x6C) *
                      ((*reinterpret_cast<float*>(members + 0x64) - 30.0f) * (1.0f / 180.0f) + 1.0f);
        *reinterpret_cast<float*>(members + 0x6C) = value;
        if (value < 0.4f) {
            value = 0.4f;
        } else if (value > 4.0f) {
            value = 4.0f;
        }
        *reinterpret_cast<float*>(members + 0x6C) = value;
    }

    float range = 30000.0f;
    char* state = *reinterpret_cast<char**>(reinterpret_cast<char*>(D_002852F8.getGame()) + 0x38);
    if (state && isRacing(*reinterpret_cast<int*>(state + 0x18))) {
        float limit = *reinterpret_cast<float*>(*reinterpret_cast<char**>(members + 0x24) + 0x60);
        if (!(limit < range)) {
            range = limit;
        }
    } else if (*reinterpret_cast<int*>(*reinterpret_cast<char**>(reinterpret_cast<char*>(D_002852F8.getGame()) + 0x14) +
                                       0x24) == 1) {
        float limit = *reinterpret_cast<float*>(*reinterpret_cast<char**>(members + 0x24) + 0x60);
        range = limit < 30000.0f ? 30000.0f : limit;
    } else if (char* course = *reinterpret_cast<char**>(members + 0x24)) {
        range = game->NumViews < 2 ? *reinterpret_cast<float*>(course + 0x60)
                                     : *reinterpret_cast<float*>(course + 0x64);
    }

    D_00295E90.SetTextureClamp(0);
    float fade = 0.0f;
    D_002913B0.ClearFlareQueues();
    for (int i = 0; i < game->NumViews; i++) {
        game->CurrentView = i;
        D_00295E90.SetViewportWindow(*reinterpret_cast<const tRect*>(members + 0x90 + i * 0x80));
        char* view = members + 0x90 + game->CurrentView * 0x80;
        func_00131958(&D_00295E90, *reinterpret_cast<float*>(view + 0x70), *reinterpret_cast<float*>(view + 0x74),
                      range);
        *D_00295E90.CurrentView = *reinterpret_cast<tDrawMatrix*>(members + 0xC0 + game->CurrentView * 0x80);
        D_002913B0.setView(*D_00295E90.CurrentView);
        func_00131838(&D_00295E90);
        D_00295E90.SetBlendMode(0);
        int layer = D_00295E90.getDrawLayer();
        D_00295E90.SetDrawLayer(3);
        renderObjectBuckets(game);
        D_00295E90.SetDrawLayer(layer);
        layer = D_00295E90.getDrawLayer();
        D_00295E90.SetDrawLayer(2);
        (*reinterpret_cast<cPS2BezierMan**>(reinterpret_cast<char*>(&D_002852F8) + 0x6D8))->DrawPatches();
        D_00295E90.SetDrawLayer(layer);
        float amount = *reinterpret_cast<float*>(members + 0x108 + game->CurrentView * 0x80);
        if (fade < amount) {
            fade = amount;
        }
    }

    cOverlayMan* overlays =
        *reinterpret_cast<cOverlayMan**>(reinterpret_cast<char*>(D_002852F8.getGame()) + 0x30);
    if (overlays->isGamePaused()) {
        fptoui(128.0f);
        D_002913B0.RGBAScale[3] = 128;
    } else {
        float amount = fade < 0.0f ? 0.0f : (fade > 1.0f ? 1.0f : fade);
        amount = amount < 0.0f ? 0.0f : (amount > 1.0f ? 1.0f : amount);
        D_002913B0.RGBAScale[3] = fptoui((1.0f - amount) * 128.0f);
    }

    D_00295E90.SetViewportWindow(0.0f, 0.0f, D_002913B0.FrameWidth, D_002913B0.FrameHeight);
    D_00295E90.setOrtho(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);

    if (*reinterpret_cast<int*>(reinterpret_cast<char*>(&D_002852F8) + 0x784)) {
        int layer = D_00295E90.getDrawLayer();
        D_00295E90.SetDrawLayer(0x13);
        D_00295E90.SetDepthMask(1);
        D_00295E90.SetPixelTest(2, 2, 0.08f);
        tRGB yellow;
        *reinterpret_cast<float*>(reinterpret_cast<char*>(&gShapeRenderer) + 0x10) = 0.002f;
        yellow.R = 1.0f;
        yellow.G = 1.0f;
        yellow.B = 0.0f;
        gShapeRenderer.setColour(yellow);
        (*reinterpret_cast<cFont**>(members + 0x58))->textShadowed(10.0f, 100.0f, "FPS=%4.2f", *reinterpret_cast<float*>(members + 0x64));
        D_00295E90.SetPixelTest(1, 2, 0.08f);
        D_00295E90.SetDepthMask(0);
        D_00295E90.SetDrawLayer(layer);
    }

    if (gMenuSystem.isActive()) {
        gMenuSystem.render();
    }
    cBxObjNode* node = *reinterpret_cast<cBxObjNode**>(members + 0x2C);
    if (node) {
        node->render();
    }
    D_00295E90.ModuleDrawFrame();
}
#endif

INCLUDE_ASM("object/objnodes", render__15cTerrainObjNode);
#ifdef SKIP_ASM
// 68.02%: checked against the assembly; the behaviour is the same; retail forms the address of D_002852F8 once as a
// base, computes the view position between the game test and its branch, and branches on the 0x298 test the other
// way. Retail tests the game OR the course settings (game non-null skips the second test), as written here.
// Updates the course data for the current view.
void cTerrainObjNode::render()
{
    const t4Vector* position = &D_002852F8.getGame()->Views[D_002852F8.getGame()->CurrentView].View.Position;
    float range = 30000.0f;
    if (D_002852F8.getGame() || D_002852F8.getGame()->CourseConf) {
        if (D_002852F8.getGame()->NumViews < 2) {
            range = D_002852F8.getGame()->CourseConf->FarClip;
        } else {
            range = D_002852F8.getGame()->CourseConf->SplitFarClip;
        }
    }
    listGroupsNear(&gCourseData, position, 4);
    clipGroups(&gCourseData, position, range);
    drawPatchesInView(&gCourseData);
}
#endif

INCLUDE_ASM("object/objnodes", render__14cModelsObjNode);
#ifdef SKIP_ASM
void cModelsObjNode::render() { drawCourseModels(&gCourseData); }
#endif

INCLUDE_ASM("object/objnodes", render__14cUnknown2B6D60);
#ifdef SKIP_ASM
void cUnknown2B6D60::render() { func_001E84F8(&gCourseData); }
#endif

INCLUDE_ASM("object/objnodes", __14cUnknown2B6DB0i);
#ifdef SKIP_ASM
// 94.97%: checked against the assembly; the behaviour is the same; retail keeps the format string's address in a
// saved register before the model name lookup.
cUnknown2B6DB0::cUnknown2B6DB0(int bucket) : cBxObjNode(bucket)
{
    char path[0x100];
    sprintf(path, D_002B6D10, getModelEntryName(&D_002852F8.ModelNames, D_002852F8.getGame()->CourseIndex));
    load(path, 1, 0);
}
#endif

INCLUDE_ASM("object/objnodes", _$_14cUnknown2B6DB0);
#ifdef SKIP_ASM
cUnknown2B6DB0::~cUnknown2B6DB0()
{
    unload();
}
#endif

INCLUDE_ASM("object/objnodes", render__14cUnknown2B6DB0);
#ifdef SKIP_ASM

// Draws the model around the current view.
void cUnknown2B6DB0::render()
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
    cGame* game = D_002852F8.getGame();
    const float* position = reinterpret_cast<const float*>(&game->Views[game->CurrentView].View.Position);
    reinterpret_cast<float*>(&matrix.Rows[3])[0] = position[0];
    reinterpret_cast<float*>(&matrix.Rows[3])[1] = position[1];
    reinterpret_cast<float*>(&matrix.Rows[3])[2] = position[2];
    reinterpret_cast<float*>(&matrix.Rows[3])[3] = position[3];
    tLightMats lights;
    clearLightMats(&lights);
    int layer = D_00295E90.getDrawLayer();
    D_00295E90.SetDrawLayer(0);
    D_00295E90.SetTextureClamp(1);
    D_00295E90.SetDepthMask(1);
    D_00295E90.SetPixelTest(2, 0, 0.08f);
    drawModel(reinterpret_cast<const tInstanceRecord*>(&matrix), reinterpret_cast<const t4Matrix*>(&lights));
    D_00295E90.SetPixelTest(0, 2, 0.08f);
    D_00295E90.SetDepthMask(0);
    D_00295E90.SetTextureClamp(0);
    D_00295E90.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("object/objnodes", __14cUnknownGame34i);
#ifdef SKIP_ASM
// 94.42%: checked against the assembly; the behaviour is the same; the prologue saves registers in another order
// (retail forms the file name's address in v0 first).
cUnknownGame34::cUnknownGame34(int count)
{
    Count = count;
    FILE_exists(D_002B6D28);
    void* data = FILE_loadpack(D_002B6D28, 0x10);
    int size = MEM_size(data); // the file's size
    Meshes = new (D_002B6D40, 0) tFenceMesh[count];
    for (int i = 0; i < count; i++) {
        Meshes[i].load(data, size);
    }
    REAL__MEM_free(data);
}
#endif

INCLUDE_ASM("object/objnodes", _$_14cUnknownGame34);
#ifdef SKIP_ASM
cUnknownGame34::~cUnknownGame34()
{
    delete[] Meshes;
}
#endif

INCLUDE_ASM("object/objnodes", allocMesh__14cUnknownGame34);
#ifdef SKIP_ASM
// 75.18%: checked against the assembly; the behaviour is the same; retail keeps the count in a second register and
// steps the pointer and the offset separately.
tFenceMesh* cUnknownGame34::allocMesh()
{
    tFenceMesh* mesh = Meshes;
    for (int i = 0; i < Count; i++, mesh++) {
        if (!mesh->Used) {
            mesh->Used = 1;
            return &Meshes[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("object/objnodes", freeMesh__14cUnknownGame34P10tFenceMesh);
#ifdef SKIP_ASM
// 66.88%: checked against the assembly; the behaviour is the same; the loop differs as in allocMesh.
void cUnknownGame34::freeMesh(tFenceMesh* mesh)
{
    tFenceMesh* m = Meshes;
    for (int i = 0; i < Count; i++, m++) {
        if (mesh == m) {
            m->Used = 0;
            return;
        }
    }
}
#endif

INCLUDE_ASM("object/objnodes", __10tFenceMesh);
#ifdef SKIP_ASM
tFenceMesh::tFenceMesh()
{
    Used = 0;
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
// 62.68%: checked against the assembly; the behaviour is the same; registers, the stack layout and the loops'
// induction variables differ.
// Takes the instance's mesh (a patch with four corners) apart: sixteen points along each of its two edges, and the
// texture coordinates and normals of seventeen columns in the fence's own packet data.
void tFenceMesh::init(tInstanceRecord* inst, t4Vector* top, t4Vector* base)
{
    char* file = cMdrModel::File;
    // the course's table of models is at 0x299CE0
    tFenceSourceModel* model = (*reinterpret_cast<tFenceSourceEntry**>(reinterpret_cast<char*>(&gCourseData) + 0x18))
        [*reinterpret_cast<const int*>(reinterpret_cast<const char*>(inst) + 0xCC)].Model;
    tFenceSourceMesh* mesh = model->Meshes[0];
    *reinterpret_cast<float*>(file + 0x10) = model->Scale[0];
    Unknown34 = mesh->Material;
    Unknown38 = mesh->Unknown28;
    *reinterpret_cast<float*>(file + 0x14) = model->Scale[1];
    *reinterpret_cast<float*>(file + 0x18) = model->Scale[2];
    const char* source = mesh->Data;
    const short* uv = reinterpret_cast<const short*>(source + 0xA0);

    float uvA[16][2];
    float uvB[16][2];
    uvA[0][0] = uv[0];
    uvA[0][1] = uv[1];
    uvB[0][0] = uv[2];
    uvB[0][1] = uv[3];
    uvA[15][0] = uv[4];
    uvA[15][1] = uv[5];
    uvB[15][0] = uv[6];
    uvB[15][1] = uv[7];
    float stepA[2] = { (uvA[15][0] - uvA[0][0]) * (1.0f / 15.0f), (uvA[15][1] - uvA[0][1]) * (1.0f / 15.0f) };
    float stepB[2] = { (uvB[15][0] - uvB[0][0]) * (1.0f / 15.0f), (uvB[15][1] - uvB[0][1]) * (1.0f / 15.0f) };

    const short* normals = reinterpret_cast<const short*>(source + 0xE0);
    t4Vector first(normals[0], normals[1], normals[2], 1.0f);
    t4Vector second(normals[9], normals[10], normals[11], 1.0f);
    Unknown40 = !(first + second); // of length 1 over all four parts, w (2) included

    const short* corners =
        reinterpret_cast<const short*>(mesh->Data + 0x110);
    top[0] = t4Vector(corners[3], corners[4], corners[5], 1.0f);
    base[0] = t4Vector(corners[0], corners[1], corners[2], 1.0f);
    top[15] = t4Vector(corners[9], corners[10], corners[11], 1.0f);
    base[15] = t4Vector(corners[6], corners[7], corners[8], 1.0f);
    t4Vector topStep = (top[15] - top[0]) * (1.0f / 15.0f);
    t4Vector baseStep = (base[15] - base[0]) * (1.0f / 15.0f);
    for (int i = 0; i < 14; i++) {
        top[i + 1] = top[i] + topStep;
        base[i + 1] = base[i] + baseStep;
        uvB[i + 1][0] = uvB[i][0] + stepB[0];
        uvB[i + 1][1] = uvB[i][1] + stepB[1];
        uvA[i + 1][0] = uvA[i][0] + stepA[0];
        uvA[i + 1][1] = uvA[i][1] + stepA[1];
    }

    // The packet data of the fence's own copy: two strips, of 12 columns and of 5 that share one.
    char* data = *reinterpret_cast<char**>(*reinterpret_cast<char**>(file + 0x24) + 0x30);
    short* outUV = reinterpret_cast<short*>(data + 0xA0);
    char* outNormal = data + 0x160;
    const char* normalA = source + 0xE0;
    const char* normalB = source + 0xE6;
    int column;
    for (column = 0; column < 12; column++) {
        tFenceShort2 pair;
        pair.X = static_cast<short>(uvA[column][0]);
        pair.Y = static_cast<short>(uvA[column][1]);
        *reinterpret_cast<tFenceShort2*>(outUV) = pair;
        pair.X = static_cast<short>(uvB[column][0]);
        pair.Y = static_cast<short>(uvB[column][1]);
        *reinterpret_cast<tFenceShort2*>(outUV + 2) = pair;
        outUV += 4;
        *reinterpret_cast<tFenceShort3*>(outNormal) = *reinterpret_cast<const tFenceShort3*>(normalA);
        *reinterpret_cast<tFenceShort3*>(outNormal + 6) = *reinterpret_cast<const tFenceShort3*>(normalB);
        outNormal += 12;
    }
    for (column = 11; column < 16; column++) {
        tFenceShort2 pair;
        pair.X = static_cast<short>(uvA[column][0]);
        pair.Y = static_cast<short>(uvA[column][1]);
        *reinterpret_cast<tFenceShort2*>(outUV) = pair;
        pair.X = static_cast<short>(uvB[column][0]);
        pair.Y = static_cast<short>(uvB[column][1]);
        *reinterpret_cast<tFenceShort2*>(outUV + 2) = pair;
        outUV += 4;
        *reinterpret_cast<tFenceShort3*>(outNormal) = *reinterpret_cast<const tFenceShort3*>(normalA);
        *reinterpret_cast<tFenceShort3*>(outNormal + 6) = *reinterpret_cast<const tFenceShort3*>(normalB);
        outNormal += 12;
    }
}
#endif

INCLUDE_ASM("object/objnodes", getColumns__10tFenceMesh);
#ifdef SKIP_ASM
// The columns the node fills in, in the first mesh of the file.
void* tFenceMesh::getColumns()
{
    char* mesh = *reinterpret_cast<char**>(File + 0x24);
    ASSERT(*reinterpret_cast<int*>(mesh + 0x2C) == 0x370);
    return *reinterpret_cast<char**>(mesh + 0x30) + 0x240;
}
#endif

INCLUDE_ASM("object/objnodes", render__10tFenceMeshPC15tInstanceRecordPC8t4Matrix);
#ifdef SKIP_ASM
void tFenceMesh::render(const tInstanceRecord* inst, const t4Matrix* matrix)
{
    char* mesh = *reinterpret_cast<char**>(File + 0x24);
    void* materials = Materials;
    *reinterpret_cast<int*>(mesh + 0x24) = Unknown34;
    Materials = *reinterpret_cast<void**>(reinterpret_cast<char*>(&gCourseData) + 0x20);
    *reinterpret_cast<int*>(mesh + 0x28) = Unknown38;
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

INCLUDE_ASM("object/objnodes", objNodesSetTextureClamp__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::objNodesSetTextureClamp(int value)
{
    D_002913B0.SetTextureClamp(value, 1);
}
#endif

INCLUDE_ASM("object/objnodes", objNodesSetDrawLayer__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::objNodesSetDrawLayer(int layer)
{
    D_002913B0.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("object/objnodes", objNodesSetPixelTest__14cUnknown295E90iif);
#ifdef SKIP_ASM
void cUnknown295E90::objNodesSetPixelTest(int value, int value2, float f)
{
    D_002913B0.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("object/objnodes", objNodesSetDepthMask__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::objNodesSetDepthMask(int value)
{
    D_002913B0.SetDepthMask(value, 1);
}
#endif

INCLUDE_ASM("object/objnodes", objNodesSetBlendMode__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::objNodesSetBlendMode(int value)
{
    D_002913B0.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("object/objnodes", ApplyView__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::ApplyView()
{
    D_002913B0.ApplyView();
}
#endif

INCLUDE_ASM("object/objnodes", setPerspective__14cUnknown295E90fff);
#ifdef SKIP_ASM
// A perspective view of the current rectangle.
void cUnknown295E90::setPerspective(float fov, float zNear, float zFar)
{
    tView& view = ViewportStack[mViewportStackIdx];
    view.IsOrthographic = 0;
    view.ZNear = zNear;
    view.ZFar = zFar;
    view.Fov = fov;
    D_002913B0.SetViewportPerspective(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("object/objnodes", objNodesSetViewportWindow__14cUnknown295E90ffff);
#ifdef SKIP_ASM
void cUnknown295E90::objNodesSetViewportWindow(float x, float y, float w, float h)
{
    ViewportStack[mViewportStackIdx].X = x;
    ViewportStack[mViewportStackIdx].Y = y;
    ViewportStack[mViewportStackIdx].W = w;
    ViewportStack[mViewportStackIdx].H = h;
    D_002913B0.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("object/objnodes", objNodesDrawFrame__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::objNodesDrawFrame()
{
    D_002913B0.DrawFrame();
}
#endif

INCLUDE_ASM("object/objnodes", SetViewportWindow__14cUnknown295E90RC5tRect);
#ifdef SKIP_ASM
void cUnknown295E90::SetViewportWindow(const tRect& rect)
{
    SetViewportWindow(rect.X, rect.Y, rect.W, rect.H);
}
#endif

INCLUDE_ASM("object/objnodes", getMatrixStack__14cUnknown295E90);
#ifdef SKIP_ASM
tDrawMatrix* cUnknown295E90::getMatrixStack()
{
    return reinterpret_cast<tDrawMatrix*>(reinterpret_cast<char*>(this) + 0x40);
}
#endif

INCLUDE_ASM("object/objnodes", _$_14cUnknown2B6D60);
#ifdef SKIP_ASM
cUnknown2B6D60::~cUnknown2B6D60()
{
}
#endif

INCLUDE_ASM("object/objnodes", __14cUnknown2B6D60i);
#ifdef SKIP_ASM
cUnknown2B6D60::cUnknown2B6D60(int bucket) : cBxObjNode(bucket)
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
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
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
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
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
