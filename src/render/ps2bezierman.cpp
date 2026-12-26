#include "common.h"
#include "render/ps2bezierman.h"
#include "render/graphicsman.h"
#include "render/bxps2tex.h"
#include "math/eamath.h"
#include "bxassert.h"
#include "realmem.h"
#include "bx/appman.h"

#ifdef SKIP_ASM
// Descriptive names: the entry points of the four patch microprograms, by their byte address in VU1 memory. Each
// program has its own labels: retail loads the address again for every table, where it is the same.
extern int Vu1Patch4x4Draw[], Vu1Patch4x4DrawClipped[], Vu1Patch4x4DrawTexture[];
extern int Vu1Patch4x4DrawTextureClipped[], Vu1Patch4x4Project[], Vu1Patch4x4ProjectClipped[];
extern int Vu1Patch6x6Draw[], Vu1Patch6x6DrawClipped[], Vu1Patch6x6DrawTexture[];
extern int Vu1Patch6x6DrawTextureClipped[], Vu1Patch6x6Project[], Vu1Patch6x6ProjectClipped[];
extern int Vu1Patch8x8Draw[], Vu1Patch8x8DrawClipped[], Vu1Patch8x8DrawTexture[];
extern int Vu1Patch8x8DrawTextureClipped[], Vu1Patch8x8Project[], Vu1Patch8x8ProjectClipped[];
extern int Vu1PatchMixedDraw[], Vu1PatchMixedDrawClipped[], Vu1PatchMixedDrawTexture[];
extern int Vu1PatchMixedDrawTextureClipped[], Vu1PatchMixedProject[], Vu1PatchMixedProjectClipped[];
#define VU1_ADDRESS(label) (reinterpret_cast<unsigned int>(label) >> 3)
// The entry points as MSCAL takes them, one table for each list, by the entry's Flag (3 for a patch that is clipped) plus
// 0 (the texture alone, not used), 1 (texture and light map) or 2 (a projected texture over the patch drawn last).
static unsigned int kPatch4x4Programs[6] = {
    VU1_ADDRESS(Vu1Patch4x4DrawTexture), VU1_ADDRESS(Vu1Patch4x4Draw),
    VU1_ADDRESS(Vu1Patch4x4Project),
    VU1_ADDRESS(Vu1Patch4x4DrawTextureClipped), VU1_ADDRESS(Vu1Patch4x4DrawClipped),
    VU1_ADDRESS(Vu1Patch4x4ProjectClipped)
};
static unsigned int kPatch6x6Programs[6] = {
    VU1_ADDRESS(Vu1Patch6x6DrawTexture), VU1_ADDRESS(Vu1Patch6x6Draw),
    VU1_ADDRESS(Vu1Patch6x6Project),
    VU1_ADDRESS(Vu1Patch6x6DrawTextureClipped), VU1_ADDRESS(Vu1Patch6x6DrawClipped),
    VU1_ADDRESS(Vu1Patch6x6ProjectClipped)
};
static unsigned int kPatch8x8Programs[6] = {
    VU1_ADDRESS(Vu1Patch8x8DrawTexture), VU1_ADDRESS(Vu1Patch8x8Draw),
    VU1_ADDRESS(Vu1Patch8x8Project),
    VU1_ADDRESS(Vu1Patch8x8DrawTextureClipped), VU1_ADDRESS(Vu1Patch8x8DrawClipped),
    VU1_ADDRESS(Vu1Patch8x8ProjectClipped)
};
static unsigned int kPatchMixedPrograms[6] = {
    VU1_ADDRESS(Vu1PatchMixedDrawTexture), VU1_ADDRESS(Vu1PatchMixedDraw),
    VU1_ADDRESS(Vu1PatchMixedProject),
    VU1_ADDRESS(Vu1PatchMixedDrawTextureClipped), VU1_ADDRESS(Vu1PatchMixedDrawClipped),
    VU1_ADDRESS(Vu1PatchMixedProjectClipped)
};

// Descriptive name: the packet that starts a patch's program: a reference to the patch's data (0x15 quads), the light
// map's CLAMP_2 and the MSCAL.
static inline void writePatch(unsigned long* packet, int at, const tPatchEntry* entry, const tPatchList* list,
                              int program)
{
    packet[at] = static_cast<unsigned long>(reinterpret_cast<unsigned int>(entry->Patch)) << 32 | 0x30000015;
    packet[at + 1] = 0;
    packet[at + 2] = 0x10000004;
    packet[at + 3] = 0;
    packet[at + 4] = 0x1000000000000000;
    packet[at + 5] = 0x5000000200000000;
    packet[at + 6] = 0x1000000000008001;
    packet[at + 7] = 0xE;
    // The light map's part of the texture, which its coordinates are kept inside.
    int u = EA::Math::floatToInt(entry->Patch->m_fMapScale[0] * 128.0f);
    int v = EA::Math::floatToInt(entry->Patch->m_fMapScale[1] * 128.0f);
    int size = EA::Math::floatToInt(entry->Patch->m_fMapScale[2] * 128.0f);
    packet[at + 8] = 0xA | static_cast<unsigned long>(u) << 4 | static_cast<unsigned long>(u + size - 1) << 14 |
                     static_cast<unsigned long>(v) << 24 | static_cast<unsigned long>(v + size - 1) << 34;
    packet[at + 9] = 9;
    packet[at + 10] = 0;
    packet[at + 11] = static_cast<unsigned long>(list->Programs[program] | 0x14000000) << 32;
}

// Descriptive name: writePatch at a packet pointer, which moves on behind it.
static inline void appendPatch(unsigned long*& packet, const tPatchEntry* entry, const tPatchList* list,
                              int program)
{
    *packet++ = static_cast<unsigned long>(reinterpret_cast<unsigned int>(entry->Patch)) << 32 | 0x30000015;
    *packet++ = 0;
    *packet++ = 0x10000004;
    *packet++ = 0;
    *packet++ = 0x1000000000000000;
    *packet++ = 0x5000000200000000;
    *packet++ = 0x1000000000008001;
    *packet++ = 0xE;
    // The light map's part of the texture, which its coordinates are kept inside.
    int u = EA::Math::floatToInt(entry->Patch->m_fMapScale[0] * 128.0f);
    int v = EA::Math::floatToInt(entry->Patch->m_fMapScale[1] * 128.0f);
    int size = EA::Math::floatToInt(entry->Patch->m_fMapScale[2] * 128.0f);
    *packet++ = 0xA | static_cast<unsigned long>(u) << 4 | static_cast<unsigned long>(u + size - 1) << 14 |
                static_cast<unsigned long>(v) << 24 | static_cast<unsigned long>(v + size - 1) << 34;
    *packet++ = 9;
    *packet++ = 0;
    *packet++ = static_cast<unsigned long>(list->Programs[program] | 0x14000000) << 32;
}

// Descriptive name: a queued entry's second matrix.
static inline void appendQueuedMatrix(unsigned long*& packet, const tQueuedEntry* queued)
{
    *packet++ = reinterpret_cast<const unsigned long*>(&queued->Second)[0];
    *packet++ = reinterpret_cast<const unsigned long*>(&queued->Second)[1];
    *packet++ = reinterpret_cast<const unsigned long*>(&queued->Second)[2];
    *packet++ = reinterpret_cast<const unsigned long*>(&queued->Second)[3];
    *packet++ = reinterpret_cast<const unsigned long*>(&queued->Second)[4];
    *packet++ = reinterpret_cast<const unsigned long*>(&queued->Second)[5];
    *packet++ = reinterpret_cast<const unsigned long*>(&queued->Second)[6];
    *packet++ = reinterpret_cast<const unsigned long*>(&queued->Second)[7];
}

// Descriptive name: the four levels of detail, a word each.
static inline void writeLods(unsigned long* packet, int at, const tPatchEntry* entry)
{
    int* words = reinterpret_cast<int*>(packet);
    words[at * 2] = entry->Lod[0];
    words[at * 2 + 1] = entry->Lod[1];
    words[at * 2 + 2] = entry->Lod[2];
    words[at * 2 + 3] = entry->Lod[3];
}
#endif

INCLUDE_ASM("render/ps2bezierman", drawPatchesInView__FP11cCourseData);
#ifdef SKIP_ASM
// The parts of the course that the list builder reads (descriptive names; world/coursedata.h has the whole
// classes, and its patch record is not this one).
struct tBezierNode { // 0x30 bytes; that header's tPS2INode
    short NumPatches;
    char Unknown02[0xC];
    short FirstPatch;
    char Unknown10[0x20];
};
struct tBezierRef {
    unsigned short Unknown0;
    unsigned short Index;
};
struct tBezierGroup { // that header's tPS2TGroup
    void* Header;
    tBezierNode* Nodes;
    tBezierRef* Refs;
    void* Instances;
    tPatchRecord* Patches;
    char Unknown14[0xC];
    int NodesInView;
    int InView;
};
struct tBezierWorldHeader {
    char Unknown00[0x42];
    short NodesWide;
};
struct tBezierMaterial {
    int Unknown0;
    short Texture;
    short TexFlip;
    int Unknown8;
};
class cPatchGroupList {
public:
    tBezierGroup* getGroup(int index);
};
class cCourseData {
public:
    // Descriptive name. The assertion's jump is why GCC doesn't copy the loop's test to before the loop.
    int getNumNodes()
    {
        ASSERT(Header);
        return Header->NodesWide * Header->NodesWide;
    }
    tBezierWorldHeader* Header;
    char Unknown004[0x1C];
    tBezierMaterial* Materials; // 0x20
    char Unknown024[0x2C];
    cPatchGroupList Unknown050; // the groups in view
};
extern cCourseData gCourseData;
extern const int D_002B7790[4]; // the tesselation of each level of detail: 4, 4, 6, 8

// Descriptive name: math/matrix.h's transform, written one component at a time.
static inline t4Vector transformBack(const t4Matrix& m, const t4Vector& v)
{
    t4Vector result;
    result.Vector.X = v.Vector.X * m.Rows[0].Vector.X + v.Vector.Y * m.Rows[0].Vector.Y +
                      v.Vector.Z * m.Rows[0].Vector.Z + v.Vector.W * m.Rows[0].Vector.W;
    result.Vector.Y = v.Vector.X * m.Rows[1].Vector.X + v.Vector.Y * m.Rows[1].Vector.Y +
                      v.Vector.Z * m.Rows[1].Vector.Z + v.Vector.W * m.Rows[1].Vector.W;
    result.Vector.Z = v.Vector.X * m.Rows[2].Vector.X + v.Vector.Y * m.Rows[2].Vector.Y +
                      v.Vector.Z * m.Rows[2].Vector.Z + v.Vector.W * m.Rows[2].Vector.W;
    result.Vector.W = v.Vector.X * m.Rows[3].Vector.X + v.Vector.Y * m.Rows[3].Vector.Y +
                      v.Vector.Z * m.Rows[3].Vector.Z + v.Vector.W * m.Rows[3].Vector.W;
    return result;
}

// The levels of detail: 1 for the nearest patches to 3 for the farthest.
#define PATCH_DISTANCE(result, corner) \
    dx = eye.Vector.X - (corner)[0]; \
    dy = eye.Vector.Y - (corner)[1]; \
    dz = eye.Vector.Z - (corner)[2]; \
    result = dx * dx + dy * dy + dz * dz

#define PATCH_CLAMP(level) \
    if (level < nearest) { \
        level = 1.0f; \
    } else if (level > farthest) { \
        level = 3.0f; \
    }

// 98.66%: retail jumps to the node loop's test where ours has a copy of it before the loop; three registers
// Goes through the groups in view and puts each patch in view on the list of its tesselation: one of the three whole
// ones, or the mixed one where its four edges differ.
void drawPatchesInView(cCourseData* course)
{
    cPS2BezierMan* man = *reinterpret_cast<cPS2BezierMan**>(reinterpret_cast<char*>(&gApplication) + 0x6D8);
    int lightMaps = man->mLmapStart;

    float nearest = 1.0f;
    float farthest = 3.0f;
    float slope = -1.0f / 216000000.0f;
    float offset = 37.0f / 12.0f;

    // The eye's position: the view matrix's translation, turned back.
    t4Vector eye;
    eye = -getMatrixPosition(gGraphicsMan.CurrentView->matrix());
    eye = transformBack(gGraphicsMan.CurrentView->matrix(), eye);
    eye.Vector.W = 1.0f;

    man->func_001D6508();
    man->ClearPatches();

    for (int g = 0; g < 0xA2; g++) {
        tBezierGroup* group = course->Unknown050.getGroup(g);
        if (!group) {
            break;
        }
        if (!group->InView) {
            continue;
        }
        for (int n = 0; n < course->getNumNodes(); n++) {
            tBezierNode* node = &group->Nodes[n];
            if (!node->NumPatches) {
                continue;
            }
            unsigned int bit = 1 << n;
            if (!(group->NodesInView & bit)) {
                continue;
            }
            tBezierRef* refs = group->Refs + node->FirstPatch;
            long count = node->NumPatches;
            for (long p = 0; p < count; p++) {
                tPatchRecord* patch = &group->Patches[refs[static_cast<int>(p)].Index];
                int clip = gPS2GraphicsMan.ClipBoxToView(patch->m_fvMin, patch->m_fvMax);
                if (clip == 1) {
                    continue;
                }
                if (clip == 2) {
                    clip = gPS2GraphicsMan.ClipBoxToGuardBand(patch->m_fvMin, patch->m_fvMax);
                }
                ASSERT(static_cast<unsigned int>(man->mNumPatches) < 0x800);
                tPatchEntry* entry = &man->mPatchPool[man->mNumPatches++];
                tBezierMaterial* material = &gCourseData.Materials[patch->Unknown1B0];
                if (!clip) {
                    entry->Flag = 0;
                } else {
                    entry->Flag = 3;
                }
                float dx, dy, dz;
                float d0, d1, d2, d3;
                PATCH_DISTANCE(d0, patch->Unknown150[0]);
                PATCH_DISTANCE(d1, patch->Unknown150[1]);
                PATCH_DISTANCE(d2, patch->Unknown150[2]);
                PATCH_DISTANCE(d3, patch->Unknown150[3]);
                entry->Cache = material->Texture;
                entry->Patch = patch;
                entry->Cache2 = patch->Unknown1B4 + lightMaps;
                float level0 = offset + slope * (d0 + d1);
                float level1 = offset + slope * (d2 + d3);
                float level2 = offset + slope * (d0 + d2);
                float level3 = offset + slope * (d1 + d3);
                PATCH_CLAMP(level0);
                PATCH_CLAMP(level1);
                PATCH_CLAMP(level2);
                PATCH_CLAMP(level3);
                int edge0 = EA::Math::floatToInt(level0);
                int edge1 = EA::Math::floatToInt(level1);
                int edge2 = EA::Math::floatToInt(level2);
                int edge3 = EA::Math::floatToInt(level3);
                if (edge0 == edge1 && edge1 == edge2 && edge2 == edge3) {
                    switch (edge3) {
                    case 1:
                        entry->Next = man->m4x4Patches;
                        man->mNum4x4Patches++;
                        entry->Type = PATCHLIST_4X4;
                        man->m4x4Patches = entry;
                        break;
                    case 2:
                        entry->Next = man->m6x6Patches;
                        man->mNum6x6Patches++;
                        entry->Type = PATCHLIST_6X6;
                        man->m6x6Patches = entry;
                        break;
                    case 3:
                        entry->Next = man->m8x8Patches;
                        entry->Type = PATCHLIST_8X8;
                        man->m8x8Patches = entry;
                        man->mNum8x8Patches++;
                        break;
                    default:
                        ASSERT(0);
                        break;
                    }
                } else {
                    entry->Lod[0] = D_002B7790[edge0];
                    entry->Lod[1] = D_002B7790[edge1];
                    entry->Lod[2] = D_002B7790[edge2];
                    entry->Lod[3] = D_002B7790[edge3];
                    entry->Type = PATCHLIST_MIXED;
                    entry->Next = man->mMixedPatches;
                    man->mMixedPatches = entry;
                    man->mNumMixedPatches++;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", __13cPS2BezierMan);
#ifdef SKIP_ASM
cPS2BezierMan::cPS2BezierMan()
{
    Unknown24 = 0;
    Unknown20 = 0;
    mLmapStart = 0;
    LightMapSize = 16.0f;
    InitPatchPool();
    TableMemory = 0;
}
#endif

INCLUDE_ASM("render/ps2bezierman", _$_13cPS2BezierMan);
#ifdef SKIP_ASM
cPS2BezierMan::~cPS2BezierMan()
{
    PurgePatchPool();
    PurgeTables();
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001D6508__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::func_001D6508()
{
}
#endif

INCLUDE_ASM("render/ps2bezierman", PurgeTables__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::PurgeTables()
{
    if (TableMemory) {
        delete[] reinterpret_cast<char*>(TableMemory);
        TableMemory = 0;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", InitTables__13cPS2BezierMani);
#ifdef SKIP_ASM
// Builds the constants of the patch programs, one block for each grid size (4, 6, 8 and the mixed one): the powers of
// the parameter (FillBasisTable), then the lightmap coordinates of the grid's points.
void cPS2BezierMan::InitTables(int tesselation)
{
    ASSERT(tesselation >= 8 && tesselation <= 16);
    if (TableMemory) {
        delete[] reinterpret_cast<char*>(TableMemory);
        TableMemory = 0;
    }
    LightMapSize = tesselation;
    char* block = new ("BEZIER TABLES", 0) char[0xE00];
    TableMemory = block;
    float* table = reinterpret_cast<float*>(block);
    Tables[PATCHLIST_4X4] = reinterpret_cast<unsigned int>(block);
    block += 0x220;
    Tables[PATCHLIST_6X6] = reinterpret_cast<unsigned int>(block);
    block += 0x360;
    Tables[PATCHLIST_8X8] = reinterpret_cast<unsigned int>(block);
    block += 0x520;
    Tables[PATCHLIST_MIXED] = reinterpret_cast<unsigned int>(block);
    float* p;
    float step;
    float s;
    int j;
    int i;
    FillBasisTable(table);
    p = table;
    step = LightMapSize * (1.0f / 128.0f) * (1.0f / 3.0f);
    s = 0.0f;
    for (i = 0; i < 4; i++) {
        float t = 0.0f;
        for (j = 0; j < 4; j++) {
            *p++ = s;
            *p++ = t;
            *p++ = 1.0f;
            *p++ = 1.0f;
            t += step;
        }
        s += step;
    }
    table = reinterpret_cast<float*>(Tables[PATCHLIST_6X6]);
    FillBasisTable(table);
    p = table;
    step = LightMapSize * (1.0f / 128.0f) * (1.0f / 5.0f);
    s = 0.0f;
    for (i = 0; i < 6; i++) {
        float t = 0.0f;
        for (j = 0; j < 6; j++) {
            *p++ = s;
            *p++ = t;
            *p++ = 1.0f;
            *p++ = 1.0f;
            t += step;
        }
        s += step;
    }
    table = reinterpret_cast<float*>(Tables[PATCHLIST_8X8]);
    FillBasisTable(table);
    p = table;
    step = LightMapSize * (1.0f / 128.0f) * (1.0f / 7.0f);
    s = 0.0f;
    for (i = 0; i < 8; i++) {
        float t = 0.0f;
        for (j = 0; j < 8; j++) {
            *p++ = s;
            *p++ = t;
            *p++ = 1.0f;
            *p++ = 1.0f;
            t += step;
        }
        s += step;
    }
    table = reinterpret_cast<float*>(Tables[PATCHLIST_MIXED]);
    FillBasisTable(table);
    p = table;
    step = LightMapSize * (1.0f / 128.0f) * (1.0f / 7.0f);
    s = step;
    for (i = 0; i < 6; i++) {
        float t = step;
        for (j = 0; j < 6; j++) {
            *p++ = s;
            *p++ = t;
            *p++ = 1.0f;
            *p++ = 1.0f;
            t += step;
        }
        s += step;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", FillBasisTable__13cPS2BezierManRPf);
#ifdef SKIP_ASM
void cPS2BezierMan::FillBasisTable(float*& table)
{
    float* p = table;
    float step = 1.0f / 7.0f;
    float t = 0.0f;
    int i;
    for (i = 0; i < 8; i++) {
        float t2 = t * t;
        *p++ = t2 * t;
        *p++ = t2;
        *p++ = t;
        *p++ = 1.0f;
        t += step;
    }
    step = 1.0f / 5.0f;
    t = 0.0f;
    for (i = 0; i < 6; i++) {
        float t2 = t * t;
        *p++ = t2 * t;
        *p++ = t2;
        *p++ = t;
        *p++ = 1.0f;
        t += step;
    }
    step = 1.0f / 3.0f;
    t = 0.0f;
    for (i = 0; i < 4; i++) {
        float t2 = t * t;
        *p++ = t2 * t;
        *p++ = t2;
        *p++ = t;
        *p++ = 1.0f;
        t += step;
    }
    table += 0x48;
}
#endif

INCLUDE_ASM("render/ps2bezierman", InitPatchPool__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::InitPatchPool()
{
    mPatchPool = new ("REND PATCH", 0) tPatchEntry[2048];
    ClearPatches();
}
#endif

INCLUDE_ASM("render/ps2bezierman", PurgePatchPool__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::PurgePatchPool()
{
    if (mPatchPool) {
        delete[] mPatchPool;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", ClearPatches__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::ClearPatches()
{
    mNumPatches = 0;
    mNum4x4Patches = 0;
    mNum6x6Patches = 0;
    mNum8x8Patches = 0;
    mNumMixedPatches = 0;
    m4x4Patches = 0;
    m6x6Patches = 0;
    m8x8Patches = 0;
    mMixedPatches = 0;
    mNumQueued = 0;
}
#endif

INCLUDE_ASM("render/ps2bezierman", QueueProjectiveTexture__13cPS2BezierManPC8t4VectorPC11tDrawMatrixT2if);
#ifdef SKIP_ASM
void cPS2BezierMan::QueueProjectiveTexture(const t4Vector* vector, const tDrawMatrix* first, const tDrawMatrix* second,
                                  int index, float value)
{
    ASSERT(static_cast<unsigned int>(mNumQueued) < 8);
    mQueued[mNumQueued].Vector = *vector;
    mQueued[mNumQueued].First = *first;
    mQueued[mNumQueued].Second = *second;
    mQueued[mNumQueued].Value = value;
    mQueued[mNumQueued].Index = index;
    mNumQueued++;
}
#endif

INCLUDE_ASM("render/ps2bezierman", DrawPatches__13cPS2BezierMan);
#ifdef SKIP_ASM
// Draws the four lists, the mixed one with each patch's levels of detail.
void cPS2BezierMan::DrawPatches()
{
    int i;
    unsigned short texture;
    unsigned short lightMap;
    cPS2DrawStateMan* world = gPS2GraphicsMan.mDrawStateMan;
    unsigned long*& vifPtr = gPS2GraphicsMan.VifPtr;
    mLists[PATCHLIST_4X4].NumPatches = mNum4x4Patches;
    mLists[PATCHLIST_4X4].Patches = m4x4Patches;
    mLists[PATCHLIST_4X4].Command = 3;
    mLists[PATCHLIST_4X4].Programs = kPatch4x4Programs;
    mLists[PATCHLIST_6X6].NumPatches = mNum6x6Patches;
    mLists[PATCHLIST_6X6].Patches = m6x6Patches;
    mLists[PATCHLIST_6X6].Command = 2;
    mLists[PATCHLIST_6X6].Programs = kPatch6x6Programs;
    mLists[PATCHLIST_8X8].NumPatches = mNum8x8Patches;
    mLists[PATCHLIST_8X8].Patches = m8x8Patches;
    mLists[PATCHLIST_8X8].Command = 1;
    mLists[PATCHLIST_8X8].Programs = kPatch8x8Programs;
    mLists[PATCHLIST_MIXED].NumPatches = mNumMixedPatches;
    mLists[PATCHLIST_MIXED].Patches = mMixedPatches;
    mLists[PATCHLIST_MIXED].Command = 4;
    mLists[PATCHLIST_MIXED].Programs = kPatchMixedPrograms;
    int program;
    unsigned long* packet;
    texture = 0xFFFF;
    lightMap = 0xFFFF;
    gGraphicsMan.SetPixelTest(1, 0, 0.08f);
    drawQueued();
    gPS2GraphicsMan.SetBlendMode(3, 1);
    gPS2GraphicsMan.SetBlendMode(6, 2);
    gPS2GraphicsMan.SetTextureClamp(0, 1);
    gPS2GraphicsMan.SetTextureClamp(1, 2);
    for (i = 0; i < PATCHLIST_MIXED; i++) {
        tPatchList* list = &mLists[i];
        if (list->NumPatches) {
            gPS2GraphicsMan.SetVu1Program(list->Command, 0);
            for (tPatchEntry* entry = list->Patches; entry; entry = entry->Next) {
                program = entry->Flag + 1;
                if (entry->Cache != texture) {
                    gPS2GraphicsMan.SetTexture(entry->Cache, 1);
                    texture = entry->Cache;
                }
                if (entry->Cache2 != lightMap) {
                    gPS2GraphicsMan.SetTexture(entry->Cache2, 2);
                    lightMap = entry->Cache2;
                }
                packet = vifPtr;
                packet[0] = 0x10000001;
                packet[1] = 0;
                packet[2] = 0;
                packet[3] = 0x6C15800000000000;
                writePatch(packet, 4, entry, list, program);
                vifPtr = packet + 18;
                world->AddDMA(packet, packet + 16, 0);
            }
        }
    }
    tPatchList* list = &mLists[PATCHLIST_MIXED];
    if (list->NumPatches) {
        gPS2GraphicsMan.SetVu1Program(list->Command, 0);
        for (tPatchEntry* entry = list->Patches; entry; entry = entry->Next) {
            program = entry->Flag + 1;
            if (entry->Cache != texture) {
                gPS2GraphicsMan.SetTexture(entry->Cache, 1);
                texture = entry->Cache;
            }
            if (entry->Cache2 != lightMap) {
                gPS2GraphicsMan.SetTexture(entry->Cache2, 2);
                lightMap = entry->Cache2;
            }
            packet = vifPtr;
            packet[0] = 0x10000002;
            packet[1] = 0;
            packet[2] = 0;
            packet[3] = 0x6C16800000000000;
            vifPtr = packet + 4;
            writeLods(packet, 4, entry);
            writePatch(packet, 6, entry, list, program);
            vifPtr = packet + 20;
            world->AddDMA(packet, packet + 18, 0);
        }
    }
    gGraphicsMan.SetPixelTest(0, 2, 0.08f);
    gPS2GraphicsMan.SetTextureClamp(0, 2);
    gPS2GraphicsMan.SetVu1Program(0, 0);
}
#endif

INCLUDE_ASM("render/ps2bezierman", drawQueued__13cPS2BezierMan);
#ifdef SKIP_ASM
// Draws the patches that the queued entries' boxes fall on, a second pass for each entry over the patch, and takes them
// off their lists.
void cPS2BezierMan::drawQueued()
{
    tPatchEntry* entry = 0;
    tPatchEntry* previous = 0;
    int hits[8];
    int numHits = 0;
    int i = 0;
    int j = 0;
    unsigned long* end = 0;
    unsigned long* packet = 0;
    unsigned long* p = 0;
    unsigned short texture = 0;
    unsigned short lightMap = 0;
    cPS2DrawStateMan* world = gPS2GraphicsMan.mDrawStateMan;
    unsigned long*& vifPtr = gPS2GraphicsMan.VifPtr;
    ASSERT(this); // with the values the locals start with, this gives two of them retail's places on the stack
    if (mNumQueued == 0) {
        return;
    }
    texture = 0xFFFF;
    gPS2GraphicsMan.SetBlendMode(3, 1);
    lightMap = 0xFFFF;
    gPS2GraphicsMan.SetTextureClamp(0, 1);
    gPS2GraphicsMan.SetTextureClamp(1, 2);
    for (i = 0; i < 3; i++) {
        tPatchList* list = &mLists[i];
        if (list->NumPatches) {
            gPS2GraphicsMan.SetVu1Program(list->Command, 0);
            previous = 0;
            for (entry = list->Patches; entry; entry = entry->Next) {
                numHits = 0;
                for (j = 0; j < mNumQueued; j++) {
                    if (gPS2GraphicsMan.ClipBoundBox(entry->Patch->m_fvMin, entry->Patch->m_fvMax,
                                                 mQueued[j].First) != 1) {
                        hits[numHits++] = j;
                    }
                }
                if (numHits > 0) {
                    int program = entry->Flag + 1;
                    if (entry->Cache != texture) {
                        gPS2GraphicsMan.SetTexture(entry->Cache, 1);
                        texture = entry->Cache;
                    }
                    if (entry->Cache2 != lightMap) {
                        gPS2GraphicsMan.SetTexture(entry->Cache2, 2);
                        lightMap = entry->Cache2;
                    }
                    packet = vifPtr;
                    p = packet;
                    *p++ = 0x10000001;
                    *p++ = 0;
                    *p++ = 0;
                    *p++ = 0x6C15800000000000;
                    appendPatch(p, entry, list, program);
                    end = p;
                    vifPtr = p + 2;
                    gPS2GraphicsMan.SetBlendMode(6, 2);
                    world->AddDMA(packet, end, 0);
                    gPS2GraphicsMan.SetBlendMode(7, 2);
                    int second = entry->Flag + 2;
                    for (j = 0; j < numHits; j++) {
                        packet = vifPtr;
                        p = packet;
                        *p++ = 0x10000009;
                        *p++ = 0;
                        *p++ = 0;
                        *p++ = 0x6C04800000000000;
                        const tQueuedEntry* queued = &mQueued[hits[j]];
                        appendQueuedMatrix(p, queued);
                        *p++ = 0x1000000000000000;
                        *p++ = 0x5000000200000000;
                        *p++ = 0x1000000000008001;
                        *p++ = 0xE;
                        *p++ = 5;
                        *p++ = 9;
                        *p++ = static_cast<unsigned long>(list->Programs[second] | 0x15000000) << 32;
                        *p++ = 0;
                        end = p;
                        vifPtr = p + 2;
                        if (mQueued[hits[j]].Index != lightMap) {
                            gPS2GraphicsMan.SetTexture(mQueued[hits[j]].Index, 2);
                            lightMap = static_cast<unsigned short>(mQueued[hits[j]].Index);
                        }
                        world->AddDMA(packet, end, 1);
                    }
                    list->NumPatches--;
                    if (entry == list->Patches) {
                        list->Patches = entry->Next;
                    } else {
                        previous->Next = entry->Next;
                    }
                } else {
                    previous = entry;
                }
            }
        }
    }
    tPatchList* list = &mLists[3];
    if (list->NumPatches) {
        gPS2GraphicsMan.SetVu1Program(list->Command, 0);
        previous = 0;
        for (entry = list->Patches; entry; entry = entry->Next) {
            numHits = 0;
            for (j = 0; j < mNumQueued; j++) {
                if (gPS2GraphicsMan.ClipBoundBox(entry->Patch->m_fvMin, entry->Patch->m_fvMax,
                                             mQueued[j].First) != 1) {
                    hits[numHits++] = j;
                }
            }
            if (numHits > 0) {
                int program = entry->Flag + 1;
                if (entry->Cache != texture) {
                    gPS2GraphicsMan.SetTexture(entry->Cache, 1);
                    texture = entry->Cache;
                }
                if (entry->Cache2 != lightMap) {
                    gPS2GraphicsMan.SetTexture(entry->Cache2, 2);
                    lightMap = entry->Cache2;
                }
                packet = vifPtr;
                p = packet;
                *p++ = 0x10000002;
                *p++ = 0;
                *p++ = 0;
                *p++ = 0x6C16800000000000;
                p += 2; vifPtr = packet + 4;
                writeLods(packet, 4, entry);
                appendPatch(p, entry, list, program);
                end = p;
                vifPtr = p + 2;
                gPS2GraphicsMan.SetBlendMode(6, 2);
                world->AddDMA(packet, end, 0);
                gPS2GraphicsMan.SetBlendMode(7, 2);
                int second = entry->Flag + 2;
                for (j = 0; j < numHits; j++) {
                    packet = vifPtr;
                    p = packet;
                    *p++ = 0x1000000A;
                    *p++ = 0;
                    *p++ = 0;
                    *p++ = 0x6C05800000000000;
                    p += 2; vifPtr = packet + 4;
                    writeLods(packet, 4, entry);
                    const tQueuedEntry* queued = &mQueued[hits[j]];
                    appendQueuedMatrix(p, queued);
                    *p++ = 0x1000000000000000;
                    *p++ = 0x5000000200000000;
                    *p++ = 0x1000000000008001;
                    *p++ = 0xE;
                    *p++ = 5;
                    *p++ = 9;
                    *p++ = static_cast<unsigned long>(list->Programs[second] | 0x15000000) << 32;
                    *p++ = 0x1000000000000000;
                    unsigned long* passEnd = p;
                    vifPtr = p + 2;
                    if (mQueued[hits[j]].Index != lightMap) {
                        gPS2GraphicsMan.SetTexture(mQueued[hits[j]].Index, 2);
                        lightMap = static_cast<unsigned short>(mQueued[hits[j]].Index);
                    }
                    world->AddDMA(packet, passEnd, 1);
                }
                list->NumPatches--;
                if (entry == list->Patches) {
                    list->Patches = entry->Next;
                } else {
                    previous->Next = entry->Next;
                }
            } else {
                previous = entry;
            }
        }
    }
    gPS2GraphicsMan.SetTextureClamp(0, 2);
    gPS2GraphicsMan.SetVu1Program(0, 0);
}
#endif

INCLUDE_ASM("render/ps2bezierman", _GLOBAL_$I$drawPatchesInView__FP11cCourseData);

INCLUDE_ASM("render/ps2bezierman", bezierManSetPixelTest__12cGraphicsManiif);
#ifdef SKIP_ASM
// This file's copy of the inline function that passes SetPixelTest on to the draw state.
void cGraphicsMan::bezierManSetPixelTest(int value, int value2, float f)
{
    gPS2GraphicsMan.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("render/ps2bezierman", bezierManScaleVector__FRC8t4Vectorf);
#ifdef SKIP_ASM
// This file's out-of-line copy of operator*(const t4Vector&, float) (math/vector.h).
t4Vector bezierManScaleVector(const t4Vector& a, float scale)
{
    return a * scale;
}
#endif

INCLUDE_ASM("render/ps2bezierman", bezierManFreeBlock__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more: the block goes back to the pool it lies in.
void bezierManFreeBlock(void* block)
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

INCLUDE_ASM("render/ps2bezierman", bezierManFreeArray__FPv);
#ifdef SKIP_ASM
void bezierManFreeArray(void* block)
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

#ifdef SKIP_ASM
const int D_002B7790[4] = { 4, 4, 6, 8 };
#endif
