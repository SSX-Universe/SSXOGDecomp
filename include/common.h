#ifndef COMMON_H
#define COMMON_H

// Just include the Splat header for now.
#include "include_asm.h"

typedef unsigned int uint;
typedef unsigned long ulong;
typedef signed char        int8_t;
typedef short              int16_t;
typedef int                int32_t;
typedef long long          int64_t;

typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned int       uint32_t;
typedef unsigned long long uint64_t;

#ifdef __cplusplus
// A truth value in a word (descriptive names). It must be an enum: GCC 2.9 gives each enum an alias set of its own, and
// retail moves loads and stores of ints past members of this kind.
enum tBool { kFalse, kTrue };
#endif

#endif