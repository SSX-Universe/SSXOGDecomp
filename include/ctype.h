#ifndef CTYPE_H
#define CTYPE_H

// The C library's table of character classes, from character 0 on (its byte for EOF is the one before it). In newlib it
// is _ctype_ + 1, with the bits _U, _L and _N; the names here are descriptive.
extern const char gCharClasses[];

#define CTYPE_UPPER 0x01 // a capital letter
#define CTYPE_LOWER 0x02 // a small letter
#define CTYPE_DIGIT 0x04

#endif /* CTYPE_H */
