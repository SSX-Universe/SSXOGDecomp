#include "common.h"
#include "bxassert.h"
#include "render/dmachain.h"
#include "filesys.h"
#include "realmem.h"
#include "string.h"
#include "render/mdrmodel.h"
#include "object/railmannode.h"
#include "world/coursedata.h"
#include "render/graphicsman.h"
#include "stdio.h"

// A model loaded from an .mdr file and drawn as a world model is: the class is named in its allocation
// ("cMdrModel_128"); the file's name isn't known. SSX Tricky has no counterpart. The functions from 0x21A870 on are
// plain functions that turn a loaded file's offsets into pointers; they may be a file of their own (nothing marks
// a boundary).

INCLUDE_ASM("render/mdrmodel", __9cMdrModel);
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

INCLUDE_ASM("render/mdrmodel", load__9cMdrModelPCciT1);
#ifdef SKIP_ASM
void cMdrModel::load(const char* name, int hasTextures, const char* textureName)
{
    char path[256];
    sprintf(path, "%s.mdr", name);
    FILE_exists(path);
    ASSERT(this);
    int size = FILE_unpacksize(path);
    if (size == 0) {
        size = FILE_size(path);
    }
    char* block = new ("MDR memory 128 align", 0) char[size + 0x7F];
    Block = block;
    File = reinterpret_cast<tMdrModelFile*>(reinterpret_cast<int>(block + 0x7F) & ~0x7F);
    FILE_loadinto(path, File, 0);
    int* trailer = fixupModel(File);
    Unknown10 = *trailer++;
    NumMaterials = *trailer++;
    if (NumMaterials != 0) {
        Materials = reinterpret_cast<tWorldMaterial*>(trailer);
    }
    if (hasTextures) {
        if (textureName != 0) {
            sprintf(path, "%s.ssh", textureName);
        } else {
            sprintf(path, "%s.ssh", name);
        }
        int first = addShapeTextures(&gCourseData, path);
        for (int i = 0; i < NumMaterials; i++) {
            Materials[i].Texture += first;
        }
    } else {
        for (int i = 0; i < NumMaterials; i++) {
            Materials[i].Texture = 0;
        }
    }
    computeBounds();
}
#endif

INCLUDE_ASM("render/mdrmodel", load__9cMdrModelPCvi);
#ifdef SKIP_ASM
void cMdrModel::load(const void* data, int size)
{
    char* block = new ("cMdrModel_128", 0) char[size + 0x7F];
    Block = block;
    File = reinterpret_cast<tMdrModelFile*>(reinterpret_cast<int>(block + 0x7F) & ~0x7F);
    MEM_copy(File, data, size);
    int* trailer = fixupModel(File);
    Unknown10 = *trailer++;
    NumMaterials = *trailer++;
    if (NumMaterials != 0) {
        Materials = reinterpret_cast<tWorldMaterial*>(trailer);
        for (int i = 0; i < NumMaterials; i++) {
            Materials[i].Texture = 0;
        }
    }
    computeBounds();
}
#endif

INCLUDE_ASM("render/mdrmodel", computeBounds__9cMdrModel);
#ifdef SKIP_ASM
void cMdrModel::computeBounds()
{
    int numMeshes = File->NumMeshes;
    tMdrMesh** meshes = File->Meshes;
    for (int i = 0; i < numMeshes; i++, meshes++) {
        tMdrMesh* mesh = *meshes;
        if (mesh->Min.Vector.X < Min[0]) {
            Min[0] = mesh->Min.Vector.X;
        }
        if (mesh->Min.Vector.Y < Min[1]) {
            Min[1] = mesh->Min.Vector.Y;
        }
        if (mesh->Min.Vector.Z < Min[2]) {
            Min[2] = mesh->Min.Vector.Z;
        }
        if (mesh->Max.Vector.X > Max[0]) {
            Max[0] = mesh->Max.Vector.X;
        }
        if (mesh->Max.Vector.Y > Max[1]) {
            Max[1] = mesh->Max.Vector.Y;
        }
        if (mesh->Max.Vector.Z > Max[2]) {
            Max[2] = mesh->Max.Vector.Z;
        }
    }
}
#endif

INCLUDE_ASM("render/mdrmodel", unload__9cMdrModel);
#ifdef SKIP_ASM
void cMdrModel::unload()
{
    ASSERT(File != 0);
    REAL__MEM_free(Block);
    Block = 0;
    File = 0;
    Materials = 0;
    NumMaterials = 0;
}
#endif

INCLUDE_ASM("render/mdrmodel", renderInstance__9cMdrModelPC15tInstanceRecordPC8t4Matrix);
#ifdef SKIP_ASM
void cMdrModel::renderInstance(const tInstanceRecord* inst, const t4Matrix* matrix)
{
    gPS2GraphicsMan.SetVu1Program(5, 0);
    ASSERT((reinterpret_cast<int>(inst) & 0xF) == 0);
    gGraphicsMan.RenderModel(File, Materials, inst, matrix, 0, 0);
    gPS2GraphicsMan.SetVu1Program(0, 0);
}
#endif

INCLUDE_ASM("render/mdrmodel", drawModel__9cMdrModelPC15tInstanceRecordPC8t4Matrix);
#ifdef SKIP_ASM
void cMdrModel::drawModel(const tInstanceRecord* inst, const t4Matrix* matrix)
{
    gPS2GraphicsMan.SetVu1Program(5, 0);
    gGraphicsMan.RenderModel(File, Materials, inst, matrix, 0, 0);
    gPS2GraphicsMan.SetVu1Program(0, 0);
}
#endif

INCLUDE_ASM("render/mdrmodel", fixupModel__FP13tMdrModelFile);
#ifdef SKIP_ASM
// Turns the offsets of a loaded file into addresses and returns the address of what follows the meshes.
int* fixupModel(tMdrModelFile* file)
{
    if (file->NumMeshes != 0) {
        tMdrMesh** meshes = file->Meshes;
        for (int i = 0; i < file->NumMeshes; i++) {
            tMdrMesh* mesh = reinterpret_cast<tMdrMesh*>(reinterpret_cast<char*>(*meshes) + reinterpret_cast<int>(file));
            *meshes = mesh;
            meshes++;
            fixupMesh(mesh);
            fixupMeshChain(mesh);
        }
    }
    return reinterpret_cast<int*>(reinterpret_cast<char*>(file) + file->Trailer);
}
#endif

INCLUDE_ASM("render/mdrmodel", getMeshData__FP13tMdrModelFilei);
#ifdef SKIP_ASM
// The index-th of the meshes' data blocks, counting only the meshes that have one.
tMdrMeshData* getMeshData(tMdrModelFile* file, int index)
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

INCLUDE_ASM("render/mdrmodel", fixupMesh__FP8tMdrMesh);
#ifdef SKIP_ASM
// Turns the offset of the mesh's data into an address, and the ones in the data.
int fixupMesh(tMdrMesh* mesh)
{
    int result = 0;
    if (mesh->Data == static_cast<int>(0xDEADBEEF)) {
        mesh->Data = 0;
    } else {
        mesh->Data += reinterpret_cast<int>(mesh);
        result = fixupMeshData(reinterpret_cast<tMdrMeshData*>(mesh->Data));
    }
    return result;
}
#endif

INCLUDE_ASM("render/mdrmodel", fixupMeshChain__FP8tMdrMesh);
#ifdef SKIP_ASM
// Finds the mesh's DMA chain, adds a tag after it and fixes the chain up.
void fixupMeshChain(tMdrMesh* mesh)
{
    unsigned long* chain = reinterpret_cast<unsigned long*>(
        reinterpret_cast<unsigned long>(reinterpret_cast<char*>(mesh) + 0xBF) & 0xFFFFFF80);
    unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(chain) + mesh->ChainEnd);
    *reinterpret_cast<unsigned long**>(&mesh->Chain) = chain;
    mesh->ChainEnd = reinterpret_cast<int>(end);
    end[0] = 0x3000000005000001;
    end[1] = 0;
    unsigned long* last = fixupModelChain(chain, mesh->Program0, mesh->Program1);
    ASSERT(reinterpret_cast<int>(last) == mesh->ChainEnd);
}
#endif

INCLUDE_ASM("render/mdrmodel", fixupMeshData__FP12tMdrMeshData);
#ifdef SKIP_ASM
// Turns the offsets of a mesh's list into addresses; returns the address after the last entry's records.
int fixupMeshData(tMdrMeshData* data)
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

INCLUDE_ASM("render/mdrmodel", unfixMeshData__FP12tMdrMeshData);
#ifdef SKIP_ASM
// The reverse: addresses back to offsets.
void unfixMeshData(tMdrMeshData* data)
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
