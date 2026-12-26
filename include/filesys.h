#ifndef FILESYS_H
#define FILESYS_H

// The mode of an open that only reads. Descriptive name.
#define FILEMODE_READ 1

// File functions of EA's REAL library (plain C), under this game's addresses: the names are not confirmed by a code
// match, only by how sound/fileparser uses them (SSX Tricky's FileParser calls FILE_size and FILE_loadat there).
#ifdef __cplusplus
extern "C" {
#endif

int FILE_size(const char* name); // the file's size; Tricky's FILE_size
int FILE_loadat(const char* name, void* address, int maxsize); // loads it at address; Tricky's FILE_loadat
// What the .mdr model loader (render/mdrmodel) calls; the names are not known.
int FILE_exists(const char* name);
int FILE_unpacksize(const char* name); // a size for the file, 0 when FILE_size has to be asked
int FILE_loadinto(const char* name, void* address, int unknown); // loads it at address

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
