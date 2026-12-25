#include "common.h"
INCLUDE_ASM("shape/cmn/shpsubs", SHAPE_pointer__FPvi);
#ifdef SKIP_ASM
// 70.5%: checked against the assembly; the same logic. The original is hand-written assembly
// The directory of a shape file, from 0x10: one entry per image.
struct SHAPEENTRY {
    /* 0x00 */ char name[4];
    /* 0x04 */ int offset; // from the start of the file
};
struct SHAPEFILE {
    /* 0x00 */ int id;
    /* 0x04 */ int size;
    /* 0x08 */ unsigned int count;
    /* 0x0C */ int directory;
    /* 0x10 */ SHAPEENTRY entry[1];
};
// The original is assembly. Returns the shape a directory entry points to, or 0 when index is not below the entry count.
void* SHAPE_pointer(void* file, int index)
{
    SHAPEFILE* shapes = static_cast<SHAPEFILE*>(file);
    if (static_cast<unsigned int>(index) < shapes->count) {
        return static_cast<char*>(file) + shapes->entry[index].offset;
    }
    return 0;
}
#endif
INCLUDE_ASM("shape/cmn/shpsubs", SHAPE_name);
#ifdef SKIP_ASM
// 3.4%: checked against the assembly; the same logic. The original is hand-written assembly
// The original is assembly. Copies the 4-character name of an image into name (4 zero bytes when index is not below
// the entry count) and returns name.
extern "C" char* SHAPE_name(void* file, int index, char* name)
{
    SHAPEFILE* shapes = static_cast<SHAPEFILE*>(file);
    const char* source = 0;
    if (static_cast<unsigned int>(index) < shapes->count) {
        source = shapes->entry[index].name;
    }
    for (int i = 0; i < 4; i++) {
        name[i] = source ? source[i] : 0;
    }
    return name;
}
#endif
