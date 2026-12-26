#include "common.h"

#ifdef SKIP_ASM
#include "ustr.h"
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_length);
#ifdef SKIP_ASM
int USTR_length(const unsigned short* str)
{
    int length = 0;
    while (*str != 0) {
        str++;
        length++;
    }
    return length;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_findchar);
#ifdef SKIP_ASM
// The index of the first ch in the string, or -1.
int USTR_findchar(const unsigned short* str, unsigned short ch)
{
    int index;
    for (index = 0; str[index] != 0; index++) {
        if (str[index] == ch) {
            return index;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_find);
#ifdef SKIP_ASM
// The index at which sub first occurs in the string, or -1.
extern "C" int USTR_find(const unsigned short* str, const unsigned short* sub)
{
    int length = USTR_length(sub);

    for (int i = 0; str[i] != 0; i++) {
        if (USTR_ncompare(str + i, sub, length) == 0) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_compare);
#ifdef SKIP_ASM
extern "C" int USTR_compare(const unsigned short* a, const unsigned short* b)
{
    return USTR_ncompare(a, b, 0x7FFFFFFF);
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_ncompare);
#ifdef SKIP_ASM
// Compares count characters at most: 0 when they are the same, or else the difference of the first two that
// aren't.
extern "C" int USTR_ncompare(const unsigned short* a, const unsigned short* b, int count)
{
    int i;
    int diff = 0;
    for (i = 0; i < count && diff == 0; i++) {
        diff = a[i] - b[i];
        if (a[i] == 0) {
            break;
        }
    }
    return diff;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_copy);
#ifdef SKIP_ASM
extern "C" void USTR_copy(unsigned short* dest, const unsigned short* src)
{
    USTR_ncopy(dest, src, 0x7FFFFFFF);
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_ncopy);
#ifdef SKIP_ASM
// Copies count characters at most and ends the string, so dest needs room for one more.
void USTR_ncopy(unsigned short* dest, const unsigned short* src, int count)
{
    int i;
    for (i = 0; i < count && src[i] != 0; i++) {
        dest[i] = src[i];
    }
    dest[i] = 0;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_copycstr);
#ifdef SKIP_ASM
// Copies a string of bytes, each of which becomes a 16-bit character.
void USTR_copycstr(unsigned short* dest, const char* src)
{
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(src);
    int i;
    for (i = 0; bytes[i] != 0; i++) {
        dest[i] = bytes[i];
    }
    dest[i] = 0;
}
#endif
