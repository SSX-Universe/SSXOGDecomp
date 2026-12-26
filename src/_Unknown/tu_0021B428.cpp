#include "common.h"

// Six functions that stand between the two halves of SSX Tricky's _Unknown/tu_00256188 in this game. They read the course data through an object whose first word is the file's header: a look-up of a 0x30-byte
// cell of the grid from two world coordinates (0x21B428), four identical accessors of an array of words at 0x8, and
// the function that finds the tables that follow the header (0x21B4F0). Tricky has functions of this kind in
// main/courseresolve_common. Where the file ends is not certain: nothing marks it but the change of class.

#ifdef SKIP_ASM
#include "math/eamath.h"

// The course file's header, as far as these use it.
struct tCourseHeader {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ float MinX;
    /* 0x10 */ float MinY;
    /* 0x14 */ char Unknown14[0x10];
    /* 0x24 */ short Instances; // 0x110 bytes each
    /* 0x26 */ short Patches;   // 0x1C0 bytes each
    /* 0x28 */ short Unknown28;
    /* 0x2A */ short Unknown2A; // 0x80 bytes each
    /* 0x2C */ short Words;     // of the array after the cells
    /* 0x2E */ char Unknown2E[2];
};
// Where the tables that follow the header start.
struct tCourseTables {
    /* 0x00 */ tCourseHeader* Header;
    /* 0x04 */ char* Cells; // 0x30 bytes each
    /* 0x08 */ int* Words;
    /* 0x0C */ char* Instances;
    /* 0x10 */ char* Patches;
    /* 0x14 */ char* Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ char* Unknown1C;
};
// The grid of cells: only what is used here.
struct tCourseGrid {
    /* 0x00 */ char Unknown00[0x40];
    /* 0x40 */ short CellSize; // in metres (100 units)
    /* 0x42 */ short Width;    // in cells
};
#endif

INCLUDE_ASM("_Unknown/tu_0021B428", getGridCell);
#ifdef SKIP_ASM
// The cell of the grid that holds a point.
extern "C" char* getGridCell(tCourseTables* tables, tCourseGrid* grid, int x, int y)
{
    int column = static_cast<int>((static_cast<float>(x) - tables->Header->MinX) / static_cast<float>(grid->CellSize)
                                  / 100.0f);
    int row = static_cast<int>((static_cast<float>(y) - tables->Header->MinY) / static_cast<float>(grid->CellSize)
                               / 100.0f);
    return tables->Cells + (row * grid->Width + column) * 0x30;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021B428", getCourseWord);
#ifdef SKIP_ASM
extern "C" int* getCourseWord(tCourseTables* tables, int index)
{
    return &tables->Words[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_0021B428", getCourseWord2);
#ifdef SKIP_ASM
extern "C" int* getCourseWord2(tCourseTables* tables, int index)
{
    return &tables->Words[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_0021B428", getCourseWord3);
#ifdef SKIP_ASM
extern "C" int* getCourseWord3(tCourseTables* tables, int index)
{
    return &tables->Words[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_0021B428", getCourseWord4);
#ifdef SKIP_ASM
extern "C" int* getCourseWord4(tCourseTables* tables, int index)
{
    return &tables->Words[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_0021B428", setupCourseTables);
#ifdef SKIP_ASM
// Finds the tables that follow the header; a table with nothing in it is left null.
extern "C" void setupCourseTables(tCourseTables* tables, int cells)
{
    int offset = 0x30;
    tables->Cells = reinterpret_cast<char*>(tables->Header) + 0x30;
    tables->Words = reinterpret_cast<int*>(tables->Cells + cells * offset);
    offset = cells * 0x30 + tables->Header->Words * 4;
    offset = (offset + 0x3F) & ~0xF;
    tables->Instances = reinterpret_cast<char*>(tables->Header) + offset;
    tables->Patches = tables->Instances + tables->Header->Instances * 0x110;
    tables->Unknown1C = tables->Patches + tables->Header->Patches * 0x1C0;
    tables->Unknown14 = tables->Unknown1C + tables->Header->Unknown2A * 0x80;
    if (tables->Header->Instances == 0) {
        tables->Instances = 0;
    }
    if (tables->Header->Patches == 0) {
        tables->Patches = 0;
    }
    if (tables->Header->Unknown28 == 0) {
        tables->Unknown14 = 0;
    }
    if (tables->Header->Unknown2A == 0) {
        tables->Unknown1C = 0;
    }
}
#endif
