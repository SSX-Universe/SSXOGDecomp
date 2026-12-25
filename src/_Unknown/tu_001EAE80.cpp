#include "common.h"
#ifdef SKIP_ASM
#include "string.h"
#include "bxassert.h"
#include "realmem.h"

// Six pools that hand out 128-byte aligned blocks and are reset whole (descriptive names).
extern "C" {
extern char D_002C5480[]; // the allocations' name
extern int D_00298070[6]; // each pool's size
extern int D_00298088[6]; // what is used of it
extern char* D_002CFDF0[6]; // the blocks
extern char* D_002CFE08[6]; // where the next one goes
}
#include "_Unknown/tu_001EAE80.h"
#endif

INCLUDE_ASM("_Unknown/tu_001EAE80", func_001EAE80__Fi);
#ifdef SKIP_ASM
void func_001EAE80(int pool)
{
    ASSERT(pool < 6);
    D_00298088[pool] = 0;
    D_002CFE08[pool] = reinterpret_cast<char*>((reinterpret_cast<int>(D_002CFDF0[pool]) + 0x7F) / 0x80 * 0x80);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EAE80", func_001EAED8__Fv);
#ifdef SKIP_ASM
void func_001EAED8()
{
    for (int i = 0; i < 6; i++) {
        D_002CFDF0[i] = new (D_002C5480, 0) char[D_00298070[i]];
        func_001EAE80(i);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EAE80", func_001EAF88__Fv);
#ifdef SKIP_ASM
void func_001EAF88()
{
    for (int i = 0; i < 6; i++) {
        delete D_002CFDF0[i];
        D_002CFDF0[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EAE80", func_001EAFD8__FUii);
#ifdef SKIP_ASM
char* func_001EAFD8(unsigned int pool, int size)
{
    ASSERT(pool < 6);
    int step = size / 0x80 * 0x80 + 0x80;
    D_00298088[pool] += step;
    ASSERT(D_00298088[pool] <= D_00298070[pool]);
    char* block = D_002CFE08[pool];
    D_002CFE08[pool] = block + step;
    return block;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EAE80", __14tUnknown1EB0C0);
#ifdef SKIP_ASM
tUnknown1EB0C0::tUnknown1EB0C0()
{
    func_001EB0C0();
}
#endif

INCLUDE_ASM("_Unknown/tu_001EAE80", _$_14tUnknown1EB0C0);
#ifdef SKIP_ASM
tUnknown1EB0C0::~tUnknown1EB0C0()
{
    func_001EB0C0();
}
#endif

INCLUDE_ASM("_Unknown/tu_001EAE80", func_001EB0C0__14tUnknown1EB0C0);
#ifdef SKIP_ASM
void tUnknown1EB0C0::func_001EB0C0()
{
    Unknown00 = 0;
    MEM_fill(Unknown38, -1, sizeof(Unknown38));
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// Each pool's size.
int D_00298070[6] = { 400000, 400000, 400000, 400000, 400000, 400000 };

int D_00298088[6] = { 0 };
#endif
