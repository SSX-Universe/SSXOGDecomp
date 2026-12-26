// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), changed to this game's
// layout from its own assembly (render/ps2bezierman). Member names with a prefix are Tricky's; Unknown<offset>
// members are this game's offsets.
#ifndef RENDER_PS2BEZIERMAN_H
#define RENDER_PS2BEZIERMAN_H

#include "common.h"
#include "math/vector.h"
#include "intersect/aifwddiff.h" // tPatchRecord
#include "render/graphicsman.h" // tDrawMatrix

// Descriptive names: how many patches a frame can have, and how many textures QueueProjectiveTexture can keep.
#define MAX_PATCHES 2048
#define MAX_QUEUED_TEXTURES 8

// An entry of the queue at 0x40 (QueueProjectiveTexture's arguments).
struct tQueuedEntry {
    /* 0x00 */ t4Vector Vector;
    /* 0x10 */ tDrawMatrix First;
    /* 0x50 */ tDrawMatrix Second;
    /* 0x90 */ float Value;
    /* 0x94 */ int Index;
};

// Which list an entry is on (descriptive names).
enum ePatchList {
    PATCHLIST_4X4 = 0,
    PATCHLIST_6X6 = 1,
    PATCHLIST_8X8 = 2,
    PATCHLIST_MIXED = 3
};

// One 0x18-byte entry of the patch pool; the lists run through Next.
struct tPatchEntry {
    /* 0x00 */ ePatchList Type;
    /* 0x04 */ int Flag; // 3 for a patch that was clipped
    /* 0x08 */ unsigned char Lod[4];
    /* 0x0C */ unsigned short Cache;
    /* 0x0E */ unsigned short Cache2;
    /* 0x10 */ tPatchRecord* Patch;
    /* 0x14 */ tPatchEntry* Next;
};

// A list with what draws it (descriptive names).
struct tPatchList {
    /* 0x0 */ int NumPatches;
    /* 0x4 */ tPatchEntry* Patches;
    /* 0x8 */ int Command;
    /* 0xC */ const unsigned int* Programs; // the VU1 addresses its passes start
};

// The PS2 patch renderer (no virtual functions in this game). The application keeps it at 0x6D8.
class cPS2BezierMan {
public:
    cPS2BezierMan();
    ~cPS2BezierMan();
    void func_001D6508(); // does nothing
    void PurgeTables(); // frees the tables
    void InitTables(int tesselation); // builds the tables
    void FillBasisTable(float*& table);
    void InitPatchPool(); // allocates the patch pool and clears the lists
    void PurgePatchPool(); // frees the patch pool
    void ClearPatches();
    void QueueProjectiveTexture(const t4Vector* vector, const tDrawMatrix* first, const tDrawMatrix* second, int index,
                       float value);
    void DrawPatches();
    void drawQueued(); // draws the patches the queued entries fall on

    /* 0x000 */ char Unknown000[0x10];
    /* 0x010 */ float NearLOD; // descriptive names, from the debug menu's "Bezier Options"
    /* 0x014 */ float FarLOD;
    /* 0x018 */ float FarDist;
    /* 0x01C */ bool WireMode;
    /* 0x020 */ int Unknown20;
    /* 0x024 */ int HasLightMaps; // the course has them, from the texture mLmapStart on; nothing reads it. descriptive name
    /* 0x028 */ bool Tesselate;
    /* 0x02C */ float LightMapSize; // the tesselation
    /* 0x030 */ int mNumQueued;
    /* 0x040 */ tQueuedEntry mQueued[8];
    /* 0x540 */ void* TableMemory; // the tables
    /* 0x544 */ unsigned int Tables[4];
    /* 0x554 */ tPatchEntry* mPatchPool; // 0xC000 bytes
    /* 0x558 */ int mNumPatches;
    /* 0x55C */ int mNum4x4Patches;
    /* 0x560 */ tPatchEntry* m4x4Patches;
    /* 0x564 */ int mNum6x6Patches;
    /* 0x568 */ tPatchEntry* m6x6Patches;
    /* 0x56C */ int mNum8x8Patches;
    /* 0x570 */ tPatchEntry* m8x8Patches;
    /* 0x574 */ int mNumMixedPatches;
    /* 0x578 */ tPatchEntry* mMixedPatches;
    /* 0x57C */ tPatchList mLists[4]; // the lists above in the order of drawing
    /* 0x5BC */ int mLmapStart;
};

class cCourseData;
void renderPatches(cCourseData* course);

#endif /* RENDER_PS2BEZIERMAN_H */
