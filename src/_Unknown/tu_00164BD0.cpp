// Three cBxObjNode subclasses (12-slot vtables 0x2AFEA8, 0x2AFF10, 0x2AFF78) and int accessors (not a menu).
// Evidence: vtables.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164BD0);

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164C08);

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164C50);

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164C88);

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164CF0);

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164D78__Fv);
#ifdef SKIP_ASM
void func_00164D78()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164D80);

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164DA8);

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164E60);

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164E98);

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164EE0);

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164F60);

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164F98);

INCLUDE_ASM("_Unknown/tu_00164BD0", func_00164FE0);

INCLUDE_ASM("_Unknown/tu_00164BD0", _GLOBAL_$I$func_00164D78__Fv);

INCLUDE_ASM("_Unknown/tu_00164BD0", func_001650B8__FPCi);
#ifdef SKIP_ASM
int func_001650B8(const int* object)
{
    return object[0x18 / 4];
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_001650C0__FPii);
#ifdef SKIP_ASM
void func_001650C0(int* object, int value)
{
    object[0x18 / 4] = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_001650C8__FPCi);
#ifdef SKIP_ASM
int func_001650C8(const int* object)
{
    return object[0x14 / 4];
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_001650D0__FPii);
#ifdef SKIP_ASM
void func_001650D0(int* object, int value)
{
    object[0x14 / 4] = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_001650D8__FPCi);
#ifdef SKIP_ASM
int func_001650D8(const int* object)
{
    return object[0x10 / 4];
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_001650E0__FPii);
#ifdef SKIP_ASM
void func_001650E0(int* object, int value)
{
    object[0x10 / 4] = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_001650E8__FPCi);
#ifdef SKIP_ASM
int func_001650E8(const int* object)
{
    return object[0xC / 4];
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", func_001650F0__FPii);
#ifdef SKIP_ASM
void func_001650F0(int* object, int value)
{
    object[0xC / 4] = value;
}
#endif
