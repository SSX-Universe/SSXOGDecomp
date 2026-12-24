// Small helper classes (empty destructors, a 0x7C-byte copy); no screen strings or vtables, so what they hold is
// not known.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
#include "string.h"
#include "math/eamath.h"
#include "math/vector.h"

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
unsigned int func_0025BCF8(const char* string);
extern "C" {
int func_001651C8(const cUnknownVolume* volume, const float* point);
int func_00165260(const cUnknownVolume* volume, const float* point);
int func_001652F0(const cUnknownVolume* volume, const float* point);
float func_00165330(const cUnknownVolume* volume, const float* point);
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
    int func_001656F8(const char* name);
    const char* func_00165750();
};
struct tUnknown165520 {
    char* Unknown0;
    char Unknown4[0x20];
    int Unknown24, Unknown28, Unknown2C;
    void func_00165520();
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

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165150);
#ifdef SKIP_ASM
// Whether the point is inside the volume.
extern "C" int func_00165150(const cUnknownVolume* volume, const float* point)
{
    switch (volume->Type) {
    case 0:
        return func_001651C8(volume, point);
    case 1:
        return func_001652F0(volume, point);
    case 2:
        return func_00165260(volume, point);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", func_001651C8);
#ifdef SKIP_ASM
extern "C" int func_001651C8(const cUnknownVolume* volume, const float* point)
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

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165260);
#ifdef SKIP_ASM
// 94.0%: the differences of the centre are stored in another order.
extern "C" int func_00165260(const cUnknownVolume* volume, const float* point)
{
    float z = point[2];
    if (z < volume->Min[2] || volume->Max[2] < z) {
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

INCLUDE_ASM("_Unknown/tu_001650F8", func_001652F0);
#ifdef SKIP_ASM
extern "C" int func_001652F0(const cUnknownVolume* volume, const float* point)
{
    if (volume->Radius < func_00165330(volume, point)) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165330);
#ifdef SKIP_ASM
// How far the point is from the centre.
extern "C" float func_00165330(const cUnknownVolume* volume, const float* point)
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

INCLUDE_ASM("_Unknown/tu_001650F8", func_001653C8);

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165420);

INCLUDE_ASM("_Unknown/tu_001650F8", func_001654A8__FPCi);
#ifdef SKIP_ASM
int func_001654A8(const int* object)
{
    return object[0x24 / 4];
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", func_001654B0);

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165520__14tUnknown165520);
#ifdef SKIP_ASM
void tUnknown165520::func_00165520()
{
    if (Unknown0) {
        delete[] Unknown0;
    }
    Unknown2C = 0;
    Unknown0 = 0;
    Unknown24 = 0;
    Unknown28 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165568);
#ifdef SKIP_ASM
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
struct tUnknown165568Setup {
    char Unknown00[0xC];
    t3Vector Origin;
    char Unknown18[0x10];
    int Width, Height; // at +0x28
};
extern tUnknown165568Setup* D_00299CC8[]; // one pointer
static inline int setupWidth() { return D_00299CC8[0] ? D_00299CC8[0]->Width : 0; }
static inline int setupHeight() { return D_00299CC8[0] ? D_00299CC8[0]->Height : 0; }
struct tUnknown165568 {
    tUnknown165568Data* Data;
    float Unknown04;
    t3Vector Origin;
    int Unknown14, Unknown18;
    int Width, Height;
    tUnknown165568Cell* Cells;
    int* Items;
    char* End;
};

// 0% by position: retail also reads the set up's width and height before and after and compares their product with
// 10000, all unused (a check compiled out); the rest does the same with other registers.
// Takes a grid from its file's data, turning the cells' offsets into pointers; without data, an empty one of the set
// up's size.
extern "C" int func_00165568(tUnknown165568* grid, tUnknown165568Data* data)
{
    if (data) {
        grid->Origin = data->Origin;
        grid->Unknown14 = data->Unknown14;
        grid->Unknown18 = data->Unknown18;
        grid->Width = data->Width;
        grid->Height = data->Height;
        grid->Data = data;
        grid->Cells = data->Cells;

        int total = 0;
        for (int i = 0; i < grid->Width * grid->Height; i++) {
            total += grid->Cells[i].Count;
        }
        grid->Items = reinterpret_cast<int*>(grid->Cells + grid->Width * grid->Height);
        grid->End = reinterpret_cast<char*>(grid->Items + total);
        for (int j = 0; j < grid->Width * grid->Height; j++) {
            grid->Cells[j].Items = grid->Items + reinterpret_cast<int>(grid->Cells[j].Items);
        }
    } else {
        grid->Data = 0;
        grid->Unknown04 = 0.01f;
        grid->Unknown14 = 0;
        grid->Unknown18 = 0;
        grid->Origin = D_00299CC8[0]->Origin;
        grid->Width = setupWidth();
        grid->Height = setupHeight();
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", func_001656F8__14tUnknown1656F8PCc);
#ifdef SKIP_ASM
int tUnknown1656F8::func_001656F8(const char* name)
{
    if (func_0025BCF8(name) >= 0x40) {
        return 0;
    }
    libc__strcpy_newlib_(Unknown30, name);
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165750__14tUnknown1656F8);
#ifdef SKIP_ASM
const char* tUnknown1656F8::func_00165750()
{
    const char* name = Unknown30;
    if (!func_0025BCF8(name)) {
        name = 0;
    }
    return name;
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165780);

INCLUDE_ASM("_Unknown/tu_001650F8", func_001657E8);

INCLUDE_ASM("_Unknown/tu_001650F8", _GLOBAL_$I$__14tUnknown1650F8);

INCLUDE_ASM("_Unknown/tu_001650F8", func_001658B8__FPCfT0);
#ifdef SKIP_ASM
float func_001658B8(const float* a, const float* b)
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
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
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
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
