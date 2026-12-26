// The course's data (the global gCourseData) and the records it serves. The functions follow SSX Tricky's; member names
// that Tricky does not have are descriptive.
#ifndef WORLD_COURSEDATA_H
#define WORLD_COURSEDATA_H

#include "common.h"
#include "bxassert.h"
#include "intersect/aifwddiff.h"
#include "math/eamath.h"
#include "math/vector.h"

struct bxSphereTree;
struct cSplineSegment;
struct tInstanceRecord; // object/counternode.h
struct tMdrModelFile;   // render/mdrmodel.h
struct tPolyModelMesh;  // intersect/worldinttypes.h
struct tSplineRecord;   // object/spline3d.h
struct tBoarderRenderVector;
struct tLightMats; // render/ps2graphicsman.h
struct tScriptData;
struct tTexFlipRecord;

#include "object/instanceid.h"

// The header of the course (descriptive name): the grid of terrain groups. Only what decompiled code reads.
struct tWorldHeader {
    /* 0x00 */ float Version; // 9.71
    /* 0x04 */ char Unknown04[8]; // nothing reads it
    /* 0x0C */ float OriginX; // the corner of the grid
    /* 0x10 */ float OriginY;
    /* 0x14 */ char Unknown14[0x10]; // nothing reads it
    /* 0x24 */ int GroupSize; // the side of a group, in world units
    /* 0x28 */ int GroupsWide;
    /* 0x2C */ int GroupsHigh;
    /* 0x30 */ int NumModels;
    /* 0x34 */ int NumMaterials;
    /* 0x38 */ int NumTexFlips;
    /* 0x3C */ char Unknown3C[4]; // nothing reads it
    /* 0x40 */ short NodeSize; // the side of a node in metres; descriptive name
    /* 0x42 */ short NodesWide; // a group is this many nodes on a side
    /* 0x44 */ short LightmapSize; // what cPS2BezierMan::InitTables builds its tables for
    /* 0x46 */ short Unknown46; // nothing reads it
    // The models, the groups, the animated materials, the materials and the rails follow (loadCourse).
};

// A node of a group's grid (Tricky's tPS2INode; this game's layout). Size 0x30.
struct tPS2INode {
    // Nothing in it (Tricky's inline).
    bool isEmpty() const { return NumPatches == 0 && NumModelsAndGems == 0 && NumLightsCrossing == 0 && NumSplines == 0; }

    /* 0x00 */ short NumPatches;
    /* 0x02 */ short NumModels;
    /* 0x04 */ short NumModelsAndGems;
    /* 0x06 */ short NumLights; // descriptive name
    /* 0x08 */ short NumLightsCrossing; // the lights that reach into it, those of other groups too (SSX Tricky's name)
    /* 0x0A */ short NumSplines; // pieces of splines
    /* 0x0C */ short Unknown0C; // nothing reads it; in this place Tricky counts the particle models
    /* 0x0E */ short FirstPatch; // in the group's references
    /* 0x10 */ short FirstModel; // in the group's references
    /* 0x12 */ short FirstLight; // in the group's references; descriptive name
    /* 0x14 */ short FirstLightCrossing; // in the group's references; descriptive name
    /* 0x16 */ short FirstSpline; // in the group's references; descriptive name
    /* 0x18 */ t3Vector BBoxMin;
    /* 0x24 */ t3Vector BBoxMax;
};

// What a node lists (descriptive name): a patch, an instance, a light or a piece of a spline. Size 0x4.
struct tGroupRef {
    /* 0x0 */ unsigned short Section; // the group it is in; read for the lights, which can be another group's
    /* 0x2 */ unsigned short Index; // its place there
};

// The header of a group's data (descriptive name).
struct tGroupHeader {
    /* 0x00 */ char Unknown00[0xC]; // nothing reads it
    /* 0x0C */ t3Vector BBoxMin;
    /* 0x18 */ t3Vector BBoxMax;
    /* 0x24 */ short NumInstances;
    /* 0x26 */ short NumPatches;
    /* 0x28 */ short NumLights;
    /* 0x2A */ short NumSegments;
    /* 0x2C */ short NumRefs;
};

// A terrain group as loaded (Tricky's tPS2TGroup; this game's layout). The records are in the group's data.
struct tPS2TGroup {
    /* 0x00 */ tGroupHeader* Header;
    /* 0x04 */ tPS2INode* Nodes;
    /* 0x08 */ tGroupRef* Refs;
    /* 0x0C */ tInstanceRecord* Instances; // 0x110 bytes each
    /* 0x10 */ tPatchRecord* Patches;      // 0x1C0 bytes each
    /* 0x14 */ int Lights;
    /* 0x18 */ cSplineSegment* Unknown18; // 0x80 bytes each; setupCourseTables leaves it out, and nothing calls its reader
    /* 0x1C */ cSplineSegment* Segments;  // the spline segments, 0x80 bytes each
    tPS2INode* getNode(int index) { return &Nodes[index]; } // descriptive name

    /* 0x20 */ int NodesInView;            // a bit for each node
    /* 0x24 */ int InView;
};

// An entry of the course's table of groups. Size 0x8.
struct tWorldGroupEntry {
    /* 0x0 */ tPS2TGroup* Group; // null while the group is not loaded
    /* 0x4 */ int HasGroup; // 0 for a cell without one (descriptive name)
};

// The scripts of an instance, by kind (descriptive name). Size 0x1C.
struct tScriptSet {
    /* 0x0 */ int Scripts[7];
};

// The scripts of a course as this game's code reads them (descriptive name; object/scriptnode.h still has Tricky's
// tCourseScripts).
struct tWorldScripts { // in the file the pointers are offsets
    /* 0x00 */ float Version; // 1.01
    /* 0x04 */ char Unknown04[4]; // nothing reads it
    /* 0x08 */ int NumSets;
    /* 0x0C */ union { int SetsOffset; tScriptSet* Sets; };
    /* 0x10 */ int NumTreeLists;
    /* 0x14 */ union { int TreeListsOffset; struct tWorldShapeEntry* TreeLists; };
    /* 0x18 */ int NumMeshLists;
    /* 0x1C */ union { int MeshListsOffset; struct tWorldShapeEntry* MeshLists; };
    /* 0x20 */ int NumScripts;
    /* 0x24 */ union { int ScriptsOffset; tScriptData* Scripts; }; // 8 bytes each
};

// A material of the course. Size 0xC.
struct tWorldMaterial {
    /* 0x0 */ int Flags; // 1 sorted by alpha, with 0x20 by depth, 0x10 first
    /* 0x4 */ short Texture; // -1 for none
    /* 0x6 */ short TexFlip; // the id of its texture flip, -1 for none
    /* 0x8 */ char Unknown8[4]; // nothing reads it
};

// An entry of the course's table of models; in the file it is an offset. Size 0x8.
struct tWorldModelEntry {
    /* 0x0 */ tMdrModelFile* Model;
    /* 0x4 */ int Unknown4; // nothing reads it
};

// The textures of an animated material. Size 0x14.
struct tWorldTexFlip {
    /* 0x0 */ int Count;
    /* 0x4 */ short Textures[8];
};

// The collision trees of one model (unnamed). Size 0x8.
struct tSphereTreeList {
    tSphereTreeList()
    {
        Count = 0;
        Trees = 0;
    }
    ~tSphereTreeList();

    /* 0x0 */ bxSphereTree* Trees;
    /* 0x4 */ int Count;
};

// The collision meshes of one model (unnamed). Size 0x8.
struct tPolyModelMeshList {
    tPolyModelMeshList()
    {
        Count = 0;
        Meshes = 0;
    }
    ~tPolyModelMeshList();

    /* 0x0 */ tPolyModelMesh* Meshes;
    /* 0x4 */ int Count;
};

enum { kMaxPatchGroups = 0xA2 }; // descriptive name

// A list of terrain groups (unnamed). A null entry ends it. Size 0x28C.
class cPatchGroupList {
public:
    cPatchGroupList();
    ~cPatchGroupList();
    void clear(); // empties it
    tPS2TGroup* getGroup(int index);
    void addGroup(tPS2TGroup* group); // adds one

    /* 0x000 */ tPS2TGroup* Groups[kMaxPatchGroups];
    /* 0x288 */ int Count;
};

// The course data the world nodes read (unnamed). 0xAEC bytes or more (the purge reads 0xAE8).
class cCourseData {
public:
    cCourseData();
    ~cCourseData();

    // The nodes of a group. An inline function with an assertion: retail's loops over the nodes jump to their test,
    // which the compiler does when the test holds a label and so cannot be copied in front of the loop.
    int getNumNodes() const
    {
        ASSERT(Header != 0);
        return Header->NodesWide * Header->NodesWide;
    }
    // Descriptive name.
    int getNumGroups() const { return Header ? NumGroups : 0; }
    // A group by its number in the table, or null (inline in every user).
    tPS2TGroup* getGroup(int index)
    {
        ASSERT(index >= 0 && index < NumGroups);
        return Groups[index].Group;
    }
    // A group of the grid, or null while it is not loaded.
    tPS2TGroup* findGroup(int index)
    {
        ASSERT(index >= 0 && index < NumGroups);
        return isSectionEmpty(index) ? 0 : Groups[index].Group;
    }
    // The same for a number from the course's data, where 0xFFFF is none.
    tPS2TGroup* getSection(int section)
    {
        if (section == 0xFFFF) {
            return 0;
        }
        return getGroup(section);
    }

    // Whether a group of the table is not loaded. A header function that retail does not inline: each file that
    // uses it has a copy, and the calls go to the first, intersect/intersect's.
    bool isSectionEmpty(int index);
    bool isGroupFree(int index); // world/coursedata's copy
    // Looks the patch up in FwdDiffCache (an inline wrapper: intersect/worldinttypes has the copy).
    void GetFwdDiff(const tPatchRecord* patch, tAIFwdDiff** diff);
    // The node of the grid the point is in, or 0; x and y are set to its cell, counted over the whole course.
    tPS2INode* getINodeAt(const t4Vector& position, int* x, int* y);
    tPS2INode* getINode(int x, int y);
    tSphereTreeList* getSphereTreeInfo(tInstanceId id);
    // The group's node at x and y, which are relative to the group's centre and kept inside the group.
    tPS2INode* getINodeInGroup(const tPS2TGroup* group, float x, float y);
    void addGroup(tPS2TGroup* group); // adds to the groups in view
    void clearGroups();                  // empties them

    /* 0x000 */ tWorldHeader* Header;
    /* 0x004 */ char* GroupData;    // the .wdf file: what the groups point into
    /* 0x008 */ char* GroupRecords; // the tPS2TGroups themselves ("TGroups")
    /* 0x00C */ tWorldGroupEntry* Groups;
    /* 0x010 */ int ModelBase;       // where the .wdr file is in ModelBlock: 128-aligned
    /* 0x014 */ char* ModelBlock;
    /* 0x018 */ tWorldModelEntry* Models;
    /* 0x01C */ tWorldTexFlip* TexFlips;
    /* 0x020 */ tWorldMaterial* Materials;
    /* 0x024 */ char* Rails; // the rails and splines, 0x34 bytes each
    /* 0x028 */ tWorldScripts* Scripts;
    /* 0x02C */ tSphereTreeList* SphereTrees;
    /* 0x030 */ bxSphereTree* AllSphereTrees; // the trees the entries of SphereTrees share out (Tricky's)
    /* 0x034 */ tPolyModelMeshList* PolyModelMeshes;
    /* 0x038 */ tPolyModelMesh* AllPolyModelMeshes;
    /* 0x03C */ cAIFwdDiffCache FwdDiffCache; // descriptive name
    /* 0x050 */ cPatchGroupList GroupsInView;    // the groups in view
    /* 0x2DC */ int Unknown2DC[512];          // -1 when it is built and when the course is purged
    /* 0xADC */ int UnknownADC; // 0 from the start; nothing reads it, nor the table before it
    /* 0xAE0 */ int FirstLightmap; // the texture number of the first image of the course's light map file
    /* 0xAE4 */ int NumGroups;
    /* 0xAE8 */ struct tSoundBoxGrid* SoundBoxes; // sound/soundbox.h
};
extern cCourseData gCourseData;

// The functions below are plain functions in SSX Tricky's decomp, which this one follows; they take the course data
// as their first argument.

// The script of one kind for an instance, or -1.
int getWScriptHeaderId(cCourseData* table, tInstanceRecord* inst, int kind);
tScriptData* getWScriptScript(cCourseData* table, int script);
// The course's scripts that belong to no instance, by when cAI starts them (descriptive names; 2, 4 and 5 are not
// started by it).
enum {
    kCourseScript_Countdown = 0,
    kCourseScript_Go = 1,
    kCourseScript_NoCountdown = 3, // in place of the two above
    kCourseScript_Race = 6, // the race modes, and the knockdown and demo modes
    kCourseScript_Showoff = 7,
    kCourseScript_Freeride = 8 // the lessons and the timed practice too
};
void restartScript(cCourseData* table, int script);
void markGroupInstances(cCourseData* table, tPS2TGroup* group);
void freeCourseScripts(cCourseData* table);
void loadCourseTextures(cCourseData* table, const char* name);
void loadLightmaps(cCourseData* table, const char* name);
void func_00223348(cCourseData* table); // empty; called at the end of the course's models
tTexFlipRecord* getTexFlip(cCourseData* table, int id);
tSplineRecord* getRailResource(cCourseData* table, int id);
// Loads every image of a shape file as a texture; returns the first one's number.
int addShapeTextures(cCourseData* table, const char* name);
int loadShapeTextures(cCourseData* table, const char* name); // the same, or -1 without the file
tPatchRecord* getPatch(cCourseData* table, int section, int node, int patch);
tInstanceRecord* findCourseInstance(cCourseData* table, tInstanceId id);
cSplineSegment* getSplineSegment(cCourseData* table, const tInstanceId* ref);
cSplineSegment* getSplineSegment(cCourseData* table, int* ref);

// The lights at a position: the ambient colour, and three colours and directions (intersect/pointqueries).
void getCourseLight(cCourseData* table, const t4vect* position, tBoarderRenderVector* ambient,
                    tBoarderRenderVector* colours, tBoarderRenderVector* directions);
// Draws an instance with a transform and lights of the caller's (main/gamerender).
void renderInstance(cCourseData* table, tInstanceRecord* instance, const t4Matrix* transform, tLightMats* lights);

// Widens a range of the grid's columns and rows by the cells beside the point's.
inline void addToCellRange(float x, float y, int& minX, int& minY, int& maxX, int& maxY)
{
    tWorldHeader* header = gCourseData.Header;
    ASSERT(header);
    int column = EA::Math::floatToInt((x - header->OriginX + header->GroupSize) / header->GroupSize);
    int row = EA::Math::floatToInt((y - header->OriginY + header->GroupSize) / header->GroupSize);
    if (column - 2 < minX) {
        minX = column - 2;
    }
    if (maxX < column) {
        maxX = column;
    }
    if (row - 2 < minY) {
        minY = row - 2;
    }
    if (maxY < row) {
        maxY = row;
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

// The number of a cell's group (SSX Tricky's name).
inline int getGroupIndex(cCourseData* table, int x, int y)
{
    tWorldHeader* header = table->Header;
    ASSERT(header);
    return y * header->GroupsWide + x;
}

// The group of a cell, or 0 (SSX Tricky's name).
inline tPS2TGroup* getGroup(cCourseData* table, int x, int y) { return table->findGroup(getGroupIndex(table, x, y)); }

struct t4Vector;
void startGroupInstances(cCourseData* table, tPS2TGroup* group);
void deactivateGroup(cCourseData* table, tPS2TGroup* group);
extern "C" void freeCourse(cCourseData* table);
extern "C" void loadCourse(cCourseData* table, int course);
void listGroupsNear(cCourseData* obj, const t4Vector& position, int count);
extern "C" void clipGroups(cCourseData* table, const t4Vector& position, float distance);

#endif /* WORLD_COURSEDATA_H */
