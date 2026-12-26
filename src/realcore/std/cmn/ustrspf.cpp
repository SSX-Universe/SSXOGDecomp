#include "common.h"

#ifdef SKIP_ASM
#include "ustr.h"
#include "string.h"

// output_number's flags. Descriptive names.
#define FORMAT_PLUS 0x1         // +: a sign in front of a positive number too
#define FORMAT_ALTERNATE 0x2    // #: 0 or 0x in front
#define FORMAT_SPACE 0x4        // a space in front of a positive number
#define FORMAT_ZERO 0x8         // 0: filled up with zeros
#define FORMAT_LEFT 0x10        // -: at the left of its field
#define FORMAT_UNSIGNED 0x20

#endif

INCLUDE_ASM("realcore/std/cmn/ustrspf", USTR_format1);
#ifdef SKIP_ASM
extern "C" void USTR_format1(unsigned short* output, const unsigned short* format, const unsigned short* first)
{
    USTR_format2(output, format, first, 0);
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrspf", USTR_format2);
#ifdef SKIP_ASM
// Copies the format, putting the first string where it says %1 and the second where it says %2.
extern "C" void USTR_format2(unsigned short* output, const unsigned short* format, const unsigned short* first,
                   const unsigned short* second)
{
    while (*format) {
        if (*format == '%') {
            if (format[1] == '1') {
                USTR_copy(output, first);
                format += 2;
                output += USTR_length(first);
                continue;
            }
            if (format[1] == '2') {
                USTR_copy(output, second);
                format += 2;
                output += USTR_length(second);
                continue;
            }
        }
        *output++ = *format++;
    }
    *output = 0;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrspf", format_uint);
#ifdef SKIP_ASM
// Writes the digits of value backwards from end and returns where they start.
unsigned short* format_uint(unsigned short* end, unsigned int value, unsigned int base,
                              const unsigned short* digits)
{
    if (value == 0) {
        *--end = digits[0];
    } else {
        do {
            *--end = digits[value % base];
            value /= base;
        } while (value);
    }
    return end;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrspf", format_int);
#ifdef SKIP_ASM
// Writes the digits of value's magnitude backwards from end.
unsigned short* format_int(unsigned short* end, int value, unsigned int base, const unsigned short* digits)
{
    if (value < 0) {
        value = -value;
    }
    return format_uint(end, value, base, digits);
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrspf", output_number);
#ifdef SKIP_ASM
// Checked against the assembly; value, width and the output pointer are in other registers
// Writes one number of a %d, %u, %o or %x conversion, with its sign, prefix and padding. Returns its length.
extern "C" int output_number(unsigned short** out, int value, int base, int flags, int width, int precision,
                             const unsigned short* digits)
{
    unsigned short buffer[128];
    unsigned short* text = &buffer[127];
    unsigned short* dest = *out;
    int isUnsigned = flags & 0x20;
    int length;

    *text = 0;
    if (isUnsigned) {
        text = format_uint(text, value, base, digits);
    } else {
        text = format_int(text, value, base, digits);
    }
    if ((flags & 0x18) == 8) {
        unsigned short zero = '0';
        for (int i = USTR_length(text); i < width; i++) {
            *--text = zero;
        }
    }
    int left = flags & 0x10;
    if (base == 10 && !isUnsigned) {
        if (value < 0) {
            *--text = '-';
        }
        if (value > 0 && (flags & 1)) {
            *--text = '+';
        }
        if (value == 0 && (flags & 1)) {
            *--text = ' ';
        }
        if (value >= 0 && (flags & 5) == 4) {
            *--text = ' ';
        }
    }
    if (base == 8 && (flags & 2)) {
        *--text = '0';
    }
    if (base == 16 && (flags & 2)) {
        *--text = 'x';
        *--text = '0';
    }
    if (!left) {
        unsigned short pad = (flags & 8) ? '0' : ' ';

        for (length = USTR_length(text); length < width; length++) {
            *--text = pad;
        }
    }
    length = USTR_length(text);
    USTR_copy(dest, text);
    dest += length;
    if (left && length < width) {
        for (; length < width; length++) {
            *dest++ = ' ';
        }
        length = width;
    }
    *out = dest;
    return length;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrspf", USTR_vsprintf);
#ifdef SKIP_ASM
// The wide-character vsprintf: copies the format to dest, formatting each % conversion with output_number.
// It counts the characters it writes but returns nothing (the PSP copy has no return value either).
void USTR_vsprintf(unsigned short* dest, const unsigned short* format, va_list args)
{
    unsigned short lower[24];
    unsigned short upper[24];
    unsigned short c;
    int count;
    int flags;
    int width;
    int precision;
    int more;

    count = 0;
    USTR_copycstr(lower, "0123456789abcdef");
    USTR_copycstr(upper, "0123456789ABCDEF");
    c = *format++;
    for (;;) {
        while (c != 0 && c != '%') {
            count++;
            *dest++ = c;
            c = *format++;
        }
        if (c == 0) {
            break;
        }
        more = 1;
        c = *format++;
        flags = 0;
        width = 0;
        precision = 6;
        while (more) {
            switch (c) {
            case '-':
                flags |= FORMAT_LEFT;
                c = *format++;
                break;
            case '+':
                flags |= FORMAT_PLUS;
                c = *format++;
                break;
            case '0':
                flags |= FORMAT_ZERO;
                c = *format++;
                break;
            case ' ':
                flags |= FORMAT_SPACE;
                c = *format++;
                break;
            case '#':
                flags |= FORMAT_ALTERNATE;
                c = *format++;
                break;
            default:
                more = 0;
                break;
            }
        }
        switch (c) {
        case '*':
            width = va_arg(args, int);
            c = *format++;
            break;
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            width = 0;
            while (static_cast<unsigned int>(c - '0') < 10) {
                width = width * 10 + (c - '0');
                c = *format++;
            }
            break;
        }
        if (c == '.') {
            c = *format++;
            switch (c) {
            case '*':
                precision = va_arg(args, int);
                c = *format++;
                break;
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
                precision = 0;
                while (static_cast<unsigned int>(c - '0') < 10) {
                    precision = precision * 10 + (c - '0');
                    c = *format++;
                }
                break;
            }
        }
        switch (c) {
        case 'c':
            count++;
            *dest++ = va_arg(args, int);
            break;
        case 'C':
            count++;
            {
                unsigned char ch = va_arg(args, int);
                *dest++ = ch;
            }
            break;
        case 'd':
        case 'i':
            count += output_number(&dest, va_arg(args, int), 10, flags, width, precision, lower);
            break;
        case 'o':
            flags |= FORMAT_UNSIGNED;
            count += output_number(&dest, va_arg(args, int), 8, flags, width, precision, lower);
            break;
        case 'u':
            flags |= FORMAT_UNSIGNED;
            count += output_number(&dest, va_arg(args, int), 10, flags, width, precision, lower);
            break;
        case 'x':
        case 'X':
            flags |= FORMAT_UNSIGNED;
            count += output_number(&dest, va_arg(args, int), 16, flags, width, precision,
                                   c == 'x' ? lower : upper);
            break;
        case 'e':
        case 'E':
        case 'f':
        case 'g':
        case 'G':
            // no floating point: the argument is skipped and nothing is written
            va_arg(args, int);
            break;
        case 'n':
            *va_arg(args, int*) = count;
            break;
        case 'p':
        case 'P':
            flags |= FORMAT_UNSIGNED | FORMAT_ZERO;
            count += output_number(&dest, va_arg(args, int), 16, flags, 8, precision,
                                   c == 'p' ? lower : upper);
            break;
        case 's': {
            const unsigned short* s = va_arg(args, const unsigned short*);
            if (s != 0) {
                unsigned short ch;
                while ((ch = *s++) != 0) {
                    count++;
                    *dest++ = ch;
                }
            } else {
                *dest++ = '(';
                *dest++ = 'n';
                *dest++ = 'u';
                *dest++ = 'l';
                *dest++ = 'l';
                *dest++ = ')';
                count += 6;
            }
            break;
        }
        case 'S': {
            const unsigned char* s = va_arg(args, const unsigned char*);
            if (s != 0) {
                unsigned char ch;
                while ((ch = *s++) != 0) {
                    count++;
                    *dest++ = ch;
                }
            } else {
                *dest++ = '(';
                *dest++ = 'n';
                *dest++ = 'u';
                *dest++ = 'l';
                *dest++ = 'l';
                *dest++ = ')';
                count += 6;
            }
            break;
        }
        default:
            count++;
            *dest++ = c;
            break;
        }
        c = *format++;
    }
    *dest++ = 0;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrspf", USTR_sprintf);
#ifdef SKIP_ASM
// The sprintf for 16-bit characters.
void USTR_sprintf(unsigned short* dest, const unsigned short* format, ...)
{
    va_list args;

    va_start(args, format);
    USTR_vsprintf(dest, format, args);
    va_end(args);
}
#endif
