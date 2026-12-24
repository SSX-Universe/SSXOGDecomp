// Small helper classes (empty destructors, a 0x7C-byte copy); no screen strings or vtables, so what they hold is
// not known.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
#include "string.h"
unsigned int func_0025BCF8(const char* string);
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
// 94%: retail stores the zeros in another order (0x2C before the call returns, then 0, 0x24, 0x28).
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

INCLUDE_ASM("_Unknown/tu_001650F8", _GLOBAL_$I$_$_14cUnknown165120);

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
