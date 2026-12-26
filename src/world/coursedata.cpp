#include "common.h"
#include "world/coursedata.h"
#include "intersect/tree.h"
#include "intersect/bxtree.h"
#include "intersect/worldinttypes.h"
#include "math/eamath.h"
#include "object/scriptnode.h"
#include "render/graphicsman.h"
#include "bxassert.h"
#include "filesys.h"
#include "realmem.h"
#include "shape.h"
#include "string.h"

// The course data's file: SSX Tricky's _Unknown/tu_0025EC60, tu_0025EDF0, tu_00260B18 and the tail copies it has as
// tu_00260FE0 and tu_00261030 are one file here. Nothing ends a file between 0x221A08 and the tail at 0x223A88,
// the static initialiser is named after the first function (the constructor at 0x221A08), and the object's
// destructor calls the tail's copy of cPatchGroupList's.
extern "C" {
void* FILE_loadpack(const char* name, int flags);                // loads a file whole; Tricky's FILE_loadpack
char* SHAPE_name(void* file, int index, char* name);           // Tricky's SHAPE_name
}

#include "main/gametable.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h" // the three colours the static initialiser builds before the course data
#endif
extern tRaceRoster gRoster;
#include "bx/appman.h"
#include "path/pathsys.h"
#include "render/ps2bezierman.h"
// The sound boxes of the course (_Unknown/tu_001650F8).
struct tUnknown165520 {
    tUnknown165520();
    ~tUnknown165520();
    void purge();
    /* 0x00 */ char Unknown00[0x70];
};
extern "C" {
void loadBoxGrid(tUnknown165520* self, const char* path);
int FILE_unpacksize(const char* path);                          // the size of a file in a big file
int FILE_size(const char* path);                          // the size of a file
void setupCourseTables(tPS2TGroup* group, int nodes);
}
struct tMdrModelFile;
int* fixupModel(tMdrModelFile* file);
extern "C" int sprintf(char* out, const char* format, ...);
void bxLogPrint(const char* format, ...); // an empty log function
extern cPathSys gPaths;
// 81.3%: retail reloads the course data's pointer more often; registers
extern "C" void loadCourseScripts(cCourseData* table, const char* name);
extern cPS2GraphicsMan gPS2GraphicsMan;

// A script of the .wfx file.
struct tWorldScriptEntry {
    /* 0x0 */ int Kind;
    /* 0x4 */ union { int Data; char* Commands; };
};

// A model's shapes in the .wfx file.
struct tWorldShapeEntry {
    /* 0x0 */ union { int DataOffset; char* Data; };
    /* 0x4 */ int Size;
    /* 0x8 */ int Count;
};

// The members of an instance that object/counternode.h does not have yet (it has Tricky's there).
inline short getScriptSet(const tInstanceRecord* inst) { return *reinterpret_cast<const short*>(&inst->UnknownF8[4]); }
inline short getTreeList(const tInstanceRecord* inst) { return inst->UnknownF4; }

INCLUDE_ASM("world/coursedata", __15cPatchGroupList);
#ifdef SKIP_ASM
cPatchGroupList::cPatchGroupList()
{
    clear();
}
#endif

INCLUDE_ASM("world/coursedata", clear__15cPatchGroupList);
#ifdef SKIP_ASM
// Empties the list.
void cPatchGroupList::clear()
{
    for (int i = 0; i < 0xA2; i++) {
        Groups[i] = 0;
    }
    Count = 0;
}
#endif

INCLUDE_ASM("world/coursedata", getGroup__15cPatchGroupListi);
#ifdef SKIP_ASM
// A group of the list, 0 past the last one.
tPS2TGroup* cPatchGroupList::getGroup(int index)
{
    ASSERT(index >= 0 && index < 0xA2);
    return Groups[index];
}
#endif

INCLUDE_ASM("world/coursedata", addGroup__15cPatchGroupListP10tPS2TGroup);
#ifdef SKIP_ASM
// Adds a group.
void cPatchGroupList::addGroup(tPS2TGroup* group)
{
    ASSERT(Count >= 0 && Count < 0xA2);
    Groups[Count++] = group;
}
#endif

INCLUDE_ASM("world/coursedata", __11cCourseData);
#ifdef SKIP_ASM
cCourseData::cCourseData()
{
    Header = 0;
    FirstLightmap = -1;
    GroupData = 0;
    GroupRecords = 0;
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

INCLUDE_ASM("world/coursedata", _$_11cCourseData);
#ifdef SKIP_ASM
cCourseData::~cCourseData()
{
}
#endif

INCLUDE_ASM("world/coursedata", loadCourse);
#ifdef SKIP_ASM
// Loads a course, or the front end's when course is -1 (Tricky's loader).
extern "C" void loadCourse(cCourseData* table, int course)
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

    table->clearGroups();
    table->UnknownADC = 0;
    for (int i = 0; i < 512; i++) {
        table->Unknown2DC[i] = -1;
    }
    if (course == -1) {
        bxLogPrint("Base FE Path: %s\n", "data/feart/track/bxfe3d");
        sprintf(big, "data/feart/track/bxfe3d.big");
        sprintf(wdx, "data/feart/track/bxfe3d.wdx");
        sprintf(wdf, "data/feart/track/bxfe3d.wdf");
        sprintf(wdr, "data/feart/track/bxfe3d.wdr");
        sprintf(wdv, "data/feart/track/bxfe3d.wdv");
        sprintf(wds, "data/feart/track/bxfe3d.wds");
        sprintf(wfx, "data/feart/track/bxfe3d.wfx");
        sprintf(aip, "data/feart/track/bxfe3d.aip");
        sprintf(ssh, "data/feart/track/bxfe3d.ssh");
    } else {
        sprintf(big, "|data/models/%s.big", gApplication.getCourseName(course));
        sprintf(wdx, "|data/models/%s.wdx", gApplication.getCourseName(course));
        sprintf(wdf, "|data/models/%s.wdf", gApplication.getCourseName(course));
        sprintf(wdr, "|data/models/%s.wdr", gApplication.getCourseName(course));
        sprintf(wdv, "|data/models/%s.wdv", gApplication.getCourseName(course));
        sprintf(wds, "|data/models/%s.wds", gApplication.getCourseName(course));
        sprintf(wfx, "|data/models/%s.wfx", gApplication.getCourseName(course));
        sprintf(aip, "|data/models/%s.aip", gApplication.getCourseName(course));
        sprintf(ssh, "|data/models/%s.ssh", gApplication.getCourseName(course));
        sprintf(lightSsh, "|data/models/%sl.ssh", gApplication.getCourseName(course));
    }
    int cacheSize = 0x28;
    if (gApplication.FrontEnd) {
        cacheSize = 1;
    } else {
        switch (gRoster.Track) {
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
    table->FwdDiffCache.Init(cacheSize);

    tWorldHeader* header = static_cast<tWorldHeader*>(FILE_loadpack(wdx, 0));
    table->Header = header;
    // The compiled-out assertions count: the size of GCC's expression table follows the number of instructions, and
    // the order of its entries decides the names' stack slots.
    ASSERT(header);
    ASSERT(table->Header);
    ASSERT(*reinterpret_cast<float*>(header->Unknown00) == 9.71f);
    table->Models = reinterpret_cast<char*>(header) + 0x48;
    table->Groups = reinterpret_cast<tWorldGroupEntry*>(table->Models + header->NumModels * 8);
    table->TexFlips = reinterpret_cast<tWorldTexFlip*>(table->Groups + header->GroupsWide * header->GroupsHigh);
    table->Materials = reinterpret_cast<tWorldMaterialEntry*>(table->TexFlips + header->NumTexFlips);
    table->Rails = reinterpret_cast<char*>(table->Materials + header->NumMaterials);

    table->GroupData = static_cast<char*>(FILE_loadpack(wdf, 0));
    ASSERT(table->GroupData);
    int count = table->Header->GroupsWide * table->Header->GroupsHigh;
    table->NumGroups = count;
    table->GroupRecords = new ("TGroups", 0x80000000) char[count * sizeof(tPS2TGroup)];
    ASSERT(table->GroupRecords);
    tPS2TGroup* group = reinterpret_cast<tPS2TGroup*>(table->GroupRecords);
    tWorldGroupEntry* entry = table->Groups;
    char* wdfData = table->GroupData;
    for (int i = 0; i < table->NumGroups; i++, entry++) {
        if (entry->Unknown4) {
            group->Header = reinterpret_cast<tGroupHeader*>(wdfData + reinterpret_cast<int>(entry->Group));
            setupCourseTables(group, table->Header->NodesWide * table->Header->NodesWide);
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
    ASSERT(size);
    char* block = new ("WDR-128-align", 0) char[size + 0x7F];
    table->ModelBlock = block;
    char* models = reinterpret_cast<char*>(reinterpret_cast<int>(block + 0x7F) & ~0x7F);
    table->ModelBase = reinterpret_cast<int>(models);
    FILE_loadinto(wdr, models, 0);
    ASSERT(table->ModelBase);
    for (int m = 0; m < table->Header->NumModels; m++) {
        int* model = reinterpret_cast<int*>(m * 8 + reinterpret_cast<int>(table->Models));
        *model += table->ModelBase;
        fixupModel(reinterpret_cast<tMdrModelFile*>(*model));
    }
    loadCourseTextures(table, ssh);
    if (course != -1) {
        loadLightmaps(table, lightSsh);
    }
    loadCourseScripts(table, wfx);
    if (!gApplication.FrontEnd) {
        gPaths.loadPaths(aip);
        tUnknown165520* boxes = new ("SoundBoxes", 0x80000000) tUnknown165520;
        ASSERT(boxes);
        table->SoundBoxes = boxes;
        loadBoxGrid(boxes, wds);
    }
    reinterpret_cast<cPS2BezierMan*>(gApplication.BezierMan)->InitTables(*reinterpret_cast<short*>(reinterpret_cast<char*>(table->Header) + 0x44));
}
#endif

INCLUDE_ASM("world/coursedata", freeCourse);
#ifdef SKIP_ASM
// Frees the course (Tricky's purge).
// 97.7%: the end of the loop that clears Unknown2DC
extern "C" void freeCourse(cCourseData* table)
{
    reinterpret_cast<cPS2BezierMan*>(gApplication.BezierMan)->PurgeTables();
    if (!gApplication.FrontEnd) {
        gPaths.purgePaths();
        table->SoundBoxes->purge();
        delete table->SoundBoxes;
        table->SoundBoxes = 0;
    }
    char* header = reinterpret_cast<char*>(table->Header);
    for (int i = 0; i < 512; i++) {
        table->Unknown2DC[i] = -1;
    }
    delete[] header;
    table->Header = 0;
    table->Models = 0;
    table->Groups = 0;
    table->Materials = 0;
    table->Rails = 0;
    delete[] table->GroupData;
    table->GroupData = 0;
    delete[] table->GroupRecords;
    table->GroupRecords = 0;
    table->ModelBase = 0;
    delete[] table->ModelBlock;
    table->ModelBlock = 0;
    func_00223348(table);
    freeCourseScripts(table);
    table->FwdDiffCache.release();
}
#endif

INCLUDE_ASM("world/coursedata", loadCourseScripts);
#ifdef SKIP_ASM
inline tWorldShapeEntry* getTreeList(const tWorldScripts* scripts, int index) { return &scripts->TreeLists[index]; }
inline tWorldShapeEntry* getMeshList(const tWorldScripts* scripts, int index) { return &scripts->MeshLists[index]; }
// Loads the collision shapes of the course's models (the .wfx file): sphere trees and polygon meshes.
extern "C" void loadCourseScripts(cCourseData* table, const char* name)
{
    if (FILE_exists(name)) {
        table->Scripts = static_cast<tWorldScripts*>(FILE_loadpack(name, 0));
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
    table->Scripts->SetsOffset = reinterpret_cast<int>(table->Scripts) + table->Scripts->SetsOffset;
    table->Scripts->TreeListsOffset = reinterpret_cast<int>(table->Scripts) + table->Scripts->TreeListsOffset;
    table->Scripts->MeshListsOffset = reinterpret_cast<int>(table->Scripts) + table->Scripts->MeshListsOffset;
    table->Scripts->ScriptsOffset = reinterpret_cast<int>(table->Scripts) + table->Scripts->ScriptsOffset;
    int commands = reinterpret_cast<int>(reinterpret_cast<tWorldScriptEntry*>(table->Scripts->Scripts) + table->Scripts->NumScripts);
    for (int s = 0; s < table->Scripts->NumScripts; s++) {
        tWorldScriptEntry* script = &reinterpret_cast<tWorldScriptEntry*>(table->Scripts->Scripts)[s];
        script->Data = commands + script->Data;
    }
    int count = table->Scripts->NumTreeLists;
    if (count > 0) {
        table->SphereTrees = new ("SphereTrees", 0) tSphereTreeList[count];
        SphereTreeBufCache cache;
        int i;
        cache.initCache(0xA, 4, 2, 5);
        int treeId = 0;
        int total = 0;
        for (i = 0; i < table->Scripts->NumTreeLists; i++) {
            total += getTreeList(table->Scripts, i)->Count;
        }
        table->AllSphereTrees = new ("SphereTrees", 0) bxSphereTree[total];
        int used = 0;
        for (i = 0; i < table->Scripts->NumTreeLists; i++) {
            tWorldShapeEntry* entry = getTreeList(table->Scripts, i);
            tSphereTreeList* list = &table->SphereTrees[i];
            list->Trees = &table->AllSphereTrees[used];
            list->Count = entry->Count;
            used += list->Count;
            entry->DataOffset = reinterpret_cast<int>(table->Scripts) + entry->DataOffset;
            unsigned char* data = reinterpret_cast<unsigned char*>(entry->Data);
            for (int j = 0; j < list->Count; j++) {
                data += list->Trees[j].Load(data, treeId++);
            }
            ASSERT(reinterpret_cast<int>(data) - entry->DataOffset == entry->Size);
        }
        ASSERT(used == total);
    }

    int meshCount = table->Scripts->NumMeshLists;
    if (meshCount > 0) {
        table->PolyModelMeshes = new ("Poly Models", 0) tPolyModelMeshList[meshCount];
        int i;
        int total = 0;
        for (i = 0; i < table->Scripts->NumMeshLists; i++) {
            total += getMeshList(table->Scripts, i)->Count;
        }
        table->AllPolyModelMeshes = new ("Poly Models", 0) tPolyModelMesh[total];
        int used = 0;
        for (i = 0; i < table->Scripts->NumMeshLists; i++) {
            tWorldShapeEntry* entry = getMeshList(table->Scripts, i);
            tPolyModelMeshList* list = &table->PolyModelMeshes[i];
            list->Meshes = &table->AllPolyModelMeshes[used];
            list->Count = entry->Count;
            used += list->Count;
            entry->DataOffset = reinterpret_cast<int>(table->Scripts) + entry->DataOffset;
            char* data = entry->Data;
            for (int j = 0; j < list->Count; j++) {
                tPolyModelMesh* mesh = &list->Meshes[j];
                int* head = reinterpret_cast<int*>(data);
                int numFaces = head[0];
                int numVertices = head[1];
                int padding = head[2];
                data += 3 * sizeof(int);
                mesh->NumFaces = numFaces;
                mesh->Face = reinterpret_cast<int(*)[3]>(data);
                mesh->NumVertices = numVertices;
                data += numFaces * sizeof(int[3]);
                data += padding;
                mesh->Vertex = reinterpret_cast<t4Vector*>(data);
                data += numVertices * sizeof(t4Vector);
                mesh->Normal = reinterpret_cast<t4Vector*>(data);
                data += numFaces * sizeof(t4Vector);
            }
            ASSERT(reinterpret_cast<int>(data) - entry->DataOffset == entry->Size);
        }
        ASSERT(used == total);
    }
}
#endif

INCLUDE_ASM("world/coursedata", freeCourseScripts__FP11cCourseData);
#ifdef SKIP_ASM
// Frees the scripts and the collision shapes (Tricky's func_0025FD40).
void freeCourseScripts(cCourseData* obj)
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

INCLUDE_ASM("world/coursedata", getWScriptHeaderId__FP11cCourseDataP15tInstanceRecordi);
#ifdef SKIP_ASM
// The number of an instance's script of one kind, -1 for none.
int getWScriptHeaderId(cCourseData* table, tInstanceRecord* inst, int kind)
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

INCLUDE_ASM("world/coursedata", getWScriptScript__FP11cCourseDatai);
#ifdef SKIP_ASM
// A script by its number.
tScriptData* getWScriptScript(cCourseData* table, int script)
{
    ASSERT(script >= 0 && script < table->Scripts->NumScripts);
    return &table->Scripts->Scripts[script];
}
#endif

INCLUDE_ASM("world/coursedata", restartScript__FP11cCourseDatai);
#ifdef SKIP_ASM
// Starts one of the course's nine scripts that belong to no instance.
void restartScript(cCourseData* table, int script)
{
    if (table->Scripts) {
        ASSERT(script >= 0 && script < 9);
        new ("Script", 0x40000000) cScriptNode(kBucket_Objects, script, 0, 0, 0, 0);
    }
}
#endif

INCLUDE_ASM("world/coursedata", startGroupInstances__FP11cCourseDataP10tPS2TGroup);
#ifdef SKIP_ASM
// Retail reads the mode through the object's address here (an inline accessor), and directly in markGroupInstances.
inline int getMode(const tRaceRoster* object) { return object->Mode; }

// Marks the group's instances and starts them: an instance with a node is told, one without runs its script 0
// (Tricky's func_0025FED0).
void startGroupInstances(cCourseData* table, tPS2TGroup* group)
{
    ASSERT(group != 0);
    for (int i = 0; i < table->getNumNodes(); i++) {
        tPS2INode* node = &group->Nodes[i];
        if (node->NumModelsAndGems) {
            tGroupRef* refs = &group->Refs[node->FirstModel];
            int count = node->NumModels;
            if (getMode(&gRoster) == 3 || getMode(&gRoster) == 5) {
                count = node->NumModelsAndGems;
            }
            for (int j = 0; j < count; j++) {
                tInstanceRecord* inst = &group->Instances[refs[j].Index];
                inst->m_iFlags |= 0x100;
                if (inst->m_pActiveNode) {
                    if (inst->m_pActiveNode->isIdle() && inst->m_pActiveNode->canWakeUp()) {
                        inst->m_pActiveNode->wakeUp();
                    }
                } else {
                    int script = getWScriptHeaderId(table, inst, 0);
                    if (script != -1) {
                        startScript(script, inst);
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("world/coursedata", markGroupInstances__FP11cCourseDataP10tPS2TGroup);
#ifdef SKIP_ASM
// Marks the group's instances (Tricky's func_00260060). The assertion on the group is what keeps the compiler from
// moving the loop's constants out of it, and the one in getNumNodes() what makes the loop jump to its test.
void markGroupInstances(cCourseData* table, tPS2TGroup* group)
{
    ASSERT(group != 0);
    for (int i = 0; i < table->getNumNodes(); i++) {
        tPS2INode* node = &group->Nodes[i];
        ASSERT(node != 0);
        if (node->NumModelsAndGems) {
            tGroupRef* refs = &group->Refs[node->FirstModel];
            int count = node->NumModels;
            if (gRoster.Mode == kGameModePracticeShowoff || gRoster.Mode == kGameModeCircuitShowoff) {
                count = node->NumModelsAndGems;
            }
            for (int j = 0; j < count; j++) {
                group->Instances[refs[j].Index].m_iFlags |= 0x100;
            }
        }
    }
}
#endif

INCLUDE_ASM("world/coursedata", deactivateGroup__FP11cCourseDataP10tPS2TGroup);
#ifdef SKIP_ASM
// Unmarks the group's instances and stops them: script 2, or the node loses its focus (Tricky's func_00260108).
void deactivateGroup(cCourseData* table, tPS2TGroup* group)
{
    ASSERT(group != 0);
    for (int i = 0; i < table->getNumNodes(); i++) {
        tPS2INode* node = &group->Nodes[i];
        if (node->NumModelsAndGems) {
            tGroupRef* refs = &group->Refs[node->FirstModel];
            int count = node->NumModels;
            if (getMode(&gRoster) == 3 || getMode(&gRoster) == 5) {
                count = node->NumModelsAndGems;
            }
            for (int j = 0; j < count; j++) {
                tInstanceRecord* inst = &group->Instances[refs[j].Index];
                inst->m_iFlags &= 0xFFFFFEFF;
                if (inst->m_pActiveNode && inst->m_pActiveNode->ObjNodeType == 5) {
                    continue;
                }
                int script = getWScriptHeaderId(table, inst, kInstanceScript_OnLoseFocus);
                if (script != -1) {
                    startScript(script, inst);
                } else if (inst->m_pActiveNode) {
                    inst->m_pActiveNode->loseFocus();
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("world/coursedata", listGroupsNear__FP11cCourseDataRC8t4Vectori);
#ifdef SKIP_ASM
// Descriptive name (an inline of the original): adds the cells within count cells of a point's, and keeps the range inside the course.
static inline void addCellsAround(float x, float y, int count, int& minX, int& minY, int& maxX, int& maxY)
{
    tWorldHeader* header = gCourseData.Header;
    ASSERT(header);
    int column = EA::Math::floatToInt((x - header->OriginX + header->GroupSize) / header->GroupSize) - 1;
    int row = EA::Math::floatToInt((y - header->OriginY + header->GroupSize) / header->GroupSize) - 1;
    if (minX > column - count) {
        minX = column - count;
    }
    if (maxX < column + count) {
        maxX = column + count;
    }
    if (minY > row - count) {
        minY = row - count;
    }
    if (maxY < row + count) {
        maxY = row + count;
    }
    if (minX < 0) {
        minX = 0;
    }
    if (header->GroupsWide - 1 < maxX) {
        maxX = header->GroupsWide - 1;
    }
    if (minY < 0) {
        minY = 0;
    }
    if (header->GroupsHigh - 1 < maxY) {
        maxY = header->GroupsHigh - 1;
    }
}
// Lists the groups within count cells of a position as the groups in view (Tricky's func_00260278).
void listGroupsNear(cCourseData* obj, const t4Vector& position, int count)
{
    int minX = 0x7FFFFFFF;
    int maxX = 0;
    int minY = 0x7FFFFFFF;
    int maxY = 0;
    obj->clearGroups();
    addCellsAround(position.Vector.X, position.Vector.Y, count, minX, minY, maxX, maxY);
    for (int i = minX; i <= maxX; i++) {
        for (int j = minY; j <= maxY; j++) {
            tPS2TGroup* group = obj->findGroup(getGroupIndex(obj, i, j));
            if (group) {
                obj->addGroup(group);
            }
        }
    }
}
#endif

INCLUDE_ASM("world/coursedata", clipGroups);
#ifdef SKIP_ASM
// Descriptive name: whether a box is out of the view.
static inline bool isOutOfView(const t4Vector& min, const t4Vector& max)
{
    if (gPS2GraphicsMan.ClipBoxToView(min, max) == 1) {
        return true;
    }
    return false;
}

// Clips the groups in view and their nodes against the view.
extern "C" void clipGroups(cCourseData* table)
{
    tPS2TGroup* group;
    for (int i = 0; i < 0xA2 && (group = table->GroupsInView.getGroup(i)) != 0; i++) {
        tGroupHeader* header = group->Header;
        t4Vector min;
        t4Vector max;
        min = t4Vector(header->BBoxMin, 1.0f);
        max = t4Vector(header->BBoxMax, 1.0f);
        if (gPS2GraphicsMan.ClipBoxToView(min, max) == 1) {
            group->InView = 0;
            continue;
        }
        group->InView = 1;
        group->NodesInView = 0;
        for (int n = 0; n < gCourseData.getNumNodes(); n++) {
            tPS2INode* node = &group->Nodes[n];
            if (node->isEmpty()) {
                continue;
            }
            t4Vector nodeMin = t4Vector(node->BBoxMin, 1.0f);
            t4Vector nodeMax = t4Vector(node->BBoxMax, 1.0f);
            if (!isOutOfView(nodeMin, nodeMax)) {
                group->NodesInView |= 1 << n;
            }
        }
    }
}
#endif

INCLUDE_ASM("world/coursedata", loadCourseTextures__FP11cCourseDataPCc);
#ifdef SKIP_ASM
// Loads the course's textures and turns the texture numbers of its materials into the loaded ones.
void loadCourseTextures(cCourseData* table, const char* name)
{
    int first = addShapeTextures(table, name);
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

INCLUDE_ASM("world/coursedata", loadLightmaps__FP11cCourseDataPCc);
#ifdef SKIP_ASM
// Loads the course's light maps, and keeps the number of the first.
void loadLightmaps(cCourseData* table, const char* name)
{
    table->FirstLightmap = loadShapeTextures(table, name);
}
#endif

INCLUDE_ASM("world/coursedata", func_00223348__FP11cCourseData);
#ifdef SKIP_ASM
void func_00223348(cCourseData* table)
{
}
#endif

INCLUDE_ASM("world/coursedata", getTexFlip__FP13cCourseRefMani);
#ifdef SKIP_ASM
// The first argument is the course data (see the header).
tTexFlipRecord* getTexFlip(cCourseRefMan* man, int id)
{
    cCourseData* table = reinterpret_cast<cCourseData*>(man);
    ASSERT(id != -1);
    return reinterpret_cast<tTexFlipRecord*>(&table->TexFlips[id]);
}
#endif

INCLUDE_ASM("world/coursedata", getRailResource__FP13cCourseRefMani);
#ifdef SKIP_ASM
// The record of a rail or spline.
tRailResource* getRailResource(cCourseRefMan* man, int id)
{
    cCourseData* table = reinterpret_cast<cCourseData*>(man);
    ASSERT(id != -1);
    return reinterpret_cast<tRailResource*>(table->Rails + id * 0x34);
}
#endif

INCLUDE_ASM("world/coursedata", addShapeTextures__FP11cCourseDataPCc);
#ifdef SKIP_ASM
// Makes a texture of every image of a shape file; the number of the first.
int addShapeTextures(cCourseData* table, const char* name)
{
    SHAPEFILE* file = static_cast<SHAPEFILE*>(FILE_loadpack(name, 0x10));
    ASSERT(file->num <= 0x200);
    int first = -1;
    for (int i = 0; i < file->num; i++) {
        char shapeName[5];
        memset(shapeName, 0, sizeof(shapeName));
        SHAPE_name(file, i, shapeName);
        SHAPE* shape = static_cast<SHAPE*>(SHAPE_pointer(file, i));
        if (shape) {
            int texture = gGraphicsMan.AddTexture(shape, shapeName, 0);
            if (first == -1) {
                first = texture;
            }
        }
    }
    REAL__MEM_free(file);
    return first;
}
#endif

INCLUDE_ASM("world/coursedata", loadShapeTextures__FP11cCourseDataPCc);
#ifdef SKIP_ASM
// The same, or -1 without the file.
int loadShapeTextures(cCourseData* table, const char* name)
{
    if (!FILE_exists(name)) {
        return -1;
    }
    SHAPEFILE* file = static_cast<SHAPEFILE*>(FILE_loadpack(name, 0x10));
    ASSERT(file != 0);
    int first = -1;
    for (int i = 0; i < file->num; i++) {
        char shapeName[5];
        memset(shapeName, 0, sizeof(shapeName));
        SHAPE_name(file, i, shapeName);
        SHAPE* shape = static_cast<SHAPE*>(SHAPE_pointer(file, i));
        if (shape) {
            int texture = gGraphicsMan.AddTexture(shape, shapeName, 0);
            if (first == -1) {
                first = texture;
            }
        }
    }
    REAL__MEM_free(file);
    return first;
}
#endif

INCLUDE_ASM("world/coursedata", getINodeAt__11cCourseDataRC8t4VectorPiT2);
#ifdef SKIP_ASM
// The node of the grid under a position, and the node's column and row.
tPS2INode* cCourseData::getINodeAt(const t4Vector& position, int* x, int* y)
{
    tWorldHeader* header = Header;
    if (!header) {
        return 0;
    }
    int nodeSize = header->GroupSize / header->NodesWide;
    const float* place = &position.Vector.X;
    float dy = place[1] - header->OriginY;
    float dx = place[0] - header->OriginX;
    *x = static_cast<int>(dx / nodeSize);
    *y = static_cast<int>(dy / nodeSize);
    return getINode(*x, *y);
}
#endif

INCLUDE_ASM("world/coursedata", getINode__11cCourseDataii);
#ifdef SKIP_ASM
// The node at a column and row, counted over the whole course; 0 outside or while its group isn't loaded.
tPS2INode* cCourseData::getINode(int x, int y)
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

INCLUDE_ASM("world/coursedata", getSphereTreeInfo__11cCourseDataG11tInstanceId);
#ifdef SKIP_ASM
// Descriptive name: one of the course's lists of collision trees.
static inline tSphereTreeList* getSphereTreeList(cCourseData* course, int index)
{
    ASSERT(index >= 0);
    return &course->SphereTrees[index];
}

// The collision trees of an instance's model.
tSphereTreeList* cCourseData::getSphereTreeInfo(tInstanceId id)
{
    return getSphereTreeList(this, getTreeList(findCourseInstance(&gCourseData, id)));
}
#endif

INCLUDE_ASM("world/coursedata", func_00223748);
#ifdef SKIP_ASM
extern "C" int func_00223748(cCourseData* table, tInstanceId id)
{
    tPS2TGroup* group = table->getSection(id.Section);
    int result = 0;
    if (!group) {
        result = 0;
    }
    ASSERT(table);
    return result;
}
#endif

INCLUDE_ASM("world/coursedata", getPatch__FP11cCourseDataiii);
#ifdef SKIP_ASM
// A patch of a node (Tricky's func_00260CB8).
tPatchRecord* getPatch(cCourseData* table, int section, int node, int patch)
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

INCLUDE_ASM("world/coursedata", findCourseInstance__FP11cCourseDataG11tInstanceId);
#ifdef SKIP_ASM
// An instance by its group and its place there, or 0.
tInstanceRecord* findCourseInstance(cCourseData* table, tInstanceId id)
{
    tPS2TGroup* group = table->getSection(id.Section);
    if (group && id.Index < group->Header->NumInstances) {
        return &group->Instances[id.Index];
    }
    return 0;
}
#endif

INCLUDE_ASM("world/coursedata", getSplineSegment__FP11cCourseDataPC11tInstanceId);
#ifdef SKIP_ASM
// A segment by its group and its place there.
cSplineSegment* getSplineSegment(cCourseData* table, const tInstanceId* ref)
{
    tPS2TGroup* group = table->getSection(ref->Section);
    return reinterpret_cast<cSplineSegment*>(reinterpret_cast<char*>(group->Unknown18) + ref->Index * 0x80);
}
#endif

INCLUDE_ASM("world/coursedata", getSplineSegment__FP13cCourseRefManPi);
#ifdef SKIP_ASM
// A spline segment from its reference. The first argument is the course data (see the header).
cSplineSegment* getSplineSegment(cCourseRefMan* man, int* ref)
{
    cCourseData* table = reinterpret_cast<cCourseData*>(man);
    const tInstanceId* id = reinterpret_cast<const tInstanceId*>(ref);
    tPS2TGroup* group = table->getSection(id->Section);
    return reinterpret_cast<cSplineSegment*>(reinterpret_cast<char*>(group->Segments) + id->Index * 0x80);
}
#endif

INCLUDE_ASM("world/coursedata", getINodeInGroup__11cCourseDataPC10tPS2TGroupff);
#ifdef SKIP_ASM
// Descriptive name: a value kept inside a range, as in Tricky's tu_0025EDF0.
inline int clampCell(int value, int low, int high)
{
    return value < low ? low : high < value ? high : value;
}

tPS2INode* cCourseData::getINodeInGroup(const tPS2TGroup* group, float x, float y)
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
cCourseData gCourseData;
#endif
INCLUDE_ASM("world/coursedata", _GLOBAL_$D$__15cPatchGroupList);

INCLUDE_ASM("world/coursedata", _GLOBAL_$I$__15cPatchGroupList);

// The file's tail: its copies of inline functions.
INCLUDE_ASM("world/coursedata", isGroupFree__11cCourseDatai);
#ifdef SKIP_ASM
// Whether a group isn't loaded.
bool cCourseData::isGroupFree(int index)
{
    ASSERT(Header != 0);
    return Groups[index].Group == 0;
}
#endif

INCLUDE_ASM("world/coursedata", addGroup__11cCourseDataP10tPS2TGroup);
#ifdef SKIP_ASM
// Adds a group to those in view.
void cCourseData::addGroup(tPS2TGroup* group)
{
    GroupsInView.addGroup(group);
}
#endif

INCLUDE_ASM("world/coursedata", clearGroups__11cCourseData);
#ifdef SKIP_ASM
// Empties the list of the groups in view.
void cCourseData::clearGroups()
{
    GroupsInView.clear();
}
#endif

INCLUDE_ASM("world/coursedata", _$_18tPolyModelMeshList);
#ifdef SKIP_ASM
tPolyModelMeshList::~tPolyModelMeshList()
{
}
#endif

INCLUDE_ASM("world/coursedata", _$_15tSphereTreeList);
#ifdef SKIP_ASM
tSphereTreeList::~tSphereTreeList()
{
}
#endif

INCLUDE_ASM("world/coursedata", _$_15cPatchGroupList);
#ifdef SKIP_ASM
cPatchGroupList::~cPatchGroupList()
{
}
#endif

// This file's copy of SphereTreeBufCache's destructor (the first is intersect/tree's, 0x20FF78).
INCLUDE_ASM("world/coursedata", func_00223B18);
// compiled as: _$_18SphereTreeBufCache
#ifdef SKIP_ASM
SphereTreeBufCache::~SphereTreeBufCache()
{
}
#endif

INCLUDE_ASM("world/coursedata", courseDataFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's two copies of the inline that frees a block: to the pool it came from, or to REAL (the files that
// use both delete and delete[] have two).
void courseDataFreeBlock(void* block)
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

INCLUDE_ASM("world/coursedata", courseDataFreeArray__FPv);
#ifdef SKIP_ASM
void courseDataFreeArray(void* block)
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
