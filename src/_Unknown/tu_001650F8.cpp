// The sound boxes of a course, and small classes without a user.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
#include "string.h"
#include "math/eamath.h"
#include "math/vector.h"
#include "sound/asyncsys.h"
#include "_Unknown/tu_001650F8.h"

unsigned int libc__strlen(const char* string);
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
extern "C" int FILE_exists(const char* name);
extern "C" void* FILE_loadpack(const char* name, int flags);
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", __14tUnknown1650F8);
#ifdef SKIP_ASM
// A class whose constructor only calls an empty function; copySoundBox comes next, so it may be tSoundBox.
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
// Empty.
void tUnknown1650F8::func_00165140()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", copySoundBox__FPvPCv);
#ifdef SKIP_ASM
void copySoundBox(void* dest, const void* source)
{
    MEM_copy(dest, source, 0x7C);
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", isPointInVolume);
#ifdef SKIP_ASM
// Whether the point is inside the volume.
extern "C" int isPointInVolume(const tBoxVolume* volume, const float* point)
{
    switch (volume->Type) {
    case kBoxVolume_Box:
        return isPointInBox(volume, point);
    case kBoxVolume_Sphere:
        return isPointInSphere(volume, point);
    case kBoxVolume_Cylinder:
        return isPointInCylinder(volume, point);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", isPointInBox);
#ifdef SKIP_ASM
// The three shapes.
extern "C" int isPointInBox(const tBoxVolume* volume, const float* point)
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
// The cylinder stands upright.
extern "C" int isPointInCylinder(const tBoxVolume* volume, const float* point)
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
// By the distance to the centre.
extern "C" int isPointInSphere(const tBoxVolume* volume, const float* point)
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
extern "C" float getDistanceToCentre(const tBoxVolume* volume, const float* point)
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
// Nothing calls it: a constructor without members, perhaps.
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
// Clears three numbers: a tSoundBoxCell, perhaps.
void tUnknown1653B8::func_001653B8()
{
    Unknown0 = 0;
    Unknown4 = 0;
    Unknown8 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", __13tSoundBoxGrid);
#ifdef SKIP_ASM
// Without a file.
tSoundBoxGrid::tSoundBoxGrid()
{
    resetCellSize();
    resetGrid();
    Cells = 0;
    Items = 0;
    Boxes = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", _$_13tSoundBoxGrid);
#ifdef SKIP_ASM
// The file is given up before purge looks at it, so the destructor doesn't free it.
tSoundBoxGrid::~tSoundBoxGrid()
{
    resetCellSize();
    File = 0;
    resetGrid();
    purge();
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", getCells__13tSoundBoxGridii);
#ifdef SKIP_ASM
// The cells; the course's size is passed and not read.
int tSoundBoxGrid::getCells(int width, int height)
{
    return reinterpret_cast<int>(Cells);
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", loadBoxGrid);
#ifdef SKIP_ASM
// Loads the boxes' file when there is one and takes it over.
extern "C" int loadBoxGrid(tSoundBoxGrid* boxes, const char* name)
{
    float* data = 0;
    if (FILE_exists(name)) {
        data = static_cast<float*>(FILE_loadpack(name, 0));
        ASSERT(data[1] == 0.01f); // the file's version
    }
    initBoxGrid(boxes, reinterpret_cast<tSoundBoxFile*>(data));
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", purge__13tSoundBoxGrid);
#ifdef SKIP_ASM
// Frees the file.
void tSoundBoxGrid::purge()
{
    if (File) {
        delete[] File;
    }
    File = 0;
    Cells = 0;
    Items = 0;
    Boxes = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", initBoxGrid);
#ifdef SKIP_ASM
// The three assertions on the course's size are read from the dead loads retail keeps.
// Takes a grid from its file's data, turning the cells' offsets into pointers; without data, an empty one of the set
// up's size.
extern "C" int initBoxGrid(tSoundBoxGrid* grid, tSoundBoxFile* data)
{
    ASSERT(courseWidth() * courseHeight() <= 10000);
    if (data) {
        grid->Origin = data->Origin;
        grid->Unknown14 = data->Unknown14;
        grid->Unknown18 = data->Unknown18;
        grid->Width = data->Width;
        grid->Height = data->Height;
        grid->File = reinterpret_cast<char*>(data);
        tSoundBoxCell* cell = data->Cells;
        tSoundBoxCell* cells = cell;
        grid->Cells = cell;
        int total = 0;
        for (int i = 0; i < grid->Width * grid->Height; i++) {
            total += cell->Count;
            cell++;
        }
        cell = cells;
        int* items = reinterpret_cast<int*>(cells + grid->Width * grid->Height);
        grid->Items = items;
        grid->Boxes = reinterpret_cast<tSoundBox*>(items + total);
        for (int j = 0; j < grid->Width * grid->Height; j++) {
            // Retail's order of the sum
            cell->Items = reinterpret_cast<int*>((reinterpret_cast<int>(cell->Items) << 2) +
                                                  reinterpret_cast<int>(items));
            cell++;
        }
        ASSERT(courseWidth() == grid->Width);
        ASSERT(courseHeight() == grid->Height);
    } else {
        grid->File = 0;
        grid->Version = 0.01f;
        grid->Unknown14 = 0;
        grid->Unknown18 = 0;
        grid->Origin = gCourseData[0]->Min;
        grid->Width = courseWidth();
        grid->Height = courseHeight();
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", setName__14tUnknown1656F8PCc);
#ifdef SKIP_ASM
// Sets the name, if it is short enough; whether it was.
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
// The name, or 0 for an empty one.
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
extern "C" int findBoxCell(tSoundBoxGrid* boxes, const float* position)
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

INCLUDE_ASM("_Unknown/tu_001650F8", getCell__13tSoundBoxGridii);
#ifdef SKIP_ASM
// The address of a cell.
int tSoundBoxGrid::getCell(int x, int y)
{
    return getCells(courseWidth(), courseHeight()) + (y * Width + x) * 0xC;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", _GLOBAL_$I$__14tUnknown1650F8);

INCLUDE_ASM("_Unknown/tu_001650F8", dotProduct3__FPCfT0);
#ifdef SKIP_ASM
// The dot product.
float dotProduct3(const float* a, const float* b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", soundBoxFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void soundBoxFreeBlock(void* block)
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

INCLUDE_ASM("_Unknown/tu_001650F8", soundBoxFreeArray__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void soundBoxFreeArray(void* block)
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
