#ifndef LIBMC_H
#define LIBMC_H

// Sony's memory card library (libmc 1.6.3), as far as util/bxps2memcard calls it. The names come from SSX Tricky's
// decomp, which has the same functions in the same order.

// What a call gives back when it fails; only those the code looks at.
#define sceMcResChangedCard -1
#define sceMcResNoEntry -4

// sceMcOpen's modes, the same as sceOpen's.
#define SCE_RDONLY 1
#define SCE_RDWR 3
#define SCE_CREAT 0x200

#ifdef __cplusplus
extern "C" {
#endif

// Waits for or polls the last call; its result goes to *result.
int sceMcSync(int mode, int* cmd, int* result);
// Asks for the card's type, free space and format flag.
int sceMcGetInfo(int port, int slot, int* type, int* free, int* format);
// Reads up to maxEntries directory entries matching name into table.
int sceMcGetDir(int port, int slot, const char* name, unsigned int mode, int maxEntries, void* table);
// Opens a file on the card; the descriptor is the sync's result.
int sceMcOpen(int port, int slot, const char* name, int mode);
// Makes a directory.
int sceMcMkdir(int port, int slot, const char* name);
// Closes, reads and writes an open file.
int sceMcClose(int fd);
int sceMcRead(int fd, void* buffer, int size);
int sceMcWrite(int fd, const void* buffer, int size);
// Deletes a file or an empty directory.
int sceMcDelete(int port, int slot, const char* name);
// Formats the card.
int sceMcFormat(int port, int slot);

#ifdef __cplusplus
}
#endif

#endif /* LIBMC_H */
