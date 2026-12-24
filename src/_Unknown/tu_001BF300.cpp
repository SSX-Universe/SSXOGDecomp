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

class cObjUnknown346488;
extern cObjUnknown346488 D_00299CC8; // the course data
void func_00222E98(cObjUnknown346488* course, const t4Vector* position, int count);
extern "C" void func_00223058(cObjUnknown346488* course, const t4Vector* position, float range);
extern "C" void func_001D5D98(cObjUnknown346488* course);
extern "C" void func_001E8018(cObjUnknown346488* course);
extern "C" void func_001E84F8(cObjUnknown346488* course);
extern "C" int func_0025B630(char* out, const char* format, ...); // sprintf
extern "C" void func_002368E8(const char* name);
extern "C" void* func_00237128(const char* name, int flags); // loads a file
void func_001BD9C0(tLightMats* mats); // render/lightman

extern int D_00296270[13]; // the buckets to draw
extern const char D_002B6D10[];
extern const char D_002B6D28[];
extern const char D_002B6D40[];

// The model class of _Unknown/tu_0021A378 (name from its allocation string).
class cMdrModel {
public:
    cMdrModel();
    ~cMdrModel();
    void func_0021A398(const char* name, int hasTextures, const char* textureName);
    void func_0021A560(const void* data, int size);
    void func_0021A718();
    void func_0021A7E8(const tInstanceRecord* inst, const t4Matrix* matrix);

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
    void func_001BFB38();
};

// A fence's or flag's mesh (object/railmannode's tFenceMesh). Size 0x60.
struct tFenceMesh : public cMdrModel {
    tFenceMesh();
    virtual ~tFenceMesh();
    void* func_001C06D0();
    void func_001C06F0(const tInstanceRecord* inst, const t4Matrix* matrix);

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
    tFenceMesh* func_001BFE80();
    void func_001BFED8(tFenceMesh* mesh);

    /* 0x00 */ int Count;
    /* 0x04 */ tFenceMesh* Meshes;
};

// Three node classes that add nothing (their vtables are at 0x002B6D60, 0x002B6E00 and 0x002B6E50).
class cUnknown2B6D60 : public cBxObjNode {
public:
    cUnknown2B6D60(int bucket);
    virtual ~cUnknown2B6D60();
};
class cUnknown2B6E00 : public cBxObjNode {
public:
    cUnknown2B6E00(int bucket);
    virtual ~cUnknown2B6E00();
};
class cUnknown2B6E50 : public cBxObjNode {
public:
    cUnknown2B6E50(int bucket);
    virtual ~cUnknown2B6E50();
};
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001BF300);
#ifdef SKIP_ASM
extern "C" void func_001BF300()
{
    for (int i = 0; i < 13; i++) {
        gBucketMan.func_00186990(D_00296270[i]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001BF350);

INCLUDE_ASM("_Unknown/tu_001BF300", func_001BF988);
#ifdef SKIP_ASM
// 68% (the size matches): retail forms the address of D_002852F8 once as a base, computes the view position
// between the game test and its branch, and branches on the 0x298 test the other way. Retail tests the game OR the
// course settings (game non-null skips the second test), as written here.
// Updates the course data for the current view.
extern "C" void func_001BF988()
{
    const t4Vector* position = &D_002852F8.getGame()->Views[D_002852F8.getGame()->CurrentView].View.Position;
    float range = 30000.0f;
    if (D_002852F8.getGame() || D_002852F8.getGame()->Unknown2C) {
        if (D_002852F8.getGame()->Unknown298 < 2) {
            range = D_002852F8.getGame()->Unknown2C->Unknown60;
        } else {
            range = D_002852F8.getGame()->Unknown2C->Unknown64;
        }
    }
    func_00222E98(&D_00299CC8, position, 4);
    func_00223058(&D_00299CC8, position, range);
    func_001D5D98(&D_00299CC8);
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001BFA38);
#ifdef SKIP_ASM
extern "C" void func_001BFA38() { func_001E8018(&D_00299CC8); }
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001BFA48);
#ifdef SKIP_ASM
extern "C" void func_001BFA48() { func_001E84F8(&D_00299CC8); }
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", __14cUnknown2B6DB0i);
#ifdef SKIP_ASM
// 95%: retail keeps the format string's address in a saved register before the model name lookup.
cUnknown2B6DB0::cUnknown2B6DB0(int bucket) : cBxObjNode(bucket)
{
    char path[0x100];
    func_0025B630(path, D_002B6D10, func_0018ADA0(&D_002852F8.Unknown64, D_002852F8.getGame()->Unknown10));
    func_0021A398(path, 1, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", _$_14cUnknown2B6DB0);
#ifdef SKIP_ASM
cUnknown2B6DB0::~cUnknown2B6DB0()
{
    func_0021A718();
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001BFB38__14cUnknown2B6DB0);
#ifdef SKIP_ASM
// 97.6%: the size matches; retail forms the position's address as the view (game + 0x90) plus 0x20.
// Draws the model around the current view.
void cUnknown2B6DB0::func_001BFB38()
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
    float* row = reinterpret_cast<float*>(&matrix.Rows[3]);
    row[0] = position[0];
    row[1] = position[1];
    row[2] = position[2];
    row[3] = position[3];
    tLightMats lights;
    func_001BD9C0(&lights);
    int layer = D_00295E90.getDrawLayer();
    D_00295E90.func_0011ED18(0);
    D_00295E90.func_0011ECF8(1);
    D_00295E90.func_0011ED38(1);
    D_00295E90.func_0011ED28(2, 0, 0.08f);
    func_0021A7E8(reinterpret_cast<const tInstanceRecord*>(&matrix), reinterpret_cast<const t4Matrix*>(&lights));
    D_00295E90.func_0011ED28(0, 2, 0.08f);
    D_00295E90.func_0011ED38(0);
    D_00295E90.func_0011ECF8(0);
    D_00295E90.func_0011ED18(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", __14cUnknownGame34i);
#ifdef SKIP_ASM
// 94%: the prologue saves registers in another order (retail forms the file name's address in v0 first).
cUnknownGame34::cUnknownGame34(int count)
{
    Count = count;
    func_002368E8(D_002B6D28);
    void* data = func_00237128(D_002B6D28, 0x10);
    int size = func_0023B460(data); // the file's size
    Meshes = new (D_002B6D40, 0) tFenceMesh[count];
    for (int i = 0; i < count; i++) {
        Meshes[i].func_0021A560(data, size);
    }
    REAL__MEM_free(data);
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", _$_14cUnknownGame34);
#ifdef SKIP_ASM
cUnknownGame34::~cUnknownGame34()
{
    delete[] Meshes;
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001BFE80__14cUnknownGame34);
#ifdef SKIP_ASM
// 75%: retail keeps the count in a second register and steps the pointer and the offset separately.
tFenceMesh* cUnknownGame34::func_001BFE80()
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

INCLUDE_ASM("_Unknown/tu_001BF300", func_001BFED8__14cUnknownGame34P10tFenceMesh);
#ifdef SKIP_ASM
// 67%: as func_001BFE80.
void cUnknownGame34::func_001BFED8(tFenceMesh* mesh)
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

INCLUDE_ASM("_Unknown/tu_001BF300", __10tFenceMesh);
#ifdef SKIP_ASM
tFenceMesh::tFenceMesh()
{
    Used = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", _$_10tFenceMesh);
#ifdef SKIP_ASM
tFenceMesh::~tFenceMesh()
{
    func_0021A718();
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001BFF98__10tFenceMeshP15tInstanceRecordP8t4VectorT2);

INCLUDE_ASM("_Unknown/tu_001BF300", func_001C06D0__10tFenceMesh);
#ifdef SKIP_ASM
// The columns the node fills in, in the first mesh of the file.
void* tFenceMesh::func_001C06D0()
{
    char* mesh = *reinterpret_cast<char**>(File + 0x24);
    ASSERT(*reinterpret_cast<int*>(mesh + 0x2C) == 0x370);
    return *reinterpret_cast<char**>(mesh + 0x30) + 0x240;
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001C06F0__10tFenceMeshPC15tInstanceRecordPC8t4Matrix);
#ifdef SKIP_ASM
void tFenceMesh::func_001C06F0(const tInstanceRecord* inst, const t4Matrix* matrix)
{
    char* mesh = *reinterpret_cast<char**>(File + 0x24);
    void* materials = Materials;
    *reinterpret_cast<int*>(mesh + 0x24) = Unknown34;
    Materials = *reinterpret_cast<void**>(reinterpret_cast<char*>(&D_00299CC8) + 0x20);
    *reinterpret_cast<int*>(mesh + 0x28) = Unknown38;
    func_0021A7E8(inst, matrix);
    Materials = materials;
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", _GLOBAL_$I$func_001BF300);

INCLUDE_ASM("_Unknown/tu_001BF300", func_001C0830__FP14cUnknown337FE8RC8t3Vector);
#ifdef SKIP_ASM
void func_001C0830(cUnknown337FE8* renderer, const t3Vector& colour)
{
    renderer->func_00168A48(colour.Vector.X, colour.Vector.Y, colour.Vector.Z);
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001C0840__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_001C0840(int value)
{
    D_002913B0.func_001C5198(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001C0850__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_001C0850(int layer)
{
    D_002913B0.func_001C52E8(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001C0860__14cUnknown295E90iif);
#ifdef SKIP_ASM
void cUnknown295E90::func_001C0860(int value, int value2, float f)
{
    D_002913B0.func_001C5238(value, value2, f, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001C0870__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_001C0870(int value)
{
    D_002913B0.func_001C51E8(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001C0880__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_001C0880(int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001C0890__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::func_001C0890()
{
    D_002913B0.func_001C5918();
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001C08A0__14cUnknown295E90fff);
#ifdef SKIP_ASM
// A perspective view of the current rectangle.
void cUnknown295E90::func_001C08A0(float fov, float zNear, float zFar)
{
    tView& view = Views[View];
    view.Unknown00 = 0;
    view.Unknown14 = zNear;
    view.Unknown18 = zFar;
    view.Unknown1C = fov;
    D_002913B0.func_001C5358(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001C08F8__14cUnknown295E90ffff);
#ifdef SKIP_ASM
void cUnknown295E90::func_001C08F8(float x, float y, float w, float h)
{
    Views[View].X = x;
    Views[View].Y = y;
    Views[View].W = w;
    Views[View].H = h;
    D_002913B0.func_001C5860(x, y, w, h);
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001C0948__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::func_001C0948()
{
    D_002913B0.func_001C4CA0();
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001C0958__14cUnknown295E90RC5tRect);
#ifdef SKIP_ASM
void cUnknown295E90::func_001C0958(const tRect& rect)
{
    func_001319B0(rect.X, rect.Y, rect.W, rect.H);
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001C0980__14cUnknown295E90);
#ifdef SKIP_ASM
tDrawMatrix* cUnknown295E90::func_001C0980()
{
    return reinterpret_cast<tDrawMatrix*>(reinterpret_cast<char*>(this) + 0x40);
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", _$_14cUnknown2B6D60);
#ifdef SKIP_ASM
cUnknown2B6D60::~cUnknown2B6D60()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", __14cUnknown2B6D60i);
#ifdef SKIP_ASM
cUnknown2B6D60::cUnknown2B6D60(int bucket) : cBxObjNode(bucket)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", _$_14cUnknown2B6E00);
#ifdef SKIP_ASM
cUnknown2B6E00::~cUnknown2B6E00()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", __14cUnknown2B6E00i);
#ifdef SKIP_ASM
cUnknown2B6E00::cUnknown2B6E00(int bucket) : cBxObjNode(bucket)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", _$_14cUnknown2B6E50);
#ifdef SKIP_ASM
cUnknown2B6E50::~cUnknown2B6E50()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", __14cUnknown2B6E50i);
#ifdef SKIP_ASM
cUnknown2B6E50::cUnknown2B6E50(int bucket) : cBxObjNode(bucket)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", _$_9cMdrModel);
#ifdef SKIP_ASM
cMdrModel::~cMdrModel()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001BF300", func_001C0A98__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void func_001C0A98(void* block)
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

INCLUDE_ASM("_Unknown/tu_001BF300", func_001C0B00__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void func_001C0B00(void* block)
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

INCLUDE_ASM("_Unknown/tu_001BF300", func_001C0B68__FPffff);
#ifdef SKIP_ASM
// A colour with an alpha of 1.
void func_001C0B68(float* colour, float r, float g, float b)
{
    ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
    colour[0] = 1.0f;
    colour[1] = r;
    colour[2] = g;
    colour[3] = b;
}
#endif
