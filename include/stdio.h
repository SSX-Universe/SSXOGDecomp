// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef STDIO_H
#define STDIO_H

// The C library's formatted output, under the executable's own symbol name (plain C).
#ifdef __cplusplus
extern "C" {
#endif

int sscanf(const char* text, const char* format, ...); // sscanf
int sprintf(char* dest, const char* format, ...);

#ifdef __cplusplus
}
#endif

#include "stdarg.h"
extern "C" int libc__vsprintf(char* dest, const char* format, va_list args);
extern "C" void REAL_sprintf(char* dest, const char* format, ...); // another sprintf, which cIntMenuItem uses

#endif /* STDIO_H */
