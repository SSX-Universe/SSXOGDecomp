#include "common.h"

// Six functions that stand between the two halves of SSX Tricky's _Unknown/tu_00256188 in this game. They work on one
// terrain group (world/coursedata.h's tPS2TGroup, declared here once more): the node of its grid that holds a point,
// four identical accessors of its references, and the function that finds the tables behind the group's header, which
// loadCourse calls for every group. Where the file ends is not certain: nothing marks it but the change of class.

#ifdef SKIP_ASM
#include "math/eamath.h"

// The header of a group's data (tGroupHeader), as far as these use it.
struct tCourseHeader {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ float MinX;
    /* 0x10 */ float MinY;
    /* 0x14 */ char Unknown14[0x10];
    /* 0x24 */ short Instances; // 0x110 bytes each
    /* 0x26 */ short Patches;   // 0x1C0 bytes each
    /* 0x28 */ short Lights;
    /* 0x2A */ short Segments; // of the rails and splines, 0x80 bytes each
    /* 0x2C */ short Words;     // the references of the nodes (tGroupRef)
    /* 0x2E */ char Unknown2E[2];
};
// A group (tPS2TGroup): where the tables that follow its header start.
struct tCourseTables {
    /* 0x00 */ tCourseHeader* Header;
    /* 0x04 */ char* Cells; // the nodes (tPS2INode), 0x30 bytes each
    /* 0x08 */ int* Words;
    /* 0x0C */ char* Instances;
    /* 0x10 */ char* Patches;
    /* 0x14 */ char* Lights;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ char* Segments;
};
// The course's header (tWorldHeader): only what is used here.
struct tCourseGrid {
    /* 0x00 */ char Unknown00[0x40];
    /* 0x40 */ short CellSize; // in metres (100 units)
    /* 0x42 */ short Width;    // in cells
};
#endif

INCLUDE_ASM("world/coursetables", getGridCell);
#ifdef SKIP_ASM
// The node of the group that holds a point.
extern "C" char* getGridCell(tCourseTables* tables, tCourseGrid* grid, int x, int y)
{
    int column = static_cast<int>((static_cast<float>(x) - tables->Header->MinX) / static_cast<float>(grid->CellSize)
                                  / 100.0f);
    int row = static_cast<int>((static_cast<float>(y) - tables->Header->MinY) / static_cast<float>(grid->CellSize)
                               / 100.0f);
    return tables->Cells + (row * grid->Width + column) * 0x30;
}
#endif

INCLUDE_ASM("world/coursetables", getCourseWord);
#ifdef SKIP_ASM
// A reference of the group; the next three are the same.
extern "C" int* getCourseWord(tCourseTables* tables, int index)
{
    return &tables->Words[index];
}
#endif

INCLUDE_ASM("world/coursetables", getCourseWord2);
#ifdef SKIP_ASM
extern "C" int* getCourseWord2(tCourseTables* tables, int index)
{
    return &tables->Words[index];
}
#endif

INCLUDE_ASM("world/coursetables", getCourseWord3);
#ifdef SKIP_ASM
extern "C" int* getCourseWord3(tCourseTables* tables, int index)
{
    return &tables->Words[index];
}
#endif

INCLUDE_ASM("world/coursetables", getCourseWord4);
#ifdef SKIP_ASM
extern "C" int* getCourseWord4(tCourseTables* tables, int index)
{
    return &tables->Words[index];
}
#endif

INCLUDE_ASM("world/coursetables", setupCourseTables);
#ifdef SKIP_ASM
// Finds the tables that follow a group's header; cells is its number of nodes. A table with nothing in it is left null.
extern "C" void setupCourseTables(tCourseTables* tables, int cells)
{
    int offset = 0x30;
    tables->Cells = reinterpret_cast<char*>(tables->Header) + 0x30;
    tables->Words = reinterpret_cast<int*>(tables->Cells + cells * offset);
    offset = cells * 0x30 + tables->Header->Words * 4;
    offset = (offset + 0x3F) & ~0xF;
    tables->Instances = reinterpret_cast<char*>(tables->Header) + offset;
    tables->Patches = tables->Instances + tables->Header->Instances * 0x110;
    tables->Segments = tables->Patches + tables->Header->Patches * 0x1C0;
    tables->Lights = tables->Segments + tables->Header->Segments * 0x80;
    if (tables->Header->Instances == 0) {
        tables->Instances = 0;
    }
    if (tables->Header->Patches == 0) {
        tables->Patches = 0;
    }
    if (tables->Header->Lights == 0) {
        tables->Lights = 0;
    }
    if (tables->Header->Segments == 0) {
        tables->Segments = 0;
    }
}
#endif
