// Started from the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829). This game's matching functions check
// the members that they use; the others may still be Tricky's.
#ifndef PRINT_H
#define PRINT_H

#include "stdarg.h"

// The C library's print functions.
extern "C" {
int printf(const char* format, ...);
int vsprintf(char* dest, const char* format, va_list args);
}

#endif /* PRINT_H */
