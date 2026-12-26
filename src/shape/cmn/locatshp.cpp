#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#include "shape.h"
#endif

INCLUDE_ASM("shape/cmn/locatshp", SHAPE_findentry);
#ifdef SKIP_ASM
// The shape of a four-letter name in a shape file, or 0; the last one wins.
extern "C" SHAPE* SHAPE_findentry(void* data, const char* name)
{
    SHAPEFILE* file = static_cast<SHAPEFILE*>(data);
    unsigned int key = geti(name, 4);
    int i = file->num;

    if (i) {
        do {
            if (--i == 0) {
                break;
            }
        } while (*reinterpret_cast<unsigned int*>(file->tbl[i].id) != key);
        SHAPETABLEENTRY* e = &file->tbl[i];
        if (*reinterpret_cast<unsigned int*>(e->id) == key) {
            return reinterpret_cast<SHAPE*>(reinterpret_cast<char*>(file) + file->tbl[i].offset);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("shape/cmn/locatshp", SHAPE_findentryz);
#ifdef SKIP_ASM
// The same as SHAPE_findentry.
extern "C" void* SHAPE_findentryz(void* data, const char* name)
{
    SHAPEFILE* file = static_cast<SHAPEFILE*>(data);
    unsigned int key = geti(name, 4);
    int i = file->num;

    if (i) {
        do {
            if (--i == 0) {
                break;
            }
        } while (*reinterpret_cast<unsigned int*>(file->tbl[i].id) != key);
        SHAPETABLEENTRY* e = &file->tbl[i];
        if (*reinterpret_cast<unsigned int*>(e->id) == key) {
            return reinterpret_cast<char*>(file) + file->tbl[i].offset;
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
    return *reinterpret_cast<const volatile int*>(&file->num);
}
#endif
