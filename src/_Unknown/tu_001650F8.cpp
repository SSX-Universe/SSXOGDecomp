// Small helper classes (empty destructors, a 0x7C-byte copy); no screen strings or vtables, so what they hold is
// not known.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", func_001650F8);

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

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165140__Fv);
#ifdef SKIP_ASM
void func_00165140()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165148);

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165150);

INCLUDE_ASM("_Unknown/tu_001650F8", func_001651C8);

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165260);

INCLUDE_ASM("_Unknown/tu_001650F8", func_001652F0);

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165330);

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

INCLUDE_ASM("_Unknown/tu_001650F8", func_001653B8);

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

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165520);

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165568);

INCLUDE_ASM("_Unknown/tu_001650F8", func_001656F8);

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165750);

INCLUDE_ASM("_Unknown/tu_001650F8", func_00165780);

INCLUDE_ASM("_Unknown/tu_001650F8", func_001657E8);

INCLUDE_ASM("_Unknown/tu_001650F8", _GLOBAL_$I$_$_14cUnknown165120);

INCLUDE_ASM("_Unknown/tu_001650F8", func_001658B8);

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
