#include "common.h"

#ifdef SKIP_ASM
// A shape file: a header with the number of shapes, then a name and offset for each.
struct SHAPEENTRY {
    unsigned int name;
    int offset;
};
struct SHAPEFILE {
    int Unknown0;
    int Unknown4;
    int count;
    int Unknown0C;
    SHAPEENTRY entries[1];
};
extern "C" unsigned int func_0023BA54(const void* data, int bytes);
#endif

INCLUDE_ASM("shape/cmn/locatshp", func_0023BFF0);
#ifdef SKIP_ASM
// 56.7%: checked against the assembly; the same logic. Registers, instruction order or layout differ; agrees with retail when run (100 trials, 100% covered)
// The shape of a four-letter name in a shape file, or 0; the last one wins.
extern "C" void* func_0023BFF0(SHAPEFILE* file, const char* name)
{
    unsigned int key = func_0023BA54(name, 4);
    int i = file->count;

    if (i == 0) {
        return 0;
    }
    for (i--; i != 0 && file->entries[i].name != key; i--) {
    }
    if (file->entries[i].name != key) {
        return 0;
    }
    return reinterpret_cast<char*>(file) + file->entries[i].offset;
}
#endif

INCLUDE_ASM("shape/cmn/locatshp", func_0023C088);
#ifdef SKIP_ASM
// 58.2%: checked against the assembly; the same logic. Registers, instruction order or layout differ; agrees with retail when run (100 trials, 100% covered)
// The same as func_0023BFF0.
extern "C" void* func_0023C088(SHAPEFILE* file, const char* name)
{
    unsigned int key = func_0023BA54(name, 4);
    int i = file->count;

    if (i == 0) {
        return 0;
    }
    for (i--; i != 0 && file->entries[i].name != key; i--) {
    }
    if (file->entries[i].name != key) {
        return 0;
    }
    return reinterpret_cast<char*>(file) + file->entries[i].offset;
}
#endif

INCLUDE_ASM("shape/cmn/locatshp", func_0023C11C);
#ifdef SKIP_ASM
// 46.7%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// The number of shapes in a shape file.
extern "C" int func_0023C11C(const SHAPEFILE* file)
{
    return file->count;
}
#endif
