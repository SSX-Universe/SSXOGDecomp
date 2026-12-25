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
extern "C" int func_0023B9EC(const void* data, int bytes); // reads a big-endian number
extern "C" void func_0023BD30(const void* src, void* dest, int size);
int func_001859F8(const unsigned char* source, char* dest, int unpack); // bx/appman: decompresses RefPack data

#endif

INCLUDE_ASM("render/unknown295e90", func_001BDB68__14cUnknown295E90RC8t4VectorfRC5tARGBi);
#ifdef SKIP_ASM
// 83.74%: checked against the assembly; the behaviour is the same; registers and layout differ.
// Draws a circle of the radius around the point, facing the view (the outline of a sphere).
void cUnknown295E90::func_001BDB68(const t4Vector& center, float radius, const tARGB& colour, int detail)
{
    t4Matrix m = Unknown3D4->matrix();
    t4Vector viewCenter = m * center;
    if (viewCenter.z() > 3000.0f) {
        return;
    }
    int step;
    if (detail > 0) {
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

    D_00295E90.func_0011ECD8(-1, 1);
    D_00295E90.func_0011ED48(0);
    ASSERT(D_00295E90.Unknown3D0 < 12);
    D_00295E90.Unknown3D4[1] = D_00295E90.Unknown3D4[0];
    D_00295E90.Unknown3D0++;
    D_00295E90.Unknown3D4++;
    D_00295E90.Unknown3D4->identity();
    D_002913B0.setView(*D_00295E90.Unknown3D4);

    tBxVertex vertices[17];
    int count = 0;
    int k = 0;
    do {
        tBxVertex& v = vertices[count];
        v.R = static_cast<int>(colour.R * 128.0f);
        v.G = static_cast<int>(colour.G * 128.0f);
        v.B = static_cast<int>(colour.B * 128.0f);
        v.A = static_cast<int>(colour.A * 128.0f);
        t4Vector offset = circle[k] * radius;
        v.Position = viewCenter + offset;
        k += step;
        count++;
    } while (k < 16);

    tBxVertex& last = vertices[count];
    last.R = static_cast<int>(colour.R * 128.0f);
    last.G = static_cast<int>(colour.G * 128.0f);
    last.B = static_cast<int>(colour.B * 128.0f);
    last.A = static_cast<int>(colour.A * 128.0f);
    t4Vector offset = circle[0] * radius;
    last.Position = viewCenter + offset;
    count++;

    D_00295E90.func_001A0390(count, vertices, 0);
    D_00295E90.func_0011ED48(0);

    D_00295E90.Unknown3D0--;
    D_00295E90.Unknown3D4--;
    D_002913B0.setView(*D_00295E90.Unknown3D4);
}
#endif

INCLUDE_ASM("render/unknown295e90", func_001BE110__14cUnknown295E90RC8t4VectorT1);
#ifdef SKIP_ASM
// 86.55%: checked against the assembly; the behaviour is the same; retail keeps the two matrices' addresses in other
// saved registers.
// Which way the box is out of the view: 1 when every corner is outside the same side, 2 when some corner is
// outside, 0 when the box is inside.
int cUnknown295E90::func_001BE110(const t4Vector& min, const t4Vector& max)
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
        const float* high = D_002913B0.Unknown1360;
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
        all &= outside;
        any |= outside;
    }
    if (all) {
        return 1;
    }
    return any ? 2 : 0;
}
#endif

INCLUDE_ASM("render/unknown295e90", func_001BE3C0__14cUnknown295E90P5SHAPEi);
#ifdef SKIP_ASM
// 69.85%: checked against the assembly; the behaviour is the same; the arguments and the address of D_002913B0 land
// in other saved registers, and retail computes the decompressed data's address before func_0023BD30.
void cUnknown295E90::func_001BE3C0(SHAPE* shape, int textureId)
{
    ASSERT(shape != 0);
    ASSERT(D_002913B0.func_001C4EA8(textureId) == shape->width);
    ASSERT(D_002913B0.func_001C4EC8(textureId) == shape->height);
    const SHAPE* clut = nextShape(shape);
    const char* palette = 0;
    if (clut) {
        palette = reinterpret_cast<const char*>(clut + 1);
    }
    if (reinterpret_cast<unsigned char*>(shape + 1)[0] == 0x10 && reinterpret_cast<unsigned char*>(shape + 1)[1] == 0xFB) {
        int size = func_0023B9EC(reinterpret_cast<unsigned char*>(shape + 1) + 2, 3) + 0x10;
        char* buffer = static_cast<char*>(gameAlloc(size, D_002C52A8, 0x10, 0));
        func_0023BD30(shape, buffer, 0x10);
        func_001859F8(reinterpret_cast<unsigned char*>(shape + 1), buffer + 0x10, 1);
        buffer[0] &= 0x7F;
        D_002913B0.TexMan->SetNewTextureData(buffer + 0x10, palette, textureId);
        REAL__MEM_free(buffer);
    } else {
        D_002913B0.TexMan->SetNewTextureData(reinterpret_cast<const char*>(reinterpret_cast<char*>(shape + 1)), palette, textureId);
    }
}
#endif

INCLUDE_ASM("render/unknown295e90", func_001BE538__14cUnknown295E90P5SHAPEPCci);
#ifdef SKIP_ASM
int cUnknown295E90::func_001BE538(SHAPE* shape, const char* name, int type)
{
    int bits = 1;
    switch (shape->type) {
    case 2: {
        const SHAPE* clut = nextShape(shape);
        ASSERT(clut->type == 0x21);
        return func_001BE688(reinterpret_cast<char*>(shape + 1), shape->width, shape->height, shape->mipmaps, 4, name,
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
    return func_001BE688(reinterpret_cast<char*>(shape + 1), shape->width, shape->height, shape->mipmaps, bits, name, 0, 0, type);
}
#endif

INCLUDE_ASM("render/unknown295e90", func_001BE618__14cUnknown295E90P5SHAPET1PCci);
#ifdef SKIP_ASM
// 51.18%: checked against the assembly; the behaviour is the same; retail sets both flags with branches; every form
// tried compiles to movn/sltiu.
int cUnknown295E90::func_001BE618(SHAPE* shape, SHAPE* clut, const char* name, int type)
{
    int bits = 1;
    switch (shape->type) {
    case 2:
        bits = 4;
        break;
    }
    int one = 0;
    switch (clut->type) {
    case 0x21:
        one = 1;
        break;
    }
    return func_001BE688(reinterpret_cast<char*>(shape + 1), shape->width, shape->height, shape->mipmaps, bits, name, const_cast<SHAPE*>(clut + 1),
                         one, type);
}
#endif

INCLUDE_ASM("render/unknown295e90", func_001BE688__14cUnknown295E90PviiiiPCcT1ii);
#ifdef SKIP_ASM
int cUnknown295E90::func_001BE688(void* pixels, int width, int height, int mipmaps, int bits, const char* name,
                                  void* palette, int one, int type)
{
    return D_002913B0.func_001C4E58(pixels, width, height, mipmaps, bits, name, palette, one, type);
}
#endif

INCLUDE_ASM("render/unknown295e90", func_001BE6B8__14cUnknown295E90iii);
#ifdef SKIP_ASM
int cUnknown295E90::func_001BE6B8(int width, int height, int one)
{
    return D_002913B0.func_001C4E88(width, height, one);
}
#endif

INCLUDE_ASM("render/unknown295e90", func_001BE6D8__14cUnknown295E90P14tUVScrollModelP14tWorldMaterialPC15tInstanceRecordPC8t4MatrixiPC8t2Vector);
#ifdef SKIP_ASM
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

// 76.05%: checked against the assembly; the behaviour is the same; registers, induction variables and the temporaries
// of the matrices differ.
// Draws each mesh of a world model: sets its material's texture and draw state, patches the UV offset into the
// mesh's packet, and queues the packet behind the mesh's net matrix and the lighting matrices. The names in the
// symbol are guesses: matrix is the lighting matrices and arg the address of a matrix for each mesh (or 0).
void cUnknown295E90::func_001BE6D8(tUVScrollModel* model, tWorldMaterial* materials, const tInstanceRecord* inst,
                                   const t4Matrix* matrix, int arg, const t2Vector* offsets)
{
    if (model->Flags & 1) {
        return;
    }
    const t4Matrix* transform = reinterpret_cast<const t4Matrix*>(inst);
    cPS2DrawStateMan* world = D_002913B0.Unknown08;
    D_002913B0.func_001C5148(3, 1);
    unsigned long*& vifPtr = D_002913B0.VifPtr;
    t3Vector scale = *reinterpret_cast<const t3Vector*>(&model->Unknown10);
    const float* offset = reinterpret_cast<const float*>(offsets);
    const t4Matrix* own = reinterpret_cast<const t4Matrix*>(arg);
    tUVScrollMesh* const* meshes = model->Meshes;
    for (int i = 0; i < model->NumMeshes; i++, meshes++, offset += 2, own++) {
        tUVScrollMesh* mesh = *meshes;
        const tWorldMaterial* material = &materials[mesh->Material];
        D_002913B0.func_001C5048(material->Texture, 1);
        int flags = *reinterpret_cast<const int*>(material);
        if (flags & 1) {
            if (flags & 0x20) {
                t4Vector position = transform->Rows[3];
                D_002913B0.func_001C5310(
                    2, vu0CalcSortZ(position, D_002913B0.Unknown180.matrix(), D_002913B0.SortZScale));
            } else if (flags & 0x10) {
                D_002913B0.func_001C5310(1, 0);
            }
        } else {
            D_002913B0.func_001C5310(0, 0);
        }
        if (offsets) {
            unsigned long* words = reinterpret_cast<unsigned long*>(mesh->Unknown34);
            words[0] = 0x3000000005000001UL;
            words[1] = static_cast<long>(static_cast<int>(offset[0] * 4096.0f)) |
                       (static_cast<long>(static_cast<int>(offset[1] * 4096.0f)) << 32);
        }

        unsigned long* start = vifPtr;
        vifPtr = start + 4;
        start[0] = 0x1000000C;
        start[1] = 0;
        start[2] = 0;
        start[3] = 0x6C0B800000000000UL;

        // The net matrix: the instance's (the mesh's own first, if it has one) with the model's scale.
        t4Vector meshScale(scale.Vector.X, scale.Vector.Y, scale.Vector.Z, 1.0f);
        if (arg) {
            t4Matrix scaled = scaleRows(*own, meshScale);
            tDrawMatrix rows = *reinterpret_cast<const tDrawMatrix*>(&scaled);
            t4Matrix net = rows.matrix() * *transform;
            tDrawMatrix out = *reinterpret_cast<const tDrawMatrix*>(&net);
            *reinterpret_cast<tDrawMatrix*>(vifPtr) = out;
        } else {
            t4Matrix scaled = scaleRows(*transform, meshScale);
            tDrawMatrix out = *reinterpret_cast<const tDrawMatrix*>(&scaled);
            *reinterpret_cast<tDrawMatrix*>(vifPtr) = out;
        }
        vifPtr += 8;

        // Three rows of the first lighting matrix and all of the second.
        unsigned long* packet = vifPtr;
        const unsigned long* lit = reinterpret_cast<const unsigned long*>(matrix);
        packet[0] = lit[0];
        packet[1] = lit[1];
        packet[2] = lit[2];
        packet[3] = lit[3];
        packet[4] = lit[4];
        packet[5] = lit[5];
        packet[6] = lit[8];
        packet[7] = lit[9];
        packet[8] = lit[10];
        packet[9] = lit[11];
        packet[10] = lit[12];
        packet[11] = lit[13];
        packet[12] = lit[14];
        packet[13] = lit[15];
        vifPtr = packet + 18;
        packet[14] = static_cast<unsigned long>(*reinterpret_cast<const unsigned int*>(
                         reinterpret_cast<const char*>(mesh) + 0x30))
                         << 32 |
                     0x50000000;
        packet[15] = 0;
        world->func_001D39E8(start, packet + 16, 0);
    }
    D_002913B0.func_001C5310(0, 0);
}
#endif

INCLUDE_ASM("render/unknown295e90", func_001BED58__14cUnknown295E90P14tUVScrollModelP14tWorldMaterialPC8t4VectorP10tLightMatsPP8t4MatrixP8t4Vector);
#ifdef SKIP_ASM
// 63.67%: checked against the assembly; the behaviour is the same (retail also reads 0x18 of the draw state and drops
// it); retail reaches the two temporaries of the scaled matrix through kept registers, walks the loop with other
// induction variables and keeps other registers.
// Tricky's RenderModel for a model whose meshes each have a rotation and an offset of their own: each is scaled by
// the model's scale and queued for the world's microprogram with the two lighting matrices.
// behaviour_diff: retail also reads 0x18 of the draw state and drops it; the rest is the addressing above.
void cUnknown295E90::func_001BED58(tUVScrollModel* model, tWorldMaterial* materials, const t4Vector* position,
                                   tLightMats* lights, t4Matrix** rotations, t4Vector* offsets)
{
    if (model->Flags & 1) {
        return;
    }
    cPS2DrawStateMan* world = D_002913B0.Unknown08;
    D_002913B0.func_001C5148(3, 1);
    unsigned long*& vifPtr = D_002913B0.VifPtr;
    t3Vector scale = *reinterpret_cast<const t3Vector*>(&model->Unknown10);
    tUVScrollMesh* const* meshes = model->Meshes;
    for (int i = 0; i < model->NumMeshes; i++, meshes++) {
        const tUVScrollMesh* mesh = *meshes;
        const tWorldMaterial* material = &materials[mesh->Material];
        D_002913B0.func_001C5048(material->Texture, 1);
        int flags = *reinterpret_cast<const int*>(material);
        if (flags & 1) {
            if (flags & 0x20) {
                D_002913B0.func_001C5310(
                    2, vu0CalcSortZ(*position, D_002913B0.Unknown180.matrix(), D_002913B0.SortZScale));
            } else if (flags & 0x10) {
                D_002913B0.func_001C5310(1, 0);
            }
        } else {
            D_002913B0.func_001C5310(0, 0);
        }
        t4Vector meshScale(scale.Vector.X, scale.Vector.Y, scale.Vector.Z, 1.0f);
        t4Matrix matrix = scaleRows(*rotations[i], meshScale);
        tDrawMatrix rows = *reinterpret_cast<const tDrawMatrix*>(&matrix);
        const unsigned long* longs = reinterpret_cast<const unsigned long*>(&rows);
        const unsigned long* offset = reinterpret_cast<const unsigned long*>(&offsets[i]);
        const unsigned long* lit = reinterpret_cast<const unsigned long*>(lights);
        unsigned long* start = vifPtr;
        vifPtr = start + 4;
        start[0] = 0x1000000C;
        start[3] = 0x6C0B800000000000;
        start[1] = 0;
        start[2] = 0;
        unsigned long* packet = vifPtr;
        *packet++ = longs[0];
        packet[0] = longs[1];
        packet[1] = longs[2];
        packet[2] = longs[3];
        packet[3] = longs[4];
        packet[4] = longs[5];
        packet[5] = offset[0];
        packet[6] = offset[1];
        packet[7] = lit[0];
        packet[8] = lit[1];
        packet[9] = lit[2];
        packet[10] = lit[3];
        packet[11] = lit[4];
        packet[12] = lit[5];
        packet[13] = lit[8];
        packet[14] = lit[9];
        packet[15] = lit[10];
        packet[16] = lit[11];
        packet[17] = lit[12];
        packet[18] = lit[13];
        packet[19] = lit[14];
        packet[20] = lit[15];
        vifPtr = packet + 25;
        packet[21] = 0x50000000 |
                     static_cast<unsigned long>(*reinterpret_cast<const unsigned int*>(
                         reinterpret_cast<const char*>(mesh) + 0x30))
                         << 32;
        packet[22] = 0;
        world->func_001D39E8(start, start + 28, 0);
    }
    D_002913B0.func_001C5310(0, 0);
}
#endif

INCLUDE_ASM("render/unknown295e90", __14cUnknown2913B0);
#ifdef SKIP_ASM
// The constructor is the compiler's own, made for the definition below.
#endif

INCLUDE_ASM("render/unknown295e90", _GLOBAL_$I$func_001BDB68__14cUnknown295E90RC8t4VectorfRC5tARGBi);
#ifdef SKIP_ASM
// The static initialiser constructs the two graphics objects of these definitions.
cUnknown2913B0 D_002913B0;
cUnknown295E90 D_00295E90;
#endif

INCLUDE_ASM("render/unknown295e90", func_001BF290__14cUnknown295E90ii);
#ifdef SKIP_ASM
void cUnknown295E90::func_001BF290(int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("render/unknown295e90", func_001BF2B0__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_001BF2B0(int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("render/unknown295e90", func_001BF2C0__14cUnknown295E90iPC9tBxVertexi);
#ifdef SKIP_ASM
void cUnknown295E90::func_001BF2C0(int numVertices, const tBxVertex* vertices, int unknown)
{
    D_002913B0.func_001C8688(numVertices, vertices, unknown);
}
#endif

INCLUDE_ASM("render/unknown295e90", func_001BF2D0__FRC8t4Vectorf);
#ifdef SKIP_ASM
// This file's copy of operator*(const t4Vector&, float).
t4Vector func_001BF2D0(const t4Vector& a, float scale) { return a * scale; }
#endif
