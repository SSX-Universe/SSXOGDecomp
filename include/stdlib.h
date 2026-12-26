#ifndef STDLIB_H
#define STDLIB_H

extern "C" void libc__free(void* block);
extern "C" void qsort(void* base, int count, int size, int (*compare)(const void*, const void*));
// bsearch
extern "C" void* libc__bsearch(const void* key, const void* base, int count, int size, int (*compare)(const void*, const void*));

#endif /* STDLIB_H */
