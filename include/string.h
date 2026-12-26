// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef STRING_H
#define STRING_H

// The C library's string functions, under the names the executable's symbols give them (plain C).
#ifdef __cplusplus
int libc__strlen(const char* text); // C++ linkage in the original too
extern "C" {
#endif

int stricmp_(const char* a, const char* b);
char* libc__strstr(const char* haystack, const char* needle);
int libc__strcmp(const char* a, const char* b);
char* libc__strcat(char* dest, const char* src);
char* libc__strcpy_newlib_(char* dest, const char* src);
char* strcpy(char* dest, const char* src); // only for the compiler's in-line copy of a constant string
void MEM_copy(void* dest, const void* src, unsigned int size); // EA realcore (memcopy), used as memcpy
char* strncpy(char* dest, const char* src, unsigned int size);
void MEM_fill(void* dest, unsigned int value, int size); // EA realcore (memfill), used as memset
void* memset(void* dest, int value, unsigned int size);

#ifdef __cplusplus
}
#endif

extern "C" int libc__strncmp(const char* a, const char* b, int length);
extern "C" void* libc__memcpy(void* dest, const void* src, int size);
extern "C" char* libc__strchr(const char* text, int ch);
extern "C" char* libc__strncpy(char* dest, const char* src, int n); // strncpy

#endif /* STRING_H */
