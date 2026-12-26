// Started from the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829). This game's matching functions check
// the members that they use; the others may still be Tricky's.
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
