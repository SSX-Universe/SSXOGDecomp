#include "common.h"

// Six functions that stand between the two halves of SSX Tricky's _Unknown/tu_00256188 in this game (not written
// yet). They read the course data through an object whose first word is the file's header: a look-up of a 0x30-byte
// cell of the grid from two world coordinates (0x21B428), four identical accessors of an array of words at 0x8, and
// the function that finds the tables that follow the header (0x21B4F0). Tricky has functions of this kind in
// main/courseresolve_common. Where the file ends is not certain: nothing marks it but the change of class.

INCLUDE_ASM("_Unknown/tu_0021B428", func_0021B428);

INCLUDE_ASM("_Unknown/tu_0021B428", func_0021B4B0);

INCLUDE_ASM("_Unknown/tu_0021B428", func_0021B4C0);

INCLUDE_ASM("_Unknown/tu_0021B428", func_0021B4D0);

INCLUDE_ASM("_Unknown/tu_0021B428", func_0021B4E0);

INCLUDE_ASM("_Unknown/tu_0021B428", func_0021B4F0);
