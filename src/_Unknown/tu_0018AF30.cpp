#include "common.h"
#ifdef SKIP_ASM
#include "realmem.h"

// A record of the table at 0x2B3CF8 (0x2C bytes); the table ends with a record whose first word is -1.
struct tUnknown2B3CF8 {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ char Unknown04[0x28];
};
extern const tUnknown2B3CF8 D_002B3CF8[];

// This file's global (unnamed): how many records the table above has. Nothing else in the game reads it.
class cUnknown2C4E98 {
public:
    cUnknown2C4E98()
    {
        Count = 0;
        for (const tUnknown2B3CF8* record = D_002B3CF8; record->Unknown00 != -1; record++) {
            Count++;
        }
    }
    ~cUnknown2C4E98();

    /* 0x0 */ int Count;
};
#endif

INCLUDE_ASM("_Unknown/tu_0018AF30", _GLOBAL_$D$D_002C4E98);
#ifdef SKIP_ASM
// The global; the compiler writes its destructor call here and its constructor in the next function.
cUnknown2C4E98 D_002C4E98;
#endif

INCLUDE_ASM("_Unknown/tu_0018AF30", _GLOBAL_$I$D_002C4E98);

INCLUDE_ASM("_Unknown/tu_0018AF30", _$_14cUnknown2C4E98);
#ifdef SKIP_ASM
cUnknown2C4E98::~cUnknown2C4E98()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0018AF30", func_0018AFA8__FPv);
#ifdef SKIP_ASM
// The file's copy of the memory header's delete (see bx/bxobjnode.cpp).
void func_0018AFA8(void* block)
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
