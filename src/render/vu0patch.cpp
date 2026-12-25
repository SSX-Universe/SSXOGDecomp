#include "common.h"
#include "bxassert.h"
#include "_Unknown/tu_00256188.h"
#include "eekernel.h"
#include "realmem.h"

// The VU0 patch tesselation object: the second half of SSX Tricky's _Unknown/tu_00256188. In this game six
// functions of another class (0x21B428-0x21B5A8) stand between it and the function Tricky's unit starts with, so
// they are three files here.

// The VU0 microprogram chains.
extern char D_00277090[];
extern char D_002777A0[];

INCLUDE_ASM("render/vu0patch", uploadVu0BootProgram__17cPatchTessellator);
#ifdef SKIP_ASM
void cPatchTessellator::uploadVu0BootProgram()
{
    while (*reinterpret_cast<volatile unsigned int*>(0x10008000) & 0x100) {
    }
    *reinterpret_cast<volatile unsigned int*>(0x10008030) = reinterpret_cast<unsigned int>(D_00277090);
    *reinterpret_cast<volatile unsigned int*>(0x10008020) = 0;
    *reinterpret_cast<volatile unsigned int*>(0x10008000) = 0x104;
    while (*reinterpret_cast<volatile unsigned int*>(0x10008000) & 0x100) {
    }
    FlushCache(0);
}
#endif

INCLUDE_ASM("render/vu0patch", uploadVu0GameProgram__17cPatchTessellator);
#ifdef SKIP_ASM
void cPatchTessellator::uploadVu0GameProgram()
{
    while (*reinterpret_cast<volatile unsigned int*>(0x10008000) & 0x100) {
    }
    *reinterpret_cast<volatile unsigned int*>(0x10008030) = reinterpret_cast<unsigned int>(D_002777A0);
    *reinterpret_cast<volatile unsigned int*>(0x10008020) = 0;
    *reinterpret_cast<volatile unsigned int*>(0x10008000) = 0x104;
    while (*reinterpret_cast<volatile unsigned int*>(0x10008000) & 0x100) {
    }
    FlushCache(0);
}
#endif

INCLUDE_ASM("render/vu0patch", LoadBasis__17cPatchTessellatorPC8t4Matrix);
#ifdef SKIP_ASM
// EA hand-written VU0 code (SSX 3 has the same function).
void cPatchTessellator::LoadBasis(const t4Matrix* basis)
{
    asm volatile("lqc2 $vf1, 0x0(%0)\n"
                 "lqc2 $vf2, 0x10(%0)\n"
                 "lqc2 $vf3, 0x20(%0)\n"
                 "lqc2 $vf4, 0x30(%0)\n"
                 "lqc2 $vf5, 0x40(%0)\n"
                 "lqc2 $vf6, 0x50(%0)\n"
                 "lqc2 $vf7, 0x60(%0)\n"
                 "lqc2 $vf8, 0x70(%0)\n"
                 "lqc2 $vf9, 0x80(%0)\n"
                 "lqc2 $vf10, 0x90(%0)\n"
                 "lqc2 $vf11, 0xA0(%0)\n"
                 "lqc2 $vf12, 0xB0(%0)\n"
                 "lqc2 $vf13, 0xC0(%0)\n"
                 "lqc2 $vf14, 0xD0(%0)\n"
                 "lqc2 $vf15, 0xE0(%0)\n"
                 "lqc2 $vf16, 0xF0(%0)\n"
                 "lui $2, 0\n"
                 "addiu $2, $2, 0\n"
                 "srl $2, $2, 3\n"
                 "ctc2.ni $2, $vi27\n"
                 "vnop\n"
                 "vnop\n"
                 "vcallmsr $vi27"
                 :
                 : "r"(basis)
                 : "$2", "memory");
}
#endif

INCLUDE_ASM("render/vu0patch", copyFromVu0__17cPatchTessellatorP8t4Vector);
#ifdef SKIP_ASM
// 58.8%: retail steps both pointers after every vector (lq 0(src); addiu src; sq 0(dest); addiu dest), which is
// what a copy through an asm statement that takes the two addresses in registers gives; t4Vector's own copy takes
// memory operands and the compiler folds the steps into offsets. Tricky's function is written with indices and has
// no steps either. Asserts between the copies make it worse.
void cPatchTessellator::copyFromVu0(t4Vector* dest)
{
    const t4Vector* src = reinterpret_cast<const t4Vector*>(0x11004200);
    for (int i = 9; i >= 0; i--) {
        *dest++ = *src++;
        *dest++ = *src++;
        *dest++ = *src++;
        *dest++ = *src++;
        ASSERT(dest);
        *dest++ = *src++;
        *dest++ = *src++;
        *dest++ = *src++;
        *dest++ = *src++;
        *dest++ = *src++;
        *dest++ = *src++;
    }
}
#endif

INCLUDE_ASM("render/vu0patch", GetVi1__17cPatchTessellator);
#ifdef SKIP_ASM
// EA hand-written VU0 code: cfc2.i waits for the microprogram.
int cPatchTessellator::GetVi1()
{
    int vi1;
    asm volatile("cfc2.i %0, $vi1" : "=r"(vi1));
    return vi1;
}
#endif

#ifdef SKIP_ASM
cPatchTessellator gPatchTessellator;
#endif

INCLUDE_ASM("render/vu0patch", _GLOBAL_$D$uploadVu0BootProgram__17cPatchTessellator);

INCLUDE_ASM("render/vu0patch", _GLOBAL_$I$uploadVu0BootProgram__17cPatchTessellator);

INCLUDE_ASM("render/vu0patch", _$_17cPatchTessellator);
#ifdef SKIP_ASM
cPatchTessellator::~cPatchTessellator()
{
}
#endif

INCLUDE_ASM("render/vu0patch", vu0patchFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void vu0patchFreeBlock(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
