#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
// A word of one-bit flags (descriptive names); nine are used.
struct tPartFlags {
    int F0 : 1;
    int F1 : 1;
    int F2 : 1;
    int F3 : 1;
    int F4 : 1;
    int F5 : 1;
    int F6 : 1;
    int F7 : 1;
    int F8 : 1;
    void func_001E93B8();
    void func_001E93D8();
    void func_001E93F0();
    void func_001E9428();
    void func_001E9448();
    void func_001E9480();
};
struct tUnknown1E9478 {
    void func_001E9478();
    void func_001E94C8();
    void func_001E9528(int a, int b);
    int Unknown00;
    int Unknown04;
    int Unknown08;
    int Unknown0C;
};
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E8970);

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E89C8);

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E8A90);

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9070);

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E93B8__10tPartFlags);
#ifdef SKIP_ASM
void tPartFlags::func_001E93B8()
{
    F0 = 1;
    F1 = 0;
    F2 = 1;
    F3 = 1;
    F4 = 1;
    F5 = 1;
    F6 = 1;
    F7 = 1;
    F8 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E93D8__10tPartFlags);
#ifdef SKIP_ASM
void tPartFlags::func_001E93D8()
{
    F0 = 1;
    F1 = 1;
    F2 = 1;
    F3 = 1;
    F4 = 1;
    F5 = 1;
    F6 = 1;
    F7 = 1;
    F8 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E93F0__10tPartFlags);
#ifdef SKIP_ASM
void tPartFlags::func_001E93F0()
{
    F0 = 0;
    F1 = 1;
    F2 = 1;
    F3 = 1;
    F4 = 1;
    F5 = 0;
    F6 = 0;
    F7 = 0;
    F8 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9428__10tPartFlags);
#ifdef SKIP_ASM
void tPartFlags::func_001E9428()
{
    F0 = 0;
    F1 = 1;
    F2 = 1;
    F3 = 1;
    F4 = 1;
    F5 = 1;
    F6 = 1;
    F7 = 1;
    F8 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9448__10tPartFlags);
#ifdef SKIP_ASM
void tPartFlags::func_001E9448()
{
    F0 = 1;
    F1 = 1;
    F2 = 1;
    F3 = 1;
    F4 = 1;
    F5 = 0;
    F6 = 0;
    F7 = 0;
    F8 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9478__14tUnknown1E9478);
#ifdef SKIP_ASM
void tUnknown1E9478::func_001E9478()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9480__10tPartFlags);
#ifdef SKIP_ASM
void tPartFlags::func_001E9480()
{
    F0 = 1;
    F1 = 0;
    F2 = 0;
    F3 = 0;
    F4 = 0;
    F5 = 0;
    F6 = 1;
    F7 = 0;
    F8 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E94C8__14tUnknown1E9478);
#ifdef SKIP_ASM
void tUnknown1E9478::func_001E94C8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E94D0);

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9510);

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9528__14tUnknown1E9478ii);
#ifdef SKIP_ASM
void tUnknown1E9478::func_001E9528(int a, int b)
{
    Unknown08 = a;
    Unknown0C = b;
}
#endif

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9538);

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E95F8);

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9718);

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9AE8);

INCLUDE_ASM("_Unknown/tu_001E8970", _GLOBAL_$I$func_001E93B8__10tPartFlags);

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9CB0);

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9CD8);

INCLUDE_ASM("_Unknown/tu_001E8970", func_001E9D30__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001E9D30(void* block)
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
