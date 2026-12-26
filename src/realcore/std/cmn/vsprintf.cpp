#include "common.h"

#ifdef SKIP_ASM
#include <stdarg.h>

extern const char D_002BE720[]; // "0123456789abcdef"
extern const char D_002BE738[]; // "0123456789ABCDEF"
extern const char gCharClasses[]; // the character class table: bit 2 marks a digit
extern const char D_002C5A30[]; // "null"

int libc__strlen(const char* text); // strlen
extern "C" {
void REAL_vsprintf(char* dest, const char* format, va_list args);
}

#define ISDIGIT(c) (gCharClasses[static_cast<unsigned char>(c)] & 4)

enum {
    PRINT_LONG = 0x01,
    PRINT_SHORT = 0x02,
    PRINT_LEFT = 0x04,
    PRINT_ZERO = 0x08,
    PRINT_ALTERNATE = 0x10,
    PRINT_HEXPREFIX = 0x20
};
#endif

INCLUDE_ASM("realcore/std/cmn/vsprintf", REAL_vsprintf);
#ifdef SKIP_ASM
// The library's vsprintf. %c takes several characters packed in one word, %f a 16.16 fixed-point number, %b binary.
extern "C" void REAL_vsprintf(char* dest, const char* string_format, va_list args)
{
    const unsigned char* format = reinterpret_cast<const unsigned char*>(string_format);
    const char* digits = D_002BE720;
    unsigned char buffer[0x104];
    const unsigned char* text;
    unsigned char c;
    int flags;
    int count; // the shortest number of characters, padded with zeros
    int width;
    int precision;
    int sign;
    int length;
    int number; // read from the format; also the padding loops' counter
    int base;
    unsigned int value;
    unsigned int digit;
    unsigned int fraction;
    int total;
    int field;

    for (;;) {
        c = *format;
        while (c != 0 && c != '%') {
            *dest++ = c;
            c = *++format;
        }
        if (c == 0) {
            goto done;
        }
        flags = 0;
        count = 0;
        width = 0;
        precision = -1;
        sign = 0;

    next:
        format++;
        switch (*format) {
        case 0:
            goto done;
        case ' ':
            if (sign == 0) {
                sign = ' ';
            }
            goto next;
        case '#':
            flags |= PRINT_ALTERNATE;
            goto next;
        case '*':
            width = va_arg(args, int);
            if (width >= 0) {
                goto next;
            }
            width = -width;
        case '-':
            flags |= PRINT_LEFT;
            goto next;
        case '+':
            sign = '+';
            goto next;
        case '.':
            format++;
            if (*format == '*') {
                number = va_arg(args, int);
            } else {
                for (number = 0; ISDIGIT(*format); format++) {
                    number = number * 10 - ('0' - *format);
                }
                format--;
            }
            if (number <= -2) {
                number = -1;
            }
            precision = number;
            goto next;
        case '0':
            flags |= PRINT_ZERO;
            goto next;
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            for (number = 0; ISDIGIT(*format); format++) {
                number = number * 10 - ('0' - *format);
            }
            width = number;
            format--;
            goto next;
        case 'h':
            flags |= PRINT_SHORT;
            goto next;
        case 'l':
            flags |= PRINT_LONG;
            goto next;
        case 'c':
            value = va_arg(args, unsigned int);
            text = buffer + 0x102;
            for (count = 0; precision < 0 ? value != 0 : count < precision; count++) {
                *const_cast<unsigned char*>(--text) = value;
                value >>= 8;
            }
            length = buffer + 0x102 - text;
            sign = 0;
            break;
        case 'f': // 16.16: up to five digits before the point and five after it
            value = va_arg(args, unsigned int);
            if (static_cast<int>(value) < 0) {
                value = -value;
                sign = '-';
            }
            fraction = value;
            text = buffer;
            length = 0;
            value >>= 16;
            for (base = 10000; base > 0; base /= 10) {
                digit = value / base;
                if (digit != 0 || length != 0 || base == 1) {
                    buffer[length++] = digit + '0';
                }
                value -= digit * base;
            }
            value = fraction & 0xFFFF;
            if (value != 0 || precision > 0) {
                buffer[length++] = '.';
                value *= 10;
                for (count = 0; count < 5 && (precision < 0 ? value != 0 : count < precision);) {
                    digit = value >> 16;
                    value &= 0xFFFF;
                    value *= 10;
                    count++;
                    if (digit != 0 || value != 0) {
                        buffer[length++] = digit + '0';
                    }
                }
            }
            break;
        case 'D':
            flags |= PRINT_LONG;
        case 'd':
        case 'i':
            value = va_arg(args, unsigned int);
            base = 10;
            if (static_cast<int>(value) < 0) {
                value = -value;
                sign = '-';
            }
            goto integer;
        case 'O':
            flags |= PRINT_LONG;
        case 'o':
            value = va_arg(args, unsigned int);
            base = 8;
            goto plain;
        case 'b':
            value = va_arg(args, unsigned int);
            base = 2;
            goto plain;
        case 'p':
            value = va_arg(args, unsigned int);
            base = 16;
            goto plain;
        case 's':
            text = va_arg(args, const unsigned char*);
            if (text == 0) {
                text = reinterpret_cast<const unsigned char*>(D_002C5A30);
            }
            if (precision >= 0) {
                for (length = 0; length < precision && text[length] != 0; length++) {
                }
            } else {
                length = libc__strlen(reinterpret_cast<const char*>(text));
            }
            sign = 0;
            break;
        case 'U':
            flags |= PRINT_LONG;
        case 'u':
            value = va_arg(args, unsigned int);
            base = 10;
            goto plain;
        case 'X':
            digits = D_002BE738;
        case 'x':
            value = va_arg(args, unsigned int);
            base = 16;
            if ((flags & PRINT_ALTERNATE) && value != 0) {
                flags |= PRINT_HEXPREFIX;
            }
        plain:
            sign = 0;
        integer:
            count = precision;
            if (count >= 0) {
                flags &= ~PRINT_ZERO;
            }
            text = buffer + 0x102;
            if (value != 0 || count != 0) {
                do {
                    *const_cast<unsigned char*>(--text) = digits[value % base];
                    value /= base;
                } while (value != 0);
                digits = D_002BE720;
                if ((flags & PRINT_ALTERNATE) && base == 8 && *text != '0') {
                    *const_cast<unsigned char*>(--text) = '0';
                }
            }
            length = buffer + 0x102 - text;
            break;
        default:
            goto literal;
        }

        total = length;
        if (sign) {
            total = length + 1;
        }
        if (flags & PRINT_HEXPREFIX) {
            total += 2;
        }
        field = total < count ? count : total;
        if (!(flags & (PRINT_LEFT | PRINT_ZERO)) && width != 0) {
            for (number = field; number < width; number++) {
                *dest++ = ' ';
            }
        }
        if (sign) {
            *dest++ = sign;
        }
        if (flags & PRINT_HEXPREFIX) {
            *dest++ = '0';
            *dest++ = *format;
        }
        if ((flags & (PRINT_LEFT | PRINT_ZERO)) == PRINT_ZERO) {
            for (number = field; number < width; number++) {
                *dest++ = '0';
            }
        }
        for (number = total; number < count; number++) {
            *dest++ = '0';
        }
        for (number = length; --number >= 0;) {
            *dest++ = *text++;
        }
        if (flags & PRINT_LEFT) {
            for (number = field; number < width; number++) {
                *dest++ = ' ';
            }
        }
        goto skip;
    literal:
        *dest++ = *format;
    skip:
        format++;
    }
done:
    *dest++ = 0; // the increment is retail's: it makes dest + 1 worth keeping in a register all through
}
#endif

INCLUDE_ASM("realcore/std/cmn/vsprintf", REAL_sprintf);
#ifdef SKIP_ASM
extern "C" void REAL_sprintf(char* dest, const char* format, ...)
{
    va_list args;

    va_start(args, format);
    REAL_vsprintf(dest, format, args);
    va_end(args);
}
#endif
