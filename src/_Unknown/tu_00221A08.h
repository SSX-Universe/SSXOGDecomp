// This game's layout of the course data object (the global at 0x299CC8) and of the records it serves, written
// from the assembly of _Unknown/tu_00221A08 and of the world intersection files. It has the include guard of
// object/objunknown346488.h, which still has SSX Tricky's layout of the class: a file includes one of the two, this
// one first. The classes keep Tricky's placeholder names where the code is the same; member names that Tricky does
// not have are descriptive.
#ifndef OBJECT_OBJUNKNOWN346488_H
#define OBJECT_OBJUNKNOWN346488_H

#include "common.h"
#include "bxassert.h"
#include "intersect/aifwddiff.h"
#include "math/vector.h"

struct bxSphereTree;
class cAIUnknownRefMan;
struct tAIUnknownRef80;
struct tInstanceRecord; // object/counternode.h
struct tPolyModelMesh;  // intersect/worldinttypes.h
struct tRailResource;
struct tScriptData;
struct tTexFlipRecord;

#include "object/instanceid.h"

// The header of the course (descriptive name): the grid of terrain groups. Only what decompiled code reads.
struct tWorldHeader {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ float OriginX; // the corner of the grid
    /* 0x10 */ float OriginY;
    /* 0x14 */ char Unknown14[0x10];
    /* 0x24 */ int GroupSize; // the side of a group, in world units
    /* 0x28 */ int GroupsWide;
    /* 0x2C */ int GroupsHigh;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int NumMaterials;
    /* 0x38 */ int NumTexFlips;
    /* 0x3C */ char Unknown3C[6];
    /* 0x42 */ short NodesWide; // a group is this many nodes on a side
};

// A node of a group's grid (Tricky's tPS2INode; this game's layout). Size 0x30.
struct tPS2INode {
    // Nothing in it (Tricky's inline).
    bool isEmpty() const { return NumPatches == 0 && NumModelsAndGems == 0 && Unknown08 == 0; }

    /* 0x00 */ short NumPatches;
    /* 0x02 */ short NumModels;
    /* 0x04 */ short NumModelsAndGems;
    /* 0x06 */ short Unknown06;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ short Unknown0C;
    /* 0x0E */ short FirstPatch; // in the group's references
    /* 0x10 */ short FirstModel; // in the group's references
    /* 0x12 */ char Unknown12[6];
    /* 0x18 */ t3Vector BBoxMin;
    /* 0x24 */ t3Vector BBoxMax;
};

// What a node lists (descriptive name): the index of a patch or of an instance of the group. Size 0x4.
struct tGroupRef {
    /* 0x0 */ unsigned short Unknown0;
    /* 0x2 */ unsigned short Index;
};

// The header of a group's data (descriptive name).
struct tGroupHeader {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ t3Vector BBoxMin;
    /* 0x18 */ t3Vector BBoxMax;
    /* 0x24 */ short NumInstances;
};

// A terrain group as loaded (Tricky's tPS2TGroup; this game's layout). The records are in the group's data.
struct tPS2TGroup {
    /* 0x00 */ tGroupHeader* Header;
    /* 0x04 */ tPS2INode* Nodes;
    /* 0x08 */ tGroupRef* Refs;
    /* 0x0C */ tInstanceRecord* Instances; // 0x110 bytes each
    /* 0x10 */ tPatchRecord* Patches;      // 0x1C0 bytes each
    /* 0x14 */ int Unknown14;
    /* 0x18 */ tAIUnknownRef80* Unknown18; // 0x80 bytes each
    /* 0x1C */ tAIUnknownRef80* Segments;  // the spline segments, 0x80 bytes each
    /* 0x20 */ int NodesInView;            // a bit for each node
    /* 0x24 */ int InView;
};

// An entry of the course's table of groups. Size 0x8.
struct tWorldGroupEntry {
    /* 0x0 */ tPS2TGroup* Group; // null while the group is not loaded
    /* 0x4 */ int Unknown4;
};

// The scripts of an instance, by kind (descriptive name). Size 0x1C.
struct tScriptSet {
    /* 0x0 */ int Scripts[7];
};

// The scripts of a course as this game's code reads them (descriptive name; object/scriptnode.h still has Tricky's
// tCourseScripts).
struct tWorldScripts {
    /* 0x00 */ char Unknown00[8];
    /* 0x08 */ int NumSets;
    /* 0x0C */ tScriptSet* Sets;
    /* 0x10 */ int NumTreeLists;
    /* 0x14 */ struct tWorldShapeEntry* TreeLists;
    /* 0x18 */ int NumMeshLists;
    /* 0x1C */ struct tWorldShapeEntry* MeshLists;
    /* 0x20 */ int NumScripts;
    /* 0x24 */ tScriptData* Scripts; // 8 bytes each
};

// A material of the course. Size 0xC.
struct tWorldMaterialEntry {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ short Texture; // -1 for none
    /* 0x6 */ short TexFlip;
    /* 0x8 */ int Unknown8;
};

// The textures of an animated material. Size 0x14.
struct tWorldTexFlip {
    /* 0x0 */ int Count;
    /* 0x4 */ short Textures[8];
};

// The collision trees of one model (unnamed). Size 0x8.
struct tSphereTreeList {
    tSphereTreeList() : Trees(0), Count(0) {}
    ~tSphereTreeList();

    /* 0x0 */ bxSphereTree* Trees;
    /* 0x4 */ int Count;
};

// The collision meshes of one model (unnamed). Size 0x8.
struct tPolyModelMeshList {
    tPolyModelMeshList() : Meshes(0), Count(0) {}
    ~tPolyModelMeshList();

    /* 0x0 */ tPolyModelMesh* Meshes;
    /* 0x4 */ int Count;
};

// A list of up to 0xA2 terrain groups (unnamed). A null entry ends it. Size 0x28C.
class cUnknown25EC60 {
public:
    cUnknown25EC60();
    ~cUnknown25EC60();
    void func_00221A30(); // empties it
    tPS2TGroup* func_00221A60(int index);
    void func_00221A78(tPS2TGroup* group); // adds one

    /* 0x000 */ tPS2TGroup* Groups[0xA2];
    /* 0x288 */ int Count;
};

// The course data the world nodes read (unnamed). 0xAEC bytes or more (the purge reads 0xAE8).
class cObjUnknown346488 {
public:
    cObjUnknown346488();
    ~cObjUnknown346488();

    // The nodes of a group. An inline function with an assertion: retail's loops over the nodes jump to their test,
    // which the compiler does when the test holds a label and so cannot be copied in front of the loop.
    int getNumNodes() const
    {
        ASSERT(Header != 0);
        return Header->NodesWide * Header->NodesWide;
    }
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
        return func_0021F730(index) ? 0 : Groups[index].Group;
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
    // uses it has a copy, and the calls go to the first, _Unknown/tu_0021E000's.
    bool func_0021F730(int index);
    bool func_00223A88(int index); // _Unknown/tu_00221A08's copy
    // Looks the patch up in FwdDiffCache (an inline wrapper: intersect/worldinttypes has the copy).
    void func_00220608(const tPatchRecord* patch, tAIFwdDiff** diff);
    // The node of the grid the point is in, or 0; x and y are set to its cell, counted over the whole course.
    tPS2INode* func_00223530(const t4Vector& position, int* x, int* y);
    tPS2INode* func_002235B8(int x, int y);
    tSphereTreeList* func_002236E8(tInstanceId id);
    // The group's node at x and y, which are relative to the group's centre and kept inside the group.
    tPS2INode* func_00223900(const tPS2TGroup* group, float x, float y);
    void func_00223AA8(tPS2TGroup* group); // adds to the groups in view
    void func_00223AB0();                  // empties them

    /* 0x000 */ tWorldHeader* Header;
    /* 0x004 */ char* Unknown004; // four blocks freed with delete[] when the course is purged
    /* 0x008 */ char* Unknown008;
    /* 0x00C */ tWorldGroupEntry* Groups;
    /* 0x010 */ int Unknown010;
    /* 0x014 */ char* Unknown014;
    /* 0x018 */ int Unknown018; // the models (object/railmannode)
    /* 0x01C */ tWorldTexFlip* TexFlips;
    /* 0x020 */ tWorldMaterialEntry* Materials;
    /* 0x024 */ char* Unknown024; // the rails and splines, 0x34 bytes each
    /* 0x028 */ tWorldScripts* Scripts;
    /* 0x02C */ tSphereTreeList* SphereTrees;
    /* 0x030 */ bxSphereTree* AllSphereTrees; // the trees the entries of SphereTrees share out (Tricky's)
    /* 0x034 */ tPolyModelMeshList* PolyModelMeshes;
    /* 0x038 */ tPolyModelMesh* AllPolyModelMeshes;
    /* 0x03C */ cAIFwdDiffCache FwdDiffCache; // descriptive name
    /* 0x050 */ cUnknown25EC60 Unknown050;    // the groups in view
    /* 0x2DC */ int Unknown2DC[512];          // -1 when it is built and when the course is purged
    /* 0xADC */ int UnknownADC;
    /* 0xAE0 */ int UnknownAE0; // the first texture of the second shape file
    /* 0xAE4 */ int NumGroups;
    /* 0xAE8 */ struct tUnknown165520* SoundBoxes;
};
extern cObjUnknown346488 D_00299CC8;

// The functions below are plain functions in SSX Tricky's decomp, which this one follows; they take the course data
// as their first argument. Three of them were named with Tricky's cAIUnknownRefMan as that argument's type before
// this file was split (func_00223350, func_00223368, func_002238B8): it is the same object.

// The script of one kind for an instance, or -1.
int func_00222970(cObjUnknown346488* table, tInstanceRecord* inst, int kind);
tScriptData* func_002229B8(cObjUnknown346488* table, int script);
void func_002229E8(cObjUnknown346488* table, int script);
void func_00222C40(cObjUnknown346488* table, tPS2TGroup* group);
void func_002227F8(cObjUnknown346488* table);
void func_00223258(cObjUnknown346488* table, const char* name);
void func_00223320(cObjUnknown346488* table, const char* name);
void func_00223348(cObjUnknown346488* table);
tTexFlipRecord* func_00223350(cAIUnknownRefMan* man, int id);
tRailResource* func_00223368(cAIUnknownRefMan* man, int id);
// Loads every image of a shape file as a texture; returns the first one's number.
int func_00223380(cObjUnknown346488* table, const char* name);
int func_00223450(cObjUnknown346488* table, const char* name); // the same, or -1 without the file
tPatchRecord* func_00223790(cObjUnknown346488* table, int section, int node, int patch);
tInstanceRecord* func_002237F8(cObjUnknown346488* table, tInstanceId id);
tAIUnknownRef80* func_00223870(cObjUnknown346488* table, const tInstanceId* ref);
tAIUnknownRef80* func_002238B8(cAIUnknownRefMan* man, int* ref);

#endif /* OBJECT_OBJUNKNOWN346488_H */
