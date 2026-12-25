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
// 63.9%: checked against the assembly; the same logic. Registers, instruction order or layout differ; agrees with retail when run (100 trials, 15% covered)
// The library's vsprintf. %c takes several characters packed in one word, %f a 16.16 fixed-point number, %b binary.
extern "C" void REAL_vsprintf(char* dest, const char* format, va_list args)
{
    const char* digits = D_002BE720;
    char buffer[0x104];
    unsigned char c;

    while ((c = *format) != 0) {
        if (c != '%') {
            *dest++ = c;
            format++;
            continue;
        }

        int flags = 0;
        int count = 0; // the shortest number of characters, padded with zeros
        int width = 0;
        int precision = -1;
        int sign = 0;
        const char* text = buffer;
        int length = 0;
        int number;
        unsigned int value;
        int base;

    next:
        format++;
    again:
        switch (static_cast<unsigned char>(*format)) {
        case 0:
            *dest = 0;
            return;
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
                format++;
                goto again;
            }
            width = -width;
            flags |= PRINT_LEFT;
            goto next;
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
                    number = number * 10 + static_cast<unsigned char>(*format) - '0';
                }
                format--;
            }
            precision = number > -2 ? number : -1;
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
                number = number * 10 + static_cast<unsigned char>(*format) - '0';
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
        case 'c': {
            value = va_arg(args, unsigned int);
            char* p = buffer + 0x102;
            while (precision < 0 ? value != 0 : count < precision) {
                *--p = value;
                value >>= 8;
                count++;
            }
            text = p;
            length = buffer + 0x102 - p;
            sign = 0;
            break;
        }
        case 'f': {
            number = va_arg(args, int);
            if (number < 0) {
                number = -number;
                sign = '-';
            }
            unsigned int fraction = number & 0xFFFF;
            unsigned int whole = static_cast<unsigned int>(number) >> 16;
            for (unsigned int divisor = 10000; divisor > 0; divisor /= 10) {
                unsigned int digit = whole / divisor;
                if (digit != 0 || length != 0 || divisor == 1) {
                    buffer[length++] = '0' + digit;
                }
                whole -= digit * divisor;
            }
            if (fraction != 0 || precision > 0) {
                fraction *= 10;
                buffer[length++] = '.';
                while (count < 5 && (precision >= 0 ? count < precision : fraction != 0)) {
                    unsigned int digit = fraction >> 16;
                    fraction = (fraction & 0xFFFF) * 10;
                    count++;
                    if (digit != 0 || fraction != 0) {
                        buffer[length++] = '0' + digit;
                    }
                }
            }
            break;
        }
        case 'D':
            flags |= PRINT_LONG;
        case 'd':
        case 'i':
            number = va_arg(args, int);
            value = number;
            if (number < 0) {
                value = -number;
                sign = '-';
            }
            base = 10;
            goto integer;
        case 'O':
            flags |= PRINT_LONG;
        case 'o':
            base = 8;
            value = va_arg(args, unsigned int);
            goto plain;
        case 'b':
            base = 2;
            value = va_arg(args, unsigned int);
            goto plain;
        case 'p':
            base = 16;
            value = va_arg(args, unsigned int);
            goto plain;
        case 's': {
            const char* string = va_arg(args, const char*);
            if (string == 0) {
                string = D_002C5A30;
            }
            if (precision < 0) {
                length = libc__strlen(string);
            } else if (precision > 0 && string[0] != 0) {
                for (length = 1; length < precision && string[length] != 0; length++) {
                }
            }
            text = string;
            sign = 0;
            break;
        }
        case 'U':
            flags |= PRINT_LONG;
        case 'u':
            base = 10;
            value = va_arg(args, unsigned int);
            goto plain;
        case 'X':
            digits = D_002BE738;
        case 'x':
            base = 16;
            value = va_arg(args, unsigned int);
            if ((flags & PRINT_ALTERNATE) && value != 0) {
                flags |= PRINT_HEXPREFIX;
            }
        plain:
            sign = 0;
        integer: {
            count = precision;
            if (count >= 0) {
                flags &= ~PRINT_ZERO;
            }
            char* p = buffer + 0x102;
            if (value != 0 || count != 0) {
                char digit;
                do {
                    digit = digits[value % base];
                    *--p = digit;
                    value /= base;
                } while (value != 0);
                digits = D_002BE720;
                if ((flags & PRINT_ALTERNATE) && base == 8 && digit != '0') {
                    *--p = '0';
                }
            }
            text = p;
            length = buffer + 0x102 - p;
            break;
        }
        default:
            *dest++ = *format++;
            continue;
        }

        int total = sign ? length + 1 : length;
        if (flags & PRINT_HEXPREFIX) {
            total += 2;
        }
        int field = total < count ? count : total;
        int i;
        if (!(flags & (PRINT_LEFT | PRINT_ZERO)) && width != 0) {
            for (i = field; i < width; i++) {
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
            for (i = field; i < width; i++) {
                *dest++ = '0';
            }
        }
        for (i = total; i < count; i++) {
            *dest++ = '0';
        }
        for (i = length - 1; i >= 0; i--) {
            *dest++ = *text++;
        }
        if (flags & PRINT_LEFT) {
            for (i = field; i < width; i++) {
                *dest++ = ' ';
            }
        }
        format++;
    }
    *dest = 0;
}
#endif

INCLUDE_ASM("realcore/std/cmn/vsprintf", REAL_sprintf);
#ifdef SKIP_ASM
// 68.9%: retail stores the float argument registers; ee-990721 does that and matches this, but not the
// rest of the file, so it needs a unit of its own built with that compiler
// The library's sprintf.
extern "C" void REAL_sprintf(char* dest, const char* format, ...)
{
    va_list args;

    va_start(args, format);
    REAL_vsprintf(dest, format, args);
    va_end(args);
}
#endif
