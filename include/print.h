// Started as the SSX Tricky decomp's header (GlitcherOG/SSXTrickyDecomp, commit 14b0829): what no matching function of
// this game uses is Tricky's and unchecked.
#ifndef PRINT_H
#define PRINT_H

#include "stdarg.h"

// The C library's print functions.
extern "C" {
int printf(const char* format, ...);
int vsprintf(char* dest, const char* format, va_list args);
}

#endif /* PRINT_H */
