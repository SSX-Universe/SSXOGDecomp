#ifndef FILESYS_H
#define FILESYS_H

// File functions of EA's REAL library (plain C), under this game's addresses: the names are not confirmed by a code
// match, only by how sound/fileparser uses them (SSX Tricky's FileParser calls FILE_size and FILE_loadat there).
#ifdef __cplusplus
extern "C" {
#endif

int func_00236908(const char* name); // the file's size; Tricky's FILE_size
int func_00236A40(const char* name, void* address, int maxsize); // loads it at address; Tricky's FILE_loadat
// What the .mdr model loader (_Unknown/tu_0021A378) calls; the names are not known.
int func_002368E8(const char* name);
int func_002370D0(const char* name); // a size for the file, 0 when func_00236908 has to be asked
int func_00237148(const char* name, void* address, int unknown); // loads it at address

// What bx/asyncbigfile calls, under Tricky's names for the functions its source calls in the same places
// (0x00239028, 0x00236370, 0x00236510 and 0x002369A0 in this game).
int FILESYS_completeop(int operation);
int REAL__unpack_wrapper_(const void* data, void* dest);
int REAL__unpacksize_wrapper_(const void* data);
// Loads a whole file into memory and returns the block; the second argument is the allocation flags.
void* REAL__loadfileadr_(const char* path, int flags);

#ifdef __cplusplus
}
#endif

#endif /* FILESYS_H */
