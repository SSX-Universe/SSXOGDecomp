// SSX 3's util/bxustr in the same order (Tricky's _Unknown/tu_0017CC48): the 16-bit string versions of strlen, strcpy,
// strcat and sprintf. This game has seven of Tricky's eleven functions and one of its own (func_0019A998).
#include "common.h"

#ifdef SKIP_ASM
#include <stdarg.h>
#include "bxassert.h"

class cUnknownTextTable;

extern "C" {
// Formats into a 16-bit buffer from an argument list (Tricky's USTR_vsprintf).
int func_002348D8(unsigned short* dest, const unsigned short* format, va_list args);
}
int func_0025BCF8(const char* text); // the length of a text
const unsigned short* func_00234E80(cUnknownTextTable* table, int id); // the text of a string id

// This game's application object, as far as this file reads it: the text table. (bx/appman.h still has Tricky's
// layout, so it is not included here.)
struct tUnknown2852F8 {
    /* 0x000 */ int Unknown000;
    /* 0x004 */ cUnknownTextTable* TextTable;
    /* 0x008 */ char Unknown008[0x780];
};
extern tUnknown2852F8 D_002852F8;

int func_0019A7C0(const unsigned short* string);
unsigned short* func_0019A7F8(unsigned short* dest, const unsigned short* src);
#endif

INCLUDE_ASM("_Unknown/tu_0019A7C0", func_0019A7C0__FPCUs);
#ifdef SKIP_ASM
int func_0019A7C0(const unsigned short* string)
{
    int length = 0;

    while (*string++) {
        length++;
    }
    return length;
}
#endif

INCLUDE_ASM("_Unknown/tu_0019A7C0", func_0019A7F8__FPUsPCUs);
#ifdef SKIP_ASM
unsigned short* func_0019A7F8(unsigned short* dest, const unsigned short* src)
{
    unsigned short* result = dest;

    while (*src) {
        *dest++ = *src++;
    }
    *dest = 0;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_0019A7C0", func_0019A830__FPUsPCc);
#ifdef SKIP_ASM
unsigned short* func_0019A830(unsigned short* dest, const char* src)
{
    unsigned short* start = dest;
    while (*src != 0) {
        *dest++ = *src++;
    }
    *dest = 0;
    return start;
}
#endif

INCLUDE_ASM("_Unknown/tu_0019A7C0", func_0019A870__FPUsPCUs);
#ifdef SKIP_ASM
// Appends a 16-bit string. void: the compiler makes the last call a jump only if there is no result.
void func_0019A870(unsigned short* dest, const unsigned short* src)
{
    while (*dest) {
        dest++;
    }
    func_0019A7F8(dest, src);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019A7C0", func_0019A8A8__FPUsPCUse);
#ifdef SKIP_ASM
// 68.9%: variadic; retail's prologue also stores the float argument registers (tricky_differences.md point 50).
void func_0019A8A8(unsigned short* dest, const unsigned short* format, ...)
{
    va_list args;
    va_start(args, format);
    func_002348D8(dest, format, args);
    va_end(args);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019A7C0", func_0019A8F0__FPUsPCce);
#ifdef SKIP_ASM
// 85.7%: variadic; retail's prologue also stores the float argument registers (tricky_differences.md point 50).
// sprintf into a 16-bit string, with an ASCII format.
void func_0019A8F0(unsigned short* dest, const char* format, ...)
{
    unsigned short wideFormat[1024];
    unsigned short* out = wideFormat;
    const char* text = format;
    int length = func_0025BCF8(text);
    for (int i = 0; i < length; i++) {
        *out++ = *text++;
    }
    *out = 0;

    va_list args;
    va_start(args, format);
    func_002348D8(dest, wideFormat, args);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019A7C0", func_0019A998__Fii);
#ifdef SKIP_ASM
// The text of a string id without the double quotes around it (it writes the end into the table's text).
// The second argument is not used.
unsigned short* func_0019A998(int id, int)
{
    unsigned short* text = const_cast<unsigned short*>(func_00234E80(D_002852F8.TextTable, id));
    if (*text == '"') {
        text++;
    }
    int length = func_0019A7C0(text);
    if (length != 0) {
        if (text[length - 1] == '"') {
            text[length - 1] = 0;
        }
    }
    return text;
}
#endif
