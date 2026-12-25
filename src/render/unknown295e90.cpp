#include "common.h"
#ifdef SKIP_ASM
#include "math/matrix.h"
#include "math/vector.h"
#include "realmem.h"
#include "render/bxps2tex.h"
#include "render/unknown295e90.h"
#include "object/railmannode.h" // the world models
#include "shape.h"

extern const char D_002C52A8[];
extern "C" int getm(const void* data, int bytes); // reads a big-endian number
extern "C" void MEM_bcopy(const void* src, void* dest, int size);
int unpackRefPack(const unsigned char* source, char* dest, int unpack); // bx/appman: decompresses RefPack data

#endif

INCLUDE_ASM("render/unknown295e90", DrawSphere__14cUnknown295E90RC8t4VectorfRC5tARGBi);
#ifdef SKIP_ASM
// 99.1%: checked against the assembly; the behaviour is the same; the static table's guard is stored one instruction
// earlier.
// Draws a circle of the radius around the point, facing the view (the outline of a sphere).
void cUnknown295E90::DrawSphere(const t4Vector& center, float radius, const tARGB& colour, int detail)
{
    t4Matrix m = CurrentView->matrix();
    t4Vector viewCenter = m * center;
    if (viewCenter.z() > 3000.0f) {
        return;
    }
    int step;
    if (detail > 0) {
        ASSERT(detail == 4 || detail == 2 || detail == 1);
        step = detail;
    } else if (viewCenter.z() > 2000.0f) {
        step = 4;
    } else if (viewCenter.z() > 750.0f) {
        step = 2;
    } else {
        step = 1;
    }

    static t4Vector circle[16] = {
        t4Vector(0.0f, 1.0f, 0.0f, 0.0f),    t4Vector(0.38f, 0.92f, 0.0f, 0.0f),
        t4Vector(0.71f, 0.71f, 0.0f, 0.0f),  t4Vector(0.92f, 0.38f, 0.0f, 0.0f),
        t4Vector(1.0f, 0.0f, 0.0f, 0.0f),    t4Vector(0.92f, -0.38f, 0.0f, 0.0f),
        t4Vector(0.71f, -0.71f, 0.0f, 0.0f), t4Vector(0.38f, -0.92f, 0.0f, 0.0f),
        t4Vector(0.0f, -1.0f, 0.0f, 0.0f),   t4Vector(-0.38f, -0.92f, 0.0f, 0.0f),
        t4Vector(-0.71f, -0.71f, 0.0f, 0.0f), t4Vector(-0.92f, -0.38f, 0.0f, 0.0f),
        t4Vector(-1.0f, 0.0f, 0.0f, 0.0f),   t4Vector(-0.92f, 0.38f, 0.0f, 0.0f),
        t4Vector(-0.71f, 0.71f, 0.0f, 0.0f), t4Vector(-0.38f, 0.92f, 0.0f, 0.0f),
    };

    D_00295E90.BoarderRenderSetTexture(-1, 1);
    D_00295E90.SetBlendMode(0);
    ASSERT(D_00295E90.mViewStackIdx < 12);
    D_00295E90.CurrentView[1] = D_00295E90.CurrentView[0];
    D_00295E90.mViewStackIdx++;
    D_00295E90.CurrentView++;
    D_00295E90.CurrentView->identity();
    D_002913B0.setView(*D_00295E90.CurrentView);

    tBxVertex vertices[17];
    int count = 0;
    int k = 0;
    do {
        vertices[count].R = static_cast<int>(colour.R * 128.0f);
        vertices[count].G = static_cast<int>(colour.G * 128.0f);
        vertices[count].B = static_cast<int>(colour.B * 128.0f);
        vertices[count].A = static_cast<int>(colour.A * 128.0f);
vertices[count].Position = viewCenter + circle[k] * radius;
        k += step;
        count++;
    } while (k < 16);

    vertices[count].R = static_cast<int>(colour.R * 128.0f);
    vertices[count].G = static_cast<int>(colour.G * 128.0f);
    vertices[count].B = static_cast<int>(colour.B * 128.0f);
    vertices[count].A = static_cast<int>(colour.A * 128.0f);
vertices[count].Position = viewCenter + circle[0] * radius;
    count++;

    D_00295E90.RenderLineStrip(count, vertices, 0);
    D_00295E90.SetBlendMode(0);

    ASSERT(D_00295E90.mViewStackIdx > 0);
    D_00295E90.mViewStackIdx--;
    D_00295E90.CurrentView--;
    D_002913B0.setView(*D_00295E90.CurrentView);
}
#endif

INCLUDE_ASM("render/unknown295e90", ClipBoxToView__14cUnknown295E90RC8t4VectorT1);
#ifdef SKIP_ASM
// 94.40%: checked against the assembly; the behaviour is the same; retail keeps the two matrices' addresses in other
// saved registers.
// Which way the box is out of the view: 1 when every corner is outside the same side, 2 when some corner is
// outside, 0 when the box is inside.
int cUnknown295E90::ClipBoxToView(const t4Vector& min, const t4Vector& max)
{
    int all = -1;
    int any = 0;
    for (int i = 0; i < 8; i++) {
        t4Vector corner(i & 1 ? min.x() : max.x(), i & 2 ? min.y() : max.y(), i & 4 ? min.z() : max.z(), 1.0f);
        D_002913B0.computeNetMatrix();
        t4Vector projected = D_002913B0.ScreenNetMatrix.matrix() * corner;
        float inverseW = 1.0f / projected.w();
        projected.x() *= inverseW;
        projected.y() *= inverseW;
        projected.w() = inverseW;
        int outside = 0;
        if (projected.x() < D_002913B0.ScreenBounds[0]) {
            outside = 2;
        }
        if (D_002913B0.ScreenBounds[4] < projected.x()) {
            outside |= 1;
        }
        if (projected.y() < D_002913B0.ScreenBounds[1]) {
            outside |= 8;
        }
        if (D_002913B0.ScreenBounds[5] < projected.y()) {
            outside |= 4;
        }
        if (projected.w() < 0.0f) {
            outside ^= 0x2F;
        } else {
            if (D_002913B0.ScreenBounds[2] < projected.z()) {
                outside |= 0x20;
            }
            if (projected.z() < D_002913B0.ScreenBounds[6]) {
                outside |= 0x10;
            }
        }
        all &= outside;
        any |= outside;
    }
    if (all) {
        return 1;
    }
    return any ? 2 : 0;
}
#endif

INCLUDE_ASM("render/unknown295e90", SetNewTextureData__14cUnknown295E90P5SHAPEi);
#ifdef SKIP_ASM
// 69.85%: checked against the assembly; the behaviour is the same; the arguments and the address of D_002913B0 land
// in other saved registers, and retail computes the decompressed data's address before MEM_bcopy.
void cUnknown295E90::SetNewTextureData(SHAPE* shape, int textureId)
{
    ASSERT(shape != 0);
    ASSERT(D_002913B0.GetTextureWidth(textureId) == shape->width);
    ASSERT(D_002913B0.GetTextureHeight(textureId) == shape->height);
    const SHAPE* clut = nextShape(shape);
    const char* palette = 0;
    if (clut) {
        palette = reinterpret_cast<const char*>(clut + 1);
    }
    if (reinterpret_cast<unsigned char*>(shape + 1)[0] == 0x10 && reinterpret_cast<unsigned char*>(shape + 1)[1] == 0xFB) {
        int size = getm(reinterpret_cast<unsigned char*>(shape + 1) + 2, 3) + 0x10;
        char* buffer = static_cast<char*>(gameAlloc(size, D_002C52A8, 0x10, 0));
        MEM_bcopy(shape, buffer, 0x10);
        unpackRefPack(reinterpret_cast<unsigned char*>(shape + 1), buffer + 0x10, 1);
        buffer[0] &= 0x7F;
        D_002913B0.mTexMan->SetNewTextureData(buffer + 0x10, palette, textureId);
        REAL__MEM_free(buffer);
    } else {
        D_002913B0.mTexMan->SetNewTextureData(reinterpret_cast<const char*>(shape + 1), palette, textureId);
    }
}
#endif

INCLUDE_ASM("render/unknown295e90", AddTexture__14cUnknown295E90P5SHAPEPCci);
#ifdef SKIP_ASM
int cUnknown295E90::AddTexture(SHAPE* shape, const char* name, int type)
{
    int bits = 1;
    switch (shape->type) {
    case 2: {
        const SHAPE* clut = nextShape(shape);
        ASSERT(clut->type == 0x21);
        return AddTexture(reinterpret_cast<char*>(shape + 1), shape->width, shape->height, shape->mipmaps, 4, name,
                             const_cast<SHAPE*>(clut + 1), 1, type);
    }
    case 3:
        break;
    case 5:
        bits = 3;
        break;
    default:
        break;
    }
    return AddTexture(reinterpret_cast<char*>(shape + 1), shape->width, shape->height, shape->mipmaps, bits, name, 0, 0, type);
}
#endif

INCLUDE_ASM("render/unknown295e90", AddTexture__14cUnknown295E90P5SHAPET1PCci);
#ifdef SKIP_ASM
// The two compiled-out assertions in the cases keep the flags as branches (without them: conditional moves).
int cUnknown295E90::AddTexture(SHAPE* shape, SHAPE* clut, const char* name, int type)
{
    int bits = 1;
    int one = 0;
    switch (shape->type) {
    case 2:
        bits = 4;
        ASSERT(shape);
        break;
    }
    switch (clut->type) {
    case 0x21:
        one = 1;
        ASSERT(clut);
        break;
    }
    ASSERT(this);
    return AddTexture(reinterpret_cast<char*>(shape + 1), shape->width, shape->height, shape->mipmaps, bits, name, const_cast<SHAPE*>(clut + 1),
                         one, type);
}
#endif

INCLUDE_ASM("render/unknown295e90", AddTexture__14cUnknown295E90PviiiiPCcT1ii);
#ifdef SKIP_ASM
int cUnknown295E90::AddTexture(void* pixels, int width, int height, int mipmaps, int bits, const char* name,
                                  void* palette, int one, int type)
{
    return D_002913B0.AddTexture(pixels, width, height, mipmaps, bits, name, palette, one, type);
}
#endif

INCLUDE_ASM("render/unknown295e90", AddLockedFrameTexture__14cUnknown295E90iii);
#ifdef SKIP_ASM
int cUnknown295E90::AddLockedFrameTexture(int width, int height, int one)
{
    return D_002913B0.AddLockedFrameTexture(width, height, one);
}
#endif

INCLUDE_ASM("render/unknown295e90", RenderModel__14cUnknown295E90P14tUVScrollModelP14tWorldMaterialPC15tInstanceRecordPC8t4MatrixiPC8t2Vector);
#ifdef SKIP_ASM
// Adds a matrix to the packet at *at (descriptive name).
static inline void addMatrix(unsigned long** at, const tDrawMatrix& matrix)
{
    const unsigned long* from = reinterpret_cast<const unsigned long*>(&matrix);
    *(*at)++ = from[0];
    *(*at)++ = from[1];
    *(*at)++ = from[2];
    *(*at)++ = from[3];
    *(*at)++ = from[4];
    *(*at)++ = from[5];
    *(*at)++ = from[6];
    *(*at)++ = from[7];
}

// Tricky's vu0CalcSortZ (math/vu0micro.h there): the point's depth under the matrix as a sort key, scaled by
// range.w and held between 0 and range.x.
static inline int vu0CalcSortZ(const t4Vector& point, const t4Matrix& m, const t4Vector& range)
{
    int sortZ;
    asm volatile("lqc2 $vf5, %3\n"
                 "lqc2 $vf10, %1\n"
                 "lqc2 $vf1, 0x0(%2)\n"
                 "lqc2 $vf2, 0x10(%2)\n"
                 "lqc2 $vf3, 0x20(%2)\n"
                 "lqc2 $vf4, 0x30(%2)\n"
                 "vmulax.xyzw ACC, $vf1, $vf10x\n"
                 "vmadday.xyzw ACC, $vf2, $vf10y\n"
                 "vmaddaz.xyzw ACC, $vf3, $vf10z\n"
                 "vmaddw.xyzw $vf11, $vf4, $vf10w\n"
                 "vmulw.w $vf11, $vf11, $vf5w\n"
                 "vmaxx.w $vf11, $vf11, $vf0x\n"
                 "vminix.w $vf11, $vf11, $vf5x\n"
                 "vftoi0.xyzw $vf11, $vf11\n"
                 "vmtir $vi1, $vf11w\n"
                 "cfc2.ni %0, $vi1"
                 : "=&r"(sortZ)
                 : "m"(point), "r"(&m), "m"(range), "m"(m));
    return sortZ;
}

// The sort key of a transform's position, seen through the renderer's projection (descriptive name).
static inline int getSortKey(const cPS2GraphicsMan* man, const t4Matrix* transform)
{
    return vu0CalcSortZ(getMatrixPosition(*transform),
                        reinterpret_cast<const t4Matrix&>(man->ViewState.CurrentNetMatrix), man->SortZScale);
}

// Descriptive name: the matrix with each of its rows times one part of scale.
static inline t4Matrix scaleRows(const t4Matrix& m, const t4Vector& scale)
{
    t4Matrix result;
    asm("lqc2 $vf1, %2\n"
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x10(%1)\n"
        "lqc2 $vf6, 0x20(%1)\n"
        "lqc2 $vf7, 0x30(%1)\n"
        "vmulx.xyzw $vf8, $vf4, $vf1x\n"
        "vmuly.xyzw $vf9, $vf5, $vf1y\n"
        "vmulz.xyzw $vf10, $vf6, $vf1z\n"
        "vmulw.xyzw $vf11, $vf7, $vf1w\n"
        "sqc2 $vf8, 0x0(%0)\n"
        "sqc2 $vf9, 0x10(%0)\n"
        "sqc2 $vf10, 0x20(%0)\n"
        "sqc2 $vf11, 0x30(%0)"
        :
        : "r"(&result), "r"(&m), "m"(scale));
    return result;
}

// Draws each mesh of a world model: sets its material's texture and draw state, patches the UV offset into the
// mesh's packet, and queues the packet behind the mesh's net matrix and the lighting matrices. The names in the
// symbol are guesses: matrix is the lighting matrices and arg the address of a matrix for each mesh (or 0).
void cUnknown295E90::RenderModel(tUVScrollModel* model, tWorldMaterial* materials, const tInstanceRecord* inst,
                                   const t4Matrix* matrix, int arg, const t2Vector* offsets)
{
    if (model->Flags & 1) {
        return;
    }
    tDrawMatrix rows;
    ASSERT(D_002913B0.State.Shader == 5);
    tUVScrollMesh** meshes; // declared here: its place on the stack is before world's
    cPS2DrawStateMan* world = D_002913B0.mDrawStateMan;
    D_002913B0.SetBlendMode(3, 1);
    unsigned long** vifPtr = &D_002913B0.VifPtr;
    t3Vector scale = model->Scale;
    const float* offset = reinterpret_cast<const float*>(offsets);
    const t4Matrix* own = reinterpret_cast<const t4Matrix*>(arg);
    meshes = model->Meshes;
    for (int i = 0; i < model->NumMeshes; meshes++, i++) {
        tUVScrollMesh* mesh = *meshes;
        const tWorldMaterial* material = &materials[mesh->Material];
        D_002913B0.SetTexture(material->Texture, 1);
        int flags = material->Flags;
        if (flags & 1) {
            if (flags & 0x20) {
                D_002913B0.SetAlphaSort(2, getSortKey(&D_002913B0, &inst->m_fmTransform));
            } else if (flags & 0x10) {
                D_002913B0.SetAlphaSort(1, 0);
            }
        } else {
            D_002913B0.SetAlphaSort(0, 0);
        }
        if (offsets) {
            unsigned long* words = reinterpret_cast<unsigned long*>(mesh->Unknown34);
            *words++ = 0x3000000005000001UL;
            *words++ = static_cast<long>(EA::Math::floatToInt(offset[i * 2] * 4096.0f)) |
                       (static_cast<long>(EA::Math::floatToInt(offset[i * 2 + 1] * 4096.0f)) << 32);
        }

        unsigned long* start = *vifPtr;
        *(*vifPtr)++ = 0x1000000C;
        *(*vifPtr)++ = 0;
        *(*vifPtr)++ = 0;
        *(*vifPtr)++ = 0x6C0B800000000000UL;

        // The net matrix: the instance's (the mesh's own first, if it has one) with the model's scale.
        if (arg) {
            tDrawMatrix out;
            {
                t4Matrix a = scaleRows(own[i], t4Vector(scale.Vector.X, scale.Vector.Y, scale.Vector.Z, 1.0f));
                rows = reinterpret_cast<const tDrawMatrix&>(a);
            }
            {
                t4Matrix b = inst->m_fmTransform * rows.matrix();
                out = reinterpret_cast<const tDrawMatrix&>(b);
            }
            addMatrix(vifPtr, out);
        } else {
            t4Matrix a = scaleRows(inst->m_fmTransform, t4Vector(scale.Vector.X, scale.Vector.Y, scale.Vector.Z, 1.0f));
            rows = reinterpret_cast<const tDrawMatrix&>(a);
            addMatrix(vifPtr, rows);
        }

        // Three rows of the first lighting matrix and all of the second.
        const unsigned long* lit = reinterpret_cast<const unsigned long*>(matrix);
        *(*vifPtr)++ = lit[0];
        *(*vifPtr)++ = lit[1];
        *(*vifPtr)++ = lit[2];
        *(*vifPtr)++ = lit[3];
        *(*vifPtr)++ = lit[4];
        *(*vifPtr)++ = lit[5];
        *(*vifPtr)++ = lit[8];
        *(*vifPtr)++ = lit[9];
        *(*vifPtr)++ = lit[10];
        *(*vifPtr)++ = lit[11];
        *(*vifPtr)++ = lit[12];
        *(*vifPtr)++ = lit[13];
        *(*vifPtr)++ = lit[14];
        *(*vifPtr)++ = lit[15];
        *(*vifPtr)++ = static_cast<unsigned long>(mesh->Packet) << 32 | 0x50000000;
        *(*vifPtr)++ = 0;
        unsigned long* packet = *vifPtr;
        *vifPtr = packet + 2;
        world->AddDMA(start, packet, 0);
    }
    D_002913B0.SetAlphaSort(0, 0);
}

#endif

INCLUDE_ASM("render/unknown295e90", RenderModel__14cUnknown295E90P14tUVScrollModelP14tWorldMaterialPC8t4VectorP10tLightMatsPP8t4MatrixP8t4Vector);
#ifdef SKIP_ASM
// 89.9%: retail starts on the mesh's rotation and scale before the packet's header; two spilled registers
// Tricky's RenderModel for a model whose meshes each have a rotation and an offset of their own: each is scaled by
// the model's scale and queued for the world's microprogram with the two lighting matrices.
void cUnknown295E90::RenderModel(tUVScrollModel* model, tWorldMaterial* materials, const t4Vector* position,
                                   tLightMats* lights, t4Matrix** rotations, t4Vector* offsets)
{
    if (model->Flags & 1) {
        return;
    }
    tDrawMatrix rows;
    ASSERT(D_002913B0.State.Shader == 5);
    tUVScrollMesh** meshes; // declared here: its place on the stack is before world's
    cPS2DrawStateMan* world = D_002913B0.mDrawStateMan;
    D_002913B0.SetBlendMode(3, 1);
    unsigned long** vifPtr = &D_002913B0.VifPtr;
    t3Vector scale = model->Scale;
    meshes = model->Meshes;
    for (int i = 0; i < model->NumMeshes; meshes++, i++) {
        tUVScrollMesh* mesh = *meshes;
        const tWorldMaterial* material = &materials[mesh->Material];
        D_002913B0.SetTexture(material->Texture, 1);
        int flags = material->Flags;
        if (flags & 1) {
            if (flags & 0x20) {
                D_002913B0.SetAlphaSort(
                    2, vu0CalcSortZ(*position,
                                    reinterpret_cast<const t4Matrix&>(D_002913B0.ViewState.CurrentNetMatrix),
                                    D_002913B0.SortZScale));
            } else if (flags & 0x10) {
                D_002913B0.SetAlphaSort(1, 0);
            }
        } else {
            D_002913B0.SetAlphaSort(0, 0);
        }
        unsigned long* start = *vifPtr;
        start[0] = 0x1000000C;
        start[1] = 0;
        start[2] = 0;
        *vifPtr = start + 4;
        start[3] = 0x6C0B800000000000UL;
        t4Matrix a = scaleRows(*rotations[i], t4Vector(scale.Vector.X, scale.Vector.Y, scale.Vector.Z, 1.0f));
        rows = reinterpret_cast<const tDrawMatrix&>(a);
        const unsigned long* longs = reinterpret_cast<const unsigned long*>(&rows);
        *(*vifPtr)++ = longs[0];
        *(*vifPtr)++ = longs[1];
        *(*vifPtr)++ = longs[2];
        *(*vifPtr)++ = longs[3];
        *(*vifPtr)++ = longs[4];
        *(*vifPtr)++ = longs[5];
        const unsigned long* offset = reinterpret_cast<const unsigned long*>(offsets + i);
        *(*vifPtr)++ = *offset++;
        *(*vifPtr)++ = *offset++;
        const unsigned long* lit = reinterpret_cast<const unsigned long*>(lights);
        *(*vifPtr)++ = lit[0];
        *(*vifPtr)++ = lit[1];
        *(*vifPtr)++ = lit[2];
        *(*vifPtr)++ = lit[3];
        *(*vifPtr)++ = lit[4];
        *(*vifPtr)++ = lit[5];
        *(*vifPtr)++ = lit[8];
        *(*vifPtr)++ = lit[9];
        *(*vifPtr)++ = lit[10];
        *(*vifPtr)++ = lit[11];
        *(*vifPtr)++ = lit[12];
        *(*vifPtr)++ = lit[13];
        *(*vifPtr)++ = lit[14];
        *(*vifPtr)++ = lit[15];
        *(*vifPtr)++ = static_cast<unsigned long>(mesh->Packet) << 32 | 0x50000000;
        *(*vifPtr)++ = 0;
        unsigned long* packet = *vifPtr;
        *vifPtr = packet + 2;
        world->AddDMA(start, packet, 0);
    }
    D_002913B0.SetAlphaSort(0, 0);
}

#endif

INCLUDE_ASM("render/unknown295e90", __15cPS2GraphicsMan);
#ifdef SKIP_ASM
// The constructor is the compiler's own, made for the definition below.
#endif

INCLUDE_ASM("render/unknown295e90", _GLOBAL_$I$DrawSphere__14cUnknown295E90RC8t4VectorfRC5tARGBi);
#ifdef SKIP_ASM
// The static initialiser constructs the two graphics objects of these definitions.
cPS2GraphicsMan D_002913B0;
cUnknown295E90 D_00295E90;
#endif

INCLUDE_ASM("render/unknown295e90", graphicsSetTexture__14cUnknown295E90ii);
#ifdef SKIP_ASM
void cUnknown295E90::graphicsSetTexture(int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("render/unknown295e90", graphicsSetBlendMode__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::graphicsSetBlendMode(int value)
{
    D_002913B0.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("render/unknown295e90", graphicsRenderLineStrip__14cUnknown295E90iPC9tBxVertexi);
#ifdef SKIP_ASM
void cUnknown295E90::graphicsRenderLineStrip(int numVertices, const tBxVertex* vertices, int unknown)
{
    D_002913B0.RenderLineStrip(numVertices, vertices, unknown);
}
#endif

INCLUDE_ASM("render/unknown295e90", func_001BF2D0__FRC8t4Vectorf);
#ifdef SKIP_ASM
// This file's copy of operator*(const t4Vector&, float).
t4Vector func_001BF2D0(const t4Vector& a, float scale) { return a * scale; }
#endif
