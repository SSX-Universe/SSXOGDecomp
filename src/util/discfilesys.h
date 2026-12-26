#ifndef UTIL_DISCFILESYS_H
#define UTIL_DISCFILESYS_H

// The disc's file system, as EA's file device uses it (descriptive names).
struct tDiscFile;

// Reads the disc's directories into files; callback is called at the end of a read. Gives the number of files.
int initDiscFileSystem(int unused, int maxFiles, tDiscFile* files, void (*callback)(int));
int findDiscFileIndex(const char* name, int unused, int* index);
int startDiscFileRead(int index, char* dest, int offset, int length);
int getDiscFileInfo(int index, char* name, int* size);

#endif /* UTIL_DISCFILESYS_H */
