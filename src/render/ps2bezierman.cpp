#include "common.h"
#include "render/ps2bezierman.h"
#include "render/unknown295e90.h"
#include "math/eamath.h"
#include "realmem.h"

#ifdef SKIP_ASM
// A function of the unit at 0x1CF8B8 (render/bxps2tex): appends a DMA packet to a list.
extern "C" void func_001D39E8(void* list, unsigned long* start, unsigned long* end, int linked);

// Descriptive names: the entry points of the four patch microprograms, by their byte address in VU1 memory. Each
// program has its own labels: retail loads the address again for every table, where it is the same.
extern int Patch4x4_0[] asm("D_0"), Patch4x4_28[] asm("D_28"), Patch4x4_50[] asm("D_50");
extern int Patch4x4_68[] asm("D_68"), Patch4x4_80[] asm("D_80"), Patch4x4_E0[] asm("D_E0");
extern int Patch6x6_0[] asm("D_0"), Patch6x6_28[] asm("D_28"), Patch6x6_50[] asm("D_50");
extern int Patch6x6_68[] asm("D_68"), Patch6x6_80[] asm("D_80"), Patch6x6_E0[] asm("D_E0");
extern int Patch8x8_0[] asm("D_0"), Patch8x8_28[] asm("D_28"), Patch8x8_50[] asm("D_50");
extern int Patch8x8_68[] asm("D_68"), Patch8x8_80[] asm("D_80"), Patch8x8_E0[] asm("D_E0");
extern int PatchMixed_0[] asm("D_0"), PatchMixed_28[] asm("D_28"), PatchMixed_50[] asm("D_50");
extern int PatchMixed_68[] asm("D_68"), PatchMixed_80[] asm("D_80"), PatchMixed_180[] asm("D_180");
#define VU1_ADDRESS(label) (reinterpret_cast<unsigned int>(label) >> 3)
// The entry points as MSCAL takes them, one table for each list.
static unsigned int D_002CFBF8[6] = {
    VU1_ADDRESS(Patch4x4_50), VU1_ADDRESS(Patch4x4_0), VU1_ADDRESS(Patch4x4_80),
    VU1_ADDRESS(Patch4x4_68), VU1_ADDRESS(Patch4x4_28), VU1_ADDRESS(Patch4x4_E0)
};
static unsigned int D_002CFBE0[6] = {
    VU1_ADDRESS(Patch6x6_50), VU1_ADDRESS(Patch6x6_0), VU1_ADDRESS(Patch6x6_80),
    VU1_ADDRESS(Patch6x6_68), VU1_ADDRESS(Patch6x6_28), VU1_ADDRESS(Patch6x6_E0)
};
static unsigned int D_002CFBC8[6] = {
    VU1_ADDRESS(Patch8x8_50), VU1_ADDRESS(Patch8x8_0), VU1_ADDRESS(Patch8x8_80),
    VU1_ADDRESS(Patch8x8_68), VU1_ADDRESS(Patch8x8_28), VU1_ADDRESS(Patch8x8_E0)
};
static unsigned int D_002CFBB0[6] = {
    VU1_ADDRESS(PatchMixed_50), VU1_ADDRESS(PatchMixed_0), VU1_ADDRESS(PatchMixed_80),
    VU1_ADDRESS(PatchMixed_68), VU1_ADDRESS(PatchMixed_28), VU1_ADDRESS(PatchMixed_180)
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

// Descriptive name: a queued entry's second matrix.
static inline void writeQueuedMatrix(unsigned long* packet, int at, const tQueuedEntry* queued)
{
    packet[at] = reinterpret_cast<const unsigned long*>(&queued->Second)[0];
    packet[at + 1] = reinterpret_cast<const unsigned long*>(&queued->Second)[1];
    packet[at + 2] = reinterpret_cast<const unsigned long*>(&queued->Second)[2];
    packet[at + 3] = reinterpret_cast<const unsigned long*>(&queued->Second)[3];
    packet[at + 4] = reinterpret_cast<const unsigned long*>(&queued->Second)[4];
    packet[at + 5] = reinterpret_cast<const unsigned long*>(&queued->Second)[5];
    packet[at + 6] = reinterpret_cast<const unsigned long*>(&queued->Second)[6];
    packet[at + 7] = reinterpret_cast<const unsigned long*>(&queued->Second)[7];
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

INCLUDE_ASM("render/ps2bezierman", func_001D5D98);
// Not decompiled: goes through the course's groups in view and adds their patches to the lists (it may be a file of
// its own; 0x6A8 bytes, with AddPatch's choice of list in line).

INCLUDE_ASM("render/ps2bezierman", __13cPS2BezierMan);
#ifdef SKIP_ASM
cPS2BezierMan::cPS2BezierMan()
{
    Unknown24 = 0;
    Unknown20 = 0;
    mLmapStart = 0;
    Unknown2C = 16.0f;
    func_001D6918();
    Unknown540 = 0;
}
#endif

INCLUDE_ASM("render/ps2bezierman", _$_13cPS2BezierMan);
#ifdef SKIP_ASM
cPS2BezierMan::~cPS2BezierMan()
{
    func_001D6978();
    func_001D6510();
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001D6508__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::func_001D6508()
{
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001D6510__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::func_001D6510()
{
    if (Unknown540) {
        delete[] reinterpret_cast<char*>(Unknown540);
        Unknown540 = 0;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001D6548__13cPS2BezierMani);
#ifdef SKIP_ASM
// Builds the constants of the patch programs, one block for each grid size (4, 6, 8 and the mixed one): the powers of
// the parameter (func_001D6820), then the lightmap coordinates of the grid's points.
void cPS2BezierMan::func_001D6548(int tesselation)
{
    ASSERT(tesselation >= 8 && tesselation <= 16);
    if (Unknown540) {
        delete[] reinterpret_cast<char*>(Unknown540);
        Unknown540 = 0;
    }
    Unknown2C = tesselation;
    char* block = new ("BEZIER TABLES", 0) char[0xE00];
    Unknown540 = block;
    float* table = reinterpret_cast<float*>(block);
    Unknown544[0] = reinterpret_cast<unsigned int>(block);
    block += 0x220;
    Unknown544[1] = reinterpret_cast<unsigned int>(block);
    block += 0x360;
    Unknown544[2] = reinterpret_cast<unsigned int>(block);
    block += 0x520;
    Unknown544[3] = reinterpret_cast<unsigned int>(block);
    float* p;
    float step;
    float s;
    int j;
    int i;
    func_001D6820(table);
    p = table;
    step = Unknown2C * (1.0f / 128.0f) * (1.0f / 3.0f);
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
    table = reinterpret_cast<float*>(Unknown544[1]);
    func_001D6820(table);
    p = table;
    step = Unknown2C * (1.0f / 128.0f) * (1.0f / 5.0f);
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
    table = reinterpret_cast<float*>(Unknown544[2]);
    func_001D6820(table);
    p = table;
    step = Unknown2C * (1.0f / 128.0f) * (1.0f / 7.0f);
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
    table = reinterpret_cast<float*>(Unknown544[3]);
    func_001D6820(table);
    p = table;
    step = Unknown2C * (1.0f / 128.0f) * (1.0f / 7.0f);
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

INCLUDE_ASM("render/ps2bezierman", func_001D6820__13cPS2BezierManRPf);
#ifdef SKIP_ASM
void cPS2BezierMan::func_001D6820(float*& table)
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

INCLUDE_ASM("render/ps2bezierman", func_001D6918__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::func_001D6918()
{
    mPatchPool = new ("REND PATCH", 0) tPatchEntry[2048];
    ClearPatches();
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001D6978__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::func_001D6978()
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

INCLUDE_ASM("render/ps2bezierman", func_001D69C8__13cPS2BezierManPC8t4VectorPC11tDrawMatrixT2if);
#ifdef SKIP_ASM
void cPS2BezierMan::func_001D69C8(const t4Vector* vector, const tDrawMatrix* first, const tDrawMatrix* second,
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
// 98.0%: the texture ids are compared in another register before being passed, and the list countdown uses another
#ifdef SKIP_ASM
// Draws the four lists, the mixed one with each patch's levels of detail.
void cPS2BezierMan::DrawPatches()
{
    int i;
    int texture;
    int lightMap;
    void* world = D_002913B0.Unknown08;
    unsigned long*& vifPtr = D_002913B0.VifPtr;
    mLists[0].NumPatches = mNum4x4Patches;
    mLists[0].Patches = m4x4Patches;
    mLists[0].Command = 3;
    mLists[0].Programs = D_002CFBF8;
    mLists[1].NumPatches = mNum6x6Patches;
    mLists[1].Patches = m6x6Patches;
    mLists[1].Command = 2;
    mLists[1].Programs = D_002CFBE0;
    mLists[2].NumPatches = mNum8x8Patches;
    mLists[2].Patches = m8x8Patches;
    mLists[2].Command = 1;
    mLists[2].Programs = D_002CFBC8;
    mLists[3].NumPatches = mNumMixedPatches;
    mLists[3].Patches = mMixedPatches;
    mLists[3].Command = 4;
    mLists[3].Programs = D_002CFBB0;
    int program;
    unsigned long* packet;
    texture = 0xFFFF;
    lightMap = 0xFFFF;
    D_00295E90.func_0011ED28(1, 0, 0.08f);
    func_001D7030();
    D_002913B0.func_001C5148(3, 1);
    D_002913B0.func_001C5148(6, 2);
    D_002913B0.func_001C5198(0, 1);
    D_002913B0.func_001C5198(1, 2);
    for (i = 0; i < 3; i++) {
        tPatchList* list = &mLists[i];
        if (list->NumPatches) {
            D_002913B0.func_001CB238(list->Command, 0);
            for (tPatchEntry* entry = list->Patches; entry; entry = entry->Next) {
                program = entry->Flag + 1;
                int cache = entry->Cache;
                if (cache != texture) {
                    D_002913B0.func_001C5048(cache, 1);
                    texture = entry->Cache;
                }
                int cache2 = entry->Cache2;
                if (cache2 != lightMap) {
                    D_002913B0.func_001C5048(cache2, 2);
                    lightMap = entry->Cache2;
                }
                packet = vifPtr;
                packet[0] = 0x10000001;
                packet[1] = 0;
                packet[2] = 0;
                packet[3] = 0x6C15800000000000;
                writePatch(packet, 4, entry, list, program);
                vifPtr = packet + 18;
                func_001D39E8(world, packet, packet + 16, 0);
            }
        }
    }
    tPatchList* list = &mLists[3];
    if (list->NumPatches) {
        D_002913B0.func_001CB238(list->Command, 0);
        for (tPatchEntry* entry = list->Patches; entry; entry = entry->Next) {
            program = entry->Flag + 1;
            int cache = entry->Cache;
            if (cache != texture) {
                D_002913B0.func_001C5048(cache, 1);
                texture = entry->Cache;
            }
            int cache2 = entry->Cache2;
            if (cache2 != lightMap) {
                D_002913B0.func_001C5048(cache2, 2);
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
            func_001D39E8(world, packet, packet + 18, 0);
        }
    }
    D_00295E90.func_0011ED28(0, 2, 0.08f);
    D_002913B0.func_001C5198(0, 2);
    D_002913B0.func_001CB238(0, 0);
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001D7030__13cPS2BezierMan);
// 76.0%: the packet stores of the inlined patch writer are scheduled in another order, and register choices differ
#ifdef SKIP_ASM
// Draws the patches that the queued entries' boxes fall on, a second pass for each entry over the patch, and takes them
// off their lists.
void cPS2BezierMan::func_001D7030()
{
    tPatchEntry* entry;
    tPatchEntry* previous;
    int hits[8];
    int numHits;
    int j;
    int program;
    unsigned long* end;
    unsigned long* packet;
    int texture;
    int lightMap;
    void* world = D_002913B0.Unknown08;
    if (mNumQueued == 0) {
        return;
    }
    unsigned long*& vifPtr = D_002913B0.VifPtr;
    texture = 0xFFFF;
    D_002913B0.func_001C5148(3, 1);
    lightMap = 0xFFFF;
    D_002913B0.func_001C5198(0, 1);
    D_002913B0.func_001C5198(1, 2);
    for (int i = 0; i < 3; i++) {
        tPatchList* list = &mLists[i];
        if (list->NumPatches) {
            D_002913B0.func_001CB238(list->Command, 0);
            previous = 0;
            for (entry = list->Patches; entry; entry = entry->Next) {
                numHits = 0;
                for (j = 0; j < mNumQueued; j++) {
                    if (D_002913B0.func_001C5B68(entry->Patch->Unknown190, entry->Patch->Unknown1A0,
                                                 mQueued[j].First) != 1) {
                        hits[numHits++] = j;
                    }
                }
                if (numHits > 0) {
                    program = entry->Flag + 1;
                    int cache = entry->Cache;
                    if (cache != texture) {
                        D_002913B0.func_001C5048(cache, 1);
                        texture = entry->Cache;
                    }
                    int cache2 = entry->Cache2;
                    if (cache2 != lightMap) {
                        D_002913B0.func_001C5048(cache2, 2);
                        lightMap = entry->Cache2;
                    }
                    packet = vifPtr;
                    packet[0] = 0x10000001;
                    packet[1] = 0;
                    packet[2] = 0;
                    packet[3] = 0x6C15800000000000;
                    writePatch(packet, 4, entry, list, program);
                    vifPtr = packet + 18;
                    end = packet + 16;
                    D_002913B0.func_001C5148(6, 2);
                    func_001D39E8(world, packet, end, 0);
                    D_002913B0.func_001C5148(7, 2);
                    int second = entry->Flag + 2;
                    for (j = 0; j < numHits; j++) {
                        packet = vifPtr;
                        packet[0] = 0x10000009;
                        packet[1] = 0;
                        packet[2] = 0;
                        packet[3] = 0x6C04800000000000;
                        const tQueuedEntry* queued = &mQueued[hits[j]];
                        writeQueuedMatrix(packet, 4, queued);
                        packet[12] = 0x1000000000000000;
                        packet[13] = 0x5000000200000000;
                        packet[14] = 0x1000000000008001;
                        packet[15] = 0xE;
                        packet[16] = 5;
                        packet[17] = 9;
                        packet[18] = static_cast<unsigned long>(list->Programs[second] | 0x15000000) << 32;
                        packet[19] = 0;
                        vifPtr = packet + 22;
                        end = packet + 20;
                        if (mQueued[hits[j]].Index != lightMap) {
                            D_002913B0.func_001C5048(mQueued[hits[j]].Index, 2);
                            lightMap = static_cast<unsigned short>(mQueued[hits[j]].Index);
                        }
                        func_001D39E8(world, packet, end, 1);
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
        D_002913B0.func_001CB238(list->Command, 0);
        previous = 0;
        for (entry = list->Patches; entry; entry = entry->Next) {
            numHits = 0;
            for (j = 0; j < mNumQueued; j++) {
                if (D_002913B0.func_001C5B68(entry->Patch->Unknown190, entry->Patch->Unknown1A0,
                                             mQueued[j].First) != 1) {
                    hits[numHits++] = j;
                }
            }
            if (numHits > 0) {
                program = entry->Flag + 1;
                int cache = entry->Cache;
                if (cache != texture) {
                    D_002913B0.func_001C5048(cache, 1);
                    texture = entry->Cache;
                }
                int cache2 = entry->Cache2;
                if (cache2 != lightMap) {
                    D_002913B0.func_001C5048(cache2, 2);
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
                end = packet + 18;
                D_002913B0.func_001C5148(6, 2);
                func_001D39E8(world, packet, end, 0);
                D_002913B0.func_001C5148(7, 2);
                int second = entry->Flag + 2;
                for (j = 0; j < numHits; j++) {
                    packet = vifPtr;
                    packet[0] = 0x1000000A;
                    packet[1] = 0;
                    packet[2] = 0;
                    packet[3] = 0x6C05800000000000;
                    vifPtr = packet + 4;
                    writeLods(packet, 4, entry);
                    const tQueuedEntry* queued = &mQueued[hits[j]];
                    writeQueuedMatrix(packet, 6, queued);
                    packet[14] = 0x1000000000000000;
                    packet[15] = 0x5000000200000000;
                    packet[16] = 0x1000000000008001;
                    packet[17] = 0xE;
                    packet[18] = 5;
                    packet[19] = 9;
                    packet[20] = static_cast<unsigned long>(list->Programs[second] | 0x15000000) << 32;
                    packet[21] = 0x1000000000000000;
                    vifPtr = packet + 24;
                    unsigned long* passEnd = packet + 22;
                    if (mQueued[hits[j]].Index != lightMap) {
                        D_002913B0.func_001C5048(mQueued[hits[j]].Index, 2);
                        lightMap = static_cast<unsigned short>(mQueued[hits[j]].Index);
                    }
                    func_001D39E8(world, packet, passEnd, 1);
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
    D_002913B0.func_001C5198(0, 2);
    D_002913B0.func_001CB238(0, 0);
}
#endif

INCLUDE_ASM("render/ps2bezierman", _GLOBAL_$I$__13cPS2BezierMan);

INCLUDE_ASM("render/ps2bezierman", func_001D7BD8__14cUnknown295E90iif);
#ifdef SKIP_ASM
// This file's copy of the inline function that passes func_0011ED28 on to the draw state.
void cUnknown295E90::func_001D7BD8(int value, int value2, float f)
{
    D_002913B0.func_001C5238(value, value2, f, 1);
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001D7BE8__FRC8t4Vectorf);
#ifdef SKIP_ASM
// This file's out-of-line copy of operator*(const t4Vector&, float) (math/vector.h).
t4Vector func_001D7BE8(const t4Vector& a, float scale)
{
    return a * scale;
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001D7C18__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more: the block goes back to the pool it lies in.
void func_001D7C18(void* block)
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

INCLUDE_ASM("render/ps2bezierman", func_001D7C80__FPv);
#ifdef SKIP_ASM
void func_001D7C80(void* block)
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
