#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
struct tUnknown1EB258 {
    void func_001EB258(const char* name);
    void func_001EB2A0(void* data);
    void func_001EB370(const char* name);
    void func_001EB3B8(void* data);
};
extern "C" {
void* func_00237128(const char* name, int flags);
int REAL__MEM_free(void* block);
}
struct tUnknown1EB530 {
    int func_001EB530(int index);
    int Count;
    int Unknown04[13];
    int Unknown38[1];
};
struct tUnknown1EBC48 {
    char* func_001EBC48(int size);
    int Unknown00;
};
char* func_001EAFD8(unsigned int pool, int size);
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB0E0);

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB258__14tUnknown1EB258PCc);
#ifdef SKIP_ASM
// Loads a file and hands it to the reader above.
void tUnknown1EB258::func_001EB258(const char* name)
{
    void* data = func_00237128(name, 0x10);
    func_001EB2A0(data);
    REAL__MEM_free(data);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB2A0__14tUnknown1EB258Pv);

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB370__14tUnknown1EB258PCc);
#ifdef SKIP_ASM
void tUnknown1EB258::func_001EB370(const char* name)
{
    void* data = func_00237128(name, 0x10);
    func_001EB3B8(data);
    REAL__MEM_free(data);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB3B8__14tUnknown1EB258Pv);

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

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EBC48__14tUnknown1EBC48i);
#ifdef SKIP_ASM
char* tUnknown1EBC48::func_001EBC48(int size)
{
    return func_001EAFD8(Unknown00, size);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EBC68);

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EBD88);

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EBF28);
