// Small helper classes (empty destructors, a 0x7C-byte copy); no screen strings or vtables, so what they hold is
// not known.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
#include "string.h"
#include "math/eamath.h"
#include "math/vector.h"
#include "sound/asyncsys.h"

// A volume of space (unnamed): a box, a ball or an upright cylinder, by Type.
struct cUnknownVolume {
    /* 0x00 */ float Centre[3];
    /* 0x0C */ float Min[3];
    /* 0x18 */ float Max[3];
    /* 0x24 */ int Unknown24;
    /* 0x28 */ float Radius;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ int Type;
};
unsigned int libc__strlen(const char* string);
extern "C" {
int isPointInBox(const cUnknownVolume* volume, const float* point);
int isPointInCylinder(const cUnknownVolume* volume, const float* point);
int isPointInSphere(const cUnknownVolume* volume, const float* point);
float getDistanceToCentre(const cUnknownVolume* volume, const float* point);
}
struct tUnknown1650F8 {
    tUnknown1650F8();
    void func_00165140();
};
struct tUnknown1653B8 {
    int Unknown0, Unknown4, Unknown8;
    void func_001653B8();
};
struct tUnknown1656F8 {
    char Unknown0[0x30];
    char Unknown30[0x40];
    int setName(const char* name);
    const char* getName();
};
// What the world keeps as its sound boxes (descriptive account): a loaded file and its numbers.
// The course data, as far as the grid's look-up reads it (descriptive names).
struct tCourseGrid {
    char Unknown00[0xC];
    t3Vector Min;
    char Unknown18[0xC];
    int CellSize;
    int Width, Height;
};
extern tCourseGrid* gCourseData[]; // the first word of the course data object
static inline int courseWidth() { return gCourseData[0] ? gCourseData[0]->Width : 0; }
static inline int courseHeight() { return gCourseData[0] ? gCourseData[0]->Height : 0; }
// Descriptive names. A block of a grid's cells: the file's header at +0, the cells' table at +0x70.
struct tUnknown165568Cell {
    int Unknown0;
    int Count;
    int* Items; // an offset into the items in the file
};
struct tUnknown165568Data {
    char Unknown00[8];
    t3Vector Origin; // at +8
    int Unknown14, Unknown18;
    int Width, Height; // at +0x1C
    char Unknown24[0x4C];
    tUnknown165568Cell Cells[1]; // at +0x70
};
extern "C" int initBoxGrid(struct tUnknown165520* grid, tUnknown165568Data* data);
extern "C" int FILE_exists(const char* name);
extern "C" void* FILE_loadpack(const char* name, int flags);
struct tUnknown165520 {
    /* 0x00 */ char* Unknown0;
    /* 0x04 */ float Unknown4;
    /* 0x08 */ t3Vector Unknown8;
    /* 0x14 */ int Unknown14, Unknown18, Width, Height;
    /* 0x24 */ tUnknown165568Cell* Cells;
    /* 0x28 */ int* Items;
    /* 0x2C */ char* End;
    tUnknown165520();
    ~tUnknown165520();
    void purge();
    int getCells(int width, int height);
    int getCell(int x, int y); // the address of a cell of the course's grid

    // Descriptive names, inferred: what both the constructor and the destructor do. Only the destructor clears
    // Unknown0 between them.
    void resetCellSize()
    {
        Unknown4 = 0.01f;
        Unknown8 = t3Vector(0.0f, 0.0f, 0.0f);
    }
    void resetGrid()
    {
        Unknown14 = 0;
        Unknown18 = 0;
        Width = 0;
        Height = 0;
    }
};
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", __14tUnknown1650F8);
#ifdef SKIP_ASM
tUnknown1650F8::tUnknown1650F8()
{
    func_00165140();
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", _$_14cUnknown165120);
#ifdef SKIP_ASM
// A class with an empty destructor (unnamed).
class cUnknown165120 {
public:
    ~cUnknown165120();
};
cUnknown165120::~cUnknown165120()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165140__14tUnknown1650F8);
#ifdef SKIP_ASM
void tUnknown1650F8::func_00165140()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165148__FPvPCv);
#ifdef SKIP_ASM
void func_00165148(void* dest, const void* source)
{
    MEM_copy(dest, source, 0x7C);
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", isPointInVolume);
#ifdef SKIP_ASM
// Whether the point is inside the volume.
extern "C" int isPointInVolume(const cUnknownVolume* volume, const float* point)
{
    switch (volume->Type) {
    case 0:
        return isPointInBox(volume, point);
    case 1:
        return isPointInSphere(volume, point);
    case 2:
        return isPointInCylinder(volume, point);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", isPointInBox);
#ifdef SKIP_ASM
extern "C" int isPointInBox(const cUnknownVolume* volume, const float* point)
{
    const float* min = volume->Min;
    const float* max = volume->Max;
    if (point[0] < min[0] || max[0] < point[0]) {
        return 0;
    }
    if (point[1] < min[1] || max[1] < point[1]) {
        return 0;
    }
    if (point[2] < min[2] || max[2] < point[2]) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", isPointInCylinder);
#ifdef SKIP_ASM
extern "C" int isPointInCylinder(const cUnknownVolume* volume, const float* point)
{
    float z = point[2];
    const float* max = volume->Max;
    if (z < volume->Min[2] || max[2] < z) {
        return 0;
    }
    float d[3];
    d[0] = point[0] - volume->Centre[0];
    d[1] = point[1] - volume->Centre[1];
    d[2] = z - volume->Centre[2];
    if (volume->Radius * volume->Radius < d[0] * d[0] + d[1] * d[1]) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", isPointInSphere);
#ifdef SKIP_ASM
extern "C" int isPointInSphere(const cUnknownVolume* volume, const float* point)
{
    if (volume->Radius < getDistanceToCentre(volume, point)) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", getDistanceToCentre);
#ifdef SKIP_ASM
// How far the point is from the centre.
extern "C" float getDistanceToCentre(const cUnknownVolume* volume, const float* point)
{
    t3vect d;
    d.Vector.X = point[0] - volume->Centre[0];
    d.Vector.Y = point[1] - volume->Centre[1];
    d.Vector.Z = point[2] - volume->Centre[2];
    return EA::Math::fSqrt(d * d);
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165390__FPv);
#ifdef SKIP_ASM
void* func_00165390(void* object)
{
    return object;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", _$_14cUnknown165398);
#ifdef SKIP_ASM
// A class with an empty destructor (unnamed).
class cUnknown165398 {
public:
    ~cUnknown165398();
};
cUnknown165398::~cUnknown165398()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", func_001653B8__14tUnknown1653B8);
#ifdef SKIP_ASM
void tUnknown1653B8::func_001653B8()
{
    Unknown0 = 0;
    Unknown4 = 0;
    Unknown8 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", __14tUnknown165520);
#ifdef SKIP_ASM
tUnknown165520::tUnknown165520()
{
    resetCellSize();
    resetGrid();
    Cells = 0;
    Items = 0;
    End = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", _$_14tUnknown165520);
#ifdef SKIP_ASM
tUnknown165520::~tUnknown165520()
{
    resetCellSize();
    Unknown0 = 0;
    resetGrid();
    purge();
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", getCells__14tUnknown165520ii);
#ifdef SKIP_ASM
// The cells; the course's size is passed and not read.
int tUnknown165520::getCells(int width, int height)
{
    return reinterpret_cast<int>(Cells);
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", loadBoxGrid);
#ifdef SKIP_ASM
// Loads the boxes' file when there is one and takes it over.
extern "C" int loadBoxGrid(tUnknown165520* boxes, const char* name)
{
    float* data = 0;
    if (FILE_exists(name)) {
        data = static_cast<float*>(FILE_loadpack(name, 0));
        ASSERT(data[1] == 0.01f); // the file's version
    }
    initBoxGrid(boxes, reinterpret_cast<tUnknown165568Data*>(data));
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", purge__14tUnknown165520);
#ifdef SKIP_ASM
void tUnknown165520::purge()
{
    if (Unknown0) {
        delete[] Unknown0;
    }
    Unknown0 = 0;
    Cells = 0;
    Items = 0;
    End = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", initBoxGrid);
#ifdef SKIP_ASM
// The three assertions on the course's size are read from the dead loads retail keeps.
// Takes a grid from its file's data, turning the cells' offsets into pointers; without data, an empty one of the set
// up's size.
extern "C" int initBoxGrid(tUnknown165520* grid, tUnknown165568Data* data)
{
    ASSERT(courseWidth() * courseHeight() <= 10000);
    if (data) {
        grid->Unknown8 = data->Origin;
        grid->Unknown14 = data->Unknown14;
        grid->Unknown18 = data->Unknown18;
        grid->Width = data->Width;
        grid->Height = data->Height;
        grid->Unknown0 = reinterpret_cast<char*>(data);
        tUnknown165568Cell* cell = data->Cells;
        tUnknown165568Cell* cells = cell;
        grid->Cells = cell;
        int total = 0;
        for (int i = 0; i < grid->Width * grid->Height; i++) {
            total += cell->Count;
            cell++;
        }
        cell = cells;
        int* items = reinterpret_cast<int*>(cells + grid->Width * grid->Height);
        grid->Items = items;
        grid->End = reinterpret_cast<char*>(items + total);
        for (int j = 0; j < grid->Width * grid->Height; j++) {
            cell->Items = reinterpret_cast<int*>((reinterpret_cast<int>(cell->Items) << 2) + // retail's order of the sum
                                                  reinterpret_cast<int>(items));
            cell++;
        }
        ASSERT(courseWidth() == grid->Width);
        ASSERT(courseHeight() == grid->Height);
    } else {
        grid->Unknown0 = 0;
        grid->Unknown4 = 0.01f;
        grid->Unknown14 = 0;
        grid->Unknown18 = 0;
        grid->Unknown8 = gCourseData[0]->Min;
        grid->Width = courseWidth();
        grid->Height = courseHeight();
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", setName__14tUnknown1656F8PCc);
#ifdef SKIP_ASM
int tUnknown1656F8::setName(const char* name)
{
    if (libc__strlen(name) >= 0x40) {
        return 0;
    }
    libc__strcpy_newlib_(Unknown30, name);
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", getName__14tUnknown1656F8);
#ifdef SKIP_ASM
const char* tUnknown1656F8::getName()
{
    const char* name = Unknown30;
    if (!libc__strlen(name)) {
        name = 0;
    }
    return name;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", findBoxCell);
#ifdef SKIP_ASM
// The cell of the course's grid under the position.
extern "C" int findBoxCell(tUnknown165520* boxes, const float* position)
{
    const tCourseGrid* course = gCourseData[0];
    float px = position[0];
    float py = position[1];
    ASSERT(boxes);
    float size = static_cast<float>(course->CellSize);
    int x = EA::Math::floatToInt((px - course->Min.Vector.X + size) / size) - 1;
    int y = EA::Math::floatToInt((py - course->Min.Vector.Y + size) / size) - 1;
    return boxes->getCell(x, y);
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", getCell__14tUnknown165520ii);
#ifdef SKIP_ASM
int tUnknown165520::getCell(int x, int y)
{
    return getCells(courseWidth(), courseHeight()) + (y * Width + x) * 0xC;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", _GLOBAL_$I$__14tUnknown1650F8);

INCLUDE_ASM("_Unknown/tu_001650F8", dotProduct3__FPCfT0);
#ifdef SKIP_ASM
float dotProduct3(const float* a, const float* b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", func_001658E8__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001658E8(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165950__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_00165950(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
