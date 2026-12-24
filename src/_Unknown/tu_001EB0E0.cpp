#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
struct tUnknown1EB530 {
    int func_001EB530(int index);
    int Count;
    int Unknown04[13];
    int Unknown38[1];
};
struct tUnknown1EBC48 {
    int func_001EBC48();
    void* Unknown00;
};
extern "C" int func_001EAFD8(void*);
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB0E0);

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB258);

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB2A0);

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB370);

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB3B8);

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB468);

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB530__14tUnknown1EB530i);
#ifdef SKIP_ASM
int tUnknown1EB530::func_001EB530(int index)
{
    ASSERT(index < Count);
    return Unknown38[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB548);

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB5D8);

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB7C0);

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB900);

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EBA48);

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EBB68);

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EBC48__14tUnknown1EBC48);
#ifdef SKIP_ASM
int tUnknown1EBC48::func_001EBC48()
{
    return func_001EAFD8(Unknown00);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EBC68);

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EBD88);

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EBF28);
