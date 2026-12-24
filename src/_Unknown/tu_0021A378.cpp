#include "common.h"
#include "bxassert.h"
#include "_Unknown/tu_00218FC0.h"
#include "filesys.h"
#include "realmem.h"
#include "string.h"
#include "object/railmannode.h" // tUVScrollModel, tWorldMaterial
#include "object/objunknown346488.h"

// A model loaded from an .mdr file and drawn as a world model is: the class is named in its allocation
// ("cMdrModel_128"); the file's name isn't known. SSX Tricky has no counterpart. The functions from 0x21A870 on are
// plain functions that turn a loaded file's offsets into pointers; they may be a file of their own (nothing marks
// a boundary).

extern "C" {
int func_0025B630(char* out, const char* format, ...); // libc's sprintf
}
int func_00223380(cObjUnknown346488* world, const char* name); // the first texture of a loaded .ssh
extern cObjUnknown346488 D_00299CC8;

// This game's graphics objects, as far as this file calls them (render/unknown295e90.h has the classes; it is not
// used here because object/railmannode.h, which has the model's types, comes with declarations of its own).
class cUnknown2913B0 {
public:
    void func_001CB238(int value, int value2);

    /* 0x00 */ char Unknown00[0x18];
};
extern cUnknown2913B0 D_002913B0;

class cUnknown295E90 {
public:
    void func_001BE6D8(tUVScrollModel* model, tWorldMaterial* materials, const tInstanceRecord* inst,
                       const t4Matrix* matrix, int arg, const t2Vector* offsets); // draws a world model

    /* 0x00 */ char Unknown00[0x10];
};
extern cUnknown295E90 D_00295E90;

// The types below are this file's view of an .mdr file (descriptive names). object/railmannode.h's tUVScrollModel
// and tUVScrollMesh are the same two structures as the nodes read them.

// One entry of a mesh's list. Size 0x8.
struct tMdrMeshEntry {
    /* 0x0 */ int Count; // of 0x20-byte records
    /* 0x4 */ int Data; // an offset in the file, then an address
};

// What a mesh's Unknown1C leads to.
struct tMdrMeshData {
    /* 0x00 */ char Unknown00[0x42];
    /* 0x42 */ short NumEntries;
    /* 0x44 */ int Entries; // an offset in the file, then the address of the tMdrMeshEntry list
};

struct tMdrMesh {
    /* 0x00 */ float Min[3]; // the mesh's box
    /* 0x0C */ float Max[3];
    /* 0x18 */ char Unknown18[4];
    /* 0x1C */ int Data; // an offset in the file (0xDEADBEEF for none), then the address of a tMdrMeshData or 0
    /* 0x20 */ char Unknown20[0x10];
    /* 0x30 */ unsigned long* Chain; // the mesh's DMA chain, on a 128-byte boundary after the mesh
    /* 0x34 */ int ChainEnd; // the chain's size, then the address of the tag added after it
    /* 0x38 */ int Unknown38; // the two addresses in the chain that stand for the VU1 microprograms
    /* 0x3C */ int Unknown3C;
};

struct tMdrModelFile {
    /* 0x00 */ int NumMeshes;
    /* 0x04 */ char Unknown04[4];
    /* 0x08 */ int Trailer; // the offset of what follows the meshes: a word, the material count and the materials
    /* 0x0C */ char Unknown0C[0x18];
    /* 0x24 */ tMdrMesh* Meshes[1]; // NumMeshes of them; offsets in the file, then addresses
};

int* func_0021A870(tMdrModelFile* file);
int func_0021A950(tMdrMesh* mesh);
void func_0021A998(tMdrMesh* mesh);
int func_0021AA08(tMdrMeshData* data);

// Size 0x30.
class cMdrModel {
public:
    cMdrModel();
    void func_0021A398(const char* name, int hasTextures, const char* textureName); // loads <name>.mdr
    void func_0021A560(const void* data, int size); // makes it from a file in memory
    void func_0021A658(); // widens the box to hold every mesh
    void func_0021A718(); // frees it
    void func_0021A758(const tInstanceRecord* inst, const t4Matrix* matrix);
    void func_0021A7E8(const tInstanceRecord* inst, const t4Matrix* matrix);

    /* 0x00 */ char* Block; // what was allocated
    /* 0x04 */ tMdrModelFile* File; // the file, on a 128-byte boundary in the block
    /* 0x08 */ tWorldMaterial* Materials;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10; // the word before the material count
    /* 0x14 */ int NumMaterials;
    /* 0x18 */ float Min[3];
    /* 0x24 */ float Max[3];
};

INCLUDE_ASM("_Unknown/tu_0021A378", __9cMdrModel);
#ifdef SKIP_ASM
cMdrModel::cMdrModel()
{
    Block = 0;
    File = 0;
    Materials = 0;
    Unknown0C = 0;
    Unknown10 = 0;
    NumMaterials = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021A378", func_0021A398__9cMdrModelPCciT1);
#ifdef SKIP_ASM
// 93.9%: the same instructions; the prologue's saves of $ra, $s2 and $s0 and the first call's third argument are
// scheduled in another order (retail has the argument in the call's delay slot, here a save is there).
void cMdrModel::func_0021A398(const char* name, int hasTextures, const char* textureName)
{
    char path[256];

    func_0025B630(path, "%s.mdr", name);
    func_002368E8(path);
    int size = func_002370D0(path);
    if (size == 0) {
        size = func_00236908(path);
    }
    char* block = new ("MDR memory 128 align", 0) char[size + 0x7F];
    Block = block;
    File = reinterpret_cast<tMdrModelFile*>(reinterpret_cast<int>(block + 0x7F) & ~0x7F);
    func_00237148(path, File, 0);
    int* trailer = func_0021A870(File);
    Unknown10 = *trailer++;
    NumMaterials = *trailer++;
    if (NumMaterials != 0) {
        Materials = reinterpret_cast<tWorldMaterial*>(trailer);
    }
    if (hasTextures) {
        if (textureName != 0) {
            func_0025B630(path, "%s.ssh", textureName);
        } else {
            func_0025B630(path, "%s.ssh", name);
        }
        int first = func_00223380(&D_00299CC8, path);
        for (int i = 0; i < NumMaterials; i++) {
            Materials[i].Texture += first;
        }
    } else {
        for (int i = 0; i < NumMaterials; i++) {
            Materials[i].Texture = 0;
        }
    }
    func_0021A658();
}
#endif

INCLUDE_ASM("_Unknown/tu_0021A378", func_0021A560__9cMdrModelPCvi);
#ifdef SKIP_ASM
void cMdrModel::func_0021A560(const void* data, int size)
{
    char* block = new ("cMdrModel_128", 0) char[size + 0x7F];
    Block = block;
    File = reinterpret_cast<tMdrModelFile*>(reinterpret_cast<int>(block + 0x7F) & ~0x7F);
    MEM_copy(File, data, size);
    int* trailer = func_0021A870(File);
    Unknown10 = *trailer++;
    NumMaterials = *trailer++;
    if (NumMaterials != 0) {
        Materials = reinterpret_cast<tWorldMaterial*>(trailer);
        for (int i = 0; i < NumMaterials; i++) {
            Materials[i].Texture = 0;
        }
    }
    func_0021A658();
}
#endif

INCLUDE_ASM("_Unknown/tu_0021A378", func_0021A658__9cMdrModel);
#ifdef SKIP_ASM
void cMdrModel::func_0021A658()
{
    int numMeshes = File->NumMeshes;
    tMdrMesh** meshes = File->Meshes;
    for (int i = 0; i < numMeshes; i++, meshes++) {
        tMdrMesh* mesh = *meshes;
        if (mesh->Min[0] < Min[0]) {
            Min[0] = mesh->Min[0];
        }
        if (mesh->Min[1] < Min[1]) {
            Min[1] = mesh->Min[1];
        }
        if (mesh->Min[2] < Min[2]) {
            Min[2] = mesh->Min[2];
        }
        if (mesh->Max[0] > Max[0]) {
            Max[0] = mesh->Max[0];
        }
        if (mesh->Max[1] > Max[1]) {
            Max[1] = mesh->Max[1];
        }
        if (mesh->Max[2] > Max[2]) {
            Max[2] = mesh->Max[2];
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0021A378", func_0021A718__9cMdrModel);
#ifdef SKIP_ASM
void cMdrModel::func_0021A718()
{
    ASSERT(File != 0);
    REAL__MEM_free(Block);
    Block = 0;
    File = 0;
    Materials = 0;
    NumMaterials = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021A378", func_0021A758__9cMdrModelPC15tInstanceRecordPC8t4Matrix);
#ifdef SKIP_ASM
void cMdrModel::func_0021A758(const tInstanceRecord* inst, const t4Matrix* matrix)
{
    D_002913B0.func_001CB238(5, 0);
    ASSERT((reinterpret_cast<int>(inst) & 0xF) == 0);
    D_00295E90.func_001BE6D8(reinterpret_cast<tUVScrollModel*>(File), Materials, inst, matrix, 0, 0);
    D_002913B0.func_001CB238(0, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0021A378", func_0021A7E8__9cMdrModelPC15tInstanceRecordPC8t4Matrix);
#ifdef SKIP_ASM
void cMdrModel::func_0021A7E8(const tInstanceRecord* inst, const t4Matrix* matrix)
{
    D_002913B0.func_001CB238(5, 0);
    D_00295E90.func_001BE6D8(reinterpret_cast<tUVScrollModel*>(File), Materials, inst, matrix, 0, 0);
    D_002913B0.func_001CB238(0, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0021A378", func_0021A870__FP13tMdrModelFile);
#ifdef SKIP_ASM
// Turns the offsets of a loaded file into addresses and returns the address of what follows the meshes.
int* func_0021A870(tMdrModelFile* file)
{
    if (file->NumMeshes != 0) {
        tMdrMesh** meshes = file->Meshes;
        for (int i = 0; i < file->NumMeshes; i++) {
            tMdrMesh* mesh = reinterpret_cast<tMdrMesh*>(reinterpret_cast<char*>(*meshes) + reinterpret_cast<int>(file));
            *meshes = mesh;
            meshes++;
            func_0021A950(mesh);
            func_0021A998(mesh);
        }
    }
    return reinterpret_cast<int*>(reinterpret_cast<char*>(file) + file->Trailer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0021A378", func_0021A900__FP13tMdrModelFilei);
#ifdef SKIP_ASM
// The index-th of the meshes' data blocks, counting only the meshes that have one.
tMdrMeshData* func_0021A900(tMdrModelFile* file, int index)
{
    int found = 0;
    tMdrMesh** meshes = file->Meshes;
    for (int i = 0; i < file->NumMeshes; i++) {
        tMdrMeshData* data = reinterpret_cast<tMdrMeshData*>((*meshes)->Data);
        if (data != 0) {
            if (found++ == index) {
                return data;
            }
        }
        meshes++;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021A378", func_0021A950__FP8tMdrMesh);
#ifdef SKIP_ASM
int func_0021A950(tMdrMesh* mesh)
{
    int result = 0;
    if (mesh->Data == static_cast<int>(0xDEADBEEF)) {
        mesh->Data = 0;
    } else {
        mesh->Data += reinterpret_cast<int>(mesh);
        result = func_0021AA08(reinterpret_cast<tMdrMeshData*>(mesh->Data));
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021A378", func_0021A998__FP8tMdrMesh);
#ifdef SKIP_ASM
// Finds the mesh's DMA chain, adds a tag after it and fixes the chain up.
void func_0021A998(tMdrMesh* mesh)
{
    unsigned long* chain = reinterpret_cast<unsigned long*>(
        reinterpret_cast<unsigned long>(reinterpret_cast<char*>(mesh) + 0xBF) & 0xFFFFFF80);
    unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(chain) + mesh->ChainEnd);
    mesh->Chain = chain;
    mesh->ChainEnd = reinterpret_cast<int>(end);
    end[0] = 0x3000000005000001;
    end[1] = 0;
    unsigned long* last = func_00219068(chain, mesh->Unknown38, mesh->Unknown3C);
    ASSERT(reinterpret_cast<int>(last) == mesh->ChainEnd);
}
#endif

INCLUDE_ASM("_Unknown/tu_0021A378", func_0021AA08__FP12tMdrMeshData);
#ifdef SKIP_ASM
// Turns the offsets of a mesh's list into addresses; returns the address after the last entry's records.
int func_0021AA08(tMdrMeshData* data)
{
    int end = 0;
    data->Entries += reinterpret_cast<int>(data);
    tMdrMeshEntry* entry = reinterpret_cast<tMdrMeshEntry*>(data->Entries);
    int numEntries = data->NumEntries;
    for (int i = 0; i < numEntries; i++) {
        entry->Data += reinterpret_cast<int>(data);
        end = entry->Data + entry->Count * 0x20;
        entry++;
    }
    return end;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021A378", func_0021AA58__FP12tMdrMeshData);
#ifdef SKIP_ASM
// The reverse: addresses back to offsets.
void func_0021AA58(tMdrMeshData* data)
{
    int numEntries = data->NumEntries;
    tMdrMeshEntry* entry = reinterpret_cast<tMdrMeshEntry*>(data->Entries);
    for (int i = 0; i < numEntries; i++) {
        entry->Data -= reinterpret_cast<int>(data);
        entry++;
    }
    data->Entries -= reinterpret_cast<int>(data);
}
#endif
