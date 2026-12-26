#include "common.h"

// Six functions that stand between the two halves of SSX Tricky's _Unknown/tu_00256188 in this game: the node of a
// terrain group at two world coordinates, four identical accessors of its references, and the function that finds the
// tables that follow a group's header. Tricky has functions of this kind in main/courseresolve_common. Where the file
// ends is not certain: nothing marks it but the change of class.

#ifdef SKIP_ASM
#include "math/eamath.h"
#include "world/coursedata.h"

#endif

INCLUDE_ASM("world/coursetables", getGridCell);
#ifdef SKIP_ASM
// The node of a group that holds a point: the coordinates are the world's, a node's size is in metres.
extern "C" char* getGridCell(tPS2TGroup* group, tWorldHeader* grid, int x, int y)
{
    int column = static_cast<int>((static_cast<float>(x) - group->Header->BBoxMin.Vector.X) / static_cast<float>(grid->NodeSize)
                                  / 100.0f);
    int row = static_cast<int>((static_cast<float>(y) - group->Header->BBoxMin.Vector.Y) / static_cast<float>(grid->NodeSize)
                               / 100.0f);
    return reinterpret_cast<char*>(group->Nodes) + (row * grid->NodesWide + column) * 0x30;
}
#endif

INCLUDE_ASM("world/coursetables", getCourseWord);
#ifdef SKIP_ASM
extern "C" tGroupRef* getCourseWord(tPS2TGroup* group, int index)
{
    return &group->Refs[index];
}
#endif

INCLUDE_ASM("world/coursetables", getCourseWord2);
#ifdef SKIP_ASM
extern "C" tGroupRef* getCourseWord2(tPS2TGroup* group, int index)
{
    return &group->Refs[index];
}
#endif

INCLUDE_ASM("world/coursetables", getCourseWord3);
#ifdef SKIP_ASM
extern "C" tGroupRef* getCourseWord3(tPS2TGroup* group, int index)
{
    return &group->Refs[index];
}
#endif

INCLUDE_ASM("world/coursetables", getCourseWord4);
#ifdef SKIP_ASM
extern "C" tGroupRef* getCourseWord4(tPS2TGroup* group, int index)
{
    return &group->Refs[index];
}
#endif

INCLUDE_ASM("world/coursetables", setupCourseTables);
#ifdef SKIP_ASM
// Finds the tables that follow a group's header; a table with nothing in it is left null.
extern "C" void setupCourseTables(tPS2TGroup* group, int nodes)
{
    int offset = sizeof(tGroupHeader);
    group->Nodes = reinterpret_cast<tPS2INode*>(reinterpret_cast<char*>(group->Header) + 0x30);
    group->Refs = reinterpret_cast<tGroupRef*>(reinterpret_cast<char*>(group->Nodes) + nodes * offset);
    offset = nodes * 0x30 + group->Header->NumRefs * 4;
    offset = (offset + 0x3F) & ~0xF;
    group->Instances = reinterpret_cast<tInstanceRecord*>(reinterpret_cast<char*>(group->Header) + offset);
    group->Patches = reinterpret_cast<tPatchRecord*>(reinterpret_cast<char*>(group->Instances) +
                                                     group->Header->NumInstances * 0x110);
    group->Segments = reinterpret_cast<cSplineSegment*>(reinterpret_cast<char*>(group->Patches) +
                                                        group->Header->NumPatches * 0x1C0);
    group->Lights = reinterpret_cast<int>(group->Segments) + group->Header->NumSegments * 0x80;
    if (group->Header->NumInstances == 0) {
        group->Instances = 0;
    }
    if (group->Header->NumPatches == 0) {
        group->Patches = 0;
    }
    if (group->Header->NumLights == 0) {
        group->Lights = 0;
    }
    if (group->Header->NumSegments == 0) {
        group->Segments = 0;
    }
}
#endif
