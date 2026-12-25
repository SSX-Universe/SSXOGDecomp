#include "common.h"
#include "_Unknown/tu_00221A08.h"
#include "intersect/tree.h"
#include "intersect/bxtree.h"
#include "intersect/worldinttypes.h"
#include "math/eamath.h"
#include "object/scriptnode.h"
#include "render/unknown295e90.h"
#include "bxassert.h"
#include "filesys.h"
#include "realmem.h"
#include "shape.h"
#include "string.h"

// The course data's file: SSX Tricky's _Unknown/tu_0025EC60, tu_0025EDF0, tu_00260B18 and the tail copies it has as
// tu_00260FE0 and tu_00261030 are one file here. Nothing ends a file between 0x221A08 and the tail at 0x223A88,
// the static initialiser is named after the first function (the constructor at 0x221A08), and the object's
// destructor calls the tail's copy of cUnknown25EC60's.
extern "C" {
void* func_00237128(const char* name, int flags);                // loads a file whole; Tricky's FILE_loadpack
char* SHAPE_name(void* file, int index, char* name);           // Tricky's SHAPE_name
}

#include "main/gametable.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h" // the three colours the static initialiser builds before the course data
#endif
extern tAIUnknownRoster D_0027B810;
#include "bx/appman.h"
#include "path/pathsys.h"
// The patch renderer (render/ps2bezierman.h declares tPatchRecord again, so it can't be included here).
class cPS2BezierMan {
public:
    void func_001D6510();                 // frees the tables
    void func_001D6548(int tesselation);  // builds the tables
};

// The sound boxes of the course (_Unknown/tu_001650F8).
struct tUnknown165520 {
    tUnknown165520();
    ~tUnknown165520();
    void func_00165520();
    /* 0x00 */ char Unknown00[0x70];
};
extern "C" {
void func_001654B0(tUnknown165520* self, const char* path);
int FILE_unpacksize(const char* path);                          // the size of a file in a big file
int FILE_size(const char* path);                          // the size of a file
void func_0021B4F0(tPS2TGroup* group, int nodes);
}
struct tMdrModelFile;
int* func_0021A870(tMdrModelFile* file);
extern "C" int func_0025B630(char* out, const char* format, ...);
void func_0018DB98(const char* format, ...); // an empty log function
extern cPathSys D_0028ACF8;
extern const char D_002C5980[]; // "TGroups"
// 81.3%: retail reloads the course data's pointer more often; registers
extern "C" void func_00222288(cObjUnknown346488* table, const char* name);
extern const char D_002BE100[]; // "SphereTrees"
extern const char D_002BE110[]; // "Poly Models"
extern cUnknown2913B0 D_002913B0;

// A script of the .wfx file.
struct tWorldScriptEntry {
    /* 0x0 */ int Kind;
    /* 0x4 */ int Data;
};

// A model's shapes in the .wfx file.
struct tWorldShapeEntry {
    /* 0x0 */ int Data;
    /* 0x4 */ int Size;
    /* 0x8 */ int Count;
};

// The members of an instance that object/counternode.h does not have yet (it has Tricky's there).
inline short getScriptSet(const tInstanceRecord* inst) { return *reinterpret_cast<const short*>(&inst->UnknownF8[4]); }
inline short getTreeList(const tInstanceRecord* inst) { return inst->UnknownF4; }

INCLUDE_ASM("_Unknown/tu_00221A08", __14cUnknown25EC60);
#ifdef SKIP_ASM
cUnknown25EC60::cUnknown25EC60()
{
    func_00221A30();
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00221A30__14cUnknown25EC60);
#ifdef SKIP_ASM
void cUnknown25EC60::func_00221A30()
{
    for (int i = 0; i < 0xA2; i++) {
        Groups[i] = 0;
    }
    Count = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00221A60__14cUnknown25EC60i);
#ifdef SKIP_ASM
tPS2TGroup* cUnknown25EC60::func_00221A60(int index)
{
    ASSERT(index >= 0 && index < 0xA2);
    return Groups[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00221A78__14cUnknown25EC60P10tPS2TGroup);
#ifdef SKIP_ASM
void cUnknown25EC60::func_00221A78(tPS2TGroup* group)
{
    ASSERT(Count >= 0 && Count < 0xA2);
    Groups[Count++] = group;
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", __17cObjUnknown346488);
#ifdef SKIP_ASM
cObjUnknown346488::cObjUnknown346488()
{
    Header = 0;
    UnknownAE0 = -1;
    Unknown004 = 0;
    Unknown008 = 0;
    Groups = 0;
    Scripts = 0;
    SphereTrees = 0;
    PolyModelMeshes = 0;
    NumGroups = 0;
    AllSphereTrees = 0;
    AllPolyModelMeshes = 0;
    UnknownADC = 0;
    for (int i = 0; i < 512; i++) {
        Unknown2DC[i] = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", _$_17cObjUnknown346488);
#ifdef SKIP_ASM
cObjUnknown346488::~cObjUnknown346488()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00221B88);
#ifdef SKIP_ASM
// Loads a course, or the front end's when course is -1 (Tricky's loader).
// 92.3%: retail multiplies by the size of a texture flip where ours shifts
extern "C" void func_00221B88(cObjUnknown346488* table, int course)
{
    char big[128];
    char wdx[128];
    char wdf[128];
    char wdr[128];
    char aip[128];
    char wdv[128];
    char wds[128];
    char wfx[128];
    char ssh[128];
    char lightSsh[128];

    table->func_00223AB0();
    table->UnknownADC = 0;
    for (int i = 0; i < 512; i++) {
        table->Unknown2DC[i] = -1;
    }
    if (course == -1) {
        func_0018DB98("Base FE Path: %s\n", "data/feart/track/bxfe3d");
        func_0025B630(big, "data/feart/track/bxfe3d.big");
        func_0025B630(wdx, "data/feart/track/bxfe3d.wdx");
        func_0025B630(wdf, "data/feart/track/bxfe3d.wdf");
        func_0025B630(wdr, "data/feart/track/bxfe3d.wdr");
        func_0025B630(wdv, "data/feart/track/bxfe3d.wdv");
        func_0025B630(wds, "data/feart/track/bxfe3d.wds");
        func_0025B630(wfx, "data/feart/track/bxfe3d.wfx");
        func_0025B630(aip, "data/feart/track/bxfe3d.aip");
        func_0025B630(ssh, "data/feart/track/bxfe3d.ssh");
    } else {
        func_0025B630(big, "|data/models/%s.big", func_0018ADA0(&D_002852F8.Unknown64, course));
        func_0025B630(wdx, "|data/models/%s.wdx", func_0018ADA0(&D_002852F8.Unknown64, course));
        func_0025B630(wdf, "|data/models/%s.wdf", func_0018ADA0(&D_002852F8.Unknown64, course));
        func_0025B630(wdr, "|data/models/%s.wdr", func_0018ADA0(&D_002852F8.Unknown64, course));
        func_0025B630(wdv, "|data/models/%s.wdv", func_0018ADA0(&D_002852F8.Unknown64, course));
        func_0025B630(wds, "|data/models/%s.wds", func_0018ADA0(&D_002852F8.Unknown64, course));
        func_0025B630(wfx, "|data/models/%s.wfx", func_0018ADA0(&D_002852F8.Unknown64, course));
        func_0025B630(aip, "|data/models/%s.aip", func_0018ADA0(&D_002852F8.Unknown64, course));
        func_0025B630(ssh, "|data/models/%s.ssh", func_0018ADA0(&D_002852F8.Unknown64, course));
        func_0025B630(lightSsh, "|data/models/%sl.ssh", func_0018ADA0(&D_002852F8.Unknown64, course));
    }
    int cacheSize = 0x28;
    if (D_002852F8.Unknown6F0) {
        cacheSize = 1;
    } else {
        switch (D_0027B810.Track) {
        case 0:
        case 3:
        case 4:
        case 9:
        case 10:
            cacheSize = 0x50;
            break;
        case 1:
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
            break;
        }
    }
    table->FwdDiffCache.func_0021DE68(cacheSize);

    tWorldHeader* header = static_cast<tWorldHeader*>(func_00237128(wdx, 0));
    table->Header = header;
    ASSERT(*reinterpret_cast<float*>(header->Unknown00) == 9.71f);
    char* data = reinterpret_cast<char*>(header) + 0x48;
    char* groups = data + header->Unknown30 * 8;
    char* flips = groups + header->GroupsWide * header->GroupsHigh * 8;
    char* materials = flips + header->NumTexFlips * 0x14;
    table->Unknown018 = reinterpret_cast<int>(data);
    table->Groups = reinterpret_cast<tWorldGroupEntry*>(groups);
    table->TexFlips = reinterpret_cast<tWorldTexFlip*>(flips);
    table->Materials = reinterpret_cast<tWorldMaterialEntry*>(materials);
    table->Unknown024 = materials + header->NumMaterials * 0xC;

    table->Unknown004 = static_cast<char*>(func_00237128(wdf, 0));
    int count = table->Header->GroupsWide * table->Header->GroupsHigh;
    table->NumGroups = count;
    tPS2TGroup* group = reinterpret_cast<tPS2TGroup*>(new (D_002C5980, 0x80000000) char[count * sizeof(tPS2TGroup)]);
    table->Unknown008 = reinterpret_cast<char*>(group);
    tWorldGroupEntry* entry = table->Groups;
    char* wdfData = table->Unknown004;
    for (int i = 0; i < table->NumGroups; i++, entry++) {
        if (entry->Unknown4) {
            group->Header = reinterpret_cast<tGroupHeader*>(wdfData + reinterpret_cast<int>(entry->Group));
            func_0021B4F0(group, table->Header->NodesWide * table->Header->NodesWide);
            entry->Group = group;
            group++;
        } else {
            entry->Group = 0;
        }
    }

    int size = FILE_unpacksize(wdr);
    if (!size) {
        size = FILE_size(wdr);
    }
    size += 0x7F;
    char* block = new ("WDR-128-align", 0) char[size];
    table->Unknown014 = block;
    char* models = reinterpret_cast<char*>(reinterpret_cast<int>(block + 0x7F) & ~0x7F);
    table->Unknown010 = reinterpret_cast<int>(models);
    func_00237148(wdr, models, 0);
    ASSERT(table->Unknown010);
    for (int m = 0; m < table->Header->Unknown30; m++) {
        int* model = reinterpret_cast<int*>(table->Unknown018 + m * 8);
        *model = reinterpret_cast<int>(
            func_0021A870(reinterpret_cast<tMdrModelFile*>(*model + table->Unknown010)));
    }
    func_00223258(table, ssh);
    if (course != -1) {
        func_00223320(table, lightSsh);
    }
    func_00222288(table, wfx);
    if (!D_002852F8.Unknown6F0) {
        D_0028ACF8.loadPaths(aip);
        tUnknown165520* boxes = new ("SoundBoxes", 0x80000000) tUnknown165520;
        table->SoundBoxes = boxes;
        func_001654B0(boxes, wds);
    }
    reinterpret_cast<cPS2BezierMan*>(D_002852F8.Unknown6D8)->func_001D6548(*reinterpret_cast<short*>(reinterpret_cast<char*>(table->Header) + 0x44));
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00222170);
#ifdef SKIP_ASM
// Frees the course (Tricky's purge).
// 97.7%: the end of the loop that clears Unknown2DC
extern "C" void func_00222170(cObjUnknown346488* table)
{
    reinterpret_cast<cPS2BezierMan*>(D_002852F8.Unknown6D8)->func_001D6510();
    if (!D_002852F8.Unknown6F0) {
        D_0028ACF8.purgePaths();
        table->SoundBoxes->func_00165520();
        delete table->SoundBoxes;
        table->SoundBoxes = 0;
    }
    char* header = reinterpret_cast<char*>(table->Header);
    for (int i = 0; i < 512; i++) {
        table->Unknown2DC[i] = -1;
    }
    delete[] header;
    table->Header = 0;
    table->Unknown018 = 0;
    table->Groups = 0;
    table->Materials = 0;
    table->Unknown024 = 0;
    delete[] table->Unknown004;
    table->Unknown004 = 0;
    delete[] table->Unknown008;
    table->Unknown008 = 0;
    table->Unknown010 = 0;
    delete[] table->Unknown014;
    table->Unknown014 = 0;
    func_00223348();
    func_002227F8(table);
    table->FwdDiffCache.func_0021DCA8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00222288);
#ifdef SKIP_ASM
// Loads the collision shapes of the course's models (the .wfx file): sphere trees and polygon meshes.
// 81.3%: retail reloads the course data's pointer more often; registers
extern "C" void func_00222288(cObjUnknown346488* table, const char* name)
{
    if (FILE_exists(name)) {
        table->Scripts = static_cast<tWorldScripts*>(func_00237128(name, 0));
    } else {
        table->Scripts = 0;
    }
    if (!table->Scripts) {
        return;
    }
    if (*reinterpret_cast<float*>(table->Scripts) != 1.01f) {
        delete[] reinterpret_cast<char*>(table->Scripts);
        table->Scripts = 0;
    }
    if (!table->Scripts) {
        return;
    }
    table->Scripts->Sets = reinterpret_cast<tScriptSet*>(
        reinterpret_cast<char*>(table->Scripts) + reinterpret_cast<int>(table->Scripts->Sets));
    table->Scripts->TreeLists = reinterpret_cast<tWorldShapeEntry*>(
        reinterpret_cast<char*>(table->Scripts) + reinterpret_cast<int>(table->Scripts->TreeLists));
    table->Scripts->MeshLists = reinterpret_cast<tWorldShapeEntry*>(
        reinterpret_cast<char*>(table->Scripts) + reinterpret_cast<int>(table->Scripts->MeshLists));
    table->Scripts->Scripts = reinterpret_cast<tScriptData*>(
        reinterpret_cast<char*>(table->Scripts) + reinterpret_cast<int>(table->Scripts->Scripts));
    char* base = reinterpret_cast<char*>(reinterpret_cast<tWorldScriptEntry*>(table->Scripts->Scripts) +
                                         table->Scripts->NumScripts);
    for (int s = 0; s < table->Scripts->NumScripts; s++) {
        reinterpret_cast<tWorldScriptEntry*>(table->Scripts->Scripts)[s].Data += reinterpret_cast<int>(base);
    }
    int count = table->Scripts->NumTreeLists;
    if (count > 0) {
        table->SphereTrees = new (D_002BE100, 0) tSphereTreeList[count];
        SphereTreeBufCache cache;
        cache.initCache(0xA, 4, 2, 5);
        int treeId = 0;
        int total = 0;
        for (int i = 0; i < table->Scripts->NumTreeLists; i++) {
            total += table->Scripts->TreeLists[i].Count;
        }
        table->AllSphereTrees = new (D_002BE100, 0) bxSphereTree[total];
        int used = 0;
        for (int i = 0; i < table->Scripts->NumTreeLists; i++) {
            tWorldShapeEntry* entry = &table->Scripts->TreeLists[i];
            tSphereTreeList* list = &table->SphereTrees[i];
            list->Trees = &table->AllSphereTrees[used];
            list->Count = entry->Count;
            used += entry->Count;
            entry->Data += reinterpret_cast<int>(table->Scripts);
            unsigned char* data = reinterpret_cast<unsigned char*>(entry->Data);
            for (int j = 0; j < list->Count; j++) {
                data += list->Trees[j].Load(data, treeId);
                treeId++;
            }
            ASSERT(reinterpret_cast<int>(data) - entry->Data == entry->Size);
        }
    }

    int meshCount = table->Scripts->NumMeshLists;
    if (meshCount > 0) {
        table->PolyModelMeshes = new (D_002BE110, 0) tPolyModelMeshList[meshCount];
        int total = 0;
        for (int i = 0; i < table->Scripts->NumMeshLists; i++) {
            total += table->Scripts->MeshLists[i].Count;
        }
        table->AllPolyModelMeshes = new (D_002BE110, 0) tPolyModelMesh[total];
        int used = 0;
        for (int i = 0; i < table->Scripts->NumMeshLists; i++) {
            tWorldShapeEntry* entry = &table->Scripts->MeshLists[i];
            tPolyModelMeshList* list = &table->PolyModelMeshes[i];
            list->Meshes = &table->AllPolyModelMeshes[used];
            list->Count = entry->Count;
            used += entry->Count;
            entry->Data += reinterpret_cast<int>(table->Scripts);
            int* data = reinterpret_cast<int*>(entry->Data);
            for (int j = 0; j < list->Count; j++) {
                tPolyModelMesh* mesh = &list->Meshes[j];
                int faces = data[0];
                int vertices = data[1];
                int extra = data[2];
                mesh->NumFaces = faces;
                data += 3;
                mesh->Face = reinterpret_cast<int(*)[3]>(data);
                mesh->Unknown04 = vertices;
                char* next = reinterpret_cast<char*>(data) + faces * 12 + extra;
                mesh->Vertex = reinterpret_cast<t4Vector*>(next);
                next += vertices * 16;
                mesh->Normal = reinterpret_cast<t4Vector*>(next);
                data = reinterpret_cast<int*>(next + faces * 16);
            }
            ASSERT(reinterpret_cast<int>(data) - entry->Data == entry->Size);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_002227F8__FP17cObjUnknown346488);
#ifdef SKIP_ASM
// Frees the scripts and the collision shapes (Tricky's func_0025FD40).
void func_002227F8(cObjUnknown346488* obj)
{
    if (obj->Scripts) {
        delete[] reinterpret_cast<char*>(obj->Scripts);
        obj->Scripts = 0;
    }
    if (obj->PolyModelMeshes) {
        delete[] obj->PolyModelMeshes;
        obj->PolyModelMeshes = 0;
    }
    if (obj->SphereTrees) {
        delete[] obj->SphereTrees;
        obj->SphereTrees = 0;
    }
    if (obj->AllPolyModelMeshes) {
        delete[] reinterpret_cast<char*>(obj->AllPolyModelMeshes);
        obj->AllPolyModelMeshes = 0;
    }
    if (obj->AllSphereTrees) {
        delete[] obj->AllSphereTrees;
        obj->AllSphereTrees = 0;
    }
    SphereTreeBufCache cache;
    cache.purgeCache();
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00222970__FP17cObjUnknown346488P15tInstanceRecordi);
#ifdef SKIP_ASM
int func_00222970(cObjUnknown346488* table, tInstanceRecord* inst, int kind)
{
    tWorldScripts* scripts = table->Scripts;
    if (scripts == 0) {
        return -1;
    }
    int set = getScriptSet(inst);
    if (set < 0) {
        return -1;
    }
    ASSERT(set < scripts->NumSets);
    ASSERT(kind >= 0 && kind < 8);
    return scripts->Sets[set].Scripts[kind];
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_002229B8__FP17cObjUnknown346488i);
#ifdef SKIP_ASM
tScriptData* func_002229B8(cObjUnknown346488* table, int script)
{
    ASSERT(script >= 0 && script < table->Scripts->NumScripts);
    return &table->Scripts->Scripts[script];
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_002229E8__FP17cObjUnknown346488i);
#ifdef SKIP_ASM
// Starts one of the course's nine scripts that belong to no instance.
void func_002229E8(cObjUnknown346488* table, int script)
{
    if (table->Scripts) {
        ASSERT(script >= 0 && script < 9);
        new ("Script", 0x40000000) cScriptNode(3, script, 0, 0, 0, 0);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00222A90__FP17cObjUnknown346488P10tPS2TGroup);
#ifdef SKIP_ASM
// Retail reads the mode through the object's address here (an inline accessor), and directly in func_00222C40.
inline int getMode(const tAIUnknownRoster* object) { return object->Mode; }

// Marks the group's instances and starts them: an instance with a node is told, one without runs its script 0
// (Tricky's func_0025FED0).
void func_00222A90(cObjUnknown346488* table, tPS2TGroup* group)
{
    ASSERT(group != 0);
    for (int i = 0; i < table->getNumNodes(); i++) {
        tPS2INode* node = &group->Nodes[i];
        if (node->NumModelsAndGems) {
            tGroupRef* refs = &group->Refs[node->FirstModel];
            int count = node->NumModels;
            if (getMode(&D_0027B810) == 3 || getMode(&D_0027B810) == 5) {
                count = node->NumModelsAndGems;
            }
            for (int j = 0; j < count; j++) {
                tInstanceRecord* inst = &group->Instances[refs[j].Index];
                inst->m_iFlags |= 0x100;
                if (inst->m_pActiveNode) {
                    if (inst->m_pActiveNode->func_00122CA0() && inst->m_pActiveNode->func_00122C88()) {
                        inst->m_pActiveNode->func_00122C90();
                    }
                } else {
                    int script = func_00222970(table, inst, 0);
                    if (script != -1) {
                        func_00124338(script, inst);
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00222C40__FP17cObjUnknown346488P10tPS2TGroup);
#ifdef SKIP_ASM
// Marks the group's instances (Tricky's func_00260060). The assertion on the group is what keeps the compiler from
// moving the loop's constants out of it, and the one in getNumNodes() what makes the loop jump to its test.
void func_00222C40(cObjUnknown346488* table, tPS2TGroup* group)
{
    ASSERT(group != 0);
    for (int i = 0; i < table->getNumNodes(); i++) {
        tPS2INode* node = &group->Nodes[i];
        ASSERT(node != 0);
        if (node->NumModelsAndGems) {
            tGroupRef* refs = &group->Refs[node->FirstModel];
            int count = node->NumModels;
            if (D_0027B810.Mode == 3 || D_0027B810.Mode == 5) {
                count = node->NumModelsAndGems;
            }
            for (int j = 0; j < count; j++) {
                group->Instances[refs[j].Index].m_iFlags |= 0x100;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00222D00__FP17cObjUnknown346488P10tPS2TGroup);
#ifdef SKIP_ASM
// Unmarks the group's instances and stops them: script 2, or the node loses its focus (Tricky's func_00260108).
void func_00222D00(cObjUnknown346488* table, tPS2TGroup* group)
{
    ASSERT(group != 0);
    for (int i = 0; i < table->getNumNodes(); i++) {
        tPS2INode* node = &group->Nodes[i];
        if (node->NumModelsAndGems) {
            tGroupRef* refs = &group->Refs[node->FirstModel];
            int count = node->NumModels;
            if (getMode(&D_0027B810) == 3 || getMode(&D_0027B810) == 5) {
                count = node->NumModelsAndGems;
            }
            for (int j = 0; j < count; j++) {
                tInstanceRecord* inst = &group->Instances[refs[j].Index];
                inst->m_iFlags &= 0xFFFFFEFF;
                if (inst->m_pActiveNode && inst->m_pActiveNode->ObjNodeType == 5) {
                    continue;
                }
                int script = func_00222970(table, inst, 2);
                if (script != -1) {
                    func_00124338(script, inst);
                } else if (inst->m_pActiveNode) {
                    inst->m_pActiveNode->loseFocus();
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00222E98__FP17cObjUnknown346488PC8t4Vectori);
#ifdef SKIP_ASM
// 83%: SSX Tricky's source with this game's members. Retail loads the position's y before its x, and its four
// limits are selected the other way round (movz of zero or of the old limit where this has movn of the new one).
// Lists the groups within count cells of a position as the groups in view (Tricky's func_00260278).
void func_00222E98(cObjUnknown346488* obj, const t4Vector* position, int count)
{
    int minX = 0x7FFFFFFF;
    int minY = 0x7FFFFFFF;
    int maxX = 0;
    int maxY = 0;
    obj->func_00223AB0();
    tWorldHeader* header = D_00299CC8.Header;
    float viewX = position->Vector.X;
    float viewY = position->Vector.Y;
    int x = EA::Math::floatToInt((viewX - header->OriginX + header->GroupSize) / header->GroupSize) - 1;
    int y = EA::Math::floatToInt((viewY - header->OriginY + header->GroupSize) / header->GroupSize) - 1;
    int lowX = x - count;
    if (lowX >= minX) {
        lowX = minX;
    }
    minY = minY <? y - count;
    maxX = maxX >? x + count;
    maxY = maxY >? y + count;
    minX = lowX >? 0;
    minY = minY >? 0;
    maxX = maxX <? header->GroupsWide - 1;
    maxY = maxY <? header->GroupsHigh - 1;
    for (int i = minX; i <= maxX; i++) {
        for (int j = minY; j <= maxY; j++) {
            tPS2TGroup* group = obj->findGroup(j * obj->Header->GroupsWide + i);
            if (group) {
                obj->func_00223AA8(group);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00223058);
#ifdef SKIP_ASM
// Clips the groups in view and their nodes against the view.
// 81.0%: registers and the vectors' copies
extern "C" void func_00223058(cObjUnknown346488* table)
{
    int i = 0;
    while (i < 0xA2) {
        tPS2TGroup* group = table->Unknown050.func_00221A60(i);
        if (!group) {
            break;
        }
        tGroupHeader* header = group->Header;
        t4Vector min = t4Vector(header->BBoxMin, 1.0f);
        t4Vector max = t4Vector(header->BBoxMax, 1.0f);
        if (D_002913B0.func_001C5B08(min, max) == 1) {
            group->InView = 0;
            i++;
            continue;
        }
        group->InView = 1;
        group->NodesInView = 0;
        i++;
        for (int n = 0; n < D_00299CC8.getNumNodes(); n++) {
            tPS2INode* node = &group->Nodes[n];
            if (node->isEmpty()) {
                continue;
            }
            t4Vector nodeMin = t4Vector(node->BBoxMin, 1.0f);
            t4Vector nodeMax = t4Vector(node->BBoxMax, 1.0f);
            if (D_002913B0.func_001C5B08(nodeMin, nodeMax) != true) {
                group->NodesInView |= 1 << n;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00223258__FP17cObjUnknown346488PCc);
#ifdef SKIP_ASM
// Loads the course's textures and turns the texture numbers of its materials into the loaded ones.
void func_00223258(cObjUnknown346488* table, const char* name)
{
    int first = func_00223380(table, name);
    tWorldMaterialEntry* material = table->Materials;
    for (int i = 0; i < table->Header->NumMaterials; i++, material++) {
        if (material->Texture != -1) {
            material->Texture += first;
        }
    }
    tWorldTexFlip* flip = table->TexFlips;
    for (int i = 0; i < table->Header->NumTexFlips; i++, flip++) {
        for (int j = 0; j < flip->Count; j++) {
            if (flip->Textures[j] != -1) {
                flip->Textures[j] += first;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00223320__FP17cObjUnknown346488PCc);
#ifdef SKIP_ASM
void func_00223320(cObjUnknown346488* table, const char* name)
{
    table->UnknownAE0 = func_00223450(table, name);
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00223348__Fv);
#ifdef SKIP_ASM
void func_00223348()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00223350__FP16cAIUnknownRefMani);
#ifdef SKIP_ASM
// The first argument is the course data (see the header).
tTexFlipRecord* func_00223350(cAIUnknownRefMan* man, int id)
{
    cObjUnknown346488* table = reinterpret_cast<cObjUnknown346488*>(man);
    ASSERT(id != -1);
    return reinterpret_cast<tTexFlipRecord*>(&table->TexFlips[id]);
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00223368__FP16cAIUnknownRefMani);
#ifdef SKIP_ASM
tRailResource* func_00223368(cAIUnknownRefMan* man, int id)
{
    cObjUnknown346488* table = reinterpret_cast<cObjUnknown346488*>(man);
    ASSERT(id != -1);
    return reinterpret_cast<tRailResource*>(table->Unknown024 + id * 0x34);
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00223380__FP17cObjUnknown346488PCc);
#ifdef SKIP_ASM
int func_00223380(cObjUnknown346488* table, const char* name)
{
    SHAPEFILE* file = static_cast<SHAPEFILE*>(func_00237128(name, 0x10));
    ASSERT(file->num <= 0x200);
    int first = -1;
    for (int i = 0; i < file->num; i++) {
        char shapeName[5];
        memset(shapeName, 0, sizeof(shapeName));
        SHAPE_name(file, i, shapeName);
        SHAPE* shape = static_cast<SHAPE*>(SHAPE_pointer(file, i));
        if (shape) {
            int texture = D_00295E90.func_001BE538(shape, shapeName, 0);
            if (first == -1) {
                first = texture;
            }
        }
    }
    REAL__MEM_free(file);
    return first;
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00223450__FP17cObjUnknown346488PCc);
#ifdef SKIP_ASM
int func_00223450(cObjUnknown346488* table, const char* name)
{
    if (!FILE_exists(name)) {
        return -1;
    }
    SHAPEFILE* file = static_cast<SHAPEFILE*>(func_00237128(name, 0x10));
    ASSERT(file != 0);
    int first = -1;
    for (int i = 0; i < file->num; i++) {
        char shapeName[5];
        memset(shapeName, 0, sizeof(shapeName));
        SHAPE_name(file, i, shapeName);
        SHAPE* shape = static_cast<SHAPE*>(SHAPE_pointer(file, i));
        if (shape) {
            int texture = D_00295E90.func_001BE538(shape, shapeName, 0);
            if (first == -1) {
                first = texture;
            }
        }
    }
    REAL__MEM_free(file);
    return first;
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00223530__17cObjUnknown346488RC8t4VectorPiT2);
#ifdef SKIP_ASM
// 96%: retail loads the origin's X before the position's X; the rest is the same.
tPS2INode* cObjUnknown346488::func_00223530(const t4Vector& position, int* x, int* y)
{
    tWorldHeader* header = Header;
    if (!header) {
        return 0;
    }
    int nodeSize = header->GroupSize / header->NodesWide;
    float dy = position.Vector.Y - header->OriginY;
    float dx = position.Vector.X - header->OriginX;
    *x = static_cast<int>(dx / nodeSize);
    *y = static_cast<int>(dy / nodeSize);
    return func_002235B8(*x, *y);
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_002235B8__17cObjUnknown346488ii);
#ifdef SKIP_ASM
tPS2INode* cObjUnknown346488::func_002235B8(int x, int y)
{
    if (x < 0 || x >= Header->GroupsWide * Header->NodesWide || !Header || y < 0 ||
        y >= Header->GroupsHigh * Header->NodesWide) {
        return 0;
    }
    int groupX = x / Header->NodesWide;
    int groupY = y / Header->NodesWide;
    int index = groupY * Header->GroupsWide + groupX;
    tPS2TGroup* group = findGroup(index);
    return group ? &(&group->Nodes[(y - groupY * Header->NodesWide) * Header->NodesWide])[x - groupX * Header->NodesWide]
                 : 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_002236E8__17cObjUnknown346488G11tInstanceId);
#ifdef SKIP_ASM
// 92%: retail stores the id argument to its slot before it copies this to $s0, this after; the rest is the same.
// The collision trees of an instance's model.
tSphereTreeList* cObjUnknown346488::func_002236E8(tInstanceId id)
{
    tInstanceRecord* inst = func_002237F8(&D_00299CC8, id);
    return &SphereTrees[getTreeList(inst)];
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00223748);
#ifdef SKIP_ASM
// 88.6%: the result is always 0 (only the look-up is left of the function)
extern "C" int func_00223748(cObjUnknown346488* table, tInstanceId id)
{
    tPS2TGroup* group = table->getSection(id.Section);
    int result = 0;
    if (group) {
        result = 0;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00223790__FP17cObjUnknown346488iii);
#ifdef SKIP_ASM
// A patch of a node (Tricky's func_00260CB8).
tPatchRecord* func_00223790(cObjUnknown346488* table, int section, int node, int patch)
{
    if (section == 0xFFFF) {
        return 0;
    }
    tPS2TGroup* group = table->Groups[section].Group;
    tPS2INode* inode = &group->Nodes[node];
    tGroupRef* refs = &group->Refs[inode->FirstPatch];
    return &group->Patches[refs[patch].Index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_002237F8__FP17cObjUnknown346488G11tInstanceId);
#ifdef SKIP_ASM
tInstanceRecord* func_002237F8(cObjUnknown346488* table, tInstanceId id)
{
    tPS2TGroup* group = table->getSection(id.Section);
    if (group && id.Index < group->Header->NumInstances) {
        return &group->Instances[id.Index];
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00223870__FP17cObjUnknown346488PC11tInstanceId);
#ifdef SKIP_ASM
tAIUnknownRef80* func_00223870(cObjUnknown346488* table, const tInstanceId* ref)
{
    tPS2TGroup* group = table->getSection(ref->Section);
    return reinterpret_cast<tAIUnknownRef80*>(reinterpret_cast<char*>(group->Unknown18) + ref->Index * 0x80);
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_002238B8__FP16cAIUnknownRefManPi);
#ifdef SKIP_ASM
// A spline segment from its reference. The first argument is the course data (see the header).
tAIUnknownRef80* func_002238B8(cAIUnknownRefMan* man, int* ref)
{
    cObjUnknown346488* table = reinterpret_cast<cObjUnknown346488*>(man);
    const tInstanceId* id = reinterpret_cast<const tInstanceId*>(ref);
    tPS2TGroup* group = table->getSection(id->Section);
    return reinterpret_cast<tAIUnknownRef80*>(reinterpret_cast<char*>(group->Segments) + id->Index * 0x80);
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00223900__17cObjUnknown346488PC10tPS2TGroupff);
#ifdef SKIP_ASM
// Descriptive name: a value kept inside a range, as in Tricky's tu_0025EDF0.
inline int clampCell(int value, int low, int high)
{
    return value < low ? low : high < value ? high : value;
}

tPS2INode* cObjUnknown346488::func_00223900(const tPS2TGroup* group, float x, float y)
{
    int column = clampCell(static_cast<int>(Header->NodesWide * (x + Header->GroupSize / 2) / Header->GroupSize), 0,
                           Header->NodesWide - 1);
    int row = clampCell(static_cast<int>(Header->NodesWide * (y + Header->GroupSize / 2) / Header->GroupSize), 0,
                        Header->NodesWide - 1);
    tPS2INode* nodes = &group->Nodes[row * Header->NodesWide];
    return &nodes[column];
}
#endif

// The static destructor and initialiser of the course data and of three colours before it in .bss.
#ifdef SKIP_ASM
// The course data's global object. The compiler makes the two functions below from it.
cObjUnknown346488 D_00299CC8;
#endif
INCLUDE_ASM("_Unknown/tu_00221A08", _GLOBAL_$D$__14cUnknown25EC60);

INCLUDE_ASM("_Unknown/tu_00221A08", _GLOBAL_$I$__14cUnknown25EC60);

// The file's tail: its copies of inline functions.
INCLUDE_ASM("_Unknown/tu_00221A08", func_00223A88__17cObjUnknown346488i);
#ifdef SKIP_ASM
bool cObjUnknown346488::func_00223A88(int index)
{
    ASSERT(Header != 0);
    return Groups[index].Group == 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00223AA8__17cObjUnknown346488P10tPS2TGroup);
#ifdef SKIP_ASM
void cObjUnknown346488::func_00223AA8(tPS2TGroup* group)
{
    Unknown050.func_00221A78(group);
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00223AB0__17cObjUnknown346488);
#ifdef SKIP_ASM
void cObjUnknown346488::func_00223AB0()
{
    Unknown050.func_00221A30();
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", _$_18tPolyModelMeshList);
#ifdef SKIP_ASM
tPolyModelMeshList::~tPolyModelMeshList()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", _$_15tSphereTreeList);
#ifdef SKIP_ASM
tSphereTreeList::~tSphereTreeList()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", _$_14cUnknown25EC60);
#ifdef SKIP_ASM
cUnknown25EC60::~cUnknown25EC60()
{
}
#endif

// This file's copy of SphereTreeBufCache's destructor (the first is intersect/tree's, 0x20FF78).
INCLUDE_ASM("_Unknown/tu_00221A08", func_00223B18);
// compiled as: _$_18SphereTreeBufCache
#ifdef SKIP_ASM
SphereTreeBufCache::~SphereTreeBufCache()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00221A08", func_00223B40__FPv);
#ifdef SKIP_ASM
// This file's two copies of the inline that frees a block: to the pool it came from, or to REAL (the files that
// use both delete and delete[] have two).
void func_00223B40(void* block)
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

INCLUDE_ASM("_Unknown/tu_00221A08", func_00223BA8__FPv);
#ifdef SKIP_ASM
void func_00223BA8(void* block)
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
