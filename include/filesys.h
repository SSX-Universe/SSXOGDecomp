#ifndef FILESYS_H
#define FILESYS_H

// File functions of EA's REAL library (plain C), under this game's addresses: the names are not confirmed by a code
// match, only by how sound/fileparser uses them (SSX Tricky's FileParser calls FILE_size and FILE_loadat there).
#ifdef __cplusplus
extern "C" {
#endif

int func_00236908(const char* name); // the file's size; Tricky's FILE_size
int func_00236A40(const char* name, void* address, int maxsize); // loads it at address; Tricky's FILE_loadat

#ifdef __cplusplus
}
#endif

#endif /* FILESYS_H */
