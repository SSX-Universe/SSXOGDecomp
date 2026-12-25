#include "common.h"

INCLUDE_ASM("_Unknown/tu_001F6108", printCompiledOut__FPce);
#ifdef SKIP_ASM
// 0%: retail's variadic prologue also stores the float argument registers, which no compiler build tried
// emits (docs/notes/tricky_differences.md, point 50).
// A print that is compiled out (Tricky's func_0020C538, also a file of its own).
void printCompiledOut(char* format, ...)
{
}
#endif
