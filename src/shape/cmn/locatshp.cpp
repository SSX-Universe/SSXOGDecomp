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
extern "C" unsigned int geti(const void* data, int bytes);
#endif

INCLUDE_ASM("shape/cmn/locatshp", SHAPE_findentry);
#ifdef SKIP_ASM
// The shape of a four-letter name in a shape file, or 0; the last one wins.
extern "C" void* SHAPE_findentry(SHAPEFILE* file, const char* name)
{
    unsigned int key = geti(name, 4);
    int i = file->count;

    if (i) {
        do {
            if (--i == 0) {
                break;
            }
        } while (file->entries[i].name != key);
        SHAPEENTRY* e = &file->entries[i];
        if (e->name == key) {
            return reinterpret_cast<char*>(file) + file->entries[i].offset;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("shape/cmn/locatshp", SHAPE_findentryz);
#ifdef SKIP_ASM
// The same as SHAPE_findentry.
extern "C" void* SHAPE_findentryz(SHAPEFILE* file, const char* name)
{
    unsigned int key = geti(name, 4);
    int i = file->count;

    if (i) {
        do {
            if (--i == 0) {
                break;
            }
        } while (file->entries[i].name != key);
        SHAPEENTRY* e = &file->entries[i];
        if (e->name == key) {
            return reinterpret_cast<char*>(file) + file->entries[i].offset;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("shape/cmn/locatshp", SHAPE_count);
#ifdef SKIP_ASM
// The number of shapes in a shape file.
extern "C" int SHAPE_count(const SHAPEFILE* file)
{
    // volatile only to match: retail leaves the delay slot of the return empty
    return *reinterpret_cast<const volatile int*>(&file->count);
}
#endif
